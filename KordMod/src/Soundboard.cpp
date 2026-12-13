#include "Soundboard.h"
#include "KordMod.h"
#include "KordOffsets.h"
#include "HookManager.h"
#include "Utils.h"

#include <vector>
#include <string>
#include <mutex>
#include <filesystem>
#include <algorithm>
#include <dirent.h>
#include <sys/stat.h>

#define LOG_TAG "KordMod_Soundboard"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

namespace Soundboard {

// Sound entry
struct SoundEntry {
    std::string name;
    std::string filePath; // Full path to MP3/WAV/OGG file
    void* audioClip; // Loaded AudioClip (Unity)
    int soundId; // Android SoundPool ID or MediaPlayer handle
    float volume;
    bool loop;
    bool isCustom; // True for user-added files
    bool isLoaded;
};

// Sound list
static std::vector<SoundEntry> g_Sounds;
static std::string g_SoundsDir = "/sdcard/KordMod/sounds/";
static int g_SelectedSoundIndex = 0;
static float g_LastPlayTime = 0.0f;
static std::mutex g_SoundMutex;

// Unity AudioSource for built-in sounds
static void* g_AudioSource = nullptr;

// Android SoundPool for MP3/WAV/OGG playback
static void* g_SoundPool = nullptr;
static bool g_SoundPoolInitialized = false;

// Supported extensions
static const char* SUPPORTED_EXTS[] = {".mp3", ".wav", ".ogg", ".m4a", ".flac", ".aac"};
static const int NUM_EXTS = sizeof(SUPPORTED_EXTS) / sizeof(SUPPORTED_EXTS[0]);

// Built-in sound names (fallback if no custom files)
static const char* BUILTIN_SOUNDS[] = {
    "Airhorn", "Bruh", "Oof", "Win Sound", "Fail Sound", "Ding",
    "Explosion", "Magic", "Laugh", "Scream", "Applause", "Boo",
    "Tada", "Error", "Notification"
};
static const int NUM_BUILTIN = sizeof(BUILTIN_SOUNDS) / sizeof(BUILTIN_SOUNDS[0]);

// Forward declarations
static bool HasExtension(const std::string& path, const char* ext);
static void LoadSoundFile(const std::string& path, const std::string& name, bool isCustom);
static void InitializeSoundPool();
static void PlaySoundAndroid(int soundId, float volume);

// Initialize soundboard
void Initialize() {
    LOGI("Soundboard initializing...");

    // Create sounds directory
    CreateSoundsDirectory();

    // Scan for custom sounds
    ScanSoundsDirectory();

    // If no custom sounds, add built-in placeholders
    if (g_Sounds.empty()) {
        AddBuiltinPlaceholders();
    }

    // Initialize Android SoundPool for MP3/WAV/OGG
    InitializeSoundPool();

    // Create Unity AudioSource for built-in Resource sounds
    CreateAudioSource();

    LOGI("Soundboard initialized with %zu sounds (%d custom, %d builtin)",
         g_Sounds.size(), CountCustomSounds(), CountBuiltinSounds());
}

// Create sounds directory on SD card
void CreateSoundsDirectory() {
    struct stat st = {0};
    if (stat(g_SoundsDir.c_str(), &st) == -1) {
        mkdir(g_SoundsDir.c_str(), 0755);
        mkdir((g_SoundsDir + "custom/").c_str(), 0755);
        LOGI("Created sounds directory: %s", g_SoundsDir.c_str());
    }
}

// Scan /sdcard/KordMod/sounds/ for MP3/WAV/OGG files
void ScanSoundsDirectory() {
    std::lock_guard<std::mutex> lock(g_SoundMutex);
    g_Sounds.clear();

    DIR* dir = opendir(g_SoundsDir.c_str());
    if (!dir) {
        LOGW("Could not open sounds directory: %s", g_SoundsDir.c_str());
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename == "." || filename == "..") continue;

        std::string fullPath = g_SoundsDir + filename;

        // Check if it's a supported audio file
        for (int i = 0; i < NUM_EXTS; i++) {
            if (HasExtension(filename, SUPPORTED_EXTS[i])) {
                // Use filename without extension as display name
                std::string name = filename.substr(0, filename.find_last_of('.'));
                LoadSoundFile(fullPath, name, true);
                break;
            }
        }
    }
    closedir(dir);

