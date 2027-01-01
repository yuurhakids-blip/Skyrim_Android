# Bestrim — The Elder Scrolls V: Skyrim for Android

An unofficial Android port of the original 2011 PC version of *The Elder Scrolls
V: Skyrim* (not Special Edition). Runs on arm64 phones.

**Bestrim** is a fork of the Skyrim static-recompilation project, taken well
beyond its starting point: the original Vulkan/DXVK graphics stack is replaced by
a ported **D3D9 → OpenGL ES 3.0** host renderer, and the launcher is a standalone
**Flutter** app (Nordic theme, folder browser, load-order / mods / SKSE management,
graphics & input settings, Play/Continue).

This repository contains **no game code or data**. You need your own copy of the
PC game as the basis for the recompilation.

## How it works

- **Static recompilation** — `TESV.exe`, `d3dx9`, `binkw32` and `X3DAudio1_7` are
  recompiled to C (not decompiled, not x86-emulated). The game's threads run on
  all CPU cores.
- **Graphics** — the recompiled game issues D3D9 calls; the port translates them
  to **OpenGL ES 3.0** through a host-side D3D9 implementation. No Vulkan, no DXVK.
- **Launcher** — standalone Flutter frontend. Storage uses the legacy model
  (classic read/write permission dialog); everything the port writes lives in a
  `port/` folder inside your game folder.
- **Platform** — SDL2 for window / input / audio, an on-screen touch overlay for
  phones without a controller, direct-touch and controller mapping, and SKSE
  (script extender) support with an in-launcher downloader.

## Game files you need

Everything comes from your own PC install of *The Elder Scrolls V: Skyrim*
(2011, v1.9.32 — the final Steam patch). Special Edition (64-bit, DX11) will not
work.

| For building | For playing |
| :------------------ | -------------------: |
| TESV.exe | TESV.exe |
| TESV_Unpacked.exe | TESV_Unpacked.exe |
| d3dx9_42.dll (32-bit) | d3dx9_42.dll (32-bit) |
| binkw32.dll | binkw32.dll |
| X3DAudio1_7.dll (32-bit) | X3DAudio1_7.dll (32-bit) |
| | Data/ |

`d3dx9_42.dll` and `X3DAudio1_7.dll` come from the DirectX June 2010
redistributable; `binkw32.dll` is in the game folder.

## Installing

Requirements: an arm64 phone, Android 10 or newer (GLES 3.0), 3 GB+ RAM, ~7 GB
free space.

1. **Install the APK** (allow "Install unknown apps", or `adb install -r bestrim.apk`).
2. **Copy the game files** above into one folder *outside* `Android/data`, e.g.
   `Internal storage/games/Skyrim/` — the `Data` folder next to the exe and DLLs.
3. **Open Bestrim** and allow the storage permission when the dialog appears.
4. **Files → Skyrim folder** → pick your game folder → **PLAY**.

Logs, load order and saves go into `port/` inside the game folder (saves under
`port/save/Documents/My Games/Skyrim`), so uninstalling the app keeps them.

## Building

The APK is produced by the GitHub Actions workflow
(`.github/workflows/build.yml`) — download the `bestrim-apk` artifact from a run.
The workflow regenerates `gen/` from the game files (cached between runs), then
builds with Gradle + NDK + CMake + Flutter.

To build locally you need JDK 17, Android SDK (Platform 34, Build-Tools,
CMake 3.22.1), NDK r27+, Flutter 3.22, and Python 3.10+ (`pip install
capstone pefile`) for the one-off `tools/regen_gen.sh GAME` step. Each recompiled
source file needs 1–2 GB of RAM to compile, so parallel jobs are capped by
`LB_GEN_JOBS` in `android/app/jni/game/CMakeLists.txt`.

## Legal

The Elder Scrolls, Skyrim, Bethesda and all related names and assets belong to
their respective owners. This project is not affiliated with or endorsed by them.
Do not redistribute anything produced from the game or game files. This is a fork
of the open-source Skyrim static-recompilation project; third-party code keeps
its own licenses (SDL2 — zlib, etc.).
