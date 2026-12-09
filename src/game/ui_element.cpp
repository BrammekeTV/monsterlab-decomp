#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "game/part.h"
#include "engine/math.h"
#include "revolution.h"
#include "game/node_ref.h"
#include <stdlib.h>
#include "game/character.h"
#include "engine/engine.h"
#include <stdint.h>
#include "engine/rend.h"
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

s32 fn_801AB748(u8* p, f32 v);                          // 0x801AB748

f32         UIAnimPlayer_GetTime(void* h);                          // 0x801AB804 (current anim time)

s32         UIAnimPlayer_SetRate(u8* a3, f32 rate);                         // 0x801AB80C

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)

extern const char gUIStrNoActiveScreenSet[];          // 0x803818A8 (string)

extern const char lbl_80381AA0[];          // 0x80381AA0 (string)

extern f32 lbl_805FF8A0;                   // 0x805FF8A0 (0.0f)

void        UIWidgetPlayAnimLoop(void* w, u32 anim, s32 n);  // 0x8019BB1C

s32 fn_8019BC80(u8* arg0, u32 arg1);               // 0x8019BC80

f32         fn_801AB7F0(void* h);                          // 0x801AB7F0

extern f32 lbl_805FF8A8;                   // 0x805FF8A8 (255.0f)
}

typedef f32 Scalar;

extern "C" {
void Vec3Copy(Vec3* out, const Vec3* v);

void Vec3MulScalar(Vec3* out, const Vec3* v, const Scalar* s);

void Vec3Negate(Vec3* out, const Vec3* v);

void Vec3SetX(Vec3* v, f32 x);

void Vec3SetY(Vec3* v, f32 y);

void Vec3SetZ(Vec3* v, f32 z);

void Vec3SetZero(Vec3* out);

void ScalarSet(Scalar* out, f32 v);

void MtxFromLocatorRotation(f32 out[12], const void* rot);

void fn_80052638(void);   // 0x80052638 (empty leaf; the caller passes the vector)

void fn_800526D0(u8* out);

void Mtx34Copy(u8* dst, const u8* src);

void Mtx34SetTranslation(u8* mtx, const Vec3* v);

void fn_800554DC(u8* out, const u8* a, const u8* b);

void Mtx43SetIdentity(u8* out);

void ScalarReciprocal(Scalar* out, const Scalar* in);

void fn_8016EB34(Scalar* out, const Vec3* v);

void fn_8016EB40(Scalar* out, const Vec3* v);

void fn_8016F778(Scalar* out, const Vec3* v);

void fn_8016F848(Vec3* out, const Scalar* s);

void fn_800676D4(Vec3* out, const Scalar* s);

s32 fn_800677A0(const f32* v);

void Mtx33ScaleRows(u8* mtx, const Vec3* v);

void fn_8019C710(Vec3* out, const Scalar* s);

void Mtx34Concat(u8* out, const u8* src);
}

typedef s32 (*ObjCmdFn)(void*, s32);

struct Mtx34 { f32 m[12]; };

extern void* lbl_805FB658;               // 0x805FB658 (global render object)

extern f32 lbl_805FF940;                 // 0x805FF940 (float constant)

extern f32 lbl_805FF944;                 // 0x805FF944 (float constant, 1.0f)

extern const char lbl_80382AB4[];        // 0x80382AB4 (log string)

extern const char lbl_80382B1C[];        // 0x80382B1C (lbl_803829F8 + 0x124)

extern const char lbl_80382B2C[];        // 0x80382B2C (lbl_803829F8 + 0x134)

extern const char lbl_80382B40[];        // 0x80382B40 (lbl_803829F8 + 0x148)

extern const char lbl_80382B90[];        // 0x80382B90 (lbl_803829F8 + 0x198)

extern "C" {
s32 TriggerDoAction(void* action, void* a1, void* a2);       // 0x801E0054

void UIPlayAnim(void* el, u32 anim);                          // 0x8019BE40

void* UIAnim_FindByName(void* set, u32 hash);                       // 0x80198F1C

s32 UIRenderModule_SetBlendMode(u8* self, u32 mode);                             // 0x8019645C
}

typedef void (*VFnVoid)(void*);

extern "C" {
s32 fn_801AB56C(void* h, f32 t);                                            // 0x801AB56C

s32 fn_801AB7D4(void* h);                                                   // 0x801AB7D4

s32 UIAnimPlayer_SetTime(u8* a3, f32 f1);                                            // 0x801AB7F8

void* UIAnimPlayer_Alloc(void* anim);                                              // 0x801ABAF4

void UIAnimPlayer_Start(void* h, void* owner);                                     // 0x801ABCEC

extern const char gUIStrAnimNotFound[];   // 0x80382AF0 (animation not found message)
}

typedef s32  (*WidgetPosFn)(void* el, s32 a, f32 x, f32 y);

extern "C" {
f32    PortUiPickX(u8* obj, f32 x);                                                                                // PC port (port_gx.cpp)
void   UIEngine_GetCursorPosImpl(f32* out, void* sets);                                                       // 0x8018D68C
}

typedef void (*ElemVecFn)(void* el, s32 code, const f32* v);

extern f32  lbl_805FF8A4;                                   // 0x805FF8A4 (1.0f)

typedef void  (*ElemVoidFn)(void* self, s32 arg);           // vtable slot taking (element, arg)

extern "C" {
void  UIAnimPlayer_Free(void* h);                                     // 0x801ABC50

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x80209E70

void    UIActivationGrid_Select(u8* obj, s32 a, s32 b);
}

typedef void (*UIVFn)(void*);                                    // element vtable (+0x138) slot

extern "C" {
u8*    fn_80198E20(u8* set);                                           // 0x80198E20

typedef void (*SlotVoidS32)(u8* self, s32 arg);
}

typedef void (*VFnI)(void*, s32);

typedef void (*UIVisFn)(void*);                             // UI element (+0x138) vtable +0x10

typedef s32 (*UIFlagFn)(void*, s32);                        // UI element (+0x138) vtable +0x2C / +0x30

static const u32 kHashUpdate = 0x68DDF2FEu;   // "update"

extern "C++" void* gUIPadState;

BOOL UIInput_Pressed(void* obj, u32 mask);  // 0x801982A8       // 0x805FB670 (screen set id table, see game_ui.cpp)

extern "C" {
typedef s32 (*PickFn)(u8* self, BOOL mask, f32 x, f32 y);

void UIElement_PlayUIAnimFromSamePositionImpl(u8* arg0, u32 arg1, s32 arg2);  // 0x8019B888

void UIElement_PlayUIAnimFromReversePositionImpl(u8* arg0, u32 arg1, s32 arg2);  // 0x8019B94C

s32 UIElement_SetHitTestFlag(void* el, u32 flag);  // 0x8019CC7C

s32 UIElement_HitTestCursor(void* el);  // 0x8019CD14

s32 UIElement_IsPickable(u8* self);  // 0x8019CCAC

s32 UIElement_PlayUIAnimByHash(u8* arg0, u32* arg1);  // 0x8019BD18

void UIElement_UpdateTransform(u8* self);  // 0x8019C348

s32 UIElement_AllocAnimPlayer(u8* obj, void* desc, s8 prio, f32 speed);  // 0x8019BA18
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

// Element lookup using the log strings gUIStrNoActiveScreenSet / lbl_80381AA0.
static u8* FindElementB(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UILogDebugf(lbl_80381AA0, FormatHashString(hash));
        return NULL;
    }
    return el;
}

extern "C" {
// Looks up a UI element by hash in the current screen set, logging if missing.
static u8* FindUIElement(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UILogDebugf(lbl_80381AA0, FormatHashString(hash));
        return NULL;
    }
    return el;
}
}

static inline u8* MP(Mtx34& m) { return (u8*)&m; }

