// Mixed functions: entity hit callback (0x80067C30), graph search (0x800D5DE4),
// UI keyframe interpolation (0x801AA218) and a debug arrow/cone draw (0x801D79D4).
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {

f32   FloatAbs(f32 v);                                // 0x80058240
void  Vec3Assign(Vec3* out, const Vec3* v);           // 0x80053354
void  Vec3Copy(Vec3* out, const Vec3* v);             // 0x80052640
void  Vec3NormalizeTo(Vec3* out, const Vec3* v);      // 0x80055D9C
void  Vec3SetUnitZ(Vec3* v);                          // 0x800549A8
void  fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);    // 0x800359F4
u8*   Rend_AllocDLBytes(s32 n);                             // 0x80044634
void  fn_800446BC(void*, int);                        // 0x800446BC
void  fn_80052638(void);                           // 0x80052638 (empty leaf)
void  fn_800526D0(u8* out);                           // 0x800526D0
void  Mtx34Copy(u8* dst, const u8* src);            // 0x8005535C
u8*   fn_800554D4(u8* mtx);                           // 0x800554D4
void  Mtx43SetIdentity(u8* out);                           // 0x800557B4
void  fn_8007FD98(u8* m, u8* v);                      // 0x8007FD98
void  fn_800C09C0(Vec3* out);                         // 0x800C09C0
void  Vec3Cross(Vec3* out, const Vec3* a, const Vec3* b);  // 0x800C11A4 (cross product)
f32   fn_800C11F0(f32 x);                             // 0x800C11F0
void  GX_DisableCopyFilter(void);                              // 0x8010AB3C
void  GX_EnableCopyFilter(void);                              // 0x8010AB70
void  fn_80149094(Vec3* out);                         // 0x80149094
void   fn_80152620(s32 a, s32 b, u8* quad);            // 0x80152620
void  ShadowDepthWrite_Enable(void);                              // 0x80154318
void  Rend_SetModelMatrix(u8* m);                             // 0x80155724
u8*   fn_8016EB20(u8* m);                             // 0x8016EB20 (returns its argument)
u8*   fn_8016EB4C(u8* m);                             // 0x8016EB4C (returns m + 0x18)
void  fn_80174A24(u8* p, u32 color);                  // 0x80174A24
void  DebugDraw_BuildArc(void);                              // 0x801D77C0
void  Mat33_ScaleRows(f32* m, f32* v);                    // 0x801D7E9C
s32   Camera_GetCurrent(void);                              // 0x801CB938
void* memcpy(void* d, const void* s, unsigned long n);

extern u8 gDebugDrawVertexBuffer[];     // 0x8047D378 (0x120-byte debug draw vertex buffer)
extern u8 gDebugDrawBufferReady;       // 0x805FB824 (debug draw buffer initialised flag)
}

extern "C++" void ShadowDepthWrite_Disable(void);   // 0x80154358

extern "C" {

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
    f32 s = scale * fn_800C11F0(0.63661975f * angle);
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
        fn_80149094(&tmp);
    } else if (ay < ax && ay < az) {
        fn_800C09C0(&tmp);
    } else if (az < ax && az < ay) {
        Vec3SetUnitZ(&tmp);
    } else if (ax > ay && ax > az) {
        fn_800C09C0(&tmp);
    } else if (ay > ax && ay > az) {
        Vec3SetUnitZ(&tmp);
    } else if (az > ax && az > ay) {
        fn_80149094(&tmp);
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
    fn_8007FD98(m, arg1);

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
        fn_80152620(0xA0, 0x12, buf);
    } else {
        fn_80152620(0xB0, 0x12, buf);
    }
    GX_EnableCopyFilter();
    ShadowDepthWrite_Enable();
}

}  // extern "C"
