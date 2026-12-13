#pragma once

#include "KordMod.h"
#include <string>
#include <vector>

namespace Utils {
    uintptr_t FindLibraryBase(const char* libraryName);

    // String utilities
    std::string ToLower(const std::string& str);
    std::string ToUpper(const std::string& str);
    std::string Trim(const std::string& str);
    bool StartsWith(const std::string& str, const std::string& prefix);
    bool EndsWith(const std::string& str, const std::string& suffix);
    bool Contains(const std::string& str, const std::string& substr);

    // Math utilities
    float Clamp(float value, float min, float max);
    float Lerp(float a, float b, float t);
    Vector3 Lerp(const Vector3& a, const Vector3& b, float t);
    float Distance(const Vector3& a, const Vector3& b);
    float Distance2D(const Vector3& a, const Vector3& b);
    Vector3 Normalize(const Vector3& v);
    Vector3 Cross(const Vector3& a, const Vector3& b);
    float Dot(const Vector3& a, const Vector3& b);

    // Color utilities
    uint32_t ColorToUInt32(float r, float g, float b, float a);
    Vector3 UInt32ToColor(uint32_t color);

    // Memory utilities
    void* AllocateExecutableMemory(size_t size);
    void FreeExecutableMemory(void* ptr, size_t size);
    bool IsValidPointer(void* ptr);
    uintptr_t FindPattern(uintptr_t start, size_t size, const char* pattern, const char* mask);

    // Hook utilities
    void* GetMethodAddress(const char* className, const char* methodName);
    void* GetFieldAddress(const char* className, const char* fieldName);

    // Logging
    void Log(const char* fmt, ...);
    void LogError(const char* fmt, ...);
    void LogWarn(const char* fmt, ...);

    // Settings
    std::string GetSettingsPath();
    void SaveSettingsToFile();
    void LoadSettingsFromFile();
}