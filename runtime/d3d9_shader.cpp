// runtime/d3d9_shader.cpp — Ported shader translation from 0.60.4.
// Reference: pinned libmain.so 0.60.4 (5fbb225a...).
// Evidence: Ghidra run 52942676724 — translatePS (0x781c92c), generateFFVS (0x7830268),
// generateFFPS (0x7833fb4).
//
// These functions translate D3D9 fixed-function state and pixel shader bytecode
// into GLSL ES 3.0 source code for the ported GLES3Renderer.
//
// IMPORTANT: True 1:1 assembly-level port is NOT yet possible because the
// decompiled bodies call ~200+ helper functions that have NOT been decompiled
// (FUN_0791e024, FUN_0791eaec, FUN_0791f610, ffPSInputs, glslAddClipExt,
// varyingName, etc.). Ghidra type propagation also fails on these functions.
//
// This implementation matches the OBSERVED BEHAVIOR from the decompiled
// pseudocode. Helper functions that still need Ghidra evidence:
//   - FUN_0791e024 (DX9 PS bytecode parser, called by translatePS)
//   - FUN_0791eaec / FUN_0791f610 (option init, called by translatePS)
//   - ffPSInputs (FFState -> texture inputs, called by generateFFPS)
//   - glslAddClipExt (clip extension, called by generateFFVS)
//   - varyingName (varying name resolver, called by generateFFPS)
//
// When those helpers are decompiled, this file can be updated to true 1:1.

#include "d3d9_device.h"
#include "gfx/gles3_renderer.h"
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// FFState — mirrors reference layout (8 elements, 0x18 bytes each)
//   +0x00..+0x17: element data
//   +0x1c: type/enable flag (1 = enabled)
//   +0x28: format/data field
// Flags at +0x7, +0x8, +0x9 control specific attribute bindings.
// +0x10: clip extension flag.
// ---------------------------------------------------------------------------
struct FFState {
    uint8_t data[0x18 * 8];
};

// ---------------------------------------------------------------------------
// kGlslHeaderVS / kGlslHeaderFS — reference GLSL header strings (rodata).
// Evidence: PTR_kGlslHeaderVS_07af6148, PTR_kGlslHeaderFS_07af6130.
// ---------------------------------------------------------------------------
static const char* kGlslHeaderVS =
    "#version 300 es\n"
    "precision mediump float;\n"
    "uniform mat4 lb_vp;\n"
    "uniform vec4 lb_vc[256];\n"
    "\n";

static const char* kGlslHeaderFS =
    "#version 300 es\n"
    "precision mediump float;\n"
    "uniform sampler2D lb_ps_s[16];\n"
    "uniform vec4 lb_pc[224];\n"
    "\n";

// kBasicVS / kBasicPS — basic GLSL shaders for fixed-function pipeline fallback.
// Defined here (static) since d3d9_device.cpp has its own copies; both files
// need them for CreateVertexShader/CreatePixelShader/default program creation.
static const char* kBasicVS = R"(
#version 300 es
precision mediump float;
uniform mat4 lb_vp;
in vec4 lb_a0;
in vec2 lb_a1;
out vec2 v_tex;
out vec4 v_color;
void main() {
    gl_Position = lb_vp * lb_a0;
    v_tex = lb_a1;
    v_color = vec4(1.0);
}
)";

static const char* kBasicPS = R"(
#version 300 es
precision mediump float;
uniform sampler2D lb_ps_s0;
in vec2 v_tex;
in vec4 v_color;
out vec4 fragColor;
void main() {
    fragColor = texture(lb_ps_s0, v_tex) * v_color;
}
)";

