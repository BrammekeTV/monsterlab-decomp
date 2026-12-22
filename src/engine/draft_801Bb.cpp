// Collision shape queries (shape type at +0xC: 0 = sphere/point, 4, 7 = box-like) and
// container helpers in 0x801Bxxxx.
#include "types.h"

extern "C" {
void BufferFree(void* p);                                                                 // 0x801D4980

extern u8  gCollisionPrimitiveLineSegVtable[];   // 0x803839F0 (vtable)
extern u8  gCollisionPrimitiveVtable[];   // 0x80383B60 (vtable)
extern "C" u8  gCurrentMemPool[];   // 0x805F95F8 (s32 flag)
extern f32 lbl_805FFAB8;     // 0x805FFAB8

typedef s32 (*ShapeFn)(u8*, u8*);
typedef void (*VFn0)(u8*);
typedef void (*VFn1)(u8*, s32);

// 0x801B0E34
// Constructor: sets base vtable (calling its virtual +0xC when the flag is set), then the derived
// vtable and zeroes the two vec3s at +0x3C and +0x48.
// The init in slot 0xC (CollisionPrimitive_Init) takes (this, source, n): the caller loads both for the init call it
// makes itself right after, and the registers are still set when this function reaches its own call.
u8* fn_801B0E34(u8* arg0, u8* src, s32 n) {
    f32 v;
    *(u8**)arg0 = gCollisionPrimitiveVtable;
    if (*(s32*)gCurrentMemPool != -1) {
        (*(void (**)(u8*, u8*, s32))(*(u8**)arg0 + 0xC))(arg0, src, n);
    }
    *(u8**)arg0 = gCollisionPrimitiveLineSegVtable;
    if (*(s32*)gCurrentMemPool != -1) {
        v = lbl_805FFAB8;
        *(f32*)(arg0 + 0x3C) = v;
        *(f32*)(arg0 + 0x40) = v;
        *(f32*)(arg0 + 0x44) = v;
        *(f32*)(arg0 + 0x48) = v;
        *(f32*)(arg0 + 0x4C) = v;
        *(f32*)(arg0 + 0x50) = v;
    }
    return arg0;
}

// 0x801B154C
// Calls fn(obj, arg) on every object of every group whose key (+8) matches; a zero result stops that group.
void fn_801B154C(u8* arg0, u32 arg1, ShapeFn arg2, u8* arg3) {
    u32 i, j;
    u8* grp;
    u8* obj;
    if (arg2 == NULL) return;
    for (i = 0; i < *(u32*)(arg0 + 0x10); i++) {
        grp = *(u8**)(*(u8**)(arg0 + 0xC) + i * 4);
        if (grp != NULL && arg1 == *(u32*)(grp + 0x8) && arg2 != NULL) {
            for (j = 0; j < *(u32*)(grp + 0x28); j++) {
                obj = *(u8**)(*(u8**)(grp + 0x24) + j * 4);
                if (obj != NULL) {
                    if (arg2(obj, arg3) == 0) break;
                }
            }
        }
    }
}

// 0x801B1668
// Frees every group of the container: its member buffers, the member table, then the group itself.
void EntityGroups_Free(u8* arg0) {
    u32 i, j;
    u8* grp;
    u8* p;
    for (i = 0; i < *(u32*)(arg0 + 0x10); i++) {
        grp = *(u8**)(*(u8**)(arg0 + 0xC) + i * 4);
        if (grp != NULL) {
            for (j = 0; j < *(u32*)(grp + 0x28); j++) {
                p = *(u8**)(*(u8**)(grp + 0x24) + j * 4);
                if (p != NULL) BufferFree(p);
            }
            p = *(u8**)(grp + 0x24);
            if (p != NULL) BufferFree(p);
            *(u8**)(grp + 0x24) = NULL;
            *(u32*)(grp + 0x28) = 0;
            BufferFree(*(u8**)(*(u8**)(arg0 + 0xC) + i * 4));
        }
    }
}

// 0x801B1778
// Calls each member virtual +0x10(arg1) and clears bit 2 of its group flags; then clears bit 14 of the flags of the object at (+8)->+4.
void fn_801B1778(u8* arg0, s32 arg1) {
    u32 i, j;
    u8* grp;
    u8* obj;
    u8* t;
    for (i = 0; i < *(u32*)(arg0 + 0x10); i++) {
        grp = *(u8**)(*(u8**)(arg0 + 0xC) + i * 4);
        if (grp != NULL) {
            for (j = 0; j < *(u32*)(grp + 0x28); j++) {
                obj = *(u8**)(*(u8**)(grp + 0x24) + j * 4);
                if (obj != NULL) {
                    (*(VFn1*)(*(u8**)obj + 0x10))(obj, arg1);
                    *(u32*)(grp + 0x20) &= 0xFFFFFFFBu;
                }
            }
        }
    }
    t = *(u8**)(*(u8**)(arg0 + 0x8) + 0x4);
    *(u32*)(t + 0x20) &= 0xFFFFBFFFu;
}

}  // extern "C"
