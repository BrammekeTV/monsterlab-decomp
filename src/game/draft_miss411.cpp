// Effect-slot vertex fades (0x801630F0, 0x80163514) and per-slot state handlers (timer / ramp
// up / hold / ramp down) around 0x80163A4C..0x8016891C.
#include "types.h"

extern "C" {

void fn_80156CDC(s32 idx, s32 flag, void* c, u32** out);        // 0x80156CDC
void fn_80156F3C(s32 idx);                                      // 0x80156F3C (empty)

}

extern "C" {

// 0x80163514
// Fills a 576-word color buffer with white at alpha fade*level and scales 144 float pairs of a
// second buffer by the slot scale, then marks slot idx-1 used.
void fn_80163514(u8* arg0, u8* arg1) {
    f32 fade = *(f32*)(arg1 + 0x14);
    if (fade > 0.0f) {
        s32 idx = *(s32*)(arg1 + 0x10) - 1;
        u32* colors = NULL;
        u8* fl = NULL;
        u8* slot = arg0 + idx * 4;
        u32 color = 0xFFFFFFu | ((u32)(s32)(255.0f * (fade * *(f32*)(arg1 + 0xC))) << 24);
        s32 i, j;
        s32 off;
        static const s32 kOffs[16] = {0x00, 0x04, 0x0C, 0x10, 0x18, 0x1C, 0x24, 0x28,
                                      0x30, 0x34, 0x3C, 0x40, 0x48, 0x4C, 0x54, 0x58};
        fn_80156CDC(idx, *(s32*)(slot + 0x3608) == 0, &fl, &colors);
        for (i = 0; i < 0x48; i++) {
            for (j = 0; j < 8; j++) {
                colors[i * 8 + j] = color;
            }
            for (j = 0; j < 16; j++) {
                off = i * 0x60 + kOffs[j];
                *(f32*)(fl + off) = *(f32*)(fl + off) * *(f32*)(arg1 + 0x8);
            }
        }
        fn_80156F3C(idx);
        *(s32*)(slot + 0x3608) = 1;
    }
}

// 0x8016633C
// Normalized 0..1 ramp in +0xC (mirrored to +0x10): 1 ramps up over +0x4 seconds, 2 holds for
// +0x8 seconds, 3 ramps down over +0x4 to 0 (then 4).
void fn_8016633C(u8* mgr, u8* slot, s32* state, f32* dt, u32 b) {
    switch (*state) {
    case 1:
        if ((s32)b != 0) {
            *state = 3;
            break;
        }
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) + *dt / *(f32*)(slot + 0x4);
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0xC);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) >= 1.0f) {
            *(f32*)(slot + 0xC) = 0.0f;
            *(f32*)(slot + 0x10) = 1.0f;
            *state = 2;
        }
        break;
    case 2:
        if ((s32)b != 0) {
            *(f32*)(slot + 0xC) = 1.0f;
            *(f32*)(slot + 0x10) = 1.0f;
            *state = 3;
            break;
        }
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) + *dt / *(f32*)(slot + 0x8);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) >= 1.0f) {
            *(f32*)(slot + 0xC) = 1.0f;
            *state = 3;
        }
        break;
    case 3:
        *(f32*)(slot + 0xC) = *(f32*)(slot + 0xC) - *dt / *(f32*)(slot + 0x4);
        *(f32*)(slot + 0x10) = *(f32*)(slot + 0xC);
        *dt = 0.0f;
        if (*(f32*)(slot + 0xC) <= 0.0f) {
            *state = 4;
        }
        break;
    default:
        break;
    }
}

}  // extern "C"
