#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
void    BufferFree(void* p);                                            // 0x801D4980

void*   MemAllocDefault(u32 size);                                      // 0x801D4650

}

extern "C" {

// Replaces the array in arg0 with a copy of arg1's entries (0xC8 bytes each).
// 0x801EBFBC
void fn_801EBFBC(u8* arg0, u8* arg1) {
    s32 n;

    if (*(s32*)(arg0 + 0) > 0) {
        *(s32*)(arg0 + 0) = 0;
        BufferFree(*(void**)(arg0 + 4));
        *(void**)(arg0 + 4) = NULL;
    }
    n = *(s32*)(arg1 + 0);
    *(s32*)(arg0 + 0) = n;
    *(void**)(arg0 + 4) = MemAllocDefault(n * 0xC8);
    memcpy(*(void**)(arg0 + 4), *(void**)(arg1 + 4), *(s32*)(arg0 + 0) * 0xC8);
}

}  // extern "C"
