// Round 26 of leaves: float clamps into cells, object initialisers that zero a record, a bump allocator, and a few
// small wrappers. The globals keep their lbl_ names.
#include "types.h"

extern "C" void* VideoGetFrameBuffer(u8*, int);

extern u8 gFrameFx[];
extern u8 gSirZlibHeap[];
extern u8* gSirZlibHeapNext;
extern s32 gSirZlibAllocCount;

extern u8 gVideo[];
extern "C" s32 gRendFrameCount;

// 0x80162D20
extern "C" u8* fn_80162D20(void) { return gFrameFx + 0xD8; }

// Hands out the next block of a fixed pool: the first call starts at gSirZlibHeap, later calls continue from
// the previous end. The block count is kept in gSirZlibAllocCount.
// 0x801E6570
extern "C" u8* SirZlib_Alloc(s32 a3, s32 a4, s32 a5) {
    u8* cur = gSirZlibHeapNext;
    u32 size = (u32)a4 * (u32)a5;
    if (cur != 0) {
        gSirZlibHeapNext = cur + size;
        gSirZlibAllocCount += 1;
        return cur;
    }
    gSirZlibHeapNext = gSirZlibHeap + size;
    gSirZlibAllocCount += 1;
    return gSirZlibHeap;
}

// 0x80150DD4
extern "C" void* fn_80150DD4(void) { return VideoGetFrameBuffer(gVideo, (gRendFrameCount & 1) == 0); }
