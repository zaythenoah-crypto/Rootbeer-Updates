#include "PlayerListHooks.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "OwnerStaffDetection.h"
#include "Utils.h"

#include <vector>
#include <string>
#include <mutex>

#define LOG_TAG "KordMod_PlayerListHooks"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace PlayerListHooks {

// Original function pointers
using PlayerList_Toggle_t = void(*)();
using PlayerList_Update_t = void(*)(PlayerList*);
using PlayerList_Build_t = bool(*)(PlayerList*);
using PlayerList_Fill_t = void(*)(PlayerList*);
using PlayerList_Quad_t = Transform*(*)(PlayerList*, const char*, Vector3, int);
using PlayerList_Swatch_t = void(*)(PlayerList*, Vector3);

static PlayerList_Toggle_t g_Original_Toggle = nullptr;
static PlayerList_Update_t g_Original_Update = nullptr;
static PlayerList_Build_t g_Original_Build = nullptr;
static PlayerList_Fill_t g_Original_Fill = nullptr;
static PlayerList_Quad_t g_Original_Quad = nullptr;
static PlayerList_Swatch_t g_Original_Swatch = nullptr;

// ESP Data structures
struct ESPPlayerInfo {
    int playerID;
    std::string playerName;
    Vector3 position;
    Vector3 headPosition;
    float distance;
    float health;
    bool isLocal;
    bool isOwner;
    bool isStaff;
    bool isFriend;
    uint32_t color;
    RealtimeAvatar* avatar;
};

static std::vector<ESPPlayerInfo> g_ESPPlayers;
static std::mutex g_ESPMutex;
static RealtimeAvatarManager* g_AvatarManager = nullptr;
static Realtime* g_Realtime = nullptr;

// Hook: PlayerList::Toggle
void HK_PlayerList_Toggle() {
    if (g_Settings.showPlayerList) {
        // Our custom toggle
        g_Settings.menuOpen = !g_Settings.menuOpen;
    } else {
        if (g_Original_Toggle) g_Original_Toggle();
    }
}

// Hook: PlayerList::Update
void HK_PlayerList_Update(PlayerList* self) {
    if (g_Original_Update) g_Original_Update(self);

    // Capture references
    if (!g_Realtime) g_Realtime = self->rt;
    if (!g_AvatarManager) g_AvatarManager = self->avatars;

    // Update ESP player list
    UpdateESPPlayers();
}

// Hook: PlayerList::Build
bool HK_PlayerList_Build(PlayerList* self) {
    if (g_Settings.showPlayerList) {
        // Don't build default UI, we use our own mod menu
        return false;
    }
    if (g_Original_Build) return g_Original_Build(self);
    return false;
}

// Hook: PlayerList::Fill
void HK_PlayerList_Fill(PlayerList* self) {
    if (g_Original_Fill) g_Original_Fill(self);
}

// Hook: PlayerList::Quad
Transform* HK_PlayerList_Quad(PlayerList* self, const char* name, Vector3 color, int queue) {
    if (g_Original_Quad) return g_Original_Quad(self, name, color, queue);
    return nullptr;
}

// Hook: PlayerList::Swatch
void HK_PlayerList_Swatch(PlayerList* self, Vector3 color) {
    if (g_Original_Swatch) g_Original_Swatch(self, color);
}

// Update ESP player list from RealtimeAvatarManager
void UpdateESPPlayers() {
    std::lock_guard<std::mutex> lock(g_ESPMutex);
    g_ESPPlayers.clear();

    if (!g_Realtime || !g_AvatarManager) return;

    // Get avatars dictionary
    // This would need reflection to access the private Dictionary<int, RealtimeAvatar>
    // For now, we'll use a simplified approach

    // Find all RealtimeAvatar objects in scene
    // In practice, we'd hook the avatar manager's internal dictionary
}

// Get ESP players for rendering
const std::vector<ESPPlayerInfo>& GetESPPlayers() {
    return g_ESPPlayers;
}

// Check if player is owner/staff
bool IsPlayerOwner(int playerID) {
    return OwnerStaffDetection::IsOwner(playerID);
}

bool IsPlayerStaff(int playerID) {
    return OwnerStaffDetection::IsStaff(playerID);
}

// Render ESP (called from ModMenu render)
void RenderESP() {
    if (!g_Settings.playerESP && !g_Settings.enemyESP) return;

    std::lock_guard<std::mutex> lock(g_ESPMutex);

    for (const auto& player : g_ESPPlayers) {
        if (player.distance > g_Settings.espDistance) continue;

        // Determine color
        uint32_t color = player.color;
        if (player.isOwner) color = g_Settings.espColorOwner;
        else if (player.isStaff) color = g_Settings.espColorStaff;
        else if (player.isFriend) color = g_Settings.espColorFriend;
        else color = g_Settings.espColorEnemy;

        // Render ESP box/name/distance
        // This would be done via Unity's Graphics or OnGUI
        // For now, log info
        if (g_Settings.showNames) {
            LOGD("ESP: %s [%s%s%s] Dist: %.1f",
                player.playerName.c_str(),
                player.isOwner ? "OWNER " : "",
                player.isStaff ? "STAFF " : "",
                player.isFriend ? "FRIEND " : "",
                player.distance);
        }
    }
}

// Install hooks
void InstallHooks() {
    LOGI("Installing PlayerList/ESP hooks...");

    HOOK_METHOD(PlayerList, Toggle, HK_PlayerList_Toggle, g_Original_Toggle);
    HOOK_METHOD(PlayerList, Update, HK_PlayerList_Update, g_Original_Update);
    HOOK_METHOD(PlayerList, Build, HK_PlayerList_Build, g_Original_Build);
    HOOK_METHOD(PlayerList, Fill, HK_PlayerList_Fill, g_Original_Fill);
    HOOK_METHOD(PlayerList, Quad, HK_PlayerList_Quad, g_Original_Quad);
    HOOK_METHOD(PlayerList, Swatch, HK_PlayerList_Swatch, g_Original_Swatch);

    LOGI("PlayerList/ESP hooks installed successfully");
}

} // namespace PlayerListHooks