// Character/physics helpers in 0x8005xxxx-0x8006xxxx: collision-shape corner transform, character
// velocity integration, ground (platform) tracking, the per-frame movement step and the
// character teardown.
#include <math.h>
#include <stddef.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

void   QuatFromMtx(Quat* out, const f32 m[12]);                  // 0x801456E4

extern u8  jumptable_803597C0[];    // 0x803597C0 (+0x40: four Vec3 corner points)
extern f32 gCollisionRefPoints[12];        // 0x803C5498 (four Vec3 points, transformed in place)
extern f32 lbl_803C54C8[3];         // 0x803C54C8

extern f32 lbl_805FB108;            // 0x805FB108
extern f32 lbl_805FB10C;            // 0x805FB10C
extern u8  lbl_805FB110;            // 0x805FB110

}

extern "C" {

// 0x80054B48
// Places a collision shape's four reference points (gCollisionRefPoints) in the world: builds a 3x3
// matrix plus translation from the shape record arg1 (kind 4: axis-aligned box, kind 7: oriented
// box with rotation matrix at +0x3C and half extents at +0x6C, else identity), transforms the
// points by it, stores the shape position (arg0) and the two extra floats.
void CollisionShape_PlaceRefPoints(u8* arg0, u8* arg1, f32 farg0, f32 farg1) {
    const f32* tbl = (const f32*)(jumptable_803597C0 + 0x40);
    for (s32 i = 0; i < 12; ++i) gCollisionRefPoints[i] = tbl[i];

    f32 m[12];   // 3x3 matrix (row-major, 9 floats) followed by the translation
    switch (*(s32*)(arg1 + 0xC)) {
    case 4: {
        f32 sx = *(f32*)(arg1 + 0x3C) * 2.0f;
        f32 sy = *(f32*)(arg1 + 0x40) * 2.0f;
        f32 sz = *(f32*)(arg1 + 0x44) * 2.0f;
        m[0] = sx;   m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = sy;   m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = sz;
        m[9] = *(f32*)(arg1 + 0x14);
        m[10] = *(f32*)(arg1 + 0x18);
        m[11] = *(f32*)(arg1 + 0x1C);
        break;
    }
    case 7: {
        f32 sx = *(f32*)(arg1 + 0x6C) * 2.0f;
        f32 sy = *(f32*)(arg1 + 0x70) * 2.0f;
        f32 sz = *(f32*)(arg1 + 0x74) * 2.0f;
        Quat q;
        QuatFromMtx(&q, (const f32*)(arg1 + 0x3C));
        f32 qx2 = 2.0f * q.x;
        f32 qy2 = 2.0f * q.y;
        f32 qz2 = 2.0f * q.z;
        f32 xx = qx2 * q.x, xw = qx2 * q.w;
        f32 yy = qy2 * q.y, yw = qy2 * q.w, yx = qy2 * q.x;
        f32 zz = qz2 * q.z, zy = qz2 * q.y, zx = qz2 * q.x, zw = qz2 * q.w;
        // rotation matrix rows, each row i then scaled by the extent s_i
        m[0] = (1.0f - (yy + zz)) * sx;
        m[1] = (yx + zw) * sx;
        m[2] = (zx - yw) * sx;
        m[3] = (yx - zw) * sy;
        m[4] = (1.0f - (xx + zz)) * sy;
        m[5] = (zy + xw) * sy;
        m[6] = (zx + yw) * sz;
        m[7] = (zy - xw) * sz;
        m[8] = (1.0f - (xx + yy)) * sz;
        m[9] = *(f32*)(arg1 + 0x14);
        m[10] = *(f32*)(arg1 + 0x18);
        m[11] = *(f32*)(arg1 + 0x1C);
        break;
    }
    default:
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
        m[9] = 0.0f; m[10] = 0.0f; m[11] = 0.0f;
        break;
    }

    for (s32 i = 0; i < 4; ++i) {
        f32* p = gCollisionRefPoints + i * 3;
        f32 x = p[0], y = p[1], z = p[2];
        p[0] = m[9] + (m[6] * z + (m[0] * x + m[3] * y));
        p[1] = m[10] + (m[7] * z + (m[1] * x + m[4] * y));
        p[2] = m[11] + (m[8] * z + (m[2] * x + m[5] * y));
    }

    lbl_803C54C8[0] = *(f32*)(arg0 + 0x0);
    lbl_803C54C8[1] = *(f32*)(arg0 + 0x4);
    lbl_803C54C8[2] = *(f32*)(arg0 + 0x8);
    lbl_805FB110 = 1;
    lbl_805FB108 = farg0;
    lbl_805FB10C = farg1;
}

}  // extern "C"

extern "C" {

}  // extern "C"
