// Round 25 of leaves: more small named accessors and setters (rend/video cells, battle listeners, catch minigame,
// save and reward cells, round and effect records). The globals keep their lbl_ names.
#include "types.h"

struct RendVideo;
extern "C" void fn_802005EC(u8*, u32, s32);
extern "C" void BattleOnListenerDone(u8*, u32);
extern "C" void BattleReset(u8*);
extern "C" void fn_801B4308(u8*, char*);
extern "C" void CombatOMatic_ModItemStep(u8*, s32);
extern "C" s32  CharacterPlayLimbAnim(void*, char*, s32, s32);
extern "C" s32  fn_801ED1F8(u8*, u32);
extern "C" void PathAdvanceWaypoint(u8**);
extern "C" void fn_8011A04C(void);
extern "C" void MEMFreeToAllocator(u8*, void*);
extern "C" void fn_8015E838(u8*, s32);
extern "C" void fn_8015E8B4(u8*, s32);
extern "C" void EventSendTo(void*, u32, void*, u32, int, int);
extern "C" void fn_800223EC(void);
extern "C" void UIElement_PlayUIAnimAtRate(u32, u32, f32);
extern s32 lbl_805FB448;
extern s32 lbl_805FB4F0;
extern s32 lbl_805FB4F4;
extern s32 lbl_805FB554;
extern s32 lbl_805FB550;
extern s32 lbl_805FB78C;
extern u8* gGlobalSettings;
extern u8* lbl_805F969C;
extern s32 lbl_805FB9A4;
extern s32 lbl_805FB9D0;
extern u8 lbl_805FBBD9;
extern u8 gAudio[];
extern u8 lbl_80388D88[];
extern u8 lbl_80388E18[];
extern u8 lbl_80388E30[];
extern u8 lbl_80388E50[];
extern u8* gBattle;
extern u8 lbl_805F86F8[];
extern u8 lbl_803E6B28[];
extern u8 lbl_803E6B34[];
extern u8 lbl_803F2880[];
extern s32 lbl_805FB594;
extern void* gEventMgr;
extern f32 lbl_805FCCCC;

// Rend and video cells.
// 0x80142460
extern "C" s32 AlertGetTimer(void) { return lbl_805FB448; }

// 0x8014DD74
extern "C" void RendSetCallbackA(s32 a3) { lbl_805FB4F0 = a3; }

// 0x8014DD7C
extern "C" void RendSetCallbackB(s32 a3) { lbl_805FB4F4 = a3; }

// 0x8015DE24
extern "C" s32 VideoIsPal50(RendVideo*) { return lbl_805FB554 == 0x208; }

// 0x8015DE48
extern "C" s32 VideoGetWidth(RendVideo*) { return lbl_805FB550; }

// 0x8015DE50
extern "C" s32 VideoGetHeight(RendVideo*) { return lbl_805FB554; }

// 0x80148540
extern "C" void RendDefaultFree(u8* a3) { MEMFreeToAllocator(lbl_803F2880, a3); }

// 0x8015124C
extern "C" void RendSetFlagA(s32 a3) { fn_8015E838((u8*)&lbl_805FB594, a3); }

// 0x80151258
extern "C" void SetRenderEnabled(s32 a3) { fn_8015E8B4((u8*)&lbl_805FB594, a3); }

// Engine cells.
// 0x801D1830
extern "C" void EngineRequestSuspend(s32 a3) { lbl_805FB78C = a3; }

// 0x801D2BF8
extern "C" u8* GetGlobalSettings(void) { return gGlobalSettings; }

// 0x801E6EB0
extern "C" u8* IdPoolNext(void*) { return lbl_805F969C; }

// 0x801F5384
extern "C" void ScopedLockCtor(u8* a3) {
    if (lbl_805FB9A4 != 0) {
        *(s32*)a3 = 1;
        return;
    }
    lbl_805FB9A4 = 1;
    *(s32*)a3 = 0;
}

// 0x801F5534
extern "C" void WorldIdleTick(void) { lbl_805FB9D0 = 0; }

// 0x80220A24
extern "C" s32 IsOnlineBattle(void) { return lbl_805FBBD9; }

// 0x8020B1C8
extern "C" void AudioPlaySoundByHash(s32 a3, s32 a4, s32 a5) { fn_802005EC(gAudio, a4, a5); }

