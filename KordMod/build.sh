#!/bin/bash
# Local build script for KordVRMod
# Run from KordMod directory: ./build.sh [Release|Debug]

set -e

BUILD_TYPE=${1:-Release}
NDK_VERSION="r26d"

echo "========================================="
echo "KordVRMod Build Script"
echo "Build Type: $BUILD_TYPE"
echo "========================================="

# Check for NDK
if [ -z "$ANDROID_NDK_HOME" ]; then
    # Try common locations
    for path in \
        "/opt/android/ndk/$NDK_VERSION" \
        "$HOME/Android/Sdk/ndk/$NDK_VERSION" \
        "/usr/local/android-ndk/$NDK_VERSION" \
        "$ANDROID_HOME/ndk/$NDK_VERSION"; do
        if [ -d "$path" ]; then
            export ANDROID_NDK_HOME="$path"
            break
        fi
    done
fi

if [ -z "$ANDROID_NDK_HOME" ] || [ ! -d "$ANDROID_NDK_HOME" ]; then
    echo "ERROR: Android NDK not found!"
    echo "Set ANDROID_NDK_HOME or install NDK $NDK_VERSION"
    exit 1
fi

echo "Using NDK: $ANDROID_NDK_HOME"

# Setup paths
export PATH="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin:$PATH"
TOOLCHAIN_FILE="$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake"

if [ ! -f "$TOOLCHAIN_FILE" ]; then
    echo "ERROR: Toolchain file not found at $TOOLCHAIN_FILE"
    exit 1
fi

# Build directory
BUILD_DIR="build-arm64-${BUILD_TYPE,,}"
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure
echo "Configuring CMake..."
cmake .. \
    -G Ninja \
    -DCMAKE_BUILD_TYPE="$BUILD_TYPE" \
    -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE" \
    -DANDROID_ABI=arm64-v8a \
    -DANDROID_PLATFORM=android-29 \
    -DANDROID_STL=c++_shared \
    -DCMAKE_CXX_FLAGS="-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76" \
    -DCMAKE_C_FLAGS="-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76" \
    -DCMAKE_EXE_LINKER_FLAGS="-Wl,--gc-sections -Wl,--strip-all -flto" \
    -DCMAKE_SHARED_LINKER_FLAGS="-Wl,--gc-sections -Wl,--strip-all -flto" \
    -DCMAKE_INSTALL_PREFIX=./install

# Build
echo "Building with Ninja ($(nproc) jobs)..."
ninja -j$(nproc)

# Verify
LIB_PATH=$(find . -name "libil2cpp_mod.so" -type f | head -1)
if [ -z "$LIB_PATH" ]; then
    echo "ERROR: libil2cpp_mod.so not found!"
    exit 1
fi

echo ""
echo "========================================="
echo "BUILD SUCCESSFUL!"
echo "========================================="
echo "Library: $LIB_PATH"
echo "Architecture: $(file $LIB_PATH | grep -o "aarch64\|ARM aarch64" || echo "UNKNOWN")"
echo "Size: $(stat -c%s "$LIB_PATH") bytes"
echo ""

# Strip if Release
if [ "$BUILD_TYPE" = "Release" ]; then
    echo "Stripping library..."
    "$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64/bin/llvm-strip" --strip-unneeded "$LIB_PATH"
    echo "Stripped size: $(stat -c%s "$LIB_PATH") bytes"
fi

# Copy to output
mkdir -p ../output
cp "$LIB_PATH" ../output/libil2cpp_mod.so
echo "Copied to: ../output/libil2cpp_mod.so"

# Show symbols
echo ""
echo "Key exports:"
nm -D "$LIB_PATH" | grep -E "JNI_OnLoad|Java_|HK_|Initialize" | head -20