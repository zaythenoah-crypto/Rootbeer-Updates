#include "GameSystemHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "Utils.h"

#define LOG_TAG "KordMod_GameSystemHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace GameSystemHooks {

// ===== VersionCheck Hooks =====
using VersionCheck_Boot_t = void(*)();
using VersionCheck_Start_t = void*(*)(void*); // IEnumerator
using VersionCheck_Compare_t = void(*)(const char*);
using VersionCheck_Show_t = void(*)();

static VersionCheck_Boot_t g_Original_VersionCheck_Boot = nullptr;
static VersionCheck_Start_t g_Original_VersionCheck_Start = nullptr;
static VersionCheck_Compare_t g_Original_VersionCheck_Compare = nullptr;
static VersionCheck_Show_t g_Original_VersionCheck_Show = nullptr;

void HK_VersionCheck_Boot() {
    if (g_Settings.bypassVersionCheck) {
        LOGI("VersionCheck::Boot bypassed");
        return; // Skip version check entirely
    }
    if (g_Original_VersionCheck_Boot) g_Original_VersionCheck_Boot();
}

void* HK_VersionCheck_Start(void* self) {
    if (g_Settings.bypassVersionCheck) {
        LOGI("VersionCheck::Start bypassed");
        return nullptr; // Don't start coroutine
    }
    if (g_Original_VersionCheck_Start) return g_Original_VersionCheck_Start(self);
    return nullptr;
}

void HK_VersionCheck_Compare(const char* min) {
    if (g_Settings.bypassVersionCheck || g_Settings.spoofVersion) {
        // Pretend we're on the latest version
        if (g_Original_VersionCheck_Compare) g_Original_VersionCheck_Compare("999.999.999");
        return;
    }
    if (g_Original_VersionCheck_Compare) g_Original_VersionCheck_Compare(min);
}

void HK_VersionCheck_Show() {
    if (g_Settings.bypassVersionCheck) return;
    if (g_Original_VersionCheck_Show) g_Original_VersionCheck_Show();
}

// ===== NeverAlone Hooks =====
using NeverAlone_Hook_t = void(*)();
using NeverAlone_Loaded_t = void(*)(void*, int);
using NeverAlone_Awake_t = void(*)(void*);
using NeverAlone_Update_t = void(*)(void*);
using NeverAlone_Hop_t = void*(*)(void*);

static NeverAlone_Hook_t g_Original_NeverAlone_Hook = nullptr;
static NeverAlone_Loaded_t g_Original_NeverAlone_Loaded = nullptr;
static NeverAlone_Awake_t g_Original_NeverAlone_Awake = nullptr;
static NeverAlone_Update_t g_Original_NeverAlone_Update = nullptr;
static NeverAlone_Hop_t g_Original_NeverAlone_Hop = nullptr;

void HK_NeverAlone_Hook() {
    if (g_Settings.neverAloneControl && g_Settings.disableAutoHop) {
        LOGI("NeverAlone::Hook - auto-hop disabled");
        return;
    }
    if (g_Original_NeverAlone_Hook) g_Original_NeverAlone_Hook();
}

void HK_NeverAlone_Loaded(void* scene, int mode) {
    if (g_Original_NeverAlone_Loaded) g_Original_NeverAlone_Loaded(scene, mode);
}

void HK_NeverAlone_Awake(void* self) {
    if (g_Original_NeverAlone_Awake) g_Original_NeverAlone_Awake(self);

    if (g_Settings.neverAloneControl) {
        // Modify alone time to be huge
        // Would need to access fields via offset
    }
}

void HK_NeverAlone_Update(void* self) {
    if (g_Settings.neverAloneControl && g_Settings.forceStayInRoom) {
        // Don't hop rooms
        return;
    }
    if (g_Original_NeverAlone_Update) g_Original_NeverAlone_Update(self);
}

void* HK_NeverAlone_Hop(void* self) {
    if (g_Settings.neverAloneControl && g_Settings.disableAutoHop) {
        LOGI("NeverAlone::Hop blocked");
        return nullptr;
    }
    if (g_Original_NeverAlone_Hop) return g_Original_NeverAlone_Hop(self);
    return nullptr;
}

