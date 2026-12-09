#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Dtor used by the 0x988-byte save slot array (SaveSnapshot_Delete is declared with a u8* return in another file).

extern "C" {

s32 SaveCurrentScoreSlot(u8* s);                 // 0x802255FC

// 0x801DB494
// Empty function body: returns its first argument unchanged (blr).
s32 Return(s32 a0) {
    return a0;
}

}  // extern "C"
