#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  BufferFree(void* p);                                                  // 0x801D4980
void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void  MemFreeSmall(void* p);

void  operator_delete(void* p);

u8*   fn_800C6CA4(u8* p, s32 del);
void  Stitching_Objects_Clear(u8* p);
u8*   fn_800C82C0(u8* p, s32 del);

extern u8  lbl_8037617C[];
}

extern "C" {

// 0x800C7540
// Deleting destructor: tears down the three 100-entry arrays, then the base, frees if del > 0.
u8 * Stitching_Objects_Delete(u8 * p, s32 del) {
    if (p != NULL) {
        Stitching_Objects_Clear(p);
        __destroy_arr(p + 0xFB4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x7E4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x14, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        fn_800C82C0(p, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80148498
// Resets a two-buffer record: frees both buffers, clears the count, frees the object if del > 0.
void * fn_80148498(u8 * p, s32 del) {
    if (p != NULL) {
        u8 * buf4 = *(u8**)(p + 0x4);
        *(void**)(p + 0x0) = lbl_8037617C;
        if (buf4 != NULL) {
            MemFreeSmall(buf4);
            *(void**)(p + 0x4) = NULL;
        }
        {
            u8 * buf8 = *(u8**)(p + 0x8);
            if (buf8 != NULL) {
                MemFreeSmall(buf8);
                *(void**)(p + 0x8) = NULL;
            }
        }
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801EE160
// Clears a buffer record; frees the buffer first when its flag bytes are set.
void * fn_801EE160(u8 * p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x0) != 0) {
            u8 * buf = *(u8**)(p + 0x4);
            if (buf != NULL && *(u8*)(p + 0x14) != 0) {
                BufferFree(buf);
            }
        }
        *(void**)(p + 0x4) = NULL;
        *(u8*)(p + 0x14) = 0;
        *(s32*)(p + 0x10) = 0;
        *(u8*)(p + 0x0) = 0;
        *(s32*)(p + 0x8) = 0;
        *(s32*)(p + 0xC) = 0;
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

}  // extern "C"
