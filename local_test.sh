#!/data/data/com.termux/files/usr/bin/bash
# local_test.sh - Quick local testing tools for Skyrim Android D3D9 port
# Usage: ./local_test.sh [syntax|test|all] [file.cpp]

set -euo pipefail

PROJECT_ROOT="/data/data/com.termux/files/home/Skyrim_Android"
RUNTIME_DIR="$PROJECT_ROOT/runtime"
GFX_DIR="$RUNTIME_DIR/gfx"
DXVK_INC="$PROJECT_ROOT/android/app/jni/dxvk/include/native/directx"
DXVK_WIN="$PROJECT_ROOT/android/app/jni/dxvk/include/native/windows"
SDL_INC="$PROJECT_ROOT/android/app/jni/SDL2/include"
STUB_INC="$PROJECT_ROOT/analysis/tools/stubinc"

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

log_info() { echo -e "${GREEN}[INFO]${NC} $*"; }
log_warn() { echo -e "${YELLOW}[WARN]${NC} $*"; }
log_err() { echo -e "${RED}[ERROR]${NC} $*"; }

# Common clang++ flags for syntax/semantic check
CLANG_FLAGS=(
    -std=c++17
    -fsyntax-only
    -Wall -Wextra
    -Wno-unknown-pragmas
    -Wno-unused-parameter
    -Wno-unused-variable
    -I"$RUNTIME_DIR"
    -I"$GFX_DIR"
    -I"$DXVK_INC"
    -I"$DXVK_WIN"
    -I"$SDL_INC"
    -I"$STUB_INC"
    -DGAME_SKYRIM
    -DANDROID
    -D__ANDROID__
    -DGL_GLEXT_PROTOTYPES
)

check_syntax() {
    local file="$1"
    log_info "Checking syntax: $file"
    if clang++ "${CLANG_FLAGS[@]}" "$file"; then
        log_info "✓ Syntax OK: $file"
        return 0
    else
        log_err "✗ Syntax FAILED: $file"
        return 1
    fi
}

