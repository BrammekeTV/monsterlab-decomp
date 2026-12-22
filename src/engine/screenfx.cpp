#include "types.h"
#include "revolution.h"
#include <stdint.h>
#include <string.h>
#include "engine/math.h"
#include <math.h>
#include <stddef.h>
#include "game/node_ref.h"
#include "game/part.h"
#include "../engine/rend_dl_inline.h"
#include "game/fp_convert.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  ShadowDepthTest_Disable(void);                                         // 0x801542DC

void  UIRenderModule_DrawQuad(void* gx, void* a, u8* b, u8* c);              // 0x80195A58

s32   UIRenderModule_BeginFrame(void* gx);                                     // 0x8019600C

s32   UIRenderModule_EndFrame(void* gx);                                     // 0x801960E4
}

extern u8    gFaderColor[];     // 0x8047D248 (fader colour: 4 floats R,G,B,A in 0..1, then GX state blocks)

extern void* gUiRenderModule;       // 0x805FB658 (global render object)

extern u8    gFaderInitialized;       // 0x805FB7F0 (fader initialized)

extern u8    gFaderTexture[];     // 0x805FB7F8 (holds a pointer: fader texture/target)

extern u8    gFaderDisabled;       // 0x805FB7FC

extern "C" {
void  NodePool_FreeItem(void* list, void* item);                   // 0x801EBA20

extern u8* gQueuedBeamRecords;       // 0x805FB830 (list of queued beam records)
}

void ShadowDepthWrite_Disable(void);         // 0x80154358 (C++ linkage, defined in small_8015.cpp)

extern "C" {
f32   FloatAbs(f32 v);                                          // 0x80058240

void  Vec3Assign(Vec3* out, const Vec3* v);                     // 0x80053354

void  Vec3Copy(Vec3* out, const Vec3* v);                       // 0x80052640

f32   Vec3GetX(const Vec3* v);

f32   Vec3GetY(const Vec3* v);

f32   Vec3GetZ(const Vec3* v);

void  Vec3NormalizeTo(Vec3* out, const Vec3* v);                // 0x80055D9C

void  Vec3SetUnitZ(Vec3* v);                                    // 0x800549A8

void  fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);              // 0x800359F4

u8*   Rend_AllocDLBytes(s32 n);                                       // 0x80044634

void  fn_800446BC(void* cam, s32 v);                            // 0x800446BC

void  fn_80052638(void);                                     // 0x80052638 (empty leaf; the caller passes the vector)

void  fn_800526D0(u8* out);                                     // 0x800526D0 (matrix identity)

void  Mtx34Copy(u8* dst, const u8* src);                      // 0x8005535C

u8*   fn_800554D4(u8* mtx);                                     // 0x800554D4

void  Mtx43SetIdentity(u8* out);                                     // 0x800557B4

void  Mtx43_Translate(u8* mtx, u8* node);                           // 0x8007FD98

void  Vec3SetUnitY(Vec3* out);                                   // 0x800C09C0

void  Vec3Cross(Vec3* out, const Vec3* a, const Vec3* b);     // 0x800C11A4 (cross product)

void  GX_DisableCopyFilter(void);                                        // 0x8010AB3C

void  GX_EnableCopyFilter(void);                                        // 0x8010AB70

void  Vec3SetUnitX(Vec3* out);                                   // 0x80149094

void   Rend_DrawColoredVertices(s32 a, s32 b, u8* quad);                      // 0x80152620

void  ShadowDepthWrite_Enable(void);                                        // 0x80154318

void  Rend_SetModelMatrix(u8* m);                                       // 0x80155724

u8*   fn_8016EB20(u8* m);                                       // 0x8016EB20 (returns its argument)

u8*   fn_8016EB4C(u8* m);                                       // 0x8016EB4C (returns m + 0x18)

void  fn_80174A24(u8* p, u32 color);                            // 0x80174A24

void   fn_801D7900(u8* a3, u8* a4);                              // 0x801D7900

void  Mat33_ScaleRows(f32* m, f32* v);                              // 0x801D7E9C

s32   Camera_GetCurrent(void);                                        // 0x801CB938

extern u8  gBeamRingVerts[];     // 0x8047D498 (34 x 0x10-byte colour/vertex records)

extern u8  gBeamColorTableReady;       // 0x805FB82C (beam colour table initialised)

extern s32 gScreenHeight;           // 0x805F938C

extern s32 gScreenWidth;            // 0x805F9388

extern u8  gFaderMode;            // 0x805F9608 (fader mode)

extern f32 gFaderDuration;            // 0x805F960C (fader duration)

extern f32 gFaderElapsed;            // 0x805FB7F4 (fader elapsed)

int    SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EFC

u64    TimeStamp_ElapsedMicros(u8* timer);                                       // 0x801425DC

void   Rend_GetFps(u8* a, f32* outA, f32* outB);                     // 0x8015EB28

void   ScreenText_ResetColor(void);                                            // 0x8016DAE8

void   ScreenText_DrawAtlas(u8* p);                                           // 0x80188E5C

void   ScreenText_Printf(const char* fmt, ...);                            // 0x80188F00

extern u8   gFrameStats[];                // 0x80412998 (render stats block)

extern s32  gTextureLoadCounter;                  // 0x805FB4B0

extern s32  lbl_805FB4B4;                  // 0x805FB4B4

extern u8   gRendThreadState[];                // 0x805FB594

extern s32  lbl_805FB5C4;                  // 0x805FB5C4

extern s32  lbl_805FB5C8;                  // 0x805FB5C8

extern s32  lbl_805FB5CC;                  // 0x805FB5CC

extern s32  lbl_805FB5D0;                  // 0x805FB5D0

extern s32  gFrameTimeRingIndex;                  // 0x805FB5E0 (frame time ring index)

extern s32  gFrameTimeRingCount;                  // 0x805FB5E4 (ring count)

extern u32  gStatsPrevTimeHi;                  // 0x805FB5E8 (last timestamp, high word)

extern u32  gStatsPrevTimeLo;                  // 0x805FB5EC (last timestamp, low word)

extern u8   gStatsTimer[];                // 0x805FB5F0 (timer object)

extern s32  gScreenTextX;                  // 0x805FB628

extern s32  gScreenTextY;                  // 0x805FB62C

extern s32  gScreenTextColor;                  // 0x805FB630

extern s32  gScreenTextCharHeight;                  // 0x805FB644

extern f32  lbl_805FFEA8;

extern f32  lbl_805FFEAC;

extern f32  lbl_805FFEB0;

f32   SinQuarterTurns(f32 x);                             // 0x800C11F0


extern u8 gDebugDrawVertexBuffer[];     // 0x8047D378 (0x120-byte debug draw vertex buffer)

extern u8 gDebugDrawBufferReady;       // 0x805FB824 (debug draw buffer initialised flag)

f32   cosf(f32 x);                                                          // 0x8033EC98 (MSL)

f32   sinf(f32 x);                                                          // 0x8033F0A4 (MSL)

void ScalarCopy(u8* out, u8* in);                       // 0x80054840 (copy float)

void ScalarSetOne(u8* out);                               // 0x800544CC (out = 1.0f)

void  ScalarSub(f32* out, f32* a, f32* b);              // 0x800544B8 (out = a - b)

void fn_800636A0(void);                                  // 0x800636A0 (no-op scalar ctor)

void ScalarMul(f32* out, const f32* a, const f32* b);    // 0x80058214

void ScalarSet(f32* out, f32 v);                         // 0x80053250

