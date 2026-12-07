// UI slider, UI sound list and UI texture list script callbacks, plus small UI helpers
// (0x800D6B0C, 0x8011AD88, 0x801A65A0, 0x801A665C) from the 0x80188xxx-0x801A6xxx range.
#include <string.h>
#include "types.h"
#include "game/script_callbacks.h"

extern "C" {
void*       ScreenSetsCurrent(void* sets);                       // 0x8018D1E4

void*       UIScreenSet_FindTextureList(void* set, u32 hash);                    // 0x80198F74

void        UIDebugLog(const char* fmt, ...);                   // 0x8018D370 (debug log)

void*       UITextureList_NextEntry(void* set, BOOL a1);                     // 0x8019AC78

extern const char gUIStrTextureListNotFound[];                                // 0x80381D68
extern const char lbl_80381EA0[];                                // 0x80381EA0

extern "C++" void* gScreenSets;                                  // 0x805FB654

}

extern "C" {

// 0x800D6B0C
// Resets a 0x28-byte record: three zero words, three 0.0f floats, two -1 words, a zero byte at
// +0x20 and a zero word at +0x24.
void SpawnRecord_Init(u8* p) {
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 0;
    *(f32*)(p + 0xC) = 0.0f;
    *(f32*)(p + 0x10) = 0.0f;
    *(f32*)(p + 0x14) = 0.0f;
    *(s32*)(p + 0x18) = -1;
    *(s32*)(p + 0x1C) = -1;
    *(u8*)(p + 0x20) = 0;
    *(s32*)(p + 0x24) = 0;
}

// 0x801949D4
// Result of UITextureList_NextEntry for texture list a0 at a1, or 0 (logs) when a list or entry is missing.
ScriptValue UITextureList_GetNextTexture(u32 a0, BOOL a1) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindTextureList(set, a0);
    if (elem == NULL) {
        UIDebugLog(gUIStrTextureListNotFound, a0);
        return 0;
    }
    ScriptValue r = (ScriptValue)(intptr_t)UITextureList_NextEntry(elem, a1);
    if (r != 0) return r;
    UIDebugLog(lbl_80381EA0, a1);
    return 0;
}

}
