#include <math.h>
#include <stdint.h>
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/character.h"
#include "../engine/rend_dl_inline.h"
#include "port/port.h"
#include "game/part.h"
#include "engine/engine.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "system/sys.h"
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8   gTexAddressTable[];     // 0x80348950 (0x20-byte records, u32 at +0)

extern u8   lbl_80348A10[];     // 0x80348A10 (0x20-byte records, s32 at +0)

extern u32 gTexFormatTable[];       // 0x80348AD0

extern s32  gCachedTexImageAddr[8];    // 0x8040ADF0

extern s32  gCachedTlutIndex[8];    // 0x8040AE10

extern s32  gTextureLoadCounter;       // 0x805FB4B0
}

// C++ linkage, as in small_8015.cpp which defines them.
void Image_RowsToTilesAndFlush(u8* p, u32 unused4, u32 flush);                       // 0x8015A2E8

void Image_Unlock(u8* p, u32 flush);                                    // 0x8015A368

extern "C" {
s32   VideoIsPal50(RendVideo* video);                                 // 0x8015DE24

void  FlushDataCache(u8* base, s32 size);                                // 0x80142ED0

void  Palette_Convert(u8* dst, s32 fmt, u8* src, s32 type, s32 count);    // 0x80149E98

u8*   Image_GetLinearLevel(u8* p, s32 a, s32* out, s32 b);                     // 0x8015A210

u8*   Image_Lock(u8* p);                                      // 0x8015A340

void  Image_AllocData(u8* p, s32 a);                                      // 0x8015A5A4

void  Rend_ResetTexBindCache(void);                                              // 0x8015B7D4

s32   DisplayList_BytesWritten(void* p);                                           // 0x8015BA30

void  RendSetDefaultState(void);

extern "C" u8      sRendDLs[];          // 0x80401108 (display-list buffers, 0x94 bytes each)

extern u8      sRendDLRecords[];    // 0x80401ADC (display-list records, 0x14 bytes each)

extern u8      lbl_80348908[];      // 0x80348908 (GX register table, 0x18 bytes per entry)

extern s32     gUseAltRenderSetup;        // 0x805F9214

extern s32     sRendCurDL;        // 0x805FB4BC (current display list)

extern s32     sRendRecording;        // 0x805FB4C0

extern s32     sRendDLCapacity;        // 0x805FB4C4

extern s32     sRendDLFlushedEnd;        // 0x805FB4C8

extern s32     sRendDLBytesLeft;        // 0x805FB4CC

extern u8*     sRendDLCursor;        // 0x805FB4D0

extern s32     sRendDeferSubmit;        // 0x805FB4D4

extern s32     sRendDeferHead;        // 0x805FB4D8

extern s32     sRendDeferCount;        // 0x805FB4DC

extern s32     sRendKeepDLs;        // 0x805FB4E0

extern s32     sRendKeptDLCount;        // 0x805FB4E8

extern s32     sRendDLBalance;        // 0x805FB4EC

extern s32     gRendZFormat;        // 0x805FB508

extern u8      gGXShadowFlags;        // 0x805FB50C (GX shadow flags byte)

extern u8      gGXShadowMask;        // 0x805FB50D

extern s32     gGXShadowWord;        // 0x805FB514 (GX shadow word)

extern u8  gRendMatrices[];          // 0x80400FF0 (GX state block)

extern f32 gCurrentModelScale;            // 0x805FB510

extern u8    sRendThread[];                                        // 0x8040AEA8

extern s32   sRendQueueWrite;                                         // 0x805FB560

void Rend_ResetGXDefaults(void);                                                   // 0x8015D660

void GXSetVtxDesc(s32 a, s32 b);                                           // 0x8024A3A4

void GXClearVtxDesc(void);                                                   // 0x8024A7E4

void GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);                      // 0x8024A818

void GXInvalidateVtxCache(void);                                                   // 0x8024AC3C

void GXBegin(s32 a, s32 b, s32 c);                                    // 0x8024B974

void GXSetDispCopySrc(s32 x, s32 y, s32 w, s32 h);                             // 0x8024BBE4

void GXSetDispCopyDst(s32 w, u32 h);                                           // 0x8024BC24

u32  GXSetDispCopyYScale(f32 yScale);                                             // 0x8024BC90

void GXSetCopyClear(u8* color, u32 z);                                       // 0x8024BD5C

void GXSetCopyFilter(u32 aa, u8* pattern, s32 vf, u8* vfilter);               // 0x8024BDD4

void fn_8024BFB8(s32 a);                                                  // 0x8024BFB8

void GXCopyDisp(void* fb, s32 clear);                                    // 0x8024BFCC

void GXInvalidateTexAll(void);                                                   // 0x8024CB00

void GXSetColorUpdate(s32 a);                                                  // 0x8024DF28

void GXSetZMode(s32 a, s32 b, s32 c);                                    // 0x8024DF80

void GXSetPixelFmt(s32 a, s32 b);                                           // 0x8024DFE4

void GXSetDither(u32 a);                                                  // 0x8024E08C

void GXSetViewport(f32 left, f32 top, f32 w, f32 h, f32 nearZ, f32 farZ);   // 0x8024E48C

void GXSetScissor(s32 x, s32 y, s32 w, s32 h);                             // 0x8024E4B8

extern u8   gRendVideoMode[];         // 0x8040AE48 (display copy settings)

extern s32  gRendPixelFormat;           // 0x805FB500

extern s32  gRendDither;           // 0x805FB504

extern void* gFrameBuffers[];        // 0x805FB538 (frame buffer pointers)

extern u8   gCopyVerticalFilter[];         // 0x805F9254 (copy vertical filter)

void  Image_ComputeSize(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH);   // 0x8014ACCC

s32   Rend_GetScratchBufferSize(void);                 // 0x80142EE0: size of the renderer's scratch buffer

void* Rend_GetScratchBuffer(void);                 // 0x80142ED4: the renderer's scratch buffer
}

typedef f32 Scalar;

extern "C" {
void Vec3Copy(Vec3* out, const Vec3* v);                        // 0x80052640

void Vec3Assign(Vec3* out, const Vec3* v);                      // 0x80053354

void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);          // 0x80053370

void Vec3Dot(Scalar* out, const Vec3* a, const Vec3* b);        // 0x800549C0

void Vec3MulScalar(Vec3* out, const Vec3* v, const Scalar* s);  // 0x80053224

void ScalarMul(Scalar* out, const Scalar* a, const Scalar* b);  // 0x80058214

void ScalarZero(Scalar* out);                                   // 0x80055E2C

void ScalarSet(Scalar* out, f32 v);                             // 0x80053250

s32  ScalarLess(const Scalar* a, const Scalar* b);              // 0x800533B0

s32  fn_80058BE8(const f32* a, const f32* b);                   // 0x80058BE8 (a > b)

void fn_80052638(void);                                      // 0x80052638 (empty leaf)

u8*  Mtx43_GetTranslation(u8* mtx);                                      // 0x800526D4 (matrix translation)

void Vec3NormalizeInto(Vec3* out, const Vec3* v);                     // 0x8005C158

void Vec3CrossNormalized(Vec3* out, const Vec3* a, const Vec3* b);      // 0x8005A244 (normalised cross product)

void fn_800636A0(void);                                         // 0x800636A0 (no-op scalar ctor)

void  Vec4FromVec3ZeroW(u8* out, u8* v);                               // 0x80082BE0 (plane {v, constant} from a vector)

void  fn_80082F20(u8* out, u8* v);                               // 0x80082F20 (copies 3 floats)

void Vec4Negate(f32* out, f32* in);                            // 0x80082F68 (negated 4-float vector)

f32* fn_80148D70(f32* dst, const f32* src);                     // 0x80148D70 (copies 4 floats, returns dst)

void  fn_8015EC78(u8* out, u8* in);                              // 0x8015EC78 (copies 4 floats)

s32  Frustum_ClassifySphere(u8* view, f32* sphere);                        // 0x8016F648 (sphere vs the six planes: 1 outside, 2 straddling)

void fn_8016EB34(u8* out, u8* v);                               // 0x8016EB34 (*out = v[0])

void fn_8016EB40(u8* out, u8* v);                               // 0x8016EB40 (*out = v[1])

void fn_8016EB60(u8* v, u8* w);                                 // 0x8016EB60 (v[3] = *w)

void View_TransformPoints(const f32* m, f32* out, const f32* in, s32 count);   // 0x8016EB6C

void fn_8016F6F0(f32* out, f32* v);                             // 0x8016F6F0 (out = v[3])

void  fn_8016F718(u8* out, u8* v);                               // 0x8016F718 (dot product with itself)

s32  fn_8016F6FC(const Scalar* a, const Scalar* b);             // 0x8016F6FC (a <= b)

s32  ScalarGreaterEqual(f32* a, f32* b);                               // 0x8016F740 (a >= b)

void fn_8016F778(u8* out, u8* v);                               // 0x8016F778 (*out = v[2])

void  fn_8016F75C(u8* out, u8* x, u8* y, u8* z);                 // 0x8016F75C (out = {*x, *y, *z})

void  ScalarDiv(u8* out, u8* a, u8* b);                        // 0x8016F784 (*out = *a / *b)

void ScalarCopy(u8* out, u8* in);                              // 0x80054840 (copy float)

void Vec3_MinInto(Vec3* out, const Vec3* a, const Vec3* b);      // 0x8016F798 (component-wise min)

void Vec3_MaxInto(Vec3* out, const Vec3* a, const Vec3* b);      // 0x8016F7F0 (component-wise max)

void fn_8016F848(Vec3* out, const Scalar* s);                   // 0x8016F848 (out.y = *s)

extern f32  gViewMatrix[12];       // 0x804010D8 (3x4 matrix)

extern f32  lbl_805FF6B0;           // 0x805FF6B0 (0.0)

extern f32  lbl_805FF6B4;           // 0x805FF6B4 (1.0)

extern f32  lbl_805FF6E4;           // 0x805FF6E4 (direction scale)

s32  Image_InitHeader(u8* target, s32 w, s32 h, s32 fmt, s32 a, s32 b, const char* name);  // 0x801499F8

u32* ColorTable_FillRamp(s32 table, s32 enable);                    // 0x80156F70

void Rend_RegisterDrawSyncHandler(RendVideo* video, s32 a, void (*cb)(void));  // 0x8015D2B8

void fn_80157494(void);                              // 0x80157494

extern u8 gRenderTargetTables[];                            // 0x80401C30 (render target table)

extern const char gRendTargetNames[];                    // 0x803765C0 (target name strings)

extern const char gStrHdrRed[];                    // "hdrRed"

extern const char gStrHdrBlue[];                    // "hdrBlue"

extern void* lbl_805FB528;

extern void* lbl_805FB52C;
}

extern u8 lbl_804DD0F0[];     // global object handle for BumpPool_StaticInit

extern u8 gBumpPoolBlock[];     // bump pool block (see BumpPool_Construct)

extern "C" {
void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

void BumpPool_Construct(u8* p);

void* BumpPool_Dtor(u8* p, s32 del);       // 0x801EE160, dtor of the gBumpPoolBlock pool

extern u8    gAlphaTestFunc;                                       // 0x805F9211 (GX value byte)

extern u8    gGXCopyFilter;                                       // 0x805F9212 (copy filter value)

extern u8    gAlphaTestRef;                                       // 0x805FB50E (GX shadow byte)

extern u32  sRendFrameTag;

extern u32  sRendShownFrameTag;

void   Rend_NextDisplayList(void);                                             // 0x8014DE68

f64    fn_8033F20C(f64 x, f64 y);                                     // 0x8033F20C

extern f32     lbl_805FF0E4;               // 0x805FF0E4 (1.0f)

extern f32     lbl_805FF0EC;               // 0x805FF0EC (0.0f)

extern f32     lbl_805FF0F0;               // 0x805FF0F0 (255.0f)

extern f32     lbl_805FF0F4;               // 0x805FF0F4 (2.0f)

extern f32     lbl_805FF0F8;               // 0x805FF0F8 (5.0f)

extern f32     lbl_805FF0FC;               // 0x805FF0FC (6.0f)

extern f32     lbl_805FF100;               // 0x805FF100 (-4.0f)

extern f32     lbl_805FF104;               // 0x805FF104 (4.0f)

extern f32     lbl_805FF108;               // 0x805FF108 (10.0f)

extern f64     lbl_805FF110;               // 0x805FF110 (0.0625)

void   DisplayList_End(void);                                                  // 0x8014E090

void   DisplayList_Begin(void);                                                  // 0x8014E198

void   Rend_StopKeepingDLs(void);                                                  // 0x8014E2D8

void   DisplayList_DrainDeferred(void);                                                  // 0x8014E2E4

void   Rend_ApplyPendingRenderMode(void);                                                  // 0x80150148

void   ShadowDepthTest_Disable(void);                                                  // 0x801542DC

void   ScreenCapture_RenderLayers(void);                                                  // 0x801598AC

void   ScreenCapture_RenderLayersMode(s32 a);                                                 // 0x80159C60

void   ScreenCapture_BuildDownsampleChain(void);                                                  // 0x8015A02C

extern s32 (*gCanRenderCallback)(void);   // 0x805FB4F4 (optional "can render" callback)

extern s32  gPendingRenderMode;           // 0x805FB520 (pending render-mode change)

extern u8   gFogEnabled;           // 0x805FB524 (fog enable)

extern u8   gRendProjectionIsPerspective;           // 0x805F9230 (fog type: 0 = linear)

extern f32  gRendProjectionNear;           // 0x805F9220 (fog near)

extern f32  gRendProjectionFar;           // 0x805F9224 (fog far)

extern f32  gFogRangeStart;           // 0x805F9228 (fog range start)

extern f32  gFogRangeEnd;           // 0x805F922C (fog range end)

extern u8   gScreenGridPositions[];         // 0x80401C40 (grid positions, 12 bytes each)

extern u8   gScreenGridColors[];         // 0x80403740 (grid colours, 4 bytes each)

extern u8   gCopyFilterPattern[];              // 0x803488F0 (24 byte GX table)

extern s32  gViewportWidth;                // 0x805F9234

extern s32  gViewportHeight;                // 0x805F9238

s32   fn_801EE38C(u8* a3);                       // 0x801EE38C
}

struct View;

extern "C" View* gMainView;   // 0x805FB75C

extern "C" {
void  fn_8016E304(void* cam);                                 // 0x8016E304

void  View_PushCamera(void*);                                     // 0x8016FB20

void  CameraStack_Pop(void*);                                     // 0x80170044

f64   tan(f64 x);                                     // 0x8033F17C

extern void* gCurrentCamera;              // 0x805FB5F8 (current camera)

extern "C" { void PortGxWrite8(u8 v); void PortGxWrite16(u16 v); void PortGxWrite32(u32 v); void PortGxWriteF32(f32 v); }
}

extern "C" void* fn_80330D80(s32);

extern "C" void* fn_80330F50(u8*, u32, s32, s32, s32, s32, s32, s32);

extern "C" void fn_80330E20(void*);

extern "C" {
s32 BumpPool_Advance(u8* arg0, s32 arg1);  // 0x801EE334

void Rend_SetViewportScissor(s32 x, s32 y, s32 x2, s32 y2);  // 0x80156898
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBp(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// Reads the u16 at p + off.
static inline s32 U16(const u8* p, s32 off) { return *(const u16*)(p + off); }

// Plane through `point` with the normal already stored at `plane`.
static inline void PlaneThrough(u8* plane, const Vec3* point) {
    Vec3 n;
    Scalar d;
    fn_80082F20((u8*)&n, plane);
    Vec3Dot(&d, point, &n);
    fn_8016EB60(plane, (u8*)&d);
}

// Side plane: normal = normalised a x b, through `point`.
static inline void SidePlane(u8* plane, const Vec3* a, const Vec3* b, const Vec3* point) {
    Vec3 n;
    f32 p[4];
    Vec3CrossNormalized(&n, a, b);
    Vec4FromVec3ZeroW((u8*)p, (u8*)&n);
    fn_8015EC78(plane, (u8*)p);
    PlaneThrough(plane, point);
}

// dst = a - b (through a temporary, as the original does).
static inline void SubInto(Vec3* dst, const Vec3* a, const Vec3* b) {
    Vec3 t;
    Vec3Sub(&t, a, b);
    Vec3Copy(dst, &t);
}

// One box corner: out = {xs.x, ys.y, zs.z}, picked through the component accessors.
static inline void BoxCorner(Vec3* out, const Vec3* xs, const Vec3* ys, const Vec3* zs) {
    Scalar x, y, z;
    Vec3 t;
    fn_8016F778((u8*)&z, (u8*)zs);
    fn_8016EB40((u8*)&y, (u8*)ys);
    fn_8016EB34((u8*)&x, (u8*)xs);
    fn_8016F75C((u8*)&t, (u8*)&x, (u8*)&y, (u8*)&z);
    Vec3Copy(out, &t);
}

// out = v scaled so that its z becomes `negDist` (projection onto the plane z = negDist).
static inline void ProjectToZ(Vec3* out, const Vec3* v, const Scalar* negDist) {
    Scalar z, ratio, s;
    fn_8016F778((u8*)&z, (u8*)v);
    ScalarDiv((u8*)&ratio, (u8*)negDist, (u8*)&z);
    ScalarCopy((u8*)&s, (u8*)&ratio);
    Vec3MulScalar(out, v, &s);
}

// Clamps a converted colour channel to 0..255.
static inline s32 ClampByte(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

static u32 FloatBits(f32 v) {
    union { f32 f; u32 u; } c;
    c.f = v;
    return c.u;
}

extern "C" {
// Shared helper for the pool allocators below: reserves `size` bytes from gBumpPoolBlock so the
// returned address is a multiple of `align` (a power of two). Returns 0 if the pool is full.
static s32 PoolAllocAligned(s32 size, s32 align) {
    s32 cur = fn_801EE38C(gBumpPoolBlock);
    s32 pad = 0;
    s32 low = (align - 1) & cur;
    if (low != 0) pad = align - low;
    s32 base = BumpPool_Advance(gBumpPoolBlock, size + pad);
    if (base == 0) return 0;
    return base + pad;
}
}

// BP register writes with fixed values.
// 0x80044694
extern "C" s32 Rend_DisableBlend(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000001u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000000u);
    return 0xFE000001;
}

// 0x80044C0C
extern "C" s32 Rend_EnableBlend(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000001u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000001u);
    return 0x41000000;
}

// 0x8010AAE0
extern "C" void Rend_SetBlendSrcAlphaInvSrcAlpha(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000FE0u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x410004A0u);
}

// BP register writes with a value built from the arguments.
// 0x8010AB0C
extern "C" void Rend_SetTex0Wrap(u32 a3, u32 a4) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE00000Fu);
    PortGxWrite8(0x61);
    PortGxWrite32((a3 | 0x80000000u) | (a4 << 2));
}

