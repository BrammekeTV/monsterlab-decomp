#include "types.h"
#include "revolution.h"
#include <math.h>
#include <string.h>
#include "game/part.h"
#include <stdlib.h>
#include "game/node_ref.h"
#include "game/character.h"
#include "engine/engine.h"
#include "game/script_callbacks.h"
#include "engine/math.h"
#include "game/fp_convert.h"
#include <stdint.h>
#include "game/clip_ring.h"
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFnI)(void*, s32);

typedef void (*VFnF)(void*, f32);

extern "C" {
s32    UISetTexture(u8* el, s32 tex);                           // 0x801A11FC

u8*     StridedArray_GetAt(u8* list, s32 index);                         // 0x8019552C

s32    fn_8019555C(u8* list);                                    // 0x8019555C

void   UIImage_SetAlphaHitTest(u8* element, u32 value);                      // 0x801A1ABC

void   UIWidgetPlayAnimLoop(void* widget, u32 anim, s32 count);   // 0x8019BB1C

void   UIGrid_SetEventValue(u8* el, u32 hash, s32* value);                 // 0x8019C9F4

void   UIGrid_ResetEventValue(u8* el, u32 hash);                            // 0x8019CA2C

void   GameLogDebug(const char* fmt, ...);                                    // 0x8018D1FC (debug log)

void   UILogDebugf(const char* fmt, ...);                                    // 0x8018D2B8 (debug log)

void   UIDebugLog(const char* fmt, ...);                                    // 0x8018D370 (debug log)

s32    UIRenderModule_PushMatrix(void* gx, void* mat, f32 t);                              // 0x80196678

s32    UIRenderModule_PopMatrix(u8* a3);                                                  // 0x80196B10 (leaf)

u8*    UIRenderModule_TopMatrix(u8* obj);                                                 // 0x80196B24

s32    UIElement_Update(u8* arg0, f32 farg0);                                     // 0x8019B6CC (UI element base update)

s32    fn_801A72EC(u8* grid);                                                // 0x801A72EC

extern const char lbl_80383448[];   // 0x80383448 (debug message block)

extern void* gUiRenderModule;          // 0x805FB658 (global render object)
}

typedef void (*VFnInt)(u8* self, s32 arg);

typedef void (*VFnF32)(u8* self, f32 arg);

extern "C" {
void*   ScreenSetsCurrent(void* sets);                          // 0x8018D1E4

void*   ScreenSetFindElement(void* set, u32 hash);              // 0x80198F18

const char* FormatHashString(u32 hash);                              // 0x801EB708 (hash -> name for logs)

BOOL    UIGrid_IsHScrollingImpl(void* obj);                                 // 0x801A6518

BOOL    UIGrid_IsVScrollingImpl(void* obj);                                 // 0x801A655C
}

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern const char gUIStringBlock[];                               // 0x80381868 (string block)

extern "C" {
const char* UITextGetString(void* text);                   // 0x8019F3AC

extern f32 lbl_805FF8A0;                   // 0x805FF8A0 (0.0f)

extern f32 lbl_805FF8A4;                   // 0x805FF8A4 (1.0f)
}

typedef void (*ElemVecFn)(void* el, s32 code, const f32* v);

typedef void (*ElemFloatFn)(void* el, f32 v);

typedef void (*VFnVoid)(u8*);

extern "C" {
void    UIFree(void* p);

extern f32 lbl_805FFA74;   // 0x805FFA74 (float constant, threshold)

void operator_delete(void* p);                                   // 0x801D426C

s32 UIRenderModule_PushColor(u8* arg0, const f32* arg1);                  // 0x80196B4C

s32 UIRenderModule_PopColor(u8* a3);                                     // 0x80196C88

typedef void (*SlotVoidS32)(u8* self, s32 arg);

typedef f32 (*SlotF32S32)(u8* self, s32 arg);

typedef void (*SlotVoidF32)(u8* self, f32 arg);

extern f32 lbl_805FFA0C;  // 0x805FFA0C (0.0)

extern f32 lbl_805FFA24;  // 0x805FFA24 (5.0)

f64   fn_8033F20C(f64 x, f64 y);                                     // 0x8033F20C (pow)

extern f32 lbl_805FFA08;  // 0x805FFA08 (1.0)

typedef void (*GridWidgetFn)(u8* obj, s32 arg);

u32   StringHash(const char* s);                                                 // 0x801EB704

void  UIPlayAnim(void* el, u32 anim);                                            // 0x8019BE40

void  UIElement_UpdateFlagged(u8* p);

extern const char lbl_805F94B0[];           // StringHash key

extern const char  lbl_80383760[];  // debug log string
}

typedef s32 (*Fn_Obj38)(u8* self, s32 zero, f32 a, f32 b); // slot 0x38: (self, 0, x, y)

extern "C" {
extern f32 lbl_805FFA70;
}

extern "C++" void* gUIPadState;    // 0x805FB670 (pad state)

BOOL UIInput_Pressed(void* obj, u32 mask);   // 0x801982A8 (C++ linkage)

BOOL UIInput_Repeated(void* obj, u32 mask);   // 0x801982E4 (C++ linkage)

extern "C" {
static const char kScrollFail[] = "UIGrid : unable to scroll grid to valid item ...\n";

u32 UIGrid_CountValidCols(void* obj);  // 0x801A65A0

u32 UIGrid_CountValidRows(void* obj);  // 0x801A665C

s32 UIGrid_LayoutCellTargets(u8* grid, s32 a);  // 0x801A6B9C

u8* UIGrid_GetCurrentTextImpl(u8* grid);  // 0x801A7250

u8* UIGridItem_FindGroupType(u8* arg0, s32 arg1);  // 0x801A9EFC

s32 UIGrid_CountValidItems(u8* grid);  // 0x801A6714

s32 UIGrid_PlayCellAnim(u8* grid, s32 index, s32 type, u32 anim);  // 0x801A7B14

void UIGrid_PlayCellAnimOnType(u8* grid, s32 type, u32 anim);  // 0x801A7C38

void UIGrid_PlayCellAnimAll(u8* grid, u32 anim);  // 0x801A7B8C

s32 UIGrid_SetHighlightVisible(u8* grid, u32 visible);  // 0x801A7DC0

ScriptValue UIGrid_GetCellPos(u8* grid, s32 index);  // 0x801A7CC4

void UIGrid_SetAlphaHitTest(u8* grid, u32 value);  // 0x801A67C8

s32 UIGrid_UpdateHighlight(u8* arg0);  // 0x801A6880

s32 UIGrid_LayoutCells(u8* obj, s32 force);  // 0x801A6D7C

s32 UIGridItem_Update(u8* arg0, f32 farg0, f32 farg1);  // 0x801A9CE0

s32 UIGridItem_SetStartPos(u8* obj, f32 a, f32 b, f32 c);  // 0x801A9E94

s32 UIGrid_MoveRowForward(u8* arg0);  // 0x801A5608

s32 UIGrid_MoveRowBack(u8* arg0);  // 0x801A5830

s32 UIGrid_MoveColForward(u8* arg0);  // 0x801A5A6C

s32 UIGrid_MoveColBack(u8* arg0);  // 0x801A5C94

s32 UIGrid_ScrollRowForward(u8* grid);  // 0x801A6384

s32 UIGrid_ScrollRowBack(u8* grid);  // 0x801A61F4

s32 UIGrid_ScrollColForward(u8* grid);  // 0x801A6060

s32 UIGrid_ScrollColBack(u8* grid);  // 0x801A5ED0

s32 UIGridItem_SetTargetPos(u8* obj, f32 x, f32 y, f32 z);  // 0x801A9EC8

void UIGridItem_StepToTarget(u8* arg0, f32 farg0);  // 0x801A9F5C

// The following functions operate on the cells owned by a UIGrid.  The grid stores
// its dimensions at +0x13C/+0x140, the current cell at +0x14C/+0x150 and the
// scroll offset at +0x15C/+0x160.
static u8* UIGridCell(u8* grid, s32 index) {
    u8** slot = (u8**)StridedArray_GetAt(*(u8**)(grid + 0x1BC), index);
    return slot != NULL ? *slot : NULL;
}
}

// Virtual-style call: the function pointer at *(*(obj+0x138)+0x20), with obj as this.
static void CallSubObjSlot20(u8* obj, s32 arg) {
    u8* tbl = *(u8**)(obj + 0x138);
    ((void (*)(u8*, s32))(*(void**)(tbl + 0x20)))(obj, arg);
}

static inline f32 absf(f32 v) { return v < 0.0f ? -v : v; }

// Looks up the widget with this hash in the current screen set and checks its type at +0x60.
// Returns the widget, or NULL after logging: no screen set (+0x40), not found (+0x238 with the name),
// or type mismatch (typeMsg with the name).
static u8* UIFindTypedElement(u32 hash, s32 type, const char* typeMsg) {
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
    if (*(s32*)(el + 0x60) != type) {
        UIDebugLog(typeMsg, FormatHashString(hash));
        return NULL;
    }
    return el;
}

// Cell count of a grid: width at +0x13C times height at +0x140.
static s32 UIGridCellCount(u8* el) {
    s32 w = *(s32*)(el + 0x13C);
    s32 h = *(s32*)(el + 0x140);
    return (s32)((u32)w * (u32)h);
}

// Element lookup in the current screen set, logging with the strings at gUIStringBlock.
static u8* FindElement48(u32 hash) {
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

// Returns the grid element for hash, or NULL (logs) if it is not a grid (type 4).
static u8* FindGrid48(u32 hash) {
    u8* el = FindElement48(hash);
    if (el == NULL) return NULL;
    if (*(s32*)(el + 0x60) != 4) {
        UIDebugLog(gUIStringBlock + 0x558, FormatHashString(hash));
        return NULL;
    }
    return el;
}

extern "C" {
// Reads a slot of the object's table at obj+0x138: *(*(obj+0x138) + off).
static inline void* SlotAt(u8* obj, s32 off) {
    return *(void**)(*(u8**)(obj + 0x138) + off);
}
}

// Pad-direction flags polled by the slider and grid: bit 0 = up/left-ish pair, etc.
// Reads the four direction booleans (0x1/0x4000, 0x2/0x8000, 0x4/0x10000, 0x8/0x20000).
// useRelease selects UIInput_Repeated (element flag 0x100) instead of UIInput_Pressed.
static inline void ReadDirs(bool useRelease, s32* d0, s32* d1, s32* d2, s32* d3) {
    if (useRelease) {
        if (UIInput_Repeated(gUIPadState, 1) != 0 || UIInput_Repeated(gUIPadState, 0x4000) != 0) {
            *d0 = 1;
        } else if (UIInput_Repeated(gUIPadState, 2) != 0 || UIInput_Repeated(gUIPadState, 0x8000) != 0) {
            *d1 = 1;
        }
        if (UIInput_Repeated(gUIPadState, 4) != 0 || UIInput_Repeated(gUIPadState, 0x10000) != 0) {
            *d2 = 1;
        } else if (UIInput_Repeated(gUIPadState, 8) != 0 || UIInput_Repeated(gUIPadState, 0x20000) != 0) {
            *d3 = 1;
        }
    } else {
        if (UIInput_Pressed(gUIPadState, 1) != 0 || UIInput_Pressed(gUIPadState, 0x4000) != 0) {
            *d0 = 1;
        } else if (UIInput_Pressed(gUIPadState, 2) != 0 || UIInput_Pressed(gUIPadState, 0x8000) != 0) {
            *d1 = 1;
        }
        if (UIInput_Pressed(gUIPadState, 4) != 0 || UIInput_Pressed(gUIPadState, 0x10000) != 0) {
            *d2 = 1;
        } else if (UIInput_Pressed(gUIPadState, 8) != 0 || UIInput_Pressed(gUIPadState, 0x20000) != 0) {
            *d3 = 1;
        }
    }
}

extern "C" {
// Cell lookup shared by both scroll steps: grid cell list at +0x1BC.
static inline u8* UIGridCellAt(u8* arg0, s32 index) {
    u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), index);
    return slot != NULL ? *slot : NULL;
}
}

