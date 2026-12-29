#!/data/data/com.termux/files/usr/bin/bash
#
# r2ghidra_decompile.sh — Auto-decompile D3D9→GLES3 renderer functions
# from libmain.so (Skyrim 0.60.4) using radare2 + r2ghidra.
#
# Usage: ./scripts/r2ghidra_decompile.sh
#
# Output: decompile/output/<funcname>.c
# Logs:   decompile/logs/<funcname>.log
#
# WARNING: libmain.so is 127 MB. Do NOT run aaa/aaaa.
#          Each function decompile may take minutes.
#

set -euo pipefail

ROOT="/data/data/com.termux/files/home/Skyrim_Android"
LIBMAIN="$ROOT/analysis/raw/0604/lib/arm64-v8a/libmain.so"
DECOMPILE_DIR="$ROOT/decompile"
OUT_DIR="$DECOMPILE_DIR/output"
LOG_DIR="$DECOMPILE_DIR/logs"
SCRIPT_DIR="$DECOMPILE_DIR/scripts"

mkdir -p "$OUT_DIR" "$LOG_DIR"

# Fungsi kunci D3D9 renderer (offset dari nm -D libmain.so)
declare -A FUNCS=(
  ["createGLES3Renderer"]="0x78040e0"
  ["Direct3DCreate9"]="0x77c826c"
  ["d3dh_surface_kind"]="0x77c83a4"
  ["platform_window"]="0x766ddc8"
  ["ANativeActivity_onCreate"]="0x77c7734"
)

echo "=== r2ghidra decompile: libmain.so D3D9→GLES3 ==="
echo "libmain: $LIBMAIN"
echo "output:  $OUT_DIR"
echo ""

for name in "${!FUNCS[@]}"; do
  off="${FUNCS[$name]}"
  outfile="$OUT_DIR/${name}.c"
  logfile="$LOG_DIR/${name}.log"

  echo ">>> Decompile $name @ $off ..."
  r2 -n -q -e scr.color=0 \
     -c "=ghidra.init" \
     -c "=ghidra.analyze" \
     -c "=ghidra.decompile @ $off" \
     "$LIBMAIN" > "$outfile" 2>"$logfile" || true

  if [ -s "$outfile" ]; then
      echo "    OK: $outfile ($(wc -c < "$outfile") bytes)"
  else
      echo "    WARN: $outfile kosong, lihat $logfile"
  fi
done

echo ""
echo "=== Selesai. File di $OUT_DIR ==="
ls -la "$OUT_DIR"
