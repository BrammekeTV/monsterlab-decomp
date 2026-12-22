#include "types.h"
#include "revolution.h"
#include <math.h>
#include "engine/math.h"
#include <string.h>
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

s32         UISetTexture(u8* el, s32 tex);                 // 0x801A11FC

ScriptValue fn_801A1208(u8* el);                           // 0x801A1208

void        UIImage_SetAlphaHitTest(u8* el, u32 v);                    // 0x801A1ABC

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)
}

typedef void (*ElemFn)(u8*, s32);

extern "C" {
void   UIRenderModule_DrawQuad(void* gx, void* a, u8* b, u8* c);            // 0x80195A58

s32    UIElement_ApplyBlendMode(void* obj);                                  // 0x8019B7D8

extern u8 gGXCopyFilter;             // 0x805F9212 (copy filter value)

extern u8 gGXShadowFlags;             // 0x805FB50C (GX shadow flags byte)

extern void* gUiRenderModule;          // 0x805FB658 (global render object)

void* UIAssetMgr_GetTexture(void* obj, char* name, u32 arg);                  // 0x8019AF88

u8* UIRenderModule_TopColor(u8*);  // 0x80196C9C

extern f32 lbl_805FF998;          // 0x805FF998

extern f32 lbl_805FF99C;          // 0x805FF99C
}

typedef void (*VFnObjInt)(u8* obj, s32 a);

extern "C" {
s32    UIElement_Update(u8* arg0, f32 farg0);                                    // 0x8019B6CC (UI element base update)

u8*    UIRenderModule_TopMatrix(u8* obj);                                                // 0x80196B24 (top of the transform stack)
}

typedef s32 (*UIVirtFn)(u8* self, s32 a);

extern "C" {
void fn_80149828(u8* arg0, u32* arg1, u8* arg2, u8* arg3, u8* arg4, u8* arg5);   // 0x80149828

u32  Image_GetPixel(u8* hdr, s32 x, s32 y);                             // 0x8015B82C
}

typedef void (*VFnObjS32)(u8* self, s32 a);

extern "C" {
void* UIEngineAlloc(s32 size, const char* file, void* tag, s32 line); // 0x8018D428 (alloc)

void  UIElement_InitBase(void* obj);                                    // 0x8019B2F4 (UI element base init)

extern u8     gUIImageVtable[];           // 0x80382E2C (vtable)

extern const char gStrUIImageCpp[];       // 0x80382E20 ("UIImage.cpp")

extern u8     lbl_805F9438;             // 0x805F9438 (alloc tag)
}

static const f32 kInv255 = 0.003921569f;

extern "C" {
s32 UIImage_SetVertexColours(u8* arg0, f32* arg1);  // 0x801A1238
}

// Element lookup using the log strings at gUIStringBlock +0x40 / +0x238.
static u8* FindElementD(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UILogDebugf(gUIStringBlock + 0x238, FormatHashString(hash));
        return NULL;
    }
    return el;
}

// Returns the element if it is an image (type 2, subtype 0), else logs and returns NULL.
static u8* FindImage(u32 hash) {
    u8* el = FindElementD(hash);
    if (el == NULL) return NULL;
    if (*(s32*)(el + 0x60) != 2) {
        UIDebugLog(gUIStringBlock + 0x3d0, FormatHashString(hash));
        return NULL;
    }
    if (*(s32*)(el + 0x13c) != 0) {
        UIDebugLog(gUIStringBlock + 0x498, FormatHashString(hash));
        return NULL;
    }
    return el;
}

