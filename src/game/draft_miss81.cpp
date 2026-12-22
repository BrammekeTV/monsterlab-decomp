// Small functions in 0x8014xxxx-0x8016xxxx: smasher record lookup and effects, render-thread queue
// waits, effect slot flushing, texture refcount release, and global object resets.
#include "types.h"
#include "revolution.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)

extern "C" {

extern s32  gDrawSyncCount;          // dispatch table count
extern u8   gDrawSyncKeys[];        // dispatch table keys
extern u8   gDrawSyncHandlers[];        // dispatch table handlers
extern s32  sRendQueueWrite;          // render request index

extern s32  lbl_805FB5B8;
extern u8   lbl_804126D8[];
extern u8   lbl_804128D8[];
}

extern "C" {

// 0x8016B7AC
// Zeroes the 0xC0-byte block at lbl_804128D8, lbl_805FB5B8 and the 16-byte block at lbl_804126D8.
void SgStats_Clear(void) {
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

}  // extern "C"