// 0x80148550
extern "C" void* RendDefaultAllocTemp(s32 a3) { return fn_80330D80(a3); }

// 0x80148554
extern "C" void* RendDefaultRealloc(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    return fn_80330F50(a3, a4, a5, a6, a7, a8, a9, a10);
}

// 0x80148558
extern "C" void RendDefaultFreeAny(u8* a3) { fn_80330E20(a3); }

// 0x80148770
extern "C" void Rend_SetDepthFunc(u32 a3) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE00000Eu);
    PortGxWrite8(0x61);
    PortGxWrite32((a3 << 1) | 0x40000000u);
}

extern "C" {
// 0x80148D94
// Sets the GX clear colour: makes sure the current display list has room (0x1107 bytes), resets the
// shadowed Z/colour-update state if bit 0 of gGXShadowFlags is set, then writes arg0 (4 floats 0..1 as RGBA)
// to the BP register 0x100C.
void GX_SetClearColor(f32* arg0) {
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x1107 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    u8 flags = gGXShadowFlags;
    if (flags & 1) {
        u32 bit1 = flags & 2;
        gGXShadowFlags = (u8)(flags & 0xFE);
        if (bit1) {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380040u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008F8AFu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108F2F0u;
        } else {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008FFFAu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108FFD0u;
        }
    }
    s32 c0 = ClampByte((s32)(lbl_805FF0F0 * arg0[0]));
    s32 c1 = ClampByte((s32)(lbl_805FF0F0 * arg0[1]));
    s32 c2 = ClampByte((s32)(lbl_805FF0F0 * arg0[2]));
    s32 c3 = ClampByte((s32)(lbl_805FF0F0 * arg0[3]));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x100C;
    GXWGFifo._u32 = (u32)(c3 | (c2 << 8) | ((c0 << 24) | (c1 << 16)));
}

// 0x801490AC
// Sets up GX light arg0: position (arg1, transformed by the 3x4 matrix gViewMatrix) and negated
// direction (arg2, rotated by its 3x3 part) are written to light registers 0x60A+/0x60D+, then the
// attenuation triple at 0x604+ (from distance arg3 / scale arg4: linear below 2, pow-based above).
void RendSetLight(s32 arg0, Vec3* arg1, Vec3* arg2, f32 arg3, f32 arg4) {
    f32* m = gViewMatrix;
    s32 base = arg0 * 0x10;
    f32 x = arg1->x;
    f32 y = arg1->y;
    f32 z = arg1->z;
    f32 px = m[9] + ((m[6] * z) + ((m[0] * x) + (m[3] * y)));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60A);
    GXWGFifo._f32 = px;
    f32 py = m[10] + ((m[7] * z) + ((m[1] * x) + (m[4] * y)));
    GXWGFifo._f32 = py;
    f32 pz = m[11] + ((m[8] * z) + ((m[2] * x) + (m[5] * y)));
    GXWGFifo._f32 = pz;
    f32 dx = -arg2->x;
    f32 dy = -arg2->y;
    f32 dz = -arg2->z;
    f32 rx = (m[6] * dz) + ((m[0] * dx) + (m[3] * dy));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60D);
    GXWGFifo._f32 = rx;
    f32 ry = (m[7] * dz) + ((m[1] * dx) + (m[4] * dy));
    f32 rz = (m[8] * dz) + ((m[2] * dx) + (m[5] * dy));
    GXWGFifo._f32 = ry;
    GXWGFifo._f32 = rz;
    f32 a0;
    f32 a1;
    f32 a2;
    if (arg3 < lbl_805FF0F4) {
        a0 = lbl_805FF100 * ((lbl_805FF0F8 * arg4) / lbl_805FF0FC);
        a1 = lbl_805FF104;
        a2 = lbl_805FF0EC;
    } else {
        f32 d = lbl_805FF0E4;
        if (!(arg3 < lbl_805FF0E4)) {
            d = lbl_805FF108;
            if (!(arg3 > lbl_805FF108)) {
                d = arg3;
            }
        }
        a0 = lbl_805FF100 * (f32)fn_8033F20C(lbl_805FF110, (f64)(lbl_805FF0E4 / d));
        a1 = lbl_805FF0EC;
        a2 = lbl_805FF104;
    }
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x604);
    GXWGFifo._f32 = a0;
    GXWGFifo._f32 = a1;
    GXWGFifo._f32 = a2;
}

// 0x8014930C
// Writes the RGBA colour arg1 (4 floats 0..1) for light arg0 to BP register 0x603 + arg0 * 0x10.
void RendSetLightColor(s32 arg0, f32* arg1) {
    s32 base = arg0 * 0x10;
    s32 c0 = ClampByte((s32)(lbl_805FF0F0 * arg1[0]));
    s32 c1 = ClampByte((s32)(lbl_805FF0F0 * arg1[1]));
    s32 c2 = ClampByte((s32)(lbl_805FF0F0 * arg1[2]));
    s32 c3 = ClampByte((s32)(lbl_805FF0F0 * arg1[3]));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = (u16)(base + 0x603);
    GXWGFifo._u32 = (u32)(c3 | (c2 << 8) | ((c0 << 24) | (c1 << 16)));
}

// 0x80149540
// Sets GX shadow flag bit 4 and writes the matching BP command pair.
void GX_SetShadowFlag4(void) {
    if (gGXShadowFlags & 4) {
        return;
    }
    gGXShadowFlags = (u8)(gGXShadowFlags | 4);
    gGXShadowWord = (s32)((u32)gGXShadowWord & 0xFFFFFFBFU);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)gGXShadowWord | 0x43000000U;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)gAlphaTestRef | 0xF3380000U | ((u32)gAlphaTestFunc << 16);
}

// 0x80149594
// When bit 1 of the GX shadow flags is set, clears it and re-sends the matching state block (which one
// depends on whether bit 0 was set).
void GX_ResendVertexDesc(void) {
    u8 flags = gGXShadowFlags;
    if (flags & 2) {
        u32 bit0 = flags & 1;
        gGXShadowFlags = (u8)(flags & 0xFD);
        if (bit0) {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x441;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008F2A4u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108E6F0u;
        } else {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008FFFAu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108FFD0u;
        }
    }
}

// 0x8014970C
// Stores the two GX values; when flag bit 4 is set, also writes the BP command pair.
void Rend_SetAlphaTest(s32 arg0, s32 arg1) {
    gAlphaTestFunc = (u8)arg0;
    gAlphaTestRef = (u8)arg1;
    if (gGXShadowFlags & 4) {
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)(u8)arg1 | 0xF3380000U | ((u32)(u8)arg0 << 16);
    }
}

// 0x80149744
// Stores the filter byte; when flag bit 8 is set, also writes the BP command pair.
void GX_SetCopyFilter(s32 arg0) {
    gGXCopyFilter = (u8)arg0;
    if (gGXShadowFlags & 8) {
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xFE00C000U;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)(u8)arg0 << 14;
    }
}
}

// 0x80149780
extern "C" void Rend_EnableColorAlphaWrite(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000018u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000018u);
}

extern "C" {
// 0x80149B4C
// Initialises a 4bpp texture header (width x height) and fills it from `src` with the two nibbles
// of every byte swapped, row by row; `palette` is uploaded as the 16-entry palette.
void Image_Init4bppSwapped(u8* tex, u8* src, u8* palette, s32 width, s32 height, s32 fmt) {
    s32 stride;
    *(u8*)(tex + 0xB) = 0;
    *(u8*)(tex + 0x8) = 0;
    *(u8*)(tex + 0x9) = 0xB;
    *(u8*)(tex + 0xA) = 4;
    *(u8*)(tex + 0xC) = 6;
    *(u8*)(tex + 0xD) = 2;
    *(u8*)(tex + 0xE) = 0x10;
    *(u16*)(tex + 0x0) = (u16)width;
    *(u16*)(tex + 0x2) = (u16)height;
    Image_AllocData(tex, fmt);
    *(u8*)(tex + 0xB) = (u8)(*(u8*)(tex + 0xB) | 1);
    stride = 0;
    u8* pal = Image_Lock(tex);
    Palette_Convert(pal, 6, palette, 3, 0x10);
    Image_Unlock(tex, 1);
    u8* dst = Image_GetLinearLevel(tex, 0, &stride, 6);
    s32 half = (s32)(((u32)width >> 31) + width) >> 1;
    for (s32 y = 0; y < height; y++) {
        u8* d = dst;
        for (s32 j = 0; j < half; j++) {
            u8 b = *src++;
            *d++ = (u8)((b << 4) | (b >> 4));
        }
        dst = dst + stride;
    }
    Image_RowsToTilesAndFlush(tex, 0, 3);
}

// 0x8014EAF4
// Writes the 24-byte table gCopyFilterPattern to the GX BP registers (0x41/0x11 header, then the
// 0x01..0x04 packed nibble words), a pair of 0xFE masks/0x0F clears, and the 0x43 mode word.
// The stack copy of the table in the original is dead and omitted.
void GX_WriteCopyFilterPattern(void) {
    const u8* t = gCopyFilterPattern;
    u32 w1 = ((u32)t[4] << 16) | ((u32)t[3] << 12) | (((u32)t[2] << 8) | ((u32)t[0] | ((u32)t[1] << 4)))
             | (((u32)t[5] << 20) | 0x01000000);
    u32 w2 = ((u32)t[11] << 20);
    u32 w3 = ((u32)t[9] << 12);
    u32 w4 = ((u32)t[8] << 8);
    u32 w5 = (u32)t[6] | ((u32)t[7] << 4);
    u32 w6 = ((u32)t[10] << 16) | w3;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)gRendDither << 2) | 0x41000000 | 0x4B9;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x11;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = w1;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (w6 | (w4 | w5)) | (w2 | 0x02000000);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)t[16] << 16) | ((u32)t[15] << 12) | (((u32)t[14] << 8) | ((u32)t[12] | ((u32)t[13] << 4)))
                    | (((u32)t[17] << 20) | 0x03000000);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)t[22] << 16) | ((u32)t[21] << 12) | (((u32)t[20] << 8) | ((u32)t[18] | ((u32)t[19] << 4)))
                    | (((u32)t[23] << 20) | 0x04000000);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFEFFFF00;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x0F000000;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFEFFFF00;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x0F000000;
    s32 mode = gRendPixelFormat | 0x40;
    gGXShadowWord = mode;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)mode | 0x43000000;
    gGXShadowFlags = (u8)(gGXShadowFlags & ~4);
}

// 0x8014ED64
// Sets up the GX state for a field-rendered pass (arg0 selects the odd/even field): copy-filter
// registers from the current table entry, a 2D position matrix scaled to the video size, and the
// scissor / copy-clear registers for the field.
void GX_SetupFieldPass(s32 field) {
    s32 pal = VideoIsPal50(&gVideo);
    s32 width = VideoGetWidth(&gVideo);
    s32 height = VideoGetHeight(&gVideo);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x410004BDu;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x211;
    GXWGFifo._u8 = 0x61;
    u8* e = lbl_80348908 + (gUseAltRenderSetup - 1) * 0x18;
    GXWGFifo._u32 = ((u32)e[4] << 16) | ((u32)e[3] << 12) | (((u32)e[2] << 8) | (e[0] | ((u32)e[1] << 4))) |
                    (((u32)e[5] << 20) | 0x01000000u);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)e[10] << 16) | ((u32)e[9] << 12) | (((u32)e[8] << 8) | (e[6] | ((u32)e[7] << 4))) |
                    (((u32)e[11] << 20) | 0x02000000u);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)e[16] << 16) | ((u32)e[15] << 12) | (((u32)e[14] << 8) | (e[12] | ((u32)e[13] << 4))) |
                    (((u32)e[17] << 20) | 0x03000000u);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)e[22] << 16) | ((u32)e[21] << 12) | (((u32)e[20] << 8) | (e[18] | ((u32)e[19] << 4))) |
                    (((u32)e[23] << 20) | 0x04000000u);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFEFFFF00u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x0F000000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFEFFFF00u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x0F000000u;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 5;
    f32 halfH = 0.5f * (f32)height;
    GXWGFifo._u16 = 0x101A;
    f32 halfW = 0.5f * (f32)width;
    GXWGFifo._f32 = halfW;
    GXWGFifo._f32 = (f32)(-halfH);
    GXWGFifo._f32 = 1.6777216e7f;
    GXWGFifo._f32 = 342.0f + halfW;
    GXWGFifo._f32 = 342.0f + halfH;
    GXWGFifo._f32 = 1.6777216e7f;

    s32 top;
    s32 bottom;
    if (field != 0) {
        top = 0x156;
        s32 t = 0x108;
        if (pal == 0) t = (height >> 1) + 2;
        bottom = t + 0x156;
    } else {
        s32 t = 0x102;
        if (pal == 0) t = (height >> 1) - 2;
        top = t + 0x156;
        bottom = height + 0x156;
    }
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((u32)(u16)top | 0x20150000u) | 0x6000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((((u32)(width + 0x155)) << 12) & 0x0FFFF000u) | ((u32)(u16)(bottom - 1) | 0x21000000u);
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((((u32)top) << 9) & 0x01FFFC00u) | 0x59000000u | 0xABu;
    s32 reg = gRendZFormat | 0x42;
    gGXShadowWord = reg;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)reg | 0x43000000u;
    gGXShadowFlags = (u8)(gGXShadowFlags & ~4);
}

// 0x8014FCB8
// Ensures the current display list has room (ends and submits it and starts the next one if not),
// then resets the GX state to defaults and writes the default Z/blend/scissor registers.
void DisplayList_EnsureRoom(void) {
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x15BA > sRendDLFlushedEnd) {
        if (sRendRecording != 0) {
            RendDLEnd((RendDL*)(sRendDLs + sRendCurDL * 0x94));
            s32 rem = 0x24000 - sRendDLFlushedEnd;
            if (rem != 0) {
                FlushDataCache(RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94)) + sRendDLFlushedEnd, rem);
            }
            if (sRendDeferSubmit != 0) {
                sRendDeferCount = sRendDeferCount + 1;
            } else {
                RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14), sRendKeepDLs == 0);
            }
            sRendRecording = 0;
            sRendDLCursor = NULL;
            sRendDLCapacity = 0;
            sRendDLFlushedEnd = 0;
            sRendDLBytesLeft = 0;
            if (sRendKeepDLs != 0) {
                sRendKeptDLCount = sRendKeptDLCount + 1;
            }
            sRendCurDL = sRendCurDL + 1;
            if (sRendCurDL >= 0x11) {
                sRendCurDL = 0;
            }
            if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
                RendThreadSync();
                s32 head = sRendDeferHead;
                s32 count = sRendDeferCount;
                while (count > 0) {
                    RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + head * 0x14), sRendKeepDLs == 0);
                    head = sRendDeferHead + 1;
                    sRendDeferHead = head;
                    if (head >= 0x11) {
                        sRendDeferHead = 0;
                        head = 0;
                    }
                    count = sRendDeferCount - 1;
                    sRendDeferCount = count;
                }
                sRendDeferSubmit = 0;
                sRendDeferHead = 0;
                sRendDeferCount = 0;
            }
            RendWaitFreeDL();
            RendDLBegin((RendDL*)(sRendDLs + sRendCurDL * 0x94), (RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14));
            sRendRecording = 1;
            sRendDLCapacity = 0x24000;
            sRendDLFlushedEnd = 0x24000;
            sRendDLBytesLeft = 0;
            sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94));
            sRendDLBalance = sRendDLBalance - 1;
        }
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    RendSetDefaultState();
    gGXShadowFlags = 0;
    gGXShadowMask = 0;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x103F;
    GXWGFifo._u32 = 0;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE003C00u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x100E;
    GXWGFifo._u32 = 0x442;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x1010;
    GXWGFifo._u32 = 0x442;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x28380000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xC008FFFAu;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xC108FFD0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    s32 reg = gGXShadowWord | 0x40;
    gGXShadowWord = reg;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)reg | 0x43000000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xF33F0000u;
    Rend_ResetTexBindCache();
}

// 0x80150014
// Applies a pending render-mode change (gPendingRenderMode: 1 = reset viewport, 2..3 = full re-setup).
void Rend_ApplyPendingMode(void) {
    if (gPendingRenderMode == 0) {
        return;
    }
    if (gCanRenderCallback != NULL && gCanRenderCallback() == 0) {
        Rend_ApplyPendingRenderMode();
        return;
    }
    if (gPendingRenderMode == 1) {
        GX_WriteCopyFilterPattern();
        s32 h = VideoGetHeight(&gVideo);
        s32 w = VideoGetWidth(&gVideo);
        Rend_SetViewportScissor(0, 0, w, h);
        ScreenCapture_RenderLayers();
        ScreenCapture_BuildDownsampleChain();
        gPendingRenderMode = 0;
    } else if (gPendingRenderMode >= 1 && gPendingRenderMode < 4) {
        DisplayList_End();
        Rend_StopKeepingDLs();
        DisplayList_Begin();
        ScreenCapture_RenderLayersMode(1);
        GX_SetupFieldPass(0);
        DisplayList_End();
        DisplayList_DrainDeferred();
        DisplayList_Begin();
        DisplayList_EnsureRoom();
        ScreenCapture_RenderLayersMode(0);
        GX_WriteCopyFilterPattern();
        s32 h = VideoGetHeight(&gVideo);
        s32 w = VideoGetWidth(&gVideo);
        Rend_SetViewportScissor(0, 0, w, h);
        DisplayList_EnsureRoom();
        ScreenCapture_BuildDownsampleChain();
        gPendingRenderMode = 0;
    }
    DisplayList_EnsureRoom();
    if (gPendingRenderMode == 0) {
        ShadowDepthTest_Disable();
    }
}

