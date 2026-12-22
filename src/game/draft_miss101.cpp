// Small functions in 0x8015xxxx-0x8019xxxx (copy/cursor helpers, list and tree lookups, heap-backed record create/free, GX setup).
#include <string.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"

extern "C" {

void     PassParams_InitDefaults(void* p);                                    // 0x801785A8

}

extern u8*        gSgMem;      // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (p, heap))

extern u8         gDefaultPassParams[];    // 0x80412B00 (4 record pointers)

extern "C" {

// 0x80173400
// Scan the count-prefixed table at +0x70 (8-byte stride from arg0) for an entry whose byte at +0xD equals arg1.
s32 fn_80173400(u8* arg0, s32 arg1) {
    s32 i;
    s32 count = *(s32*)(arg0 + 0x6C);
    u8* p = arg0;
    for (i = 0; i < count; i++) {
        if (arg1 == (s32)*(u8*)(*(u8**)(p + 0x70) + 0xD)) {
            return 1;
        }
        p += 8;
    }
    return 0;
}

// 0x8017A56C
// Create the four 0x13C-byte records stored in gDefaultPassParams; record 0 also clears its byte at +0x139 and word at +0x12C.
void PassParams_CreateDefaults(void) {
    s32 i;
    u8* rec;

    for (i = 0; i < 4; i++) {
        rec = (u8*)(*(void* (**)(u32, u32, u32, u32, u32))gSgMem)(0x13C, 0x10, 0x12, 0, 0);
        *(s32*)(rec + 0x50) = 0;
        PassParams_InitDefaults(rec);
        *(void**)(gDefaultPassParams + i * 4) = rec;
        if (i == 0) {
            *(u8*)(rec + 0x139) = 0;
            *(s32*)(rec + 0x12C) = 0;
        }
    }
}

}  // extern "C"
