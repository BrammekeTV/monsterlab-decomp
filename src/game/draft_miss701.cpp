// Functions in 0x8002xxxx..0x8004xxxx: marker/screen-element setup, sewer stream setup,
// battle-screen update, selection HUD update and battle roster clear.
#include "types.h"

extern "C++" void* gScreenSets;                  // 0x805FB654

typedef s32 (*FnObjRetS32)(void* self);

extern "C" {

void*  ChoiceDestroy(void* c, s32 del);                          // 0x8020F394
void   ChoiceInit(u8* c);
void   MonsterCopyName(void* dst, void* src);                    // 0x8020EBB8

void   ScreenSetsActivate(void* sets, u32 hash);                 // 0x8018D70C

void   HideSelectionHUD(void);
void   ShowSelectionHUD(void);

void   SelectionCallback_SetChoice(u8* p, u8* choice);                           // 0x8020F46C
void   CharacterStorePartHealth(u8* p);                                  // draft_miss511 defines it as void
s32    HudSelection_ReadStickDir(void);
void   HudSelection_HandleInput(s32 flags);
u32     CombatHud_ChoiceMade(void);                                        // 0x80046F54 (leaf, returns u8)
void   CombatHud_GetChoice(u8* out);
u32     SelectionHud_IsVisible(void);                                        // 0x80049364 (leaf, returns u8)
u32    fn_8018DEE0(u8* a3);                                      // 0x8018DEE0 (leaf, returns u32)

extern u8   gGame[];                                             // 0x803B53A0
extern u8*  gBattle;                                             // 0x805FBBB8

extern s32  gCombatPartZoneLoaded[];
extern s32  gCombatPartZonesRequested;
extern s32  gCombatPartZonesExpected;
extern u8   gStoredFightersReapplied;
extern u8   gStoredFightersSetUp;
extern s32  gNextCombatType;
extern u8   gConversationStarted;
extern s32  gNetActive;
extern s32  gNetEnabled;
extern void* gNetDriver;

extern f32  lbl_805FD0F8;
extern f32  lbl_805FD0FC;

// 0x8003D7A8
// Copies the two active battle monsters' names into the roster, then zeroes gCombatPartZoneLoaded[0..count)
// (count = gCombatPartZonesExpected) and resets the roster state globals.
void BattleRoster_CopyActiveNames(void) {
    s32 idxA = *(s32*)(gGame + 0xD62C);
    s32 idxB = *(s32*)(gGame + 0xD630);
    if (idxA >= 0 && idxB >= 0) {
        u8* d = *(u8**)(*(u8**)(gBattle + 0xA00) + 0x1C);
        if (d != NULL) d -= 0xC48;
        CharacterStorePartHealth(d);
        MonsterCopyName((u8*)gGame + 0xAB98 + idxA * 0x13C, d + 0x898);

        u8* x = *(u8**)(gBattle + 0xA04);
        if (*(u8**)(gBattle + 0xA4C) != x) {
            d = *(u8**)(x + 0x1C);
            if (d != NULL) d -= 0xC48;
            CharacterStorePartHealth(d);
            MonsterCopyName((u8*)gGame + 0xAB98 + idxB * 0x13C, d + 0x898);
        }
    }
    s32 count = gCombatPartZonesExpected;
    for (s32 i = 0; i < count; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesExpected = 0;
    gCombatPartZonesRequested = 0;
    gStoredFightersReapplied = 0;
    gStoredFightersSetUp = 0;
    gNextCombatType = 0;
}

// 0x800403E4
// Per-frame selection HUD update: shows the HUD, or opens/closes a choice when the menu is active.
void HudSelection_Update(u8* p) {
    *(f32*)(p + 0x4C) = lbl_805FD0F8;
    if (gConversationStarted != 0) return;
    if (SelectionHud_IsVisible() == 0) {
        ShowSelectionHUD();
        return;
    }
    HudSelection_HandleInput(HudSelection_ReadStickDir());   // the stick's direction picks the part (asm: r3 goes from one call to the next)
    if (fn_8018DEE0((u8*)gScreenSets) == 0) {
        ScreenSetsActivate(gScreenSets, 0x7A1060A7);
    }
    if (CombatHud_ChoiceMade()) {
        *(f32*)(p + 0x4C) = lbl_805FD0F8;
        HideSelectionHUD();
        u8 choice[0xC];
        CombatHud_GetChoice(choice);
        SelectionCallback_SetChoice(p, choice);
        ChoiceDestroy(choice, -1);
        return;
    }
    s32 active = 0;
    if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL) {
        s32 r = ((FnObjRetS32)(*(void**)(*(u8**)gNetDriver + 0x34)))(gNetDriver);
        if (r != 0) active = 1;
    }
    if (active != 0 && *(f32*)(p + 0x4C) > lbl_805FD0FC) {
        *(u8*)(gBattle + 0x9FE) = 1;
        u8 choice[0xC];
        ChoiceInit(choice);
        *(s32*)(choice + 0) = 0x4E;
        *(u8*)(choice + 4) = 0;
        *(s32*)(choice + 8) = 4;
        *(f32*)(p + 0x4C) = lbl_805FD0F8;
        HideSelectionHUD();
        SelectionCallback_SetChoice(p, choice);
        ChoiceDestroy(choice, -1);
    }
}

}  // extern "C"
