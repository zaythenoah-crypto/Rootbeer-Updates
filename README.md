# KordVRMod - OP Edition 🎮

**Complete ARM64 libil2cpp.so mod for Kord (Quest VR)**
*Game: https://pan-0.itch.io/kord | Dump: 20261213_1116 | Zero Anti-Cheat*

---

## 🚀 Features (ALL BUILT INTO libil2cpp_mod.so)

### 🏃 Movement
| Feature | Description |
|---------|-------------|
| **Fly Mode** | Grip + Trigger on both hands to fly freely |
| **NoClip** | Walk through walls, floors, ceilings |
| **Speed Hack** | 1x - 10x movement speed |
| **Infinite Jump** | Jump mid-air infinitely |
| **Super Jump** | Launch into the stratosphere |
| **Auto Climb** | Climb any surface automatically |
| **No Fall Damage** | Survive any height |

### 🔫 Combat (GunShock Weapon)
| Feature | Description |
|---------|-------------|
| **Infinite Ammo** | Never reload, shoot forever |
| **Rapid Fire** | 10-100 rounds per second |
| **No Recoil** | Laser-accurate shooting |
| **No Spread** | Perfect accuracy always |
| **Range Multiplier** | Up to 1000x weapon range |
| **One Hit Kill** | Instant eliminations |
| **Auto Aim** | Lock onto nearest target |
| **Silent Aim** | Server-side aimbot (no visual snap) |
| **Shoot Through Walls** | Penetrate any surface |

### 👁️ Visuals / ESP
| Feature | Description |
|---------|-------------|
| **Player ESP** | Boxes, names, distance, health, weapon |
| **Enemy ESP** | Lurker, Tiho, MimicTutor, JesusBaby |
| **Item ESP** | See all pickups through walls |
| **Chams** | Color-coded wallhack |
| **Wireframe** | See through geometry |
| **Custom Colors** | Friend/Enemy/Owner/Staff colors |

### 👻 Enemy AI Control
| Feature | Description |
|---------|-------------|
| **Disable Lurkers** | Remove jump-scare enemies |
| **Disable Tiho** | Stop the sound monster |
| **Disable MimicTutor** | Prevent mimic spawns |
| **Disable JesusBaby** | Remove the flesh horror |
| **Freeze All Enemies** | Complete AI pause |
| **Enemies Ignore Player** | Ghost mode vs AI |
| **Enemy Speed Control** | 0x - 5x speed |

### 🌐 Network / Owner & Staff
| Feature | Description |
|---------|-------------|
| **Player List** | See everyone in session |
| **Owner Detection** | `[OWNER]` tag auto-detect |
| **Staff Detection** | `[STAFF]` / `[MOD]` tag auto-detect |
| **Force Owner Spoof** | Fake owner status |
| **Force Staff Spoof** | Fake staff status |
| **Anti-Kick** | Prevent vote kicks |
| **Anti-Ban** | Prevent bans |
| **Name Spoofing** | Custom display name |

### 🎮 Game Systems (NEW from dump analysis)
| Feature | Description |
|---------|-------------|
| **VersionCheck Bypass** | Skip GitHub gist version check, spoof version |
| **TagGame Control** | Force tagger, 500x tag radius, no mimics, instant rounds, force master, auto-open door |
| **Schizo Control** | Disable horror events, force cue, force stage (Faces/Stare/Charge) |
| **NeverAlone Control** | Disable auto-room-hop, force stay in room |
| **Glitches Spam** | Spawn ghost sprites, T-poses, sound glitches, avatar glitches on demand |
| **ColorGrade (Post-Process)** | Night vision (green), Thermal vision (heat), Custom exposure/contrast/saturation/tint |
| **VoiceMouthMove** | Mute all voices, fake mouth animation |
| **HandStepSounds** | Silent footsteps, custom step volume |

### 🔊 Soundboard (MP3/WAV/OGG Support)
- **Custom sounds**: Drop `.mp3`, `.wav`, `.ogg`, `.m4a`, `.flac`, `.aac` files into `/sdcard/KordMod/sounds/` or `/sdcard/KordMod/sounds/custom/`
- **Auto-scan**: Mod detects all audio files on launch + **Y button in Soundboard tab** to refresh
- **Built-in fallback**: 15 default sounds (Airhorn, Bruh, Oof, Win, Fail, Ding, Explosion, Magic, Laugh, Scream, Applause, Boo, Tada, Error, Notification) if no custom files
- **Volume control** (0-200%)
- **DPad Up/Down** to select, **A** to play, **Y** to refresh list

---

## 🎮 Menu Controls

### Opening Menu
- **HOLD Y BUTTON** (Right Controller, JoystickButton3) for 0.3s
- **OR**: Grip + Trigger on **BOTH** hands simultaneously

### Navigation
| Input | Action |
|-------|--------|
| DPad Left/Right | Switch tabs |
| DPad Up/Down | Navigate items |
| A Button | Toggle / Increase value |
| B Button | Decrease value |

### Tabs
1. **MAIN** - Core toggles (God, Anti-Kick, Spoof)
2. **MOVEMENT** - Fly, NoClip, Speed, Jump, Climb
3. **COMBAT** - Ammo, Fire Rate, Aim, Damage
4. **VISUALS** - ESP, Chams, Colors, Distance
5. **ENEMIES** - Disable/Freeze AI types
6. **NETWORK** - Player List, Owner/Staff tags
7. **SOUNDBOARD** - Play sounds, volume, refresh (Y)
8. **GAME SYS** - VersionCheck, TagGame, Schizo, NeverAlone, Glitches
9. **VISUALS+** - ColorGrade: Night/Thermal vision, custom filter
10. **AUDIO** - VoiceMouth (mute/fake), HandSteps (silent)
11. **SETTINGS** - Menu behavior, scale