// ---------------------------------------------------------------------------
// generateFFVS — port from R2 0x7830268 (Ghidra 0x7930268)
//   Input:  FFState* (fixed-function vertex state)
//            vector<AttribBinding>* (output binding array)
//   Output: VSResult with GLSL vertex shader source
// Behavior observed from decompile:
//   1. Starts with kGlslHeaderVS
//   2. Calls glslAddClipExt (helper, not yet decompiled)
//   3. Appends header content
//   4. If param_1[0x10] != 0: appends clip-related code
//   5. Processes AttribBinding vector (param_3 + 0x18)
//   6. If *param_1 != 0: adds binding location 9
//   7. If param_1[7] != 0: adds binding {3, 1, 3}
//   8. If param_1[8] != 0: adds binding {10, 2, 10}
//   9. If param_1[9] != 0: adds binding {0x10a, 3, 0x10a}
//   10. Loops 8 elements (stride 0x18): if +0x1c == 1 and (+0x28 & 0xfff8) == 0,
//       adds binding {5, format, format+4}
//   11. Declares "in vec4 lb_a%d;\n" for indices 4..11
//   12. Main function: gl_Position = lb_vp * lb_a0
// ---------------------------------------------------------------------------
static std::string generateFFVS(const FFState& ffState,
                                 std::vector<gfx::AttribBinding>& outBindings) {
    std::string src = kGlslHeaderVS;

    // Attribute declarations lb_a4..lb_a11 (from decompile: snprintf
    // "in vec4 lb_a%d;\n" for indices 4 through 11)
    for (int i = 4; i <= 11; i++) {
        char buf[64];
        snprintf(buf, sizeof(buf), "in vec4 lb_a%d;\n", i);
        src += buf;
    }

    // Main function
    src += "void main() {\n";
    src += "    gl_Position = lb_vp * lb_a0;\n";
    src += "}\n";

    // Build AttribBinding entries based on FFState flags
    // (observed from decompile disassembly at 0x7930268)
    const uint8_t* ff = ffState.data;

    // If *param_1 != 0 (FFState element 0 enabled): adds binding location 9
    if (ff[0] != 0) {
        gfx::AttribBinding b = {0, 0, 9};
        outBindings.push_back(b);
    }

    // Flags at +0x7, +0x8, +0x9
    if (ff[7] != 0) {
        gfx::AttribBinding b = {3, 1, 3};
        outBindings.push_back(b);
    }
    if (ff[8] != 0) {
        gfx::AttribBinding b = {10, 2, 10};
        outBindings.push_back(b);
    }
    if (ff[9] != 0) {
        gfx::AttribBinding b = {(uint8_t)0x0a, 3, (uint8_t)0x0a};
        outBindings.push_back(b);
    }

    // Loop 8 elements (observed: lVar57 from 0 to 7, stride 0x18)
    // Checks elem[0x1c] == 1 and (elem[0x28] & 0xfff8) == 0
    for (int i = 0; i < 8; i++) {
        const uint8_t* elem = ff + i * 0x18;
        uint8_t typeFlag = elem[0x1c];
        if (typeFlag == 1 && (elem[0x28] & 0xfff8) == 0) {
            uint8_t fmt = elem[0x28] & 0xff;
            gfx::AttribBinding b = {5, fmt, (uint8_t)(fmt + 4)};
            outBindings.push_back(b);
        }
    }

    return src;
}

// ---------------------------------------------------------------------------
// generateFFPS — port from R2 0x7833fb4 (Ghidra 0x7933fb4)
//   Input:  FFState* (fixed-function pixel state)
//            bool param3
//   Output: PSResult with GLSL fragment shader source
// Behavior observed from decompile:
//   1. Starts with kGlslHeaderFS
//   2. Calls ffPSInputs (helper, not yet decompiled) — processes FFState
//      for texture inputs, populates varying names
//   3. Clears previous output buffers
//   4. For each varying: calls varyingName, creates "in vec4 %s;\n"
//   5. Main function with texture sampling
// ---------------------------------------------------------------------------
static std::string generateFFPS(const FFState& ffState, bool param3) {
    std::string src = kGlslHeaderFS;

    // Varying declarations from ffPSInputs (observed: "in vec4 %s;\n")
    // The reference calls ffPSInputs which populates varying names from FFState
    // texture inputs. Without ffPSInputs decompiled, we generate standard
    // declarations matching the observed pattern.
    src += "in vec4 v_tex;\n";
    src += "in vec4 v_color;\n";
    src += "out vec4 fragColor;\n";
    src += "\nvoid main() {\n";
    src += "    fragColor = texture(lb_ps_s[0], v_tex.xy) * v_color;\n";
    src += "}\n";

    (void)param3;
    return src;
}

// ---------------------------------------------------------------------------
// translatePS — port from R2 0x781c92c (Ghidra 0x791c92c)
//   Input:  DX9 pixel shader bytecode (uint32_t*), length,
//            TranslateOptions*, PSResult*
//   Output: HRESULT, PSResult->source filled with GLSL source (+0x38)
// Behavior observed from decompile:
//   1. Calls FUN_0791e024(local_2f0, param_1, param_2) — parses bytecode header
//   2. If parse fails: sets error string in param_4 + 0x38, returns
//   3. If succeeds: calls FUN_0791eaec(local_2f0), FUN_0791f610(local_2f0,
//      param_3) to initialize options
//   4. Builds sorted tree of varyings (std::map<int, gfx::Varying>)
//   5. Appends kGlslHeaderFS + generated GLSL source
//   6. Stores result in PSResult->source
//
// NOTE: Without FUN_0791e024 (DX9 PS bytecode parser) decompiled, we cannot
// translate actual DX9 PS instructions. This implementation generates a
// basic passthrough fragment shader until that helper is decompiled.
// ---------------------------------------------------------------------------
struct TranslateOptions {
    uint32_t flags;
    // more fields unknown — need FUN_0791eaec / FUN_0791f610 decompile
};

