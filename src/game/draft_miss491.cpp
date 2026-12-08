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

extern u8  gWorldState[];                                       // 0x803E6D00

// 0x800D7FB0
// Deleting destructor with no teardown: frees p if del > 0.
u8* fn_800D7FB0(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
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
