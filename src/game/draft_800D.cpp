// Functions in 0x800Dxxxx: object database (gObjDb) and its owner object.
#include "types.h"
#include "engine/math.h"

extern "C" {

void  PathFollowStep(u8* p, f32 dt);                                  // 0x800D5174

// 0x800D3818
// Updates every busy slot (flag byte at +0x5748+i) of the 20 0x428-byte entries at +0x428 with dt.
void fn_800D3818(u8* arg0, f32 farg0) {
    for (s32 i = 0; i < 0x14; i++) {
        if (*(u8*)(arg0 + 0x5748 + i) != 0) {
            PathFollowStep(arg0 + 0x428 + i * 0x428 + 0x24, farg0);
        }
    }
}

}  // extern "C"
