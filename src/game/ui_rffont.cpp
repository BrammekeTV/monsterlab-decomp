#include <string.h>
#include "types.h"
#include "revolution.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  UIRfFont_MeasureString(u8* font, s8* str, s32* w, s32* h);                                   // 0x8018979C

void  UIRfFont_DrawString(u8* font, f32 x, f32 y, f32 sx, f32 sy, const u8* str, const u32* colors,
                  u32 count);                                                            // 0x80189EFC

void* UIAssetMgr_FindFont(u8* arg0, u32 arg1, s32 arg2);                                         // 0x8019AEAC

void  UILogDebugf(const char* fmt, ...);                                                 // 0x8018D2B8 (debug log)

void  UIDebugLog(const char* fmt, ...);                                                 // 0x8018D370 (debug log)

extern const char lbl_80382208[];    // 0x80382208 (log strings)

extern f32        gUIRfFontLastQuad[12];  // 0x80413390 (last quad: 4 vertices xyz)

extern s8         lbl_805FB668;      // 0x805FB668 (quad zeroed)

extern u8         gGXShadowFlags;      // 0x805FB50C (GX shadow flags byte)
}

extern "C++" void* gScreenSets;  // 0x805FB654

static const u32 kHashLeft   = 0x4CF20ADCu;  // "left"

static const u32 kHashCenter = 0xB0082CA2u;  // "Center"

static const u32 kHashRight  = 0x439EB7A4u;  // "right"

extern "C" {
void  operator_delete(void* p);                  // 0x801D426C

void  TextureRelease(void* tex);                 // 0x80184028

void  UIFree(void* p);                      // 0x8018D4CC

void  fn_80169704(void* a, void* b);             // 0x80169704

extern u8  gUIRfFontVtable[];                       // 0x80382380 (vtable)

void BufferFree(void* p);

void* MemAllocDefault(u32 size);

int SysSprintf(char* buf, const char* fmt, ...);

u8* TextureList_FindByName(u8* arg0, const char* name);    // 0x80169770

s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2); // 0x8016B5E0

s32 ChunkReader_CurrentId(u8* state);                    // 0x8016B6DC

void ChunkReader_Next(u8* state);                   // 0x8016B704

u8* ChunkReader_ReadTexture(u8* obj, u8* list, const char* name);  // 0x8016B724 (list is a pointer in asm)

s32 FileBuffer_Load(u8* handle, const char* path); // 0x801EE46C (two args in asm)

s32 fn_801EE504(u8* handle);                   // 0x801EE504

s32 ReadCursor_Read(u8* handle, u8* buf, s32 size, s32 flag);  // 0x801EE50C

void ReadCursor_Free(u8* handle);                 // 0x801EE4B8

extern const char lbl_8038236C[];

extern const char lbl_805F93C0[];

extern const char lbl_805F93C8[];

extern u8* gTextureCache;

char* strcpy(char* d, const char* s);
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// One XF-style write: opcode byte, two halfwords, one word.
static void GxXfWrite(u8 op, u16 a, u16 b, u32 value) {
    GXWGFifo._u8  = op;
    GXWGFifo._u16 = a;
    GXWGFifo._u16 = b;
    GXWGFifo._u32 = value;
}

// Switches the line draw state on (flag bit 0 selects one of two register sets).
static void GxLineStateOn(bool alt) {
    if (alt) {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000001);
        GxXfWrite(0x10, 0, 0x103F, 1);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000400);
        GxXfWrite(0x10, 0, 0x1010, 0x441);
        GxBpWrite(0x283C0000);
        GxBpWrite(0xC008F2A4);
        GxBpWrite(0xC108E6F0);
        GxBpWrite(0xC208F80F);
        GxBpWrite(0xC308F070);
    } else {
        GxBpWrite(0xFE00000F);
        GxBpWrite(0x00000001);
        GxXfWrite(0x10, 0, 0x103F, 1);
        GxBpWrite(0xFE003C00);
        GxBpWrite(0x00000000);
        GxXfWrite(0x10, 0, 0x100E, 0x442);
        GxXfWrite(0x10, 0, 0x1010, 0x442);
        GxBpWrite(0x28380040);
        GxBpWrite(0xC008F8AF);
        GxBpWrite(0xC108F2F0);
    }
}

