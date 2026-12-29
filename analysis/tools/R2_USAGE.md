# Referensi Penggunaan radare2 (r2) + Plugin — Patokan Proyek Skyrim

> Disimpan sebagai patokan kerja. Aturan keras: **JANGAN `aaa`/`aaaa` pada
> libmain.so / libmain.fullpatched.so (~127 MB) → OOM/RAM Termux habis.**
> Selalu pakai `-n -q -e scr.color=0` dan analisis lokal (`af`) saja.
> Setelah pakai, pastikan tidak ada proses r2 tertinggal (`pkill -9 r2` bila perlu).

## 1. Keluarga Perintah Inti
| Prefix | Fungsi |
|--------|--------|
| `?` | bantuan umum, kalkulator, konversi basis (`? 0x76b8adc`) |
| `i` | info file/ELF: `i`, `iE` exports, `ii` imports, `is` symbols, `iS` sections, `iz`/`izz` strings |
| `s` | navigasi/seek: `s <addr>`, `s+`, `s-`, `sr` |
| `a` | analisis: `af` (fungsi aktif), `afr`, `afn` (nama), `afs`, `aft`, `afv`. **`aaa`/`aaaa` DILARANG di binary besar** |
| `p` | print/disasm/decompile: `pd`, `pdf`, `pdj`, `px`, `ps`, `p:[cmd]` |
| `x` | cross-reference: `axt` (to), `axf` (from), `ax*` |
| `f` | flag/label: `f`, `fl`, `fs` |
| `w` | write/patch: `wx` hex, `wa` assemble, `w*` |
| `d` | debugger & ESIL emulation |
| `e` | config: `e scr.color=0`, `e asm.arch`, `e asm.bits` |
| `CC` | komentar: `CC <teks>`, `CC-` |
| `~` | grep/filter output: `pd?~pd:g`, `i~main` |
| `q` | keluar: `q`, `q!` |

## 2. Plugin Terpasang
### r2ghidra (core_ghidra.so + r2ghidra_sleigh)
- `pd:g` — decompile fungsi aktif ke pseudo-C
- `pd:g?` — daftar sub-command/opsi
- Pola aman (sudah terbukti di proyek ini):
  ```sh
  r2 -n -q -e scr.color=0 -c "s 0x76b8b08; af; afr; aft; pd:g" <file>
  ```
- Hindari: `aaa`, `aaaa`, `afl` pasca-analisis penuh.

### r2dec (libcore_pdd.so)
- `pdd` — decompiler ringan, cepat, fallback murah
- `pdd?` — opsi format

### r2pm (CLI eksternal, bukan shell r2)
- `r2pm -U` update repo, `r2pm -s` search, `r2pm -l` list,
  `r2pm -ci <pkg>` install, `r2pm -u <pkg>` uninstall

## 3. Dump Pohon Perintah Aktif (kalau perlu audit ulang)
```sh
r2 -n -q -e scr.color=0 -c '*?
i?
s?
a?
p?
p:?
pd:g?
pdd?
x?
f?
w?
e?' /dev/null > /data/data/com.termux/files/usr/tmp/opencode/r2_commands.txt
```

## 4. Aturan Operasional Proyek
1. Fokus per fungsi: `s <addr>; af; pd:g` — selesai, keluar.
2. Tidak ada proses r2 long-running; verifikasi `pgrep -a r2` setelah dipakai.
3. Simpan hasil decompile ke `Skyrim_Android/analysis/decompiled/` (bukan folder asal).
4. Verifikasi opcode hook via `p8 <n>` + decode manual (BL=0x95, B=0x94).
5. Jangan jalankan r2 interaktif tanpa `-q` di skrip/otomasi.