void fn_801467D4(void);                                  // 0x801467D4 (no-op vec4 ctor)

u32* ColorTable_FillRamp(s32 table, s32 enable);                 // 0x80156F70 (returns the colour table)

void fn_80157320(void);                                  // 0x80157320 (empty)

void  fn_8015EC78(u8* out, u8* in);                       // 0x8015EC78 (copy vec4)

void  Vec4Copy(u8* out, u8* in);                       // 0x8015FD0C (copy vec4)

void Vec4SetAll(u8* out, u8* in);                       // 0x8015FD30 (splat float)

void fn_8015FD48(f32* out, s32 v);                       // 0x8015FD48 (int to float)

f32  ScalarSaturate(u8* out, u8* in);                       // 0x8015FD74 (clamp to 0..1)

void Vec4Sum(u8* out, u8* a, u8* b);                 // 0x8015FDA4 (vec4 add)

void Vec4MulScalar(u8* out, u8* v, f32* s);                // 0x8015FDE8 (vec4 * scalar)

void Vec4Mul(u8* out, u8* a, u8* b);                 // 0x8015FE20 (vec4 multiply)

void Vec4Min(u8* out, u8* a, u8* b);                 // 0x8015FE64 (vec4 min)

void Vec4Sub(u8* out, u8* a, u8* b);                 // 0x8015FED8 (vec4 sub)

void Vec4Max(u8* out, u8* a, u8* b);                 // 0x8015FF1C (vec4 max)

void Vec4ToInts(u8* in, s32* out);                      // 0x8015FF90 (vec4 to 4 ints, truncating)

void Vec4AddTo(u8* a, u8* b);                          // 0x8015FFEC (a += b, vec4)

void  Vec4SumToScalar(u8* out, u8* in);                       // 0x80160030 (out = sum of the 4 lanes)

f64  fn_8033F20C(f64 x, f64 y);                          // 0x8033F20C (pow)

extern u8  lbl_80376700[];       // 0x80376700 (vec4 constant)

u8*  fn_80156AAC(s32* width);                                   // 0x80156AAC

void fn_80156ABC(void);                                         // 0x80156ABC

void*  MemAllocDefault(u32 size);

u8*    NodePool_Construct(void* p, s32 a4, s32 a5, s32 a6, s32 a7);

void*  NodePool_AllocItem(void* p);

extern s32  gScreenTextLineHeight;           // 0x805FB63C

extern s32  gZcullStats[];         // 0x80412A2C (second stats block)

extern const char gZcullStatFormats[];   // 0x80376A10 (stat format strings)

void ColorRampFade_BuildGammaTables(u8* arg0);  // 0x80160054
}

// Float 0..1 colour channel -> 0..255, truncated and clamped.
static s32 FaderChannel(f32 v) {
    s32 i = (s32)(255.0f * v);
    if (i < 0) return 0;
    if (i > 0xFF) return 0xFF;
    return i;
}

// Fader colour packed as R<<24 | G<<16 | B<<8 | A (the channels are byte-swapped through the stack in the original).
static u32 FaderPackedColor(void) {
    s32 r = FaderChannel(*(f32*)(gFaderColor + 0x0));
    s32 g = FaderChannel(*(f32*)(gFaderColor + 0x4));
    s32 b = FaderChannel(*(f32*)(gFaderColor + 0x8));
    s32 a = FaderChannel(*(f32*)(gFaderColor + 0xC));
    return ((u32)r << 24) | ((u32)g << 16) | ((u32)b << 8) | (u32)a;
}

static f32 AbsX(const Vec3* v) { return FloatAbs(Vec3GetX(v)); }

static f32 AbsY(const Vec3* v) { return FloatAbs(Vec3GetY(v)); }

static f32 AbsZ(const Vec3* v) { return FloatAbs(Vec3GetZ(v)); }

extern "C" {
// Packs three colour-table bytes (tables at +0x15C, +0x55C, +0x95C) into one 0xFFBBGGRR word.
static inline u32 PackRamp(u8* p, const s32* idx) {
    return (u32)p[0x15C + idx[0]] | ((u32)p[0x55C + idx[1]] << 8) | ((u32)p[0x95C + idx[2]] << 16) | 0xFF000000u;
}
}

