#include "types.h"
#include <string.h>
#include "revolution.h"
#include "game/part.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   UILogDebugf(const char* fmt, ...);               // 0x8018D2B8 (debug log)

u8*    MotionRecognizers_GetList(void);                               // 0x801B3308

void   PtrListAddUnique(u8* p, u8* q);                       // 0x801B3310

void   PtrArray_Remove(u8* p, u8* key);                     // 0x801B3378

void*  MemAllocCounted(s32 n);                              // 0x801D40E0

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                       // 0x801F61AC

extern f32  lbl_805FF87C;

extern f32  lbl_805FF89C;

extern const char gUIStrCursorNotDefined[];                       // ShowCursor log string
}

typedef f32 (*VFnFRet)(void*, f32);

extern "C" {
void UIDebugLog(const char* fmt, ...);                                     // 0x8018D370 (debug log)

s32 UIRenderModule_PushMatrix(void* gx, void* mat, f32 t);                                // 0x80196678

s32 UIRenderModule_PopMatrix(u8* a3);                                                    // 0x80196B10 (leaf)

s32 UIInput_Update(u8* arg0, f32 arg1);                                        // 0x801981FC

u32 UIInput_PressedMask(void* obj);                                                 // 0x80198320

s32 ScreenSet_Update(void* obj, f32 dt);                                         // 0x80198438

s32 fn_8018CA04(void* obj, f32* dt);                                        // 0x8018CA04

void UIWidgetWalkTree(void* obj, void* cb, void* arg);                           // 0x8019BFF8

extern const char gUIStrEngineNotInitialized[];   // 0x803812F8 ("UIEngine : not initialized ...\n")
}

extern "C++" void* gScreenSets;     // 0x805FB654

extern "C++" s32 gScreenWidth;      // 0x805F9388

extern "C++" s32 gScreenHeight;     // 0x805F938C

extern u8 gInputLock[];           // 0x8047C7D8

extern void* gUiRenderModule;          // 0x805FB658 (global render object)

extern void* gUIPadState;          // 0x805FB670

extern "C" {
s32 UIElement_UpdateTransformCallback(void* obj);                                      // 0x8018D534 (callback, address only)

void    UIElement_UpdateTransform(void* obj);                                 // 0x8019C348

extern char  lbl_803813A8[];            // 0x803813A8 debug message

extern f32   lbl_805FF894;              // 0x805FF894 lower clamp bound

extern f32   lbl_805FF898;              // 0x805FF898 upper clamp bound
}

// Vtable slot 0x2C of the object at +0x138: (self, mode, a, b, c) -> f32.
typedef f32 (*VFnPos)(u8* self, s32 mode, f32 a, f32 b, f32 c);

extern "C" {
extern u8 lbl_803813DC[];

extern u8 lbl_80381370[];

void GameLogDebug(const char* fmt, ...);                     // 0x8018D1FC

int    SysSprintf(char* buf, const char* fmt, ...);                       // 0x80142EFC

void*  UIEngine_ObjAllocNamed(u32 size, const char* file, s32 line, void* tag, const char* zone, const char* name);   // 0x801D5584

void*  Heap_Alloc(u8* heap, u32 size);                                   // 0x801EEB20

extern u8   lbl_80412BF8[];          // 0x80412BF8 (heap)

extern "C++" s32  gRendTexelsInMEM2;       // 0x805F95F8

void UIEngine_SetCursorPos(u8* arg0, f32 x, f32 y, f32 z);  // 0x8018D558
}

