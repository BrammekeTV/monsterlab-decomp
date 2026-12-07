// Tiny functions (<= 0x40 bytes) from the miss551 batch. Written by hand from the asm.
#include "types.h"

extern f32 lbl_805FD934;
extern f32 lbl_805FD940;

extern f32 lbl_805FDF1C;
extern f32 lbl_805FDF60;
extern f32 lbl_805FE258;

extern "C" u8* DistanceTrackRing_Delete(u8* p, s32 del);  // 0x800C52F0 (C++ linkage in small_800C.cpp)

extern "C" {

extern u8 lbl_80347440[];

void GameFlowSignal(s32 id, s32 arg1, s32 arg2);            // 0x8000C7F4

u32 TrackPieceGroups_GetEntry(u8* a3, s32 a4);                            // 0x800C2618
u8* TrackPieceGroups_PickFreeInEntry(u8* p);                                     // 0x800C2028 (defined in draft_800Cd.cpp)
void operator_delete(void* p);                              // 0x801D426C

u8* StitchingTileSetPool_PickKind(u8* p, u8* q, s32 limit);                   // 0x800CD7D8

// 0x80087EB8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FD934, signals the game flow.
void Brazier_UpdateSuccess(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FD934) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

// 0x80087EFC
// Adds dt to the timer at +0x8c; when it reaches lbl_805FD940, signals the game flow.
void Brazier_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FD940) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

// 0x8009B780
// Looks up the entry at index 1 via TrackPieceGroups_GetEntry and passes it to TrackPieceGroups_PickFreeInEntry.
void fn_8009B780(u8* p) {
    TrackPieceGroups_PickFreeInEntry((u8*)(uintptr_t)TrackPieceGroups_GetEntry(p, 1));
}


// 0x800A9658
// Adds dt to the timer at +0x8c; when it reaches lbl_805FDF1C, signals the game flow.
void GrowJuice_UpdateSuccess(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FDF1C) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

// 0x800A97C8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FDF60, signals the game flow.
void GrowJuice_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FDF60) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

// 0x800BB5E8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FE258, signals the game flow.
void MysticBrew_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FE258) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}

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
