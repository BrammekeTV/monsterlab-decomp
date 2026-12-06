// Small table lookups, float reductions, flag updates and field copies, twenty-second batch. Each function
// reads or writes the fields at the offsets in its comment of the object passed in as an address (the Win32
// build's pointers are 32-bit). Lookups return 0 (or NULL) when the index is out of range, as the PowerPC code does.
#include "types.h"

// 0x800570F8
// Returns the sum of the squares of the four floats at +0x0, +0x4, +0x8 and +0xC, added in that order.
extern "C" f32 QuatLengthSq(u8* a3) {
    f32 x = *(f32*)(a3 + 0x0);
    f32 y = *(f32*)(a3 + 0x4);
    f32 z = *(f32*)(a3 + 0x8);
    f32 w = *(f32*)(a3 + 0xC);
    return ((x * x + y * y) + z * z) + w * w;
}

// 0x8007739C
// Appends a pair to two parallel arrays: a5 goes to slot [count] of the array at +0x1240, a4 to slot [count]
// of the array at +0x1290; the count at +0x12E0 then goes up by one. The original reads the count again before
// each store and after them: slot 40 of the first array and slot 20 of the second are the counter itself.
extern "C" void fn_8007739C(u8* a3, s32 a4, s32 a5) {
    s32 count = *(s32*)(a3 + 0x12E0);
    *(s32*)(a3 + 0x1240 + count * 4) = a5;
    count = *(s32*)(a3 + 0x12E0);
    *(s32*)(a3 + 0x1290 + count * 4) = a4;
    *(s32*)(a3 + 0x12E0) = *(s32*)(a3 + 0x12E0) + 1;
}

// 0x80097BCC
// Copies the three floats at +0x5C, +0x60 and +0x64 of record [index] of the table at +0x98 of the object
// that the pointer at +0x264 refers to into a3 (index is the value at +0x268, records are 0xC8 bytes).
extern "C" void fn_80097BCC(u8* a3, u8* a4) {
    s32 index = *(s32*)(a4 + 0x268);
    u8* owner = *(u8**)(a4 + 0x264);
    u8* record = *(u8**)(owner + 0x98) + index * 0xC8;
    *(f32*)(a3 + 0x0) = *(f32*)(record + 0x5C);
    *(f32*)(a3 + 0x4) = *(f32*)(record + 0x60);
    *(f32*)(a3 + 0x8) = *(f32*)(record + 0x64);
}

// 0x800C176C
// Like fn_80097BCC, with the table at +0x98 of a4 itself (no pointer at +0x264).
extern "C" void fn_800C176C(u8* a3, u8* a4) {
    s32 index = *(s32*)(a4 + 0x268);
    u8* record = *(u8**)(a4 + 0x98) + index * 0xC8;
    *(f32*)(a3 + 0x0) = *(f32*)(record + 0x5C);
    *(f32*)(a3 + 0x4) = *(f32*)(record + 0x60);
    *(f32*)(a3 + 0x8) = *(f32*)(record + 0x64);
}

// 0x800B8A3C
// Stores a4 at +0x2E0. When a4 is 0 the flag at +0x2E4 becomes -1; when it is 1 the flag becomes 1.
extern "C" void fn_800B8A3C(u8* a3, s32 a4) {
    if (a4 == 0) {
        *(s32*)(a3 + 0x2E4) = -1;
    } else if (a4 == 1) {
        *(s32*)(a3 + 0x2E4) = 1;
    }
    *(s32*)(a3 + 0x2E0) = a4;
}

// 0x800C121C
// Returns the dot product of the vectors a3 and a4 (three floats each), summed as (x0 + x1) + x2.
extern "C" f32 fn_800C121C(u8* a3, u8* a4) {
    f32 p0 = *(f32*)(a3 + 0x0) * *(f32*)(a4 + 0x0);
    f32 p1 = *(f32*)(a3 + 0x4) * *(f32*)(a4 + 0x4);
    f32 p2 = *(f32*)(a3 + 0x8) * *(f32*)(a4 + 0x8);
    return (p0 + p1) + p2;
}

// 0x8015A340
// Returns the word at +0x1C. Before that, when the byte at +0xD is not 0, sets bit 0x4 of the byte at +0xB;
// when it is 0 the function returns 0 and leaves the flags alone.
extern "C" s32 fn_8015A340(u8* a3) {
    if (*(u8*)(a3 + 0xD) == 0) {
        return 0;
    }
    *(u8*)(a3 + 0xB) |= 0x4;
    return *(s32*)(a3 + 0x1C);
}

