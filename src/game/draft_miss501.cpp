#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  BufferFree(void* p);                                                  // 0x801D4980

void  MemFreeSmall(void* p);

void  operator_delete(void* p);

extern u8  lbl_8037617C[];
}

extern "C" {

// 0x80148498
// Resets a two-buffer record: frees both buffers, clears the count, frees the object if del > 0.
void * KPADRingBuffer_Delete(u8 * p, s32 del) {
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
