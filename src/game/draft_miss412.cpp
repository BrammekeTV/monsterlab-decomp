// Effect/wave mesh helpers around 0x8016xxxx: noise texture fill and wave slot state handlers.
#include <math.h>

#include "types.h"

extern "C" {

s32  Viewport_GetHeight(void);                                      // 0x80156A88
u8*  Rend_BuildScreenGrid(s32 a);                                     // 0x80156AC0
void fn_80156CD8(void);                                      // 0x80156CD8 (empty)

// 0x8016578C
// Shifts all wave mesh points in y by a per-frame step computed from the slot fields
// (-slot[0x20] * slot[0x18] / slot[0] / (0.5 * Viewport_GetHeight())); does nothing for a zero step.
void fn_8016578C(u8* mgr, u8* slot) {
    f32 step;
    f32* v;
    s32 i, j;

    step = ((-*(f32*)(slot + 0x20) * *(f32*)(slot + 0x18)) / *(f32*)(slot + 0x0)) /
           (0.5f * (f32)Viewport_GetHeight());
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
