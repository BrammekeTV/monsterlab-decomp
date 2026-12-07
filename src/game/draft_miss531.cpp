#include "types.h"

extern "C" {
void  operator_delete(void* p);
void  TextureRelease(void* tex);

void  AstralObstacleList_PlaceRandomFree(s32 a, u8* b, u8* obj);                       // 0x8009BBCC

s32   fn_800C2AB0(u8* p, u8* v);                                // 0x800C2AB0 (signature guessed from call)
u8*   TrackRing_GetCurrentPiece(u8* p);                                       // 0x800C2FF0

u8*   section_Delete(u8* p, s32 del);                              // 0x80116C04

extern f32 lbl_805FFAB8;  // 0x805FFAB8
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

// 0x8011EA6C
// Deleting destructor: releases the sub-object via section_Delete, frees arg0 if del > 0. Returns arg0.
u8* QuestLogBook_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        section_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8011EC6C
// Drops one reference on the texture at +0x30 (releasing it at zero) and clears the pointer.
void QuestLogBook_Close(u8* arg0) {
    u8* tex = *(u8**)(arg0 + 0x30);
    if (tex != NULL) {
        s32 refs = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = refs;
        if (refs == 0) {
            TextureRelease(tex);
        }
        *(u8**)(arg0 + 0x30) = NULL;
    }
}

// 0x801ACC48
// Initialises the record from the source object arg1 (fields +0, +4, +8) and the int arg2.
void CollisionPrimitive_Init(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x2c) = *(s32*)(arg1 + 0x4);
    *(s32*)(arg0 + 0xc) = *(s32*)(arg1 + 0x0);
    *(u8**)(arg0 + 0x8) = arg1;
    *(u8**)(arg0 + 0x30) = *(u8**)(arg1 + 0x8);
    *(s32*)(arg0 + 0x10) = arg2;
    *(f32*)(arg0 + 0x14) = lbl_805FFAB8;
    *(f32*)(arg0 + 0x18) = lbl_805FFAB8;
    *(f32*)(arg0 + 0x1c) = lbl_805FFAB8;
    *(s32*)(arg0 + 0x34) = -1;
    *(u8*)(arg0 + 0x38) = 1;
}

}  // extern "C"
