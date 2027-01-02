/*
 * gfx/gles3_renderer.h — port-owned implementation of 0.60.4 GLES renderer.
 *
 * Reference baseline: pinned libmain.so SHA-256
 * 5fbb225a861de5fd4c2b1414a89592aba09824d5e044191570ac9739f4fb26bc.
 * Ghidra vtable evidence: run 52678661191; slot 31..54 and 76 entry evidence:
 * run 52678844428. Addresses and entries match 0.60.4. This does not prove full
 * behavior parity; audit every method against 0.60.4 pseudocode. Never use
 * 1.9.2b as ABI, layout, offset, or behavior evidence.
 *
 * 0.60.4 slots 31..54 and 76:
 *   31 0x77efe44  32 0x77efe4c  33 0x77efe6c  34 0x77efe78
 *   35 0x77efeb8  36 0x77f01fc  37 0x77f0210  38 0x77f0250
 *   39 0x77f0660  40 0x77f0840  41 0x77f0ad4  42 0x77f0c50
 *   43 0x77f0ee4  44 0x77f0fc8  45 0x77f10d0 (Renderer default)
 *   46 0x77f1120  47 0x77f12b8  48 0x77f1330 (Renderer default)
 *   49 0x77f1380  50 0x77f1438  51 0x77f1698  52 0x77f1880
 *   53 0x77f1900  54 0x77f1978  76 0x77f40fc
 *
 * Incomplete: draw-state, framebuffer, vertex-state, command tracking,
 * D3D9-to-GLES bridge, and exact behavior audit of implemented methods.
 * Bodies marked [TODO-PORT] are not parity implementations.
 */
#pragma once

