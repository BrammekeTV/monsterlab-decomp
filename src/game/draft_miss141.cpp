#include "types.h"

extern "C" {

void BufferFree(void* p);

// 0x801ACB98
// Clears the count at +0x0 and frees the buffer at +0x4 if present.
void fn_801ACB98(u8* arg0) {
    if (*(s32*)(arg0 + 0x0) != 0) {
        *(s32*)(arg0 + 0x0) = 0;
    }
    if (*(void**)(arg0 + 0x4) != NULL) {
        BufferFree(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
}

}  // extern "C"
