// Misc 0x8018xxxx helpers: texture record loader, screen-set teardown, UI viewport, cursor removal,
// text measurement.
#include <string.h>
#include <stdint.h>
#include "types.h"
#include "engine/rend.h"

extern "C++" u8* gSgMem;       // 0x805FB608: heap-like object; +0 alloc fn, +4 free fn

typedef void (*FreeFn)(void* p, void* heap);

extern "C" {

void RenderObjectWorld_Free(u8* arg0);                                                              // 0x8016D818
void  RenderObjectModel_Teardown(void* p);                                                           // 0x80172708
void  SgLight_Destroy(void* p);                                                           // 0x80173164
void  SgList_Remove(void* p);                                                           // 0x801731C8

}

extern "C" {

// 0x80185B4C
// Tears down a screen-set object: releases all nodes of the lists at +4 and +0x10 (decrementing the
// counters at +0x38/+0x3C), the object at +0x1C, then frees the object itself.
void RenderObjectWorld_Teardown(u8* arg0) {
    u8* n;
    while ((n = *(u8**)(arg0 + 0x4)) != NULL) {
        u8* node = n - 0xB8;
        if (*(s32*)(node + 0xC) & 4) {
            RenderObjectModel_Teardown(node);
        } else {
            u8* link = *(u8**)(node + 0xC0);
            u8* owner = (link != NULL) ? link - 4 : NULL;
            if (owner == arg0) {
                SgList_Remove(node + 0xB8);
                if (*(s32*)(node + 0xC) & 4) {
                    *(s32*)(arg0 + 0x38) = *(s32*)(arg0 + 0x38) - 1;
                }
            }
        }
    }
    *(s32*)(arg0 + 0x38) = 0;
    while ((n = *(u8**)(arg0 + 0x10)) != NULL) {
        u8* node = n - 4;
        if (*(s16*)(n + 0xE) & 4) {
            SgLight_Destroy(node);
        } else {
            u8* link = *(u8**)(node + 0xC);
            u8* owner = (link != NULL) ? link - 0x10 : NULL;
            if (owner == arg0) {
                SgList_Remove(node + 4);
                if (*(s16*)(node + 0x12) & 4) {
                    *(s32*)(arg0 + 0x3C) = *(s32*)(arg0 + 0x3C) - 1;
                }
            }
        }
    }
    *(s32*)(arg0 + 0x3C) = 0;
    if (*(s32*)(arg0 + 0x1C) != 0) {
        RenderObjectWorld_Free(arg0);
        *(s32*)(arg0 + 0x1C) = 0;
    }
    *(s32*)(arg0 + 0x0) = 0;
    (*(FreeFn*)(gSgMem + 4))(arg0, gSgMem);
}

}  // extern "C"

// Glyph lookup in the font's hashed table: entries are 0x10 bytes, chained while the low 6 bits match.
static u8* FontFindGlyph(u8* font, u8 c) {
    u8* e = font + 0x8C + font[3] * 4 + *(u16*)(font + 0xC + (c & 0x3F) * 2) * 16;
    for (;;) {
        u32 k = *(u16*)e;
        if (k == 0) return NULL;
        if (k == c) return e;
        if ((k & 0x3F) != (u32)(c & 0x3F)) return NULL;
        e += 0x10;
    }
}

extern "C" {

// 0x8018979C
// Measures a string with the font: *w = width (advance + kerning), *h = max glyph height.
// Unknown glyphs are skipped.
void UIRfFont_MeasureString(u8* font, const s8* str, s32* w, s32* h) {
    if (*str == 0) {
        *h = 0;
        *w = 0;
        return;
    }
    u8 c = (u8)*str++;
    u8* g = FontFindGlyph(font, c);
    if (g == NULL) return UIRfFont_MeasureString(font, str, w, h);
    *w = (s8)g[8];
    *h = (s8)g[9];
    while (*str != 0) {
        c = (u8)*str++;
        u8* k = FontFindGlyph(font, c);
        if (k == NULL) continue;
        s32 kern;
        if (!(g[0xF] & 2) || !(k[0xF] & 1)) {
            kern = 0;
        } else {
            u8* t = font + 0x8C + font[3] * 4 + *(u16*)(font + 8) * 16 + *(u16*)(g + 6) * 6;
            u32 gk = *(u16*)g;
            u32 kk = *(u16*)k;
            for (;;) {
                if (*(u16*)t != gk) { kern = 0; break; }
                u32 nk = *(u16*)(t + 2);
                if (nk > kk) { kern = 0; break; }
                if (nk == kk) { kern = *(s16*)(t + 4); break; }
                t += 6;
            }
        }
        s32 nw = *w + kern;
        *w = nw;
        *w = nw + (s8)k[8];
        s32 gh = (s8)k[9];
        if (*h < gh) *h = gh;
        g = k;
    }
}

}  // extern "C"
