// Small field accessors, flag tests and constant stores, fifteenth batch. Each function reads or writes
// the field at the offset in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Each one was checked against its PowerPC code with the difftest.
#include "types.h"

// 0x800084A0
extern "C" u32 fn_800084A0(u8* a3) {
    u8* sub = *(u8**)(a3 + 4);
    u32 low = *(u32*)(sub + 0x20) & 3u;
    return low == 0;
}

// 0x8002A7F8
// Appends a word to the list at 0x104 (the count lives at 0x110) and returns the slot it wrote.
extern "C" u8* fn_8002A7F8(u8* a3, s32 a4) {
    s32 count = *(s32*)(a3 + 0x110) + 1;
    *(s32*)(a3 + 0x110) = count;
    u8* slot = a3 + ((u32)count << 2);
    *(s32*)(slot + 0x104) = a4;
    return slot;
}

// 0x80041810
extern "C" void FighterStatsGetChoice(u8* a3, u8* a4) {
    u32 first = *(u32*)(a4 + 0x18);
    u8 second = *(u8*)(a4 + 0x1c);
    u32 third = *(u32*)(a4 + 0x20);
    *(u32*)(a3 + 0x0) = first;
    *(u8*)(a3 + 0x4) = second;
    *(u32*)(a3 + 0x8) = third;
}

// 0x8004E2E4
// True when the word at 0x89C of the entry a4 of the table at a3 is not zero.
extern "C" u32 CharacterHasPart(s32 a3, s32 a4) {
    u32 value = *(u32*)((u8*)(uintptr_t)(u32)a3 + ((u32)a4 << 2) + 0x89C);
    return value != 0;
}

// 0x800B0104
extern "C" u32 fn_800B0104(u8* a3) {
    return *(u32*)(a3 + 0x28C) != 0;
}

// 0x80082A0C
extern "C" u32 fn_80082A0C(u8* a3, s32 a4) {
    return *(s32*)(a3 + 0x264) == a4;
}

// 0x8007527C
extern "C" u32 fn_8007527C(u8* a3) {
    s32 last = *(s32*)(a3 + 0x60) - 1;
    return last == *(s32*)(a3 + 0x5C);
}

// 0x800C2618
// Address of entry a4 (18 bytes each) of the table that starts at the first word of a3.
extern "C" u32 fn_800C2618(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return (u32)(table + a4 * 0x18);
}

// 0x800D5660
// Address of the block at +0xA4 of the object held at +0x14 of the first word of a3; 0 when none.
extern "C" u32 fn_800D5660(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return (u32)(sub + 0xA4);
}

// 0x800D5680
extern "C" s32 fn_800D5680(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x1A8);
}

// 0x800D56A0
extern "C" s32 fn_800D56A0(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x1A4);
}

// 0x800D56C0
extern "C" s32 fn_800D56C0(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 1;
    }
    return *(s32*)(sub + 0x58);
}

// 0x800D59D4
extern "C" s32 fn_800D59D4(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    return *(s32*)(sub + 0x60);
}

// 0x800D5800
extern "C" s32 fn_800D5800(u8* a3) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x10);
    if (sub == 0) {
        return -1;
    }
    return *(s32*)(sub + 0x14);
}

// 0x800D5838
// Stores a4 at +0xA0 of the object held at +0x14 of the first word of a3; returns that object (0 if none).
extern "C" u8* fn_800D5838(u8* a3, s32 a4) {
    u8* obj = *(u8**)a3;
    u8* sub = *(u8**)(obj + 0x14);
    if (sub == 0) {
        return 0;
    }
    *(s32*)(sub + 0xA0) = a4;
    return sub;
}

// 0x800C6EFC
extern "C" void fn_800C6EFC(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
    *(u32*)(a3 + 0x4) = 0;
    *(u32*)(a3 + 0x8) = 0;
    *(u32*)(a3 + 0xC) = 0;
    *(u32*)(a3 + 0x10) = 0;
}

