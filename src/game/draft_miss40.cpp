// Misc game functions from the miss40 batch: battle/match request helpers, script-callable
// setters for NIS and tutorial state, entity facing/transform callbacks, and the save banner.
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void*  ChoiceDestroy(void* c, s32 del);                         // 0x8020F394
void   ChoiceInit(u8* c);

// Globals (declared with the type each file loads them as)
extern u8*  gBattle;

extern f32  lbl_805FD1E8;

}

extern "C" {

// 0x800489D4
// Starts the enemy tutorial action: builds a choice record (0x124, 0, 3), stores it in the battle
// tutorial block, sets the enemy action timer from the game data, then destroys the choice.
void SetEnemyTutorialAction(void) {
    u8 choice[0xC];
    u8* tut;
    u8* gdata;
    u8* row;

    ChoiceInit(choice);
    *(s32*)(choice + 0x0) = 0x124;
    *(u8*)(choice + 0x4)  = 0;
    *(s32*)(choice + 0x8) = 3;

    tut = *(u8**)(gBattle + 0xA04);
    *(s32*)(tut + 0x38) = 0x124;
    *(u8*)(tut + 0x3C)  = *(u8*)(choice + 0x4);
    *(s32*)(tut + 0x40) = *(s32*)(choice + 0x8);

    gdata = gGameDb->data;
    row = *(u8**)(gdata + 0x99D0);
    *(f32*)(gBattle + 0xAE0) = *(f32*)(row + 0xDC) - lbl_805FD1E8;
    *(s32*)(gBattle + 0xAE8) = 1;
    *(s32*)(gBattle + 0xAD8) = 1;
    ChoiceDestroy(choice, -1);
}

// 0x801B8658
// Copies the four orientation floats from the script argument block into the entity's
// transform (+0xC..+0x18) and sets the entity's update flags (+0x20).
void SetEntityOrientationCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0xC)  = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x10) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x14) = *(f32*)(src + 0x8);
    *(f32*)(ent + 0x18) = *(f32*)(src + 0xC);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

// 0x801B85B8
// Copies the three position floats from the script argument block into the entity's position
// (+0x0..+0x8) and sets the entity's update flags (+0x20).
void SetEntityPositionCallback(u32 a0, u32 a1, u32 a2) {
    u8* src = (u8*)(uintptr_t)a0;
    u8* ent = *(u8**)((u8*)(uintptr_t)a1 + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(src + 0x0);
    *(f32*)(ent + 0x4) = *(f32*)(src + 0x4);
    *(f32*)(ent + 0x8) = *(f32*)(src + 0x8);
    *(u32*)(ent + 0x20) |= 0x1000C000u;
}

}  // extern "C"
