#pragma once

#include "KordMod.h"

namespace ModMenu {
    void InitializeMenuItems();
    void Toggle();
    void Update();
    void Render();
    bool IsOpen();
    int GetCurrentTab();
    float GetMenuAlpha();
}