extern "C" {
// 0x8000CD8C
void UIEngine_UnloadUISlot(s32 a0) {
    // Empty in the original (blr): nothing to unload.
    (void)a0;
}

// 0x8018CA38
// UI engine per-frame update: polls the pad state, sends the matching UI events to the top
// screen, moves the cursor widget with the pointer, then updates the current screen set.
s32 UIEngine_Update(u8* sets, f32 dt) {
    f32 t = dt;
    if (gScreenSets == NULL) {
        UIDebugLog(gUIStrEngineNotInitialized, 0);  // r4 is never set in the original; zero keeps the variadic call clean
        return -1;
    }
    if (*(s32*)(sets + 0x84) == 0) {
        return 0;
    }
    if (gInputLock[0] == 0) {
        UIInput_Update((u8*)gUIPadState, t);
        u32 pad = UIInput_PressedMask(gUIPadState);
        if (pad & 0x1000) UIEvent_SendToTopScreen(0x23369815u);
        if (pad & 0x2000) UIEvent_SendToTopScreen(0xF777A7CAu);
        if (pad & 0x10) UIEvent_SendToTopScreen(0xBA3FC9AFu);
        if (pad & 0x20) UIEvent_SendToTopScreen(0x6E7EF670u);
        if (pad & 0x200) UIEvent_SendToTopScreen(0x24A15331u);
        if (pad & 0x80) UIEvent_SendToTopScreen(0xBAC5C692u);
        if (pad & 0x40) UIEvent_SendToTopScreen(0x4E1173C3u);
        if (pad & 0x100) UIEvent_SendToTopScreen(0x40CAFBF1u);
        if (pad & 0x800) UIEvent_SendToTopScreen(0x374BDCEAu);
        if (pad & 0x400) UIEvent_SendToTopScreen(0xFAA0C861u);
        if (pad & 0x4001) UIEvent_SendToTopScreen(0xF0E06CEEu);
        if (pad & 0x20008) UIEvent_SendToTopScreen(0x6E84F94Du);
        if (pad & 0x8002) UIEvent_SendToTopScreen(0x9A504C1Cu);
        if (pad & 0x10004) UIEvent_SendToTopScreen(0x948BC42Eu);
        u8* cursor = *(u8**)(sets + 0x7C);
        if (cursor != NULL) {
            u8* ptr = *(u8**)(sets + 0x78);
            f32 hw = 0.5f * (f32)gScreenWidth;
            f32 x = hw + hw * (*(f32*)(ptr + 0xB0) * *(f32*)(ptr + 0x90));
            f32 hh = 0.5f * (f32)gScreenHeight;
            f32 y = hh + hh * (*(f32*)(ptr + 0xB4) * *(f32*)(ptr + 0x94));
            if (x != *(f32*)(cursor + 0x68) || y != *(f32*)(cursor + 0x6C)) {
                UIEngine_SetCursorPos(sets, x, y, *(f32*)(cursor + 0x70));
            }
            if (*(u8*)(sets + 0x80) != 0) {
                u8* c = *(u8**)(sets + 0x7C);
                f32 r = (*(VFnFRet*)(*(u8**)(c + 0x138) + 0x18))(c, t);
                UIRenderModule_PushMatrix(gUiRenderModule, *(u8**)(sets + 0x7C) + 0xF0, r);
                UIWidgetWalkTree(*(void**)(sets + 0x7C), (void*)fn_8018CA04, &t);
                UIRenderModule_PopMatrix((u8*)gUiRenderModule);
            }
        }
    }
    return ScreenSet_Update(*(void**)((u8*)gScreenSets + 0x84), t);
}

// 0x8018D428
// UI engine allocator: when gCurrentMemPool > 0 allocates through UIEngine_ObjAllocNamed with a
// "ui engine: <tag>" name ("zone_malloc" zone), otherwise from the heap lbl_80412BF8.
void* UIEngineAlloc(s32 arg0, const char* arg1, const char* arg2, s32 arg3) {
    char name[0x400];
    if (gRendTexelsInMEM2 > 0) {
        SysSprintf(name, "ui engine: %s", arg2);
        return UIEngine_ObjAllocNamed((u32)arg0, arg1, arg3, (void*)arg2, "zone_malloc", name);
    }
    return Heap_Alloc(lbl_80412BF8, (u32)arg0);
}

// 0x8018D4EC
// Stores the entry at index idx (obj+0x88 + idx*4) into obj+0x84; if non-null, prints its s32 value
// with the format string lbl_80381370.
void UIEngine_LogActivateScreen(u8* obj, s32 idx) {
    u8* node = *(u8**)(obj + idx * 4 + 0x88);
    if (node == NULL) return;
    *(u8**)(obj + 0x84) = node;
    GameLogDebug((const char*)lbl_80381370, *(s32*)node, idx);
}

// 0x8018D558
// Sets the cursor position on the object at +0x7C (x, y, z stored at +0x68/+0x6C/+0x70), then
// refreshes it through the object's vtable slot 0x2C and the GX helpers. Positions outside the
// clamp bounds are ignored.
void UIEngine_SetCursorPos(u8* arg0, f32 x, f32 y, f32 z) {
    u8* obj;
    VFnPos vfn;
    f32 t;

    if (x < lbl_805FF894) return;
    if (y < lbl_805FF894) return;
    if (x > lbl_805FF898) return;
    if (y > lbl_805FF898) return;

    obj = *(u8**)(arg0 + 0x7C);
    if (obj == NULL) {
        UILogDebugf(lbl_803813A8);
        return;
    }
    *(f32*)(obj + 0x68) = x;
    *(f32*)(obj + 0x6C) = y;
    *(f32*)(obj + 0x70) = z;
    obj = *(u8**)(arg0 + 0x7C);
    vfn = *(VFnPos*)(*(u8**)(obj + 0x138) + 0x2C);
    t = vfn(obj, 0x30, y, y, z);
    obj = *(u8**)(arg0 + 0x7C);
    if (*(s32*)(obj + 0x60) == 0) {
        UIRenderModule_PushMatrix(gUiRenderModule, obj + 0xF0, t);
        UIWidgetWalkTree(*(void**)(arg0 + 0x7C), (void*)UIElement_UpdateTransformCallback, NULL);
        UIRenderModule_PopMatrix((u8*)gUiRenderModule);
    }
    UIElement_UpdateTransform(*(void**)(arg0 + 0x7C));
}

// Copies three floats from the source object (sets->+0x7C) into out. When the source is
// missing, logs the debug string instead (no float args).
// 0x8018D68C
void UIEngine_GetCursorPosImpl(f32* out, void* sets) {
    u8* src = *(u8**)((u8*)sets + 0x7C);

    if (src != NULL) {
        *(f32*)((u8*)out + 0x0) = *(f32*)(src + 0x68);
        *(f32*)((u8*)out + 0x4) = *(f32*)(src + 0x6C);
        *(f32*)((u8*)out + 0x8) = *(f32*)(src + 0x70);
        return;
    }
    UILogDebugf((const char*)lbl_803813DC, (void*)src);
}

// 0x8018D6C8
// Returns the cursor block at +0x7C (offset +0x68), or NULL with a debug log if no cursor.
// The asm does not set r4 before the log call, so arg1 (the caller's r4) is forwarded.
u8* UIEngine_GetCursorPos(u8* arg0, s32 arg1) {
    u8* cursor = *(u8**)(arg0 + 0x7C);
    if (cursor != NULL) {
        return cursor + 0x68;
    }
    UILogDebugf((const char*)lbl_803813DC, arg1);
    return NULL;
}

// 0x8018DBB8
// Shows or hides the UI cursor; when shown, makes sure the cursor object exists
// (at +0x78) and positions it.
void UIEngine_ShowCursor(u8* p, s32 show) {
    u8* cursor = *(u8**)(p + 0x7C);
    if (cursor == NULL) {
        UILogDebugf(gUIStrCursorNotDefined);
        return;
    }
    u8* vt = *(u8**)(cursor + 0x138);
    if (show != 0) {
        ((void (*)(u8*, s32)) * (void**)(vt + 0x2C))(cursor, 2);
        if (MotionRecognizers_GetList() != NULL) {
            if (*(u8**)(p + 0x78) == NULL) {
                u8* obj = (u8*)MemAllocCounted(0xBC);
                if (obj != NULL) {
                    ScreenspacePositionDetector_Construct(obj, 0);
                }
                *(u8**)(p + 0x78) = obj;
                *(f32*)(obj + 0xB0) = lbl_805FF87C;
                *(f32*)(obj + 0xB4) = lbl_805FF89C;
            }
            PtrListAddUnique(MotionRecognizers_GetList(), *(u8**)(p + 0x78));
        }
    } else {
        ((void (*)(u8*, s32)) * (void**)(vt + 0x30))(cursor, 2);
        if (MotionRecognizers_GetList() != NULL) {
            PtrArray_Remove(MotionRecognizers_GetList(), *(u8**)(p + 0x78));
        }
    }
}
}
