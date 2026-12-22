#include "types.h"
#include <string.h>
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

void        UISetProgress(void* obj, f32 t);               // 0x801A....

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)
}

typedef void (*VFn)(void*);

typedef void (*VFnI)(void*, s32);

typedef void (*VFnII)(void*, s32, s32);

typedef void (*VFnF)(void*, f32);

extern "C" {
u8*     StridedArray_GetAt(u8* list, s32 index);                     // 0x8019552C (leaf)

s32    fn_8019555C(u8* list);                                // 0x8019555C (leaf)

s32    Thunk_UIList_Realloc(u8* list, void* item);                     // 0x80195564 (list append)

void   UIList_RemoveAt(u8* list, s32 index);                     // 0x80195570 (list remove)

s32 UIRenderModule_PushMatrix(void* gx, void* mat, f32 t);                // 0x80196678

s32    UIRenderModule_PopMatrix(u8* a3);                                  // 0x80196B10 (leaf)

s32 UIElement_Update(u8* arg0, f32 farg0);                        // 0x8019B6CC (UI element base update)

void UIElement_UpdateTransform(void*);  // 0x8019C348

u8*    UIGraphic_Create(s32 kind);                                // 0x8019F9B8 (UI element factory)

f32    UIImage_GetWidth(u8* a3);                                  // 0x801A0DF0 (leaf)

f32    UIImage_GetScaledWidth(u8* a3);                                  // 0x801A0DF8 (leaf)

f32    UIImage_GetHeight(u8* a3);                                  // 0x801A0E08 (leaf)

s32 UIImage_SetRect(u8* obj, f32* box);                     // 0x801A0E10

s32    UIImage_GetRect(void* obj, f32* out);                     // 0x801A11C4

extern const char lbl_80383190[];   // 0x80383190 (string)

extern const char lbl_803831B8[];   // 0x803831B8 (string)

extern const char lbl_803831F0[];   // 0x803831F0 (string)

extern const char lbl_8038321C[];   // 0x8038321C (string)

extern const char lbl_80383248[];   // 0x80383248 (string)

extern void* gUiRenderModule;          // 0x805FB658 (global render object)

extern f32 lbl_805FF9EC;            // 0x805FF9EC (0.999999f)
}

extern f32 lbl_805FF8A0;                                        // 0x805FF8A0 (float constant read on the miss path)

extern "C" {
extern f32 lbl_805FF9F0;

extern f32 lbl_805FFA04;
}

extern "C++" void* gUIPadState;    // 0x805FB670 (pad state)

BOOL UIInput_Pressed(void* obj, u32 mask);   // 0x801982A8 (C++ linkage)

BOOL UIInput_Repeated(void* obj, u32 mask);   // 0x801982E4 (C++ linkage)

extern "C" {
void  UIPlayAnim(void* el, u32 anim);                     // 0x8019BE40
}

extern "C" f32 UISlider_GetValueImpl(u8* a3);  // 0x801A4018

extern "C" {
void UISlider_StepValue(u8* arg0, s32 arg1);  // 0x801A408C
}

extern "C" f32 UISlider_GetNormalizedValueImpl(u8* a3);  // 0x801A4034

extern "C" f32 UISlider_GetShownValue(u8* a3);  // 0x801A4084

extern "C" s32 UISlider_SetMinValueImpl(u8* a3, f32 f1);  // 0x801A403C

extern "C" f32 UISlider_GetMinValueImpl(u8* a3);  // 0x801A4048

extern "C" s32 UISlider_SetMaxValueImpl(u8* a3, f32 f1);  // 0x801A4050

extern "C" f32 UISlider_GetMaxValueImpl(u8* a3);  // 0x801A405C

extern "C" s32 UISlider_SetIncValueImpl(u8* a3, f32 f1);  // 0x801A4064

extern "C" f32 UISlider_GetIncValueImpl(u8* a3);  // 0x801A4070