extern "C" {
// 0x80193398
// Moves the grid cursor to a flat index (row = idx / cols, col = idx % cols), keeping the
// highlight centred / clamped depending on the scroll flags, and records the previous cell.
void UIGrid_SetCurrentIndex(u32 a0, s32 a1) {
    u8* g = FindGrid48(a0);
    if (g == NULL) return;

    s32 cols = *(s32*)(g + 0x140);
    s32 row = a1 / cols;
    s32 col = a1 % cols;
    s32 c = *(s32*)(g + 0x148) / 2;
    s32 colCur;                 // new value for +0x150
    s32 limC = (s32)UIGrid_CountValidCols(g);
    s32 flags = *(s32*)(g + 0x64);
    if (flags & 0x40000) {
        c = *(s32*)(g + 0x148) / 2;
        colCur = c;
    } else if (flags & 0x10000) {
        colCur = c;
    } else {
        s32 n = *(s32*)(g + 0x148);
        if (n < *(s32*)(g + 0x140)) {
            if (col - c < 0) {
                colCur = col;
                c = col;
            } else if (col + c > limC) {
                if (limC <= n) {
                    colCur = col;
                    c = col;
                } else {
                    c = n - 1;
                    colCur = c;
                }
            } else {
                colCur = c;
            }
        } else {
            c = 0;
            colCur = col;
        }
    }

    s32 r = *(s32*)(g + 0x144) / 2;
    s32 rowCur;                 // new value for +0x14C
    s32 limR = (s32)UIGrid_CountValidRows(g);
    flags = *(s32*)(g + 0x64);
    if (flags & 0x200000) {
        r = *(s32*)(g + 0x144) / 2;
        rowCur = r;
    } else if (flags & 0x80000) {
        rowCur = r;
    } else {
        s32 n = *(s32*)(g + 0x144);
        if (n < *(s32*)(g + 0x13C)) {
            if (row - r < 0) {
                rowCur = row;
                r = row;
            } else if (row + r > limR) {
                if (limR <= n) {
                    rowCur = row;
                    r = row;
                } else {
                    r = n - 1;
                    rowCur = r;
                }
            } else {
                rowCur = r;
            }
        } else {
            r = 0;
            rowCur = row;
        }
    }

    if ((flags & 0x50000) || *(s32*)(g + 0x148) < *(s32*)(g + 0x140)) {
        s32 v = col - c;
        *(s32*)(g + 0x160) = v;
        if (v < 0) *(s32*)(g + 0x160) = v + *(s32*)(g + 0x140);
    }
    if ((*(s32*)(g + 0x64) & 0x280000) || *(s32*)(g + 0x144) < *(s32*)(g + 0x13C)) {
        s32 v = row - r;
        *(s32*)(g + 0x15C) = v;
        if (v < 0) *(s32*)(g + 0x15C) = v + *(s32*)(g + 0x13C);
    }
    *(s32*)(g + 0x154) = *(s32*)(g + 0x14C);
    *(s32*)(g + 0x14C) = rowCur;
    *(s32*)(g + 0x158) = *(s32*)(g + 0x150);
    *(s32*)(g + 0x150) = colCur;
    *(u8*)(g + 0x17C) = 0;
    if (*(s32*)(g + 0x64) & 0x800000) *(f32*)(g + 0x174) = lbl_805FF8A4;
    UIGrid_LayoutCellTargets(g, 1);
    (*(ElemFloatFn*)(*(u8**)(g + 0x138) + 0x18))(g, lbl_805FF8A0);
}

// 0x80193688
// Current grid cell as a flat index (row * cols + col), with the scroll offsets applied.
s32 UIGrid_GetCurrentIndex_ToScript(u32 a0) {
    u8* g = FindGrid48(a0);
    if (g == NULL) return 0;
    s32 rows = *(s32*)(g + 0x13C);
    s32 row = *(s32*)(g + 0x14C) + *(s32*)(g + 0x15C);
    s32 col = *(s32*)(g + 0x150) + *(s32*)(g + 0x160);
    if (row >= rows) row -= rows;
    s32 cols = *(s32*)(g + 0x140);
    if (col >= cols) col -= cols;
    return col + row * cols;
}

// 0x8019378C
// Previous grid cell as a flat index; -1 when the grid has no previous cell (byte +0x16C == 0).
s32 UIGrid_GetPreviousIndex_ToScript(u32 a0) {
    u8* g = FindGrid48(a0);
    if (g == NULL) return 0;
    if (*(u8*)(g + 0x16C) == 0) return -1;
    s32 rows = *(s32*)(g + 0x13C);
    s32 row = *(s32*)(g + 0x154) + *(s32*)(g + 0x15C);
    s32 col = *(s32*)(g + 0x158) + *(s32*)(g + 0x160);
    if (row >= rows) row -= rows;
    s32 cols = *(s32*)(g + 0x140);
    if (col >= cols) col -= cols;
    return col + row * cols;
}

// 0x801938A4
// Text of the grid current cell, or 0 when empty / unavailable. (Registered with an int
// return type; the value is really a string pointer.)
s32 UIGrid_GetCurrentText(u32 a0) {
    u8* g = FindGrid48(a0);
    if (g == NULL) return 0;
    u8* cur = UIGrid_GetCurrentTextImpl(g);
    if (cur == NULL) {
        UIDebugLog(gUIStringBlock + 0x580);
        return 0;
    }
    u8* cell = UIGridItem_FindGroupType(cur, 1);
    if (cell == NULL) {
        UIDebugLog(gUIStringBlock + 0x5A8);
        return 0;
    }
    if (*UITextGetString(cell) == 0) return 0;
    return (s32)(intptr_t)UITextGetString(cell);
}

// 0x801939D0
// Grid cell count (width * height). Grid type 4 only, 0 on a miss.
s32 UIGrid_GetSize(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return UIGridCellCount(el);
}

// 0x80193AA0
u32 UIGrid_IsHScrolling(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return (u32)UIGrid_IsHScrollingImpl(el);
}

// 0x80193B68
u32 UIGrid_IsVScrolling(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return (u32)UIGrid_IsVScrollingImpl(el);
}

// 0x80193C30
s32 UIGrid_GetNumValidCols(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return (s32)UIGrid_CountValidCols(el);
}

// 0x80193CF8
s32 UIGrid_GetNumValidRows(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return (s32)UIGrid_CountValidRows(el);
}

// 0x80193DC0
s32 UIGrid_GetNumValidItems(u32 a0) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return UIGrid_CountValidItems(el);
}

// 0x801942E0
void UIGrid_PlayUIAnim(u32 a0, s32 a1, s32 a2, u32 a3) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el != NULL) {
        UIGrid_PlayCellAnim(el, a1, a2, a3);
    }
}

// 0x801943B4
void UIGrid_PlayUIAnimOnType(u32 a0, s32 a1, u32 a2) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el != NULL) {
        UIGrid_PlayCellAnimOnType(el, a1, a2);
    }
}

// 0x80194490
void UIGrid_PlayUIAnimAll(u32 a0, u32 a1) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el != NULL) {
        UIGrid_PlayCellAnimAll(el, a1);
    }
}

// 0x8019455C
void UIGrid_SetHighlightVisibleFlag(u32 a0, u32 a1) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el != NULL) {
        UIGrid_SetHighlightVisible(el, a1);
    }
}

// 0x80194628
// Sets the grid highlight colour (RGBA floats at +0x13C..+0x148 of the highlight object).
void UIGrid_SetHighlightColor(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4) {
    u8* g = FindGrid48(a0);
    if (g == NULL) return;
    u8* h = *(u8**)(g + 0x1B4);     // fn_801A7DB8(g): leaf returning the word at +0x1B4
    if (h == NULL) {
        UILogDebugf(gUIStringBlock + 0x5DC);
        return;
    }
    f32 v[8] = {a1, a2, a3, a4, a1, a2, a3, a4};
    *(f32*)(h + 0x13C) = a1;
    *(f32*)(h + 0x140) = a2;
    *(f32*)(h + 0x144) = a3;
    *(f32*)(h + 0x148) = a4;
    (*(ElemVecFn*)(*(u8**)(h + 0x138) + 0x2c))(h, 0x20, v);
}

// 0x801947A0
ScriptValue UIGrid_GetElementPos(u32 a0, s32 a1) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el == NULL) {
        return 0;
    }
    return UIGrid_GetCellPos(el, a1);
}

// 0x80194878
void UIGrid_SetIgnoreAlphaPixels(u32 a0, u32 a1) {
    u8* el = UIFindTypedElement(a0, 4, gUIStringBlock + 0x558);
    if (el != NULL) {
        UIGrid_SetAlphaHitTest(el, a1);
    }
}

// 0x801A4798
// Runs the virtual update (slot 0x14) on every element of the grid at +0x1BC, then frees the grid.
s32 UIGrid_Destroy(u8* arg0) {
    s32 n = *(s32*)(arg0 + 0x140) * *(s32*)(arg0 + 0x13C);
    for (s32 i = 0; i < n; i++) {
        u8* elem = (u8*)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        u8* obj = *(u8**)elem;
        if (obj != NULL) {
            (*(VFnVoid*)(*(u8**)(obj + 0x138) + 0x14))(obj);
        }
    }
    UIFree(arg0);
    return 0;
}

