// Round 24 of leaves: small named accessors and setters (script flags, catch minigame, conversation, path, world,
// welding, book slider layouts). The globals keep their lbl_ names.
#include "types.h"

extern "C" void UIEngine_LoadUIScreenSet(s32, u32);
extern "C" void app_PlayMusic(u32, f32);
extern "C" void CombatOMatic_ModItemStep(u8*, s32);
extern "C" s32  PartGetCurrentHealth(u8*);
extern "C" s32  PartGetMaxHealth(u8*);
extern "C" void UIText_SetString_TextID(u32, u32);
extern "C" void SliderReadTopAndBottom(u8*, u32, u32);
extern "C" void WeldingGun_DecreaseHeat(u8*);
extern "C" void WeldingGun_UpdateShake(u8*);
extern "C" void WeldingGun_ResetShakeCount(u8*);
extern "C" void WeldingGun_ResetOverheat(u8*);
extern "C" void WeldLightingSetWeldPreset(u8*);
extern "C" void WeldLightingSetBrokenGunPreset(u8*);
extern "C" void WeldLightingStop(u8*);
extern u8* lbl_805FAF78;
extern u8 lbl_80355658[];
extern u8 lbl_805FAF98;
extern s32 lbl_805FAF9C;
extern s32 lbl_805FAFA0;
extern f32 lbl_805FC8F4;
extern u8* lbl_805FAFC0;
extern f32 lbl_805FCAAC;
extern s32 lbl_805FAFD8;
extern u8* lbl_805FAFE8;
extern u8 lbl_805FB099;
extern s32 gSelectedPart;
extern u8 lbl_805FB0D4[];
extern void* lbl_805FB0DC;
extern u8 lbl_805FB0E3;
extern u8 lbl_805FB0E4;
extern u8 lbl_805F8740[];
extern u8 lbl_805F8744[];
extern u8* gGameDb;
extern u8 lbl_803C2A20[];
extern s32 lbl_805FB218;
extern s32 lbl_805F8F20;
extern u8 lbl_805FB290;
extern u8 lbl_805FB291;
extern void* gScreenSets;
extern u8 lbl_805FB41C;
extern s32 lbl_805F90D8;

// Script object flags.
// 0x8000B8A0
extern "C" u32 ScriptIsPaused(u8* a3) { return (*(u32*)(a3 + 0x148) >> 5) & 1; }

// 0x8000B8AC
extern "C" u32 ScriptIsStopped(u8* a3) { return (*(u32*)(a3 + 0x148) >> 6) & 1; }

// Challenge and catch minigame.
// 0x8001E020
extern "C" u8* LightningTowerGetMonster(void) { return lbl_805FAF78 ? lbl_805FAF78 + 0x940 : 0; }

// 0x80020068
extern "C" f32 RemoteInputShake(u8* a3) { return *(f32*)(a3 + 0xC); }

// 0x800202FC
extern "C" void InputStage_Init(u8* a3) { *(void**)(a3 + 0x4C) = lbl_80355658; }

// 0x80021550
extern "C" u8* RemoteInputGet(u8* a3, s32 a4) {
    if (a4 == 0x22) return a3;
    return a3 + *(s32*)(a3 + a4 * 4 + 0x1E60) * 0x48 + 0x240;
}

// 0x80021DAC
extern "C" s32 ChallengeTakeCountdownFlag(void) {
    if (lbl_805FAF98 == 0) return 0;
    lbl_805FAF98 = 0;
    return 1;
}

// 0x80022D10
extern "C" void ChallengeLoadUI(void) { UIEngine_LoadUIScreenSet(2, lbl_805FAF9C); }

// 0x80022D1C
extern "C" void ChallengePlayMusic(void) {
    if (lbl_805FAFA0 == 0) return;
    app_PlayMusic(lbl_805FAFA0, lbl_805FC8F4);
}

// 0x8002931C
extern "C" void ResetCounter(void) {
    *(s32*)(lbl_805FAFC0 + 0xF0) = 0;
    *(s32*)(lbl_805FAFC0 + 0xEC) = 0;
}

// 0x8002AA64
extern "C" void BugCatchTarget_SetCaught(u8* a3, u8* a4) {
    *(s32*)(a3 + 0x18) = 7;
    if (a4 != 0) {
        *(f32*)(a3 + 0x10) = *(f32*)(a4 + 0x10);
        return;
    }
    *(f32*)(a3 + 0x10) = lbl_805FCAAC;
}

// 0x8002D538
extern "C" u32 MachineIsOn(void) { return lbl_805FAFD8 != 0; }

