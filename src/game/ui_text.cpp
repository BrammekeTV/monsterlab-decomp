#include "types.h"
#include <string.h>
#include <math.h>
#include "game/part.h"
#include "engine/math.h"
#include <stdarg.h>
#include <stdio.h>
#include "revolution.h"
#include "engine/view.h"
#include "game/character.h"
#include "game/clip_ring.h"
#include "engine/rend.h"
#include "revolution.h"   // OSSemaphore, GXWGFifo, GXGetGPStatus, VIFlush, VISetNextFrameBuffer
#include "game/node_ref.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

void        UISetText(void* el, const char* text, s32 a);  // 0x8019EFC8

const char* UITextGetString(void* text);                   // 0x8019F3AC

int         strcmp(const char* a, const char* b);

extern "C++" void* gScreenSets;                  // 0x805FB654

struct StringTable;

extern "C++" StringTable* gStringTable;                 // 0x805FB910

extern void* gStringTable2;                // 0x805FB90C

extern const char gUIStringBlock[];          // 0x80381868 (string block)

extern const char gStrNotFound[];          // 0x80354800 (string)

extern const char gStrNotFoundUpper[];          // 0x8035480C (string)

extern const char gEmptyString[];          // 0x805F8200 (string)

extern const char lbl_805F9378[];          // 0x805F9378 (string)

extern const char lbl_805F9380[];          // 0x805F9380 (string)

void        UISetNumber(void* el, s32 n);                  // 0x8019EF..

extern f32 lbl_805F9408;                   // 0x805F9408

extern f32 lbl_805FF8A0;                   // 0x805FF8A0 (0.0f)

extern f32 lbl_805FF8A4;                   // 0x805FF8A4 (1.0f)

u8* UIRenderModule_TopMatrix(u8* obj);   // returns the transform at the top of the stack (leaf wrongly says u32)

extern void* gUiRenderModule;
}

typedef s32 (*ObjCmdFn)(void*, s32);

typedef s32 (*VtblFn0)(void*);

extern const char lbl_80382838[];        // 0x80382838 (log string)

extern "C" {
u8*  StridedArray_GetAt(u8* a3, s32 a4);                              // 0x8019552C (leaf)

s32 fn_8019555C(u8* a3);                                      // 0x8019555C (leaf)

int    SysSprintf(char* buf, const char* fmt, ...);     // 0x80085A1C (sprintf)

char*  fn_80338BC0(char* s, const char* sub);           // 0x80338BC0 (strstr)

extern u8   lbl_803B4DD0[];                             // 0x803B4DD0 (+0x38 locale block)

extern f32  lbl_805FF95C;

extern const char gStrNameToken[];                       // "$" name token string

extern const char gUITextFloatFormat[];                       // printf format

void* UIScreenSet_FindTextureList(void* set, u32 hash);                          // 0x80198F74

u32   UITextureList_GetTextureByIndex(void* obj, s32 index);                         // 0x8019AC00

extern const char gUIStrTextureListNotFound[];      // 0x80381D68 (textureList not found)

extern const char gUIStrTextureIndexNotFound[];      // 0x80381E68 (textureList index not found)

void  UIFree(void* p);                                     // 0x8018D4CC

void operator_delete(void* p);
}

typedef void (*VFnObjS32)(u8*, s32);

extern "C" {
u8*    ScreenSets_GetFont(void* sets, s32 idx);                          // 0x8018C9DC

u8*    UIRenderModule_DrawString(void* obj, const char* str, const f32* mat, s32 a, s32 b, u32 len, s32 c, s32 d, s32 e);  // 0x8019578C

s32    FontList_SetCurrent(u8* list, u8* font);                           // 0x80196E7C

s32    UIElement_ApplyBlendMode(void* obj);                                    // 0x8019B7D8

extern f32 lbl_805FF958;            // 0x805FF958 (0.0f)

extern u8  gGXCopyFilter;            // 0x805F9212 (copy filter value)

extern u8  gGXShadowFlags;            // 0x805FB50C (GX shadow flags byte)

extern void* gFontList;          // 0x805FB660 (font list object)

u32    strlen(const char* s);

s32    UIElement_Update(u8* arg0, f32 farg0);                                    // 0x8019B6CC (UI element base update)
}

typedef s32 (*UIVirtFn)(u8* self, s32 a);

extern "C" {
s32   PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);           // 0x80209ABC

s32   TriggerDoAction(void* action, void* a1, void* a2);                 // 0x801E0054

void  SoundVoiceHandle_Release(s32 handle);                                           // 0x8020A398

void  GameLogDebug(const char* fmt, ...);                                 // 0x8018D1FC

extern s32 gUITextSoundVoice;

extern f32 lbl_805FF978;
}

typedef void (*TextMeasureFn)(void* font, u8* text, u32 start, u32 end, f32* w, f32* h, f32 scale);

typedef char* (*SubstFn)(void* arg);

extern "C" {
void*  MemAllocSmall(u32 size);                                 // 0x801D41CC

void   MemFreeSmall(void* p);                                   // 0x801D4234

s32    fn_8033B1B8(const char* a, const char* b, s32 n);        // 0x8033B1B8 (strncmp thunk)

extern u8*  gTextSubstitutions;          // 0x805FB678 (substitution table)

u8*    UIRenderModule_TopColor(u8* a3);                                        // 0x80196C9C

void   ColorRgbToHsv(f32* c);                                        // 0x8019E024 (RGBA -> HSVA in place)

void   ColorHsvToRgb(f32* c);                                        // 0x8019E140 (HSVA -> RGBA in place)
}

extern "C" void UIText_SetStringId(u8* a3, s32 a4);  // 0x8019EA5C

extern "C" {
void UIText_UpdateMatrix(u8* self);  // 0x8019DC58

void UIText_SetFloat(u8* p, s32 digits, f32 value);  // 0x8019F340

u32 UIText_IsLastPageShown(u8* p);  // 0x8019DC10

s32 UIText_SetWrapWidth(u8* arg0, s32 arg1);  // 0x8019F3B4

void UIText_BuildCharColours(u8* el);  // 0x8019E27C

void UIText_ParseColourTags(u8* arg0, f32 farg0);  // 0x8019E838

s32 UIText_SubstituteText(u8* el);  // 0x8019EB94

s32 UIText_WordWrap(u8* el);  // 0x8019F5A8

void UIText_CacheCurrentPage(u8* p);  // 0x8019DB40
}