extern "C" {
// 0x8015EF64
// Samples the 48x36 frame buffer (scaled by +0xAC/+0xB0), computes average luma and
// stores pow(luma, +0xC4) + +0xC8 at +0x154.
void ColorRampFade_SampleLuma(u8* arg0) {
    s32 width = 0;
    s32 w = (s32)(0.5f + 48.0f * *(f32*)(arg0 + 0xAC));
    s32 h = (s32)(0.5f + 36.0f * *(f32*)(arg0 + 0xB0));
    s32 sumB = 0;
    s32 sumG = 0;
    s32 sumR = 0;
    s32 y;
    u8* row = fn_80156AAC(&width) + ((((0x30 - w) >> 1) + ((0x24 - h) >> 1) * width) * 4);
    for (y = 0; y < h; y++) {
        s32 x;
        u8* px = row;
        for (x = 0; x < w; x++) {
            sumG += px[1];
            sumR += px[2];
            sumB += px[3];
            px += 4;
        }
        row += width * 4;
    }
    fn_80156ABC();
    f32 lum = (0.11f * (f32)sumB + (0.3f * (f32)sumG + 0.59f * (f32)sumR)) / (255.0f * (f32)(w * h));
    *(f32*)(arg0 + 0x154) = (f32)fn_8033F20C((f64)lum, (f64) * (f32*)(arg0 + 0xC4)) + *(f32*)(arg0 + 0xC8);
}

// 0x8015F224
// Per-frame update of the colour-ramp fade: clamps its parameters, derives the target level
// (+0x150) from the ramp state and moves the current level (+0x14C) towards it by at most
// dt * rate per call.
void ColorRampFade_Update(u8* p, f32 dt) {
    f32 v;

    v = *(f32*)(p + 0xA4);
    if (v < 0.1f) v = 0.1f;
    else if (v > 10.0f) v = 10.0f;
    *(f32*)(p + 0xA4) = v;

    v = *(f32*)(p + 0xC4);
    if (v < 0.1f) v = 0.1f;
    else if (v > 10.0f) v = 10.0f;
    *(f32*)(p + 0xC4) = v;

    v = *(f32*)(p + 0xAC);
    if (v < 1.0f / 48.0f) v = 1.0f / 48.0f;
    else if (v > 1.0f) v = 1.0f;
    *(f32*)(p + 0xAC) = v;

    v = *(f32*)(p + 0xB0);
    if (v < 1.0f / 36.0f) v = 1.0f / 36.0f;
    else if (v > 1.0f) v = 1.0f;
    *(f32*)(p + 0xB0) = v;

    if (*(u8*)(p + 0xA1) == 0) {
        *(f32*)(p + 0x150) = 1.0f;
        *(f32*)(p + 0x14C) = 1.0f;
        return;
    }
    ColorRampFade_SampleLuma(p);

    f32 t = 2.0f * *(f32*)(p + 0x154);
    *(f32*)(p + 0x150) = t;
    f32 a = *(f32*)(p + 0xBC);
    f32 b = *(f32*)(p + 0xC0);
    f32 lo = a;
    f32 hi = b;
    if (!(a < b)) {
        lo = b;
        hi = a;
    }
    if (t < lo) t = lo;
    else if (t > hi) t = hi;
    *(f32*)(p + 0x150) = t;

    t = t * (f32)fn_8033F20C(2.0, (f64)-*(f32*)(p + 0xA8));
    *(f32*)(p + 0x150) = t;
    if (t < 0.0f) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    *(f32*)(p + 0x150) = t;

    if (*(s32*)(p + 0x140) != 0) {
        *(s32*)(p + 0x140) = 0;
        *(f32*)(p + 0x14C) = t;
        return;
    }
    s32 moving = *(s32*)(p + 0x144);
    f32 d = (f32)fabs(t - *(f32*)(p + 0x14C));
    if (moving != 0 || d > *(f32*)(p + 0xB8)) {
        f32 lim = dt * *(f32*)(p + 0xB4);
        if (d >= lim) d = lim;
        if (*(f32*)(p + 0x14C) > *(f32*)(p + 0x150)) d = -d;
        if (moving != 0) {
            if (*(f32*)(p + 0x148) * d <= 0.0f) {
                *(s32*)(p + 0x144) = 0;
                *(f32*)(p + 0x14C) = *(f32*)(p + 0x150);
                return;
            }
            *(f32*)(p + 0x148) = d;
            *(f32*)(p + 0x14C) = *(f32*)(p + 0x14C) + d;
            return;
        }
        if (d != 0.0f) {
            *(f32*)(p + 0x148) = d;
            *(s32*)(p + 0x144) = 1;
            *(f32*)(p + 0x14C) = *(f32*)(p + 0x14C) + d;
        }
    }
}

// 0x8015F4CC
// Builds the three 256-entry colour tables of the fade: for each of the 256 steps the colour is
// ramped from the current colour towards the target and quantised through the object's lookup
// tables. When the object is disabled the tables are reset to their plain ramps instead.
void ColorRampFade_BuildTables(u8* p) {
    f32 v3F0[4], v3E0[4], v3D0[4], v3C0[4], v3B0[4], v3A0[4];
    f32 v390[4], v380[4], v370[4], v360[4], v350[4], v340[4];
    f32 v330[4], v320[4], v310[4], v300[4], v2F0[4], v2E0[4];
    s32 i2D0[4], i2C0[4], i2B0[4];
    f32 tmp[4], tmp2[4], tmp3[4];
    f32 s38, s1C, s14, s18, s34, s10, sC, s30, s2C, s28, s24, s8;

    if (*(u8*)(p + 0xA0) == 0) {
        ColorTable_FillRamp(0, 1);
        fn_80157320();
        ColorTable_FillRamp(1, 1);
        fn_80157320();
        ColorTable_FillRamp(2, 1);
        fn_80157320();
        return;
    }
    ColorRampFade_BuildGammaTables(p);
    Vec4Copy((u8*)v3F0, lbl_80376700);
    fn_8015FD48(&s1C, 0x3FF);
    Vec4SetAll((u8*)v3E0, (u8*)&s1C);
    fn_801467D4();

    f32 lo = *(f32*)(p + 0xBC);
    f32 range = *(f32*)(p + 0xC0) - lo;
    if (range > 0.0f) {
        ScalarSet(&s38, (*(f32*)(p + 0x14C) - lo) / range);
        ScalarSaturate((u8*)&s1C, (u8*)&s38);
        ScalarCopy((u8*)&s38, (u8*)&s1C);
        Vec4MulScalar((u8*)tmp, p + 0xF0, &s38);
        ScalarSetOne((u8*)&s14);
        ScalarSub(&s18, &s14, &s38);
        Vec4MulScalar((u8*)tmp2, p + 0xE0, &s18);
        Vec4Sum((u8*)tmp3, (u8*)tmp2, (u8*)tmp);
        fn_8015EC78((u8*)v3D0, (u8*)tmp3);
    } else {
        fn_8015EC78((u8*)v3D0, p + 0xF0);
    }
    u32* t0 = ColorTable_FillRamp(0, 0);
    u32* t1 = ColorTable_FillRamp(1, 0);
    u32* t2 = ColorTable_FillRamp(2, 0);

    Vec4Mul((u8*)tmp, p + 0x100, (u8*)v3D0);
    Vec4Mul((u8*)v3C0, (u8*)tmp, (u8*)v3E0);
    Vec4Mul((u8*)tmp, p + 0x110, (u8*)v3D0);
    Vec4Mul((u8*)v3B0, (u8*)tmp, (u8*)v3E0);
    Vec4Mul((u8*)tmp, p + 0x120, (u8*)v3D0);
    Vec4Mul((u8*)v3A0, (u8*)tmp, (u8*)v3E0);
    fn_801467D4();
    fn_801467D4();
    fn_801467D4();
    fn_801467D4();
    fn_801467D4();
    fn_801467D4();

    Vec4Mul((u8*)v330, (u8*)v3C0, p + 0x130);
    Vec4Min((u8*)tmp, (u8*)v330, (u8*)v3E0);
    fn_8015EC78((u8*)v330, (u8*)tmp);
    Vec4Mul((u8*)v320, (u8*)v3B0, p + 0x130);
    Vec4Min((u8*)tmp, (u8*)v320, (u8*)v3E0);
    fn_8015EC78((u8*)v320, (u8*)tmp);
    Vec4Mul((u8*)v310, (u8*)v3A0, p + 0x130);
    Vec4Min((u8*)tmp, (u8*)v310, (u8*)v3E0);
    fn_8015EC78((u8*)v310, (u8*)tmp);
    fn_800636A0();

    s32 i = 0;
    f32 scaled = 255.0f * *(f32*)(p + 0x14C);
    s32 n = (s32)scaled;
    if (n > 0) {
        ScalarSet(&s10, 1.0f / scaled);
        ScalarCopy((u8*)&s34, (u8*)&s10);
        Vec4Mul((u8*)tmp, p + 0xD0, (u8*)v3E0);
        fn_8015EC78((u8*)v390, (u8*)tmp);
        Vec4Mul((u8*)tmp, p + 0xD0, (u8*)v3E0);
        fn_8015EC78((u8*)v380, (u8*)tmp);
        Vec4Mul((u8*)tmp, p + 0xD0, (u8*)v3E0);
        fn_8015EC78((u8*)v370, (u8*)tmp);
        Vec4Sub((u8*)tmp, (u8*)v3C0, (u8*)v390);
        Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s34);
        fn_8015EC78((u8*)v360, (u8*)tmp2);
        Vec4Sub((u8*)tmp, (u8*)v3B0, (u8*)v380);
        Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s34);
        fn_8015EC78((u8*)v350, (u8*)tmp2);
        Vec4Sub((u8*)tmp, (u8*)v3A0, (u8*)v370);
        Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s34);
        fn_8015EC78((u8*)v340, (u8*)tmp2);
        u32* d0 = t0;
        u32* d1 = t1;
        u32* d2 = t2;
        while (i < n) {
            Vec4Min((u8*)v300, (u8*)v390, (u8*)v3E0);
            Vec4Min((u8*)v2F0, (u8*)v380, (u8*)v3E0);
            Vec4Min((u8*)v2E0, (u8*)v370, (u8*)v3E0);
            Vec4Max((u8*)tmp, (u8*)v300, (u8*)v330);
            fn_8015EC78((u8*)v300, (u8*)tmp);
            Vec4Max((u8*)tmp, (u8*)v2F0, (u8*)v320);
            fn_8015EC78((u8*)v2F0, (u8*)tmp);
            Vec4Max((u8*)tmp, (u8*)v2E0, (u8*)v310);
            fn_8015EC78((u8*)v2E0, (u8*)tmp);
            Vec4ToInts((u8*)v300, i2D0);
            Vec4ToInts((u8*)v2F0, i2C0);
            Vec4ToInts((u8*)v2E0, i2B0);
            *d0 = PackRamp(p, i2D0);
            *d1 = PackRamp(p, i2C0);
            *d2 = PackRamp(p, i2B0);
            Vec4AddTo((u8*)v390, (u8*)v360);
            Vec4AddTo((u8*)v380, (u8*)v350);
            Vec4AddTo((u8*)v370, (u8*)v340);
            d0++;
            d1++;
            d2++;
            i++;
        }
    } else {
        ScalarSetOne((u8*)&sC);
        ScalarCopy((u8*)&s34, (u8*)&sC);
    }

    fn_8015EC78((u8*)v390, (u8*)v3C0);
    fn_8015EC78((u8*)v380, (u8*)v3B0);
    fn_8015EC78((u8*)v370, (u8*)v3A0);
    Vec4Mul((u8*)tmp, (u8*)v3C0, (u8*)v3F0);
    Vec4SumToScalar((u8*)&s30, (u8*)tmp);
    Vec4Mul((u8*)tmp, (u8*)v3B0, (u8*)v3F0);
    Vec4SumToScalar((u8*)&s2C, (u8*)tmp);
    Vec4Mul((u8*)tmp, (u8*)v3A0, (u8*)v3F0);
    Vec4SumToScalar((u8*)&s28, (u8*)tmp);
    ScalarSet(&s8, *(f32*)(p + 0xCC));
    ScalarMul(&s24, &s34, &s8);
    Vec4MulScalar((u8*)tmp, (u8*)v3D0, &s30);
    Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s24);
    fn_8015EC78((u8*)v360, (u8*)tmp2);
    Vec4MulScalar((u8*)tmp, (u8*)v3D0, &s2C);
    Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s24);
    fn_8015EC78((u8*)v350, (u8*)tmp2);
    Vec4MulScalar((u8*)tmp, (u8*)v3D0, &s28);
    Vec4MulScalar((u8*)tmp2, (u8*)tmp, &s24);
    fn_8015EC78((u8*)v340, (u8*)tmp2);

    u32* e0 = t0 + i;
    u32* e1 = t1 + i;
    u32* e2 = t2 + i;
    while (i < 0x100) {
        Vec4Min((u8*)v300, (u8*)v390, (u8*)v3E0);
        Vec4Min((u8*)v2F0, (u8*)v380, (u8*)v3E0);
        Vec4Min((u8*)v2E0, (u8*)v370, (u8*)v3E0);
        Vec4Max((u8*)tmp, (u8*)v300, (u8*)v330);
        fn_8015EC78((u8*)v300, (u8*)tmp);
        Vec4Max((u8*)tmp, (u8*)v2F0, (u8*)v320);
        fn_8015EC78((u8*)v2F0, (u8*)tmp);
        Vec4Max((u8*)tmp, (u8*)v2E0, (u8*)v310);
        fn_8015EC78((u8*)v2E0, (u8*)tmp);
        Vec4ToInts((u8*)v300, i2D0);
        Vec4ToInts((u8*)v2F0, i2C0);
        Vec4ToInts((u8*)v2E0, i2B0);
        *e0 = PackRamp(p, i2D0);
        *e1 = PackRamp(p, i2C0);
        *e2 = PackRamp(p, i2B0);
        Vec4AddTo((u8*)v390, (u8*)v360);
        Vec4AddTo((u8*)v380, (u8*)v350);
        Vec4AddTo((u8*)v370, (u8*)v340);
        e0++;
        e1++;
        e2++;
        i++;
    }
    fn_80157320();
    fn_80157320();
    fn_80157320();
}