// 0x80151264
// Sends the four BP fog-parameter registers (0xEE..0xF1) built from the fog range; sends the
// disabled setting when fog is off.
void GX_SendFogRange(void) {
    if (gFogEnabled == 0) {
        f32 z = 0.0f;
        GxBpWrite(0xEE000000 | (FloatBits(z) >> 12));
        GxBpWrite(0xEF40000F);
        GxBpWrite(0xF0000001);
        GxBpWrite(0xF1000000 | (FloatBits(z) >> 12));
        return;
    }
    if (gRendProjectionIsPerspective != 0) {
        f32 a;       // f3
        f32 b;       // f4
        f32 c;       // f30
        if (gRendProjectionNear == gRendProjectionFar || gFogRangeStart == gFogRangeEnd) {
            a = 0.0f;
            b = 0.5f;
            c = 0.0f;
        } else {
            f32 d0 = gRendProjectionFar - gRendProjectionNear;
            f32 d1 = gFogRangeEnd - gFogRangeStart;
            b = gRendProjectionFar / d0;
            c = gFogRangeStart / d1;
            a = (gRendProjectionFar * gRendProjectionNear) / (d0 * d1);
        }
        s32 e = 1;
        while (b > 1.0f) {
            b *= 0.5f;
            e += 1;
        }
        while (b > 0.0f && b < 0.5f) {
            b *= 2.0f;
            e -= 1;
        }
        f32 s = a / (f32)(1 << e);
        u32 m = FloatToU32(8388638.0f * b);
        GxBpWrite(0xEE000000 | (FloatBits(s) >> 12));
        GxBpWrite(0xEF000000 | m);
        GxBpWrite(0xF0000000 | (u32)e);
        GxBpWrite(0xF1400000 | (FloatBits(c) >> 12));
        return;
    }
    f32 p;
    f32 q;
    if (gRendProjectionNear == gRendProjectionFar || gFogRangeStart == gFogRangeEnd) {
        p = 0.0f;
        q = 0.0f;
    } else {
        f32 d = gFogRangeEnd - gFogRangeStart;
        p = (gRendProjectionFar - gRendProjectionNear) / d;
        q = (gFogRangeStart - gRendProjectionNear) / d;
    }
    GxBpWrite(0xEE000000 | (FloatBits(p) >> 12));
    GxBpWrite(0xEF000000);
    GxBpWrite(0xF0000000);
    GxBpWrite(0xF1500000 | (FloatBits(q) >> 12));
}

// 0x8015150C
// Sets the fog range (a, b) and fog colour (RGBA floats 0..1, clamped to bytes) via BP register
// 0xF2; re-sends the fog parameters when fog is enabled.
void RendSetFog(const f32* v, f32 a, f32 b) {
    s32 r = (s32)(255.0f * v[0]);
    s32 g = (s32)(255.0f * v[1]);
    s32 bl = (s32)(255.0f * v[2]);
    s32 al = (s32)(255.0f * v[3]);
    gFogRangeStart = a;
    gFogRangeEnd = b;
    s32 cr = r < 0 ? 0 : (r > 0xFF ? 0xFF : r);
    s32 cg = g < 0 ? 0 : (g > 0xFF ? 0xFF : g);
    s32 cb = bl < 0 ? 0 : (bl > 0xFF ? 0xFF : bl);
    s32 ca = al < 0 ? 0 : (al > 0xFF ? 0xFF : al);
    u32 packed = (u32)ca | ((u32)cb << 8) | (((u32)cr << 24) | ((u32)cg << 16));
    GxBpWrite((packed >> 8) | 0xF2000000);
    if (gFogEnabled != 0) {
        GX_SendFogRange();
    }
}

// 0x80155724
// Sets the renderer's model matrix (3x4, column order) from m: stores it at +0x58, builds
// view x model into +0x88 (the view matrix is at +0xE8), then loads the result as GX position
// matrix 0 (transposed into +0x10 and sent through the pipe).
void Rend_SetModelMatrix(u8* m) {
    const f32* view = (const f32*)(gRendMatrices + 0xE8);
    f32* model = (f32*)(gRendMatrices + 0x58);
    f32* comb = (f32*)(gRendMatrices + 0x88);
    f32* gx = (f32*)(gRendMatrices + 0x10);

    f32 in[12];
    for (s32 i = 0; i < 12; i++) {
        in[i] = ((const f32*)m)[i];
    }
    f32 c[12];
    for (s32 j = 0; j < 4; j++) {
        for (s32 i = 0; i < 3; i++) {
            f32 r = view[6 + i] * in[3 * j + 2] + (view[i] * in[3 * j] + view[3 + i] * in[3 * j + 1]);
            if (j == 3) {
                r = view[9 + i] + r;
            }
            c[3 * j + i] = r;
        }
    }
    for (s32 i = 0; i < 12; i++) {
        model[i] = in[i];
    }
    gCurrentModelScale = 0.0f;
    for (s32 i = 0; i < 12; i++) {
        comb[i] = c[i];
    }

    EnsureDLRoom(0x10FC);

    for (s32 row = 0; row < 3; row++) {
        for (s32 col = 0; col < 4; col++) {
            gx[row * 4 + col] = comb[col * 3 + row];
        }
    }
    XfHead(0xB, 0);
    for (s32 i = 0; i < 12; i++) {
        GXWGFifo._f32 = gx[i];
    }
}

// 0x80155D70
// Loads the identity matrix into the GX state block gRendMatrices (once; gCurrentModelScale = 1.0
// marks it done): resets the 3x4 matrix at +0x58 and snapshots +0xE8 into +0x88. Makes sure the
// current display list has room (ends and submits it, starts the next one) and writes the
// transposed matrix as a GX matrix load (cmd 0x10, reg 0x0B, 12 floats).
void Rend_LoadIdentityMatrix(void) {
    if (gCurrentModelScale == 1.0f) return;
    f32* m58 = (f32*)(gRendMatrices + 0x58);
    f32* m88 = (f32*)(gRendMatrices + 0x88);
    f32* mE8 = (f32*)(gRendMatrices + 0xE8);
    u8* dls = gRendMatrices + 0x118;
    u8* recs = gRendMatrices + 0xAEC;
    gCurrentModelScale = 1.0f;
    m58[0] = 1.0f;
    m58[1] = 0.0f;
    m58[2] = 0.0f;
    m58[3] = 0.0f;
    m58[4] = 1.0f;
    m58[5] = 0.0f;
    m58[6] = 0.0f;
    m58[7] = 0.0f;
    m58[8] = 1.0f;
    m58[9] = 0.0f;
    m58[10] = 0.0f;
    m58[11] = 0.0f;
    for (s32 i = 0; i < 12; i++) m88[i] = mE8[i];
    if (DisplayList_BytesWritten(dls + sRendCurDL * 0x94) + 0x10FC > sRendDLFlushedEnd) {
        if (sRendRecording != 0) {
            RendDLEnd((RendDL*)(dls + sRendCurDL * 0x94));
            s32 rem = 0x24000 - sRendDLFlushedEnd;
            if (rem != 0) {
                FlushDataCache(RendDLGetBase((RendDL*)(dls + sRendCurDL * 0x94)) + sRendDLFlushedEnd, rem);
            }
            if (sRendDeferSubmit != 0) {
                sRendDeferCount = sRendDeferCount + 1;
            } else {
                RendThreadSubmitDL((RendDLRecord*)(recs + sRendCurDL * 0x14), sRendKeepDLs == 0);
            }
            sRendRecording = 0;
            sRendDLCursor = NULL;
            sRendDLCapacity = 0;
            sRendDLFlushedEnd = 0;
            sRendDLBytesLeft = 0;
            if (sRendKeepDLs != 0) sRendKeptDLCount = sRendKeptDLCount + 1;
            sRendCurDL = sRendCurDL + 1;
            if (sRendCurDL >= 0x11) sRendCurDL = 0;
            if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
                RendThreadSync();
                s32 head = sRendDeferHead;
                s32 count = sRendDeferCount;
                while (count > 0) {
                    RendThreadSubmitDL((RendDLRecord*)(recs + head * 0x14), sRendKeepDLs == 0);
                    head = sRendDeferHead + 1;
                    sRendDeferHead = head;
                    if (head >= 0x11) {
                        sRendDeferHead = 0;
                        head = 0;
                    }
                    count = sRendDeferCount - 1;
                    sRendDeferCount = count;
                }
                sRendDeferSubmit = 0;
                sRendDeferHead = 0;
                sRendDeferCount = 0;
            }
            RendWaitFreeDL();
            RendDLBegin((RendDL*)(dls + sRendCurDL * 0x94), (RendDLRecord*)(recs + sRendCurDL * 0x14));
            sRendRecording = 1;
            sRendDLCapacity = 0x24000;
            sRendDLFlushedEnd = 0x24000;
            sRendDLBytesLeft = 0;
            sRendDLCursor = RendDLGetBase((RendDL*)(dls + sRendCurDL * 0x94));
            sRendDLBalance = sRendDLBalance - 1;
        }
        DisplayList_BytesWritten(dls + sRendCurDL * 0x94);
    }
    f32* out = (f32*)(gRendMatrices + 0x10);
    out[0] = m88[0];
    out[1] = m88[3];
    out[2] = m88[6];
    out[3] = m88[9];
    out[4] = m88[1];
    out[5] = m88[4];
    out[6] = m88[7];
    out[7] = m88[10];
    out[8] = m88[2];
    out[9] = m88[5];
    out[10] = m88[8];
    out[11] = m88[11];
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0xB;
    GXWGFifo._u16 = 0;
    for (s32 i = 0; i < 12; i++) GXWGFifo._f32 = out[i];
}

// 0x801561C0
// Sets the renderer's model matrix to a uniform scale (once per distinct value), combines it with
// the current view matrix into the position matrix and loads that into GX.
void Rend_SetUniformScale(f32 scale) {
    if (gCurrentModelScale == scale) return;
    f32* model = (f32*)(gRendMatrices + 0x58);
    f32* comb = (f32*)(gRendMatrices + 0x88);
    f32* gx = (f32*)(gRendMatrices + 0x10);
    const f32* in = (const f32*)(gRendMatrices + 0xE8);

    gCurrentModelScale = scale;
    model[0] = scale;
    model[1] = 0.0f;
    model[2] = 0.0f;
    model[3] = 0.0f;
    model[4] = scale;
    model[5] = 0.0f;
    model[6] = 0.0f;
    model[7] = 0.0f;
    model[8] = scale;
    model[9] = 0.0f;
    model[10] = 0.0f;
    model[11] = 0.0f;

    f32 c[12];
    for (s32 j = 0; j < 4; j++) {
        for (s32 i = 0; i < 3; i++) {
            f32 v = in[6 + i] * model[3 * j + 2] + (in[i] * model[3 * j] + in[3 + i] * model[3 * j + 1]);
            if (j == 3) {
                v = in[9 + i] + v;
            }
            c[3 * j + i] = v;
        }
    }
    for (s32 i = 0; i < 12; i++) {
        comb[i] = c[i];
    }

    EnsureDLRoom(0x10FC);

    for (s32 row = 0; row < 3; row++) {
        for (s32 col = 0; col < 4; col++) {
            gx[row * 4 + col] = comb[col * 3 + row];
        }
    }
    XfHead(0xB, 0);
    for (s32 i = 0; i < 12; i++) {
        GXWGFifo._f32 = gx[i];
    }
}

// 0x80156898
// Sets the GX viewport and scissor to the clamped rectangle (x, y)-(x2, y2) of the video
// output, and records its size in gViewportWidth / gViewportHeight.
void Rend_SetViewportScissor(s32 x, s32 y, s32 x2, s32 y2) {
    s32 w = VideoGetWidth(&gVideo);
    s32 h = VideoGetHeight(&gVideo);
    s32 left = x & ~(x >> 31);
    s32 top = y & ~(y >> 31);
    if (x2 < left + 1) x2 = left + 1;
    if (y2 < top + 1) y2 = top + 1;
    if (x2 > w) x2 = w;
    if (y2 > h) y2 = h;
    if (left > x2 - 1) left = x2 - 1;
    if (top > y2 - 1) top = y2 - 1;
    s32 rw = x2 - left;
    s32 rh = y2 - top;
    f32 halfW = 0.5f * (f32)rw;
    f32 halfH = -0.5f * (f32)rh;
    f32 cx = 342.0f + 0.5f * (f32)(x2 + left);
    f32 cy = 342.0f + 0.5f * (f32)(top + y2);
    gViewportWidth = rw;
    gViewportHeight = rh;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 5;
    GXWGFifo._u16 = 0x101A;
    GXWGFifo._f32 = halfW;
    GXWGFifo._f32 = halfH;
    GXWGFifo._f32 = 16777216.0f;
    GXWGFifo._f32 = cx;
    GXWGFifo._f32 = cy;
    GXWGFifo._f32 = 16777216.0f;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((((u32)(left + 0x156)) & 0xFFFF) << 12) | (u16)(top + 0x156) | 0x20000000;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = ((((u32)(x2 + 0x155)) & 0xFFFF) << 12) | (u16)(y2 + 0x155) | 0x21000000;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x5902ACAB;
}

// 0x80156AC0
// Fills the 18x32 grid of vertex positions (x in -1..1, y from 1 down, z = 1) and colours (-1)
// when `fill` is non-zero. Returns the position buffer.
u8* Rend_BuildScreenGrid(s32 fill) {
    if (fill != 0) {
        for (s32 row = 0; row < 0x12; row++) {
            f32 y = 1.0f + (-2.0f * (0.05882353f * (f32)row));
            for (s32 i = 0; i < 0x20; i++) {
                s32 n = row * 0x20 + i;
                f32* pos = (f32*)(gScreenGridPositions + n * 0xC);
                pos[0] = (2.0f * (0.032258064f * (f32)i)) - 1.0f;
                pos[1] = y;
                pos[2] = 1.0f;
                *(s32*)(gScreenGridColors + n * 4) = -1;
            }
        }
    }
    return gScreenGridPositions;
}

// 0x80157668
// Creates the renderer's off-screen targets (HDR red/green/blue at screen size, small 256x1
// ramps, quarter/eighth-size blur buffers, a 48x36 target), two 0x1B00-byte buffers and three
// 0x400-byte buffers, then installs the video callback fn_80157494.
void RendInitTargets(void) {
    s32 w = VideoGetWidth(&gVideo);
    s32 h = VideoGetHeight(&gVideo);
    u8* hdr = gRenderTargetTables + 0x9020;
    Image_InitHeader(hdr, w, h, 0x11, 0, 2, gStrHdrRed);  // "hdrRed"
    Image_InitHeader(hdr + 0x20, w, h, 0x11, 0, 2, gRendTargetNames);
    Image_InitHeader(hdr + 0x40, w, h, 0x11, 0, 2, gStrHdrBlue);  // "hdrBlue"
    u8* ramp = gRenderTargetTables + 0x9080;
    for (s32 i = 0; i < 2; i++, ramp += 0x60) {
        Image_InitHeader(ramp, 0x100, 1, 0x16, 0, 2, gRendTargetNames + 0xC);
        Image_InitHeader(ramp + 0x20, 0x100, 1, 0x16, 0, 2, gRendTargetNames + 0x20);
        Image_InitHeader(ramp + 0x40, 0x100, 1, 0x16, 0, 2, gRendTargetNames + 0x30);
    }
    u8* blur = gRenderTargetTables + 0x9140;
    Image_InitHeader(blur, w >> 1, h >> 1, 0x16, 0, 0x12, gRendTargetNames + 0x40);
    Image_InitHeader(blur + 0x20, w >> 2, h >> 2, 0x16, 0, 0x12, gRendTargetNames + 0x4C);
    Image_InitHeader(blur + 0x40, w >> 3, h >> 3, 0x16, 0, 0x12, gRendTargetNames + 0x58);
    Image_InitHeader(gRenderTargetTables + 0x91A0, 0x30, 0x24, 0x16, 0, 2, gRendTargetNames + 0x64);
    lbl_805FB528 = gRendMem->alloc(0x1B00, 0x10, 2, NULL, 0);
    lbl_805FB52C = gRendMem->alloc(0x1B00, 0x10, 2, NULL, 0);
    u8* slot = gRenderTargetTables;
    for (s32 i = 0; i < 3; i++, slot += 4) {
        *(void**)slot = gRendMem->alloc(0x400, 0x10, 3, NULL, 0);
        ColorTable_FillRamp(i, 1);
    }
    Rend_BuildScreenGrid(1);
    Rend_RegisterDrawSyncHandler(&gVideo, 1, fn_80157494);
}

// 0x8015B19C
// Converts a texture's pixel data from GX tiled order to linear rows, in place, for one mip level
// (skipping `skip` levels first). tex: +4 width, +6 height, +9 format, +0xA bits per pixel, +0x18
// pixel data. Each band of rows is rearranged in a scratch buffer and copied back.
void Image_TilesToRows(u8* tex, s32 skip) {
    if (tex[9] == 8) return;
    s32 w = *(u16*)(tex + 4);
    s32 h = *(u16*)(tex + 6);
    u8* data = *(u8**)(tex + 0x18);
    s32 size, stride, outW, outH;
    for (;;) {
        Image_ComputeSize(4, tex[9], w, h, &size, &stride, &outW, &outH);
        if (--skip < 0) break;
        w >>= 1;
        h >>= 1;
        data += size;
    }
    u8 bpp = tex[0xA];
    if (bpp == 0x20) {
        s32 n = stride * 4;
        u8* buf = (n > Rend_GetScratchBufferSize()) ? (u8*)gRendMem->allocTemp((u32)n) : (u8*)Rend_GetScratchBuffer();
        s32 bands = outH >> 2;
        s32 tiles = stride >> 4;
        while (bands-- > 0) {
            u8* src = data;
            for (s32 t = 0; t < tiles; t++) {
                for (s32 k = 0; k < 4; k++) {
                    u8* d = buf + k * stride + t * 0x10;
                    for (s32 j = 0; j < 4; j++) {
                        *(u16*)(d + j * 4) = *(u16*)(src + k * 8 + j * 2);
                        *(u16*)(d + j * 4 + 2) = *(u16*)(src + 0x20 + k * 8 + j * 2);
                    }
                }
                src += 0x40;
            }
            memcpy(data, buf, (u32)n);
            data += n;
        }
        if (n > Rend_GetScratchBufferSize()) gRendMem->freeAny(buf);
    } else if (bpp == 0x10 || bpp == 8) {
        s32 n = stride * 4;
        u8* buf = (n > Rend_GetScratchBufferSize()) ? (u8*)gRendMem->allocTemp((u32)n) : (u8*)Rend_GetScratchBuffer();
        s32 bands = outH >> 2;
        s32 tiles = stride >> 3;
        while (bands-- > 0) {
            u8* src = data;
            for (s32 t = 0; t < tiles; t++) {
                for (s32 k = 0; k < 4; k++) {
                    u8* d = buf + k * stride + t * 8;
                    *(u32*)(d + 0) = *(u32*)(src + k * 8 + 0);
                    *(u32*)(d + 4) = *(u32*)(src + k * 8 + 4);
                }
                src += 0x20;
            }
            memcpy(data, buf, (u32)n);
            data += n;
        }
        if (n > Rend_GetScratchBufferSize()) gRendMem->freeAny(buf);
    } else if (bpp == 4) {
        s32 n = stride * 8;
        u8* buf = (n > Rend_GetScratchBufferSize()) ? (u8*)gRendMem->allocTemp((u32)n) : (u8*)Rend_GetScratchBuffer();
        s32 bands = outH >> 3;
        s32 tiles = stride >> 2;
        while (bands-- > 0) {
            u8* src = data;
            for (s32 t = 0; t < tiles; t++) {
                for (s32 k = 0; k < 8; k++) {
                    *(u32*)(buf + k * stride + t * 4) = *(u32*)(src + k * 4);
                }
                src += 0x20;
            }
            memcpy(data, buf, (u32)n);
            data += n;
        }
        if (n > Rend_GetScratchBufferSize()) gRendMem->freeAny(buf);
    }
}

