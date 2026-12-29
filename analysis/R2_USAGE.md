Referensi Penggunaan radare2 (r2) + Plugin — Patokan Proyek Skyrim
> Patokan kerja untuk libmain.so / libmain.fullpatched.so (~127 MB, arm64-v8a).
> Aturan keras: DILARANG aaa / aaaa (rawan OOM di Termux). Selalu pakai r2 -n -q -e scr.color=0 dengan analisis lokal (af), lalu pastikan tidak ada proses r2 tertinggal (pgrep -a r2 / pkill -9 r2 bila perlu).
> 
Mode Pemanggilan (Wajib Bedakan)
 * Shell Termux (CLI luar): awali dengan r2 (atau r2pm). Contoh: r2 -n -q -e scr.color=0 -c "s 0x76b8b08; af; pd:g" <file>.
 * Prompt internal r2: tanpa r2 di depan—baik saat mengetik interaktif maupun di dalam string -c "...".
1. Keluarga Perintah Inti (Internal r2)
| Prefix | Fungsi |
|---|---|
| ? | Bantuan umum, kalkulator, konversi basis (? 0x76b8adc) |
| i | Info file/ELF: i, iE exports, ii imports, is symbols, iS sections, iz/izz strings |
| s | Navigasi/seek: s <addr>, s+, s-, sr |
| a | Analisis lokal: af (fungsi aktif), afr, afn (nama), afs, aft, afv (hindari aaa/aaaa) |
| p | Print/disasm/decompile: pd, pdf, pdj, p8, px, ps, p:[cmd] |
| x | Cross-reference: axt (to), axf (from), ax* |
| f | Flag/label: f, fl, fs |
| w | Write/patch: wx hex, wa assemble, w* |
| d | Debugger & ESIL emulation |
| e | Config: e scr.color=0, e asm.arch, e asm.bits |
| CC | Komentar: CC <teks>, CC- |
| ~ | Filter/grep output internal: pd?~pd:g, i~main |
| q | Keluar: q, q! |
2. Plugin Terpasang
 * r2ghidra (core_ghidra.so + r2ghidra_sleigh)
   * Internal r2: pd:g (decompile fungsi aktif ke pseudo-C), pd:g? (opsi/sub-perintah).
   * Pola aman (CLI Termux):
     r2 -n -q -e scr.color=0 -c "s 0x76b8b08; af; afr; aft; pd:g" <file>

   * Hindari: aaa, aaaa, afl pasca-analisis penuh.
 * r2dec (libcore_pdd.so)
   * Internal r2: pdd (decompiler ringan/fallback), pdd? (opsi format).
 * r2pm (CLI Termux, bukan prompt r2)
   * r2pm -U (update), r2pm -s (search), r2pm -l (list), r2pm -ci <pkg> (install), r2pm -u <pkg> (uninstall).
3. Dump Pohon Perintah Aktif (Audit Ulang)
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

4. Aturan Operasional Proyek
 * Analisis lokal per fungsi (s <addr>; af; pd:g), lalu keluar.
 * Pastikan tidak ada proses r2 menggantung (pgrep -a r2 setelah selesai).
 * Simpan hasil decompile ke Skyrim_Android/analysis/decompiled/.
 * Verifikasi opcode hook lewat p8 <n> + decode manual (BL=0x95, B=0x94).
 * Selalu pakai -q pada skrip/otomasi (jangan sesi interaktif).
