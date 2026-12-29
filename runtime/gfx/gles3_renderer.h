/*
 * gfx/gles3_renderer.h — reconstructed gfx::(anon)::GLES3Renderer.
 *
 * Reference: libmain.so (skyrim_gfx-1.9.2b, MD5 72957d797c83dea358fb8f91e8d6f570),
 * factory createGLES3RendererST @ 0x77e6ab8 (alloc 0x4728), vtable @ 0x79f5090,
 * 82 slots.
 *
 * This file ports the program/pipeline path (slots 31..54 and the pool/state
 * helpers they call) 1:1 from the disassembly:
 *   slot 31 0x77efe44   slot 32 0x77efe4c   slot 33 0x77efe6c
 *   slot 34 0x77efe78   slot 35 0x77efeb8   slot 36 0x77f01fc
 *   slot 37 0x77f0210   slot 38 0x77f0250   slot 39 0x77f0660
 *   slot 40 0x77f0840   slot 41 0x77f0ad4   slot 42 0x77f0c50
 *   slot 43 0x77f0ee4   slot 44 0x77f0fc8   slot 45 0x77f10d0 (Renderer default)
 *   slot 46 0x77f1120   slot 47 0x77f12b8   slot 48 0x77f1330 (Renderer default)
 *   slot 49 0x77f1380   slot 50 0x77f1438   slot 51 0x77f1698
 *   slot 52 0x77f1880   slot 53 0x77f1900   slot 54 0x77f1978
 *   slot 76 0x77f40fc
 * Helpers: 0x77fe490 resolveProgramUniforms, 0x77fe854 setSamplerUniform,
 *          0x77fe8ec compileShader, 0x77fe9e0 applyCurrentProgram,
 *          0x77fd940 insertEntry, 0x77fe02c moveAssignEntry, 0x77f4934 ~Entry,
 *          0x77f4a88 gfxLog, 0x77f9b20 syncRasterState,
 *          0x77ff544 flushTextureState, 0x77ffd50 applyVertexAttributes,
 *          0x77ffbc4 postApplyProgram, 0x7800398 recordDraw.
 *
 * NOT yet ported (draw-state / framebuffer subsystem — next analysis step):
 *   0x78007d4 applyDrawState (7.4 KB, per-stage constant/uniform upload),
 *   0x77f9c88 syncFramebufferState (FBO cache + RT bind),
 *   0x7801830 / 0x7801ea4 / 0x7800378 (vertex-state sub-helpers),
 *   0x77f6ba8 / 0x77f68e8 / 0x77f5660 / 0x77f648c (draw command tracker).
 * They are declared and called with their verified observable effects; bodies
 * are marked [TODO-PORT] where the reference is not yet reconstructed.
 */
#pragma once

#include "renderer.h"
#include "gl.h"

#include <cstdio>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace gfx {

class GLES3Renderer : public Renderer {
public:
    GLES3Renderer();
    ~GLES3Renderer() override;

    /* ---- program/pipeline path (slots 31..54) ---- */
    void setVertexDecl(unsigned handle) override;
    void setVertexAttribDesc(unsigned index, uint32_t a, uint32_t b,
                             uint32_t c) override;
    void setVertexState(unsigned value, bool flag) override;
    unsigned createProgramFromSources(const char* vsSource,
                                      const char* fsSource,
                                      const AttribBinding* bindings,
                                      int count) override;
    void deleteProgram(unsigned program) override;
    unsigned slot36() override;
    unsigned createProgramSeparate(int type, const char* source,
                                   const AttribBinding* bindings,
                                   int count) override;
    unsigned createPipeline(unsigned vsHandle, unsigned fsHandle) override;
    unsigned compileSeparateProgram(int type, const char* source,
                                    const AttribBinding* bindings,
                                    int count) override;
    unsigned registerProgram(int type, unsigned program,
                             const AttribBinding* bindings, int count) override;
    unsigned linkProgramFromSources(const char* vsSource,
                                    const char* fsSource,
                                    const AttribBinding* bindings,
                                    int count) override;
    unsigned bindAttribs(unsigned program,
                         const AttribBinding* bindings, int count) override;
    unsigned compileShaderObject(int type, const char* source) override;
    unsigned createProgramObjects(unsigned vs, unsigned fs,
                                  const AttribBinding* bindings,
                                  int count) override;
    /* slot 45 linkShaderObjects and slot 48 programFromBinary use the
     * Renderer default bodies (verified weak/shared at 0x77f10d0/0x77f1330). */
    bool getProgramBinary(unsigned program, ProgramBinary* out,
                          unsigned* format) override;
    unsigned loadProgramBinary(unsigned format, const void* binary,
                               uint64_t size) override;
    void useProgram(unsigned handle) override;
    void setUniform4fv(const char* name, const float* values,
                       int count) override;
    void setFloatConstants(int type, unsigned reg, const float* values,
                           int count) override;
    void setBoolConstants(int type, unsigned reg, const void* values,
                          int count) override;
    void setIntConstants(int type, unsigned reg, const void* values,
                         int count) override;
    void draw(int mode, unsigned first, unsigned count) override;