// 0x8015BBC0
// Resets the GX state for a frame: viewport/scissor to the display size, display copy source and
// destination, copy filter, and (when clear != 0) the copy clear color and the three frame buffer
// clears. Also streams 27 zero words to the FIFO (matrix reset).
void Rend_ResetFrameState(s32 clear) {
    Rend_ResetGXDefaults();
    GXClearVtxDesc();
    GXSetVtxAttrFmt(0, 9, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xA, 0, 4, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    f32 zero = 0.0f;
    GXSetViewport(zero, zero, (f32)U16(gRendVideoMode, 4), (f32)U16(gRendVideoMode, 6), zero, 1.0f);
    GXSetScissor(0, 0, U16(gRendVideoMode, 4), U16(gRendVideoMode, 6));
    u16 yScale = (u16)GXSetDispCopyYScale(1.0f);
    GXSetDispCopySrc(0, 0, U16(gRendVideoMode, 4), U16(gRendVideoMode, 6));
    GXSetDispCopyDst(U16(gRendVideoMode, 4), yScale);
    GXSetCopyFilter(gRendVideoMode[0x19], gRendVideoMode + 0x1A, 0, gCopyVerticalFilter);
    fn_8024BFB8(0);
    s32 a;
    switch (gRendPixelFormat) {
    case 1: a = 1; break;
    case 2: a = 2; break;
    case 3: a = 3; break;
    case 4: a = 4; break;
    case 5: a = 7; break;
    default: a = 0; break;
    }
    s32 b;
    switch ((u32)gRendZFormat) {
    case 8:  b = 1; break;
    case 16: b = 2; break;
    case 24: b = 3; break;
    default: b = 0; break;
    }
    GXSetPixelFmt(a, b);
    GXSetDither((u8)gRendDither);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xA, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXInvalidateVtxCache();
    GXInvalidateTexAll();
    GXBegin(0x90, 0, 3);
    for (s32 i = 0; i < 6; i++) GXWGFifo._f32 = 0.0f;
    GXWGFifo._u32 = 0;
    for (s32 i = 0; i < 8; i++) GXWGFifo._f32 = 0.0f;
    GXWGFifo._u32 = 0;
    for (s32 i = 0; i < 8; i++) GXWGFifo._f32 = 0.0f;
    GXWGFifo._u32 = 0;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 0.0f;
    if (clear != 0) {
        u8 color[4] = {0, 0, 0, 0};
        GXSetCopyClear(color, 0xFFFFFF);
        GXSetZMode(1, 3, 1);
        GXSetColorUpdate(1);
        GXCopyDisp(gFrameBuffers[0], 1);
        GXCopyDisp(gFrameBuffers[0], 1);
        GXCopyDisp(gFrameBuffers[1], 1);
    }
}

// 0x8015E6D0
// Pushes a type-2 record (frame, value) into the 0x40-entry render request ring.
// Only r4 (frame) and r7 (value) are inputs; r3, r5, r6 are overwritten before use.
void RendQueue_PushType2(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 2;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = frame;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x8015E74C
// Same as RendQueue_PushType2 with record type 3.
void RendQueue_PushType3(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value) {
    OSWaitSemaphore((OSSemaphore*)(sRendThread + 0x2618));
    u8* ring = sRendThread + 0x2318;
    s32 idx = sRendQueueWrite;
    s32 next = idx + 1;
    sRendQueueWrite = next;
    u8* rec = ring + idx * 0xC;
    *(s32*)rec = 3;
    *(s32*)(rec + 0x4) = value;
    *(s32*)(rec + 0x8) = frame;
    if (next >= 0x40) {
        sRendQueueWrite = 0;
    }
    OSSignalSemaphore((OSSemaphore*)(sRendThread + 0x2624));
}

// 0x8015EA90
// Waits until the render request queue has 0x40 free slots and the done counter catches up
// with the submitted counter.
void RendQueue_WaitIdle(void) {
    u8* rt = sRendThread;
    while (OSGetSemaphoreCount((OSSemaphore*)(rt + 0x2618)) < 0x40) {
        OSWaitSemaphore((OSSemaphore*)(rt + 0x2630));
    }
    while (sRendShownFrameTag != sRendFrameTag) {
        OSWaitSemaphore((OSSemaphore*)(rt + 0x263C));
    }
}
}

// 0x8015EC78
extern "C" void View_8015EC78(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

extern "C" {
// 0x8016EC2C
// View-volume test of a sphere (sphere = centre xyz + radius) against the perspective view at
// `view`, with the box `box` (min xyz, max xyz) and the direction `dir`. Returns 1 when the sphere
// is outside, 2 when the camera is inside the sphere or on the front side of the plane (point
// `box`, normal `dir`), and otherwise (box corners taken into view space, projected onto the near
// plane and clipped against the view's own near rectangle; no overlap returns 1) rewrites the
// view's frustum corners (+0x120..+0x174) and its six planes (+0xC0..+0x110) around the clipped
// region and returns 2. A non-perspective view (+0x188 == 0) returns 1 at once.
s32 View_TestSphere(u8* view, u8* sphere, u8* dir, u8* box) {
    if (*(s32*)(view + 0x188) == 0) return 1;

    f32 sph[4];
    if (Frustum_ClassifySphere(view, fn_80148D70(sph, (const f32*)sphere)) == 1) return 1;

    Vec3 e1, e2;
    Vec3 pos;
    fn_80052638();
    fn_80052638();
    Vec3Assign(&pos, (const Vec3*)Mtx43_GetTranslation(view));

    // Camera inside the sphere: |pos - centre|^2 <= r^2.
    Vec3 centre, off;
    fn_80082F20((u8*)&centre, sphere);
    Vec3Sub(&off, &pos, &centre);
    Vec3Copy(&e1, &off);
    Scalar r1, r2, r2sq, lenSq;
    fn_8016F6F0(&r1, (f32*)sphere);
    fn_8016F6F0(&r2, (f32*)sphere);
    ScalarMul(&r2sq, &r2, &r1);
    fn_8016F718((u8*)&lenSq, (u8*)&e1);
    if (fn_8016F6FC(&lenSq, &r2sq) != 0) return 2;

    // Camera on the front side of the plane through `box` with normal `dir`.
    Vec3 toBox;
    Vec3Sub(&toBox, &pos, (const Vec3*)box);
    Vec3Copy(&e1, &toBox);
    Scalar zero, dotv;
    ScalarZero(&zero);
    Vec3Dot(&dotv, &e1, (const Vec3*)dir);
    if (ScalarGreaterEqual(&dotv, &zero) != 0) return 2;

    // The eight corners of the box, taken into view space and projected onto the near plane.
    fn_800636A0();
    Vec3 bmin, bmax;
    Vec3Assign(&bmin, (const Vec3*)box);
    Vec3Assign(&bmax, (const Vec3*)(box + 0xC));
    Vec3 corners[8];
    for (s32 i = 0; i < 8; i++) fn_80052638();
    BoxCorner(&corners[0], &bmax, &bmax, &bmin);   // (max.x, max.y, min.z)
    BoxCorner(&corners[1], &bmin, &bmax, &bmin);   // (min.x, max.y, min.z)
    Vec3Copy(&corners[2], &bmin);                  // (min.x, min.y, min.z)
    BoxCorner(&corners[3], &bmax, &bmin, &bmin);   // (max.x, min.y, min.z)
    Vec3Copy(&corners[4], &bmax);                  // (max.x, max.y, max.z)
    BoxCorner(&corners[5], &bmin, &bmax, &bmax);   // (min.x, max.y, max.z)
    BoxCorner(&corners[6], &bmin, &bmin, &bmax);   // (min.x, min.y, max.z)
    BoxCorner(&corners[7], &bmax, &bmin, &bmax);   // (max.x, min.y, max.z)
    View_TransformPoints((const f32*)(view + 0x90), (f32*)corners, (const f32*)corners, 8);

    Scalar negNear;
    ScalarSet(&negNear, -*(f32*)(view + 0x194));
    for (s32 i = 0; i < 8; i++) {
        Vec3 c, t;
        Vec3NormalizeInto(&c, &corners[i]);
        ProjectToZ(&t, &c, &negNear);
        Vec3Copy(&corners[i], &t);
    }
    Vec3 lo, hi;                       // bounds of the projected corners
    Vec3Assign(&lo, &corners[0]);
    Vec3Assign(&hi, &corners[0]);
    for (s32 i = 1; i < 8; i++) {
        Vec3 t;
        Vec3_MinInto(&t, &lo, &corners[i]);
        Vec3Copy(&lo, &t);
        Vec3_MaxInto(&t, &hi, &corners[i]);
        Vec3Copy(&hi, &t);
    }

    // Bounds of the view's own four near corners, in world space.
    Vec3 nearPts[4];
    for (s32 i = 0; i < 4; i++) fn_80052638();
    View_TransformPoints((const f32*)(view + 0x90), (f32*)nearPts, (const f32*)(view + 0x120), 4);
    Vec3 nlo, nhi;
    Vec3Assign(&nlo, &nearPts[0]);
    Vec3Assign(&nhi, &nearPts[0]);
    for (s32 i = 1; i < 4; i++) {
        Vec3 t;
        Vec3_MinInto(&t, &nlo, &nearPts[i]);
        Vec3Copy(&nlo, &t);
        Vec3_MaxInto(&t, &nhi, &nearPts[i]);
        Vec3Copy(&nhi, &t);
    }

    // The two rectangles must overlap in x and in y.
    {
        Scalar a, b;
        fn_8016EB34((u8*)&a, (u8*)&nlo);
        fn_8016EB34((u8*)&b, (u8*)&hi);
        if (ScalarLess(&b, &a) != 0) return 1;
        fn_8016EB34((u8*)&a, (u8*)&nhi);
        fn_8016EB34((u8*)&b, (u8*)&lo);
        if (fn_80058BE8(&b, &a) != 0) return 1;
        fn_8016EB40((u8*)&a, (u8*)&nlo);
        fn_8016EB40((u8*)&b, (u8*)&hi);
        if (ScalarLess(&b, &a) != 0) return 1;
        fn_8016EB40((u8*)&a, (u8*)&nhi);
        fn_8016EB40((u8*)&b, (u8*)&lo);
        if (fn_80058BE8(&b, &a) != 0) return 1;
    }

    // Intersection of the two rectangles, then pushed out to the far plane as well.
    Vec3 t;
    Vec3_MaxInto(&t, &lo, &nlo);
    Vec3Copy(&lo, &t);
    Vec3_MinInto(&t, &hi, &nhi);
    Vec3Copy(&hi, &t);
    Vec3 nearLo, nearHi;
    Vec3NormalizeInto(&nearLo, &lo);
    Vec3NormalizeInto(&nearHi, &hi);
    Scalar negFar;
    ScalarSet(&negFar, -*(f32*)(view + 0x198));
    Vec3 farLo, farHi;
    ProjectToZ(&farLo, &nearLo, &negFar);
    ProjectToZ(&farHi, &nearHi, &negFar);

    // New frustum corners (view space, then moved by the view matrix): near four, far four.
    Scalar y;
    Vec3Copy((Vec3*)(view + 0x120), &hi);
    Vec3Copy((Vec3*)(view + 0x12C), &lo);
    fn_8016EB40((u8*)&y, (u8*)&hi);
    fn_8016F848((Vec3*)(view + 0x12C), &y);
    Vec3Copy((Vec3*)(view + 0x138), &lo);
    Vec3Copy((Vec3*)(view + 0x144), &hi);
    fn_8016EB40((u8*)&y, (u8*)&lo);
    fn_8016F848((Vec3*)(view + 0x144), &y);
    Vec3Copy((Vec3*)(view + 0x150), &farHi);
    Vec3Copy((Vec3*)(view + 0x15C), &farLo);
    fn_8016EB40((u8*)&y, (u8*)&farHi);
    fn_8016F848((Vec3*)(view + 0x15C), &y);
    Vec3Copy((Vec3*)(view + 0x168), &farLo);
    Vec3Copy((Vec3*)(view + 0x174), &farHi);
    fn_8016EB40((u8*)&y, (u8*)&farLo);
    fn_8016F848((Vec3*)(view + 0x174), &y);
    View_TransformPoints((const f32*)view, (f32*)(view + 0x120), (const f32*)(view + 0x120), 8);

    // The six planes, as in the perspective branch of fn_8016E304.
    f32 p[4];
    SubInto(&e1, (Vec3*)(view + 0x174), (Vec3*)(view + 0x150));
    SubInto(&e2, (Vec3*)(view + 0x15C), (Vec3*)(view + 0x150));
    SidePlane(view + 0xC0, &e1, &e2, (Vec3*)(view + 0x150));
    Vec4Negate(p, (f32*)(view + 0xC0));
    fn_8015EC78(view + 0xD0, (u8*)p);
    PlaneThrough(view + 0xD0, (Vec3*)(view + 0x120));
    SubInto(&e1, (Vec3*)(view + 0x168), (Vec3*)(view + 0x15C));
    SubInto(&e2, (Vec3*)(view + 0x12C), (Vec3*)(view + 0x15C));
    SidePlane(view + 0xE0, &e1, &e2, (Vec3*)(view + 0x12C));
    SubInto(&e1, (Vec3*)(view + 0x150), (Vec3*)(view + 0x15C));
    SidePlane(view + 0xF0, &e2, &e1, (Vec3*)(view + 0x12C));
    SubInto(&e1, (Vec3*)(view + 0x150), (Vec3*)(view + 0x174));
    SubInto(&e2, (Vec3*)(view + 0x144), (Vec3*)(view + 0x174));
    SidePlane(view + 0x100, &e1, &e2, (Vec3*)(view + 0x144));
    SubInto(&e1, (Vec3*)(view + 0x168), (Vec3*)(view + 0x174));
    SidePlane(view + 0x110, &e2, &e1, (Vec3*)(view + 0x144));
    return 2;
}

// 0x8016F854
// Projects the point arg2 through the 3x4 plane rows at arg1+0xC0.. (six rows of four floats:
// 0xC0, 0xD0, 0xE0, 0xF0, 0x100, 0x110) and writes three perspective-style ratios
// t = n / (n + m) for row pairs (D,F), (B,A), (E,C) to out[1], out[2], out[0].
void View_ProjectPointRatios(f32* out, u8* arg1, const f32* arg2) {
    f32 x = arg2[0];
    f32 y = arg2[1];
    f32 z = arg2[2];
    f32 tB = (z * *(f32*)(arg1 + 0xD8) + (x * *(f32*)(arg1 + 0xD0) + y * *(f32*)(arg1 + 0xD4))) - *(f32*)(arg1 + 0xDC);
    f32 tA = (z * *(f32*)(arg1 + 0xC8) + (x * *(f32*)(arg1 + 0xC0) + y * *(f32*)(arg1 + 0xC4))) - *(f32*)(arg1 + 0xCC);
    f32 tC = (z * *(f32*)(arg1 + 0xE8) + (x * *(f32*)(arg1 + 0xE0) + y * *(f32*)(arg1 + 0xE4))) - *(f32*)(arg1 + 0xEC);
    f32 tD = (z * *(f32*)(arg1 + 0xF8) + (x * *(f32*)(arg1 + 0xF0) + y * *(f32*)(arg1 + 0xF4))) - *(f32*)(arg1 + 0xFC);
    f32 tE = (z * *(f32*)(arg1 + 0x108) + (x * *(f32*)(arg1 + 0x100) + y * *(f32*)(arg1 + 0x104))) - *(f32*)(arg1 + 0x10C);
    f32 tF = (z * *(f32*)(arg1 + 0x118) + (x * *(f32*)(arg1 + 0x110) + y * *(f32*)(arg1 + 0x114))) - *(f32*)(arg1 + 0x11C);
    out[0] = tE * (1.0f / (tC + tE));
    out[1] = tD * (1.0f / (tD + tF));
    out[2] = tB * (1.0f / (tA + tB));
}

// 0x80174A80
// If the GX shadow flag bit 0x4 is set, clears it and emits the two BP register writes
// (mode word with bit 0x40 set, then 0xF33F0000) to the write-gather pipe.
void GX_ClearShadowFlag4(void) {
    if (gGXShadowFlags & 0x4) {
        gGXShadowFlags = (u8)(gGXShadowFlags & ~0x4);
        s32 v = gGXShadowWord | 0x40;
        gGXShadowWord = v;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)v | 0x43000000u;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xF33F0000u;
    }
}
}

// 0x801759A8
extern "C" void Rend_DisableColorAlphaWrite(void) {
    PortGxWrite8(0x61);
    PortGxWrite32(0xFE000018u);
    PortGxWrite8(0x61);
    PortGxWrite32(0x41000000u);
}

extern "C" {
// 0x801759D0
// Emits two fixed XF/CP register-write groups to the write-gather pipe.
void Rend_DisableChanLighting(void) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x100E;
    GXWGFifo._u32 = 0x400;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x1010;
    GXWGFifo._u32 = 0x400;
}

// 0x80175A0C
// Sends light direction `dir` (transformed by the 3x3 part of gViewMatrix and scaled) to the
// GX transform unit as register block `idx`, followed by three constant vectors.
void GX_LoadLightDirection(s32 idx, const f32* dir) {
    s32 base = idx * 0x10;
    f32 x = dir[0];
    f32 y = dir[1];
    f32 z = dir[2];
    const f32* m = gViewMatrix;
    f32 tx = (m[6] * z) + ((m[0] * x) + (m[3] * y));
    f32 ty = (m[7] * z) + ((m[1] * x) + (m[4] * y));
    f32 tz = (m[8] * z) + ((m[2] * x) + (m[5] * y));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60A);
    GXWGFifo._f32 = tx * lbl_805FF6E4;
    GXWGFifo._f32 = ty * lbl_805FF6E4;
    GXWGFifo._f32 = tz * lbl_805FF6E4;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60D);
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x604);
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x607);
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
}
}

// 0x80175B60
extern "C" void Rend_WriteLightPos(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x60A));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175B8C
extern "C" void Rend_WriteLightDir(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x60D));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175BB8
extern "C" void Rend_WriteLightAngleAttn(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x604));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175BE4
extern "C" void Rend_WriteLightDistAttn(s32 a3, u8* a4, f32 f1, f32 f2, f32 f3) {
    PortGxWrite8(0x10);
    PortGxWrite16(2);
    PortGxWrite16((u16)(u32)(a4 + 0x607));
    PortGxWriteF32(f1);
    PortGxWriteF32(f2);
    PortGxWriteF32(f3);
}

// 0x80175C24
extern "C" void Rend_WriteLightColor(s32 a3, u8* a4, s32 a5) {
    PortGxWrite8(0x10);
    PortGxWrite16(0);
    PortGxWrite16((u16)(u32)(a4 + 0x603));
    PortGxWrite32((u32)a5);
}

