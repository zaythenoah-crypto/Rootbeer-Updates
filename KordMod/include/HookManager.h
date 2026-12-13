#pragma once

#include <cstdint>

namespace HookManager {
    void Initialize(uintptr_t il2cppBase);
    bool CreateHook(uintptr_t targetRVA, void* detour, void** original, const char* name);
    bool EnableHook(const char* name, bool enable);
    struct HookInfo* GetHook(const char* name);
    void Cleanup();
}