// 0x80160054
// Rebuilds three 1024-entry gamma tables (+0x15C, +0x55C, +0x95C) when the gamma at +0xA4 changes.
void ColorRampFade_BuildGammaTables(u8* arg0) {
    f32 gamma = *(f32*)(arg0 + 0xA4);
    if (*(f32*)(arg0 + 0x158) != gamma) {
        s32 i;
        *(f32*)(arg0 + 0x158) = gamma;
        for (i = 0; i < 0x400; i++) {
            f32 e = 0.8f * *(f32*)(arg0 + 0xA4);
            f32 t = (f32)i / 1023.0f;
            u8* p = arg0 + i;
            *(u8*)(p + 0x15C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
            *(u8*)(p + 0x55C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
            *(u8*)(p + 0x95C) = (u8)(s32)(0.5f + 255.0f * (f32)fn_8033F20C((f64)t, (f64)e));
        }
    }
}

// 0x8016D8C4
// Formats the 17 frame-stat counters (gZcullStats) with their format strings (gZcullStatFormats,
// variable stride), setting up gScreenTextX/62C/630 before each print.
void DebugDrawZcullStats(void) {
    static const u16 kOff[17] = {
        0x00, 0x14, 0x28, 0x3C, 0x50, 0x64, 0x78, 0x90, 0xA8,
        0xC0, 0xD8, 0xF0, 0x108, 0x11C, 0x130, 0x144, 0x158,
    };
    s32 step = gScreenTextLineHeight;
    gScreenTextColor = -1;
    for (s32 k = 0; k < 17; k++) {
        gScreenTextX = 0;
        gScreenTextY = step * (k + 1);
        ScreenText_Printf(gZcullStatFormats + kOff[k], gZcullStats[k]);
    }
}

// 0x8016DAF4
// Per-frame debug overlay: records the frame time in a 32-entry ring (clamped to 0x7FFFFFFF),
// snapshots and clears the render counters, then prints vertex/strip and FPS lines.
void DebugDrawStats(void) {
    char sp210[0x100];
    char sp110[0x100];
    char sp10[0x100];
    f32 spC;
    f32 sp8;

    u64 t = TimeStamp_ElapsedMicros(gStatsTimer);
    u32 lo = (u32)t;
    u32 hi = (u32)(t >> 32);
    u64 prev = ((u64)gStatsPrevTimeHi << 32) | gStatsPrevTimeLo;
    u64 diff = t - prev;
    s32 delta = 0x7FFFFFFF;
    if (diff <= 0x7FFFFFFFu) delta = (s32)diff;
    gStatsPrevTimeLo = lo;
    s32 idx = gFrameTimeRingIndex + 1;
    gStatsPrevTimeHi = hi;
    gFrameTimeRingIndex = idx;
    if (idx >= 0x20) {
        idx = 0;
        gFrameTimeRingIndex = 0;
    }
    *(s32*)(gFrameStats + 0xD8 + idx * 4) = delta;
    if (gFrameTimeRingCount < 0x20) gFrameTimeRingCount += 1;

    u8* src = gFrameStats + 0x50;
    u8* dst = gFrameStats + 0x94;
    for (s32 off = 0; off <= 0x3C; off += 4) {
        if (off != 0x38) *(s32*)(dst + off) = *(s32*)(src + off);
    }
    *(s32*)(dst + 0x38) = gTextureLoadCounter;
    *(s32*)(dst + 0x40) = lbl_805FB4B4;
    gTextureLoadCounter = 0;
    lbl_805FB4B4 = 0;
    memset(src, 0, 0x44);

    sp210[0] = 0;
    if (lbl_805FB5C4 != 0) {
        s32 tristrips = *(s32*)(dst + 0x1C) + *(s32*)(dst + 0x2C);
        s32 verts = *(s32*)(dst + 0x18) + *(s32*)(dst + 0x28);
        f32 avg = 0.0f;
        if (tristrips > 0) {
            avg = ((f32)verts / (f32)tristrips) - 2.0f;
        }
        SysSprintf(sp110, "%d verts, %d tristrips, avg strip=%.2f tris", verts, tristrips, avg);
        strcat(sp210, sp110);
    }
    if (lbl_805FB5CC != 0) {
        Rend_GetFps(gRendThreadState, &spC, &sp8);
        SysSprintf(sp10, "  FPS=%.1f/%d (%.2fmsec)", spC, (s32)(0.5f + sp8), 1000.0f / spC);
        strcat(sp210, sp10);
    }
    if (sp210[0] != 0) {
        s32 v = gScreenTextCharHeight;
        gScreenTextY = 0;
        gScreenTextX = v;
        gScreenTextColor = -1;
        ScreenText_Printf("%s", sp210, v);
    }
    if (lbl_805FB5C8 != 0) DebugDrawZcullStats();
    if (lbl_805FB5D0 != 0) ScreenText_ResetColor();
    ScreenText_DrawAtlas(NULL);
}

// 0x801D5D14
// Starts a screen fade (mode 0 = out, 1 = in, duration f): resets the fader quad and computes the initial alpha.
void Fader_Start(u8 mode, f32 dur) {
    if (gFaderInitialized == 0 || gFaderMode != mode) {
        u8* g = gFaderColor;
        u8* q = g + 0x10;
        u8* r = g + 0x70;
        f32 w = (f32)gScreenWidth;
        f32 h = (f32)gScreenHeight;
        *(f32*)(r + 0x8) = 0.0f;
        *(f32*)(g + 0x70) = 1.0f;
        *(f32*)(r + 0xc) = 0.0f;
        *(f32*)(r + 0x4) = 0.0f;
        *(f32*)(r + 0x10) = 1.0f;
        *(f32*)(r + 0x14) = 0.0f;
        *(f32*)(r + 0x18) = 0.0f;
        gFaderInitialized = 1;
        gFaderMode = mode;
        gFaderDuration = dur;
        gFaderElapsed = 0.0f;
        *(f32*)(g + 0x10) = 0.0f;
        *(f32*)(q + 0x4) = 0.0f;
        *(f32*)(q + 0xc) = 0.0f;
        *(f32*)(q + 0x10) = 0.0f;
        *(f32*)(q + 0x14) = 1.0f;
        *(f32*)(q + 0x18) = 1.0f;
        *(f32*)(q + 0x1c) = 0.0f;
        *(f32*)(q + 0x24) = 1.0f;
        *(f32*)(q + 0x28) = 0.0f;
        *(f32*)(q + 0x2c) = 1.0f;
        *(f32*)(q + 0x30) = 0.0f;
        *(f32*)(q + 0x34) = 1.0f;
        *(f32*)(q + 0x3c) = 0.0f;
        *(f32*)(q + 0x40) = 1.0f;
        *(f32*)(q + 0x44) = 1.0f;
        *(f32*)(q + 0x48) = 1.0f;
        *(f32*)(q + 0x4c) = 1.0f;
        *(f32*)(q + 0x54) = 1.0f;
        *(f32*)(q + 0x58) = 1.0f;
        *(f32*)(q + 0x5c) = 1.0f;
        *(f32*)(r + 0x1c) = 0.0f;
        *(f32*)(r + 0x20) = 1.0f;
        *(f32*)(r + 0x24) = 0.0f;
        *(f32*)(r + 0x28) = 0.0f;
        *(f32*)(r + 0x2c) = 0.0f;
        *(f32*)(g + 0x70) = 1.0f * w;
        *(f32*)(r + 0x4) = 0.0f * h;
        *(f32*)(r + 0x8) = 0.0f * 1.0f;
        *(f32*)(r + 0xc) = 0.0f * w;
        *(f32*)(r + 0x10) = 1.0f * h;
        *(f32*)(r + 0x14) = 0.0f * 1.0f;
        *(f32*)(r + 0x18) = 0.0f * w;
        *(f32*)(r + 0x1c) = 0.0f * h;
        *(f32*)(r + 0x20) = 1.0f * 1.0f;
        *(f32*)(r + 0x24) = 0.0f * w + 0.0f;
        *(f32*)(r + 0x28) = 0.0f * h + 0.0f;
        *(f32*)(r + 0x2c) = 0.0f * 1.0f + 0.0f;
        if (gFaderDisabled != 1) {
            f32 t = 0.0f + 0.0f;
            f32 d = (f32)dur;
            gFaderElapsed = t;
            if (t > d) {
                t = d;
                gFaderElapsed = d;
            }
            f32 total = (f32)dur;
            f32 alpha = 1.0f;
            if (total > 0.0001f) {
                f32 frac = (f32)t / total;
                f32 clamped = 0.0f;
                if (!(frac < 0.0f)) {
                    if (!(frac > 1.0f)) {
                        alpha = frac;
                    }
                    clamped = alpha;
                }
                alpha = clamped;
            }
            if (mode == 1) {
                alpha = 1.0f - alpha;
            }
            *(f32*)(g + 0xc) = alpha;
        }
    }
}

// 0x801D5F6C
// Returns 1 when the fader is not running or its elapsed time has reached the duration.
s32 Fader_IsDone(void) {
    if (gFaderInitialized == 0) {
        return 1;
    }
    return (gFaderElapsed >= gFaderDuration) ? 1 : 0;
}

// 0x801D5F98
// Advances the fader timer by dt (capped at gFaderDuration) and writes the clamped, optionally
// inverted, fade factor to gFaderColor +0xC.
void Fader_Update(f32 dt) {
    f32 v;
    f32 t;
    f32 f;

    if (gFaderInitialized == 0) {
        return;
    }
    if (gFaderDisabled == 1) {
        return;
    }
    v = gFaderElapsed + dt;
    gFaderElapsed = v;
    if (v > gFaderDuration) {
        v = gFaderDuration;
        gFaderElapsed = gFaderDuration;
    }
    f = lbl_805FFEAC;
    if (gFaderDuration > lbl_805FFEB0) {
        t = v / gFaderDuration;
        if (t < lbl_805FFEA8) {
            f = lbl_805FFEA8;
        } else if (t > lbl_805FFEAC) {
            f = lbl_805FFEAC;
        } else {
            f = t;
        }
    }
    if (gFaderMode == 1) {
        f = lbl_805FFEAC - f;
    }
    *(f32*)(gFaderColor + 0xC) = f;
}

// 0x801D603C
// Draws the screen fader: when the fader is initialized and its alpha is not ~0, sets up the render
// state, writes the fader colour into the four vertex colour slots and draws it.
void Fader_Draw(void) {
    if (gFaderInitialized == 0 || gFaderDisabled == 1) return;
    if (*(void**)gFaderTexture == NULL) return;
    f32 alpha = *(f32*)(gFaderColor + 0xC);
    if (alpha > -0.0001f && alpha < 0.0001f) return;     // fully transparent: nothing to draw
    UIRenderModule_BeginFrame(gUiRenderModule);
    UIRenderModule_EndFrame(gUiRenderModule);
    ShadowDepthTest_Disable();
    u32 col = FaderPackedColor();
    *(u32*)(gFaderColor + 0x18) = col;
    *(u32*)(gFaderColor + 0x30) = col;
    *(u32*)(gFaderColor + 0x48) = col;
    *(u32*)(gFaderColor + 0x60) = col;
    UIRenderModule_DrawQuad(gUiRenderModule, *(void**)gFaderTexture, gFaderColor + 0x70, gFaderColor + 0x10);
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x80000005u;
}

// 0x801D65CC
// Copies the four floats of gFaderColor into out.
void Fader_GetColor(u8* out) {
    *(f32*)(out + 0x0) = *(f32*)(gFaderColor + 0x0);
    *(f32*)(out + 0x4) = *(f32*)(gFaderColor + 0x4);
    *(f32*)(out + 0x8) = *(f32*)(gFaderColor + 0x8);
    *(f32*)(out + 0xC) = *(f32*)(gFaderColor + 0xC);
}

// 0x801D6694
// Sets the four floats of the fader colour block (gFaderColor) to the constant lbl_805FFEA8.
void Fader_ResetColor(void) {
    f32 c = lbl_805FFEA8;
    *(f32*)(gFaderColor + 0x0) = c;
    *(f32*)(gFaderColor + 0x4) = c;
    *(f32*)(gFaderColor + 0x8) = c;
    *(f32*)(gFaderColor + 0xC) = c;
}

// 0x801D77C0
// Fills the 0x120-byte debug vertex buffer with a quarter-circle arc (16 steps of sin/cos, w = 1),
// then duplicates the first arc point at +0x110.
void DebugDraw_BuildArc(void) {
    u8* p = gDebugDrawVertexBuffer + 0x10;
    *(f32*)(gDebugDrawVertexBuffer + 0x4) = 0.0f;
    *(f32*)(gDebugDrawVertexBuffer + 0x8) = 0.0f;
    *(f32*)(gDebugDrawVertexBuffer + 0xC) = 0.0f;
    for (s32 i = 1; i <= 0x10; i++) {
        f32 ang = 1.5707964f * (0.25f * (f32)i);
        f32 c = cosf(ang);
        f32 s = sinf(ang);
        *(f32*)(p + 0x4) = s;
        *(f32*)(p + 0x8) = c;
        *(f32*)(p + 0xC) = 1.0f;
        p += 0x10;
    }
    u8* b = gDebugDrawVertexBuffer;
    s32 w0 = *(s32*)(b + 0x10);
    f32 f1 = *(f32*)(b + 0x14);
    f32 f2 = *(f32*)(b + 0x18);
    f32 f3 = *(f32*)(b + 0x1C);
    *(s32*)(b + 0x110) = w0;
    *(f32*)(b + 0x114) = f1;
    *(f32*)(b + 0x118) = f2;
    *(f32*)(b + 0x11C) = f3;
}

// 0x801D79D4
// Debug draw of an arrow / cone: builds a frame whose axis is `dir` (arg2) with a scale from
// (arg5, arg6), moves it to `arg1`, fills the 0x120-byte vertex buffer with `color` (arg3; the
// later entries use a half-brightness variant) and queues it (arg4 picks the draw mode).
void DebugDraw_Arrow(u8* arg0, u8* arg1, u8* arg2, u32 color, s32 mode, f32 scale, f32 angle) {
    if (Camera_GetCurrent() == 0) return;

    u8 m[0x40];
    u8 mT[0x40];
    Vec3 vScale, vTmp, vSide, vUp, vAxis;
    Vec3 tmp;

    fn_800526D0(m);
    f32 s = scale * SinQuarterTurns(0.63661975f * angle);
    fn_80052638();
    fn_800359F4((u8*)&tmp, s, s, scale);
    Vec3Copy(&vScale, &tmp);
    Mtx43SetIdentity(mT);
    Mtx34Copy(m, mT);
    fn_80052638();
    fn_80052638();
    Vec3Assign(&vAxis, (const Vec3*)arg2);

    // Pick a helper vector from the axis' smallest component.
    f32 ax = FloatAbs(vAxis.x);
    f32 ay = FloatAbs(vAxis.y);
    f32 az = FloatAbs(vAxis.z);
    if (ax < ay && ax < az) {
        Vec3SetUnitX(&tmp);
    } else if (ay < ax && ay < az) {
        Vec3SetUnitY(&tmp);
    } else if (az < ax && az < ay) {
        Vec3SetUnitZ(&tmp);
    } else if (ax > ay && ax > az) {
        Vec3SetUnitY(&tmp);
    } else if (ay > ax && ay > az) {
        Vec3SetUnitZ(&tmp);
    } else if (az > ax && az > ay) {
        Vec3SetUnitX(&tmp);
    } else {
        Vec3SetUnitZ(&tmp);
    }
    Vec3Copy(&vUp, &tmp);

    Vec3NormalizeTo(&tmp, &vAxis);
    Vec3Copy(&vAxis, &tmp);
    Vec3Cross(&tmp, &vAxis, &vUp);
    Vec3Copy(&vSide, &tmp);
    Vec3NormalizeTo(&tmp, &vSide);
    Vec3Copy(&vSide, &tmp);
    Vec3Cross(&tmp, &vSide, &vAxis);
    Vec3Copy(&vUp, &tmp);
    Vec3NormalizeTo(&tmp, &vUp);
    Vec3Copy(&vUp, &tmp);

    Vec3Copy((Vec3*)fn_8016EB20(m), &vSide);
    Vec3Copy((Vec3*)fn_8016EB4C(m), (const Vec3*)arg2);
    Vec3Copy((Vec3*)fn_800554D4(m), &vUp);
    Mat33_ScaleRows((f32*)m, (f32*)&vScale);
    Mtx43_Translate(m, arg1);

    if (gDebugDrawBufferReady == 0) {
        gDebugDrawBufferReady = 1;
        DebugDraw_BuildArc();
    }
    fn_80174A24(gDebugDrawVertexBuffer, color);
    u32 dim = (color & 0xFFFFFF) | ((color >> 1) & 0x7F000000);
    for (s32 i = 1; i < 0x12; i++) fn_80174A24(gDebugDrawVertexBuffer + i * 0x10, dim);

    fn_800446BC(arg0, 0);
    GX_DisableCopyFilter();
    ShadowDepthWrite_Disable();
    u8* buf = Rend_AllocDLBytes(0x120);
    memcpy(buf, gDebugDrawVertexBuffer, 0x120u);
    Rend_SetModelMatrix(m);
    if (mode != 0) {
        Rend_DrawColoredVertices(0xA0, 0x12, buf);
    } else {
        Rend_DrawColoredVertices(0xB0, 0x12, buf);
    }
    GX_EnableCopyFilter();
    ShadowDepthWrite_Enable();
}

// 0x801D8090
// Fills the 34-record ring vertex table with sin/cos pairs (even steps give w = 0, odd w = 1) and
// duplicates the first two records at +0x200.
void Beam_BuildRingVerts(void) {
    u8* p = gBeamRingVerts;
    for (s32 i = 0; i < 0x22; i += 2) {
        f32 ang = 1.5707964f * (0.25f * (f32)i);
        f32 c = cosf(ang);
        f32 s = sinf(ang);
        *(f32*)(p + 0x4) = s;
        *(f32*)(p + 0x8) = c;
        *(f32*)(p + 0xC) = 0.0f;
        *(f32*)(p + 0x14) = s;
        *(f32*)(p + 0x18) = c;
        *(f32*)(p + 0x1C) = 1.0f;
        p += 0x20;
    }
    u8* b = gBeamRingVerts;
    s32 w0 = *(s32*)(b + 0x0);
    f32 f5 = *(f32*)(b + 0x4);
    f32 f4 = *(f32*)(b + 0x8);
    f32 f3 = *(f32*)(b + 0xC);
    s32 w1 = *(s32*)(b + 0x10);
    f32 f2 = *(f32*)(b + 0x14);
    f32 f1 = *(f32*)(b + 0x18);
    f32 f0 = *(f32*)(b + 0x1C);
    *(s32*)(b + 0x200) = w0;
    *(f32*)(b + 0x204) = f5;
    *(f32*)(b + 0x208) = f4;
    *(f32*)(b + 0x20C) = f3;
    *(s32*)(b + 0x210) = w1;
    *(f32*)(b + 0x214) = f2;
    *(f32*)(b + 0x218) = f1;
    *(f32*)(b + 0x21C) = f0;
}

// 0x801D82AC
// Draws one camera-facing beam: builds an orthonormal frame around the direction vec (using a helper
// axis picked from its smallest/largest component), posts it with the node, fills the colour records
// and submits the 0x22 quads (twice in the second mode).
void Beam_Draw(u8* arg0, u8* arg1, u8* arg2, u32 arg3, s32 arg4, f32 farg0, f32 farg1) {
    u8   sp108[0x48];
    u8   spD8[0x30];
    Vec3 spC8;
    Vec3 spBC;
    Vec3 spB0;
    Vec3 spA4;
    u8   sp98[12];
    Vec3 tmp;

    if (Camera_GetCurrent() == 0) return;

    fn_800526D0(sp108);
    fn_80052638();
    fn_800359F4(sp98, farg1, farg1, farg0);
    Vec3Copy(&spC8, (Vec3*)sp98);
    Mtx43SetIdentity(spD8);
    Mtx34Copy(sp108, spD8);
    fn_80052638();
    fn_80052638();
    Vec3Assign(&spA4, (Vec3*)arg2);

    // Helper axis for the cross products: the axis along the smallest component first, then the largest.
    if (AbsX(&spA4) < AbsY(&spA4) && AbsX(&spA4) < AbsZ(&spA4)) {
        Vec3SetUnitX(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else if (AbsY(&spA4) < AbsX(&spA4) && AbsY(&spA4) < AbsZ(&spA4)) {
        Vec3SetUnitY(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else if (AbsZ(&spA4) < AbsX(&spA4) && AbsZ(&spA4) < AbsY(&spA4)) {
        Vec3SetUnitZ(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else if (AbsX(&spA4) > AbsY(&spA4) && AbsX(&spA4) > AbsZ(&spA4)) {
        Vec3SetUnitY(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else if (AbsY(&spA4) > AbsX(&spA4) && AbsY(&spA4) > AbsZ(&spA4)) {
        Vec3SetUnitZ(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else if (AbsZ(&spA4) > AbsX(&spA4) && AbsZ(&spA4) > AbsY(&spA4)) {
        Vec3SetUnitX(&tmp);
        Vec3Copy(&spB0, &tmp);
    } else {
        Vec3SetUnitZ(&tmp);
        Vec3Copy(&spB0, &tmp);
    }

    Vec3NormalizeTo(&tmp, &spA4);
    Vec3Copy(&spA4, &tmp);
    Vec3Cross(&tmp, &spA4, &spB0);
    Vec3Copy(&spBC, &tmp);
    Vec3NormalizeTo(&tmp, &spBC);
    Vec3Copy(&spBC, &tmp);
    Vec3Cross(&tmp, &spBC, &spA4);
    Vec3Copy(&spB0, &tmp);
    Vec3NormalizeTo(&tmp, &spB0);
    Vec3Copy(&spB0, &tmp);

    Vec3Copy((Vec3*)fn_8016EB20(sp108), &spBC);
    Vec3Copy((Vec3*)fn_8016EB4C(sp108), (Vec3*)arg2);
    Vec3Copy((Vec3*)fn_800554D4(sp108), &spB0);
    Mat33_ScaleRows((f32*)sp108, (f32*)&spC8);
    Mtx43_Translate(sp108, arg1);

    if (gBeamColorTableReady == 0) {
        gBeamColorTableReady = 1;
        Beam_BuildRingVerts();
    }
    u8* rec = gBeamRingVerts;
    for (s32 i = 0; i < 0x22; i++) {
        fn_80174A24(rec, arg3);
        rec += 0x10;
    }
    fn_800446BC(arg0, 0);
    GX_DisableCopyFilter();
    ShadowDepthWrite_Disable();
    u8* quads = Rend_AllocDLBytes(0x220);
    memcpy(quads, gBeamRingVerts, 0x220);
    Rend_SetModelMatrix(sp108);
    if (arg4 != 0) {
        Rend_DrawColoredVertices(0x98, 0x22, quads);
    } else {
        Rend_DrawColoredVertices(0xB0, 0x22, quads);
        u8* half = Rend_AllocDLBytes(0x220);
        u8* d = half;
        s32 off = 0;
        for (s32 i = 0; i < 0x10; i++) {
            fn_801D7900(d, gBeamRingVerts + off);
            fn_801D7900(half + (i + 0x10) * 0x10, gBeamRingVerts + off + 0x10);
            off += 0x20;
            d += 0x10;
        }
        Rend_DrawColoredVertices(0xB0, 0x10, half);
        Rend_DrawColoredVertices(0xB0, 0x10, half + 0x100);
    }
    GX_EnableCopyFilter();
    ShadowDepthWrite_Enable();
}

// 0x801D87B4
// Queues one beam record (from, dir, colour, a, len, radius) on gQueuedBeamRecords, creating the
// list on first use. The view argument is not read by the function.
void Beam_Queue(u8* view, f32* from, f32* dir, u32 colour, s32 a, f32 len, f32 radius) {
    if (gQueuedBeamRecords == NULL) {
        gQueuedBeamRecords = (u8*)MemAllocDefault(0x2C);
        if (gQueuedBeamRecords != NULL) {
            NodePool_Construct(gQueuedBeamRecords, 0x28, 4, 8, 1);
        }
    }
    u8* p = (u8*)NodePool_AllocItem(gQueuedBeamRecords);
    if (p != NULL) {
        *(f32*)(p + 0x0) = from[0];
        *(f32*)(p + 0x4) = from[1];
        *(f32*)(p + 0x8) = from[2];
        *(f32*)(p + 0xC) = dir[0];
        *(f32*)(p + 0x10) = dir[1];
        *(f32*)(p + 0x14) = dir[2];
        *(f32*)(p + 0x18) = len;
        *(f32*)(p + 0x1C) = radius;
        *(u32*)(p + 0x20) = colour;
        *(u8*)(p + 0x24) = (u8)a;
    }
}

// 0x801D88B0
// Draws and releases each queued beam record in the list at gQueuedBeamRecords via Beam_Draw.
void Beam_DrawQueued(u8* arg0) {
    if (gQueuedBeamRecords != NULL) {
        u8* link = *(u8**)(gQueuedBeamRecords + 0x14);
        u8* node = link != NULL ? link + 8 : NULL;
        while (node != NULL) {
            u8* nextLink = *(u8**)(node - 4);
            u8* next = nextLink != NULL ? nextLink + 8 : NULL;
            Beam_Draw(arg0, node, node + 0xC, *(u32*)(node + 0x20), *(u8*)(node + 0x24),
                        *(f32*)(node + 0x18), *(f32*)(node + 0x1C));
            NodePool_FreeItem(gQueuedBeamRecords, node);
            node = next;
        }
    }
}
}

extern f32 lbl_805FF228;

extern f32 lbl_805FF22C;

extern "C" void Fader_Start(u8, f32);

// 0x80156ABC
extern "C" void fn_80156ABC(void) {}

// 0x80157320
extern "C" void fn_80157320(void) {}

extern "C" {
// 0x8015FD48
// out = (f32)v (signed int to float).
void fn_8015FD48(f32* out, s32 v) {
    *out = (f32)v;
}
}

// Clamps *src into [lbl_805FF22C, lbl_805FF228] (NaN gives the low bound), stores the result and returns it.
// 0x8015FD74
extern "C" f32 ScalarSaturate(u8* a3, u8* a4) {
    f32 v = *(f32*)a4;
    f32 r;
    if (!(v >= lbl_805FF22C)) r = lbl_805FF22C;
    else if (v <= lbl_805FF228) r = v;
    else r = lbl_805FF228;
    *(f32*)a3 = r;
    return r;
}

// 0x80160030
extern "C" void Vec4SumToScalar(u8* dst, u8* a) {
    f32 s = *(f32*)a + *(f32*)(a + 0x4);
    s = *(f32*)(a + 0x8) + s;
    s = *(f32*)(a + 0xC) + s;
    *(f32*)dst = s;
}

// 0x8016DAE8
extern "C" void ScreenText_ResetColor(void) {
    gScreenTextColor = -1;
}

// 0x8016EB20
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_8016EB20(u8* a3) {
    return a3;
}

// 0x8016EB4C
extern "C" u8* fn_8016EB4C(u8* a3) {
    return a3 + 0x18;
}

extern "C" {
// 0x80174A24
// Writes v to *p, then writes the byte-swapped v (asm stores both, in that order).
void fn_80174A24(u8* p, u32 v) {
    u32 s = (v << 24) | ((v & 0xFF00u) << 8) | ((v >> 8) & 0xFF00u) | (v >> 24);
    *(u32*)(p + 0x0) = v;
    *(u32*)(p + 0x0) = s;
}
}

// 0x801D663C
void InitFader(s32 a3, f32 f1) {
    Fader_Start(a3 != 0, f1);
}

// 0x801D7900
extern "C" void fn_801D7900(u8* dst, u8* src) {
    u32 w = *(u32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(u32*)dst = w;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

extern "C" {
void   SgLight_Refresh(u8* obj);                                               // 0x80172E84

void*  SgLight_Create(s32 a, const void* b);                                  // 0x80172F70

void   VideoMode_Init(void);                                                  // 0x80188D24

extern u8*  gDefaultLight;           // 0x805FB5DC (default light)
}

extern "C" u8*  TimeStamp_SetNow(void*);

extern "C" {
// 0x8016DFF0
// Frame-stat/lighting init: creates the "defaultLight" object and sets its fields, clears the
// two stats blocks at gFrameStats (+0x00 and +0x50), then twice rolls the frame-time ring
// (delta of the 64-bit timer, clamped to 0x7FFFFFFF) and shifts the stats block at +0x50 into
// +0x94, taking the two counters gTextureLoadCounter/B4.
// (The original also fills unused stack locals with the same default values; omitted.)
void SgInitDefaultLight(void) {
    VideoMode_Init();
    gDefaultLight = (u8*)SgLight_Create(0, "defaultLight");   // string at 0x80376BC4
    *(f32*)(gDefaultLight + 0x20) = 0.0f;
    *(f32*)(gDefaultLight + 0x24) = 0.0f;
    *(f32*)(gDefaultLight + 0x28) = 0.0f;
    *(f32*)(gDefaultLight + 0x38) = -0.0f;
    *(f32*)(gDefaultLight + 0x3C) = -0.0f;
    *(f32*)(gDefaultLight + 0x40) = -1.0f;
    *(f32*)(gDefaultLight + 0x44) = 0.5f;
    *(f32*)(gDefaultLight + 0x48) = 0.5f;
    *(f32*)(gDefaultLight + 0x4C) = 0.5f;
    *(f32*)(gDefaultLight + 0x50) = 1.0f;
    SgLight_Refresh(gDefaultLight);

    *(f32*)(gFrameStats + 0x4C) = 0.0f;
    u8* cur = gFrameStats + 0x50;
    u8* prev = gFrameStats + 0x94;
    *(f32*)(gFrameStats + 0x00) = 0.0f;
    *(f32*)(gFrameStats + 0x04) = 0.0f;
    *(f32*)(gFrameStats + 0x08) = 0.0f;
    *(f32*)(gFrameStats + 0x0C) = 0.0f;
    *(f32*)(gFrameStats + 0x10) = 0.4f;
    *(f32*)(gFrameStats + 0x14) = 0.4f;
    *(f32*)(gFrameStats + 0x18) = 0.4f;
    *(f32*)(gFrameStats + 0x1C) = 1.0f;
    *(f32*)(gFrameStats + 0x20) = 0.0f;
    *(f32*)(gFrameStats + 0x24) = 0.0f;
    *(f32*)(gFrameStats + 0x28) = 0.0f;
    *(f32*)(gFrameStats + 0x2C) = 1.0f;
    *(f32*)(gFrameStats + 0x30) = 0.0f;
    *(f32*)(gFrameStats + 0x34) = 0.0f;
    *(f32*)(gFrameStats + 0x38) = 0.0f;
    *(f32*)(gFrameStats + 0x3C) = 0.0f;
    *(f32*)(gFrameStats + 0x40) = 0.0f;
    *(f32*)(gFrameStats + 0x44) = 0.0f;
    *(f32*)(gFrameStats + 0x48) = 0.0f;
    *(f32*)(gFrameStats + 0x4C) = 10.0f;
    for (s32 n = 0; n < 2; n++) {
        u64 t = TimeStamp_ElapsedMicros(gStatsTimer);
        u32 lo = (u32)t;
        u32 hi = (u32)(t >> 32);
        u64 d = t - (((u64)gStatsPrevTimeHi << 32) | gStatsPrevTimeLo);
        s32 delta = (s32)(u32)d;
        if (d > 0x7FFFFFFFull) {
            delta = 0x7FFFFFFF;
        }
        gStatsPrevTimeLo = lo;
        s32 idx = gFrameTimeRingIndex + 1;
        gStatsPrevTimeHi = hi;
        gFrameTimeRingIndex = idx;
        if (idx >= 0x20) {
            idx = 0;
            gFrameTimeRingIndex = 0;
        }
        *(s32*)(gFrameStats + 0xD8 + idx * 4) = delta;
        if (gFrameTimeRingCount < 0x20) {
            gFrameTimeRingCount += 1;
        }
        // Shift the current block (+0x50) into the previous block (+0x94); words +0x38/+0x40 are
        // replaced by the two global counters (the original copies them first, then overwrites).
        *(s32*)(prev + 0x00) = *(s32*)(cur + 0x00);
        for (s32 o = 0x4; o <= 0x34; o += 4) {
            *(s32*)(prev + o) = *(s32*)(cur + o);
        }
        *(s32*)(prev + 0x3C) = *(s32*)(cur + 0x3C);
        *(s32*)(prev + 0x38) = gTextureLoadCounter;
        *(s32*)(prev + 0x40) = lbl_805FB4B4;
        gTextureLoadCounter = 0;
        lbl_805FB4B4 = 0;
        memset(cur, 0, 0x44);
    }
}
}

// 0x8016E2FC
extern "C" u8* fn_8016E2FC(void) { return TimeStamp_SetNow(gStatsTimer); }

// 0x801D5D0C
extern "C" void Fader_SetTexture(s32 a3) {
    *(s32*)gFaderTexture = a3;
}

// 0x801D6650
s32 FaderFinished(void) {
    if (gFaderInitialized == 0) return 1;
    return gFaderElapsed >= gFaderDuration;
}
