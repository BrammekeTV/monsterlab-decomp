// Small functions in 0x801Fxxxx-0x8020xxxx: audio slot table, cleanup and volume helpers.
#include "types.h"
#include "revolution.h"   // MEMAllocator, MEMFreeToAllocator

// Globals (C++ linkage, defined elsewhere or in the original binary).
extern u8  gWorldState[];           // 0x803E6D00
extern "C" MEMAllocator gSysAllocator;   // 0x803F2870 (heap allocator)
extern u8  gHomeButtonIconFadeQuad[];          // 0x804FD9E0 (0x60-byte float block, reset by HomeButtonIcon_Init)
extern u8  lbl_805F98B0[];          // 0x805F98B0 (flag byte, set by Audio_ResetState)
extern u8  lbl_805F98C1;            // 0x805F98C1 (flag byte checked by MusicStream_TickDoneTimer)
extern f32 lbl_805F98D0;            // 0x805F98D0 (last clamped level, see Audio_SetVoiceLevelClamped)
extern u8  lbl_805FBA38[];          // 0x805FBA38
extern u8  lbl_805FBA3C[];          // 0x805FBA3C
extern u8  lbl_805FBA50[];          // 0x805FBA50
extern u8  lbl_805FBA54[];          // 0x805FBA54
extern s32 lbl_805FBA58;            // 0x805FBA58
extern s32 lbl_805FBA5C;            // 0x805FBA5C
extern s32 lbl_805FBA60;            // 0x805FBA60
extern s32 lbl_805FBA64;            // 0x805FBA64
extern s32 lbl_805FBA68;            // 0x805FBA68
extern u32 lbl_805FBA78;            // 0x805FBA78 (value stored by HomeButtonIcon_Init)
extern void* lbl_805FBA90;          // 0x805FBA90 (allocated block freed by Audio_Teardown)
extern void* lbl_805FBADC;          // 0x805FBADC (buffer freed by Audio_Teardown)
extern u8  lbl_805FBAB8;            // 0x805FBAB8 (flag byte cleared by Audio_Teardown)
extern s32 gAudioBusy;            // 0x805FBAE0 (re-entrancy guard, set to 1 while a slot op runs)
extern u8  gMusicStreamBlocks[];          // 0x8051DAD0 (state block; +0xB4 checked by MusicStream_TickDoneTimer)
extern u8  gAudioAlarm[];          // 0x8051E600 (object passed to fn_80234418)
extern u8  lbl_8051E680[];          // 0x8051E680 (0x28-byte records)
extern u8  gVoiceSlots[];          // 0x8051E6A8 (0x228-byte records, see Audio_SetVoiceLevelClamped)
extern u8  gSoundTable[];          // 0x80524E28 (0x60 slot entries of 0x58 bytes)
extern f32 lbl_806002DC;            // 0x806002DC (float constant, value not verified)
extern f32 lbl_806002E0;            // 0x806002E0 (float constant, value not verified)
extern f32 lbl_80600354;            // 0x80600354 (lower clamp bound, Audio_SetVoiceLevelClamped)
extern f32 lbl_80600358;            // 0x80600358 (upper clamp bound, Audio_SetVoiceLevelClamped)

extern "C" {

// Callee prototypes (C linkage, matching their definitions elsewhere).
void  BufferFree(void* p);                                       // 0x801D4980
BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408
s32   fn_801B62A4(u8* a3);                                       // 0x801B62A4
s32   Audio_StartSound(u8* audio, u8* desc, s32 c);                   // 0x801FE52C (return type from use)
void  Audio_FreeSlotByHandle(u8* audio, s32 handle);                        // 0x801FF2A8 (return value unused)
void  fn_80234418(void* p);                                      // 0x80234418
void  AXQuit(void);                                         // 0x80257C88 (return value unused)
void  MIXQuit(void);                                         // 0x80260AB0 (return value unused)
void  AXARTQuit(void);                                         // 0x80263F4C (return value unused)

}  // extern "C"

// Finds the slot entry for a 32-bit id: the high half is the slot index (0..0x5F), the low
// half must match the id stored at the start of that entry. Returns NULL for -1 and misses.
static u8* FindSlotEntry(s32 id) {
    s32 idx;
    u8* e;

    if (id == -1) {
        return NULL;
    }
    idx = id >> 16;
    if (idx < 0 || idx >= 0x60) {
        return NULL;
    }
    e = gSoundTable + idx * 0x58;
    if ((u16)id != (u16)*(s32*)e) {
        return NULL;
    }
    return e;
}

