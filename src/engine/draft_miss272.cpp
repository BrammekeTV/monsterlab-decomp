// Engine helpers in 0x801Cxxxx: oriented-box overlap test, trail/ribbon emitter update and
// the "pick next entry" selector for a list of 4-byte zone references.
#include "types.h"
#include "engine/math.h"

extern "C" {

// Separating-axis overlap test of two oriented boxes. arg0/arg3 are the box centres, arg1/arg4
// their half extents, arg2 the 3x3 rotation of box B relative to A (rows at +0/+0xC/+0x18).
// Returns 1 when they overlap; arg6 receives the normalised centre delta and arg5 its negation
// (both optional).
// 0x801C098C
s32 fn_801C098C(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, f32* arg5, f32* arg6) {
    f32 dx = *(f32*)(arg3 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 dy = *(f32*)(arg3 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 dz = *(f32*)(arg3 + 0x8) - *(f32*)(arg0 + 0x8);

    // Rotation of box B relative to A (rows) and the extents of A (arg1) / B (arg4).
    f32 a0 = *(f32*)(arg2 + 0x0), a1 = *(f32*)(arg2 + 0x4), a2 = *(f32*)(arg2 + 0x8);
    f32 b0 = *(f32*)(arg2 + 0xC), b1 = *(f32*)(arg2 + 0x10), b2 = *(f32*)(arg2 + 0x14);
    f32 c0 = *(f32*)(arg2 + 0x18), c1 = *(f32*)(arg2 + 0x1C), c2 = *(f32*)(arg2 + 0x20);
    f32 ex = *(f32*)(arg4 + 0x0), ey = *(f32*)(arg4 + 0x4), ez = *(f32*)(arg4 + 0x8);
    f32 hx = *(f32*)(arg1 + 0x0), hy = *(f32*)(arg1 + 0x4), hz = *(f32*)(arg1 + 0x8);

    f32 fa0 = fabsf(a0), fa1 = fabsf(a1), fa2 = fabsf(a2);
    f32 fb0 = fabsf(b0), fb1 = fabsf(b1), fb2 = fabsf(b2);
    f32 fc0 = fabsf(c0), fc1 = fabsf(c1), fc2 = fabsf(c2);

    // Delta projected on the three axes of B.
    f32 pa = a2 * dz + (a0 * dx + a1 * dy);
    if (fabsf(pa) > (fa2 * ez + (fa0 * ex + fa1 * ey)) + hx) return 0;
    f32 pb = b2 * dz + (b0 * dx + b1 * dy);
    if (fabsf(pb) > (fb2 * ez + (fb0 * ex + fb1 * ey)) + hy) return 0;
    f32 cz = c2 * dz;
    f32 pc = cz + (c0 * dx + c1 * dy);
    if (fabsf(pc) > (fc2 * ez + (fc0 * ex + fc1 * ey)) + hz) return 0;

    // Axes of A.
    if (fabsf(dx) > (fc0 * hz + (fa0 * hx + fb0 * hy)) + ex) return 0;
    if (fabsf(dy) > (fc1 * hz + (fa1 * hx + fb1 * hy)) + ey) return 0;
    if (fabsf(dz) > (fc2 * hz + (fa2 * hx + fb2 * hy)) + ez) return 0;

    // Cross-product axes.
    if (fabsf(pc * b0 - pb * c0) > (fc0 * hy + fb0 * hz) + (fa2 * ey + fa1 * ez)) return 0;
    if (fabsf(pc * b1 - pb * c1) > (fc1 * hy + fb1 * hz) + (fa2 * ex + fa0 * ez)) return 0;
    if (fabsf(pc * b2 - pb * c2) > (fc2 * hy + fb2 * hz) + (fa1 * ex + fa0 * ey)) return 0;
    if (fabsf(pa * c0 - pc * a0) > (fc0 * hx + fa0 * hz) + (fb2 * ey + fb1 * ez)) return 0;
    if (fabsf(pa * c1 - pc * a1) > (fc1 * hx + fa1 * hz) + (fb2 * ex + fb0 * ez)) return 0;
    if (fabsf(pa * c2 - pc * a2) > (fc2 * hx + fa2 * hz) + (fb1 * ex + fb0 * ey)) return 0;
    if (fabsf(pb * a0 - pa * b0) > (fb0 * hx + fa0 * hy) + (fc2 * ey + fc1 * ez)) return 0;
    if (fabsf(pb * a1 - pa * b1) > (fb1 * hx + fa1 * hy) + (fc2 * ex + fc0 * ez)) return 0;
    if (fabsf(pb * a2 - pa * b2) > (fb2 * hx + fa2 * hy) + (fc1 * ex + fc0 * ey)) return 0;

    if (arg5 != NULL || arg6 != NULL) {
        f32 nx, ny, nz;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        if (len2 == 0.0f) {
            nx = 0.0f; ny = 0.0f; nz = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            nx = dx * inv; ny = dy * inv; nz = dz * inv;
        }
        if (arg6 != NULL) {
            arg6[0] = nx; arg6[1] = ny; arg6[2] = nz;
        }
        if (arg5 != NULL) {
            arg5[0] = -nx; arg5[1] = -ny; arg5[2] = -nz;
        }
    }
    return 1;
}

}
