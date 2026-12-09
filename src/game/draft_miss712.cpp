// Small functions from draft_miss712 (verified against tools/dump.sh asm).
// Skipped (see report): UIGrid_MoveRowBack, UIGrid_MoveColBack (leftover r4 passed to a 1-arg helper),
// UIParticleEffect_SetFlags (4-byte-stride pointer list), CollisionPrimitive_Sphere_Collide (leftover r4 from Vec3Assign return).
#include "types.h"
#include <math.h>

extern "C" {

extern f32 lbl_805FFAB8;
extern f32 lbl_805FFABC;
extern f32 lbl_805FFAC4;
}

extern "C" {

// 0x801AD47C
s32 fn_801AD47C(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4, f32 farg0) {
    s32 useAxis = arg4;
    f32 dx = *(f32*)(arg2 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 dy = *(f32*)(arg2 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 dz = *(f32*)(arg2 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 ox = (farg0 + *(f32*)(arg1 + 0x0)) - fabsf(dx);
    if (ox < lbl_805FFAB8) {
        return 0;
    }
    f32 oy = (farg0 + *(f32*)(arg1 + 0x4)) - fabsf(dy);
    if (oy < lbl_805FFAB8) {
        return 0;
    }
    f32 oz = (farg0 + *(f32*)(arg1 + 0x8)) - fabsf(dz);
    if (oz < lbl_805FFAB8) {
        return 0;
    }
    if (oz > lbl_805FFAB8) {
        useAxis = 0;
    }

    // Pick the axis of least penetration; nx/ny/nz is the push direction, m the depth.
    f32 m;
    f32 nx;
    f32 ny;
    f32 nz;
    if (fabsf(ox) < fabsf(oy)) {
        if (useAxis != 0 || fabsf(ox) < fabsf(oz)) {
            m = fabsf(ox);
            nx = (dx < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
            ny = lbl_805FFAB8;
            nz = lbl_805FFAB8;
        } else {
            m = fabsf(oz);
            nx = lbl_805FFAB8;
            ny = lbl_805FFAB8;
            nz = (dz < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        }
    } else {
        if (useAxis != 0 || fabsf(oy) < fabsf(oz)) {
            m = fabsf(oy);
            nx = lbl_805FFAB8;
            ny = (dy < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
            nz = lbl_805FFAB8;
        } else {
            m = fabsf(oz);
            nx = lbl_805FFAB8;
            ny = lbl_805FFAB8;
            nz = (dz < lbl_805FFAB8) ? lbl_805FFAC4 : lbl_805FFABC;
        }
    }

    f32 px = *(f32*)(arg0 + 0x0) + nx * m;
    f32 py = *(f32*)(arg0 + 0x4) + ny * m;
    f32 pz = *(f32*)(arg0 + 0x8) + nz * m;
    *(f32*)(arg3 + 0x0) = px;
    *(f32*)(arg3 + 0x4) = py;
    *(f32*)(arg3 + 0x8) = pz;
    *(f32*)(arg3 + 0xC) = nx;
    *(f32*)(arg3 + 0x10) = ny;
    *(f32*)(arg3 + 0x14) = nz;
    *(f32*)(arg3 + 0x18) = m;
    return 1;
}

}  // extern "C"
