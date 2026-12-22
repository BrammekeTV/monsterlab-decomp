// Misc functions from the m2c draft batch "miss52": projectile/spell-effect helpers, fighter
// bookkeeping and HUD priority lists in 0x8001xxxx-0x8012xxxx plus two engine helpers.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

extern u8   lbl_803C5240[];         // 0x803C5240

extern "C++" s32  gCombatHudStateRefs;           // 0x805FB090 (call counter, small_8004b.cpp)
extern "C++" void* gCombatHudState;          // 0x805FB094 (cached pointer, small_8004b.cpp)
extern "C++" u8   gPartSelectionLocked;           // 0x805FB098
extern "C" u8   sCombatHudLocked[];         // 0x805FB099
extern "C" u8   sCombatHudActionReady[];         // 0x805FB09C (per action ready flags)
extern u32  gLastDisabledHudInput;           // 0x805FB0A0
extern s32  lbl_805FB0A4;           // 0x805FB0A4
extern u8   gCombatHudSuppressed[];         // 0x805FB0A8
extern u8   gCombatHudShowPending[];         // 0x805FB0A9
extern u8   gInTargetedPartTutorial[];         // 0x805FB0AA
extern s32  gBattleHudSideHasTurn[];         // 0x805FB0B0
extern s32  gNextRewardItem;           // 0x805FB0B8
extern u8   sCombatHudDefectShown;           // 0x805FB0BC
extern u8   sCombatHudEnhancementShown;           // 0x805FB0BD
extern u8 gSelectionHudVisible;         // 0x805FB0BE
extern u8   lbl_805FB0BF;           // 0x805FB0BF
extern u8   lbl_805FB0C0;           // 0x805FB0C0
extern s32  lbl_805F8658;           // 0x805F8658
extern u8   sCombatHudEnabled;           // 0x805F865C
extern u8 gCanFieldRepair;         // 0x805F865D

extern u8*  gBattleScene;           // 0x805FB014 (battle camera object)

extern "C++" struct StringTable* gStringTable;           // 0x805FB910
}

extern "C++" s32   gSelectedPart;       // 0x805F8650
extern "C++" s32   gHighlightedAction;  // 0x805F8654

extern "C" {

// 0x80044CDC
// Resets the combat part-selection HUD state (lbl_803C5240 block and the 0x805FB0xx flags) and,
// if the battle camera object has a view record (+0x4D4), copies its two pose triples/quads.
void* CombatHudState_Init(void* arg) {
    u8* b = lbl_803C5240;
    gCombatHudStateRefs = 0;
    gCombatHudState = NULL;
    gSelectedPart = -1;
    gPartSelectionLocked = 0;
    *(u8*)(b + 0x60) = 0;
    *(s32*)(b + 0x64) = 4;
    *(s32*)(b + 0x5c) = 0x4e;
    sCombatHudLocked[0] = 0;
    *(f32*)(b + 0x68) = 0.0f;
    *(f32*)(b + 0x6c) = 0.0f;
    *(f32*)(b + 0x70) = 0.0f;
    *(f32*)(b + 0x74) = 0.0f;
    *(f32*)(b + 0x78) = 0.0f;
    *(f32*)(b + 0x7c) = 0.0f;
    *(f32*)(b + 0x80) = 0.0f;
    *(f32*)(b + 0x84) = 0.0f;
    *(f32*)(b + 0x88) = 0.0f;
    *(f32*)(b + 0x8c) = 1.0f;
    *(f32*)(b + 0x90) = 0.0f;
    *(f32*)(b + 0x94) = 0.0f;
    *(f32*)(b + 0x98) = 0.0f;
    *(f32*)(b + 0x9c) = 1.0f;
    gHighlightedAction = -1;
    gLastDisabledHudInput = 0;
    lbl_805FB0A4 = 0;
    gCombatHudSuppressed[0] = 0;
    gCombatHudShowPending[0] = 0;
    gInTargetedPartTutorial[0] = 0;
    lbl_805F8658 = -1;
    gNextRewardItem = 0;
    sCombatHudDefectShown = 0;
    sCombatHudEnhancementShown = 0;
    sCombatHudEnabled = 1;
    ((u8*)&gSelectionHudVisible)[0] = 0;
    ((u8*)&gCanFieldRepair)[0] = 1;
    lbl_805FB0BF = 0;
    lbl_805FB0C0 = 0;
    sCombatHudActionReady[0] = 1;
    sCombatHudActionReady[1] = 1;
    gBattleHudSideHasTurn[0] = 1;
    for (s32 i = 0; i < 10; i++) *(s32*)(b + 0xa0 + i * 4) = -1;
    gBattleHudSideHasTurn[1] = 1;
    *(s32*)(b + 0xc8) = 0;
    *(s32*)(b + 0xcc) = 0;
    *(s32*)(b + 0xd0) = 0;
    *(s32*)(b + 0xd4) = 0;
    for (s32 i = 0; i < 10; i++) *(s32*)(b + 0x28 + i * 4) = -1;
    u8* cam = *(u8**)(gBattleScene + 0x4d4);
    if (cam != NULL) {
        u8* v = *(u8**)(cam + 4);
        *(f32*)(b + 0x68) = *(f32*)(v + 0x0);
        *(f32*)(b + 0x6c) = *(f32*)(v + 0x4);
        *(f32*)(b + 0x70) = *(f32*)(v + 0x8);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x74) = *(f32*)(v + 0x0);
        *(f32*)(b + 0x78) = *(f32*)(v + 0x4);
        *(f32*)(b + 0x7c) = *(f32*)(v + 0x8);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x80) = *(f32*)(v + 0xc);
        *(f32*)(b + 0x84) = *(f32*)(v + 0x10);
        *(f32*)(b + 0x88) = *(f32*)(v + 0x14);
        *(f32*)(b + 0x8c) = *(f32*)(v + 0x18);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x90) = *(f32*)(v + 0xc);
        *(f32*)(b + 0x94) = *(f32*)(v + 0x10);
        *(f32*)(b + 0x98) = *(f32*)(v + 0x14);
        *(f32*)(b + 0x9c) = *(f32*)(v + 0x18);
    }
    return arg;
}

}  // extern "C"
