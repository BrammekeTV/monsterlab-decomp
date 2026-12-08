// Part action script callbacks (PartAction1/2 GetCost/GetValue/GetIsTarget), part-slot highlight
// update, entity/camera helpers, nunchuk input, heap memalign and the multiplayer init, verified
// against the asm (0x8001D4FC - 0x801EF6E8).
#include <math.h>

#include "types.h"
#include "game/part.h"
#include "game/character.h"

extern "C" {
#include "game/script_callbacks.h"

}

extern "C" {

u32    PadGetHeld(s32 chan);                                          // 0x801B9B98

void   StickRead(s32 channel, f32* x, f32* y);                        // 0x80147704

extern u8      gScriptCtx[];         // 0x803C4298 (+4: camera object, +0x38 controller)

}

extern "C" {

// 0x80122BD8
// Polls one nunchuk (pad index at +0x18, valid 0..3): +0/+4/+8 = normalized stick direction,
// +0xC = stick magnitude clamped to 1, +0x10 = button bits (previous in +0x14).
void NunchukUpdate(void* nunchuk) {
    u8* n = (u8*)nunchuk;
    f32 sx;
    f32 sy;
    f32 len;
    f32 len2;
    f32 inv;
    f32 d[3];
    s32 pad = *(s32*)(n + 0x18);

    if (pad >= 0 && pad < 4) {
        *(f32*)(n + 0x0) = 0.0f;
        *(f32*)(n + 0x4) = 0.0f;
        *(f32*)(n + 0x8) = 0.0f;
        *(f32*)(n + 0xC) = 0.0f;
        *(s32*)(n + 0x14) = *(s32*)(n + 0x10);
        *(s32*)(n + 0x10) = 0;
        StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &sx, &sy);
        *(f32*)(n + 0x0) = sx;
        if (sx != sx) {
            *(f32*)(n + 0x0) = 0.0f;
        }
        *(f32*)(n + 0x4) = sy;
        if (sy != sy) {
            *(f32*)(n + 0x4) = 0.0f;
        }
        len2 = (*(f32*)(n + 0x8) * *(f32*)(n + 0x8)) +
               ((*(f32*)(n + 0x0) * *(f32*)(n + 0x0)) + (*(f32*)(n + 0x4) * *(f32*)(n + 0x4)));
        len = 0.0f;
        if (len2 == 0.0f) {
            d[2] = 0.0f;
            d[1] = 0.0f;
            d[0] = 0.0f;
        } else {
            len = sqrtf(len2);
            inv = 1.0f / len;
            d[0] = *(f32*)(n + 0x0) * inv;
            d[1] = *(f32*)(n + 0x4) * inv;
            d[2] = *(f32*)(n + 0x8) * inv;
        }
        *(f32*)(n + 0x0) = d[0];
        *(f32*)(n + 0x4) = d[1];
        *(f32*)(n + 0x8) = d[2];
        if (len >= 1.0f) {
            len = 1.0f;
        }
        *(f32*)(n + 0xC) = len;
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x40) {
            *(s32*)(n + 0x10) |= 1;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x100) {
            *(s32*)(n + 0x10) |= 2;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x200) {
            *(s32*)(n + 0x10) |= 4;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x80) {
            *(s32*)(n + 0x10) |= 8;
        }
        if (PadGetHeld(*(s32*)(n + 0x18)) & 0x20) {
            *(s32*)(n + 0x10) |= 0x10;
        }
    }
}

}  // extern "C"