extern "C" {
// 0x80177748
// Programs the GX texture state for the record at p: BP loads for the tex size / format / address
// (only when the texture address or generation changed), then the scissor-style size registers.
void GX_LoadTextureState(u8* arg0) {
    GxBp(0xFE000060);
    GxBp(((u32)*(u8*)(arg0 + 0x12) << 5) | 0x80000000u);
    if ((u32)gCachedTexImageAddr[0] != *(u32*)(arg0 + 0x18) || gCachedTlutIndex[0] != 0) {
        gTextureLoadCounter = gTextureLoadCounter + 1;
        u32 cfg = (*(u32*)gTexFormatTable);
        gCachedTexImageAddr[0] = *(s32*)(arg0 + 0x18);
        gCachedTlutIndex[0] = 0;
        u8 tex = *(u8*)(arg0 + 0x13);
        s32 second = *(s32*)(lbl_80348A10 + tex * 0x20);
        GxBp((((u32)*(u8*)(arg0 + 0xF) - 1) & 0xF) << 12 | 0x84000000u);
        GxBp(((u32)*(u16*)(arg0 + 0x4) - 1) | (((u32)*(u16*)(arg0 + 0x6) - 1) << 10) |
             ((u32)*(u8*)(arg0 + 0x10) << 20) | 0x88000000u);
        GxBp((*(u32*)(gTexAddressTable + tex * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
        if (second >= 0) {
            GxBp(((u32)second >> 5) | 0x900D0000u | 0x8000u);
        } else {
            GxBp(0x90000000u);
        }
        GxBp(((*(u32*)(arg0 + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
        if (*(u8*)(arg0 + 0xD) != 0) {
            u32 g = (cfg >> 9) & 0x3FF;
            GxBp(((g | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(arg0 + 0x11) << 10) & 0x3FC00u));
            GxBp(0xFEFFFF00u);
            GxBp(0x0F000000u);
            GxBp(((*(u32*)(arg0 + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
            GxBp(((g | 0x65000000u) & ~0x1FC00u) |
                 ((((s32)*(u8*)(arg0 + 0xD) >> 1) << 10) & 0x1FC00u));
            GxBp(0xFEFFFF00u);
            GxBp(0x0F000000u);
        }
    }
    GxBp(((u32)*(u16*)(arg0 + 0x4) - 1) | 0x30000000u);
    GxBp(((u32)*(u16*)(arg0 + 0x6) - 1) | 0x31000000u);
}

// 0x801D89C8
// Sets the main view's projection from a vertical FOV: stores the FOV scale (+0x18C), aspect
// ratio (+0x190), tan of the half angle (+0x184) and tan*aspect (+0x180), then refreshes the view.
void View_SetProjectionFov(f32 fov) {
    s32 saved = 0;
    if (gCurrentCamera != NULL) {
        saved = 1;
        CameraStack_Pop(gMainView);
    }
    if (VideoGetHeight(&gVideo) > 0) {
        s32 h = VideoGetHeight(&gVideo);
        s32 w = VideoGetWidth(&gVideo);
        f32 scale = 0.63661975f * fov;
        u8* v = (u8*)gMainView;
        *(f32*)(v + 0x18C) = scale;
        f32 aspect = (f32)w / (f32)h;
        *(f32*)(v + 0x190) = aspect;
        f32 t = (f32)tan((f64)(1.5707964f * (0.5f * scale)));
        *(f32*)(v + 0x184) = t;
        *(f32*)(v + 0x180) = t * aspect;
        fn_8016E304(gMainView);
    }
    if (saved != 0) {
        View_PushCamera(gMainView);
    }
}

// 0x801EE334
// Advances the cursor at +0xC by up to arg1 bytes, clamped to the end at +0x10, and moves
// the position at +0x8 by the same amount. Returns the position before the advance, or 0
// when fewer than arg1 bytes remain.
s32 BumpPool_Advance(u8* arg0, s32 arg1) {
    s32 n = arg1;
    if ((u32)(*(s32*)(arg0 + 0x10) - *(s32*)(arg0 + 0xC)) < (u32)n) {
        return 0;
    }
    s32 pos = *(s32*)(arg0 + 0xC);
    u32 limit = *(u32*)(arg0 + 0x10);
    s32 old8 = *(s32*)(arg0 + 0x8);
    if ((u32)(pos + n) > limit) {
        n = (s32)(limit - (u32)pos);
    }
    *(s32*)(arg0 + 0xC) = pos + n;
    *(s32*)(arg0 + 0x8) = old8 + n;
    return old8;
}

// 0x801EFA24
// Pool allocation of a0 bytes aligned to a1 (see PoolAllocAligned).
s32 BumpPool_AllocAligned(s32 a0, s32 a1) {
    return PoolAllocAligned(a0, a1);
}

// 0x801EFB48
// Pool allocation of a0 bytes, 16-byte aligned.
s32 BumpPool_Alloc(s32 a0) {
    return PoolAllocAligned(a0, 16);
}

// 0x801EFC2C
// Initialises the bump pool at gBumpPoolBlock and registers its destructor.
void BumpPool_StaticInit(void) {
    BumpPool_Construct(gBumpPoolBlock);
    __register_global_object(gBumpPoolBlock, (void (*)(void*))BumpPool_Dtor, lbl_804DD0F0);
}
}

#include "game/node_ref.h"

extern "C" {
void     SgPass1_InitDefaults(void* p);                                    // 0x8017A618
}

extern u8*        gSgMem;      // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (p, heap))

extern u8         gPassStateRecords[];    // 0x80412B10 (4 record pointers)

extern "C" {
extern u8        gScreenTextAtlas[];     // 0x80412BC0 (static table)

extern u8*       gVideoModeRecords[];     // 0x805FB620 (per-mode record pointers, index 0..1)

extern s32       gVideoModeIndex;       // 0x805FB634 (current mode index)

extern u8        gVideoModeSelect[];     // 0x805FB638 (video mode selector, read as s32)

extern s32       gScreenTextLineHeight;       // 0x805FB63C

extern s32       gScreenTextCharWidth;       // 0x805FB640

extern s32       gScreenTextCharHeight;       // 0x805FB644
}

extern "C" void GX_SendFogRange(void);

struct RendVideo;

extern s32 gFrameBufferHeight;

extern s32 gFrameBufferWidth;

// The next two flip the same flag in opposite directions and then call the same routine.
// 0x801514D4
extern "C" void Fog_EnableOnce(void) {
    if (gFogEnabled != 0) return;
    gFogEnabled = 1;
    GX_SendFogRange();
}

// 0x801514F0
extern "C" void Fog_Disable(void) {
    if (gFogEnabled == 0) return;
    gFogEnabled = 0;
    GX_SendFogRange();
}

extern "C" {
// 0x80156F70
// Fills the selected 256-entry colour table (opaque black base) with a ramp on one channel:
// table 0 steps the low byte, table 1 the next byte, table 2 the third byte. Does nothing when
// `enable` is 0.
u32* ColorTable_FillRamp(s32 table, s32 enable) {
    u32* p = *(u32**)(gRenderTargetTables + table * 4);   // returned in every case
    if (enable == 0) return p;
    if (table < 0 || table > 2) return p;
    u32 step = (table == 0) ? 1u : (table == 1) ? 0x100u : 0x10000u;
    u32 v = 0xFF000000u;
    for (s32 n = 0; n < 256; n++) {
        p[n] = v;
        v += step;
    }
    return p;
}
}

// 0x8015DE24
extern "C" s32 VideoIsPal50(RendVideo*) { return gFrameBufferHeight == 0x208; }

extern "C" {
// 0x8015DE38
// Returns frame buffer number index.
void* VideoGetFrameBuffer(RendVideo* video, int index) {
    return gFrameBuffers[index];
}
}

// 0x8015DE48
extern "C" s32 VideoGetWidth(RendVideo*) { return gFrameBufferWidth; }

// 0x8015DE50
extern "C" s32 VideoGetHeight(RendVideo*) { return gFrameBufferHeight; }

extern "C" {
// 0x8015DF1C
// Converts one row of n YUYV pixels (2 bytes per pixel: Y, alternating Cb/Cr) to RGB.
// Chroma of the odd pixels is interpolated from the neighbouring pair. fmt 0x13 writes RGB565
// (u16), fmt 0x16 writes 0xFF,R,G,B bytes. The first argument is unused.
void YuyvRowToRgb(void* unused, u8* out, const u8* in, s32 n, s32 fmt) {
    u8 buf[0xC00];
    (void)unused;
    s32 last = n - 2;
    u8* o = buf;
    const u8* s = in;
    if (last > 0) {
        u32 pairs = (u32)(last + 1) >> 1;
        for (u32 k = 0; k < pairs; k++) {
            o[0] = s[0];
            o[1] = s[1];
            o[2] = s[3];
            o[3] = s[2];
            o[4] = (u8)((s32)(s[1] + s[5]) >> 1);
            o[5] = (u8)((s32)(s[3] + s[7]) >> 1);
            s += 4;
            o += 6;
        }
    }
    s32 a = last * 2;
    s32 b = (n - 1) * 2;
    s32 oa = last * 3;
    s32 ob = (n - 1) * 3;
    u8 cb = in[a + 1];
    u8 cr = in[b + 1];
    buf[oa + 0] = in[a];
    buf[oa + 1] = cb;
    buf[oa + 2] = cr;
    buf[ob + 0] = in[b];
    buf[ob + 1] = cb;
    buf[ob + 2] = cr;

    const u8* p = buf;
    for (s32 i = 0; i < n; i++) {
        s32 v = (s32)p[2] - 0x80;
        s32 y = ((s32)p[0] - 0x10) * 0x48C;
        s32 u = (s32)p[1] - 0x80;
        s32 r = (y + v * 0x63C + 0x1F4) / 1000;
        s32 g = (((y - v * 0x32D) - u * 0x187) + 0x1F4) / 1000;
        s32 bl = (y + u * 0x7E2 + 0x1F4) / 1000;
        r = r < 0 ? 0 : (r > 0xFF ? 0xFF : r);
        g = g < 0 ? 0 : (g > 0xFF ? 0xFF : g);
        bl = bl < 0 ? 0 : (bl > 0xFF ? 0xFF : bl);
        if (fmt == 0x13) {
            *(u16*)out = (u16)((bl >> 3) | ((r << 8) & 0xF800) | ((g << 3) & 0xFFE0));
            out += 2;
        } else if (fmt == 0x16) {
            out[0] = 0xFF;
            out[1] = (u8)r;
            out[2] = (u8)g;
            out[3] = (u8)bl;
            out += 4;
        }
        p += 3;
    }
}

// 0x8015EB3C
// Initialises a 0xA0-byte light/fog parameter block: two enable flags, tuning floats
// (0.86, 0.76, 2.0, 0.01) and rows of four floats (axis-aligned unit rows).
void LightFogParams_Init(u8* p) {
    *(u8*)(p + 0x0) = 1;
    *(u8*)(p + 0x1) = 1;
    *(f32*)(p + 0x04) = 1.0f;
    *(f32*)(p + 0x08) = 0.0f;
    *(f32*)(p + 0x0C) = 0.86f;
    *(f32*)(p + 0x10) = 0.76f;
    *(f32*)(p + 0x14) = 2.0f;
    *(f32*)(p + 0x18) = 0.01f;
    *(f32*)(p + 0x1C) = 1.0f;
    *(f32*)(p + 0x20) = 1.0f;
    *(f32*)(p + 0x24) = 1.0f;
    *(f32*)(p + 0x28) = 0.0f;
    *(f32*)(p + 0x2C) = 1.0f;
    *(f32*)(p + 0x30) = 0.0f;
    *(f32*)(p + 0x34) = 0.0f;
    *(f32*)(p + 0x38) = 0.0f;
    *(f32*)(p + 0x3C) = 0.0f;
    *(f32*)(p + 0x40) = 1.0f;
    *(f32*)(p + 0x44) = 1.0f;
    *(f32*)(p + 0x48) = 1.0f;
    *(f32*)(p + 0x4C) = 0.0f;
    *(f32*)(p + 0x50) = 1.0f;
    *(f32*)(p + 0x54) = 1.0f;
    *(f32*)(p + 0x58) = 1.0f;
    *(f32*)(p + 0x5C) = 0.0f;
    *(f32*)(p + 0x60) = 1.0f;
    *(f32*)(p + 0x64) = 0.0f;
    *(f32*)(p + 0x68) = 0.0f;
    *(f32*)(p + 0x6C) = 0.0f;
    *(f32*)(p + 0x70) = 0.0f;
    *(f32*)(p + 0x74) = 1.0f;
    *(f32*)(p + 0x78) = 0.0f;
    *(f32*)(p + 0x7C) = 0.0f;
    *(f32*)(p + 0x80) = 0.0f;
    *(f32*)(p + 0x84) = 0.0f;
    *(f32*)(p + 0x88) = 1.0f;
    *(f32*)(p + 0x8C) = 0.0f;
    *(f32*)(p + 0x90) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0x98) = 0.0f;
    *(f32*)(p + 0x9C) = 0.0f;
}

// 0x8016F648
// Classifies a bounding sphere (xyz + radius at arg1) against the six frustum planes at
// arg0 + 0xC0 (nx, ny, nz, d per plane). Returns 1 when the sphere lies past a plane, 2 when it
// straddles one, otherwise 0.
s32 Frustum_ClassifySphere(u8* arg0, f32* arg1) {
    u8* plane = arg0 + 0xC0;
    s32 result = 0;
    s32 i = 6;
    do {
        f32 dot = (*(f32*)(plane + 0x0) * arg1[0] + *(f32*)(plane + 0x4) * arg1[1]) +
                  *(f32*)(plane + 0x8) * arg1[2];
        f32 dist = dot - *(f32*)(plane + 0xC);
        f32 radius = arg1[3];
        if (dist > radius) {
            return 1;
        }
        if (dist > -radius) {
            result = 2;
        }
        plane += 0x10;
    } while (--i);
    return result;
}

// 0x8017ABB8
// Fills the render-state block with defaults, then sets the byte flags at +0xCFC/+0xD10 from the
// mode index (0..3).
void PassStateRecord_InitDefaults(u8* p, s32 mode) {
    *(s32*)(p + 0x4) = 1;
    *(u8*)(p + 0x14) = 0;
    *(u8*)(p + 0x1C) = 0;
    *(u8*)(p + 0x24) = 1;
    *(u8*)(p + 0x25) = 0xF;
    *(s32*)(p + 0x28) = 1;
    *(s32*)(p + 0x2C) = 0;
    *(s32*)(p + 0x30) = 2;
    *(s32*)(p + 0x34) = 3;
    *(s32*)(p + 0x8) = 1;
    *(s32*)(p + 0x1F4) = 0;
    *(s32*)(p + 0xC) = 2;
    *(u8*)(p + 0x430) = 0;
    *(s32*)(p + 0x434) = 0;
    *(s32*)(p + 0x438) = 0;
    *(s32*)(p + 0x43C) = 0;
    *(s32*)(p + 0x458) = 0xF;
    *(s32*)(p + 0x45C) = 2;
    *(s32*)(p + 0x460) = 0xA;
    *(s32*)(p + 0x464) = 4;
    *(s32*)(p + 0x47C) = 7;
    *(s32*)(p + 0x480) = 1;
    *(s32*)(p + 0x484) = 5;
    *(s32*)(p + 0x488) = 7;
    *(u8*)(p + 0x498) = 1;
    *(s32*)(p + 0x49C) = 0;
    *(s32*)(p + 0x4A0) = 0;
    *(s32*)(p + 0x4A4) = 7;
    *(s32*)(p + 0x4C0) = 0xF;
    *(s32*)(p + 0x4C4) = 8;
    *(s32*)(p + 0x4C8) = 0;
    *(s32*)(p + 0x4CC) = 0xF;
    *(s32*)(p + 0x4E4) = 7;
    *(s32*)(p + 0x4E8) = 4;
    *(s32*)(p + 0x4EC) = 0;
    *(s32*)(p + 0x4F0) = 7;
    switch (mode) {
    case 0:
        *(u8*)(p + 0xCFC) = 0;
        *(u8*)(p + 0xD10) = 0;
        break;
    case 1:
    case 2:
        *(u8*)(p + 0xCFC) = 0;
        break;
    case 3:
        *(u8*)(p + 0xCFC) = 1;
        break;
    }
}

// 0x80182A1C
// Create the four 0xD20-byte records stored in gPassStateRecords and initialise each one.
void PassStateRecords_Create(void) {
    s32 i;
    u8* rec;

    for (i = 0; i < 4; i++) {
        rec = (u8*)(*(void* (**)(u32, u32, u32, u32, u32))gSgMem)(0xD20, 0x10, 0x12, 0, 0);
        *(s32*)(rec + 0x0) = 0;
        SgPass1_InitDefaults(rec);
        *(void**)(gPassStateRecords + i * 4) = rec;
        PassStateRecord_InitDefaults(rec, i);
    }
}

// 0x80188C2C
// Selects the active video mode record: mode 0 is chosen by a height check (>= 0x2D0), modes 2 and 3 always pick record 1.
// On change it refreshes the static table at gScreenTextAtlas and the three derived globals from the record.
void VideoMode_Select(void) {
    s32 sel = *(s32*)gVideoModeSelect;
    s32 want = 0;
    if (sel == 0) {
        if (VideoGetHeight(&gVideo) >= 0x2D0) {
            want = 1;
        }
    } else if (sel == 2 || sel == 3) {
        want = 1;
    }
    if (gVideoModeIndex != want) {
        gVideoModeIndex = want;
        u8* rec = gVideoModeRecords[want];
        if (*(u8**)(gScreenTextAtlas + 0x10) != rec) {
            *(u8**)(gScreenTextAtlas + 0x10) = rec;
            *(s16*)(gScreenTextAtlas + 0x16) = -1;
            *(s16*)(gScreenTextAtlas + 0x14) = -1;
            *(s16*)(gScreenTextAtlas + 0x1A) = 0;
            *(s16*)(gScreenTextAtlas + 0x18) = 0;
        }
        s32 isFirst = ((want - 2) == 0) ? 1 : 0;
        gScreenTextLineHeight = (s32)(*(s8*)(rec + 0x2)) - (isFirst + 1);
        gScreenTextCharWidth = (s32)(*(s8*)(rec + 0x1));
        gScreenTextCharHeight = (s32)(*(s8*)(rec + 0x2));
    }
}

// 0x8019E024
// Converts the RGB triple at c[0..2] to HSV in place (H in degrees at [0], S at [1], V at [2]).
void ColorRgbToHsv(f32* c) {
    f32 r = c[0];
    f32 g = c[1];
    f32 b = c[2];
    f32 mx;
    f32 mn;
    f32 d;

    if (r > g) {
        mx = r;
    } else {
        mx = g;
    }
    if (!(mx > b)) {
        mx = b;
    }
    if (mx == 0.0f) {
        return;
    }
    if (r < g) {
        mn = r;
    } else {
        mn = g;
    }
    if (!(mn < b)) {
        mn = b;
    }
    d = mx - mn;
    if (d == 0.0f) {
        c[0] = 0.0f;
    } else if (mx == r) {
        if (g >= b) {
            c[0] = 60.0f * ((g - b) / d);
        } else {
            c[0] = 360.0f + 60.0f * ((g - b) / d);
        }
    } else if (mx == g) {
        c[0] = 120.0f + 60.0f * ((b - r) / d);
    } else {
        c[0] = 240.0f + 60.0f * ((r - g) / d);
    }
    c[2] = mx;
    c[1] = (mx - mn) / mx;
}

// 0x8019E140
// Converts the HSV triple at c[0..2] to RGB in place.
void ColorHsvToRgb(f32* c) {
    f32 s = c[1];
    f32 v = c[2];
    if (s == 0.0f) {
        c[2] = v;
        c[1] = v;
        c[0] = v;
        return;
    }
    f32 h = c[0] / 60.0f;
    f32 p = v * (1.0f - s);
    s32 sector = (s32)h % 6;
    f32 f = h - (f32)sector;
    f32 q = v * (1.0f - f * s);
    f32 t = v * (1.0f - (1.0f - f) * s);
    switch (sector) {
    case 0:
        c[0] = v;
        c[1] = t;
        c[2] = p;
        break;
    case 1:
        c[0] = q;
        c[1] = v;
        c[2] = p;
        break;
    case 2:
        c[0] = p;
        c[1] = v;
        c[2] = t;
        break;
    case 3:
        c[0] = p;
        c[1] = q;
        c[2] = v;
        break;
    case 4:
        c[0] = t;
        c[1] = p;
        c[2] = v;
        break;
    case 5:
        c[0] = v;
        c[1] = p;
        c[2] = q;
        break;
    }
}
}

#include <stdarg.h>
#include <stdio.h>

extern "C" {
extern s32  gViewportIndex;          // 0x805FB4BC (display list being recorded)

extern s32  gViewportCount;          // 0x805FB4C0 (1 while recording)

extern s32  gFrameBudget;            // 0x805FB4C8 (bytes still needing a cache flush start here)
}

extern "C" {
// 0x8014DE68
// Ends the display list being recorded (flushes its unflushed tail, submits or queues it), advances
// to the next of the 17 display lists (draining the deferred queue when no list is free) and
// begins recording into it. Does nothing when no list is being recorded.
// (The original passes the render-thread object &gRendThreadState as a hidden first argument to the
// Rend* thread calls; the repo's prototypes drop it.)
void Rend_NextDisplayList(void) {
    if (gViewportCount == 0) {
        return;
    }
    RendDLEnd((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    s32 unflushed = 0x24000 - gFrameBudget;
    if (unflushed != 0) {
        FlushDataCache(RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94)) + gFrameBudget, unflushed);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount += 1;
    } else {
        RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14), sRendKeepDLs == 0);
    }
    gViewportCount = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    gFrameBudget = 0;
    sRendDLBytesLeft = 0;
    if (sRendKeepDLs != 0) {
        sRendKeptDLCount += 1;
    }
    gViewportIndex = gViewportIndex + 1;
    if (gViewportIndex >= 0x11) {
        gViewportIndex = 0;
    }
    if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
        RendThreadSync();
        while (sRendDeferCount > 0) {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendDeferHead * 0x14), sRendKeepDLs == 0);
            sRendDeferHead = sRendDeferHead + 1;
            if (sRendDeferHead >= 0x11) {
                sRendDeferHead = 0;
            }
            sRendDeferCount = sRendDeferCount - 1;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
    RendWaitFreeDL();
    RendDLBegin((RendDL*)(sRendDLs + gViewportIndex * 0x94), (RendDLRecord*)(sRendDLRecords + gViewportIndex * 0x14));
    gViewportCount = 1;
    sRendDLCapacity = 0x24000;
    gFrameBudget = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + gViewportIndex * 0x94));
    sRendDLBalance -= 1;
}
}

// 0x8015A340
// Returns the word at +0x1C. Before that, when the byte at +0xD is not 0, sets bit 0x4 of the byte at +0xB;
// when it is 0 the function returns 0 and leaves the flags alone.
extern "C" u8* Image_Lock(u8* a3) {
    if (*(u8*)(a3 + 0xD) == 0) {
        return 0;
    }
    *(u8*)(a3 + 0xB) |= 0x4;
    return *(u8**)(a3 + 0x1C);
}

#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer

extern "C" {
void RendQueue_PushType2(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value);                         // 0x8015E6D0

void RendQueue_PushType3(void* unusedR3, s32 frame, s32 unusedR5, s32 unusedR6, s32 value);                         // 0x8015E74C

extern u8   gTexParamEntries[];         // 0x803765A0 (7-byte texture/copy config entries)

extern s32  lbl_805F9218;           // 0x805F9218

extern u8   gShadowDepthTest;           // 0x805F9231

extern u8   gShadowDepthWrite;           // 0x805F9232

extern s32  gRendFrameCount;           // 0x805FB518 (frame counter)

extern "C" s32  gRendFrameOpen;           // 0x805FB51C
}

extern "C++" void  RendQueue_PushType1(u32 r3, u32 a4, u32 r5, u32 r6, u32 a7);   // 0x8015E654

extern "C" {
void   Vec3SetZero(Vec3* out);                                   // 0x800531A8

s32    Rend_EnableBlend(void);                                        // 0x80044C0C

void   Rend_SetBlendSrcAlphaInvSrcAlpha(void);                                        // 0x8010AAE0

void   Rend_SetTex0Wrap(u32 a, u32 b);                                // 0x8010AB0C

void   GX_EnableCopyFilter(void);                                        // 0x8010AB70

void   Rend_SetDepthFunc(u32 n);                                       // 0x80148770

void   Vec4SetOnes(f32* out);                                    // 0x8014879C

void   Vec4SetZero(f32* out);                                    // 0x801487B4

void   fn_801487CC(const f32* a, const f32* b, const f32* c, const f32* d);   // 0x801487CC

void   GX_SetClearColor(f32* v);                                // 0x80148D94

void   Vec3SetUnitX(Vec3* out);                                   // 0x80149094

void   RendSetLight(s32 idx, Vec3* a, Vec3* b, f32 x, f32 y);   // 0x801490AC

void   RendSetLightColor(s32 idx, f32* color);                   // 0x8014930C

void   GX_LoadXFVec3(s32 idx, const Vec3* v);                      // 0x80149428

void   fn_80149464(s32 idx, s32 a, s32 b);                       // 0x80149464

void   Rend_ClearShadowMaskBit(s32 idx);                                     // 0x80149468

void   Rend_LoadIdentityPostTexMtx(void);                                        // 0x801494B4

void   Rend_SetTex0Filter(s32 a, s32 b);                                // 0x8014950C

void   Fog_Disable(void);                                        // 0x801514F0

void   RendSetFog(const f32* v, f32 a, f32 b);                  // 0x8015150C

void   GX_SetShadowFlag4(void);                                        // 0x80149540

void   GX_ResendVertexDesc(void);                                        // 0x80149594

void   Rend_SetAlphaTest(s32 a, s32 b);                         // 0x8014970C

void   GX_SetCopyFilter(s32 a);                                       // 0x80149744

void   fn_8014977C(f32 v);                                       // 0x8014977C

void   Rend_EnableColorAlphaWrite(void);                                        // 0x80149780

void   fn_801497AC(void);                                        // 0x801497AC

void   RendSetLineWidth(f32 v);                                       // 0x801497B0

void   ShadowDepthTest_Enable(void);                                        // 0x80154294

void   ShadowDepthWrite_Enable(void);                                        // 0x80154318

void   fn_8015428C(s32 a);                                       // 0x8015428C

void   fn_80154290(void);                                       // 0x80154290

void   fn_80154974(void);                                        // 0x80154974

void   Rend_LoadIdentityMatrix(void);                                        // 0x80155D70

void   Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);    // 0x801566E8

void   fn_80156894(s32 i);                                       // 0x80156894
}

extern OSSemaphore gVideoDrawDone;  // 0x8040AE30

extern "C" {
s32   OSWaitSemaphore(OSSemaphore* sem);

s32   fn_80244950(void);                                            // 0x80244950

s32   fn_8024B358(void);                                            // 0x8024B358

extern u8   gRendThreadState[];       // 0x805FB594 (render thread state)

// Writes one BP register load (0x61 command + 32-bit value) to the write-gather pipe.
static inline void BPWrite(u32 v) {
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = v;
}

// Closes the current display list, submits it to the render thread and starts the next one.
static void RendCycleDL(void) {
    RendDLEnd((RendDL*)(sRendDLs + sRendCurDL * 0x94));
    s32 left = 0x24000 - sRendDLFlushedEnd;
    if (left != 0) {
        FlushDataCache(RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94)) + sRendDLFlushedEnd, left);
    }
    if (sRendDeferSubmit != 0) {
        sRendDeferCount += 1;
    } else {
        RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14), sRendKeepDLs == 0);
    }
    sRendRecording = 0;
    sRendDLCursor = NULL;
    sRendDLCapacity = 0;
    sRendDLFlushedEnd = 0;
    sRendDLBytesLeft = 0;
    if (sRendKeepDLs != 0) sRendKeptDLCount += 1;
    s32 next = sRendCurDL + 1;
    sRendCurDL = next;
    if (next >= 0x11) sRendCurDL = 0;
}
}