static inline s32 ClampByte(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

// Quantise four floats (0..1) to a clamped RGBA word, byte-reversed like the game stores it.
static inline u32 PackColorSwapped(f32 r, f32 g, f32 b, f32 a) {
    u32 R = (u32)ClampByte((s32)(255.0f * r));
    u32 G = (u32)ClampByte((s32)(255.0f * g));
    u32 B = (u32)ClampByte((s32)(255.0f * b));
    u32 A = (u32)ClampByte((s32)(255.0f * a));
    return (R << 24) | (G << 16) | (B << 8) | A;
}

// Composes the element's 3x4 matrix at +0xF0 with the matrix m and writes the result to o.
static void ComposeMatrix(const u8* m, const u8* e, u8* o) {
    f32 m0 = *(f32*)(m + 0x00), m1 = *(f32*)(m + 0x04), m2 = *(f32*)(m + 0x08);
    f32 m3 = *(f32*)(m + 0x0C), m4 = *(f32*)(m + 0x10), m5 = *(f32*)(m + 0x14);
    f32 m6 = *(f32*)(m + 0x18), m7 = *(f32*)(m + 0x1C), m8 = *(f32*)(m + 0x20);
    f32 m9 = *(f32*)(m + 0x24), m10 = *(f32*)(m + 0x28), m11 = *(f32*)(m + 0x2C);
    f32 a0 = *(f32*)(e + 0xF0), a1 = *(f32*)(e + 0xF4), a2 = *(f32*)(e + 0xF8);
    f32 a3 = *(f32*)(e + 0xFC), a4 = *(f32*)(e + 0x100), a5 = *(f32*)(e + 0x104);
    f32 a6 = *(f32*)(e + 0x108), a7 = *(f32*)(e + 0x10C), a8 = *(f32*)(e + 0x110);
    f32 a9 = *(f32*)(e + 0x114), a10 = *(f32*)(e + 0x118), a11 = *(f32*)(e + 0x11C);
    *(f32*)(o + 0x00) = (m6 * a2) + ((m0 * a0) + (m3 * a1));
    *(f32*)(o + 0x04) = (m7 * a2) + ((m1 * a0) + (m4 * a1));
    *(f32*)(o + 0x08) = (m8 * a2) + ((m2 * a0) + (m5 * a1));
    *(f32*)(o + 0x0C) = (m6 * a5) + ((m0 * a3) + (m3 * a4));
    *(f32*)(o + 0x10) = (m7 * a5) + ((m1 * a3) + (m4 * a4));
    *(f32*)(o + 0x14) = (m8 * a5) + ((m2 * a3) + (m5 * a4));
    *(f32*)(o + 0x18) = (m6 * a8) + ((m0 * a6) + (m3 * a7));
    *(f32*)(o + 0x1C) = (m7 * a8) + ((m1 * a6) + (m4 * a7));
    *(f32*)(o + 0x20) = (m8 * a8) + ((m2 * a6) + (m5 * a7));
    *(f32*)(o + 0x24) = m9 + ((m6 * a11) + ((m0 * a9) + (m3 * a10)));
    *(f32*)(o + 0x28) = m10 + ((m7 * a11) + ((m1 * a9) + (m4 * a10)));
    *(f32*)(o + 0x2C) = m11 + ((m8 * a11) + ((m2 * a9) + (m5 * a10)));
}

// Copies the element's 12 matrix floats (+0xF0) to o.
static void CopyMatrix(const u8* e, u8* o) {
    for (s32 i = 0; i < 12; i++) *(f32*)(o + i * 4) = *(f32*)(e + 0xF0 + i * 4);
}

extern "C" {
// Clamps a colour channel (scaled by 255) to 0..255.
static s32 ClampByteCh(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}
}

// Width/height (u16 at +4/+6) of the image header: the direct header at +0x144, else the one
// the +0x140 pointer points at, else 0.
static u16 ImageDim(u8* p, s32 off) {
    u8* hdr = *(u8**)(p + 0x144);
    if (hdr != NULL) return *(u16*)(hdr + off);
    u8** ref = *(u8***)(p + 0x140);
    if (ref != NULL) return *(u16*)(*ref + off);
    return 0;
}

// Expands a packed colour (byte0 = low byte) into 4 identical vertex colours of 4 floats each.
static void ExpandColor(f32* out, u32 c) {
    f32 r = kInv255 * (f32)(u8)c;
    f32 g = kInv255 * (f32)(u8)(c >> 8);
    f32 b = kInv255 * (f32)(u8)(c >> 16);
    f32 a = kInv255 * (f32)(c >> 24);
    for (int i = 0; i < 4; i++) {
        out[i * 4 + 0] = r;
        out[i * 4 + 1] = g;
        out[i * 4 + 2] = b;
        out[i * 4 + 3] = a;
    }
}

extern "C" {
// 0x80191B68
// Sets the image texture (virtual slot 0x2C) or clears it (slot 0x30) when tex is 0.
void UIImage_SetTexture(u32 a0, BOOL a1) {
    u8* el = FindImage(a0);
    if (el == NULL) return;
    if (a1 != 0) {
        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 2);
        UISetTexture(el, a1);
        return;
    }
    (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
}

// 0x80191CAC
ScriptValue UIImage_GetTexture(u32 a0) {
    u8* el = FindImage(a0);
    if (el == NULL) return (ScriptValue)0;
    return fn_801A1208(el);
}

// 0x80191DA0
void UIImage_SetIgnoreAlphaPixels(u32 a0, u32 /*0x06*/ a1) {
    u8* el = FindImage(a0);
    if (el != NULL) UIImage_SetAlphaHitTest(el, a1);
}

// 0x8019FA78
// Allocates and builds a UIImage (0x294 bytes) at (x, y) with a packed colour; applies the
// colour (scaled by the global render object's colour, if any) to all 4 vertices.
u8* UIImage_Create(s32 x, s32 y, u32 color) {
    f32 col[16];
    u8* o = (u8*)UIEngineAlloc(0x294, gStrUIImageCpp, &lbl_805F9438, 0x2A);
    if (o != NULL) {
        *(u8**)(o + 0x138) = gUIImageVtable;
    }
    UIElement_InitBase(o);
    *(s32*)(o + 0x60) = 2;
    *(s32*)(o + 0x13C) = 0;
    *(f32*)(o + 0x148) = (f32)x;
    *(f32*)(o + 0x14C) = (f32)y;
    // 3x4 identity-like block at +0x240
    *(f32*)(o + 0x240) = 1.0f;
    *(f32*)(o + 0x244) = 0.0f;
    *(f32*)(o + 0x248) = 0.0f;
    *(f32*)(o + 0x24C) = 0.0f;
    *(f32*)(o + 0x250) = 1.0f;
    *(f32*)(o + 0x254) = 0.0f;
    *(f32*)(o + 0x258) = 0.0f;
    *(f32*)(o + 0x25C) = 0.0f;
    *(f32*)(o + 0x260) = 1.0f;
    *(f32*)(o + 0x264) = 0.0f;
    *(f32*)(o + 0x268) = 0.0f;
    *(f32*)(o + 0x26C) = 0.0f;
    *(f32*)(o + 0x270) = 1.0f;
    *(f32*)(o + 0x274) = 1.0f;
    *(f32*)(o + 0x278) = 1.0f;
    *(f32*)(o + 0x27C) = 1.0f;
    ExpandColor(col, color);
    UIImage_SetVertexColours(o, col);
    *(f32*)(o + 0x180) = 0.0f;
    *(f32*)(o + 0x184) = 0.0f;
    *(f32*)(o + 0x188) = 1.0f;
    *(f32*)(o + 0x18C) = 0.0f;
    *(f32*)(o + 0x190) = 0.0f;
    *(f32*)(o + 0x194) = 1.0f;
    *(f32*)(o + 0x198) = 1.0f;
    *(f32*)(o + 0x19C) = 1.0f;
    u8* m = UIRenderModule_TopColor((u8*)gUiRenderModule);
    if (m != NULL) {
        *(f32*)(o + 0x270) = *(f32*)(o + 0x80) * *(f32*)(m + 0x0);
        *(f32*)(o + 0x274) = *(f32*)(o + 0x84) * *(f32*)(m + 0x4);
        *(f32*)(o + 0x278) = *(f32*)(o + 0x88) * *(f32*)(m + 0x8);
        *(f32*)(o + 0x27C) = *(f32*)(o + 0x8C) * *(f32*)(m + 0xC);
    } else {
        *(f32*)(o + 0x270) = *(f32*)(o + 0x80);
        *(f32*)(o + 0x274) = *(f32*)(o + 0x84);
        *(f32*)(o + 0x278) = *(f32*)(o + 0x88);
        *(f32*)(o + 0x27C) = *(f32*)(o + 0x8C);
    }
    s32 r = ClampByte((s32)(255.0f * *(f32*)(o + 0x270)));
    s32 g = ClampByte((s32)(255.0f * *(f32*)(o + 0x274)));
    s32 b = ClampByte((s32)(255.0f * *(f32*)(o + 0x278)));
    s32 a = ClampByte((s32)(255.0f * *(f32*)(o + 0x27C)));
    u32 packed = (u32)r | ((u32)g << 8) | ((u32)b << 16) | ((u32)a << 24);
    ExpandColor(col, packed);
    UIImage_SetVertexColours(o, col);
    (*(VFnObjS32*)(*(u8**)(o + 0x138) + 0x30))(o, 0x20);
    *(s32*)(o + 0x144) = 0;
    *(s32*)(o + 0x140) = 0;
    *(s32*)(o + 0x280) = 0;
    *(s32*)(o + 0x284) = 0;
    *(s32*)(o + 0x288) = 0;
    *(f32*)(o + 0x28C) = 0.0f;
    *(f32*)(o + 0x290) = 0.0f;
    return o;
}

// 0x801A0200
// Refreshes a UI element: caches the screen-set entry (+0x140) and its size (+0x148/+0x14C),
// multiplies the base colour at +0x80 by the render object's tint into +0x270, quantises it to
// 8 bits per channel and applies the same colour to all four vertices, then hides slot 0x20 via
// the second vtable.
s32 UIImage_LoadAsset(u8* arg0, char* name, u32 arg) {
    u8** entry = (u8**)UIAssetMgr_GetTexture(*(void**)((u8*)gScreenSets + 0x10), name, arg);
    *(u8***)(arg0 + 0x140) = entry;
    u8* tex = *entry;
    if (tex != NULL) {
        *(f32*)(arg0 + 0x148) = (f32)(s32)*(u16*)(tex + 0x4);
        *(f32*)(arg0 + 0x14C) = (f32)(s32)*(u16*)(*entry + 0x6);
    }

    u8* tint = UIRenderModule_TopColor((u8*)gUiRenderModule);
    if (tint != NULL) {
        *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x80) * *(f32*)(tint + 0x0);
        *(f32*)(arg0 + 0x274) = *(f32*)(arg0 + 0x84) * *(f32*)(tint + 0x4);
        *(f32*)(arg0 + 0x278) = *(f32*)(arg0 + 0x88) * *(f32*)(tint + 0x8);
        *(f32*)(arg0 + 0x27C) = *(f32*)(arg0 + 0x8C) * *(f32*)(tint + 0xC);
    } else {
        *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x80);
        *(f32*)(arg0 + 0x274) = *(f32*)(arg0 + 0x84);
        *(f32*)(arg0 + 0x278) = *(f32*)(arg0 + 0x88);
        *(f32*)(arg0 + 0x27C) = *(f32*)(arg0 + 0x8C);
    }

    // Quantise the four channels to 0..255 and back to floats.
    u32 packed = 0;
    for (s32 i = 0; i < 4; i++) {
        s32 v = (s32)(lbl_805FF99C * *(f32*)(arg0 + 0x270 + i * 4));
        if (v < 0) v = 0;
        else if (v > 0xFF) v = 0xFF;
        packed |= (u32)v << (i * 8);
    }
    f32 colors[16];
    for (s32 vtx = 0; vtx < 4; vtx++) {
        for (s32 i = 0; i < 4; i++) {
            colors[vtx * 4 + i] = lbl_805FF998 * (f32)(s32)((packed >> (i * 8)) & 0xFFu);
        }
    }
    UIImage_SetVertexColours(arg0, colors);

    (*(VFnObjInt*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x20);
    return 0;
}
}

