// Save-file helpers, script signature table, screen-set draw, save event queue and the
// saved-game memory card callback. Verified against the asm (tools/dump.sh).
#include <stdint.h>
#include <string.h>

#include "revolution.h"
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void* gScreenSets;   // 0x805FB654 (game_ui.cpp)
extern void* lbl_805FB658;        // 0x805FB658 (game_ui.cpp), global render object

extern u8 gScriptSigs[];          // script signature table, 0x34 bytes per entry

extern "C" {

s32    UIRenderModule_BeginFrame(void* gx);                         // 0x8019600C
s32 UIRenderModule_EndFrame(void* gx);                         // 0x801960E4, result unused by caller
s32 ScreenSet_Draw(u8* set, s32 pass);              // 0x801985BC, result unused by caller
void   UIWidgetWalkTree(void* obj, void* cb, void* arg);   // 0x8019BFF8
s32    fn_8018CD34(void* obj);                        // 0x8018CD34, draw callback

void   ScriptSigFinalize(u8* sig);                    // 0x801DC658

}

extern "C" {

// 0x8018CD70
// Draws the screen sets for one pass. Pass 2 also runs the object's draw slot 0x1C and the
// UIWidgetWalkTree callback, then finishes with two GX pipe command pairs.
// Returns -1 when there is nothing to draw, else 0.
s32 ScreenSetsDraw(void* sets, s32 pass) {
    u8* s = (u8*)sets;
    if (gScreenSets == NULL) return -1;
    if (*(s32*)(s + 0x84) == 0) return -1;
    UIRenderModule_BeginFrame(lbl_805FB658);
    UIRenderModule_EndFrame(lbl_805FB658);
    ScreenSet_Draw(*(u8**)(s + 0x84), pass);
    if (pass == 2) {
        u8* obj = *(u8**)(s + 0x7C);
        if (obj != NULL && (*(s32*)(obj + 0x64) & 2)) {
            u8* sub = *(u8**)(obj + 0x138);
            s32 (*slot)(void*) = (s32 (*)(void*))(*(void**)(sub + 0x1C));
            slot(obj);
            obj = *(u8**)(s + 0x7C);
            if (*(s32*)(obj + 0x60) == 0) UIWidgetWalkTree(obj, (void*)fn_8018CD34, NULL);
        }
    }
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00000F;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x80000005;
    return 0;
}

// 0x801DC7D4
// Fills one entry of the script signature table (0x34 bytes, indexed by id) and finalizes it.
// Ignores ids >= 0x211 and argc > 8.
void ScriptSigDefine(u32 id, u32 ret, u32 argc, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4,
                     u32 a5, u32 a6, u32 a7) {
    if (id >= 0x211) return;
    if (argc > 8) return;
    u8* sig = gScriptSigs + id * 0x34;
    *(u32*)(sig + 0x0) = id;
    *(u32*)(sig + 0x4) = ret;
    *(u32*)(sig + 0x8) = argc;
    *(s32*)(sig + 0xC) = -1;
    *(u32*)(sig + 0x14) = a0;
    *(u32*)(sig + 0x18) = a1;
    *(u32*)(sig + 0x1C) = a2;
    *(u32*)(sig + 0x20) = a3;
    *(u32*)(sig + 0x24) = a4;
    *(u32*)(sig + 0x28) = a5;
    *(u32*)(sig + 0x2C) = a6;
    *(u32*)(sig + 0x30) = a7;
    ScriptSigFinalize(sig);
}

}  // extern "C"
