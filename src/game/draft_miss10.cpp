// Missing functions batch 10: UI graphic/anim helpers, effect-item lists, fader, sorted queue, sound slot free.
#include <string.h>

#include "types.h"

extern "C" {

// 0x801EF894
// Clears the 0x394-byte record unless its tag at +0x390 is already "init" (0x696E6974); returns the record.
u8* fn_801EF894(u8* p) {
    if (*(u32*)(p + 0x390) != 0x696e6974u) {
        memset(p, 0, 0x394);
    }
    return p;
}

}  // extern "C"
