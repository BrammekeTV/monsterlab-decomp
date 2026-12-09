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

// 0x800D7FB0
// Deleting destructor with no teardown: frees p if del > 0.
u8* fn_800D7FB0(u8* p, s32 del) {
    if (p != NULL && del > 0) operator_delete(p);
    return p;
}

}  // extern "C"
