// Small functions in 0x8015xxxx-0x8019xxxx (copy/cursor helpers, list and tree lookups, heap-backed record create/free, GX setup).
#include <string.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"

extern "C" {
void     SgList_Remove(void* p);                                    // 0x801731C8
void     fn_801732B0(u8* p);                                      // 0x801732B0
void     fn_8017385C(void* p);                                    // 0x8017385C
void     fn_8017493C(void* p);                                    // 0x8017493C
s32      fn_80174C2C(u8* p);                                      // 0x80174C2C
void     fn_801785A8(void* p);                                    // 0x801785A8
void     fn_8017A618(void* p);                                    // 0x8017A618
void     PassStateRecord_InitDefaults(void* p, s32 idx);                           // 0x8017ABB8
u8*      RenderObjectWorld_FromModelList(u8* p);                                      // 0x801842B0
void     RenderObjectWorld_RemoveModel(u8* owner, u8* node);                        // 0x80184414
s32 fn_80198C78(u8* set);                                  // 0x80198C78

}

extern u8*        gSgMem;      // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free, called as (p, heap))

extern u8         lbl_80412B00[];    // 0x80412B00 (4 record pointers)
extern u8         gPassStateRecords[];    // 0x80412B10 (4 record pointers)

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

// 0x8016D818
// Release the three owned blocks at +0x18, +0x1C, +0x20 through the heap, then free arg0 itself.
void RenderObjectWorld_Free(u8* arg0) {
    if (*(u8**)(arg0 + 0x18) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x18), gSgMem);
        *(void**)(arg0 + 0x18) = NULL;
    }
    if (*(u8**)(arg0 + 0x1C) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x1C), gSgMem);
        *(void**)(arg0 + 0x1C) = NULL;
    }
    if (*(u8**)(arg0 + 0x20) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x20), gSgMem);
        *(void**)(arg0 + 0x20) = NULL;
    }
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
}

// 0x80172708
// Tear down a node: detach from its owner, release sub-objects at +0x4, +0x10, +0x38, +0xB0, clear counters, then free it.
void RenderObjectModel_Teardown(u8* arg0) {
    u8* tmp;
    s32 rc;

    tmp = RenderObjectWorld_FromModelList(*(u8**)(arg0 + 0xC0));
    if (tmp != NULL) {
        RenderObjectWorld_RemoveModel(tmp, arg0);
    }
    if (*(void**)(arg0 + 0x4) != NULL) {
        fn_8017385C(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
    tmp = *(u8**)(arg0 + 0x10);
    if (tmp != NULL) {
        rc = *(s32*)(tmp + 0x10) - 1;
        *(s32*)(tmp + 0x10) = rc;
        if (rc == 0) {
            fn_801732B0(tmp);
        }
        *(void**)(arg0 + 0x10) = NULL;
    }
    if (*(void**)(arg0 + 0x38) != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(*(void**)(arg0 + 0x38), gSgMem);
        *(void**)(arg0 + 0x38) = NULL;
    }
    if (*(u8**)(arg0 + 0xB0) != NULL) {
        fn_8017493C(*(void**)(arg0 + 0xB0));
        *(void**)(arg0 + 0xB0) = NULL;
    }
    *(s32*)(arg0 + 0x30) = 0;
    *(s32*)(arg0 + 0x34) = 0;
    *(s32*)(arg0 + 0x0) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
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

// 0x80182A1C
// Create the four 0xD20-byte records stored in gPassStateRecords and initialise each one.
void PassStateRecords_Create(void) {
    s32 i;
    u8* rec;

    for (i = 0; i < 4; i++) {
        rec = (u8*)(*(void* (**)(u32, u32, u32, u32, u32))gSgMem)(0xD20, 0x10, 0x12, 0, 0);
        *(s32*)(rec + 0x0) = 0;
        fn_8017A618(rec);
        *(void**)(gPassStateRecords + i * 4) = rec;
        PassStateRecord_InitDefaults(rec, i);
    }
}

// 0x8018D648
// Release the pointer at slot arg1 (4-byte stride from +0x88 of arg0) through fn_80198C78, then clear it.
void fn_8018D648(u8* arg0, s32 arg1) {
    u8* slot = arg0 + arg1 * 4;
    if (*(void**)(slot + 0x88) != NULL) {
        fn_80198C78(*(u8**)(slot + 0x88));
    }
    *(void**)(slot + 0x88) = NULL;
}

}  // extern "C"
