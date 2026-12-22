// Flicker / noise effect handlers in 0x8016xxxx (FrameFx_Flicker_Step, FrameFx_Wobble_RandomWalk).
#include "types.h"
#include <math.h>

extern "C" {
u32 RandomU32(void);  // 0x80143460

// Random float in [0,1).
static inline f32 Rand01(void) { return 2.3283064e-10f * (f32)RandomU32(); }

// Advance the flicker timer by dt; each time it passes the period, re-roll the
// random offset (+0x20) from the two probability/amplitude pairs, then wrap the timer.
static void FlickerTick(u8* p, f32 dt) {
    f32 t = *(f32*)(p + 0x1C) + dt;
    *(f32*)(p + 0x1C) = t;
    if (t >= *(f32*)(p + 0x4)) {
        *(f32*)(p + 0x20) = 0.0f;
        if (Rand01() <= *(f32*)(p + 0x8)) {
            *(f32*)(p + 0x20) = *(f32*)(p + 0xC) * Rand01();
        }
        if (Rand01() <= *(f32*)(p + 0x10)) {
            *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + *(f32*)(p + 0x14) * Rand01();
        }
        while (*(f32*)(p + 0x1C) >= *(f32*)(p + 0x4)) {
            *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) - *(f32*)(p + 0x4);
        }
    }
}

// 0x8016535C
// Fade state machine (state 1 = fade in, 2 = hold, 3 = fade out, 4 = done) driving the flicker.
// arg1 = params/data, arg2 = state, arg3 = pending dt (consumed), arg4 = stop request.
void FrameFx_Flicker_Step(u8* arg0, u8* arg1, s32* arg2, f32* arg3, s32 arg4) {
    switch (*arg2) {
    case 1:
        if (arg4 != 0) {
            *arg2 = 3;
            return;
        }
        FlickerTick(arg1, *arg3);
        *(f32*)(arg1 + 0x18) = *(f32*)(arg1 + 0x18) + *arg3 * 1.0f;
        *arg3 = 0.0f;
        if (*(f32*)(arg1 + 0x18) >= *(f32*)(arg1 + 0x0)) {
            *(f32*)(arg1 + 0x18) = *(f32*)(arg1 + 0x0);
            *arg2 = 2;
        }
        return;
    case 2:
        if (arg4 != 0) {
            *arg2 = 3;
            return;
        }
        FlickerTick(arg1, *arg3);
        *arg3 = 0.0f;
        return;
    case 3:
        *(f32*)(arg1 + 0x18) = *(f32*)(arg1 + 0x18) - *arg3 * 1.0f;
        FlickerTick(arg1, *arg3);
        *arg3 = 0.0f;
        if (*(f32*)(arg1 + 0x18) <= 0.0f) {
            *arg2 = 4;
        }
        break;
    }
}

}  // extern "C"