// 0x80030348
extern "C" void CatchObject_SetLane(u8* a3, u8* a4) {
    u8* n = *(u8**)(a4 + 0xC);
    if (n == 0) {
        *(u8**)(a4 + 0xC) = a3;
        *(u8**)(a3 + 8) = a4;
        return;
    }
    *(u8**)(a3 + 0xC) = n;
    *(u8**)(n + 8) = a3;
    *(u8**)(a4 + 0xC) = a3;
    *(u8**)(a3 + 8) = a4;
}

// 0x80030A98
extern "C" void CatchObject_Release(u8* a3, s32 a4) { *(s32*)(a3 + 0x38) = a4; }

// 0x800320A4
extern "C" s32 CheckResult(void) { return *(s32*)(*(u8**)(lbl_805FAFE8 + 0xCC) + 0x48); }

// Combat HUD.
// 0x80043CE8
extern "C" void CombatOMatic_ModItemPrev(u8* a3) { CombatOMatic_ModItemStep(a3, 1); }  // lint:ok CombatOMatic_ModItemStep is fn_80043D84 in the asm

// 0x80044078
extern "C" u32 CombatOMatic_NumberItemNext(u8* a3) {
    u8* o = *(u8**)(a3 + 0xD4);
    s32 n = *(s32*)(o + 4) + 1;
    if (n < 0x11) {
        *(s32*)(o + 4) = n;
        return n;
    }
    *(s32*)(o + 4) = 0;
    return 0;
}

// 0x80046F54
extern "C" u8 CombatHud_ChoiceMade(void) { return lbl_805FB099; }

// 0x8004935C
extern "C" s32 CombatHud_GetSelectedPart(void) { return gSelectedPart; }

// Character.
// 0x8004CED8
extern "C" u8* GetGestureDetector(u8* a3, s32 a4) { return *(u8**)(a3 + a4 * 4 + 0xC64); }

// 0x8004E2A4
extern "C" s32 CharacterGetPartHealth(u8* a3, s32 a4) {
    u8* part = *(u8**)(a3 + a4 * 4 + 0x89C);
    if (part == 0) return 0;
    return PartGetCurrentHealth(part);
}

// 0x8004E2C4
extern "C" s32 CharacterGetPartMaxHealth(u8* a3, s32 a4) {
    u8* part = *(u8**)(a3 + a4 * 4 + 0x89C);
    if (part == 0) return 0;
    return PartGetMaxHealth(part);
}

// 0x800533C8
extern "C" void CharacterSetMoved(u8* a3) {
    u8* o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x8000;
    o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x10000000;
}

// 0x800533EC
extern "C" void CharacterSetRotated(u8* a3) {
    u8* o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x4000;
    o = *(u8**)(a3 + 4);
    *(u32*)(o + 0x20) |= 0x10000000;
}

// 0x800584C8
extern "C" void CharacterSetFallTimer(u8* a3, f32 f1) { *(f32*)(a3 + 0x7D8) = f1; }

// Conversation.
// 0x800508D8
extern "C" void SetPlayerLineID(s32 a3) {
    *(s32*)lbl_805FB0D4 = a3;
    UIText_SetString_TextID(0xF8F01FECu, a3);
}

// 0x80050F08
extern "C" void ConversationSetEntity(void* a3) {
    if (lbl_805FB0DC == a3) return;
    lbl_805FB0DC = a3;
}

// 0x80050F1C
extern "C" s32 GetTalkingToCharacterEntity(void) { return (s32)lbl_805FB0DC; }

// 0x8005191C
extern "C" u8 IsConversationPopupVisible(void) { return lbl_805FB0E3; }

// 0x80051EB8
extern "C" void SetConversationReady(s32 a3) { lbl_805FB0E4 = a3 != 0; }

// 0x80051EEC
extern "C" u8* TextVar_Newline(void) { return lbl_805F8740; }

// 0x80051EF4
extern "C" u8* TextVar_CarriageReturn(void) { return lbl_805F8744; }

// 0x80052384
extern "C" void GameDbRestorePointer(void) { gGameDb = *(u8**)(lbl_803C2A20 + 0xDC8); }

// Math.
// 0x800545EC
extern "C" f64 QuatConjugate(u8* a3, u8* a4) {
    f32 x = *(f32*)a4, z = *(f32*)(a4 + 8), y = *(f32*)(a4 + 4), w = *(f32*)(a4 + 12);
    f64 nx = -x, nz = -z, ny = -y;
    *(f32*)a3 = (f32)nx;
    *(f32*)(a3 + 4) = (f32)ny;
    *(f32*)(a3 + 8) = (f32)nz;
    *(f32*)(a3 + 12) = w;
    return nz;
}

// 0x80055D64
extern "C" void RayQuerySetStart(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x3C) = *(f32*)a4;
    *(f32*)(a3 + 0x40) = *(f32*)(a4 + 4);
    *(f32*)(a3 + 0x44) = *(f32*)(a4 + 8);
}

// Welding.
// 0x80077BC0
extern "C" void WeldingGunHeatDecrease(u8* a3) { WeldingGun_DecreaseHeat(*(u8**)(a3 + 0x10)); }

