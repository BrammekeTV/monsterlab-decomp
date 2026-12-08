#include <string.h>
#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include <stddef.h>
#include <math.h>
#include "game/clip_ring.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8*   fn_801D6790(u8* cam);                                     // 0x801D6790 (returns the camera's matrix block)

u8*   fn_801D6D78(void);                                        // 0x801D6D78 (camera record)

extern u8  gCamera[];     // 0x8047C640 (camera)

extern u8  gCameraFacingMatrix[];     // 0x8047D1E8 (camera-facing 3x4 matrix, 12 floats)

extern u8  gViewMatrixCopy[];     // 0x8047D218 (view matrix copy, 12 floats)

extern u32 gViewMatrixMode;       // 0x805F9614 (view matrix mode)

void        fn_8016E304(void* cam);                                             // 0x8016E304

void        fn_8016FB20(void*);                                                 // 0x8016FB20

extern void* gCurrentCamera;          // 0x805FB5F8

extern "C" u8* gMainView;            // 0x805FB75C (main view)

extern u8* gSavedAspectPtr;            // 0x805FB800 (pointer to saved aspect pair)

extern f32 lbl_805FB804;            // 0x805FB804

extern f32 lbl_805FB808;            // 0x805FB808

s32 DisplayList_BytesWritten(void* p);                                       // 0x8015BA30

void Rend_NextDisplayList(void);                                         // 0x8014DE68

void Rend_SetPerspectiveProjection(f32 a, f32 b, f32 c, f32 d);                   // 0x801567CC

void Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);     // 0x801566E8

void fn_80154E54(u8* m);  // 0x80154E54

void Rend_LoadIdentityMatrix(void);                                         // 0x80155D70

void fn_8016DDAC(u8* cam);                                      // 0x8016DDAC
}

extern "C" u8 sRendDLs[];                                           // 0x80401108 (display-list records, 0x94 bytes each)

extern s32 gViewportIndex;                                      // 0x805FB4BC

extern s32 gFrameBudget;                                        // 0x805FB4C8

extern u8* gCameraStack[];                                      // 0x80412AF0 (camera stack)

extern s32 gCameraStackDepth;                                        // 0x805FB600 (camera stack depth)

extern s32 gCameraSetCounter;                                        // 0x805FB5FC (camera set counter)

extern "C" {
void*  EventPost(s32 id, void* sender);                              // 0x801F3918

f32    __cvt_ull_flt(u64 v);                                         // 0x8032FA98 (u64 -> float)

u64    TimeStamp_ElapsedMicros(u8* timer);                                       // 0x801425DC

BOOL   NetDriver_IsServerOrOffline(void);                                            // 0x801F5220

extern u8  gGame[];                  // 0x803B53A0

extern u8  gScriptCtx[];           // 0x803C4298

extern u8  gPlayTimeTimer[];           // 0x805FB768 (timer object)

extern u8  gFpsTimerNeedsInit;             // 0x805F9618 (timer needs init)

extern u32 gCameraFrameCountHi;             // 0x805FB838 (frame counter, high word)

extern u32 gCameraFrameCountLo;             // 0x805FB83C (frame counter, low word)

extern f32 gFramesPerSecond;             // 0x805FB840 (frames per second)

extern f32 gMinFps;             // 0x805FB844 (minimum fps over the last 30 samples)

extern u32 gFpsLastSampleTimeHi;             // 0x805FB848 (last sample time, high word)

extern u32 gFpsLastSampleTimeLo;             // 0x805FB84C (last sample time, low word)

extern s32 gFpsSampleCount;             // 0x805FB850 (sample count)
}

typedef void (*VFn)(void* self, f32 a);

// Slot 0xA8 (fn_800DE49C) clamps the amount and stores it; f1 still holds it on return, but it is no
// result (small_float_leftover.cpp), so the call takes nothing back. It used to be an f32 function:
// with a void prototype the x87 result is never popped and stays in use after the script call.
typedef void (*VFnRet)(void* self, f32 a);

extern "C" {
void*  MemAllocDefault(u32 size);                                   // 0x801D4650

f32    Actor_GroundHeightBelow(u8* zone);                                       // 0x800DE2AC

extern u8   gWorldState[];         // 0x803E6D00 (first word: world block pointer)

extern u8   lbl_8035FD14[];        // 0x8035FD14

extern u8   lbl_8035FF78[];        // 0x8035FF78

extern u8   lbl_8035FEF8[];        // 0x8035FEF8

extern u8   lbl_8035FE20[];        // 0x8035FE20

extern u8   lbl_8035FEA8[];        // 0x8035FEA8

void   operator_delete(void* p);                                      // 0x801D426C

typedef void (*DtorFn)(u8*, s32);

void BufferFree(void* p);

s32   SphereGraph_TestSegments(u8* a, f32* pos, f32* out, f32 f1);              // 0x800DE678
}

extern u8 gIgcMode;               // 0x805FAF64

extern "C" {
void  CameraSetMatrix(void* camera, const f32 mtx[3][4]);            // 0x801D6814

void  UIView_BeginFrame(u8* p);                                            // 0x80009840

void  View_ProjectPointRatios(f32* out, u8* camera, f32* pos);                   // 0x8016F854

extern s32 gScreenWidth;

extern s32 gScreenHeight;

extern f32 lbl_805FD5D8;         // 0.0

extern f32 lbl_805FD5F0;         // 1.0

Vec3  QuatGetAxisY(const Quat* q);                              // 0x801452A8

void  fn_801458B0(f32* quat, f32* a, f32* b);                   // 0x801458B0

extern f32 lbl_805FE708;       // 0x805FE708 (0.0)

extern f32 lbl_805FE70C;       // 0x805FE70C (1.0)

extern f32 lbl_805FE74C;       // 0x805FE74C (3.0)

extern f32 lbl_805FE758;       // 0x805FE758 (0.5)

extern f32 lbl_805FE76C;       // 0x805FE76C (0.01)

extern u8  lbl_805FB1A1;       // 0x805FB1A1

void   SphereGraph_Construct(u8* p);                                                // 0x800DE5B4

extern u8 lbl_8035FDF8[];                    // 0x8035FDF8 (vtable)

extern f32 lbl_805FE8B0;                     // 0x805FE8B0

void  Basis_Orthonormalize(f32* m);                                    // 0x80144C60

u32    RandomU32(void);                                                  // 0x80143460

extern f32 gCameraShakeAmount;            // 0x805FB80C (camera shake amount)
}

