// Exploration script callbacks in 0x800F0FBC - 0x800F1B28 (castle goto, entity movement AI,
// player teleport / junction distance, move direction, activate entity).
#include <string.h>
#include "game/character.h"
#include "game/game.h"

extern "C" {

void  GameFlowSignal(s32 id, s32 arg1, s32 arg2);

s32   WorldGetPhase(void* world);                                        // 0x800D83A8

extern u8    gGame[];       // 0x803B53A0

extern u8* gSaveSystem;  // 0x805FBBE0 (save block pointer)

// Player entity pointer lives at gGame + 0xD614.

// 0x800F0FBC
// Stores the castle location in the save block and signals the game flow by world phase.
void GotoCastleLocation(u32 /*0x4B*/ a0) {
    *(u32*)(*(u8**)((u8*)&gSaveSystem) + 0x104) = a0;
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        GameFlowSignal(0x06B0A31C, 0, 0);
        return;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        GameFlowSignal(0x1D45B14E, 0, 0);
    }
}

}  // extern "C"
