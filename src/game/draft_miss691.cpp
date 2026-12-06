// Small functions around 0x80027Axx-0x8008Axxx (batch miss691), verified against asm.
#include "types.h"

extern "C" {

u8*      fn_801B3308(void);
void     fn_801B3378(u8* p, u8* key);

void*    fn_802209D8(s32 kind);
s32      fn_80220A2C(void);
u32      fn_80220890(u8* data, s32 len);

u8*      fn_801ABF0C(u8* table, u32 hash, u8* key);
u8*      fn_801AC024(u8* table, u32 hash, u8* key, u8* prev);
void     ScreenNormToPixels(void* cam, const f32* pos, f32* outX, f32* outY);
s32      BrazierWand_IsNearScreenPoint(u8* cam, s32 x, s32 y);

extern f32 lbl_805FD194;     // 0x805FD194 (0.0f)

extern f32 lbl_805FD928;     // 0x805FD928 (0.0f)
}

extern "C" {

// 0x8004434C
// Per-frame state step: a latched flag at +0x45 returns the value at +0x46; otherwise
// a countdown at +0x4CC is advanced by farg0 and, when it runs out, a record is queued.
u8 PlayerChargeCallback_Poll(u8* arg0, f32 farg0) {
    if (*(u8*)(arg0 + 0x45) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        return *(u8*)(arg0 + 0x46);
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        f32 f2 = *(f32*)(arg0 + 0xDC);
        if (f2 > lbl_805FD194) {
            *(f32*)(arg0 + 0x50) = f2;
        }
    }
    if (*(u8*)(arg0 + 0xD8) != 0) {
        *(u8*)(arg0 + 0x44) = 1;
        fn_801B3378(fn_801B3308(), arg0 + 0x48);
        u8* r = (u8*)fn_802209D8(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 1;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)fn_80220890(r, 0x28);
        }
        return 1;
    }
    f32 cd = *(f32*)(arg0 + 0x4CC);
    if (!(cd >= lbl_805FD194)) {
        *(u8*)(arg0 + 0x44) = 1;
        fn_801B3378(fn_801B3308(), arg0 + 0x48);
        u8* r = (u8*)fn_802209D8(3);
        if (r != NULL) {
            *(s32*)(r + 0x4) = fn_80220A2C();
            *(s32*)(r + 0xC) = 0x28;
            *(s32*)(r + 0x24) = 0;
            *(s32*)(r + 0x14) = 0;
            *(s32*)(r + 0x14) = (s32)fn_80220890(r, 0x28);
        }
        return 0;
    }
    *(f32*)(arg0 + 0x4CC) = cd - farg0;
    return 0;
}

// 0x80059950
// Sets the scale at +0xB0 of the object at +0xA0: from the value at +0x638 when flag
// bit 2 of +0x838 is set, otherwise from the keyed entries of the table at +0x84.
void CharacterBase_UpdateAnimSpeed(u8* arg0) {
    if (*(s32*)(arg0 + 0x838) & 2) {
        *(f32*)(*(u8**)(arg0 + 0xA0) + 0xB0) = *(f32*)(arg0 + 0x638);
        return;
    }
    u8* x = *(u8**)(arg0 + 0xA4);
    if (x == NULL) {
        return;
    }
    u8* ent = *(u8**)x;
    if (ent == NULL) {
        return;
    }
    s32 idx = *(s32*)(ent + 0x4);
    u8* elem = NULL;
    if (idx > -1) {
        u8* q = *(u8**)ent;
        u8* base = *(u8**)q;
        elem = base + idx * 0x30;
    }
    s32 var_r0 = 0;
    if (elem != NULL) {
        var_r0 = *(s32*)(elem + 0x4);
    }
    if (var_r0 != 0) {
        u8* r30 = *(u8**)(arg0 + 0x84);
        if (r30 != NULL) {
            f32 f31 = *(f32*)r30;
            u8* key = *(u8**)(arg0 + 0xA0);
            u8* r6 = fn_801ABF0C(r30, 0xAF1BBABDu, key);
            while (r6 != NULL) {
                f31 = f31 * *(f32*)(r6 + 0x10);
                r6 = fn_801AC024(r30, 0xAF1BBABDu, key, r6);
            }
            u8* r3 = fn_801ABF0C(r30, 0xB26372C0u, key);
            if (r3 != NULL) {
                f31 = *(f32*)(r3 + 0x10);
            }
            *(f32*)(*(u8**)(arg0 + 0xA0) + 0xB0) = f31;
        }
    }
}

// 0x8008928C
// Scans 150 pointer slots at +0xF8 for entries of type 3, projects each one through
// ScreenNormToPixels and BrazierWand_IsNearScreenPoint, and keeps in *arg1 the candidate with the larger +8 value.
// Returns 1 when *arg1 is set.
s32 Brazier_FindSymbolAtWand(u8* arg0, u8** arg1) {
    if (arg1 == NULL) {
        return 0;
    }
    f32 spC = lbl_805FD928;
    f32 sp8 = lbl_805FD928;
    f32 pos[3];   // one block: ScreenNormToPixels reads the three floats through the pointer (loose locals need not be adjacent on the PC)
    for (s32 i = 0; i < 0x96; i++) {
        u8* temp3 = *(u8**)(arg0 + 0xF8 + i * 4);
        if (temp3 != NULL && *(s32*)(temp3 + 0x264) == 3) {
            u8* temp7 = *(u8**)(temp3 + 0x4);
            pos[0] = *(f32*)(temp7 + 0x0);
            pos[1] = *(f32*)(temp7 + 0x4);
            pos[2] = *(f32*)(temp7 + 0x8);
            ScreenNormToPixels(NULL, pos, &spC, &sp8);
            if (BrazierWand_IsNearScreenPoint(*(u8**)(arg0 + 0x354), (s32)spC, (s32)sp8) != 0) {
                u8* cur = *arg1;
                if (cur == NULL) {
                    *arg1 = temp3;
                } else {
                    f32 a = *(f32*)(*(u8**)(cur + 0x4) + 0x8);
                    f32 b = *(f32*)(*(u8**)(temp3 + 0x4) + 0x8);
                    if (a > b) {
                        *arg1 = temp3;
                    }
                }
            }
        }
    }
    return (*arg1 != NULL) ? 1 : 0;
}

}  // extern "C"
