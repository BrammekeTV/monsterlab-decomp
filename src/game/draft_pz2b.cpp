// Small functions in 0x801Fxxxx-0x8020xxxx: audio slot table, cleanup and volume helpers.
#include "types.h"
#include "revolution.h"   // MEMAllocator, MEMFreeToAllocator

// Globals (C++ linkage, defined elsewhere or in the original binary).
extern u8  gWorldState[];           // 0x803E6D00

extern u8  gHomeButtonIconFadeQuad[];          // 0x804FD9E0 (0x60-byte float block, reset by HomeButtonIcon_Init)

extern u8* lbl_805FBA78;            // 0x805FBA78 (value stored by HomeButtonIcon_Init)

extern s32 gAudioBusy;            // 0x805FBAE0 (re-entrancy guard, set to 1 while a slot op runs)

extern f32 lbl_806002DC;            // 0x806002DC (float constant, value not verified)
extern f32 lbl_806002E0;            // 0x806002E0 (float constant, value not verified)

extern "C" {

BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408
s32   fn_801B62A4(u8* a3);                                       // 0x801B62A4
s32   Audio_StartSound(u8* audio, u8* desc, s32 c);                   // 0x801FE52C (return type from use)

}  // extern "C"

extern "C" {

// 0x801FC038
// Stores the argument in lbl_805FBA78 and writes the float constants lbl_806002DC /
// lbl_806002E0 into fixed offsets of the 0x60-byte block at gHomeButtonIconFadeQuad.
void HomeButtonIcon_Init(u32 arg0) {
    (*(u32*)&lbl_805FBA78) = arg0;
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

}  // extern "C"
