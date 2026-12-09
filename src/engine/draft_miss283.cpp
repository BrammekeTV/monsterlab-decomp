// Particle constraint solver and two copies of a 0x1A4-byte view/state block (0x801D region).
#include <math.h>
#include "types.h"

extern "C" {

// 0x801D1BCC
// Copies the 0x1A4-byte block at arg1 into arg0 (field by field in the original).
void fn_801D1BCC(u8* arg0, u8* arg1) {
    for (s32 i = 0; i < 0x1A4; i += 4) {
        *(u32*)(arg0 + i) = *(u32*)(arg1 + i);
    }
}

// 0x801D2388
// Same 0x1A4-byte block copy as fn_801D1BCC.
void fn_801D2388(u8* arg0, u8* arg1) {
    for (s32 i = 0; i < 0x1A4; i += 4) {
        *(u32*)(arg0 + i) = *(u32*)(arg1 + i);
    }
}

}  // extern "C"
