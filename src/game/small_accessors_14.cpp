// Small field accessors and constant returns, fourteenth batch. Each function reads or writes the
// field at the offset in its comment of the object passed in as an address (the Win32 build's
// pointers are 32-bit). Constant returns give the value the PowerPC code loads into r3.
#include "types.h"

// 0x8000B8D4
extern "C" void fn_8000B8D4(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x148);
    if (a4 != 0) {
        flags |= 0x20;
    } else {
        flags &= ~0x20u;
    }
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B8FC
extern "C" void fn_8000B8FC(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x148);
    if (a4 != 0) {
        flags |= 0x40;
    } else {
        flags &= ~0x40u;
    }
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8003CB08
// Reads the byte at the object's start and clears it.
extern "C" u8 fn_8003CB08(u8* a3) {
    u8 v = *(u8*)a3;
    *(u8*)a3 = 0;
    return v;
}

// 0x80044598
extern "C" s32 NoChargeCallback_Poll(u8* a3) {
    *(u8*)(a3 + 0x44) = 1;
    *(u8*)(a3 + 0x47) = 0;
    return 0;
}

// 0x800526D4
extern "C" u8* fn_800526D4(u8* a3) {
    return a3 + 0x24;
}

// 0x8003CAE0
// 1 when the flag bits 0xC at +0x1C are set or the byte at +0x2C is nonzero, else 0.
extern "C" s32 fn_8003CAE0(u8* a3) {
    if ((*(u32*)(a3 + 0x1C) & 0xC) != 0) {
        return 1;
    }
    if (*(u8*)(a3 + 0x2C) != 0) {
        return 1;
    }
    return 0;
}

// 0x8000973C
extern "C" s32 fn_8000973C(void) {
    return 0;
}

// 0x800294B4
extern "C" s32 fn_800294B4(void) {
    return 2;
}

// 0x8002AC70
extern "C" s32 fn_8002AC70(void) {
    return 1;
}

// 0x8004B574
extern "C" s32 fn_8004B574(void) {
    return 0;
}

// 0x8004B57C
extern "C" s32 fn_8004B57C(void) {
    return 0;
}

// 0x80050588
extern "C" s32 fn_80050588(void) {
    return 0;
}

// 0x80050590
extern "C" s32 fn_80050590(void) {
    return 0;
}

// 0x80050598
extern "C" s32 fn_80050598(void) {
    return 0;
}

// 0x800505A0
extern "C" s32 fn_800505A0(void) {
    return 0;
}

// 0x8007A2C0
extern "C" s32 fn_8007A2C0(void) {
    return 0;
}

// 0x8007A2CC
extern "C" s32 fn_8007A2CC(void) {
    return 0;
}

// 0x8007A2D4
extern "C" s32 fn_8007A2D4(void) {
    return 0;
}

// 0x8007A2E0
extern "C" s32 fn_8007A2E0(void) {
    return 0;
}

// 0x8007A2EC
extern "C" s32 fn_8007A2EC(void) {
    return 0;
}

// 0x8007A2F8
extern "C" s32 fn_8007A2F8(void) {
    return 0;
}

// 0x8007A304
extern "C" s32 fn_8007A304(void) {
    return 0;
}

// 0x8007A310
extern "C" s32 fn_8007A310(void) {
    return 0;
}

// 0x8007A338
extern "C" s32 fn_8007A338(void) {
    return 5;
}
