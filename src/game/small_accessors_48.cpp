// Round 32 of leaves: more small named script functions (Lightning Tower / Troublescope inventory, collision
// flags, Brain / Reactor / GrowJuice / Stitching minigame objects, constant returns and empty script callbacks).
// script_callbacks.h gives them the C linkage the script tables reference. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* lbl_805FAF78;
extern u8* lbl_805FAF80;
extern u8* lbl_805FBBE0;
extern u8* gBattle;
extern u8 gWorldState[];
extern u8 gGame[];
extern u8* lbl_805FB158;
extern s32 lbl_805FB1D4;
extern f32 lbl_805FD468;
extern f32 lbl_805FD848;
extern f32 lbl_805FD8C8;
extern f32 lbl_805FDFC0;
extern f32 lbl_805FDFC8;
extern f32 lbl_805FE03C;

// Lightning Tower and Troublescope.
// 0x8001CDE4
void SetMonsterInventoryPos(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    if (a3 < 0) return;
    if (a3 >= *(s32*)(lbl_805FBBE0 + 0x10E8)) return;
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
    s32 t = *(s32*)(lbl_805FBBE0 + 0x10E8) ^ 0xA;
    return ((u32)((t >> 1) - (t & 0xA))) >> 31;
}

// 0x8001E000
BOOL GetCurrentMonster(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)lbl_805FAF78;
}

// 0x8001F794
s32 Troublescope_MonstersInInventory(void) {
    if (lbl_805FBBE0 == 0) return 0;
    return *(s32*)(lbl_805FBBE0 + 0x10E8) > 0;
}