// Element lookup using the log strings at gUIStringBlock +0x40 / +0x238.
static u8* FindElementA(u32 hash) {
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

// Reads a string-table slot: table +0/+4 hold arrays, +0xC the count. Returns 0 if out of range.
static inline s32 TableEntry(u8* tbl, s32 off, u32 idx) {
    s32* arr = *(s32**)(tbl + off);
    if (arr != NULL && idx < *(u32*)(tbl + 0xc)) return arr[idx];
    return 0;
}

// Resolves a string id (bit 31 selects the secondary table); -1 gives "Not found".
static const char* StrLookup(s32 id) {
    if (id == -1) return gStrNotFound;
    u32 u = (u32)id;
    if ((u & 0x80000000u) != 0 && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x0);
        if (arr != NULL && (u & 0x7FFFFFFFu) < *(u32*)(t + 0xC)) return arr[u & 0x7FFFFFFFu];
        return gEmptyString;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x0);
    if (arr != NULL && u < *(u32*)(t + 0xC)) return arr[u];
    return gEmptyString;
}

// Same lookup through the second string array at +4 of each table; NULL when missing.
static const char* StrLookupAlt(u32 id) {
    if ((id & 0x80000000u) != 0 && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x4);
        if (arr != NULL && (id & 0x7FFFFFFFu) < *(u32*)(t + 0xC)) return arr[id & 0x7FFFFFFFu];
        return NULL;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x4);
    if (arr != NULL && id < *(u32*)(t + 0xC)) return arr[id];
    return NULL;
}

// Replaces every CR/LF of the element's text (+0x170) with a space.
static void FlattenText(char* s) {
    while (*s != 0) {
        if (*s == 10 || *s == 13) *s = 0x20;
        s++;
    }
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
// Packs four 0..1 floats into 0xAABBGGRR (each *255, truncated and clamped to 0..255).
static u32 PackColor(f32 r, f32 g, f32 b, f32 a) {
    s32 c0 = (s32)(255.0f * r);
    s32 c1 = (s32)(255.0f * g);
    s32 c2 = (s32)(255.0f * b);
    s32 c3 = (s32)(255.0f * a);
    u32 v0 = c0 < 0 ? 0 : (c0 > 0xFF ? 0xFF : (u32)c0);
    u32 v1 = c1 < 0 ? 0 : (c1 > 0xFF ? 0xFF : (u32)c1);
    u32 v2 = c2 < 0 ? 0 : (c2 > 0xFF ? 0xFF : (u32)c2);
    u32 v3 = c3 < 0 ? 0 : (c3 > 0xFF ? 0xFF : (u32)c3);
    return v0 | (v1 << 8) | (v2 << 16) | (v3 << 24);
}
}

extern "C" {
// 0x80190D28
// Text element only (type +0x60 == 1): sets the text (and font value) or clears it if NULL / "NULL".
void UIText_SetStringCommon(u32 a0, const char* a1, s32 a2) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 1) {
            UIDebugLog(gUIStringBlock + 0x3a8, FormatHashString(a0));
            return;
        }
        if (a1 != NULL && strcmp(a1, lbl_805F9378) != 0) {
            UIText_SetStringId(el, a2);
            UISetText(el, a1, 1);
            return;
        }
        UIText_SetStringId(el, 0);
        UISetText(el, lbl_805F9380, 0);
    }
}

// 0x80190E50
// Sets a text element from a string-table id (high bit selects the second table; -1 = not found).
void UIText_SetString_TextID(u32 a0, u32 /*0x11*/ a1) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 1) {
            UIDebugLog(gUIStringBlock + 0x3a8, FormatHashString(a0));
            return;
        }
        *(void**)(el + 0x13c) = gStringTable2;
        const char* str;
        if (a1 == 0xFFFFFFFFu) {
            str = gStrNotFound;
        } else if ((a1 & 0x80000000u) && gStringTable2 != NULL) {
            u8* t = (u8*)gStringTable2;
            const char** arr = *(const char***)(t + 0x0);
            u32 idx = a1 & 0x7FFFFFFFu;
            if (arr != NULL && idx < *(u32*)(t + 0xc)) str = arr[idx];
            else str = gEmptyString;
        } else {
            u8* t = (u8*)gStringTable;
            const char** arr = *(const char***)(t + 0x0);
            if (arr != NULL && a1 < *(u32*)(t + 0xc)) {
                str = arr[a1];
            } else {
                str = gEmptyString;
                if (a1 == 0xFFFFFFFFu) str = gStrNotFoundUpper;
            }
        }
        s32 v;
        if (a1 == 0xFFFFFFFFu) {
            v = 0;
        } else if ((a1 & 0x80000000u) && gStringTable2 != NULL) {
            v = TableEntry((u8*)gStringTable2, 0x4, a1 & 0x7FFFFFFFu);
        } else {
            v = TableEntry((u8*)gStringTable, 0x4, a1);
        }
        UIText_SetStringCommon(a0, str, v);
    }
}

// 0x80191044
// Returns the current string of a text element (NULL if not found / not a text element).
ScriptValue UIText_GetString(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL) return 0;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3a8, FormatHashString(a0));
        return 0;
    }
    return (ScriptValue)UITextGetString(el);
}

// 0x8019110C
// Re-renders a text element.
void UIText_RefreshText(u32 a0) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 1) {
            UIDebugLog(gUIStringBlock + 0x3a8, FormatHashString(a0));
            return;
        }
        UIText_UpdateMatrix(el);
    }
}

// 0x801911C8
// Sets a UIText element's number (element type 1 only).
void UIText_SetString_Int(u32 a0, s32 a1) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return;
    }
    UISetNumber(el, a1);
}

// 0x80191294
// Sets a UIText element's text from a float (element type 1 only).
void UIText_SetString_Float(u32 a0, f32 a1, BOOL a2) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return;
    }
    UIText_SetFloat(el, a2, a1);
}