// Looks up the element `hash` in the current screen set. Logs like the originals and returns NULL on failure.
static u8* UIFindScreenElement(u32 hash) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    u8* el = NULL;
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
    } else {
        el = (u8*)ScreenSetFindElement(set, hash);
        if (el == NULL) {
            UILogDebugf(lbl_80381AA0, FormatHashString(hash));
        }
    }
    return el;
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

extern "C" {
// Reads a slot of the object's table at obj+0x138: *(*(obj+0x138) + off).
static inline void* SlotAt(u8* obj, s32 off) {
    return *(void**)(*(u8**)(obj + 0x138) + off);
}
}

extern "C" {
// 0x8018F580
// Script callback: calls the reset slot (vtable +0xC) of an element of the current screen set.
void UIElement_Reset(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* el;
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        el = NULL;
    } else {
        el = ScreenSetFindElement(set, a0);
        if (el == NULL) {
            UILogDebugf(lbl_80381AA0, FormatHashString(a0));
            el = NULL;
        }
    }
    if (el != NULL) (*(UIVFn*)(*(u8**)((u8*)el + 0x138) + 0xC))(el);
}

// 0x8018F618
// Shows (on != 0) or hides the UI element with the given hash in the current screen set, by
// calling virtual slot 0x2C / 0x30 of the element's object at +0x138 with arg 2.
void UIElement_SetVisibleFlag(u32 a0, u32 a1) {
    u8* el;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        el = NULL;
    } else {
        el = (u8*)ScreenSetFindElement(set, a0);
        if (el == NULL) {
            UILogDebugf(lbl_80381AA0, FormatHashString(a0));
            el = NULL;
        }
    }
    if (el != NULL) {
        if (a1 != 0) {
            (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        } else {
            (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
}

// 0x8018F6E0
s32 UIElement_GetVisibleFlag(u32 a0) {
    u8* el = UIFindScreenElement(a0);
    if (el == NULL) {
        return 0;
    }
    return (s32)((*(u32*)(el + 0x64) >> 1) & 1);
}

// 0x8018F778
void UIElement_SetEnableFlag(u32 a0, u32 a1) {
    u8* el = UIFindScreenElement(a0);
    if (el != NULL) {
        if (a1 != 0) {
            ((ElemVoidFn)(*(void**)(*(u8**)(el + 0x138) + 0x2C)))(el, 1);
            return;
        }
        ((ElemVoidFn)(*(void**)(*(u8**)(el + 0x138) + 0x30)))(el, 1);
    }
}

// 0x8018F840
// Sets the element position (+0x68..) from a vec3 and notifies it via vtable slot 0x2C (code 0x18).
void UIElement_SetPos(u32 a0, f32* a1) {
    f32 v[3];
    u8* el = NULL;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
    } else {
        el = (u8*)ScreenSetFindElement(set, a0);
        if (el == NULL) UILogDebugf(gUIStringBlock + 0x238, FormatHashString(a0));
    }
    if (el != NULL) {
        if (a1 == NULL) {
            UIDebugLog(gUIStringBlock + 0x268);
            return;
        }
        f32 x = a1[0], y = a1[1], z = a1[2];
        v[0] = x;
        *(f32*)(el + 0x68) = x;
        *(f32*)(el + 0x6c) = y;
        *(f32*)(el + 0x70) = z;
        v[1] = y;
        v[2] = z;
        (*(ElemVecFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, v);
    }
}

// 0x8018F92C
// Sets the element position (+0x68..) and notifies it through vtable slot 0x2C (code 0x18).
void UIElement_SetPos_Floats(u32 a0, f32 a1, f32 a2, f32 a3) {
    u8* el = FindElement48(a0);
    if (el != NULL) {
        f32 v[3] = {a1, a2, a3};
        *(f32*)(el + 0x68) = v[0];
        *(f32*)(el + 0x6C) = v[1];
        *(f32*)(el + 0x70) = v[2];
        (*(ElemVecFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, v);
    }
}

// 0x8018FA34
void UIElement_RestoreZ(u32 a0) {
    u8* el = UIFindScreenElement(a0);
    if (el != NULL) {
        *(f32*)(el + 0x70) = *(f32*)(el + 0x1C);
        ((ElemVoidFn)(*(void**)(*(u8**)(el + 0x138) + 0x2C)))(el, 0x18);
    }
}

// 0x8018FAD8
// Sets the X position (f32 at +0x68) of element a0 in the current screen set and calls its
// vtable command 0x18 (slot +0x2C).
void UIElement_SetX(u32 a0, f32 a1) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStrNoActiveScreenSet);
        return;
    }
    void* el = ScreenSetFindElement(set, a0);
    if (el == NULL) {
        UILogDebugf(lbl_80381AA0, FormatHashString(a0));
        return;
    }
    *(f32*)((u8*)el + 0x68) = a1;
    u8* vt = *(u8**)((u8*)el + 0x138);
    void (*fn)(void*, s32) = (void (*)(void*, s32))(*(void**)(vt + 0x2C));
    fn(el, 0x18);
}

// 0x8018FB84
f32 UIElement_GetXAtPercent(u32 a0, f32 a1) {
    u8* el = UIFindScreenElement(a0);
    f32 t;
    f32 base;
    f32 scale;
    f32 span;
    if (el == NULL) {
        return 0.0f;
    }
    base = *(f32*)(el + 0x68);
    scale = *(f32*)(el + 0x74);
    span = *(f32*)(el + 0x9C);
    // Clamp the 0..1 fraction.
    if (a1 < 0.0f) {
        t = 0.0f;
    } else if (a1 > lbl_805FF8A4) {
        t = lbl_805FF8A4;
    } else {
        t = a1;
    }
    return (base - scale * span) + scale * t;
}

// 0x8018FC68
// Sets the element size (+0x74..) from a vec3 and notifies it via vtable slot 0x2C (code 0x18).
void UIElement_SetSize(u32 a0, f32* a1) {
    f32 v[3];
    u8* el = NULL;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
    } else {
        el = (u8*)ScreenSetFindElement(set, a0);
        if (el == NULL) UILogDebugf(gUIStringBlock + 0x238, FormatHashString(a0));
    }
    if (el != NULL) {
        if (a1 == NULL) {
            UIDebugLog(gUIStringBlock + 0x290);
            return;
        }
        f32 x = a1[0], y = a1[1], z = a1[2];
        v[0] = x;
        *(f32*)(el + 0x74) = x;
        *(f32*)(el + 0x78) = y;
        *(f32*)(el + 0x7c) = z;
        v[1] = y;
        v[2] = z;
        (*(ElemVecFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, v);
    }
}

// 0x8018FD54
// Sets the element size (+0x74..) and notifies it through vtable slot 0x2C (code 0x18).
void UIElement_SetSize_Floats(u32 a0, f32 a1, f32 a2, f32 a3) {
    u8* el = FindElement48(a0);
    if (el != NULL) {
        f32 v[3] = {a1, a2, a3};
        *(f32*)(el + 0x74) = v[0];
        *(f32*)(el + 0x78) = v[1];
        *(f32*)(el + 0x7C) = v[2];
        (*(ElemVecFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, v);
    }
}

// 0x8018FE5C
// Sets the tint (4 floats at a1) of the UI element with hash a0 in the current screen set and
// notifies it through its vtable. (a1 is a pointer to the color; the header types it BOOL.)
void UIElement_SetColor(u32 a0, BOOL a1) {
    const f32* col = (const f32*)(intptr_t)a1;
    u8* el;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        el = NULL;
    } else {
        el = (u8*)ScreenSetFindElement(set, a0);
        if (el == NULL) {
            UILogDebugf(gUIStringBlock + 0x238, FormatHashString(a0));
            el = NULL;
        }
    }
    if (el != NULL) {
        if (col == NULL) {
            UIDebugLog(gUIStringBlock + 0x2BC);
            return;
        }
        f32 r = col[0], g = col[1], b = col[2], a = col[3];
        *(f32*)(el + 0x80) = r;
        *(f32*)(el + 0x84) = g;
        *(f32*)(el + 0x88) = b;
        *(f32*)(el + 0x8C) = a;
        (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x20);
    }
}

// 0x8018FF54
// Same as UIElement_SetColor with the four components passed directly.
void UIElement_SetColor_Floats(u32 a0, f32 a1, f32 a2, f32 a3, f32 a4) {
    u8* el;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        el = NULL;
    } else {
        el = (u8*)ScreenSetFindElement(set, a0);
        if (el == NULL) {
            UILogDebugf(gUIStringBlock + 0x238, FormatHashString(a0));
            el = NULL;
        }
    }
    if (el != NULL) {
        *(f32*)(el + 0x80) = a1;
        *(f32*)(el + 0x84) = a2;
        *(f32*)(el + 0x88) = a3;
        *(f32*)(el + 0x8C) = a4;
        (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x20);
    }
}

