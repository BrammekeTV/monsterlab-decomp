#include "types.h"
#include "revolution.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   fn_801719DC(void* p);                                    // 0x801719DC

void*  UIEngineAlloc(s32 size, const char* file, void* tag, s32 line); // 0x8018D428 (alloc)

void   UIElement_InitBase(void* obj);                                  // 0x8019B2F4 (UI element base init)

s32    UIElement_ApplyBlendMode(void* obj);                                  // 0x8019B7D8

extern const char gStrUIModelCpp[];   // 0x80382F10 ("UIModel.cpp")

extern u8 gUIModelVtable[];           // 0x80382F1C (vtable)

extern s32 lbl_805F9460;            // 0x805F9460

void  UIDebugLog(const char* fmt, ...);                                  // 0x8018D370 (debug log)

extern const char lbl_80381C98[];   // 0x80381C98 (log string)

s32   UIElement_Update(u8* obj, f32 dt);                      // 0x8019B6CC (UI element base update)

u8*   UIRenderModule_TopMatrix(u8* obj);                              // 0x80196B24 (top of the transform stack)

u8*   UIRenderModule_TopColor(u8* p);                              // 0x80196C9C (current tint record)

extern void* gUiRenderModule;  // 0x805FB658 (global render object)
}

extern "C" {
// 0x80191A5C
// Unimplemented script callback: only logs a message (args unused).
void UIModel_SetModel(u32 a0, BOOL a1) {
    (void)a0;
    (void)a1;
    UIDebugLog(lbl_80381C98);
}

// 0x801A2588
// UIModel constructor: identity-style defaults (0/1 float blocks at +0x148..+0x184).
void* UIModel_Create(void) {
    u8* o = (u8*)UIEngineAlloc(0x188, gStrUIModelCpp, &lbl_805F9460, 0x26);
    if (o != NULL) {
        *(void**)(o + 0x138) = gUIModelVtable;
    }
    UIElement_InitBase(o);
    *(s32*)(o + 0x60) = 2;
    *(s32*)(o + 0x13C) = 2;
    *(s32*)(o + 0x140) = 0;
    *(s32*)(o + 0x144) = -1;
    *(f32*)(o + 0x148) = 1.0f;
    *(f32*)(o + 0x14C) = 0.0f;
    *(f32*)(o + 0x150) = 0.0f;
    *(f32*)(o + 0x154) = 0.0f;
    *(f32*)(o + 0x158) = 1.0f;
    *(f32*)(o + 0x15C) = 0.0f;
    *(f32*)(o + 0x160) = 0.0f;
    *(f32*)(o + 0x164) = 0.0f;
    *(f32*)(o + 0x168) = 1.0f;
    *(f32*)(o + 0x16C) = 0.0f;
    *(f32*)(o + 0x170) = 0.0f;
    *(f32*)(o + 0x174) = 0.0f;
    *(f32*)(o + 0x178) = 1.0f;
    *(f32*)(o + 0x17C) = 1.0f;
    *(f32*)(o + 0x180) = 1.0f;
    *(f32*)(o + 0x184) = 1.0f;
    return o;
}
}

// 0x801A2748
// Clears the value at +0x140 when it is set; always returns -1.
extern "C" s32 UIModel_UnloadAsset(u8* a3) {
    if (*(s32*)(a3 + 0x140) != 0) {
        *(s32*)(a3 + 0x140) = 0;
    }
    return -1;
}

