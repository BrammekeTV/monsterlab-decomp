// Round 33 of leaves: small named script functions: empty callbacks, constant returns, entity flag tests and
// stores (character / prop / hazard / turret bits at +0x1C of the type record), thin wrappers over game helpers.
// script_callbacks.h gives them the C linkage the script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" BOOL PadButtonHeld(s32);
extern "C" f32 Welding_GetQuality(void);
extern "C" s32 BrazierWand_FlickSymbols(u8*);
extern "C" s32 ChallengeTakeCountdownFlag(void);
extern "C" s32 ExperimentMgr_GetDifficulty(void);
extern "C" s32 Prop_HasAttachedProjectile(u8*);
extern "C" s32 fn_8012636C(u32, u32);
extern "C" s32 fn_8012670C(void);
extern "C" u8 fn_8004936C(void);
extern "C" void CameraSetFov(void*, f32);
extern "C" void ChallengeLoadUI(void);
extern "C" void ChallengePlayMusic(void);
extern "C" void CharacterPlayAnimUpperBody(u8*, s32, s32);
extern "C" void CombatHud_SetLimbWidgetsFlag(s32);
extern "C" void ExperimentMgr_SetNextDifficulty(s32);
extern "C" void Hazard_StartEffect(u8*, u32);
extern "C" void Hazard_StopEffect(u8*);
extern "C" void Prop_TrackTarget(u8*, f32);
extern "C" void SessionBegin(void*);
extern "C" void SessionStopTimer(u8*);
extern "C" void TriggerEndCamera(u8*, int);
extern "C" void WorldSendEvent(void*, s32, int, int, int);
extern "C" void fn_80013340(u8*);
extern "C" void fn_8001D4FC(u8*);
extern "C" void GrowJuiceTentacle_SetVisibleComponentsImpl(u8*, u32);
extern "C" void GrowJuiceTentacle_SetStageTimeoutImpl(u8*, u32);
extern "C" void fn_800CC3E8(u8*);
extern "C" void fn_801AC7F0(u8*, u8*);
extern "C" void fn_801C9D74(u8*);

extern s32 lbl_805FB02C;
extern u8 gGame[];
extern u8 lbl_8047C640[];
extern u8 lbl_8047C760[];
extern u8 gWorldState[];
extern u8* lbl_805FAF78;
extern u8* lbl_805FBBE0;
extern u8* gBattle;
extern u8* gBattleScene;
extern void* gLab;
extern u8 gIgcMode;
extern f32 lbl_805FB300;
extern f32 lbl_805FEB0C;
extern f32 lbl_805FEB48;
extern f32 lbl_805FEB68;
extern u8 lbl_805FEB6C[];
extern s32 lbl_805FBA30;

// Empty callbacks and constant returns.
// 0x800E8238
void Pause(void) {
}

// 0x800E823C
void Unpause(void) {
}

// 0x800E9658
void PrintTest(void) {
}

// 0x800ED354
void PrintText(BOOL a3) {
}

// 0x800ED34C
void PlayerSetOverrideTarget(void* a3) {
}

// 0x800EFEB4
s32 StateFinished(void) {
    return 1;
}

// 0x800FA9CC
u32 IsFinalBuild(void) {
    return 1;
}

// 0x800F455C
u32 CombatTestOn(void) {
    return 0;
}

// 0x800EC7D4
void ForceStrafeMode(s32 a3) {
}

// 0x800EF878
void MegaChunkSentCallback(u32 a3) {
}

// Entity records: the type record at +4 has the flags word at +0x1C.
// 0x800EF7F4
u32 IsCharacter(void* a3) {
    return (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) >> 4) & 1;
}

// 0x800EF804
u32 IsProp(void* a3) {
    return (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) >> 6) & 1;
}

// 0x800E8714
u32 GetCurAnimDef(u32 a3) {
    return *(u32*)(*(u8**)((u8*)(uintptr_t)a3 + 0x84) + 0x2C);
}

// 0x800E973C
void SetSpawnPriority(u32 a3, BOOL a4) {
    *(s32*)((u8*)(uintptr_t)a3 + 0x864) = a4;
}

// 0x800ECCC4
void PropSetActiveTarget(u32 a3, void* a4) {
    *(void**)((u8*)(uintptr_t)a3 + 0x18C) = a4;
}