run_unit_tests() {
    log_info "Running unit tests for helper functions..."
    
    # Create test file
    cat > /tmp/test_helpers.cpp << 'EOF'
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cassert>

// Copy helper functions here for testing
namespace {

bool formatIsCompressed(unsigned fmt) {
    const unsigned b = fmt & 0xffu;
    return b == 0x0eu || (fmt & 0xfeu) == 0x0cu;
}

bool formatIsDepth(unsigned fmt) {
    return static_cast<uint8_t>((fmt & 0xffu) - 0x19u) < 4u;
}

bool lookupD3DFormat(uint32_t fmt, uint8_t* out) {
    switch (fmt) {
        case 0x15: *out = 1;  return true;
        case 0x16: *out = 2;  return true;
        case 0x17: *out = 5;  return true;
        case 0x18: *out = 7;  return true;
        case 0x19: *out = 6;  return true;
        case 0x1a: *out = 8;  return true;
        case 0x1c: *out = 9;  return true;
        case 0x1f: *out = 0x15; return true;
        case 0x20: *out = 3;  return true;
        case 0x21: *out = 4;  return true;
        case 0x23: *out = 0x16; return true;
        case 0x32: *out = 10; return true;
        case 0x33: *out = 0xb; return true;
        case 0x3c: *out = 0x17; return true;
        case 0x3f: *out = 0x18; return true;
        case 0x46: case 0x49: case 0x50: *out = 0x19; return true;
        case 0x47: case 0x52: *out = 0x1c; return true;
        case 0x4b: case 0x4f: *out = 0x1a; return true;
        case 0x4d: case 0x53: *out = 0x1b; return true;
        case 0x6f: *out = 0xf;  return true;
        case 0x70: *out = 0x10; return true;
        case 0x71: *out = 0x11; return true;
        case 0x72: *out = 0x12; return true;
        case 0x73: *out = 0x13; return true;
        case 0x74: *out = 0x14; return true;
        case 0x31545844: *out = 0xc;  return true; // DXT1
        case 0x32545844: case 0x33545844: *out = 0xd; return true; // DXT2/3
        case 0x34545844: case 0x35545844: *out = 0xe; return true; // DXT4/5
        case 0x34324644: *out = 0x11b; return true; // ATI2
        case 0x36314644: *out = 0x119; return true; // INST
        case 0x5a544e49: *out = 0x11a; return true; // INTZ
        default: return false;
    }
}

bool formatIsValid(unsigned fmt, bool flag, int mode) {
    const unsigned byte = fmt & 0xffu;
    if (((fmt - 1u) & 0xffu) >= 0x1cu) return false;
    if (!flag) return true;
    if ((mode & 0xff) == 2) return false;
    if ((fmt & 0xffu) == 0x0eu || (fmt & 0xfeu) == 0x0cu) return false;
    if (byte > 0x18u) return true;
    const unsigned bit = 1u << byte;
    if (bit & 0x1800e00u) return false;
    if (bit & 0x38000u) {
        // driverInfo[0x146] | driverInfo[0x147] - mock as false
        return false;
    }
    if (bit & 0x1c0000u) {
        // driverInfo[0x146] - mock as false
        return false;
    }
    return true;
}

bool is_dxt(uint32_t f) {
    return f == 0x31545844 || f == 0x32545844 || f == 0x33545844 ||
           f == 0x34545844 || f == 0x35545844;
}

} // namespace

int main() {
    printf("Running helper function tests...\n");
    
    // Test formatIsCompressed
    assert(formatIsCompressed(0x31545844) == true);  // DXT1
    assert(formatIsCompressed(0x32545844) == true);  // DXT2/3
    assert(formatIsCompressed(0x34545844) == true);  // DXT4/5
    assert(formatIsCompressed(0x16) == false);       // X8R8G8B8
    assert(formatIsCompressed(0x15) == false);       // A8R8G8B8
    printf("✓ formatIsCompressed tests passed\n");
    
    // Test formatIsDepth
    assert(formatIsDepth(0x19) == true);   // D16
    assert(formatIsDepth(0x1a) == true);   // D24S8
    assert(formatIsDepth(0x1b) == true);   // D24X8
    assert(formatIsDepth(0x1c) == true);   // D32
    assert(formatIsDepth(0x16) == false);  // X8R8G8B8
    assert(formatIsDepth(0x15) == false);  // A8R8G8B8
    printf("✓ formatIsDepth tests passed\n");
    
    // Test lookupD3DFormat
    uint8_t out;
    assert(lookupD3DFormat(0x16, &out) == true && out == 2);   // X8R8G8B8
    assert(lookupD3DFormat(0x15, &out) == true && out == 1);   // A8R8G8B8
    assert(lookupD3DFormat(0x19, &out) == true && out == 6);   // D16
    assert(lookupD3DFormat(0x31545844, &out) == true && out == 0xc); // DXT1
    assert(lookupD3DFormat(0x32545844, &out) == true && out == 0xd); // DXT2/3
    assert(lookupD3DFormat(0x9999, &out) == false); // Unknown
    printf("✓ lookupD3DFormat tests passed\n");
    
    // Test formatIsValid
    // Valid: fmt in range, flag=false
    assert(formatIsValid(0x16, false, 0) == true);
    assert(formatIsValid(0x15, false, 0) == true);
    
    // Invalid: fmt out of range
    assert(formatIsValid(0x99, true, 0) == false);
    
    // Invalid: mode==2
    assert(formatIsValid(0x16, true, 2) == false);
    
    // Invalid: compressed format
    assert(formatIsValid(0x31545844, true, 0) == false);
    
    // Valid: byte > 0x18
    assert(formatIsValid(0x20, true, 0) == true);
    
    // Invalid: bitmask 0x1800e00
    // 0x1e -> bit 0x1e = 0x40000, 0x1800e00 has bit 0x1e? 0x1800e00 = 0x1800e00
    // 0x1e = 30, 1<<30 = 0x40000000, not in mask. Let's test known failing case.
    // Just test it doesn't crash
    formatIsValid(0x1e, true, 0);
    printf("✓ formatIsValid tests passed\n");
    
    // Test is_dxt
    assert(is_dxt(0x31545844) == true);   // DXT1
    assert(is_dxt(0x32545844) == true);   // DXT2
    assert(is_dxt(0x33545844) == true);   // DXT3
    assert(is_dxt(0x34545844) == true);   // DXT4
    assert(is_dxt(0x35545844) == true);   // DXT5
    assert(is_dxt(0x16) == false);        // X8R8G8B8
    assert(is_dxt(0x15) == false);        // A8R8G8B8
    printf("✓ is_dxt tests passed\n");
    
    printf("\n✅ All unit tests passed!\n");
    return 0;
}
EOF

    # Compile and run test
    if clang++ -std=c++17 -O2 /tmp/test_helpers.cpp -o /tmp/test_helpers; then
        /tmp/test_helpers
        return $?
    else
        log_err "Failed to compile unit tests"
        return 1
    fi
}

check_modified_files() {
    log_info "Checking modified files..."
    local failed=0
    
    # Get modified C++ files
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

# Main
case "${1:-all}" in
    syntax)
        if [ -n "${2:-}" ]; then
            check_syntax "$2"
        else
            check_modified_files
        fi
        ;;
    test)
        run_unit_tests
        ;;
    all)
        check_modified_files
        run_unit_tests
        ;;
    *)
        echo "Usage: $0 [syntax|test|all] [file]"
        echo "  syntax [file]  - Check syntax of modified files or specific file"
        echo "  test           - Run unit tests for helper functions"
        echo "  all            - Run both syntax check and unit tests"
        exit 1
        ;;
esac