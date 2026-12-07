// Small functions around 0x8002C6xx, 0x8004ECxx, 0x8008Dxxx, 0x8009Axxx and 0x8011-0x8012xxxx:
// record start/state helpers, flag setters on the sub-object, float range tests and the
// reset helpers for four 0x10-byte float triples.
#include "types.h"
#include "game/part.h"

typedef u8* (*VGetFn)(u8* self);                      // virtual getter at vtable+0xC

extern "C" {

void Entity_Prop_Activate(u8* p, s32 a1);                      // 0x80069638
void Entity_CompositeCharacterPart_PlayAbilityEffects(u8* p);                              // 0x8004E8E8
void AttachedEffects_ReleaseAll(u8* p, s32 flag);                    // 0x801ED050

extern f32 lbl_805FD670;                              // 0x805FD670 (float)

extern f32 lbl_803462C8;                              // 0x803462C8 (float)
extern f32 lbl_805FDC50;                              // 0x805FDC50 (float, 0.0)
extern f32 lbl_803E6B90[3];                           // 0x803E6B90

extern f32 lbl_803E6BB0[3];                           // 0x803E6BB0
extern f32 lbl_803E6BC0[3];                           // 0x803E6BC0
extern f32 lbl_803E6BD0[3];                           // 0x803E6BD0
extern f32 lbl_805FED20;                              // 0x805FED20 (float)
extern f32 lbl_805FED24;                              // 0x805FED24 (float)

extern f32 lbl_805FED30;                              // 0x805FED30 (float)
extern f32 lbl_805FED40;                              // 0x805FED40 (float)
extern f32 lbl_805FED48;                              // 0x805FED48 (float)
extern f32 lbl_805FED4C;                              // 0x805FED4C (float)
extern f32 lbl_805FED50;                              // 0x805FED50 (float)
extern f32 lbl_805FED54;                              // 0x805FED54 (float)
}

extern "C" {

// 0x8004EC00
// Sets (state byte at +0x38F != 0) or clears the 0x2 flag on the child objects of p, applies
// the 0x8000 flag on p's sub-record, and clears the sub-state when the flag is off.
void Entity_CompositeCharacterPart_Activate(u8* p, s32 arg1) {
    Entity_Prop_Activate(p, arg1);
    if (*(u8*)(p + 0x38f) != 0) {
        if ((*(VGetFn*)(*(u8**)p + 0xc))(p) != NULL) {
            u8* q = (*(VGetFn*)(*(u8**)p + 0xc))(p);
            *(s32*)(q + 0x8) |= 2;
        }
        u8* sub = *(u8**)(p + 0x4);
        *(s32*)(sub + 0x20) |= 2;
        Entity_CompositeCharacterPart_PlayAbilityEffects(p);
    } else {
        if ((*(VGetFn*)(*(u8**)p + 0xc))(p) != NULL) {
            u8* q = (*(VGetFn*)(*(u8**)p + 0xc))(p);
            *(s32*)(q + 0x8) &= ~2;
        }
        u8* sub = *(u8**)(p + 0x4);
        *(s32*)(sub + 0x20) &= ~2;
        AttachedEffects_ReleaseAll(p + 0x94, 0);
        *(u8*)(p + 0x38e) = 0;
    }
    u8* s = *(u8**)(p + 0x4);
    *(s32*)(s + 0x20) |= 0x8000;
}

// 0x800771F8
// Returns 1 when the float at +0x10 is greater than the threshold constant.
s32 fn_800771F8(u8* p) {
    return *(f32*)(p + 0x10) > lbl_805FD670;
}

// 0x80099AD8
// Returns 1 when the float global lbl_803462C8 is greater than 0.0.
s32 fn_80099AD8(void) {
    return lbl_803462C8 > lbl_805FDC50;
}

// 0x8011EA00
// Resets the float triple lbl_803E6B90: [0] = [2] = first constant, [1] = second constant.
void fn_8011EA00(void) {
    lbl_803E6B90[0] = lbl_805FED20;
    lbl_803E6B90[1] = lbl_805FED24;
    lbl_803E6B90[2] = lbl_805FED20;
}

// 0x80120A8C
// Resets the float triple lbl_803E6BB0 (same pattern as fn_8011EA00).
void fn_80120A8C(void) {
    lbl_803E6BB0[0] = lbl_805FED30;
    lbl_803E6BB0[1] = lbl_805FED40;
    lbl_803E6BB0[2] = lbl_805FED30;
}

// 0x80120D14
// Resets the float triple lbl_803E6BC0 (same pattern as fn_8011EA00).
void fn_80120D14(void) {
    lbl_803E6BC0[0] = lbl_805FED48;
    lbl_803E6BC0[1] = lbl_805FED4C;
    lbl_803E6BC0[2] = lbl_805FED48;
}

// 0x80120DA0
// Resets the float triple lbl_803E6BD0 (same pattern as fn_8011EA00).
void fn_80120DA0(void) {
    lbl_803E6BD0[0] = lbl_805FED50;
    lbl_803E6BD0[1] = lbl_805FED54;
    lbl_803E6BD0[2] = lbl_805FED50;
}

}  // extern "C"