// 0x801A05C8
// Clears the word that the pointer at +0x140 points at; 0 when there is no pointer.
extern "C" s32 UIImage_UnloadAsset(u8* a3) {
    u8* block = *(u8**)(a3 + 0x140);
    if (block == 0) {
        return 0;
    }
    *(u32*)block = 0;
    return 0;
}

extern "C" {
// 0x801A05E4
// UI element update: when flag 0x20 is set, tints the element colour (+0x80) by the current tint
// record, converts it to four identical RGBA vertex colours and hands them to UIImage_SetVertexColours; when
// flag 0x10 is set, rebuilds the 3x4 matrix at +0x240 like UIText_Update. Returns 0.
s32 UIImage_Update(u8* p, f32 dt) {
    UIElement_Update(p, dt);
    if ((*(u32*)(p + 0x64) & 0x20) != 0) {
        u8* tint = UIRenderModule_TopColor((u8*)gUiRenderModule);
        if (tint != NULL) {
            f32 r = *(f32*)(p + 0x80) * *(f32*)(tint + 0x0);
            f32 g = *(f32*)(p + 0x84) * *(f32*)(tint + 0x4);
            f32 b = *(f32*)(p + 0x88) * *(f32*)(tint + 0x8);
            f32 a = *(f32*)(p + 0x8C) * *(f32*)(tint + 0xC);
            *(f32*)(p + 0x270) = r;
            *(f32*)(p + 0x274) = g;
            *(f32*)(p + 0x278) = b;
            *(f32*)(p + 0x27C) = a;
        } else {
            *(f32*)(p + 0x270) = *(f32*)(p + 0x80);
            *(f32*)(p + 0x274) = *(f32*)(p + 0x84);
            *(f32*)(p + 0x278) = *(f32*)(p + 0x88);
            *(f32*)(p + 0x27C) = *(f32*)(p + 0x8C);
        }
        f32 k255 = lbl_805FF99C;
        s32 ri = (s32)(k255 * *(f32*)(p + 0x270));
        s32 gi = (s32)(k255 * *(f32*)(p + 0x274));
        s32 bi = (s32)(k255 * *(f32*)(p + 0x278));
        s32 ai = (s32)(k255 * *(f32*)(p + 0x27C));
        u32 packed = (u32)ClampByteCh(ri) | ((u32)ClampByteCh(gi) << 8) | ((u32)ClampByteCh(bi) << 16) |
                     ((u32)ClampByteCh(ai) << 24);
        f32 inv = lbl_805FF998;
        f32 colors[16];
        for (s32 i = 0; i < 4; i++) {
            colors[i * 4 + 0] = inv * (f32)(packed & 0xFF);
            colors[i * 4 + 1] = inv * (f32)((packed >> 8) & 0xFF);
            colors[i * 4 + 2] = inv * (f32)((packed >> 16) & 0xFF);
            colors[i * 4 + 3] = inv * (f32)(packed >> 24);
        }
        UIImage_SetVertexColours(p, colors);
        (*(UIVirtFn*)(*(u8**)(p + 0x138) + 0x30))(p, 0x20);
    }
    if ((*(u32*)(p + 0x64) & 0x10) != 0) {
        u8* m = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
        if (m != NULL) {
            ComposeMatrix(m, p, p + 0x240);
        } else {
            CopyMatrix(p, p + 0x240);
        }
        *(f32*)(p + 0x5C) = *(f32*)(p + 0x26C);
        (*(UIVirtFn*)(*(u8**)(p + 0x138) + 0x30))(p, 0x10);
    }
    return 0;
}

// 0x801A0D04
// Draws the element's model through UIRenderModule_DrawQuad with GX flag bit 3 cleared, bracketed by BP
// register writes. Returns 0.
s32 UIImage_Draw(u8* arg0) {
    gGXShadowFlags = (u8)(gGXShadowFlags & ~8);
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0;
    UIElement_ApplyBlendMode(arg0);
    if (*(s32*)(arg0 + 0x144) != 0) {
        UIRenderModule_DrawQuad(gUiRenderModule, *(void**)(arg0 + 0x144), arg0 + 0x240, arg0 + 0x1E0);
    } else {
        u8** rec = *(u8***)(arg0 + 0x140);
        if (rec != NULL) {
            UIRenderModule_DrawQuad(gUiRenderModule, *rec, arg0 + 0x240, arg0 + 0x1E0);
        } else {
            UIRenderModule_DrawQuad(gUiRenderModule, NULL, arg0 + 0x240, arg0 + 0x1E0);
        }
    }
    gGXShadowFlags |= 8;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
    return 0;
}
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

extern "C" {
// 0x801A0E10
// Sets the fill box of a UI element: stores the rect corners (x0,y0,x1,y1 from box) at +0x180,
// scales the color at +0x80 by the render object's current tint, converts it to RGBA bytes and
// back (clamped to 0..255), sets all four corner colors and hides the element's child (0x20).
s32 UIImage_SetRect(u8* obj, f32* box) {
    f32 x0 = box[0], y0 = box[1], z = box[2], w = box[3];
    *(f32*)(obj + 0x180) = y0;
    *(f32*)(obj + 0x184) = x0;
    *(f32*)(obj + 0x188) = w;
    *(f32*)(obj + 0x18c) = x0;
    *(f32*)(obj + 0x190) = y0;
    *(f32*)(obj + 0x194) = z;
    *(f32*)(obj + 0x198) = w;
    *(f32*)(obj + 0x19c) = z;
    f32* tint = (f32*)UIRenderModule_TopColor((u8*)gUiRenderModule);
    if (tint != NULL) {
        *(f32*)(obj + 0x270) = *(f32*)(obj + 0x80) * tint[0];
        *(f32*)(obj + 0x274) = *(f32*)(obj + 0x84) * tint[1];
        *(f32*)(obj + 0x278) = *(f32*)(obj + 0x88) * tint[2];
        *(f32*)(obj + 0x27c) = *(f32*)(obj + 0x8c) * tint[3];
    } else {
        *(f32*)(obj + 0x270) = *(f32*)(obj + 0x80);
        *(f32*)(obj + 0x274) = *(f32*)(obj + 0x84);
        *(f32*)(obj + 0x278) = *(f32*)(obj + 0x88);
        *(f32*)(obj + 0x27c) = *(f32*)(obj + 0x8c);
    }
    s32 c[4];
    for (s32 i = 0; i < 4; i++) {
        s32 v = (s32)(255.0f * *(f32*)(obj + 0x270 + i * 4));
        if (v < 0) v = 0;
        else if (v > 0xff) v = 0xff;
        c[i] = v;
    }
    u32 packed = (u32)c[0] | ((u32)c[1] << 8) | ((u32)c[2] << 16) | ((u32)c[3] << 24);
    f32 k = 0.003921569f;   // 1/255
    f32 rgba[4];
    rgba[0] = k * (f32)(s32)(packed & 0xff);
    rgba[1] = k * (f32)(s32)((packed >> 8) & 0xff);
    rgba[2] = k * (f32)(s32)((packed >> 16) & 0xff);
    rgba[3] = k * (f32)(s32)(packed >> 24);
    f32 colors[16];
    for (s32 i = 0; i < 16; i++) colors[i] = rgba[i & 3];
    UIImage_SetVertexColours(obj, colors);
    typedef void (*Fn)(u8*, s32);
    (*(Fn*)(*(u8**)(obj + 0x138) + 0x30))(obj, 0x20);
    return 0;
}

// 0x801A1238
// Copies four colours (16 floats) from arg1 into the entity at +0x1A0..+0x1DC, then fills the
// four vertices (stride 0x18 from +0x1E8): packed colour, u/v and the screen xy copied from
// +0x180..+0x19C. Returns 0.
s32 UIImage_SetVertexColours(u8* arg0, f32* arg1) {
    *(f32*)(arg0 + 0x1A0) = arg1[0];
    *(f32*)(arg0 + 0x1A4) = arg1[1];
    *(f32*)(arg0 + 0x1A8) = arg1[2];
    *(f32*)(arg0 + 0x1AC) = arg1[3];
    *(f32*)(arg0 + 0x1B0) = arg1[4];
    *(f32*)(arg0 + 0x1B4) = arg1[5];
    *(f32*)(arg0 + 0x1B8) = arg1[6];
    *(f32*)(arg0 + 0x1BC) = arg1[7];
    *(f32*)(arg0 + 0x1C0) = arg1[8];
    *(f32*)(arg0 + 0x1C4) = arg1[9];
    *(f32*)(arg0 + 0x1C8) = arg1[10];
    *(f32*)(arg0 + 0x1CC) = arg1[11];
    *(f32*)(arg0 + 0x1D0) = arg1[12];
    *(f32*)(arg0 + 0x1D4) = arg1[13];
    *(f32*)(arg0 + 0x1D8) = arg1[14];
    *(f32*)(arg0 + 0x1DC) = arg1[15];
    *(f32*)(arg0 + 0x1E0) = *(f32*)(arg0 + 0x180);
    *(f32*)(arg0 + 0x1E4) = *(f32*)(arg0 + 0x184);

    *(u32*)(arg0 + 0x1E8) = PackColorSwapped(arg1[0], arg1[1], arg1[2], arg1[3]);
    *(f32*)(arg0 + 0x1EC) = 0.0f;
    *(f32*)(arg0 + 0x1F0) = 0.0f;
    *(f32*)(arg0 + 0x1F4) = 1.0f;
    *(f32*)(arg0 + 0x1F8) = *(f32*)(arg0 + 0x188);
    *(f32*)(arg0 + 0x1FC) = *(f32*)(arg0 + 0x18C);

    *(u32*)(arg0 + 0x200) = PackColorSwapped(*(f32*)(arg0 + 0x1B0), *(f32*)(arg0 + 0x1B4),
                                             *(f32*)(arg0 + 0x1B8), *(f32*)(arg0 + 0x1BC));
    *(f32*)(arg0 + 0x204) = 1.0f;
    *(f32*)(arg0 + 0x208) = 0.0f;
    *(f32*)(arg0 + 0x20C) = 1.0f;
    *(f32*)(arg0 + 0x210) = *(f32*)(arg0 + 0x190);
    *(f32*)(arg0 + 0x214) = *(f32*)(arg0 + 0x194);

    *(u32*)(arg0 + 0x218) = PackColorSwapped(*(f32*)(arg0 + 0x1C0), *(f32*)(arg0 + 0x1C4),
                                             *(f32*)(arg0 + 0x1C8), *(f32*)(arg0 + 0x1CC));
    *(f32*)(arg0 + 0x21C) = 0.0f;
    *(f32*)(arg0 + 0x220) = 1.0f;
    *(f32*)(arg0 + 0x224) = 1.0f;
    *(f32*)(arg0 + 0x228) = *(f32*)(arg0 + 0x198);
    *(f32*)(arg0 + 0x22C) = *(f32*)(arg0 + 0x19C);

    *(u32*)(arg0 + 0x230) = PackColorSwapped(*(f32*)(arg0 + 0x1D0), *(f32*)(arg0 + 0x1D4),
                                             *(f32*)(arg0 + 0x1D8), *(f32*)(arg0 + 0x1DC));
    *(f32*)(arg0 + 0x234) = 1.0f;
    *(f32*)(arg0 + 0x238) = 1.0f;
    *(f32*)(arg0 + 0x23C) = 1.0f;
    return 0;
}

// 0x801A17B4
// Hit-test: maps (farg0, farg1) through the 2x3 matrix at +0xC0..+0xEC to image UV in [0,1),
// converts to a pixel and, when flag 0x20000 is set, asks the image whether that pixel is opaque.
s32 UIImage_HitTest(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg1 == 0 && !(*(u32*)(arg0 + 0x64) & 1)) return 0;
    f32 u = *(f32*)(arg0 + 0xE4) + ((*(f32*)(arg0 + 0xD8) * 0.0f) + ((*(f32*)(arg0 + 0xC0) * farg0) + (*(f32*)(arg0 + 0xCC) * farg1)));
    f32 v = *(f32*)(arg0 + 0xE8) + ((*(f32*)(arg0 + 0xDC) * 0.0f) + ((*(f32*)(arg0 + 0xC4) * farg0) + (*(f32*)(arg0 + 0xD0) * farg1)));
    if (u < 0.0f || u >= 1.0f || v < 0.0f || v >= 1.0f) return 0;
    u8* direct = *(u8**)(arg0 + 0x144);
    s32 px = (s32)(u * (f32)(s32)ImageDim(arg0, 4));
    s32 py = (s32)(v * (f32)(s32)ImageDim(arg0, 6));
    if (px < 0 || px >= (s32)ImageDim(arg0, 4)) return 0;
    if (py < 0 || py >= (s32)ImageDim(arg0, 6)) return 0;
    if (!(*(u32*)(arg0 + 0x64) & 0x20000)) return 1;
    u32 pix;
    if (direct != NULL) {
        pix = Image_GetPixel(direct + 4, px, py);
    } else {
        u8** ref = *(u8***)(arg0 + 0x140);
        pix = ref != NULL ? Image_GetPixel(*ref + 4, px, py) : 0;
    }
    u8 opaque, b, c, d;
    u8** ref = *(u8***)(arg0 + 0x140);
    u8* hdr;
    if (ref != NULL && *ref != NULL) {
        hdr = *ref;
    } else {
        hdr = *(u8**)(arg0 + 0x144);
        if (hdr == NULL) hdr = ref != NULL ? *ref : NULL;
    }
    fn_80149828(hdr + 4, &pix, &opaque, &b, &c, &d);
    return opaque != 0;
}
}

