#include "types.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4

void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18

void*       UIScreenSet_FindTextureList(void* set, u32 hash);              // 0x80198F74

void        UILogDebugf(const char* fmt, ...);             // 0x8018D2B8 (debug log)

void        UIDebugLog(const char* fmt, ...);             // 0x8018D370 (debug log)

const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)
}

typedef void (*VFnI)(void*, s32);

typedef void (*VFnF)(void*, f32);

extern "C" {
s32    UISetTexture(u8* el, s32 tex);                           // 0x801A11FC

void*  UIEngineAlloc(s32 size, const char* file, void* tag, s32 line); // 0x8018D428 (alloc)

s32 UIRenderModule_PushMatrix(void* gx, void* mat, f32 t);                   // 0x80196678

s32    UIRenderModule_PopMatrix(u8* a3);                                     // 0x80196B10 (leaf)

s32 UIRenderModule_PushColor(u8* arg0, const f32* arg1);                   // 0x80196B4C

s32    UIRenderModule_PopColor(u8* a3);                                     // 0x80196C88 (leaf)

s32    UITextureList_GetCount(u8* a3);                                     // 0x8019AD6C (leaf)

u32    UITextureList_GetTextureByIndex(void* obj, s32 index);                       // 0x8019AC00

void   UIElement_InitBase(void* obj);                                  // 0x8019B2F4 (UI element base init)

s32 UIElement_Update(u8* arg0, f32 farg0);                           // 0x8019B6CC (UI element base update)

u8*    UIGraphic_Create(s32 kind);                                   // 0x8019F9B8 (UI element factory)

extern const char gStrUISlideshowCpp[];   // 0x80382E90 ("UISlideshow.cpp")

extern u8 gUIImageVtable[];           // 0x80382E2C (vtable)

extern u8 gUISlideshowVtable[];           // 0x80382EA0 (vtable)

extern s32 lbl_805F9450;            // 0x805F9450

extern void* gUiRenderModule;          // 0x805FB658 (global render object)

void UISlideshow_ClearPaused(u8* el);  // 0x801A23E4

void UISlideshow_Rewind(u8* arg0);  // 0x801A23F8

void UISlideshow_SetPaused(u8* el);  // 0x801A2510

void UISlideshow_Unpause(u8* el);  // 0x801A2524

void UISlideshow_SetImageList(u8* arg0, void* arg1);  // 0x801A1DC8

void UISlideshow_NextImage(u8* arg0);  // 0x801A21CC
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

// Same for slideshow (type 2, subtype 4).
static u8* FindSlideshow(u32 hash) {
    u8* el = FindElementD(hash);
    if (el == NULL) return NULL;
    if (*(s32*)(el + 0x60) != 2) {
        UIDebugLog(gUIStringBlock + 0x3d0, FormatHashString(hash));
        return NULL;
    }
    if (*(s32*)(el + 0x13c) != 4) {
        UIDebugLog(gUIStringBlock + 0x4c8, FormatHashString(hash));
        return NULL;
    }
    return el;
}

extern "C" {
// 0x80191E94
void UISlideshow_Start(u32 a0) {
    u8* el = FindSlideshow(a0);
    if (el != NULL) UISlideshow_ClearPaused(el);
}

// 0x80191F78
void UISlideshow_Stop(u32 a0) {
    u8* el = FindSlideshow(a0);
    if (el != NULL) UISlideshow_Rewind(el);
}

// 0x8019205C
void UISlideshow_Pause(u32 a0) {
    u8* el = FindSlideshow(a0);
    if (el != NULL) UISlideshow_SetPaused(el);
}

// 0x80192140
void UISlideshow_Resume(u32 a0) {
    u8* el = FindSlideshow(a0);
    if (el != NULL) UISlideshow_Unpause(el);
}

// 0x80192224
// Looks up the named texture list in the current screen set and gives it to the slideshow.
void UISlideshow_SetUITextureList(u32 a0, u32 a1) {
    u8* el = FindSlideshow(a0);
    if (el == NULL) return;
    void* list = UIScreenSet_FindTextureList(ScreenSetsCurrent(gScreenSets), a1);
    if (list == NULL) {
        UIDebugLog(gUIStringBlock + 0x500, a1);
        return;
    }
    UISlideshow_SetImageList(el, list);
}

// 0x801A1B64
// UISlideshow constructor: two child elements (kind 0) at +0x164/+0x168, crossfade timing
// 3.0s hold / 0.5s fade, first image shown on child 1.
void* UISlideshow_Create(void) {
    u8* o = (u8*)UIEngineAlloc(0x16C, gStrUISlideshowCpp, &lbl_805F9450, 0x2F);
    if (o != NULL) {
        *(void**)(o + 0x138) = gUISlideshowVtable;
        u8* c = *(u8**)(o + 0x164);
        if (c != NULL) {
            *(void**)(c + 0x138) = gUIImageVtable;
        }
        c = *(u8**)(o + 0x168);
        if (c != NULL) {
            *(void**)(c + 0x138) = gUIImageVtable;
        }
    }
    UIElement_InitBase(o);
    *(s32*)(o + 0x60) = 2;
    *(s32*)(o + 0x13C) = 4;
    *(void**)(o + 0x140) = NULL;
    *(s32*)(o + 0x144) = 0;
    *(f32*)(o + 0x154) = 3.0f;
    *(f32*)(o + 0x158) = 0.5f;
    *(s32*)(o + 0x14C) = 0;
    *(s32*)(o + 0x150) = 1;
    for (s32 i = 0; i < 2; i++) {
        u8* ch = UIGraphic_Create(0);
        *(u8**)(o + 0x164 + i * 4) = ch;
        *(f32*)(ch + 0x68) = 0.0f;
        *(f32*)(ch + 0x6C) = 0.0f;
        *(f32*)(ch + 0x70) = (f32)i;
        ch = *(u8**)(o + 0x164 + i * 4);
        *(f32*)(ch + 0x74) = 1.0f;
        *(f32*)(ch + 0x78) = 1.0f;
        *(f32*)(ch + 0x7C) = 1.0f;
        ch = *(u8**)(o + 0x164 + i * 4);
        (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 8);
    }
    *(s32*)(o + 0x148) = 0;
    *(f32*)(o + 0x15C) = 0.0f;
    *(f32*)(o + 0x160) = -1.0f;
    void* list = *(void**)(o + 0x140);
    s32 tex = list != NULL ? (s32)UITextureList_GetTextureByIndex(list, *(s32*)(o + 0x148)) : 0;
    UISetTexture(*(u8**)(o + 0x164 + *(s32*)(o + 0x150) * 4), tex);
    *(f32*)(*(u8**)(o + 0x164 + *(s32*)(o + 0x150) * 4) + 0x8C) = 1.0f;
    UISetTexture(*(u8**)(o + 0x164 + *(s32*)(o + 0x14C) * 4), 0);
    *(f32*)(*(u8**)(o + 0x164 + *(s32*)(o + 0x14C) * 4) + 0x8C) = 0.0f;
    for (s32 i = 0; i < 2; i++) {
        u8* ch = *(u8**)(o + 0x164 + i * 4);
        (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x20);
    }
    return o;
}

// 0x801A1DC8
// Slideshow: sets the image list at +0x140; if it changed, restarts at image 0 with the fade
// timer reset and shows the first image on the current child.
void UISlideshow_SetImageList(u8* arg0, void* arg1) {
    if (*(void**)(arg0 + 0x140) == arg1) {
        return;
    }
    *(void**)(arg0 + 0x140) = arg1;
    *(s32*)(arg0 + 0x148) = 0;
    *(f32*)(arg0 + 0x15C) = 0.0f;
    *(f32*)(arg0 + 0x160) = -1.0f;
    s32 tex = arg1 != NULL ? (s32)UITextureList_GetTextureByIndex(arg1, 0) : 0;
    UISetTexture(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4), tex);
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 1.0f;
    UISetTexture(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4), 0);
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4) + 0x8C) = 0.0f;
    for (s32 i = 0; i < 2; i++) {
        u8* ch = *(u8**)(arg0 + 0x164 + i * 4);
        (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x20);
    }
}

