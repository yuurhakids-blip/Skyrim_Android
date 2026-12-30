# Android UI/input parity audit — 0.60.4

Reference source: `analysis/apk_java/0.60.4/sources/` (JADX output from pinned `Skyrim-0.60.4.apk`). Project source: `android/app/src/main/java/`. This audit records differences only; do not overwrite intentional project additions or package-name adaptation.

## Confirmed comparison

- Touch icon assets: prior `diff -qr` reported all 39 reference/project icons byte-identical. Preserve user's current app icon/resources; do not replace, normalize, or regenerate icons during parity work.
- `SkyrimActivity.fitSurface()` was previously checked and found matching reference logic.
- Project adds `directTouch` dispatch and BACK-to-settings behavior; reference 0.60.4 lacks these. Treat as intentional project feature, not a parity bug.
- Project `getLibraries()` returns `SDL2`, `main`; reference returns `SDL2`, `avutil`, `avcodec`, `main`. Confirmed hard dependency: reference `libmain.so` has `DT_NEEDED` for `libavcodec.so` and `libavutil.so`, and undefined imports include `avcodec_find_decoder`, `avcodec_open2`, `avcodec_send_packet`, `avcodec_receive_frame`, `av_frame_alloc`, `av_packet_alloc`, and related FFmpeg APIs. Project CMake/Java have no FFmpeg libraries or load entries. This is a verified packaging/link gap, not speculative.
- Reference libraries are present in ignored APK extraction: `libavcodec.so` SHA-256 `f1422b36139b81dc64edd0803bd34e0b065909aab5b9fc9336d0ad1e6b8b0c8c` (exports `LIBAVCODEC_60`); `libavutil.so` SHA-256 `7c0b2527d92b7e680a0d54b7325aa548778363f1df9b482cb222c28d659f24db` (exports `LIBAVUTIL_58`). No binary copied into tracked project files. Future integration must retain provenance/license and verify matching ARM64 artifacts.
- Keep app label `Bestrim` and application ID/package `com.bestrim.skyrim`; these are intentional project identity, not parity defects. Only package identity delta is authorized.
- Project `onResume()` currently comments out `new Thread(aVar, "SkyLook").start()` with a local safety note. Reference starts it. This is a known behavior difference; keep blocked until runtime evidence/build-device test confirms thread safety.
- Project adds SDL surface layout and `SurfaceHolder.Callback` logging. Diagnostic-only, but ensure lifecycle callbacks do not alter behavior.
- Reference `LauncherActivity` extends `NativeActivity`; project routes launcher through `SkyrimActivity`. This is a deliberate architecture divergence that needs manifest/startup review, not a blind source copy.
- JADX/reference and project differ in package names and decompiler cleanup (visibility, checked exceptions, resource identifiers, imports). Ignore mechanical differences unless behavior changes.

## Additional asset/resource audit

- Reference/project assets match byte-for-byte for all common files, including 39 touch icons and `fonts/FuturaCondensed-Medium.otf`. Project-only files are `dxvk.conf` and `dxvk.conf.bak`; preserve both user/project files and required config path.
- APK `res/` has five opaque resource PNGs absent from project; project `res/` has values and launcher mipmaps absent from APK extraction. Treat launcher resources as intentional user branding; do not replace the game icon. Review opaque PNG use in Java/layout before deciding whether any are required.
- APK and project both declare version code 191/name `0.60.4`, min/target SDK 29, arm64-v8a target, GLES 3.0 required, touchscreen/gamepad optional, vibration/network/storage permissions, landscape game activity, and NativeActivity alias.
- APK app label is `Skyrim`, package `com.tj.skyrim`; project label `Bestrim`, package/application ID `com.bestrim.skyrim` are intentional branding/identity changes. Preserve both.
- APK's five opaque `res/*.png` files are its launcher icons (48/72/96/144/192 sizes). Do not copy them over project mipmaps; keep user's chosen game/app icon unchanged.

## Lifecycle/input diff details

- `c.java` overlay mostly matches after package/class-name normalization. Project retains a touch-proximity loop correction with an existing source comment tying it to reference bytecode; preserve this change rather than reverting to JADX's suspect decompilation.
- Project debug HUD fallback adds an `API --` row absent in reference fallback (`FPS`, `CPU`, `GPU`, `RAM`). This changes HUD dimensions; review against intended Bestrim diagnostics, do not remove silently.
- `directTouch` is project-only configuration, absent from reference config. It persists as JSON key `directTouch`, is exposed in settings as `Direct touch (mouse mode)`, and controls dispatch in `SkyrimActivity`. Preserve as requested feature; default remains `false` unless existing config changes it.
- `dispatchKeyEvent`: project adds BACK → open settings only while `directTouch` is enabled and no overlay/panel is open. Existing reference back-close behavior remains unchanged.
- `dispatchTouchEvent`: project forwards touch to SDL surface only when `directTouch` is enabled, then preserves normal superclass dispatch. Intentional feature delta.
- `onPause`: project and reference both stop overlay handlers, unregister input listener, stop SkyLook state, clear pad state, save config, and call SDL superclass. No meaningful lifecycle delta found.
- `onResume`: same overlay/input/handler setup. Reference launches `new Thread(aVar, "SkyLook").start()`; project deliberately comments it out with an existing safety note. Do not change without device test.
- `onDestroy`, `onWindowFocusChanged`, `onClosed`, and settings close flow match in control behavior; project adds diagnostic logging and removes decompiler `throws Throwable` artifacts.

## Next safe checks

1. Inspect the five APK-only opaque PNG references in Java/resources; retained as reference launcher icons only. Preserve project icon and branding.
2. Acquire/verify matching arm64 FFmpeg libraries, then wire load/link order only when artifact provenance and hashes are known.
3. Keep Direct touch and crash/surface diagnostics unless owner requests parity-only removal.
4. Re-enable SkyLook worker only after identifying its reference lifecycle and testing resume/pause/destroy on device.

No source changes made during this audit. Renderer port still follows `analysis/GLES_0604_PORT.md` and requires 0.60.4 native evidence.
