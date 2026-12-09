// Effect/trail manager helpers around 0x8016xxxx: slot dispatcher, wave height smoothing,
// wave normal scaling, wave mesh draw, ray vs box and sphere vs box tests.
#include <math.h>

#include "types.h"
#include "revolution.h"

extern "C" {

extern f32 lbl_805FF5C0;    // 0x805FF5C0 (0.0)
extern f32 lbl_805FF5C4;    // 0x805FF5C4 (1.0)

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
