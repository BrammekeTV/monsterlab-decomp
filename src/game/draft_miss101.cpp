// Small functions in 0x8015xxxx-0x8019xxxx (copy/cursor helpers, list and tree lookups, heap-backed record create/free, GX setup).
#include <string.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"

extern "C" {
void     SgList_Remove(void* p);                                    // 0x801731C8
void     fn_801732B0(u8* p);                                      // 0x801732B0

s32      fn_80174C2C(u8* p);                                      // 0x80174C2C
void     fn_801785A8(void* p);                                    // 0x801785A8

s32 UIScreenSet_CloseAllWidgets(u8* set);                                  // 0x80198C78

}

extern u8*        gSgMem;      // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (p, heap))

extern u8         lbl_80412B00[];    // 0x80412B00 (4 record pointers)

extern "C" {

// 0x801697E0
// If arg1 is owned by arg0 (owner = arg1+0x18 - 0x10), release its sub-object at +0x10 and clear it via fn_80174C2C.
void fn_801697E0(u8* arg0, u8* arg1) {
    u8* owner = NULL;
    if (*(u8**)(arg1 + 0x18) != NULL) {
        owner = *(u8**)(arg1 + 0x18) - 0x10;
    }
    if (owner == arg0) {
        SgList_Remove(arg1 + 0x10);
        fn_80174C2C(arg1);
    }
}

// 0x801698C0
// If arg1 is owned by arg0 (owner = arg1+0xC - 0x28), drop one reference on arg1 and free it at zero.
void fn_801698C0(u8* arg0, u8* arg1) {
    u8* owner = NULL;
    s32 cnt;
    if (*(u8**)(arg1 + 0xC) != NULL) {
        owner = *(u8**)(arg1 + 0xC) - 0x28;
    }
    if (owner == arg0) {
        SgList_Remove(arg1 + 0x4);
        cnt = *(s32*)(arg1 + 0x10) - 1;
        *(s32*)(arg1 + 0x10) = cnt;
        if (cnt == 0) {
            fn_801732B0(arg1);
        }
    }
}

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
// Create the four 0x13C-byte records stored in lbl_80412B00; record 0 also clears its byte at +0x139 and word at +0x12C.
void fn_8017A56C(void) {
    s32 i;
    u8* rec;

    for (i = 0; i < 4; i++) {
        rec = (u8*)(*(void* (**)(u32, u32, u32, u32, u32))gSgMem)(0x13C, 0x10, 0x12, 0, 0);
        *(s32*)(rec + 0x50) = 0;
        fn_801785A8(rec);
        *(void**)(lbl_80412B00 + i * 4) = rec;
        if (i == 0) {
            *(u8*)(rec + 0x139) = 0;
            *(s32*)(rec + 0x12C) = 0;
        }
    }
}

// 0x8018D648
// Release the pointer at slot arg1 (4-byte stride from +0x88 of arg0) through UIScreenSet_CloseAllWidgets, then clear it.
void fn_8018D648(u8* arg0, s32 arg1) {
    u8* slot = arg0 + arg1 * 4;
    if (*(void**)(slot + 0x88) != NULL) {
        UIScreenSet_CloseAllWidgets(*(u8**)(slot + 0x88));
    }
    *(void**)(slot + 0x88) = NULL;
}

}  // extern "C"
