// Effect/trail manager helpers around 0x8016xxxx: slot dispatcher, wave height smoothing,
// wave normal scaling, wave mesh draw, ray vs box and sphere vs box tests.
#include <math.h>

#include "types.h"
#include "revolution.h"

extern "C" {

extern f32 lbl_805FF2B4;    // 0x805FF2B4 (0.75)

extern f32 lbl_805FF350;    // 0x805FF350 (fixed step, 1/30)

extern f32 lbl_805FF5C0;    // 0x805FF5C0 (0.0)
extern f32 lbl_805FF5C4;    // 0x805FF5C4 (1.0)

// 0x80161464
// One step of the water height-field simulation: each cell's front-buffer neighbours (and
// itself) are summed into the back buffer (>>2 minus old value), then the buffers swap and
// everything is damped by 0.75. Sets the "settled" flag at +0x40BC when all heights are zero
// and decreases the timer at +0x40C0 by one fixed step.
void WaterFx_StepHeightField(u8* arg0) {
    s32 i, j, k;
    s32 acc = 0;
    s32 cur;
    f32 damp;

    for (i = 1; i < 0x13; i++) {
        u8* row = arg0 + i * 0x44;
        s32 off = 2;
        for (j = 0; j < 0x10; j++) {
            u8* p;
            u8* q;
            s32 sum;

            cur = *(s32*)(arg0 + 0x40B8);
            p = row + off + cur * 0x550;
            q = row + off + (cur ^ 1) * 0x550;
            off += 2;
            sum = *(s16*)(p + 0x3616) + *(s16*)(p + 0x361A) + *(s16*)(p + 0x35D4) + *(s16*)(p + 0x365C);
            *(s16*)(q + 0x3618) = (s16)((sum >> 2) - *(s16*)(q + 0x3618));
            acc |= sum;

            cur = *(s32*)(arg0 + 0x40B8);
            p = row + off + cur * 0x550;
            q = row + off + (cur ^ 1) * 0x550;
            sum = *(s16*)(p + 0x3616) + *(s16*)(p + 0x361A) + *(s16*)(p + 0x35D4) + *(s16*)(p + 0x365C);
            *(s16*)(q + 0x3618) = (s16)((sum >> 2) - *(s16*)(q + 0x3618));
            acc |= sum;
            off += 2;
        }
    }

    damp = lbl_805FF2B4;
    *(s32*)(arg0 + 0x40B8) ^= 1;

    for (i = 0; i < 0x14; i++) {
        u8* row = arg0 + i * 0x44;
        for (j = 0; j < 4; j++) {
            u8* base = row + j * 0x10;
            for (k = 0; k < 8; k++) {
                u8* p = base + *(s32*)(arg0 + 0x40B8) * 0x550;
                s32 v = (s32)((f32)*(s16*)(p + 0x3618 + k * 2) * damp);
                *(s16*)(p + 0x3618 + k * 2) = (s16)v;
                acc |= v;
            }
        }
        {
            u8* tail = row + 0x40 + *(s32*)(arg0 + 0x40B8) * 0x550;
            s32 v;

            v = (s32)((f32)*(s16*)(tail + 0x3618) * damp);
            *(s16*)(tail + 0x3618) = (s16)v;
            acc |= v;
            v = (s32)((f32)*(s16*)(tail + 0x361A) * damp);
            *(s16*)(tail + 0x361A) = (s16)v;
            acc |= v;
        }
    }

    *(s32*)(arg0 + 0x40BC) = (acc == 0);
    *(f32*)(arg0 + 0x40C0) = *(f32*)(arg0 + 0x40C0) - lbl_805FF350;
}

// 0x8016B898
// Slab test of a ray (origin, direction) against a box (min, max): returns 1 when the ray
// overlaps the box within t in [0, 1].
s32 fn_8016B898(f32* arg0, f32* arg1, f32* arg2, f32* arg3) {
    s32 i;

    for (i = 0; i < 3; i++) {
        f32 d = arg1[i];
        f32 o = arg0[i];

        if (lbl_805FF5C0 == d) {
            if (o < arg2[i]) {
                return 0;
            }
            if (o > arg3[i]) {
                return 0;
            }
        } else {
            f32 inv = lbl_805FF5C4 / d;
            f32 a = (arg3[i] - o) * inv;
            f32 b = (arg2[i] - o) * inv;
            f32 tmin = (b < a) ? b : a;
            f32 tmax = (b > a) ? b : a;

            if (tmin > lbl_805FF5C4) {
                return 0;
            }
            if (tmax < lbl_805FF5C0) {
                return 0;
            }
        }
    }
    return 1;
}

}  // extern "C"