// 0x80190074
// Sets the element's RGBA (0..255 ints -> 0..1 floats at +0x80) and notifies its handler (slot 0x2C, id 0x20).
void UIElement_SetColor_Ints(u32 a0, BOOL a1, BOOL a2, BOOL a3, BOOL a4) {
    f32 r = (f32)(u32)a1 / lbl_805FF8A8;
    f32 g = (f32)(u32)a2 / lbl_805FF8A8;
    f32 b = (f32)(u32)a3 / lbl_805FF8A8;
    f32 a = (f32)(u32)a4 / lbl_805FF8A8;
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        *(f32*)(el + 0x80) = r;
        *(f32*)(el + 0x84) = g;
        *(f32*)(el + 0x88) = b;
        *(f32*)(el + 0x8c) = a;
        (*(void (**)(void*, s32, f32, f32, f32))(*(u8**)(el + 0x138) + 0x2c))(el, 0x20, b, g, r);
    }
}

// 0x801901D8
// Sets the element's rotation from a vec3 (+0x90) and notifies its handler (slot 0x2C, id 0x18).
void UIElement_SetRot(u32 a0, void* a1) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        if (a1 == NULL) {
            UIDebugLog(gUIStringBlock + 0x2e8);
            return;
        }
        f32 x = *(f32*)((u8*)a1 + 0x0);
        f32 y = *(f32*)((u8*)a1 + 0x4);
        f32 z = *(f32*)((u8*)a1 + 0x8);
        *(f32*)(el + 0x90) = x;
        *(f32*)(el + 0x94) = y;
        *(f32*)(el + 0x98) = z;
        (*(void (**)(void*, s32, f32, f32))(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, y, x);
    }
}

// 0x801902C4
// Same as UIElement_SetRot but with the three components passed as floats.
void UIElement_SetRot_Floats(u32 a0, f32 a1, f32 a2, f32 a3) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        *(f32*)(el + 0x90) = a1;
        *(f32*)(el + 0x94) = a2;
        *(f32*)(el + 0x98) = a3;
        (*(void (**)(void*, s32, f32, f32))(*(u8**)(el + 0x138) + 0x2c))(el, 0x18, a2, a1);
    }
}

// 0x801903CC
// Plays a UI animation on the element with priority 10.
void UIElement_PlayUIAnim(u32 a0, u32 a1) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        UIWidgetPlayAnimLoop(el, a1, 0xA);
    }
}

// 0x8019046C
// Plays a UI animation starting from the same position, priority 10.
void UIElement_PlayUIAnimFromSamePosition(u32 a0, u32 a1) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        UIElement_PlayUIAnimFromSamePositionImpl(el, a1, 0xA);
    }
}

// 0x8019050C
// Plays a UI animation starting from the reverse position, priority 10.
void UIElement_PlayUIAnimFromReversePosition(u32 a0, u32 a1) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        UIElement_PlayUIAnimFromReversePositionImpl(el, a1, 0xA);
    }
}

// 0x801905AC
// Plays a UI animation with a caller-supplied (signed byte) priority.
void UIElement_PlayUIAnimWithPriority(u32 a0, u32 a1, s32 a2) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        UIWidgetPlayAnimLoop(el, a1, (s32)(s8)a2);
    }
}

// 0x80190658
// Plays a UI animation then sets its playback rate; rate below the threshold also runs fn_801AB7F0.
void UIElement_PlayUIAnimAtRate(u32 a0, u32 a1, f32 a2) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        UIWidgetPlayAnimLoop(el, a1, 0xA);
        void* h = *(void**)(el + 0x10);
        if (h == NULL) {
            UIDebugLog(gUIStringBlock + 0x310);
            return;
        }
        UIAnimPlayer_SetRate((u8*)h, a2);
        if (a2 >= lbl_805FF8A0) {
            fn_801AB748(*(u8**)(el + 0x10), a2);  // f1 still holds a2
            return;
        }
        f32 rate = fn_801AB7F0(*(u8**)(el + 0x10));
        fn_801AB748(*(u8**)(el + 0x10), rate);
    }
}

// 0x80190770
// Stops a UI animation on the element.
void UIElement_StopUIAnim(u32 a0, u32 /*0x06*/ a1) {
    u8* el = FindUIElement(a0);
    if (el != NULL) {
        fn_8019BC80(el, a1);
    }
}

// 0x8019080C
// Returns nonzero if the element has an active animation handle at +0x10.
u32 /*0x06*/ UIElement_IsUIAnimPlaying(u32 a0) {
    u8* el = FindUIElement(a0);
    if (el == NULL) {
        return 0;
    }
    return *(void**)(el + 0x10) != NULL;
}

// 0x801908AC
// Sets the playback rate of the element's UI animation handle (+0x10) and restarts it.
void UIElement_SetUIAnimPlaybackRate(u32 a0, f32 a1) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(void**)(el + 0x10) == NULL) {
            UILogDebugf(gUIStringBlock + 0x340, FormatHashString(a0));
            return;
        }
        UIAnimPlayer_SetRate((u8*)*(void**)(el + 0x10), a1);
        f32 t = UIAnimPlayer_GetTime(*(void**)(el + 0x10));
        fn_801AB748(*(u8**)(el + 0x10), t);  // f1 = current time returned by 801AB804 (no fmr back to a1)
    }
}

// 0x80190998
// Returns the current time of the element's UI animation (0.0 if none).
f32 UIElement_GetUIAnimCurrentTime(u32 a0) {
    u8* el = FindElementA(a0);
    if (el == NULL) return lbl_805FF8A0;
    void* h = *(void**)(el + 0x10);
    if (h == NULL) {
        UILogDebugf(gUIStringBlock + 0x340, FormatHashString(a0));
        return lbl_805FF8A0;
    }
    return UIAnimPlayer_GetTime(h);
}

// 0x80190A60
// Sets the element's do-hit-test flag.
void UIElement_SetDoHitTest(u32 a0, u32 /*0x06*/ a1) {
    u8* el = FindElementB(a0);
    if (el != NULL) {
        UIElement_SetHitTestFlag(el, a1);
    }
}

// 0x80190C94
// Returns whether the cursor is over the element (0 if not found).
s32 UIElement_IsCursorOverItem(u32 a0) {
    u8* el = FindElementB(a0);
    if (el != NULL) {
        return UIElement_HitTestCursor(el);
    }
    return 0;
}

// 0x80199540
// Qsort-style comparator on the float at +0x5C of the two objects: -1 when the first is larger,
// otherwise 1 when it is smaller and 0 when equal.
s32 UIElement_CompareDepth(u8** arg0, u8** arg1) {
    f32 a = *(f32*)(*arg0 + 0x5C);
    f32 b = *(f32*)(*arg1 + 0x5C);

    if (a > b) {
        return -1;
    }
    return a < b;
}

