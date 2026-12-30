# Skyrim 0.60.4 — r2ghidra Decompile Workflow

## Tujuan
Reverse engineer implementasi D3D9 → OpenGL ES 3.0 di `libmain.so` (127 MB),
untuk memahami bagaimana port menerjemahkan `SetRenderState`, `SetTexture`,
`DrawPrimitive`, `Present`, depth-stencil, dan D3D9 state ke panggilan GLES3.

Hasil decompile dikaji untuk menulis ulang renderer ke **Vulkan native** (tanpa DXVK).

## Struktur folder
```
decompile/
  input/        # libmain.so asli (symlink ke analysis/raw/0604/...)
  scripts/      # skrip otomatis r2ghidra
  output/       # hasil decompile .c per fungsi
  logs/         # log r2 / r2ghidra per sesi
```

## Prasyarat (Termux)
- radare2 + plugin r2ghidra terinstall
- Ghidra terinstall (r2ghidra memanggil ghidra headless)
- `libmain.so` asli: `analysis/raw/0604/lib/arm64-v8a/libmain.so`

## Langkah 1: Siapkan input (symlink ke libmain asli)
```bash
cd /data/data/com.termux/files/home/skyrim-re/decompile
ln -sf ../analysis/raw/0604/lib/arm64-v8a/libmain.so input/libmain.so
```

## Langkah 2: Buka libmain.so dengan r2ghidra
```bash
r2 -n -q -e scr.color=0 -i scripts/rcfile.r2 input/libmain.so
```

**Peringatan:** Jangan jalankan `aaa` / `aaaa` pada libmain.so 127 MB — terlalu berat.
Gunakan selalu `-n -q -e scr.color=0` dan `pkill -9 r2` setelah selesai.

## Langkah 3: Di dalam r2, inisialisasi r2ghidra
```
=ghidra.init
=ghidra.analyze
```

## Langkah 4: Decompile fungsi kunci D3D9 renderer
Target fungsi (offset dari `nm -D` libmain.so):

| Fungsi | Offset | Keterangan |
|--------|--------|------------|
| createGLES3Renderer | 0x78040e0 | Entry renderer D3D9→GLES3 |
| Direct3DCreate9 (host) | 0x77c826c | Buat IDirect3D9 host |
| d3dh_surface_kind | 0x77c83a4 | Baca jenis surface (crash point) |
| platform_window | 0x766ddc8 | Ambil SDL_Window* |
| ANativeActivity_onCreate | 0x77c7734 | Init activity + window |

Contoh perintah r2:
```
=ghidra.decompile @ 0x78040e0
=ghidra.decompile @ 0x77c826c
```

## Langkah 5: Simpan hasil decompile ke file
```
=ghidra.decompile @ 0x78040e0 > output/createGLES3Renderer.c
=ghidra.decompile @ 0x77c826c > output/Direct3DCreate9.c
```

## Langkah 6: Otomatisasi dengan skrip
```bash
./scripts/r2ghidra_decompile.sh
```

Hasil `.c` ada di `output/`, log di `logs/`.


## Bukti tambahan 0.60.4

- `dis_createGLES3RendererST_0604.txt`: raw R2 disassembly, first 100 instructions at ELF `0x77e6ab8`, from pinned 0.60.4 `libmain.so`. Use with Ghidra exports under `analysis/ghidra/0.60.4/`; do not treat as another version's ABI.

## Catatan
- libmain.so 127 MB, decompile per fungsi bisa bermenit-berjam.
- Simpan semua output `.c` untuk analisa bersama.
- Dari hasil decompile kita mapping D3D9 call → GLES3 call, lalu tentukan apa yang harus ditulis ulang ke Vulkan.
