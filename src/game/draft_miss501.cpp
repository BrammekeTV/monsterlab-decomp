#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  BufferFree(void* p);                                                  // 0x801D4980

void  operator_delete(void* p);

}

extern "C" {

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