// 0x80199828
// Screen-set candidate callback: keeps in *best the element (self or the earlier pick) that is
// nearest/topmost for the point from UIEngine_GetCursorPosImpl, subject to flag checks on self and its +0x128 chain.
// Returns 0.
s32 UIElement_PickCallback(u8* self, u8** best) {
    f32 pt[3];   // UIEngine_GetCursorPosImpl writes x, y, z (12 bytes)
    u8* cur = *best;
    UIEngine_GetCursorPosImpl(pt, gScreenSets);
    pt[0] = PortUiPickX(self, pt[0]);   // PC port: widescreen, a widget kept at a side of the picture (port_gx.cpp)
    if (cur == NULL || *(f32*)(cur + 0x70) > *(f32*)(self + 0x70)) {
        if (*(s32*)(self + 0xbc) != 0 || UIElement_IsPickable(self) != 0) {
            u32 fl = *(u32*)(self + 0x64);
            bool go;
            if ((fl & 2) != 0 && *(f32*)(self + 0x8c) > 0.0f) go = true;
            else go = (fl & 0x400) == 0;
            if (go) {
                u8* n = *(u8**)(self + 0x128);
                s32 all = 1;
                while (n != NULL) {
                    u32 nf = *(u32*)(n + 0x64);
                    if ((nf & 2) != 2) { all = 0; break; }
                    if ((nf & 1) != 1) { all = 0; break; }
                    f32 w = *(f32*)(n + 0x8c);
                    s32 tiny = (w > -0.0001f && w < 0.0001f) ? 1 : 0;
                    if (tiny != 0 || *(f32*)(n + 0x8c) < 0.0f) { all = 0; break; }
                    n = *(u8**)(n + 0x128);
                }
                if (all != 0 || (fl & 0x400) == 0) {
                    BOOL mask = UIInput_Pressed(gUIPadState, 0x40);
                    if ((*(PickFn*)(*(u8**)(self + 0x138) + 0x38))(self, mask, pt[0], pt[1]) != 0) cur = self;
                }
            }
        }
    }
    *best = cur;
    return 0;
}

// 0x80199DD4
s32 UIElement_PushActionCallback(void* obj) {
    u32 w;
    u32 sp;

    if (obj == NULL) {
        return -2;
    }
    w = *(u32*)((u8*)obj + 0xA8);
    if ((w >> 27) & 0xF) {
        sp = w;
        TriggerDoAction(&sp, NULL, NULL);
    }
    UIPlayAnim(obj, 0x7F2E277Du);
    return 0;
}

// 0x8019B2F4
// UI element base init: identity matrices/transforms, white colours, no handles, flags 0x20003.
void UIElement_InitBase(u8* obj) {
    *(s32*)(obj + 0x0) = -1;
    *(s32*)(obj + 0x60) = -1;
    *(s32*)(obj + 0x64) = 0x20003;
    *(f32*)(obj + 0x68) = 0.0f;
    *(f32*)(obj + 0x6C) = 0.0f;
    *(f32*)(obj + 0x70) = 0.0f;
    *(f32*)(obj + 0x74) = 1.0f;
    *(f32*)(obj + 0x78) = 1.0f;
    *(f32*)(obj + 0x7C) = 1.0f;
    *(f32*)(obj + 0x80) = 1.0f;
    *(f32*)(obj + 0x84) = 1.0f;
    *(f32*)(obj + 0x88) = 1.0f;
    *(f32*)(obj + 0x8C) = 1.0f;
    *(f32*)(obj + 0x90) = 0.0f;
    *(f32*)(obj + 0x94) = 0.0f;
    *(f32*)(obj + 0x98) = 0.0f;
    *(f32*)(obj + 0x9C) = 0.0f;
    *(f32*)(obj + 0xA0) = 0.0f;
    *(f32*)(obj + 0xA4) = 0.0f;
    *(s32*)(obj + 0x58) = 1;
    *(f32*)(obj + 0x5C) = 0.0f;
    *(s32*)(obj + 0xA8) = 0x3FFFF;
    *(s32*)(obj + 0xAC) = 0x3FFFF;
    *(s32*)(obj + 0xB0) = 0x3FFFF;
    *(s32*)(obj + 0x120) = 0;
    *(s32*)(obj + 0xB4) = 0x3FFFF;
    *(s32*)(obj + 0x124) = 0;
    *(s32*)(obj + 0x12C) = 0;
    *(s32*)(obj + 0x128) = 0;
    *(f32*)(obj + 0xF0) = 1.0f;
    *(f32*)(obj + 0xF4) = 0.0f;
    *(f32*)(obj + 0xF8) = 0.0f;
    *(f32*)(obj + 0xFC) = 0.0f;
    *(f32*)(obj + 0x100) = 1.0f;
    *(f32*)(obj + 0x104) = 0.0f;
    *(f32*)(obj + 0x108) = 0.0f;
    *(f32*)(obj + 0x10C) = 0.0f;
    *(f32*)(obj + 0x110) = 1.0f;
    *(f32*)(obj + 0x114) = 0.0f;
    *(f32*)(obj + 0x118) = 0.0f;
    *(f32*)(obj + 0x11C) = 0.0f;
    *(f32*)(obj + 0x14) = 0.0f;
    *(f32*)(obj + 0x18) = 0.0f;
    *(f32*)(obj + 0x1C) = 0.0f;
    *(f32*)(obj + 0x20) = 1.0f;
    *(f32*)(obj + 0x24) = 1.0f;
    *(f32*)(obj + 0x28) = 1.0f;
    *(f32*)(obj + 0x2C) = 1.0f;
    *(f32*)(obj + 0x30) = 1.0f;
    *(f32*)(obj + 0x34) = 1.0f;
    *(f32*)(obj + 0x38) = 1.0f;
    *(f32*)(obj + 0x3C) = 0.0f;
    *(f32*)(obj + 0x40) = 0.0f;
    *(f32*)(obj + 0x44) = 0.0f;
    *(f32*)(obj + 0x48) = 0.0f;
    *(f32*)(obj + 0x4C) = 0.0f;
    *(f32*)(obj + 0x50) = 0.0f;
    *(s32*)(obj + 0x54) = 0x20003;
    *(s32*)(obj + 0x10) = 0;
    *(s32*)(obj + 0x4) = 0;
    *(s32*)(obj + 0x8) = 0;
    *(s32*)(obj + 0xC) = 0;
    *(s32*)(obj + 0x130) = 0;
    *(s32*)(obj + 0x134) = 0;
    *(u8*)(obj + 0xB9) = 0xFF;
    *(u8*)(obj + 0xB8) = 0xFF;
    *(s32*)(obj + 0xBC) = 0;
}

// 0x8019B4E8
// Copies the 16 float fields at +0x14..+0x50 to +0x68..+0xA4, then calls the slot functions
// selected by the flags at +0x54 (bit 2 and bit 1) and one more with 0x28.
s32 UIElement_RestoreDefaults(u8* arg0) {
    s32 off;
    s32 flags;

    for (off = 0x14; off <= 0x50; off += 4) {
        *(f32*)(arg0 + off + 0x54) = *(f32*)(arg0 + off);
    }
    flags = *(s32*)(arg0 + 0x54);
    if (flags & 2) {
        ((SlotVoidS32)SlotAt(arg0, 0x2C))(arg0, 2);
    } else {
        ((SlotVoidS32)SlotAt(arg0, 0x30))(arg0, 2);
    }
    if (*(s32*)(arg0 + 0x54) & 1) {
        ((SlotVoidS32)SlotAt(arg0, 0x2C))(arg0, 1);
    } else {
        ((SlotVoidS32)SlotAt(arg0, 0x30))(arg0, 1);
    }
    ((SlotVoidS32)SlotAt(arg0, 0x2C))(arg0, 0x28);
    return 0;
}

