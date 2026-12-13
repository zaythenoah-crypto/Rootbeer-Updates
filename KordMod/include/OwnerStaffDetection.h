#pragma once

#include "KordMod.h"

namespace OwnerStaffDetection {
    void Initialize();
    bool IsOwner(int playerID);
    bool IsStaff(int playerID);
    bool IsOwnerByName(const char* name);
    bool IsStaffByName(const char* name);
    void AddOwnerID(int playerID);
    void AddStaffID(int playerID);
    void AddOwnerName(const char* name);
    void AddStaffName(const char* name);
    void ProcessPlayerJoin(int playerID, const char* playerName);
    const char* GetPlayerTag(int playerID, const char* playerName);
    void ForceOwnerStatus(bool enable);
    void ForceStaffStatus(bool enable);
    bool IsProtected(int playerID);
    const char* GetSpoofedName();
}