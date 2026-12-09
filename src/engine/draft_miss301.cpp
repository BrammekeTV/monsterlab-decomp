// Small helpers from 0x801B-0x801E: 16-bit glyph lookup and string decode for the text
// layout, temp vertex buffer alloc/commit (shared with the quad batcher), flag bit tests,
// float/bit-pattern reinterpretation, bit-field extract and the script table type lookup.
#include "types.h"

extern "C" {

f32  cosf(f32 x);                         // 0x8033EC98 (MSL)
f32  sinf(f32 x);                         // 0x8033F0A4 (MSL)

extern f32 lbl_805FFDE8;                  // 0x805FFDE8 (angle scale constant)
}

extern "C" {

// Cosine and sine of angle * scale (scale constant at lbl_805FFDE8).
// 0x801CD6A8
void fn_801CD6A8(f32* angle, f32* cosOut, f32* sinOut) {
    f32 a = lbl_805FFDE8 * *angle;

    *cosOut = cosf(a);
    *sinOut = sinf(a);
}

// Float to its 32-bit pattern (no conversion).
// 0x801D0340
u32 fn_801D0340(f32 v) {
    return *(u32*)&v;
}

// 32-bit pattern to float (no conversion).
// 0x801D0354
f32 fn_801D0354(u32 bits) {
    return *(f32*)&bits;
}

// Extracts a bit field: width bits starting at bit shift, moved down to bit 0.
// Shift amounts use the PowerPC rules (low 6 bits, 32..63 gives 0).
// 0x801E2380
u32 fn_801E2380(u32 value, u32 width, u32 shift) {
    u32 mask = (PpcSlw(1u, width) - 1u);
    mask = PpcSlw(mask, shift);
    return PpcSrw(value & mask, shift);
}

}  // extern "C"