// 0x800EF958
u32 CharacterIsAirborne(u32 a3) {
    return *(s32*)((u8*)(uintptr_t)a3 + 0x78C) == 1;
}

// 0x800E862C
void SetEntitySpeed(void* a3, f32 f1) {
    if (a3 == 0) return;
    *(f32*)((u8*)a3 + 0x9F4) = f1;
}

// 0x800EC774
void SetDeflectBullets(u32 a3, s32 a4) {
    *(u8*)((u8*)(uintptr_t)a3 + 0xBDE) = (a4 != 0);
}

// 0x800EC7D8
void FreezePlayerInput(s32 a3) {
    gIgcMode = (a3 != 0);
}

// 0x800ECC30
void SetFlying(u32 a3, s32 a4) {
    u32* w = (u32*)((u8*)(uintptr_t)a3 + 0x838);
    if (a4 != 0) {
        *w |= 0x400000;
    } else {
        *w &= ~0x400000u;
    }
}

// 0x800E843C
void SetEntityMaxHealth(void* a3, f32 f1) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) {
        *(f32*)((u8*)a3 + 0x5F4) = f1;
        return;
    }
    if (flags & 0x40) {
        *(f32*)((u8*)a3 + 0x158) = f1;
    }
}

// 0x800E863C
f32 GetEntityMaxHealth(void* a3) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) return *(f32*)((u8*)a3 + 0x5F4);
    if (flags & 0x40) return *(f32*)((u8*)a3 + 0x158);
    return lbl_805FEB0C;
}

// 0x800E8744
s32 IsEntityOfSubtype(void* a3, u32 a4) {
    u8* t = *(u8**)((u8*)a3 + 0x9C);
    u32 v = (t != 0) ? *(u32*)(t + 8) : 0;
    return v == a4;
}

// 0x800E96A0
s32 IsEntityInstance(void* a3, void* a4) {
    if (a3 == 0 || a4 == 0) return 0;
    return *(u32*)((u8*)a3 + 0x2C) == *(u32*)((u8*)a4 + 0x2C);
}

// 0x800EF814
u32 GetLastMatTypeHit(void* a3) {
    if (a3 == 0) return 0;
    if (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 2) return *(u32*)((u8*)a3 + 0x14C);
    return 0;
}

// 0x800EF96C
u32 GetLastProjectileIDHitWith(void* a3) {
    u32 flags = *(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C);
    if (flags & 0x10) return *(u32*)((u8*)a3 + 0x60C);
    if (flags & 0x40) return *(u32*)((u8*)a3 + 0x1A8);
    return 0;
}

// 0x800F90E0
s32 GetPropInstanceData(void* a3) {
    s32 r = 0;
    if (*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x40) r = *(s32*)((u8*)a3 + 0x1AC);
    return r;
}

// Turrets (prop flag 0x40).
// 0x800EC35C
void TurretTargetMe(void* a3, void* a4) {
    if (a4 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a4 + 4) + 0x1C) & 0x40)) return;
    if (*(u32*)((u8*)a4 + 0x18C) != 0) return;
    *(void**)((u8*)a4 + 0x18C) = a3;
}

// 0x800EC388
void TurretNoTargetMe(void* a3, void* a4) {
    if (a4 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a4 + 4) + 0x1C) & 0x40)) return;
    if (*(void**)((u8*)a4 + 0x18C) != a3) return;
    *(u32*)((u8*)a4 + 0x18C) = 0;
}

// Enemy and hazard timers.
// 0x800F1384
void SetEnemyIdleTime(void* a3, f32 f1) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x20)) return;
    *(f32*)((u8*)a3 + 0xC44) = f1;
}

// 0x800F8E5C
void SetHazardIdleTime(void* a3, f32 f1) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    *(f32*)((u8*)a3 + 0x274) = f1;
}

// 0x800F8E7C
void SetHazardAttackTime(void* a3, f32 f1) {
    if (a3 == 0) return;
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    *(f32*)((u8*)a3 + 0x278) = f1;
}

// 0x800F8F10
void StartHazardEffect(void* a3, u32 a4) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    Hazard_StartEffect((u8*)a3, a4);
}

// 0x800F8F28
void StopHazardEffect(void* a3) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x8000)) return;
    Hazard_StopEffect((u8*)a3);
}

