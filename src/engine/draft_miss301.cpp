// Small helpers from 0x801B-0x801E: 16-bit glyph lookup and string decode for the text
// layout, temp vertex buffer alloc/commit (shared with the quad batcher), flag bit tests,
// float/bit-pattern reinterpretation, bit-field extract and the script table type lookup.
#include "types.h"

extern "C" {
void fn_8014E3EC(s32 n);                  // 0x8014E3EC
f32  cosf(f32 x);                         // 0x8033EC98 (MSL)
f32  sinf(f32 x);                         // 0x8033F0A4 (MSL)
extern s32 sRendDLCapacity;                  // 0x805FB4C4 (temp buffer offset of the free area)
extern s32 sRendDLBytesLeft;                  // 0x805FB4CC (temp buffer bytes left)
extern u8* sRendDLCursor;                  // 0x805FB4D0 (temp buffer base)

extern f32 lbl_805FFDE8;                  // 0x805FFDE8 (angle scale constant)
}

extern "C" {

// Glyph index of a character: table at font+8, indexed by the 16-bit char code times 2.
// 0x801BA6E4
u16 fn_801BA6E4(u8* font, u16 ch) {
    u8* table = *(u8**)(font + 0x8);
    return *(u16*)(table + (((u32)ch << 1) & 0x1FFFE));
}

// Reserves a 32-byte aligned block of the temp buffer (growing it if needed) and returns it.
// 0x801BB2F8
u8* fn_801BB2F8(s32 size) {
    s32 n = (size + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < n) {
        fn_8014E3EC(n);
    }
    return sRendDLCursor + sRendDLCapacity;
}

// Commits a block reserved with fn_801BB2F8: it is taken off the free area.
// 0x801BB374
void fn_801BB374(s32 size) {
    s32 n = (size + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < n) {
        fn_8014E3EC(n);
    }
    sRendDLBytesLeft -= n;
    sRendDLCapacity += n;
}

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
