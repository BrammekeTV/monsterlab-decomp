// Vector helpers (vec4 mul, min, max, to-int) and the per-slot float state handlers around
// 0x80162D70..0x801691E4 (accumulate / step / wait, used by the slot dispatcher).
#include "types.h"

extern "C" {

// 0x8015FD48
// out = (f32)v (signed int to float).
void fn_8015FD48(f32* out, s32 v) {
    *out = (f32)v;
}

}  // extern "C"