// Shared by CameraShake and CameraShakeSynced.
static void CameraShakeImpl(u8* src, f32 a1, f32 a2, f32 a3) {
    if (!NetDriver_IsServerOrOffline()) return;
    u8* pos = *(u8**)(src + 0x4);
    u8* cam = *(u8**)(*(u8**)(gGame + 0xD614) + 0x4);
    f32 dx = *(f32*)(pos + 0x0) - *(f32*)(cam + 0x0);
    f32 dy = *(f32*)(pos + 0x4) - *(f32*)(cam + 0x4);
    f32 dz = *(f32*)(pos + 0x8) - *(f32*)(cam + 0x8);
    if (!(dz * dz + (dx * dx + dy * dy) < 400.0f)) return;
    if (*(u32*)(cam + 0x20) & 0x04000000) {
        u8* ev = (u8*)EventPost(0x25, src);
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = a1;
            *(f32*)(ev + 0x8) = a2;
            *(f32*)(ev + 0xC) = a3;
        }
    } else {
        u8* target = *(u8**)(gScriptCtx + 0x4);
        (*(VFn*)(*(u8**)target + 0xA0))(target, a1);
        (*(VFnRet*)(*(u8**)target + 0xA8))(target, a2);
        (*(VFn*)(*(u8**)target + 0xA4))(target, a3);
    }
}

extern "C" {
// Bilinear blend of the four vec3 corners at base: w0..w3 weight corners 0..3. Writes o[0..2].
static void BlendCorners(u8* base, f32 w0, f32 w1, f32 w2, f32 w3, f32* o) {
    for (s32 c = 0; c < 3; c++) {
        f32 c0 = *(f32*)(base + 0x00 + c * 4);
        f32 c1 = *(f32*)(base + 0x0C + c * 4);
        f32 c2 = *(f32*)(base + 0x18 + c * 4);
        f32 c3 = *(f32*)(base + 0x24 + c * 4);
        o[c] = ((c1 * w1 + c0 * w0) + c2 * w2) + c3 * w3;
    }
}
}

extern "C" {
// 0x800734B4
// Where a world point lies between the two bilinear frustum planes of a camera: the point's
// screen position picks the blend, and the result is |pos - near| / |far - near| clamped to
// 0..1 (0 when the far point equals the near one). cam == NULL loads the current camera first.
f32 CameraPointDepthFraction(u8* cam, f32* pos) {
    f32 mtx[3][4];
    f32 pt[3];
    f32 uv[3];                                       // View_ProjectPointRatios writes three ratios
    f32 a[3];
    f32 b[3];

    if (cam == NULL) {
        u8* obj = *(u8**)(gScriptCtx + 4);
        (*(void (**)(u8*, f32 (*)[4]))(*(u8**)obj + 0x38))(obj, mtx);
        CameraSetMatrix(gCamera, mtx);
        UIView_BeginFrame(gScriptCtx);
        cam = (u8*)gCurrentCamera;
    }
    pt[0] = pos[0];
    pt[1] = pos[1];
    pt[2] = pos[2];
    if (cam == NULL) {
        u8* obj = *(u8**)(gScriptCtx + 4);
        (*(void (**)(u8*, f32 (*)[4]))(*(u8**)obj + 0x38))(obj, mtx);
        CameraSetMatrix(gCamera, mtx);
        UIView_BeginFrame(gScriptCtx);
        cam = (u8*)gCurrentCamera;
    }
    View_ProjectPointRatios(uv, cam, pt);

    f32 w = (f32)gScreenWidth;
    f32 u = (w * uv[0]) / (f32)gScreenWidth;
    if (u < lbl_805FD5D8) u = lbl_805FD5D8;
    else if (u > lbl_805FD5F0) u = lbl_805FD5F0;

    f32 h = (f32)gScreenHeight;
    f32 v = lbl_805FD5F0 - (h * uv[1]) / (f32)gScreenHeight;
    if (v < lbl_805FD5D8) v = lbl_805FD5D8;
    else if (v > lbl_805FD5F0) v = lbl_805FD5F0;

    f32 w1 = u * v;
    f32 w0 = (lbl_805FD5F0 - u) * v;
    f32 w2 = u * (lbl_805FD5F0 - v);
    f32 w3 = (lbl_805FD5F0 - u) * (lbl_805FD5F0 - v);
    BlendCorners(cam + 0x120, w0, w1, w2, w3, a);   // near corners
    BlendCorners(cam + 0x150, w0, w1, w2, w3, b);   // far corners

    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 farLen = lbl_805FD5D8;
    if (len2 > lbl_805FD5D8) farLen = sqrtf(len2);

    f32 ex = pos[0] - a[0];
    f32 ey = pos[1] - a[1];
    f32 ez = pos[2] - a[2];
    f32 dlen2 = ez * ez + (ex * ex + ey * ey);
    f32 nearLen = lbl_805FD5D8;
    if (dlen2 > lbl_805FD5D8) nearLen = sqrtf(dlen2);

    if (farLen != farLen || lbl_805FD5D8 == farLen) return lbl_805FD5D8;
    f32 t = nearLen / farLen;
    if (t < lbl_805FD5D8) return lbl_805FD5D8;
    if (t > lbl_805FD5F0) return lbl_805FD5F0;
    return t;
}

// 0x800DB9A4
// Constructor: sets the table pointers, allocates the 0x40-byte transform block (position 0,
// quaternion 0,0,0,1) and picks up the world's current zone block (0x2C0) with its position and
// the value from Actor_GroundHeightBelow. Returns the object.
u8* GameCamera_Construct(u8* p) {
    *(u8**)(p + 0x0)   = lbl_8035FD14;
    *(u8**)(p + 0x68)  = lbl_8035FF78;
    *(s32*)(p + 0x70)  = 6;
    *(u8**)(p + 0x140) = lbl_8035FEF8;
    *(s32*)(p + 0x148) = 7;
    *(u8**)(p + 0x17C) = lbl_8035FE20;
    *(s32*)(p + 0x184) = 0xC;
    *(f32*)(p + 0x1D8) = 0.0f;
    *(f32*)(p + 0x1DC) = 0.0f;
    *(u8**)(p + 0x1E0) = lbl_8035FEA8;
    *(s32*)(p + 0x1E8) = 0xB;
    *(s32*)(p + 0x8)   = 0;
    *(u8*)(p + 0x18)   = 0;
    u8* blk = (u8*)MemAllocDefault(0x40);
    *(u8**)(p + 0x4) = blk;
    *(f32*)(blk + 0x0) = 0.0f;
    *(f32*)(blk + 0x4) = 0.0f;
    *(f32*)(blk + 0x8) = 0.0f;
    blk = *(u8**)(p + 0x4);
    *(f32*)(blk + 0xC)  = 0.0f;
    *(f32*)(blk + 0x10) = 0.0f;
    *(f32*)(blk + 0x14) = 0.0f;
    *(f32*)(blk + 0x18) = 1.0f;
    *(s32*)(p + 0x2BC) = 0;
    *(f32*)(p + 0xC)   = 0.0f;
    *(f32*)(p + 0x10)  = 0.0f;
    *(f32*)(p + 0x14)  = 0.0f;
    *(s32*)(p + 0x1F8) = 0;
    *(u8*)(p + 0x21)   = 0;
    *(u8*)(p + 0x20)   = 0;
    *(f32*)(p + 0x28)  = 0.0f;
    *(f32*)(p + 0x24)  = 0.0f;
    *(u8*)(p + 0x2C)   = 0;
    *(f32*)(p + 0x30)  = 0.0f;
    *(f32*)(p + 0x3C)  = 0.0f;
    *(f32*)(p + 0x40)  = 0.0f;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x8);
    *(u8**)(p + 0x2C0) = zone;
    if (zone != NULL) {
        u8* v = *(u8**)(zone + 0x4);
        *(f32*)(p + 0x44) = *(f32*)(v + 0x0);
        *(f32*)(p + 0x48) = *(f32*)(v + 0x4);
        *(f32*)(p + 0x4C) = *(f32*)(v + 0x8);
        if (*(u8*)(*(u8**)(zone + 0x4) + 0x34) == 4) {
            *(f32*)(p + 0x5C) = Actor_GroundHeightBelow(zone);
        } else {
            *(f32*)(p + 0x5C) = 0.0f;
        }
    } else {
        *(f32*)(p + 0x44) = 0.0f;
        *(f32*)(p + 0x48) = 0.0f;
        *(f32*)(p + 0x4C) = 0.0f;
        *(f32*)(p + 0x5C) = 0.0f;
    }
    *(f32*)(p + 0x50) = *(f32*)(p + 0x44);
    *(f32*)(p + 0x54) = *(f32*)(p + 0x48);
    *(f32*)(p + 0x58) = *(f32*)(p + 0x4C);
    *(f32*)(p + 0x60) = *(f32*)(p + 0x5C);
    return p;
}

