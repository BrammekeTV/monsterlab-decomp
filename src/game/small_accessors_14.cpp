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

// 0x800531BC
extern "C" void fn_800531BC(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x838);
    if (a4 != 0) {
        flags |= 0x02000000;
    } else {
        flags &= ~0x02000000u;
    }
    *(u32*)(a3 + 0x838) = flags;
}

// 0x80024D98
extern "C" void fn_80024D98(u8* a3) {
    *(u8*)(a3 + 0xFD) = 1;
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

// 0x8005F444
// Returns the byte at +2 when the flag bit at +0 is set, else -1.
extern "C" s32 BoneRefGetIndex(u8* a3) {
    if ((*(u16*)a3 & 1) != 0) {
        return *(u8*)(a3 + 0x2);
    }
    return -1;
}

// 0x8006B9CC
// 1 when the object's sub-record (at +0x160, then +0x4) has bit 2 set in its word at +0x20, else 0.
extern "C" s32 fn_8006B9CC(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x160);
    if (sub == 0) {
        return 0;
    }
    u8* rec = *(u8**)(sub + 0x4);
    if ((*(u32*)(rec + 0x20) & 2) == 0) {
        return 0;
    }
    return 1;
}

// 0x8005C148
// Address of entry a4 in the 0x30-byte table at +0x4.
extern "C" u8* SkeletonGetBone(u8* a3, s32 a4) {
    u8* table = *(u8**)(a3 + 0x4);
    return table + (u32)a4 * 0x30u;
}

// 0x800533A4
extern "C" u32 fn_800533A4(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x4);
    return (u32)sub + 0xC;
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

// 0x80034048
// The pointer at +0x20 when the word at +0x8 is 1, else null.
extern "C" u8* fn_80034048(u8* a3) {
    u8* r = 0;
    if (*(s32*)(a3 + 0x8) == 1) {
        r = *(u8**)(a3 + 0x20);
    }
    return r;
}

// 0x8003FFA4
// When the byte at +0x88 is 1, copies the sub-record (+0x8C word, +0x90 byte, +0x94 word) into a4;
// returns the byte at +0x88.
extern "C" u32 DebugActionMenu_TakeChoice(u8* a3, u8* a4) {
    if (*(u8*)(a3 + 0x88) == 1) {
        *(u32*)(a4 + 0x0) = *(u32*)(a3 + 0x8C);
        *(u8*)(a4 + 0x4) = *(u8*)(a3 + 0x90);
        *(u32*)(a4 + 0x8) = *(u32*)(a3 + 0x94);
    }
    return *(u8*)(a3 + 0x88);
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

// 0x80030AA0
extern "C" s32 fn_80030AA0(void) {
    return 0;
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
