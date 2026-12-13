<#
.SYNOPSIS
    KordVRMod Windows Build Script - Fixed for paths with spaces
.DESCRIPTION
    Builds libil2cpp_mod.so for ARM64 Android using Android NDK on Windows
.EXAMPLE
    .\build.ps1 -BuildType Release
    .\build.ps1 -BuildType Debug -NdkPath "C:\Android\ndk\26.1.10909125"
#>

param(
    [ValidateSet('Release', 'Debug')]
    [string]$BuildType = 'Release',

    [string]$NdkPath = ''
)

$ErrorActionPreference = 'Stop'

Write-Host "=========================================" -ForegroundColor Cyan
Write-Host "KordVRMod Build Script (Windows)" -ForegroundColor Cyan
Write-Host "Build Type: $BuildType" -ForegroundColor Cyan
Write-Host "=========================================" -ForegroundColor Cyan

# Find NDK
if (-not $NdkPath) {
    $possiblePaths = @(
        "$env:LOCALAPPDATA\Android\Sdk\ndk\26.1.10909125",
        "$env:ANDROID_HOME\ndk\26.1.10909125",
        "$env:HOME\AppData\Local\Android\Sdk\ndk\26.1.10909125",
        "C:\Android\ndk\26.1.10909125",
        "D:\Android\ndk\26.1.10909125"
    )

    foreach ($path in $possiblePaths) {
        if (Test-Path $path) {
            $NdkPath = $path
            break
        }
    }
}

if (-not $NdkPath -or -not (Test-Path $NdkPath)) {
    Write-Error "ERROR: Android NDK r26 not found!"
    Write-Host "Download from: https://developer.android.com/ndk/downloads" -ForegroundColor Yellow
    Write-Host "Or install via Android Studio SDK Manager" -ForegroundColor Yellow
    Write-Host "Then run: .\build.ps1 -NdkPath 'C:\path\to\ndk\26.1.10909125'" -ForegroundColor Yellow
    Read-Host "Press Enter to exit"
    exit 1
}

# Get short path (8.3) to avoid space issues
$NdkPath = (Get-Item $NdkPath).FullName
$shortNdkPath = (New-Object -ComObject Scripting.FileSystemObject).GetFile($NdkPath).ShortPath
Write-Host "Using NDK: $NdkPath" -ForegroundColor Green
Write-Host "Short path: $shortNdkPath" -ForegroundColor Gray

# Setup environment with short paths
$toolchainFile = Join-Path $shortNdkPath "build\cmake\android.toolchain.cmake"
$cmake = Join-Path $shortNdkPath "toolchains\llvm\prebuilt\windows-x86_64\bin\cmake.exe"
$ninja = Join-Path $shortNdkPath "toolchains\llvm\prebuilt\windows-x86_64\bin\ninja.exe"
$strip = Join-Path $shortNdkPath "toolchains\llvm\prebuilt\windows-x86_64\bin\llvm-strip.exe"

# Verify executables exist
foreach ($exe in $cmake, $ninja, $strip) {
    if (-not (Test-Path $exe)) {
        Write-Error "ERROR: Not found: $exe"
        Read-Host "Press Enter to exit"
        exit 1
    }
}

if (-not (Test-Path $toolchainFile)) {
    Write-Error "ERROR: Toolchain file not found at $toolchainFile"
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host "CMake: $cmake" -ForegroundColor Gray
Write-Host "Ninja: $ninja" -ForegroundColor Gray

# Build directory
$buildDir = "build-arm64-$($BuildType.ToLower())"
if (-not (Test-Path $buildDir)) {
    New-Item -ItemType Directory -Path $buildDir | Out-Null
}
Set-Location $buildDir

# Configure
Write-Host "Configuring CMake..." -ForegroundColor Cyan
$cmakeArgs = @(
    ".."
    "-G", "Ninja"
    "-DCMAKE_BUILD_TYPE=$BuildType"
    "-DCMAKE_TOOLCHAIN_FILE=$toolchainFile"
    "-DANDROID_ABI=arm64-v8a"
    "-DANDROID_PLATFORM=android-29"
    "-DANDROID_STL=c++_shared"
    '-DCMAKE_CXX_FLAGS=-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76'
    '-DCMAKE_C_FLAGS=-O3 -flto -fvisibility=hidden -ffunction-sections -fdata-sections -march=armv8-a -mtune=cortex-a76'
    '-DCMAKE_EXE_LINKER_FLAGS=-Wl,--gc-sections -Wl,--strip-all -flto'
    '-DCMAKE_SHARED_LINKER_FLAGS=-Wl,--gc-sections -Wl,--strip-all -flto'
    "-DCMAKE_INSTALL_PREFIX=./install"
)
& $cmake @cmakeArgs

if ($LASTEXITCODE -ne 0) {
    Write-Error "CMake configure failed!"
    Read-Host "Press Enter to exit"
    exit 1
}

# Build
Write-Host "Building with Ninja..." -ForegroundColor Cyan
$jobs = (Get-CimInstance Win32_Processor).NumberOfLogicalProcessors
& $ninja -j$jobs

if ($LASTEXITCODE -ne 0) {
    Write-Error "Build failed!"
    Read-Host "Press Enter to exit"
    exit 1
}

# Find library
$libPath = Get-ChildItem -Recurse -Filter "libil2cpp_mod.so" -File | Select-Object -First 1
if (-not $libPath) {
    Write-Error "ERROR: libil2cpp_mod.so not found!"
    Read-Host "Press Enter to exit"
    exit 1
}

Write-Host ""
Write-Host "=========================================" -ForegroundColor Green
Write-Host "BUILD SUCCESSFUL!" -ForegroundColor Green
Write-Host "=========================================" -ForegroundColor Green
Write-Host "Library: $($libPath.FullName)" -ForegroundColor Green
Write-Host "Size: $($libPath.Length) bytes" -ForegroundColor Green

# Strip if Release
if ($BuildType -eq 'Release') {
    Write-Host "Stripping library..." -ForegroundColor Cyan
    & $strip --strip-unneeded $libPath.FullName
    Write-Host "Stripped size: $((Get-Item $libPath.FullName).Length) bytes" -ForegroundColor Green
}

# Copy to output
$outputDir = Join-Path (Get-Location) "..\output"
if (-not (Test-Path $outputDir)) {
    New-Item -ItemType Directory -Path $outputDir | Out-Null
}
Copy-Item -LiteralPath $libPath.FullName -Destination (Join-Path $outputDir "libil2cpp_mod.so") -Force
Write-Host "Copied to: $outputDir\libil2cpp_mod.so" -ForegroundColor Green

Write-Host ""
Write-Host "DONE! Copy libil2cpp_mod.so to your Quest and rename to libil2cpp.so" -ForegroundColor Cyan
Write-Host "Location: $outputDir\libil2cpp_mod.so" -ForegroundColor Cyan

Read-Host "Press Enter to exit"