// 0x800CA8F0
extern "C" void fn_800CA8F0(u8* a3) {
    *(u32*)(a3 + 0xC) = 0;
    *(u8*)(a3 + 0x10) = 0;
}

// 0x800CD9A4
extern "C" void fn_800CD9A4(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
}

// 0x800D4B68
// Clears the word at 0xD8; the original leaves its argument in r3, so the object comes back.
extern "C" u8* fn_800D4B68(u8* a3) {
    *(u32*)(a3 + 0xD8) = 0;
    return a3;
}

// 0x800D50C4
extern "C" void fn_800D50C4(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
}

// 0x800C5F44
extern "C" void fn_800C5F44(u8* a3) {
    *(u8*)(a3 + 0x268) = 0;
}

// 0x800C5F50
extern "C" void fn_800C5F50(u8* a3) {
    *(u8*)(a3 + 0x270) = 0;
}

// 0x800BD978
extern "C" void fn_800BD978(u8* a3) {
    *(s32*)(a3 + 0x268) = -1;
}

// 0x800BF180
extern "C" void fn_800BF180(u8* a3) {
    *(s32*)(a3 + 0x290) = 2;
}

// 0x800C15D8
extern "C" void fn_800C15D8(u8* a3) {
    *(s32*)(a3 + 0x268) = -1;
    *(s32*)(a3 + 0x264) = -1;
}

// 0x8008B9EC
extern "C" void fn_8008B9EC(u8* a3) {
    *(s32*)(a3 + 0x264) = -1;
    *(u32*)(a3 + 0x370) = 0;
    *(u32*)(a3 + 0x374) = 0;
    *(u32*)(a3 + 0x35C) = 0;
    *(s32*)(a3 + 0x360) = -1;
    *(s32*)(a3 + 0x36C) = -1;
    *(u32*)(a3 + 0x4CC) = 0;
}

// 0x8008C8E4
extern "C" void fn_8008C8E4(u8* a3, s32 a4) {
    *(u8*)(a3 + 0x268) = (u8)a4;
}

// 0x8008C414
extern "C" void fn_8008C414(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x378) = a4;
}

// 0x800C2174
extern "C" void fn_800C2174(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a5;
}

// 0x800CDC9C
// Appends a4 to the list at a3: the count is the first word, up to nine entries; a full list is left alone.
extern "C" void fn_800CDC9C(u8* a3, s32 a4) {
    s32 count = *(s32*)(a3 + 0x0);
    if (count >= 9) {
        return;
    }
    *(s32*)(a3 + 0x4 + count * 4) = a4;
    *(s32*)(a3 + 0x0) = count + 1;
}

// 0x800A5DBC
extern "C" void fn_800A5DBC(u8* a3) {
    if (*(u8*)(a3 + 0x266) != 0) {
        *(u8*)(a3 + 0x266) = 0;
    }
}

// 0x800AEF38
extern "C" s32 fn_800AEF38(u8* a3) {
    *(u32*)(a3 + 0xB4) = 0;
    return 1;
}

// 0x800BF870
extern "C" f32 fn_800BF870(u8* a3) {
    return *(f32*)(a3 + 0x264);
}

// 0x80094F98
extern "C" f32 fn_80094F98(u8* a3) {
    return *(f32*)(a3 + 0x35C);
}

// 0x8008236C
extern "C" void fn_8008236C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x274) += f1;
}

// 0x8008CE28
extern "C" void fn_8008CE28(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
    *(f32*)(a3 + 0x4) = f1;
    *(f32*)(a3 + 0x0) = f1;
}

// 0x80082A20
extern "C" void fn_80082A20(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x80082A2C
extern "C" void fn_80082A2C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x80082A38
extern "C" void fn_80082A38(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x80082A44
extern "C" void fn_80082A44(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

// 0x800C8A5C
extern "C" f32 fn_800C8A5C(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x8009A634
extern "C" f32 fn_8009A634(u8* a3) {
    return *(f32*)(a3 + 0x1C0);
}

// 0x8009A63C
extern "C" f32 fn_8009A63C(u8* a3) {
    return *(f32*)(a3 + 0x1C0);
}
