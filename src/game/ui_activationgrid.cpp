#include "types.h"
#include <math.h>
#include "engine/math.h"

extern "C++" void* gScreenSets;     // 0x805FB654

extern "C++" void* gUIPadState;    // 0x805FB670 (pad state)

BOOL UIInput_Pressed(void* obj, u32 mask);   // 0x801982A8 (C++ linkage)

BOOL UIInput_Repeated(void* obj, u32 mask);   // 0x801982E4 (C++ linkage)

extern "C" {
u8*    StridedArray_GetAt(u8* list, s32 index);                       // 0x8019552C (leaf; returns a slot pointer)

s32   fn_8019555C(u8* list);                                  // 0x8019555C (leaf; element count)

void  UILogDebugf(const char* fmt, ...);                      // 0x8018D2B8

void  UIPlayAnim(void* el, u32 anim);                         // 0x8019BE40
}

typedef void (*VFnF32)(void*, f32);

static const char kBadIndex[] = "UIActivationGrid : index (%d,%d) not valid ...\n";  // 0x803827D8

extern "C" {
void*       ScreenSetsCurrent(void* sets);                  // 0x8018D1E4

void        UIDebugLog(const char* fmt, ...);              // 0x8018D370 (debug log)
}

extern const char gUIStringBlock[];                           // 0x80381868 (string block)

extern "C" u32 UIActivationGrid_GetIndex(u8* a3);  // 0x8019A9D4

extern "C" {
void UIActivationGrid_SetIndex(u8* arg0, s32 arg1);  // 0x8019A9EC
}

// Slot pointer returned by StridedArray_GetAt (declared u32 by the other files; pointer-sized here).
static inline u8** Slot(u8* list, s32 index) { return (u8**)StridedArray_GetAt(list, index); }

// Looks up grid cell (x,y): the grid is a list of rows, each row a list of cell pointers.
// Logs and returns NULL when the row or the cell is missing (the second log only passes x).
static inline u8* GridCell(u8* grid, s32 x, s32 y) {
    u8* list = *(u8**)(grid + 0x4);
    u8* row = NULL;
    u8** cellSlot = NULL;
    if (fn_8019555C(list) > x) {
        row = *Slot(list, x);
    }
    if (row == NULL) {
        UILogDebugf(kBadIndex, x, y);
        return NULL;
    }
    if (fn_8019555C(row) > y) {
        cellSlot = Slot(row, y);
    }
    if (cellSlot == NULL) {
        UILogDebugf(kBadIndex, x);
        return NULL;
    }
    return *cellSlot;
}

extern "C" {
// 0x8018F3A8
s32 UIActivationGrid_GetCurrentIndex(void) {
    u8* set;
    u8* el;
    if (ScreenSetsCurrent(gScreenSets) == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return -1;
    }
    set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        el = NULL;
    } else {
        s32 idx = *(s32*)(set + 0x60);
        if (idx <= 0) {
            UILogDebugf(gUIStringBlock + 0x14C);
            el = NULL;
        } else {
            el = *(u8**)(set + idx * 4 + 0x3C);
            if (el == NULL) {
                UIDebugLog(gUIStringBlock + 0x170);
            }
        }
    }
    if (el == NULL) {
        return -1;
    }
    {
        u8* sub = *(u8**)(el + 0x144);
        if (sub == NULL) {
            UILogDebugf(gUIStringBlock + 0x190);
            return -1;
        }
        return (s32)UIActivationGrid_GetIndex(sub);
    }
}

// 0x8018F494
void UIActivationGrid_SetCurrentIndex(s32 a0) {
    u8* set;
    u8* el;
    if (ScreenSetsCurrent(gScreenSets) == NULL) {
        UIDebugLog(gUIStringBlock + 0x1B8);
        return;
    }
    set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        el = NULL;
    } else {
        s32 idx = *(s32*)(set + 0x60);
        if (idx <= 0) {
            UILogDebugf(gUIStringBlock + 0x14C);
            el = NULL;
        } else {
            el = *(u8**)(set + idx * 4 + 0x3C);
            if (el == NULL) {
                UIDebugLog(gUIStringBlock + 0x170);
            }
        }
    }
    if (el != NULL) {
        u8* sub = *(u8**)(el + 0x144);
        if (sub == NULL) {
            UILogDebugf(gUIStringBlock + 0x1F8);
            return;
        }
        UIActivationGrid_SetIndex(sub, a0);
    }
}