extern "C" {

// 0x801FBE04
// Resets the audio state flags and counters to their idle values.
void Audio_ResetState(void) {
    *(u8*)lbl_805F98B0 = 1;
    *(u8*)lbl_805FBA38 = 0;
    *(s32*)lbl_805FBA3C = 0;
    *(s32*)lbl_805FBA50 = 0;
    *(s32*)lbl_805FBA54 = 0;
    lbl_805FBA58 = 0;
    lbl_805FBA5C = 0;
    lbl_805FBA60 = 0;
    lbl_805FBA64 = 0;
    lbl_805FBA68 = 0;
}

// 0x801FC038
// Stores the argument in lbl_805FBA78 and writes the float constants lbl_806002DC /
// lbl_806002E0 into fixed offsets of the 0x60-byte block at gHomeButtonIconFadeQuad.
void HomeButtonIcon_Init(u32 arg0) {
    lbl_805FBA78 = arg0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x0) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x4) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0xC) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x10) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x14) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x18) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x1C) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x24) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x28) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x2C) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x30) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x34) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x3C) = lbl_806002DC;
    *(f32*)(gHomeButtonIconFadeQuad + 0x40) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x44) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x48) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x4C) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x54) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x58) = lbl_806002E0;
    *(f32*)(gHomeButtonIconFadeQuad + 0x5C) = lbl_806002E0;
}

// 0x801FD1F0
// Tears down the audio resources, if the object at arg0 is flagged as active.
// The original also has a branch that would call WPADControlSpeaker with a 5 stored into
// lbl_8051E680+0x24, but it tests the constant 0 and is never taken, so it is omitted.
void Audio_Teardown(void* arg0) {
    u8* self = (u8*)arg0;
    s32 prev;

    prev = gAudioBusy;
    gAudioBusy = 1;
    if (*(u8*)(self + 0x2AC) == 0) {
        gAudioBusy = prev;
        return;
    }
    if (lbl_805FBAB8 != 0) {
        fn_80234418(gAudioAlarm);
        lbl_805FBAB8 = 0;
    }
    *(s32*)(lbl_8051E680 + 0x24) = 0;
    AXARTQuit();
    MIXQuit();
    AXQuit();
    BufferFree(lbl_805FBADC);
    lbl_805FBADC = NULL;
    MEMFreeToAllocator(&gSysAllocator, lbl_805FBA90);
    lbl_805FBA90 = NULL;
    *(u8*)(self + 0x2AC) = 0;
    gAudioBusy = prev;
}

// 0x801FD904
// Counts down the timer at +0x2B4; once it reaches zero, sets the done flag at +0x29
// (unless the global flag is set and the state block's value is not 2).
void MusicStream_TickDoneTimer(u8* arg0) {
    if (*(s32*)(arg0 + 0x2B4) > 0) {
        *(s32*)(arg0 + 0x2B4) = *(s32*)(arg0 + 0x2B4) - 1;
    }
    if (*(s32*)(arg0 + 0x2B4) != 0) {
        return;
    }
    if (lbl_805F98C1 != 0) {
        if (*(u32*)(gMusicStreamBlocks + 0xB4) != 2) {
            return;
        }
        *(u8*)(arg0 + 0x29) = 1;
    } else {
        *(u8*)(arg0 + 0x29) = 1;
    }
}

// 0x801FF090
// Plays the sound described by arg1 on the zone stored in its target record, after
// checking that the zone is loaded. Clamps the record's volume (+0x24) to its maximum (+0x28).
s32 Audio_PlayOnZone(u8* arg0, u8* arg1) {
    s32 prev;
    u8* target;
    s32 res;

    prev = gAudioBusy;
    gAudioBusy = 1;
    target = *(u8**)arg1;
    if (target == NULL || *(s32*)(target + 0x4) == 0 ||
        ZoneIsLoaded(gWorldState, *(s16*)(target + 0xE)) == 0) {
        gAudioBusy = prev;
        return -1;
    }
    if (*(s32*)(arg1 + 0x4) == 0) {
        gAudioBusy = prev;
        return -1;
    }
    if (*(f32*)(arg1 + 0x24) > *(f32*)(arg1 + 0x28)) {
        *(f32*)(arg1 + 0x24) = *(f32*)(arg1 + 0x28);
    }
    res = Audio_StartSound(arg0, arg1, 2);
    gAudioBusy = prev;
    return res;
}