// 0x8001F828
BOOL Troublescope_SetCurrentMonster(void) {
    u8* t = lbl_805FAF80;
    if (t == 0) return 0;
    u8* inv = lbl_805FBBE0;
    u8* e = inv + *(s32*)(t + 0x10) * 4;
    *(s32*)(inv + 0x114) = *(s32*)(e + 0xA30);
    return (BOOL)(s32)e;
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

// Constant returns and empty callbacks.
// 0x80022D08
s32 ChallengeCheckDebugCheat(void) { return 0; }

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

// 0x800819FC
u32 BrainTossRumbleOnMiss(void) { return 0; }

// 0x80083458
void BrainChunkUpdateSplat(u32 a3) {}

// 0x80098BD0
s32 ReactorLeakIdleNearHeart(void) { return 1; }

// 0x800C6A58
void Stitching_Bug_PositionToHide(void* a3) {}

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

// 0x800837C4
u32 BrainTargetWaitTimedOut(u32 a3) {
    f32 t = *(f32*)(a3 + 0x268);
    f32 limit = *(f32*)(a3 + 0x26C);
    if (!(t >= limit)) return 0;
    *(f32*)(a3 + 0x268) = lbl_805FD848;
    return 1;
}

// 0x80086170
void BrainPowerUpSetActive(u32 a3, u32 a4) {
    u32 on = a4 != 0;
    if (on == *(u8*)(a3 + 0x270)) {
        *(f32*)(a3 + 0x268) = lbl_805FD8C8;
        return;
    }
    *(f32*)(a3 + 0x268) = *(f32*)(a3 + 0x26C);
}

// Brazier, Reactor, GrowJuice and Stitching.
// 0x8008EC3C
s32 BrazierSymbolIsReadyToMoveBack(void* a3) {
    s32 v = *(s32*)((u8*)a3 + 0x2D8);
    if (v > 0) {
        *(s32*)((u8*)a3 + 0x2D8) = v - 1;
        return *(s32*)((u8*)a3 + 0x2D8);
    }
    *(s32*)((u8*)a3 + 0x2D8) = 0;
    return *(s32*)((u8*)a3 + 0x2D8);
}

// 0x800999A4
void* ReactorHeartGetTargetLeak(void* a3) { return *(void**)((u8*)a3 + 0x268); }

// 0x800999AC
void* ReactorHeartGetMagnetLight(void* a3) { return *(void**)((u8*)a3 + 0x26C); }

// 0x80099A9C
void ReactorHeartUpdateTimer(void* a3) { *(f32*)((u8*)a3 + 0x270) = *(f32*)((u8*)a3 + 0x270) + *(f32*)(gWorldState + 12); }

// 0x800A1998
void SetSawInput(s32 a3) { lbl_805FB158[0xCC8] = a3 != 0; }

// 0x800AC714
void GrowJuiceSeed_FireSeed(void* a3) {
    if (a3 == 0) return;
    *(s32*)((u8*)a3 + 0x264) = 3;
}

// 0x800AC7F0
s32 GrowJuiceSeed_HitGround(void* a3) {
    if (a3 == 0) return 0;
    f32 y = *(f32*)(*(u8**)((u8*)a3 + 4) + 8);
    if (!(y <= lbl_805FDFC0)) return 0;
    return 1;
}

// 0x800AC820
s32 GrowJuiceSeed_OffTopOfScreen(void* a3) {
    if (a3 == 0) return 0;
    f32 y = *(f32*)(*(u8**)((u8*)a3 + 4) + 8);
    if (!(y >= lbl_805FDFC8)) return 0;
    return 1;
}

// 0x800AD118
s32 GrowJuiceLauncher_GetSoundNumber(void* a3) {
    if (a3 == 0) return 0;
    return *(s32*)((u8*)a3 + 0x270);
}

// 0x800AEC24
void GrowJuiceTentacle_ClearStageTimeout(void* a3) {
    if (a3 == 0) return;
    f32 v = lbl_805FE03C;
    *((u8*)a3 + 0x364) = 0;
    *(f32*)((u8*)a3 + 0x36C) = v;
    *(f32*)((u8*)a3 + 0x368) = v;
}

// 0x800AEE44
void GrowJuiceTentacle_SetHeadSizeAsStarting(void* a3) {
    if (a3 == 0) return;
    u8* src = *(u8**)((u8*)a3 + 0x26C);
    if (src == 0) return;
    *(f32*)((u8*)a3 + 0x270) = *(f32*)(src + 8);
    *(f32*)((u8*)a3 + 0x274) = *(f32*)(src + 12);
    *(f32*)((u8*)a3 + 0x278) = *(f32*)(src + 16);
}

// 0x800B0460
void GrowJuiceWeapon_LoadedIntoChamber(void* a3, void* a4) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    *(s32*)((u8*)a3 + 0x28C) = *(s32*)((u8*)a3 + 0x288);
    *(s32*)((u8*)a3 + 0x288) = 0;
}

// 0x800B0484
void GrowJuiceWeapon_RoundInFlight(void* a3, void* a4) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    *(s32*)((u8*)a3 + 0x294) = *(s32*)((u8*)a3 + 0x290);
    *(s32*)((u8*)a3 + 0x290) = 0;
}

// 0x800B1390
void GrowJuiceWeaponBase_LoadedInSlot(void* a3, void* a4, s32 a5) {
    if (a3 == 0) return;
    if (a4 == 0) return;
    u8* slot = (u8*)a3 + a5 * 4;
    *(s32*)(slot + 0x2B4) = 0;
    *(void**)(slot + 0x2A0) = a4;
}

// 0x800BE094
s32 MysticBrewPowerUp_IsShieldTypePowerUp(void* a3) {
    if (a3 == 0) return 0;
    if (*(u32*)((u8*)a3 + 0x268) > 2u) return 0;
    return 1;
}

// 0x800C6A5C
void Stitching_Bug_StartBugMoving(void* a3) {
    if (a3 == 0) return;
    *(s32*)((u8*)a3 + 0x268) = 2;
}

// 0x800CC6F8
s32 Stitching_Reticle_LastStaplePatchedFlesh(void* a3) {
    if (a3 == 0) return 0;
    if (*((u8*)a3 + 0x27C) == 0) return 0;
    return 1;
}
