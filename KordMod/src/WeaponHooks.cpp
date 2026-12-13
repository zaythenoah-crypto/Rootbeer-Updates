#include "WeaponHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "Utils.h"

#include <cmath>

#define LOG_TAG "KordMod_WeaponHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace WeaponHooks {

// Original function pointers
using GunShock_Update_t = void(*)(GunShock*);
using GunShock_Pressed_t = bool(*)(GunShock*);
using GunShock_Fire_t = void(*)(GunShock*);
using GunShock_Along_t = bool(*)(GunShock*, Vector3, Vector3, Vector3, float*);
using GunShock_Message_t = const char*(*)(const char*, int, int, const char*);
using GunShock_Heard_t = void(*)(GunShock*, const char*);
using GunShock_Run_t = void*(*)(GunShock*, Transform*, void*, double, void*);
using GunShock_Now_t = double(*)(void*);
using GunShock_Dead_t = void(*)(GunShock*, void*);
using GunShock_Respawn_t = void*(*)(GunShock*);
using GunShock_Bang_t = void(*)(GunShock*, Vector3);
using GunShock_Gun_t = GameObject*(*)(GunShock*);
using GunShock_BotGun_t = GameObject*(*)(GunShock*, Transform*);
using GunShock_Beam_t = void(*)(Vector3, Vector3, Vector3);
using GunShock_TickNoise_t = void*(*)();
using GunShock_BangNoise_t = void*(*)();
using GunShock_Awake_t = void(*)(GunShock*);
using GunShock_OnRealtimeModelReplaced_t = void(*)(GunShock*, void*, void*);

static GunShock_Update_t g_Original_Update = nullptr;
static GunShock_Pressed_t g_Original_Pressed = nullptr;
static GunShock_Fire_t g_Original_Fire = nullptr;
static GunShock_Along_t g_Original_Along = nullptr;
static GunShock_Message_t g_Original_Message = nullptr;
static GunShock_Heard_t g_Original_Heard = nullptr;
static GunShock_Run_t g_Original_Run = nullptr;
static GunShock_Now_t g_Original_Now = nullptr;
static GunShock_Dead_t g_Original_Dead = nullptr;
static GunShock_Respawn_t g_Original_Respawn = nullptr;
static GunShock_Bang_t g_Original_Bang = nullptr;
static GunShock_Gun_t g_Original_Gun = nullptr;
static GunShock_BotGun_t g_Original_BotGun = nullptr;
static GunShock_Beam_t g_Original_Beam = nullptr;
static GunShock_TickNoise_t g_Original_TickNoise = nullptr;
static GunShock_BangNoise_t g_Original_BangNoise = nullptr;
static GunShock_Awake_t g_Original_Awake = nullptr;
static GunShock_OnRealtimeModelReplaced_t g_Original_OnRealtimeModelReplaced = nullptr;

// State
static float g_LastFireTime = 0.0f;
static int g_ShotsFired = 0;

// Hook: GunShock::Awake - initialize gun settings
void HK_GunShock_Awake(GunShock* self) {
    if (g_Original_Awake) g_Original_Awake(self);

    // Apply mod settings to gun
    if (g_Settings.infiniteAmmo) {
        // GunShock doesn't have ammo count in dump, but we can modify fire behavior
    }

    if (g_Settings.rangeMultiplier != 1.0f) {
        self->range *= g_Settings.rangeMultiplier;
        self->aimRadius *= g_Settings.rangeMultiplier;
    }

    if (g_Settings.noRecoil) {
        self->deadShake = 0.0f;
    }

    // Modify flash for visual feedback
    if (g_Settings.oneHitKill) {
        self->flashIntensity = 10.0f;
        self->flashRange = 100.0f;
    }
}

// Hook: GunShock::OnRealtimeModelReplaced
void HK_GunShock_OnRealtimeModelReplaced(GunShock* self, void* previous, void* current) {
    if (g_Original_OnRealtimeModelReplaced) g_Original_OnRealtimeModelReplaced(self, previous, current);

    // Reapply settings when model changes
    if (g_Settings.rangeMultiplier != 1.0f) {
        self->range *= g_Settings.rangeMultiplier;
        self->aimRadius *= g_Settings.rangeMultiplier;
    }
}