extern "C" {
// 0x801A2764
// UI element update: multiplies the 4-float colour at +0x80 by the current tint into +0x178 (copies it
// when there is no tint), then concatenates the 3x4 matrix at +0xF0 with the top of the transform stack
// into +0x148 and pushes both results to the child record behind +0x140.
s32 UIModel_Update(u8* obj, f32 dt) {
    typedef void (*Fn)(u8*, s32);
    UIElement_Update(obj, dt);
    u8* tint = UIRenderModule_TopColor((u8*)gUiRenderModule);
    if (tint != NULL) {
        *(f32*)(obj + 0x178) = *(f32*)(obj + 0x80) * *(f32*)(tint + 0x0);
        *(f32*)(obj + 0x17c) = *(f32*)(obj + 0x84) * *(f32*)(tint + 0x4);
        *(f32*)(obj + 0x180) = *(f32*)(obj + 0x88) * *(f32*)(tint + 0x8);
        *(f32*)(obj + 0x184) = *(f32*)(obj + 0x8c) * *(f32*)(tint + 0xc);
    } else {
        *(f32*)(obj + 0x178) = *(f32*)(obj + 0x80);
        *(f32*)(obj + 0x17c) = *(f32*)(obj + 0x84);
        *(f32*)(obj + 0x180) = *(f32*)(obj + 0x88);
        *(f32*)(obj + 0x184) = *(f32*)(obj + 0x8c);
    }
    (*(Fn*)(*(u8**)(obj + 0x138) + 0x30))(obj, 0x20);
    u8** child = *(u8***)(obj + 0x140);
    f32 c0 = *(f32*)(obj + 0x178);
    f32 c1 = *(f32*)(obj + 0x17c);
    f32 c2 = *(f32*)(obj + 0x180);
    f32 c3 = *(f32*)(obj + 0x184);
    if (child != NULL) {
        u8* rec = *child;
        if (rec != NULL) {
            *(f32*)(rec + 0x3c) = c0;
            *(f32*)(rec + 0x40) = c1;
            *(f32*)(rec + 0x44) = c2;
            *(f32*)(rec + 0x48) = c3;
        }
    }
    u8* a = UIRenderModule_TopMatrix((u8*)gUiRenderModule);
    f32 m[12];
    if (a != NULL) {
        f32 A0 = *(f32*)(a + 0x0),  A1 = *(f32*)(a + 0x4),  A2 = *(f32*)(a + 0x8),  A3 = *(f32*)(a + 0xc);
        f32 A4 = *(f32*)(a + 0x10), A5 = *(f32*)(a + 0x14), A6 = *(f32*)(a + 0x18), A7 = *(f32*)(a + 0x1c);
        f32 A8 = *(f32*)(a + 0x20), A9 = *(f32*)(a + 0x24), A10 = *(f32*)(a + 0x28), A11 = *(f32*)(a + 0x2c);
        f32 B0 = *(f32*)(obj + 0xf0),  B1 = *(f32*)(obj + 0xf4),  B2 = *(f32*)(obj + 0xf8),  B3 = *(f32*)(obj + 0xfc);
        f32 B4 = *(f32*)(obj + 0x100), B5 = *(f32*)(obj + 0x104), B6 = *(f32*)(obj + 0x108), B7 = *(f32*)(obj + 0x10c);
        f32 B8 = *(f32*)(obj + 0x110), B9 = *(f32*)(obj + 0x114), B10 = *(f32*)(obj + 0x118), B11 = *(f32*)(obj + 0x11c);
        m[0]  = A6 * B2 + (A0 * B0 + A3 * B1);
        m[1]  = A7 * B2 + (A1 * B0 + A4 * B1);
        m[2]  = A8 * B2 + (A2 * B0 + A5 * B1);
        m[3]  = A6 * B5 + (A0 * B3 + A3 * B4);
        m[4]  = A7 * B5 + (A1 * B3 + A4 * B4);
        m[5]  = A8 * B5 + (A2 * B3 + A5 * B4);
        m[6]  = A6 * B8 + (A0 * B6 + A3 * B7);
        m[7]  = A7 * B8 + (A1 * B6 + A4 * B7);
        m[8]  = A8 * B8 + (A2 * B6 + A5 * B7);
        m[9]  = A9 + (A6 * B11 + (A0 * B9 + A3 * B10));
        m[10] = A10 + (A7 * B11 + (A1 * B9 + A4 * B10));
        m[11] = A11 + (A8 * B11 + (A2 * B9 + A5 * B10));
    } else {
        for (s32 i = 0; i < 12; i++) m[i] = *(f32*)(obj + 0xf0 + i * 4);
    }
    for (s32 i = 0; i < 12; i++) *(f32*)(obj + 0x148 + i * 4) = m[i];
    *(f32*)(obj + 0x5c) = m[11];
    (*(Fn*)(*(u8**)(obj + 0x138) + 0x30))(obj, 0x10);
    child = *(u8***)(obj + 0x140);
    f32 s[12];
    for (s32 i = 0; i < 12; i++) s[i] = *(f32*)(obj + 0x148 + i * 4);
    if (child != NULL) {
        u8* rec = *child;
        if (rec != NULL) {
            u8* dst = *(u8**)(rec + 0x4);
            for (s32 i = 0; i < 12; i++) *(f32*)(dst + i * 4) = s[i];
        }
    }
    return 0;
}

// 0x801A2D10
// UIModel pre-draw: after the base step, if the model record (+0x140 -> first word) exists,
// copies the colour at +0x178..+0x184 into it (+0x3C..+0x48) and calls fn_801719DC on it.
s32 UIModel_Draw(u8* arg0) {
    UIElement_ApplyBlendMode(arg0);
    u8** rec = *(u8***)(arg0 + 0x140);
    if (rec != NULL) {
        u8* model = *rec;
        if (model != NULL) {
            f32 r = *(f32*)(arg0 + 0x178);
            f32 g = *(f32*)(arg0 + 0x17C);
            f32 b = *(f32*)(arg0 + 0x180);
            f32 a = *(f32*)(arg0 + 0x184);
            *(f32*)(model + 0x3C) = r;
            *(f32*)(model + 0x40) = g;
            *(f32*)(model + 0x44) = b;
            *(f32*)(model + 0x48) = a;
            fn_801719DC(**(u8***)(arg0 + 0x140));
        }
    }
    return 0;
}
}