// 0x80199E80
// Per-frame update of a UIActivationGrid: reads the pad (edge or held, flag bit 0), steps the
// selected cell down/up (index +0xC) and right/left (index +0x10), skipping cells without bit 0
// of +0x64 and wrapping when flag bit 1 (rows) / 2 (columns) is set, plays the unselect/select
// animations on change, plays the direction animations on the current cell and forwards dt to its
// vtable slot 0x28. Returns 0.
s32 UIActivationGrid_Update(u8* grid, f32 dt) {
    s32 up = 0;      // r30
    s32 down = 0;    // r29
    s32 left = 0;    // r28
    s32 right = 0;   // r27
    u32 flags = *(u32*)(grid + 0x0);
    if (flags & 0x10) {
        return 0;
    }
    if (!(flags & 0x8)) {
        // First update: widest row length (the row index read is always +0xC, as in the original).
        *(s32*)(grid + 0x8) = 0;
        s32 rows = fn_8019555C(*(u8**)(grid + 0x4));
        for (s32 i = 0; i < rows; i++) {
            u8* row = *Slot(*(u8**)(grid + 0x4), *(s32*)(grid + 0xC));
            s32 n = row ? fn_8019555C(row) : 0;
            if (n > *(s32*)(grid + 0x8)) {
                *(s32*)(grid + 0x8) = n;
            }
        }
        *(u32*)(grid + 0x0) |= 0x8;
    }
    if (*(u32*)(grid + 0x0) & 1) {
        if (UIInput_Repeated(gUIPadState, 0x1) || UIInput_Repeated(gUIPadState, 0x4000)) {
            up = 1;
        } else if (UIInput_Repeated(gUIPadState, 0x2) || UIInput_Repeated(gUIPadState, 0x8000)) {
            down = 1;
        }
        if (UIInput_Repeated(gUIPadState, 0x4) || UIInput_Repeated(gUIPadState, 0x10000)) {
            left = 1;
        } else if (UIInput_Repeated(gUIPadState, 0x8) || UIInput_Repeated(gUIPadState, 0x20000)) {
            right = 1;
        }
    } else {
        if (UIInput_Pressed(gUIPadState, 0x1) || UIInput_Pressed(gUIPadState, 0x4000)) {
            up = 1;
        } else if (UIInput_Pressed(gUIPadState, 0x2) || UIInput_Pressed(gUIPadState, 0x8000)) {
            down = 1;
        }
        if (UIInput_Pressed(gUIPadState, 0x4) || UIInput_Pressed(gUIPadState, 0x10000)) {
            left = 1;
        } else if (UIInput_Pressed(gUIPadState, 0x8) || UIInput_Pressed(gUIPadState, 0x20000)) {
            right = 1;
        }
    }

    // Step the row index (+0xC) by one, repeating until a selectable cell is found.
    if (down) {
        u8* list = *(u8**)(grid + 0x4);
        s32 count = list ? fn_8019555C(list) : 0;
        u8* cell;
        do {
            s32 v = *(s32*)(grid + 0xC) + 1;
            *(s32*)(grid + 0xC) = v;
            if (v >= count) {
                if (*(u32*)(grid + 0x0) & 2) {
                    *(s32*)(grid + 0xC) = 0;
                } else {
                    *(s32*)(grid + 0xC) = count - 1;
                }
            }
            cell = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        } while (cell == NULL || !(*(u32*)(cell + 0x64) & 1));
    } else if (up) {
        u8* list = *(u8**)(grid + 0x4);
        s32 count = list ? fn_8019555C(list) : 0;
        u8* cell;
        do {
            s32 v = *(s32*)(grid + 0xC) - 1;
            *(s32*)(grid + 0xC) = v;
            if (v < 0) {
                if (*(u32*)(grid + 0x0) & 2) {
                    *(s32*)(grid + 0xC) = count - 1;
                } else {
                    *(s32*)(grid + 0xC) = 0;
                }
            }
            cell = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        } while (cell == NULL || !(*(u32*)(cell + 0x64) & 1));
    }

    // Step the column index (+0x10) within the current row.
    if (left) {
        u8* list = *(u8**)(grid + 0x4);
        s32 count = 0;
        if (list != NULL) {
            u8* row = *Slot(list, *(s32*)(grid + 0xC));
            if (row != NULL) {
                count = fn_8019555C(row);
            }
        }
        u8* cell;
        do {
            s32 v = *(s32*)(grid + 0x10) - 1;
            *(s32*)(grid + 0x10) = v;
            if (v < 0) {
                if (*(u32*)(grid + 0x0) & 4) {
                    *(s32*)(grid + 0x10) = count - 1;
                } else {
                    *(s32*)(grid + 0x10) = 0;
                }
            }
            cell = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        } while (cell == NULL || !(*(u32*)(cell + 0x64) & 1));
    } else if (right) {
        u8* list = *(u8**)(grid + 0x4);
        s32 count = 0;
        if (list != NULL) {
            u8* row = *Slot(list, *(s32*)(grid + 0xC));
            if (row != NULL) {
                count = fn_8019555C(row);
            }
        }
        u8* cell;
        do {
            s32 v = *(s32*)(grid + 0x10) + 1;
            *(s32*)(grid + 0x10) = v;
            if (v >= count) {
                if (*(u32*)(grid + 0x0) & 4) {
                    *(s32*)(grid + 0x10) = 0;
                } else {
                    *(s32*)(grid + 0x10) = count - 1;
                }
            }
            cell = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        } while (cell == NULL || !(*(u32*)(cell + 0x64) & 1));
    }

    // Selection changed: unselect the previous cell, select the new one.
    s32 prevX = *(s32*)(grid + 0x14);
    if (prevX != *(s32*)(grid + 0xC) || *(s32*)(grid + 0x18) != *(s32*)(grid + 0x10)) {
        if (prevX > -1) {
            s32 prevY = *(s32*)(grid + 0x18);
            if (prevY > -1) {
                u8* prev = GridCell(grid, prevX, prevY);
                if (prev != NULL) {
                    UIPlayAnim(prev, 0xF5A9CE6Cu);
                }
            }
        }
        u8* sel = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        if (sel != NULL) {
            UIPlayAnim(sel, 0x705598E1u);
        }
        *(s32*)(grid + 0x14) = *(s32*)(grid + 0xC);
        *(s32*)(grid + 0x18) = *(s32*)(grid + 0x10);
    }

    // Direction animations on the current cell.
    u8* cur = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
    if (cur != NULL && *(s32*)(cur + 0x60) != 4) {
        if (left) {
            UIPlayAnim(cur, 0x3AB57627u);
        } else if (right) {
            UIPlayAnim(cur, 0xD1993CBFu);
        }
        if (up) {
            UIPlayAnim(cur, 0x82091142u);
        } else if (down) {
            UIPlayAnim(cur, 0x69255BDAu);
        }
    }

    // Tick the current cell.
    u8* tick = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
    if (tick != NULL) {
        (*(VFnF32*)(*(u8**)(tick + 0x138) + 0x28))(tick, dt);
    }

    // Only the owning screen reacts to the confirm button.
    u8* active = *(u8**)((u8*)gScreenSets + 0x74);
    if (active != NULL && *(u8**)(active + 0xBC) != grid) {
        return 0;
    }
    if (UIInput_Pressed(gUIPadState, 0x40)) {
        u8* confirm = GridCell(grid, *(s32*)(grid + 0xC), *(s32*)(grid + 0x10));
        if (confirm != NULL) {
            UIPlayAnim(confirm, 0x43D82AB2u);
        }
    }
    return 0;
}
}

