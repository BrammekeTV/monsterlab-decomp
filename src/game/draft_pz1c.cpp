// Small functions in 0x801Dxxxx-0x801Exxxx (table lookup, table copy, bump-pool allocator helpers).
#include <string.h>

#include "types.h"

extern u8 gBumpPoolBlock[];   // bump pool block (see BumpPool_Advance / fn_801EE38C)
extern u8 lbl_805FB868[];   // holds a function pointer (called with the code, see ScriptType_GetWordCount)
extern u8 lbl_805FB900[];   // holds a pointer to an object whose first word is a function pointer

extern "C" {

s32   fn_801EE38C(u8* a3);                       // 0x801EE38C
s32   BumpPool_Advance(u8* pool, s32 size);           // 0x801EE334

// 0x801DC430
// Maps a code to a category: -2 for 10, 0 for codes not in the table, 1 or 4 for the ranges
// below, and for codes >= 0x2B forwards the code to the handler stored at lbl_805FB868 (if set).
static s32 CodeTailCall(s32 code) {
    if (code < 0x2B) return 0;
    void* fn = *(void**)lbl_805FB868;
    if (fn == NULL) return 0;
    return ((s32(*)(s32))fn)(code);
}

s32 ScriptType_GetWordCount(s32 code) {
    if (code == 10) return -2;
    if (code >= 10) {
        if (code == 0x15) return 0;
        if (code > 0x15) {
            if (code >= 0x2B) return CodeTailCall(code);
            return 1;
        }
        if (code >= 0x14) return 1;
        if (code >= 0x12) return 4;
        return 1;
    }
    if (code == 7) return 0;
    if (code >= 7) return 1;
    if (code >= 2) return 1;
    if (code >= 0) return 0;
    return CodeTailCall(code);
}

// 0x801DFE94
// Copies a 0x100-byte table from `table` to `base`; does nothing when `table` is NULL.
void fn_801DFE94(u8* base, u8* table) {
    if (table == NULL) return;
    memcpy(base, table, 0x100);
}

// Shared helper for the pool allocators below: reserves `size` bytes from gBumpPoolBlock so the
// returned address is a multiple of `align` (a power of two). Returns 0 if the pool is full.
static s32 PoolAllocAligned(s32 size, s32 align) {
    s32 cur = fn_801EE38C(gBumpPoolBlock);
    s32 pad = 0;
    s32 low = (align - 1) & cur;
    if (low != 0) pad = align - low;
    s32 base = BumpPool_Advance(gBumpPoolBlock, size + pad);
    if (base == 0) return 0;
    return base + pad;
}

// 0x801EFAA4
// Kinds 6 and 7 allocate a0 bytes aligned to a1 from the pool. Any other kind forwards all three
// arguments to the function pointer stored at the object held by lbl_805FB900.
s32 BumpPool_AllocByKind(s32 a0, s32 a1, s32 a2) {
    if ((u32)(a2 - 6) <= 1U) {
        return PoolAllocAligned(a0, a1);
    }
    u8* obj = *(u8**)lbl_805FB900;
    void* fn = *(void**)obj;
    return ((s32(*)(s32, s32, s32))fn)(a0, a1, a2);
}

// 0x801EFBB8
// Pool allocation of a1 bytes, 16-byte aligned (a0 is not used).
s32 BumpPool_AllocAlign16(s32 a0, s32 a1) {
    (void)a0;
    return PoolAllocAligned(a1, 16);
}

}  // extern "C"
