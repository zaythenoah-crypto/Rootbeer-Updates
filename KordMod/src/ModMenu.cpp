#include "ModMenu.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "PlayerHooks.h"
#include "WeaponHooks.h"
#include "EnemyHooks.h"
#include "PlayerListHooks.h"
#include "Soundboard.h"
#include "OwnerStaffDetection.h"
#include "Utils.h"

#include <vector>
#include <string>
#include <mutex>

#define LOG_TAG "KordMod_ModMenu"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace ModMenu {

// Menu state
static bool g_MenuInitialized = false;
static int g_CurrentTab = 0;
static int g_SelectedItem = 0;
static float g_MenuAlpha = 0.0f;
static bool g_HoldYButton = false;
static float g_YButtonHoldTime = 0.0f;

// Menu tabs
enum MenuTab {
    TAB_MAIN = 0,
    TAB_MOVEMENT = 1,
    TAB_COMBAT = 2,
    TAB_VISUALS = 3,
    TAB_ENEMIES = 4,
    TAB_NETWORK = 5,
    TAB_SOUNDBOARD = 6,
    TAB_GAMESYSTEMS = 7,
    TAB_VISUALS2 = 8,
    TAB_AUDIO = 9,
    TAB_SETTINGS = 10,
    TAB_COUNT = 11
};

static const char* TAB_NAMES[TAB_COUNT] = {
    "MAIN", "MOVEMENT", "COMBAT", "VISUALS", "ENEMIES", "NETWORK", "SOUNDBOARD", "GAME SYS", "VISUALS+", "AUDIO", "SETTINGS"
};

// Menu item structure
struct MenuItem {
    const char* name;
    bool* setting;
    float* floatSetting;
    float minVal, maxVal;
    bool isFloat;
    int tab;
    const char* description;
};

static std::vector<MenuItem> g_MenuItems;
static std::mutex g_MenuMutex;

