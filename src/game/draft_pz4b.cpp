// Misc functions: pad/unit vector setup, video frame present, GX BP setup, audio alarm callback, text wrap.
#include <math.h>
#include <string.h>
#include "types.h"
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer

extern "C" {

s32   AnimRecord_IsInFrameWindow(u8* rec, s32 key);                                // 0x801ABD84

extern u8*  gSgMem;         // 0x805FB608 (heap object, slot +0 = alloc)

}

typedef u8* (*HeapAllocFn)(s32 size, s32 a, s32 b, s32 c, s32 d);

extern "C" {

// 0x801AC024
// Finds the next 0x1C-byte record after `prev` in the table (base +0x10, count +0x14) whose first
// word equals `hash`, until AnimRecord_IsInFrameWindow(record, key) accepts one; NULL if none.
u8* AnimSet_FindNextRecordByHash(u8* table, u32 hash, s32 key, u8* prev) {
    u8* e;
    {
        u8* base = *(u8**)(table + 0x10);
        s32 count = *(s32*)(table + 0x14);
        s32 i = (s32)((prev - base) / 0x1C) + 1;
        e = NULL;
        for (; i < count; i++) {
            if (hash == *(u32*)(base + i * 0x1C)) {
                e = base + i * 0x1C;
                break;
            }
        }
    }
    while (e != NULL) {
        if (AnimRecord_IsInFrameWindow(e, key) != 0) return e;
        u8* base = *(u8**)(table + 0x10);
        s32 count = *(s32*)(table + 0x14);
        s32 i = (s32)((e - base) / 0x1C) + 1;
        e = NULL;
        for (; i < count; i++) {
            if (hash == *(u32*)(base + i * 0x1C)) {
                e = base + i * 0x1C;
                break;
            }
        }
    }
    return NULL;
}

// 0x801736EC
// Allocates a 0x64-byte block holding six unit vectors (1,0,0,0 rows on the diagonal of a 6x4
// float table) and the word 0x56 at +0x60. Returns it.
u8* SgModel_AllocAxisTable(void) {
    u8* p = (*(HeapAllocFn*)gSgMem)(0x64, 0x10, 0xF, 0, 0);
    for (s32 i = 0; i < 6; i++) {
        *(f32*)(p + i * 0x10 + 0x0) = 1.0f;
        *(f32*)(p + i * 0x10 + 0x4) = 0.0f;
        *(f32*)(p + i * 0x10 + 0x8) = 0.0f;
        *(f32*)(p + i * 0x10 + 0xC) = 0.0f;
    }
    *(s32*)(p + 0x60) = 0x56;
    return p;
}

// 0x801CA7B0
// Writes the GX BP register (mask 0xFE000FE0, then 0x41000000 | value) selected by mode 0..7;
// other modes write nothing.
void fn_801CA7B0(u32 mode) {
    static const u16 kVal[8] = {0x100, 0x4A0, 0x420, 0x920, 0x360, 0x2A0, 0x420, 0x920};
    if (mode > 7) return;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x41000000u + kVal[mode];
}

}  // extern "C"