// 0x801A4994
// Per-frame update of a UI grid: pushes the flag-driven show/hide calls, composes the element
// transform with the render object's top matrix, drives the 0..1 fade timer (cosine ease) and
// updates every cell. Returns 0, -1 on a bad cell count, -2 when the cell list is empty.
s32 UIGrid_Update(u8* arg0, f32 dt) {
    f32 fade = -1.0f;
    s32 firstFrame = 0;
    u8* cells = *(u8**)(arg0 + 0x1BC);
    if (cells == NULL || fn_8019555C(cells) < 1) {
        UILogDebugf(lbl_80383448 + 0x98);
        return -2;
    }
    if ((*(s32*)(arg0 + 0x64) & 1) == 0) {
        u8* sub = *(u8**)(arg0 + 0x1B4);
        if (sub != NULL) {
            *(f32*)(sub + 0x80) = *(f32*)(sub + 0x14C);
            *(f32*)(sub + 0x84) = *(f32*)(sub + 0x150);
            *(f32*)(sub + 0x88) = *(f32*)(sub + 0x154);
            *(f32*)(sub + 0x8C) = *(f32*)(sub + 0x158);
            sub = *(u8**)(arg0 + 0x1B4);
            (*(VFnInt*)(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x20);
        }
    }
    if (*(s32*)(arg0 + 0x64) & 0x40000) {
        (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x10000);
        if (*(s32*)(arg0 + 0x148) % 2 != 1) {
            UIDebugLog(lbl_80383448 + 0xC8);
            return -1;
        }
    }
    if (*(s32*)(arg0 + 0x64) & 0x200000) {
        (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x80000);
        if (*(s32*)(arg0 + 0x144) % 2 != 1) {
            UIDebugLog(lbl_80383448 + 0x104);
            return -1;
        }
    }
    if (*(u8*)(arg0 + 0x17C) == 0) {
        fn_801A72EC(arg0);
        if (*(s32*)(arg0 + 0x64) & 0x40000) *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x148) / 2;
        if (*(s32*)(arg0 + 0x64) & 0x200000) *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x144) / 2;
        UIGrid_LayoutCells(arg0, 1);
        (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x18);
    }
    UIElement_Update(arg0, dt);
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        // Local matrix (+0xF0, 12 floats) composed with the render object's top matrix into +0x1C0.
        u8* a = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
        if (a != NULL) {
            f32 a0 = *(f32*)(a + 0x0), a1 = *(f32*)(a + 0x4), a2 = *(f32*)(a + 0x8), a3 = *(f32*)(a + 0xC);
            f32 a4 = *(f32*)(a + 0x10), a5 = *(f32*)(a + 0x14), a6 = *(f32*)(a + 0x18), a7 = *(f32*)(a + 0x1C);
            f32 a8 = *(f32*)(a + 0x20), a9 = *(f32*)(a + 0x24), a10 = *(f32*)(a + 0x28), a11 = *(f32*)(a + 0x2C);
            f32 b0 = *(f32*)(arg0 + 0xF0), b1 = *(f32*)(arg0 + 0xF4), b2 = *(f32*)(arg0 + 0xF8);
            f32 b3 = *(f32*)(arg0 + 0xFC), b4 = *(f32*)(arg0 + 0x100), b5 = *(f32*)(arg0 + 0x104);
            f32 b6 = *(f32*)(arg0 + 0x108), b7 = *(f32*)(arg0 + 0x10C), b8 = *(f32*)(arg0 + 0x110);
            f32 b9 = *(f32*)(arg0 + 0x114), b10 = *(f32*)(arg0 + 0x118), b11 = *(f32*)(arg0 + 0x11C);
            *(f32*)(arg0 + 0x1C0) = (a6 * b2) + ((a0 * b0) + (a3 * b1));
            *(f32*)(arg0 + 0x1C4) = (a7 * b2) + ((a1 * b0) + (a4 * b1));
            *(f32*)(arg0 + 0x1C8) = (a8 * b2) + ((a2 * b0) + (a5 * b1));
            *(f32*)(arg0 + 0x1CC) = (a6 * b5) + ((a0 * b3) + (a3 * b4));
            *(f32*)(arg0 + 0x1D0) = (a7 * b5) + ((a1 * b3) + (a4 * b4));
            *(f32*)(arg0 + 0x1D4) = (a8 * b5) + ((a2 * b3) + (a5 * b4));
            *(f32*)(arg0 + 0x1D8) = (a6 * b8) + ((a0 * b6) + (a3 * b7));
            *(f32*)(arg0 + 0x1DC) = (a7 * b8) + ((a1 * b6) + (a4 * b7));
            *(f32*)(arg0 + 0x1E0) = (a8 * b8) + ((a2 * b6) + (a5 * b7));
            *(f32*)(arg0 + 0x1E4) = a9 + ((a6 * b11) + ((a0 * b9) + (a3 * b10)));
            *(f32*)(arg0 + 0x1E8) = a10 + ((a7 * b11) + ((a1 * b9) + (a4 * b10)));
            *(f32*)(arg0 + 0x1EC) = a11 + ((a8 * b11) + ((a2 * b9) + (a5 * b10)));
        } else {
            for (s32 k = 0; k < 12; k++) *(f32*)(arg0 + 0x1C0 + k * 4) = *(f32*)(arg0 + 0xF0 + k * 4);
        }
        *(f32*)(arg0 + 0x5C) = *(f32*)(arg0 + 0x1EC);
        (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
        (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
    }
    if (*(s32*)(arg0 + 0x64) & 0x20) (*(VFnInt*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x20);
    UIGrid_LayoutCells(arg0, 0);
    u8* sub = *(u8**)(arg0 + 0x1B4);
    if (sub != NULL) {
        *(f32*)(sub + 0x80) = *(f32*)(sub + 0x13C);
        *(f32*)(sub + 0x84) = *(f32*)(sub + 0x140);
        *(f32*)(sub + 0x88) = *(f32*)(sub + 0x144);
        *(f32*)(sub + 0x8C) = *(f32*)(sub + 0x148);
        sub = *(u8**)(arg0 + 0x1B4);
        (*(VFnInt*)(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x20);
        UIGrid_UpdateHighlight(arg0);
    }
    UIRenderModule_PushMatrix(gUiRenderModule, arg0 + 0xF0, 0.0f);   // the original passes a leftover f1 (unused by the callee)

    // Fade timer: runs while >= 0 (-1 = idle), cosine ease from 1 to 0.
    f32 timer = *(f32*)(arg0 + 0x174);
    if (timer >= 0.0f) {
        if (timer == 0.0f) firstFrame = 1;
        f32 t = *(f32*)(arg0 + 0x174) + (dt / *(f32*)(arg0 + 0x170));
        *(f32*)(arg0 + 0x174) = t;
        if (t > 1.0f) {
            t = 1.0f;
            *(u8*)(arg0 + 0x17B) = 0;
            *(f32*)(arg0 + 0x174) = -1.0f;
            *(u8*)(arg0 + 0x17A) = 0;
            *(u8*)(arg0 + 0x179) = 0;
            *(u8*)(arg0 + 0x178) = 0;
        }
        f32 c = cosf(1.5707964f * (0.011111111f * (180.0f * t)));
        fade = 1.0f - (0.5f * (1.0f + c));
        GameLogDebug(lbl_80383448 + 0x140, (f64)fade);
    }
    s32 count = *(s32*)(arg0 + 0x13C) * *(s32*)(arg0 + 0x140);
    for (s32 i = 0; i < count; i++) {
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        u8* cell = slot != NULL ? *slot : NULL;
        if (cell != NULL) {
            if (firstFrame != 0) UIGridItem_SetStartPos(cell, *(f32*)(cell + 0x68), *(f32*)(cell + 0x6C), *(f32*)(cell + 0x70));
            UIGridItem_Update(cell, dt, fade);
        }
    }
    if (count > 0) {
        u8* s = *(u8**)(arg0 + 0x1B4);
        if (s != NULL) (*(VFnF32*)(*(u8**)(s + 0x138) + 0x18))(s, dt);
    }
    UIRenderModule_PopMatrix((u8*)gUiRenderModule);
    return 0;
}

// 0x801A5124
// Forwards arg1 to the sub-object call (slot 0x20 of the table at +0x138) of every entry of the
// list at +0x1BC (count = +0x13C * +0x140), then of the object at +0x1B4 when its flag 2 is set.
s32 UIGrid_CollectChildren(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0x13C) * *(s32*)(arg0 + 0x140);
    s32 i;

    for (i = 0; i < count; i++) {
        u8** ent = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        u8* obj = (ent != 0) ? *ent : 0;
        if (obj != 0) {
            CallSubObjSlot20(obj, arg1);
        }
    }
    if (count > 0) {
        u8* o = *(u8**)(arg0 + 0x1B4);
        if (o != 0 && (*(s32*)(o + 0x64) & 2)) {
            CallSubObjSlot20(o, arg1);
        }
    }
    return 0;
}

// 0x801A52A0
// UIGrid input: polls pad directions and scrolls the grid, redraws it, and plays the matching
// animations on the grid and on the cell at the (wrapped) cursor when the accept bit (0x40) is down.
// Does nothing when the value at +0x174 is >= 0.0.
s32 UIGrid_HandleInput(u8* arg0) {
    s32 var_r31 = 0;
    s32 var_r30 = 0;
    s32 var_r29 = 0;
    s32 var_r28 = 0;
    if (*(f32*)(arg0 + 0x174) >= lbl_805FFA0C) {
        return 0;
    }
    ReadDirs((*(s32*)(arg0 + 0x64) & 0x100) != 0, &var_r31, &var_r30, &var_r29, &var_r28);
    if (var_r31 != 0) {
        UIGrid_MoveRowBack(arg0);
    } else if (var_r30 != 0) {
        UIGrid_MoveRowForward(arg0);
    }
    if (var_r29 != 0) {
        UIGrid_MoveColBack(arg0);
    } else if (var_r28 != 0) {
        UIGrid_MoveColForward(arg0);
    }
    if (var_r31 != 0 || var_r30 != 0 || var_r29 != 0 || var_r28 != 0) {
        fn_801A72EC(arg0);
    }
    if (UIInput_Pressed(gUIPadState, 0x40) != 0) {
        s32 row = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 col = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (row < 0) {
            row += *(s32*)(arg0 + 0x13C);
        } else if (row >= *(s32*)(arg0 + 0x13C)) {
            row -= *(s32*)(arg0 + 0x13C);
        }
        if (col < 0) {
            col += *(s32*)(arg0 + 0x140);
        } else if (col >= *(s32*)(arg0 + 0x140)) {
            col -= *(s32*)(arg0 + 0x140);
        }
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), col + row * *(s32*)(arg0 + 0x140));
        u8* cell = (slot != NULL) ? *slot : NULL;
        if (cell != NULL) {
            UIPlayAnim(cell, 0x43D82AB2U);  // "accept"
        }
    }
    if (var_r31 != 0) {
        UIPlayAnim(arg0, 0x69255BDAU);
    } else if (var_r30 != 0) {
        UIPlayAnim(arg0, 0x82091142U);  // "yDEc"
    }
    if (var_r29 != 0) {
        UIPlayAnim(arg0, 0x3AB57627U);  // "xDEc"
    } else if (var_r28 != 0) {
        UIPlayAnim(arg0, 0xD1993CBFU);  // "XINC"
    }
    return 0;
}

// 0x801A5608
s32 UIGrid_MoveRowForward(u8* arg0) {
    s32 var_r30 = 0;
    *(s32*)(arg0 + 0x154) = *(s32*)(arg0 + 0x14C);
    *(s32*)(arg0 + 0x158) = *(s32*)(arg0 + 0x150);
    if (*(s32*)(arg0 + 0x64) & 0x40000) {
        if (UIGrid_ScrollRowForward(arg0) == 0) {
            UILogDebugf("UIGrid : unable to scroll grid to valid item ...\n");
            return -1;
        }
        return 0;
    }
    for (;;) {
        var_r30 += 1;
        s32 temp_r4 = *(s32*)(arg0 + 0x144);
        s32 temp_r0 = *(s32*)(arg0 + 0x14C) + 1;
        *(s32*)(arg0 + 0x14C) = temp_r0;
        if (temp_r0 >= temp_r4) {
            *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
            if ((*(s32*)(arg0 + 0x64) & 0x80000) || (temp_r4 < *(s32*)(arg0 + 0x13C))) {
                if (UIGrid_ScrollRowForward(arg0) == 0) {
                    u8* b = *(u8**)(arg0 + 0x1B4);
                    if (b != NULL && !(*(s32*)(b + 0x64) & 0x100000)) {
                        *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
                    } else {
                        *(s32*)(arg0 + 0x14C) = 0;
                        if ((s32)UIGrid_CountValidRows(arg0) > *(s32*)(arg0 + 0x144)) {
                            *(s32*)(arg0 + 0x15C) = -1;
                            UIGrid_ScrollRowForward(arg0);
                        }
                    }
                }
            } else {
                u8* b = *(u8**)(arg0 + 0x1B4);
                if (b != NULL && (*(s32*)(b + 0x64) & 0x100000)) {
                    *(s32*)(arg0 + 0x14C) = 0;
                } else if (*(s32*)(arg0 + 0x14C) == *(s32*)(arg0 + 0x154)) {
                    return 0;
                }
            }
        }

        s32 r4 = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 r5 = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (r4 < 0) {
            r4 += *(s32*)(arg0 + 0x13C);
        } else if (r4 >= *(s32*)(arg0 + 0x13C)) {
            r4 -= *(s32*)(arg0 + 0x13C);
        }
        if (r5 < 0) {
            r5 += *(s32*)(arg0 + 0x140);
        } else if (r5 >= *(s32*)(arg0 + 0x140)) {
            r5 -= *(s32*)(arg0 + 0x140);
        }
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), r5 + r4 * *(s32*)(arg0 + 0x140));
        u8* elem = (slot != NULL) ? *slot : NULL;
        s32 var_r27 = 0;
        if (elem != NULL) {
            var_r27 = *(s32*)(elem + 0x64) & 1;
        }
        s32 var_r0 = 0;
        if (elem != NULL && var_r27 != 0) {
            var_r0 = 1;
        }
        if (var_r0 != 0 || var_r30 > *(s32*)(arg0 + 0x13C)) {
            if (var_r30 > *(s32*)(arg0 + 0x13C)) {
                *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
            }
            break;
        }
    }
    return 0;
}

