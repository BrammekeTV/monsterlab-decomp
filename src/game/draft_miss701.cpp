// Functions in 0x8002xxxx..0x8004xxxx: marker/screen-element setup, sewer stream setup,
// battle-screen update, selection HUD update and battle roster clear.
#include "types.h"

extern "C++" void* gScreenSets;                  // 0x805FB654

typedef void (*FnObjS32)(void* self, s32 a);
typedef s32 (*FnObjRetS32)(void* self);

extern "C" {

void*  ChoiceDestroy(void* c, s32 del);                          // 0x8020F394
void   ChoiceInit(u8* c);
void   MonsterCopyName(void* dst, void* src);                    // 0x8020EBB8
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70
void*  ScreenSetFindElement(void* set, u32 hash);                // 0x80198F18
void   ScreenSetsActivate(void* sets, u32 hash);                 // 0x8018D70C
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
u32    StringHash(const char* s);
int    SysSprintf(char* buf, const char* fmt, ...);

void   UIElement_SetVisibleFlag(u32 hash, BOOL on);

void   HideSelectionHUD(void);
void   ShowSelectionHUD(void);

void   Challenge_PlayStartVoice(void);                                        // 0x80021ECC
void   Challenge_StartTimer(u8* p, f32 v);                                // 0x800223F0

void   SelectionCallback_SetChoice(u8* p, u8* choice);                           // 0x8020F46C
void   CharacterStorePartHealth(u8* p);                                  // draft_miss511 defines it as void
s32    HudSelection_ReadStickDir(void);
void   HudSelection_HandleInput(s32 flags);
u32     CombatHud_ChoiceMade(void);                                        // 0x80046F54 (leaf, returns u8)
void   CombatHud_GetChoice(u8* out);
u32     fn_80049364(void);                                        // 0x80049364 (leaf, returns u8)
u32    fn_8018DEE0(u8* a3);                                      // 0x8018DEE0 (leaf, returns u32)

extern u8   gGame[];                                             // 0x803B53A0
extern u8*  gBattle;                                             // 0x805FBBB8

extern s32  gCombatPartZoneLoaded[];
extern s32  lbl_805FB034;
extern s32  lbl_805FB038;
extern u8   lbl_805FB024;
extern u8   lbl_805FB025;
extern s32  lbl_805FB028;
extern u8   gConversationStarted;
extern s32  lbl_805FB970;
extern s32  lbl_805FB974;
extern void* lbl_805FB964;

extern f32  lbl_805FCC20;
extern f32  lbl_805FCC88;

extern f32  lbl_805FD0F8;
extern f32  lbl_805FD0FC;

extern const char lbl_80357964[];   // format
extern const char lbl_80357978[];   // format

// 0x8002F8B8
// Starts the sewer intro: plays the stream sound, caches the TopSewerStream elements and,
// on first use, hides the UI bar and snapshots the position into +0xF4C..+0xF54.
void CatchMinigame_Start(u8* arg0) {
    Challenge_PlayStartVoice();
    *(s32*)(arg0 + 0xF78) = PlaySound(0x4DF67A7D, 0, 0, 0, 1, 0);
    void* sets = ScreenSetsCurrent(gScreenSets);
    if (*(s32*)(arg0 + 0x284) == 0 || *(s32*)(arg0 + 0x28C) == 0) {
        for (s32 i = 0; i < 2; i++) {
            char buf[0x20];
            SysSprintf(buf, lbl_80357964, i);
            *(void**)(arg0 + 0x284 + i * 4) = ScreenSetFindElement(sets, StringHash(buf));
            SysSprintf(buf, lbl_80357978, i);
            *(void**)(arg0 + 0x28C + i * 4) = ScreenSetFindElement(sets, StringHash(buf));
        }
    }
    Challenge_StartTimer(arg0, lbl_805FCC88);
    UIElement_SetVisibleFlag(0x0CAF9C6F, TRUE);
    *(void**)(arg0 + 0x280) = ScreenSetFindElement(sets, 0x65F41631);
    s32 fresh = 0;
    if (*(f32*)(arg0 + 0xF4C) == lbl_805FCC20 && *(f32*)(arg0 + 0xF50) == lbl_805FCC20 &&
        *(f32*)(arg0 + 0xF54) == lbl_805FCC20) {
        fresh = 1;
    }
    if (fresh) {
        u8* el = *(u8**)(arg0 + 0x280);
        *(f32*)(arg0 + 0xF4C) = *(f32*)(el + 0x68);
        *(f32*)(arg0 + 0xF50) = *(f32*)(el + 0x6C);
        *(f32*)(arg0 + 0xF54) = *(f32*)(el + 0x70);
        *(f32*)(arg0 + 0xF48) = *(f32*)(el + 0x74);
        *(f32*)(el + 0x74) = lbl_805FCC20;
        u8* obj = *(u8**)(arg0 + 0x280);
        ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x18);
    }
}

// 0x8003D7A8
// Copies the two active battle monsters' names into the roster, then zeroes gCombatPartZoneLoaded[0..count)
// (count = lbl_805FB038) and resets the roster state globals.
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
    s32 count = lbl_805FB038;
    for (s32 i = 0; i < count; i++) gCombatPartZoneLoaded[i] = 0;
    lbl_805FB038 = 0;
    lbl_805FB034 = 0;
    lbl_805FB024 = 0;
    lbl_805FB025 = 0;
    lbl_805FB028 = 0;
}

// 0x800403E4
// Per-frame selection HUD update: shows the HUD, or opens/closes a choice when the menu is active.
void HudSelection_Update(u8* p) {
    *(f32*)(p + 0x4C) = lbl_805FD0F8;
    if (gConversationStarted != 0) return;
    if (fn_80049364() == 0) {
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
    if (lbl_805FB970 != 0 && lbl_805FB974 != 0 && lbl_805FB964 != NULL) {
        s32 r = ((FnObjRetS32)(*(void**)(*(u8**)lbl_805FB964 + 0x34)))(lbl_805FB964);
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
