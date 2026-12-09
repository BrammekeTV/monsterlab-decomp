#include <stdint.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern f32 lbl_805FFAB8;

}

extern "C" {

// 0x801AE544
// Tests the segment between arg0 and arg1 against a plane: returns 0 when the squared
// distance is over (farg0 + farg1)^2, else 1 when the dot with the plane normal arg2 is <= farg0.
s32 fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1) {
    f32 sum = farg0 + farg1;
    f32 dx = *(f32*)(arg0 + 0x0) - *(f32*)(arg1 + 0x0);
    f32 dy = *(f32*)(arg0 + 0x4) - *(f32*)(arg1 + 0x4);
    f32 dz = *(f32*)(arg0 + 0x8) - *(f32*)(arg1 + 0x8);
    f32 distSq = dx * dx + dy * dy + dz * dz - sum * sum;
    if (distSq > lbl_805FFAB8) {
        return 0;
    }
    f32 dot = dx * *(f32*)(arg2 + 0x0) + dy * *(f32*)(arg2 + 0x4) + dz * *(f32*)(arg2 + 0x8);
    return (dot <= farg0) ? 1 : 0;
}

}  // extern "C"
