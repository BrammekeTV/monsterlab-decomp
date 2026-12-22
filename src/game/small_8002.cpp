// Small functions in 0x8002xxxx (incl. digging challenge callbacks).
#include <stdint.h>

#include "types.h"

extern void* gLab;                   // 0x805FBBC8
extern "C++" void* gScreenSets;            // 0x805FB654
extern u8  gCAbstractInputButtonJustReleasedVtable[];           // 0x803558F8 vtable-like table (0x18)
extern u8  gCAbstractInputButtonHeldVtable[];           // 0x80355870
extern u8  gCAbstractInputButtonJustPressedVtable[];           // 0x803558B0
extern u8  gCAbstractInputTwoButtonToggleVtable[];           // 0x80355828
extern u8  gCAbstractInputRotateCWVtable[];           // 0x803557E8
extern u8  gCAbstractInputRotateCCWVtable[];           // 0x803557A8
extern u8  gCAbstractInputAnyButtonsHeldVtable[];           // 0x80355760
extern u8  gCAbstractInputAnyButtonsReleasedVtable[];           // 0x80355718
extern u8  gCAbstractInputAnyButtonsJustPressedVtable[];           // 0x803556D0
extern u8  gCAbstractInputToggleVtable[];           // 0x80355690
extern s32 gChallengeCountdown;             // 0x805FAF94
extern u8  gChallengeCountdownLatched;             // 0x805FAF99
extern u8  gChallengeTimerStopped;             // 0x805FAF9B
extern u32 gCursorElementHash;             // 0x805FAFA4 (screen element hash)

extern "C" {
void  InputStage_Init(u8* a3);                                  // 0x800202FC (defined in leaf)
u8*   fn_80021750(void);                                    // 0x80021750 (defined in leaf)
void  LabShowBattleResult(void* lab, const void* result);   // 0x802186D8
void  operator_delete(void* p);                             // 0x801D426C
void* ScreenSetsCurrent(void* sets);                        // 0x8018D1E4
void  ScreenSetsActivate(void* sets, u32 hash);             // 0x8018D70C
void  ScreenSetsFlush(void* sets);                          // 0x8018DCA4
void* ScreenSetFindElement(void* set, u32 hash);            // 0x80198F18
}

typedef void (*ScreenElemFn)(void* el, s32 arg);

extern "C" {

// 0x80020480
// Calls InputStage_Init(obj), then stores table gCAbstractInputButtonJustReleasedVtable at obj+0x4C. Returns obj.
void* InputStageReleaseAll_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputButtonJustReleasedVtable;
    return a0;
}

// 0x80020590
// Same as InputStageReleaseAll_Init with table gCAbstractInputButtonHeldVtable.
void* InputStageAnalog_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputButtonHeldVtable;
    return a0;
}

// 0x80020758
// Same as InputStageReleaseAll_Init with table gCAbstractInputButtonJustPressedVtable.
void* InputStagePressAll_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputButtonJustPressedVtable;
    return a0;
}

// 0x80020864
// Same as InputStageReleaseAll_Init with table gCAbstractInputTwoButtonToggleVtable.
void* InputStageAlternate_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputTwoButtonToggleVtable;
    return a0;
}

// 0x80020A04
// Same as InputStageReleaseAll_Init with table gCAbstractInputRotateCWVtable.
void* InputStageRotateA_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputRotateCWVtable;
    return a0;
}

// 0x80020D28
// Same as InputStageReleaseAll_Init with table gCAbstractInputRotateCCWVtable.
void* InputStageRotateB_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputRotateCCWVtable;
    return a0;
}

// 0x8002104C
// Same as InputStageReleaseAll_Init with table gCAbstractInputAnyButtonsHeldVtable.
void* InputStageAny_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputAnyButtonsHeldVtable;
    return a0;
}

// 0x8002112C
// Same as InputStageReleaseAll_Init with table gCAbstractInputAnyButtonsReleasedVtable.
void* InputStageAnyRelease_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputAnyButtonsReleasedVtable;
    return a0;
}

// 0x80021240
// Same as InputStageReleaseAll_Init with table gCAbstractInputAnyButtonsJustPressedVtable.
void* InputStageAnyPress_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputAnyButtonsJustPressedVtable;
    return a0;
}

// 0x80021354
// Same as InputStageReleaseAll_Init with table gCAbstractInputToggleVtable.
void* InputStageToggle_Init(void* a0) {
    u8* p = (u8*)a0;
    InputStage_Init(p);
    *(void**)(p + 0x4C) = (void*)gCAbstractInputToggleVtable;
    return a0;
}

// 0x80021678
// Deleting-destructor tail: frees p when del > 0. Returns p.
void* Instructions_Delete(void* a0, s32 a1) {
    if (a0 != 0 && a1 > 0) operator_delete(a0);
    return a0;
}

// 0x80022394
// Zeroes a battle-result block and clears gChallengeTimerStopped, then shows the battle result on gLab.
void Challenge_ClearResult(void) {
    u8 r[0x14];
    gChallengeTimerStopped = 0;
    r[0] = 0;
    *(u32*)(r + 0x4) = 0;
    *(u32*)(r + 0xC) = 0;
    *(u32*)(r + 0x10) = 0;
    LabShowBattleResult(gLab, r);
}

// 0x800225C8
// Once per object (flag at +0x82): latches flag, stores (s32)obj->f32[+0x6C] in gChallengeCountdown
// and sets gChallengeCountdownLatched when that value is >= 5.
void Challenge_LatchCountdown(void* a0) {
    u8* p = (u8*)a0;
    if (p[0x82] != 0) return;
    f32 f = *(f32*)(p + 0x6C);
    p[0x82] = 1;
    s32 v = (s32)f;
    gChallengeCountdown = v;
    if (v >= 5) gChallengeCountdownLatched = 1;
}

// 0x80022D34
// If the hash gCursorElementHash is set: activate it in gScreenSets, then call vslot 0x2C (arg 2)
// on the element found in the current set.
void ShowChallengeCursor(void) {
    u32 hash = gCursorElementHash;
    if (hash == 0) return;
    ScreenSetsActivate(gScreenSets, hash);
    void* el = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), hash);
    u8* vt = *(u8**)((u8*)el + 0x138);
    ScreenElemFn fn = *(ScreenElemFn*)(vt + 0x2C);
    fn(el, 2);
}

// 0x80022D88
// If the hash gCursorElementHash is set: flush gScreenSets, then call vslot 0x30 (arg 2)
// on the element found in the current set.
void HideChallengeCursor(void) {
    u32 hash = gCursorElementHash;
    if (hash == 0) return;
    ScreenSetsFlush(gScreenSets);
    void* el = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), hash);
    u8* vt = *(u8**)((u8*)el + 0x138);
    ScreenElemFn fn = *(ScreenElemFn*)(vt + 0x30);
    fn(el, 2);
}

// 0x800232D0
// Returns 1 when the digging record's byte at +0xBC equals 1.
s32 DiggingRockPresent(void) {
    u8* p = fn_80021750();
    return p[0xBC] == 1;
}

// 0x80023300
// Returns 1 when the byte at +0xBC equals 1 and the s32 at +0xC0 is > 0.
s32 DiggingRockIntact(void) {
    u8* p = fn_80021750();
    if (p[0xBC] == 1 && *(s32*)(p + 0xC0) > 0) return 1;
    return 0;
}

// 0x80023370
// Returns 1 when the byte at +0xFC equals 1.
s32 DiggingCheckChallengeFinished(void) {
    u8* p = fn_80021750();
    return p[0xFC] == 1;
}

}
