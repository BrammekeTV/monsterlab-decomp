// Save-file helpers, script signature table, screen-set draw, save event queue and the
// saved-game memory card callback. Verified against the asm (tools/dump.sh).
#include <stdint.h>
#include <string.h>

#include "revolution.h"
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern u8 gScriptSigs[];          // script signature table, 0x34 bytes per entry

extern "C" {

void   ScriptSigFinalize(u8* sig);                    // 0x801DC658

}

extern "C" {

// 0x801DC7D4
// Fills one entry of the script signature table (0x34 bytes, indexed by id) and finalizes it.
// Ignores ids >= 0x211 and argc > 8.
void ScriptSigDefine(u32 id, u32 ret, u32 argc, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4,
                     u32 a5, u32 a6, u32 a7) {
    if (id >= 0x211) return;
    if (argc > 8) return;
    u8* sig = gScriptSigs + id * 0x34;
    *(u32*)(sig + 0x0) = id;
    *(u32*)(sig + 0x4) = ret;
    *(u32*)(sig + 0x8) = argc;
    *(s32*)(sig + 0xC) = -1;
    *(u32*)(sig + 0x14) = a0;
    *(u32*)(sig + 0x18) = a1;
    *(u32*)(sig + 0x1C) = a2;
    *(u32*)(sig + 0x20) = a3;
    *(u32*)(sig + 0x24) = a4;
    *(u32*)(sig + 0x28) = a5;
    *(u32*)(sig + 0x2C) = a6;
    *(u32*)(sig + 0x30) = a7;
    ScriptSigFinalize(sig);
}

}  // extern "C"
