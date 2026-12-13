#include "OwnerStaffDetection.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "Utils.h"

#include <unordered_set>
#include <string>
#include <mutex>

#define LOG_TAG "KordMod_OwnerStaff"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace OwnerStaffDetection {

// Known owner/staff IDs (would be populated from server)
static std::unordered_set<int> g_OwnerIDs;
static std::unordered_set<int> g_StaffIDs;
static std::unordered_set<std::string> g_OwnerNames;
static std::unordered_set<std::string> g_StaffNames;
static std::mutex g_DataMutex;

// Patterns to detect owner/staff
static const char* OWNER_KEYWORDS[] = {
    "owner", "admin", "moderator", "mod", "dev", "developer",
    "staff", "official", "verified", "founder", "creator"
};

static const char* STAFF_KEYWORDS[] = {
    "moderator", "mod", "admin", "staff", "helper", "support",
    "community", "manager", "lead", "senior"
};

static const int NUM_OWNER_KEYWORDS = sizeof(OWNER_KEYWORDS) / sizeof(OWNER_KEYWORDS[0]);
static const int NUM_STAFF_KEYWORDS = sizeof(STAFF_KEYWORDS) / sizeof(STAFF_KEYWORDS[0]);

// Initialize detection
void Initialize() {
    LOGI("OwnerStaffDetection initialized");

    // Add known IDs/names from config or server
    // These would be updated from network packets
}

// Check if player ID is owner
bool IsOwner(int playerID) {
    std::lock_guard<std::mutex> lock(g_DataMutex);
    return g_OwnerIDs.find(playerID) != g_OwnerIDs.end();
}

// Check if player ID is staff
bool IsStaff(int playerID) {
    std::lock_guard<std::mutex> lock(g_DataMutex);
    return g_StaffIDs.find(playerID) != g_StaffIDs.end();
}

// Check by name
bool IsOwnerByName(const char* name) {
    if (!name) return false;
    std::string lowerName = Utils::ToLower(name);

    std::lock_guard<std::mutex> lock(g_DataMutex);
    if (g_OwnerNames.find(lowerName) != g_OwnerNames.end()) return true;

    // Check keywords
    for (int i = 0; i < NUM_OWNER_KEYWORDS; i++) {
        if (lowerName.find(OWNER_KEYWORDS[i]) != std::string::npos) {
            return true;
        }
    }
    return false;
}

bool IsStaffByName(const char* name) {
    if (!name) return false;
    std::string lowerName = Utils::ToLower(name);

    std::lock_guard<std::mutex> lock(g_DataMutex);
    if (g_StaffNames.find(lowerName) != g_StaffNames.end()) return true;

    for (int i = 0; i < NUM_STAFF_KEYWORDS; i++) {
        if (lowerName.find(STAFF_KEYWORDS[i]) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// Add owner ID
void AddOwnerID(int playerID) {
    std::lock_guard<std::mutex> lock(g_DataMutex);
    g_OwnerIDs.insert(playerID);
    LOGI("Added owner ID: %d", playerID);
}

// Add staff ID
void AddStaffID(int playerID) {
    std::lock_guard<std::mutex> lock(g_DataMutex);
    g_StaffIDs.insert(playerID);
    LOGI("Added staff ID: %d", playerID);
}

// Add owner name
void AddOwnerName(const char* name) {
    if (!name) return;
    std::lock_guard<std::mutex> lock(g_DataMutex);
    g_OwnerNames.insert(Utils::ToLower(name));
}

// Add staff name
void AddStaffName(const char* name) {
    if (!name) return;
    std::lock_guard<std::mutex> lock(g_DataMutex);
    g_StaffNames.insert(Utils::ToLower(name));
}

// Process player join - check for owner/staff tags
void ProcessPlayerJoin(int playerID, const char* playerName) {
    if (!playerName) return;

    bool isOwner = IsOwnerByName(playerName);
    bool isStaff = IsStaffByName(playerName);

    if (isOwner) AddOwnerID(playerID);
    if (isStaff) AddStaffID(playerID);

    // Check for special tags in name (like [OWNER], [STAFF], [DEV], etc.)
    std::string name = playerName;
    std::string upperName = Utils::ToUpper(name);

    if (upperName.find("[OWNER]") != std::string::npos ||
        upperName.find("[ADMIN]") != std::string::npos ||
        upperName.find("[DEV]") != std::string::npos ||
        upperName.find("[FOUNDER]") != std::string::npos ||
        upperName.find("[CREATOR]") != std::string::npos) {
        AddOwnerID(playerID);
    }

    if (upperName.find("[STAFF]") != std::string::npos ||
        upperName.find("[MOD]") != std::string::npos ||
        upperName.find("[MODERATOR]") != std::string::npos ||
        upperName.find("[HELPER]") != std::string::npos ||
        upperName.find("[SUPPORT]") != std::string::npos ||
        upperName.find("[COMMUNITY]") != std::string::npos) {
        AddStaffID(playerID);
    }

    // Check for verified badge or special characters
    // Unicode checkmarks, stars, etc.
}

// Get tag string for display
const char* GetPlayerTag(int playerID, const char* playerName) {
    static char tagBuffer[64];

    if (IsOwner(playerID) || IsOwnerByName(playerName)) {
        snprintf(tagBuffer, sizeof(tagBuffer), "[OWNER]");
        return tagBuffer;
    }

    if (IsStaff(playerID) || IsStaffByName(playerName)) {
        snprintf(tagBuffer, sizeof(tagBuffer), "[STAFF]");
        return tagBuffer;
    }

    return "";
}

// Force owner status (spoof)
void ForceOwnerStatus(bool enable) {
    g_Settings.forceOwner = enable;
    if (enable) {
        LOGI("Force owner status enabled");
        // Would need to hook network packets to spoof
    }
}

void ForceStaffStatus(bool enable) {
    g_Settings.forceStaff = enable;
    if (enable) {
        LOGI("Force staff status enabled");
    }
}

// Anti-kick/anti-ban
bool IsProtected(int playerID) {
    return g_Settings.antiKick || g_Settings.antiBan;
}

// Spoof name
const char* GetSpoofedName() {
    if (g_Settings.spoofName) {
        return g_Settings.spoofedName;
    }
    return nullptr;
}

} // namespace OwnerStaffDetection