// 0x800DBC64
// Deleting destructor: sets the vtable to lbl_8035FD14, calls its slot 0x90 with (this, del), frees if del > 0.
u8* GameCamera_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = lbl_8035FD14;
        (*(DtorFn*)(lbl_8035FD14 + 0x90))(arg0, arg1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800DBCCC
// Frees the buffer at +0x4 and clears the pointer.
void GameCamera_FreeTransform(u8* arg0) {
    u8* buf = *(u8**)(arg0 + 0x4);
    if (buf != NULL) {
        BufferFree(buf);
        *(u8**)(arg0 + 0x4) = NULL;
    }
}

// 0x800DD58C
// Refreshes the cached follow data of the state in arg0 for modes 3 and 4 (mode at +0x8):
// mode 3 copies position/orientation of the object at +0x4, queries the sub-object at +0x68
// (slot +0xC) for a point and a direction, builds the facing quaternion (fn_801458B0), stores the
// offset to the target (+0x188..) and derives a ramp value at +0x1D8/+0x1DC from its length
// (< 3.0 -> 0.5 * len / 3.0); mode 4 just stores the queried point at +0x1EC.
void GameCamera_RefreshFollow(u8* arg0) {
    typedef void (*VFnQuery)(void* self, f32* a, f32* b, f32 v);
    f32 a[3];
    f32 b[3];
    f32 q[4];
    f32 up[3];
    f32 cc[3];

    s32 mode = *(s32*)(arg0 + 0x8);
    if (mode == 3) {
        u8* r5 = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x1B0) = *(f32*)(r5 + 0x0);
        *(f32*)(arg0 + 0x1B4) = *(f32*)(r5 + 0x4);
        *(f32*)(arg0 + 0x1B8) = *(f32*)(r5 + 0x8);
        Vec3 ax = QuatGetAxisY((const Quat*)(r5 + 0xC));
        *(f32*)(arg0 + 0x1BC) = ax.x;
        u8* r6 = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x1C0) = ax.y;
        *(f32*)(arg0 + 0x1C4) = ax.z;
        *(f32*)(arg0 + 0x1C8) = *(f32*)(r6 + 0xC);
        *(f32*)(arg0 + 0x1CC) = *(f32*)(r6 + 0x10);
        *(f32*)(arg0 + 0x1D0) = *(f32*)(r6 + 0x14);
        *(f32*)(arg0 + 0x1D4) = *(f32*)(r6 + 0x18);
        *(u8*)(arg0 + 0x18) = 1;
        (*(VFnQuery*)(*(u8**)(arg0 + 0x68) + 0xC))(arg0 + 0x68, a, b, lbl_805FE76C);

        f32 x = b[0], y = b[1], z = b[2];
        up[0] = lbl_805FE708;
        up[1] = lbl_805FE708;
        up[2] = lbl_805FE70C;
        f32 inv = 1.0f / sqrtf(z * z + (x * x + y * y));
        b[0] = x * inv;
        b[1] = y * inv;
        b[2] = z * inv;
        fn_801458B0(q, b, up);

        *(f32*)(arg0 + 0x188) = a[0];
        *(f32*)(arg0 + 0x18C) = a[1];
        *(f32*)(arg0 + 0x190) = a[2];
        Vec3 ay = QuatGetAxisY((const Quat*)q);
        *(f32*)(arg0 + 0x194) = ay.x;
        f32 dx = *(f32*)(arg0 + 0x188) - *(f32*)(arg0 + 0x1B0);
        *(f32*)(arg0 + 0x198) = ay.y;
        f32 dy = *(f32*)(arg0 + 0x18C) - *(f32*)(arg0 + 0x1B4);
        *(f32*)(arg0 + 0x19C) = ay.z;
        f32 dz = *(f32*)(arg0 + 0x190) - *(f32*)(arg0 + 0x1B8);
        f32 len = lbl_805FE708;
        *(f32*)(arg0 + 0x1A0) = q[0];
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        *(f32*)(arg0 + 0x1A4) = q[1];
        *(f32*)(arg0 + 0x1A8) = q[2];
        *(f32*)(arg0 + 0x1AC) = q[3];
        if (len2 > len) {
            len = sqrtf(len2);
        }
        if (len < lbl_805FE74C) {
            *(f32*)(arg0 + 0x1DC) = lbl_805FE758 * (len / lbl_805FE74C);
        }
        *(f32*)(arg0 + 0x1D8) = *(f32*)(arg0 + 0x1DC);
        lbl_805FB1A1 = 1;
    } else if (mode == 4) {
        *(u8*)(arg0 + 0x18) = 1;
        (*(VFnQuery*)(*(u8**)(arg0 + 0x68) + 0xC))(arg0 + 0x68, cc, b, lbl_805FE76C);
        *(f32*)(arg0 + 0x1EC) = cc[0];
        *(f32*)(arg0 + 0x1F0) = cc[1];
        *(f32*)(arg0 + 0x1F4) = cc[2];
        lbl_805FB1A1 = 1;
    }
}
}