extern "C" {
// 0x80197118
// Deleting destructor: sets the vtable, frees the subobject at +0x8, then for each of the
// +0x124 slots (from +0x24) releases the owned object at +0x30 - 4 and drops its refcount.
// Frees arg0 when arg1 > 0. Returns arg0.
void* UIRfFont_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        u8* slot;
        s32 i;

        *(void**)arg0 = (void*)gUIRfFontVtable;
        UIFree(*(u8**)(arg0 + 0x8));
        slot = arg0;
        for (i = 0; i < *(s32*)(arg0 + 0x124); i++, slot += 4) {
            u8* obj = *(u8**)(slot + 0x24);
            u8* q = *(u8**)(obj + 0x30);
            u8* var3 = (q != 0) ? q - 4 : 0;
            if (var3 != 0) {
                fn_80169704(var3, obj);
                {
                    u8* o2 = *(u8**)(slot + 0x24);
                    s32 rc = *(s32*)(o2 + 0x24) - 1;
                    *(s32*)(o2 + 0x24) = rc;
                    if (rc == 0) {
                        TextureRelease(o2);
                    }
                }
            }
        }
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x801971F0
// Draws `text` with the font at ctx+8, using scale, a box width, per-character colours and a
// remaining-character count. Control codes: 1 = skip, 2 = switch font by hash (4 bytes follow),
// 3 = set alignment by hash (left/Center/right, 4 bytes follow), 4 = add a space of padding,
// 5 = half line down, 10 = newline. `mode` picks the initial alignment, `vmode` the vertical
// offset. Writes the bounding quad of the last segment into gUIRfFontLastQuad and returns it.
// The scale is the last parameter here, as in the function-pointer type its caller uses
// (FnSpawn in draft_miss664.cpp: UIRenderModule_DrawString calls this through slot 0x8 of the font object).
f32* UIRfFont_DrawText(u8* ctx, u8* text, u32 width, u32* colors, s32 count, s32 mode, s32 vmode,
                 f32 scale) {
    if (lbl_805FB668 == 0) {
        for (int i = 0; i < 12; i++) gUIRfFontLastQuad[i] = 0.0f;
        lbl_805FB668 = 1;
    }

    u8* font = *(u8**)(ctx + 8);
    u8* origFont = font;
    s32 sp8 = 0;
    s32 sp10, spC;
    s32 first = 1;
    s32 spaces = 0;

    s32 align;
    if (mode == 1) align = 2;
    else if (mode >= 1 && mode < 3) align = 0;
    else align = 1;
    s32 origAlign = align;

    s8 ctrl[8] = {2, 3, 1, 4, 5, 10, 0, 0};

    if (!(gGXShadowFlags & 2)) {
        gGXShadowFlags = gGXShadowFlags | 2;
        GxLineStateOn((gGXShadowFlags & 1) != 0);
    }

    f32 lineY = 0.0f;  // f22: accumulated line offset
    f32 lead = 0.0f;   // f24: alignment offset
    f32 pad = 0.0f;    // f23: padding from spaces
    f32 minX = 0.0f;   // f20
    f32 maxW = 0.0f;   // f19
    f32 zero = 0.0f;   // f31
    f32 vOff = 0.0f;   // f21
    f32 segW = 0.0f;   // f25
    s32 lineH = (s8)font[2];
    u8* cur = text;

    while (cur != NULL) {
        s32 ch = 0;
        s32 segLen = 0;
        u8* hit;
        s32 i = 0;
        for (;;) {
            hit = cur + i;
            if ((s8)*hit == 0) {
                hit = NULL;
                break;
            }
            bool found = false;
            for (s8* p = ctrl; *p != 0; p++) {
                if (*p == (s8)*hit) {
                    found = true;
                    break;
                }
            }
            if (found) break;
            i++;
        }
        if (hit != NULL) ch = (s8)*hit;

        if (hit == NULL || hit - cur > 0) {
            if (hit != NULL) *hit = 0;
            if (spaces != 0) UIRfFont_MeasureString(font, (s8*)" ", &sp8, &spC);
            UIRfFont_MeasureString(font, (s8*)cur, &sp10, &spC);
            if (spaces != 0) pad = (f32)(spaces * (sp8 << 3));
            segW = (f32)sp10;
            if (vmode == 1) vOff = 0.5f * (f32)(-lineH);
            else if (vmode >= 1 && vmode < 3) vOff = (f32)(-lineH);
            else vOff = 0.0f;

            if (first != 0) {
                first = 0;
                if (spaces != 0) {
                    pad = 0.0f;
                    segW = segW + (f32)(spaces * (sp8 << 3));
                }
                switch (align) {
                    case 0: lead = -segW; break;
                    case 1:
                    case 3: lead = (f32)(spaces * (sp8 << 3)); break;
                    case 2: lead = 0.5f * -segW; break;
                    case 4: lead = 0.25f * (f32)width - 0.5f * segW; break;
                    case 5: lead = 0.5f * (f32)width - segW; break;
                    case 6: lead = 0.5f * (f32)width - 0.5f * segW; break;
                    case 7: lead = 0.5f * (f32)width; break;
                    case 8: lead = 0.75f * (f32)width - 0.5f * segW; break;
                    case 9: lead = (f32)width - segW; break;
                    default: UILogDebugf(lbl_80382208, origAlign); break;
                }
            }

            f32 fh = (f32)(s32)(s8)font[2];
            f32 w5 = (f32)sp10 * scale / fh;
            f32 h7 = (f32)spC * scale / fh;
            f32 l3 = lead / fh;
            f32 y2 = lineY / fh;
            f32 p1 = pad / fh;
            f32 v8 = vOff / fh;
            if (maxW < w5) maxW = w5;
            if (minX > l3) minX = l3;
            f32 a = minX + p1;
            f32 b = maxW + a;
            f32 c = h7 + (y2 + v8);
            gUIRfFontLastQuad[0] = a;
            gUIRfFontLastQuad[1] = v8;
            gUIRfFontLastQuad[2] = zero;
            gUIRfFontLastQuad[3] = b;
            gUIRfFontLastQuad[4] = v8;
            gUIRfFontLastQuad[5] = zero;
            gUIRfFontLastQuad[6] = a;
            gUIRfFontLastQuad[7] = c;
            gUIRfFontLastQuad[8] = zero;
            gUIRfFontLastQuad[9] = b;
            gUIRfFontLastQuad[10] = c;
            gUIRfFontLastQuad[11] = zero;

            UIRfFont_DrawString(font, lead + pad, lineY + vOff, scale, scale, cur, colors, (u32)count);

            switch (align) {
                case 0: lead = lead - (segW + pad); break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9: lead = lead + (segW + pad); break;
                default: UILogDebugf(lbl_80382208, origAlign); break;
            }
            pad = 0.0f;
            spaces = 0;
            segLen = (s32)strlen((const char*)cur);
            if (hit != NULL) *hit = (u8)ch;
        }

        if (hit == NULL) {
            cur = NULL;
            continue;
        }

        switch ((u32)ch) {
            case 10:
                lineY = lineY + (f32)lineH;
                cur = hit + 1;
                count -= segLen + 1;
                colors += segLen + 1;
                first = 1;
                break;
            case 5:
                lineY = lineY + (f32)(lineH / 2);
                cur = hit + 1;
                count -= segLen + 1;
                colors += segLen + 1;
                first = 1;
                break;
            case 4:
                cur = hit + 1;
                spaces++;
                colors += segLen + 1;
                count -= segLen + 1;
                break;
            case 2: {
                u8* sets = *(u8**)((u8*)gScreenSets + 0x84);
                u8* tbl = sets != NULL ? *(u8**)(sets + 0x2C) : NULL;
                if (tbl != NULL) {
                    u32 hash = *(u32*)(hit + 1);
                    u8** slot = (u8**)UIAssetMgr_FindFont(tbl, hash, 1);
                    if (slot != NULL && *slot != NULL) {
                        font = *(u8**)(*slot + 8);
                    } else {
                        UILogDebugf(lbl_80382208 + 0x2C, hash);
                        font = *(u8**)(ctx + 8);
                    }
                    lineH = (s8)font[2];
                } else {
                    UIDebugLog(lbl_80382208 + 0x68);
                }
                cur = hit + 5;
                colors += segLen + 5;
                count -= segLen + 5;
                break;
            }
            case 3: {
                u32 hash = *(u32*)(hit + 1);
                if (hash == kHashLeft) align = 3;
                else if (hash == 0xCAAB42DFu) align = 4;
                else if (hash == 0x8AAA622Fu) align = 5;
                else if (hash == kHashCenter) align = 6;
                else if (hash == 0x4EFDDBA5u) align = 7;
                else if (hash == 0xBF210E50u) align = 8;
                else if (hash == kHashRight) align = 9;
                cur = hit + 5;
                colors += segLen + 5;
                count -= segLen + 5;
                first = 1;
                break;
            }
            default:
                cur = hit + 1;
                colors += segLen + 1;
                count -= segLen + 1;
                break;
        }
    }

    *(u8**)(ctx + 8) = origFont;
    return gUIRfFontLastQuad;
}

// 0x80197D98
// Copies the text range arg1[arg2 .. arg3) and measures it with UIRfFont_MeasureString; writes the width and
// the height (both scaled by farg0 and divided by the byte at +2 of the font at arg0+8) to
// arg4 and arg5 when they are not NULL.
void UIRfFont_Measure(u8* arg0, const char* arg1, s32 arg2, s32 arg3, f32* arg4, f32* arg5, f32 farg0) {
    char buf[0x1000];   // stack copy of the text range (size from the frame layout)
    s32 spC;
    s32 sp8;

    strcpy(buf, arg1 + arg2);
    buf[arg3 - arg2] = 0;
    UIRfFont_MeasureString(*(u8**)(arg0 + 0x8), (s8*)buf, &spC, &sp8);
    if (arg4 != NULL) {
        f32 t = (f32)spC * farg0;
        *arg4 = t;
        *arg4 = t / (f32)*(s8*)(*(u8**)(arg0 + 0x8) + 0x2);
    }
    if (arg5 != NULL) {
        f32 t = (f32)sp8 * farg0;
        *arg5 = t;
        *arg5 = t / (f32)*(s8*)(*(u8**)(arg0 + 0x8) + 0x2);
    }
}

// 0x80198014
s32 UIRfFont_LoadAlbum(u8* arg0, u8* arg1, const char* arg2) {
    u8 handle[0x10];
    u8 state[0x10];
    char name[0x100];
    char path[0x100];
    u8* buf;
    s32 size = 0;
    u8* list;

    SysSprintf(path, lbl_8038236C, arg2, lbl_805F93C0);
    if (FileBuffer_Load(handle, path) == 0) {
        buf = NULL;
    } else {
        size = fn_801EE504(handle);
        buf = (u8*)MemAllocDefault((u32)size);
        ReadCursor_Read(handle, buf, size, 1);
        ReadCursor_Free(handle);
    }
    if (buf == NULL) {
        return 0;
    }
    CheckWiiFileVersion(state, buf, size);
    list = gTextureCache;
    *(s32*)(arg0 + 0x124) = 0;
    for (;;) {
        s32 t = ChunkReader_CurrentId(state);
        if (t == 0) {
            break;
        }
        if (t == 3) {
            s32 idx;
            u8* slot;
            SysSprintf(name, lbl_805F93C8, arg2, *(s32*)(arg0 + 0x124));
            idx = *(s32*)(arg0 + 0x124);
            *(u8**)(arg0 + idx * 4 + 0x24) = ChunkReader_ReadTexture(state, list, name);
            if (*(u8**)(arg0 + idx * 4 + 0x24) == NULL && list != NULL) {
                u8* r = TextureList_FindByName(list, name);
                if (r != NULL) {
                    *(s32*)(r + 0x24) = *(s32*)(r + 0x24) + 1;
                    *(u8**)(arg0 + idx * 4 + 0x24) = r;
                }
            }
            slot = *(u8**)(arg0 + idx * 4 + 0x24);
            if (slot != NULL && idx < *(u8*)(arg1 + 0x3)) {
                *(u8**)(arg1 + idx * 4 + 0x8C) = slot + 4;
                *(s32*)(slot + 0x24) = *(s32*)(slot + 0x24) + 1;
                *(s32*)(arg0 + 0x124) = idx + 1;
                if (idx + 1 == 0x40) {
                    break;
                }
            }
        } else {
            ChunkReader_Next(state);
        }
    }
    BufferFree(buf);
    return *(s32*)(arg0 + 0x124);
}
}

