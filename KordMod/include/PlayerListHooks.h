#pragma once

#include "KordMod.h"
#include <vector>

namespace PlayerListHooks {
    void InstallHooks();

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
        void* avatar; // RealtimeAvatar*
    };

    const std::vector<ESPPlayerInfo>& GetESPPlayers();
    void RenderESP();
    bool IsPlayerOwner(int playerID);
    bool IsPlayerStaff(int playerID);
}