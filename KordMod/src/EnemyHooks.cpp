#include "EnemyHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "Utils.h"

#define LOG_TAG "KordMod_EnemyHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace EnemyHooks {

// ===== Lurker Hooks =====
using Lurker_Init_t = void(*)(Lurker*);
using Lurker_FindHead_t = Transform*(*)(Lurker*);
using Lurker_Update_t = void(*)(Lurker*);

static Lurker_Init_t g_Original_Lurker_Init = nullptr;
static Lurker_FindHead_t g_Original_Lurker_FindHead = nullptr;
static Lurker_Update_t g_Original_Lurker_Update = nullptr;

void HK_Lurker_Init(Lurker* self) {
    if (g_Original_Lurker_Init) g_Original_Lurker_Init(self);

    if (g_Settings.disableLurkers) {
        self->enabled = false;
        return;
    }

    if (g_Settings.freezeEnemies) {
        self->enabled = false;
        return;
    }

    if (g_Settings.enemiesIgnorePlayer) {
        self->noticeArea = 0.0f;
        self->chargeSpeed = 0.0f;
        self->fleeSpeed = 0.0f;
    }

    if (g_Settings.enemySpeedMultiplier != 1.0f) {
        self->fleeSpeed *= g_Settings.enemySpeedMultiplier;
        self->chargeSpeed *= g_Settings.enemySpeedMultiplier;
    }

    // Make them less dangerous
    self->catchDistance = 0.1f;
    self->chargeChance = 0.0f;
}

Transform* HK_Lurker_FindHead(Lurker* self) {
    if (g_Original_Lurker_FindHead) return g_Original_Lurker_FindHead(self);
    return nullptr;
}

void HK_Lurker_Update(Lurker* self) {
    if (g_Settings.disableLurkers || g_Settings.freezeEnemies) {
        return; // Skip update
    }

    if (g_Original_Lurker_Update) g_Original_Lurker_Update(self);
}

// ===== Tiho Hooks =====
using Tiho_get_Active_t = bool(*)();
using Tiho_Attack_t = void(*)(Tiho*);
using Tiho_Start_t = void(*)(Tiho*);
using Tiho_OnDestroy_t = void(*)(Tiho*);
using Tiho_Silence_t = void(*)(Tiho*);
using Tiho_Target_t = Vector3(*)(Tiho*);
using Tiho_LateUpdate_t = void(*)(Tiho*);
using Tiho_Run_t = void*(*)(Tiho*);
using Tiho_Mic_t = float(*)(Tiho*);
using Tiho_Show_t = void(*)(Tiho*, bool);
using Tiho_Play_t = void(*)(Tiho*, void*, float);
using Tiho_Red_t = void(*)(Tiho*, bool);

static Tiho_get_Active_t g_Original_Tiho_get_Active = nullptr;
static Tiho_Attack_t g_Original_Tiho_Attack = nullptr;
static Tiho_Start_t g_Original_Tiho_Start = nullptr;
static Tiho_OnDestroy_t g_Original_Tiho_OnDestroy = nullptr;
static Tiho_Silence_t g_Original_Tiho_Silence = nullptr;
static Tiho_Target_t g_Original_Tiho_Target = nullptr;
static Tiho_LateUpdate_t g_Original_Tiho_LateUpdate = nullptr;
static Tiho_Run_t g_Original_Tiho_Run = nullptr;
static Tiho_Mic_t g_Original_Tiho_Mic = nullptr;
static Tiho_Show_t g_Original_Tiho_Show = nullptr;
static Tiho_Play_t g_Original_Tiho_Play = nullptr;
static Tiho_Red_t g_Original_Tiho_Red = nullptr;

bool HK_Tiho_get_Active() {
    if (g_Settings.disableTiho) return false;
    if (g_Original_Tiho_get_Active) return g_Original_Tiho_get_Active();
    return false;
}

void HK_Tiho_Attack(Tiho* settings) {
    if (g_Settings.disableTiho) return;
    if (g_Original_Tiho_Attack) g_Original_Tiho_Attack(settings);
}