// 0x800DE4B8
extern "C" void GameCamera_SetShakeDecay(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x10) = f1;
}

// 0x800DE4C0
extern "C" void GameCamera_SetShake(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

extern "C" {
// 0x800DEC78
// Constructor: sets the vtable, initialises the subobject at +0xC, stores the owner at +8 and
// zeroes three floats. Returns the object.
u8* CameraMode_Construct(u8* arg0, s32 arg1) {
    *(void**)arg0 = lbl_8035FDF8;
    SphereGraph_Construct(arg0 + 0xC);
    *(s32*)(arg0 + 0x8) = arg1;
    *(f32*)(arg0 + 0x50) = lbl_805FE8B0;
    *(f32*)(arg0 + 0x34) = lbl_805FE8B0;
    *(f32*)(arg0 + 0x3C) = lbl_805FE8B0;
    return arg0;
}

// 0x800DECD8
// Per-frame update of a timed blend: wraps the angle at +0x34 into [-pi, pi], counts down +0x3C by dt,
// and drives the blend factor at +0x44 from the timer at +0x50 (or the ratio +0x20/+0x48).
// Returns whether the blend factor is non-zero.
s32 CameraMode_Update(u8* arg0, f32 dt) {
    u8* cam = *(u8**)(gScriptCtx + 8);
    u8* sensor = *(u8**)(cam + 0x2c0);
    u8* posp = *(u8**)(sensor + 4);
    f32 pos[3];
    pos[0] = *(f32*)(posp + 0x0);
    pos[1] = *(f32*)(posp + 0x4);
    pos[2] = *(f32*)(posp + 0x8);
    *(u8*)(arg0 + 0x55) = (u8)SphereGraph_TestSegments(arg0 + 0xc, pos, (f32*)(arg0 + 0x20), *(f32*)(sensor + 0x14));
    s32 blocked = 0;
    s32 timed = 0;
    if (*(f32*)(arg0 + 0x3c) > 0.0f && gIgcMode == 0) timed = 1;
    if (timed != 0) {
        s32 ok = 1;
        u32 t = *(u32*)(arg0 + 0x8) - 4;
        if (t <= 0xA && ((1u << t) & 0x423u)) ok = 0;
        if (ok != 0) blocked = 1;
    }
    f32 ang = *(f32*)(arg0 + 0x34);
    f32 a1;
    if (ang < -6.2831855f) a1 = -6.2831855f;
    else if (ang > 6.2831855f) a1 = 6.2831855f;
    else a1 = ang;
    if (a1 < -3.1415927f) a1 += 6.2831855f;
    else if (a1 > 3.1415927f) a1 -= 6.2831855f;
    f32 a2;
    if (a1 < -3.1415927f) a2 = -3.1415927f;
    else if (a1 > 3.1415927f) a2 = 3.1415927f;
    else a2 = a1;
    *(f32*)(arg0 + 0x34) = a2;
    *(f32*)(arg0 + 0x3c) = *(f32*)(arg0 + 0x3c) - dt;
    f32 dur = *(f32*)(arg0 + 0x4c);
    if (dur > 0.0f) {
        if (*(u8*)(arg0 + 0x54) != 0 && *(u8*)(arg0 + 0x55) != 0 && blocked == 0) {
            *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x50) + dt;
        } else {
            *(f32*)(arg0 + 0x50) = *(f32*)(arg0 + 0x50) - dt;
        }
        f32 c = 0.0f;
        f32 hi = *(f32*)(arg0 + 0x4c);
        f32 v = *(f32*)(arg0 + 0x50);
        if (0.0f < hi) {
            if (v < 0.0f) c = 0.0f;
            else c = (v > hi) ? hi : v;
        } else {
            if (v < hi) c = hi;
            else c = (v > 0.0f) ? 0.0f : v;
        }
        *(f32*)(arg0 + 0x50) = c;
        *(f32*)(arg0 + 0x44) = c / *(f32*)(arg0 + 0x4c);
    } else if (*(u8*)(arg0 + 0x54) != 0 && *(u8*)(arg0 + 0x55) != 0 && blocked == 0) {
        f32 ratio = *(f32*)(arg0 + 0x20) / *(f32*)(arg0 + 0x48);
        f32 f3 = 0.0f;
        if (ratio < 0.0f) f3 = 0.0f;
        else f3 = (ratio > 1.0f) ? 1.0f : ratio;
        *(f32*)(arg0 + 0x44) = f3;
    } else {
        *(f32*)(arg0 + 0x44) = 0.0f;
    }
    f32 blend = *(f32*)(arg0 + 0x44);
    s32 nearZero = 0;
    if (blend > -0.0001f && blend < 0.0001f) nearZero = 1;
    return nearZero == 0;
}

// 0x800E7884
// Shakes the camera when the source is within 20 units of the camera target: through an event
// (0x25) carrying the three amounts when the target has flag 0x04000000, otherwise directly
// through the camera object's virtual slots 0xA0, 0xA8 and 0xA4.
void CameraShake(void* a0, f32 a1, f32 a2, f32 a3) {
    CameraShakeImpl((u8*)a0, a1, a2, a3);
}

// 0x800E79DC
// Identical to CameraShake in the original code.
void CameraShakeSynced(void* a0, f32 a1, f32 a2, f32 a3) {
    CameraShakeImpl((u8*)a0, a1, a2, a3);
}
}

