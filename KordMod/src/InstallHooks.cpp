#include "InstallHooks.h"
#include "PlayerHooks.h"
#include "WeaponHooks.h"
#include "EnemyHooks.h"
#include "PlayerListHooks.h"
#include "NetworkHooks.h"
#include "GameSystemHooks.h"
#include "OwnerStaffDetection.h"
#include "ModMenu.h"
#include "Soundboard.h"
#include "HookManager.h"
#include "Utils.h"
#include "KordOffsets.h"

#define LOG_TAG "KordMod_InstallHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace InstallHooks {

void InstallAll() {
    LOGI("========================================");
    LOGI("Installing ALL KordVRMod hooks...");
    LOGI("========================================");

    // Initialize subsystems
    OwnerStaffDetection::Initialize();
    Soundboard::Initialize();
    ModMenu::InitializeMenuItems();

    // Install hook categories
    LOGI("[1/9] Installing Player hooks...");
    PlayerHooks::InstallHooks();

    LOGI("[2/9] Installing Weapon hooks...");
    WeaponHooks::InstallHooks();

    LOGI("[3/9] Installing Enemy AI hooks...");
    EnemyHooks::InstallHooks();

    LOGI("[4/9] Installing PlayerList/ESP hooks...");
    PlayerListHooks::InstallHooks();

    LOGI("[5/9] Installing Network hooks...");
    NetworkHooks::InstallHooks();

    LOGI("[6/9] Installing Game System hooks (VersionCheck, TagGame, Schizo, NeverAlone, Glitches, ColorGrade, VoiceMouth, HandStep)...");
    GameSystemHooks::InstallHooks();

    LOGI("[7/9] Initializing Mod Menu...");
    // Mod menu doesn't need hooks, just initialization

    LOGI("[8/9] Initializing Soundboard...");
    // Soundboard initialized above

    LOGI("[9/9] Finalizing...");

    LOGI("========================================");
    LOGI("ALL HOOKS INSTALLED SUCCESSFULLY!");
    LOGI("KordVRMod v2.1.0 - OP Edition Ready");
    LOGI("========================================");
}

} // namespace InstallHooks