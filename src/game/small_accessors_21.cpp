// Small table lookups, float accessors and field stores, twenty-first batch. Each function reads or writes
// the fields at the offsets in its comment of the object passed in as an address (the Win32 build's pointers
// are 32-bit). Table lookups return 0 (or NULL) when the index is out of range, as the PowerPC code does.
#include "types.h"

// 0x801842B0
// Returns the pointer 4 bytes before a3 (the header of a block), or NULL when a3 is NULL.
extern "C" u8* fn_801842B0(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return a3 - 0x4;
}

// 0x801842C8
// Returns the pointer 16 bytes before a3 (the header of a block), or NULL when a3 is NULL.
extern "C" u8* fn_801842C8(u8* a3) {
    if (a3 == 0) {
        return 0;
    }
    return a3 - 0x10;
}

// 0x80196B24
// Returns the address of the last of the records at +0x74 (0x60 bytes each) when the count at +0x40 is
// positive, else NULL.
extern "C" u32 UIRenderModule_TopMatrix(u8* a3) {
    s32 count = *(s32*)(a3 + 0x40);
    if (count > 0) {
        return (u32)(a3 + (count - 1) * 0x60 + 0x74);
    }
    return 0;
}

// 0x80196C9C
// Returns the address of the last of the records at +0x418 (0x20 bytes each) when the count at +0x404 is
// 1 to 10, else NULL.
extern "C" u32 UIRenderModule_TopColor(u8* a3) {
    s32 count = *(s32*)(a3 + 0x404);
    if (count > 0 && count <= 0xA) {
        return (u32)(a3 + (count - 1) * 0x20 + 0x418);
    }
    return 0;
}

// 0x801A0DF0
// Returns the float at +0x148.
extern "C" f32 UIImage_GetWidth(u8* a3) {
    return *(f32*)(a3 + 0x148);
}

// 0x801A0DF8
// Returns the float at +0x74 times the float at +0x148.
extern "C" f32 UIImage_GetScaledWidth(u8* a3) {
    return *(f32*)(a3 + 0x74) * *(f32*)(a3 + 0x148);
}

// 0x801A0E08
// Returns the float at +0x14C.
extern "C" f32 UIImage_GetHeight(u8* a3) {
    return *(f32*)(a3 + 0x14C);
}

// 0x801A4034
// Returns the float at +0x140.
extern "C" f32 UISlider_GetNormalizedValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x140);
}

// 0x801A4048
// Returns the float at +0x14C.
extern "C" f32 UISlider_GetMinValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x14C);
}

// 0x801A405C
// Returns the float at +0x150.
extern "C" f32 UISlider_GetMaxValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x150);
}

// 0x801A4070
// Returns the float at +0x154.
extern "C" f32 UISlider_GetIncValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x154);
}

// 0x801A4084
// Returns the float at +0x144.
extern "C" f32 UISlider_GetShownValue(u8* a3) {
    return *(f32*)(a3 + 0x144);
}

// 0x801A403C
// Stores f1 at +0x14C; returns 0.
extern "C" s32 UISlider_SetMinValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x14C) = f1;
    return 0;
}

// 0x801A4050
// Stores f1 at +0x150; returns 0.
extern "C" s32 UISlider_SetMaxValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x150) = f1;
    return 0;
}

// 0x801A4064
// Stores f1 at +0x154; returns 0.
extern "C" s32 UISlider_SetIncValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x154) = f1;
    return 0;
}

// 0x801A4078
// Stores f1 at +0x158; returns 0.
extern "C" s32 UISlider_SetEaseSpeed(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x158) = f1;
    return 0;
}

// 0x801A2748
// Clears the value at +0x140 when it is set; always returns -1.
extern "C" s32 UIModel_UnloadAsset(u8* a3) {
    if (*(s32*)(a3 + 0x140) != 0) {
        *(s32*)(a3 + 0x140) = 0;
    }
    return -1;
}

// 0x801AA728
// Returns the float at +0x0.
extern "C" f32 fn_801AA728(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801AA794
// Returns the word at +0x10.
extern "C" s32 fn_801AA794(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

// 0x801AB7D4
// Clears bit 0x2 of the flags at +0x1C; returns 0.
extern "C" s32 fn_801AB7D4(u8* a3) {
    *(u32*)(a3 + 0x1C) &= ~0x2u;
    return 0;
}

// 0x801AB7F0
// Returns the float at +0x20.
extern "C" f32 fn_801AB7F0(u8* a3) {
    return *(f32*)(a3 + 0x20);
}

// 0x801AB7F8
// Stores f1 at +0x24; returns 0.
extern "C" s32 UIAnimPlayer_SetTime(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x24) = f1;
    return 0;
}

// 0x801AB804
// Returns the float at +0x24.
extern "C" f32 UIAnimPlayer_GetTime(u8* a3) {
    return *(f32*)(a3 + 0x24);
}

// 0x801AB818
// Returns the float at +0x28.
extern "C" f32 fn_801AB818(u8* a3) {
    return *(f32*)(a3 + 0x28);
}

// 0x801ADF5C
// Returns the address of the block at +0x3C.
extern "C" u8* fn_801ADF5C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801B62C8
// Returns the halfword at +0x32 of the object that the pointer at +0x4 refers to.
extern "C" u32 fn_801B62C8(u8* a3) {
    u8* obj = *(u8**)(a3 + 0x4);
    return *(u16*)(obj + 0x32);
}

// 0x801B3938
// Returns the word at +0x64.
extern "C" s32 fn_801B3938(u8* a3) {
    return *(s32*)(a3 + 0x64);
}

// 0x801B6ACC
// Stores a4 at +0x88.
extern "C" void fn_801B6ACC(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x88) = a4;
}

// 0x801C5C60
// Sets bit 0x1 and clears bit 0x2 of the flags at +0x4.
extern "C" void fn_801C5C60(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x4);
    flags |= 0x1u;
    flags &= ~0x2u;
    *(u32*)(a3 + 0x4) = flags;
}