// 0x8016C290
extern "C" void Camera_8016C290(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

extern "C" {
// 0x80170044
// Pops the camera stack, sets the projection and builds the inverse view matrix from the
// camera's 3x3 basis (+0x00..0x20, rows normalised) and translation (+0x24..0x2C) into +0x90..0xBC.
void CameraStack_Pop(void* unused) {
    s32 depth = gCameraStackDepth - 1;
    gCameraStackDepth = depth;
    u8* cam = gCameraStack[depth];
    gCurrentCamera = cam;
    if (cam == NULL) return;
    if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x12A0 > gFrameBudget) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94);
    }
    if (*(s32*)(cam + 0x188) != 0) {
        Rend_SetPerspectiveProjection(*(f32*)(cam + 0x180), *(f32*)(cam + 0x184), *(f32*)(cam + 0x194), *(f32*)(cam + 0x198));
    } else {
        f32 hw = *(f32*)(cam + 0x180);
        f32 hh = *(f32*)(cam + 0x184);
        Rend_SetOrthoProjection(-hw, hw, -hh, hh, *(f32*)(cam + 0x194), *(f32*)(cam + 0x198));
    }
    gCameraSetCounter += 1;
    f32 m0 = *(f32*)(cam + 0x0);
    f32 m1 = *(f32*)(cam + 0x4);
    f32 m3 = *(f32*)(cam + 0xC);
    f32 m4 = *(f32*)(cam + 0x10);
    f32 m5 = *(f32*)(cam + 0x14);
    f32 m6 = *(f32*)(cam + 0x18);
    f32 m7 = *(f32*)(cam + 0x1C);
    f32 m2 = *(f32*)(cam + 0x8);
    f32 m8 = *(f32*)(cam + 0x20);
    f32 invB = 1.0f / ((m5 * m5) + ((m3 * m3) + (m4 * m4)));
    f32 invA = 1.0f / ((m2 * m2) + ((m0 * m0) + (m1 * m1)));
    f32 invC = 1.0f / ((m8 * m8) + ((m6 * m6) + (m7 * m7)));
    f32 c01 = m1 * invB;
    f32 c11 = m4 * invB;
    f32 c00 = m0 * invA;
    f32 c10 = m3 * invA;
    f32 c21 = m7 * invB;
    f32 c20 = m6 * invA;
    f32 c02 = m2 * invC;
    f32 c12 = m5 * invC;
    f32 c22 = m8 * invC;
    f32 tx = -*(f32*)(cam + 0x24);
    f32 ty = -*(f32*)(cam + 0x28);
    f32 tz = -*(f32*)(cam + 0x2C);
    *(f32*)(cam + 0x90) = c00;
    *(f32*)(cam + 0x94) = c10;
    *(f32*)(cam + 0x98) = c20;
    *(f32*)(cam + 0x9C) = c01;
    *(f32*)(cam + 0xA0) = c11;
    *(f32*)(cam + 0xA4) = c21;
    *(f32*)(cam + 0xA8) = c02;
    *(f32*)(cam + 0xAC) = c12;
    *(f32*)(cam + 0xB0) = c22;
    f32 p6 = (c10 * tx) + (c11 * ty);
    f32 p9 = c00 * tx;
    f32 p9b = p9 + (c01 * ty);
    f32 p11 = c02 * tz;
    f32 p3 = (c20 * tx) + (c21 * ty);
    f32 tB4 = p11 + p9b;
    f32 p7 = c12 * tz;
    f32 p5 = c22 * tz;
    *(f32*)(cam + 0xB4) = tB4;
    f32 tB8 = p7 + p6;
    *(f32*)(cam + 0xB8) = tB8;
    f32 tBC = p5 + p3;
    *(f32*)(cam + 0xBC) = tBC;
    fn_80154E54(cam + 0x90);
    Rend_LoadIdentityMatrix();
    fn_8016DDAC(cam);
}

// 0x801D5850
// Returns the 3x4 view matrix block: a copy of the camera's matrix, or (mode 0) that matrix with the
// x axis column of every row negated and composed with the current camera record into a second block.
u8* Camera_GetViewMatrix(void) {
    f32* src = (f32*)fn_801D6790(gCamera);
    f32 sv[12];
    for (s32 i = 0; i < 12; i++) sv[i] = src[i];
    f32* view = (f32*)gViewMatrixCopy;

    if ((s32)gViewMatrixMode != 0) {
        for (s32 i = 0; i < 12; i++) view[i] = sv[i];
        return gViewMatrixCopy;
    }

    for (s32 i = 0; i < 12; i++) view[i] = sv[i];
    f32* c = (f32*)fn_801D6D78();
    f32* out = (f32*)gCameraFacingMatrix;

    f32 m0 = view[0] * -1.0f;
    f32 m1 = view[1] * 1.0f;
    f32 m2 = view[2] * 1.0f;
    f32 m3 = view[3] * -1.0f;
    f32 m4 = view[4] * 1.0f;
    f32 m5 = view[5] * 1.0f;
    f32 m6 = view[6] * -1.0f;
    f32 m7 = view[7] * 1.0f;
    f32 m8 = view[8] * 1.0f;
    f32 m9 = view[9] * -1.0f;
    f32 m10 = view[10] * 1.0f;
    f32 m11 = view[11] * 1.0f;
    view[0] = m0;
    view[1] = m1;
    view[2] = m2;
    view[3] = m3;
    view[4] = m4;
    view[5] = m5;
    view[6] = m6;
    view[7] = m7;
    view[8] = m8;
    view[9] = m9;
    view[10] = m10;
    view[11] = m11;

    f32 c0 = c[0], c3 = c[3], c6 = c[6];
    f32 c1 = c[1], c4 = c[4], c7 = c[7];
    f32 c2 = c[2], c5 = c[5], c8 = c[8];

    out[0] = c6 * m2 + (c0 * m0 + c3 * m1);
    out[1] = c7 * m2 + (c1 * m0 + c4 * m1);
    out[3] = c6 * m5 + (c0 * m3 + c3 * m4);
    out[4] = c7 * m5 + (c1 * m3 + c4 * m4);
    out[6] = c6 * m8 + (c0 * m6 + c3 * m7);
    out[7] = c7 * m8 + (c1 * m6 + c4 * m7);
    out[9] = c[9] + (c6 * m11 + (c0 * m9 + c3 * m10));
    out[10] = c[10] + (c7 * m11 + (c1 * m9 + c4 * m10));
    out[2] = c8 * m2 + (c2 * m0 + c5 * m1);
    out[5] = c8 * m5 + (c2 * m3 + c5 * m4);
    out[8] = c8 * m8 + (c2 * m6 + c5 * m7);
    out[11] = c[11] + (c8 * m11 + (c2 * m9 + c5 * m10));
    return gCameraFacingMatrix;
}

