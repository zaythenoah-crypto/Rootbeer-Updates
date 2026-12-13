# KordVRMod Build Guide

## 🚀 **Easiest: GitHub Actions (No PC Required!)**

### Option 1: GitHub Web UI (Recommended)
1. **Fork this repo** → Click "Fork" at top-right
2. Go to **Actions** tab → **Build KordVRMod**
3. Click **Run workflow** → Select `Release` → **Run workflow**
4. Wait 3-5 minutes → Click the completed run
5. Download **`KordVRMod-ARM64-Release`** artifact
6. Extract → Get `libil2cpp_mod.so`

### Option 2: GitHub Codespaces (Free Cloud IDE)
1. Fork repo → Click **Code** → **Codespaces** → **Create codespace on main**
2. Wait for VS Code to load in browser
3. Terminal: `cd KordMod && ./build.sh Release`
4. Download `output/libil2cpp_mod.so` from Files panel

---

## 💻 **Local Build (Windows)**

### Prerequisites
- **Android NDK r26** (26.1.10909125)
  - Download: https://developer.android.com/ndk/downloads
  - Or install via Android Studio → SDK Manager → NDK (Side by side) → 26.1.10909125

### Build Scripts (Pick One)

#### PowerShell (Best)
```powershell
# From KordMod directory
.\build.ps1 -BuildType Release
# Or specify NDK path:
.\build.ps1 -BuildType Release -NdkPath "C:\Users\You\AppData\Local\Android\Sdk\ndk\26.1.10909125"
```

#### Batch (Simple)
```cmd
REM From KordMod directory
build.bat Release
REM Or with NDK path:
build.bat Release "C:\path\to\ndk\26.1.10909125"
```

#### Bash (WSL/Git Bash)
```bash
cd KordMod
./build.sh Release
```

### Output
- **`output/libil2cpp_mod.so`** — Copy this to Quest

---

## 📱 **Install on Quest (No ADB, No Root)**

### Using MT Manager (Recommended)
1. Install **MT Manager** from Quest Store / SideQuest
2. Copy `libil2cpp_mod.so` to Quest (USB, cloud, SideQuest)
3. Open MT Manager → Navigate to:
   ```
   /data/data/com.pan0.kord/files/lib/arm64-v8a/
   ```
   or
   ```
   /sdcard/Android/data/com.pan0.kord/files/lib/arm64-v8a/
   ```
4. **Long-press** `libil2cpp.so` → **Copy** → **Paste** as `libil2cpp.so.backup`
5. **Long-press** `libil2cpp_mod.so` → **Rename** → `libil2cpp.so`
6. Launch **Kord** on Quest

### Using CX File Explorer
Same steps as MT Manager

---

## ✅ **Verify Build**

Run the verification script:
```bash
python3 KordMod/verify_hooks.py output/libil2cpp_mod.so
```

Should show:
- ✅ Architecture: ARM64
- ✅ JNI_OnLoad, Java_* exports present
- ✅ Hook/Install exports present
- ✅ Size: 2-10 MB (stripped)

---

## 🔧 **Troubleshooting**

| Problem | Solution |
|---------|----------|
| "NDK not found" | Install NDK r26 via Android Studio or set `ANDROID_NDK_HOME` |
| "CMake failed" | Use NDK r26 exactly (not r27+) |
| "ninja not found" | NDK includes it; check PATH includes `$NDK/toolchains/llvm/prebuilt/.../bin` |
| "libil2cpp_mod.so not found" | Check `build-arm64-release/` directory |
| Game crashes | Restore backup `libil2cpp.so.backup` → rename to `libil2cpp.so` |
| Menu won't open | Try **Grip + Trigger on BOTH hands** simultaneously |
| Mods don't work | Verify you replaced the CORRECT `libil2cpp.so` (arm64-v8a folder) |
| Soundboard silent | Put `.mp3/.wav/.ogg` files in `/sdcard/KordMod/sounds/` on Quest |

---

## 📦 **Build Artifacts**

Each build produces:
```
release-package/
├── libil2cpp_mod.so          # Main mod library
├── INFO.txt                  # Build info
├── INSTALL.txt               # Installation guide
└── MT_MANAGER_PATCHES.txt    # Manual hex patches reference
```

---

## 🎮 **What's in the Mod (v2.1.0)**

**11 Menu Tabs:**
1. **MAIN** — God Mode, Anti-Kick/Ban, Spoof Owner/Staff/Name
2. **MOVEMENT** — Fly, NoClip, Speed 1-10x, Infinite/Super Jump, Auto Climb
3. **COMBAT** — Infinite Ammo, Rapid Fire, No Recoil/Spread, 1000x Range, One-Hit Kill, Silent Aim
4. **VISUALS** — ESP, Chams, Wireframe, Custom Colors
5. **ENEMIES** — Disable Lurker/Tiho/Mimic/JesusBaby, Freeze AI, Ignore Player
6. **NETWORK** — Player List, Owner/Staff Tags
7. **SOUNDBOARD** — Custom MP3/WAV/OGG from `/sdcard/KordMod/sounds/`, 15 built-in
8. **GAME SYS** — VersionCheck Bypass, TagGame Control, Schizo, NeverAlone, Glitches
9. **VISUALS+** — Night Vision, Thermal Vision, Custom ColorGrade
10. **AUDIO** — Mute All Voices, Fake Mouth, Silent Steps
11. **SETTINGS** — Menu behavior, scale

**All hooks from dump 20261213_1116 mapped and connected.**

---

## 🆘 **Still Can't Build?**

1. **Use GitHub Actions** (Option 1 above) — no local setup needed
2. **Download from Releases** — if tags are pushed
3. **Ask in Issues** — provide error logs

**The cloud build is the intended path — you don't need a PC!**