// ===== Schizo Hooks =====
using Schizo_Cue_t = void(*)(void*);
using Schizo_Update_t = void(*)(void*);
using Schizo_Master_t = void(*)(void*);
using Schizo_Run_t = void(*)(void*);
using Schizo_CanStart_t = bool(*)(void*);
using Schizo_Faces_t = void(*)(void*);
using Schizo_Stare_t = void(*)(void*);
using Schizo_Charge_t = bool(*)(void*);
using Schizo_End_t = void(*)(void*);

static Schizo_Cue_t g_Original_Schizo_Cue = nullptr;
static Schizo_Update_t g_Original_Schizo_Update = nullptr;
static Schizo_Master_t g_Original_Schizo_Master = nullptr;
static Schizo_Run_t g_Original_Schizo_Run = nullptr;
static Schizo_CanStart_t g_Original_Schizo_CanStart = nullptr;
static Schizo_Faces_t g_Original_Schizo_Faces = nullptr;
static Schizo_Stare_t g_Original_Schizo_Stare = nullptr;
static Schizo_Charge_t g_Original_Schizo_Charge = nullptr;
static Schizo_End_t g_Original_Schizo_End = nullptr;

void HK_Schizo_Cue(void* self) {
    if (g_Settings.schizoControl && g_Settings.disableSchizo) {
        LOGI("Schizo::Cue blocked");
        return;
    }
    if (g_Settings.schizoControl && g_Settings.forceSchizoCue) {
        LOGI("Schizo::Cue forced");
    }
    if (g_Original_Schizo_Cue) g_Original_Schizo_Cue(self);
}

void HK_Schizo_Update(void* self) {
    if (g_Settings.schizoControl) {
        if (g_Settings.disableSchizo) return;

        // Force specific stage
        if (g_Settings.forceSchizoStage > 0) {
            // Would set stage field via offset
        }

        // Modify every (frequency)
        if (g_Settings.schizoEveryMultiplier != 1.0f) {
            // every *= schizoEveryMultiplier
        }
    }
    if (g_Original_Schizo_Update) g_Original_Schizo_Update(self);
}

void HK_Schizo_Master(void* self) {
    if (g_Original_Schizo_Master) g_Original_Schizo_Master(self);
}

void HK_Schizo_Run(void* self) {
    if (g_Original_Schizo_Run) g_Original_Schizo_Run(self);
}

bool HK_Schizo_CanStart(void* self) {
    if (g_Settings.schizoControl && g_Settings.disableSchizo) {
        return false;
    }
    if (g_Original_Schizo_CanStart) return g_Original_Schizo_CanStart(self);
    return true;
}

void HK_Schizo_Faces(void* self) {
    if (g_Settings.schizoControl && g_Settings.forceSchizoStage == 1) {
        // Force faces stage
    }
    if (g_Original_Schizo_Faces) g_Original_Schizo_Faces(self);
}

void HK_Schizo_Stare(void* self) {
    if (g_Settings.schizoControl && g_Settings.forceSchizoStage == 2) {
        // Force stare stage
    }
    if (g_Original_Schizo_Stare) g_Original_Schizo_Stare(self);
}

bool HK_Schizo_Charge(void* self) {
    if (g_Settings.schizoControl && g_Settings.forceSchizoStage == 3) {
        // Force charge stage
        return true;
    }
    if (g_Original_Schizo_Charge) return g_Original_Schizo_Charge(self);
    return false;
}

void HK_Schizo_End(void* self) {
    if (g_Original_Schizo_End) g_Original_Schizo_End(self);
}

