// Small field stores, counters, byte and halfword reads, and no-op slots, twenty-fourth batch. Each function
// reads or writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Slots with no work return 0, as the PowerPC code does.
#include "types.h"

// 0x801A9E28
extern "C" s32 fn_801A9E28(void) {
    return 0;
}

// 0x801ACCF0
extern "C" s32 fn_801ACCF0(void) {
    return 0;
}

// 0x801ACCF8
extern "C" s32 fn_801ACCF8(void) {
    return 0;
}

// 0x801ACD00
extern "C" s32 fn_801ACD00(void) {
    return 0;
}

// 0x801B01A0
extern "C" s32 fn_801B01A0(void) {
    return 0;
}

// 0x801B0E2C
extern "C" s32 fn_801B0E2C(void) {
    return 0;
}

// 0x801BA9BC
extern "C" s32 fn_801BA9BC(void) {
    return 0;
}

// 0x801BBEDC
extern "C" s32 fn_801BBEDC(void) {
    return 0;
}

// 0x801BC7A0
extern "C" s32 fn_801BC7A0(void) {
    return 0;
}

// 0x801F43A8
extern "C" s32 fn_801F43A8(void) {
    return 0;
}

// 0x801F4874
extern "C" s32 fn_801F4874(void) {
    return 0;
}

// 0x801F59A4
// Sets the word at +0x0 to -1.
extern "C" void fn_801F59A4(u8* a3) {
    *(s32*)(a3 + 0x0) = -1;
}

// 0x801F5B30
// Sets the word at +0x10 to 0x18 and clears the word at +0x0.
extern "C" void fn_801F5B30(u8* a3) {
    *(s32*)(a3 + 0x10) = 0x18;
    *(s32*)(a3 + 0x0) = 0;
}

// 0x801F9164
// Stores f1 at +0x3F4.
extern "C" void fn_801F9164(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x3F4) = f1;
}

// 0x801FD8EC
// Clears the byte at +0x29 and counts the word at +0x2B4 up by one.
extern "C" void fn_801FD8EC(u8* a3) {
    s32 count = *(s32*)(a3 + 0x2B4);
    *(u8*)(a3 + 0x29) = 0;
    *(s32*)(a3 + 0x2B4) = count + 1;
}

// 0x802044B8
// Stores f1 at +0x0.
extern "C" void fn_802044B8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x802085BC
// Sets the word at +0x4 to 6.
extern "C" void fn_802085BC(u8* a3) {
    *(s32*)(a3 + 0x4) = 6;
}

// 0x80208524
// Stores the low byte of a4 at +0x8.
extern "C" void fn_80208524(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x8) = (u8)a4;
}

// 0x80208A28
// Sets the word at +0x4 to 0.
extern "C" void fn_80208A28(u8* a3) {
    *(s32*)(a3 + 0x4) = 0;
}

// 0x8020F554
// Clears the byte at +0x44.
extern "C" void ChargeCallback_Reset(u8* a3) {
    *(u8*)(a3 + 0x44) = 0;
}

// 0x8021F32C
// Clears the word at +0x1000.
extern "C" void fn_8021F32C(u8* a3) {
    *(s32*)(a3 + 0x1000) = 0;
}

// 0x8021F35C
// Clears the word at +0x1000.
extern "C" void fn_8021F35C(u8* a3) {
    *(s32*)(a3 + 0x1000) = 0;
}

// 0x8021FF78
// Clears the word at +0x10 and the byte at +0x1C, and sets the word at +0x8 to the word at +0x4 plus 8.
extern "C" void fn_8021FF78(u8* a3) {
    *(s32*)(a3 + 0x10) = 0;
    *(s32*)(a3 + 0x8) = *(s32*)(a3 + 0x4) + 8;
    *(u8*)(a3 + 0x1C) = 0;
}

// 0x80220178
// Counts the word at +0x5070 up by one.
extern "C" void fn_80220178(u8* a3) {
    *(s32*)(a3 + 0x5070) = *(s32*)(a3 + 0x5070) + 1;
}

// 0x8022299C
// Stores a4 at +0x6A8 and a5 at +0x6AC.
extern "C" void SaveRestoreActiveQuest(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x6A8) = a4;
    *(s32*)(a3 + 0x6AC) = a5;
}

// 0x80226C3C
// Adds a4 to the word at +0x8EC.
extern "C" void fn_80226C3C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x8EC) = *(s32*)(a3 + 0x8EC) + a4;
}

// 0x8022DE78
// Clears the word at +0x9D0.
extern "C" void fn_8022DE78(u8* a3) {
    *(s32*)(a3 + 0x9D0) = 0;
}

// 0x802188A8
// Stores a4 at +0x48 and -1 at +0x4C.
extern "C" void fn_802188A8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x48) = a4;
    *(s32*)(a3 + 0x4C) = -1;
}

// 0x802188B8
// Stores a4 at +0x4C and -1 at +0x48 and +0x60.
extern "C" void fn_802188B8(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x4C) = a4;
    *(s32*)(a3 + 0x48) = -1;
    *(s32*)(a3 + 0x60) = -1;
}

// 0x8021EF70
// Returns the byte at offset (the byte at +0x11) + 0x11 from a3: the byte at +0x11 is a relative offset.
extern "C" u32 fn_8021EF70(u8* a3) {
    u32 offset = *(u8*)(a3 + 0x11);
    return *(u8*)(a3 + offset + 0x11);
}

// 0x8021F448
// Returns the halfword at +0xA of the object that the pointer at +0x4 refers to.
extern "C" u32 fn_8021F448(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0xA);
}

// 0x8021F454
// Returns the halfword at +0xC of the object that the pointer at +0x4 refers to, without its top bit.
extern "C" u32 fn_8021F454(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0xC) & 0x7FFFu;
}

// 0x8022015C
// Returns the byte at +0x1C of the object that the pointer at +0x50 refers to.
extern "C" u32 fn_8022015C(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x50);
    return *(u8*)(obj + 0x1C);
}

// 0x80212E10
// Returns 1 when the word at +0xA00 equals the word at +0xA4C, else 0.
extern "C" u32 BattleFirstFighterWon(u8* a3) {
    return *(s32*)(a3 + 0xA00) == *(s32*)(a3 + 0xA4C) ? 1u : 0u;
}

// 0x8022E3DC
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_8022E3DC(u8* a3) {
    return a3;
}
