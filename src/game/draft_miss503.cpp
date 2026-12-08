// Small functions from the miss503 draft batch (hand-verified against the asm).
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Virtual slot call shapes used below (the slot reads the vtable stored at the object's +0 or +0x138).
typedef s32 (*VFnS32)(u8*);

extern "C" {

u8* EffectHandlePool_FreeAll(u8* arg0);
void    FrameFx_RequestStopAll(u8* p);
void    SessionBegin(void* session);

BOOL    PropIncrementState(void* prop);

u8*     fn_8006FBDC(void);
u8*     TrackPieceGroups_PickFree(u8** obj, s32 kind);

extern u8 gGame[];
extern u8 gWorldState[];

extern "C++" u8 gFlag805FB948;
extern u8 gScriptCtx[];
extern u8 gEffectHandlePool[];
extern u8 gFrameFx[];

extern f32 lbl_805FDE40;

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

// 0x8006BA90
// Calls the object's virtual check; if it fails, up to 10 times advances the prop state while it is not busy.
void fn_8006BA90(u8* arg0) {
    s32 n = 10;
    if ((*(VFnS32*)(*(u8**)arg0 + 0x4C))(arg0) == 0) {
        if (!(*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 3)) {
            return;
        }
        for (;;) {
            if (*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x20) {
                break;
            }
            if (PropIncrementState(arg0) == 0) {
                break;
            }
            n -= 1;
            if (n == 0) {
                break;
            }
        }
    }
}

// 0x8009F66C
// Picks the next state for the record: state 0 when the target flag is set or the timer is positive, else 2.
void fn_8009F66C(u8* arg0) {
    if (fn_8006FBDC() == NULL) {
        s32 k = *(s32*)(arg0 + 0x14);
        *(s32*)(arg0 + 0x14) = k + 1;
        TrackPieceGroups_PickFree((u8**)arg0, 0);
        return;
    }
    if (*(f32*)(fn_8006FBDC() + 0xCD0) > lbl_805FDE40) {
        s32 k2 = *(s32*)(arg0 + 0x14);
        *(s32*)(arg0 + 0x14) = k2 + 1;
        TrackPieceGroups_PickFree((u8**)arg0, 0);
        return;
    }
    TrackPieceGroups_PickFree((u8**)arg0, 2);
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
