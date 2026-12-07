#include "types.h"

extern "C" {

void  AstralObstacleList_PlaceRandomFree(s32 a, u8* b, u8* obj);                       // 0x8009BBCC

s32   fn_800C2AB0(u8* p, u8* v);                                // 0x800C2AB0 (signature guessed from call)
u8*   TrackRing_GetCurrentPiece(u8* p);                                       // 0x800C2FF0

}

extern "C" {

// 0x8009C254
// Forwards to AstralObstacleList_PlaceRandomFree unless the key of arg1's sub-object is one of two special values.
void fn_8009C254(u8* arg0, u8* arg1) {
    u8* sub = *(u8**)(arg1 + 0x9c);
    u32 key = (sub != NULL) ? *(u32*)(sub + 0x8) : 0;
    if (key + 0x71590000u == 0x54dau) {
        return;
    }
    sub = *(u8**)(arg1 + 0x9c);
    key = (sub != NULL) ? *(u32*)(sub + 0x8) : 0;
    if (key - 0x05b00000u == 0xc2d7u) {
        return;
    }
    AstralObstacleList_PlaceRandomFree(*(s32*)(arg0 + 0x60), arg1, arg0);
}

// 0x8009F894
// Returns 0 if the value at arg0 already equals arg1, otherwise stores arg1 via fn_800C2AB0.
s32 fn_8009F894(u8* arg0, u8* arg1) {
    if (TrackRing_GetCurrentPiece(arg0) == arg1) {
        return 0;
    }
    return fn_800C2AB0(arg0, arg1);
}

}  // extern "C"
