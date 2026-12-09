// Drafts miss361: vector helpers (0x801C9000, 0x801CEC30, 0x801D0084, 0x801D0114), a color
// alpha scale (0x801E3CE0), audio voice-state update (0x80201AD8), the audio manager
// constructor (0x802080B8) and a record release/teardown (0x80185A64).
#include "types.h"

extern "C" {

void SgDrawQueue_Init(u8* p);
void SgDrawQueue_Flush(u8* p);
void SgDrawQueue_Free(u8* p);
void SgScene_BuildDrawArrays(u8* p, s32 b);
void SgLights_SelectForRecords(u8* p);
void fn_80171228(s32 a, s32 b, s32 c, f32 scale);

extern u8  lbl_80412B20[];   // static record

extern u8* gSgMem;     // global object pointer

}

extern "C" {

// 0x801E3CE0
// Scales the alpha byte of color by (a + 1) / 256; the RGB bytes are kept.
u32 Color_ScaleAlpha(u32 color, s32 a) {
    u32 alpha = (color >> 24) * (u32)(a + 1);

    return ((alpha << 16) & 0xFF000000u) | (color & 0xFFFFFFu);
}

// 0x80185A64
// Tears down a record: releases each of its 0x20-byte entries, calls the global object's
// hook with the record's pointer, and clears the record slots.
void fn_80185A64(u8* arg0, s32 arg1) {
    s32 temp_r31;
    s32 i;
    u8* item;

    temp_r31 = *(s32*)(lbl_80412B20 + 0x30);
    if (temp_r31 == 0) {
        SgDrawQueue_Init(lbl_80412B20);
    }
    SgScene_BuildDrawArrays(arg0, arg1);
    SgLights_SelectForRecords(arg0);
    item = *(u8**)(arg0 + 0x5C);
    for (i = 0; i < *(s32*)(arg0 + 0x68); i++) {
        fn_80171228(*(s32*)(item + 0x10), *(s32*)(item + 0x18), *(s32*)(arg0 + 0x58), *(f32*)(item + 0x14));
        item += 0x20;
    }
    (*(void (**)(void*, void*))(gSgMem + 0x10))(*(u8**)(arg0 + 0x5C), gSgMem);
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    *(s32*)(arg0 + 0x64) = 0;
    if (temp_r31 == 0) {
        SgDrawQueue_Flush(lbl_80412B20);
        SgDrawQueue_Free(lbl_80412B20);
    }
}

}  // extern "C"