    // Also scan custom subdirectory
    std::string customDir = g_SoundsDir + "custom/";
    dir = opendir(customDir.c_str());
    if (dir) {
        while ((entry = readdir(dir)) != nullptr) {
            std::string filename = entry->d_name;
            if (filename == "." || filename == "..") continue;

            std::string fullPath = customDir + filename;
            for (int i = 0; i < NUM_EXTS; i++) {
                if (HasExtension(filename, SUPPORTED_EXTS[i])) {
                    std::string name = filename.substr(0, filename.find_last_of('.'));
                    LoadSoundFile(fullPath, name, true);
                    break;
                }
            }
        }
        closedir(dir);
    }

    LOGI("Scanned sounds directory: found %zu custom sounds", CountCustomSounds());
}

// Add a sound file to the list
static void LoadSoundFile(const std::string& path, const std::string& name, bool isCustom) {
    SoundEntry sound;
    sound.name = name;
    sound.filePath = path;
    sound.audioClip = nullptr;
    sound.soundId = -1;
    sound.volume = 1.0f;
    sound.loop = false;
    sound.isCustom = isCustom;
    sound.isLoaded = false;
    g_Sounds.push_back(sound);
    LOGD("Added sound: %s (%s)", name.c_str(), path.c_str());
}

// Add built-in placeholder sounds (for Unity Resource loading)
void AddBuiltinPlaceholders() {
    for (int i = 0; i < NUM_BUILTIN; i++) {
        SoundEntry sound;
        sound.name = BUILTIN_SOUNDS[i];
        sound.filePath = "Resources/Sounds/" + std::string(BUILTIN_SOUNDS[i]);
        sound.audioClip = nullptr;
        sound.soundId = -1;
        sound.volume = 1.0f;
        sound.loop = false;
        sound.isCustom = false;
        sound.isLoaded = false;
        g_Sounds.push_back(sound);
    }
    LOGI("Added %d built-in placeholder sounds", NUM_BUILTIN);
}

// Initialize Android SoundPool for MP3/WAV/OGG playback
static void InitializeSoundPool() {
    // This would use JNI to create android.media.SoundPool
    // SoundPool.Builder builder = new SoundPool.Builder().setMaxStreams(16);
    // SoundPool soundPool = builder.build();
    // Then load each file: soundPool.load(filePath, 1)
    // For now, placeholder - actual implementation needs JNI bridge
    LOGI("SoundPool initialization (requires JNI bridge)");
    g_SoundPoolInitialized = true;
}

// Create Unity AudioSource component
void CreateAudioSource() {
    // Would use Unity's AddComponent<AudioSource>() on local player
    LOGI("Creating Unity AudioSource for built-in sounds");
}

// Preload all sounds
void PreloadSounds() {
    std::lock_guard<std::mutex> lock(g_SoundMutex);

    for (auto& sound : g_Sounds) {
        if (sound.isCustom && g_SoundPoolInitialized) {
            // Load into SoundPool via JNI
            // sound.soundId = soundPool.load(sound.filePath, 1);
            sound.isLoaded = true;
            LOGD("Preloaded custom sound: %s", sound.name.c_str());
        } else if (!sound.isCustom) {
            // Load from Unity Resources
            // sound.audioClip = Resources.Load<AudioClip>(sound.filePath);
            sound.isLoaded = true;
            LOGD("Preloaded builtin sound: %s", sound.name.c_str());
        }
    }
}

