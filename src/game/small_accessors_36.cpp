// Tail-call wrappers with a little setup, and small object helpers, fifteenth round of leaves: functions that
// adjust a field or step to an inner object and then call a shared routine, list cursors, a bump allocator and
// two accessors with a fallback constant. The 32-bit arguments of the pitch calls are name hashes, left as
// numbers until they are named.
#include "types.h"

extern "C" void fn_8004B87C(u8*, s32, s32);
extern "C" void fn_80173164(void*);
extern "C" void fn_8006C3FC(u8*);
extern "C" void SpiritDrumsMidi_Start(u8*);
extern "C" void fn_8021F338(void*, u8*);
extern "C" void fn_8007E354(u8*, u32);
extern "C" void fn_8009133C(u8*, s32);
extern "C" void fn_800B170C(u8*);
extern "C" void fn_8010BFB8(u8*, f32);
extern "C" void fn_8010B50C(u8*, u8*);
extern "C" void fn_8010BF6C(u8*, s32);
extern "C" void fn_800C2180(u8*, u8*, s32);
extern "C" void fn_800E04CC(u8*);
extern "C" void fn_801F31A8(void);
extern "C" void fn_80116F08(u8*);
extern "C" void fn_80116EF0(u8*, s32);
extern "C" void fn_801C7E9C(u8*, u8*);
extern "C" void fn_801EBA20(void*, void*);
extern "C" void fn_8019DB40(u8*);
extern "C" void fn_801BB530(u8*, u8*);
extern "C" void fn_801B1778(u8*, s32);
extern "C" s32  fn_8019555C(u8*);
extern "C" void* fn_801EB94C(void*);
extern u8 lbl_803C4298[];
extern u8 lbl_803C6ED8[];
extern u8 lbl_80375E24[];
extern u8 lbl_80375E4C[];
extern u8 gFlag805FB948;

// Sets bit 30 of the flag word of the inner object at +4, then goes on.
// 0x8004B558
extern "C" void fn_8004B558(u8* a3, s32 a4, s32 a5) {
    u8* inner = *(u8**)(a3 + 4);
    *(u32*)(inner + 0x20) = *(u32*)(inner + 0x20) | 0x40000000u;
    fn_8004B87C(a3, a4, a5);
}

// 0x80063520
extern "C" void fn_80063520(u8* a3) {
    if (a3 == 0) return;
    fn_80173164(a3);
}

// 0x8006C6AC
extern "C" void fn_8006C6AC(u8* a3) {
    a3[0x220] = 0;
    *(s32*)(a3 + 0x224) = -1;
    fn_8006C3FC(a3);
}

// 0x80076388
extern "C" void fn_80076388(u8* a3) { SpiritDrumsMidi_Start(*(u8**)(a3 + 0x6CC)); }

// 0x80077210
extern "C" void fn_80077210(u8* a3, u8* a4) { fn_8021F338(a3 + 0x24, a4); }

// The next three start the same routine with a constant hash.
// 0x8007E348
extern "C" void fn_8007E348(u8* a3) { fn_8007E354(a3, 0x437B3D65u); }

// 0x8007E920
extern "C" void fn_8007E920(u8* a3) { fn_8007E354(a3, 0xC608C842u); }

// 0x8007E944
extern "C" void fn_8007E944(u8* a3) { fn_8007E354(a3, 0x117741C3u); }

// 0x80090038
extern "C" void fn_80090038(u8* a3) { fn_8009133C(a3, 0); }

// Clears a field and a byte of the second object of the table at lbl_803C4298, returning that object.
// 0x8009EC0C
extern "C" u8* fn_8009EC0C(u8* a3) {
    *(s32*)(a3 + 0x58) = 0;
    u8* o = *(u8**)(lbl_803C4298 + 4);
    o[0xFC] = 0;
    return o;
}

// 0x800AA684
extern "C" void fn_800AA684(u8* a3) { fn_800B170C(*(u8**)(a3 + 0x94)); }

// The next three hand the embedded object at +0xD8 on.
// 0x800C4480
extern "C" void fn_800C4480(u8* a3, f32 f1) { fn_8010BFB8(a3 + 0xD8, f1); }

// 0x800C4498
extern "C" void fn_800C4498(u8* a3, u8* a4) { fn_8010B50C(a3, a4 + 0xD8); }

// 0x800C44A0
extern "C" void fn_800C44A0(u8* a3, u8* a4) {
    if (a4 == 0) return;
    u8* d = *(u8**)(a4 + 0x2A0);
    fn_8010BF6C(a3 + 0xD8, *(s32*)(d + 0x24) - 1);
}

// 0x800CD490
extern "C" void fn_800CD490(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14) = a4;
    *(s32*)(a3 + 0x18) = 0;
    *(s32*)(a3 + 0x1C) = 1;
    fn_800C2180(a3, lbl_803C6ED8, 5);
}

