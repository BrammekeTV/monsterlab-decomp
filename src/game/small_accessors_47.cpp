// Round 31 of leaves: small named getters and setters called from scripts (Lightning Tower and Troublescope cells,
// character physics tuning, Brain minigame objects, Brazier, HUD flags and a few constant returns). They keep the
// C++ linkage and parameter types of their script declarations. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* lbl_805FAF78;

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

// 0x8001E414
s32 LighthingTowerGetSelectingPart(void) {
    if (lbl_805FAF78 == 0) return 0;
    return *(s32*)(lbl_805FAF78 + 0xADC);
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

// 0x8001FC68
BOOL Troublescope_GetPartImage(void) { return gTroublescopePartImage; }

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

// Platform tests.
// 0x800E75E0
s32 IsPS2(void) { return 0; }

// 0x800E7660
s32 IsCoopGame(void) { return 0; }
