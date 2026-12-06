// Small state cells and tests, fourteenth round of leaves: byte and int cell tests, flag resets, store-through
// functions, range tests, indexers into the script signature table, and three that show or hide a UI group by
// hash (the hashes are left as numbers until the groups are named). The cells keep their lbl_ names.
#include "types.h"

extern "C" void UIGroup_DisableHitTest(u32);
extern "C" void UIGroup_EnableHitTest(u32);
extern "C" void fn_80151264(void);
extern "C" void fn_80116EF0(u8*, s32);
extern "C" void Challenge_PlayChatter0(void);

extern u8  lbl_805FB069;
extern u8  lbl_805FB524;
extern u8  lbl_805FBB10[];
extern u8  lbl_805FBB11[];
extern u8  lbl_805FBB54[];
extern s32 lbl_805FBB58;
extern s32 lbl_805FBB5C;
extern s32 lbl_805FB550;
extern s32 lbl_805FB554;
extern u32 lbl_805FB854;
extern u8  lbl_805FB8A8[];
extern u8  lbl_805FB710[];
extern u8  gScriptSigs[];
extern u8  lbl_80600610[];
extern u8  lbl_80600614[];
extern f32 lbl_805FD378;
extern f32 lbl_805FD37C;
extern void* lbl_805FB0DC;
extern u8  lbl_805FB0E0;
extern u8  lbl_805FB0E1;
extern u8  lbl_805FB0E3[];
extern s32 lbl_805FB0E8;
extern u8* lbl_805FB0F8;
extern u8  lbl_805F8310;
extern s32 lbl_805FAFBC;
extern s32 lbl_805F9800;
extern s32 lbl_805F9804;
extern s32 lbl_805F9808;
extern u8  lbl_805F980C[];
extern u8  lbl_805F9810[];
extern u8  lbl_805F9814[];
extern u8  lbl_805F9818[];
extern u8  lbl_805F981C[];
extern u8  lbl_805F98B0;
extern u8  lbl_805FBA38;
extern u8* lbl_805FBA3C;
extern u8  lbl_805FBA40[];
extern u8  lbl_805FBA44[];
extern u8  lbl_805FBA48[];
extern u8  lbl_805FBA4C[];
extern s32 lbl_805FBA50;
extern s32 lbl_805FBA54;

// Test-and-set of a once flag: 1 when it was already set, 0 the first time.
// 0x80042B0C
extern "C" s32 fn_80042B0C(void) {
    if (lbl_805FB069 != 0) return 1;
    lbl_805FB069 = 1;
    return 0;
}

// 1 when the argument is in 0x2B..0x5B.
// 0x80106988
extern "C" u32 fn_80106988(u32 a3) {
    if (a3 < 0x2B) return 0;
    if (a3 >= 0x5C) return 0;
    return 1;
}

// Step the selection in the list at +0x12EC by a4 * 3 entries when it stays inside the list, then refresh.
// 0x8011CDD4
extern "C" void fn_8011CDD4(u8* a3, s32 a4) {
    s32 n = *(s32*)(a3 + 0x12EC) + a4 * 3;
    if (n < 0) return;
    if (n >= *(s32*)(a3 + 0x1084)) return;
    *(s32*)(a3 + 0x12EC) = n;
    fn_80116EF0(a3 + 0x1318, n);
}

// 0x8015DE74
extern "C" s32 fn_8015DE74(s32 a3, u8* a4, u8* a5, u8* a6) {
    *(s32*)a5 = lbl_805FB550;
    *(s32*)a6 = lbl_805FB554;
    *(s32*)a4 = 16;
    return lbl_805FB554;
}

// 1 when the object's id at +0xBC is the current one.
// 0x8018C8CC
extern "C" u32 fn_8018C8CC(u8* a3) { return lbl_805FB854 == *(u32*)(a3 + 0xBC); }

// Field at +0xCC of entry a4 - 1 of the pointer table at +0x14 (0 for a4 == 0).
// 0x8018C9DC
extern "C" u8* fn_8018C9DC(u8* a3, s32 a4) {
    if (a4 != 0) return *(u8**)(*(u8**)(a3 + (a4 - 1) * 4 + 0x14) + 0xCC);
    return 0;
}

// The next three enable the group when the argument is 1, else disable it.
// 0x80139FD0
extern "C" void fn_80139FD0(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0x91198EF5);
        return;
    }
    UIGroup_EnableHitTest(0x91198EF5);
}

// 0x8013C444
extern "C" void fn_8013C444(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0xAF03B431);
        return;
    }
    UIGroup_EnableHitTest(0xAF03B431);
}

// 0x8013EADC
extern "C" void fn_8013EADC(s32 a3) {
    if ((u32)a3 != 1) {
        UIGroup_DisableHitTest(0x0A38E5BD);
        return;
    }
    UIGroup_EnableHitTest(0x0A38E5BD);
}

// The script signature table has 0x211 entries of 52 bytes; these read one field of an entry.
// 0x801E23D8
extern "C" s32 fn_801E23D8(u32 a3) {
    if (a3 >= 0x211) return -1;
    return *(s32*)(gScriptSigs + a3 * 52 + 12);
}