// 0x801D66C4
// Sets the main view aspect pair (a, b); re-initializes the camera if it changed and saves the pair.
void Camera_SetAspect(f32 a, f32 b) {
    if (lbl_805FB804 != a || lbl_805FB808 != b) {
        s32 redo = 0;
        lbl_805FB804 = a;
        lbl_805FB808 = b;
        if (gCurrentCamera != NULL) {
            redo = 1;
            CameraStack_Pop(gMainView);
        }
        *(f32*)(gMainView + 0x194) = a;
        *(f32*)(gMainView + 0x198) = b;
        fn_8016E304(gMainView);
        if (redo != 0) {
            fn_8016FB20(gMainView);
        }
        *(f32*)(gSavedAspectPtr + 0x0) = a;
        *(f32*)(gSavedAspectPtr + 0x4) = b;
    }
}

// 0x801D6A4C
// Builds the camera's 4x3 view matrix in cam (12 floats) from the 4x3 matrix a: rotation rows 1 and 2
// both come from a[6..8], row 0 is a[0..2] negated, translation a[9..11] (plus a random camera shake of
// +-gCameraShakeAmount/2 per axis when the shake amount is positive). The matrix goes through Basis_Orthonormalize, rows
// 0 and 2 are negated again, and the result is stored and passed to fn_8016E304.
void Camera_BuildViewMatrix(void* cam, const f32* a) {
    f32 m[12];
    m[1] = 0.0f;
    m[0] = 1.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 1.0f;
    m[5] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 1.0f;
    m[9] = 0.0f;
    m[10] = 0.0f;
    m[11] = 0.0f;
    m[6] = a[6];
    m[7] = a[7];
    m[8] = a[8];
    m[3] = a[6];
    m[4] = a[7];
    m[5] = a[8];
    m[0] = -a[0];
    m[1] = -a[1];
    m[2] = -a[2];
    m[9] = a[9];
    m[10] = a[10];
    m[11] = a[11];
    if (gCameraShakeAmount > 0.0f) {
        f32 h = 0.5f * gCameraShakeAmount;
        f32 sx = -h + ((h - -h) * (2.3283064e-10f * (f32)RandomU32()));
        f32 sy = -h + ((h - -h) * (2.3283064e-10f * (f32)RandomU32()));
        f32 sz = -h + ((h - -h) * (2.3283064e-10f * (f32)RandomU32()));
        m[9] = m[9] + sx;
        m[10] = m[10] + sy;
        m[11] = m[11] + sz;
    }
    Basis_Orthonormalize(m);
    m[0] = -m[0];
    m[1] = -m[1];
    m[2] = -m[2];
    m[6] = -m[6];
    m[7] = -m[7];
    m[8] = -m[8];
    f32* out = (f32*)cam;
    for (s32 i = 0; i < 12; i++) out[i] = m[i];
    fn_8016E304(cam);
}

// 0x801D6E4C
// Builds a camera matrix (12 floats) from the 3x4 source at m: reorders the rows, runs Basis_Orthonormalize on
// them, negates rows 0 and 2, and hands the result to fn_8016E304. With the flag at gViewMatrixMode set,
// defers to Camera_BuildViewMatrix instead.
void Camera_BuildMatrix(u8* unused, f32* m, f32* cam) {
    f32 t[12];
    if (gViewMatrixMode != 0) {
        Camera_BuildViewMatrix(cam, m);
        return;
    }
    t[3] = m[6];
    t[4] = m[7];
    t[5] = m[8];
    t[0] = m[3];
    t[1] = m[4];
    t[2] = m[5];
    t[6] = m[0];
    t[7] = m[1];
    t[8] = m[2];
    t[9] = m[9];
    t[10] = m[10];
    t[11] = m[11];
    Basis_Orthonormalize(t);
    cam[0] = -t[0];
    cam[1] = -t[1];
    cam[2] = -t[2];
    cam[3] = t[3];
    cam[4] = t[4];
    cam[5] = t[5];
    cam[6] = -t[6];
    cam[7] = -t[7];
    cam[8] = -t[8];
    cam[9] = t[9];
    cam[10] = t[10];
    cam[11] = t[11];
    fn_8016E304(cam);
}
}

// 0x801D8ACC
extern "C" void CameraSetFov(u8* a3, f32 f1) { *(f32*)(a3 + 0xAC) = f1; }

extern "C" {
// 0x801D8C04
// Frame-rate sampler: once more than 100000 timer ticks passed since the last sample, computes
// fps = 1000000 * frames / elapsed (elapsed clamped to 0x7FFFFFFF), keeps the minimum over 30
// samples in gMinFps, and restarts the frame counter.
void CameraUpdate(void* camera) {
    (void)camera;  // the original ignores its argument
    if (gFpsTimerNeedsInit != 0) {
        u64 t = TimeStamp_ElapsedMicros(gPlayTimeTimer);
        gFpsLastSampleTimeLo = (u32)t;
        gFpsLastSampleTimeHi = (u32)(t >> 32);
        gFpsTimerNeedsInit = 0;
    }
    u64 now = TimeStamp_ElapsedMicros(gPlayTimeTimer);
    u64 last = ((u64)gFpsLastSampleTimeHi << 32) | gFpsLastSampleTimeLo;
    if (last + 100000 < now) {
        u64 delta = now - last;
        if (delta > 0x7FFFFFFF) delta = 0x7FFFFFFF;
        f32 fps = (1000000.0f * (f32)(s32)gCameraFrameCountLo) / __cvt_ull_flt(delta);
        gFramesPerSecond = fps;
        if (gFpsSampleCount < 0x1E) {
            f32 m = gMinFps;
            if (m >= fps) m = fps;
            gMinFps = m;
            gFpsSampleCount += 1;
        } else {
            gMinFps = fps;
            gFpsSampleCount = 0;
        }
        gFpsLastSampleTimeLo = (u32)now;
        gCameraFrameCountLo = 0;
        gCameraFrameCountHi = 0;
        gFpsLastSampleTimeHi = (u32)(now >> 32);
    }
}
}

