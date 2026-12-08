// Round 32 of leaves: more small named script functions (Lightning Tower / Troublescope inventory, collision
// flags, Brain / Reactor / GrowJuice / Stitching minigame objects, constant returns and empty script callbacks).
// script_callbacks.h gives them the C linkage the script tables reference. The globals keep their lbl_ names.
#include "types.h"
#include "game/script_callbacks.h"

extern u8* gBattle;
extern u8 gWorldState[];

extern u8* lbl_805FB158;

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

// Brain minigame.
// 0x800837A8
void BrainTargetWait(u32 a3) { *(f32*)(a3 + 0x268) = *(f32*)(a3 + 0x268) + *(f32*)(gWorldState + 12); }

// 0x800A1998
void SetSawInput(s32 a3) { lbl_805FB158[0xCC8] = a3 != 0; }