// 0x801A5830
// UIGrid: step the cursor row backwards (+0x14C) until an enabled cell (flag 1 in +0x64) is
// found, wrapping or scrolling as the grid flags allow. Returns -1 if it cannot scroll at all.
s32 UIGrid_MoveRowBack(u8* arg0) {
    s32 count = 0;
    *(s32*)(arg0 + 0x154) = *(s32*)(arg0 + 0x14C);
    *(s32*)(arg0 + 0x158) = *(s32*)(arg0 + 0x150);
    if (*(s32*)(arg0 + 0x64) & 0x40000) {
        if (UIGrid_ScrollRowBack(arg0) == 0) {
            UILogDebugf(kScrollFail);
            return -1;
        }
        return 0;
    }
    for (;;) {
        count += 1;
        s32 row = *(s32*)(arg0 + 0x14C) - 1;
        *(s32*)(arg0 + 0x14C) = row;
        if (row < 0) {
            *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
            if ((*(s32*)(arg0 + 0x64) & 0x80000) || *(s32*)(arg0 + 0x144) < *(s32*)(arg0 + 0x13C)) {
                if (UIGrid_ScrollRowBack(arg0) == 0) {
                    u8* b = *(u8**)(arg0 + 0x1B4);
                    if (b != NULL && !(*(s32*)(b + 0x64) & 0x100000)) {
                        *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
                    } else {
                        *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x144) - 1;
                        s32 r4 = *(s32*)(arg0 + 0x144);
                        if ((s32)UIGrid_CountValidRows(arg0) > r4) {
                            *(s32*)(arg0 + 0x15C) = (*(s32*)(arg0 + 0x13C) - r4) + 1;
                            UIGrid_ScrollRowBack(arg0);
                        }
                    }
                }
            } else {
                u8* b = *(u8**)(arg0 + 0x1B4);
                if (b != NULL && (*(s32*)(b + 0x64) & 0x100000)) {
                    *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x13C) - 1;
                } else if (*(s32*)(arg0 + 0x14C) == *(s32*)(arg0 + 0x154)) {
                    return 0;
                }
            }
        }

        s32 r4 = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 r5 = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (r4 < 0) {
            r4 += *(s32*)(arg0 + 0x13C);
        } else if (r4 >= *(s32*)(arg0 + 0x13C)) {
            r4 -= *(s32*)(arg0 + 0x13C);
        }
        if (r5 < 0) {
            r5 += *(s32*)(arg0 + 0x140);
        } else if (r5 >= *(s32*)(arg0 + 0x140)) {
            r5 -= *(s32*)(arg0 + 0x140);
        }
        u8* elem = UIGridCellAt(arg0, r5 + r4 * *(s32*)(arg0 + 0x140));
        s32 enabled = 0;
        if (elem != NULL) {
            enabled = *(s32*)(elem + 0x64) & 1;
        }
        s32 found = 0;
        if (elem != NULL && enabled != 0) {
            found = 1;
        }
        if (found != 0 || count > *(s32*)(arg0 + 0x13C)) {
            if (count > *(s32*)(arg0 + 0x13C)) {
                *(s32*)(arg0 + 0x14C) = *(s32*)(arg0 + 0x154);
            }
            break;
        }
    }
    return 0;
}

// 0x801A5A6C
s32 UIGrid_MoveColForward(u8* arg0) {
    s32 var_r30 = 0;
    *(s32*)(arg0 + 0x158) = *(s32*)(arg0 + 0x150);
    *(s32*)(arg0 + 0x154) = *(s32*)(arg0 + 0x14C);
    if (*(s32*)(arg0 + 0x64) & 0x40000) {
        if (UIGrid_ScrollColForward(arg0) == 0) {
            UILogDebugf("UIGrid : unable to scroll grid to valid item ...\n");
            return -1;
        }
        return 0;
    }
    for (;;) {
        var_r30 += 1;
        s32 temp_r4 = *(s32*)(arg0 + 0x148);
        s32 temp_r0 = *(s32*)(arg0 + 0x150) + 1;
        *(s32*)(arg0 + 0x150) = temp_r0;
        if (temp_r0 >= temp_r4) {
            *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
            if ((*(s32*)(arg0 + 0x64) & 0x10000) || (temp_r4 < *(s32*)(arg0 + 0x140))) {
                if (UIGrid_ScrollColForward(arg0) == 0) {
                    u8* b = *(u8**)(arg0 + 0x1B4);
                    if (b != NULL && !(*(s32*)(b + 0x64) & 0x20000)) {
                        *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
                    } else {
                        *(s32*)(arg0 + 0x150) = 0;
                        if ((s32)UIGrid_CountValidCols(arg0) > *(s32*)(arg0 + 0x148)) {
                            *(s32*)(arg0 + 0x160) = -1;
                            UIGrid_ScrollColForward(arg0);
                        }
                    }
                }
            } else {
                u8* b = *(u8**)(arg0 + 0x1B4);
                if (b != NULL && (*(s32*)(b + 0x64) & 0x20000)) {
                    *(s32*)(arg0 + 0x150) = 0;
                } else if (*(s32*)(arg0 + 0x150) == *(s32*)(arg0 + 0x158)) {
                    return 0;
                }
            }
        }

        s32 r4 = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 r5 = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (r4 < 0) {
            r4 += *(s32*)(arg0 + 0x13C);
        } else if (r4 >= *(s32*)(arg0 + 0x13C)) {
            r4 -= *(s32*)(arg0 + 0x13C);
        }
        if (r5 < 0) {
            r5 += *(s32*)(arg0 + 0x140);
        } else if (r5 >= *(s32*)(arg0 + 0x140)) {
            r5 -= *(s32*)(arg0 + 0x140);
        }
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), r5 + r4 * *(s32*)(arg0 + 0x140));
        u8* elem = (slot != NULL) ? *slot : NULL;
        s32 var_r27 = 0;
        if (elem != NULL) {
            var_r27 = *(s32*)(elem + 0x64) & 1;
        }
        s32 var_r0 = 0;
        if (elem != NULL && var_r27 != 0) {
            var_r0 = 1;
        }
        if (var_r0 != 0 || var_r30 > *(s32*)(arg0 + 0x140)) {
            if (var_r30 > *(s32*)(arg0 + 0x140)) {
                *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
            }
            break;
        }
    }
    return 0;
}

// 0x801A5C94
// Same as UIGrid_MoveRowBack for the column axis (+0x150, size +0x140, flags 0x10000/0x20000).
s32 UIGrid_MoveColBack(u8* arg0) {
    s32 count = 0;
    *(s32*)(arg0 + 0x158) = *(s32*)(arg0 + 0x150);
    *(s32*)(arg0 + 0x154) = *(s32*)(arg0 + 0x14C);
    if (*(s32*)(arg0 + 0x64) & 0x40000) {
        if (UIGrid_ScrollColBack(arg0) == 0) {
            UILogDebugf(kScrollFail);
            return -1;
        }
        return 0;
    }
    for (;;) {
        count += 1;
        s32 col = *(s32*)(arg0 + 0x150) - 1;
        *(s32*)(arg0 + 0x150) = col;
        if (col < 0) {
            *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
            if ((*(s32*)(arg0 + 0x64) & 0x10000) || *(s32*)(arg0 + 0x148) < *(s32*)(arg0 + 0x140)) {
                if (UIGrid_ScrollColBack(arg0) == 0) {
                    u8* b = *(u8**)(arg0 + 0x1B4);
                    if (b != NULL && !(*(s32*)(b + 0x64) & 0x20000)) {
                        *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
                    } else {
                        *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x148) - 1;
                        s32 r4 = *(s32*)(arg0 + 0x148);
                        if ((s32)UIGrid_CountValidCols(arg0) > r4) {
                            *(s32*)(arg0 + 0x160) = (*(s32*)(arg0 + 0x140) - r4) + 1;
                            UIGrid_ScrollColBack(arg0);
                        }
                    }
                }
            } else {
                u8* b = *(u8**)(arg0 + 0x1B4);
                if (b != NULL && (*(s32*)(b + 0x64) & 0x20000)) {
                    *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x140) - 1;
                } else if (*(s32*)(arg0 + 0x150) == *(s32*)(arg0 + 0x158)) {
                    return 0;
                }
            }
        }

        s32 r4 = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 r5 = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (r4 < 0) {
            r4 += *(s32*)(arg0 + 0x13C);
        } else if (r4 >= *(s32*)(arg0 + 0x13C)) {
            r4 -= *(s32*)(arg0 + 0x13C);
        }
        if (r5 < 0) {
            r5 += *(s32*)(arg0 + 0x140);
        } else if (r5 >= *(s32*)(arg0 + 0x140)) {
            r5 -= *(s32*)(arg0 + 0x140);
        }
        u8* elem = UIGridCellAt(arg0, r5 + r4 * *(s32*)(arg0 + 0x140));
        s32 enabled = 0;
        if (elem != NULL) {
            enabled = *(s32*)(elem + 0x64) & 1;
        }
        s32 found = 0;
        if (elem != NULL && enabled != 0) {
            found = 1;
        }
        if (found != 0 || count > *(s32*)(arg0 + 0x140)) {
            if (count > *(s32*)(arg0 + 0x140)) {
                *(s32*)(arg0 + 0x150) = *(s32*)(arg0 + 0x158);
            }
            break;
        }
    }
    return 0;
}

// 0x801A5ED0
s32 UIGrid_ScrollColBack(u8* grid) {
    s32 saved = *(s32*)(grid + 0x160);
    for (s32 tries = 0;; tries++) {
        s32 offset = *(s32*)(grid + 0x160) - 1;
        *(s32*)(grid + 0x160) = offset;
        if (offset + *(s32*)(grid + 0x150) < 0 && !(*(u32*)(grid + 0x64) & 0x10000)) {
            *(s32*)(grid + 0x160) = saved;
            return 0;
        }
        if (offset < 0) {
            *(s32*)(grid + 0x160) += *(s32*)(grid + 0x140);
        }
        s32 height = *(s32*)(grid + 0x140);
        if (tries >= height) {
            *(s32*)(grid + 0x160) = saved;
            return 0;
        }
        s32 row = *(s32*)(grid + 0x14C) + *(s32*)(grid + 0x15C);
        s32 col = *(s32*)(grid + 0x150) + *(s32*)(grid + 0x160);
        s32 width = *(s32*)(grid + 0x13C);
        if (row < 0) row += width;
        else if (row >= width) row -= width;
        if (col < 0) col += height;
        else if (col >= height) col -= height;
        u8* cell = UIGridCell(grid, col + row * height);
        if (cell != NULL && (*(u32*)(cell + 0x64) & 1)) {
            (*(VFnI*)(*(u8**)(grid + 0x138) + 0x2C))(grid, 0x10);
            if (*(u32*)(grid + 0x64) & 0x800000) {
                *(u8*)(grid + 0x178) = 1;
                *(f32*)(grid + 0x174) = 0.0f;
            }
            return 1;
        }
    }
}

