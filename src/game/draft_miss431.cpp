// Draft-fix batch miss431: gradient vertex buffers, a render pass, HSL -> RGBA.
#include "types.h"

extern "C" {

extern u8 lbl_80404050[];  // 0x80404050 (gradient vertex buffers, 0x1B00 per set)
extern u8 lbl_80409150[];  // 0x80409150 (gradient color buffers, 0x900 per set)

}

extern "C" {

// 0x80156CDC
// Optionally fills buffer set idx with an 18-row, 32-column vertical gradient grid (x in -1..1,
// y from 1 down to -1, z = 1, colors all 0xFFFFFFFF); returns the set's buffers via c/out.
void ScreenGrid_GetBuffers(s32 idx, s32 flag, void** c, u32** out) {
    u8* verts = lbl_80404050 + idx * 0x1B00;
    u8* cols = lbl_80409150 + idx * 0x900;
    if (flag != 0) {
        u8* v = verts;
        u8* col = cols;
        for (s32 row = 0; row < 0x12; row++) {
            f32 y = 1.0f + (-2.0f * (0.05882353f * (f32)row));
            // 32 columns, written eight at a time; the column number runs on across the groups.
            for (s32 first = 0; first < 0x20; first += 8) {
                for (s32 k = 0; k < 8; k++) {
                    *(f32*)(v + k * 0xC + 0x0) = (2.0f * (0.032258064f * (f32)(first + k))) - 1.0f;
                    *(f32*)(v + k * 0xC + 0x4) = y;
                    *(f32*)(v + k * 0xC + 0x8) = 1.0f;
                    *(s32*)(col + k * 4) = -1;
                }
                v += 0x60;
                col += 0x20;
            }
        }
    }
    if (c != NULL) {
        *c = verts;
    }
    if (out != NULL) {
        *out = (u32*)cols;
    }
}

}  // extern "C"