extern "C" {
// 0x8014855C
// Resets the GX render state to the engine defaults: colours, lights, projection, per-channel
// state and the fixed pipeline switches.
void RendSetDefaultState(void) {
    f32 clear[4], white[4];
    f32 c0[4], c1[4], c2[4], c3[4], c4[4], c5[4];
    Vec3 zero, unit, a, b, c;
    f32 identity[4];

    Rend_SetDepthFunc(3);
    Vec4SetOnes(clear);
    Vec4SetZero(white);
    f32* w0 = fn_80148D70(c0, white);
    f32* x0 = fn_80148D70(c1, clear);
    f32* x1 = fn_80148D70(c2, clear);
    f32* x2 = fn_80148D70(c3, clear);
    fn_801487CC(x2, x1, x0, w0);
    GX_SetClearColor((f32*)(fn_80148D70(c4, white)));
    for (s32 i = 0; i < 8; i++) fn_80156894(i);
    Rend_LoadIdentityMatrix();
    fn_80154974();
    Rend_SetOrthoProjection(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 100.0f);
    Vec3SetZero(&zero);
    Vec3SetUnitX(&unit);
    for (s32 i = 0; i < 4; i++) {
        Vec3Assign(&a, &zero);
        Vec3Assign(&b, &zero);
        RendSetLight(i, (Vec3*)(&b), (Vec3*)(&a), 0.0f, 0.0f);
        RendSetLightColor(i, (f32*)(fn_80148D70(c5, clear)));
        Vec3Assign(&c, &unit);
        GX_LoadXFVec3(i, &c);
        fn_80149464(i, 0, 0);
        Rend_ClearShadowMaskBit(i);
    }
    Rend_LoadIdentityPostTexMtx();
    Rend_SetTex0Filter(1, 1);
    Rend_SetTex0Wrap(1, 1);
    Vec4SetOnes(identity);
    RendSetFog(identity, 0.0f, 1.0f);
    GX_SetShadowFlag4();
    ShadowDepthTest_Enable();
    Rend_EnableBlend();
    GX_EnableCopyFilter();
    Fog_Disable();
    GX_ResendVertexDesc();
    Rend_SetAlphaTest(6, 8);
    Rend_SetBlendSrcAlphaInvSrcAlpha();
    ShadowDepthWrite_Enable();
    GX_SetCopyFilter(2);
    fn_8015428C(1);
    fn_80154290();
    fn_8014977C(0.0f);
    Rend_EnableColorAlphaWrite();
    fn_801497AC();
    RendSetLineWidth(1.0f);
}

// 0x801508AC
// End of frame: emits the PE finish/token BP writes, flushes the last display list, then starts
// a fresh display list that holds the XFB copy for this frame buffer and hands both off.
void RendEndFrame(void) {
    s32 parity = gRendFrameCount & 1;
    if (gShadowDepthTest == 0) {
        gShadowDepthTest = 1;
        BPWrite(0xFE000011u);
        BPWrite((u32)(gShadowDepthWrite << 4) | 0x40000001u);
    }
    gShadowDepthWrite = 1;
    if (gShadowDepthTest != 0) {
        BPWrite(0xFE000011u);
        BPWrite(0x40000011u);
    }
    BPWrite(0xFE000018u);
    BPWrite(0x41000018u);
    BPWrite(0xFE00000Eu);
    BPWrite(0x40000006u);
    RendCycleDL();
    RendQueue_PushType1(0, (u32)parity, 0, 0, 0);  // r3 = gRendThreadState (unused by callee)
    if (sRendDeferSubmit != 0 && RendHasFreeDL() == 0 && sRendDeferSubmit != 0) {
        RendThreadSync();
        s32 head = sRendDeferHead;
        s32 pending = sRendDeferCount;
        while (pending > 0) {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + head * 0x14), sRendKeepDLs == 0);
            head = sRendDeferHead + 1;
            sRendDeferHead = head;
            if (head >= 0x11) {
                sRendDeferHead = 0;
                head = 0;
            }
            pending = sRendDeferCount - 1;
            sRendDeferCount = pending;
        }
        sRendDeferSubmit = 0;
        sRendDeferHead = 0;
        sRendDeferCount = 0;
    }
    RendWaitFreeDL();
    RendDLBegin((RendDL*)(sRendDLs + sRendCurDL * 0x94), (RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14));
    sRendRecording = 1;
    sRendDLCapacity = 0x24000;
    sRendDLFlushedEnd = 0x24000;
    sRendDLBytesLeft = 0;
    sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94));
    sRendDLBalance -= 1;
    void* fb = VideoGetFrameBuffer(&gVideo, parity);
    s32 w = VideoGetWidth(&gVideo);
    s32 h = VideoGetHeight(&gVideo);
    BPWrite(((u32)(gRendDither << 2) | 0x41000000u) | 0x4B8u);
    BPWrite(0x4000001Fu);
    BPWrite((u32)((gRendPixelFormat | 0x40) & 0x1F) | 0x43000000u);
    u8* t = gTexParamEntries + lbl_805F9218 * 7;
    BPWrite((u32)t[0] | ((u32)t[1] << 6) | ((u32)t[2] << 12) | ((u32)t[3] << 18) | 0x53000000u);
    BPWrite((u32)t[4] | ((u32)t[5] << 6) | ((u32)t[6] << 12) | 0x54000000u);
    BPWrite(0x49000000u);
    BPWrite((u32)((h - 1) << 10) | ((u32)(w - 1) | 0x4A000000u));
    BPWrite((u32)(((uintptr_t)fb >> 5) & 0xFFFFFF) | 0x4B000000u);
    BPWrite((u32)(w >> 4) | 0x4D000000u);
    BPWrite(0x52004003u);
    RendCycleDL();
    RendQueue_PushType2(NULL, parity, 0, 0, 0);  // asm value arg is stale r7
    RendQueue_PushType3(NULL, gRendFrameCount, 0, 0, 0);  // asm value arg is stale r7
    gRendFrameOpen = 0;
    gRendFrameCount += 1;
}

// 0x8015D5A4
// Presents the next frame: runs the queued render command, waits for the GPU to go idle and
// flips the frame buffer.
void VideoGX_PresentFrame(void) {
    void* fb = gFrameBuffers[gRendFrameCount & 1];
    RendQueue_PushType3(gRendThreadState, gRendFrameCount, 0, 0, 0);  // r5 = &gFrameBuffers (unused); r6/r7 stale
    gRendFrameCount += 1;
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXCopyDisp(fb, 1);
    fn_8024B358();
    OSWaitSemaphore(&gVideoDrawDone);
    u8 overhi, underlow, readIdle, cmdIdle, brkpt;
    do {
        GXGetGPStatus(&overhi, &underlow, &readIdle, &cmdIdle, &brkpt);
    } while (!readIdle || !cmdIdle);
    VISetNextFrameBuffer(fb);
    VIFlush();
    fn_80244950();
}
}

#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash

extern "C" {
extern s32  lbl_805FB5C0;       // 0x805FB5C0 (disables the record's pipeline when set)

s32 BumpPool_Init(u8* a, s32 n);                           // 0x801EE1F8

s32 BumpPool_AllocAligned(s32 a0, s32 a1);                                   // 0x801EFA24

s32 BumpPool_AllocByKind(s32 a0, s32 a1, s32 a2);                                   // 0x801EFAA4

void    fn_801EFB44(void);                                   // 0x801EFB44

s32 BumpPool_Alloc(s32 a0);                                   // 0x801EFB48

s32 BumpPool_AllocAlign16(s32 a0, s32 a1);                                   // 0x801EFBB8

void    fn_801EFC28(void);                                   // 0x801EFC28
}

// Callback table slot 0 of gRendMem: (size, align, type, name, extra) -> block.
typedef void* (*RendAllocFn)(u32 size, u32 align, s32 type, const char* name, void* extra);

extern "C" {
void  BufferFree(void* p);                                                  // 0x801D4980

void  operator_delete(void* p);

void Image_TilesToRows(u8* tex, s32 skip);      // 0x8015B19C

extern u8   lbl_8040ADD0[];         // 0x8040ADD0

void     PassStateRecords_Create(void);                                                            // 0x80182A1C

void     PassParams_CreateDefaults(void);                                                            // 0x8017A56C
}

static inline s32 ClampS(s32 v, s32 lo, s32 hi) { return v < lo ? lo : (v > hi ? hi : v); }

// One XF register-load header plus a single word: opcode 0x10, count - 1 (0), register, value.
static void GxXf1(u16 reg, u32 value) {
    GXWGFifo._u8  = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = reg;
    GXWGFifo._u32 = value;
}

// The 11-write setup shared by the two line-state variants: 'alt' picks the first register set.
static void GxStateAlt() {
    GxBp(0xFE00000F);
    GxBp(0x00000001);
    GxXf1(0x103F, 1);
    GxBp(0xFE003C00);
    GxBp(0x00000400);
    GxXf1(0x1010, 0x441);
    GxBp(0x283C0000);
    GxBp(0xC008F2A4);
    GxBp(0xC108E6F0);
    GxBp(0xC208F80F);
    GxBp(0xC308F070);
}

extern "C" {
// Bits per pixel of a GX texture format (0 for formats without a plain size).
static s32 TexFmtBits(u32 fmt) {
    static const u8 kBits[25] = { 16, 16, 16, 32, 4, 8, 0, 0, 4, 8, 8, 4, 8,
                                  8, 4, 4, 8, 8, 16, 16, 16, 16, 32, 16, 32 };
    return fmt > 0x18 ? 0 : kBits[fmt];
}
}