// ===== TagGame Hooks =====
using TagGame_Awake_t = void(*)(void*);
using TagGame_Update_t = void(*)(void*);
using TagGame_IsTagged_t = bool(*)(void*, int);
using TagGame_TryTag_t = void(*)(void*, void*, Vector3, Vector3, int, int);
using TagGame_TrySpawnMimic_t = void(*)(void*, int);
using TagGame_TryLonelyMimic_t = void(*)(void*);
using TagGame_CallHangman_t = void(*)(void*);
using TagGame_ReplaceMe_t = void(*)(void*, Vector3, float, int, bool);
using TagGame_IsMaster_t = bool(*)(void*, int);
using TagGame_RunRound_t = void(*)(void*, int, int);
using TagGame_StartRound_t = void(*)(void*, int);
using TagGame_OpenDoor_t = void(*)(void*);

static TagGame_Awake_t g_Original_TagGame_Awake = nullptr;
static TagGame_Update_t g_Original_TagGame_Update = nullptr;
static TagGame_IsTagged_t g_Original_TagGame_IsTagged = nullptr;
static TagGame_TryTag_t g_Original_TagGame_TryTag = nullptr;
static TagGame_TrySpawnMimic_t g_Original_TagGame_TrySpawnMimic = nullptr;
static TagGame_TryLonelyMimic_t g_Original_TagGame_TryLonelyMimic = nullptr;
static TagGame_CallHangman_t g_Original_TagGame_CallHangman = nullptr;
static TagGame_ReplaceMe_t g_Original_TagGame_ReplaceMe = nullptr;
static TagGame_IsMaster_t g_Original_TagGame_IsMaster = nullptr;
static TagGame_RunRound_t g_Original_TagGame_RunRound = nullptr;
static TagGame_StartRound_t g_Original_TagGame_StartRound = nullptr;
static TagGame_OpenDoor_t g_Original_TagGame_OpenDoor = nullptr;

void HK_TagGame_Awake(void* self) {
    if (g_Original_TagGame_Awake) g_Original_TagGame_Awake(self);

    if (g_Settings.tagGameControl) {
        // Apply settings
        // tagRadius *= tagRadiusMultiplier
        // mimicChance = noMimic ? 0 : mimicChance
    }
}

void HK_TagGame_Update(void* self) {
    if (g_Settings.tagGameControl) {
        if (g_Settings.forceTagger) {
            // Force local player to be tagger
            // Would need to call ReplaceMe or modify model
        }
        if (g_Settings.doorAlwaysOpen) {
            // Call OpenDoor
        }
    }
    if (g_Original_TagGame_Update) g_Original_TagGame_Update(self);
}

bool HK_TagGame_IsTagged(void* self, int clientID) {
    if (g_Settings.tagGameControl && g_Settings.forceTagger) {
        // Local player is never tagged
        // Would need to check if clientID is local
    }
    if (g_Original_TagGame_IsTagged) return g_Original_TagGame_IsTagged(self, clientID);
    return false;
}

void HK_TagGame_TryTag(void* self, void* mine, Vector3 left, Vector3 right, int round, int first) {
    if (g_Settings.tagGameControl) {
        if (g_Settings.tagRadiusMultiplier != 1.0f) {
            // Increase tag radius
        }
    }
    if (g_Original_TagGame_TryTag) g_Original_TagGame_TryTag(self, mine, left, right, round, first);
}

void HK_TagGame_TrySpawnMimic(void* self, int round) {
    if (g_Settings.tagGameControl && g_Settings.noMimic) {
        LOGI("TagGame::TrySpawnMimic blocked");
        return;
    }
    if (g_Original_TagGame_TrySpawnMimic) g_Original_TagGame_TrySpawnMimic(self, round);
}

void HK_TagGame_TryLonelyMimic(void* self) {
    if (g_Settings.tagGameControl && g_Settings.noMimic) {
        return;
    }
    if (g_Original_TagGame_TryLonelyMimic) g_Original_TagGame_TryLonelyMimic(self);
}

void HK_TagGame_CallHangman(void* self) {
    if (g_Original_TagGame_CallHangman) g_Original_TagGame_CallHangman(self);
}

void HK_TagGame_ReplaceMe(void* self, Vector3 spot, float yaw, int color, bool tagged) {
    if (g_Original_TagGame_ReplaceMe) g_Original_TagGame_ReplaceMe(self, spot, yaw, color, tagged);
}

