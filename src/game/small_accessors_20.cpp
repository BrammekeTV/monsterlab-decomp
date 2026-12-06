// Small field stores, counters, constant returns and pointer helpers, twentieth batch. Each function
// reads or writes the fields at the offsets in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Constant returns give the value the PowerPC code loads into r3.
#include "types.h"

// 0x80168100
// Copies the three floats of a5 to a4; a3 is unused.
extern "C" void fn_80168100(s32 a3, u8* a4, u8* a5) {
    (void)a3;
    *(f32*)(a4 + 0x0) = *(f32*)(a5 + 0x0);
    *(f32*)(a4 + 0x4) = *(f32*)(a5 + 0x4);
    *(f32*)(a4 + 0x8) = *(f32*)(a5 + 0x8);
}

// 0x8016EB20
// Returns its argument unchanged (the original leaves it in r3).
extern "C" u8* fn_8016EB20(u8* a3) {
    return a3;
}

// 0x8015EC9C
extern "C" u8* fn_8015EC9C(u8* a3, f32 a, f32 b) {
    (void)a;
    (void)b;
    return a3;
}

// 0x80196668
extern "C" s32 UIRenderModule_ResetMatrixStack(u8* a3) {
    *(u32*)(a3 + 0x40) = 0;
    return 0;
}

// 0x80196B10
// Counts the value at +0x40 down by one.
extern "C" s32 UIRenderModule_PopMatrix(u8* a3) {
    s32 count = *(s32*)(a3 + 0x40);
    *(s32*)(a3 + 0x40) = count - 1;
    return 0;
}

// 0x80196C88
// Counts the value at +0x404 down by one.
extern "C" s32 UIRenderModule_PopColor(u8* a3) {
    s32 count = *(s32*)(a3 + 0x404);
    *(s32*)(a3 + 0x404) = count - 1;
    return 0;
}

// 0x80196D04
// Returns no object: the original leaves 0 in r3. The arguments are unused here.
extern "C" u8* fn_80196D04(void* obj, const char* name, const char* arg) {
    (void)obj;
    (void)name;
    (void)arg;
    return 0;
}

// 0x8019B880
extern "C" s32 fn_8019B880(void) {
    return 0;
}

// 0x8019CBE4
extern "C" s32 fn_8019CBE4(void) {
    return 0;
}

// 0x8019CE50
extern "C" s32 fn_8019CE50(void) {
    return 0;
}

// 0x801999CC
extern "C" s32 fn_801999CC(void) {
    return -1;
}

// 0x80198290
extern "C" s32 fn_80198290(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x8) = a4;
    return 0;
}

// 0x8019829C
extern "C" s32 fn_8019829C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x1C) = f1;
    return 0;
}

// 0x801970AC
// True when the block at +0x8 of a3 has both of its counts at +0x4 and +0x8 set.
extern "C" s32 UIReapFont_IsLoaded(u8* a3) {
    u8* block = *(u8**)(a3 + 0x8);
    if (*(s32*)(block + 0x4) == 0) {
        return 0;
    }
    if (*(s32*)(block + 0x8) == 0) {
        return 0;
    }
    return 1;
}

// 0x8018D524
// Stores a5 at +0x88 of entry a4 of the table at a3 (four bytes per entry); returns that entry.
extern "C" u32 fn_8018D524(s32 a3, s32 a4, s32 a5) {
    u8* entry = (u8*)(uintptr_t)(u32)a3 + ((u32)a4 << 2);
    *(s32*)(entry + 0x88) = a5;
    return (u32)entry;
}