    /* [V] Slot 76 (0x258): ST = 0x77f40fc: enables the secondary pipeline
     * handle pool and the alternate state-slot flags. */
    void slot76() override;

    /* Factory used by createGLES3RendererST() (0x77e6ab8). */
    static GLES3Renderer* create();

private:
    /* ------------------------------------------------------------------
     * ProgramEntry — 0x188 (392) byte pool element (reference layout).
     * Offsets below are the reference offsets; the C++ member order need
     * not match (only behaviour is ported 1:1).
     * ------------------------------------------------------------------ */
    struct ProgramEntry {
        unsigned program = 0;                  /* +0x00 GL program name */
        bool active = false;                   /* +0x04 */
        std::vector<AttribBinding> bindings;   /* +0x08 */
        int32_t unknown20 = -1;                /* +0x20 */
        std::vector<uint8_t> vec28;            /* +0x28 [UNVERIFIED, always empty so far] */

        int32_t lb_vc = -1, lb_pc = -1, lb_vi = -1,
                lb_pi = -1, lb_vb = -1, lb_pb = -1;   /* +0x40..0x54 locations */
        uint32_t lb_vcSize = 0, lb_pcSize = 0, lb_viSize = 0,
                 lb_piSize = 0, lb_vbSize = 0, lb_pbSize = 0; /* +0x58..0x6c */

        int32_t field80 = -1;                  /* +0x80 (packed with srgb below) */
        int32_t lb_srgb = -1;                  /* +0x88 */
        int32_t lb_clip = -1, lb_clipW = -1, lb_clipN = -1;   /* +0x90..0x98 */
        int32_t lb_bgra = -1, lb_vp = -1, lb_atest = -1;      /* +0xa0..0xa8 */
        float defC0 = 0.0f;                    /* +0xc0 (0.0f in a fresh entry) */
        float negOnes[4] = {-1.0f, -1.0f, -1.0f, -1.0f}; /* +0xc4 */
        float fieldD0 = 0.0f;                  /* +0xd0 (copied by slot 38) */
        std::unordered_map<std::string, int> uniformLoc; /* +0xd8 name->location */
        float one = 1.0f;                      /* +0xf8 */
        float field100 = 0.0f;                 /* +0x100 */

        std::vector<uint8_t> vec110;           /* +0x110 [UNVERIFIED, empty] */
        std::vector<uint8_t> vec128;           /* +0x128 [UNVERIFIED, empty] */
        std::vector<uint8_t> vec140;           /* +0x140 [UNVERIFIED, empty] */
        std::vector<uint8_t> vec158;           /* +0x158 [UNVERIFIED, empty] */

        bool pipelineFlag = false;             /* +0x170 */
        unsigned vsHandle = 0;                 /* +0x174 */
        unsigned fsHandle = 0;                 /* +0x178 */
        unsigned pipelineId = 0;               /* +0x17c */
        uint32_t vsUbSize = 0;                 /* +0x180 */
        uint32_t psUbSize = 0;                 /* +0x184 */
    };
    static_assert(sizeof(AttribBinding) == 3, "AttribBinding is 3 bytes");

    /* Pool handle encoding (verified):
     *   normal   : 1-based index into programs_  (handle = index + 1)
     *   pipeline : 0x40000000 + index into pipelinePrograms_
     * A handle whose (h - 0x40000000) fits in 0xBFFFFFFF is a pipeline handle. */
    static bool isPipelineHandle(unsigned h) {
        return (uint32_t)(h - 0x40000000u) <= 0xBFFFFFFFu;
    }

