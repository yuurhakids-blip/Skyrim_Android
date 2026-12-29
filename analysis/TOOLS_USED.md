# Tools yang Digunakan — Project Skyrim_Android

Port engine `gfx::` (D3D9 → GLES3) dari APK referensi `skyrim_gfx-1.9.2b.apk`
(`com.tj.skyrim`) ke `com.bestrim.skyrim`. Semua komunikasi dan komit dalam
Bahasa Indonesia.

## 1. Reverse Engineering & Analisis Biner

| Tool | Digunakan untuk |
|------|-----------------|
| `r2` (radare2) | Analisis disassembly `libmain.so`. Aturan pakai lihat `analysis/R2_USAGE.md`: DILARANG `aaa`/`aaaa`; pakai `r2 -n -q -e scr.color=0`; analisis lokal; matikan proses r2 sisa; jika r2 OOM/SIGKILL gunakan `aarch64-linux-android-objdump`. |
| `aarch64-linux-android-objdump` | Disassembly ketika r2 OOM/SIGKILL: `objdump -d --start-address=0x... --stop-address=0x...` (tersedia, cepat, tanpa memori besar). |
| `llvm-objdump` | Alternatif disassembly (tersedia di environment). |
| `capstone 5.0.7` | Framework disassembly tambahan. |
| `nm -DC libmain.so` | Ekstraksi nama simbol semantik `gfx::` (default weak method, mis. `linkShaderObjects`, `programFromBinary`, `bindContext`, dll). |
| `readelf -SW` | Pemeriksaan section ELF (`.dynsym`, `.data.rel.ro`, `.tbss`, `.bss`, dll). |
| `python3` | Ekstraksi string rodata dari binary, parsing offset, mapping PLT/helper. |

## 2. Build & Kompilasi

| Tool | Digunakan untuk |
|------|-----------------|
| `clang++` | Compile-check host C++17 (`-std=c++17 -fsyntax-only` / `-c`) dengan stub GLES3 di `analysis/.../stubinc/GLES3/gl3.h`. |
| `cmake` | Build `libmain.so` via `android/app/jni/game/CMakeLists.txt`. |
| `ninja` | Generator build CMake. |
| Android NDK r27c | Toolchain cross-compile (lihat `.github/workflows/build.yml`). |
| `android.jar` API 34 | Kompilasi Java. |
| `javac 17` | Kompilasi sumber Java hasil port jadx (0 error setelah commit `84b038c`). |
| SDL2 headers | Sumber header (hanya GLES2 → perlu stub deklarasi GLES3 untuk compile-check host). |

## 3. Decompilasi & Analisis Sumber

| Tool | Digunakan untuk |
|------|-----------------|
| `jadx` | Decompile APK referensi privat; bandingkan Android UI/setting/input behavior dengan port. Output disimpan di temp privat, tidak di-commit. |
| `unzip` | Ekstrak `classes.dex` dari APK referensi ke temp privat agar `baksmali` dapat membongkar bytecode. |
| `baksmali` | Decompile `classes.dex` referensi privat ke smali untuk memulihkan method yang JADX tandai `Method not decompiled`; output disimpan di temp privat, tidak di-commit. |
| Ghidru (referensi komentar) | Acuan "Ghidra argc" per slot dalam komentar `runtime/gfx/renderer.h`. |

## 4. Version Control & CI

| Tool | Digunakan untuk |
|------|-----------------|
| `git` | Repo lokal, commit, push ke remote `https://github.com/yuurhakids-blip/Skyrim_Android.git` branch `main`. Satu run pada satu waktu; tidak trigger banyak workflow GitHub sekaligus. |
| GitHub Actions / `workflow_dispatch` | CI build (trigger satu run setelah versi GLES3 1:1 siap). |
| `gh` (GitHub CLI) | Melaporkan issue/bug (skill `report`). |

## 5. Environment & Sistem Berkas

| Path / Alat | Keterangan |
|-------------|------------|
| Termux (Android) | Environment utama kerja. |
| `/data/data/com.termux/files/usr/tmp/opencode` | Tempat file sementara, disassembly (`dis_*.txt`), stub header (`stubinc/GLES3/gl3.h`), file kompilasi tes. |
| `bash` | Shell eksekusi perintah. |
| `libmain.so` (referensi, MD5 `72957d797c83dea358fb8f91e8d6f570`) | Biner target yang di-reverse-engineer di `analysis/raw/0604/lib/arm64-v8a/`. |

## 6. Grafis (Target Port)

| API / Library | Keterangan |
|---------------|------------|
| GLES 3 / GLES 3.1 | Target utama engine `gfx::` (digantikan jalur dxvk). |
| `libGLESv3.so` + `libEGL.so` + `libz` | DT_NEEDED `libmain.so` (perbaiki dari yang sebelumnya salah pakai GLESv2). |
| `dxvk_d3d9` | Jalur D3D9 saat ini (Vulkan-based) — akan diganti oleh engine GLES3 murni. |

## Catatan

Tools `generate_image`, `generate_video`, dan `classify` tersedia di environment tapi **belum digunakan** dalam project ini.