bool HK_TagGame_IsMaster(void* self, int me) {
    if (g_Settings.tagGameControl && g_Settings.forceMaster) {
        return true; // Always master
    }
    if (g_Original_TagGame_IsMaster) return g_Original_TagGame_IsMaster(self, me);
    return false;
}

void HK_TagGame_RunRound(void* self, int phase, int first) {
    if (g_Settings.tagGameControl && g_Settings.instantRoundEnd) {
        // End round immediately
        return;
    }
    if (g_Original_TagGame_RunRound) g_Original_TagGame_RunRound(self, phase, first);
}

void HK_TagGame_StartRound(void* self, int previousFirst) {
    if (g_Original_TagGame_StartRound) g_Original_TagGame_StartRound(self, previousFirst);
}

void HK_TagGame_OpenDoor(void* self) {
    if (g_Original_TagGame_OpenDoor) g_Original_TagGame_OpenDoor(self);
}

// ===== Glitches Hooks =====
using Glitches_Awake_t = void(*)(void*);
using Glitches_Update_t = void(*)(void*);
using Glitches_SpawnGhost_t = void(*)(void*);
using Glitches_SpawnTPose_t = void(*)(void*);
using Glitches_SpawnSound_t = void(*)(void*);
using Glitches_SpawnAvatar_t = void(*)(void*);
using Glitches_SpawnGlitch_t = void(*)(void*);

static Glitches_Awake_t g_Original_Glitches_Awake = nullptr;
static Glitches_Update_t g_Original_Glitches_Update = nullptr;
static Glitches_SpawnGhost_t g_Original_Glitches_SpawnGhost = nullptr;
static Glitches_SpawnTPose_t g_Original_Glitches_SpawnTPose = nullptr;
static Glitches_SpawnSound_t g_Original_Glitches_SpawnSound = nullptr;
static Glitches_SpawnAvatar_t g_Original_Glitches_SpawnAvatar = nullptr;
static Glitches_SpawnGlitch_t g_Original_Glitches_SpawnGlitch = nullptr;

void HK_Glitches_Awake(void* self) {
    if (g_Original_Glitches_Awake) g_Original_Glitches_Awake(self);

    if (g_Settings.glitchesControl) {
        // Modify weights
        // every *= glitchEveryMultiplier
    }
}

void HK_Glitches_Update(void* self) {
    if (g_Settings.glitchesControl) {
        if (g_Settings.spamGlitches) {
            // Spawn glitches every frame
            if (g_Original_Glitches_SpawnGhost) g_Original_Glitches_SpawnGhost(self);
            if (g_Settings.forceTPose && g_Original_Glitches_SpawnTPose) g_Original_Glitches_SpawnTPose(self);
            if (g_Settings.forceSoundGlitch && g_Original_Glitches_SpawnSound) g_Original_Glitches_SpawnSound(self);
            if (g_Settings.forceAvatarGlitch && g_Original_Glitches_SpawnAvatar) g_Original_Glitches_SpawnAvatar(self);
            if (g_Original_Glitches_SpawnGlitch) g_Original_Glitches_SpawnGlitch(self);
        }
    }
    if (g_Original_Glitches_Update) g_Original_Glitches_Update(self);
}

void HK_Glitches_SpawnGhost(void* self) {
    if (g_Settings.glitchesControl && g_Settings.forceGhostSprite) {
        // Force spawn
    }
    if (g_Original_Glitches_SpawnGhost) g_Original_Glitches_SpawnGhost(self);
}

void HK_Glitches_SpawnTPose(void* self) {
    if (g_Original_Glitches_SpawnTPose) g_Original_Glitches_SpawnTPose(self);
}

void HK_Glitches_SpawnSound(void* self) {
    if (g_Original_Glitches_SpawnSound) g_Original_Glitches_SpawnSound(self);
}

void HK_Glitches_SpawnAvatar(void* self) {
    if (g_Original_Glitches_SpawnAvatar) g_Original_Glitches_SpawnAvatar(self);
}

