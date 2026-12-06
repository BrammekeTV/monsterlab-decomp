// Small field setters and clearers (real bodies, not tail calls), twelfth batch. Each one writes the
// fields at the offsets in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Callers pass the object first, then the value(s).
#include "types.h"

// 0x8000B880
extern "C" void fn_8000B880(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x18) = a4;
}

// 0x8000B924
extern "C" void fn_8000B924(u8* a3, s32 a4, s32 a5) {
    u32 flags = (*(u32*)(a3 + 0x148) | 1u) & ~2u;
    u32 mask = *(u32*)(a3 + 0x14c);
    *(s32*)(a3 + 0x150) = a5;
    *(u32*)(a3 + 0x14c) = mask | (u32)a4;
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B948
extern "C" void fn_8000B948(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x148);
    *(s32*)(a3 + 0x150) = 0;
    flags &= ~1u;
    *(u32*)(a3 + 0x14c) = 0;
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B97C
extern "C" void fn_8000B97C(u8* a3) {
    *(u32*)(a3 + 0x148) &= ~2u;
}

// 0x8000BD68
extern "C" void fn_8000BD68(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x64) |= (u32)a4;
}

// 0x8001AFB4
extern "C" void fn_8001AFB4(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x24) = a4;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x42C) = 0;
    *(u8*)(a3 + 0x430) = 0;
}

// 0x8001B09C
extern "C" void fn_8001B09C(u8* a3, s32 a4) {
    u8* p = *(u8**)(a3 + 0x24);
    u8* q = *(u8**)p;
    *(u32*)(q + 0x28) |= 0x200u;
    *(s32*)(a3 + 0x42C) = a4;
}

// 0x8002A178
extern "C" void fn_8002A178(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x11C) = a4;
}

// 0x8003107C
extern "C" void fn_8003107C(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
}

// 0x80032EB0
extern "C" void fn_80032EB0(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x18) = a5;
    *(s32*)(a3 + 0x1C) = a4;
}

// 0x800359F4
extern "C" void fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
    *(f32*)(a3 + 0x8) = f3;
}

// 0x800428B8
extern "C" void fn_800428B8(u8* a3, s32 a4) {
    *(u8*)(a3 + 0xD) = (u8)a4;
}

// 0x80041874
extern "C" void fn_80041874(u8* a3) {
    *(u8*)(a3 + 0x0) = 0;
}

// 0x800445B0
extern "C" void NoChargeCallback_Reset(u8* a3) {
    *(u8*)(a3 + 0x44) = 0;
    *(u8*)(a3 + 0x47) = 0;
}

// 0x80044C58
extern "C" void fn_80044C58(u8* a3) {
    *(u8*)(a3 + 0x13C) = 0;
    *(s32*)(a3 + 0x144) = 0;
    *(u8*)(a3 + 0x13D) = 0;
    *(u8*)(a3 + 0x13E) = 0;
    *(u8*)(a3 + 0x13F) = 0;
    *(u8*)(a3 + 0x140) = 0;
    *(u8*)(a3 + 0x141) = 0;
}

// 0x80052504
extern "C" void fn_80052504(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0xC) = 0;
    *(s32*)(a3 + 0x10) = 0;
    *(s32*)(a3 + 0x14) = 0;
    *(u8*)(a3 + 0x18) = 1;
    *(u8*)(a3 + 0x19) = 0;
}

// 0x80054840
extern "C" void ScalarCopy(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x0);
}

// 0x8005B648
extern "C" void CharacterSetTurningRate(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x9DC) = f1;
}

// 0x8005353C
extern "C" void CharacterSetMoveInNIS(u8* a3, s32 a4) {
    if (*(s32*)(a3 + 0xA00) != 0) {
        *(u8*)(a3 + 0x895) = (u8)a4;
    }
}

// 0x80053550
extern "C" void fn_80053550(u8* a3, s32 a4) {
    *(s32*)(a3 + 0xA00) = a4;
}

// 0x80053AE8
extern "C" void fn_80053AE8(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x0) |= (u32)a4;
}

// 0x800505B0
extern "C" void fn_800505B0(u8* a3) {
    *(u32*)(a3 + 0x15C) |= 0x400000u;
}

// 0x8006D248
extern "C" void fn_8006D248(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x268) = a4;
}

// 0x8006FA44
extern "C" void fn_8006FA44(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a6;
    *(s32*)(a3 + 0x8) = a7;
    *(s32*)(a3 + 0xC) = a8;
    *(s32*)(a3 + 0x10) = a5;
}

// 0x80075264
extern "C" void fn_80075264(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x58) = a4;
}

// 0x8007A680
extern "C" void fn_8007A680(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x0) = a4;
    *(s32*)(a3 + 0x4) = a5;
}

// 0x8007C110
extern "C" void fn_8007C110(u8* a3) {
    *(s32*)(a3 + 0x29C) = 0;
}

// 0x8007C4AC
extern "C" void fn_8007C4AC(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0x24) = 0;
    *(s32*)(a3 + 0x38) = 0;
    *(u8*)(a3 + 0x3C) = 0;
}

// 0x800676D4
extern "C" void fn_800676D4(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x0);
}

// 0x8006CB54
extern "C" void fn_8006CB54(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x210);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x214);
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x218);
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x21C);
}

// 0x8007A418
extern "C" void fn_8007A418(u8* a3, u8* a4, u8* a5) {
    *(f32*)(a4 + 0x0) = *(f32*)(a3 + 0x1C);
    *(f32*)(a5 + 0x0) = *(f32*)(a3 + 0x20);
}

// 0x8007A42C
extern "C" void fn_8007A42C(u8* a3, u8* a4, u8* a5) {
    *(f32*)(a4 + 0x0) = *(f32*)(a3 + 0x28);
    *(f32*)(a5 + 0x0) = *(f32*)(a3 + 0x24);
}

// 0x80066960
extern "C" void fn_80066960(u8* a3) {
    u8* p = *(u8**)(a3 + 0x0);
    if (p == 0) {
        return;
    }
    *(u32*)(p + 0x0) = 0;
    *(u32*)(a3 + 0x0) = 0;
}