// 0x801A6060
s32 UIGrid_ScrollColForward(u8* grid) {
    s32 saved = *(s32*)(grid + 0x160);
    for (s32 tries = 0;; tries++) {
        s32 offset = *(s32*)(grid + 0x160) + 1;
        s32 height = *(s32*)(grid + 0x140);
        *(s32*)(grid + 0x160) = offset;
        if (offset + *(s32*)(grid + 0x150) >= height && !(*(u32*)(grid + 0x64) & 0x10000)) {
            *(s32*)(grid + 0x160) = saved;
            return 0;
        }
        if (offset >= height) *(s32*)(grid + 0x160) -= height;
        if (tries >= height) {
            *(s32*)(grid + 0x160) = saved;
            return 0;
        }
        s32 row = *(s32*)(grid + 0x14C) + *(s32*)(grid + 0x15C);
        s32 col = *(s32*)(grid + 0x150) + *(s32*)(grid + 0x160);
        s32 width = *(s32*)(grid + 0x13C);
        if (row < 0) row += width;
        else if (row >= width) row -= width;
        if (col < 0) col += height;
        else if (col >= height) col -= height;
        u8* cell = UIGridCell(grid, col + row * height);
        if (cell != NULL && (*(u32*)(cell + 0x64) & 1)) {
            (*(VFnI*)(*(u8**)(grid + 0x138) + 0x2C))(grid, 0x10);
            if (*(u32*)(grid + 0x64) & 0x800000) {
                *(u8*)(grid + 0x179) = 1;
                *(f32*)(grid + 0x174) = 0.0f;
            }
            return 1;
        }
    }
}

// 0x801A61F4
s32 UIGrid_ScrollRowBack(u8* grid) {
    s32 saved = *(s32*)(grid + 0x15C);
    for (s32 tries = 0;; tries++) {
        s32 offset = *(s32*)(grid + 0x15C) - 1;
        *(s32*)(grid + 0x15C) = offset;
        s32 width = *(s32*)(grid + 0x13C);
        if (offset + *(s32*)(grid + 0x14C) < 0 && !(*(u32*)(grid + 0x64) & 0x80000)) {
            *(s32*)(grid + 0x15C) = saved;
            return 0;
        }
        if (offset < 0) *(s32*)(grid + 0x15C) += width;
        if (tries >= width) {
            *(s32*)(grid + 0x15C) = saved;
            return 0;
        }
        s32 row = *(s32*)(grid + 0x14C) + *(s32*)(grid + 0x15C);
        s32 col = *(s32*)(grid + 0x150) + *(s32*)(grid + 0x160);
        s32 height = *(s32*)(grid + 0x140);
        if (row < 0) row += width;
        else if (row >= width) row -= width;
        if (col < 0) col += height;
        else if (col >= height) col -= height;
        u8* cell = UIGridCell(grid, col + row * height);
        if (cell != NULL && (*(u32*)(cell + 0x64) & 1)) {
            (*(VFnI*)(*(u8**)(grid + 0x138) + 0x2C))(grid, 0x10);
            if (*(u32*)(grid + 0x64) & 0x800000) {
                *(u8*)(grid + 0x17A) = 1;
                *(f32*)(grid + 0x174) = 0.0f;
            }
            return 1;
        }
    }
}

// 0x801A6384
s32 UIGrid_ScrollRowForward(u8* grid) {
    s32 saved = *(s32*)(grid + 0x15C);
    for (s32 tries = 0;; tries++) {
        s32 offset = *(s32*)(grid + 0x15C) + 1;
        s32 width = *(s32*)(grid + 0x13C);
        *(s32*)(grid + 0x15C) = offset;
        if (offset + *(s32*)(grid + 0x14C) >= width && !(*(u32*)(grid + 0x64) & 0x80000)) {
            *(s32*)(grid + 0x15C) = saved;
            return 0;
        }
        if (offset >= width) *(s32*)(grid + 0x15C) -= width;
        if (tries >= width) {
            *(s32*)(grid + 0x15C) = saved;
            return 0;
        }
        s32 row = *(s32*)(grid + 0x14C) + *(s32*)(grid + 0x15C);
        s32 col = *(s32*)(grid + 0x150) + *(s32*)(grid + 0x160);
        s32 height = *(s32*)(grid + 0x140);
        if (row < 0) row += width;
        else if (row >= width) row -= width;
        if (col < 0) col += height;
        else if (col >= height) col -= height;
        u8* cell = UIGridCell(grid, col + row * height);
        if (cell != NULL && (*(u32*)(cell + 0x64) & 1)) {
            (*(VFnI*)(*(u8**)(grid + 0x138) + 0x2C))(grid, 0x10);
            if (*(u32*)(grid + 0x64) & 0x800000) {
                *(u8*)(grid + 0x17B) = 1;
                *(f32*)(grid + 0x174) = 0.0f;
            }
            return 1;
        }
    }
}

// 0x801A65A0
// Counts the rows (outer index over +0x140) in which some entry of the list at +0x1BC has flag
// bit 0 set at +0x64; stops at the first such entry per row.
u32 UIGrid_CountValidCols(void* obj) {
    u8* o = (u8*)obj;
    u32 count = 0;
    for (s32 i = 0; i < *(s32*)(o + 0x140); i++) {
        for (s32 j = 0; j < *(s32*)(o + 0x13C); j++) {
            u8** slot = (u8**)StridedArray_GetAt(*(u8**)(o + 0x1BC), i + j * *(s32*)(o + 0x140));
            u8* e = (slot != NULL) ? *slot : NULL;
            if (e != NULL && (*(s32*)(e + 0x64) & 1)) {
                count += 1;
                break;
            }
        }
    }
    return count;
}

// 0x801A665C
// Same count as UIGrid_CountValidCols with the loops swapped (outer over +0x13C, inner over +0x140).
u32 UIGrid_CountValidRows(void* obj) {
    u8* o = (u8*)obj;
    u32 count = 0;
    for (s32 i = 0; i < *(s32*)(o + 0x13C); i++) {
        for (s32 j = 0; j < *(s32*)(o + 0x140); j++) {
            u8** slot = (u8**)StridedArray_GetAt(*(u8**)(o + 0x1BC), j + i * *(s32*)(o + 0x140));
            u8* e = (slot != NULL) ? *slot : NULL;
            if (e != NULL && (*(s32*)(e + 0x64) & 1)) {
                count += 1;
                break;
            }
        }
    }
    return count;
}

// 0x801A6714
s32 UIGrid_CountValidItems(u8* grid) {
    s32 valid = 0;
    for (s32 row = 0; row < *(s32*)(grid + 0x13C); row++) {
        s32 height = *(s32*)(grid + 0x140);
        for (s32 col = 0; col < height; col++) {
            u8* cell = UIGridCell(grid, col + row * height);
            if (cell != NULL && (*(u32*)(cell + 0x64) & 1)) valid++;
        }
    }
    return valid;
}

// 0x801A67C8
void UIGrid_SetAlphaHitTest(u8* grid, u32 value) {
    for (s32 row = 0; row < *(s32*)(grid + 0x13C); row++) {
        s32 height = *(s32*)(grid + 0x140);
        for (s32 col = 0; col < height; col++) {
            u8* cell = UIGridCell(grid, col + row * height);
            if (cell != NULL) {
                u8* image = UIGridItem_FindGroupType(cell, 2);
                if (image != NULL) UIImage_SetAlphaHitTest(image, value);
            }
        }
    }
}

// 0x801A6880
// Grid-cell update: positions the cell's widget (+0x1B4) at its grid cell's scroll offset
// (x,y,z), adds the cell image's offset when flag 0x01000000 is set, and copies a second offset
// (0x400000 flag) into the widget; then calls the widget's virtual slot 0x2C with 8. Returns 0.
s32 UIGrid_UpdateHighlight(u8* arg0) {
    s32 col = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
    u8* widget = *(u8**)(arg0 + 0x1B4);
    u8* nodeA = *(u8**)(widget + 0x190);
    if (col >= *(s32*)(arg0 + 0x13C)) col -= *(s32*)(arg0 + 0x13C);
    f32* base = (f32*)StridedArray_GetAt(*(u8**)(arg0 + 0x1B8), col);
    s32 row0 = *(s32*)(arg0 + 0x150);
    s32 col0 = *(s32*)(arg0 + 0x14C);
    f32 x = *base + (f32)row0 * *(f32*)(arg0 + 0x180);
    f32 z = *(f32*)(arg0 + 0x70) - lbl_805FFA24;
    f32 y = lbl_805FFA0C + (f32)col0 * *(f32*)(arg0 + 0x184);

    if (*(u32*)(*(u8**)(arg0 + 0x1B4) + 0x64) & 0x01000000) {
        s32 cx = col0 + *(s32*)(arg0 + 0x15C);
        s32 cy = row0 + *(s32*)(arg0 + 0x160);
        if (cx < 0) cx += *(s32*)(arg0 + 0x13C);
        else if (cx >= *(s32*)(arg0 + 0x13C)) cx -= *(s32*)(arg0 + 0x13C);
        if (cy < 0) cy += *(s32*)(arg0 + 0x140);
        else if (cy >= *(s32*)(arg0 + 0x140)) cy -= *(s32*)(arg0 + 0x140);
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), cy + cx * *(s32*)(arg0 + 0x140));
        u8* cell = slot != NULL ? *slot : NULL;
        if (cell != NULL) {
            u8* img = UIGridItem_FindGroupType(cell, 2);
            if (img != NULL) {
                x += *(f32*)(img + 0x68);
                y += *(f32*)(img + 0x6C);
            }
        }
    }
    widget = *(u8**)(arg0 + 0x1B4);
    if (x != *(f32*)(widget + 0x68) || y != *(f32*)(widget + 0x6C) || z != *(f32*)(widget + 0x70)) {
        *(f32*)(widget + 0x68) = x;
        *(f32*)(widget + 0x6C) = y;
        *(f32*)(widget + 0x70) = z;
    }
    if (*(u32*)(*(u8**)(arg0 + 0x1B4) + 0x64) & 0x00400000) {
        s32 cx = *(s32*)(arg0 + 0x14C) + *(s32*)(arg0 + 0x15C);
        s32 cy = *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x160);
        if (cx < 0) cx += *(s32*)(arg0 + 0x13C);
        else if (cx >= *(s32*)(arg0 + 0x13C)) cx -= *(s32*)(arg0 + 0x13C);
        if (cy < 0) cy += *(s32*)(arg0 + 0x140);
        else if (cy >= *(s32*)(arg0 + 0x140)) cy -= *(s32*)(arg0 + 0x140);
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), cy + cx * *(s32*)(arg0 + 0x140));
        u8* cell = slot != NULL ? *slot : NULL;
        u8* img = cell != NULL ? UIGridItem_FindGroupType(cell, 2) : NULL;
        if (img != NULL) {
            *(f32*)(nodeA + 0x74) = *(f32*)(img + 0x74);
            *(f32*)(nodeA + 0x78) = *(f32*)(img + 0x78);
            *(f32*)(nodeA + 0x7C) = *(f32*)(img + 0x7C);
        } else {
            *(f32*)(nodeA + 0x74) = *(f32*)(nodeA + 0x20);
            *(f32*)(nodeA + 0x78) = *(f32*)(nodeA + 0x24);
            *(f32*)(nodeA + 0x7C) = *(f32*)(nodeA + 0x28);
        }
    }
    widget = *(u8**)(arg0 + 0x1B4);
    typedef void (*Fn)(u8* self, s32 arg);
    (*(Fn*)(*(u8**)(widget + 0x138) + 0x2C))(widget, 8);
    return 0;
}