void HK_Tiho_Start(Tiho* self) {
    if (g_Original_Tiho_Start) g_Original_Tiho_Start(self);

    if (g_Settings.disableTiho) {
        self->enabled = false;
        return;
    }

    if (g_Settings.freezeEnemies) {
        self->enabled = false;
        return;
    }

    if (g_Settings.enemiesIgnorePlayer) {
        self->distance = 0.0f;
        self->follow = 0.0f;
        self->warnTime = 9999.0f;
        self->listenTime = 0.0f;
        self->goneAfter = 0.0f;
        self->loudness = 0.0f;
    }
}

void HK_Tiho_OnDestroy(Tiho* self) {
    if (g_Original_Tiho_OnDestroy) g_Original_Tiho_OnDestroy(self);
}

void HK_Tiho_Silence(Tiho* self) {
    if (g_Original_Tiho_Silence) g_Original_Tiho_Silence(self);
}

Vector3 HK_Tiho_Target(Tiho* self) {
    if (g_Settings.enemiesIgnorePlayer) {
        // Return far away position
        return Vector3(9999, 9999, 9999);
    }
    if (g_Original_Tiho_Target) return g_Original_Tiho_Target(self);
    return Vector3(0, 0, 0);
}

void HK_Tiho_LateUpdate(Tiho* self) {
    if (g_Settings.disableTiho || g_Settings.freezeEnemies) return;
    if (g_Original_Tiho_LateUpdate) g_Original_Tiho_LateUpdate(self);
}

void* HK_Tiho_Run(Tiho* self) {
    if (g_Settings.disableTiho || g_Settings.freezeEnemies) return nullptr;
    if (g_Original_Tiho_Run) return g_Original_Tiho_Run(self);
    return nullptr;
}

float HK_Tiho_Mic(Tiho* self) {
    if (g_Settings.enemiesIgnorePlayer) return 0.0f; // Silent
    if (g_Original_Tiho_Mic) return g_Original_Tiho_Mic(self);
    return 0.0f;
}

void HK_Tiho_Show(Tiho* self, bool eyesOpen) {
    if (g_Original_Tiho_Show) g_Original_Tiho_Show(self, eyesOpen);
}

void HK_Tiho_Play(Tiho* self, void* clip, float volume) {
    if (g_Settings.enemiesIgnorePlayer) volume = 0.0f;
    if (g_Original_Tiho_Play) g_Original_Tiho_Play(self, clip, volume);
}

void HK_Tiho_Red(Tiho* self, bool on) {
    if (g_Original_Tiho_Red) g_Original_Tiho_Red(self, on);
}

// ===== MimicTutor Hooks =====
using MimicTutor_Awake_t = void(*)(MimicTutor*);
using MimicTutor_Update_t = void(*)(MimicTutor*);
using MimicTutor_Become_t = void(*)(MimicTutor*);

static MimicTutor_Awake_t g_Original_MimicTutor_Awake = nullptr;
static MimicTutor_Update_t g_Original_MimicTutor_Update = nullptr;
static MimicTutor_Become_t g_Original_MimicTutor_Become = nullptr;

void HK_MimicTutor_Awake(MimicTutor* self) {
    if (g_Original_MimicTutor_Awake) g_Original_MimicTutor_Awake(self);

    if (g_Settings.disableMimicTutor) {
        self->enabled = false;
    }
}

void HK_MimicTutor_Update(MimicTutor* self) {
    if (g_Settings.disableMimicTutor || g_Settings.freezeEnemies) return;
    if (g_Original_MimicTutor_Update) g_Original_MimicTutor_Update(self);
}

void HK_MimicTutor_Become(MimicTutor* self) {
    if (g_Settings.disableMimicTutor) return;
    if (g_Original_MimicTutor_Become) g_Original_MimicTutor_Become(self);
}

// ===== JesusBaby Hooks =====
using JesusBaby_Update_t = void(*)(JesusBaby*);