// 0x8019A9D4
extern "C" u32 UIActivationGrid_GetIndex(u8* a3) {
    u32 size = *(u32*)(a3 + 0xC);
    u32 stride = *(u32*)(a3 + 0x8);
    return *(u32*)(a3 + 0x10) + size * stride;
}

extern "C" {
// 0x8019A9EC
void UIActivationGrid_SetIndex(u8* arg0, s32 arg1) {
    s32 d = *(s32*)(arg0 + 0x8);
    if (d != 0) {
        *(s32*)(arg0 + 0xC) = arg1 / d;
        *(s32*)(arg0 + 0x10) = arg1 % d;
    }
}
}

// 0x8019AA10
// When a4 is 0 sets bit 0x10 of the flags at +0x0; otherwise clears it. Returns 0.
extern "C" s32 UIActivationGrid_SetEnabledFlag(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x0);
    if (a4 == 0) {
        flags |= 0x10u;
    } else {
        flags &= ~0x10u;
    }
    *(u32*)(a3 + 0x0) = flags;
    return 0;
}

extern "C" {
// 0x8019AA3C
void UIActivationGrid_Select(u8* arg0, s32 arg1, s32 arg2) {
    s32 cur_y = *(s32*)(arg0 + 0x10);
    s32 old_x;
    u8* a3;

    if (cur_y != arg2 || *(s32*)(arg0 + 0xC) != arg1) {
        u8* cell = NULL;
        u8* sub = NULL;
        u8* spr = NULL;
        old_x = *(s32*)(arg0 + 0xC);
        if (fn_8019555C(*(u8**)(arg0 + 0x4)) > old_x) {
            cell = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x4), old_x);
        }
        if (cell == NULL) {
            UILogDebugf("UIActivationGrid : index (%d,%d) not valid ...\n", old_x, cur_y);
            spr = NULL;
        } else {
            if (fn_8019555C(cell) > cur_y) {
                sub = StridedArray_GetAt(cell, cur_y);
            }
            if (sub == NULL) {
                UILogDebugf("UIActivationGrid : index (%d,%d) not valid ...\n", old_x, 0);  // 2nd %d: r5 clobbered by earlier calls, passed 0
                spr = NULL;
            } else {
                spr = *(u8**)sub;
            }
        }
        if (spr != NULL) {
            UIPlayAnim(spr, 0xF5A9CE6CU);
        }

        *(s32*)(arg0 + 0x18) = cur_y;
        *(s32*)(arg0 + 0x14) = old_x;
        *(s32*)(arg0 + 0xC) = arg1;
        *(s32*)(arg0 + 0x10) = arg2;

        cell = NULL;
        sub = NULL;
        if (fn_8019555C(*(u8**)(arg0 + 0x4)) > arg1) {
            cell = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x4), arg1);
        }
        if (cell == NULL) {
            UILogDebugf("UIActivationGrid : index (%d,%d) not valid ...\n", arg1, arg2);
            a3 = NULL;
        } else {
            if (fn_8019555C(cell) > arg2) {
                sub = StridedArray_GetAt(cell, arg2);
            }
            if (sub == NULL) {
                UILogDebugf("UIActivationGrid : index (%d,%d) not valid ...\n", arg1, 0);  // 2nd %d: r5 clobbered by earlier calls, passed 0
                a3 = NULL;
            } else {
                a3 = *(u8**)sub;
            }
        }
        if (a3 != NULL) {
            UIPlayAnim(a3, 0x705598E1U);
        }
    }
}
}

#include <string.h>
#include "revolution.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32    UIActivationGrid_SetEnabledFlag(u8* widget, s32 a);                           // 0x8019AA10
}

extern "C" {
// 0x8018F2BC
// Script callback: enables or disables the activation grid of the current screen's active widget.
// Logs when there is no active screen set, no screen widgets or the widget has no grid (+0x144).
void UIActivationGrid_SetEnabled(u32 /*0x06*/ a0) {
    if (ScreenSetsCurrent(gScreenSets) == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return;
    }
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    u8* el;
    if (set == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        el = NULL;
    } else {
        s32 count = *(s32*)(set + 0x60);
        if (count <= 0) {
            UILogDebugf(gUIStringBlock + 0x14C);
            el = NULL;
        } else {
            el = *(u8**)(set + count * 4 + 0x3C);
            if (el == NULL) {
                UIDebugLog(gUIStringBlock + 0x170);
                el = NULL;
            }
        }
    }
    if (el != NULL) {
        if (*(u8**)(el + 0x144) == NULL) {
            UILogDebugf(gUIStringBlock + 0x190);
            return;
        }
        UIActivationGrid_SetEnabledFlag(*(u8**)(el + 0x144), a0);
    }
}
}
