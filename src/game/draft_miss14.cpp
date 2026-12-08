// Missing functions batch 14: catch mini-game updates, animated-prop influence blending by prop,
// camera shake and frame timing, brazier wand status, ground material lookup, misc callbacks.
#include <stddef.h>
#include <stdint.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

BOOL   FighterStatsHasEffect(u8* stats, s32 id);                     // 0x80214050

extern u8* gBattle;                  // 0x805FBBB8

extern u32 gLastDisabledHudInput;             // 0x805FB0A0 (last disabled HUD input hash)

}

static const u32 kHashAll = 0xADBF3357u;      // "ALL"
static const u32 kHashActions = 0x3A0D0FF5u;  // "Actions"

extern "C" {

// 0x80048AB8
// Whether an action of kind a2 and cost a0 can be afforded with a1 points. Kind 5 needs the second
// fighter's flag at +0x19 and single player; kind 3 is refused while effect 0xE is active.
// Some HUD input modes then restrict the kinds further.
s32 CanAffordAction(s32 a0, s32 a1, s32 a2) {
    if (a0 > a1) return 0;
    if (a2 == 5) {
        if (*(u8*)(*(u8**)(gBattle + 0xA04) + 0x19) == 0 || IsMultiPlayer() != 0) return 0;
    }
    if (FighterStatsHasEffect(*(u8**)(gBattle + 0xA00) + 0x20, 0xE) != 0 && a2 == 3) return 0;
    switch (gLastDisabledHudInput) {
    case kHashActions:
    case kHashAll:
        return 1;
    case 0x24E68B02u:  // hash of an unknown name
        return a2 == 0;
    case 0x7B3219A5u:  // hash of an unknown name
        return (u32)(a2 - 2) <= 1;
    case 0xAD4C5703u:  // hash of an unknown name
        return 1;
    default:
        return 1;
    }
}

}  // extern "C"
