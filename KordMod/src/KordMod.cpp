#include "KordMod.h"
#include "HookManager.h"
#include "PlayerHooks.h"
#include "WeaponHooks.h"
#include "EnemyHooks.h"
#include "PlayerListHooks.h"
#include "ModMenu.h"
#include "Soundboard.h"
#include "OwnerStaffDetection.h"
#include "NetworkHooks.h"
#include "Utils.h"

#include <jni.h>
#include <android/log.h>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <vector>
#include <mutex>

#define LOG_TAG "KordMod"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

// Global state
static bool g_Initialized = false;
static bool g_HooksInstalled = false;
static pthread_mutex_t g_InitMutex = PTHREAD_MUTEX_INITIALIZER;
static JavaVM* g_JavaVM = nullptr;
static jobject g_UnityPlayerActivity = nullptr;

// Il2CPP runtime pointers
static void* g_Il2CppDomain = nullptr;
static void* g_Il2CppAssembly = nullptr;
static void* g_Il2CppImage = nullptr;

// Module base address
static uintptr_t g_Il2CppBase = 0;

// Forward declarations
extern "C" void InstallAllHooks();
extern "C" void InitializeModMenu();
extern "C" void InitializeSoundboard();
extern "C" void InitializeOwnerStaffDetection();
extern "C" void InitializeNetworkHooks();

// JNI_OnLoad - Called when library loads
extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    g_JavaVM = vm;
    JNIEnv* env;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) {
        LOGE("Failed to get JNIEnv");
        return JNI_VERSION_1_6;
    }

    LOGI("KordMod loaded - JNI_OnLoad");
    return JNI_VERSION_1_6;
}

// Constructor attribute - runs on library load
__attribute__((constructor))
void LibraryConstructor() {
    LOGI("KordMod library constructor called");

    // Find libil2cpp.so base address
    Dl_info info;
    if (dladdr((void*)LibraryConstructor, &info)) {
        g_Il2CppBase = reinterpret_cast<uintptr_t>(info.dli_fbase);
        LOGI("libil2cpp.so base: 0x%lx", g_Il2CppBase);
    } else {
        // Fallback: search for it
        g_Il2CppBase = Utils::FindLibraryBase("libil2cpp.so");
        LOGI("Found libil2cpp.so at: 0x%lx", g_Il2CppBase);
    }

    // Wait for il2cpp to be fully initialized
    pthread_t initThread;
    pthread_create(&initThread, nullptr, [](void*) -> void* {
        sleep(3); // Wait for game to initialize

        pthread_mutex_lock(&g_InitMutex);
        if (!g_Initialized) {
            InitializeIl2Cpp();
            InstallAllHooks();
            InitializeModMenu();
            InitializeSoundboard();
            InitializeOwnerStaffDetection();
            InitializeNetworkHooks();
            g_Initialized = true;
            LOGI("KordMod fully initialized with all hooks!");
        }
        pthread_mutex_unlock(&g_InitMutex);
        return nullptr;
    }, nullptr);
    pthread_detach(initThread);
}

void InitializeIl2Cpp() {
    LOGI("Initializing IL2CPP...");

    // Get il2cpp domain
    typedef void* (*il2cpp_domain_get_t)();
    auto il2cpp_domain_get = reinterpret_cast<il2cpp_domain_get_t>(
        dlsym(RTLD_DEFAULT, "il2cpp_domain_get"));
    if (il2cpp_domain_get) {
        g_Il2CppDomain = il2cpp_domain_get();
        LOGI("il2cpp_domain: %p", g_Il2CppDomain);
    }

    // Get assembly
    typedef void* (*il2cpp_domain_assembly_open_t)(void*, const char*);
    auto il2cpp_domain_assembly_open = reinterpret_cast<il2cpp_domain_assembly_open_t>(
        dlsym(RTLD_DEFAULT, "il2cpp_domain_assembly_open"));
    if (il2cpp_domain_assembly_open && g_Il2CppDomain) {
        g_Il2CppAssembly = il2cpp_domain_assembly_open(g_Il2CppDomain, "Assembly-CSharp.dll");
        LOGI("Assembly-CSharp: %p", g_Il2CppAssembly);
    }

    // Get image
    typedef void* (*il2cpp_assembly_get_image_t)(void*);
    auto il2cpp_assembly_get_image = reinterpret_cast<il2cpp_assembly_get_image_t>(
        dlsym(RTLD_DEFAULT, "il2cpp_assembly_get_image"));
    if (il2cpp_assembly_get_image && g_Il2CppAssembly) {
        g_Il2CppImage = il2cpp_assembly_get_image(g_Il2CppAssembly);
        LOGI("Image: %p", g_Il2CppImage);
    }

    // Initialize hook manager
    HookManager::Initialize(g_Il2CppBase);

    LOGI("IL2CPP initialization complete");
}

// Unity player activity callback
extern "C" JNIEXPORT void JNICALL
Java_com_unity3d_player_UnityPlayerActivity_onCreate(JNIEnv* env, jobject activity) {
    g_UnityPlayerActivity = env->NewGlobalRef(activity);
    LOGI("UnityPlayerActivity captured");
}

// Get mod version
extern "C" JNIEXPORT jstring JNICALL
Java_com_kordmod_MainActivity_getModVersion(JNIEnv* env, jobject) {
    return env->NewStringUTF("KordVRMod v2.1.0 - OP Edition");
}

// Toggle mod menu from Java (if needed)
extern "C" JNIEXPORT void JNICALL
Java_com_kordmod_MainActivity_toggleModMenu(JNIEnv* env, jobject) {
    ModMenu::Toggle();
}

// Cleanup on unload
__attribute__((destructor))
void LibraryDestructor() {
    LOGI("KordMod library destructor");
    HookManager::Cleanup();
    if (g_UnityPlayerActivity && g_JavaVM) {
        JNIEnv* env;
        g_JavaVM->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6);
        env->DeleteGlobalRef(g_UnityPlayerActivity);
    }
}