#include "renderer.h"
#include "gl.h"

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace gfx {

class GLES3Renderer : public Renderer {
public:
    GLES3Renderer();
    ~GLES3Renderer() override;

    bool initialize(void* window, uint32_t width, uint32_t height) override;
    bool initializeBackbufferFbo(uint32_t width, uint32_t height) override;
    void releaseGLResources() override;
    const char* driverInfo() override;
    void getSurfaceSize(int* outW, int* outH) override;
    bool checkSurfaceSize(unsigned width, unsigned height) override;
    void querySurfaceSize(int* outW, int* outH) override;
    bool formatIsValid(unsigned fmt, bool flag, int mode) override;
    void slot09(int target, float scale, Renderer* renderer, int a, int b) override;
    void slot12(unsigned mask, const float* color, float z, unsigned stencil,
                const ClearRect* rects, unsigned rectCount) override;

    /* ---- program/pipeline path (slots 31..54) ---- */
    void setVertexDecl(unsigned handle) override;
    void setVertexAttribDesc(unsigned index, uint32_t a, uint32_t b,
                             uint32_t c) override;
    void setVertexState(unsigned value, bool flag) override;

    /* ---- port-owned pool helpers (F49) ---- */
    unsigned registerVBPool(uint32_t glName, unsigned size,
                            bool dynamic) override;
    void retireVBPool(unsigned handle) override;
    unsigned registerDeclPool(const void* attribs, unsigned count) override;
    void retireDeclPool(unsigned handle) override;
    unsigned registerTexture(uint32_t glName, uint32_t target,
                             uint32_t internalFmt, unsigned width,
                             unsigned height, unsigned levels) override;
    void unregisterTexture(unsigned handle) override;
    void drawIndexed(int mode, unsigned startOffset, unsigned count,
                     unsigned glIndexType) override;
    bool blitSurface(unsigned srcGl, int srcL, int srcT, int srcW, int srcH,
                     unsigned dstGl, int dstL, int dstT, int dstW, int dstH,
                     bool linear) override;
    void slot20(unsigned textureHandle) override;
    void slot21(unsigned unit, uint32_t type, uint32_t value) override;
    void slot22(unsigned unit, unsigned handle) override;
    void slot23(int rtIndex, int field04, int w20, int w24) override;
    void slot24(int field04, int w20, int w24) override;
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
    void deleteTexture(uint32_t glTexture);
    void present();  // swap buffers (EGL/SDL)

    /* [V] Slot 76 (0x258): ST = 0x77f40fc: enables the secondary pipeline
     * handle pool and the alternate state-slot flags. */
    void slot76() override;

    /* Factory used by createGLES3RendererST() (0x77e6ab8). */
    static GLES3Renderer* create();

    /* Find pool handle by raw GL program name. Returns 0 if not found. */
    unsigned findProgramHandle(unsigned glProgram);

    /* UBO fence ring advance (ref FUN_078f97fc) */
    void advanceUboFence();

    /* F58: index buffer state + slot55 draw (defined in .cpp). */
    void setIndexBuffer(unsigned name, GLenum type);
    void drawIndexedElements(int primitiveType, int startIndex, int primCount,
                             int baseVertexIndex, int instanceCount,
                             int flags);
    void commandTracker(uint32_t count) override;
    void updateTrackBStats(); /* F73: ref 0x77f5660 TrackB node update */

    /* Port-owned shader cache state */
    unsigned programCacheKey_ = 0;              /* shader cache key */
    bool programCacheInitialized_ = false;      /* cache key built flag */

    /* Port-owned pipeline cache. Not aliased to the 0.60.4 FBO cache at
     * reference this+0x830; that cache has separate, unported ownership. */
    std::unordered_map<unsigned, unsigned> pipelineCache_;

    /* F73: GL programs compiled by preloadShaders' best-effort scan of
     * <game>/shaders/cache (kept separate from pipelineCache_, which is
     * keyed by pipelineId and holds GL pipeline objects). Freed in
     * releaseGLResources. */
    std::vector<unsigned> preloadedPrograms_;

private:
    /* ------------------------------------------------------------------
     * ProgramEntry — 0x188 (392) byte pool element (reference layout).
     * Offsets below are the reference offsets; the C++ member order need
     * not match (only behaviour is ported 1:1).
     * ------------------------------------------------------------------ */
    struct ProgramEntry {
        unsigned program = 0;                  /* +0x00 GL program name */
        bool active = false;                   /* +0x04 */
        void* attribsBegin = nullptr;          /* +0x08 attribute binding array */
        void* attribsEnd = nullptr;            /* +0x10 */
        void* attribsCap = nullptr;            /* +0x18 */
        uint64_t vertexDeclCacheId = ~uint64_t{0}; /* +0x20 */
        void* vec28Begin = nullptr;            /* +0x28 secondary vector */
        void* vec28End = nullptr;              /* +0x30 */
        void* vec28Cap = nullptr;              /* +0x38 */

        int32_t lb_vc = -1, lb_pc = -1, lb_vi = -1,
                lb_pi = -1, lb_vb = -1, lb_pb = -1;   /* +0x40..0x54 locations */
        uint32_t lb_vcSize = 0, lb_pcSize = 0, lb_viSize = 0,
                 lb_piSize = 0, lb_vbSize = 0, lb_pbSize = 0; /* +0x58..0x6c */

        int32_t constantEpochCache[6] = {};   /* +0x70..+0x84 */
        int32_t lb_srgb = -1;                  /* +0x88 */
        int32_t lb_clip = -1, lb_clipW = -1, lb_clipN = -1;   /* +0x90..+0x98 */
        int32_t clipStateCache = -1;           /* +0x9c */
        int32_t lb_bgra = -1;                  /* +0xa0 */
        int32_t lb_vp = -1;                    /* +0xa4 */
        int32_t lb_atest = -1;                 /* +0xa8 */
        int32_t lbBgraCache = 0;               /* +0xac */
        int32_t viewportWidthCache = 0;        /* +0xb0 */
        int32_t viewportHeightCache = 0;       /* +0xb4 */
        int32_t viewportModeCache = 0;         /* +0xb8 */
        int32_t viewportTargetHeightCache = 0; /* +0xbc */
        int32_t viewportScaledCache = 0;       /* +0xc0 */
        uint32_t viewportVecCache0[2] = {};    /* +0xc4 */
        uint32_t viewportVecCache1[2] = {};    /* +0xcc */
        std::unordered_map<std::string, int> uniformLoc; /* +0xd8 name->location */
        uint64_t unknownF0 = 0;                /* +0xf0 */
        float one = 1.0f;                      /* +0xf8 */
        uint32_t unknownFC = 0;                /* +0xfc */
        uint64_t floatEpochCache[2] = {};      /* +0x100/+0x108, float stage snapshots */

        std::vector<uint8_t> vec110;           /* +0x110 VS float shadow bytes */
        std::vector<uint8_t> vec128;           /* +0x128 PS float shadow bytes */
        std::vector<int32_t> vec140;           /* +0x140 VS register uniform locations */
        std::vector<int32_t> vec158;           /* +0x158 PS register uniform locations */

        bool pipelineFlag = false;             /* +0x170 */
        unsigned vsHandle = 0;                 /* +0x174 */
        unsigned fsHandle = 0;                 /* +0x178 */
        unsigned pipelineId = 0;               /* +0x17c */
        uint32_t vsUbSize = 0;                 /* +0x180 */
        uint32_t psUbSize = 0;                 /* +0x184 */
    };
    static_assert(sizeof(AttribBinding) == 3, "AttribBinding is 3 bytes");
    static_assert(offsetof(ProgramEntry, attribsBegin) == 0x08, "ProgramEntry attribs offset");
    static_assert(offsetof(ProgramEntry, vertexDeclCacheId) == 0x20, "ProgramEntry cache ID offset");
    static_assert(offsetof(ProgramEntry, vec28Begin) == 0x28, "ProgramEntry vec28 offset");
    static_assert(offsetof(ProgramEntry, constantEpochCache) == 0x70,
                  "ProgramEntry epoch cache offset");
    // NOTE: offsets below uniformLoc (std::unordered_map/std::vector members)
    // depend on toolchain libc++/libstdc++ sizes and do not need to match
    // the 0.60.4 reference layout. C++ member offsets need not mirror
    // reference; behavior must match 1:1 (see roadmap). These are kept as
    // documentation only.

    /* Pool handle encoding (verified):
     *   normal   : 1-based index into programs_  (handle = index + 1)
     *   pipeline : 0x40000000 + index into pipelinePrograms_
     * A handle whose (h - 0x40000000) fits in 0xBFFFFFFF is a pipeline handle. */
    static bool isPipelineHandle(unsigned h) {
        return (uint32_t)(h - 0x40000000u) <= 0xBFFFFFFFu;
    }

    struct TextureEntry;
    ProgramEntry* resolveEntry(unsigned handle);
    TextureEntry* resolveTexture(unsigned handle);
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
    void applyDrawState(ProgramEntry& e, unsigned mask); /* 0x78007d4 [PARTIAL] */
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

    /* ---- vertex state slots 31-33 ---- */
    /* ---- vertex buffer pools (0x77ffd50 evidence) ---- */
    struct BufferRecord {
        uint32_t name = 0;           /* +0x00 GL buffer name */
        uint16_t field04 = 0;
        uint16_t field06 = 0;
        uint64_t field08 = 0;
        void* subBufBegin = nullptr; /* +0x10 nested sub-buffer vector */
        void* subBufEnd = nullptr;   /* +0x18 */
        void* subBufCap = nullptr;   /* +0x20 */
        uint8_t valid = 0;           /* +0x28 checked by applyVertexAttributes */
        uint8_t pad29[3] = {};
        uint32_t field2c = 0;
        uint32_t field30 = 0;
        uint32_t baseOffset = 0;     /* +0x34 read as piVar14[0xd] */
        uint32_t field38 = 0;
        uint32_t field3c = 0;
    };
    static_assert(sizeof(BufferRecord) == 0x40, "buffer record stride");

    struct VertexDeclRecord {
        void* attribsBegin = nullptr; /* +0x00 attribute descriptors */
        void* attribsEnd = nullptr;   /* +0x08 */
        uint64_t field10 = 0;
        uint32_t count = 0;           /* +0x18 attribute count */
        uint32_t field1c = 0;
    };
    static_assert(sizeof(VertexDeclRecord) == 0x20, "vertex declaration stride");

    std::vector<BufferRecord> vbPoolRegular_;    /* +0xd08..+0xd10 regular VB pool */
    std::vector<BufferRecord> vbPoolPipeline_;   /* +0xd38..+0xd40 pipeline VB pool */
    std::vector<VertexDeclRecord> declPoolRegular_; /* +0xd58..+0xd60 regular decl pool */
    std::vector<VertexDeclRecord> declPoolPipeline_; /* +0xd88..+0xd90 pipeline decl pool */

    unsigned vertexDeclHandle_ = 0;              /* +0xdf8 */
    uint32_t declHandleCounter_ = 0;             /* ref +0x318 alloc counter */
    uint32_t vertexStateE00_ = 0;                /* +0xe00 */
    uint8_t vertexStateE04_ = 0;                 /* +0xe04 */
    struct VertexAttribState { uint32_t a, b, c; };
    VertexAttribState attribState_[16];          /* +0xe08, 12 bytes each */

    uint32_t attribEnableMask_ = 0;              /* +0x4280 16-bit enable mask */
    uint8_t attribDivisors_[16] = {};            /* +0x4288 per-slot divisor cache */

    struct AttribSlotCache {
        uint32_t bufferName = 0;     /* +0x00 */
        uint32_t size = 0;           /* +0x04 component count */
        uint32_t type = 0;           /* +0x08 GL type */
        uint8_t normalized = 0;      /* +0x0c */
        uint8_t pad0d[3] = {};
        uint32_t stride = 0;         /* +0x10 */
        uint64_t offset = 0;         /* +0x18 pointer offset */
        uint32_t enabled = 0;        /* +0x20 */
        uint8_t constantSet = 0;     /* +0x24 */
        uint8_t pad25[3] = {};
        uint32_t divisor = 0;        /* +0x28 */
    };
    // NOTE: sizeof(AttribSlotCache) depends on toolchain alignment/padding
    // and does not need to match the 0.60.4 reference layout.
    AttribSlotCache attribSlotCache_[16];        /* +0x42a0..+0x44fc per-slot cache */

    /* ---- constant registers (slots 51-53) ---- */
    float floatConstants_[2][256][4];             /* +0xedc VS, +0x1edc PS */
    int32_t boolConstants_[2][16][4];            /* +0x3fe8 VS, +0x40e8 PS; 16 ivec4s per stage */
    static_assert(sizeof(boolConstants_) == 0x200, "reference boolean banks are 0x100 bytes each");
    int32_t intConstants_[2][16];                 /* +0x41e8 VS, +0x4228 PS; 16 scalar ints per stage */
    static_assert(sizeof(intConstants_) == 0x80, "reference integer constant banks are 0x40 bytes each");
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
        uint32_t unknown14 = 0;
        uint32_t levels = 0;      /* +0x18 */
        uint32_t field1c = 0;     /* +0x1c */
        uint8_t active = 0;       /* +0x20 */
        uint8_t pad21[3] = {};
        int32_t cachedMaxLevel = 0; /* +0x24 */
        uint32_t unknown28 = 0;
    };
    static_assert(sizeof(TextureEntry) == 0x2c, "TextureEntry is 44 bytes");
    struct TexUnitDesc {          /* 28 bytes (0x1c) */
        uint8_t wrapS, wrapT, wrapR;
        uint8_t filterQuality;    /* +0x03 */
        uint8_t magFilter;        /* +0x04 */
        uint8_t mipMode;          /* +0x05 */
        uint8_t aniso;            /* +0x06 */
        uint8_t maxLevelClamp;    /* +0x07 */
        uint8_t pad08;
        uint8_t compareEnable;    /* +0x09 */
        uint8_t pad0a[2];
        float unknownFloat0c;     /* +0x0c; compared by slot 21 */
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
    uint32_t textureStageStates_[20][16];         /* +0xb78, per-stage D3DTSS_* values */
    std::unordered_map<uint64_t, unsigned> samplerCache_; /* +0xc38 */

    /* ---- draw command tracker (ref 0x7800398, decoded dis_7800398.txt /
     * dis_77f5660.txt / dis_77f6ba8.txt) ----
     * Reference: a u64-keyed hash table (cmdObj_ +0x270) of per-RT-pair
     * stats. The key (cmdVec_ +0x2d0) is (slot4.field04 << 32) |
     * slot0.field04, refreshed by syncFramebufferState whenever the RT
     * dirty flag (+0x800) is set. Per draw: drawCounter_ (+0x148)++;
     * TrackA (+0x249) updates the node — count (+0x10)++, switches (+0x14)++
     * when the key changed since the last draw (memoised at +0x258), and
     * weighted += max(stride,1) * count; TrackB (+0x248) additionally
     * counts draws whose FBO cache entry matches +0x250 (count +0x18++,
     * weighted +0x20 += max(stride,1) * count). The flags' writers are not
     * decoded; they default off, exactly like a fresh reference process. */
    struct RtStatsNode {
        uint64_t key = 0;
        uint64_t weightedA = 0;   /* TrackA weighted primitive counter */
        uint32_t countA = 0;      /* +0x10: draws for this RT pair */
        uint32_t switchesA = 0;   /* +0x14: key re-binds after another key */
        uint64_t weightedB = 0;   /* TrackB weighted primitive counter */
        uint32_t countB = 0;      /* +0x18: TrackB draws */
    };
    std::unordered_map<uint64_t, RtStatsNode> rtStats_; /* ref cmdObj_ +0x270 */
    uint64_t trackerKey_ = 0;     /* ref +0x2d0: packed slot0/slot4 field04 */
    uint64_t trackerLastKey_ = 0; /* ref +0x258: memoised previous key */
    uint32_t drawCounter_ = 0;                    /* +0x148: draws since last flush */
    uint32_t lastFboId_ = 0;                      /* +0x14c: FBO id at last sync (flush heuristic) */
    void* drawTrackerLast_ = nullptr;             /* +0x150 */
    bool drawTrackA_ = false;                     /* +0x249 */
    bool drawTrackB_ = false;                     /* +0x248 */
    uint32_t drawStride_ = 0;                     /* +0x4284 */
    uint32_t flushCount_ = 0;                     /* +0x23c */
    uint32_t rtCounter_ = 0;                      /* +0x22c */

    /* ---- UBO ring/fence (ref 0x78f97fc / FUN_078f97fc) ---- */
    struct UboFenceEntry {
        GLsync sync = 0;
        uint32_t epoch = 0;
    };
    std::vector<UboFenceEntry> uboFenceRing_;     /* ring buffer for fence syncs */
    size_t uboFenceHead_ = 0;                     /* current write position */
    size_t uboFenceCapacity_ = 0;                 /* allocated capacity */
    uint32_t uboFenceEpoch_ = 0;                  /* epoch counter (ref +0x1e4) */
    bool uboFenceActive_ = false;                 /* ref +0x1d0 flag */

    /* ---- FBO cache for render targets (ref +0x830) ---- */
    struct FboEntry {
        uint32_t rtHandle = 0;        /* render target texture handle */
        uint32_t dsHandle = 0;        /* depth-stencil texture handle */
        uint32_t fbo = 0;             /* GL framebuffer name */
        uint32_t width = 0;
        uint32_t height = 0;
        bool valid = false;
    };
    std::vector<FboEntry> fboCache_;              /* FBO cache */
    uint32_t currentFbo_ = 0;                     /* currently bound FBO */
    /* F50/F73: explicit render-target state driven by the device via
     * slot23/24 (ref: device SetRenderTarget FUN_077cccb0 -> renderer
     * vtable 0xb8; SetDepthStencilSurface FUN_077ccefc -> vtable 0xc0).
     * GL texture names owned by device surfaces; 0 = default framebuffer /
     * no attachment. slot23 now mirrors the ref signature (rtIndex,
     * field04, w20, w24) and keeps the ref's per-slot state array
     * (+0x7c4, 5 slots x 12B) with change detection feeding the +0x800
     * dirty flag; the tracker key packs slot0/slot4 field04 (decoded in
     * F73). The ref's texture-pool depth resolution (+0x7a4) and the
     * viewport/scissor recompute tail are not needed in the port's
     * device-driven flow (viewport is owned by the port's slot5 path, DS
     * is bound explicitly by the device) — documented non-critical. */
    uint32_t rtGlName_ = 0;                       /* color RT texture name (slot0) */
    uint32_t dsGlName_ = 0;                       /* depth-stencil texture name */
    uint32_t backbufferFbo_ = 0;                  /* initial backbuffer FBO */

    // Accessors for D3D9 device (ref FUN_078c983c -> 0x78c983c)
    public:
    uint32_t rtGlName() const { return rtGlName_; }
    uint32_t dsGlName() const { return dsGlName_; }
    struct RtSlotState {
        int32_t field04 = 0;  /* +0x7c4 + slot*0xc */
        int32_t w20 = 0;      /* +0x7c8 */
        int32_t w24 = 0;      /* +0x7cc */
    };
    RtSlotState rtSlotStates_[5];                 /* +0x7c4..0x7f4+0xc */
    bool rtDirtyFlag_ = false;                    /* +0x800 */

    /* F58: index buffer state for slot55 draws. Ref keeps bound index
     * buffer name/type at renderer level; device sets via SetIndices. */
    uint32_t indexBufferName_ = 0;
    GLenum indexBufferType_ = GL_UNSIGNED_SHORT;

    /* F58: Slot 55 (0x77f1ab4): indexed draw with full ref variant logic.
     * primitiveType = D3DPT_*, startIndex/primCount in elements,
     * baseVertexIndex (0 = none), instanceCount (>0 => instanced variant),
     * flags (0 = plain). Ref command tracker (0x7800398) called with the
     * mode transform (tabel @R2 0x4a70cf0: glMode 0-2 -> 4, 3 -> base+1,
     * else base+2) and count. Port: command tracker = recordDraw.
     *
     * Non-critical difference vs reference: GLES3.0 has no
     * glDrawElements*BaseVertex entry point, so baseVertexIndex is applied
     * by adjusting startIndex on the CPU when possible; otherwise it is
     * ignored (documented deviation). Ref variant selection preserved:
     * instanceCount>0 -> glDrawElementsInstanced; else glDrawElements. */
    /* F51: Clear mask state (ref +0x15c/+0x160/+0x164 = current GL caches,
     * +0x858/+0x85d/+0x874 = desired state from SetRenderState). Port:
     * desired defaults permissive (GL defaults) until SetRenderState
     * wiring lands; current initialized to match. */
    uint32_t colorMaskDesired_ = 0xf;             /* ref +0x858 */
    uint32_t depthMaskDesired_ = 1;               /* ref +0x85d */
    uint32_t stencilMaskDesired_ = 0xff;          /* ref +0x874 */
    uint32_t colorMaskCurrent_ = 0xf;             /* ref +0x15c */
    uint32_t depthMaskCurrent_ = 1;               /* ref +0x160 */
    uint32_t stencilMaskCurrent_ = 0xff;          /* ref +0x164 */

    /* Port-side lifecycle state. These members are not a binary overlay of
     * the 0.60.4 renderer object; reference offsets are intentionally omitted
     * until a complete layout/ownership map exists. In 0.60.4, +0x4704 is the
     * backbuffer GL texture name, not a surface-valid flag. */
    void* window_ = nullptr;
    void* glContext_ = nullptr;
    int surfaceWidth_ = 0;
    int surfaceHeight_ = 0;
    bool surfaceSizeValid_ = false;
    /* Reference driverInfo blob sits at renderer+0x45b8. Offsets used by the
     * D3D9 bridge: strings 0/0x40/0xc0; caps 0x120/0x12c/0x134/0x13c/0x148;
     * feature bytes 0x140/0x141/0x143/0x144/0x145/0x146/0x147/0x148;
     * constants-UBO byte 0x14b. Keep enough bytes for all of them. */
    char driverInfo_[0x160] = {};
};

/* Factory: reference createGLES3RendererST @ 0x77e6ab8 returns a
 * GLES3Renderer*. createGLES3Renderer @ 0x78040e0 returns QRenderer or
 * MTRenderer (both wrap a GLES3Renderer) — landed with those wrappers. */
GLES3Renderer* createGLES3RendererST();

} // namespace gfx