// 0x8016B6DC
// Returns the word that the pointer at +0x4 refers to when the distance from the pointer at +0x0 to it
// (signed) is below the value at +0x8; otherwise 0.
extern "C" s32 fn_8016B6DC(u8* a3) {
    u8* cur = *(u8**)(a3 + 0x4);
    s32 dist = (s32)(*(u32*)(a3 + 0x4) - *(u32*)(a3 + 0x0));
    if (dist < *(s32*)(a3 + 0x8)) {
        return *(s32*)cur;
    }
    return 0;
}

// 0x8016B704
// Moves the cursor at +0x4 past a 4-byte header and the record it announces: the cursor is advanced by 4,
// then by 4 plus the word at the new cursor.
extern "C" void fn_8016B704(u8* a3) {
    u8* cur = *(u8**)(a3 + 0x4) + 4;
    *(u8**)(a3 + 0x4) = cur;
    u32 size = *(u32*)cur;
    *(u8**)(a3 + 0x4) = cur + 4 + size;
}

// 0x8007DD0C
// Returns the address of record [index] (0x20 bytes each) of the table at +0x28, where index is a4; 0 when the
// index is negative or not below the count at +0x24.
extern "C" u32 fn_8007DD0C(u8* a3, s32 a4) {
    if (a4 >= 0 && a4 < *(s32*)(a3 + 0x24)) {
        return (u32)(*(u8**)(a3 + 0x28) + a4 * 0x20);
    }
    return 0;
}

// 0x8019552C
// Returns the address of entry [index] (stride at +0x8) of the table at +0x10, where index is a4; 0 when the
// index is negative or not below the count at +0x4.
extern "C" u32 fn_8019552C(u8* a3, s32 a4) {
    if (a4 >= 0 && a4 < *(s32*)(a3 + 0x4)) {
        return (u32)(*(u8**)(a3 + 0x10) + a4 * *(s32*)(a3 + 0x8));
    }
    return 0;
}

// 0x8019AA10
// When a4 is 0 sets bit 0x10 of the flags at +0x0; otherwise clears it. Returns 0.
extern "C" s32 UIActivationGrid_SetEnabledFlag(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x0);
    if (a4 == 0) {
        flags |= 0x10u;
    } else {
        flags &= ~0x10u;
    }
    *(u32*)(a3 + 0x0) = flags;
    return 0;
}

// 0x801A1208
// Returns the word at +0x144 when it is set. Otherwise returns the word that the pointer at +0x140 refers
// to, or 0 when that pointer is NULL.
extern "C" s32 fn_801A1208(u8* a3) {
    s32 first = *(s32*)(a3 + 0x144);
    if (first != 0) {
        return first;
    }
    u8* second = *(u8**)(a3 + 0x140);
    if (second != 0) {
        return *(s32*)second;
    }
    return 0;
}

// 0x801AAEE4
// Copies the words at +0x4, +0x8, +0xC and +0x10 of a4 into a3, clears the byte at +0x0 of a3; returns 0.
extern "C" s32 fn_801AAEE4(u8* a3, u8* a4) {
    *(s32*)(a3 + 0x8) = *(s32*)(a4 + 0x8);
    *(s32*)(a3 + 0xC) = *(s32*)(a4 + 0xC);
    *(s32*)(a3 + 0x10) = *(s32*)(a4 + 0x10);
    *(u8*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = *(s32*)(a4 + 0x4);
    return 0;
}

// 0x801AA730
// Copies the four floats of a4 (+0x0 to +0xC) to a3 at +0x10 to +0x1C, clears the word at +0x24 of a3; returns 0.
extern "C" s32 fn_801AA730(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x10) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x14) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x18) = *(f32*)(a4 + 0x8);
    *(f32*)(a3 + 0x1C) = *(f32*)(a4 + 0xC);
    *(s32*)(a3 + 0x24) = 0;
    return 0;
}

// 0x801AA760
// Copies the four floats of a4 at +0x10 to +0x1C into a3 at +0x0 to +0xC.
extern "C" void fn_801AA760(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x10);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x14);
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x18);
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x1C);
}

// 0x801B62A4
// Returns the word at +0x4 of a3, or 0 when a3 is NULL.
extern "C" s32 fn_801B62A4(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return *(s32*)(a3 + 0x4);
}

// 0x801B70F8
// Sets the flag 0x80 in the word at +0x2C of the object at +0x4 when a4 is not 0, clears it otherwise. Returns
// that object.
extern "C" u8* fn_801B70F8(u8* a3, s32 a4) {
    u8* obj = *(u8**)(a3 + 0x4);
    u32 flags = *(u32*)(obj + 0x2C);
    if (a4 != 0) {
        flags |= 0x80u;
    } else {
        flags &= ~0x80u;
    }
    *(u32*)(obj + 0x2C) = flags;
    return obj;
}

