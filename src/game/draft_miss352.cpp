// Misc functions (script arg validation, line parsing, list teardown, small math) from the missing-function batch 352.
#include "types.h"
#include "engine/math.h"

extern "C" {

// 0x801CE944
// Scales the 0x10C..0x138 float block by 1/256 and sets +0x1E4 to the longest of the three
// vectors there plus the length of the vector at +0x8C.
void ParticleDef_Prepare(u8* arg0) {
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