// Initialize menu items
void InitializeMenuItems() {
    g_MenuItems.clear();

    // MAIN TAB
    g_MenuItems.push_back({"God Mode", &g_Settings.godMode, nullptr, 0, 0, false, TAB_MAIN, "Invincibility"});
    g_MenuItems.push_back({"Infinite Health", &g_Settings.infiniteHealth, nullptr, 0, 0, false, TAB_MAIN, "Never die"});
    g_MenuItems.push_back({"Anti-Kick", &g_Settings.antiKick, nullptr, 0, 0, false, TAB_MAIN, "Prevent kicks"});
    g_MenuItems.push_back({"Anti-Ban", &g_Settings.antiBan, nullptr, 0, 0, false, TAB_MAIN, "Prevent bans"});
    g_MenuItems.push_back({"Force Owner", &g_Settings.forceOwner, nullptr, 0, 0, false, TAB_MAIN, "Spoof owner tag"});
    g_MenuItems.push_back({"Force Staff", &g_Settings.forceStaff, nullptr, 0, 0, false, TAB_MAIN, "Spoof staff tag"});
    g_MenuItems.push_back({"Spoof Name", &g_Settings.spoofName, nullptr, 0, 0, false, TAB_MAIN, "Fake name"});

    // MOVEMENT TAB
    g_MenuItems.push_back({"Fly Mode", &g_Settings.flyMode, nullptr, 0, 0, false, TAB_MOVEMENT, "Fly anywhere (Grip+Trigger)"});
    g_MenuItems.push_back({"NoClip", &g_Settings.noclipMode, nullptr, 0, 0, false, TAB_MOVEMENT, "Walk through walls"});
    g_MenuItems.push_back({"Speed Hack", &g_Settings.speedHack, nullptr, 0, 0, false, TAB_MOVEMENT, "Move faster"});
    g_MenuItems.push_back({"Speed Mult", nullptr, &g_Settings.speedMultiplier, 1.0f, 10.0f, true, TAB_MOVEMENT, "Speed multiplier"});
    g_MenuItems.push_back({"Jump Mult", nullptr, &g_Settings.jumpMultiplier, 1.0f, 10.0f, true, TAB_MOVEMENT, "Jump height multiplier"});
    g_MenuItems.push_back({"Infinite Jump", &g_Settings.infiniteJump, nullptr, 0, 0, false, TAB_MOVEMENT, "Jump in air"});
    g_MenuItems.push_back({"Super Jump", &g_Settings.superJump, nullptr, 0, 0, false, TAB_MOVEMENT, "High jumps"});
    g_MenuItems.push_back({"Jump Height", nullptr, &g_Settings.jumpHeight, 5.0f, 50.0f, true, TAB_MOVEMENT, "Jump force"});
    g_MenuItems.push_back({"Auto Climb", &g_Settings.autoClimb, nullptr, 0, 0, false, TAB_MOVEMENT, "Climb anything"});
    g_MenuItems.push_back({"No Fall Damage", &g_Settings.noFallDamage, nullptr, 0, 0, false, TAB_MOVEMENT, "Safe falls"});
    g_MenuItems.push_back({"Fly Speed", nullptr, &g_Settings.flySpeed, 1.0f, 50.0f, true, TAB_MOVEMENT, "Flight speed"});

    // COMBAT TAB
    g_MenuItems.push_back({"Infinite Ammo", &g_Settings.infiniteAmmo, nullptr, 0, 0, false, TAB_COMBAT, "Never reload"});
    g_MenuItems.push_back({"Rapid Fire", &g_Settings.rapidFire, nullptr, 0, 0, false, TAB_COMBAT, "Full auto"});
    g_MenuItems.push_back({"Fire Rate", nullptr, &g_Settings.fireRateMultiplier, 1.0f, 100.0f, true, TAB_COMBAT, "Shots per second"});
    g_MenuItems.push_back({"No Recoil", &g_Settings.noRecoil, nullptr, 0, 0, false, TAB_COMBAT, "Zero recoil"});
    g_MenuItems.push_back({"No Spread", &g_Settings.noSpread, nullptr, 0, 0, false, TAB_COMBAT, "Perfect accuracy"});
    g_MenuItems.push_back({"Range Mult", nullptr, &g_Settings.rangeMultiplier, 1.0f, 1000.0f, true, TAB_COMBAT, "Weapon range"});
    g_MenuItems.push_back({"One Hit Kill", &g_Settings.oneHitKill, nullptr, 0, 0, false, TAB_COMBAT, "Instant kills"});
    g_MenuItems.push_back({"Auto Aim", &g_Settings.autoAim, nullptr, 0, 0, false, TAB_COMBAT, "Lock on targets"});
    g_MenuItems.push_back({"Aimbot FOV", nullptr, &g_Settings.aimbotFOV, 10.0f, 180.0f, true, TAB_COMBAT, "Aim assist range"});
    g_MenuItems.push_back({"Silent Aim", &g_Settings.silentAim, nullptr, 0, 0, false, TAB_COMBAT, "Server-side aim"});
    g_MenuItems.push_back({"Shoot Walls", &g_Settings.shootThroughWalls, nullptr, 0, 0, false, TAB_COMBAT, "Penetrate walls"});

    // VISUALS TAB
    g_MenuItems.push_back({"Player ESP", &g_Settings.playerESP, nullptr, 0, 0, false, TAB_VISUALS, "See players"});
    g_MenuItems.push_back({"Enemy ESP", &g_Settings.enemyESP, nullptr, 0, 0, false, TAB_VISUALS, "See enemies"});
    g_MenuItems.push_back({"Item ESP", &g_Settings.itemESP, nullptr, 0, 0, false, TAB_VISUALS, "See items"});
    g_MenuItems.push_back({"Show Names", &g_Settings.showNames, nullptr, 0, 0, false, TAB_VISUALS, "Display names"});
    g_MenuItems.push_back({"Show Distance", &g_Settings.showDistance, nullptr, 0, 0, false, TAB_VISUALS, "Show distance"});
    g_MenuItems.push_back({"Show Health", &g_Settings.showHealth, nullptr, 0, 0, false, TAB_VISUALS, "Health bars"});
    g_MenuItems.push_back({"Show Weapon", &g_Settings.showWeapon, nullptr, 0, 0, false, TAB_VISUALS, "Current weapon"});
    g_MenuItems.push_back({"Chams", &g_Settings.chams, nullptr, 0, 0, false, TAB_VISUALS, "Wallhack colors"});
    g_MenuItems.push_back({"Wireframe", &g_Settings.wireframe, nullptr, 0, 0, false, TAB_VISUALS, "Wireframe mode"});
    g_MenuItems.push_back({"ESP Distance", nullptr, &g_Settings.espDistance, 50.0f, 1000.0f, true, TAB_VISUALS, "Max ESP range"});

    // ENEMIES TAB
    g_MenuItems.push_back({"Disable Lurkers", &g_Settings.disableLurkers, nullptr, 0, 0, false, TAB_ENEMIES, "Remove Lurkers"});
    g_MenuItems.push_back({"Disable Tiho", &g_Settings.disableTiho, nullptr, 0, 0, false, TAB_ENEMIES, "Remove Tiho"});
    g_MenuItems.push_back({"Disable Mimic", &g_Settings.disableMimicTutor, nullptr, 0, 0, false, TAB_ENEMIES, "Remove MimicTutor"});
    g_MenuItems.push_back({"Disable Jesus", &g_Settings.disableJesusBaby, nullptr, 0, 0, false, TAB_ENEMIES, "Remove JesusBaby"});
    g_MenuItems.push_back({"Freeze Enemies", &g_Settings.freezeEnemies, nullptr, 0, 0, false, TAB_ENEMIES, "Stop all AI"});
    g_MenuItems.push_back({"Ignore Player", &g_Settings.enemiesIgnorePlayer, nullptr, 0, 0, false, TAB_ENEMIES, "Enemies ignore you"});
    g_MenuItems.push_back({"Enemy Speed", nullptr, &g_Settings.enemySpeedMultiplier, 0.0f, 5.0f, true, TAB_ENEMIES, "Enemy speed mult"});

    // NETWORK TAB
    g_MenuItems.push_back({"Player List", &g_Settings.showPlayerList, nullptr, 0, 0, false, TAB_NETWORK, "Show all players"});
    g_MenuItems.push_back({"Owner Tag", &g_Settings.showOwnerTag, nullptr, 0, 0, false, TAB_NETWORK, "Show owner badge"});
    g_MenuItems.push_back({"Staff Tag", &g_Settings.showStaffTag, nullptr, 0, 0, false, TAB_NETWORK, "Show staff badge"});

    // SOUNDBOARD TAB
    g_MenuItems.push_back({"Soundboard", &g_Settings.soundboardEnabled, nullptr, 0, 0, false, TAB_SOUNDBOARD, "Enable soundboard"});
    g_MenuItems.push_back({"Volume", nullptr, &g_Settings.soundboardVolume, 0.0f, 2.0f, true, TAB_SOUNDBOARD, "Sound volume"});
    g_MenuItems.push_back({"Play Sound", nullptr, nullptr, 0, 0, false, TAB_SOUNDBOARD, "A=Play selected | Y=Refresh list"});
    g_MenuItems.push_back({"Refresh List", nullptr, nullptr, 0, 0, false, TAB_SOUNDBOARD, "Rescan /sdcard/KordMod/sounds/"});
    g_MenuItems.push_back({"Custom Sounds", nullptr, nullptr, 0, 0, false, TAB_SOUNDBOARD, "Put MP3/WAV/OGG in /sdcard/KordMod/sounds/"});

    // SETTINGS TAB
    g_MenuItems.push_back({"Hold Y to Open", &g_Settings.holdToOpen, nullptr, 0, 0, false, TAB_SETTINGS, "Hold Y button for menu"});
    g_MenuItems.push_back({"Menu Scale", nullptr, &g_Settings.menuScale, 0.5f, 2.0f, true, TAB_SETTINGS, "UI size"});

    // GAME SYSTEMS TAB
    g_MenuItems.push_back({"Bypass VersionCheck", &g_Settings.bypassVersionCheck, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Skip version check"});
    g_MenuItems.push_back({"Spoof Version", &g_Settings.spoofVersion, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Fake version"});

    g_MenuItems.push_back({"TagGame Control", &g_Settings.tagGameControl, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Tag game mods"});
    g_MenuItems.push_back({"Force Tagger", &g_Settings.forceTagger, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Always be tagger"});
    g_MenuItems.push_back({"Tag Radius Mult", nullptr, &g_Settings.tagRadiusMultiplier, 1.0f, 500.0f, true, TAB_GAMESYSTEMS, "Tag range"});
    g_MenuItems.push_back({"No Mimic", &g_Settings.noMimic, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Disable mimics"});
    g_MenuItems.push_back({"Instant Round End", &g_Settings.instantRoundEnd, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "End rounds fast"});
    g_MenuItems.push_back({"Force Master", &g_Settings.forceMaster, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Control rounds"});
    g_MenuItems.push_back({"Door Always Open", &g_Settings.doorAlwaysOpen, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Auto-open door"});

    g_MenuItems.push_back({"Schizo Control", &g_Settings.schizoControl, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Horror event mods"});
    g_MenuItems.push_back({"Disable Schizo", &g_Settings.disableSchizo, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Stop horror events"});
    g_MenuItems.push_back({"Force Cue", &g_Settings.forceSchizoCue, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Trigger event"});
    g_MenuItems.push_back({"Force Stage", nullptr, &g_Settings.forceSchizoStage, 0.0f, 3.0f, true, TAB_GAMESYSTEMS, "0=Off 1=Faces 2=Stare 3=Charge"});

    g_MenuItems.push_back({"NeverAlone Control", &g_Settings.neverAloneControl, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Auto-match mods"});
    g_MenuItems.push_back({"Disable Auto-Hop", &g_Settings.disableAutoHop, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Stay in room"});
    g_MenuItems.push_back({"Force Stay", &g_Settings.forceStayInRoom, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Never leave room"});

    g_MenuItems.push_back({"Glitches Control", &g_Settings.glitchesControl, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Visual glitch mods"});
    g_MenuItems.push_back({"Spam Glitches", &g_Settings.spamGlitches, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Spam effects"});
    g_MenuItems.push_back({"Force Ghost", &g_Settings.forceGhostSprite, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Spawn ghost"});
    g_MenuItems.push_back({"Force T-Pose", &g_Settings.forceTPose, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Spawn T-pose"});
    g_MenuItems.push_back({"Force Sound", &g_Settings.forceSoundGlitch, nullptr, 0, 0, false, TAB_GAMESYSTEMS, "Spawn sound"});

    // VISUALS+ TAB (ColorGrade)
    g_MenuItems.push_back({"ColorGrade Control", &g_Settings.colorGradeControl, nullptr, 0, 0, false, TAB_VISUALS2, "Post-process mods"});
    g_MenuItems.push_back({"Night Vision", &g_Settings.nightVision, nullptr, 0, 0, false, TAB_VISUALS2, "Green night vision"});
    g_MenuItems.push_back({"Thermal Vision", &g_Settings.thermalVision, nullptr, 0, 0, false, TAB_VISUALS2, "Heat vision"});
    g_MenuItems.push_back({"Custom ColorGrade", &g_Settings.customColorGrade, nullptr, 0, 0, false, TAB_VISUALS2, "Custom filter"});
    g_MenuItems.push_back({"Exposure", nullptr, &g_Settings.customExposure, -3.0f, 3.0f, true, TAB_VISUALS2, "Brightness"});
    g_MenuItems.push_back({"Contrast", nullptr, &g_Settings.customContrast, 0.0f, 2.0f, true, TAB_VISUALS2, "Contrast"});
    g_MenuItems.push_back({"Saturation", nullptr, &g_Settings.customSaturation, 0.0f, 2.0f, true, TAB_VISUALS2, "Color intensity"});

    // AUDIO TAB (VoiceMouth, HandStep)
    g_MenuItems.push_back({"VoiceMouth Control", &g_Settings.voiceMouthControl, nullptr, 0, 0, false, TAB_AUDIO, "Mouth anim mods"});
    g_MenuItems.push_back({"Mute All Voices", &g_Settings.muteAllVoices, nullptr, 0, 0, false, TAB_AUDIO, "Silence everyone"});
    g_MenuItems.push_back({"Fake Mouth", &g_Settings.fakeMouthMovement, nullptr, 0, 0, false, TAB_AUDIO, "Animate mouths"});

    g_MenuItems.push_back({"HandStep Control", &g_Settings.handStepControl, nullptr, 0, 0, false, TAB_AUDIO, "Footstep mods"});
    g_MenuItems.push_back({"Silent Steps", &g_Settings.silentSteps, nullptr, 0, 0, false, TAB_AUDIO, "No step sounds"});
    g_MenuItems.push_back({"Step Volume", nullptr, &g_Settings.stepVolumeMultiplier, 0.0f, 5.0f, true, TAB_AUDIO, "Footstep volume"});
}

// Toggle menu
void Toggle() {
    g_Settings.menuOpen = !g_Settings.menuOpen;
    LOGI("Mod menu %s", g_Settings.menuOpen ? "opened" : "closed");
}

// Update menu input (called every frame)
void Update() {
    if (!g_MenuInitialized) {
        InitializeMenuItems();
        g_MenuInitialized = true;
    }

    // Check Y button (JoystickButton3) for menu toggle
    bool yPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton3);
    bool yHeld = Input::GetKey(KordOffsets::KeyCode::KeyCode_JoystickButton3);

    // Also check VR grip buttons for menu
    bool leftGrip = VRInput::GetButton(KordOffsets::VRInput::Button_LHandTrigger);
    bool rightGrip = VRInput::GetButton(KordOffsets::VRInput::Button_RHandTrigger);
    bool leftTrigger = VRInput::GetButton(KordOffsets::VRInput::Button_LIndexTrigger);
    bool rightTrigger = VRInput::GetButton(KordOffsets::VRInput::Button_RIndexTrigger);

    // Menu toggle: Hold Y button OR Grip+Trigger on both hands
    if (g_Settings.holdToOpen) {
        if (yHeld) {
            g_YButtonHoldTime += Time::get_deltaTime();
            if (g_YButtonHoldTime > 0.3f && !g_Settings.menuOpen) {
                g_Settings.menuOpen = true;
                g_HoldYButton = true;
            }
        } else {
            g_YButtonHoldTime = 0.0f;
            if (g_HoldYButton) {
                g_Settings.menuOpen = false;
                g_HoldYButton = false;
            }
        }
    } else {
        if (yPressed) {
            Toggle();
        }
    }

    // Alternative: Double grip + trigger (VR native)
    static bool prevGripTrigger = false;
    bool currGripTrigger = leftGrip && rightGrip && leftTrigger && rightTrigger;
    if (currGripTrigger && !prevGripTrigger) {
        Toggle();
    }
    prevGripTrigger = currGripTrigger;

    // Menu navigation when open
    if (g_Settings.menuOpen) {
        HandleMenuInput();
    }

    // Animate menu alpha
    float targetAlpha = g_Settings.menuOpen ? 1.0f : 0.0f;
    g_MenuAlpha += (targetAlpha - g_MenuAlpha) * 10.0f * Time::get_deltaTime();
}

// Handle menu input
void HandleMenuInput() {
    // Tab navigation (Left/Right on DPad or thumbstick)
    bool leftPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton12) || // DPad Left
                       VRInput::GetAxis2D(0).x < -0.5f; // Left stick left
    bool rightPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton13) || // DPad Right
                        VRInput::GetAxis2D(0).x > 0.5f; // Left stick right
    bool upPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton10) || // DPad Up
                     VRInput::GetAxis2D(0).y > 0.5f; // Left stick up
    bool downPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton11) || // DPad Down
                       VRInput::GetAxis2D(0).y < -0.5f; // Left stick down
    bool aPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton0); // A button
    bool bPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton1); // B button

    if (leftPressed) {
        g_CurrentTab = (g_CurrentTab - 1 + TAB_COUNT) % TAB_COUNT;
        g_SelectedItem = 0;
    }
    if (rightPressed) {
        g_CurrentTab = (g_CurrentTab + 1) % TAB_COUNT;
        g_SelectedItem = 0;
    }

    // Count items in current tab
    int tabItemCount = 0;
    std::vector<int> tabIndices;
    for (size_t i = 0; i < g_MenuItems.size(); i++) {
        if (g_MenuItems[i].tab == g_CurrentTab) {
            tabIndices.push_back(i);
            tabItemCount++;
        }
    }

    if (upPressed && tabItemCount > 0) {
        g_SelectedItem = (g_SelectedItem - 1 + tabItemCount) % tabItemCount;
    }
    if (downPressed && tabItemCount > 0) {
        g_SelectedItem = (g_SelectedItem + 1) % tabItemCount;
    }

    // Toggle/change selected item
    if (aPressed && tabItemCount > 0) {
        int itemIndex = tabIndices[g_SelectedItem];
        MenuItem& item = g_MenuItems[itemIndex];

        if (item.isFloat && item.floatSetting) {
            // Increase float value
            *item.floatSetting += (item.maxVal - item.minVal) * 0.1f;
            if (*item.floatSetting > item.maxVal) *item.floatSetting = item.maxVal;
        } else if (item.setting) {
            // Toggle bool
            *item.setting = !*item.setting;
            LOGI("%s: %s", item.name, *item.setting ? "ON" : "OFF");
        } else if (g_CurrentTab == TAB_SOUNDBOARD) {
            // Soundboard actions on A press
            const char* name = item.name;
            if (strcmp(name, "Play Sound") == 0) {
                Soundboard::PlaySelectedSound();
            } else if (strcmp(name, "Refresh List") == 0) {
                Soundboard::RefreshSounds();
            }
        }
    }

    if (bPressed && tabItemCount > 0) {
        int itemIndex = tabIndices[g_SelectedItem];
        MenuItem& item = g_MenuItems[itemIndex];

        if (item.isFloat && item.floatSetting) {
            // Decrease float value
            *item.floatSetting -= (item.maxVal - item.minVal) * 0.1f;
            if (*item.floatSetting < item.minVal) *item.floatSetting = item.minVal;
        }
    }

    // Y button in soundboard tab = refresh
    bool yPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton3);
    if (yPressed && g_CurrentTab == TAB_SOUNDBOARD) {
        Soundboard::RefreshSounds();
    }
}

// Render menu (called from Unity OnGUI or custom render)
void Render() {
    if (g_MenuAlpha <= 0.01f) return;

    // This would render using Unity's GUI system
    // For now, log menu state
    static float lastLogTime = 0;
    if (Time::get_time() - lastLogTime > 5.0f) {
        LOGI("Menu: Tab=%s, Alpha=%.2f, Items=%zu", TAB_NAMES[g_CurrentTab], g_MenuAlpha, g_MenuItems.size());
        lastLogTime = Time::get_time();
    }
}

// Get menu state
bool IsOpen() {
    return g_Settings.menuOpen;
}

int GetCurrentTab() {
    return g_CurrentTab;
}

float GetMenuAlpha() {
    return g_MenuAlpha;
}

} // namespace ModMenu