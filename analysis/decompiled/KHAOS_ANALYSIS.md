# Analisa KHAOS.dll v5 + Cara Kerja Integrasinya di Port

> Tanggal: 2026-12-22. Target: KHAOS.dll 939,520 B (PE32 x86, ImageBase 0x10000000,
> MS Detours, ImGui 1.92.9 WIP + backend DX9). Bukti runtime: log.txt run 0.60.4
> (2026-12-22 04:10, build 191) + decompile r2ghidra (`analysis/decompiled/khaos_*.c`).

## 1. Ringkasan Eksekutif

**KHAOS TIDAK butuh hook di sisi host (libmain).** KHAOS meng-self-hook dengan
Detours ke fungsi renderer TESV.exe port (`0x00691030` InitializeRenderer dan
`0x00a623f0` fungsi present/frame). Port mendeteksi patch dan menjalankan kedua
fungsi itu **interpreted**, sehingga wrapper KHAOSjalan per-frame dengan sendirinya.

Bukti di `port/log.txt` (saat load KHAOS):
```
hook: code at 006ebc10 changed: function 006ebc10 now runs interpreted
hook: code at 00725900 changed: function 00725900 now runs interpreted
hook: code at 00a623f0 changed: function 00a623f0 now runs interpreted
hook: code at 00691030 changed: function 00691030 now runs interpreted
plugin ...KHAOS.dll (...) loaded correctly
```
Game tetap stabil 4200+ frame dengan hook ini aktif → jalur render KHAOS Berjalan.

**Mengapa UI tidak terlihat:** hub KHAOS default TERTUTUP dan dibuka dengan
`HubKey=K`. KHAOS polling `GetAsyncKeyState` — shim port mengembalikan 0 permanen
(`skyrim_shims.c:338 SHIM(GetAsyncKeyState) { RET(0,1); }`, sama GetKeyState).
Jadi tombol K tidak pernah terbaca → hub tidak pernah terbuka.
Logging KHAOS juga **mati saat compile** (`TITANS_DISABLE_LOGGING` di README),
makanya tidak ada baris log internal KHAOS di log.txt — bukan tanda gagal.

Implikasi: pendekatan lama (hook `B_IDirect3DDevice9_Present` host + `rt_invoke`
render tick) REDUNDAN/salah arah. Yang kurang hanya INPUT (state tombol).

## 2. Arsitektur KHAOS.dll

### Ekspor penting (26 export)
| Export | RVA | Peran |
|---|---|---|
| SKSEPlugin_Query / _Load | 0x12c0 / 0x1310 | entry SKSE |
| KHAOS_Dispatch (= ParallelFor) | 0x1ad90 | scheduler ABI (public build: no worker pool) |
| KHAOS_Render_RegisterSinkV1 / Unregister | 0x1c370 / 0x1c3f0 | API sink render eksternal |
| KHAOS_MenuControlVersion | 0xcab0 | versi kontrol menu |
| KHAOS_Camera_GetCompatibilitySnapshot | 0x13ca0 | bridge Enhanced Camera (ini: ON) |
| KHAOS_UI_GetScale/Theme* | 0x190d0.. | info UI |
| KHAOS_GetHostServices, Host*/Fence*/Scheduler* | .. | integrasi Host64 (OFF di public build) |

`KHAOS_ToggleMenu`/`KHAOS_RenderFrame` BUKAN export — itu nama string untuk
probing ABI modul native lain (fcn.10004e30 scan modul via GetProcAddress
"KHAOS_Query"); bukan entry render utama.

### Import
Hanya KERNEL32 (130), USER32 (35), IMM32 (4). TIDAK ada import d3d9 statically.
USER32 kunci: `GetAsyncKeyState`, `GetKeyState`, `GetKeyboardState`, `PeekMessageA`,
`ToUnicodeEx`, `MapVirtualKeyA`, `SetWindowLongA/CallWindowProcA` (subclass),
clipboard/kursor (backend ImGui Win32).

### Alur SKSEPlugin_Load (0x10001310)
1. Probe resource host (log "resourceHost64=offline" — OFF).
2. `fcn.100079e0()` — init config+hotkey+hook tambahan:
   - Baca `KHAOS.ini`: `BlockGameplayWhenMenusOpen` (default 1), `HubKey`
     (default "K"; validasi → VK `0x100deb34` + DX scan; log "[Hub] Start: ... VK=%d DX=%d").
   - Pasang 2 hook lagi (fcn.1006ef20/fcn.1006eae0) → di device: 006ebc10 & 00725900.
3. Pasang 2 hook Detours utama (cluster fcn.1006e7b0..0x1006f469, VirtualProtect):
   ```c
   attach(slot=&0x100ded2c, cb=0x1001c1c0);  // target konstanta [0x100ded2c]=0x00691030
   attach(slot=&0x100ded28, cb=0x1001c290);  // target konstanta [0x100ded28]=0x00a623f0
   ```
   Slot target di .rdata, KONSTANTA ABSOLUT (diverifikasi: TIDAK ada entry .reloc
   di dekatnya) = alamat fungsi TESV.exe guest (base guest rendah; port me-map
   TESV.exe di area 0x004xxxxx-0x00axxxxx — cocok dgn log "original 00649bb0").
4. Log "[KHAOS] standaloneRenderer=%s KronosRequired=0".