extern "C" {
f32 sqrtf(f32 x);

f32 fn_8033F1FC(f32 y, f32 x);                               // 0x8033F1FC (MSL atan2)

f64 fn_8033F1F8(f64 x);                                      // 0x8033F1F8 (MSL asin)

u32   PadGetHeld(s32 chan);                                         // 0x801B9B98

void  StickRead(s32 channel, f32* x, f32* y);                       // 0x80147704

extern f32 lbl_805FE830;          // 0x805FE830

extern f32 lbl_805FE850;          // 0x805FE850

extern f32 lbl_805FE854;          // 0x805FE854

extern f32 lbl_805FE858;          // 0x805FE858

extern f32 lbl_805FE860;          // 0x805FE860

extern f32 lbl_805FE864;          // 0x805FE864

extern f32 lbl_805FE868;          // 0x805FE868

extern f32 lbl_805FE86C;          // 0x805FE86C

extern f32 lbl_805FE870;          // 0x805FE870

extern f32 lbl_805FE874;          // 0x805FE874

extern f32 lbl_805FE878;          // 0x805FE878

extern f32 lbl_805FE87C;          // 0x805FE87C

extern f32 lbl_805FE880;          // 0x805FE880
}

extern "C++" f32 GetSign10(u8* p);              // 0x80013F70

extern "C++" f32 GetSignFlip11(u8* p);          // 0x80013F54

extern "C" {
f32  cosf(f32 x);                                                    // 0x8033EC98 (MSL)

f32  sinf(f32 x);                                                    // 0x8033F0A4 (MSL)
}

extern "C" void Camera_SetAspect(f32, f32);

extern "C" {
// 0x800DBBA4
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* FreeLookCamera_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x800DF630
// Sets arg0 from the quaternion's axis: yaw (+0xC), pitch (+0x10), then a point at arg1
// offset by 0.8 times the axis (+0x14..+0x1C), clearing +0x20, +0x24 and +0x28.
void FreeLookCamera_SetPose(u8* arg0, u8* arg1, u8* quat) {
    Vec3 axis = QuatGetAxisY((const Quat*)quat);
    f32 len2;
    f32 len = 0.0f;
    f32 zt;

    *(f32*)(arg0 + 0xC) = fn_8033F1FC(axis.y, axis.x);
    len2 = (axis.z * axis.z) + ((axis.x * axis.x) + (axis.y * axis.y));
    if (len2 > 0.0f) {
        len = sqrtf(len2);
    }
    if (len < 0.001f) {
        *(f32*)(arg0 + 0x10) = 0.0f;
        *(f32*)(arg0 + 0xC) = 0.0f;
    } else {
        zt = axis.z / len;
        if (zt < -1.0f) {
            *(f32*)(arg0 + 0x10) = -3.1415927f;
        }
        if (zt > 1.0f) {
            *(f32*)(arg0 + 0x10) = 3.1415927f;
        } else {
            *(f32*)(arg0 + 0x10) = (f32)fn_8033F1F8((f64)zt);
        }
    }
    *(f32*)(arg0 + 0x14) = *(f32*)(arg1 + 0x0) + (axis.x * 0.8f);
    *(f32*)(arg0 + 0x18) = *(f32*)(arg1 + 0x4) + (axis.y * 0.8f);
    *(f32*)(arg0 + 0x1C) = *(f32*)(arg1 + 0x8) + (axis.z * 0.8f);
    *(f32*)(arg0 + 0x20) = 0.0f;
    *(f32*)(arg0 + 0x24) = 0.0f;
    *(f32*)(arg0 + 0x28) = 0.0f;
}

// 0x800DF7C4
// Free-look camera step: reads the pad stick, turns it into yaw/pitch deltas (or, with the other
// held buttons, into a pan velocity), clamps yaw to +-pi and pitch to +-85 degrees, and blends
// the pan velocity at +0x20..+0x28 toward the target.
void FreeLookCamera_ReadInput(u8* arg0, f32 dt) {
    f32 yawIn = lbl_805FE830;
    f32 pitchIn = yawIn;
    f32 pan[3];
    pan[0] = lbl_805FE830;   // sp10
    pan[1] = lbl_805FE830;   // sp14
    pan[2] = lbl_805FE830;   // sp18
    f32 sx, sy;              // stick x (spC), y (sp8)

    s32 chan = *(s32*)(gScriptCtx + 0x38);
    StickRead(chan * 16 + 0xE, &sx, &sy);

    if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x10) {
        yawIn = sx * GetSign10(gGame + 0xC448);
        pitchIn = -sy * GetSignFlip11(gGame + 0xC448);
    } else if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x20) {
        pan[0] = sx;
        pan[1] = lbl_805FE830;
        pan[2] = sy;
    } else if (PadGetHeld(*(s32*)(gScriptCtx + 0x38)) & 0x100) {
        s32 xDead = 0;
        if (sx > lbl_805FE860 && sx < lbl_805FE864) xDead = 1;
        bool skip = false;
        if (xDead != 0) {
            s32 yDead = 0;
            if (sy > lbl_805FE860 && sy < lbl_805FE864) yDead = 1;
            if (yDead != 0) skip = true;
        }
        if (!skip) {
            // Dominant stick axis becomes a +-1 step.
            s32 stepX = 0;
            s32 stepY = 0;
            if (fabsf(sx) > fabsf(sy)) {
                stepX = (sx > lbl_805FE830) ? 1 : -1;
            } else {
                stepY = (sy > lbl_805FE830) ? 1 : -1;
            }
            pan[0] = (f32)stepX + pan[0];
            pan[1] = (f32)stepY + pan[1];
        }
    } else {
        s32 xDead = 0;
        if (sx > lbl_805FE860 && sx < lbl_805FE864) xDead = 1;
        bool skip = false;
        if (xDead != 0) {
            s32 yDead = 0;
            if (sy > lbl_805FE860 && sy < lbl_805FE864) yDead = 1;
            if (yDead != 0) skip = true;
        }
        if (!skip) {
            yawIn = sx * GetSign10(gGame + 0xC448);
            pitchIn = -sy * GetSignFlip11(gGame + 0xC448);
        }
    }

    f32 t = lbl_805FE870 * (dt * lbl_805FE868);

    // Yaw (+0xC): add, clamp to +-2pi, wrap into +-pi, clamp again.
    f32 yaw = *(f32*)(arg0 + 0xC) + yawIn * t;
    *(f32*)(arg0 + 0xC) = yaw;
    f32 y1;
    if (yaw < lbl_805FE874) y1 = lbl_805FE874;
    else if (yaw > lbl_805FE878) y1 = lbl_805FE878;
    else y1 = yaw;
    if (y1 < lbl_805FE850) y1 = y1 + lbl_805FE878;
    else if (y1 > lbl_805FE858) y1 = y1 - lbl_805FE878;
    f32 y2;
    if (y1 < lbl_805FE850) y2 = lbl_805FE850;
    else if (y1 > lbl_805FE858) y2 = lbl_805FE858;
    else y2 = y1;

    // Pitch (+0x10): add, clamp to +-(85 degrees).
    f32 pitch = *(f32*)(arg0 + 0x10) + pitchIn * t;
    *(f32*)(arg0 + 0xC) = y2;
    f32 maxPitch = lbl_805FE870 * lbl_805FE86C;
    *(f32*)(arg0 + 0x10) = pitch;
    if (pitch >= maxPitch) pitch = maxPitch;
    f32 p2 = pitch;
    *(f32*)(arg0 + 0x10) = pitch;
    f32 minPitch = lbl_805FE870 * -lbl_805FE86C;
    if (!(p2 > minPitch)) p2 = minPitch;

    f32 cur = *(f32*)(arg0 + 0x20);
    f32 scaled0 = pan[0] * lbl_805FE87C;
    *(f32*)(arg0 + 0x10) = p2;
    pan[0] = scaled0;
    f32 blend = lbl_805FE880 * dt;
    pan[1] = pan[1] * lbl_805FE87C;
    pan[2] = pan[2] * lbl_805FE87C;
    if (fabsf(scaled0) < fabsf(cur)) {
        *(f32*)(arg0 + 0x20) = scaled0;
    } else {
        *(f32*)(arg0 + 0x20) = blend * scaled0 + (lbl_805FE854 - blend) * cur;
    }

    cur = *(f32*)(arg0 + 0x24);
    if (fabsf(pan[1]) < fabsf(cur)) {
        *(f32*)(arg0 + 0x24) = pan[1];
    } else {
        *(f32*)(arg0 + 0x24) = blend * pan[1] + (lbl_805FE854 - blend) * cur;
    }

    cur = *(f32*)(arg0 + 0x28);
    if (fabsf(pan[2]) < fabsf(cur)) {
        *(f32*)(arg0 + 0x28) = pan[2];
    } else {
        *(f32*)(arg0 + 0x28) = blend * pan[2] + (lbl_805FE854 - blend) * cur;
    }
}

