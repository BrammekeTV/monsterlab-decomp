// Engine functions 0x801C: ray/box test, sphere-vs-frustum flag, entry lookup, hook jump.
#include "types.h"

extern "C" {

void* fn_801C3F6C(u8* table, u8* entry);                     // 0x801C3F6C
}

extern "C++" {

extern void* lbl_805FB898;  // 0x805FB898 (hook function pointer, may be null)

}

extern "C" {

// 0x801CBCF8
// Returns bit `bit` of the flags word at p.
s32 fn_801CBCF8(u8* p, s32 bit) {
    return (s32)PpcSrw(*(u32*)p & PpcSlw(1u, bit), bit);
}

// 0x801C3EA4
// Looks up the entry whose first word equals `key` in a table of 0x80-byte entries
// (count at +0x18, base at +0x1C; binary search if the byte at +0x20 is set, else linear),
// then tail-calls fn_801C3F6C(table, entry) (entry is NULL when not found).
u8* fn_801C3EA4(u8* table, s32 key) {
    u32 k = (u32)key;
    u8* entry;
    if (*(u8*)(table + 0x20) != 0) {
        s32 hi = *(s32*)(table + 0x18);
        s32 lo = -1;
        while (hi - lo > 1) {
            s32 mid = (hi + lo) / 2;
            u8* base = *(u8**)(table + 0x1C);
            if (k <= *(u32*)(base + (mid << 7))) hi = mid;
            if (k > *(u32*)(*(u8**)(table + 0x1C) + (mid << 7))) lo = mid;
        }
        entry = *(u8**)(table + 0x1C) + (hi << 7);
        if (k != *(u32*)entry) entry = NULL;
    } else {
        s32 n = *(s32*)(table + 0x18);
        s32 i;
        entry = NULL;
        for (i = 0; i < n; i++) {
            u8* base = *(u8**)(table + 0x1C);
            if (k == *(u32*)(base + i * 0x80)) {
                entry = base + (i << 7);
                break;
            }
        }
    }
    return (u8*)fn_801C3F6C(table, entry);
}

// 0x801DFE7C
// Calls the hook stored in lbl_805FB898 (if any), forwarding the caller's arguments.
void fn_801DFE7C(s32 a) {
    if (lbl_805FB898 != NULL) {
        ((void (*)(s32))lbl_805FB898)(a);
    }
}

}  // extern "C"