// 0x8019B684
// Releases the handle at +0x10 through UIAnimPlayer_Free and clears it. Returns 0.
s32 UIElement_ReleaseAnimPlayer(u8* p) {
    void* h = *(void**)(p + 0x10);
    if (h != NULL) {
        UIAnimPlayer_Free(h);
        *(void**)(p + 0x10) = NULL;
    }
    return 0;
}

// 0x8019B6CC
// Base UI element update: fires the trigger action at +0xB0 when its type bits (31..28) are set,
// sends the "update" event, advances the animation player at +0x10 by t (when it finishes it is
// released and event 0x1BE90661 is sent; vtable +0x2C(0x28) runs either way) and handles the
// pending-hide flag 8 of +0x64. Returns 0.
s32 UIElement_Update(u8* arg0, f32 farg0) {
    if ((*(u32*)(arg0 + 0xB0) >> 27) & 0xF) {
        TriggerDoAction(arg0 + 0xB0, NULL, NULL);
    }
    u32 ev = kHashUpdate;
    UIElement_PlayUIAnimByHash(arg0, &ev);
    if (*(u8**)(arg0 + 0x10) != NULL) {
        if (fn_801AB56C(*(u8**)(arg0 + 0x10), farg0) != 0) {
            UIAnimPlayer_Free(*(u8**)(arg0 + 0x10));
            *(u8**)(arg0 + 0x10) = NULL;
            u32 ev2 = 0x1BE90661u;
            UIElement_PlayUIAnimByHash(arg0, &ev2);
        }
        (*(UIFlagFn*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x28);
    }
    if (*(u32*)(arg0 + 0x64) & 8) {
        UIElement_UpdateTransform(arg0);
        (*(UIFlagFn*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 8);
        (*(UIFlagFn*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 0x10);
    }
    return 0;
}

// 0x8019B7D8
s32 UIElement_ApplyBlendMode(u8* arg0) {
    UIRenderModule_SetBlendMode((u8*)lbl_805FB658, *(s32*)(arg0 + 0x58));
    return 0;
}

// 0x8019B808
// Multiplies the scale of each node in the chain at arg1+0x128 into the vector arg0 (starting at 1,1,1).
void UIElement_GetParentScale(u8* arg0, u8* arg1) {
    u8* node;

    *(f32*)(arg0 + 0x8) = lbl_805FF944;
    *(f32*)(arg0 + 0x4) = lbl_805FF944;
    *(f32*)(arg0 + 0x0) = lbl_805FF944;
    node = *(u8**)(arg1 + 0x128);
    while (node != NULL) {
        *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) * *(f32*)(node + 0x74);
        *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) * *(f32*)(node + 0x78);
        *(f32*)(arg0 + 0x8) = *(f32*)(arg0 + 0x8) * *(f32*)(node + 0x7C);
        node = *(u8**)(node + 0x128);
    }
}

// 0x8019B888
void UIElement_PlayUIAnimFromSamePositionImpl(u8* arg0, u32 arg1, s32 arg2) {
    f32 var = lbl_805FF940;
    u8* p = *(u8**)(arg0 + 0x10);
    void* desc;

    if (p != NULL) {
        f32 d = fn_801AB7F0(p);
        var = UIAnimPlayer_GetTime(p) / d;
    }
    desc = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), arg1);
    if (desc == NULL) {
        UIDebugLog(lbl_80382AB4, arg1);
    }
    UIElement_AllocAnimPlayer(arg0, desc, (s8)arg2, var);
}

// 0x8019B94C
void UIElement_PlayUIAnimFromReversePositionImpl(u8* arg0, u32 arg1, s32 arg2) {
    f32 var = lbl_805FF940;
    u8* p = *(u8**)(arg0 + 0x10);
    void* desc;

    if (p != NULL) {
        f32 d = fn_801AB7F0(p);
        var = lbl_805FF944 - (UIAnimPlayer_GetTime(p) / d);
    }
    desc = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), arg1);
    if (desc == NULL) {
        UIDebugLog(lbl_80382AB4, arg1);
    }
    UIElement_AllocAnimPlayer(arg0, desc, (s8)arg2, var);
}

// 0x8019BA18
// Starts the animation desc on the object (current handle at +0x10, vtable slot 0x10 stops it)
// unless the running one has a higher priority (byte +0x30 greater than prio). Returns 0 when
// blocked, -2 when the animation is missing, else the result of fn_801AB7D4.
s32 UIElement_AllocAnimPlayer(u8* obj, void* desc, s8 prio, f32 speed) {
    u8* cur = *(u8**)(obj + 0x10);
    if (cur != NULL) {
        if ((s8)*(u8*)(cur + 0x30) < prio) {
            return 0;
        }
        (*(VFnVoid*)(*(u8**)(obj + 0x138) + 0x10))(obj);
    }
    u8* h = (u8*)UIAnimPlayer_Alloc(desc);
    if (h == NULL) {
        UIDebugLog(gUIStrAnimNotFound);
        return -2;
    }
    UIAnimPlayer_Start(h, obj);
    *(u8**)(obj + 0x10) = h;
    *(s8*)(h + 0x30) = prio;
    s32 r = fn_801AB7D4(*(u8**)(obj + 0x10));
    if (r == 0) {
        UIAnimPlayer_SetTime(*(u8**)(obj + 0x10), speed * fn_801AB7F0(*(u8**)(obj + 0x10)));
        fn_801AB56C(*(u8**)(obj + 0x10), 0.0f);
    }
    return r;
}

// 0x8019BBA4
// Attaches a new animation player (from anim) to a UI element at priority `level`. If one is
// already attached with a higher priority the call is refused (returns 0); otherwise the current
// player's vtable +0x10 is run first. Returns -2 when the player cannot be allocated.
s32 UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2) {
    u8* cur = *(u8**)(arg0 + 0x10);
    if (cur != NULL) {
        if ((s8)*(u8*)(cur + 0x30) < (s8)arg2) {
            return 0;
        }
        (*(UIVisFn*)(*(u8**)(arg0 + 0x138) + 0x10))(arg0);
    }
    u8* player = (u8*)UIAnimPlayer_Alloc(arg1);
    if (player == NULL) {
        UIDebugLog("UIElement : anim player failed alloc ...\n");
        return -2;
    }
    UIAnimPlayer_Start(player, arg0);
    *(u8**)(arg0 + 0x10) = player;
    *(u8*)(player + 0x30) = (u8)arg2;
    s32 r = fn_801AB7D4(*(u8**)(arg0 + 0x10));
    if (r == 0) {
        fn_801AB56C(*(u8**)(arg0 + 0x10), 0.0f);
    }
    return r;
}

// 0x8019BD18
// UI element event router: runs the action, anim or sound registered for event id *arg1.
// Each list is a chain of nodes {next, id, data...}; only the first match of each list fires.
s32 UIElement_PlayUIAnimByHash(u8* arg0, u32* arg1) {
    u32 ev = *arg1;

    for (u8* n = *(u8**)(arg0 + 0x4); n != NULL; n = *(u8**)n) {
        if (*(u32*)(n + 4) == ev) {
            TriggerDoAction(n + 8, NULL, NULL);
            break;
        }
    }
    for (u8* n = *(u8**)(arg0 + 0x8); n != NULL; n = *(u8**)n) {
        if (*(u32*)(n + 4) == ev) {
            u32 hash = *(u32*)(n + 8);
            void* anim = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), hash);
            if (anim == NULL) {
                UIDebugLog("UIElement : unable to find anim hash 0x%x descriptor ... \n", hash);
            }
            UIElement_AttachAnimPlayer(arg0, (u8*)anim, 10);
            break;
        }
    }
    for (u8* n = *(u8**)(arg0 + 0xC); n != NULL; n = *(u8**)n) {
        if (*(u32*)(n + 4) == ev) {
            PlaySound(*(u32*)(n + 8), 0, 0, 0, 0, 0);
            break;
        }
    }
    return 0;
}