// 0x800DFC44
// Moves the object along its velocity rotated by the orientation quaternion (q * v * q^-1) and
// writes the facing vector (arg2) and the point 0.8 units behind the new position (arg1).
s32 FreeLookCamera_Update(u8* arg0, f32* arg1, f32* arg2, f32 farg0) {
    f32 q[4];
    f32 up[3];
    f32 v[3];

    FreeLookCamera_ReadInput(arg0, farg0);
    f32 sy = sinf(*(f32*)(arg0 + 0xC));
    f32 cy = cosf(*(f32*)(arg0 + 0xC));
    f32 sp = sinf(*(f32*)(arg0 + 0x10));
    f32 cp = cosf(*(f32*)(arg0 + 0x10));
    arg2[2] = sp;
    arg2[0] = cy * cp;
    arg2[1] = sy * cp;
    v[0] = *(f32*)(arg0 + 0x20) * farg0;
    v[1] = *(f32*)(arg0 + 0x24) * farg0;
    v[2] = *(f32*)(arg0 + 0x28) * farg0;
    up[0] = 0.0f;
    up[1] = 0.0f;
    up[2] = 1.0f;
    fn_801458B0(q, arg2, up);

    f32 qx = q[0], qy = q[1], qz = q[2], qw = q[3];
    f32 vx = v[0], vy = v[1], vz = v[2];
    f32 nx = -qx, ny = -qy, nz = -qz;
    // t = q * (v, 0)
    f32 A = ((qy * vz) + ((qw * vx) + (qx * 0.0f))) - (qz * vy);
    f32 B = (qz * vx) + ((qy * 0.0f) + ((qw * vy) - (qx * vz)));
    f32 C = (qz * 0.0f) + (((qw * vz) + (qx * vy)) - (qy * vx));
    f32 D = (((qw * 0.0f) - (qx * vx)) - (qy * vy)) - (qz * vz);
    // r = t * conj(q)
    f32 X = ((B * nz) + ((D * nx) + (A * qw))) - (C * ny);
    f32 Y = (C * nx) + ((B * qw) + ((D * ny) - (A * nz)));
    f32 Z = (C * qw) + (((D * nz) + (A * ny)) - (B * nx));

    f32 px = *(f32*)(arg0 + 0x14) + X;
    f32 py = *(f32*)(arg0 + 0x18) + Y;
    f32 pz = *(f32*)(arg0 + 0x1C) + Z;
    *(f32*)(arg0 + 0x18) = py;
    *(f32*)(arg0 + 0x14) = px;
    *(f32*)(arg0 + 0x1C) = pz;
    arg1[0] = px - arg2[0] * 0.8f;
    arg1[1] = py - arg2[1] * 0.8f;
    arg1[2] = pz - arg2[2] * 0.8f;
    return 1;
}
}

// 0x801CB938
extern "C" s32 Camera_GetCurrent(void) { return *(s32*)&gCurrentCamera; }

// 0x801D6780
extern "C" void Camera_RestoreSavedAspect(void) {
    u8* p = gSavedAspectPtr;
    Camera_SetAspect(*(f32*)(p + 8), *(f32*)(p + 12));
}