### Detour callback A — 0x1001c1c0 (pembungkus InitializeRenderer TESV 0x691030)
```c
uint32_t cb(void) {
    fcn.1001bf70();
    uint32_t renderer = (*trampoline_0x100ded2c)();   // panggil fungsi asli port
    global.0x100e0c04 = renderer ? *(uint32_t*)(renderer + 0x38) : 0;  // device
    global.0x100e0c10 = renderer;                     // cache renderer object
    log("[RenderProvider] standalone InitializeRenderer renderer=%p device=%p", ...);
    fcn.1001c000();
    return renderer;
}
```
→ KHAOS "menawarkan diri" sebagai render provider: mengambil renderer+device port.

### Detour callback B — 0x1001c290 (pembungkus fungsi present/frame TESV 0xa623f0)
```c
void tick(void) {
    if (global.0x100ded28) (*trampoline)();     // frame asli port jalan dulu
    renderer = fcn.1001c130();                  // cache; device = [renderer+0x38]
    if (renderer) {
        query = renderer->vtable[0x30](renderer, &info);  // info per-frame (backbuffer dll)
        fcn.1001c0a0(state);                    // setup frame ImGui (delta time dll)
        if (frame_counter % 0x78 == 0) fcn.1001e420();   // tugas periodik
        fcn.10007be0(state);                    // GAMBAR: polling GetAsyncKeyState + ImGui frame
    }
    fcn.10071d85();                             // epilog/flip
}
```
`fcn.10007be0` (draw) memanggil lazy-init ImGui `fcn.100077e0(renderer)`:
- `renderer->vtable[0x9](renderer, &out)` → Ambil HWND (out+8);
- `GetClientRect(hwnd)` → ukuran; init ImGui+DX9 backend (log "[Hub] ImGui initialized hwnd=%p device=%p");
- gagal → "[Hub] ImGui init failed" + skip render.

### Input
- Hotkey hub: polling `GetAsyncKeyState(VK_HubKey)` di beberapa fungsi
  (0x10017e30, 0x10007be0, 0x10003990, dll).
- Pesan UI: `PeekMessageA` pump di fcn.10018c70.
- `BlockGameplayWhenMenusOpen=1`: saat menu terbuka, KHAOS men-suppress 13 handler
  gameplay (bypass darurat CTRL+SHIFT+BACKSPACE).

## 3. Sisi Port (0.60.3/0.60.4, upstream/runtime)

- `platform_sdl.c key_event()`: SDL scancode → `vk_of(sc)` (VK Win32 lengkap) →
  `user32_key_event(vk, dinput_sc, down)`.
- `user32.c`: `user32_key_event` post WM_KEYDOWN(0x100)/WM_KEYUP(0x101) ke ring
  buffer 256; `SHIM(PeekMessageA)` mengantarkan pesan (msg=FAKE_HWND, wp=vk,
  lp=scan|transition). **PIPELINE INI SUDAH BEKERJA.**
- `skyrim_shims.c:338-339`: `SHIM(GetAsyncKeyState){RET(0,1);}` +
  `SHIM(GetKeyState){RET(0,1);}` — **STUB 0 = satu-satunya blockers hotkey.**
  `GetKeyboardState` port: nol-kan 256 B, return 1 (0.60.3 @0x7682d6c).
- Deteksi write-protect port: patch kode guest → "code at X changed: ... now runs
  interpreted" (funksinya pindah dari JIT/recompiled ke interpreter). Stabil.

## 4. Rencana Fix (0.60.4) — InputVK shims di libmain.so

Render: tidak perlu perubahan (sudah jalan via self-hook). Input:

1. **Bitmap state VK (256 bit)** di memori writable:
   - Perpanjang memsz PT_LOAD RW ke-3 (+0x1000) → area scanner .data di 0x8b03000
     (zero-fill, NOBITS-style; tidak perlu file bytes; ADRP dari kode 0x8b1xxxx menjangkau).
2. **Hook `user32_key_event`** (0.60.3: 0x7681814; cari di 0.60.4 via pola/shim table):
   di entry, `down ? set bit vk : clear bit vk` (vk = arg0).
3. **Ganti 3 shim stub** (patch word pertama → `b impl_kita`, jarak ±0x12xxxxx < 128MB ✓):
   - `GetAsyncKeyState(vk)` → `(bmp[vk]&0x80) ? 0x8001 : 0`
   - `GetKeyState(vk)` → `(bmp[vk]&0x80) ? 0x0100 : 0` (bit7 down)
   - `GetKeyboardState(buf)` → tulis 256 B dari bitmap, return 1.
   Lokasi shim di 0.60.4: cari via (a) pola stub `mov w0,#0; ret` bersebelahan
   (GetAsyncKeyState+GetKeyState berdekatan di source), (b) tabel registrasi
   U(...) (relokasi .data.rel.ro name→fn), atau (c) xref string "GetAsyncKeyState".
4. Verifikasi: build → install → tekan K di keyboard fisik → hub ImGui KHAOS harus
   muncul (sekaligus bukti render jalan). Fallback bila hub masih gelap: cek apakah
   `GetClientRect`/HWND dari renderer vtable valid (init ImGui gagal tanpa log).

## 5. File Decompile Terkait
- `analysis/decompiled/khaos_skseplugin_load.c` — alur load + registrasi hook
- `analysis/decompiled/khaos_cbA_1c1c0.c` — detour InitializeRenderer
- `analysis/decompiled/khaos_render_1c290.c` — render tick per-frame
- `analysis/decompiled/khaos_imgui_init.c` — init ImGui (hwnd/device)
- `analysis/decompiled/khaos_resolver_79e0.c` — config/hotkey/hook tambahan
- `analysis/decompiled/khaos_exportreg.c` — probing ABI modul native