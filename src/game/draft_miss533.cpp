#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void BufferFree(void* p);

void operator_delete(void* p);

extern u8 lbl_805FB1A0;
extern u8 lbl_805FB1A1;
}

extern "C" {

// 0x800DBCCC
// Frees the buffer at +0x4 and clears the pointer.
void GameCamera_FreeTransform(u8* arg0) {
    u8* buf = *(u8**)(arg0 + 0x4);
    if (buf != NULL) {
        BufferFree(buf);
        *(u8**)(arg0 + 0x4) = NULL;
    }
}

// 0x800DD85C
// For states 5..8: sets the state field at +0x8 for 6 and 7, then raises both global flags.
void fn_800DD85C(u8* arg0, s32 arg1) {
    if (arg1 <= 4 || arg1 >= 9) {
        return;
    }
    if (arg1 == 6) {
        *(s32*)(arg0 + 0x8) = 3;
    } else if (arg1 == 7) {
        *(s32*)(arg0 + 0x8) = 4;
    }
    lbl_805FB1A1 = 1;
    lbl_805FB1A0 = 1;
}

// 0x800CD9B0
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* Stitching_TileGrid_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x800DBBA4
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* FreeLookCamera_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x800DBBE4
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* CIFixed_DJ1_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x800DBC24
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* CIFixedPlayerTracking_DJ1_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

}  // extern "C"