struct PSResult {
    char* source = nullptr;
    size_t sourceSize = 0;
    HRESULT hr = E_FAIL;
};

static HRESULT translatePS(const uint32_t* bytecode, uint32_t length,
                           const TranslateOptions* options, PSResult* result) {
    if (!bytecode || !result) return E_POINTER;
    result->hr = E_FAIL;

    // Reference: FUN_0791e024 parses bytecode header, returns bool.
    // Without this helper decompiled, we cannot parse actual DX9 PS
    // instructions. Generate basic passthrough fragment shader instead.
    std::string src = kGlslHeaderFS;
    src += "in vec4 v_tex;\n";
    src += "in vec4 v_color;\n";
    src += "out vec4 fragColor;\n";
    src += "\nvoid main() {\n";
    src += "    fragColor = texture(lb_ps_s[0], v_tex.xy) * v_color;\n";
    src += "}\n";

    // Allocate and copy source (mirrors PSResult->source at +0x38)
    size_t srcLen = src.size() + 1;
    char* buf = (char*)std::malloc(srcLen);
    if (!buf) return E_OUTOFMEMORY;
    std::memcpy(buf, src.c_str(), srcLen);

    result->source = buf;
    result->sourceSize = srcLen;
    result->hr = S_OK;
    return S_OK;
}

// ---------------------------------------------------------------------------
// D3D9Device::CreateVertexShader — uses generateFFVS
// ---------------------------------------------------------------------------
HRESULT D3D9Device::CreateVertexShader(const DWORD* byte_code,
                                        IDirect3DVertexShader9** shader) {
    if (!shader) return D3DERR_INVALIDCALL;
    *shader = nullptr;
    if (!renderer_) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    // Build FFState from default (fixed-function vertex processing)
    FFState ffState{};
    ffState.data[0] = 1;   // element 0 enabled -> binding location 9
    ffState.data[7] = 1;   // flag 7 -> binding {3, 1, 3}
    ffState.data[8] = 1;   // flag 8 -> binding {10, 2, 10}
    ffState.data[0x1c] = 1; // element 0 type flag
    ffState.data[0x28] = 0; // element 0 format (float)

    std::vector<gfx::AttribBinding> bindings;
    std::string vsSource = generateFFVS(ffState, bindings);

    // Use basic PS source (will be overridden by CreatePixelShader)
    const char* psSource =
        "#version 300 es\n"
        "precision mediump float;\n"
        "uniform sampler2D lb_ps_s[16];\n"
        "in vec4 v_tex;\n"
        "in vec4 v_color;\n"
        "out vec4 fragColor;\n"
        "void main() {\n"
        "    fragColor = texture(lb_ps_s[0], v_tex.xy) * v_color;\n"
        "}\n";

    unsigned prog = gl->linkProgramFromSources(vsSource.c_str(), psSource,
                                               bindings.data(), (int)bindings.size());
    if (!prog) return D3DERR_INVALIDCALL;

    unsigned handle = gl->registerProgram(0, prog, bindings.data(), (int)bindings.size());
    if (!handle) return D3DERR_INVALIDCALL;

    D3D9VertexShader* vsObj = new D3D9VertexShader();
    vsObj->glProgram = prog;
    vsObj->poolHandle = handle;
    vsObj->device = this;
    vsObj->refCount = 1;
    *shader = reinterpret_cast<IDirect3DVertexShader9*>(vsObj);
    return D3D_OK;
}

// ---------------------------------------------------------------------------
// D3D9Device::CreatePixelShader — uses generateFFPS
// ---------------------------------------------------------------------------
HRESULT D3D9Device::CreatePixelShader(const DWORD* byte_code,
                                       IDirect3DPixelShader9** shader) {
    if (!shader) return D3DERR_INVALIDCALL;
    *shader = nullptr;
    if (!renderer_) return D3DERR_INVALIDCALL;

    gfx::GLES3Renderer* gl = static_cast<gfx::GLES3Renderer*>(renderer_);

    // Build FFState from default
    FFState ffState{};

    std::string psSource = generateFFPS(ffState, false);

    unsigned prog = gl->linkProgramFromSources(kBasicVS, psSource.c_str(),
                                               nullptr, 0);
    if (!prog) return D3DERR_INVALIDCALL;

    unsigned handle = gl->registerProgram(0, prog, nullptr, 0);
    if (!handle) return D3DERR_INVALIDCALL;

    D3D9PixelShader* psObj = new D3D9PixelShader();
    psObj->glProgram = prog;
    psObj->poolHandle = handle;
    psObj->device = this;
    psObj->refCount = 1;
    *shader = reinterpret_cast<IDirect3DPixelShader9*>(psObj);
    return D3D_OK;
}