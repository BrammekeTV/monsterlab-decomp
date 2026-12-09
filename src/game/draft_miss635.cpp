// Missing functions batch 635: debug-line ring buffer fill, world ray sweep, scene-tree walk,
// bone-attached transform helper, sphere/point approach solver, memory-card style init wait loop.
// Every body is checked against the asm (sh tools/dump.sh).
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

extern f32 lbl_805FFAB8;            // 0x805FFAB8 (0.0f)
extern f32 lbl_805FFAC8;            // 0x805FFAC8 (+epsilon)
extern f32 lbl_805FFAE0;            // 0x805FFAE0 (-epsilon)

// 0x801ADB44
// Moves from point a toward point b until the distance equals farg0 + farg1 (R). Returns 0 when b
// is farther than R, 1 otherwise (also 1 for coincident points, writing nothing). out+0x18 gets
// R - distance. Without an axis (arg3 == 0) out gets the point on the a->b line at distance R
// from b and out+0xC the unit direction; with an axis arg4 the direction is the component of
// a->b perpendicular to it and the point is placed from b along that direction.
// (sqrt is frsqrte + two Newton steps in the original; sqrtf matches to float precision.)
s32 fn_801ADB44(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1) {
    f32 R = farg0 + farg1;
    f32 d[3];
    f32 n[3];
    f32 len;
    s32 tiny = 0;

    d[0] = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    d[1] = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    d[2] = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 d2 = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    f32 diff = d2 - R * R;
    if (d2 <= lbl_805FFAC8 && d2 >= lbl_805FFAE0) {
        tiny = 1;
    }
    if (tiny != 0) {
        return 1;
    }
    if (!(diff <= lbl_805FFAB8)) {
        return 0;
    }

    f32 l2 = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    if (lbl_805FFAB8 == l2) {
        n[0] = lbl_805FFAB8;
        n[1] = lbl_805FFAB8;
        n[2] = lbl_805FFAB8;
    } else {
        f32 inv = (f32)(1.0 / sqrt((f64)l2));
        n[0] = d[0] * inv;
        n[1] = d[1] * inv;
        n[2] = d[2] * inv;
    }
    len = lbl_805FFAB8;
    f32 l2b = d[2] * d[2] + (d[0] * d[0] + d[1] * d[1]);
    if (!(l2b <= lbl_805FFAB8)) {
        len = (f32)sqrt((f64)l2b);
    }
    f32 gap = R - len;
    *(f32*)(arg2 + 0x18) = gap;
    if (arg3 != 0) {
        f32 ax = *(f32*)(arg4 + 0x0);
        f32 ay = *(f32*)(arg4 + 0x4);
        f32 az = *(f32*)(arg4 + 0x8);
        f32 dot = d[2] * az + (d[0] * ax + d[1] * ay);
        f32 px = ax * dot;
        f32 py = ay * dot;
        f32 pz = az * dot;
        f32 qx = d[0] - px;
        f32 qy = d[1] - py;
        f32 qz = d[2] - pz;
        f32 q2 = qz * qz + (qx * qx + qy * qy);
        f32 plen = lbl_805FFAB8;
        if (!(q2 <= lbl_805FFAB8)) {
            plen = (f32)sqrt((f64)q2);
        }
        if (lbl_805FFAB8 != plen) {
            qx /= plen;
            qy /= plen;
            qz /= plen;
        }
        f32 h2 = R * R - dot * dot;
        f32 h = lbl_805FFAB8;
        if (!(h2 <= lbl_805FFAB8)) {
            h = (f32)sqrt((f64)h2);
        }
        *(f32*)(arg2 + 0xC) = qx;
        *(f32*)(arg2 + 0x10) = qy;
        *(f32*)(arg2 + 0x14) = qz;
        f32 t = -plen + h;
        f32 ox = qx * t;
        f32 oy = qy * t;
        f32 oz = qz * t;
        *(f32*)(arg2 + 0x0) = *(f32*)(arg1 + 0x0) + ox;
        *(f32*)(arg2 + 0x4) = *(f32*)(arg1 + 0x4) + oy;
        *(f32*)(arg2 + 0x8) = *(f32*)(arg1 + 0x8) + oz;
    } else {
        f32 ox = n[0] * gap;
        f32 oy = n[1] * gap;
        f32 oz = n[2] * gap;
        *(f32*)(arg2 + 0x0) = *(f32*)(arg0 + 0x0) + ox;
        *(f32*)(arg2 + 0x4) = *(f32*)(arg0 + 0x4) + oy;
        *(f32*)(arg2 + 0x8) = *(f32*)(arg0 + 0x8) + oz;
        *(f32*)(arg2 + 0xC) = n[0];
        *(f32*)(arg2 + 0x10) = n[1];
        *(f32*)(arg2 + 0x14) = n[2];
    }
    return 1;
}

}  // extern "C"
