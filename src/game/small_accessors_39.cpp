// Round 23 of leaves: event sends with a fixed hash, data-address getters, allocator wrappers and small stores.
#include "types.h"
#include "revolution.h"

extern "C" void BumpPool_Startup(s32);

extern "C" void UIRfFont_MeasureString(u8*, s8*, s32*, s32*);
extern "C" s32  NodePool_ForEachUsed(u8*, void*, u8*);
extern "C" s32 NodePool_FreeItemVisitor(void*, void*);

extern u8 gScreenTextAtlas[];

extern char gLocalMonsterName[];
extern char gMonsterNameText[];

// 0x801210E4
extern "C" void fn_801210E4(u8* a3) {
    *(s32*)a3 = 0;
    BumpPool_Startup(0x20800);
}

// 0x80188EDC
extern "C" void ScreenText_MeasureString(u8* a3, u8* a4, u8* a5) {
    UIRfFont_MeasureString(*(u8**)(gScreenTextAtlas + 0x10), (s8*)a3, (s32*)a4, (s32*)a5);
}

// 0x801BA4A0
extern "C" s32 fn_801BA4A0(u8* a3) {
    u8* o = *(u8**)a3;
    return NodePool_ForEachUsed(o, (void*)NodePool_FreeItemVisitor, o);
}

// 0x8013E3F0
extern "C" u8* Matchup_GetLocalMonsterName(void) { return ((u8*)gLocalMonsterName); }

// 0x8013E774
extern "C" u8* Matchup_GetMonsterNameText(void) { return ((u8*)gMonsterNameText); }