// Hook: GunShock::Update
void HK_GunShock_Update(GunShock* self) {
    if (g_Original_Update) g_Original_Update(self);

    // Auto-fire / rapid fire logic
    if (g_Settings.rapidFire && self->gun) {
        float currentTime = Time::get_time();
        float fireInterval = 1.0f / (g_Settings.fireRateMultiplier * 10.0f); // Base 10 RPS

        // Check if trigger held
        bool triggerHeld = VRInput::GetButton(KordOffsets::VRInput::Button_RIndexTrigger) ||
                          VRInput::GetButton(KordOffsets::VRInput::Button_LIndexTrigger) ||
                          Input::GetKey(KordOffsets::KeyCode::KeyCode_JoystickButton0); // A button

        if (triggerHeld && (currentTime - g_LastFireTime) >= fireInterval) {
            // Call Fire directly
            if (g_Original_Fire) g_Original_Fire(self);
            g_LastFireTime = currentTime;
            g_ShotsFired++;
        }
    }
}

// Hook: GunShock::Pressed - modify trigger detection
bool HK_GunShock_Pressed(GunShock* self) {
    // Allow fire on trigger press for rapid fire
    if (g_Settings.rapidFire) {
        bool triggerPressed = VRInput::GetButton(KordOffsets::VRInput::Button_RIndexTrigger) ||
                             VRInput::GetButton(KordOffsets::VRInput::Button_LIndexTrigger);
        if (triggerPressed) return true;
    }

    if (g_Original_Pressed) return g_Original_Pressed(self);
    return false;
}

// Hook: GunShock::Fire - modify fire behavior
void HK_GunShock_Fire(GunShock* self) {
    // Store original values
    float originalRange = self->range;
    float originalAimRadius = self->aimRadius;
    float originalFuse = self->fuse;
    float originalDeadLife = self->deadLife;
    float originalDeadShake = self->deadShake;

    // Apply mods
    if (g_Settings.rangeMultiplier != 1.0f) {
        self->range = originalRange * g_Settings.rangeMultiplier;
        self->aimRadius = originalAimRadius * g_Settings.rangeMultiplier;
    }

    if (g_Settings.noSpread) {
        self->aimRadius = 0.0f; // Perfect accuracy
    }

    if (g_Settings.oneHitKill) {
        self->deadLife = 9999.0f; // Instant kill
        self->deadShake = 0.0f;
    }

    if (g_Settings.infiniteAmmo) {
        self->fuse = 0.0f; // No delay between shots
    }

    // Silent aim / aimbot
    if (g_Settings.autoAim || g_Settings.silentAim) {
        // Find nearest enemy/player
        // This would require access to avatar list
        // For now, just fire normally
    }

    // Call original
    if (g_Original_Fire) g_Original_Fire(self);

    // Restore
    self->range = originalRange;
    self->aimRadius = originalAimRadius;
    self->fuse = originalFuse;
    self->deadLife = originalDeadLife;
    self->deadShake = originalDeadShake;
}

// Hook: GunShock::Along - modify raycast for shooting through walls
bool HK_GunShock_Along(GunShock* self, Vector3 o, Vector3 d, Vector3 head, float* best) {
    if (g_Settings.shootThroughWalls) {
        // Always return true for any target
        if (best) *best = 9999.0f;
        return true;
    }

    if (g_Original_Along) return g_Original_Along(self, o, d, head, best);
    return false;
}

// Hook: GunShock::Message - log kills
const char* HK_GunShock_Message(const char* room, int shooter, int victim, const char* at) {
    const char* msg = nullptr;
    if (g_Original_Message) msg = g_Original_Message(room, shooter, victim, at);

    // Could log kills here
    return msg;
}

// Hook: GunShock::Heard - modify sound detection
void HK_GunShock_Heard(GunShock* self, const char* s) {
    if (g_Original_Heard) g_Original_Heard(self, s);
}

// Hook: GunShock::Run - modify bot behavior
void* HK_GunShock_Run(GunShock* self, Transform* head, void* victim, double end, void* rt) {
    // Could modify bot targeting
    if (g_Original_Run) return g_Original_Run(self, head, victim, end, rt);
    return nullptr;
}

// Hook: GunShock::Now
double HK_GunShock_Now(void* rt) {
    if (g_Original_Now) return g_Original_Now(rt);
    return 0.0;
}