// Battle listeners and object bases.
// 0x8020E9CC
extern "C" void LimbLink_BaseInit(u8* a3, s32 a4) {
    *(s32*)(a3 + 4) = a4;
    *(void**)a3 = lbl_80388D88;
}

// 0x8020F228
extern "C" void BattleListener_Init(u8* a3, s32 a4) {
    *(s32*)(a3 + 8) = a4;
    *(void**)a3 = lbl_80388E18;
}

// 0x8020F290
extern "C" void BattleListener_Done(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    BattleOnListenerDone(gBattle, (u32)a3);
}

// 0x8020F2A4
extern "C" void BattleIntroOutro_BaseInit(u8* a3) { *(void**)a3 = lbl_80388E30; }

// 0x8020F30C
extern "C" void BattlePresenter_BaseInit(u8* a3) { *(void**)a3 = lbl_80388E50; }

// Combat HUD, character, path.
// 0x800433F8
extern "C" void CombatOMatic_OnResetBattle(void) { BattleReset(gBattle); }

// 0x80043800
extern "C" void CombatOMatic_OwnerNameText(u8* a3) {
    u8* o = *(u8**)(a3 + 0xD4);
    u8* who = *(u8**)(gBattle + *(s32*)(o + 4) * 4 + 0xA00);
    fn_801B4308(a3, (char*)(*(u8**)(who + 0x20) + 0xC));
}

// 0x80043CF0
extern "C" void CombatOMatic_ModItemNext(u8* a3) { CombatOMatic_ModItemStep(a3, 0); }  // lint:ok CombatOMatic_ModItemStep is fn_80043D84 in the asm

// 0x8004D2B8
extern "C" void CharacterSetInCombat(u8* a3, s32) { CharacterPlayLimbAnim(a3, (char*)lbl_805F86F8, 1, 1); }  // lint:ok CharacterPlayLimbAnim is fn_8004D3F8 in the asm

// 0x8005015C
extern "C" s32 LimbHasEffect(u8* a3, s32 a4) { return fn_801ED1F8(a3 + 0x94, a4); }

// 0x800D6A00
extern "C" void PathReverse(u8* a3) {  // lint:ok PathAdvanceWaypoint is fn_800D6A24 in the asm
    u8* p = *(u8**)a3;
    p[4] = p[4] == 0;
    PathAdvanceWaypoint((u8**)a3);
}

// 0x80119AE0
extern "C" void IngredientSelection_ClearPicks(void) {
    *(s32*)(lbl_803E6B28 + 4) = -1;
    *(s32*)(lbl_803E6B34 + 4) = -1;
    fn_8011A04C();
}

// Events and catch minigame.
// 0x801BBAEC
extern "C" void RequestSend(u8* a3, s32 a4, s32 a5) {
    u8* o = *(u8**)(a3 + 0x10);
    EventSendTo(gEventMgr, a4, o, 0x04D27185u, *(s32*)(o + 0xF0), a5);
}

// 0x8002FCB4
extern "C" void CatchMinigame_SendFinished(u8* a3) {
    u8* o = *(u8**)(a3 + 0xF0C);
    if (o != 0) *(s32*)(o + 0x3C) = 0;
    fn_800223EC();
}

// 0x80030554
extern "C" void CatchObject_PlayAnim(u8* a3, f32 f1) {
    UIElement_PlayUIAnimAtRate(**(u32**)(a3 + 4), 0x4FD5A6A5u, f1);
}

// 0x80030B48
extern "C" void CatchObject5_PlayAnim(u8* a3, f32 f1) {  // lint:ok CatchObject_PlayAnim is fn_80030554 in the asm
    f32 v = *(f32*)(a3 + 0x34);
    *(s32*)(a3 + 0x24) = 0;
    *(f32*)(*(u8**)(a3 + 4) + 0x70) = v;
    *(f32*)(a3 + 0x18) = lbl_805FCCCC;
    CatchObject_PlayAnim(a3, f1);
}

// 0x801B70E8
extern "C" u32 EntityIsFrozen(u8* a3) { return (*(u32*)(*(u8**)(a3 + 4) + 0x2C) >> 7) & 1; }

// UI cells.
// 0x8018D1E4
extern "C" u8* ScreenSetsCurrent(u8* a3) { return *(u8**)(a3 + 0x84); }