// 0x801FF154
// Same as Audio_PlayOnZone but checks a second condition (fn_801B62A4 on +0x8) and uses kind 3.
s32 Audio_PlayOnZoneChecked(u8* arg0, u8* arg1) {
    s32 prev;
    u8* target;
    s32 res;

    prev = gAudioBusy;
    gAudioBusy = 1;
    target = *(u8**)arg1;
    if (target == NULL || *(s32*)(target + 0x4) == 0 ||
        ZoneIsLoaded(gWorldState, *(s16*)(target + 0xE)) == 0) {
        gAudioBusy = prev;
        return -1;
    }
    if (fn_801B62A4((u8*)(uintptr_t)*(s32*)(arg1 + 0x8)) == 0) {
        gAudioBusy = prev;
        return -1;
    }
    if (*(f32*)(arg1 + 0x24) > *(f32*)(arg1 + 0x28)) {
        *(f32*)(arg1 + 0x24) = *(f32*)(arg1 + 0x28);
    }
    res = Audio_StartSound(arg0, arg1, 3);
    gAudioBusy = prev;
    return res;
}

// 0x801FF21C
// Finds the slot whose +0xC field equals arg1 and stops its handle (Audio_FreeSlotByHandle).
void Audio_StopSlotByOwner(u8* arg0, u8* arg1) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    if (arg1 != NULL) {
        for (i = 0; i < 0x60; i++) {
            u8* e = gSoundTable + i * 0x58;
            if (*(u8**)(e + 0xC) == arg1) {
                Audio_FreeSlotByHandle(arg0, *(s32*)e);
                break;
            }
        }
    }
    gAudioBusy = prev;
}

// 0x801FF47C
// Stops every active slot (non-zero +0x10) through Audio_FreeSlotByHandle.
void Audio_StopAllSlots(u8* arg0) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    for (i = 0; i < 0x60; i++) {
        u8* e = gSoundTable + i * 0x58;
        if (*(s32*)(e + 0x10) != 0) {
            Audio_FreeSlotByHandle(arg0, *(s32*)e);
        }
    }
    gAudioBusy = prev;
}

// 0x801FF500
// Like Audio_StopAllSlots, but skips slots whose +0x50 flags have bit 0x200 set.
void Audio_StopUnprotectedSlots(u8* arg0) {
    s32 prev;
    s32 i;

    prev = gAudioBusy;
    gAudioBusy = 1;
    for (i = 0; i < 0x60; i++) {
        u8* e = gSoundTable + i * 0x58;
        if (*(s32*)(e + 0x10) != 0 && (*(s32*)(e + 0x50) & 0x200) == 0) {
            Audio_FreeSlotByHandle(arg0, *(s32*)e);
        }
    }
    gAudioBusy = prev;
}

// 0x801FF620
// Returns 1 if the slot identified by arg1 exists and its +0x8 value is not -1, else 0.
s32 Audio_IsSlotActive(u8* arg0, s32 arg1) {
    u8* e;

    (void)arg0;
    e = FindSlotEntry(arg1);
    if (e == NULL) {
        return 0;
    }
    return (*(s32*)(e + 0x8) != -1) ? 1 : 0;
}

// 0x801FF6A4
// Stores arg2 as the callback pointer (+0x54) of the slot identified by arg1.
void Audio_SetSlotCallback(u8* arg0, s32 arg1, u8* arg2) {
    u8* e;

    (void)arg0;
    e = FindSlotEntry(arg1);
    if (e != NULL) {
        *(void**)(e + 0x54) = arg2;
    }
}

// 0x801FFF24
// Clamps arg farg0 to [lbl_80600354, lbl_80600358], stores it in lbl_805F98D0, and rescales
// the level of the 0x2F pairs of records in gVoiceSlots (type-2 entries at +0x24 -> +0x28).
void Audio_SetVoiceLevelClamped(u8* arg0, f32 farg0) {
    f32 v;
    s32 prev;
    u8* p;
    s32 i;

    (void)arg0;
    if (farg0 < lbl_80600354) {
        v = lbl_80600354;
    } else if (farg0 > lbl_80600358) {
        v = lbl_80600358;
    } else {
        v = farg0;
    }
    prev = gAudioBusy;
    gAudioBusy = 1;
    lbl_805F98D0 = v;
    p = gVoiceSlots + 0x228;
    for (i = 0; i < 0x2F; i++) {
        u8* a = *(u8**)(p + 0xC);
        u8* b;
        if (a != NULL && *(s32*)(a + 0x14) == 2) {
            *(s32*)(a + 0x28) = (s32)((f32)*(s32*)(a + 0x24) * v);
        }
        b = *(u8**)(p + 0x120);
        if (b != NULL && *(s32*)(b + 0x14) == 2) {
            *(s32*)(b + 0x28) = (s32)((f32)*(s32*)(b + 0x24) * v);
        }
        p += 0x228;
    }
    gAudioBusy = prev;
}

}  // extern "C"