// 0x80191370
// Finishes the typeout: progress (+0x14C) = 1.0 + length (+0x150) / scale.
void UIText_ForceTypeout(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL || *(s32*)(el + 0x60) != 1) {
        UILogDebugf(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return;
    }
    *(f32*)(el + 0x14C) = lbl_805FF8A4 + (f32)*(s32*)(el + 0x150) / lbl_805F9408;
}

// 0x8019145C
// True if the typeout has reached the end (or the element is missing / wrong type).
u32 /*0x06*/ UIText_IsTypeoutDone(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL) return 1;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return 1;
    }
    return (*(f32*)(el + 0x14C) * lbl_805F9408 - (f32)*(s32*)(el + 0x150)) >= lbl_805FF8A4;
}

// 0x80191564
// True if the text is on its last page (or the element is missing / wrong type).
u32 /*0x06*/ UIText_IsOnLastPage(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL) return 1;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return 1;
    }
    return UIText_IsLastPageShown(el);
}

// 0x8019162C
// Sets the wrap length of a UIText element.
void UIText_SetWrapLength(u32 a0, s32 a1) {
    u8* el = FindElementA(a0);
    if (el == NULL) return;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return;
    }
    UIText_SetWrapWidth(el, a1);
}

// 0x801916F8
// X of the text's right edge: transforms (+0x1D4,+0x1D8,+0x1DC) by the matrix at +0x17C
// (translation +0x1A0); falls back to the element's +0x68 if the result is below 1.0.
f32 UIText_GetRightXPos(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL) return lbl_805FF8A0;
    if (*(s32*)(el + 0x60) != 1) {
        UIDebugLog(gUIStringBlock + 0x3A8, FormatHashString(a0));
        return lbl_805FF8A0;
    }
    UIText_UpdateMatrix(el);
    f32 x = *(f32*)(el + 0x1D4);
    f32 y = *(f32*)(el + 0x1D8);
    f32 z = *(f32*)(el + 0x1DC);
    f32 r = *(f32*)(el + 0x1A0) + (*(f32*)(el + 0x194) * z + (*(f32*)(el + 0x17C) * x + *(f32*)(el + 0x188) * y));
    if (r < lbl_805FF8A4) r = *(f32*)(el + 0x68);
    return r;
}

// 0x80194944
// Script callback: texture `index` of the textureList widget `hash` in the current screen set.
// Logs and returns 0 when the list or the texture does not exist.
ScriptValue UITextureList_GetTexture(u32 hash, s32 index) {
    void* list = UIScreenSet_FindTextureList(ScreenSetsCurrent(gScreenSets), hash);
    if (list == NULL) {
        UIDebugLog(gUIStrTextureListNotFound, hash);
        return 0;
    }
    u32 tex = UITextureList_GetTextureByIndex(list, index);
    if (tex == 0) {
        UIDebugLog(gUIStrTextureIndexNotFound, index);
        return 0;
    }
    return (ScriptValue)tex;
}

// 0x8019AC78
// Returns the first word of the list entry whose key equals arg1 (or the entry after it, wrapping),
// or the entry at index 0 when arg1 is NULL. Returns NULL and logs the name if not found.
void* UITextureList_NextEntry(u8* arg0, u8* arg1) {
    u8* list = *(u8**)(arg0 + 0x4);
    u8* ent = NULL;

    if (arg1 == NULL) {
        ent = StridedArray_GetAt(list, 0);
    } else {
        s32 i = 0;
        while (i < fn_8019555C(list)) {
            u8* cur = StridedArray_GetAt(list, i);
            if (*(u8**)cur == arg1) {
                s32 last = fn_8019555C(list) - 1;
                s32 next = (i == last) ? 0 : i + 1;
                ent = StridedArray_GetAt(list, next);
                break;
            }
            i++;
        }
        if (ent == NULL) {
            UILogDebugf(lbl_80382838, (const char*)(arg1 + 0x35));
            return NULL;
        }
    }
    return *(void**)ent;
}

// 0x8019CEDC
// Clears the pointer and flag fields of the record at arg0 and releases the three owned sub-objects.
s32 UIText_Destroy(u8* arg0) {
    *(s32*)(arg0 + 0x15C) = 0;
    UIFree(*(u8**)(arg0 + 0x170));
    UIFree(*(u8**)(arg0 + 0x178));
    UIFree(*(u8**)(arg0 + 0x1E0));
    *(void**)(arg0 + 0x1E0) = NULL;
    *(s32*)(arg0 + 0x150) = 0;
    *(s32*)(arg0 + 0x168) = 0;
    *(s32*)(arg0 + 0x160) = 0;
    *(s32*)(arg0 + 0x164) = 0;
    *(s32*)(arg0 + 0x1E8) = 0;
    *(s32*)(arg0 + 0x1EC) = 1;
    UIFree(arg0);
    return 0;
}

// 0x8019CF58
// UIText element update: refreshes the cached string for the text id at +0x16C (calling
// UISetText when it changed), flattens CR/LF in the text, rebuilds the 3x4 matrix at +0x17C from
// the element matrix and the render stack top when flag 0x10 is set, then runs the layout steps.
s32 UIText_Update(u8* p, f32 dt) {
    gStringTable2 = *(void**)(p + 0x13C);
    UIElement_Update(p, dt);
    if (*(u8*)(p + 0x1F0) == 0) {
        s32 id = *(s32*)(p + 0x16C);
        if (id != -1) {
            const char* alt = StrLookupAlt((u32)id);
            if (*(const char**)(p + 0x140) != alt) {
                *(const char**)(p + 0x140) = alt;
                *(s32*)(p + 0x144) = 0;
                *(u8*)(p + 0x148) = 0;
            }
            UISetText(p, StrLookup(id), 1);
            *(s32*)(p + 0x16C) = id;
            *(u8*)(p + 0x1F0) = 0;
        }
        *(u8*)(p + 0x1F0) = 1;
    }
    if (*(s32*)((u8*)gScreenSets + 0x6C) != 0 && (*(u32*)(p + 0x64) & 0x20000) != 0) {
        char* s = *(char**)(p + 0x170);
        if (s != NULL && strlen(s) != 0) {
            FlattenText(s);
            if ((*(u32*)(p + 0x64) & 0x20000) != 0) UIText_SubstituteText(p);
        }
        UIText_SubstituteText(p);
        UIText_WordWrap(p);
    }
    if ((*(u32*)(p + 0x64) & 0x10) != 0) {
        u8* m = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
        if (m != NULL) {
            ComposeMatrix(m, p, p + 0x17C);
        } else {
            CopyMatrix(p, p + 0x17C);
        }
        *(f32*)(p + 0x5C) = *(f32*)(p + 0x1A8);
        (*(UIVirtFn*)(*(u8**)(p + 0x138) + 0x30))(p, 0x10);
        char* s = *(char**)(p + 0x170);
        if (s != NULL && strlen(s) != 0) {
            FlattenText(s);
            if ((*(u32*)(p + 0x64) & 0x20000) != 0) UIText_SubstituteText(p);
        }
        UIText_WordWrap(p);
    }
    if (*(u8*)(p + 0x148) == 0 || (*(u32*)(p + 0x64) & 0x20) != 0) {
        UIText_BuildCharColours(p);
    }
    if ((*(u32*)(p + 0x64) & 0x10000) != 0) {
        *(f32*)(p + 0x14C) = *(f32*)(p + 0x14C) + dt;
        UIText_ParseColourTags(p, dt);
    }
    return 0;
}