// 0x8018D1EC
extern "C" u8* ScreenSetsFind(u8* a3, s32 a4) { return *(u8**)(a3 + a4 * 4 + 0x88); }

// 0x8019F3AC
extern "C" u8* UITextGetString(u8* a3) { return *(u8**)(a3 + 0x170); }

// 0x801A11FC
extern "C" s32 UISetTexture(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x144) = a4;
    return 0;
}

// 0x801AC164
extern "C" u8* AnimSetGetClip(u8* a3, s32 a4) {
    if (a4 < 0) return 0;
    return *(u8**)(a3 + 0xC) + a4 * 0x44;
}

// 0x801D8ACC
extern "C" void CameraSetFov(u8* a3, f32 f1) { *(f32*)(a3 + 0xAC) = f1; }

// 0x80169838
extern "C" u8* ParticleSystemFirst(u8* a3) {
    u8* n = *(u8**)(a3 + 0x10);
    return n ? n - 0x10 : 0;
}

// Round, effect, lab reward, part and save records.
// 0x8020E650
extern "C" void FighterSlotSetLink(s32 a3, u8* a4, s32 a5, u8* a6, s32 a7) {
    *(s32*)(a4 + *(s32*)(a6 + 4) * 4 + 0xC) = a5;
    *(s32*)(a6 + 8) = a7;
}

// 0x80214F48
extern "C" s32 RoundGetAttacker(u8* a3) { return *(s32*)(a3 + 0x7C); }

// 0x802152B4
extern "C" void RoundNoteAbility(u8* a3, s32 a4, s32 a5, s32 a6) { *(s32*)(a3 + a4 * 0x14 + a5 * 4 + 0x80) = a6; }

// 0x802152CC
extern "C" void RoundNoteEffectEnd(u8* a3, s32 a4, s32 a5, s32 a6) { *(s32*)(a3 + a4 * 0x14 + a5 * 4 + 0xA8) = a6; }

// 0x80216304
extern "C" u8* EffectInit(u8* a3, s32 a4, s32 a5) {
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = a5;
    return a3;
}

// 0x80216360
extern "C" void EffectTick(u8* a3) { *(s32*)(a3 + 4) -= 1; }

// 0x80218AF4
extern "C" void LabOnPartReward(u8* a3, s32 a4) { *(s32*)(a3 + 0x3C) = a4; }

// 0x80218B9C
extern "C" void LabOnMSPReward(u8* a3, s32 a4) { *(s32*)(a3 + 0x44) = a4; }

// 0x80218BA4
extern "C" void LabOnDiscoveryReward(u8* a3, s32 a4, s32 a5) {
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = a5;
}

// 0x8021DA80
extern "C" void PartSetDefect(u8* a3, s32 a4) { *(s32*)(a3 + 4) = a4; }

// 0x8021DA88
extern "C" void PartSetEnhancement(u8* a3, s32 a4) { *(s32*)(a3 + 8) = a4; }

// 0x8021EF68
extern "C" s32 PartGetCurrentHealth(u8* a3) { return *(s32*)(a3 + 0x28); }

// 0x802255F0
extern "C" void SaveRewardCombat(u8* a3) { *(s32*)(a3 + 0x138) = 0; }

// 0x8022565C
extern "C" void SaveSetNextRegion(u8* a3, s32 a4) { *(s32*)(a3 + 0x110) = a4; }

// 0x80225F68
extern "C" void SaveSetVerticalSlice(u8* a3, s32 a4) { a3[0xA24] = (u8)a4; }

// 0x80226C1C
extern "C" void SaveSetQuestDescription(u8* a3, s32 a4) { *(s32*)(a3 + 0x6B4) = a4; }

// 0x80226C34
extern "C" void SaveSetNextQuestLocation(u8* a3, s32 a4) { *(s32*)(a3 + 0x6B8) = a4; }

// 0x8022E170
extern "C" u8* SaveGetCurrentMonster(u8* a3) { return *(u8**)(a3 + 0x114); }

// 0x8022E330
extern "C" void SaveSetJournalEntryIcon(u8* a3, s32 a4, s32 a5) {
    if (a4 < 0) return;
    if (a4 >= 4) return;
    *(s32*)(a3 + a4 * 0x3C + 0x5BC) = a5;
}