void HK_Glitches_SpawnGlitch(void* self) {
    if (g_Original_Glitches_SpawnGlitch) g_Original_Glitches_SpawnGlitch(self);
}

// ===== ColorGrade Hooks =====
using ColorGrade_Update_t = void(*)(void*);
using ColorGrade_OnRenderImage_t = void(*)(void*, void*, void*); // source, dest
using ColorGrade_Add_t = void(*)(void*); // Look

static ColorGrade_Update_t g_Original_ColorGrade_Update = nullptr;
static ColorGrade_OnRenderImage_t g_Original_ColorGrade_OnRenderImage = nullptr;
static ColorGrade_Add_t g_Original_ColorGrade_Add = nullptr;

void HK_ColorGrade_Update(void* self) {
    if (g_Settings.colorGradeControl) {
        // Apply custom color grade settings
        // Would modify material properties via offsets
        if (g_Settings.nightVision) {
            // exposure = 2.0, saturation = 0, tint = green
        }
        if (g_Settings.thermalVision) {
            // exposure = 1.5, contrast = 2.0, tint = red/orange
        }
        if (g_Settings.customColorGrade) {
            // Apply custom values
        }
    }
    if (g_Original_ColorGrade_Update) g_Original_ColorGrade_Update(self);
}

void HK_ColorGrade_OnRenderImage(void* self, void* source, void* dest) {
    if (g_Original_ColorGrade_OnRenderImage) g_Original_ColorGrade_OnRenderImage(self, source, dest);
}

void HK_ColorGrade_Add(void* look) {
    if (g_Original_ColorGrade_Add) g_Original_ColorGrade_Add(look);
}

// ===== VoiceMouthMove Hooks =====
using VoiceMouthMove_Awake_t = void(*)(void*);
using VoiceMouthMove_Update_t = void(*)(void*);

static VoiceMouthMove_Awake_t g_Original_VoiceMouthMove_Awake = nullptr;
static VoiceMouthMove_Update_t g_Original_VoiceMouthMove_Update = nullptr;

void HK_VoiceMouthMove_Awake(void* self) {
    if (g_Original_VoiceMouthMove_Awake) g_Original_VoiceMouthMove_Awake(self);
}

void HK_VoiceMouthMove_Update(void* self) {
    if (g_Settings.voiceMouthControl) {
        if (g_Settings.muteAllVoices) {
            // Set mouthSize = 0
        }
        if (g_Settings.fakeMouthMovement) {
            // Animate mouth randomly
        }
    }
    if (g_Original_VoiceMouthMove_Update) g_Original_VoiceMouthMove_Update(self);
}

// ===== HandStepSounds Hooks =====
using HandStepSounds_Awake_t = void(*)(void*);
using HandStepSounds_LateUpdate_t = void(*)(void*);
using HandStepSounds_Step_t = void(*)(void*, bool, bool, bool*, float*, void*, void*);
using HandStepSounds_PickClip_t = void*(*)(void*, int);
using HandStepSounds_SurfaceAt_t = int(*)(void*, Vector3, float, int);
using HandStepSounds_MakeSource_t = void*(*)(void*);

static HandStepSounds_Awake_t g_Original_HandStepSounds_Awake = nullptr;
static HandStepSounds_LateUpdate_t g_Original_HandStepSounds_LateUpdate = nullptr;
static HandStepSounds_Step_t g_Original_HandStepSounds_Step = nullptr;
static HandStepSounds_PickClip_t g_Original_HandStepSounds_PickClip = nullptr;
static HandStepSounds_SurfaceAt_t g_Original_HandStepSounds_SurfaceAt = nullptr;
static HandStepSounds_MakeSource_t g_Original_HandStepSounds_MakeSource = nullptr;

void HK_HandStepSounds_Awake(void* self) {
    if (g_Original_HandStepSounds_Awake) g_Original_HandStepSounds_Awake(self);
}

void HK_HandStepSounds_LateUpdate(void* self) {
    if (g_Settings.handStepControl && g_Settings.silentSteps) {
        // Skip step sounds
        return;
    }
    if (g_Original_HandStepSounds_LateUpdate) g_Original_HandStepSounds_LateUpdate(self);
}

