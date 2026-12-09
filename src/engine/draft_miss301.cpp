// Small helpers from 0x801B-0x801E: 16-bit glyph lookup and string decode for the text
// layout, temp vertex buffer alloc/commit (shared with the quad batcher), flag bit tests,
// float/bit-pattern reinterpretation, bit-field extract and the script table type lookup.
#include "types.h"

extern "C" {
void fn_8014E3EC(s32 n);                  // 0x8014E3EC

extern s32 sRendDLCapacity;                  // 0x805FB4C4 (temp buffer offset of the free area)
extern s32 sRendDLBytesLeft;                  // 0x805FB4CC (temp buffer bytes left)
extern u8* sRendDLCursor;                  // 0x805FB4D0 (temp buffer base)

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

}  // extern "C"
