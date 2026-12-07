// Round 31 of leaves: small named getters and setters called from scripts (Lightning Tower and Troublescope cells,
// character physics tuning, Brain minigame objects, Brazier, HUD flags and a few constant returns). They keep the
// C++ linkage and parameter types of their script declarations. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* lbl_805FAF78;
extern u8* gTroublescopeState;
extern s32 gTroublescopePartDef;
extern s32 gTroublescopeSlot;
extern s32 gTroublescopePartImage;
extern u8 lbl_805FB098;
extern u8 lbl_805FB0A8;
extern u8 lbl_805FB0AA;
extern s32 lbl_805FB0E8;
extern f32 lbl_805FD318;
extern f32 lbl_805FD300;
extern s32 gExperimentSoundCount;
extern u8 lbl_805FB131;
extern s32 lbl_805FB1A8;

// Lightning Tower.
// 0x8001BF78
s32 LT_GetShowingPartsInformation(void) {
    if (lbl_805FAF78 == 0) return 0;
    if (lbl_805FAF78[0xC19] == 0) return 0;
    return 1;
}

// 0x8001BFA0
void LT_TogglePartsMonsterInformation(void) {
    u8* t = lbl_805FAF78;
    if (t == 0) return;
    t[0xC19] = t[0xC19] == 0;
}

// 0x8001C3B0
u32 LT_GetMarkedBodyPart(void) {
    if (lbl_805FAF78 == 0) return (u32)-1;
    return *(s32*)(lbl_805FAF78 + 0xA84);
}

// 0x8001C4D0
s32 LT_IsHoveringOverEnhancementDefect(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xA7C);
}

// 0x8001C4EC
void LT_SetHoveringOverEnhancementDefect(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    *(s32*)(lbl_805FAF78 + 0xA7C) = a3;
}

// 0x8001E3D0
void LightningTowerSetSelectingMonster(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    *(s32*)(lbl_805FAF78 + 0xAE0) = a3;
}

// 0x8001E3E4
s32 LightningTowerGetSelectingMonster(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xAE0);
}

// 0x8001E400
void LightningTowerSetSelectingPart(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    *(s32*)(lbl_805FAF78 + 0xADC) = a3;
}

// 0x8001E414
s32 LighthingTowerGetSelectingPart(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xADC);
}

// 0x8001E430
s32 LightningTowerGetOnOperatingTable(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xAE4);
}

// 0x8001E6F0
void SetNameScreen(u32 a3) {
    if (lbl_805FAF78 == 0) return;
    lbl_805FAF78[0xBFC] = (u8)a3;
}

// 0x8001EDE4
void SetMonsterSelected(s32 a3) {
    if (lbl_805FAF78 == 0) return;
    if ((u32)a3 > 1u) return;
    *(s32*)(lbl_805FAF78 + 0xC00) = a3;
}

// 0x8001EE00
s32 GetMonsterSelected(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xC00);
}

// 0x8001EE1C
u32 IsPartLoaded(void) { return lbl_805FAF78[0xA8C]; }

// Troublescope.
// 0x8001F80C
s32 Troublescope_GetCreatureLoaded(void) {
    if (gTroublescopeState == 0) return 0;
    return *(s32*)(gTroublescopeState + 0x1C);
}

// 0x8001F850
BOOL Troublescope_GetInventoryPosString(void) {
    if (gTroublescopeState == 0) return 0;
    return (BOOL)(s32)(gTroublescopeState + 0x34);
}

// 0x8001FB78
s32 Troublescope_GetPartID(void) { return gTroublescopePartDef; }

// 0x8001FB80
s32 Troublescope_GetPartInventoryPos(void) { return gTroublescopeSlot; }

// 0x8001FC68
BOOL Troublescope_GetPartImage(void) { return gTroublescopePartImage; }

// 0x8001FC7C
u32 Troublescope_IsMonsterLoaded(void) { return *(s32*)(gTroublescopeState + 0x1C); }

// HUD, conversation and experiment flags.
// 0x80046B9C
u32 isPartLocked(void) { return lbl_805FB098; }

// 0x80048A80
void SupressHUD(void) { lbl_805FB0A8 = 1; }

// 0x80048AAC
void SetInTargetedPartTutorial(void) { lbl_805FB0AA = 1; }

// 0x8004FE38
u32 CreateEntityPartCallback(u32 a3, u32 a4) { return 0; }

