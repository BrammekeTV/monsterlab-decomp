// Missing functions batch 14: catch mini-game updates, animated-prop influence blending by prop,
// camera shake and frame timing, brazier wand status, ground material lookup, misc callbacks.
#include <stddef.h>
#include <stdint.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

BOOL   FighterStatsHasEffect(u8* stats, s32 id);                     // 0x80214050

u32     fn_8021EFE8(u8* a3);                                          // 0x8021EFE8

extern u8* gBattle;                  // 0x805FBBB8

extern u8* lbl_805FAF78;             // 0x805FAF78 (lightning manager)

extern u32 gLastDisabledHudInput;             // 0x805FB0A0 (last disabled HUD input hash)

extern u8* gSaveSystem;             // 0x805FBBE0 (save block pointer)
}

static const u32 kHashAll = 0xADBF3357u;      // "ALL"
static const u32 kHashActions = 0x3A0D0FF5u;  // "Actions"

extern "C" {

// 0x8001DE30
// True when all five slots of the lightning manager hold a valid entry and the current selection
// of the second list is not an effect that blocks charging (fn_8021EFE8).
s32 CanChargeMonster(void) {
    u8* mgr = lbl_805FAF78;
    s32 allValid;
    if (mgr != NULL && *(s32*)mgr != 0) {
        u8* save = gSaveSystem;
        u8* q = mgr + 8;
        allValid = 1;
        for (s32 n = 5; n > 0; n--, q += 0x1A4) {
            s32 x = -1;
            if (*(s32*)(q + 0x198) > 0) {
                s32 idx = *(s32*)(q + 0x190);
                if (idx >= 0) {
                    s32 v = *(s32*)(q + idx * 4);
                    if (v >= 0) x = **(s32**)(save + v * 4 + 0xA58);
                }
            }
            if (x == -1) {
                allValid = 0;
                break;
            }
        }
    } else {
        allValid = 0;
    }
    if (allValid == 0) return 0;

    s32 blocked = 0;
    if (mgr != NULL && *(s32*)mgr != 0) {
        s32 cnt = *(s32*)(mgr + 0x830);
        u8* list = mgr + 0x698;
        s32 v = -1;
        if (cnt > 0 && *(s32*)(list + 0x190) < cnt) v = *(s32*)(list + *(s32*)(list + 0x190) * 4);
        if (v >= 0) {
            if (fn_8021EFE8(*(u8**)(gSaveSystem + v * 4 + 0xA58)) != 0) blocked = 1;
        }
    }
    if (blocked == 1) return 0;
    return 1;
}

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

// 0x8007472C
// Maps an experiment type (0..11) to its castle access id; -1 when out of range.
u32 /*0x4F*/ CastleAccessFromExperimentType(u32 /*0x4D*/ a0) {
    switch (a0) {
    case 0:  return 0xB;
    case 1:  return 0x9;
    case 2:  return 0x7;
    case 3:  return 0x6;
    case 4:  return 0x8;
    case 5:  return 0xF;
    case 6:  return 0x11;
    case 7:  return 0x10;
    case 8:  return 0xC;
    case 9:  return 0xD;
    case 10: return 0xE;
    case 11: return 0xA;
    default: return (u32)-1;
    }
}

}  // extern "C"
