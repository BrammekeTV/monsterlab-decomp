#include <stdint.h>
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

// Data labels (global scope, same linkage as the other files that name them).
extern u8* gEventTargetList;      // list of event targets, written by fn_80126878
extern u8 lbl_804DD0F0[];     // global object handle for BumpPool_StaticInit
extern u8 gBumpPoolBlock[];     // bump pool block (see fn_801EE144)
extern u8 lbl_803E6CE0[];     // 12-byte float block written by fn_80126878
extern f32 lbl_805FEE98;      // float constant (fn_80126878)
extern f32 lbl_805FEEA0;      // float constant (fn_80126878)
extern f32 lbl_805FFCB0;      // float constant (fn_801C37F4)
extern f32 lbl_805FFCB4;      // float constant (fn_801C37F4)

typedef void (*VFnObj)(u8*);

extern "C" {
void __register_global_object(void* obj, void (*dtor)(void*), void* handle);

void ExWorldTrackItem_Reset(u8* p);
void EventTargetList_Reset(u8* arg0);
void UIFree(void* p);
void* MemAllocCounted(s32 n);

void fn_801EE144(u8* p);
void* fn_801EE160(u8* p, s32 del);       // 0x801EE160, dtor of the gBumpPoolBlock pool
}

extern "C" {

// 0x801A7E4C
s32 UIGridHighlight_Destroy(u8* arg0) {
    u8* temp;

    temp = *(u8**)(arg0 + 0x190);
    if (temp != NULL) {
        (*(VFnObj*)(*(u8**)(temp + 0x138) + 0x14))(temp);
    }
    UIFree(arg0);
    return 0;
}

// 0x80126878
void fn_80126878(void) {
    u8* var;

    *(f32*)(lbl_803E6CE0 + 0x0) = lbl_805FEE98;
    *(f32*)(lbl_803E6CE0 + 0x4) = lbl_805FEEA0;
    *(f32*)(lbl_803E6CE0 + 0x8) = lbl_805FEE98;
    var = (u8*)MemAllocCounted(0x150);
    if (var != NULL) {
        EventTargetList_Reset(var);
    }
    gEventTargetList = var;
}

// 0x801EFFFC
// Copies the name in arg1 into a 0x40-byte stack buffer up to NUL or ']', then sets
// the flags word at +0x8 to 0x3FFFF.
void fn_801EFFFC(u8* arg0, u8* arg1) {
    u8 buf[0x40];
    u8* dst;
    u8* limit;
    u8* src;
    s8 c;

    src = arg1;
    dst = buf;
    limit = buf + 0x3F;
    for (;;) {
        c = (s8)*src;
        src += 1;
        if (c == 0 || c == 0x5D) {
            break;
        }
        *dst = (u8)c;
        dst += 1;
        if (dst >= limit) {
            break;
        }
    }
    *dst = 0;
    *(s32*)(arg0 + 0x8) = 0x3FFFF;
}

// 0x8009E260
void AstralPickUp_Reset(u8* arg0) {
    ExWorldTrackItem_Reset(arg0);
    if (GetPropCurrentState((u32)(uintptr_t)arg0) != 0) {
        SetPropState(arg0, 0U, 0);
    }
}

// 0x801C37F4
void fn_801C37F4(u8* arg0) {
    *(u8*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(u8*)(arg0 + 0x28) = 0;
    *(u8*)(arg0 + 0x29) = 0;
    *(u8*)(arg0 + 0x0) = 1;
    *(u8*)(arg0 + 0x1) = 0;
    *(u8*)(arg0 + 0x2) = 0;
    *(u8*)(arg0 + 0x3) = 0;
    *(u8*)(arg0 + 0x4) = 0;
    *(u8*)(arg0 + 0x5) = 0;
    *(u8*)(arg0 + 0x6) = 1;
    *(f32*)(arg0 + 0x8) = lbl_805FFCB0;
    *(f32*)(arg0 + 0xC) = lbl_805FFCB4;
}

// 0x801EFC2C
// Initialises the bump pool at gBumpPoolBlock and registers its destructor.
void BumpPool_StaticInit(void) {
    fn_801EE144(gBumpPoolBlock);
    __register_global_object(gBumpPoolBlock, (void (*)(void*))fn_801EE160, lbl_804DD0F0);
}

}  // extern "C"
