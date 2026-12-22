// Small functions in 0x80143Axx-0x8018Dxxx (renderer/debug table helpers, list append, video mode select).
#include <string.h>
#include "types.h"
#include "engine/rend.h"

extern "C" {

void     Image_Init4bppSwapped(void* a, void* b, void* c, s32 w, s32 h, const char* name);       // 0x80149B4C
void     UIAtlasPool_Init(void* p, s32 a, s32 b);                                           // 0x80187B68

void     UI_ComputeViewport(void* p);                                                         // 0x8018A1FC

void     UIAtlas_DrawEntry(void* a, void* b, void* c, s32 idx);                              // 0x80187E90
void     UILayer_DrawRects(void* a, void* b, void* c, s32 idx);                              // 0x80188768
void     UIOverlay_EndPass(void);                                                            // 0x80188FC0
void     UIOverlay_BeginGX(void);                                                            // 0x80189410

extern u8        lbl_80377938[];     // 0x80377938 (static debug buffer block)
extern u8        gScreenTextImage[];     // 0x80412B80 (static record)

extern const char lbl_803812E0[];    // 0x803812E0 (debug name string)
extern const char lbl_803812EC[];    // 0x803812EC (debug name string)

extern u8*       gVideoModeRecords[];     // 0x805FB620 (per-mode record pointers, index 0..1)
extern s32       gScreenTextX;       // 0x805FB628
extern s32       gScreenTextY;       // 0x805FB62C
extern s32       gScreenTextColor;       // 0x805FB630
extern s32       gVideoModeIndex;       // 0x805FB634 (current mode index)
extern u8        gVideoModeSelect[];     // 0x805FB638 (video mode selector, read as s32)

}

extern "C" {

extern "C" {

}

extern "C" {
void VideoMode_Select(void);  // 0x80188C2C
}

// 0x801842E0
// Walks the linked list starting at obj+4 (next pointer at +0); for each entry with flag bit 2 at -0xAC
// stores arg1/arg2 into its -0x88/-0x84 fields.
void fn_801842E0(void* arg0, s32 arg1, s32 arg2) {
    u8* p = *(u8**)((u8*)arg0 + 0x4);
    while (p != NULL) {
        if (*(s32*)(p - 0xAC) & 0x4) {
            *(s32*)(p - 0x88) = arg1;
            *(s32*)(p - 0x84) = arg2;
        }
        p = *(u8**)p;
    }
}

// 0x80187DB8
// Walks the entry table at arg0+4 (count at +0, 0xC-byte entries). Entries with a non-zero second word are
// dispatched to UIAtlas_DrawEntry (first word set) or UILayer_DrawRects; the first live entry calls UIOverlay_EndPass when arg2 is NULL,
// and UIOverlay_BeginGX runs at the end in that case.
void UIAtlas_DrawAll(void* arg0, void* arg1, void* arg2) {
    u8* a = (u8*)arg0;
    s32 seen = 0;
    s32 off = 0;
    for (s32 i = 0; i < *(s32*)a; i++) {
        u8* tbl = *(u8**)(a + 0x4);
        if (*(s32*)(tbl + off + 0x4) != 0) {
            if (seen == 0) {
                seen = 1;
                if (arg2 == NULL) {
                    UIOverlay_EndPass();
                }
            }
            if (*(s32*)(*(u8**)(a + 0x4) + off) != 0) {
                UIAtlas_DrawEntry(arg0, arg1, arg2, i);
            } else {
                UILayer_DrawRects(arg0, arg1, arg2, i);
            }
        }
        off += 0xC;
    }
    if (seen != 0 && arg2 == NULL) {
        UIOverlay_BeginGX();
    }
}

// 0x80188D24
// Initialises the two static debug records at gScreenTextImage and lbl_80377938, clears the mode globals and refreshes the mode.
void VideoMode_Init(void) {
    gVideoModeRecords[0] = lbl_80377938 + 0x2040;
    Image_Init4bppSwapped(gScreenTextImage, lbl_80377938 + 0x40, lbl_80377938, 0x80, 0x80, lbl_803812E0);
    *(u8**)(gVideoModeRecords[0] + 0x8C) = gScreenTextImage;
    gVideoModeRecords[1] = lbl_80377938 + 0x7B98;
    Image_Init4bppSwapped(gScreenTextImage + 0x20, lbl_80377938 + 0x3B98, lbl_80377938 + 0x3B58, 0x100, 0x80, lbl_803812EC);
    *(u8**)(gVideoModeRecords[1] + 0x8C) = gScreenTextImage + 0x20;
    UIAtlasPool_Init(gScreenTextImage + 0x40, 2, 0x2000);
    UI_ComputeViewport(gScreenTextImage + 0x60);
    gScreenTextX = 0;
    gScreenTextY = 0;
    gScreenTextColor = -1;
    gVideoModeIndex = -1;
    *(s32*)gVideoModeSelect = 0;
    VideoMode_Select();
}

// 0x8018CD34
// If bit 1 (0x2) of the flags at +0x64 is set, calls the function pointer at +0x1C of the object at +0x138, passing this.
s32 fn_8018CD34(u8* arg0) {
    if (*(s32*)(arg0 + 0x64) & 0x2) {
        u8* sub = *(u8**)(arg0 + 0x138);
        ((void (*)(u8*))*(void**)(sub + 0x1C))(arg0);
    }
    return 0;
}

// 0x8018CE64
// Copies float blocks into the object: 3 floats from a to +0x20, 4 floats from b to +0x2C, 12 floats from c to +0x3C.
// Each source is optional (NULL skips it).
void fn_8018CE64(void* arg0, void* arg1, void* arg2, void* arg3) {
    u8* obj = (u8*)arg0;
    s32 i;
    if (arg1 != NULL) {
        for (i = 0; i < 3; i++) {
            *(f32*)(obj + 0x20 + i * 4) = *(f32*)((u8*)arg1 + i * 4);
        }
    }
    if (arg2 != NULL) {
        for (i = 0; i < 4; i++) {
            *(f32*)(obj + 0x2C + i * 4) = *(f32*)((u8*)arg2 + i * 4);
        }
    }
    if (arg3 != NULL) {
        for (i = 0; i < 12; i++) {
            *(f32*)(obj + 0x3C + i * 4) = *(f32*)((u8*)arg3 + i * 4);
        }
    }
}

}  // extern "C"
