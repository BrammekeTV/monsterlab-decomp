// Matchup screen helpers, game-flow quit/cleanup, and small lookups in 0x8001xxxx-0x801Exxxx.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"

extern "C" s32  gQuitToMainMenuRequested;               // 0x805FAE8C (quit-to-menu flag)

extern "C" {
#include "game/script_callbacks.h"

}

extern "C" {

// 0x8000CDE8
// Flags that the game should quit to the main menu.
void GameFlowQuitToMainMenu(void) {
    gQuitToMainMenuRequested = 1;
}

// 0x801DDD64
// Returns the state ID stored at +4 of the state entry for the current index (0 if none).
// The entry table is reached through two pointer loads from the script context.
u32 GetCurrentStateID(ScriptCtx* a0) {
    u8* ctx = (u8*)a0;
    u8* entry = NULL;

    if (ctx != NULL) {
        s32 idx = *(s32*)(ctx + 0x4);
        if (idx > -1) {
            u8* table = *(u8**)(*(u8**)ctx);
            entry = table + idx * 0x30;
        }
        if (entry != NULL) {
            return *(u32*)(entry + 0x4);
        }
        return 0U;
    }
    return 0U;
}

}  // extern "C"
