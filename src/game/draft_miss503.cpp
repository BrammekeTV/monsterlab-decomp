// Small functions from the miss503 draft batch (hand-verified against the asm).
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8* EffectHandlePool_FreeAll(u8* arg0);
void    FrameFx_RequestStopAll(u8* p);
void    SessionBegin(void* session);

extern u8 gGame[];
extern u8 gWorldState[];

extern "C++" u8 gFlag805FB948;
extern u8 gScriptCtx[];
extern u8 gEffectHandlePool[];
extern u8 gFrameFx[];

}

extern "C" {

// 0x800084B8
// Clears the camera rotate flag, resets two effect objects and starts the session (or copies the world value).
void fn_800084B8(void) {
    *(s32*)(gGame + 0x5C4) = *(s32*)(gGame + 0x5C4) & ~0x2;
    ForceCameraRotateMode(0);
    EffectHandlePool_FreeAll(gEffectHandlePool);
    FrameFx_RequestStopAll(gFrameFx);
    if (gFlag805FB948 != 0) {
        u8* world = *(u8**)gWorldState;
        s32 v = *(s32*)(world + 0x8);
        u8* dst = *(u8**)(gScriptCtx + 0x8);
        *(s32*)(dst + 0x2C0) = v;
        return;
    }
    SessionBegin(gGame + 0x5C8);
}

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
