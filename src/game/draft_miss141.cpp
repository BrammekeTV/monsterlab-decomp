#include "types.h"

extern u8 gScriptCtx[];
extern u8 lbl_805FB1A1;

extern f32 lbl_805FEA54;

extern "C" {

s32 fn_801ED538(u8* p);
void* EntityHandle_Resolve(void* anim, s32 a);
u8* AnimDefFindByHandle(u8* defs, s32 idx);

void BufferFree(void* p);

// 0x800E4CB0
// Looks up the anim for the handle at +0x58; if an index is set at +0x5C, flags the item and fires the state callbacks.
void fn_800E4CB0(u8* arg0) {
    s32 handle;
    u8* anim;
    u8* item;
    u8* b;
    handle = fn_801ED538(arg0 + 0x58);
    anim = (u8*)EntityHandle_Resolve(&handle, 0);
    if (anim != NULL) {
        if (*(s32*)(arg0 + 0x5C) != 0) {
            item = AnimDefFindByHandle(*(u8**)(*(u8**)(anim + 0x9C) + 0x48), *(s32*)(arg0 + 0x5C));
            *(s32*)(item + 0xC) |= 0x10000;
            (*(void (**)(u8*, s32))(*(u8**)anim + 0x84))(anim, *(s32*)(arg0 + 0x5C));
            lbl_805FB1A1 = 0;
            b = *(u8**)(gScriptCtx + 0x4);
            (*(void (**)(u8*))(*(u8**)b + 0x10))(b);
        }
        (*(void (**)(u8*, f32))(*(u8**)anim + 0x90))(anim, lbl_805FEA54);
    }
}

// 0x801ACB98
// Clears the count at +0x0 and frees the buffer at +0x4 if present.
void fn_801ACB98(u8* arg0) {
    if (*(s32*)(arg0 + 0x0) != 0) {
        *(s32*)(arg0 + 0x0) = 0;
    }
    if (*(void**)(arg0 + 0x4) != NULL) {
        BufferFree(*(void**)(arg0 + 0x4));
        *(void**)(arg0 + 0x4) = NULL;
    }
}

}  // extern "C"
