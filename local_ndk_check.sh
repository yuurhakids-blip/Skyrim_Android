#!/data/data/com.termux/files/usr/bin/bash
# local_ndk_check.sh - Local compile check using Android NDK r30
# Usage: ./local_ndk_check.sh [file.cpp]

set -euo pipefail

NDK_ROOT="/data/data/com.termux/files/usr/opt/android-ndk"
TOOLCHAIN="$NDK_ROOT/toolchains/llvm/prebuilt/linux-arm64"
SYSROOT="$NDK_ROOT/toolchains/llvm/prebuilt/linux-arm64/sysroot"
CLANG="$NDK_ROOT/toolchains/llvm/prebuilt/linux-arm64/bin/aarch64-linux-android32-clang++"

# Project paths
PROJECT_ROOT="/data/data/com.termux/files/home/Skyrim_Android"
RUNTIME_DIR="$PROJECT_ROOT/runtime"
GFX_DIR="$PROJECT_ROOT/runtime/gfx"
DXVK_INC="$PROJECT_ROOT/android/app/jni/dxvk/include/native/directx"
DXVK_WIN="$PROJECT_ROOT/android/app/jni/dxvk/include/native/windows"
SDL_INC="$PROJECT_ROOT/android/app/jni/SDL2/include"

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

log_info() { echo -e "${GREEN}[INFO]${NC} $*"; }
log_warn() { echo -e "${YELLOW}[WARN]${NC} $*"; }
log_err() { echo -e "${RED}[ERROR]${NC} $*"; }

# NDK clang++ flags for syntax/semantic check
NDK_FLAGS=(
    -std=c++17
    -fsyntax-only
    -Wall -Wextra
    -Wno-unknown-pragmas
    -Wno-unused-parameter
    -Wno-unused-variable
    --target=aarch64-linux-android32
    --sysroot="$SYSROOT"
    -I"$RUNTIME_DIR"
    -I"$GFX_DIR"
    -I"$DXVK_INC"
    -I"$DXVK_INC/../windows"
    -I"$SDL_INC"
    -I"$NDK_ROOT/toolchains/llvm/prebuilt/linux-arm64/sysroot/usr/include"
    -DGAME_SKYRIM
    -DANDROID
    -D__ANDROID__
    -D__ARM64__
    -D__aarch64__
)

check_syntax() {
    local file="$1"
    log_info "Checking syntax with NDK: $file"
    if "$CLANG" "${NDK_FLAGS[@]}" "$file"; then
        log_info "✓ Syntax OK: $file"
        return 0
    else
        log_err "✗ Syntax FAILED: $file"
        return 1
    fi
}

check_all_modified() {
    log_info "Checking all modified C++ files..."
    local failed=0
    local files=$(git diff --name-only HEAD~1 -- '*.cpp' '*.h' 2>/dev/null || echo "")
    
    if [ -z "$files" ]; then
        log_warn "No modified C++ files found"
        return 0
    fi
    
    for file in $files; do
        if [ -f "$file" ]; then
            check_syntax "$file" || failed=1
        fi
    done
    
    return $failed
}

run_unit_tests() {
    log_info "Running unit tests..."
    cd /data/data/com.termux/files/home/Skyrim_Android
    clang++ -std=c++17 -O2 test_helpers.cpp -o test_helpers && ./test_helpers
}

# Main
case "${1:-all}" in
    syntax)
        if [ -n "${2:-}" ]; then
            check_syntax "$2"
        else
            check_all_modified
        fi
        ;;
    test)
        run_unit_tests
        ;;
    all)
        check_all_modified
        run_unit_tests
        ;;
    *)
        echo "Usage: $0 [syntax|test|all] [file]"
        echo "  syntax [file]  - Check syntax with NDK toolchain"
        echo "  test           - Run unit tests for helper functions"
        echo "  all            - Run both syntax check and unit tests"
        exit 1
        ;;
esac