// 0x8019BE68
// Removes arg1 from the singly linked list at arg0+0x120 (next pointer at +0x124) and clears arg1's links.
void UIElement_CreateBaseRefused(u8* arg0, u8* arg1) {
    u8* head = *(u8**)(arg0 + 0x120);
    u8* cur;
    u8* prev;

    if (head != NULL) {
        cur = head;
        prev = NULL;
        while (cur != NULL && cur != arg1) {
            prev = cur;
            cur = *(u8**)(cur + 0x124);
        }
        if (cur != NULL) {
            if (prev != NULL) {
                if (*(u8**)(prev + 0x124) != cur) {
                    UIDebugLog(lbl_80382B1C);
                }
                *(u8**)(prev + 0x124) = *(u8**)(cur + 0x124);
            } else {
                if (cur != head) {
                    UIDebugLog(lbl_80382B2C);
                }
                *(u8**)(arg0 + 0x120) = *(u8**)(head + 0x124);
            }
        } else {
            UIDebugLog(lbl_80382B40);
        }
    } else {
        UIDebugLog(lbl_80382B90);
    }
    *(u8**)(arg1 + 0x124) = NULL;
    *(u8**)(arg1 + 0x128) = NULL;
}

// 0x8019C174
// Walks the child list (first child at +0x120, next sibling at +0x124) of obj. pre(node, ctx)
// returns 0 to descend into the node's children, -7 to skip them, anything else (-6, ...) to
// stop walking this list; post(node, ctx) runs after each visited node (not after a stop).
// The original is the same recursion unrolled four levels deep.
void UIElement_WalkChildren(u8* obj, s32 (*pre)(u8*, void*), s32 (*post)(u8*, void*), void* ctx) {
    for (u8* node = *(u8**)(obj + 0x120); node != NULL; node = *(u8**)(node + 0x124)) {
        s32 r = pre(node, ctx);
        if (r == 0) {
            UIElement_WalkChildren(node, pre, post, ctx);
        } else if (r != -7) {
            return;
        }
        post(node, ctx);
    }
}

// 0x8019C348
// Rebuilds the object's transforms: +0xF0 = T(-pos...) * R * S matrices built from the scale
// (+0x74), rotation (+0x90), and position (+0x68) vectors and the offset at +0x9C; +0xC0 is
// the inverse transform (built from reciprocal scales; chained with the parent's +0xC0 when the
// parent at +0x128 exists). Then tells every child (list at +0x120, next at +0x124) and the
// object itself, through vtable slots 0x2C / 0x30 of the vtable at +0x138, to update.
void UIElement_UpdateTransform(u8* self) {
    Mtx34 mA, mB, mC, mD, t;
    Mtx34 m1E0, m210, m240, m180, m90, mC0, mF0;
    Vec3 v84, v78, v6C, v60, v54, v48, v3C;
    Scalar s38, s34, s30, s2C, s28, s24, s20, s1C, s18, s14, s10, sC, s8;

    fn_800526D0(MP(mA));
    fn_800526D0(MP(mB));
    fn_800526D0(MP(mC));
    fn_800526D0(MP(mD));
    fn_80052638();
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(MP(mA), MP(t));
    Mtx33ScaleRows(MP(mA), (const Vec3*)(self + 0x74));
    Vec3Copy(&v84, (const Vec3*)(self + 0x9C));
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(MP(mB), MP(t));
    Vec3Negate(&v6C, (const Vec3*)(self + 0x9C));
    Mtx34SetTranslation(MP(mB), &v6C);
    ScalarSet(&s38, 0.63661975f);
    Vec3MulScalar(&v60, (const Vec3*)(self + 0x90), &s38);
    MtxFromLocatorRotation(mC.m, &v60);
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(MP(mD), MP(t));
    Mtx34SetTranslation(MP(mD), (const Vec3*)(self + 0x68));
    fn_800554DC(MP(m1E0), MP(mB), MP(mA));
    fn_800554DC(MP(m210), MP(m1E0), MP(mC));
    fn_800554DC(MP(m240), MP(m210), MP(mD));
    Mtx34Copy(self + 0xF0, MP(m240));
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(self + 0xC0, MP(t));
    u8* parent = *(u8**)(self + 0x128);
    if (parent != NULL) {
        fn_800554DC(MP(m180), parent + 0xC0, self + 0xC0);
        Mtx34Copy(self + 0xC0, MP(m180));
    }
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(MP(mA), MP(t));
    Vec3SetZero(&v78);

    fn_8016EB34(&s34, (const Vec3*)(self + 0x74));
    if (fn_800677A0((const f32*)&s34) != 0) {
        Vec3SetX(&v78, 10000.0f);
    } else {
        fn_8016EB34(&s2C, (const Vec3*)(self + 0x74));
        ScalarReciprocal(&s30, &s2C);
        fn_8019C710(&v78, &s30);
    }
    fn_8016EB40(&s28, (const Vec3*)(self + 0x74));
    if (fn_800677A0((const f32*)&s28) != 0) {
        Vec3SetY(&v78, 10000.0f);
    } else {
        fn_8016EB40(&s20, (const Vec3*)(self + 0x74));
        ScalarReciprocal(&s24, &s20);
        fn_8016F848(&v78, &s24);
    }
    fn_8016F778(&s1C, (const Vec3*)(self + 0x74));
    if (fn_800677A0((const f32*)&s1C) != 0) {
        Vec3SetZ(&v78, 10000.0f);
    } else {
        fn_8016F778(&s14, (const Vec3*)(self + 0x74));
        ScalarReciprocal(&s18, &s14);
        fn_800676D4(&v78, &s18);
    }
    Mtx33ScaleRows(MP(mA), &v78);
    Mtx43SetIdentity(MP(t));
    Mtx34Copy(MP(mB), MP(t));
    Mtx34SetTranslation(MP(mB), (const Vec3*)(self + 0x9C));
    ScalarSet(&sC, -1.0f);
    ScalarSet(&s10, 0.63661975f);
    Vec3MulScalar(&v48, (const Vec3*)(self + 0x90), &s10);
    Vec3MulScalar(&v54, &v48, &sC);
    MtxFromLocatorRotation(mC.m, &v54);
    ScalarSet(&s8, -1.0f);
    Vec3MulScalar(&v3C, (const Vec3*)(self + 0x68), &s8);
    Mtx34SetTranslation(MP(mD), &v3C);
    fn_800554DC(MP(m90), MP(mD), MP(mC));
    fn_800554DC(MP(mC0), MP(m90), MP(mA));
    fn_800554DC(MP(mF0), MP(mC0), MP(mB));
    Mtx34Concat(self + 0xC0, MP(mF0));

    for (u8* child = *(u8**)(self + 0x120); child != NULL; child = *(u8**)(child + 0x124)) {
        (*(ObjCmdFn*)(*(u8**)(child + 0x138) + 0x2C))(child, 0x28);
    }
    (*(ObjCmdFn*)(*(u8**)(self + 0x138) + 0x30))(self, 8);
}