extern "C" {
s32 UISlider_LayoutGraphics(u8* arg0);  // 0x801A413C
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

// Slider (type 3).
static u8* FindSlider(u32 hash) {
    u8* el = FindElementD(hash);
    if (el == NULL) return NULL;
    if (*(s32*)(el + 0x60) != 3) {
        UIDebugLog(gUIStringBlock + 0x530, FormatHashString(hash));
        return NULL;
    }
    return el;
}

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

extern "C" {
// Shared slider lookup: the screen set's element for hash, or NULL (logs the failure).
static u8* UISlider_FindElement(u32 hash) {
    void* scr = ScreenSetsCurrent(gScreenSets);
    if (scr == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return NULL;
    }
    u8* e = (u8*)ScreenSetFindElement(scr, hash);
    if (e == NULL) {
        UILogDebugf(gUIStringBlock + 0x238, FormatHashString(hash));
    }
    return e;
}

// Logs a slider element whose type (+0x60) is not 3.
static void UISlider_LogBadType(u32 hash) {
    UIDebugLog(gUIStringBlock + 0x530, FormatHashString(hash));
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
// 0x80192358
void UISlider_SetValue(u32 a0, f32 a1) {
    u8* el = FindSlider(a0);
    if (el != NULL) UISetProgress(el, a1);
}

// 0x80192424
void UISlider_SetValue_Int(u32 a0, s32 a1) {
    u8* el = FindSlider(a0);
    if (el != NULL) UISetProgress(el, (f32)a1);
}

// 0x80192508
f32 UISlider_GetValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0.0f;
    if (*(s32*)(e + 0x60) == 3) return UISlider_GetValueImpl(e);
    UISlider_LogBadType(a0);
    return 0.0f;
}

// 0x801925D0
s32 UISlider_GetValue_Int(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0;
    if (*(s32*)(e + 0x60) == 3) return (s32)UISlider_GetValueImpl(e);
    UISlider_LogBadType(a0);
    return 0;
}

// 0x801926A4
void UISlider_IncValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_StepValue(e, 1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80192764
// Steps a slider down (UISlider_StepValue with 0). Slider type 3 only.
void UISlider_DecValue(u32 a0) {
    u8* el = UIFindTypedElement(a0, 3, gUIStringBlock + 0x530);
    if (el != NULL) {
        UISlider_StepValue(el, 0);
    }
}

// 0x80192824
f32 UISlider_GetNormalizedValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0.0f;
    if (*(s32*)(e + 0x60) == 3) return UISlider_GetNormalizedValueImpl(e);
    UISlider_LogBadType(a0);
    return 0.0f;
}

// 0x801928EC
f32 UISlider_GetNormalizedCurrentValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0.0f;
    if (*(s32*)(e + 0x60) == 3) return UISlider_GetShownValue(e);
    UISlider_LogBadType(a0);
    return 0.0f;
}

// 0x801929B4
void UISlider_SetMinValue(u32 a0, f32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetMinValueImpl(e, a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80192A80
void UISlider_SetMinValue_Int(u32 a0, s32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetMinValueImpl(e, (f32)a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80192B64
f32 UISlider_GetMinValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0.0f;
    if (*(s32*)(e + 0x60) == 3) return UISlider_GetMinValueImpl(e);
    UISlider_LogBadType(a0);
    return 0.0f;
}

// 0x80192C2C
s32 UISlider_GetMinValue_Int(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0;
    if (*(s32*)(e + 0x60) == 3) return (s32)UISlider_GetMinValueImpl(e);
    UISlider_LogBadType(a0);
    return 0;
}

// 0x80192D00
void UISlider_SetMaxValue(u32 a0, f32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetMaxValueImpl(e, a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80192DCC
void UISlider_SetMaxValue_Int(u32 a0, s32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetMaxValueImpl(e, (f32)a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80192EB0
f32 UISlider_GetMaxValue(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0.0f;
    if (*(s32*)(e + 0x60) == 3) return UISlider_GetMaxValueImpl(e);
    UISlider_LogBadType(a0);
    return 0.0f;
}

// 0x80192F78
s32 UISlider_GetMaxValue_Int(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0;
    if (*(s32*)(e + 0x60) == 3) return (s32)UISlider_GetMaxValueImpl(e);
    UISlider_LogBadType(a0);
    return 0;
}

// 0x8019304C
void UISlider_SetIncValue(u32 a0, f32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetIncValueImpl(e, a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x80193118
void UISlider_SetIncValue_Int(u32 a0, s32 a1) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return;
    if (*(s32*)(e + 0x60) == 3) {
        UISlider_SetIncValueImpl(e, (f32)a1);
    } else {
        UISlider_LogBadType(a0);
    }
}

// 0x801931FC
// Returns the slider's increment step (UISlider_GetIncValueImpl), or the constant lbl_805FF8A0 on a miss.
f32 UISlider_GetIncValue(u32 a0) {
    u8* el = UIFindTypedElement(a0, 3, gUIStringBlock + 0x530);
    if (el == NULL) {
        return lbl_805FF8A0;
    }
    return UISlider_GetIncValueImpl(el);
}

// 0x801932C4
s32 UISlider_GetIncValue_Int(u32 a0) {
    u8* e = UISlider_FindElement(a0);
    if (e == NULL) return 0;
    if (*(s32*)(e + 0x60) == 3) return (s32)UISlider_GetIncValueImpl(e);
    UISlider_LogBadType(a0);
    return 0;
}

// 0x801A3798
// Per-frame update of a container element: base update, forwards state bits 0x10/0x20 to itself
// (second-vtable slot 0x30), then updates each child in the list at +0x15C (forwarding the bits,
// copying the 4-float rect at +0x80 when the child has bits 0x38). Returns 0.
s32 UISlider_Update(u8* arg0, f32 farg0) {
    s32 mask = 0;
    UIElement_Update(arg0, farg0);
    if (*(s32*)(arg0 + 0x64) & 0x10) {
        mask = 0x10;
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
    }
    if (*(s32*)(arg0 + 0x64) & 0x20) {
        mask |= 0x20;
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x20);
    }
    UIRenderModule_PushMatrix(gUiRenderModule, arg0 + 0xF0, farg0);
    u8* list = *(u8**)(arg0 + 0x15C);
    s32 count = fn_8019555C(list);
    for (s32 i = 0; i < count; i++) {
        u8* ent = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x15C), i);
        if (mask != 0) {
            (*(VFnI*)(*(u8**)(ent + 0x138) + 0x2C))(ent, mask);
        }
        if (*(s32*)(ent + 0x64) & 0x38) {
            *(f32*)(ent + 0x80) = *(f32*)(arg0 + 0x80);
            *(f32*)(ent + 0x84) = *(f32*)(arg0 + 0x84);
            *(f32*)(ent + 0x88) = *(f32*)(arg0 + 0x88);
            *(f32*)(ent + 0x8C) = *(f32*)(arg0 + 0x8C);
            (*(VFnF*)(*(u8**)(ent + 0x138) + 0x18))(ent, farg0);
            (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x38);
        }
    }
    UIRenderModule_PopMatrix((u8*)gUiRenderModule);
    return 0;
}

// 0x801A3910
// Collects child pointers into the out list (arg1: count at +4, pointer array at +8): every child
// whose type is not 2, type-2 children unless flag 0x20000 is set, and (again) every child when the
// fraction at +0x140 has reached ~1.0. Returns 0.
s32 UISlider_CollectChildren(u8* arg0, u8* arg1) {
    f32 full = lbl_805FF9EC;
    s32 count = fn_8019555C(*(u8**)(arg0 + 0x15C));
    for (s32 i = 0; i < count; i++) {
        u8* ent = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x15C), i);
        if (*(u32*)ent != 2u) {
            s32 n = *(s32*)(arg1 + 4);
            (*(u8***)(arg1 + 8))[n] = ent;
            *(s32*)(arg1 + 4) = n + 1;
        } else if (!(*(s32*)(arg0 + 0x64) & 0x20000)) {
            s32 n = *(s32*)(arg1 + 4);
            (*(u8***)(arg1 + 8))[n] = ent;
            *(s32*)(arg1 + 4) = n + 1;
        }
        if (*(f32*)(arg0 + 0x140) >= full) {
            s32 n = *(s32*)(arg1 + 4);
            (*(u8***)(arg1 + 8))[n] = ent;
            *(s32*)(arg1 + 4) = n + 1;
        }
    }
    return 0;
}

// 0x801A3A28
// UISlider input: polls pad directions and nudges the slider value (+0x140, 0..1 between the
// min/max at +0x14C/+0x150) by the step at +0x154, then plays the matching arrow animations.
// Only active when flag 0x40000 is set; the +0x98 test restricts it to one axis.
s32 UISlider_HandleInput(u8* arg0) {
    s32 var_r31 = 0;
    s32 var_r30 = 0;
    s32 var_r29 = 0;
    s32 var_r28 = 0;
    if (!(*(s32*)(arg0 + 0x64) & 0x40000)) {
        return 0;
    }
    ReadDirs((*(s32*)(arg0 + 0x64) & 0x100) != 0, &var_r31, &var_r30, &var_r29, &var_r28);
    if (*(f32*)(arg0 + 0x98) != lbl_805FF9F0) {
        var_r31 = 0;
        var_r30 = 0;
    } else {
        var_r29 = 0;
        var_r28 = 0;
    }
    f32 minV = *(f32*)(arg0 + 0x14C);
    f32 cur = minV + *(f32*)(arg0 + 0x140) * (*(f32*)(arg0 + 0x150) - minV);
    if (var_r29 != 0 || var_r30 != 0) {
        cur -= *(f32*)(arg0 + 0x154);
        if (cur < *(f32*)(arg0 + 0x14C)) {
            cur = *(f32*)(arg0 + 0x14C);
        }
        f32 lo = *(f32*)(arg0 + 0x14C);
        if (cur < lo) {
            cur = lo;
        } else {
            f32 hi = *(f32*)(arg0 + 0x150);
            if (cur > hi) {
                cur = hi;
            }
        }
        f32 hi2 = *(f32*)(arg0 + 0x150);
        f32 lo2 = *(f32*)(arg0 + 0x14C);
        if (hi2 != lo2) {
            *(f32*)(arg0 + 0x140) = (cur - lo2) / (hi2 - lo2);
        } else {
            UILogDebugf("UISlider : min/max range = 0.0f ...\n");
        }
        UIPlayAnim(arg0, 0x3AB57627U);  // "xDEc"
        UIPlayAnim(arg0, 0x82091142U);  // "yDEc"
    } else if (var_r28 != 0 || var_r31 != 0) {
        f32 hi = *(f32*)(arg0 + 0x150);
        cur += *(f32*)(arg0 + 0x154);
        if (cur > hi) {
            cur = hi;
        }
        f32 lo = *(f32*)(arg0 + 0x14C);
        if (cur < lo) {
            cur = lo;
        } else {
            f32 hi3 = *(f32*)(arg0 + 0x150);
            if (cur > hi3) {
                cur = hi3;
            }
        }
        f32 hi2 = *(f32*)(arg0 + 0x150);
        f32 lo2 = *(f32*)(arg0 + 0x14C);
        if (hi2 != lo2) {
            *(f32*)(arg0 + 0x140) = (cur - lo2) / (hi2 - lo2);
        } else {
            UILogDebugf("UISlider : min/max range = 0.0f ...\n");
        }
        UIPlayAnim(arg0, 0xD1993CBFU);  // "XINC"
        UIPlayAnim(arg0, 0x69255BDAU);
    }
    return 0;
}

// 0x801A3D84
// Loads a slider graphic of the given type (0..5): creates an element, sets it up with the two
// extra args (second-vtable slot 0x44), tags it with the type, appends it to the list at +0x15C
// (types 3..5 also become the fill element at +0x160), re-lays out and shows it (slot 0x2C, 0x28).
// Returns -1 on a bad type, else 0.
s32 UISlider_CreateGraphic(u8* arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8* sp8;
    if (arg1 < 0 || arg1 >= 6) {
        UIDebugLog(lbl_803831B8, arg1);
        return -1;
    }
    sp8 = UIGraphic_Create(0);
    (*(VFnII*)(*(u8**)(sp8 + 0x138) + 0x44))(sp8, arg2, arg3);
    *(s32*)sp8 = arg1;
    if (arg1 >= 3) {
        if (arg1 >= 6) {
            UIDebugLog(lbl_803831F0, arg1);
            return -1;
        }
        *(u8**)(arg0 + 0x160) = sp8;
    } else if (arg1 < 0) {
        UIDebugLog(lbl_803831F0, arg1);
        return -1;
    }
    Thunk_UIList_Realloc(*(u8**)(arg0 + 0x15C), &sp8);
    UISlider_LayoutGraphics(arg0);
    (*(VFnI*)(*(u8**)(sp8 + 0x138) + 0x2C))(sp8, 0x28);
    return 0;
}

// 0x801A3E9C
// Unloads the slider graphic of the given type (0..5): finds it in the list at +0x15C, calls its
// slot 0x14 (second vtable), removes it and clears the fill element at +0x160 for types 3..5.
// Returns -1 on a bad type, else 0 (logging when no such graphic is loaded).
s32 UISlider_UnloadGraphic(u8* arg0, s32 arg1) {
    if (arg1 < 0 || arg1 >= 6) {
        UIDebugLog(lbl_803831B8, arg1);
        return -1;
    }
    s32 count = fn_8019555C(*(u8**)(arg0 + 0x15C));
    for (s32 i = 0; i < count; i++) {
        u8* ent = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x15C), i);
        if ((u32)arg1 == *(u32*)ent) {
            (*(VFn*)(*(u8**)(ent + 0x138) + 0x14))(ent);
            UIList_RemoveAt(*(u8**)(arg0 + 0x15C), i);
            if (arg1 < 6 && arg1 >= 3) {
                *(s32*)(arg0 + 0x160) = 0;
            }
            return 0;
        }
    }
    UILogDebugf(lbl_8038321C, arg1);
    return 0;
}
}

// 0x801A4018
// Returns the float at +0x14C plus the float at +0x140 times (the float at +0x150 minus the float at +0x14C).
extern "C" f32 UISlider_GetValueImpl(u8* a3) {
    f32 lo = *(f32*)(a3 + 0x14C);
    f32 hi = *(f32*)(a3 + 0x150);
    return lo + *(f32*)(a3 + 0x140) * (hi - lo);
}

// 0x801A4034
// Returns the float at +0x140.
extern "C" f32 UISlider_GetNormalizedValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x140);
}

