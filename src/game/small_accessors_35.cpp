// Small state cells and tests, fourteenth round of leaves: byte and int cell tests, flag resets, store-through
// functions, range tests, indexers into the script signature table, and three that show or hide a UI group by
// hash (the hashes are left as numbers until the groups are named). The cells keep their lbl_ names.
#include "types.h"

extern s32 gFrameBufferWidth;
extern s32 gFrameBufferHeight;

extern u8  gScriptSigs[];

extern u8  lbl_805F98B0;
extern u8  gTextureCopyJobActive;
extern u8* gTextureCopyJobTexture;
extern u8  lbl_805FBA40[];
extern u8  lbl_805FBA44[];
extern u8  lbl_805FBA48[];
extern u8  lbl_805FBA4C[];
extern s32 gTextureCopyJobSliceCount;
extern s32 gTextureCopyJobSlice;

// 1 when the argument is in 0x2B..0x5B.
// 0x80106988
extern "C" u32 fn_80106988(u32 a3) {
    if (a3 < 0x2B) return 0;
    if (a3 >= 0x5C) return 0;
    return 1;
}

// 0x8015DE74
extern "C" s32 VideoGX_GetFrameBufferSize(s32 a3, u8* a4, u8* a5, u8* a6) {
    *(s32*)a5 = gFrameBufferWidth;
    *(s32*)a6 = gFrameBufferHeight;
    *(s32*)a4 = 16;
    return gFrameBufferHeight;
}

// Field at +0xCC of entry a4 - 1 of the pointer table at +0x14 (0 for a4 == 0).
// 0x8018C9DC
extern "C" u8* ScreenSets_GetFont(u8* a3, s32 a4) {
    if (a4 != 0) return *(u8**)(*(u8**)(a3 + (a4 - 1) * 4 + 0x14) + 0xCC);
    return 0;
}

// The script signature table has 0x211 entries of 52 bytes; these read one field of an entry.
// 0x801E23D8
extern "C" s32 fn_801E23D8(u32 a3) {
    if (a3 >= 0x211) return -1;
    return *(s32*)(gScriptSigs + a3 * 52 + 12);
}

// 0x801FBE38
extern "C" void TextureCopyJob_Start(s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) {
    *(s32*)&gTextureCopyJobTexture = a3;
    *(s32*)lbl_805FBA40 = a5;
    *(s32*)lbl_805FBA44 = a6;
    *(s32*)lbl_805FBA48 = a7;
    *(s32*)lbl_805FBA4C = a8;
    gTextureCopyJobActive = 1;
    lbl_805F98B0 = 0;
    gTextureCopyJobSliceCount = a4;
    gTextureCopyJobSlice = 0;
}