extern "C" {
// 0x80149828
void fn_80149828(u8* arg0, u32* arg1, u8* arg2, u8* arg3, u8* arg4, u8* arg5) {
    s32 kind = *(u8*)(arg0 + 0x9);
    s32 sub;
    u8* base;

    if (kind == 4 || kind == 11 || kind == 5) {
        sub = *(u8*)(arg0 + 0xC);
        base = *(u8**)(arg0 + 0x1C);
        if (sub == 6) {
            u32 v = *(u16*)(base + *arg1 * 2);
            *arg1 = v;
            if (((v >> 15) & 1) == 0) {
                *arg2 = (u8)((v >> 12) & 7);
                *arg3 = (u8)((v >> 8) & 0xF);
                *arg5 = (u8)(v & 0xF);
                *arg4 = (u8)((v >> 4) & 0xF);
                return;
            }
            *arg2 = 0xF;
            *arg3 = (u8)((v >> 10) & 0x1F);
            *arg5 = (u8)(v & 0x1F);
            *arg4 = (u8)((v >> 5) & 0x1F);
            return;
        }
        if (sub == 3) {
            u32 v = *(u32*)(base + *arg1 * 4);
            *arg1 = v;
            *arg2 = (u8)(v >> 24);
            *arg3 = (u8)v;
            *arg5 = (u8)(v >> 16);
            *arg4 = (u8)(v >> 8);
            return;
        }
        if (sub == 5) {
            u32 v = *(u16*)(base + *arg1 * 2);
            *arg1 = v;
            *arg2 = 0xF;
            *arg3 = (u8)((v >> 11) & 0x1F);
            *arg5 = (u8)(v & 0x1F);
            *arg4 = (u8)((v >> 5) & 0x3F);
            return;
        }
        if (sub == 4) {
            u32 v = *(u16*)(base + *arg1 * 2);
            *arg1 = v;
            *arg2 = (u8)(v >> 8);
            *arg3 = (u8)v;
            *arg5 = (u8)v;
            *arg4 = (u8)v;
            return;
        }
        *arg2 = 0xF;
        return;
    }
    if (kind == 22) {
        u32 v = *arg1;
        *arg2 = (u8)(v >> 24);
        *arg3 = (u8)(v >> 16);
        *arg5 = (u8)v;
        *arg4 = (u8)(v >> 8);
        return;
    }
    if (kind == 3) {
        u32 v = *arg1;
        *arg2 = (u8)(v >> 24);
        *arg3 = (u8)v;
        *arg5 = (u8)(v >> 16);
        *arg4 = (u8)(v >> 8);
        return;
    }
    *arg2 = 0xF;
}
}
