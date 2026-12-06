// UI slider, UI sound list and UI texture list script callbacks, plus small UI helpers
// (0x800D6B0C, 0x8011AD88, 0x801A65A0, 0x801A665C) from the 0x80188xxx-0x801A6xxx range.
#include <string.h>
#include "types.h"
#include "game/script_callbacks.h"

extern "C" {
void*       ScreenSetsCurrent(void* sets);                       // 0x8018D1E4

void*       UIScreenSet_FindTextureList(void* set, u32 hash);                    // 0x80198F74
void*       UIScreenSet_FindSoundList(void* set, u32 hash);                    // 0x80198FCC
void        fn_8018D370(const char* fmt, ...);                   // 0x8018D370 (debug log)

u32         UISoundList_GetSoundByIndex(void* obj, s32 index);                   // 0x8019AD84
s32         UISoundList_GetCount(u8* a3);                                 // 0x8019AE94 (leaf)
void*       UITextureList_NextEntry(void* set, BOOL a1);                     // 0x8019AC78

void*       fn_801D40E0(s32 n);                                  // 0x801D40E0
void*       fn_80209814(void* v);                                // 0x80209814
s32         PlaySoundAt(void* sound, int a, const void* pos, int b); // 0x80209ABC

// Screen-set debug strings (lbl_80381868 table: +0x40, +0x238, +0x530, +0x674, +0x708, +0x73c).
extern const char lbl_80381868[];
extern const char lbl_80381D68[];                                // 0x80381D68
extern const char lbl_80381EA0[];                                // 0x80381EA0
extern const char lbl_80381EDC[];                                // 0x80381EDC
extern const char lbl_80381F0C[];                                // 0x80381F0C
extern void* lbl_805FBBAC;                                       // 0x805FBBAC (voice SFX handle)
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

// 0x80194A64
// Sound handle for index a1 in the sound list of element a0, or 0 (logs) when it is missing.
ScriptValue UISoundList_GetSound(u32 a0, s32 a1) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        fn_8018D370(lbl_80381EDC, a0);
        return 0;
    }
    u32 snd = UISoundList_GetSoundByIndex(elem, a1);
    if (snd != 0) return (ScriptValue)snd;
    fn_8018D370(lbl_80381F0C, a1);
    return 0;
}

// 0x80194C04
// Plays a random sound effect from the sound list of element a0 (non-voice slot, flags 0).
void UISoundList_PlayRandomSfx(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        fn_8018D370(lbl_80381868 + 0x674, a0);
        return;
    }
    s32 count = UISoundList_GetCount((u8*)elem);
    if (count == 0) {
        fn_8018D370(lbl_80381868 + 0x73c);
        return;
    }
    s32 idx = IntervalRandomInt(0, count - 1);
    void* snd = (void*)(uintptr_t)UISoundList_GetSoundByIndex(elem, idx);
    if (snd == NULL) {
        fn_8018D370(lbl_80381868 + 0x708, idx);
        return;
    }
    if (lbl_805FBBAC == NULL) {
        void* h = fn_801D40E0(1);
        if (h != NULL) h = fn_80209814(h);
        lbl_805FBBAC = h;
    }
    PlaySoundAt(snd, 0, NULL, 0);
}

// 0x80194E14
// Same as UISoundList_PlayRandomSfx but plays through the voice handle with flags 2.
void UISoundList_PlayRandomVoiceSfx(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        fn_8018D370(lbl_80381868 + 0x674, a0);
        return;
    }
    s32 count = UISoundList_GetCount((u8*)elem);
    if (count == 0) {
        fn_8018D370(lbl_80381868 + 0x73c);
        return;
    }
    s32 idx = IntervalRandomInt(0, count - 1);
    void* snd = (void*)(uintptr_t)UISoundList_GetSoundByIndex(elem, idx);
    if (snd == NULL) {
        fn_8018D370(lbl_80381868 + 0x708, idx);
        return;
    }
    if (lbl_805FBBAC == NULL) {
        void* h = fn_801D40E0(1);
        if (h != NULL) h = fn_80209814(h);
        lbl_805FBBAC = h;
    }
    PlaySoundAt(snd, 0, NULL, 2);
}

// 0x801949D4
// Result of UITextureList_NextEntry for texture list a0 at a1, or 0 (logs) when a list or entry is missing.
ScriptValue UITextureList_GetNextTexture(u32 a0, BOOL a1) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindTextureList(set, a0);
    if (elem == NULL) {
        fn_8018D370(lbl_80381D68, a0);
        return 0;
    }
    ScriptValue r = (ScriptValue)(intptr_t)UITextureList_NextEntry(elem, a1);
    if (r != 0) return r;
    fn_8018D370(lbl_80381EA0, a1);
    return 0;
}

}
