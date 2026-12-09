// Mixed helpers (0x8007xxxx - 0x8016xxxx): level object-table scans, MIDI/wavetable file loading,
// GX capture-layer rendering, and a few small record setups.
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

void QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);         // 0x80145EE8

extern void* gDefaultLight;              // 0x805FB5DC

extern f32 lbl_805FF5E8;                // 0x805FF5E8 (0.0f)
extern f32 lbl_805FF604;                // 0x805FF604 (rotation angle)
}

extern "C" {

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
