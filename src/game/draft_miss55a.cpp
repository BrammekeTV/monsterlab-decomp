// Game code from the m2c draft batch miss55 (verified against the asm).
// Functions: script registration, base-class constructors, tree lookup, small helpers.
#include "types.h"

extern "C" {

}

extern u8  gGrowJuiceTentacleVtable[];       // object vtable

extern f32 gSawBladePowerFraction;         // mutable float global

extern "C" {

// 0x801DA788
u8* fn_801DA788(u8* arg0, s32 arg1) {
    return *(u8**)(*(u8**)(arg0 + 0x58) + arg1 * 4);
}

}  // extern "C"
