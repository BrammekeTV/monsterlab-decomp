// Round 32 of leaves: more small named script functions (Lightning Tower / Troublescope inventory, collision
// flags, Brain / Reactor / GrowJuice / Stitching minigame objects, constant returns and empty script callbacks).
// script_callbacks.h gives them the C linkage the script tables reference. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* gBattle;

extern u8* lbl_805FB158;

// 0x8003F8DC
s32 GetCombatWinner(void) { return *(s32*)(gBattle + 0xA4C) != *(s32*)(gBattle + 0xA00); }

// 0x800A1998
void SetSawInput(s32 a3) { lbl_805FB158[0xCC8] = a3 != 0; }
