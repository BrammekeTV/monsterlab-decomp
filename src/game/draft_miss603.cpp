// Small functions in 0x800B-0x802Fxxxx: spin/offset helpers, record release loops, sound
// playback wrappers, and a few math and table helpers.
#include "types.h"
#include "engine/math.h"

extern "C" {

u32 RandomU32(void);                                         // 0x80143460

f32 cosf(f32 x);
f32 sinf(f32 x);
f32 sqrtf(f32 x);

void fn_801458B0(f32* quat, f32* a, f32* b);                 // 0x801458B0
void fn_80146180(void* quat, const Vec3* axis, f32 angle);   // 0x80146180

extern u8 lbl_805FB1A1;         // 0x805FB1A1

// Shared helper for the two spin-offset functions: scrambles a random offset of the
// base vector and rotates a fixed axis by it. lo and span are in degrees (scaled by 1/90).
static void SpinOffset(f32* out, const f32* base, f32 lo, f32 span) {
    f32 mag = 0.011111111f * (lo + (span * (2.3283064e-10f * (f32)RandomU32())));
    f32 scale = 7.5f + (1.0f * (2.3283064e-10f * (f32)RandomU32()));
    Quat q;
    f32 a[3] = {0.0f, 0.0f, 1.0f};
    f32 b[3] = {0.0f, 1.0f, 0.0f};
    fn_801458B0((f32*)&q, a, b);
    Vec3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_80146180(&q, &up, (RandomU32() & 1) ? mag : -mag);
    Vec3 ay = QuatGetAxisY(&q);
    out[0] = base[0] + ay.x * scale;
    out[1] = base[1] + ay.y * scale;
    out[2] = base[2] + ay.z * scale;
}

// Returns the low 32 bits of a u64 as a pointer (matches the PPC r4 half of a 64-bit return).
static inline u8* LowWord(u64 v) {
    return (u8*)(u64)(u32)v;
}

// 0x800BD6D4
// Random offset of arg1 into arg0 (spin by 60 + 75*rand degrees, scaled).
void MysticBrew_RandomGhostOffset(u8* arg0, u8* arg1) {
    SpinOffset((f32*)arg0, (const f32*)arg1, 60.0f, 75.0f);
}

// 0x800DD3D4
// Copies the transform (7 floats from src+0..0x18), stores its axis-Y and the two points,
// normalises the direction arg2 - arg1 and builds the quaternion from it into arg0+0x1A0.
void fn_800DD3D4(u8* arg0, u8* arg1, u8* arg2) {
    u8* src = *(u8**)(arg0 + 0x4);
    Vec3 ax;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 len2;
    f32 inv;
    f32 vz[3];

    *(f32*)(arg0 + 0x1B0) = *(f32*)(src + 0x0);
    *(f32*)(arg0 + 0x1B4) = *(f32*)(src + 0x4);
    *(f32*)(arg0 + 0x1B8) = *(f32*)(src + 0x8);
    *(f32*)(arg0 + 0x1C8) = *(f32*)(src + 0xC);
    *(f32*)(arg0 + 0x1CC) = *(f32*)(src + 0x10);
    *(f32*)(arg0 + 0x1D0) = *(f32*)(src + 0x14);
    *(f32*)(arg0 + 0x1D4) = *(f32*)(src + 0x18);
    ax = QuatGetAxisY((const Quat*)(src + 0xC));
    *(f32*)(arg0 + 0x1BC) = ax.x;
    *(f32*)(arg0 + 0x1C0) = ax.y;
    *(f32*)(arg0 + 0x1C4) = ax.z;
    *(f32*)(arg0 + 0x188) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x18C) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x190) = *(f32*)(arg1 + 0x8);
    dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg1 + 0x0);
    dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg1 + 0x4);
    dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg1 + 0x8);
    len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    inv = 1.0f / sqrtf(len2);
    *(f32*)(arg0 + 0x194) = dx * inv;
    *(f32*)(arg0 + 0x198) = dy * inv;
    *(f32*)(arg0 + 0x19C) = dz * inv;
    vz[0] = 0.0f;
    vz[1] = 0.0f;
    vz[2] = 1.0f;
    fn_801458B0((f32*)(arg0 + 0x1A0), (f32*)(arg0 + 0x194), vz);
    lbl_805FB1A1 = 1;
}

// 0x801CA624
// Rotates the vector at arg0+0x5C+0x6C (x, y, z) by the three angles in arg1 (x, y, z times pi/2),
// then stores the result into arg0+0x30..0x38 and the constant from +0x78 into +0x3C.
void fn_801CA624(u8* arg0, u8* arg1) {
    u8* tr = *(u8**)(arg0 + 0x5C);
    f32 vx = *(f32*)(tr + 0x6C);
    f32 vy = *(f32*)(tr + 0x70);
    f32 vz = *(f32*)(tr + 0x74);
    f32 a0 = 1.5707964f * *(f32*)(arg1 + 0x0);
    f32 a1 = 1.5707964f * *(f32*)(arg1 + 0x4);
    f32 a2 = 1.5707964f * *(f32*)(arg1 + 0x8);
    f32 c;
    f32 s;
    f32 ny;
    f32 nz;
    f32 nx;

    c = (f32)cosf(a0);
    s = (f32)sinf(a0);
    ny = (vy * c) - (vz * s);
    nz = (vz * c) + (vy * s);
    vy = ny;
    vz = nz;

    c = (f32)cosf(a1);
    s = (f32)sinf(a1);
    nz = (vz * c) - (vx * s);
    nx = (vx * c) + (vz * s);
    vx = nx;
    vz = nz;

    c = (f32)cosf(a2);
    s = (f32)sinf(a2);
    ny = (vy * c) + (vx * s);
    nx = (vx * c) - (vy * s);
    vy = ny;
    vx = nx;

    *(f32*)(arg0 + 0x3C) = *(f32*)(tr + 0x78);
    *(f32*)(arg0 + 0x38) = vz;
    *(f32*)(arg0 + 0x34) = vy;
    *(f32*)(arg0 + 0x30) = vx;
}

}  // extern "C"