// Hook: GunShock::Dead - prevent death or modify
void HK_GunShock_Dead(GunShock* self, void* victim) {
    // Don't die if god mode
    if (g_Settings.godMode) {
        // Check if victim is local player
        // Would need to compare with local avatar
    }

    if (g_Original_Dead) g_Original_Dead(self, victim);
}

// Hook: GunShock::Respawn - instant respawn
void* HK_GunShock_Respawn(GunShock* self) {
    if (g_Settings.infiniteAmmo) {
        self->respawnDelay = 0.0f;
    }

    if (g_Original_Respawn) return g_Original_Respawn(self);
    return nullptr;
}

// Hook: GunShock::Bang - modify explosion
void HK_GunShock_Bang(GunShock* self, Vector3 at) {
    if (g_Original_Bang) g_Original_Bang(self, at);
}

// Hook: GunShock::Gun - return custom gun
GameObject* HK_GunShock_Gun(GunShock* self) {
    if (g_Original_Gun) return g_Original_Gun(self);
    return nullptr;
}

// Hook: GunShock::BotGun
GameObject* HK_GunShock_BotGun(GunShock* self, Transform* bot) {
    if (g_Original_BotGun) return g_Original_BotGun(self, bot);
    return nullptr;
}

// Hook: GunShock::Beam - visual beam
void HK_GunShock_Beam(Vector3 from, Vector3 to, Vector3 color) {
    // Modify beam color for mod visuals
    Vector3 modColor = color;
    if (g_Settings.oneHitKill) {
        modColor = {1.0f, 0.0f, 0.0f}; // Red for kill
    } else if (g_Settings.infiniteAmmo) {
        modColor = {0.0f, 1.0f, 0.0f}; // Green for infinite
    }

    if (g_Original_Beam) g_Original_Beam(from, to, modColor);
}

// Hook: GunShock::TickNoise
void* HK_GunShock_TickNoise() {
    if (g_Original_TickNoise) return g_Original_TickNoise();
    return nullptr;
}

// Hook: GunShock::BangNoise
void* HK_GunShock_BangNoise() {
    if (g_Original_BangNoise) return g_Original_BangNoise();
    return nullptr;
}

// Install all weapon hooks
void InstallHooks() {
    LOGI("Installing Weapon hooks...");

    HOOK_METHOD(GunShock, Awake, HK_GunShock_Awake, g_Original_Awake);
    HOOK_METHOD(GunShock, OnRealtimeModelReplaced, HK_GunShock_OnRealtimeModelReplaced, g_Original_OnRealtimeModelReplaced);
    HOOK_METHOD(GunShock, Update, HK_GunShock_Update, g_Original_Update);
    HOOK_METHOD(GunShock, Pressed, HK_GunShock_Pressed, g_Original_Pressed);
    HOOK_METHOD(GunShock, Fire, HK_GunShock_Fire, g_Original_Fire);
    HOOK_METHOD(GunShock, Along, HK_GunShock_Along, g_Original_Along);
    HOOK_METHOD(GunShock, Message, HK_GunShock_Message, g_Original_Message);
    HOOK_METHOD(GunShock, Heard, HK_GunShock_Heard, g_Original_Heard);
    HOOK_METHOD(GunShock, Run, HK_GunShock_Run, g_Original_Run);
    HOOK_METHOD(GunShock, Now, HK_GunShock_Now, g_Original_Now);
    HOOK_METHOD(GunShock, Dead, HK_GunShock_Dead, g_Original_Dead);
    HOOK_METHOD(GunShock, Respawn, HK_GunShock_Respawn, g_Original_Respawn);
    HOOK_METHOD(GunShock, Bang, HK_GunShock_Bang, g_Original_Bang);
    HOOK_METHOD(GunShock, Gun, HK_GunShock_Gun, g_Original_Gun);
    HOOK_METHOD(GunShock, BotGun, HK_GunShock_BotGun, g_Original_BotGun);
    HOOK_METHOD(GunShock, Beam, HK_GunShock_Beam, g_Original_Beam);
    HOOK_METHOD(GunShock, TickNoise, HK_GunShock_TickNoise, g_Original_TickNoise);
    HOOK_METHOD(GunShock, BangNoise, HK_GunShock_BangNoise, g_Original_BangNoise);

    LOGI("Weapon hooks installed successfully");
}

} // namespace WeaponHooks