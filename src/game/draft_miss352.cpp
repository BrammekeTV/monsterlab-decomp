// Misc functions (script arg validation, line parsing, list teardown, small math) from the missing-function batch 352.
#include "types.h"
#include "engine/math.h"

extern "C" {

f32    cosf(f32 x);                                                            // 0x8033EC98 (MSL)
f32    sinf(f32 x);                                                            // 0x8033F0A4 (MSL)

// 0x801A9A94
// Rotates vector arg2 by the three Euler angles (quarter turns) at arg1+0x17C/0x180/0x184,
// writing xyz to arg0 and copying w.
void Emitter_RotateByEuler(f32* arg0, u8* arg1, f32* arg2) {
    f32 v[3];
    f32 c, s;
    f32 ang;
    f32 x, y, z;

    v[0] = arg2[0];
    ang = 1.5707964f * *(f32*)(arg1 + 0x17C);
    v[1] = arg2[1];
    v[2] = arg2[2];
    c = cosf(ang);
    s = sinf(ang);
    y = v[1] * c + v[2] * -s;
    z = v[2] * c + v[1] * s;
    v[2] = z;
    v[1] = y;
    ang = 1.5707964f * *(f32*)(arg1 + 0x180);
    c = cosf(ang);
    s = sinf(ang);
    z = v[2] * c + v[0] * -s;
    x = v[0] * c + v[2] * s;
    v[0] = x;
    v[2] = z;
    ang = 1.5707964f * *(f32*)(arg1 + 0x184);
    c = cosf(ang);
    s = sinf(ang);
    arg0[3] = arg2[3];
    arg0[2] = v[2];
    y = v[1] * c + v[0] * s;
    x = v[0] * c + v[1] * -s;
    arg0[1] = y;
    arg0[0] = x;
    v[1] = y;
    v[0] = x;
}

// 0x801CE944
// Scales the 0x10C..0x138 float block by 1/256 and sets +0x1E4 to the longest of the three
// vectors there plus the length of the vector at +0x8C.
void fn_801CE944(u8* arg0) {
    f32 k = 0.00390625f;
    f32 x0, y0, z0;
    f32 len0 = 0.0f;
    f32 len1 = 0.0f;
    f32 len2 = 0.0f;
    f32 len3 = 0.0f;
    f32 sq;
    f32 a, b, c;

    x0 = *(f32*)(arg0 + 0x10C) * k;
    y0 = *(f32*)(arg0 + 0x110) * k;
    z0 = *(f32*)(arg0 + 0x114) * k;
    sq = z0 * z0 + (x0 * x0 + y0 * y0);
    *(f32*)(arg0 + 0x10C) = x0;
    *(f32*)(arg0 + 0x110) = y0;
    *(f32*)(arg0 + 0x114) = z0;
    *(f32*)(arg0 + 0x118) = *(f32*)(arg0 + 0x118) * k;
    *(f32*)(arg0 + 0x11C) = *(f32*)(arg0 + 0x11C) * k;
    *(f32*)(arg0 + 0x120) = *(f32*)(arg0 + 0x120) * k;
    *(f32*)(arg0 + 0x124) = *(f32*)(arg0 + 0x124) * k;
    *(f32*)(arg0 + 0x128) = *(f32*)(arg0 + 0x128) * k;
    *(f32*)(arg0 + 0x12C) = *(f32*)(arg0 + 0x12C) * k;
    *(f32*)(arg0 + 0x130) = *(f32*)(arg0 + 0x130) * k;
    *(f32*)(arg0 + 0x134) = *(f32*)(arg0 + 0x134) * k;
    *(f32*)(arg0 + 0x138) = *(f32*)(arg0 + 0x138) * k;
    if (!(sq <= 0.0f)) {
        len0 = sqrtf(sq);
    }

    a = *(f32*)(arg0 + 0x11C);
    b = *(f32*)(arg0 + 0x120);
    c = *(f32*)(arg0 + 0x124);
    sq = c * c + (a * a + b * b);
    if (!(sq <= 0.0f)) {
        len1 = sqrtf(sq);
    }

    a = *(f32*)(arg0 + 0x12C);
    b = *(f32*)(arg0 + 0x130);
    c = *(f32*)(arg0 + 0x134);
    sq = c * c + (a * a + b * b);
    if (!(sq <= 0.0f)) {
        len2 = sqrtf(sq);
    }

    if (!(len0 > len1)) {
        len0 = len1;
    }
    *(f32*)(arg0 + 0x1E4) = len0;
    if (!(len0 > len2)) {
        len0 = len2;
    }

    a = *(f32*)(arg0 + 0x8C);
    b = *(f32*)(arg0 + 0x90);
    c = *(f32*)(arg0 + 0x94);
    sq = c * c + (a * a + b * b);
    *(f32*)(arg0 + 0x1E4) = len0;
    if (!(sq <= 0.0f)) {
        len3 = sqrtf(sq);
    }
    *(f32*)(arg0 + 0x1E4) = *(f32*)(arg0 + 0x1E4) + len3;
}

}  // extern "C"