// 0x800DE4DC
extern "C" void fn_800DE4DC(u8* a3) { fn_800E04CC(a3 + 0x68); }

// 0x8010A374
extern "C" void fn_8010A374(void) {
    gFlag805FB948 = 0;
    fn_801F31A8();
}

// Sets the cursor (+0x20) when it is not past the limit (+0x1C), then redraws.
// 0x80116EF0
extern "C" void fn_80116EF0(u8* a3, s32 a4) {
    if (a4 > *(s32*)(a3 + 0x1C)) return;
    *(s32*)(a3 + 0x20) = a4;
    fn_80116F08(a3);
}

// The next two set the page (+0x20) to 0 or 1 and put the cursor at that page times 10.
// 0x8011D6F4
extern "C" void fn_8011D6F4(u8* a3) {
    *(s32*)(a3 + 0x20) = 0;
    fn_80116EF0(a3 + 0x24, 0 * 10);
}

// 0x8011D708
extern "C" void fn_8011D708(u8* a3) {
    *(s32*)(a3 + 0x20) = 1;
    fn_80116EF0(a3 + 0x24, 1 * 10);
}

// 1 when the word at +0x2CA8 is above (signed) a4 plus four times the word at +0x25A0.
// 0x8011C1D0
extern "C" u32 fn_8011C1D0(u8* a3, s32 a4) {
    s32 cell = *(s32*)(a3 + 0x2CA8);
    s32 limit = a4 + *(s32*)(a3 + 0x25A0) * 4;
    return cell > limit;
}

// The text of a name slot, or a default string when its first byte is zero.
// 0x80143310
extern "C" u8* fn_80143310(u8* a3) {
    if ((s8)a3[4] == 0) return lbl_80375E24;
    return a3 + 4;
}

// 0x80143330
extern "C" u8* fn_80143330(u8* a3) {
    if ((s8)a3[0x104] == 0) return lbl_80375E4C;
    return a3 + 0x104;
}

// 0x801C85E0
extern "C" void fn_801C85E0(u8* a3, u8* a4) { fn_801C7E9C(a4, a3); }

// The next two hand the object a vtable-like entry at +0x78 or +0x7C of the first word of a4.
// 0x801C3E7C
extern "C" void fn_801C3E7C(s32 a3, u8* a4) {
    u8* t = *(u8**)a4;
    fn_801EBA20(*(u8**)(t + 0x78), a4);
}

// 0x801C3E88
extern "C" void fn_801C3E88(s32 a3, u8* a4) {
    u8* t = *(u8**)a4;
    fn_801EBA20(*(u8**)(t + 0x7C), a4);
}

// Advances the cursor (+0x1E8) while there are more entries (+0x1EC), then redraws.
// 0x8019DB14
extern "C" void fn_8019DB14(u8* a3) {
    u32 count = *(u32*)(a3 + 0x1EC);
    if (count <= 1) return;
    u32 cur = *(u32*)(a3 + 0x1E8);
    if (cur >= count - 1) return;
    *(u32*)(a3 + 0x1E8) = cur + 1;
    fn_8019DB40(a3);
}

// 0x801B4C40
extern "C" void fn_801B4C40(u8* a3) {
    u8* p = *(u8**)(a3 + 0xA4);
    if (p == 0) return;
    u8* q = *(u8**)p;
    if (q == 0) return;
    fn_801BB530(q, (u8*)(*(s32*)(a3 + 4) + 55));
}

// 0x801B7020
extern "C" void fn_801B7020(u8* a3) {
    if (*(s32*)(a3 + 0x8C) == 0) return;
    u8* inner = *(u8**)(a3 + 4);
    *(u32*)(inner + 0x20) = *(u32*)(inner + 0x20) | 0x4000u;
    fn_801B1778(*(u8**)(a3 + 0x8C), 1);
}

// 0x801A3A10
extern "C" s32 fn_801A3A10(u8* a3) {
    u8* p = *(u8**)(a3 + 0x15C);
    if (p == 0) return 0;
    return fn_8019555C(p);
}

// Hands out the next 28-byte entry of a pool of 4096, or null when it is full.
// 0x80183FA0
extern "C" u8* fn_80183FA0(u8* a3) {
    s32 n = *(s32*)(a3 + 0x38);
    if (n >= 4096) return 0;
    *(s32*)(a3 + 0x38) = n + 1;
    return *(u8**)(a3 + 0x2C) + n * 28;
}

// 0x801DB194
extern "C" void* fn_801DB194(u8* a3) {
    u8* p = *(u8**)(a3 + 4);
    if (p == 0) return 0;
    return fn_801EB94C(p);
}
