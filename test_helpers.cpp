// test_helpers.cpp - Unit tests for D3D9 port helper functions
// Compile: clang++ -std=c++17 -O2 test_helpers.cpp -o test_helpers

#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cassert>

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
        return false; // driverInfo[0x146] | driverInfo[0x147] - mock as false
    }
    if (bit & 0x1c0000u) {
        return false; // driverInfo[0x146] - mock as false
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
    
    // Test formatIsCompressed - checks internal format low byte only
    assert(formatIsCompressed(0x0e) == true);   // compressed internal format 0x0e
    assert(formatIsCompressed(0x0c) == true);   // compressed internal format 0x0c
    assert(formatIsCompressed(0x0d) == true);   // compressed internal format 0x0d (0xfe & 0x0c == 0x0c)
    assert(formatIsCompressed(0x16) == false);   // X8R8G8B8
    assert(formatIsCompressed(0x15) == false);   // A8R8G8B8
    // Note: DXT FourCC codes (0x31545844 etc.) are NOT compressed by this function
    // They are handled separately in CreateTexture via is_dxt()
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
    
    // Test formatIsValid - uses INTERNAL format byte (not D3D format!)
    // Internal format 0x01 (X8R8G8B8 internal), flag=false -> true
    assert(formatIsValid(0x01, false, 0) == true);
    // Internal format 0x02 (A8R8G8B8 internal), flag=false -> true
    assert(formatIsValid(0x02, false, 0) == true);
    // Internal format 0x30 (out of range, >0x1c), flag=true -> false
    assert(formatIsValid(0x30, true, 0) == false);
    // mode==2 -> false
    assert(formatIsValid(0x01, true, 2) == false);
    // compressed internal format 0x0e -> false
    assert(formatIsValid(0x0e, true, 0) == false);
    // internal byte > 0x18 (24) -> true (25, 26, etc.)
    assert(formatIsValid(0x19, true, 0) == true);  // 25 > 24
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