// 0x801A1F40
// Slideshow update: advances the hold timer (next image after +0x154 seconds), runs the
// crossfade alpha on the two children, then the base update, virtual notifications and the
// children's own updates. Returns 0.
s32 UISlideshow_Update(u8* arg0, f32 farg0) {
    s32 flags = 0;
    if (*(void**)(arg0 + 0x140) != NULL && !(*(u32*)(arg0 + 0x64) & 4)) {
        f32 t = *(f32*)(arg0 + 0x15C) + farg0;
        *(f32*)(arg0 + 0x15C) = t;
        if (t >= *(f32*)(arg0 + 0x154)) {
            UISlideshow_NextImage(arg0);
        }
        f32 fade = *(f32*)(arg0 + 0x160);
        if (fade >= 0.0f) {
            fade -= farg0;
            *(f32*)(arg0 + 0x160) = fade;
            if (fade > 0.0f) {
                f32 a = fade / *(f32*)(arg0 + 0x158);
                *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4) + 0x8C) = a;
                if (*(u32*)(arg0 + 0x64) & 0x20000) {
                    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 1.0f - a;
                }
            } else {
                *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4) + 0x8C) = 0.0f;
                if (*(u32*)(arg0 + 0x64) & 0x20000) {
                    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 1.0f;
                }
                *(f32*)(arg0 + 0x160) = -1.0f;
            }
            u8* ch = *(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4);
            (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x20);
            if (*(u32*)(arg0 + 0x64) & 0x20000) {
                ch = *(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4);
                (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x20);
            }
        }
    }
    UIElement_Update(arg0, farg0);
    if (*(u32*)(arg0 + 0x64) & 0x10) {
        flags = 0x10;
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x10);
    }
    if (*(u32*)(arg0 + 0x64) & 0x20) {
        flags |= 0x20;
        (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x20);
    }
    UIRenderModule_PushMatrix(gUiRenderModule, arg0 + 0xF0, farg0);
    UIRenderModule_PushColor((u8*)gUiRenderModule, (const f32*)(arg0 + 0x80));
    for (s32 i = 0; i < 2; i++) {
        u8* ch;
        if (flags != 0) {
            ch = *(u8**)(arg0 + 0x164 + i * 4);
            (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, flags);
        }
        ch = *(u8**)(arg0 + 0x164 + i * 4);
        if (*(u32*)(ch + 0x64) & 0x38) {
            (*(VFnF*)(*(u8**)(ch + 0x138) + 0x18))(ch, farg0);
            (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x30))(arg0, 0x38);
        }
    }
    UIRenderModule_PopMatrix((u8*)gUiRenderModule);
    UIRenderModule_PopColor((u8*)gUiRenderModule);
    return 0;
}

