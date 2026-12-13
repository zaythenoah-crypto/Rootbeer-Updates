#pragma once

#include "KordMod.h"
#include <vector>
#include <string>

namespace Soundboard {

struct SoundEntry {
    std::string name;
    std::string filePath;
    void* audioClip; // Unity AudioClip
    int soundId; // Android SoundPool ID
    float volume;
    bool loop;
    bool isCustom; // True for user MP3/WAV/OGG files
    bool isLoaded;
};

void Initialize();
void PreloadSounds();
void PlaySound(int index);
void PlaySelectedSound();
void StopAllSounds();
void SetVolume(float volume);
void SelectNextSound();
void SelectPrevSound();
void RefreshSounds(); // Rescan /sdcard/KordMod/sounds/

const std::vector<SoundEntry>& GetSounds();
int GetSelectedIndex();
void SetSelectedIndex(int index);
int CountCustomSounds();
int CountBuiltinSounds();
void Update();

} // namespace Soundboard