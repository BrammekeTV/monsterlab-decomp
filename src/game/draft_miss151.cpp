#include "types.h"
#include "game/node_ref.h"

extern "C" {
void* ObjAlloc(u32 size);                                       // 0x801D4414

void  fn_801B7410(void* self, void* p4, void* p5, s32 p6, f32* pos); // 0x801B7410

extern void*     lbl_805FB6A0;

extern s32       lbl_805FB6B8;

}

extern "C" {

// 0x801B3308
u8* fn_801B3308(void) {
    return (u8*)lbl_805FB6A0;
}

// 0x801ED538
// The reference word is read as a whole so the code does not depend on byte order.
s32 fn_801ED538(u8* a3) {
    s32 result = lbl_805FB6B8;
    u32 w = NodeRefWord(a3);
    if (NodeRefIsId(w)) {
        result = (s32)w;
    }
    return result;
}

// 0x801D8AD4
f32 fn_801D8AD4(u8* p) {
    return *(f32*)(p + 0xAC);
}

// 0x80058BE8
s32 fn_80058BE8(f32* a, f32* b) {
    return *a > *b;
}

// 0x801B5510
s32 fn_801B5510(u8* obj, u8* arg1, s32 arg2, f32* arg3, s32 arg4) {
    typedef s32 (*Fn)(u8*, u8*, s32, f32*, s32);
    u8* item;

    if ((*(Fn*)(*(u8**)obj + 0x10))(obj, arg1, arg2, arg3, arg4) == 0) {
        return 0;
    }
    item = (u8*)ObjAlloc(0x2C);
    if (item != NULL) {
        *(u8*)(item + 0x1C) = (u8)arg4;
        fn_801B7410(item, obj, arg1, arg2, arg3);
        return 1;
    }
    return 0;
}

// 0x801B6AA4
void fn_801B6AA4(u8* obj) {
    u8* p = *(u8**)(obj + 0x4);
    f32 x = *(f32*)(p + 0x0);
    f32 y = *(f32*)(p + 0x4);
    f32 z = *(f32*)(p + 0x8);
    (void)x;
    (void)y;
    (void)z;
}

// 0x801B7524
void fn_801B7524(void* p) {
    u8* obj = (u8*)p;
    u8* owner = *(u8**)(obj + 0x0);
    u8* list;
    u8* cur;

    if (owner == NULL) {
        return;
    }
    list = *(u8**)(obj + 0x4);
    if (list == NULL) {
        return;
    }
    if (*(u8**)(list + 0xB4) != obj) {
        return;
    }
    cur = *(u8**)(owner + 0xB0);
    if (cur != NULL) {
        if (cur == obj) {
            *(void**)(owner + 0xB0) = *(void**)(obj + 0x8);
        } else {
            while (cur != NULL && *(u8**)(cur + 0x8) != obj) {
                cur = *(u8**)(cur + 0x8);
            }
            if (cur != NULL) {
                *(void**)(cur + 0x8) = *(void**)(obj + 0x8);
            }
        }
    }
    *(void**)(*(u8**)(obj + 0x4) + 0xB4) = NULL;
    *(void**)(obj + 0x0) = NULL;
    *(void**)(obj + 0x4) = NULL;
}

}  // extern "C"
