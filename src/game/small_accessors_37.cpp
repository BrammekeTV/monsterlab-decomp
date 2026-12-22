// Tail-call helpers whose targets carry names (the trailing address comment on each prototype tells the
// lint which asm tail call it is), sixteenth round of leaves. The first three were dropped by mistake when
// small_accessors_34 was written (their leaf files were removed and the definitions never made it in); they
// are restored here.
#include "types.h"

extern "C" s32  UIList_Realloc(u8*, void*, s32);                 // 0x80195608

// 0x80195564
extern "C" s32 Thunk_UIList_Realloc(u8* a3, u8* a4) { return UIList_Realloc(a3, a4, *(s32*)a3 - 1); }  // lint:ok UIList_Realloc is UIList_Realloc in the asm