// 0x801A21CC
// Slideshow: advances to the next image (wrapping at the list size), swaps the front/back
// children, starts the fade timer and shows the new image on the new front child.
void UISlideshow_NextImage(u8* arg0) {
    *(f32*)(arg0 + 0x15C) = 0.0f;
    *(f32*)(arg0 + 0x160) = *(f32*)(arg0 + 0x158);
    u8* list = *(u8**)(arg0 + 0x140);
    if (list == NULL) {
        return;
    }
    *(s32*)(arg0 + 0x148) = *(s32*)(arg0 + 0x148) + 1;
    if (*(s32*)(arg0 + 0x148) >= UITextureList_GetCount(list)) {
        *(s32*)(arg0 + 0x148) = 0;
    }
    s32 cur = *(s32*)(arg0 + 0x14C);
    s32 next = 1 - cur;
    *(s32*)(arg0 + 0x150) = cur;
    *(s32*)(arg0 + 0x14C) = next;
    *(f32*)(*(u8**)(arg0 + 0x164 + next * 4) + 0x70) = 0.0f;
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x70) = 1.0f;
    void* l2 = *(void**)(arg0 + 0x140);
    s32 tex = l2 != NULL ? (s32)UITextureList_GetTextureByIndex(l2, *(s32*)(arg0 + 0x148)) : 0;
    UISetTexture(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4), tex);
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4) + 0x8C) = 1.0f;
    if (*(u32*)(arg0 + 0x64) & 0x20000) {
        *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 0.0f;
    } else {
        *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 1.0f;
    }
    for (s32 i = 0; i < 2; i++) {
        u8* ch = *(u8**)(arg0 + 0x164 + i * 4);
        (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x28);
    }
}

// 0x801A23E4
// UI element: calls slot 0x30 of the second vtable (at +0x138) with argument 4 (hide).
void UISlideshow_ClearPaused(u8* el) {
    u8* vt = *(u8**)(el + 0x138);
    ((void (*)(u8*, s32))(*(void**)(vt + 0x30)))(el, 4);
}

// 0x801A23F8
// Slideshow: restarts at image 0 (shows it on the current child, clears the other), then
// runs the element's own slot 0x2C notification with 4.
void UISlideshow_Rewind(u8* arg0) {
    void* list = *(void**)(arg0 + 0x140);
    *(s32*)(arg0 + 0x148) = 0;
    *(f32*)(arg0 + 0x15C) = 0.0f;
    *(f32*)(arg0 + 0x160) = -1.0f;
    s32 tex = list != NULL ? (s32)UITextureList_GetTextureByIndex(list, 0) : 0;
    UISetTexture(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4), tex);
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x150) * 4) + 0x8C) = 1.0f;
    UISetTexture(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4), 0);
    *(f32*)(*(u8**)(arg0 + 0x164 + *(s32*)(arg0 + 0x14C) * 4) + 0x8C) = 0.0f;
    for (s32 i = 0; i < 2; i++) {
        u8* ch = *(u8**)(arg0 + 0x164 + i * 4);
        (*(VFnI*)(*(u8**)(ch + 0x138) + 0x2C))(ch, 0x20);
    }
    (*(VFnI*)(*(u8**)(arg0 + 0x138) + 0x2C))(arg0, 4);
}

// 0x801A2510
// UI element: calls slot 0x2C of the second vtable (at +0x138) with argument 4 (show).
void UISlideshow_SetPaused(u8* el) {
    u8* vt = *(u8**)(el + 0x138);
    ((void (*)(u8*, s32))(*(void**)(vt + 0x2C)))(el, 4);
}

// 0x801A2524
// UI element: calls slot 0x30 of the second vtable (at +0x138) with argument 4 (hide).
void UISlideshow_Unpause(u8* el) {
    u8* vt = *(u8**)(el + 0x138);
    ((void (*)(u8*, s32))(*(void**)(vt + 0x30)))(el, 4);
}
}
