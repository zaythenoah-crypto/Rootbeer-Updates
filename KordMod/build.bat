@echo off
REM KordVRMod Windows Batch Build Script - Proper full-path handling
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

REM Find NDK
set NDK_PATH=
if not "%NDK_ARG%"=="" (
    if exist "%NDK_ARG%" (
        set NDK_PATH=%NDK_ARG%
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
        set NDK_PATH=%%p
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

echo Using NDK: %NDK_PATH%

REM Build tool paths - NO quotes in variables, add at point of use
set TOOLCHAIN_FILE=%NDK_PATH%\build\cmake\android.toolchain.cmake
set CMAKE=%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\cmake.exe
set NINJA=%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\ninja.exe
set STRIP=%NDK_PATH%\toolchains\llvm\prebuilt\windows-x86_64\bin\llvm-strip.exe

REM Verify files exist
if not exist "%TOOLCHAIN_FILE%" (
    echo ERROR: Toolchain file not found
    echo Looked for: "%TOOLCHAIN_FILE%"
    pause
    exit /b 1
)

if not exist "%CMAKE%" (
    echo ERROR: cmake.exe not found
    echo Looked for: "%CMAKE%"
    pause
    exit /b 1
)

if not exist "%NINJA%" (
    echo ERROR: ninja.exe not found
    echo Looked for: "%NINJA%"
    pause
    exit /b 1
)

echo CMake: "%CMAKE%"
echo Ninja: "%NINJA%"

REM Build directory
set BUILD_DIR=build-arm64-%BUILD_TYPE%
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cd "%BUILD_DIR%"

REM Configure - quote paths at point of use
echo Configuring CMake...
"%CMAKE%" .. ^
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
"%NINJA%" -j%NUMBER_OF_PROCESSORS%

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
    "%STRIP%" --strip-unneeded "%LIB_PATH%"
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