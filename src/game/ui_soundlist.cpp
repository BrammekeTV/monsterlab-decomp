#include "types.h"
#include <string.h>
#include "game/script_callbacks.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern const char lbl_80382898[];        // 0x80382898 (log string)

extern "C" {
void UIDebugLog(const char* fmt, ...);                       // 0x8018D370 (debug log)

u8*  StridedArray_GetAt(u8* a3, s32 a4);                              // 0x8019552C (leaf)

s32 fn_8019555C(u8* a3);                                      // 0x8019555C (leaf)

const char* FormatHashString(u32 hash);                            // 0x801EB708

void*       ScreenSetsCurrent(void* sets);                       // 0x8018D1E4

void*       UIScreenSet_FindSoundList(void* set, u32 hash);                    // 0x80198FCC

u32         UISoundList_GetSoundByIndex(void* obj, s32 index);                   // 0x8019AD84

void*       MemAllocCounted(s32 n);                                  // 0x801D40E0

u8*         AudioListeners_Reset(u8* v);                                // 0x80209814

s32         PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b); // 0x80209ABC

// Screen-set debug strings (gUIStringBlock table: +0x40, +0x238, +0x530, +0x674, +0x708, +0x73c).
extern const char gUIStringBlock[];

extern const char lbl_80381EDC[];                                // 0x80381EDC

extern const char lbl_80381F0C[];                                // 0x80381F0C

extern void* gVoiceSfxHandle;                                       // 0x805FBBAC (voice SFX handle)

extern "C++" void* gScreenSets;                                  // 0x805FB654

s32 UISoundList_FindSound(u8* arg0, u32 arg1);  // 0x8019ADFC
}

extern "C" s32 UISoundList_GetCount(u8* a3);  // 0x8019AE94

extern "C" {
// Shared body of the UI sound list callbacks: finds the sound list by hash in the current screen
// set, the entry by hash in the list, makes sure the voice SFX handle exists, then plays it.
static void UISoundList_Play(u32 listHash, u32 entryHash, int flag) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* list = UIScreenSet_FindSoundList(set, listHash);
    if (list == NULL) {
        UIDebugLog(gUIStringBlock + 0x674, listHash);
        return;
    }
    s32 idx = UISoundList_FindSound((u8*)list, entryHash);
    if (idx == -1) {
        UIDebugLog(gUIStringBlock + 0x6d8, FormatHashString(entryHash));
        return;
    }
    u32 sound = UISoundList_GetSoundByIndex(list, idx);
    if (sound == 0) {
        UIDebugLog(gUIStringBlock + 0x708, idx);
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySoundAt((u8*)((void*)(intptr_t)sound), 0, NULL, flag);
}
}

extern "C" {
// 0x80194A64
// Sound handle for index a1 in the sound list of element a0, or 0 (logs) when it is missing.
ScriptValue UISoundList_GetSound(u32 a0, s32 a1) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        UIDebugLog(lbl_80381EDC, a0);
        return 0;
    }
    u32 snd = UISoundList_GetSoundByIndex(elem, a1);
    if (snd != 0) return (ScriptValue)snd;
    UIDebugLog(lbl_80381F0C, a1);
    return 0;
}

// 0x80194AF4
// Plays a sound from a UI sound list (flag 0).
void UISoundList_PlaySfx(u32 a0, u32 a1) {
    UISoundList_Play(a0, a1, 0);
}

// 0x80194C04
// Plays a random sound effect from the sound list of element a0 (non-voice slot, flags 0).
void UISoundList_PlayRandomSfx(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        UIDebugLog(gUIStringBlock + 0x674, a0);
        return;
    }
    s32 count = UISoundList_GetCount((u8*)elem);
    if (count == 0) {
        UIDebugLog(gUIStringBlock + 0x73c);
        return;
    }
    s32 idx = IntervalRandomInt(0, count - 1);
    void* snd = (void*)(uintptr_t)UISoundList_GetSoundByIndex(elem, idx);
    if (snd == NULL) {
        UIDebugLog(gUIStringBlock + 0x708, idx);
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
    PlaySoundAt((u8*)snd, 0, NULL, 0);
}

// 0x80194D04
// Plays a voice sound from a UI sound list (flag 2).
void UISoundList_PlayVoiceSfx(u32 a0, u32 a1) {
    UISoundList_Play(a0, a1, 2);
}

// 0x80194E14
// Same as UISoundList_PlayRandomSfx but plays through the voice handle with flags 2.
void UISoundList_PlayRandomVoiceSfx(u32 a0) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* elem = UIScreenSet_FindSoundList(set, a0);
    if (elem == NULL) {
        UIDebugLog(gUIStringBlock + 0x674, a0);
        return;
    }
    s32 count = UISoundList_GetCount((u8*)elem);
    if (count == 0) {
        UIDebugLog(gUIStringBlock + 0x73c);
        return;
    }
    s32 idx = IntervalRandomInt(0, count - 1);
    void* snd = (void*)(uintptr_t)UISoundList_GetSoundByIndex(elem, idx);
    if (snd == NULL) {
        UIDebugLog(gUIStringBlock + 0x708, idx);
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
    PlaySoundAt((u8*)snd, 0, NULL, 2);
}

// 0x8019ADFC
// Index of the hash arg1 in the sound list at arg0+0x4; logs the hash name and returns -1 if absent.
s32 UISoundList_FindSound(u8* arg0, u32 arg1) {
    u8* list = *(u8**)(arg0 + 0x4);
    s32 i = 0;

    while (i < fn_8019555C(list)) {
        u8* ent = StridedArray_GetAt(list, i);
        if (*(u32*)ent == arg1) {
            return i;
        }
        i++;
    }
    UIDebugLog(lbl_80382898, FormatHashString(arg1));
    return -1;
}
}

// 0x8019AE94
extern "C" s32 UISoundList_GetCount(u8* a3) {
    u8* l = *(u8**)(a3 + 4);
    if (l == 0) return 0;
    return fn_8019555C(l);
}
