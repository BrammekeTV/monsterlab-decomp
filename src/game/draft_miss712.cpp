// Small functions from draft_miss712 (verified against tools/dump.sh asm).
// Skipped (see report): UIGrid_MoveRowBack, UIGrid_MoveColBack (leftover r4 passed to a 1-arg helper),
// UIParticleEffect_SetFlags (4-byte-stride pointer list), CollisionPrimitive_Sphere_Collide (leftover r4 from Vec3Assign return).
#include "types.h"
#include <math.h>

extern "C" {
s32   CameraMode_Update(u8* p, f32 dt);                                        // 0x800DECD8

f32   fn_8033F1FC(f32 y, f32 x);                                         // 0x8033F1FC (MSL atan2)
u8*   fn_801483BC(s32 idx);                                              // 0x801483BC

extern u8  gScriptCtx[];

extern f32 lbl_805FE978;
extern f32 lbl_805FE97C;
extern f32 lbl_805FE980;
extern f32 lbl_805FE984;
extern f32 lbl_805FE988;

extern f32 lbl_80600110;
extern f32 lbl_80600114;
extern f32 lbl_80600118;
extern f32 lbl_8060011C;
extern f32 lbl_80600120;
extern f32 lbl_80600124;
extern f32 lbl_80600128;
extern f32 lbl_8060012C;

extern f32 lbl_805FFAB8;
extern f32 lbl_805FFABC;
extern f32 lbl_805FFAC4;
}

extern "C" {

// 0x800E3040
s32 CIFixedTrackPlayer_Update(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    if (CameraMode_Update(arg0, farg0) == 0) {
        return 0;
    }
    u8* cam = *(u8**)(gScriptCtx + 0x8);
    f32 camX = *(f32*)(cam + 0x80);
    f32 camY = *(f32*)(cam + 0x84);
    f32 camZ = *(f32*)(cam + 0x88);
    f32 camA = *(f32*)(cam + 0x98);
    f32 camB = *(f32*)(cam + 0x9C);
    f32 camC = *(f32*)(cam + 0xA0);

    // Blend weight from the cosine of the angle at +0x44.
    f32 c = cosf(lbl_805FE97C * (lbl_805FE980 * *(f32*)(arg0 + 0x44)));
    f32 t = lbl_805FE984 * (lbl_805FE988 + c);
    f32 w = lbl_805FE988 * (lbl_805FE988 - t) + lbl_805FE978 * t;

    *(f32*)(arg0 + 0x68) = camA;
    *(f32*)(arg0 + 0x6C) = camB;
    *(f32*)(arg0 + 0x70) = camC;

    u8* pos = *(u8**)(arg0 + 0x58);
    f32 ox = (*(f32*)(pos + 0x8) - camX) * w + camX;
    f32 oy = (*(f32*)(pos + 0xC) - camY) * w + camY;
    f32 oz = (*(f32*)(pos + 0x10) - camZ) * w + camZ;
    *(f32*)(arg0 + 0x5C) = ox;
    *(f32*)(arg0 + 0x60) = oy;
    *(f32*)(arg0 + 0x64) = oz;
    *(f32*)(arg1 + 0x0) = ox;
    *(f32*)(arg1 + 0x4) = oy;
    *(f32*)(arg1 + 0x8) = oz;

    f32 vx = camA - ox;
    f32 vy = camB - oy;
    f32 vz = camC - oz;
    *(f32*)(arg2 + 0x0) = vx;
    *(f32*)(arg2 + 0x4) = vy;
    *(f32*)(arg2 + 0x8) = vz;

    f32 d2 = vz * vz + (vx * vx + vy * vy);
    if (d2 == lbl_805FE978) {
        *(f32*)(arg2 + 0x0) = lbl_805FE978;
        *(f32*)(arg2 + 0x4) = lbl_805FE978;
        *(f32*)(arg2 + 0x8) = lbl_805FE978;
    } else {
        // asm uses frsqrte + Newton steps; sqrtf gives the same single-precision result.
        f32 inv = 1.0f / sqrtf(d2);
        *(f32*)(arg2 + 0x0) = vx * inv;
        *(f32*)(arg2 + 0x4) = vy * inv;
        *(f32*)(arg2 + 0x8) = vz * inv;
    }
    return 1;
}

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

// 0x801F6610
f32 fn_801F6610(u8* arg0, s32 arg1) {
    u8* T = fn_801483BC(*(s32*)(arg0 + 0x4));
    s32 n = *(s32*)(T + 0xC);
    s32 s = *(s32*)(T + 0x10) + arg1;
    u8* arr = *(u8**)(T + 0x4);

    u8* e0 = arr + (s % n) * 0x84;
    f32 ang1 = fn_8033F1FC(*(f32*)(e0 + 0x38), *(f32*)(e0 + 0x34));
    f32 first = lbl_80600114 + lbl_80600114 * (lbl_80600110 * ang1);

    u8* e1 = arr + ((s + 1) % n) * 0x84;
    u8* e2 = arr + (s % n) * 0x84;
    u8* e3 = arr + ((s + 2) % n) * 0x84;
    u8* e4 = arr + ((s + 3) % n) * 0x84;
    u8* e5 = arr + ((s + 4) % n) * 0x84;

    f32 xa = lbl_80600118 * *(f32*)(e2 + 0xC) + lbl_8060011C * *(f32*)(e1 + 0xC);
    f32 ya = lbl_80600118 * *(f32*)(e2 + 0x10) + lbl_8060011C * *(f32*)(e1 + 0x10);
    f32 xb = lbl_80600120 * *(f32*)(e3 + 0xC) + xa;
    f32 yb = lbl_80600120 * *(f32*)(e3 + 0x10) + ya;
    f32 xc = lbl_8060011C * *(f32*)(e4 + 0xC) + xb;
    f32 yc = lbl_8060011C * *(f32*)(e4 + 0x10) + yb;
    f32 xd = lbl_80600118 * *(f32*)(e5 + 0xC) + xc;
    f32 yd = lbl_80600118 * *(f32*)(e5 + 0x10) + yc;
    f32 ang2 = fn_8033F1FC(yd, xd);

    f32 alt = lbl_80600114 * (-(lbl_80600110 * ang2));
    f32 f31 = first;
    if ((s8)*(s8*)(e0 + 0x5E) != 2) {
        f31 = alt;
    }
    f31 = f31 - lbl_80600114;
    while (f31 > lbl_80600128) {
        f31 = f31 - lbl_80600124;
    }
    while (f31 < lbl_8060012C) {
        f31 = f31 + lbl_80600124;
    }
    return f31;
}

}  // extern "C"
