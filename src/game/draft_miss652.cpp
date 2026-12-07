#include "types.h"
#include "engine/math.h"

extern "C" {

void fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u8* e);         // 0x801C4B90
void fn_801C5CC0(u8* obj, f32* a, f32* b);                              // 0x801C5CC0

extern u8  lbl_803C4298[];   // 0x803C4298

extern f32 lbl_805FD468;     // 0x805FD468 (0.0f)
extern f32 lbl_805FD480;     // 0x805FD480 (0.5f)
extern f32 lbl_805FD484;     // 0x805FD484 (1.0f)

}

// Normalizes (x, y, z) into out; the zero vector stays zero (the original guards frsqrte the same way).
static inline void NormalizeOrZero(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    if (lbl_805FD468 == len2) {
        out[0] = lbl_805FD468;
        out[1] = lbl_805FD468;
        out[2] = lbl_805FD468;
    } else {
        f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

extern "C" {

// 0x8006697C
// Computes the half-extent vector at +0x188 (a perpendicular to the direction towards the player
// or towards +0x1A0 / +0x1AC, scaled by half of the value at +0xEC of the object at +0x228), then
// feeds the two points pos +/- vector to the colliders at +0x234 and +0x238.
void Projectile_ComputeHalfExtent(u8* p) {
    f32 n[3];
    f32 a[3];
    f32 hi[3];
    f32 lo[3];
    u32 flags = *(u32*)(p + 0x244);

    if (flags & 0x2000) {
        u8* pos = *(u8**)(p + 0x4);
        u8* tgt = *(u8**)(*(u8**)(lbl_803C4298 + 0x4) + 0x4);
        f32 px = *(f32*)(pos + 0x0);
        f32 py = *(f32*)(pos + 0x4);
        f32 pz = *(f32*)(pos + 0x8);
        a[0] = *(f32*)(tgt + 0x0) - px;
        a[1] = *(f32*)(tgt + 0x4) - py;
        a[2] = *(f32*)(tgt + 0x8) - pz;
        f32 cx, cy, cz;
        if (flags & 0x20000) {
            f32 vx = *(f32*)(p + 0x1A0) - px;
            f32 vy = *(f32*)(p + 0x1A4) - py;
            f32 vz = *(f32*)(p + 0x1A8) - pz;
            cx = a[1] * vz - a[2] * vy;
            cy = a[2] * vx - a[0] * vz;
            cz = a[0] * vy - a[1] * vx;
        } else {
            f32 wx = *(f32*)(p + 0x1AC);
            f32 wy = *(f32*)(p + 0x1B0);
            f32 wz = *(f32*)(p + 0x1B4);
            cx = a[1] * wz - a[2] * wy;
            cy = a[2] * wx - a[0] * wz;
            cz = a[0] * wy - a[1] * wx;
        }
        NormalizeOrZero(n, cx, cy, cz);
        f32 s = lbl_805FD480 * *(f32*)(*(u8**)(p + 0x228) + 0xEC);
        *(f32*)(p + 0x188) = n[0] * s;
        *(f32*)(p + 0x18C) = n[1] * s;
        *(f32*)(p + 0x190) = n[2] * s;
    } else {
        f32 zero = lbl_805FD468;
        f32 one = lbl_805FD484;
        f32 c0, c1, c2;
        if (flags & 0x20000) {
            u8* pos = *(u8**)(p + 0x4);
            f32 vx = *(f32*)(p + 0x1A0) - *(f32*)(pos + 0x0);
            f32 vy = *(f32*)(p + 0x1A4) - *(f32*)(pos + 0x4);
            f32 vz = *(f32*)(p + 0x1A8) - *(f32*)(pos + 0x8);
            // cross product of v with the axis (0, 0, 1)
            c0 = vy * one - vz * zero;
            c1 = vz * zero - vx * one;
            c2 = vx * zero - vy * zero;
        } else {
            f32 wx = *(f32*)(p + 0x1AC);
            f32 wy = *(f32*)(p + 0x1B0);
            f32 wz = *(f32*)(p + 0x1B4);
            c0 = wy * one - wz * zero;
            c1 = wz * zero - wx * one;
            c2 = wx * zero - wy * zero;
        }
        *(f32*)(p + 0x188) = c0;
        *(f32*)(p + 0x18C) = c1;
        *(f32*)(p + 0x190) = c2;
        NormalizeOrZero(n, *(f32*)(p + 0x188), *(f32*)(p + 0x18C), *(f32*)(p + 0x190));
        *(f32*)(p + 0x188) = n[0];
        *(f32*)(p + 0x18C) = n[1];
        *(f32*)(p + 0x190) = n[2];
        f32 s = lbl_805FD480 * *(f32*)(*(u8**)(p + 0x228) + 0xEC);
        *(f32*)(p + 0x188) = n[0] * s;
        *(f32*)(p + 0x18C) = n[1] * s;
        *(f32*)(p + 0x190) = n[2] * s;
    }
    u8* pos = *(u8**)(p + 0x4);
    hi[0] = *(f32*)(pos + 0x0) + *(f32*)(p + 0x188);
    hi[1] = *(f32*)(pos + 0x4) + *(f32*)(p + 0x18C);
    hi[2] = *(f32*)(pos + 0x8) + *(f32*)(p + 0x190);
    pos = *(u8**)(p + 0x4);
    lo[0] = *(f32*)(pos + 0x0) - *(f32*)(p + 0x188);
    lo[1] = *(f32*)(pos + 0x4) - *(f32*)(p + 0x18C);
    lo[2] = *(f32*)(pos + 0x8) - *(f32*)(p + 0x190);
    u8* col = *(u8**)(p + 0x234);
    if (col != NULL) {
        fn_801C4B90(col, hi, lo, 0, 0, *(u8**)(*(u8**)col + 0x4));
    }
    col = *(u8**)(p + 0x238);
    if (col != NULL) {
        fn_801C5CC0(col, hi, lo);
    }
}

}  // extern "C"