// 0x801A6B9C
// Lays out the grid cells: divides the +0x180/+0x184 cell steps by the scale (+0x74/+0x78) of the
// grid and each parent in its +0x128 chain, then for every row/column cell (rows +0x13C, cols +0x140;
// cells list +0x1BC, per-row x offsets +0x1B8) calls the cell's vtable +0x2C(0x18) and positions it with
// UIGridItem_SetTargetPos; if a is set it also stores the position at +0x68/+0x6C and the depth +0x70 on the cell.
s32 UIGrid_LayoutCellTargets(u8* grid, s32 a) {
    f32 depth = *(f32*)(grid + 0x70);
    f32 stepX = *(f32*)(grid + 0x180);
    f32 stepY = *(f32*)(grid + 0x184);
    for (u8* n = grid; n != NULL; n = *(u8**)(n + 0x128)) {
        f32 sx = *(f32*)(n + 0x74);
        f32 sy = *(f32*)(n + 0x78);
        stepX = stepX / sx;
        stepY = stepY / sy;
    }
    for (s32 i = 0; i < *(s32*)(grid + 0x13c); i++) {
        for (s32 j = 0; j < *(s32*)(grid + 0x140); j++) {
            u8* slot = StridedArray_GetAt(*(u8**)(grid + 0x1bc), i * *(s32*)(grid + 0x140) + j);
            u8* cell = slot != NULL ? *(u8**)slot : NULL;
            if (cell == NULL) continue;
            (*(void (**)(u8*, s32))(*(u8**)(cell + 0x138) + 0x2c))(cell, 0x18);
            f32* rowX = (f32*)StridedArray_GetAt(*(u8**)(grid + 0x1b8), i);
            f32 x = *rowX + stepX * (f32)(*(s32*)(grid + 0x160) - 1);
            f32 y = 0.0f + stepY * (f32)(*(s32*)(grid + 0x15c) - 1);
            UIGridItem_SetTargetPos(cell, x, y, depth);
            if (a != 0) {
                *(f32*)(cell + 0x68) = x;
                *(f32*)(cell + 0x6c) = y;
                *(f32*)(cell + 0x70) = depth;
            }
        }
    }
    return 0;
}

// 0x801A6D7C
// Lays out the grid of child objects of a container: places each cell's object at its
// (column, row) position, and when the container is scaled rescales the object's children.
s32 UIGrid_LayoutCells(u8* obj, s32 force) {
    f32 z = *(f32*)(obj + 0x70);
    f32 cellW = *(f32*)(obj + 0x180);
    f32 cellH = *(f32*)(obj + 0x184);
    // Divide the cell size by the scale of every container up the chain.
    for (u8* p = obj; p != NULL; p = *(u8**)(p + 0x128)) {
        cellW /= *(f32*)(p + 0x74);
        cellH /= *(f32*)(p + 0x78);
    }
    s32 rowLo = 0;
    s32 colLo = 0;
    s32 rowHi = *(s32*)(obj + 0x144);
    s32 colHi = *(s32*)(obj + 0x148);
    s32 rowEdge = 0;
    s32 colEdge = 0;
    s32 scaled = 0;
    if (*(f32*)(obj + 0x1A8) != lbl_805FFA08 || *(f32*)(obj + 0x1AC) != lbl_805FFA08 ||
        *(f32*)(obj + 0x1B0) != lbl_805FFA08) {
        scaled = 1;
    }
    if (*(u32*)(obj + 0x64) & 0x800000) {
        s32 rows = *(s32*)(obj + 0x13C);
        if (rowHi < rows && rows - rowHi >= 1) {
            rowEdge = 1;
            if (*(u8*)(obj + 0x17B) != 0) {
                rowLo = -1;
            } else if (*(u8*)(obj + 0x17A) != 0) {
                rowHi += 1;
            }
        }
        s32 cols = *(s32*)(obj + 0x140);
        if (colHi < cols && cols - colHi >= 1) {
            colHi += 1;
            colEdge = 1;
            colLo = -1;
        }
    } else {
        force = 1;
    }
    for (s32 row = rowLo; row < rowHi; row++) {
        for (s32 col = colLo; col < colHi; col++) {
            s32 edgeMoved = 0;
            s32 rows = *(s32*)(obj + 0x13C);
            s32 gr = row + *(s32*)(obj + 0x15C);
            s32 gc = col + *(s32*)(obj + 0x160);
            if (gr >= rows) {
                gr -= rows;
            } else if (gr < 0) {
                gr += rows;
            }
            s32 cols = *(s32*)(obj + 0x140);
            if (gc >= cols) {
                gc -= cols;
            } else if (gc < 0) {
                gc += cols;
            }
            u8** slot = (u8**)StridedArray_GetAt(*(u8**)(obj + 0x1BC), gc + gr * cols);
            u8* o = (slot != NULL) ? *slot : NULL;
            if (o == NULL) continue;
            // virtual call, slot 0x2C of the vtable at +0x138 (arg 0x18; float regs are leftovers)
            (*(GridWidgetFn*)(*(u8**)(o + 0x138) + 0x2C))(o, 0x18);
            f32 baseX = *(f32*)StridedArray_GetAt(*(u8**)(obj + 0x1B8), gr);
            f32 x = baseX + cellW * (f32)col;
            if (colEdge != 0) {
                if (*(u8*)(obj + 0x178) != 0 && col == colLo) {
                    if (*(s32*)(obj + 0x140) - *(s32*)(obj + 0x148) >= 2) edgeMoved = 1;
                    x = baseX - cellW;
                } else if (*(u8*)(obj + 0x179) != 0 && col == colHi - 1) {
                    s32 n = *(s32*)(obj + 0x148);
                    if (*(s32*)(obj + 0x140) - n >= 2) edgeMoved = 1;
                    x = baseX + (f32)n * cellW;
                }
            }
            f32 y = lbl_805FFA0C + cellH * (f32)row;
            if (rowEdge != 0) {
                if (*(u8*)(obj + 0x17A) != 0 && row == rowLo) {
                    if (*(s32*)(obj + 0x13C) - *(s32*)(obj + 0x144) >= 2) edgeMoved = 1;
                    y = -cellH;
                } else if (*(u8*)(obj + 0x17B) != 0 && row == rowHi - 1) {
                    s32 n = *(s32*)(obj + 0x144);
                    if (*(s32*)(obj + 0x13C) - n >= 2) edgeMoved = 1;
                    y = (f32)n * cellH;
                }
            }
            UIGridItem_SetTargetPos(o, x, y, z);
            if (force != 0 || edgeMoved != 0) {
                *(f32*)(o + 0x68) = x;
                *(f32*)(o + 0x6C) = y;
                *(f32*)(o + 0x70) = z;
            }
            if (scaled != 0) {
                s32 dr = *(s32*)(obj + 0x150) - col;
                s32 dc = *(s32*)(obj + 0x14C) - row;
                s32 dist = (dc < 0 ? -dc : dc) + (dr < 0 ? -dr : dr);
                f32 scaleX = (f32)fn_8033F20C((f64) * (f32*)(obj + 0x1A8), (f64)(f32)dist);
                f32 scaleY = (f32)fn_8033F20C((f64) * (f32*)(obj + 0x1AC), (f64)(f32)dist);
                for (u8* c = *(u8**)(o + 0x120); c != NULL; c = *(u8**)(c + 0x124)) {
                    f32 sx = scaleX * *(f32*)(c + 0x20);
                    f32 sy = scaleY * *(f32*)(c + 0x24);
                    f32 sz = *(f32*)(c + 0x28);
                    *(f32*)(c + 0x74) = sx;
                    *(f32*)(c + 0x78) = sy;
                    *(f32*)(c + 0x7C) = sz;
                    (*(GridWidgetFn*)(*(u8**)(c + 0x138) + 0x2C))(c, 0x18);
                }
            }
        }
    }
    return 0;
}

// 0x801A7250
u8* UIGrid_GetCurrentTextImpl(u8* grid) {
    s32 row = *(s32*)(grid + 0x14C) + *(s32*)(grid + 0x15C);
    s32 col = *(s32*)(grid + 0x150) + *(s32*)(grid + 0x160);
    s32 width = *(s32*)(grid + 0x13C);
    s32 height = *(s32*)(grid + 0x140);
    if (row < 0) row += width;
    else if (row >= width) row -= width;
    if (col < 0) col += height;
    else if (col >= height) col -= height;
    return UIGridCell(grid, col + row * height);
}

// 0x801A75E8
s32 UIGrid_SetImageListImpl(u8* grid, const u32* textures, s32 limit) {
    (*(VFnF*)(*(u8**)(grid + 0x138) + 0x18))(grid, 0.0f);
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    s32 used = 0;
    s32 textureIndex = 0;
    for (s32 i = 0; i < count && used < limit; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell == NULL) continue;
        u8* image = UIGridItem_FindGroupType(cell, 2);
        if (image == NULL) continue;
        u32 texture = textures != NULL ? textures[textureIndex] : 0;
        *(u8*)(cell + 0x13C) = 1;
        if (texture == 0) {
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 1);
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 0x10);
            (*(VFnI*)(*(u8**)(image + 0x138) + 0x30))(image, 2);
            UISetTexture(image, 0);
        } else {
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 0x11);
            UISetTexture(image, texture);
            (*(VFnI*)(*(u8**)(image + 0x138) + 0x2C))(image, 2);
        }
        used++;
        textureIndex++;
    }
    *(u8*)(grid + 0x17C) = 0;
    (*(VFnF*)(*(u8**)(grid + 0x138) + 0x18))(grid, 0.0f);
    return 0;
}

// 0x801A7780
s32 UIGrid_SetEventListImpl(u8* grid, u32 hash, const s32* const* values, s32 limit) {
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    s32 used = 0;
    s32 valueIndex = 0;
    for (s32 i = 0; i < count && used < limit; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell == NULL) continue;
        const s32* event = values[valueIndex];
        if (event == NULL) {
            UIGrid_ResetEventValue(cell, hash);
        } else {
            s32 payload = *event;
            UIGrid_SetEventValue(cell, hash, &payload);
        }
        valueIndex++;
        used++;
    }
    return 0;
}

// 0x801A7838
s32 UIGrid_SetTextColorListImpl(u8* grid, const u32* colors, s32 limit) {
    if (colors == NULL) return -2;
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    s32 used = 0;
    s32 colorIndex = 0;
    for (s32 i = 0; i < count && used < limit; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell == NULL) continue;
        u8* label = UIGridItem_FindGroupType(cell, 1);
        if (label == NULL) continue;
        u32 color = colors[colorIndex];
        *(f32*)(label + 0x80) = (f32)(u8)color * (1.0f / 255.0f);
        *(f32*)(label + 0x84) = (f32)(u8)(color >> 8) * (1.0f / 255.0f);
        *(f32*)(label + 0x88) = (f32)(u8)(color >> 16) * (1.0f / 255.0f);
        *(f32*)(label + 0x8C) = (f32)(u8)(color >> 24) * (1.0f / 255.0f);
        (*(VFnI*)(*(u8**)(label + 0x138) + 0x2C))(label, 0x20);
        colorIndex++;
        used++;
    }
    return 0;
}

// 0x801A79AC
s32 UIGrid_SetActiveListImpl(u8* grid, const u8* active, s32 limit, u32 highlightHash) {
    (*(VFnF*)(*(u8**)(grid + 0x138) + 0x18))(grid, 0.0f);
    if (active == NULL) return -2;
    *(u32*)(grid + 0x164) = highlightHash;
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    for (s32 i = 0; i < count; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell == NULL) continue;
        if (i >= limit) {
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 1);
            if (highlightHash == 0) (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 2);
        } else if (active[i] != 0) {
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 1);
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 2);
        } else {
            (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 1);
            if (highlightHash == 0) (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 2);
        }
    }
    *(u8*)(grid + 0x17C) = 0;
    return 0;
}

// 0x801A7B14
s32 UIGrid_PlayCellAnim(u8* grid, s32 index, s32 type, u32 anim) {
    u8* cell = UIGridCell(grid, index);
    if (cell != NULL) {
        u8* widget = UIGridItem_FindGroupType(cell, type);
        if (widget != NULL) UIWidgetPlayAnimLoop(widget, anim, 0xA);
    }
    return 0;
}

// 0x801A7B8C
void UIGrid_PlayCellAnimAll(u8* grid, u32 anim) {
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    for (s32 i = 0; i < count; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell == NULL) continue;
        u8* text = UIGridItem_FindGroupType(cell, 1);
        if (text != NULL) UIWidgetPlayAnimLoop(text, anim, 0xA);
        u8* image = UIGridItem_FindGroupType(cell, 2);
        if (image != NULL) UIWidgetPlayAnimLoop(image, anim, 0xA);
    }
}

