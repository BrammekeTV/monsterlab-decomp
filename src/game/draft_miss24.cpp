#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

extern "C" {

void    ControlFlow_SetActive(s32 a);
void    GameFlow_RequestLevelChange(u8* p, s32 a, s32 b);                // 0x8000B7A8 (args from asm: gScriptCtx, 0x43, 0)

extern u8         gScriptCtx[];

}

extern "C" {

// 0x8000C7C8
void GameFlowSetControlFlowActive(void) {
    ControlFlow_SetActive(1);
}

// 0x8000CE0C
void GameFlowQuitGame(void) {
    GameFlow_RequestLevelChange(gScriptCtx, 0x43, 0);
}

}  // extern "C"