extern "C" {
void Rend_ReserveDLBytes(s32 n);                    // 0x8014E3EC

void Rend_DrawIndexedQuads(s32 quads, void* verts);   // 0x80151E38

extern u8  gTexAddressTable[];     // 0x80348950 (0x20-byte records, u32 at +0)

extern u8  lbl_80348A10[];     // 0x80348A10 (0x20-byte records, s32 at +0)

extern u32 gTexFormatTable[];       // 0x80348AD0

extern s32 gCachedTexImageAddr[8];    // 0x8040ADF0

extern s32 gCachedTlutIndex[8];    // 0x8040AE10

extern s32 gTextureLoadCounter;       // 0x805FB4B0

extern s32 sRendDLCapacity;       // 0x805FB4C4 (vertex buffer write offset)

extern s32 sRendDLBytesLeft;       // 0x805FB4CC (vertex buffer bytes left)

extern u8* sRendDLCursor;       // 0x805FB4D0 (vertex buffer base)
}

static inline u32 Swap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
}

// Looks up the glyph record of byte c in the font's hash buckets (indexed by c & 0x3F, records
// chained by consecutive entries with the same low 6 bits); NULL when absent.
static u8* FontFindGlyph(u8* font, u8 c) {
    u8* e = font + 0x8C + font[3] * 4 + (u32)*(u16*)(font + ((c & 0x3F) << 1) + 0xC) * 0x10;
    for (;;) {
        u32 code = *(u16*)e;
        if (code == 0) return NULL;
        if (code == c) return e;
        if ((s32)(code & 0x3F) != (s32)(c & 0x3F)) return NULL;
        e += 0x10;
    }
}