static JesusBaby_Update_t g_Original_JesusBaby_Update = nullptr;

void HK_JesusBaby_Update(JesusBaby* self) {
    if (g_Settings.disableJesusBaby) {
        self->enabled = false;
        return;
    }

    if (g_Settings.freezeEnemies) return;

    if (g_Settings.enemiesIgnorePlayer) {
        self->fleshDistance = Vector2(0, 0);
        self->findOut = 0.0f;
        self->runSpeed = 0.0f;
    }

    if (g_Settings.enemySpeedMultiplier != 1.0f) {
        self->runSpeed *= g_Settings.enemySpeedMultiplier;
    }

    if (g_Original_JesusBaby_Update) g_Original_JesusBaby_Update(self);
}

// ===== FeedPlate Hooks =====
// FeedPlate is used by JesusBaby

// ===== DeathZone Hooks =====
using DeathZone_Die_t = void*(*)(void*); // Coroutine

static DeathZone_Die_t g_Original_DeathZone_Die = nullptr;

void* HK_DeathZone_Die(void* self) {
    if (g_Settings.godMode || g_Settings.noFallDamage) {
        return nullptr; // Don't die
    }
    if (g_Original_DeathZone_Die) return g_Original_DeathZone_Die(self);
    return nullptr;
}

// ===== Install All Enemy Hooks =====
void InstallHooks() {
    LOGI("Installing Enemy hooks...");

    // Lurker
    HOOK_METHOD(Lurker, Init, HK_Lurker_Init, g_Original_Lurker_Init);
    HOOK_METHOD(Lurker, FindHead, HK_Lurker_FindHead, g_Original_Lurker_FindHead);
    HOOK_METHOD(Lurker, Update, HK_Lurker_Update, g_Original_Lurker_Update);

    // Tiho
    HOOK_METHOD(Tiho, get_Active, HK_Tiho_get_Active, g_Original_Tiho_get_Active);
    HOOK_METHOD(Tiho, Attack, HK_Tiho_Attack, g_Original_Tiho_Attack);
    HOOK_METHOD(Tiho, Start, HK_Tiho_Start, g_Original_Tiho_Start);
    HOOK_METHOD(Tiho, OnDestroy, HK_Tiho_OnDestroy, g_Original_Tiho_OnDestroy);
    HOOK_METHOD(Tiho, Silence, HK_Tiho_Silence, g_Original_Tiho_Silence);
    HOOK_METHOD(Tiho, Target, HK_Tiho_Target, g_Original_Tiho_Target);
    HOOK_METHOD(Tiho, LateUpdate, HK_Tiho_LateUpdate, g_Original_Tiho_LateUpdate);
    HOOK_METHOD(Tiho, Run, HK_Tiho_Run, g_Original_Tiho_Run);
    HOOK_METHOD(Tiho, Mic, HK_Tiho_Mic, g_Original_Tiho_Mic);
    HOOK_METHOD(Tiho, Show, HK_Tiho_Show, g_Original_Tiho_Show);
    HOOK_METHOD(Tiho, Play, HK_Tiho_Play, g_Original_Tiho_Play);
    HOOK_METHOD(Tiho, Red, HK_Tiho_Red, g_Original_Tiho_Red);

    // MimicTutor
    HOOK_METHOD(MimicTutor, Awake, HK_MimicTutor_Awake, g_Original_MimicTutor_Awake);
    HOOK_METHOD(MimicTutor, Update, HK_MimicTutor_Update, g_Original_MimicTutor_Update);
    HOOK_METHOD(MimicTutor, Become, HK_MimicTutor_Become, g_Original_MimicTutor_Become);

    // JesusBaby
    HOOK_METHOD(JesusBaby, Update, HK_JesusBaby_Update, g_Original_JesusBaby_Update);

    // DeathZone
    // DeathZone uses coroutine for Die, hooking is different

    LOGI("Enemy hooks installed successfully");
}

} // namespace EnemyHooks