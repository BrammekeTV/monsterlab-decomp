// Tiny functions (<= 0x40 bytes) from the miss551 batch. Written by hand from the asm.
#include "types.h"

extern "C" u8* DistanceTrackRing_Delete(u8* p, s32 del);  // 0x800C52F0 (C++ linkage in small_800C.cpp)

extern "C" {

u32 TrackPieceGroups_GetEntry(u8* a3, s32 a4);                            // 0x800C2618
u8* TrackPieceGroups_PickFreeInEntry(u8* p);                                     // 0x800C2028 (defined in draft_800Cd.cpp)
void operator_delete(void* p);                              // 0x801D426C

// 0x8009B780
// Looks up the entry at index 1 via TrackPieceGroups_GetEntry and passes it to TrackPieceGroups_PickFreeInEntry.
void fn_8009B780(u8* p) {
    TrackPieceGroups_PickFreeInEntry((u8*)(uintptr_t)TrackPieceGroups_GetEntry(p, 1));
}


}  // extern "C"
