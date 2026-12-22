// Hook called at the end of a level's start-up (GameSession_Start).
// Original: 0x801EB6E0 - 0x801EB704 (part of auto_03_801E73E4_text.s)
#include "types.h"

u8    gLevelStartHookFlag;       ORIG(0x805FB8F0)   // cleared here; no other code in the game reads or writes it
void* gLevelStartHook;       ORIG(0x805FB8F4)   // optional callback; nothing in the retail game sets it
void* gLevelStartHookArg[2];    ORIG(0x805FB8F8)   // its argument (the symbol is 8 bytes)

// 0x801EB6E0
// Clears the flag and, if a callback is registered, calls it with its argument (a tail call in
// the original, so the callback's result would be this function's).
extern "C" void LevelStartHook_Run(void) {
    gLevelStartHookFlag = 0;
    if (gLevelStartHook != NULL) ((void (*)(void*))gLevelStartHook)(gLevelStartHookArg[0]);
}
