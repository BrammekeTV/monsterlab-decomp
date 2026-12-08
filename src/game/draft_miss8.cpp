// Miscellaneous functions from the eighth "missing" draft batch: reaction names for limbs, prop
// hit handling and state steps, HUD tint pushes, small object-array helpers, conversation HUD
// hooks, effect spawn/despawn and a callback-table removal.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level

// 0x8010720C
// Returns the word at +4 of level `arg0`'s 0x20-byte level record, or 0 for ids >= 0x43.
u32 fn_8010720C(u32 arg0) {
    if (arg0 < 0x43u) {
        return *(u32*)(gLevelFlags + ((arg0 & 0xFF) << 5) + 0x4);
    }
    return 0;
}

}  // extern "C"
