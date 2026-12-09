// Tiny functions (<= 0x40 bytes) from the miss551 batch. Written by hand from the asm.
#include "types.h"

extern "C" u8* DistanceTrackRing_Delete(u8* p, s32 del);  // 0x800C52F0 (C++ linkage in small_800C.cpp)

extern "C" {

extern u8 lbl_80347440[];

void operator_delete(void* p);                              // 0x801D426C

u8* StitchingTileSetPool_PickKind(u8* p, u8* q, s32 limit);                   // 0x800CD7D8

// 0x800CD788
// Dispatch: if the table entry for p's index is above q's count, forwards to StitchingTileSetPool_PickKind; otherwise
// calls slot 0x18 of the object at p+0xc. UNCERTAIN: return type and slot signature are guessed.
s32 fn_800CD788(u8* p, u8* q) {
    s32 idx = *(s32*)(p + 0x14);
    s32 limit = *(s32*)(q + 0x8) - 1;
    if (limit < *(s32*)(lbl_80347440 + idx * 4)) return (s32)(intptr_t)StitchingTileSetPool_PickKind(p, q, limit); // lint:ok (returns a pointer in the original)
    return ((s32(*)(u8*, u8*, s32))(*(void**)(*(u8**)(p + 0xc) + 0x18)))(p, q, limit);
}

}  // extern "C"
