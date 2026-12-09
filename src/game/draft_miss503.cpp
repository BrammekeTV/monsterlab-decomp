// Small functions from the miss503 draft batch (hand-verified against the asm).
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

extern "C" {

// 0x800D7F24
// Resets the record: the two ids to -1, the pointer at +0x44 to NULL and the other fields to zero.
void fn_800D7F24(u8* arg0) {
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x3C) = -1;
    *(s32*)(arg0 + 0x40) = -1;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x38) = 0;
}

}  // extern "C"