extern "C" {
// 0x80189988
// Draws one glyph as a textured quad at (x, y): `glyph` is a glyph record of `font`, `color` the
// vertex colour, sx/sy divide the half-size border added around the glyph's texture rectangle.
// Sets up the texture state (BP writes) when the glyph's page changed, then appends 4 vertices
// (0x18 bytes each: u, v, colour, x, y, z) to the vertex buffer and submits them as one quad.
void UIRfFont_DrawGlyph(u8* font, u8* glyph, u32 color, f32 x, f32 y, f32 sx, f32 sy) {
    u8* tex = *(u8**)(font + glyph[0xE] * 4 + 0x8C);
    f32 h = 0.5f * (f32)font[4];
    s32 ox = (s8)glyph[0xA];
    s32 oy = (s8)glyph[0xB];
    s32 rx = (s8)glyph[0xC];
    s32 ry = (s8)glyph[0xD];
    s32 u = *(u16*)(glyph + 0x2);
    s32 v = *(u16*)(glyph + 0x4);
    f32 invW = 1.0f / (f32)(s32)*(u16*)(tex + 0x0);
    f32 invH = 1.0f / (f32)(s32)*(u16*)(tex + 0x2);
    f32 hx = h / sx;
    f32 hy = h / sy;
    f32 gx = x + (f32)ox;
    f32 gy = y + (f32)oy;
    f32 x0 = gx - h;
    f32 y0 = (y + (f32)oy) - h;
    f32 x1 = h + ((f32)rx + gx);
    f32 y1 = h + ((f32)ry + (y + (f32)oy));
    f32 u0 = invW * ((f32)u - hx);
    f32 v0 = invH * ((f32)v - hy);

    GxBpWrite(0xFE000060);
    GxBpWrite(((u32)tex[0x12] << 5) | 0x80000000u);

    f32 u1 = invW * (hx + (f32)(u + rx));
    f32 v1 = invH * (hy + (f32)(v + ry));

    if ((u32)gCachedTexImageAddr[0] != *(u32*)(tex + 0x18) || gCachedTlutIndex[0] != 0) {
        gTextureLoadCounter = gTextureLoadCounter + 1;
        gCachedTexImageAddr[0] = *(s32*)(tex + 0x18);
        gCachedTlutIndex[0] = 0;
        u32 cfg = (*(u32*)gTexFormatTable);
        u32 page = tex[0x13];
        GxBpWrite((((u32)tex[0xF] - 1) & 0xF) << 12 | 0x84000000u);
        s32 second = *(s32*)(lbl_80348A10 + page * 0x20);
        GxBpWrite(((u32)*(u16*)(tex + 0x4) - 1) | (((u32)*(u16*)(tex + 0x6) - 1) << 10) |
                  ((u32)tex[0x10] << 20) | 0x88000000u);
        GxBpWrite((*(u32*)(gTexAddressTable + page * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
        if (second >= 0) {
            GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
        } else {
            GxBpWrite(0x90000000u);
        }
        GxBpWrite(((*(u32*)(tex + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
        if (tex[0xD] != 0) {
            u32 g = (cfg >> 9) & 0x3FF;
            GxBpWrite(((g | 0x98000000u) & ~0x3FC00u) | (((u32)tex[0x11] << 10) & 0x3FC00u));
            GxBpWrite(0xFEFFFF00u);
            GxBpWrite(0x0F000000u);
            GxBpWrite(((*(u32*)(tex + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
            GxBpWrite(((g | 0x65000000u) & ~0x1FC00u) | ((((s32)tex[0xD] >> 1) << 10) & 0x1FC00u));
            GxBpWrite(0xFEFFFF00u);
            GxBpWrite(0x0F000000u);
        }
    }
    GxBpWrite(((u32)*(u16*)(tex + 0x4) - 1) | 0x30000000u);
    GxBpWrite(((u32)*(u16*)(tex + 0x6) - 1) | 0x31000000u);

    if (sRendDLBytesLeft < 0x60) Rend_ReserveDLBytes(0x60);
    s32 pos = sRendDLCapacity;
    s32 left = sRendDLBytesLeft;
    u8* q = sRendDLCursor + pos;
    sRendDLBytesLeft = left - 0x60;
    sRendDLCapacity = pos + 0x60;
    // The original reverses the colour's bytes in memory; as a value that is the same swap.
    u32 c = Swap32(color);
    *(f32*)(q + 0x00) = u0;
    *(f32*)(q + 0x04) = v0;
    *(u32*)(q + 0x08) = c;
    *(f32*)(q + 0x0C) = x0;
    *(f32*)(q + 0x10) = y0;
    *(f32*)(q + 0x14) = 0.0f;
    *(f32*)(q + 0x18) = u1;
    *(f32*)(q + 0x1C) = v0;
    *(u32*)(q + 0x20) = c;
    *(f32*)(q + 0x24) = x1;
    *(f32*)(q + 0x28) = y0;
    *(f32*)(q + 0x2C) = 0.0f;
    *(f32*)(q + 0x30) = u0;
    *(f32*)(q + 0x34) = v1;
    *(u32*)(q + 0x38) = c;
    *(f32*)(q + 0x3C) = x0;
    *(f32*)(q + 0x40) = y1;
    *(f32*)(q + 0x44) = 0.0f;
    *(f32*)(q + 0x48) = u1;
    *(f32*)(q + 0x4C) = v1;
    *(u32*)(q + 0x50) = c;
    *(f32*)(q + 0x54) = x1;
    *(f32*)(q + 0x58) = y1;
    *(f32*)(q + 0x5C) = 0.0f;
    Rend_DrawIndexedQuads(1, q);
}

// 0x80189EFC
// Draws the NUL-terminated string `str` with `font` starting at (x, y), advancing x by each
// glyph's advance (s8 at +8) plus the kerning between consecutive glyphs. colors[i] is the colour
// of the i-th character (the index is clamped to count). Characters without a glyph are skipped.
void UIRfFont_DrawString(u8* font, f32 x, f32 y, f32 sx, f32 sy, const u8* str, const u32* colors, u32 count) {
    u32 i = 0;
    u8* prev;
    for (;;) {
        u8 c = *str;
        if ((s8)c == 0) return;
        u32 col = colors[i];
        str++;
        u32 old = i;
        i++;
        if (!(old < count)) i = count;
        prev = FontFindGlyph(font, c);
        if (prev != NULL) {
            UIRfFont_DrawGlyph(font, prev, col, x, y, sx, sy);
            x += (f32)(s32)(s8)prev[8];
            break;
        }
    }
    for (;;) {
        u8 c = *str;
        if ((s8)c == 0) return;
        u32 col = colors[i];
        str++;
        u32 old = i;
        i++;
        if (!(old < count) && count > 1) i = count;
        u8* cur = FontFindGlyph(font, c);
        if (cur == NULL) continue;
        s32 kern = 0;
        if ((prev[0xF] & 2) && (cur[0xF] & 1)) {
            u32 want = *(u16*)cur;
            u8* k = font + 0x8C + font[3] * 4 + (u32)*(u16*)(font + 0x8) * 0x10 + (u32)*(u16*)(prev + 0x6) * 6;
            for (;;) {
                if (*(u16*)k != *(u16*)prev) { kern = 0; break; }
                u32 second = *(u16*)(k + 0x2);
                if (second > want) { kern = 0; break; }
                if (second == want) { kern = *(s16*)(k + 0x4); break; }
                k += 6;
            }
        }
        prev = cur;
        x = x + (f32)kern;
        UIRfFont_DrawGlyph(font, cur, col, x, y, sx, sy);
        x += (f32)(s32)(s8)cur[8];
    }
}
}

#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)

extern "C" {
void   SgList_Remove(void* p);                                                    // 0x801731C8
}

extern "C" {
// 0x80169704
// If the owner of arg1 (its +0x30 pointer minus 4) is arg0, releases arg1's header block and
// drops its refcount at +0x24, calling TextureRelease when it reaches zero.
void fn_80169704(void* arg0, void* arg1) {
    u8* p = (u8*)arg1;
    u8* data = *(u8**)(p + 0x30);
    u8* owner = data ? data - 4 : NULL;
    if (owner == arg0) {
        SgList_Remove(p + 0x28);
        s32 rc = *(s32*)(p + 0x24) - 1;
        *(s32*)(p + 0x24) = rc;
        if (rc == 0) {
            TextureRelease(p);
        }
    }
}
}

// 0x8016B6DC
// Returns the word that the pointer at +0x4 refers to when the distance from the pointer at +0x0 to it
// (signed) is below the value at +0x8; otherwise 0.
extern "C" s32 ChunkReader_CurrentId(u8* a3) {
    u8* cur = *(u8**)(a3 + 0x4);
    s32 dist = (s32)(*(u32*)(a3 + 0x4) - *(u32*)(a3 + 0x0));
    if (dist < *(s32*)(a3 + 0x8)) {
        return *(s32*)cur;
    }
    return 0;
}

// 0x8016B704
// Moves the cursor at +0x4 past a 4-byte header and the record it announces: the cursor is advanced by 4,
// then by 4 plus the word at the new cursor.
extern "C" void ChunkReader_Next(u8* a3) {
    u8* cur = *(u8**)(a3 + 0x4) + 4;
    *(u8**)(a3 + 0x4) = cur;
    u32 size = *(u32*)cur;
    *(u8**)(a3 + 0x4) = cur + 4 + size;
}
