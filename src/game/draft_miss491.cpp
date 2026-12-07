// Small functions from the miss491 batch: deleting destructors and teardown helpers,
// save/world-state queries, a projectile fire helper and two resets of global tables.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*DestroyFn)(void* obj, s32 del);

extern "C" {
void  operator_delete(void* p);                                 // 0x801D426C

void  Stitching_Objects_Clear(u8* p);                                       // 0x800C7620
u8*   fn_800C6CA4(u8* p, s32 del);                              // 0x800C6CA4
u8*   Stitching_Objects_DeletingDtor(u8* p, s32 del);                              // 0x800C82C0
void  __destroy_arr(void* arr, DestroyFn dtor, u32 size, u32 count); // 0x8032F2E0

void  fn_800C2174(u8* a3, void* a4, s32 a5);                    // 0x800C2174

extern u8  gWorldState[];                                       // 0x803E6D00

extern u8  gAstralObstacleList[];                                      // 0x803C6B60
extern u8  lbl_803C6B90[];                                      // 0x803C6B90

extern s32 lbl_805FDCB0;                                        // 0x805FDCB0
extern s32 lbl_805FDCB4;                                        // 0x805FDCB4
extern s32 lbl_805FDCB8;                                        // 0x805FDCB8
extern s32 lbl_805FDCBC;                                        // 0x805FDCBC
extern s32 lbl_805FDCC0;                                        // 0x805FDCC0
extern s32 lbl_805FDCC8;                                        // 0x805FDCC8

extern f32 lbl_805FDCCC;                                        // 0x805FDCCC (float constant)
extern f32 lbl_805FDCE0;                                        // 0x805FDCE0 (float constant)

// 0x800D7FB0
// Deleting destructor with no teardown: frees p if del > 0.
u8* fn_800D7FB0(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}

// 0x8010FD2C
// Deleting destructor: clears the word at +0x4 if set, frees if del > 0.
u8* book_Delete(u8* p, s32 del) {
    if (p != NULL) {
        if (*(s32*)(p + 0x4) != 0) *(s32*)(p + 0x4) = 0;
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x8009BD6C
// Resets the float triple at lbl_803C6B90 and registers six entries in the table at gAstralObstacleList.
void AstralObstacleList_Init(void) {
    *(f32*)(lbl_803C6B90 + 0x0) = lbl_805FDCCC;
    *(f32*)(lbl_803C6B90 + 0x4) = lbl_805FDCE0;
    *(f32*)(lbl_803C6B90 + 0x8) = lbl_805FDCCC;
    fn_800C2174(gAstralObstacleList,        &lbl_805FDCB0, 1);
    fn_800C2174(gAstralObstacleList + 0x8,  &lbl_805FDCB4, 1);
    fn_800C2174(gAstralObstacleList + 0x10, &lbl_805FDCB8, 1);
    fn_800C2174(gAstralObstacleList + 0x18, &lbl_805FDCBC, 1);
    fn_800C2174(gAstralObstacleList + 0x20, &lbl_805FDCC0, 2);
    fn_800C2174(gAstralObstacleList + 0x28, &lbl_805FDCC8, 1);
}

// 0x80065F40
// Returns bit 12 of the word at +0x838 of the world block's +0x8 sub-object. The asm also computes a
// squared distance from the object's position at +0x4 to a world point, but that result is dead
// (only cr0 from the final extrwi. is used). The bit is left in cr0 in the original, not in r3.
s32 fn_80065F40(u8* p) {
    (void)p;
    u8* world = *(u8**)gWorldState;
    u32 flags = *(u32*)(*(u8**)(world + 0x8) + 0x838);
    return (s32)((flags >> 12) & 1);
}

}  // extern "C"