void HK_HandStepSounds_Step(void* self, bool leftHand, bool touching, bool* wasTouching, float* readyAt, void* hand, void* source) {
    if (g_Settings.handStepControl && g_Settings.silentSteps) {
        return; // No step sound
    }
    if (g_Original_HandStepSounds_Step) g_Original_HandStepSounds_Step(self, leftHand, touching, wasTouching, readyAt, hand, source);
}

void* HK_HandStepSounds_PickClip(void* self, int surface) {
    if (g_Settings.handStepControl && g_Settings.customStepSounds) {
        // Return custom clip
        return nullptr;
    }
    if (g_Original_HandStepSounds_PickClip) return g_Original_HandStepSounds_PickClip(self, surface);
    return nullptr;
}

int HK_HandStepSounds_SurfaceAt(void* self, Vector3 hand, float radius, int layers) {
    if (g_Original_HandStepSounds_SurfaceAt) return g_Original_HandStepSounds_SurfaceAt(self, hand, radius, layers);
    return -1;
}

void* HK_HandStepSounds_MakeSource(void* hand) {
    if (g_Original_HandStepSounds_MakeSource) return g_Original_HandStepSounds_MakeSource(hand);
    return nullptr;
}

// Install all game system hooks
void InstallHooks() {
    LOGI("Installing Game System hooks...");

    // VersionCheck
    HOOK_METHOD(VersionCheck, Boot, HK_VersionCheck_Boot, g_Original_VersionCheck_Boot);
    HOOK_METHOD(VersionCheck, Start, HK_VersionCheck_Start, g_Original_VersionCheck_Start);
    HOOK_METHOD(VersionCheck, Compare, HK_VersionCheck_Compare, g_Original_VersionCheck_Compare);
    HOOK_METHOD(VersionCheck, Show, HK_VersionCheck_Show, g_Original_VersionCheck_Show);

    // NeverAlone
    HOOK_METHOD(NeverAlone, Hook, HK_NeverAlone_Hook, g_Original_NeverAlone_Hook);
    HOOK_METHOD(NeverAlone, Loaded, HK_NeverAlone_Loaded, g_Original_NeverAlone_Loaded);
    HOOK_METHOD(NeverAlone, Awake, HK_NeverAlone_Awake, g_Original_NeverAlone_Awake);
    HOOK_METHOD(NeverAlone, Update, HK_NeverAlone_Update, g_Original_NeverAlone_Update);
    HOOK_METHOD(NeverAlone, Hop, HK_NeverAlone_Hop, g_Original_NeverAlone_Hop);

    // Schizo
    HOOK_METHOD(Schizo, Cue, HK_Schizo_Cue, g_Original_Schizo_Cue);
    HOOK_METHOD(Schizo, Update, HK_Schizo_Update, g_Original_Schizo_Update);
    HOOK_METHOD(Schizo, Master, HK_Schizo_Master, g_Original_Schizo_Master);
    HOOK_METHOD(Schizo, Run, HK_Schizo_Run, g_Original_Schizo_Run);
    HOOK_METHOD(Schizo, CanStart, HK_Schizo_CanStart, g_Original_Schizo_CanStart);
    HOOK_METHOD(Schizo, Faces, HK_Schizo_Faces, g_Original_Schizo_Faces);
    HOOK_METHOD(Schizo, Stare, HK_Schizo_Stare, g_Original_Schizo_Stare);
    HOOK_METHOD(Schizo, Charge, HK_Schizo_Charge, g_Original_Schizo_Charge);
    HOOK_METHOD(Schizo, End, HK_Schizo_End, g_Original_Schizo_End);

    // TagGame
    HOOK_METHOD(TagGame, Awake, HK_TagGame_Awake, g_Original_TagGame_Awake);
    HOOK_METHOD(TagGame, Update, HK_TagGame_Update, g_Original_TagGame_Update);
    HOOK_METHOD(TagGame, IsTagged, HK_TagGame_IsTagged, g_Original_TagGame_IsTagged);
    HOOK_METHOD(TagGame, TryTag, HK_TagGame_TryTag, g_Original_TagGame_TryTag);
    HOOK_METHOD(TagGame, TrySpawnMimic, HK_TagGame_TrySpawnMimic, g_Original_TagGame_TrySpawnMimic);
    HOOK_METHOD(TagGame, TryLonelyMimic, HK_TagGame_TryLonelyMimic, g_Original_TagGame_TryLonelyMimic);
    HOOK_METHOD(TagGame, CallHangman, HK_TagGame_CallHangman, g_Original_TagGame_CallHangman);
    HOOK_METHOD(TagGame, ReplaceMe, HK_TagGame_ReplaceMe, g_Original_TagGame_ReplaceMe);
    HOOK_METHOD(TagGame, IsMaster, HK_TagGame_IsMaster, g_Original_TagGame_IsMaster);
    HOOK_METHOD(TagGame, RunRound, HK_TagGame_RunRound, g_Original_TagGame_RunRound);
    HOOK_METHOD(TagGame, StartRound, HK_TagGame_StartRound, g_Original_TagGame_StartRound);
    HOOK_METHOD(TagGame, OpenDoor, HK_TagGame_OpenDoor, g_Original_TagGame_OpenDoor);

    // Glitches
    HOOK_METHOD(Glitches, Awake, HK_Glitches_Awake, g_Original_Glitches_Awake);
    HOOK_METHOD(Glitches, Update, HK_Glitches_Update, g_Original_Glitches_Update);
    HOOK_METHOD(Glitches, SpawnGhost, HK_Glitches_SpawnGhost, g_Original_Glitches_SpawnGhost);
    HOOK_METHOD(Glitches, SpawnTPose, HK_Glitches_SpawnTPose, g_Original_Glitches_SpawnTPose);
    HOOK_METHOD(Glitches, SpawnSound, HK_Glitches_SpawnSound, g_Original_Glitches_SpawnSound);
    HOOK_METHOD(Glitches, SpawnAvatar, HK_Glitches_SpawnAvatar, g_Original_Glitches_SpawnAvatar);
    HOOK_METHOD(Glitches, SpawnGlitch, HK_Glitches_SpawnGlitch, g_Original_Glitches_SpawnGlitch);

    // ColorGrade
    HOOK_METHOD(ColorGrade, Update, HK_ColorGrade_Update, g_Original_ColorGrade_Update);
    HOOK_METHOD(ColorGrade, OnRenderImage, HK_ColorGrade_OnRenderImage, g_Original_ColorGrade_OnRenderImage);
    HOOK_METHOD(ColorGrade, Add, HK_ColorGrade_Add, g_Original_ColorGrade_Add);

    // VoiceMouthMove
    HOOK_METHOD(VoiceMouthMove, Awake, HK_VoiceMouthMove_Awake, g_Original_VoiceMouthMove_Awake);
    HOOK_METHOD(VoiceMouthMove, Update, HK_VoiceMouthMove_Update, g_Original_VoiceMouthMove_Update);

    // HandStepSounds
    HOOK_METHOD(HandStepSounds, Awake, HK_HandStepSounds_Awake, g_Original_HandStepSounds_Awake);
    HOOK_METHOD(HandStepSounds, LateUpdate, HK_HandStepSounds_LateUpdate, g_Original_HandStepSounds_LateUpdate);
    HOOK_METHOD(HandStepSounds, Step, HK_HandStepSounds_Step, g_Original_HandStepSounds_Step);
    HOOK_METHOD(HandStepSounds, PickClip, HK_HandStepSounds_PickClip, g_Original_HandStepSounds_PickClip);
    HOOK_METHOD(HandStepSounds, SurfaceAt, HK_HandStepSounds_SurfaceAt, g_Original_HandStepSounds_SurfaceAt);
    HOOK_METHOD(HandStepSounds, MakeSource, HK_HandStepSounds_MakeSource, g_Original_HandStepSounds_MakeSource);

    LOGI("Game System hooks installed successfully");
}

} // namespace GameSystemHooks