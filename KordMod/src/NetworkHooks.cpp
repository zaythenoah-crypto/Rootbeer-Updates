#include "NetworkHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "OwnerStaffDetection.h"
#include "Utils.h"

#include <unordered_map>
#include <mutex>

#define LOG_TAG "KordMod_NetworkHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace NetworkHooks {

// Original function pointers
// Realtime (Normcore)
using Realtime_Connect_t = void(*)(Realtime*, const char*);
using Realtime_Disconnect_t = void(*)(Realtime*);
using Realtime_Update_t = void(*)(Realtime*);
using Realtime_GetComponent_t = void*(*)(Realtime*, const char*);

// RealtimeAvatarManager
using RealtimeAvatarManager_Awake_t = void(*)(RealtimeAvatarManager*);
using RealtimeAvatarManager_Update_t = void(*)(RealtimeAvatarManager*);

// RealtimeAvatar
using RealtimeAvatar_Awake_t = void(*)(RealtimeAvatar*);
using RealtimeAvatar_Update_t = void(*)(RealtimeAvatar*);

// Network messages
static Realtime_Connect_t g_Original_Realtime_Connect = nullptr;
static Realtime_Disconnect_t g_Original_Realtime_Disconnect = nullptr;
static Realtime_Update_t g_Original_Realtime_Update = nullptr;
static Realtime_GetComponent_t g_Original_Realtime_GetComponent = nullptr;

static RealtimeAvatarManager_Awake_t g_Original_RealtimeAvatarManager_Awake = nullptr;
static RealtimeAvatarManager_Update_t g_Original_RealtimeAvatarManager_Update = nullptr;

static RealtimeAvatar_Awake_t g_Original_RealtimeAvatar_Awake = nullptr;
static RealtimeAvatar_Update_t g_Original_RealtimeAvatar_Update = nullptr;

// State
static Realtime* g_LocalRealtime = nullptr;
static RealtimeAvatarManager* g_LocalAvatarManager = nullptr;
static RealtimeAvatar* g_LocalAvatar = nullptr;

// Hook: Realtime::Connect
void HK_Realtime_Connect(Realtime* self, const char* roomName) {
    LOGI("Realtime::Connect to room: %s", roomName ? roomName : "null");

    g_LocalRealtime = self;

    // Auto-join modifications
    if (g_Settings.forceOwner || g_Settings.forceStaff) {
        // Could modify room name or connection params
    }

    if (g_Original_Realtime_Connect) g_Original_Realtime_Connect(self, roomName);
}

// Hook: Realtime::Disconnect
void HK_Realtime_Disconnect(Realtime* self) {
    LOGI("Realtime::Disconnect");

    // Anti-disconnect
    if (g_Settings.antiKick) {
        // Could prevent disconnect
        // return; // Don't call original
    }

    g_LocalRealtime = nullptr;
    g_LocalAvatarManager = nullptr;
    g_LocalAvatar = nullptr;

    if (g_Original_Realtime_Disconnect) g_Original_Realtime_Disconnect(self);
}

// Hook: Realtime::Update
void HK_Realtime_Update(Realtime* self) {
    if (g_Original_Realtime_Update) g_Original_Realtime_Update(self);

    // Process network events for owner/staff detection
    // This would hook into Normcore's event system
}

// Hook: Realtime::GetComponent
void* HK_Realtime_GetComponent(Realtime* self, const char* typeName) {
    void* component = nullptr;
    if (g_Original_Realtime_GetComponent) component = g_Original_Realtime_GetComponent(self, typeName);

    // Could return modified components
    return component;
}

// Hook: RealtimeAvatarManager::Awake
void HK_RealtimeAvatarManager_Awake(RealtimeAvatarManager* self) {
    LOGI("RealtimeAvatarManager::Awake");

    g_LocalAvatarManager = self;

    if (g_Original_RealtimeAvatarManager_Awake) g_Original_RealtimeAvatarManager_Awake(self);
}

// Hook: RealtimeAvatarManager::Update
void HK_RealtimeAvatarManager_Update(RealtimeAvatarManager* self) {
    if (g_Original_RealtimeAvatarManager_Update) g_Original_RealtimeAvatarManager_Update(self);

    // Track avatar changes for owner/staff detection
    // Would need to access the internal avatars dictionary
}

// Hook: RealtimeAvatar::Awake
void HK_RealtimeAvatar_Awake(RealtimeAvatar* self) {
    LOGI("RealtimeAvatar::Awake - PlayerID: %d, Name: %s, IsLocal: %d, IsOwner: %d",
         self->PlayerID, self->PlayerName ? self->PlayerName : "null",
         self->IsLocal, self->IsOwner);

    if (self->IsLocal) {
        g_LocalAvatar = self;
    }

    // Process for owner/staff detection
    OwnerStaffDetection::ProcessPlayerJoin(self->PlayerID, self->PlayerName);

    if (g_Original_RealtimeAvatar_Awake) g_Original_RealtimeAvatar_Awake(self);
}

// Hook: RealtimeAvatar::Update
void HK_RealtimeAvatar_Update(RealtimeAvatar* self) {
    if (g_Original_RealtimeAvatar_Update) g_Original_RealtimeAvatar_Update(self);

    // Could modify avatar position/rotation for teleport/fly sync
    if (g_Settings.flyMode && self->IsLocal) {
        // Don't sync position to server when flying (desync)
        // Or sync modified position
    }
}

// Get local realtime
Realtime* GetLocalRealtime() {
    return g_LocalRealtime;
}

// Get local avatar manager
RealtimeAvatarManager* GetLocalAvatarManager() {
    return g_LocalAvatarManager;
}

// Get local avatar
RealtimeAvatar* GetLocalAvatar() {
    return g_LocalAvatar;
}

// Send custom network message (for server-sided mods)
bool SendNetworkMessage(const char* messageType, void* data) {
    if (!g_LocalRealtime) return false;

    // Would use Normcore's messaging system
    // Realtime.Instantiate or custom model
    return false;
}

// Force ownership of objects
void ForceOwnership(void* realtimeView) {
    if (!g_LocalRealtime || !realtimeView) return;

    // Would call RealtimeView.RequestOwnership()
}

// Install hooks
void InstallHooks() {
    LOGI("Installing Network hooks...");

    // Realtime hooks (these are in the dump as NetworkBootstrap/NetworkApe)
    // The actual Realtime class methods would be hooked here

    // For now, hook what we can from the dump
    HOOK_METHOD(Realtime, Connect, HK_Realtime_Connect, g_Original_Realtime_Connect);
    HOOK_METHOD(Realtime, Disconnect, HK_Realtime_Disconnect, g_Original_Realtime_Disconnect);
    HOOK_METHOD(Realtime, Update, HK_Realtime_Update, g_Original_Realtime_Update);
    HOOK_METHOD(Realtime, GetComponent, HK_Realtime_GetComponent, g_Original_Realtime_GetComponent);

    HOOK_METHOD(RealtimeAvatarManager, Awake, HK_RealtimeAvatarManager_Awake, g_Original_RealtimeAvatarManager_Awake);
    HOOK_METHOD(RealtimeAvatarManager, Update, HK_RealtimeAvatarManager_Update, g_Original_RealtimeAvatarManager_Update);

    HOOK_METHOD(RealtimeAvatar, Awake, HK_RealtimeAvatar_Awake, g_Original_RealtimeAvatar_Awake);
    HOOK_METHOD(RealtimeAvatar, Update, HK_RealtimeAvatar_Update, g_Original_RealtimeAvatar_Update);

    LOGI("Network hooks installed successfully");
}

} // namespace NetworkHooks