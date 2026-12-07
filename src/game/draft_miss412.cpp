// Effect/wave mesh helpers around 0x8016xxxx: noise texture fill and wave slot state handlers.
#include <math.h>

#include "types.h"

void fn_8015A2E8(u8* p, u32 unused4, u32 flush);             // 0x8015A2E8

extern "C" {
u32  RandomU32(void);                                        // 0x80143460
s32  fn_80156A88(void);                                      // 0x80156A88
u8*  Rend_BuildScreenGrid(s32 a);                                     // 0x80156AC0
void fn_80156CD8(void);                                      // 0x80156CD8 (empty)
u8*  fn_8015A210(u8* p, s32 a, s32* out, s32 b);             // 0x8015A210

// 0x801646E8
// Fills a 32-row texture with random black/white bytes (0x00 or 0xFF, one per random bit).
void FilmGrain_FillNoise(u8* arg0, u8* arg1) {
    s32 stride = 0;
    u8* tex = arg1 + (*(u32*)(arg1 + 0x24) << 5) + 0x28;
    u8* row = fn_8015A210(tex, 0, &stride, 6);
    s32 i;
    s32 k;

    for (i = 0; i < 0x20; i++) {
        u32 r = RandomU32();
        for (k = 0; k < 0x20; k++) {
            row[k] = (u8)-(s32)(r & 1);
            r >>= 1;
        }
        row += stride;
    }
    fn_8015A2E8(tex, 0, 1);
}

// 0x8016578C
// Shifts all wave mesh points in y by a per-frame step computed from the slot fields
// (-slot[0x20] * slot[0x18] / slot[0] / (0.5 * fn_80156A88())); does nothing for a zero step.
void fn_8016578C(u8* mgr, u8* slot) {
    f32 step;
    f32* v;
    s32 i, j;

    step = ((-*(f32*)(slot + 0x20) * *(f32*)(slot + 0x18)) / *(f32*)(slot + 0x0)) /
           (0.5f * (f32)fn_80156A88());
    if (step != 0.0f) {
        v = (f32*)Rend_BuildScreenGrid(*(s32*)(mgr + 0x3604) == 0);
        *(s32*)(mgr + 0x3604) = 1;
        for (i = 0; i < 0x12; i++) {
            for (j = 0; j < 0x20; j++) {
                f32 w = v[2];
                f32 x = v[0] / w;
                f32 y = v[1] / w;
                v[0] = x * w;
                v[1] = (y + step) * w;
                v += 3;
            }
        }
        fn_80156CD8();
    }
}

}  // extern "C"
