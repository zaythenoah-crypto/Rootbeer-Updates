#pragma once

#include "KordMod.h"

namespace NetworkHooks {
    void InstallHooks();
    Realtime* GetLocalRealtime();
    RealtimeAvatarManager* GetLocalAvatarManager();
    RealtimeAvatar* GetLocalAvatar();
    bool SendNetworkMessage(const char* messageType, void* data);
    void ForceOwnership(void* realtimeView);
}