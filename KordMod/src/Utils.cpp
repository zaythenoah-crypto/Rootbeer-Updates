#include "Utils.h"
#include "KordMod.h"
#include "KordOffsets.h"

#include <string>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <unistd.h>
#include <sys/mman.h>
#include <link.h>
#include <dlfcn.h>

#define LOG_TAG "KordMod_Utils"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

namespace Utils {

// Find library base address
uintptr_t FindLibraryBase(const char* libraryName) {
    uintptr_t base = 0;

    // Iterate through loaded modules
    struct link_map* map;
    _r_debug* r_debug = nullptr;

    // Get r_debug from dlopen
    void* handle = dlopen(nullptr, RTLD_NOW);
    if (handle) {
        // Try to get link_map
        // This is a simplified approach
    }

    // Alternative: parse /proc/self/maps
    FILE* maps = fopen("/proc/self/maps", "r");
    if (maps) {
        char line[512];
        while (fgets(line, sizeof(line), maps)) {
            if (strstr(line, libraryName) && strstr(line, "r-xp")) {
                // Parse address range
                char* dash = strchr(line, '-');
                if (dash) {
                    *dash = '\0';
                    base = strtoull(line, nullptr, 16);
                    break;
                }
            }
        }
        fclose(maps);
    }

    return base;
}

// String utilities
std::string ToLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

std::string ToUpper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::toupper(c); });
    return result;
}

std::string Trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

bool StartsWith(const std::string& str, const std::string& prefix) {
    return str.rfind(prefix, 0) == 0;
}

bool EndsWith(const std::string& str, const std::string& suffix) {
    if (str.length() < suffix.length()) return false;
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}

bool Contains(const std::string& str, const std::string& substr) {
    return str.find(substr) != std::string::npos;
}

// Math utilities
float Clamp(float value, float min, float max) {
    return value < min ? min : (value > max ? max : value);
}

float Lerp(float a, float b, float t) {
    return a + (b - a) * Clamp(t, 0.0f, 1.0f);
}

Vector3 Lerp(const Vector3& a, const Vector3& b, float t) {
    return Vector3(
        Lerp(a.x, b.x, t),
        Lerp(a.y, b.y, t),
        Lerp(a.z, b.z, t)
    );
}

float Distance(const Vector3& a, const Vector3& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx*dx + dy*dy + dz*dz);
}

float Distance2D(const Vector3& a, const Vector3& b) {
    float dx = a.x - b.x;
    float dz = a.z - b.z;
    return sqrtf(dx*dx + dz*dz);
}

Vector3 Normalize(const Vector3& v) {
    float len = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    if (len > 0.0001f) {
        return Vector3(v.x/len, v.y/len, v.z/len);
    }
    return Vector3(0, 0, 0);
}

Vector3 Cross(const Vector3& a, const Vector3& b) {
    return Vector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

float Dot(const Vector3& a, const Vector3& b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

// Color utilities
uint32_t ColorToUInt32(float r, float g, float b, float a) {
    return (static_cast<uint32_t>(Clamp(a, 0, 1) * 255) << 24) |
           (static_cast<uint32_t>(Clamp(r, 0, 1) * 255) << 16) |
           (static_cast<uint32_t>(Clamp(g, 0, 1) * 255) << 8) |
           static_cast<uint32_t>(Clamp(b, 0, 1) * 255);
}

Vector3 UInt32ToColor(uint32_t color) {
    return Vector3(
        ((color >> 16) & 0xFF) / 255.0f,
        ((color >> 8) & 0xFF) / 255.0f,
        (color & 0xFF) / 255.0f
    );
}

// Memory utilities
void* AllocateExecutableMemory(size_t size) {
    void* ptr = mmap(nullptr, size,
        PROT_READ | PROT_WRITE | PROT_EXEC,
        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (ptr == MAP_FAILED) return nullptr;
    return ptr;
}

void FreeExecutableMemory(void* ptr, size_t size) {
    munmap(ptr, size);
}

bool IsValidPointer(void* ptr) {
    if (!ptr) return false;
    // Check if pointer is in valid memory range
    uintptr_t addr = reinterpret_cast<uintptr_t>(ptr);
    return addr > 0x10000 && addr < 0x7FFFFFFFFFFF;
}

// Pattern scanning (for finding offsets at runtime)
uintptr_t FindPattern(uintptr_t start, size_t size, const char* pattern, const char* mask) {
    // Simple pattern scanner
    // pattern: byte array, mask: 'x' for match, '?' for wildcard
    size_t patternLen = strlen(mask);

    for (uintptr_t i = start; i < start + size - patternLen; i++) {
        bool found = true;
        for (size_t j = 0; j < patternLen; j++) {
            if (mask[j] == 'x' && *reinterpret_cast<uint8_t*>(i + j) != static_cast<uint8_t>(pattern[j])) {
                found = false;
                break;
            }
        }
        if (found) return i;
    }
    return 0;
}

// Hook utilities
void* GetMethodAddress(const char* className, const char* methodName) {
    // Would use il2cpp APIs to find method
    // This is a placeholder
    return nullptr;
}

void* GetFieldAddress(const char* className, const char* fieldName) {
    // Would use il2cpp APIs to find field
    return nullptr;
}

// Logging
void Log(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    __android_log_vprint(ANDROID_LOG_INFO, "KordMod", fmt, args);
    va_end(args);
}

void LogError(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    __android_log_vprint(ANDROID_LOG_ERROR, "KordMod", fmt, args);
    va_end(args);
}

void LogWarn(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    __android_log_vprint(ANDROID_LOG_WARN, "KordMod", fmt, args);
    va_end(args);
}

// Settings file path
std::string GetSettingsPath() {
    return "/sdcard/KordMod/settings.json";
}

// Save settings to file
void SaveSettingsToFile() {
    // Would serialize g_Settings to JSON
    LOGI("Saving settings to %s", GetSettingsPath().c_str());
}

// Load settings from file
void LoadSettingsFromFile() {
    // Would deserialize from JSON
    LOGI("Loading settings from %s", GetSettingsPath().c_str());
}

} // namespace Utils