    ProgramEntry* resolveEntry(unsigned handle);
    ProgramEntry* resolveCurrentEntry();
    /* Inserts `entry` into the pool and returns its handle (ref 0x77fd940). */
    unsigned insertEntry(ProgramEntry entry);
    /* Builds + resolves + inserts a program entry (slots 40/42 core). */
    unsigned registerProgramEntry(unsigned program,
                                  const AttribBinding* bindings, int count,
                                  uint32_t* counter);

    /* program helpers */
    unsigned compileSeparateShader(int glType, const char* source);
    void resolveProgramUniforms(ProgramEntry& e);
    void setSamplerUniform(ProgramEntry& e, int loc, int slot);
    void applyCurrentProgram();
    void growProgramBinary(ProgramBinary* out, size_t delta);
    static void destroyEntry(ProgramEntry& e);

    /* draw-state helpers */
    ProgramEntry* flushTextureState();
    void syncRasterState();                       /* 0x77f9b20 */
    unsigned applyVertexAttributes(ProgramEntry& e, const void* state,
                                   unsigned a, unsigned b); /* 0x77ffd50 */
    void postApplyProgram(ProgramEntry& e, unsigned mask);  /* 0x77ffbc4 */
    void syncFramebufferState();                  /* 0x77f9c88 [PARTIAL] */
    void applyDrawState(ProgramEntry& e, unsigned mask); /* 0x78007d4 [TODO] */
    void recordDraw(unsigned count);              /* 0x7800398 */

    /* ---- program pool (this+0xda8) ---- */
    std::vector<ProgramEntry> programs_;          /* +0xda8 */
    std::vector<int> freePrograms_;               /* +0xdc0 */
    std::vector<ProgramEntry> pipelinePrograms_;  /* +0xdd8 */
    bool pipelineMode_ = false;                   /* +0xdf0 */
    bool flagDa0_ = false;                        /* +0xda0 (slot 76) */
    bool flagD50_ = false;                        /* +0xd50 (slot 76) */
    bool flag900_ = false;                        /* +0x900 (slot 76) */

    /* ---- program/current state ---- */
    bool hasProgramUniform1i_ = false;            /* +0x2e8 */
    bool hasSeparateShaders_ = false;             /* +0x2e9 */
    unsigned separateLimit_ = 0;                  /* +0x2ec (slot 36) */
    bool hasUBO_ = false;                         /* +0x4703 */
    bool hasAnisoParam_ = false;                  /* +0x4701 */
    uint32_t pipelineIdCounter_ = 0;              /* +0x2f0 */
    uint32_t programRegisterCounter_ = 0;         /* +0x2f4 */
    uint32_t pipelineCreateCounter_ = 0;          /* +0x2f8 */
    uint32_t bindProgramCounter_ = 0;             /* +0x2fc */
    unsigned currentHandle_ = 0;                  /* +0xdfc */
    unsigned currentGlProgram_ = 0xFFFFFFFFu;     /* +0x668 (-1 = none cached) */
    bool warnedNoProgram_ = false;                /* +0xed8 */
    /* Pipeline cache (pipelineId -> GL pipeline name). Reference stores it in
     * a heap object at this+0x830 (bucket array +0x60, count +0x68); a flat
     * map is behaviourally identical. */
    std::unordered_map<unsigned, unsigned> pipelineCache_;
    void* contextObj_ = nullptr;                  /* +0x830 (FBO/RT cache obj) */

    /* ---- vertex state slots 31-33 ---- */
    unsigned vertexDeclHandle_ = 0;               /* +0xdf8 */
    uint32_t vertexStateE00_ = 0;                 /* +0xe00 */
    uint8_t vertexStateE04_ = 0;                  /* +0xe04 */
    struct VertexAttribState { uint32_t a, b, c; };
    VertexAttribState attribState_[16];           /* +0xe08, 12 bytes each */

