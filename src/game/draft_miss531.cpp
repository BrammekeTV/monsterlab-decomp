#include "types.h"

extern "C" {

void  AstralObstacleList_PlaceRandomFree(s32 a, u8* b, u8* obj);                       // 0x8009BBCC

}

extern "C" {

// 0x8009C254
// Forwards to AstralObstacleList_PlaceRandomFree unless the key of arg1's sub-object is one of two special values.
void AstralTrack_OnPieceAdded(u8* arg0, u8* arg1) {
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

}  // extern "C"