// 0x80142EE0
extern "C" s32 Rend_GetScratchBufferSize(void) {
    return 0x4000;
}

// 0x8014977C
extern "C" void fn_8014977C(f32) {}

// 0x801497AC
extern "C" void fn_801497AC(void) {}

extern "C" {
// 0x801497B0
// Scales farg0 by lbl_805FF0FC, clamps the integer to [6, 255] and writes the BP command pair.
void RendSetLineWidth(f32 farg0) {
    f32 t = lbl_805FF0FC * farg0;
    s32 v = (s32)t;

    if (v < 6) {
        v = 6;
    } else if (v > 0xFF) {
        v = 0xFF;
    }
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE0000FFU;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)(u8)v | 0x22000000U;
}

// 0x8014ACCC
// Computes the size of a texture image of format fmt (0..0x18) and size w x h: rounds w/h up to
// the format's block size, then returns the row stride (outStride), total byte size (outSize)
// and the rounded dimensions. mode selects the layout variant (0..6; others use the default).
// A non-positive w or h zeroes all outputs.
void Image_ComputeSize(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH) {
    s32 stride;
    s32 size;
    if (w < 1 || h < 1) {
        if (outStride) *outStride = 0;
        if (outSize) *outSize = 0;
        if (outW) *outW = 0;
        if (outH) *outH = 0;
        return;
    }
    switch (mode > 6 ? 0 : mode) {
    case 1:
        if ((u32)fmt <= 10) {
            switch (fmt) {
            case 0: case 1: case 2: w = (w + 7) & ~7; break;
            case 3: w = (w + 3) & ~3; break;
            case 4: w = (w + 0x1F) & ~0x1F; break;
            case 5: w = (w + 0xF) & ~0xF; break;
            case 8: w = (w + 7) & ~7; h = (h + 3) & ~3; break;
            case 9: case 10: w = (w + 3) & ~3; h = (h + 3) & ~3; break;
            default: break;
            }
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = stride * h;
        break;
    case 4:
        if ((u32)(fmt - 5) <= 0x12) {
            switch (fmt - 5) {
            case 0: case 11: case 12:
                w = (w + 7) & ~7;
                h = (h + 3) & ~3;
                break;
            case 3: case 6: case 10:
                w = (w + 7) & ~7;
                h = (h + 7) & ~7;
                break;
            case 13: case 14: case 17: case 18:
                w = (w + 3) & ~3;
                h = (h + 3) & ~3;
                break;
            default:
                break;
            }
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = (stride * h + 0x1F) & ~0x1F;
        break;
    case 5:
        if (fmt >= 8 && fmt < 0xB) {
            w = (w + 0x7F) & ~0x7F;
            h = (h + 0x7F) & ~0x7F;
        } else {
            w = (w + 0x1F) & ~0x1F;
            h = (h + 0x1F) & ~0x1F;
        }
        if ((u32)(fmt - 8) <= 2) {
            stride = ((w / 4) * (fmt == 8 ? 8 : 0x10) + 0xFF) & ~0xFF;
            size = (h / 4) * stride;
        } else {
            s32 bits = TexFmtBits((u32)fmt);
            stride = (((w * bits + 4) / 8) + 0xFF) & ~0xFF;
            w = bits != 0 ? (stride * 8) / bits : 0;
            size = stride * h;
        }
        break;
    default:
        // modes 0, 2, 3, 6 and everything above 6 share the plain layout
        if (fmt >= 8 && fmt < 0xB) {
            w = (w + 3) & ~3;
            h = (h + 3) & ~3;
        }
        stride = (w * TexFmtBits((u32)fmt) + 4) / 8;
        size = stride * h;
        break;
    }
    if (outStride) *outStride = stride;
    if (outSize) *outSize = size;
    if (outW) *outW = w;
    if (outH) *outH = h;
}
}

// 0x8014E2D8
extern "C" void Rend_StopKeepingDLs(void) {
    sRendKeepDLs = 0;
}

extern "C" {
// 0x80157494
// Reads the table of 16-bit pairs at lbl_8040ADD0+0x18 (size from Image_ComputeSize) and interleaves
// it into the back buffer lbl_805FB52C (4 rows of 0xC0 bytes per pass, 9 passes), then swaps the
// two buffers lbl_805FB528 / lbl_805FB52C.
void fn_80157494(void) {
    s32 sp10 = 0;
    s32 spC = 0;
    Image_ComputeSize(4, *(u8*)(lbl_8040ADD0 + 0x9), *(u16*)lbl_8040ADD0, *(u16*)(lbl_8040ADD0 + 0x2), &sp10, &spC, 0, 0);
    u8* src = *(u8**)(lbl_8040ADD0 + 0x18);
    DCInvalidateRange(src, sp10);
    u8* base = (u8*)lbl_805FB52C;
    for (s32 pass = 0; pass < 9; pass++) {
        u8* row0 = base;
        u8* row1 = base + 0xC0;
        u8* row2 = base + 0x180;
        u8* row3 = base + 0x240;
        for (s32 k = 0; k < 0xC; k++) {
            for (s32 j = 0; j < 4; j++) {
                *(u16*)(row0 + j * 4)     = *(u16*)(src + 0x00 + j * 2);
                *(u16*)(row0 + j * 4 + 2) = *(u16*)(src + 0x20 + j * 2);
                *(u16*)(row1 + j * 4)     = *(u16*)(src + 0x08 + j * 2);
                *(u16*)(row1 + j * 4 + 2) = *(u16*)(src + 0x28 + j * 2);
                *(u16*)(row2 + j * 4)     = *(u16*)(src + 0x10 + j * 2);
                *(u16*)(row2 + j * 4 + 2) = *(u16*)(src + 0x30 + j * 2);
                *(u16*)(row3 + j * 4)     = *(u16*)(src + 0x18 + j * 2);
                *(u16*)(row3 + j * 4 + 2) = *(u16*)(src + 0x38 + j * 2);
            }
            row0 += 0x10;
            row1 += 0x10;
            row2 += 0x10;
            row3 += 0x10;
            src += 0x40;
        }
        base += 0x300;
    }
    void* tmp = lbl_805FB528;
    lbl_805FB528 = lbl_805FB52C;
    lbl_805FB52C = tmp;
}

// 0x8015A210
u8* Image_GetLinearLevel(u8* arg0, s32 arg1, s32* arg2, s32 arg3) {
    s32 sp8;
    s32 total = 0;
    s32 count = arg1;
    *(u8*)(arg0 + 0xB) = (u8)(*(u8*)(arg0 + 0xB) | 2);
    if ((arg3 & 6) != 6) Image_TilesToRows(arg0, arg1);
    u16 w = *(u16*)(arg0 + 0x4);
    u16 h = *(u16*)(arg0 + 0x6);
    u8* acc = *(u8**)(arg0 + 0x18);
    for (;;) {
        sp8 = 0;
        Image_ComputeSize(4, *(u8*)(arg0 + 0x9), (s32)w, (s32)h, &sp8, &total, 0, 0);
        count -= 1;
        if (count < 0) break;
        s32 halfW = (s32)w >> 1;
        w = 1;
        acc += sp8;
        if (halfW >= 1) w = (u16)halfW;
        s32 halfH = (s32)h >> 1;
        h = 1;
        if (halfH >= 1) h = (u16)halfH;
    }
    *arg2 = total;
    return acc;
}

// 0x8015A5A4
// Fills in the derived fields of an image header p: power-of-two sizes (+4/+6), mip level count
// (+0xF), data size (+0x14), then allocates the data block (+0x18) and optional second plane
// (+0x1C) and sets the sampler format bytes (+0x10..+0x13). `a` is the allocation tag.
void Image_AllocData(u8* p, s32 a) {
    if (p[8] & 4) {
        // Mip-mapped: round width/height up to powers of two, level count from the smaller.
        s32 t = U16(p, 0) - 1;
        s32 lw = 0;
        while (t > 0) { t >>= 1; lw++; }
        t = U16(p, 2) - 1;
        s32 lh = 0;
        while (t > 0) { t >>= 1; lh++; }
        *(u16*)(p + 4) = (u16)(1 << lw);
        *(u16*)(p + 6) = (u16)(1 << lh);
        if (lw < lh) lh = lw;
        p[0xF] = (u8)(lh + 1);
        if (p[9] == 8) {
            s32 v = (u8)p[0xF] - 2;
            p[0xF] = (u8)(v >= 1 ? v : 1);
        }
        *(u32*)(p + 0x14) = 0;
        for (s32 i = 0; i < p[0xF]; i++) {
            s32 sz = 0;
            Image_ComputeSize(4, p[9], U16(p, 4) >> i, U16(p, 6) >> i, &sz, NULL, NULL, NULL);
            *(u32*)(p + 0x14) += sz;
        }
    } else {
        p[0xF] = 1;
        s32 sz = 0, w = 0, h = 0;
        Image_ComputeSize(4, p[9], U16(p, 0), U16(p, 2), &sz, NULL, &w, &h);
        *(u32*)(p + 0x14) = sz;
        *(u16*)(p + 4) = (u16)w;
        *(u16*)(p + 6) = (u16)h;
    }
    if (p[8] & 8) {
        *(void**)(p + 0x18) = NULL;
        *(void**)(p + 0x1C) = NULL;
    } else {
        s32 spec[4];
        spec[0] = U16(p, 0);
        spec[1] = U16(p, 2);
        spec[2] = p[9];
        spec[3] = -1;
        s32 guard = 0;
        if (p[8] & 0x10) guard = 0x20;
        u8* buf = (u8*)(*(RendAllocFn*)gRendMem)(*(u32*)(p + 0x14) + guard, 0x20, 6,
                                                  (const char*)(intptr_t)a, spec);
        *(u8**)(p + 0x18) = buf;
        if (p[8] & 0x10) {
            // Guard pattern after the pixel data.
            for (s32 i = 0; i < guard; i++) {
                buf[*(u32*)(p + 0x14) + (u8)i] = (u8)(0xA5 - i);
            }
        }
        if (p[0xD] != 0) {
            s32 spec2[3];
            spec2[0] = p[0xD];
            spec2[1] = p[0xE];
            spec2[2] = -1;
            *(u8**)(p + 0x1C) = (u8*)(*(RendAllocFn*)gRendMem)((u32)(p[0xD] * p[0xE]), 0x20, 7,
                                                               (const char*)(intptr_t)a, spec2);
        } else {
            *(void**)(p + 0x1C) = NULL;
        }
    }
    if (p[0xD] != 0) {
        if (p[0xF] > 1) {
            p[0x13] = 5;
            p[0x12] = 1;
        } else {
            p[0x13] = 2;
            p[0x12] = 0;
        }
        p[0x10] = p[9] == 0xB ? 8 : 9;
        switch (p[0xC]) {
        case 4: p[0x11] = 0; break;
        case 6: p[0x11] = 2; break;
        default: p[0x11] = 1; break;
        }
    } else {
        if (p[9] == 0x16) {
            p[0x13] = p[0xF] > 1 ? 4 : 1;
        } else {
            p[0x13] = p[0xF] > 1 ? 3 : 0;
        }
        p[0x12] = p[0xF] > 1 ? 2 : 0;
        switch (p[9]) {
        case 8:  p[0x10] = 0xE; break;
        case 15: p[0x10] = 0; break;
        case 16: p[0x10] = 2; break;
        case 17: p[0x10] = 1; break;
        case 18: p[0x10] = 3; break;
        case 19: p[0x10] = 4; break;
        case 23: p[0x10] = 5; break;
        default: p[0x10] = 6; break;
        }
        p[0x11] = 0;
    }
}

// 0x801762E8
// Runs the two teardown helpers for the 0x8018xxxx subsystem.
void SgPassRecords_Create(void) {
    PassStateRecords_Create();
    PassParams_CreateDefaults();
}

// 0x80177940
// Applies the render state for drawing the record a (arg1 = the draw parameters): first-use setup
// of the colour / constant registers and the line pipeline, texture or no-texture pipeline choice,
// then the fog / blend / cull / copy-filter fields of the record.
void SgPass0_EndDraw(u8* arg0, u8* arg1) {
    if (*(u8*)(arg0 + 4) == 0) {
        f32 sp38 = 0.0f, sp3C = 0.0f, sp40 = 0.0f;
        f32 sp48 = 0.0f, sp4C = 0.0f, sp50 = 0.0f, sp54 = 0.0f;
        f32 sp68 = 1.0f, sp6C = 1.0f, sp70 = 1.0f, sp74 = 1.0f;
        if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x1139 > sRendDLFlushedEnd) {
            Rend_NextDisplayList();
            DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
        }
        if (!(gGXShadowFlags & 1)) {
            u8 flags = gGXShadowFlags | 1;
            gGXShadowFlags = flags;
            if (flags & 2) {
                GxStateAlt();
            } else {
                GxBp(0xFE00000F);
                GxBp(0);
                GxXf1(0x103F, 0);
                GxBp(0xFE003C00);
                GxBp(0);
                GxXf1(0x1010, 0x441);
                GxBp(0x28380000);
                GxBp(0xC008F2A4);
                GxBp(0xC108E6F0);
            }
            GxXf1(0x100E, ((u32)gGXShadowMask << 2) | 0x742);
        }
        s32 c74 = ClampS((s32)(255.0f * sp74), 0, 0xFF);
        s32 c68 = ClampS((s32)(255.0f * sp68), 0, 0xFF);
        s32 c6C = ClampS((s32)(255.0f * sp6C), 0, 0xFF);
        s32 c70 = ClampS((s32)(255.0f * sp70), 0, 0xFF);
        u32 e2 = (((u32)c74 & 0xFF) << 12) | ((u32)c68 & 0xFF);
        u32 e3 = 0xE3000000u | ((u32)c70 & 0xFF) | (((u32)c6C & 0xFF) << 12);
        GxBp(e2 | 0xE2000000u);
        GxBp(e3);
        GxBp(e3);
        GxBp(e3);
        s32 d38 = ClampS((s32)(255.0f * sp38), -0x400, 0x3FF);
        s32 d3C = ClampS((s32)(255.0f * sp3C), -0x400, 0x3FF);
        s32 d40 = ClampS((s32)(255.0f * sp40), -0x400, 0x3FF);
        GxBp(((u32)d38 & 0x7FF) | 0xF0000u | 0xF000u | 0xE4000000u);
        u32 e5 = (((u32)d40 & 0x7FF) | 0xE5000000u) & ~0x7FF000u;
        e5 |= ((u32)d3C << 12) & 0x7FF000u;
        GxBp(e5);
        GxBp(e5);
        GxBp(e5);
        s32 t48 = (s32)(255.0f * sp48);
        s32 t4C = (s32)(255.0f * sp4C);
        s32 t50 = (s32)(255.0f * sp50);
        s32 t54 = (s32)(255.0f * sp54);
        u32 r3 = (u32)ClampS(t48, 0, 0xFF);
        u32 r7 = (u32)ClampS(t4C, 0, 0xFF);
        u32 r8 = (u32)ClampS(t50, 0, 0xFF);
        u32 r9 = (u32)ClampS(t54, 0, 0xFF);
        GxXf1(0x100C, r9 | (r8 << 8) | ((r3 << 24) | (r7 << 16)) | 0xFF);
    }

    u8* owner = *(u8**)(arg0 + 0);
    void* tex = *(void**)(owner + 0x1C);
    if (*(void**)(arg1 + 0x64) != NULL) tex = *(void**)(arg1 + 0x64);
    if (lbl_805FB5C0 != 0) tex = NULL;
    if (tex != NULL) {
        if (*(void**)(owner + 0x3C) != NULL) {
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0xB;
            GXWGFifo._u16 = 0x500;
            GXWGFifo._u32 = 0x3F800000;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0x3F800000;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0;
            GXWGFifo._u32 = 0x3F800000;
            GXWGFifo._u32 = 0;
        }
        if (*(u8*)(arg0 + 0x64) == 0 || *(u8*)(arg0 + 0x65) == 0) {
            GxBp(0xFE00000F);
            GxBp(0x80000005);
        }
        if (*(u8*)(arg0 + 0x66) == 0 || *(u8*)(arg0 + 0x67) == 0) {
            GxBp(0xFE000090);
            GxBp(0x80000090);
        }
    } else if (!(gGXShadowFlags & 2)) {
        u8 flags = gGXShadowFlags | 2;
        gGXShadowFlags = flags;
        if (flags & 1) {
            GxStateAlt();
        } else {
            GxBp(0xFE00000F);
            GxBp(1);
            GxXf1(0x103F, 1);
            GxBp(0xFE003C00);
            GxBp(0);
            GxXf1(0x100E, 0x442);
            GxXf1(0x1010, 0x442);
            GxBp(0x28380040);
            GxBp(0xC008F8AF);
            GxBp(0xC108F2F0);
        }
    }

    if (*(s32*)(arg0 + 0x54) != 0) {
        GxBp(0xFE000FE0);
        GxBp(0x410004A0);
    }
    if (*(u8*)(arg0 + 0x58) == 0) ShadowDepthWrite_Enable();
    if (*(u8*)(arg0 + 0x59) == 0) {
        GxBp(0xFE000018);
        GxBp(0x41000018);
    }
    if (*(u8*)(arg0 + 0x5A) == 0) fn_8015428C(1);
    if (*(s32*)(arg0 + 0x5C) != 5) {
        GxBp(0xFE00000E);
        GxBp(0x40000006);
    }
    if (*(s32*)(arg0 + 0x60) != 2) {
        u8 flags = gGXShadowFlags;
        u8 old = gGXCopyFilter;
        gGXShadowFlags = flags | 8;
        GxBp(0xFE00C000);
        GxBp((u32)old << 14);
        gGXCopyFilter = 2;
        if (gGXShadowFlags & 8) {
            GxBp(0xFE00C000);
            GxBp(2u << 14);
        }
    }
}
}

// 0x801EE144
// Clears the words at +0x4, +0x8, +0xC and +0x10 and the byte at +0x0.
extern "C" void BumpPool_Construct(u8* a3) {
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x10) = 0;
    *(u8*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0xC) = 0;
}

