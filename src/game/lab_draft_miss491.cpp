// Functions of src/game/draft_miss491.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Small functions from the miss491 batch: deleting destructors and teardown helpers,
// save/world-state queries, a projectile fire helper and two resets of global tables.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*DestroyFn)(void* obj, s32 del);

extern "C" {
void  operator_delete(void* p);                                 // 0x801D426C
u8*   UI_801B3308(void);                                        // 0x801B3308
void  UI_801B3378(u8* p, u8* key);                              // 0x801B3378
u8*   fn_801F6238(u8* p, s32 del);                              // 0x801F6238
u8*   fn_801F81E0(u8* p, s32 del);                              // 0x801F81E0
u8*   fn_801F9598(u8* p, s32 del);                              // 0x801F9598
u8*   fn_801FA048(u8* p, s32 del);                              // 0x801FA048
u8*   Challenge_Delete(u8* p, s32 del);                              // 0x800216B8
void  fn_801ABC50(void* h);                                     // 0x801ABC50
void  fn_800C7620(u8* p);                                       // 0x800C7620
u8*   fn_800C6CA4(u8* p, s32 del);                              // 0x800C6CA4
u8*   fn_800C82C0(u8* p, s32 del);                              // 0x800C82C0
void  __destroy_arr(void* arr, DestroyFn dtor, u32 size, u32 count); // 0x8032F2E0
void  LimbRelease(u8* p);                                       // 0x8003DCE0
void  CharacterSetLimb(u8* p, s32 idx, void* elem);                  // 0x8004C718
void  CharacterBase_Die(u8* p);                                       // 0x8005C480 (no repo prototype; result unused)
void  Fighter_Delete(u8* p, s32 del);                              // 0x8020E59C
u8*   SaveGetCurrentMonster(u8* s);                             // 0x8022E170
void  Challenge_PlayChatter2(void);                                        // 0x80023160
void* AiCharacterFindNearestTarget(u8* p);                                       // 0x80060A28
void  fn_800C2174(u8* a3, void* a4, s32 a5);                    // 0x800C2174

extern u8  gWorldState[];                                       // 0x803E6D00
extern u8  lbl_80357880[];                                      // 0x80357880
extern u8  lbl_803C6B60[];                                      // 0x803C6B60
extern u8  lbl_803C6B90[];                                      // 0x803C6B90
extern u8* lbl_805FAFD8;                                        // 0x805FAFD8
extern u8* lbl_805FBBE0;                                        // 0x805FBBE0
extern s32 lbl_805FDCB0;                                        // 0x805FDCB0
extern s32 lbl_805FDCB4;                                        // 0x805FDCB4
extern s32 lbl_805FDCB8;                                        // 0x805FDCB8
extern s32 lbl_805FDCBC;                                        // 0x805FDCBC
extern s32 lbl_805FDCC0;                                        // 0x805FDCC0
extern s32 lbl_805FDCC8;                                        // 0x805FDCC8
extern f32 lbl_805FCDBC;                                        // 0x805FCDBC (float constant, 0.0)
extern f32 lbl_805FCDE0;                                        // 0x805FCDE0 (float constant, 0.5)
extern f32 lbl_805FDCCC;                                        // 0x805FDCCC (float constant)
extern f32 lbl_805FDCE0;                                        // 0x805FDCE0 (float constant)











// 0x8011712C
// Fills the monster-index block at arg0 from the current save: clears four words and +0x50, stores the
// current monster, finds its slot in the list at lbl_805FBBE0+0xA30 (count at +0x6B8, -1 if absent),
// and stores the save word at +0x10E8 plus slot+1.
void CreaturesBook_Open(u8* p) {
    *(s32*)(p + 0x24) = 0;
    *(s32*)(p + 0x28) = 0;
    *(s32*)(p + 0x38) = 0;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x50) = 0;
    u8* cur = SaveGetCurrentMonster(lbl_805FBBE0);
    *(u8**)(p + 0x20) = cur;
    u8* list = lbl_805FBBE0 + 0xA30;
    s32 count = *(s32*)(list + 0x6B8);
    s32 slot = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u8**)(list + i * 4) == cur) {
            slot = i;
            break;
        }
    }
    *(s32*)(p + 0x2C) = slot;
    *(s32*)(p + 0x30) = slot;
    s32 saved = *(s32*)(lbl_805FBBE0 + 0x10E8);
    *(s32*)(p + 0x34) = saved;
    *(s32*)(p + 0x8) = saved;
    *(s32*)(p + 0x4) = slot + 1;
}

}  // extern "C"