// 0x8019CAD4
// Attaches widget `w` as the last child of `parent` (or of the current screen set's root when
// parent is NULL), detaching it from its old parent first, then calls vtable slot 0x2C.
void UIElement_AttachToParent(u8* w, u8* parent) {
    u8* oldParent = *(u8**)(w + 0x128);
    if (oldParent != NULL) UIElement_CreateBaseRefused(oldParent, w);
    if (parent == NULL) {
        parent = fn_80198E20((u8*)ScreenSetsCurrent(gScreenSets));
    }
    u8* child = *(u8**)(parent + 0x120);
    if (child != NULL) {
        u8* next;
        while ((next = *(u8**)(child + 0x124)) != NULL) child = next;
        *(u8**)(child + 0x124) = w;
    } else {
        *(u8**)(parent + 0x120) = w;
    }
    *(u8**)(w + 0x128) = parent;
    *(u8**)(w + 0x124) = NULL;
    (*(void (**)(u8*, s32))(*(u8**)(w + 0x138) + 0x2C))(w, 0x28);
    *(u8**)(w + 0x128) = parent;
}

// 0x8019CBEC
// Per-frame update of a flagged UI element: plays the pending anim, else sends the event.
void UIElement_UpdateFlagged(u8* arg0) {
    if (*(s32*)(arg0 + 0x64) & 1) {
        u8* obj = *(u8**)(arg0 + 0xBC);
        if (obj != NULL) {
            UIActivationGrid_Select(obj, (s8)*(u8*)(arg0 + 0xB8), (s8)*(u8*)(arg0 + 0xB9));
            return;
        }
        u32 sp8 = 0x705598E1u;
        UIElement_PlayUIAnimByHash(arg0, &sp8);
        if (*(s32*)(arg0 + 0x60) == 4 && *(u8*)(arg0 + 0x16C) != 0) {
            *(u8*)(arg0 + 0x16C) = 1;
        }
    }
}

// 0x8019CC7C
// Tail-calls the element's vtable +0x2C (flag set) or +0x30 (flag clear) with 0x200.
s32 UIElement_SetHitTestFlag(void* el, u32 flag) {
    if (flag != 0) {
        return (*(UIFlagFn*)(*(u8**)((u8*)el + 0x138) + 0x2C))(el, 0x200);
    }
    return (*(UIFlagFn*)(*(u8**)((u8*)el + 0x138) + 0x30))(el, 0x200);
}

// Returns 0 if self+0x64 lacks bit 0x200. Otherwise walks the list linked through +0x128
// starting at self+0x128: returns 0 when an entry has +0x60 == 0 and bit 0x1000 set in
// +0x64, and 1 when the walk finishes without finding one.
// 0x8019CCAC
s32 UIElement_IsPickable(u8* self) {
    u8* p;

    if ((*(u32*)(self + 0x64) & 0x200) != 0x200) {
        return 0;
    }
    p = *(u8**)(self + 0x128);
    while (p != NULL) {
        if (*(s32*)(p + 0x60) == 0 && (*(u32*)(p + 0x64) & 0x1000) == 0x1000) {
            return 0;
        }
        p = *(u8**)(p + 0x128);
    }
    return 1;
}

// 0x8019CD14
// Gets the current screen-set size and forwards it to slot 0x38 of the element's secondary
// vtable (+0x138), returning its result.
s32 UIElement_HitTestCursor(void* el) {
    f32 pos[3];   // UIEngine_GetCursorPosImpl writes x, y, z
    UIEngine_GetCursorPosImpl(pos, gScreenSets);
    pos[0] = PortUiPickX((u8*)el, pos[0]);   // PC port: widescreen (port_gx.cpp)
    return (*(WidgetPosFn*)(*(u8**)((u8*)el + 0x138) + 0x38))(el, 0, pos[0], pos[1]);
}
}

// 0x8000BD68
extern "C" void UIElement_SetFlags(u8* a3, s32 a4) {
    *(u32*)(a3 + 0x64) |= (u32)a4;
}

// 0x8019956C
extern "C" u8* UIElement_GetMatrix(u8* a3) {
    return a3 + 0xF0;
}

extern "C" {
// 0x8019B860
// Appends a 32-bit value to a growable list: count at +4, data pointer at +8.
s32 UIElement_CollectSelf(s32 value, u8* list) {
    s32 count = *(s32*)(list + 0x4);
    u8* data = *(u8**)(list + 0x8);
    *(s32*)(data + count * 4) = value;
    *(s32*)(list + 0x4) = count + 1;
    return 0;
}
}

#include "game/fp_convert.h"

extern "C" {
u8*    StridedArray_GetAt(u8* list, s32 index);                  // 0x8019552C (leaf)

s32   fn_8019555C(u8* list);                             // 0x8019555C (leaf)

f32   UIAnimKey_GetTime(u8* entry);                            // 0x801AA728 (leaf)

s32   UIAnimTrack_SetValue(u8* dst, u8* src);                                  // 0x801AA730

void  UIAnimTrack_GetValue(u8* dst, u8* src);                                  // 0x801AA760

s32   UIAnimTrack_Evaluate(u8* self, f32 pos);                                     // 0x801AAC08

s32  fn_801AA784(u8* entry);                // 0x801AA784 (leaf)

s32  fn_801AA78C(u8* entry);                // 0x801AA78C (leaf)

s32  fn_801AA794(u8* entry);                // 0x801AA794 (leaf)

void fn_801ABD48(s32 v);                    // 0x801ABD48 (leaf)

void fn_801AB3DC(u8* obj, f32 pos, s32 loop, s32 rev);  // 0x801AB3DC

void UIEvent_SendToAllScreens(u32 a0);      // 0x80195104

s32  PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);  // 0x80209ABC

void* MemAllocCounted(s32 n);                   // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                 // 0x80209814

extern void* gVoiceSfxHandle;  // 0x805FBBAC (voice SFX handle)

s32 fn_801AA974(u8* p, s32 unused, s32 dir, f32 t);  // 0x801AA974

static inline u8* ListEntry(u8* list, s32 i) {
    return StridedArray_GetAt(list, i);
}

// Fires the event stored in an anim-list entry, by its kind (+0x24): 1 triggers an action if the
// entry's word has any of bits 27..30 set, 2 sends a UI event to all screens, 3 plays a voice sound.
static void AnimEntryFire(u8* self, u8* e) {
    switch (*(s32*)(e + 0x24)) {
    case 1: {
        u32 action = (u32)fn_801AA784(e);
        if (((action >> 27) & 0xF) != 0) {
            fn_801ABD48(*(s32*)(self + 0x10));
            TriggerDoAction(&action, NULL, NULL);
            fn_801ABD48(0);
        }
        break;
    }
    case 2:
        UIEvent_SendToAllScreens((u32)fn_801AA78C(e));
        break;
    case 3: {
        s32 snd = fn_801AA794(e);
        if (snd != 0) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySoundAt((u8*)((void*)(uintptr_t)snd), 0, NULL, 0);
        }
        break;
    }
    default:
        break;
    }
}
}