// 0x801E2420
extern "C" s32 fn_801E2420(u32 a3) {
    if (a3 >= 0x211) return 0;
    return *(s32*)(gScriptSigs + a3 * 52 + 8);
}

// 0x801E2448
extern "C" s32 fn_801E2448(u32 a3) {
    if (a3 >= 0x211) return 0;
    return *(s32*)(gScriptSigs + a3 * 52 + 16);
}

// 1 when the second signed word is not negative (and the first is).
// 0x801E4B00
extern "C" u32 fn_801E4B00(u8* a3) {
    if (*(s32*)(a3 + 16) < 0) return 0;
    return *(s32*)(a3 + 20) >= 0;
}

// 0x801E47BC
extern "C" u8* fn_801E47BC(void) {
    *(s32*)lbl_805FB8A8 = 0;
    *(s32*)(lbl_805FB8A8 + 4) = 0;
    *(s32*)lbl_805FB8A8 = 1;
    return lbl_805FB8A8;
}

// 0x801C7244
extern "C" u8* fn_801C7244(void) {
    lbl_805FB710[0] = 0;
    lbl_805FB710[1] = 0;
    *(u16*)(lbl_805FB710 + 2) = 0xFFFF;
    return lbl_805FB710;
}

// The next two flip the same flag in opposite directions and then call the same routine.
// 0x801514D4
extern "C" void fn_801514D4(void) {
    if (lbl_805FB524 != 0) return;
    lbl_805FB524 = 1;
    fn_80151264();
}

// 0x801514F0
extern "C" void fn_801514F0(void) {
    if (lbl_805FB524 == 0) return;
    lbl_805FB524 = 0;
    fn_80151264();
}

// 0x802041F4
extern "C" void fn_802041F4(s32 a3) {
    if (a3 != -1) {
        lbl_805FBB10[0] = 0;
        return;
    }
    lbl_805FBB11[0] = 1;
    lbl_805FBB10[0] = 0;
}

// 0x80208C04
extern "C" u32 fn_80208C04(s32 a3, u8* a4, u8* a5) {
    *(s32*)a4 = lbl_805FBB5C;
    *(s32*)a5 = lbl_805FBB58;
    return lbl_805FBB54[0];
}

// 0x80220974
extern "C" s32 fn_80220974(f32 f1) {
    if (!(*(f32*)lbl_80600610 < f1)) return 0;
    if (!(f1 < *(f32*)lbl_80600614)) return 0;
    return 1;
}

// 0x80058C00
extern "C" s32 fn_80058C00(f32 f1) {
    if (!(f1 > lbl_805FD37C)) return 0;
    if (!(f1 < lbl_805FD378)) return 0;
    return 1;
}

// 1 unless the high nibble of the first byte is 9 and the byte at +2 is zero.
// 0x8021FAFC
extern "C" s32 fn_8021FAFC(u8* a3) {
    if ((a3[0] >> 4) != 9) return 1;
    if (a3[2] != 0) return 1;
    return 0;
}

// 0x800512D0
extern "C" void fn_800512D0(void) {
    if (*(s32*)&lbl_805FB0DC != 0) *(s32*)&lbl_805FB0DC = 0;
    lbl_805FB0E0 = 0;
    lbl_805FB0E1 = 0;
    *(s32*)&lbl_805FB0F8 = 0;
    lbl_805FB0E8 = 0;
}

// 0x800517C0
extern "C" s32 fn_800517C0(void) {
    if (lbl_805FB0E0 != 0) return 1;
    if (lbl_805FB0E1 != 0) return 1;
    if (lbl_805FB0E3[0] == 0) return 0;
    return 1;
}

// 0x80027D38
extern "C" void fn_80027D38(void) {
    s32 n = lbl_805FAFBC;
    lbl_805F8310 = 0;
    if (n > 0) {
        Challenge_PlayChatter0();
        return;
    }
    lbl_805FAFBC = 1;
}

// Stores its eight arguments into eight consecutive cells.
// 0x801F5270
extern "C" void fn_801F5270(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    lbl_805F9800 = a3;
    lbl_805F9804 = a4;
    lbl_805F9808 = a5;
    *(s32*)lbl_805F980C = a6;
    *(s32*)lbl_805F9810 = a7;
    *(s32*)lbl_805F9814 = a8;
    *(s32*)lbl_805F9818 = a9;
    *(s32*)lbl_805F981C = a10;
}

// 0x801FBE38
extern "C" void fn_801FBE38(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    *(s32*)&lbl_805FBA3C = a3;
    *(s32*)lbl_805FBA40 = a5;
    *(s32*)lbl_805FBA44 = a6;
    *(s32*)lbl_805FBA48 = a7;
    *(s32*)lbl_805FBA4C = a8;
    lbl_805FBA38 = 1;
    lbl_805F98B0 = 0;
    lbl_805FBA50 = a4;
    lbl_805FBA54 = 0;
}
