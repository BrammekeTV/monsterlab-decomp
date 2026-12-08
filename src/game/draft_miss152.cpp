// Mixed helpers (0x8007xxxx - 0x8016xxxx): level object-table scans, MIDI/wavetable file loading,
// GX capture-layer rendering, and a few small record setups.
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

void QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);         // 0x80145EE8

void LightFogParams_Init(u8* p);                                                // 0x8015EB3C

extern void* gDefaultLight;              // 0x805FB5DC

extern f32 lbl_805FF228;                // 0x805FF228
extern f32 lbl_805FF22C;                // 0x805FF22C
extern f32 lbl_805FF250;                // 0x805FF250
extern f32 lbl_805FF5E8;                // 0x805FF5E8 (0.0f)
extern f32 lbl_805FF604;                // 0x805FF604 (rotation angle)
}

extern "C" {

// 0x801601DC
// Initialises a camera/light record: copies the 10 floats at +0x78 to +0x118, the bytes at +0/+1 and 29
// floats at +4..+0x74 to +0xA0/+0xA1/+0xA4.., and sets the default state fields.
void fn_801601DC(u8* p) {
    LightFogParams_Init(p);
    for (s32 i = 0; i < 10; i++) {
        *(f32*)(p + 0x118 + i * 4) = *(f32*)(p + 0x78 + i * 4);
    }
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 29; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x14C) = lbl_805FF228;
    *(f32*)(p + 0x150) = lbl_805FF228;
    *(s32*)(p + 0x140) = 1;
    *(f32*)(p + 0x154) = lbl_805FF250;
    *(s32*)(p + 0x144) = 0;
    *(f32*)(p + 0x158) = lbl_805FF22C;
}

// 0x8016DDAC
// Rotates the vector at +0x18 by the quaternion built from the axis at +0/+4/+8 (angle lbl_805FF604) and
// writes the result into the X/Y/Z fields at +0x38/+0x3C/+0x40 of the object at gDefaultLight.
void fn_8016DDAC(u8* p) {
    Vec3 axis;
    Quat q;
    f32 vx = *(f32*)(p + 0x18);
    f32 vy = *(f32*)(p + 0x1C);
    f32 vz = *(f32*)(p + 0x20);
    axis.x = *(f32*)(p + 0x0);
    axis.y = *(f32*)(p + 0x4);
    axis.z = *(f32*)(p + 0x8);
    QuatFromAxisAngle(&q, &axis, lbl_805FF604);
    f32 z0 = lbl_805FF5E8;
    f32 nx = -q.x;
    f32 nz = -q.z;
    f32 ny = -q.y;
    // t = q * (0, v)
    f32 tx = ((q.y * vz) + ((q.w * vx) + (q.x * z0))) - (q.z * vy);
    f32 tw = (((q.w * z0) - (q.x * vx)) - (q.y * vy)) - (q.z * vz);
    f32 ty = (q.z * vx) + ((q.y * z0) + ((q.w * vy) - (q.x * vz)));
    f32 tz = (q.z * z0) + (((q.w * vz) + (q.x * vy)) - (q.y * vx));
    // r = t * conj(q)
    f32 rx = ((ty * nz) + ((tw * nx) + (tx * q.w))) - (tz * ny);
    f32 ry = (tz * nx) + ((ty * q.w) + ((tw * ny) - (tx * nz)));
    f32 rz = (tz * q.w) + (((tw * nz) + (tx * ny)) - (ty * nx));
    *(f32*)((u8*)gDefaultLight + 0x38) = rx;
    *(f32*)((u8*)gDefaultLight + 0x3C) = ry;
    *(f32*)((u8*)gDefaultLight + 0x40) = rz;
}

}  // extern "C"
