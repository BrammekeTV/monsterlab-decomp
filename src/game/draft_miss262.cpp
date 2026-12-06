// UI entity vertex colour setup, UIEntity bone-offset placement, and a ribbon/quad builder.
#include "types.h"
#include <math.h>
#include "engine/math.h"

extern "C" {

s32  fn_800DB944(f32* out, u8* obj);                           // 0x800DB944

}

extern "C" {

// 0x801BF4B8
// Builds a two-sided ribbon along a polyline. For each of the *(u32*)(arg0+0x38) points (stored
// from +0x4C, stride 0xC) computes the normal as cross(point - origin, segment direction),
// normalises it and writes point +/- normal * halfWidth (halfWidth = *(f32*)(owner+0x54)) into the
// vertex array at *(arg0+0x48), stride 0x30: +0xC..+0x14 and +0x24..+0x2C.
void fn_801BF4B8(u8* arg0) {
    u8* owner = *(u8**)arg0;
    f32 half = *(f32*)(owner + 0x54);
    f32 origin[3];   // sp68
    fn_800DB944(origin, owner);

    u8* p = arg0;
    s32 off = 0;
    for (u32 i = 0; i < *(u32*)(arg0 + 0x38); i++) {
        f32 d0, d1, d2;
        if (i != 0) {
            d0 = *(f32*)(p + 0x4C) - *(f32*)(p + 0x40);
            d1 = *(f32*)(p + 0x50) - *(f32*)(p + 0x44);
            d2 = *(f32*)(p + 0x54) - *(f32*)(p + 0x48);
        } else {
            d0 = *(f32*)(p + 0x58) - *(f32*)(p + 0x4C);
            d1 = *(f32*)(p + 0x5C) - *(f32*)(p + 0x50);
            d2 = *(f32*)(p + 0x60) - *(f32*)(p + 0x54);
        }
        f32 e0 = *(f32*)(p + 0x4C) - origin[0];
        f32 e1 = *(f32*)(p + 0x50) - origin[1];
        f32 e2 = *(f32*)(p + 0x54) - origin[2];
        f32 c2 = e0 * d1 - e1 * d0;
        f32 c1 = e2 * d0 - e0 * d2;
        f32 c0 = e1 * d2 - e2 * d1;
        f32 len2 = c2 * c2 + (c0 * c0 + c1 * c1);
        f32 n0, n1, n2;
        if (len2 == 0.0f) {
            n0 = 0.0f;
            n1 = 0.0f;
            n2 = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            n0 = c0 * inv;
            n1 = c1 * inv;
            n2 = c2 * inv;
        }
        f32 t0 = n0 * half;
        f32 t1 = n1 * half;
        f32 t2 = n2 * half;
        f32 px = *(f32*)(p + 0x4C);
        f32 py = *(f32*)(p + 0x50);
        f32 pz = *(f32*)(p + 0x54);
        u8* v = *(u8**)(arg0 + 0x48) + off;
        *(f32*)(v + 0xC) = px + t0;
        *(f32*)(v + 0x10) = py + t1;
        *(f32*)(v + 0x14) = pz + t2;
        p += 0xC;
        v = *(u8**)(arg0 + 0x48) + off;
        off += 0x30;
        *(f32*)(v + 0x24) = px - t0;
        *(f32*)(v + 0x28) = py - t1;
        *(f32*)(v + 0x2C) = pz - t2;
    }
}

}  // extern "C"