// 0x800EC344
void TurretTrackTarget(void* a3, f32 f1) {
    if (!(*(u32*)(*(u8**)((u8*)a3 + 4) + 0x1C) & 0x40)) return;
    Prop_TrackTarget((u8*)a3, f1);
}

// Game state cells.
// 0x800E9720
void ResetSpawnDelay(void) {
    *(f32*)(gGame + 0x18) = *(f32*)(gWorldState + 8);
}

// 0x800F764C
void PopFSM(void) {
    *(u8*)(*(u8**)(gGame + 0x10000 - 0x29CC) + 0x430) = 1;
}

// 0x800F78EC
void* GetPlayerAvatarEntity(void) {
    return *(void**)(gGame + 0x10000 - 0x29EC);
}

// 0x800F5E44
u32 IsCombatWon(void) {
    if (gBattle == 0) return 1;
    return *(s32*)(gBattle + 0xA4C) == *(s32*)(gBattle + 0xA00);
}

// 0x800F6048
u32 CheckLastMonsterKilled(u32 a3) {
    return *(u32*)(lbl_805FBBE0 + 0x134) == a3;
}

// 0x800F5A48
u32 GetPerformFieldRepair(void) {
    if (*(s32*)(gGame + 0xFE0) != 0) return 0;
    if (*(s32*)(lbl_805FBBE0 + 0xA1C) == 0) return 0;
    return 1;
}

// 0x800F11E4
void EnableFieldRepair(u32 a3) {
    if (lbl_805FBBE0 == 0) return;
    *(u8*)(lbl_805FBBE0 + 0xA25) = (a3 != 0);
}

// 0x800FB410
void SetOptionsRumble(u32 a3) {
    *(u8*)(lbl_805FBBE0 + 0x91C) = ((a3 & 0xFF) != 0);
}

// 0x800FA9D4
void SetEnableHomeButton(u32 a3) {
    lbl_805FBA30 = (a3 == 0);
}

// 0x800EF844
void SetCharacterPerformanceCapToDefault(void) {
    lbl_805FB300 = lbl_805FEB68;
}

// 0x800EF850
void SetCharacterPerformanceCap(f32 f1) {
    if (f1 < lbl_805FEB48) f1 = lbl_805FEB48;
    if (f1 > *(f32*)lbl_805FEB6C) f1 = *(f32*)lbl_805FEB6C;
    lbl_805FB300 = f1;
}

// 0x800EFE34
void ForceTracingGame(u32 a3) {
    if (gLab == 0) return;
    *(u32*)((u8*)gLab + 0x64) = a3;
}

// 0x800FA504
s32 GetRewardedItemId(void) {
    if (gLab == 0) return 0;
    u8* t = *(u8**)((u8*)gLab + 0x3C);
    if (t == 0) return 0;
    return *(s32*)(t + 0xC);
}

// 0x800F5ED8
void CombatPanelAnimComplete(void) {
    if (gBattleScene == 0) return;
    *(u8*)(gBattleScene + 0x4E8) = 1;
}

// 0x800F4F94
void SetAnimatedCamera(void* a3) {
    if (a3 == 0) return;
    if (gBattleScene == 0) return;
    *(void**)(gBattleScene + 0x4D4) = a3;
}

// Thin wrappers.
// 0x800ED1FC
u32 PropHasAttachedProjectile(u32 a3) {  // lint:ok Prop_HasAttachedProjectile is fn_8006B9CC in the asm
    return Prop_HasAttachedProjectile((u8*)(uintptr_t)a3);
}

// 0x800EFE48
s32 IsTimerCountdown(void) {  // lint:ok ChallengeTakeCountdownFlag is fn_80021DAC in the asm
    return ChallengeTakeCountdownFlag();
}

// 0x800F4558
s32 CanDoFieldRepair(void) {
    return fn_8004936C();
}

// 0x800F85BC
u32 IsWiiSelectorActive(void) {
    return fn_8012670C();
}

// 0x80074CA0
s32 GetExperimentDifficulty(void) {  // lint:ok ExperimentMgr_GetDifficulty is fn_80070448 in the asm
    return ExperimentMgr_GetDifficulty();
}