---

## 📦 Installation (NO ADB, NO ROOT)

### Method 1: MT Manager (Recommended)
1. Download `libil2cpp_mod.so` from [Releases](../../releases)
2. Open **MT Manager** on Quest
3. Navigate to game data:
   ```
   /data/data/com.pan0.kord/files/
   ```
   or
   ```
   /sdcard/Android/data/com.pan0.kord/files/
   ```
4. Find `lib/arm64-v8a/libil2cpp.so`
5. **BACKUP** original: Copy to `libil2cpp.so.backup`
6. Replace with mod: Rename `libil2cpp_mod.so` → `libil2cpp.so`
7. Launch **Kord** on Quest

### Method 2: CX File Explorer
Same steps as MT Manager

### Method 3: ZArchiver / RAR
Extract mod, replace file

---

## 🔧 Building from Source

### Requirements
- Android NDK r26d+
- CMake 3.22+
- Ninja

### Local Build
```bash
cd KordMod
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK_HOME/build/cmake/android.toolchain.cmake \
  -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 \
  -DCMAKE_BUILD_TYPE=Release -G Ninja
ninja
# Output: libil2cpp_mod.so
```

### Cloud Build (GitHub Actions)
1. Fork this repo
2. Go to **Actions** → **Build KordVRMod** → **Run workflow**
3. Download `libil2cpp_mod.so` from artifacts

---

## 📁 Project Structure

```
KordVRMod/
├── .github/workflows/build-kord-mod.yml  # Cloud build
├── KordMod/
│   ├── CMakeLists.txt                    # Build config
│   ├── include/                          # Headers
│   │   ├── KordMod.h                     # Main definitions
│   │   ├── KordOffsets.h                 # All IL2CPP offsets from dump
│   │   ├── HookManager.h                 # Hooking infrastructure
│   │   ├── PlayerHooks.h                 # Movement hooks
│   │   ├── WeaponHooks.h                 # GunShock hooks
│   │   ├── EnemyHooks.h                  # Lurker/Tiho/Mimic/Jesus hooks
│   │   ├── PlayerListHooks.h             # ESP/Player list
│   │   ├── NetworkHooks.h                # Normcore/Realtime hooks
│   │   ├── OwnerStaffDetection.h         # Owner/Staff detection
│   │   ├── ModMenu.h                     # VR menu system
│   │   ├── Soundboard.h                  # Audio system
│   │   ├── Utils.h                       # Utilities
│   │   └── InstallHooks.h                # Hook installer
│   └── src/                              # Implementation
│       ├── KordMod.cpp                   # Entry point (JNI_OnLoad)
│       ├── HookManager.cpp               # ARM64 inline hooking
│       ├── PlayerHooks.cpp               # Fly, NoClip, Speed, Jump
│       ├── WeaponHooks.cpp               # GunShock mods
│       ├── EnemyHooks.cpp                # AI disables
│       ├── PlayerListHooks.cpp           # ESP rendering
│       ├── NetworkHooks.cpp              # Realtime hooks
│       ├── OwnerStaffDetection.cpp       # Tag detection
│       ├── ModMenu.cpp                   # Hold-Y menu
│       ├── Soundboard.cpp                # Audio playback
│       ├── Utils.cpp                     # Helpers
│       └── InstallHooks.cpp              # Orchestrator
└── README.md
```

---

## 🎯 IL2CPP Offsets (from dump 20261213_1116)

All offsets mapped from the dump:

| Class | TypeDefIndex | Key Methods |
|-------|-------------|-------------|
| `Player` | 8010 | Update, Step, Teleport, IsHandTouching, Collision casts |
| `GunShock` | 7991 | Fire, Pressed, Along, Bang, Run, Dead, Respawn |
| `Lurker` | 7884 | Init, Update, FindHead |
| `Tiho` | 7934 | Attack, Start, Run, Mic, Target, LateUpdate |
| `MimicTutor` | 7932 | Awake, Update, Become |
| `JesusBaby` | 7931 | Update (movement AI) |
| `PlayerList` | 8001 | Toggle, Update, Build, Fill |
| `RealtimeAvatar` | - | Awake (owner detection) |
| `RealtimeAvatarManager` | - | Update (avatar tracking) |

---

## ⚠️ Disclaimer

> **This mod is for educational and single-player/cooperative purposes only.**
> - Kord has **zero anti-cheat** - no bypass needed
> - Use responsibly in private lobbies with friends
> - Don't ruin public matches
> - Author not responsible for any account actions

---

## 📝 Changelog

### v2.0.0 - OP Edition (2026-12-13)
- Complete rewrite as single libil2cpp_mod.so
- All hooks built-in (no patcher needed)
- Hold-Y menu + Grip+Trigger gesture
- Owner/Staff detection with tags
- 20+ sound soundboard
- All enemy AI control
- Silent aim, shoot-through-walls
- Cloud build via GitHub Actions

### v1.0.0 - Initial
- Basic Python patcher
- Limited features

---

## 🤝 Credits

- **Game**: Kord by pan-0 (https://pan-0.itch.io/kord)
- **Dump**: Il2CppDumper 20261213_1116
- **Hooking**: Substrate/MSHookFunction + ARM64 inline
- **Build**: Android NDK + CMake + GitHub Actions

---

## 📄 License

MIT License - See LICENSE file

**Enjoy dominating Kord on Quest VR!** 🎮🚀