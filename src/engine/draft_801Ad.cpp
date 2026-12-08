// UI slider / entity element functions in 0x801A2Fxx-0x801A44xx.
#include "types.h"

typedef void (*VFn)(void*);

extern "C" {

u8*    fn_801B70F8(u8* a3, s32 a4);                          // 0x801B70F8
void*  EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198
void   EntityHandle_Pack(u8* anim, u8* child);                 // 0x801B72A0

// 0x801A3010
// Swaps the child at +0x140: releases the old one (slot 0x3C, flag cleared via fn_801B70F8), then
// readies the new one (slot 0x38, fn_801B70F8 with 1) and stores it. Returns 0.
s32 UIEntity_SwapEntity(void* obj, void* data) {
    u8* arg0 = (u8*)obj;
    u8* arg1 = (u8*)data;
    if (EntityHandle_Resolve(arg0 + 0x140, 0) != NULL) {
        void* old = EntityHandle_Resolve(arg0 + 0x140, 0);
        (*(VFn*)(*(u8**)old + 0x3C))(old);
        fn_801B70F8((u8*)EntityHandle_Resolve(arg0 + 0x140, 0), 0);
    }
    if (arg1 != NULL) {
        (*(VFn*)(*(u8**)arg1 + 0x38))(arg1);
        fn_801B70F8(arg1, 1);
    }
    EntityHandle_Pack((u8*)(arg0 + 0x140), (u8*)arg1);
    return 0;
}

}  // extern "C"