// Play sound by index
void PlaySound(int index) {
    if (index < 0 || index >= (int)g_Sounds.size()) return;

    std::lock_guard<std::mutex> lock(g_SoundMutex);

    float currentTime = Time::get_time();
    if (currentTime - g_LastPlayTime < 0.05f) return; // Rate limit 20ms
    g_LastPlayTime = currentTime;

    SoundEntry& sound = g_Sounds[index];
    float volume = sound.volume * g_Settings.soundboardVolume;

    if (sound.isCustom) {
        // Play via Android SoundPool/MediaPlayer
        if (sound.isLoaded && sound.soundId >= 0) {
            PlaySoundAndroid(sound.soundId, volume);
            LOGI("Playing custom sound: %s", sound.name.c_str());
        } else {
            LOGE("Custom sound not loaded: %s", sound.name.c_str());
        }
    } else {
        // Play via Unity AudioSource
        if (sound.audioClip && g_AudioSource) {
            // AudioSource.PlayOneShot(sound.audioClip, volume);
            LOGI("Playing builtin sound: %s", sound.name.c_str());
        }
    }
}

// Android SoundPool playback (JNI bridge needed)
static void PlaySoundAndroid(int soundId, float volume) {
    // JNI call: soundPool.play(soundId, volume, volume, 1, 0, 1.0f);
    LOGD("SoundPool.play(%d, %.2f)", soundId, volume);
}

// Play selected sound
void PlaySelectedSound() {
    PlaySound(g_SelectedSoundIndex);
}

// Stop all sounds
void StopAllSounds() {
    if (g_AudioSource) {
        // AudioSource.Stop();
    }
    if (g_SoundPoolInitialized) {
        // soundPool.autoPause();
    }
}

// Set sound volume
void SetVolume(float volume) {
    g_Settings.soundboardVolume = Utils::Clamp(volume, 0.0f, 2.0f);
}

// Select next/prev sound
void SelectNextSound() {
    if (g_Sounds.empty()) return;
    g_SelectedSoundIndex = (g_SelectedSoundIndex + 1) % g_Sounds.size();
    LOGI("Selected: %s", g_Sounds[g_SelectedSoundIndex].name.c_str());
}

void SelectPrevSound() {
    if (g_Sounds.empty()) return;
    g_SelectedSoundIndex = (g_SelectedSoundIndex - 1 + g_Sounds.size()) % g_Sounds.size();
    LOGI("Selected: %s", g_Sounds[g_SelectedSoundIndex].name.c_str());
}

// Get sound list for menu
const std::vector<SoundEntry>& GetSounds() {
    return g_Sounds;
}

int GetSelectedIndex() {
    return g_SelectedSoundIndex;
}

void SetSelectedIndex(int index) {
    if (index >= 0 && index < (int)g_Sounds.size()) {
        g_SelectedSoundIndex = index;
    }
}

int CountCustomSounds() {
    int count = 0;
    for (const auto& s : g_Sounds) if (s.isCustom) count++;
    return count;
}

int CountBuiltinSounds() {
    int count = 0;
    for (const auto& s : g_Sounds) if (!s.isCustom) count++;
    return count;
}

// Refresh sound list (call from menu)
void RefreshSounds() {
    ScanSoundsDirectory();
    PreloadSounds();
}

// Check file extension
static bool HasExtension(const std::string& path, const char* ext) {
    if (path.length() < strlen(ext)) return false;
    std::string fileExt = path.substr(path.length() - strlen(ext));
    std::transform(fileExt.begin(), fileExt.end(), fileExt.begin(), ::tolower);
    return fileExt == ext;
}

// Update (called every frame)
void Update() {
    if (!g_Settings.soundboardEnabled) return;

    // DPad for selection
    bool dpadUp = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton10);
    bool dpadDown = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton11);
    bool dpadLeft = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton12);
    bool dpadRight = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton13);
    bool aPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton0);
    bool yPressed = Input::GetKeyDown(KordOffsets::KeyCode::KeyCode_JoystickButton3); // Refresh

    if (dpadUp) SelectPrevSound();
    if (dpadDown) SelectNextSound();
    if (aPressed) PlaySelectedSound();
    if (yPressed) RefreshSounds(); // Y to refresh sound list
}

} // namespace Soundboard