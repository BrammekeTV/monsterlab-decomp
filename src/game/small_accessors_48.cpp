// Round 32 of leaves: more small named script functions (Lightning Tower / Troublescope inventory, collision
// flags, Brain / Reactor / GrowJuice / Stitching minigame objects, constant returns and empty script callbacks).
// script_callbacks.h gives them the C linkage the script tables reference. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* lbl_805FAF78;

extern u8* gSaveSystem;
extern u8* gBattle;
extern u8 gWorldState[];
extern u8 gGame[];
extern u8* lbl_805FB158;
extern s32 lbl_805FB1D4;
extern f32 lbl_805FD468;

// Lightning Tower and Troublescope.
// 0x8001CDE4
void SetMonsterInventoryPos(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    if (a3 < 0) return;
    if (a3 >= *(s32*)(gSaveSystem + 0x10E8)) return;
    *(s32*)(lbl_805FAF78 + 0xAD8) = a3;
}

// 0x8001D2A8
void NameClear(void) {
    u8* t = lbl_805FAF78;
    if (t == 0) return;
    *(s32*)(t + 0xBF8) = 0;
    t = lbl_805FAF78;
    t[*(s32*)(t + 0xBF8) + 0xAE8] = 0;
}

// 0x8001DFE0
s32 CanCreateNewMonster(void) {
    s32 t = *(s32*)(gSaveSystem + 0x10E8) ^ 0xA;
    return ((u32)((t >> 1) - (t & 0xA))) >> 31;
}

// 0x8001E000
BOOL GetCurrentMonster(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)lbl_805FAF78;
}

// 0x8003F8DC
s32 GetCombatWinner(void) { return *(s32*)(gBattle + 0xA4C) != *(s32*)(gBattle + 0xA00); }

// Collision and prop flags.
// 0x8005C418
void SetPropCollision(u32 a3, s32 a4) {
    u8* o = *(u8**)(a3 + 4);
    if (a4 == 0) {
        *(u32*)(o + 0x20) |= 0x2000000u;
        return;
    }
    *(u32*)(o + 0x20) &= 0xFDFFFFFFu;
}

// 0x8005C448
void SetCharCollision(u32 a3, s32 a4) {
    u8* o = *(u8**)(a3 + 4);
    if (a4 == 0) {
        *(u32*)(o + 0x20) |= 0x40000000u;
        return;
    }
    *(u32*)(o + 0x20) &= 0xBFFFFFFFu;
}

// 0x800636A4
void Projectile_Set_Dead(u32 a3) {
    f32 v = lbl_805FD468;
    *(u32*)(a3 + 0x244) |= 0x80000000u;
    *(f32*)(a3 + 0x230) = v;
}

// 0x8006CC7C
void PropSetAnimUpdate(u32 a3, u32 a4) {
    if (a4 == 0) {
        *(u32*)(a3 + 0x15C) |= 1u;
        return;
    }
    *(u32*)(a3 + 0x15C) &= 0xFFFFFFFEu;
}

// 0x80051648
BOOL NotDebugging(void) { return 1; }

// 0x80050F7C
void SendChatTargetSignal(u32 a3, u32 a4) {}

// 0x80071A9C
void SetDefaultExperimentScore(void) {}

// 0x80071BA8
s32 TestRestartInput(void) { return 0; }

// 0x800743D8
s32 ShouldShowExperimentFailureMovie(void) { return 1; }

// 0x800747DC
s32 RunIngredientsSelection(void) { return 1; }

// 0x8007A29C
u32 WeldingPS2WeldButtonJustPressed(void) { return 0; }

// 0x8007A2A4
u32 WeldingPS2WeldButtonReleased(void) { return 0; }

// 0x800E75EC
void UIScreen_SetPS2SnapToEnabled(u32 a3) {}

// 0x800E76C8
void TestWire(u32 a3) {}

// 0x800E7860
void SkipFrameRender(s32 a3) { lbl_805FB1D4 = a3; }

// 0x800E76A0
s32 GetDifficultyLevel(void) {
    s32 v = *(s32*)(gGame + 0x10000 - 0x3BA4);
    if (v < 0) return 1;
    if (v <= 3) return v;
    return 1;
}

// Brain minigame.
// 0x800837A8
void BrainTargetWait(u32 a3) { *(f32*)(a3 + 0x268) = *(f32*)(a3 + 0x268) + *(f32*)(gWorldState + 12); }

// 0x800A1998
void SetSawInput(s32 a3) { lbl_805FB158[0xCC8] = a3 != 0; }