extern "C" {
// 0x801AA7D8
// Updates a track at the given position when its list has at least two entries.
void fn_801AA7D8(void* track, s32 loop, s32 rev, f32 pos) {
    u8* self = (u8*)track;
    if (fn_8019555C(*(u8**)(self + 0x4)) < 2) {
        return;
    }
    fn_801AA974(self, loop, rev, pos);
    UIAnimTrack_Evaluate(self, pos);
}

// 0x801AA974
// Steps a keyframe cursor (list at +4, index +8, current key +0xC, next key +0x10) toward time t.
// dir == 0 walks forward, otherwise backward. Always returns 0.
s32 fn_801AA974(u8* p, s32 unused, s32 dir, f32 t) {
    s32 done = 0;
    if (*(s32*)(p + 0xC) == 0 && *(s32*)(p + 0x10) == 0) {
        if (dir == 0) {
            *(s32*)(p + 0x8) = 0;
        } else {
            *(s32*)(p + 0x8) = fn_8019555C(*(u8**)(p + 0x4)) - 1;
        }
        do {
            s32 idx = *(s32*)(p + 0x8);
            if (fn_8019555C(*(u8**)(p + 0x4)) > idx) {
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), idx);
            } else {
                *(u8**)(p + 0xC) = 0;
            }
            if (dir == 0) {
                s32 n = *(s32*)(p + 0x8) + 1;
                if (fn_8019555C(*(u8**)(p + 0x4)) > n) {
                    *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
                } else {
                    *(u8**)(p + 0x10) = 0;
                }
                u8* e = *(u8**)(p + 0x10);
                if (e != 0 && UIAnimKey_GetTime(e) <= t) {
                    *(s32*)(p + 0x8) = *(s32*)(p + 0x8) + 1;
                } else {
                    done = 1;
                }
            } else {
                u8* e = StridedArray_GetAt(*(u8**)(p + 0x4), *(s32*)(p + 0x8) - 1);
                *(u8**)(p + 0x10) = e;
                if (e != 0 && UIAnimKey_GetTime(e) >= t) {
                    *(s32*)(p + 0x8) = *(s32*)(p + 0x8) - 1;
                } else {
                    done = 1;
                }
            }
        } while (*(s32*)(p + 0xC) != 0 && *(s32*)(p + 0x10) != 0 && done == 0);
        return 0;
    }
    if (dir == 0) {
        u8* e = *(u8**)(p + 0x10);
        if (e != 0 && t >= UIAnimKey_GetTime(e)) {
            s32 n = *(s32*)(p + 0x8) + 1;
            *(s32*)(p + 0x8) = n;
            if (n + 1 >= fn_8019555C(*(u8**)(p + 0x4))) {
                s32 last = fn_8019555C(*(u8**)(p + 0x4)) - 1;
                *(s32*)(p + 0x8) = last;
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), last);
                *(u8**)(p + 0x10) = 0;
                return 0;
            }
            *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
            *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n + 1);
            return 0;
        }
    }
    if (dir != 0) {
        u8* e = *(u8**)(p + 0x10);
        if (e != 0 && t <= UIAnimKey_GetTime(e)) {
            s32 n = *(s32*)(p + 0x8) - 1;
            *(s32*)(p + 0x8) = n;
            if (n - 1 < 0) {
                *(s32*)(p + 0x8) = 0;
                *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), 0);
                *(u8**)(p + 0x10) = 0;
                return 0;
            }
            *(u8**)(p + 0xC) = StridedArray_GetAt(*(u8**)(p + 0x4), n);
            *(u8**)(p + 0x10) = StridedArray_GetAt(*(u8**)(p + 0x4), n - 1);
        }
    }
    return 0;
}

// 0x801AAF14
// Advances an anim-track player from oldPos to newPos (rev = playing backwards): first the entries
// passed when the position wrapped (current index +8 .. end, or down to 0 when reversed; the entry
// at the current index is fired each time, as in the original), then every following entry whose
// time (UIAnimKey_GetTime) lies up to newPos (down to it when reversed), moving the index (+8; -2 = none).
s32 fn_801AAF14(u8* self, f32 oldPos, f32 newPos, s32 loop, s32 rev) {
    if (*(s32*)(self + 0x8) <= -1) fn_801AB3DC(self, oldPos, loop, rev);
    s32 n = fn_8019555C(*(u8**)(self + 0x4));
    if ((rev == 0 && oldPos > newPos) || (rev != 0 && oldPos < newPos)) {
        if (rev == 0) {
            s32 i = *(s32*)(self + 0x8);
            if (i != -2) {
                for (; i < n; i++) {
                    AnimEntryFire(self, ListEntry(*(u8**)(self + 0x4), *(s32*)(self + 0x8)));
                }
            }
            *(s32*)(self + 0x8) = (n > 0) ? 0 : -2;
        } else {
            s32 i = *(s32*)(self + 0x8);
            if (i != -2) {
                for (; i >= 0; i--) {
                    AnimEntryFire(self, ListEntry(*(u8**)(self + 0x4), *(s32*)(self + 0x8)));
                }
            }
            *(s32*)(self + 0x8) = (n > 0) ? n - 1 : -2;
        }
    }
    s32 cur = *(s32*)(self + 0x8);
    u8* e = (cur == -2) ? NULL : ListEntry(*(u8**)(self + 0x4), cur);
    while (e != NULL) {
        if (rev == 0) {
            if (!(UIAnimKey_GetTime(e) <= newPos)) { e = NULL; continue; }
            AnimEntryFire(self, e);
            s32 next = *(s32*)(self + 0x8) + 1;
            *(s32*)(self + 0x8) = next;
            if (next < n) {
                e = ListEntry(*(u8**)(self + 0x4), next);
            } else {
                *(s32*)(self + 0x8) = -2;
                e = NULL;
            }
        } else {
            if (!(UIAnimKey_GetTime(e) >= newPos)) { e = NULL; continue; }
            AnimEntryFire(self, e);
            s32 next = *(s32*)(self + 0x8) - 1;
            *(s32*)(self + 0x8) = next;
            if (next < n) {
                e = ListEntry(*(u8**)(self + 0x4), next);
            } else {
                *(s32*)(self + 0x8) = -2;
                e = NULL;
            }
        }
    }
    return 0;
}

// 0x801AB56C
// Advances a UI animation player by dt: moves the playhead (+0x24) by speed (+0x28), wraps it when the
// loop flag (+0x1C bit 0) is set or clamps it at the ends and reports the end. Pushes the new time to
// each of the five track slots (+0x4..+0x14); on a loop wrap restarts the tracks, and notifies the
// listener (+0x18) when the time changed. Returns 1 when a non-looping animation reached its end.
s32 fn_801AB56C(void* h, f32 dt) {
    u8* obj = (u8*)h;
    s32 wrapped = 0;
    s32 ended = 0;
    u32 flags = *(u32*)(obj + 0x1C);
    if (flags & 2) return 0;
    f32 speed = *(f32*)(obj + 0x28);
    s32 rev = speed < 0.0f;
    f32 oldPos = *(f32*)(obj + 0x24);
    s32 loop = flags & 1;
    f32 pos = oldPos + dt * speed;
    *(f32*)(obj + 0x24) = pos;
    if (pos < 0.0f || pos > *(f32*)(obj + 0x20)) {
        if (loop == 0) {
            ended = 1;
            if (rev == 0) {
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x20);
            } else {
                *(f32*)(obj + 0x24) = 0.0f;
            }
        } else {
            if (rev == 0) {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) - *(f32*)(obj + 0x20);
            } else {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) + *(f32*)(obj + 0x20);
            }
            if (*(u32*)(obj + 0x1C) & 4) {
                for (s32 i = 0; i < 5; i++) {
                    u8* slot = *(u8**)(obj + 4 + i * 4);
                    if (slot != NULL) {
                        u8* list = *(u8**)(slot + 4);
                        u8* last = StridedArray_GetAt(list, fn_8019555C(list) - 1);
                        u8* first = StridedArray_GetAt(*(u8**)(slot + 4), 0);
                        f32 v[4];
                        UIAnimTrack_GetValue((u8*)v, last);
                        UIAnimTrack_SetValue(first, (u8*)v);
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(obj + 4 + i * 4);
        if (slot != NULL) {
            if (wrapped != 0) {
                *(s32*)(slot + 0xC) = 0;
                *(s32*)(slot + 0x10) = 0;
            }
            fn_801AA7D8(slot, loop, rev, *(f32*)(obj + 0x24));
        }
    }
    if (oldPos != *(f32*)(obj + 0x24) && *(s32*)(obj + 0x18) != 0) {
        fn_801AAF14(*(u8**)(obj + 0x18), oldPos, *(f32*)(obj + 0x24), loop, rev);
    }
    return ended;
}
}