// 0x801A403C
// Stores f1 at +0x14C; returns 0.
extern "C" s32 UISlider_SetMinValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x14C) = f1;
    return 0;
}

// 0x801A4048
// Returns the float at +0x14C.
extern "C" f32 UISlider_GetMinValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x14C);
}

// 0x801A4050
// Stores f1 at +0x150; returns 0.
extern "C" s32 UISlider_SetMaxValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x150) = f1;
    return 0;
}

// 0x801A405C
// Returns the float at +0x150.
extern "C" f32 UISlider_GetMaxValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x150);
}

// 0x801A4064
// Stores f1 at +0x154; returns 0.
extern "C" s32 UISlider_SetIncValueImpl(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x154) = f1;
    return 0;
}

// 0x801A4070
// Returns the float at +0x154.
extern "C" f32 UISlider_GetIncValueImpl(u8* a3) {
    return *(f32*)(a3 + 0x154);
}

// 0x801A4078
// Stores f1 at +0x158; returns 0.
extern "C" s32 UISlider_SetEaseSpeed(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x158) = f1;
    return 0;
}

// 0x801A4084
// Returns the float at +0x144.
extern "C" f32 UISlider_GetShownValue(u8* a3) {
    return *(f32*)(a3 + 0x144);
}

extern "C" {
// 0x801A408C
// Recomputes the progress fraction at +0x140 from itself: value = lo + frac * (hi - lo) plus the
// step at +0x154 (negated when flag is 0), clamped to [lo, hi] (+0x14C, +0x150), then mapped back
// to 0..1. Logs when the range is empty.
void UISlider_StepValue(u8* arg0, s32 arg1) {
    f32 lo = *(f32*)(arg0 + 0x14C);
    f32 hi = *(f32*)(arg0 + 0x150);
    f32 step = *(f32*)(arg0 + 0x154);
    f32 v = lo + *(f32*)(arg0 + 0x140) * (hi - lo);
    if (arg1 == 0) {
        step = step * -1.0f;
    }
    v = v + step;
    if (v > *(f32*)(arg0 + 0x150)) {
        v = *(f32*)(arg0 + 0x150);
    } else if (v < *(f32*)(arg0 + 0x14C)) {
        v = *(f32*)(arg0 + 0x14C);
    }
    if (v < *(f32*)(arg0 + 0x14C)) {
        v = *(f32*)(arg0 + 0x14C);
    } else if (v > *(f32*)(arg0 + 0x150)) {
        v = *(f32*)(arg0 + 0x150);
    }
    hi = *(f32*)(arg0 + 0x150);
    lo = *(f32*)(arg0 + 0x14C);
    if (hi != lo) {
        *(f32*)(arg0 + 0x140) = (v - lo) / (hi - lo);
        return;
    }
    UILogDebugf(lbl_80383190);
}

// 0x801A413C
// Lays out every graphic in the list at +0x15C by its type at +0: sets scale (+0x74..0x7C),
// offset (+0x68..0x6C) and mode (+0x70). Types 1/2 scale from the fill element at +0x160, type 3
// and 4 also store a scale factor at +0x164, type 5 is unsupported (logged). Returns -1 on an
// unknown type, else 0 (also 0 when there is no fill element).
s32 UISlider_LayoutGraphics(u8* arg0) {
    u8* fill = *(u8**)(arg0 + 0x160);
    if (fill == NULL) {
        return 0;
    }
    s32 count = fn_8019555C(*(u8**)(arg0 + 0x15C));
    for (s32 i = 0; i < count; i++) {
        u8* ent = *(u8**)StridedArray_GetAt(*(u8**)(arg0 + 0x15C), i);
        s32 type = *(s32*)ent;
        switch (type) {
        case 0:
            *(f32*)(ent + 0x74) = 1.0f;
            *(f32*)(ent + 0x78) = 1.0f;
            *(f32*)(ent + 0x7C) = 1.0f;
            *(f32*)(ent + 0x68) = 0.0f;
            *(f32*)(ent + 0x6C) = 0.0f;
            *(f32*)(ent + 0x70) = 5.0f;
            break;
        case 1: {
            f32 sy = *(f32*)(fill + 0x78);
            *(f32*)(ent + 0x78) = sy;
            f32 h = UIImage_GetHeight(ent);
            f32 w = UIImage_GetWidth(ent);
            *(f32*)(ent + 0x74) = ((1.0f / sy) * w) / h;
            *(f32*)(ent + 0x7C) = 1.0f;
            if (*(s32*)(arg0 + 0x160) != 0) {
                *(f32*)(ent + 0x68) = 1.0f + UIImage_GetScaledWidth(ent);
            } else {
                *(f32*)(ent + 0x68) = 0.0f;
            }
            *(f32*)(ent + 0x6C) = 0.0f;
            *(f32*)(ent + 0x70) = 3.0f;
            break;
        }
        case 2: {
            f32 sy = *(f32*)(fill + 0x78);
            *(f32*)(ent + 0x78) = sy;
            f32 h = UIImage_GetHeight(ent);
            f32 w = UIImage_GetWidth(ent);
            *(f32*)(ent + 0x74) = ((1.0f / sy) * w) / h;
            *(f32*)(ent + 0x7C) = 1.0f;
            if (*(s32*)(arg0 + 0x160) != 0) {
                *(f32*)(ent + 0x68) = UIImage_GetScaledWidth(*(u8**)(arg0 + 0x160)) - 1.0f;
            } else {
                *(f32*)(ent + 0x68) = 0.0f;
            }
            *(f32*)(ent + 0x6C) = 0.0f;
            *(f32*)(ent + 0x70) = 3.0f;
            break;
        }
        case 3:
            *(f32*)(ent + 0x74) = 1.0f;
            *(f32*)(ent + 0x78) = 1.0f;
            *(f32*)(ent + 0x7C) = 1.0f;
            *(f32*)(ent + 0x68) = 0.0f;
            *(f32*)(ent + 0x6C) = 0.0f;
            *(f32*)(ent + 0x70) = 4.0f;
            *(f32*)(arg0 + 0x164) = 1.0f;
            break;
        case 5:
            *(f32*)(ent + 0x70) = 2.0f;
            UILogDebugf(lbl_80383248);
            break;
        case 4: {
            f32 sy = *(f32*)(arg0 + 0x78);
            *(f32*)(ent + 0x78) = sy;
            f32 k = sy / UIImage_GetHeight(ent);
            *(f32*)(ent + 0x74) = UIImage_GetWidth(ent) * k;
            *(f32*)(ent + 0x7C) = 1.0f;
            f32 sy2 = *(f32*)(ent + 0x78);
            f32 r = sy2 / UIImage_GetHeight(ent);
            *(f32*)(ent + 0x74) = r;
            *(f32*)(ent + 0x78) = 1.0f;
            *(f32*)(ent + 0x7C) = 1.0f;
            *(f32*)(ent + 0x68) = 0.0f;
            *(f32*)(ent + 0x6C) = 0.0f;
            *(f32*)(ent + 0x70) = 0.0f;
            *(f32*)(arg0 + 0x164) = r;
            break;
        }
        default:
            UIDebugLog(lbl_803831F0, type);
            return -1;
        }
    }
    return 0;
}

// 0x801A4414
// Per-frame slider update: eases the shown value at +0x144 toward the target at +0x140 (speed +0x158,
// instant unless flag 0x80000), pushes it to the fill element at +0x160 (scale and rect), shows the
// element (second-vtable slot 0x2C, 0x10) and runs the container update. Returns 0.
s32 UISliderFill_Update(u8* arg0, f32 farg0) {
    f32 cur = *(f32*)(arg0 + 0x144);
    f32 tgt = *(f32*)(arg0 + 0x140);
    if (cur == tgt) {
        UISlider_Update(arg0, farg0);
        *(f32*)(arg0 + 0x148) = *(f32*)(arg0 + 0x140);
        return 0;
    }
    if (*(s32*)(arg0 + 0x64) & 0x80000) {
        if (cur < tgt) {
            f32 n = cur + farg0 * *(f32*)(arg0 + 0x158);
            *(f32*)(arg0 + 0x144) = n;
            if (n > tgt) {
                *(f32*)(arg0 + 0x144) = tgt;
            }
        } else if (cur > tgt) {
            f32 n = cur - farg0 * *(f32*)(arg0 + 0x158);
            *(f32*)(arg0 + 0x144) = n;
            if (n < tgt) {
                *(f32*)(arg0 + 0x144) = tgt;
            }
        }
    } else {
        *(f32*)(arg0 + 0x144) = tgt;
    }
    u8* fill = *(u8**)(arg0 + 0x160);
    if (fill != NULL) {
        *(f32*)(fill + 0x74) = *(f32*)(arg0 + 0x144) * *(f32*)(arg0 + 0x164);
        f32 out[4];
        f32 box[4];
        UIImage_GetRect(*(u8**)(arg0 + 0x160), out);
        f32 v = *(f32*)(arg0 + 0x144);
        out[3] = v;
        box[0] = out[0];
        box[1] = out[1];
        box[2] = out[2];
        box[3] = v;
        UIImage_SetRect(*(u8**)(arg0 + 0x160), box);
        UIElement_UpdateTransform(*(u8**)(arg0 + 0x160));
    }
    (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x10);
    UISlider_Update(arg0, farg0);
    return 0;
}

// 0x801A4558
// Moves the current value (+0x144) toward the target (+0x140) at rate +0x158 scaled by dt,
// then pushes the result into the linked object (+0x160) and fires the vtable slot at +0x138.
s32 UISliderEased_Update(u8* arg0, f32 farg0) {
    f32 cur;
    f32 target;
    f32 f0;
    f32 t;
    f32 u;
    f32 v;
    u8* r3;

    UISlider_Update(arg0, farg0);
    cur = *(f32*)(arg0 + 0x144);
    target = *(f32*)(arg0 + 0x140);
    if (cur == target) {
        *(f32*)(arg0 + 0x148) = target;
        return 0;
    }
    if (*(s32*)(arg0 + 0x64) & 0x80000) {
        if (cur < target) {
            f0 = cur + farg0 * *(f32*)(arg0 + 0x158);
            *(f32*)(arg0 + 0x144) = f0;
            if (f0 > target) {
                *(f32*)(arg0 + 0x144) = target;
            }
        } else if (cur > target) {
            f0 = cur - farg0 * *(f32*)(arg0 + 0x158);
            *(f32*)(arg0 + 0x144) = f0;
            if (f0 < target) {
                *(f32*)(arg0 + 0x144) = target;
            }
        }
    } else {
        *(f32*)(arg0 + 0x144) = target;
    }
    r3 = *(u8**)(arg0 + 0x160);
    if (r3 != NULL) {
        if (*(f32*)(arg0 + 0x98) != lbl_805FF9F0) {
            t = *(f32*)(arg0 + 0x68) + *(f32*)(arg0 + 0x74);
            t = t - *(f32*)(arg0 + 0x68);
            u = *(f32*)(arg0 + 0x144) * t;
            u = *(f32*)(arg0 + 0x68) + u;
            v = lbl_805FFA04 * *(f32*)(r3 + 0x74);
            u = u - v;
            *(f32*)(r3 + 0x68) = u;
        } else {
            t = *(f32*)(arg0 + 0x6C) + *(f32*)(arg0 + 0x78);
            t = t - *(f32*)(arg0 + 0x6C);
            u = *(f32*)(arg0 + 0x144) * t;
            u = *(f32*)(arg0 + 0x6C) + u;
            v = lbl_805FFA04 * *(f32*)(r3 + 0x78);
            u = u - v;
            *(f32*)(r3 + 0x6C) = u;
        }
        UIElement_UpdateTransform(r3);
    }
    {
        u8* vt = *(u8**)(arg0 + 0x138);
        ((void (*)(u8*, s32))*(void**)(vt + 0x2C))(arg0, 0x10);
    }
    return 0;
}

// 0x801A46B4
// A method (vtable gUISliderPalleteMapTypeVtable +0x10): passes its object (r3) and float (f1) through to UISlider_Update
// untouched, then returns 0.
s32 UISliderPlain_Update(u8* self, f32 f) {
    UISlider_Update(self, f);
    return 0;
}
}
