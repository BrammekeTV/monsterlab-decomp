// Small field stores, cursor pushes, constant returns and table lookups, eighteenth batch. Each function
// reads or writes the fields at the offsets in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Constant returns give the value the PowerPC code loads into r3.
#include <math.h>

#include "types.h"

// 0x8013244C
extern "C" void fn_8013244C(u8* a3) {
    *(u32*)(a3 + 0x290) = 0;
}

// 0x80132BC4
extern "C" void fn_80132BC4(u8* a3) {
    *(u32*)(a3 + 0x14) = 0;
    *(u32*)(a3 + 0x18) = 0;
    *(u32*)(a3 + 0x1C) = 0;
}

// 0x80142E94
// Pushes a 16-bit value onto the write cursor at +0x0 of a3 (the cursor moves two bytes on).
extern "C" void fn_80142E94(u8* a3, s32 a4) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 2);
    *(u16*)cursor = (u16)a4;
}

// 0x80142EA8
// Pushes a 32-bit value onto the write cursor at +0x0 of a3 (the cursor moves four bytes on).
extern "C" void fn_80142EA8(u8* a3, s32 a4) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 4);
    *(s32*)cursor = a4;
}

// 0x80142EBC
// Pushes a float onto the write cursor at +0x0 of a3 (the cursor moves four bytes on).
extern "C" void fn_80142EBC(u8* a3, f32 f1) {
    u8* cursor = *(u8**)a3;
    *(u32*)a3 = (u32)(cursor + 4);
    *(f32*)cursor = f1;
}

// 0x80144F78
// Stores the absolute value of the float at a4 in a3.
extern "C" void fn_80144F78(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = fabsf(*(f32*)(a4 + 0x0));
}

// 0x80146FB8
extern "C" void fn_80146FB8(u8* a3) {
    *(u16*)(a3 + 0x0) = 0;
    *(u16*)(a3 + 0x2) = 0;
    *(u16*)(a3 + 0x0) = 1;
    *(u32*)(a3 + 0x4) = 0;
}

// 0x80147130
extern "C" void fn_80147130(u8* a3) {
    *(u16*)(a3 + 0x0) = 0;
    *(u16*)(a3 + 0x2) = 0;
    *(u16*)(a3 + 0x0) = 2;
    *(u32*)(a3 + 0x4) = 0;
}

// 0x8015FD30
// Sets the four floats of a3 to the float at a4.
extern "C" void fn_8015FD30(u8* a3, u8* a4) {
    f32 v = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x0) = v;
    *(f32*)(a3 + 0x4) = v;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0xC) = v;
}

// 0x8016EB24
extern "C" void fn_8016EB24(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = -*(f32*)(a4 + 0x0);
}

// 0x8016EB34
extern "C" void fn_8016EB34(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x8016EB40
extern "C" void fn_8016EB40(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x4);
}

// 0x8016EB60
extern "C" void fn_8016EB60(u8* a3, u8* a4) {
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x0);
}

// 0x8016F6F0
extern "C" void fn_8016F6F0(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0xC);
}

// 0x8016F778
extern "C" void fn_8016F778(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x8);
}

// 0x8016F848
extern "C" void fn_8016F848(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x0);
}

// 0x8019C710
extern "C" void fn_8019C710(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x80174A70
extern "C" void fn_80174A70(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0x4) = f1;
    *(f32*)(a3 + 0x8) = f2;
    *(f32*)(a3 + 0xC) = f3;
}

// 0x80175C10
extern "C" void fn_80175C10(u8* a3, f32 f1, f32 f2, f32 f3, f32 f4) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
    *(f32*)(a3 + 0x8) = f3;
    *(f32*)(a3 + 0xC) = f4;
}

// 0x8019EA5C
// Sets the id at +0x140 to a4; a new id also clears the counter at +0x144 and the flag at +0x148.
extern "C" void fn_8019EA5C(u8* a3, s32 a4) {
    u32 current = *(u32*)(a3 + 0x140);
    if (current == (u32)a4) {
        return;
    }
    *(s32*)(a3 + 0x140) = a4;
    *(u32*)(a3 + 0x144) = 0;
    *(u8*)(a3 + 0x148) = 0;
}

// 0x80142EE0
extern "C" s32 fn_80142EE0(void) {
    return 0x4000;
}

// 0x801785A0
extern "C" s32 fn_801785A0(void) {
    return 0x68;
}

// 0x8017A564
extern "C" s32 fn_8017A564(void) {
    return 0x13C;
}

// 0x80182A14
extern "C" s32 fn_80182A14(void) {
    return 0xD20;
}

// 0x801A2380
extern "C" s32 fn_801A2380(void) {
    return 2;
}

// 0x80199574
extern "C" s32 fn_80199574(void) {
    return 0;
}

// 0x801432FC
extern "C" u32 fn_801432FC(u8* a3) {
    return *(u32*)(a3 + 0x304) == 2;
}

// 0x8015A58C
// Byte count of the rows at +0xD and +0xE, after the base at +0x14.
extern "C" u32 fn_8015A58C(u8* a3) {
    u32 rows = *(u8*)(a3 + 0xD);
    u32 size = *(u8*)(a3 + 0xE);
    return *(u32*)(a3 + 0x14) + rows * size;
}

// 0x8016A768
extern "C" u32 fn_8016A768(u8* a3) {
    u32 count = *(u32*)(a3 + 0xC);
    u32 head = ((count << 2) + 0x37) & ~0xFu;
    return head + *(u32*)(a3 + 0x18) * count;
}

// 0x8018DEE0
extern "C" u32 fn_8018DEE0(u8* a3) {
    return *(u32*)(a3 + 0x7C) != 0;
}

// 0x8019A9D4
extern "C" u32 UIActivationGrid_GetIndex(u8* a3) {
    u32 size = *(u32*)(a3 + 0xC);
    u32 stride = *(u32*)(a3 + 0x8);
    return *(u32*)(a3 + 0x10) + size * stride;
}

// 0x80174A60
// Address of entry a4 (12 bytes each) of the table at a3, starting at +0x120.
extern "C" u32 fn_80174A60(s32 a3, s32 a4) {
    u8* base = (u8*)(uintptr_t)(u32)a3;
    return (u32)(base + (u32)a4 * 0xC + 0x120);
}

// 0x80198E20
extern "C" u8* fn_80198E20(u8* a3) {
    u32 index = *(u32*)(a3 + 0x60);
    return *(u8**)(a3 + (index << 2) + 0x3C);
}

// 0x8018C47C
extern "C" u8* fn_8018C47C(u8* a3) {
    u8* outer = *(u8**)a3;
    u8* inner = *(u8**)(outer + 0x14);
    return *(u8**)(inner + 0x14);
}

// 0x801A05C8
// Clears the word that the pointer at +0x140 points at; 0 when there is no pointer.
extern "C" s32 fn_801A05C8(u8* a3) {
    u8* block = *(u8**)(a3 + 0x140);
    if (block == 0) {
        return 0;
    }
    *(u32*)block = 0;
    return 0;
}
