@echo off
REM KordVRMod Windows Batch Build Script - Fixed for paths with spaces
REM Run from KordMod directory: build.bat [Release|Debug] [NDK_PATH]

setlocal enabledelayedexpansion

set BUILD_TYPE=%1
if "%BUILD_TYPE%"=="" set BUILD_TYPE=Release

REM Allow NDK path as second argument
set NDK_ARG=%2

echo =========================================
echo KordVRMod Build Script (Windows Batch)
echo Build Type: %BUILD_TYPE%
echo =========================================

REM Find NDK - handle spaces in path by using short names
set NDK_PATH=
if not "%NDK_ARG%"=="" (
    if exist "%NDK_ARG%" (
        for %%I in ("%NDK_ARG%") do set NDK_PATH=%%~sI
        goto :found_ndk
    )
)

for %%p in (
    %LOCALAPPDATA%\Android\Sdk\ndk\26.1.10909125
    %ANDROID_HOME%\ndk\26.1.10909125
    C:\Android\ndk\26.1.10909125
    D:\Android\ndk\26.1.10909125
) do (
    if exist "%%p" (
        for %%I in ("%%p") do set NDK_PATH=%%~sI
        goto :found_ndk
    )
)

:found_ndk
if "%NDK_PATH%"=="" (
    echo ERROR: Android NDK r26 not found!
    echo Download from: https://developer.android.com/ndk/downloads
    echo Or install via Android Studio SDK Manager
    echo Usage: build.bat Release "C:\path\to\ndk\26.1.10909125"
    pause
    exit /b 1
)

echo Using NDK (short path): %NDK_PATH%

REM Convert to short paths for tools to avoid space issues
for %%I in ("%NDK_PATH%\build\cmake\android.toolchain.cmake") do set TOOLCHAIN_FILE=%%~sI
for %%I in ("%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\cmake.exe") do set CMAKE=%%~sI
for %%I in ("%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\ninja.exe") do set NINJA=%%~sI
for %%I in ("%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\llvm-strip.exe") do set STRIP=%%~sI

if not exist "%TOOLCHAIN_FILE%" (
    echo ERROR: Toolchain file not found
    echo Looked for: %TOOLCHAIN_FILE%
    pause
    exit /b 1
)

echo CMake: %CMAKE%
echo Ninja: %NINJA%

REM Build directory
set BUILD_DIR=build-arm64-%BUILD_TYPE%
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

REM Configure - use short paths, no quotes needed for executable path
echo Configuring CMake...
%CMAKE% .. ^
    -G Ninja ^
    -DCMAKE_BUILD_TYPE=%BUILD_TYPE% ^
    -DCMAKE_TOOLCHAIN_FILE="%TOOLCHAIN_FILE%" ^
    -DANDROID_ABI=arm64-v8a ^
    -DANDROID_PLATFORM=android-29 ^
    -DANDROID_STL=c++_shared ^
    -DCMAKE_CXX_FLAGS="-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76" ^
    -DCMAKE_C_FLAGS="-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76" ^
    -DCMAKE_EXE_LINKER_FLAGS="-Wl,--gc-sections -Wl,--strip-all -flto" ^
    -DCMAKE_SHARED_LINKER_FLAGS="-Wl,--gc-sections -Wl,--strip-all -flto" ^
    -DCMAKE_INSTALL_PREFIX=./install

if errorlevel 1 (
    echo CMake configure failed!
    pause
    exit /b 1
)

REM Build
echo Building with Ninja...
%NINJA% -j%NUMBER_OF_PROCESSORS%

if errorlevel 1 (
    echo Build failed!
    pause
    exit /b 1
)

REM Find library
for /r %%f in (libil2cpp_mod.so) do (
    set LIB_PATH=%%f
    goto :found_lib
)

:found_lib
if not defined LIB_PATH (
    echo ERROR: libil2cpp_mod.so not found!
    pause
    exit /b 1
)

echo.
echo =========================================
echo BUILD SUCCESSFUL!
echo =========================================
echo Library: %LIB_PATH%
for %%f in ("%LIB_PATH%") do echo Size: %%~zf bytes

REM Strip if Release
if "%BUILD_TYPE%"=="Release" (
    echo Stripping library...
    %STRIP% --strip-unneeded "%LIB_PATH%"
    for %%f in ("%LIB_PATH%") do echo Stripped size: %%~zf bytes
)

REM Copy to output
cd ..
if not exist "output" mkdir "output"
copy "%LIB_PATH%" "output\libil2cpp_mod.so" >nul
echo Copied to: output\libil2cpp_mod.so

echo.
echo DONE! Copy libil2cpp_mod.so to your Quest and rename to libil2cpp.so
echo Location: %CD%\output\libil2cpp_mod.so
pause