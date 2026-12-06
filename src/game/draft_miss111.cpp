#include "types.h"

extern void* lbl_805FBBAC;               // 0x805FBBAC (voice SFX handle)

// Log strings (0x803829F8 base + offset, see UIElement_CreateBaseRefused).
extern const char lbl_803826A8[];        // 0x803826A8 (log string)
extern const char lbl_803826E8[];        // 0x803826E8 (log string)

extern const char lbl_80382898[];        // 0x80382898 (log string)

extern "C" {
s32 PlaySoundAt(void* sound, int a, const void* pos, int b);  // 0x80209ABC

void fn_8018D370(const char* fmt, ...);                       // 0x8018D370 (debug log)
u8*  fn_8019552C(u8* a3, s32 a4);                              // 0x8019552C (leaf)
s32 fn_8019555C(u8* a3);                                      // 0x8019555C (leaf)

void* fn_801D40E0(s32 n);                                     // 0x801D40E0
const char* FormatHashString(u32 hash);                            // 0x801EB708

void* fn_80209814(void* v);                                   // 0x80209814
void fn_8020A398(s32 handle);                                 // 0x8020A398

}

extern "C" {

// 0x801DA798
void* fn_801DA798(void* p) {
    u8* obj = (u8*)p;
    u8* tbl = *(u8**)(obj + 0x5C);
    if (tbl == NULL) {
        return NULL;
    }
    return *(void**)(tbl + *(s32*)(obj + 0x50) * 4);
}

// 0x80199B68
// Stops the looping SFX in slot 0x14C, then starts arg1 as a looping sound if its loop flag is set.
void UIScreen_PlayLoopingSoundFX(u8* arg0, u8* arg1) {
    s32 handle = *(s32*)(arg0 + 0x14C);
    void* v;

    if (handle != -1) {
        fn_8020A398(handle);
        *(s32*)(arg0 + 0x14C) = -1;
    }
    if (arg1 == NULL) {
        fn_8018D370(lbl_803826A8);
        return;
    }
    if (*(u8*)(arg1 + 0x5) & 1) {
        if (lbl_805FBBAC == NULL) {
            v = fn_801D40E0(1);
            if (v != NULL) {
                v = fn_80209814(v);
            }
            lbl_805FBBAC = v;
        }
        *(s32*)(arg0 + 0x14C) = PlaySoundAt(arg1, 0, NULL, 0);
        return;
    }
    fn_8018D370(lbl_803826E8);
}

// 0x8019A9EC
void UIActivationGrid_SetIndex(u8* arg0, s32 arg1) {
    s32 d = *(s32*)(arg0 + 0x8);
    if (d != 0) {
        *(s32*)(arg0 + 0xC) = arg1 / d;
        *(s32*)(arg0 + 0x10) = arg1 % d;
    }
}

// 0x8019ADFC
// Index of the hash arg1 in the sound list at arg0+0x4; logs the hash name and returns -1 if absent.
s32 UISoundList_FindSound(u8* arg0, u32 arg1) {
    u8* list = *(u8**)(arg0 + 0x4);
    s32 i = 0;

    while (i < fn_8019555C(list)) {
        u8* ent = fn_8019552C(list, i);
        if (*(u32*)ent == arg1) {
            return i;
        }
        i++;
    }
    fn_8018D370(lbl_80382898, FormatHashString(arg1));
    return -1;
}

// 0x8019C6DC
// Component-wise scales the three vector slots of arg0 by the float triple arg1.
void Mtx33ScaleRows(u8* arg0, const f32* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * arg1[0];
    *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) * arg1[1];
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) * arg1[2];
}

}  // extern "C"
