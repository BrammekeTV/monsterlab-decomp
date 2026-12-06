// Small functions from the draft batch miss521: deleting destructors, a per-object update wrapper,
// a few record lookups and float table fills, and registration of global objects.
#include "types.h"

// fn_800C52F0 is defined with C linkage in small_800C.cpp.
extern "C" u8* fn_800C52F0(u8* p, s32 del);                   // 0x800C52F0 (deleting dtor)

extern "C" {
void     operator_delete(void* p);

u8*      GameEntity_Delete(u8* p, s32 del);                   // 0x80062CE0 (deleting dtor)
void     ExperimentBase_UpdateHints(u8* p, f32 dt);                    // 0x800704AC
void     Brazier_UpdateHud(u8* p, f32 dt);                    // 0x80088BC0
void     BrazierWand_UpdateOrientation(u8* p, f32 dt);                    // 0x8008BA80
void     Brazier_UpdateWandAim(u8* p, f32 dt);                    // 0x80088004

extern f32 lbl_805FCAB0;   // 0x805FCAB0 (float constant, scale factor)

extern u32 lbl_805F8C78[]; // 0x805F8C78 (two record tags)
}

extern "C" {

// 0x8009BE68
// Deleting destructor: base dtor (fn_800C52F0) on the object, then frees it if del > 0. Returns the object.
u8* fn_8009BE68(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        fn_800C52F0(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80087B70
// Per-frame update: runs the base update, the sub-update at +0x354 when that flag is set, then the tail update.
void Brazier_UpdateHints(u8* arg0, f32 farg0) {
    ExperimentBase_UpdateHints(arg0, farg0);
    Brazier_UpdateHud(arg0, farg0);
    s32 flag = *(s32*)(arg0 + 0x354);
    if (flag != 0) {
        // The flag value is still in r3 when the original calls BrazierWand_UpdateOrientation.
        BrazierWand_UpdateOrientation((u8*)(uintptr_t)flag, farg0);
    }
    Brazier_UpdateWandAim(arg0, farg0);
}

// 0x800CD6E0
// Returns 1 when the object's record at +0x9C has the tag of either of the two global tags, else 0.
s32 fn_800CD6E0(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0x9C);
    u32 tag = (rec != NULL) ? *(u32*)(rec + 0x8) : 0U;
    if (lbl_805F8C78[0] == tag) {
        return 1;
    }
    if (lbl_805F8C78[1] == tag) {
        return 1;
    }
    return 0;
}

// 0x800296C4
// Sets the object's index field at +0x124 and its four bounds (+0x1C..+0x28) from the two corner points
// arg1 and arg2, shrunk by half the size stored in the owner record at +0x104 (+0x74 width, +0x78 height).
void BugCatchTarget_SetBounds(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    *(s32*)(arg0 + 0x124) = arg3;
    u8* owner = *(u8**)(arg0 + 0x104);
    *(f32*)(arg0 + 0x1C) = *(f32*)(arg1 + 0x0) + (*(f32*)(owner + 0x74) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg2 + 0x0) - (*(f32*)(owner + 0x74) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x4) + (*(f32*)(owner + 0x78) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg2 + 0x4) - (*(f32*)(owner + 0x78) * lbl_805FCAB0);
}

// 0x8006D250
// Deleting destructor: base dtor (GameEntity_Delete) on the object if non-null, then frees it when del > 0. Returns the object.
u8* fn_8006D250(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