// 0x80051650
void SetNPCDefaultAnimation(u32 a3) { lbl_805FB0E8 = a3; }

// 0x80070F40
void ClearExperimentSounds(void) { gExperimentSoundCount = 0; }

// 0x80074D68
void minigame_gameflow_control_pause_transition(void) { lbl_805FB131 = 1; }

// 0x800DD1E4
void ForceCameraRotateMode(u32 a3) { lbl_805FB1A8 = a3; }

// Character physics tuning.
// 0x8005C3F0
void SetGroundFriction(u32 a3, f32 f1) { *(f32*)(a3 + 0x860) = f1; }

// 0x8005C3F8
void SetGroundFrictionToDefault(u32 a3) { *(f32*)(a3 + 0x860) = lbl_805FD318; }

// 0x8005C404
void SetAirFriction(u32 a3, f32 f1) { *(f32*)(a3 + 0x85C) = f1; }

// 0x8005C40C
void SetAirFrictionToDefault(u32 a3) { *(f32*)(a3 + 0x85C) = lbl_805FD300; }

// 0x8005C64C
void SetMinimumKnockbackVel(u32 a3, f32 f1) { *(f32*)(a3 + 0x62C) = f1; }

// 0x8005C654
void SetMinimumDamage(u32 a3, f32 f1) { *(f32*)(a3 + 0x630) = f1; }

// 0x8005C65C
void SetMinimumHitstun(u32 a3, s32 a4) { *(s32*)(a3 + 0x634) = a4; }

// 0x8005C478
s32 ChooseFlailingLand(u32 a3, s32 a4) { return 0; }

// Brain minigame objects.
// 0x8008246C
s32 BrainChunkGetHitType(u32 a3) { return *(s32*)(a3 + 0x2B8); }

// 0x8008363C
u32 BrainChunkBounceWasLeft(u32 a3) { return *(u8*)(a3 + 0x2BC); }

// 0x80083644
u32 BrainChunkSplatOnWall(u32 a3) { return *(u8*)(a3 + 0x2BD); }

// 0x8008364C
u32 BrainChunkIsOfType(u32 a3, u32 a4) { return *(u32*)(a3 + 0x264) == a4; }

// 0x800837F4
void BrainTargetSetStateTime(u32 a3, f32 f1) { *(f32*)(a3 + 0x268) = f1; }

// 0x8008380C
void BrainTargetSetWaiting(u32 a3, u32 a4) { *(u8*)(a3 + 0x270) = a4 != 0; }

// 0x80083820
u32 BrainTargetGetReceivedChunk(u32 a3) { return *(u32*)(a3 + 0x280); }

// 0x80083828
void BrainTargetSetReceivedChunk(void* a3, void* a4) { *(void**)((u8*)a3 + 0x280) = a4; }

// 0x80084D04
void BrainHeadSetEating(u32 a3, u32 a4) { *(u8*)(a3 + 0x284) = a4 != 0; }

// 0x80084D2C
u32 BrainHeadFreebieIsNext(u32 a3) { return *(u8*)(a3 + 0x285); }

// 0x80084D34
u32 BrainHeadMovingSideways(u32 a3) { return *(u8*)(a3 + 0x28C); }

// 0x80084E6C
u32 BrainHeadIsEating(u32 a3) { return *(u8*)(a3 + 0x284); }

// 0x80086758
s32 BrainPowerUpGetNextPowerUpType(u32 a3) { return *(s32*)(a3 + 0x284); }

// 0x80086834
void BrainHandSetHeldChunk(void* a3, void* a4) {
    *(void**)((u8*)a3 + 0x264) = a4;
    *(s32*)((u8*)a3 + 0x268) = -1;
}

// Brazier minigame.
// 0x8008C9CC
void BrazierWandSetIdle(void* a3) { *(s32*)((u8*)a3 + 0x264) = 0; }

// 0x8008E8B8
void BrazierSymbolDestroyed(void* a3) { *(s32*)((u8*)a3 + 0x264) = 7; }

// 0x8008EC30
void BrazierSymbolSetSymbolOccupied(void* a3) { *(s32*)((u8*)a3 + 0x264) = 2; }

// 0x8008ED10
s32 BrazierSymbolIsThrowTrailAttached(void* a3) { return *((u8*)a3 + 0x310); }

// Platform tests.
// 0x800E75E0
s32 IsPS2(void) { return 0; }

// 0x800E7660
s32 IsCoopGame(void) { return 0; }
