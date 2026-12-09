// Round 31 of leaves: small named getters and setters called from scripts (Lightning Tower and Troublescope cells,
// character physics tuning, Brain minigame objects, Brazier, HUD flags and a few constant returns). They keep the
// C++ linkage and parameter types of their script declarations. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8 lbl_805FB098;
extern u8 lbl_805FB0A8;
extern u8 lbl_805FB0AA;

extern s32 lbl_805FB1A8;

// HUD, conversation and experiment flags.
// 0x80046B9C
u32 isPartLocked(void) { return lbl_805FB098; }

// 0x80048A80
void SupressHUD(void) { lbl_805FB0A8 = 1; }

// 0x80048AAC
void SetInTargetedPartTutorial(void) { lbl_805FB0AA = 1; }

// 0x8004FE38
u32 CreateEntityPartCallback(u32 a3, u32 a4) { return 0; }

// 0x800DD1E4
void ForceCameraRotateMode(u32 a3) { lbl_805FB1A8 = a3; }