// 0x801A7C38
void UIGrid_PlayCellAnimOnType(u8* grid, s32 type, u32 anim) {
    s32 count = fn_8019555C(*(u8**)(grid + 0x1BC));
    for (s32 i = 0; i < count; i++) {
        u8* cell = UIGridCell(grid, i);
        if (cell != NULL) {
            u8* widget = UIGridItem_FindGroupType(cell, type);
            if (widget != NULL) UIWidgetPlayAnimLoop(widget, anim, 0xA);
        }
    }
}

// 0x801A7CC4
ScriptValue UIGrid_GetCellPos(u8* grid, s32 index) {
    u8* cell = UIGridCell(grid, index);
    if (cell == NULL) return 0;
    f32 x = *(f32*)(grid + 0x1E4) + (*(f32*)(grid + 0x1D8) * *(f32*)(cell + 0x70)
        + (*(f32*)(grid + 0x1C0) * *(f32*)(cell + 0x68)
        + *(f32*)(grid + 0x1CC) * *(f32*)(cell + 0x6C)));
    f32 y = *(f32*)(grid + 0x1E8) + (*(f32*)(grid + 0x1DC) * *(f32*)(cell + 0x70)
        + (*(f32*)(grid + 0x1C4) * *(f32*)(cell + 0x68)
        + *(f32*)(grid + 0x1D0) * *(f32*)(cell + 0x6C)));
    f32 z = *(f32*)(grid + 0x1EC) + (*(f32*)(grid + 0x1E0) * *(f32*)(cell + 0x70)
        + (*(f32*)(grid + 0x1C8) * *(f32*)(cell + 0x68)
        + *(f32*)(grid + 0x1D4) * *(f32*)(cell + 0x6C)));
    *(f32*)(grid + 0x1F8) = x;
    *(f32*)(grid + 0x1FC) = y;
    *(f32*)(grid + 0x200) = z;
    return (ScriptValue)(grid + 0x1F8);
}

// 0x801A7DC0
s32 UIGrid_SetHighlightVisible(u8* grid, u32 visible) {
    u8* highlight = *(u8**)(grid + 0x1B4);
    if (highlight != NULL) {
        (*(VFnI*)(*(u8**)(highlight + 0x138) + (visible != 0 ? 0x2C : 0x30)))(highlight, 2);
        (*(VFnI*)(*(u8**)(highlight + 0x138) + 0x2C))(highlight, 0x10);
    }
    return 0;
}

// 0x801A820C
// Searches the grid (rows at +0x13C, columns at +0x140) of entries at +0x1BC for the first entry
// whose vtable slot 0x44 accepts (farg0, farg1). Stores the column in +0x1F0 and the row in +0x1F4
// (both -1 when nothing matches). An entry is only tried when arg1 != 0 or its flag bit 0 (+0x64) is set.
s32 UIGrid_HitTest(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    *(s32*)(arg0 + 0x1F0) = -1;
    *(s32*)(arg0 + 0x1F4) = -1;
    for (s32 row = 0; row < *(s32*)(arg0 + 0x13C); row++) {
        for (s32 col = 0; col < *(s32*)(arg0 + 0x140); col++) {
            u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), col + row * *(s32*)(arg0 + 0x140));
            u8* ent = (slot != NULL) ? *slot : NULL;
            if (ent != NULL && (arg1 != 0 || (*(s32*)(ent + 0x64) & 1)) &&
                (*(s32 (**)(u8*, f32, f32))(*(u8**)(ent + 0x138) + 0x44))(ent, farg0, farg1) != 0) {
                *(s32*)(arg0 + 0x1F0) = col;
                *(s32*)(arg0 + 0x1F4) = row;
                return 1;
            }
        }
    }
    return 0;
}

// 0x801A8318
// When the selection index (+0x150/+0x14C) or the active screen changed, swaps the
// current/previous indices, plays the change animations and refreshes the entry.
void UIGrid_UpdateSelection(u8* arg0) {
    u8* ent;
    u8* var3;
    u8* var30;
    s32 r6;
    s32 r7;

    if (!(*(s32*)(arg0 + 0x64) & 1)) {
        return;
    }
    if (*(s32*)(arg0 + 0x1F0) == *(s32*)(arg0 + 0x150) &&
        *(s32*)(arg0 + 0x1F4) == *(s32*)(arg0 + 0x14C) &&
        *(u8**)((u8*)gScreenSets + 0x74) == arg0) {
        return;
    }
    ent = StridedArray_GetAt(*(u8**)(arg0 + 0x1BC),
                                      *(s32*)(arg0 + 0x150) + *(s32*)(arg0 + 0x14C) * *(s32*)(arg0 + 0x140));
    var3 = (ent != NULL) ? *(u8**)ent : NULL;
    if (var3 != NULL && *(u8*)(arg0 + 0x16C) != 0) {
        UIPlayAnim(var3, 0xF5A9CE6Cu);
        UIPlayAnim(arg0, 0xF5A9CE6Cu);
        *(u8*)(arg0 + 0x16C) = 0;
    }
    r7 = *(s32*)(arg0 + 0x1F4);
    r6 = *(s32*)(arg0 + 0x1F0);
    *(s32*)(arg0 + 0x154) = *(s32*)(arg0 + 0x14C);
    *(s32*)(arg0 + 0x158) = *(s32*)(arg0 + 0x150);
    *(s32*)(arg0 + 0x150) = r6;
    *(s32*)(arg0 + 0x14C) = r7;
    *(u8*)(arg0 + 0x17C) = 0;
    ent = StridedArray_GetAt(*(u8**)(arg0 + 0x1BC),
                                      r6 + r7 * *(s32*)(arg0 + 0x140));
    var30 = (ent != NULL) ? *(u8**)ent : NULL;
    if (var30 != NULL) {
        UIPlayAnim(var30, 0x705598E1u);
    }
    UIPlayAnim(arg0, StringHash(lbl_805F94B0));
    if (var30 != NULL) {
        *(u8*)(arg0 + 0x16C) = 1;
    }
    UIElement_UpdateFlagged(arg0);
}

// 0x801A8478
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* UIGrid_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x801A9C54
// Walks the linked list at +0x120: unlinks each node, clears its texture if needed, runs its update, then frees the list.
s32 UIGridItem_Destroy(u8* arg0) {
    u8* el = *(u8**)(arg0 + 0x120);
    while (el != NULL) {
        *(void**)(arg0 + 0x120) = *(u8**)(el + 0x124);
        if (*(s32*)(el + 0x60) == 2 && *(u8*)(arg0 + 0x13C) != 0) {
            UISetTexture(el, 0);
        }
        (*(VFnVoid*)(*(u8**)(el + 0x138) + 0x14))(el);
        el = *(u8**)(arg0 + 0x120);
    }
    UIFree(arg0);
    return 0;
}

// 0x801A9CE0
// If flag bit 0 is set: optionally resets via UIGridItem_StepToTarget, computes the fade from UIElement_Update,
// applies bits 0x10 / 0x20 to the child list at +0x120, and returns 0.
s32 UIGridItem_Update(u8* arg0, f32 farg0, f32 farg1) {
    s32 mask = 0;
    f32 t;
    u8* c;

    if (!(*(s32*)(arg0 + 0x64) & 1)) {
        return 0;
    }
    if (farg1 >= lbl_805FFA74) {
        UIGridItem_StepToTarget(arg0, farg1);
    }
    UIElement_Update(arg0, farg0);
    t = 0.0f; // original passes f1 left over from UIElement_Update (not a defined value)
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        mask |= 0x10;
        t = ((SlotF32S32)SlotAt(arg0, 0x30))(arg0, 0x10);
    }
    if (*(s32*)(arg0 + 0x64) & 0x20) {
        mask |= 0x20;
        t = ((SlotF32S32)SlotAt(arg0, 0x30))(arg0, 0x20);
    }
    if (mask != 0) {
        UIRenderModule_PushMatrix(gUiRenderModule, arg0 + 0xF0, t);
        UIRenderModule_PushColor((u8*)gUiRenderModule, (const f32*)(arg0 + 0x80));
        c = *(u8**)(arg0 + 0x120);
        while (c != NULL) {
            ((SlotVoidS32)SlotAt(c, 0x2C))(c, mask);
            ((SlotVoidF32)SlotAt(c, 0x18))(c, farg0);
            c = *(u8**)(c + 0x124);
        }
        UIRenderModule_PopColor((u8*)gUiRenderModule);
        UIRenderModule_PopMatrix((u8*)gUiRenderModule);
    }
    return 0;
}

// 0x801A9E30
// If the object is flagged (bit 2 of +0x64), appends every flagged child with a size above the
// threshold (linked list at +0x120, next at +0x124) to the list in arg1 (count at +0x4, array at +0x8).
s32 UIGridItem_CollectChildren(u8* arg0, u8* arg1) {
    if (!(*(s32*)(arg0 + 0x64) & 2)) {
        return 0;
    }
    u8* child = *(u8**)(arg0 + 0x120);
    while (child != NULL) {
        if ((*(s32*)(child + 0x64) & 2) && (*(f32*)(child + 0x8C) > lbl_805FFA74)) {
            s32 count = *(s32*)(arg1 + 0x4);
            *(u8**)(*(u8**)(arg1 + 0x8) + count * 4) = child;
            *(s32*)(arg1 + 0x4) = count + 1;
        }
        child = *(u8**)(child + 0x124);
    }
    return 0;
}

// 0x801A9E94
// Stores three floats as the vector at obj+0x140.
s32 UIGridItem_SetStartPos(u8* obj, f32 a, f32 b, f32 c) {
    *(f32*)(obj + 0x140) = a;
    *(f32*)(obj + 0x144) = b;
    *(f32*)(obj + 0x148) = c;
    return 0;
}

// 0x801A9EC8
// Stores a 3-float vector at +0x14C/+0x150/+0x154; returns 0.
s32 UIGridItem_SetTargetPos(u8* obj, f32 x, f32 y, f32 z) {
    *(f32*)(obj + 0x14C) = x;
    *(f32*)(obj + 0x150) = y;
    *(f32*)(obj + 0x154) = z;
    return 0;
}

// 0x801A9EFC
// Walks the linked list at +0x120 (next at +0x124, type at +0x60) for the given type; logs and returns NULL if not found.
u8* UIGridItem_FindGroupType(u8* arg0, s32 arg1) {
    u8* p = *(u8**)(arg0 + 0x120);
    u8* next;
    while ((next = *(u8**)(p + 0x124)) != NULL && arg1 != *(s32*)(p + 0x60)) {
        p = next;
    }
    if (arg1 != *(s32*)(p + 0x60)) {
        UILogDebugf(lbl_80383760, arg1);
        return NULL;
    }
    return p;
}

// 0x801A9F5C
// Clamps the move from the current position (+0x140/+0x144/+0x148) toward the target
// (+0x14C/+0x150/+0x154) to at most farg0 per axis, stores the result at +0x68..+0x70,
// then calls the virtual at +0x138 + 0x2C with the new y and x.
void UIGridItem_StepToTarget(u8* arg0, f32 farg0) {
    s32 flag = 0;
    f32 x0 = *(f32*)(arg0 + 0x140);
    f32 y0 = *(f32*)(arg0 + 0x144);
    f32 z0 = *(f32*)(arg0 + 0x148);
    f32 x = *(f32*)(arg0 + 0x14C);
    f32 y = *(f32*)(arg0 + 0x150);
    f32 z = *(f32*)(arg0 + 0x154);
    f32 dx = x - x0;
    f32 dy = y - y0;
    f32 dz = z - z0;

    if (absf(dx) > farg0) {
        flag = 0x10;
        x = x0 + dx * farg0;
    }
    if (absf(dy) > farg0) {
        flag = 0x10;
        y = y0 + dy * farg0;
    }
    if (absf(dz) > farg0) {
        flag = 0x10;
        z = z0 + dz * farg0;
    }
    *(f32*)(arg0 + 0x68) = x;
    *(f32*)(arg0 + 0x6C) = y;
    *(f32*)(arg0 + 0x70) = z;
    ((void (*)(u8*, s32, f32, f32))(*(void**)(*(u8**)(arg0 + 0x138) + 0x2C)))(arg0, flag, y, x);
}