extern "C" {
// 0x801EE160
// Clears a buffer record; frees the buffer first when its flag bytes are set.
void * BumpPool_Dtor(u8 * p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x0) != 0) {
            u8 * buf = *(u8**)(p + 0x4);
            if (buf != NULL && *(u8*)(p + 0x14) != 0) {
                BufferFree(buf);
            }
        }
        *(void**)(p + 0x4) = NULL;
        *(u8*)(p + 0x14) = 0;
        *(s32*)(p + 0x10) = 0;
        *(u8*)(p + 0x0) = 0;
        *(s32*)(p + 0x8) = 0;
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801EF980
// Initialises the sub-object at lbl_804DD0F0+0x10 with arg0 and fills the two callback tables.
void BumpPool_Startup(s32 arg0) {
    u8* base = lbl_804DD0F0;
    BumpPool_Init(base + 0x10, arg0);
    *(void**)(base + 0x28) = (void*)BumpPool_AllocAligned;
    *(void**)(base + 0x2C) = (void*)fn_801EFB44;
    *(void**)(base + 0x30) = (void*)BumpPool_Alloc;
    *(void**)(base + 0x34) = (void*)BumpPool_AllocAlign16;
    *(void**)(base + 0x38) = (void*)fn_801EFC28;
    *(void**)(base + 0x3C) = (void*)BumpPool_AllocByKind;
    *(void**)(base + 0x40) = (void*)fn_801EFB44;
    *(void**)(base + 0x44) = (void*)BumpPool_Alloc;
    *(void**)(base + 0x48) = (void*)BumpPool_AllocAlign16;
    *(void**)(base + 0x4C) = (void*)fn_801EFC28;
}
}

#include "game/clip_ring.h"

extern "C" {
typedef void* (*HeapAllocFn)(u32, u32, u32, void*, u32, void*);

extern u8   lbl_80375E08[];     // 0x80375E08 (stream writer slots: +0 u16, +4 u32, +8 f32)
}

typedef void (*WrF32Fn)(u8** s, f32 v);

#define WR_F32(s, v) (*(WrF32Fn*)(lbl_80375E08 + 0x8))((s), (v))

extern "C" {
void fn_80154398(void);                                               // 0x80154398

extern u8 lbl_80401108[];                    // 0x80401108 (display-list ring, 0x94 bytes each)

extern f32 lbl_805FF6F8;       // 0x805FF6F8 (1.0)
}

extern "C" MEMAllocator gSysMEM2Allocator;

static inline void PutByte(u8** s, u8 v) { *(*s)++ = v; }

extern "C" {
// Display list i of the ring (0x94 bytes each) and its submission record (0x14 bytes each).
static RendDL* DlAt(s32 i) { return (RendDL*)(lbl_80401108 + i * 0x94); }

static RendDLRecord* DlRecAt(s32 i) { return (RendDLRecord*)(gRendMatrices + 0xAEC + i * 0x14); }
}

extern "C" {
// 0x8014E3EC
// Reserves arg0 bytes (rounded up to 0x4000) in the current display list. If it does not fit, ends the
// list, flushes its unflushed tail, submits it (or queues it when deferring), advances to the next list
// slot and starts it; then records the new capacity/remaining counters.
void Rend_ReserveDLBytes(s32 arg0) {
    s32 size = (arg0 + 0x3FFF) & 0xFFFFC000;
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + size + 0x10C0 > sRendDLFlushedEnd) {
        RendDLEnd((RendDL*)(sRendDLs + sRendCurDL * 0x94));
        s32 rem = 0x24000 - sRendDLFlushedEnd;
        if (rem != 0) {
            FlushDataCache(RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94)) + sRendDLFlushedEnd, rem);
        }
        if (sRendDeferSubmit != 0) {
            sRendDeferCount = sRendDeferCount + 1;
        } else {
            RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14), sRendKeepDLs == 0);
        }
        sRendRecording = 0;
        sRendDLCursor = NULL;
        sRendDLCapacity = 0;
        sRendDLFlushedEnd = 0;
        sRendDLBytesLeft = 0;
        if (sRendKeepDLs != 0) {
            sRendKeptDLCount = sRendKeptDLCount + 1;
        }
        sRendCurDL = sRendCurDL + 1;
        if (sRendCurDL >= 0x11) {
            sRendCurDL = 0;
        }
        if (sRendDeferSubmit != 0 && !RendHasFreeDL() && sRendDeferSubmit != 0) {
            RendThreadSync();
            s32 head = sRendDeferHead;
            s32 count = sRendDeferCount;
            while (count > 0) {
                RendThreadSubmitDL((RendDLRecord*)(sRendDLRecords + head * 0x14), sRendKeepDLs == 0);
                head = sRendDeferHead + 1;
                sRendDeferHead = head;
                if (head >= 0x11) {
                    sRendDeferHead = 0;
                    head = 0;
                }
                count = sRendDeferCount - 1;
                sRendDeferCount = count;
            }
            sRendDeferSubmit = 0;
            sRendDeferHead = 0;
            sRendDeferCount = 0;
        }
        RendWaitFreeDL();
        RendDLBegin((RendDL*)(sRendDLs + sRendCurDL * 0x94), (RendDLRecord*)(sRendDLRecords + sRendCurDL * 0x14));
        sRendRecording = 1;
        sRendDLCapacity = 0x24000;
        sRendDLFlushedEnd = 0x24000;
        sRendDLBytesLeft = 0;
        sRendDLCursor = RendDLGetBase((RendDL*)(sRendDLs + sRendCurDL * 0x94));
        s32 balance = sRendDLBalance;
        s32 left = 0x24000 - size;
        sRendDLBalance = balance - 1;
        sRendDLFlushedEnd = left;
        sRendDLCapacity = left;
        sRendDLBytesLeft = size;
    } else {
        s32 left = sRendDLFlushedEnd - size;
        sRendDLBytesLeft = size;
        sRendDLFlushedEnd = left;
        sRendDLCapacity = left;
    }
}

// 0x80154974
// Resets the GX matrix scratch area (identity at +0xE8, +0xB8; copy +0x58 -> +0x88), makes
// sure the current display list has room (closing it, submitting it and opening the next one
// when it does not), uploads the transposed +0x88 matrix as an XF matrix and re-identities +0xB8.
void fn_80154974(void) {
    static const s32 kTranspose[12] = { 0, 3, 6, 9, 1, 4, 7, 10, 2, 5, 8, 11 };
    f32* m58 = (f32*)(gRendMatrices + 0x58);
    f32* m88 = (f32*)(gRendMatrices + 0x88);
    f32* mE8 = (f32*)(gRendMatrices + 0xE8);
    f32* m10 = (f32*)(gRendMatrices + 0x10);
    f32* mB8 = (f32*)(gRendMatrices + 0xB8);
    for (s32 i = 0; i < 12; i++) mE8[i] = (i % 4 == 0) ? 1.0f : 0.0f;  // 3x4 identity
    for (s32 i = 0; i < 12; i++) m88[i] = m58[i];
    if (DisplayList_BytesWritten(DlAt(sRendCurDL)) + 0x10FC > sRendDLFlushedEnd) {
        if (sRendRecording != 0) {
            RendDLEnd(DlAt(sRendCurDL));
            s32 rest = 0x24000 - sRendDLFlushedEnd;
            if (rest != 0) {
                FlushDataCache(RendDLGetBase(DlAt(sRendCurDL)) + sRendDLFlushedEnd, rest);
            }
            if (sRendDeferSubmit != 0) {
                sRendDeferCount += 1;
            } else {
                RendThreadSubmitDL(DlRecAt(sRendCurDL), sRendKeepDLs == 0);
            }
            sRendRecording = 0;
            sRendDLCursor = NULL;
            sRendDLCapacity = 0;
            sRendDLFlushedEnd = 0;
            sRendDLBytesLeft = 0;
            if (sRendKeepDLs != 0) sRendKeptDLCount += 1;
            s32 next = sRendCurDL + 1;
            sRendCurDL = next;
            if (next >= 0x11) sRendCurDL = 0;
            if (sRendDeferSubmit != 0 && RendHasFreeDL() == 0 && sRendDeferSubmit != 0) {
                RendThreadSync();
                s32 head = sRendDeferHead;
                s32 count = sRendDeferCount;
                while (count > 0) {
                    RendThreadSubmitDL(DlRecAt(head), sRendKeepDLs == 0);
                    head = sRendDeferHead + 1;
                    sRendDeferHead = head;
                    if (head >= 0x11) {
                        sRendDeferHead = 0;
                        head = 0;
                    }
                    count = sRendDeferCount - 1;
                    sRendDeferCount = count;
                }
                sRendDeferSubmit = 0;
                sRendDeferHead = 0;
                sRendDeferCount = 0;
            }
            RendWaitFreeDL();
            RendDLBegin(DlAt(sRendCurDL), DlRecAt(sRendCurDL));
            sRendRecording = 1;
            sRendDLCapacity = 0x24000;
            sRendDLFlushedEnd = 0x24000;
            sRendDLBytesLeft = 0;
            sRendDLCursor = RendDLGetBase(DlAt(sRendCurDL));
            sRendDLBalance -= 1;
        }
        DisplayList_BytesWritten(DlAt(sRendCurDL));
    }
    // transpose the 3x4 matrix at +0x88 into +0x10 and upload it as XF matrix 0 (12 words)
    f32 t[12];
    for (s32 i = 0; i < 12; i++) t[i] = m88[kTranspose[i]];
    for (s32 i = 0; i < 12; i++) m10[i] = t[i];
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0xB;
    GXWGFifo._u16 = 0;
    for (s32 i = 0; i < 12; i++) GXWGFifo._f32 = m10[i];
    for (s32 i = 0; i < 12; i++) mB8[i] = (i % 4 == 0) ? 1.0f : 0.0f;
    fn_80154398();
}
}

// 0x80156A80
extern "C" s32 Viewport_GetWidth(void) { return gViewportWidth; }

// 0x80156A88
extern "C" s32 Viewport_GetHeight(void) { return gViewportHeight; }

// 0x8015D2E0
extern "C" s32 Thunk_OSSignalSemaphore(void) { return OSSignalSemaphore(&gVideoDrawDone); }

// 0x80173284
extern "C" void* SgMemDefault_AllocMEM2(s32 a3) { return MEMAllocFromAllocator(&gSysMEM2Allocator, a3); }

// 0x80173294
extern "C" void SgMemDefault_FreeMEM2(u8* a3) { MEMFreeToAllocator(&gSysMEM2Allocator, a3); }

// 0x801732A8
extern "C" void* SgMemDefault_Realloc(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    return fn_80330F50(a3, (u32)a4, a5, a6, a7, a8, a9, a10);
}

extern "C" {
// 0x80176330
// Allocates and initialises a 0x68-byte record owned by arg0 (heap alloc via slot +0 of gSgMem).
// (The asm also stores 1.0/0.0 to four dead stack Vec4 locals; they are not reproduced.)
void SgPass0_Create(u8* arg0) {
    u8* r = (*(u8* (**)(s32, s32, s32, u8*, s32))gSgMem)(0x68, 0x10, 0x12, arg0 + 0x80, 0);
    *(u8**)(r + 0x0) = arg0;
    *(u8*)(r + 0x4) = 1;
    *(u8*)(r + 0x5) = 0;
    *(f32*)(r + 0x8) = 1.0f;
    *(f32*)(r + 0xC) = 1.0f;
    *(f32*)(r + 0x10) = 1.0f;
    *(f32*)(r + 0x14) = 1.0f;
    *(f32*)(r + 0x18) = 1.0f;
    *(f32*)(r + 0x1C) = 1.0f;
    *(f32*)(r + 0x20) = 1.0f;
    *(f32*)(r + 0x24) = 1.0f;
    *(f32*)(r + 0x28) = 0.0f;
    *(f32*)(r + 0x2C) = 0.0f;
    *(f32*)(r + 0x30) = 0.0f;
    *(f32*)(r + 0x34) = 0.0f;
    *(f32*)(r + 0x38) = 1.0f;
    *(f32*)(r + 0x3C) = 1.0f;
    *(f32*)(r + 0x40) = 1.0f;
    *(f32*)(r + 0x44) = 1.0f;
    *(f32*)(r + 0x48) = 10.0f;
    *(f32*)(r + 0x4C) = 1.0f;
    *(f32*)(r + 0x50) = 0.0f;
    *(s32*)(r + 0x54) = 0;
    *(u8*)(r + 0x58) = 1;
    *(u8*)(r + 0x59) = 1;
    *(u8*)(r + 0x5A) = 1;
    *(s32*)(r + 0x5C) = 5;
    *(s32*)(r + 0x60) = 2;
    *(u8*)(r + 0x64) = 1;
    *(u8*)(r + 0x65) = 1;
    *(u8*)(r + 0x66) = 1;
    *(u8*)(r + 0x67) = 1;
}

// 0x80176458
// Reads a 0x68-byte record from the byte stream *arg1 into a new heap record owned by arg0:
// flag bytes, small ints, then four float triples (each followed by 1.0) and three more floats.
void SgPass0_CreateFromStream(u8* arg0, u8** arg1) {
    u8* r = (*(u8* (**)(s32, s32, s32, u8*, s32))gSgMem)(0x68, 0x10, 0x12, arg0 + 0x80, 0);
    *(u8**)(r + 0x0) = arg0;
    u8* s;
#define RD_FLAG(off) s = *arg1; *arg1 = s + 1; *(u8*)(r + (off)) = (*s != 0)
#define RD_BYTE(off) s = *arg1; *arg1 = s + 1; *(s32*)(r + (off)) = *s
    RD_FLAG(0x4);
    RD_FLAG(0x5);
    RD_BYTE(0x54);
    RD_FLAG(0x58);
    RD_FLAG(0x64);
    RD_FLAG(0x65);
    RD_FLAG(0x59);
    RD_FLAG(0x5A);
    RD_BYTE(0x5C);
    RD_BYTE(0x60);
    RD_FLAG(0x66);
    RD_FLAG(0x67);
#undef RD_FLAG
#undef RD_BYTE
    // the first float triple starts at the next 4-byte boundary
    s = (u8*)(((uintptr_t)*arg1 + 3) & ~(uintptr_t)3);
    for (s32 g = 0; g < 4; g++) {
        u8* d = r + 0x8 + g * 0x10;
        if (g != 0) s = *arg1;
        *(f32*)(d + 0x0) = *(f32*)(s + 0x0);
        *(f32*)(d + 0x4) = *(f32*)(s + 0x4);
        *(f32*)(d + 0x8) = *(f32*)(s + 0x8);
        *(f32*)(d + 0xC) = lbl_805FF6F8;
        *arg1 = s + 0xC;
    }
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x48) = *(f32*)s;
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x4C) = *(f32*)s;
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x50) = *(f32*)s;
}

// 0x80176B98
// Field getter by index (jump table of 27): returns the raw 32-bit value (floats as bit patterns).
u32 SgPass0_GetProperty(u8* p, u32 idx) {
    switch (idx) {
    case 0:  return *(u8*)(p + 0x4);
    case 1:  return *(u8*)(p + 0x5);
    case 2:  return *(u32*)(p + 0x8);
    case 3:  return *(u32*)(p + 0xC);
    case 4:  return *(u32*)(p + 0x10);
    case 5:  return *(u32*)(p + 0x4C);
    case 6:  return *(u32*)(p + 0x18);
    case 7:  return *(u32*)(p + 0x1C);
    case 8:  return *(u32*)(p + 0x20);
    case 9:  return *(u32*)(p + 0x28);
    case 10: return *(u32*)(p + 0x2C);
    case 11: return *(u32*)(p + 0x30);
    case 12: return *(u32*)(p + 0x38);
    case 13: return *(u32*)(p + 0x3C);
    case 14: return *(u32*)(p + 0x40);
    case 15: return *(u32*)(p + 0x48);
    case 16: return *(u32*)(p + 0x50);
    case 17: return *(u32*)(p + 0x54);
    case 18: return *(u8*)(p + 0x58);
    case 19: return *(u8*)(p + 0x59);
    case 20: return *(u8*)(p + 0x5A);
    case 21: return *(u32*)(p + 0x5C);
    case 22: return *(u32*)(p + 0x60);
    case 23: return *(u8*)(p + 0x64);
    case 24: return *(u8*)(p + 0x65);
    case 25: return *(u8*)(p + 0x66);
    case 26: return *(u8*)(p + 0x67);
    default: return 0;
    }
}

// 0x80178300
// Writes the record to the stream cursor *arg1: 12 flag bytes, zero padding to 4-byte alignment,
// then the 12 floats of the transform blocks through the stream's float writer.
void SgPass0_Write(u8* arg0, u8** arg1) {
    PutByte(arg1, *(u8*)(arg0 + 0x04));
    PutByte(arg1, *(u8*)(arg0 + 0x05));
    PutByte(arg1, (u8)*(s32*)(arg0 + 0x54));
    PutByte(arg1, *(u8*)(arg0 + 0x58));
    PutByte(arg1, *(u8*)(arg0 + 0x64));
    PutByte(arg1, *(u8*)(arg0 + 0x65));
    PutByte(arg1, *(u8*)(arg0 + 0x59));
    PutByte(arg1, *(u8*)(arg0 + 0x5A));
    PutByte(arg1, (u8)*(s32*)(arg0 + 0x5C));
    PutByte(arg1, (u8)*(s32*)(arg0 + 0x60));
    PutByte(arg1, *(u8*)(arg0 + 0x66));
    PutByte(arg1, *(u8*)(arg0 + 0x67));
    while (((uintptr_t)*arg1 & 3) != 0) PutByte(arg1, 0);
    WR_F32(arg1, *(f32*)(arg0 + 0x08));
    WR_F32(arg1, *(f32*)(arg0 + 0x0C));
    WR_F32(arg1, *(f32*)(arg0 + 0x10));
    WR_F32(arg1, *(f32*)(arg0 + 0x18));
    WR_F32(arg1, *(f32*)(arg0 + 0x1C));
    WR_F32(arg1, *(f32*)(arg0 + 0x20));
    WR_F32(arg1, *(f32*)(arg0 + 0x28));
    WR_F32(arg1, *(f32*)(arg0 + 0x2C));
    WR_F32(arg1, *(f32*)(arg0 + 0x30));
    WR_F32(arg1, *(f32*)(arg0 + 0x38));
    WR_F32(arg1, *(f32*)(arg0 + 0x3C));
    WR_F32(arg1, *(f32*)(arg0 + 0x40));
    WR_F32(arg1, *(f32*)(arg0 + 0x48));
    WR_F32(arg1, *(f32*)(arg0 + 0x4C));
    WR_F32(arg1, *(f32*)(arg0 + 0x50));
}

// 0x8017ACCC
// Allocates a 0xD20-byte record (owner field points back at p), initialises it, returns it.
void* SgPass1_Create(u8* p) {
    void* rec = (*(HeapAllocFn*)gSgMem)(0xD20, 0x10, 0x12, p ? (void*)(p + 0x80) : (void*)0, 0, gSgMem);
    *(u8**)rec = p;
    SgPass1_InitDefaults(rec);
    return rec;
}
}

// 0x80182A14
extern "C" s32 SgPass1_GetSize(void) {
    return 0xD20;
}

extern "C" {
// 0x801EE140
// Tail call to fn_80330F50 with the caller's arguments passed on unchanged.
void* StringTableAlloc_Realloc(u8* a0, u32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    return fn_80330F50(a0, a1, a2, a3, a4, a5, a6, a7);
}
}
