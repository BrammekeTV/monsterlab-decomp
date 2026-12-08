// Small functions in 0x8014xxxx-0x8016xxxx: smasher record lookup and effects, render-thread queue
// waits, effect slot flushing, texture refcount release, and global object resets.
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)

extern "C" {

s32    Experiment_GetGrade(void* ray);                                                 // 0x80070458
void   TextureRelease(void* tex);                                               // 0x80184028
void   SgLight_Destroy(void* p);                                                    // 0x80173164
void   SgList_Remove(void* p);                                                    // 0x801731C8
void   fn_8016A2B8(u8* p);                                                      // 0x8016A2B8

void   fn_80188E14(void);                                                       // 0x80188E14

extern f32  lbl_805FD650;          // float constant (lower clamp)
extern f32  lbl_80347280[];        // float table indexed by Experiment_GetGrade

extern s32  gDrawSyncCount;          // dispatch table count
extern u8   gDrawSyncKeys[];        // dispatch table keys
extern u8   gDrawSyncHandlers[];        // dispatch table handlers
extern s32  sRendQueueWrite;          // render request index

extern void* gDefaultLight;
extern s32  lbl_805FB5B8;
extern u8   lbl_804126D8[];
extern u8   lbl_804128D8[];
}

extern "C" {

// 0x800765D0
// Advances the ring index of slot arg1 (stride 0x38) and, when its entry is clear, adds a
// table-driven value to the float at +0x6BC, clamped at lbl_805FD650.
void fn_800765D0(u8* arg0, s32 arg1) {
    u8* slot = arg0 + arg1 * 0x38;
    s32 idx = *(s32*)(slot + 0x604);
    u8 flag = *(u8*)(slot + idx * 8 + 0x5E4);
    *(s32*)(slot + 0x604) = (idx + 1) & 3;
    if (flag == 0) {
        s32 sel = Experiment_GetGrade(NULL);
        f32 v = *(f32*)(arg0 + 0x6BC) + lbl_80347280[sel];
        *(f32*)(arg0 + 0x6BC) = v;
        if (v < lbl_805FD650) {
            *(f32*)(arg0 + 0x6BC) = lbl_805FD650;
        }
    }
}

// 0x80169704
// If the owner of arg1 (its +0x30 pointer minus 4) is arg0, releases arg1's header block and
// drops its refcount at +0x24, calling TextureRelease when it reaches zero.
void fn_80169704(void* arg0, void* arg1) {
    u8* p = (u8*)arg1;
    u8* data = *(u8**)(p + 0x30);
    u8* owner = data ? data - 4 : NULL;
    if (owner == arg0) {
        SgList_Remove(p + 0x28);
        s32 rc = *(s32*)(p + 0x24) - 1;
        *(s32*)(p + 0x24) = rc;
        if (rc == 0) {
            TextureRelease(p);
        }
    }
}

// 0x80169854
// If the owner of arg1 (its +0xC pointer minus 0x1C) is arg0, releases arg1's header block and
// drops its refcount at +0x10, calling fn_8016A2B8 when it reaches zero.
void fn_80169854(void* arg0, void* arg1) {
    u8* p = (u8*)arg1;
    u8* data = *(u8**)(p + 0xC);
    u8* owner = data ? data - 0x1C : NULL;
    if (owner == arg0) {
        SgList_Remove(p + 0x4);
        s32 rc = *(s32*)(p + 0x10) - 1;
        *(s32*)(p + 0x10) = rc;
        if (rc == 0) {
            fn_8016A2B8(p);
        }
    }
}

// 0x8016B7AC
// Zeroes the 0xC0-byte block at lbl_804128D8, lbl_805FB5B8 and the 16-byte block at lbl_804126D8.
void fn_8016B7AC(void) {
    s32 i;
    for (i = 0; i < 0x30; i++) {
        *(s32*)(lbl_804128D8 + i * 4) = 0;
    }
    lbl_805FB5B8 = 0;
    *(s32*)(lbl_804126D8 + 0x0) = 0;
    *(s32*)(lbl_804126D8 + 0xC) = 0;
    *(s32*)(lbl_804126D8 + 0x4) = 0;
    *(s32*)(lbl_804126D8 + 0x8) = 0;
}

// 0x8016E2CC
// Releases the object at gDefaultLight, clears the pointer and runs fn_80188E14.
void DefaultLight_Release(void) {
    SgLight_Destroy(gDefaultLight);
    gDefaultLight = NULL;
    fn_80188E14();
}

}  // extern "C"
