#!/usr/bin/env bash
#
# extract_libmain.sh — Extract libmain.so from Skyrim-0.60.4.apk locally.
#
# Usage: ./extract_libmain.sh [apk_path]
#
# Output: libmain.so
#

set -euo pipefail

APK="${1:-Skyrim-0.60.4.apk}"

if [ ! -f "$APK" ]; then
  echo "ERROR: APK not found: $APK"
  exit 1
fi

echo "Extracting libmain.so from $APK..."
unzip -o -j "$APK" "lib/arm64-v8a/libmain.so" -d /tmp/
ls -la /tmp/libmain.so
echo ""
echo "libmain.so siap di /tmp/libmain.so, lalu jalankan"