// 0x801AA028
// Hit test of a grid cell (slot 0x44, called by the grid's own hit test UIGrid_HitTest with the pointer
// position). When the grid it sits in (+0x128) has flag 0x02000000, the point is taken into the
// cell's own space (matrix +0xC0) and hits inside the unit square: 0 <= X < 1 and 0 <= Y <= 1.
// Otherwise any visible child (flag 2, +0x8C > 0) that is hit through its slot 0x38 counts.
// The callers pass single floats.
s32 UIGridItem_HitTest(u8* arg0, f32 farg0, f32 farg1) {
    u8* t = *(u8**)(arg0 + 0x128);
    u8* cur = *(u8**)(arg0 + 0x120);
    if (t != NULL && (*(s32*)(t + 0x64) & 0x02000000)) {
        f32 x = farg0;
        f32 y = farg1;
        f32 X = *(f32*)(arg0 + 0xE4) + ((*(f32*)(arg0 + 0xD8) * lbl_805FFA74) + ((*(f32*)(arg0 + 0xC0) * x) + (*(f32*)(arg0 + 0xCC) * y)));
        f32 Y = *(f32*)(arg0 + 0xE8) + ((*(f32*)(arg0 + 0xDC) * lbl_805FFA74) + ((*(f32*)(arg0 + 0xC4) * x) + (*(f32*)(arg0 + 0xD0) * y)));
        if (!(X >= lbl_805FFA74)) return 0;   // 0.0f
        if (X >= lbl_805FFA70) return 0;      // 1.0f
        if (!(Y >= lbl_805FFA74)) return 0;
        if (!(Y <= lbl_805FFA70)) return 0;
        return 1;
    }
    while (cur != NULL) {
        if ((*(s32*)(cur + 0x64) & 2) && (*(f32*)(cur + 0x8C) > lbl_805FFA74)) {
            u8* vt = *(u8**)(cur + 0x138);
            if ((*(Fn_Obj38*)(vt + 0x38))(cur, 0, farg0, farg1) != 0) {
                return 1;
            }
        }
        cur = *(u8**)(cur + 0x124);
    }
    return 0;
}

// 0x801AA1D8
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* UIGridItem_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}

// Virtual-call signatures used below (called through a vtable slot read from the object).
typedef void (*VFnObj)(u8*);

extern "C" {
s32   UIElement_RestoreDefaults(u8* p);                                              // 0x8019B4E8

s32 UIElement_ReleaseAnimPlayer(u8* p);                                              // 0x8019B684
}

// Packs four 0..1 floats (+0x80..+0x8C) into RGBA bytes, each clamped to 0..255.
static inline u32 PackColor(const u8* p) {
    s32 r = (s32)(255.0f * *(f32*)(p + 0x80));
    s32 g = (s32)(255.0f * *(f32*)(p + 0x84));
    s32 b = (s32)(255.0f * *(f32*)(p + 0x88));
    s32 a = (s32)(255.0f * *(f32*)(p + 0x8C));
    r = r < 0 ? 0 : (r > 0xFF ? 0xFF : r);
    g = g < 0 ? 0 : (g > 0xFF ? 0xFF : g);
    b = b < 0 ? 0 : (b > 0xFF ? 0xFF : b);
    a = a < 0 ? 0 : (a > 0xFF ? 0xFF : a);
    return (u32)(r | (g << 8) | (a << 24) | (b << 16));
}

extern "C" {
// 0x8019C9F4
// Walks the linked list at +0x4 and writes *value into the node whose key (+0x4)
// equals key.
void UIGrid_SetEventValue(u8* p, u32 key, s32* value) {
    u8* node = *(u8**)(p + 0x4);
    while (node != NULL) {
        if (*(u32*)(node + 0x4) == key) {
            *(s32*)(node + 0x8) = *value;
            return;
        }
        node = *(u8**)node;
    }
}

// 0x8019CA2C
// Searches the three lists at +0x4, +0x8, +0xC for key; sets the first match's
// value to 0x3FFFF (list 1) or 0 (lists 2 and 3).
void UIGrid_ResetEventValue(u8* p, u32 key) {
    u8* node;
    for (node = *(u8**)(p + 0x4); node != NULL; node = *(u8**)node) {
        if (*(u32*)(node + 0x4) == key) {
            *(s32*)(node + 0x8) = 0x3FFFF;
            return;
        }
    }
    for (node = *(u8**)(p + 0x8); node != NULL; node = *(u8**)node) {
        if (*(u32*)(node + 0x4) == key) {
            *(s32*)(node + 0x8) = 0;
            return;
        }
    }
    for (node = *(u8**)(p + 0xC); node != NULL; node = *(u8**)node) {
        if (*(u32*)(node + 0x4) == key) {
            *(s32*)(node + 0x8) = 0;
            return;
        }
    }
}

// 0x801A4824
// For each of the (w * h) slots of the grid at +0x1BC, calls the function at +0xC of each node
// of the object's child list (+0x120, linked by +0x124).
s32 UIGrid_RestoreDefaults(u8* arg0) {
    s32 i;
    s32 count;

    UIElement_RestoreDefaults(arg0);
    count = *(s32*)(arg0 + 0x13C) * *(s32*)(arg0 + 0x140);
    for (i = 0; i < count; i++) {
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        u8* obj = (slot != NULL) ? *slot : NULL;
        if (obj != NULL) {
            u8* n = *(u8**)(obj + 0x120);
            while (n != NULL) {
                u8* sub = *(u8**)(n + 0x138);
                (*(VFnObj*)(sub + 0xC))(n);
                n = *(u8**)(n + 0x124);
            }
        }
    }
    return 0;
}

// 0x801A48DC
// Same walk as UIGrid_RestoreDefaults, but calls the function at +0x10 and uses UIElement_ReleaseAnimPlayer as the prologue.
s32 UIGrid_ReleaseAnimPlayer(u8* arg0) {
    s32 i;
    s32 count;

    UIElement_ReleaseAnimPlayer(arg0);
    count = *(s32*)(arg0 + 0x13C) * *(s32*)(arg0 + 0x140);
    for (i = 0; i < count; i++) {
        u8** slot = (u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x1BC), i);
        u8* obj = (slot != NULL) ? *slot : NULL;
        if (obj != NULL) {
            u8* n = *(u8**)(obj + 0x120);
            while (n != NULL) {
                u8* sub = *(u8**)(n + 0x138);
                (*(VFnObj*)(sub + 0x10))(n);
                n = *(u8**)(n + 0x124);
            }
        }
    }
    return 0;
}

// 0x801A7E4C
s32 UIGridHighlight_Destroy(u8* arg0) {
    u8* temp;

    temp = *(u8**)(arg0 + 0x190);
    if (temp != NULL) {
        (*(VFnObj*)(*(u8**)(temp + 0x138) + 0x14))(temp);
    }
    UIFree(arg0);
    return 0;
}

// 0x801A7EA0
// UI model element update: base update, then (flag 0x20) copies its colour to the child at +0x190
// when the packed RGBA differs and notifies via the vtable (+0x2C/+0x30 with 0x20); (flag 0x10)
// renders the child with the element's matrix at +0xF0, position at +0x15C and updates it.
s32 UIGridHighlight_Update(u8* arg0, f32 farg0) {
    UIElement_Update(arg0, farg0);
    if (*(s32*)(arg0 + 0x64) & 0x20) {
        u8* child = *(u8**)(arg0 + 0x190);
        if (child != NULL) {
            if (PackColor(arg0) != PackColor(child)) {
                f32 r = *(f32*)(arg0 + 0x80);
                f32 g = *(f32*)(arg0 + 0x84);
                f32 b = *(f32*)(arg0 + 0x88);
                f32 a = *(f32*)(arg0 + 0x8C);
                *(f32*)(child + 0x80) = r;
                *(f32*)(child + 0x84) = g;
                *(f32*)(child + 0x88) = b;
                *(f32*)(child + 0x8C) = a;
                u8* c2 = *(u8**)(arg0 + 0x190);
                (*(VFnI*)(*(u8**)(c2 + 0x138) + 0x2C))(c2, 0x20);
            }
        }
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x20);
    }
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        if (*(u8**)(arg0 + 0x190) != NULL) {
            UIRenderModule_PushMatrix(gUiRenderModule, arg0 + 0xF0, farg0);
            f32 px = *(f32*)(arg0 + 0x15C);
            f32 py = *(f32*)(arg0 + 0x160);
            f32 pz = *(f32*)(arg0 + 0x164);
            u8* c = *(u8**)(arg0 + 0x190);
            *(f32*)(c + 0x68) = px;
            *(f32*)(c + 0x6C) = py;
            *(f32*)(c + 0x70) = pz;
            u8* c2 = *(u8**)(arg0 + 0x190);
            (*(VFnI*)(*(u8**)(c2 + 0x138) + 0x2C))(c2, 8);
            u8* c3 = *(u8**)(arg0 + 0x190);
            (*(VFnF*)(*(u8**)(c3 + 0x138) + 0x18))(c3, farg0);
            UIRenderModule_PopMatrix((u8*)gUiRenderModule);
        }
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
    }
    return 0;
}

// 0x801A81E0
// If the word at +0x190 is non-zero, appends it to the array at arg1[+8] (index arg1[+4])
// and bumps the count. Returns 0.
s32 UIGridHighlight_CollectSelf(u8* arg0, u8* arg1) {
    s32 val = *(s32*)(arg0 + 0x190);
    if (val != 0) {
        s32 idx = *(s32*)(arg1 + 0x4);
        *(s32*)(*(u8**)(arg1 + 0x8) + idx * 4) = val;
        *(s32*)(arg1 + 0x4) = idx + 1;
    }
    return 0;
}

// 0x801A84B8
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* UIGridHighlight_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}
}

extern "C" {
// 0x801A72EC
s32 fn_801A72EC(u8* grid) {
    for (s32 row = 0; row < *(s32*)(grid + 0x13C); row++) {
        s32 height = *(s32*)(grid + 0x140);
        for (s32 col = 0; col < height; col++) {
            s32 edge = 1;
            s32 mappedRow = row + *(s32*)(grid + 0x15C);
            s32 mappedCol = col + *(s32*)(grid + 0x160);
            if (mappedRow >= *(s32*)(grid + 0x13C)) mappedRow -= *(s32*)(grid + 0x13C);
            if (mappedCol >= height) mappedCol -= height;
            if (row >= *(s32*)(grid + 0x144) || col >= *(s32*)(grid + 0x148)) edge = 0;
            if (*(u32*)(grid + 0x64) & 0x800000) {
                if (row == *(s32*)(grid + 0x144) || row == *(s32*)(grid + 0x13C) - 1) edge = 1;
                if (col == *(s32*)(grid + 0x148) || col == height - 1) edge = 1;
            }
            u8* cell = UIGridCell(grid, mappedCol + mappedRow * height);
            if (cell != NULL) {
                if (*(s32*)(grid + 0x164) == 0 && edge && !(*(u32*)(cell + 0x64) & 1)) edge = 0;
                if (edge) (*(VFnI*)(*(u8**)(cell + 0x138) + 0x2C))(cell, 2);
                else (*(VFnI*)(*(u8**)(cell + 0x138) + 0x30))(cell, 2);
            }
        }
    }
    *(u8*)(grid + 0x17C) = 1;
    return 0;
}
}
