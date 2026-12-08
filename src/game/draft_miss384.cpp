// Draft miss384: effect renderers in 0x8016xxxx: the film-dust overlay (0x80163C60) and two
// large effect draw/update state machines (0x801649B4, 0x80166FC4).
#include <stdint.h>
#include <string.h>
#include <math.h>

#include "types.h"
#include "revolution.h"
#include "engine/rend.h"
#include "../engine/rend_dl_inline.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u32* ColorTable_FillRamp(s32 table, s32 enable);                                      // 0x80156F70 (returns the colour table)
void fn_80157320(void);                                                       // 0x80157320 (empty; the original calls pass 0..2 in r3, ignored)
f32  fn_8015EF5C(u8* obj);                                                    // 0x8015EF5C (returns *(f32*)(obj + 0x14C))

extern u8         lbl_8040D500[];   // 0x8040D500 (object with a float at +0x14C)

}

static inline s32 ClampByteS(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

// Colour table ramp: out[i] = tbl[i] * wOrig + tbl[idx] * wShift, per byte channel, where
// idx = clamp(round(offset + i * scale), 0, 255). The result is packed back to bytes (truncated).
static inline void RampColourTable(const u32* tbl, u32* out, f32 offset, f32 scale, f32 wShift,
                                   f32 wOrig) {
    for (s32 i = 0; i < 0x100; i++) {
        s32 idx = ClampByteS((s32)lrintf(offset + (f32)i * scale));
        u32 a = tbl[i];
        u32 b = tbl[idx];
        u32 packed = 0;
        for (s32 j = 0; j < 4; j++) {
            f32 ca = 0.003921569f * (f32)((a >> (8 * j)) & 0xFF);
            f32 cb = 0.003921569f * (f32)((b >> (8 * j)) & 0xFF);
            f32 m = ca * wOrig + cb * wShift;
            packed |= (u32)ClampByteS((s32)(255.0f * m)) << (8 * j);
        }
        out[i] = packed;
    }
}

extern "C" {

// 0x80166FC4
// Colour grading: blends each of the three 256-entry colour tables (ColorTable_FillRamp 0..2) towards a
// shifted copy of itself (index shifted by offset + i * arg1[8/0xC/0x10]) by arg1[0x18] / arg1[0],
// writes the result back into the tables and re-applies them via fn_80157320.
void ColorGrade_Apply(u8* arg0, u8* arg1) {
    u32 out0[0x100];
    u32 out1[0x100];
    u32 out2[0x100];

    if (!(*(f32*)(arg1 + 0x18) > 0.0f)) return;

    u32* t0 = ColorTable_FillRamp(0, 0);
    u32* t1 = ColorTable_FillRamp(1, 0);
    u32* t2 = ColorTable_FillRamp(2, 0);
    f32 wShift = *(f32*)(arg1 + 0x18) / *(f32*)(arg1 + 0x0);
    f32 wOrig = 1.0f - wShift;
    f32 offset = *(f32*)(arg1 + 0x4) * (255.0f * fn_8015EF5C(lbl_8040D500));

    RampColourTable(t0, out0, offset, *(f32*)(arg1 + 0x8), wShift, wOrig);
    RampColourTable(t1, out1, offset, *(f32*)(arg1 + 0xC), wShift, wOrig);
    RampColourTable(t2, out2, offset, *(f32*)(arg1 + 0x10), wShift, wOrig);

    for (s32 i = 0; i < 0x100; i++) {
        t0[i] = out0[i];
        t1[i] = out1[i];
        t2[i] = out2[i];
    }
    fn_80157320();
    fn_80157320();
    fn_80157320();
}

}   // extern "C"