    /* ---- constant registers (slots 51-53) ---- */
    float floatConstants_[2][256][4];             /* +0xedc VS, +0x1edc PS */
    uint8_t boolConstants_[2][16][16];            /* +0x3fe8 VS, +0x40e8 PS */
    int32_t intConstants_[2][16][4];              /* +0x41e8 VS, +0x4228 PS */
    uint32_t floatConstSameCount_ = 0;            /* +0x230 */
    uint32_t constDirtyCount_[2] = {0, 0};        /* +0x4268 VS, +0x426c PS (float) */
    uint32_t boolConstCount_[2] = {0, 0};         /* +0x4270 VS, +0x4274 PS (bool) */
    uint32_t intConstCount_[2] = {0, 0};          /* +0x4278 VS, +0x427c PS (int) */
    uint32_t constMinDirty_[2] = {0xFFFFFFFFu, 0xFFFFFFFFu}; /* +0x67c/+0x680 */
    uint64_t constantEpoch_ = 0;                  /* +0x2ee0 */
    uint64_t regStamp_[2][256];                   /* +0x2ee8 VS, +0x36e8 PS */
    uint64_t blockStamp_[2][16];                  /* +0x3ee8 VS, +0x3f68 PS */

    /* ---- raster state (0x77f9b20) ---- */
    bool rasterStateValid_ = false;               /* +0x8 */
    uint32_t rasterDesired_ = 0;                  /* +0xc */
    uint32_t rasterApplied_ = 0;                  /* +0x14 */

    /* ---- texture/sampler state (0x77ff544) ---- */
    bool textureStateDirty_ = false;              /* +0xc28 */
    unsigned activeTexUnit_ = 0;                  /* +0xc2c */
    struct TextureEntry {
        unsigned name = 0;        /* +0x00 */
        unsigned target = 0;      /* +0x04 */
        uint32_t format = 0;      /* +0x08 */
        uint32_t width = 0;
        uint32_t height = 0;
        uint32_t levels = 0;      /* +0x18 */
        uint32_t field1c = 0;
        uint8_t active = 0;       /* +0x20 */
        int32_t cachedMaxLevel = 0; /* +0x24 */
    };
    struct TexUnitDesc {          /* 28 bytes (0x1c) */
        uint8_t wrapS, wrapT, wrapR;
        uint8_t filterQuality;    /* +0x03 */
        uint8_t magFilter;        /* +0x04 */
        uint8_t mipMode;          /* +0x05 */
        uint8_t aniso;            /* +0x06 */
        uint8_t maxLevelClamp;    /* +0x07 */
        uint8_t pad08;
        uint8_t compareEnable;    /* +0x09 */
        uint8_t pad0a[6];
        unsigned textureHandle;   /* +0x10 */
        uint8_t enabled;          /* +0x14 */
        uint8_t pad15[3];
        unsigned cachedSampler;   /* +0x18 */
    };
    struct UnitBindCache {        /* 12 bytes */
        unsigned texName;         /* +0xb38 + unit*12 */
        unsigned texTarget;       /* +0xb3c */
        unsigned sampler;         /* +0xb40 */
    };
    static_assert(sizeof(TexUnitDesc) == 28, "TexUnitDesc is 28 bytes");
    std::vector<TextureEntry> textures_;          /* +0x8b8 */
    std::vector<TextureEntry> pipelineTextures_;  /* +0x8e8 */
    TexUnitDesc texUnits_[20];                    /* +0x908 */
    UnitBindCache unitCache_[20];                 /* +0xb38 */
    std::unordered_map<uint64_t, unsigned> samplerCache_; /* +0xc38 */

    /* ---- draw command tracker (0x7800398) ---- */
    uint32_t drawCounter_ = 0;                    /* +0x148 */
    uint32_t drawCounterBase_ = 0;                /* +0x14c */
    void* drawTrackerLast_ = nullptr;             /* +0x150 */
    bool drawTrackA_ = false;                     /* +0x249 */
    bool drawTrackB_ = false;                     /* +0x248 */
    uint32_t drawStride_ = 0;                     /* +0x4284 */
    uint32_t flushCount_ = 0;                     /* +0x23c */
    void* cmdVec_ = nullptr;                      /* +0x2d0 */
    void* cmdObj_ = nullptr;                      /* +0x270 */
    void* rtFields_[5] = {nullptr};               /* +0x7c4..0x7f4 (RT ids) */
    uint32_t rtCounter_ = 0;                      /* +0x22c */
};

/* Factory: reference createGLES3RendererST @ 0x77e6ab8 returns a
 * GLES3Renderer*. createGLES3Renderer @ 0x78040e0 returns QRenderer or
 * MTRenderer (both wrap a GLES3Renderer) — landed with those wrappers. */
GLES3Renderer* createGLES3RendererST();

} // namespace gfx