// 0x80077C48
extern "C" s32 WeldingOverDangerZone(void) { return 0; }

// 0x80077CC8
extern "C" void WeldingUpdateShake(u8* a3) { WeldingGun_UpdateShake(*(u8**)(a3 + 0x10)); }

// 0x80077CD0
extern "C" void WeldingResetShakeCount(u8* a3) { WeldingGun_ResetShakeCount(*(u8**)(a3 + 0x10)); }

// 0x80077CDC
extern "C" void WeldingResetOverheatCounter(u8* a3) { WeldingGun_ResetOverheat(*(u8**)(a3 + 0x10)); }

// 0x80077CE4
extern "C" void StartWeldLightingEffect(u8* a3) { WeldLightingSetWeldPreset(*(u8**)(a3 + 0x10)); }

// 0x80077CEC
extern "C" void StartBrokenGunLightingEffect(u8* a3) { WeldLightingSetBrokenGunPreset(*(u8**)(a3 + 0x10)); }

// 0x80077CF4
extern "C" void StopWeldLightingEffect(u8* a3) { WeldLightingStop(*(u8**)(a3 + 0x10)); }

// Path.
// 0x800D56E0
extern "C" u32 PathAtWaypoint(u8* a3) { return *(s32*)(*(u8**)a3 + 0x14) != 0; }

// 0x800D56F8
extern "C" s32 PathGetNodeId(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)n;
}

// 0x800D5718
extern "C" u8* PathGetPosition(u8* a3) { return *(u8**)a3 + 0x18; }

// 0x800D581C
extern "C" s32 PathGetNodeText(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0xA0);
}

// 0x800D5924
extern "C" s32 PathIsAtJunction(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 1;
    return n[0x9C];
}

// 0x800D5944
extern "C" s32 PathGetNodeType(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 1;
    return *(s32*)(n + 0x40);
}

// 0x800D5964
extern "C" s32 PathIsInConversation(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0x98);
}

// 0x800D5984
extern "C" s32 PathGetChallengeId(u8* a3) {
    u8* n = *(u8**)(*(u8**)a3 + 0x14);
    if (n == 0) return 0;
    return *(s32*)(n + 0x94);
}

// 0x800D5DA4
extern "C" void PathSetPaused(u8* a3, s32 a4) { *(s32*)(*(u8**)a3 + 8) = a4 != 0 ? 2 : 0; }

// 0x800D5DCC
extern "C" u32 PathIsPaused(u8* a3) { return *(s32*)(*(u8**)a3 + 8) == 2; }

// 0x800D6A18
extern "C" void PathSetSpeed(u8* a3, f32 f1) { **(f32**)a3 = f1; }

// World.
// 0x800D83A8
extern "C" s32 WorldGetPhase(u8* a3) { return *(s32*)(a3 + 0x28); }

// 0x800D8854
extern "C" void WorldSetFocus(u8* a3, s32 a4) { *(s32*)(a3 + 0x34) = a4; }

// Lab books and alerts.
// 0x801091B4
extern "C" void ScreenSetsLoadCsv(const char*) { lbl_805FB218 = *(s32*)(lbl_803C2A20 + 0xDC0); }

// 0x80119C58
extern "C" s32 IngredientSelection_End(void) {
    lbl_805F8F20 = -1;
    lbl_805FB290 = 0;
    return -1;
}

// 0x8011A034
extern "C" u32 IngredientSelection_IsErrorTransition(void) { return lbl_805FB291; }

// 0x801195F0
extern "C" void IngredientsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x14AC, a4, a5); }  // lint:ok SliderReadTopAndBottom is fn_80116D40 in the asm

// 0x8011BA6C
extern "C" void PartsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x2CB4, a4, a5); }  // lint:ok SliderReadTopAndBottom is fn_80116D40 in the asm

// 0x8011D028
extern "C" void BadgesBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x1318, a4, a5); }  // lint:ok SliderReadTopAndBottom is fn_80116D40 in the asm

// 0x8011E9A8
extern "C" void StatisticsBook_ReadSliderLayout(u8* a3, u32 a4, u32 a5) { SliderReadTopAndBottom(a3 + 0x24, a4, a5); }  // lint:ok SliderReadTopAndBottom is fn_80116D40 in the asm

// 0x8011EFE0
extern "C" u32 QuestLogBook_HasSubQuest(u8* a3, s32 a4) { return *(s32*)(a3 + 0x2C) > a4; }

// 0x8013F38C
extern "C" void* AlertGetScreenSets(void) { return gScreenSets; }

// 0x801409FC
extern "C" u32 MatchupIsActive(void) { return lbl_805FB41C; }

// 0x80140B58
extern "C" s32 AlertGetLastError(void) { return lbl_805F90D8; }
