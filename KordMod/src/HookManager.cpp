#include "HookManager.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "Utils.h"

#include <vector>
#include <mutex>
#include <unordered_map>

#define LOG_TAG "KordMod_HookManager"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)

namespace HookManager {

struct HookInfo {
    void* original;
    void* detour;
    uintptr_t targetRVA;
    bool enabled;
    const char* name;
};

static std::vector<HookInfo> g_Hooks;
static std::mutex g_HooksMutex;
static uintptr_t g_Il2CppBase = 0;
static bool g_Initialized = false;

// MS Hook Function (Substrate style)
extern "C" {
    int MSHookFunction(void* symbol, void* replace, void** result);
    int MSHookFunctionEx(void* symbol, void* replace, void** result);
}

// Initialize hook manager
void Initialize(uintptr_t il2cppBase) {
    g_Il2CppBase = il2cppBase;
    g_Initialized = true;
    LOGI("HookManager initialized with base: 0x%lx", il2cppBase);
}

// Create a hook
bool CreateHook(uintptr_t targetRVA, void* detour, void** original, const char* name) {
    if (!g_Initialized) {
        LOGE("HookManager not initialized!");
        return false;
    }

    uintptr_t targetAddr = g_Il2CppBase + targetRVA;

    // Check if address is valid
    if (targetAddr == 0 || targetAddr == g_Il2CppBase) {
        LOGE("Invalid target address for hook: %s (RVA: 0x%lx)", name, targetRVA);
        return false;
    }

    void* targetFunc = reinterpret_cast<void*>(targetAddr);
    void* origFunc = nullptr;

    // Try MSHookFunction first (Substrate)
    int result = MSHookFunction(targetFunc, detour, &origFunc);
    if (result != 0) {
        // Try MSHookFunctionEx
        result = MSHookFunctionEx(targetFunc, detour, &origFunc);
    }

    if (result == 0 && origFunc) {
        std::lock_guard<std::mutex> lock(g_HooksMutex);
        g_Hooks.push_back({origFunc, detour, targetRVA, true, name});
        LOGI("Hook installed: %s at 0x%lx -> %p", name, targetAddr, detour);
        *original = origFunc;
        return true;
    } else {
        // Fallback: manual inline hook (ARM64)
        if (InstallInlineHook(targetFunc, detour, original)) {
            std::lock_guard<std::mutex> lock(g_HooksMutex);
            g_Hooks.push_back({*original, detour, targetRVA, true, name});
            LOGI("Inline hook installed: %s at 0x%lx -> %p", name, targetAddr, detour);
            return true;
        }
        LOGE("Failed to install hook: %s at 0x%lx", name, targetAddr);
        return false;
    }
}

// ARM64 inline hook installation
bool InstallInlineHook(void* target, void* detour, void** original) {
    // Save original bytes (first 16 bytes for ARM64)
    uint8_t* targetPtr = reinterpret_cast<uint8_t*>(target);
    uint8_t* detourPtr = reinterpret_cast<uint8_t*>(detour);

    // Allocate trampoline
    size_t trampolineSize = 32;
    void* trampoline = mmap(nullptr, trampolineSize,
        PROT_READ | PROT_WRITE | PROT_EXEC,
        MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);

    if (trampoline == MAP_FAILED) {
        LOGE("Failed to allocate trampoline memory");
        return false;
    }

    uint8_t* tramp = reinterpret_cast<uint8_t*>(trampoline);

    // Copy original instructions (assume first 4 instructions = 16 bytes)
    memcpy(tramp, targetPtr, 16);

    // Add jump back to target + 16
    // ARM64: B <offset> (unconditional branch)
    uintptr_t returnAddr = reinterpret_cast<uintptr_t>(targetPtr) + 16;
    uintptr_t trampEnd = reinterpret_cast<uintptr_t>(tramp) + 16;
    int64_t offset = (returnAddr - trampEnd) >> 2;
    uint32_t branchInstr = 0x14000000 | (offset & 0x3FFFFFF);
    *reinterpret_cast<uint32_t*>(tramp + 16) = branchInstr;

    // Make trampoline executable
    mprotect(trampoline, trampolineSize, PROT_READ | PROT_EXEC);

    // Write jump to detour at target
    // ARM64: LDR X17, [PC, #0]; BR X17 (8 bytes) + address (8 bytes)
    // Or use B if within range
    int64_t detourOffset = (reinterpret_cast<uintptr_t>(detourPtr) - reinterpret_cast<uintptr_t>(targetPtr)) >> 2;
    if (detourOffset >= -0x2000000 && detourOffset <= 0x1FFFFFF) {
        // Can use B instruction
        uint32_t branchInstr2 = 0x14000000 | (detourOffset & 0x3FFFFFF);
        *reinterpret_cast<uint32_t*>(targetPtr) = branchInstr2;
        // NOP the rest
        *reinterpret_cast<uint32_t*>(targetPtr + 4) = 0xD503201F; // NOP
        *reinterpret_cast<uint32_t*>(targetPtr + 8) = 0xD503201F; // NOP
        *reinterpret_cast<uint32_t*>(targetPtr + 12) = 0xD503201F; // NOP
    } else {
        // Use LDR + BR (16 bytes)
        *reinterpret_cast<uint32_t*>(targetPtr) = 0x58000051; // LDR X17, [PC, #0]
        *reinterpret_cast<uint32_t*>(targetPtr + 4) = 0xD61F0220; // BR X17
        *reinterpret_cast<uint64_t*>(targetPtr + 8) = reinterpret_cast<uintptr_t>(detourPtr);
    }

    // Flush instruction cache
    __builtin___clear_cache(targetPtr, targetPtr + 16);

    *original = trampoline;
    return true;
}

// Enable/disable hook
bool EnableHook(const char* name, bool enable) {
    std::lock_guard<std::mutex> lock(g_HooksMutex);
    for (auto& hook : g_Hooks) {
        if (strcmp(hook.name, name) == 0) {
            if (hook.enabled != enable) {
                hook.enabled = enable;
                // Re-apply or restore
                uintptr_t targetAddr = g_Il2CppBase + hook.targetRVA;
                if (enable) {
                    // Re-apply detour
                    InstallInlineHook(reinterpret_cast<void*>(targetAddr), hook.detour, const_cast<void**>(&hook.original));
                } else {
                    // Restore original - would need saved original bytes
                    LOGW("Hook disable not fully implemented: %s", name);
                }
            }
            return true;
        }
    }
    return false;
}

// Get hook info
HookInfo* GetHook(const char* name) {
    std::lock_guard<std::mutex> lock(g_HooksMutex);
    for (auto& hook : g_Hooks) {
        if (strcmp(hook.name, name) == 0) {
            return &hook;
        }
    }
    return nullptr;
}

// Cleanup all hooks
void Cleanup() {
    std::lock_guard<std::mutex> lock(g_HooksMutex);
    for (auto& hook : g_Hooks) {
        if (hook.original && hook.original != reinterpret_cast<void*>(g_Il2CppBase + hook.targetRVA)) {
            // Free trampoline
            munmap(hook.original, 32);
        }
    }
    g_Hooks.clear();
    LOGI("HookManager cleanup complete");
}

// Helper macro for creating hooks
#define HOOK_METHOD(className, methodName, detourFunc, originalVar) \
    do { \
        void* orig = nullptr; \
        if (CreateHook(KordOffsets::className::methodName, reinterpret_cast<void*>(detourFunc), &orig, #className "_" #methodName)) { \
            originalVar = reinterpret_cast<decltype(originalVar)>(orig); \
        } else { \
            LOGE("Failed to hook %s::%s", #className, #methodName); \
        } \
    } while(0)

} // namespace HookManager