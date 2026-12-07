// Hard leftovers: UIGrid scroll steps, UIGrid highlight flags, collision dispatch, angle helper,
// network-state name/poll.
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {

s32 fn_801F72F0(u8* arg0, f32* arg1, u8* arg2);                           // 0x801F72F0
f64 fn_8033F1F4(f64 x);                                                   // 0x8033F1F4 (MSL acos)

// 0x801F74C8
// Angle between the vector at +0x90 and the one from fn_801F72F0, stored as acos(cos) in
// (2/pi)*(pi/2) units at +0xA0 (0 if either vector is degenerate); +0xA4 is 1 when a valid
// vector was found, 0 when fn_801F72F0 flagged it invalid.
void TiltDetector_Update(u8* arg0) {
    f32 v[3];
    u8 flag = 0;
    v[2] = 0.0f;
    v[1] = 0.0f;
    v[0] = 0.0f;
    if (fn_801F72F0(arg0, v, &flag) != 0) {
        if (flag != 0) {
            *(u8*)(arg0 + 0xA4) = 0;
            return;
        }
        f32 x = *(f32*)(arg0 + 0x90);
        f32 y = *(f32*)(arg0 + 0x94);
        *(u8*)(arg0 + 0xA4) = 1;
        f32 z = *(f32*)(arg0 + 0x98);
        f32 l1sq = z * z + (x * x + y * y);
        f32 dot = z * v[2] + (x * v[0] + y * v[1]);
        f32 len1 = 0.0f;
        if (!(l1sq <= 0.0f)) {
            // original: frsqrte with two Newton steps, then x * rsqrt(x)
            len1 = l1sq * (1.0f / sqrtf(l1sq));
        }
        f32 l2sq = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 len2 = 0.0f;
        if (!(l2sq <= 0.0f)) {
            len2 = l2sq * (1.0f / sqrtf(l2sq));
        }
        f32 ang = 0.0f;
        f32 prod = len1 * len2;
        if (!(prod <= 0.0f)) {
            f32 c = dot / prod;
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            if (!(c < -1.0f)) {
                if (c > 1.0f) c = 1.0f;
            } else {
                c = -1.0f;
            }
            ang = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0xA0) = 1.5707964f * ang;
    }
}

}  // extern "C"