// 0x8019D5E8
// Text element draw: composes the element's 4x3 matrix (+0xF0) with the render object's current
// transform into +0x17C when flag 0x10 is set, then draws the string through UIRenderModule_DrawString and
// stores the returned 0x30-byte record at +0x1B0 (zeros if none). GX FIFO bracketed by BP writes.
s32 UIText_Draw(u8* arg0) {
    const char* str;
    u32 len;
    s32 extra;
    u8* rec;

    gGXShadowFlags = (u8)(gGXShadowFlags & ~8);
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0;
    UIElement_ApplyBlendMode(arg0);
    FontList_SetCurrent((u8*)gFontList, ScreenSets_GetFont(gScreenSets, *(s32*)(arg0 + 0x15C)));
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        u8* a = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
#define A(r, c) (*(f32*)(a + (r) * 0xC + (c) * 4))
#define B(r, c) (*(f32*)(arg0 + 0xF0 + (r) * 0xC + (c) * 4))
#define OUT(r, c) (*(f32*)(arg0 + 0x17C + (r) * 0xC + (c) * 4))
        if (a != NULL) {
            // out = B * A (rotation rows), translation row also gets A's translation
            OUT(0, 0) = A(2, 0) * B(0, 2) + (A(0, 0) * B(0, 0) + A(1, 0) * B(0, 1));
            OUT(0, 1) = A(2, 1) * B(0, 2) + (A(0, 1) * B(0, 0) + A(1, 1) * B(0, 1));
            OUT(0, 2) = A(2, 2) * B(0, 2) + (A(0, 2) * B(0, 0) + A(1, 2) * B(0, 1));
            OUT(1, 0) = A(2, 0) * B(1, 2) + (A(0, 0) * B(1, 0) + A(1, 0) * B(1, 1));
            OUT(1, 1) = A(2, 1) * B(1, 2) + (A(0, 1) * B(1, 0) + A(1, 1) * B(1, 1));
            OUT(1, 2) = A(2, 2) * B(1, 2) + (A(0, 2) * B(1, 0) + A(1, 2) * B(1, 1));
            OUT(2, 0) = A(2, 0) * B(2, 2) + (A(0, 0) * B(2, 0) + A(1, 0) * B(2, 1));
            OUT(2, 1) = A(2, 1) * B(2, 2) + (A(0, 1) * B(2, 0) + A(1, 1) * B(2, 1));
            OUT(2, 2) = A(2, 2) * B(2, 2) + (A(0, 2) * B(2, 0) + A(1, 2) * B(2, 1));
            OUT(3, 0) = A(3, 0) + (A(2, 0) * B(3, 2) + (A(0, 0) * B(3, 0) + A(1, 0) * B(3, 1)));
            OUT(3, 1) = A(3, 1) + (A(2, 1) * B(3, 2) + (A(0, 1) * B(3, 0) + A(1, 1) * B(3, 1)));
            OUT(3, 2) = A(3, 2) + (A(2, 2) * B(3, 2) + (A(0, 2) * B(3, 0) + A(1, 2) * B(3, 1)));
        } else {
            s32 i;
            for (i = 0; i < 12; i++) {
                *(f32*)(arg0 + 0x17C + i * 4) = *(f32*)(arg0 + 0xF0 + i * 4);
            }
        }
#undef A
#undef B
#undef OUT
        *(f32*)(arg0 + 0x5C) = *(f32*)(arg0 + 0x1A8);
        (*(VFnObjS32*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
    }
    str = *(const char**)(arg0 + 0x170);
    len = *(u32*)(arg0 + 0x150);
    extra = *(s32*)(arg0 + 0x178);
    if (*(u32*)(arg0 + 0x1EC) > 1U) {
        const char* alt = *(const char**)(arg0 + 0x1E0);
        if (alt != NULL) {
            str = alt;
            len = (u32)strlen(alt);
            extra = *(s32*)(arg0 + 0x1E4);
        }
    }
    rec = UIRenderModule_DrawString(gUiRenderModule, str, (const f32*)(arg0 + 0x17C), 100000, extra, len,
                      *(s32*)(arg0 + 0x154), *(s32*)(arg0 + 0x158), 0);
    if (rec != NULL) {
        memcpy(arg0 + 0x1B0, rec, 0x30);
    } else {
        s32 i;
        for (i = 0; i < 12; i++) {
            *(f32*)(arg0 + 0x1B0 + i * 4) = lbl_805FF958;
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

// Advances the cursor (+0x1E8) while there are more entries (+0x1EC), then redraws.
// 0x8019DB14
extern "C" void UIText_NextPage(u8* a3) {
    u32 count = *(u32*)(a3 + 0x1EC);
    if (count <= 1) return;
    u32 cur = *(u32*)(a3 + 0x1E8);
    if (cur >= count - 1) return;
    *(u32*)(a3 + 0x1E8) = cur + 1;
    UIText_CacheCurrentPage(a3);
}

extern "C" {
// 0x8019DB40
// Copies the text line number *(p+0x1E8) of the CR-separated buffer at +0x170 into the line cache at +0x1E0.
void UIText_CacheCurrentPage(u8* p) {
    if (*(u32*)(p + 0x1ec) > 1u) {
        u8* dst = *(u8**)(p + 0x1e0);
        if (dst == NULL) return;
        memset(dst, 0, 0x200);
        char* base = *(char**)(p + 0x170);
        u32 n = *(u32*)(p + 0x1e8);
        char* cur = base;
        for (u32 i = 0; i < n; i++) {
            cur = strchr(cur, 0xd) + 1;
        }
        char* end = strchr(cur, 0xd);
        u32 len;
        if (end != NULL) {
            len = (u32)(end - cur);
        } else {
            len = (u32)strlen(cur);
        }
        *(s32*)(p + 0x1e4) = *(s32*)(p + 0x178) + (s32)((cur - base) * 4);
        memcpy(*(void**)(p + 0x1e0), cur, len);
    }
}

// 0x8019DC10
// Returns 1 when the counter at +0x1E8 has reached (+0x1EC - 1) and the float at
// +0x14C is >= lbl_805FF95C, else 0.
u32 UIText_IsLastPageShown(u8* p) {
    u32 result = 0;
    if ((u32)*(s32*)(p + 0x1E8) >= (u32)(*(s32*)(p + 0x1EC) - 1)) {
        if (*(f32*)(p + 0x14C) >= lbl_805FF95C) {
            result = 1;
        }
    }
    return result;
}

// 0x8019DC58
// Composes the object's local 3x4 transform (+0xF0..+0x11C) with the matrix returned by
// UIRenderModule_TopMatrix (render object gUiRenderModule) into +0x17C..+0x1A8, or copies it unchanged when there
// is none. Mirrors the last element (+0x1A8) to +0x5C, then calls vtable slots 0x30 (with 0x10)
// and 0x1C of the vtable at +0x138.
void UIText_UpdateMatrix(u8* self) {
    u8* a = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
    if (a != NULL) {
        f32 a0 = *(f32*)(a + 0x0), a1 = *(f32*)(a + 0x4), a2 = *(f32*)(a + 0x8);
        f32 a3 = *(f32*)(a + 0xC), a4 = *(f32*)(a + 0x10), a5 = *(f32*)(a + 0x14);
        f32 a6 = *(f32*)(a + 0x18), a7 = *(f32*)(a + 0x1C), a8 = *(f32*)(a + 0x20);
        f32 a9 = *(f32*)(a + 0x24), a10 = *(f32*)(a + 0x28), a11 = *(f32*)(a + 0x2C);
        f32 b0 = *(f32*)(self + 0xF0), b1 = *(f32*)(self + 0xF4), b2 = *(f32*)(self + 0xF8);
        f32 b3 = *(f32*)(self + 0xFC), b4 = *(f32*)(self + 0x100), b5 = *(f32*)(self + 0x104);
        f32 b6 = *(f32*)(self + 0x108), b7 = *(f32*)(self + 0x10C), b8 = *(f32*)(self + 0x110);
        f32 b9 = *(f32*)(self + 0x114), b10 = *(f32*)(self + 0x118), b11 = *(f32*)(self + 0x11C);
        *(f32*)(self + 0x17C) = (a6 * b2) + ((a0 * b0) + (a3 * b1));
        *(f32*)(self + 0x180) = (a7 * b2) + ((a1 * b0) + (a4 * b1));
        *(f32*)(self + 0x184) = (a8 * b2) + ((a2 * b0) + (a5 * b1));
        *(f32*)(self + 0x188) = (a6 * b5) + ((a0 * b3) + (a3 * b4));
        *(f32*)(self + 0x18C) = (a7 * b5) + ((a1 * b3) + (a4 * b4));
        *(f32*)(self + 0x190) = (a8 * b5) + ((a2 * b3) + (a5 * b4));
        *(f32*)(self + 0x194) = (a6 * b8) + ((a0 * b6) + (a3 * b7));
        *(f32*)(self + 0x198) = (a7 * b8) + ((a1 * b6) + (a4 * b7));
        *(f32*)(self + 0x19C) = (a8 * b8) + ((a2 * b6) + (a5 * b7));
        *(f32*)(self + 0x1A0) = a9 + ((a6 * b11) + ((a0 * b9) + (a3 * b10)));
        *(f32*)(self + 0x1A4) = a10 + ((a7 * b11) + ((a1 * b9) + (a4 * b10)));
        *(f32*)(self + 0x1A8) = a11 + ((a8 * b11) + ((a2 * b9) + (a5 * b10)));
    } else {
        for (s32 off = 0; off < 0x30; off += 4) {
            *(f32*)(self + 0x17C + off) = *(f32*)(self + 0xF0 + off);
        }
    }
    *(f32*)(self + 0x5C) = *(f32*)(self + 0x1A8);
    (*(ObjCmdFn*)(*(u8**)(self + 0x138) + 0x30))(self, 0x10);
    (*(VtblFn0*)(*(u8**)(self + 0x138) + 0x1C))(self);
}

// 0x8019E27C
// Text element colour pass: builds the per-character colour array (u32* at +0x178) for the string
// at +0x170. Base colour is the float RGBA at +0x80..+0x8C (scaled by the global tint from
// UIRenderModule_TopColor when present). Colour runs at +0x140 (0xC bytes each: +0 skip flag, +4 start offset,
// +8 value) switch the colour: 0x1010101 resets to the base colour, 0x1010102 rotates the hue by
// 180 degrees and brightens, any other value is a literal colour. Finally sets byte +0x148 and
// calls the function stored at (*(el+0x138) + 0x30)(el, 0x20).
void UIText_BuildCharColours(u8* el) {
    u8* cur = *(u8**)(el + 0x170);
    u32* out = *(u32**)(el + 0x178);
    u8* run = *(u8**)(el + 0x140);
    f32 base[4];
    u8* tint = UIRenderModule_TopColor((u8*)gUiRenderModule);
    if (tint != NULL) {
        base[0] = *(f32*)(el + 0x80) * *(f32*)(tint + 0);
        base[1] = *(f32*)(el + 0x84) * *(f32*)(tint + 4);
        base[2] = *(f32*)(el + 0x88) * *(f32*)(tint + 8);
        base[3] = *(f32*)(el + 0x8C) * *(f32*)(tint + 0xC);
    } else {
        base[0] = *(f32*)(el + 0x80);
        base[1] = *(f32*)(el + 0x84);
        base[2] = *(f32*)(el + 0x88);
        base[3] = *(f32*)(el + 0x8C);
    }
    u32 color = PackColor(base[0], base[1], base[2], base[3]);
    while (*(s8*)cur != 0) {
        if (run != NULL) {
            s32 off = (s32)(cur - *(u8**)(el + 0x170));
            if (off >= *(s32*)(run + 4)) {
                if (*(s32*)(run + 0) == 0) {
                    u32 tag = *(u32*)(run + 8);
                    if (tag == 0x1010101u) {
                        // reset to the (untinted) base colour
                        color = PackColor(*(f32*)(el + 0x80), *(f32*)(el + 0x84),
                                          *(f32*)(el + 0x88), *(f32*)(el + 0x8C));
                    } else if (tag == 0x1010102u) {
                        f32 hsv[4];
                        hsv[0] = 0.003921569f * (f32)(color & 0xFF);
                        hsv[1] = 0.003921569f * (f32)((color >> 8) & 0xFF);
                        hsv[2] = 0.003921569f * (f32)((color >> 16) & 0xFF);
                        hsv[3] = 0.003921569f * (f32)(color >> 24);
                        ColorRgbToHsv(hsv);
                        hsv[0] = hsv[0] + 180.0f;
                        if (hsv[0] >= 360.0f) {
                            hsv[0] = hsv[0] - 360.0f;
                        }
                        hsv[2] = (f32)((f64)hsv[2] + 0.25);
                        if (hsv[2] > 1.0f) {
                            hsv[2] = 1.0f;
                        }
                        ColorHsvToRgb(hsv);
                        color = PackColor(hsv[0], hsv[1], hsv[2], hsv[3]);
                    } else {
                        color = tag;
                    }
                }
                run += 0xC;
            }
        }
        *out = color;
        out += 1;
        cur += 1;
    }
    *(u8*)(el + 0x148) = 1;
    typedef void (*ElFn)(u8*, s32);
    (*(ElFn*)(*(u8**)(el + 0x138) + 0x30))(el, 0x20);
}

// 0x8019E838
void UIText_ParseColourTags(u8* arg0, f32 farg0) {
    // Per-entry alpha for the color table at +0x178 from the progress value at +0x14C.
    s32 idx = 0;
    s32 off = 0;
    for (; idx < *(s32*)(arg0 + 0x150); idx++, off += 4) {
        f32 a = *(f32*)(arg0 + 0x14C) * lbl_805F9408 - (f32)idx;
        if (a < lbl_805FF958) {
            a = lbl_805FF958;
        } else if (a > lbl_805FF95C) {
            a = lbl_805FF95C;
        }
        u8* arr = *(u8**)(arg0 + 0x178);
        *(u32*)(arr + off) = *(u32*)(arr + off) & 0xFFFFFFu;
        arr = *(u8**)(arg0 + 0x178);
        *(u32*)(arr + off) = *(u32*)(arr + off) | ((u32)(s32)(lbl_805FF978 * a) << 24);
    }

    // Walk the 12-byte event list (type, time, data) up to the current progress.
    u8* head = *(u8**)(arg0 + 0x144);
    u8* e;
    if (head != NULL) {
        if (*(s32*)head == -1) {
            return;
        }
        e = head + 0xC;
    } else {
        e = *(u8**)(arg0 + 0x140);
    }
    if (e == NULL || *(s32*)e == -1) {
        return;
    }
    f32 progress = *(f32*)(arg0 + 0x14C) * lbl_805F9408;
    for (;;) {
        if (!(progress >= (f32)*(s32*)(e + 0x4))) {
            return;
        }
        s32 type = *(s32*)(e + 0x0);
        if (type == -1) {
            *(u8**)(arg0 + 0x144) = e;
            return;
        }
        if (type == 0) {
            GameLogDebug("color tag at index %d\n");
        } else if (type == 1) {
            if (gUITextSoundVoice != -1) {
                SoundVoiceHandle_Release(gUITextSoundVoice);
                gUITextSoundVoice = -1;
            }
            gUITextSoundVoice = PlaySoundAt((u8*)((void*)(intptr_t)*(s32*)(e + 0x8)), 0, NULL, 0);
        } else if (type == 2) {
            s32 action = *(s32*)(e + 0x8);
            TriggerDoAction(&action, NULL, NULL);
        }
        *(u8**)(arg0 + 0x144) = e;
        e += 0xC;
    }
}
}

// 0x8019EA5C
// Sets the id at +0x140 to a4; a new id also clears the counter at +0x144 and the flag at +0x148.
extern "C" void UIText_SetStringId(u8* a3, s32 a4) {
    u32 current = *(u32*)(a3 + 0x140);
    if (current == (u32)a4) {
        return;
    }
    *(s32*)(a3 + 0x140) = a4;
    *(u32*)(a3 + 0x144) = 0;
    *(u8*)(a3 + 0x148) = 0;
}

extern "C" {
// 0x8019EAA4
// Counts the output width of a format-like string: plain chars count 1, each '$'
// token counts 0x30 (0x80 when it is "userString") plus the length of the name
// that follows, using the character class table at lbl_803B4DD0 +0x38.
s32 UITextMeasureFormatLength(char* text) {
    s32 count = 0;
    u8* table = *(u8**)(lbl_803B4DD0 + 0x38);
    char* p = text;
    while (*p != 0) {
        if (*p != '$') {
            count += 1;
            p += 1;
            continue;
        }
        count = count + ((fn_80338BC0(p, gStrNameToken) != NULL) ? 0x80 : 0x30);
        p += 1;
        for (;;) {
            s32 c = (s8)*p;
            if (c < 0) {
                break;
            }
            u8* ctype = *(u8**)(table + 0x8);
            if ((*(u16*)(ctype + c * 2) & 1) == 0) {
                break;
            }
            p += 1;
        }
    }
    return count;
}

// 0x8019EB94
// UIText: expands "$NAME" substitutions in the element's text (+0x170, capacity +0x150) from the
// table at gTextSubstitutions (entries of 0x14 bytes: name, callback, arg) and shifts the per-text
// marker offsets (12-byte entries at +0x140). Repeats until nothing is substituted.
// Returns 1 if anything changed (and refreshes the element), else 0.
s32 UIText_SubstituteText(u8* el) {
    if (*(char**)(el + 0x174) == NULL) return 0;
    char* tmp = (char*)MemAllocSmall(0x1000);
    u32 cap = *(u32*)(el + 0x150);
    char* text = *(char**)(el + 0x170);
    strncpy(text, *(char**)(el + 0x174), cap);
    text[cap] = 0;

    u8* m = *(u8**)(el + 0x140);
    char* c = *(char**)(el + 0x170);
    while ((s8)*c != 0 && m != NULL) {
        if ((s8)*c == 1 && m != NULL) {
            *(s32*)(m + 4) = (s32)(c - *(char**)(el + 0x170));
            m += 0xC;
        }
        c++;
    }

    s32 changed = 0;
    s32 again;
    do {
        char* src = *(char**)(el + 0x170);
        char* out = tmp;
        u8* ent = *(u8**)(el + 0x140);
        s32 shift = 0;
        again = 0;
        do {
            s32 pos = (s32)(src - *(char**)(el + 0x170)) + shift;
            while (ent != NULL && *(s32*)(ent + 4) < pos && *(s32*)ent != -1) ent += 0xC;
            u8 ch = (u8)*src;
            if (ch == 0x24) {   // '$'
                u8* sub = gTextSubstitutions;
                src++;
                if (sub != NULL) {
                    for (;;) {
                        char* name = *(char**)sub;
                        if ((s8)*name == 0) { sub = NULL; break; }
                        if (fn_8033B1B8(name, src, (s32)strlen(name)) == 0) break;
                        sub += 0x14;
                    }
                }
                if (sub != NULL) {
                    again = 1;
                    char* val = (*(SubstFn*)(sub + 4))(*(void**)(sub + 8));
                    if (val != NULL) {
                        strcpy(out, val);
                        u32 vlen = (u32)strlen(val);
                        out += vlen;
                        s32 delta = (s32)(strlen(*(char**)sub) - vlen) + 1;
                        shift += delta;
                        u8* e2 = ent;
                        while (e2 != NULL && *(s32*)e2 != -1) {
                            *(s32*)(e2 + 4) -= delta;
                            e2 += 0xC;
                        }
                    }
                    changed = 1;
                    src += strlen(*(char**)sub);
                } else {
                    *out++ = 0x24;
                }
            } else {
                *out++ = (char)ch;
                src++;
            }
        } while ((s8)src[-1] != 0);

        u32 limit = *(u32*)(el + 0x150);
        if (strlen(tmp) > limit) {
            UILogDebugf("UIText : substituted text \"%s\" exceeded maximum length %d by %d characters... \n", tmp, limit,
                        strlen(tmp) - limit);
        }
        u32 cap2 = *(u32*)(el + 0x150);
        char* dst = *(char**)(el + 0x170);
        strncpy(dst, tmp, cap2);
        dst[cap2] = 0;
    } while (again != 0);

    if (changed != 0) UIText_BuildCharColours(el);
    MemFreeSmall(tmp);
    return changed;
}

// 0x8019EE40
// Sets a UI text element to string id `id` (high bit: second table; 0xFFFFFFFF: "Not found").
// Resets the cached string pointer state at +0x140..+0x148 when it changes, remembers id at +0x16C.
s32 UIText_SetTextId(u8* el, u32 id, s32 mode) {
    u32 cached;
    if (id == 0xFFFFFFFFu) {
        cached = 0;
    } else if ((id & 0x80000000u) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        u8* arr = *(u8**)(t + 0x4);
        u32 idx = id & 0x7FFFFFFFu;
        cached = (arr != NULL && idx < *(u32*)(t + 0xc)) ? *(u32*)(arr + idx * 4) : 0;
    } else {
        u8* t = (u8*)gStringTable;
        u8* arr = *(u8**)(t + 0x4);
        cached = (arr != NULL && id < *(u32*)(t + 0xc)) ? *(u32*)(arr + id * 4) : 0;
    }
    if (*(u32*)(el + 0x140) != cached) {
        *(u32*)(el + 0x140) = cached;
        *(s32*)(el + 0x144) = 0;
        *(u8*)(el + 0x148) = 0;
    }
    const char* text;
    if (id == 0xFFFFFFFFu) {
        text = gStrNotFound;
    } else if ((id & 0x80000000u) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        u8* arr = *(u8**)(t + 0x0);
        u32 idx = id & 0x7FFFFFFFu;
        text = (arr != NULL && idx < *(u32*)(t + 0xc)) ? *(const char**)(arr + idx * 4) : gEmptyString;
    } else {
        u8* t = (u8*)gStringTable;
        u8* arr = *(u8**)(t + 0x0);
        // (the original has a further id == 0xFFFFFFFF -> "NOT FOUND" fallback here; unreachable)
        text = (arr != NULL && id < *(u32*)(t + 0xc)) ? *(const char**)(arr + id * 4) : gEmptyString;
    }
    UISetText(el, text, mode);
    *(u32*)(el + 0x16c) = id;
    *(u8*)(el + 0x1f0) = 0;
    return 0;
}

// 0x8019F340
// Formats value with digits decimal places and sets it as the text of element p.
void UIText_SetFloat(u8* p, s32 digits, f32 value) {
    char fmtBuf[0x20];
    char textBuf[0x20];

    SysSprintf(fmtBuf, gUITextFloatFormat, digits);
    SysSprintf(textBuf, fmtBuf, value);
    UISetText(p, textBuf, 0);
}

// 0x8019F3B4
// Sets the line count at +0x160 and replaces every CR/LF in the text at +0x170 by a space; when
// the flag 0x20000 at +0x64 is set, calls UIText_SubstituteText. If the count is positive it then returns
// UIText_WordWrap(el), else 0.
s32 UIText_SetWrapWidth(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x160) = arg1;
    char* p = *(char**)(arg0 + 0x170);
    if (arg1 > 0) {
        if (p != NULL && strlen(p) != 0) {
            while (*p != 0) {
                if (*p == 10 || *p == 13) *p = 0x20;
                p++;
            }
            if (*(u32*)(arg0 + 0x64) & 0x20000) UIText_SubstituteText(arg0);
        }
        return UIText_WordWrap(arg0);
    }
    if (p == NULL || strlen(p) == 0) return 0;
    while (*p != 0) {
        if (*p == 10 || *p == 13) *p = 0x20;
        p++;
    }
    if (*(u32*)(arg0 + 0x64) & 0x20000) UIText_SubstituteText(arg0);
    return 0;
}

// 0x8019F4C8
// Text element line wrap: walks the string at +0x170, counting lines in +0x1EC. A 0x0A (soft break)
// becomes 0x0D once the current line holds the per-line limit (+0x164 / float +0x78, at least 1).
// Then calls UIText_CacheCurrentPage(el).
void UIText_SplitPages(u8* el) {
    s32 col = 1;
    u8* s = *(u8**)(el + 0x170);
    *(s32*)(el + 0x1EC) = 1;
    s32 limit = (s32)((f32)*(s32*)(el + 0x164) / *(f32*)(el + 0x78));
    if (limit <= 0) {
        limit = 1;
    }
    while (s != NULL && *(s8*)s != 0) {
        s8 c = *(s8*)s;
        if (c == 0xA) {
            if (col >= limit) {
                *s = 0xD;
                col = 1;
                *(s32*)(el + 0x1EC) = *(s32*)(el + 0x1EC) + 1;
            } else {
                col += 1;
                s += 1;
            }
        } else if (c == 0xD) {
            col = 1;
            *(s32*)(el + 0x1EC) = *(s32*)(el + 0x1EC) + 1;
        }
        s += 1;
    }
    UIText_CacheCurrentPage(el);
}

// 0x8019F5A8
// Word-wraps the text at +0x170 of a text element in place: for each line (split at '\n') whose
// measured width (times the scale at +0x74) exceeds the limit at +0x160, replaces the last
// space that fits by a newline. Returns 0.
s32 UIText_WordWrap(u8* el) {
    u8* cur = *(u8**)(el + 0x170);
    f32 w, h;
    while (cur != NULL && *(s8*)cur != 0) {
        u8* text = *(u8**)(el + 0x170);
        u32 start = (u32)(cur - text);
        u32 end = start + (u32)strlen((char*)cur);
        cur = (u8*)strchr((char*)cur, 0xA);
        if (cur != NULL) {
            end = (u32)(cur - text) - 1;
            while (*cur == 0xA) cur++;
        }
        u8* font = ScreenSets_GetFont(gScreenSets, *(s32*)(el + 0x15C));
        (*(TextMeasureFn*)(*(u8**)font + 0x10))(font, *(u8**)(el + 0x170), start, end, &w, &h, 1.0f);
        f32 scale = *(f32*)(el + 0x74);
        w = (f32)fabs(w * scale);
        while (w > (f32)*(s32*)(el + 0x160)) {
            u32 i = end - 1;
            for (;;) {
                if (*(s8*)(*(u8**)(el + 0x170) + i) == 0x20) {
                    font = ScreenSets_GetFont(gScreenSets, *(s32*)(el + 0x15C));
                    (*(TextMeasureFn*)(*(u8**)font + 0x10))(font, *(u8**)(el + 0x170), start, i, &w, &h, 1.0f);
                    w = (f32)fabs(w * scale);
                    f32 lim = (f32)*(s32*)(el + 0x160);
                    if (w > lim) {
                        i--;
                        if (i > start) continue;
                    }
                    break;
                }
                i--;
                if (!(i > start)) return 0;
            }
            // break the line at the space found
            *(*(u8**)(el + 0x170) + i) = 0xA;
            u8* sp = *(u8**)(el + 0x170) + i;
            if (sp[1] == 0x20) sp[1] = 9;
            start = i;
            font = ScreenSets_GetFont(gScreenSets, *(s32*)(el + 0x15C));
            (*(TextMeasureFn*)(*(u8**)font + 0x10))(font, *(u8**)(el + 0x170), i, end, &w, &h, 1.0f);
            w = w * scale;
        }
    }
    UIText_SplitPages(el);
    return 0;
}

// 0x8019F810
// Returns 1 when the transformed point (sum of the matrix at +0xC0..+0xE8) lies in the
// x range [+0x1B0, +0x1D4), z >= +0x1B4 and z < +0x1D8; arg1 == 0 also needs flag bit 0.
s32 UIText_HitTest(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg1 == 0 && !(*(s32*)(arg0 + 0x64) & 1)) {
        return 0;
    }
    f32 lo = *(f32*)(arg0 + 0x1B0);
    f32 hi = *(f32*)(arg0 + 0x1D4);
    if (lo == hi) {
        return 0;
    }
    f32 x = farg0;
    f32 y = farg1;
    f32 w = lbl_805FF95C;
    f32 px = *(f32*)(arg0 + 0xE4) + ((*(f32*)(arg0 + 0xD8) * w) + ((*(f32*)(arg0 + 0xC0) * x) + (*(f32*)(arg0 + 0xCC) * y)));
    f32 pz = *(f32*)(arg0 + 0xE8) + ((*(f32*)(arg0 + 0xDC) * w) + ((*(f32*)(arg0 + 0xC4) * x) + (*(f32*)(arg0 + 0xD0) * y)));
    if (px < lo || px >= hi) {
        return 0;
    }
    f32 lo2 = *(f32*)(arg0 + 0x1B4);
    if (pz < lo2) {
        return 0;
    }
    if (pz >= *(f32*)(arg0 + 0x1D8)) {
        return 0;
    }
    return 1;
}

// 0x8019F978
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* UIText_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}

// 0x8019AD6C
extern "C" s32 UITextureList_GetCount(u8* a3) {
    u8* l = *(u8**)(a3 + 4);
    if (l == 0) return 0;
    return fn_8019555C(l);
}

extern "C" {
// 0x8019EA7C
// Stores p as the current list head and marks every entry whose name string is
// non-empty (entries are 0x14 bytes, name pointer at +0) with -1 at +0xC.
void UIText_SetSubstitutions(u8* p) {
    u8* entry = p;
    gTextSubstitutions = entry;
    while (**(s8**)entry != 0) {
        *(s32*)(entry + 0xC) = -1;
        entry += 0x14;
    }
}
}