// 0x80074CA4
void SetNextExperimentDifficulty(s32 a3) {  // lint:ok ExperimentMgr_SetNextDifficulty is fn_80070450 in the asm
    ExperimentMgr_SetNextDifficulty(a3);
}

// 0x80077CD8
f32 WeldingQualityLevel(void) {  // lint:ok Welding_GetQuality is fn_80079190 in the asm
    return Welding_GetQuality();
}

// 0x800EFE24
void LoadChallengeUI(void) {  // lint:ok ChallengeLoadUI is fn_80022D10 in the asm
    ChallengeLoadUI();
}

// 0x800EFE28
void PlayChallengeMusic(void) {  // lint:ok ChallengePlayMusic is fn_80022D1C in the asm
    ChallengePlayMusic();
}

// 0x800F6064
void AddCastleCamera(u32 a3, u32 a4) {  // lint:ok fn_8012636C result is not used by the callers in the asm
    fn_8012636C(a3, a4);
}

// 0x800E9A30
void RemoveAllParticles(void) {
    fn_801C9D74(lbl_8047C760);
}

// 0x800EC890
void ClearUBAnims(void* a3) {
    fn_801AC7F0(*(u8**)((u8*)a3 + 0xA0), (u8*)a3);
}

// 0x800EF7D4
void SaveCheckPoint(void) {
    fn_80013340(gGame + 0x5C8);
}

// 0x800EF7E4
void RestoreCheckPoint(void) {
    SessionBegin(gGame + 0x5C8);
}

// 0x800F4A70
void EndQuestTimer(void) {
    SessionStopTimer(gGame + 0x5C8);
}

// 0x800F58F4
void RestoreFOV(void) {
    CameraSetFov(lbl_8047C640, *(f32*)(gGame + 0x20));
}

// 0x800ED58C
void PlayAnimUB(u32 a3, u32 a4, u32 a5) {
    if (a3 == 0) return;
    CharacterPlayAnimUpperBody((u8*)(uintptr_t)a3, (s32)a4, (s32)a5);
}

// 0x8006F5F4
void DisableTrigger(u32 a3) {
    TriggerEndCamera((u8*)(uintptr_t)a3, 0);
}

// 0x80050F80
void StartCombatConversationID(u32 a3, s32 a4) {
    lbl_805FB02C = a4;
    StartConversationID(a3);
}

// 0x800EC68C
void SendQuestSignal(u32 a3) {
    WorldSendEvent(gGame + 0x10000 - 0x2A10, (s32)a3, 0, 0, 0);
}

// 0x8001D4E8
void LT_UpdateHighlight(void) {
    if (lbl_805FAF78 == 0) return;
    fn_8001D4FC(lbl_805FAF78);
}

// 0x800AEC04
void GrowJuiceTentacle_SetVisibleComponents(void* a3, u32 a4) {
    if (a3 == 0) return;
    GrowJuiceTentacle_SetVisibleComponentsImpl((u8*)a3, a4);
}

// 0x800AEC14
void GrowJuiceTentacle_SetStageTimeout(void* a3, u32 a4) {
    if (a3 == 0) return;
    GrowJuiceTentacle_SetStageTimeoutImpl((u8*)a3, a4);
}

// 0x800CC51C
void Stitching_Reticle_FireStaple(void* a3) {
    if (a3 == 0) return;
    fn_800CC3E8((u8*)a3);
}

// 0x80049374
void CombatHUDStoreDisableState(void) {  // lint:ok CombatHud_SetLimbWidgetsFlag is fn_800493A8 in the asm
    CombatHud_SetLimbWidgetsFlag(0);
}

// 0x8008C8EC
void BrazierWandFlickSymbols(void* a3) {  // lint:ok BrazierWand_FlickSymbols is fn_8008C204 in the asm
    BrazierWand_FlickSymbols((u8*)a3);
}

// 0x80076A44
s32 SpiritDrumsLeftDrumFocus(void) {
    return PadButtonHeld(0x109B);
}

// 0x80076A4C
s32 SpiritDrumsLeftGongFocus(void) {
    return PadButtonHeld(0x109B);
}

// 0x80076A54
s32 SpiritDrumsRightDrumFocus(void) {
    return PadButtonHeld(0x108A);
}

// 0x80076A5C
s32 SpiritDrumsRightGongFocus(void) {
    return PadButtonHeld(0x108A);
}
