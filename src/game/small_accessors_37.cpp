// Tail-call helpers whose targets carry names (the trailing address comment on each prototype tells the
// lint which asm tail call it is), sixteenth round of leaves. The first three were dropped by mistake when
// small_accessors_34 was written (their leaf files were removed and the definitions never made it in); they
// are restored here.
#include "types.h"

extern "C" s32  UIList_Realloc(u8*, void*, s32);                 // 0x80195608

extern "C" u8*  TimeStamp_SetNow(void*);

extern u8 gStatsTimer[];

extern f32 lbl_805FFD54;

// 0x80195564
extern "C" s32 fn_80195564(u8* a3, u8* a4) { return UIList_Realloc(a3, a4, *(s32*)a3 - 1); }  // lint:ok UIList_Realloc is fn_80195608 in the asm

// 0x8016E2FC
extern "C" u8* fn_8016E2FC(void) { return TimeStamp_SetNow(gStatsTimer); }

// 0x801C9148
extern "C" void fn_801C9148(u8* a3, u8* a4, f32 f1) {
    f32 d = *(f32*)(a3 + 12) - *(f32*)(a3 + 8);
    *(f32*)a4 = d;
    f32 r = lbl_805FFD54 - *(f32*)a3;
    *(f32*)a4 = d * (lbl_805FFD54 / (f1 * r));
}
