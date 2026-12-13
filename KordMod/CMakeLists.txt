cmake_minimum_required(VERSION 3.10.2)
project(KordMod LANGUAGES CXX)

# Android NDK settings
set(CMAKE_ANDROID_ARCH_ABI arm64-v8a)
set(CMAKE_ANDROID_NDK_API_LEVEL 29)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build shared library
add_library(KordMod SHARED
    src/KordMod.cpp
    src/HookManager.cpp
    src/PlayerHooks.cpp
    src/WeaponHooks.cpp
    src/EnemyHooks.cpp
    src/PlayerListHooks.cpp
    src/ModMenu.cpp
    src/Soundboard.cpp
    src/OwnerStaffDetection.cpp
    src/NetworkHooks.cpp
    src/GameSystemHooks.cpp
    src/Utils.cpp
)

# Include directories
target_include_directories(KordMod PRIVATE include)

# Link libraries
target_link_libraries(KordMod
    log
    android
    dl
    OpenSLES
)

# Compiler flags for ARM64
target_compile_options(KordMod PRIVATE
    -fPIC
    -O3
    -flto
    -fvisibility=hidden
    -ffunction-sections
    -fdata-sections
    -march=armv8-a
    -mtune=cortex-a76
    -DANDROID
    -D__ANDROID__
    -DKORD_MOD
    -DUNITY_2022_3
)

# Linker flags
target_link_options(KordMod PRIVATE
    -Wl,--gc-sections
    -Wl,--strip-all
    -Wl,-soname,libil2cpp_mod.so
    -llog
    -landroid
    -ldl
)

# Output name
set_target_properties(KordMod PROPERTIES
    OUTPUT_NAME "il2cpp_mod"
    PREFIX "lib"
    SUFFIX ".so"
)