// 0x80146A58
// Returns the word at +0x48 when the word at +0x0 is 1, else the word at +0x8.
extern "C" s32 fn_80146A58(u8* a3) {
    if (*(s32*)(a3 + 0x0) == 1) {
        return *(s32*)(a3 + 0x48);
    }
    return *(s32*)(a3 + 0x8);
}

// 0x801A4018
// Returns the float at +0x14C plus the float at +0x140 times (the float at +0x150 minus the float at +0x14C).
extern "C" f32 fn_801A4018(u8* a3) {
    f32 lo = *(f32*)(a3 + 0x14C);
    f32 hi = *(f32*)(a3 + 0x150);
    return lo + *(f32*)(a3 + 0x140) * (hi - lo);
}

// 0x801C3E94
// Sets bits 0x2 and 0x8 of the word at +0x4 of a4.
extern "C" void fn_801C3E94(s32 a3, u8* a4) {
    (void)a3;
    *(u32*)(a4 + 0x4) |= 0xAu;
}

// 0x801CB944
// Returns the address of the block at +0xC.
extern "C" u8* fn_801CB944(u8* a3) {
    return a3 + 0xC;
}

// 0x801AB3CC
// Stores a5 at +0xC and a4 at +0x10; returns 0.
extern "C" s32 fn_801AB3CC(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0xC) = a5;
    *(s32*)(a3 + 0x10) = a4;
    return 0;
}

// 0x801B9C94
// Copies the word at +0x8 to +0xC and the word at +0x414 to +0x418.
extern "C" void fn_801B9C94(u8* a3) {
    *(s32*)(a3 + 0xC) = *(s32*)(a3 + 0x8);
    *(s32*)(a3 + 0x418) = *(s32*)(a3 + 0x414);
}

// 0x801B9CA8
// Copies the word at +0xC to +0x4 and the word at +0x418 to +0x410.
extern "C" void fn_801B9CA8(u8* a3) {
    *(s32*)(a3 + 0x4) = *(s32*)(a3 + 0xC);
    *(s32*)(a3 + 0x410) = *(s32*)(a3 + 0x418);
}

// 0x8015EF5C
// Returns the float at +0x14C.
extern "C" f32 fn_8015EF5C(u8* a3) {
    return *(f32*)(a3 + 0x14C);
}

// 0x801B9E7C
// Clears the words at +0x4, +0x8, +0xC, +0x410, +0x414, +0x418, +0x81C, +0x820, +0x824 and +0xC28.
extern "C" void fn_801B9E7C(u8* a3) {
    *(s32*)(a3 + 0xC) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x418) = 0;
    *(s32*)(a3 + 0x414) = 0;
    *(s32*)(a3 + 0x410) = 0;
    *(s32*)(a3 + 0x824) = 0;
    *(s32*)(a3 + 0x820) = 0;
    *(s32*)(a3 + 0x81C) = 0;
    *(s32*)(a3 + 0xC28) = 0;
}

// 0x801BF36C
// Clears the bytes at +0x0, +0x1, +0x2, +0x14, +0x18 and +0x19 and the word at +0xC; sets the byte at +0x3 to 1.
extern "C" void fn_801BF36C(u8* a3) {
    *(u8*)(a3 + 0x14) = 0;
    *(s32*)(a3 + 0xC) = 0;
    *(u8*)(a3 + 0x18) = 0;
    *(u8*)(a3 + 0x19) = 0;
    *(u8*)(a3 + 0x0) = 0;
    *(u8*)(a3 + 0x1) = 0;
    *(u8*)(a3 + 0x2) = 0;
    *(u8*)(a3 + 0x3) = 1;
}

// 0x801C7614
// Clears the byte at +0x8, the word at +0x0, the byte at +0x14, the word at +0xC, the bytes at +0x20 and +0x21,
// and the words at +0x18 and +0x1C.
extern "C" void fn_801C7614(u8* a3) {
    *(u8*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0x0) = 0;
    *(u8*)(a3 + 0x14) = 0;
    *(s32*)(a3 + 0xC) = 0;
    *(u8*)(a3 + 0x20) = 0;
    *(u8*)(a3 + 0x21) = 0;
    *(s32*)(a3 + 0x18) = 0;
    *(s32*)(a3 + 0x1C) = 0;
}

// 0x801ADF64
// Returns the address of the block at +0x48.
extern "C" u8* fn_801ADF64(u8* a3) {
    return a3 + 0x48;
}
