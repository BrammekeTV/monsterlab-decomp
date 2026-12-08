// Queries and small helpers from the miss25 batch (0x8000CDF4-0x801B2DFC): game flow flags,
// inventory and monster checks, opponent inspect setup, UI animation state, rumble channels.
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern s32   lbl_805FAE8C;     // 0x805FAE8C (global word, game flow flag)

}

extern "C" {

// 0x8000CDF4
s32 IsGameFlowQuiting(void) {
    if (lbl_805FAE8C != 0) {
        return 1;
    }
    return 0;
}

}  // extern "C"
