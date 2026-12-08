// Round 35 of leaves: small named script functions that wrap a game helper: Lightning Tower and Troublescope
// stat getters, event sends, save-cell and FSM cell wrappers, journal and merchant wrappers, ingredient
// selection, multiplayer flag checks and global sound calls. script_callbacks.h gives them the C linkage the
// script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" s32 CharacterPlayLimbAnim(void*, char*, s32, s32);

extern "C" void EventSendTo(void*, u32, void*, u32, int, int);

extern "C" void BrainChunk_UpdateFlight(u8*, s32, f32);

extern "C" s32 VideoIsPal50(u8*);

extern "C" void Fader_Start(u8, f32);

extern "C" u8* fn_801DFF3C(u8*, s32, s32);
extern "C" s32 fn_801DFF54(u8*, s32);

extern "C" s32 TriggerDoAction(void*, void*, void*);

extern "C" s32 PlaySoundAt(void*, int, void*, int);
extern "C" s32 PlaySound(u32, s32, s32, s32, s32, s32);
extern "C" void SoundVoiceHandle_Release(s32);
extern "C" void SetMasterVolumeFractionClamped(f32);
extern "C" void fn_801B6EC8(void*, s32);
extern "C" void Audio_SetSfxSuspended(u8*, s32);
extern "C" void AudioSetPaused(void*, int);
extern "C" void UIText_SetStringCommon(u32, char*, s32);

extern u8* lbl_805FAF78;

extern u8 gWorldState[];
extern u8 gGame[];
extern u8 gVideo[];
extern u8 gAudio[];
extern void* gEventMgr;
extern u8 gStrHanging[];

extern void* lbl_805FB964;

extern u8 lbl_805FBBB1;
extern u8 gSfxMuted;

extern s32 gLoopingGroupSoundHandle;

// 0x8001E3A4
void LightningTowerResetAnim(void) {  // lint:ok CharacterPlayLimbAnim is fn_8004D3F8 in the asm
    if (lbl_805FAF78 == 0) return;
    u8* t = *(u8**)lbl_805FAF78;
    if (t == 0) return;
    CharacterPlayLimbAnim(t, (char*)gStrHanging, 0, 1);
}

// 0x801B6D80
void BroadcastToDstGroup(void* a3, u32 a4) {
    if (a3 == 0) return;
    u32 grp = *(u32*)((u8*)a3 + 0xF8);
    if (grp == 0) return;
    EventSendTo(gEventMgr, grp, a3, a4, 0, 0);
}


// 0x80083444
void BrainChunkUpdateThrow(u32 a3) {  // lint:ok the callee is fn_80082474 in the asm
    BrainChunk_UpdateFlight((u8*)(uintptr_t)a3, 0, *(f32*)(gWorldState + 0xC));
}

// Game helpers.
// 0x800E75D8
BOOL IsVideoModePAL(void) {
    return VideoIsPal50(gVideo);
}

// 0x801D663C
void InitFader(s32 a3, f32 f1) {
    Fader_Start(a3 != 0, f1);
}

// 0x80106C9C
void Level_SetInt(u32 a3, s32 a4) {  // lint:ok callers ignore the result of fn_801DFF3C
    fn_801DFF3C(gGame + 0x6C8, (s32)a3, a4);
}

// 0x80106CB4
s32 Level_GetInt(u32 a3) {
    return fn_801DFF54(gGame + 0x6C8, (s32)a3);
}

// 0x8014205C
BOOL IsNetThreadRunning(void) {
    if ((*(u8**)&lbl_805FB964) == 0) return 1;
    return *(u8*)((*(u8**)&lbl_805FB964) + 0xB0) == 0;
}

// 0x801DC19C
void TestScriptCallback(void* a3, u32 a4, void* a5) {  // lint:ok callers ignore the result of TriggerDoAction
    TriggerDoAction((void*)(uintptr_t)a4, a3, a5);
}

// 0x801DC1BC
void PlayGlobalSoundWithEffect(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySoundAt
    *(u8*)((u8*)(uintptr_t)a3 + 0x2E) = (u8)a4;
    PlaySoundAt((void*)(uintptr_t)a3, 0, 0, 0);
}

// 0x801DC224
void PlayGlobalGroupSound_NoLoad(u32 a3) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, 0);
}

// 0x801DC2AC
void PlayGlobalGroupSoundWithEffect_NoLoad(u32 a3, s32 a4) {  // lint:ok callers ignore the result of PlaySound
    PlaySound(a3, 0, 0, 0, 0, a4 & 0xFF);
}

// 0x801DC298
void StopGlobalLoopingGroupSound(void) {
    if (gLoopingGroupSoundHandle == -1) return;
    SoundVoiceHandle_Release(gLoopingGroupSoundHandle);
}

// 0x801DC31C
void SetGlobalSfxVolume(f32 f1) {
    SetMasterVolumeFractionClamped(f1);
}

// 0x801DDF20
void SetSpawnCount(void* a3, s32 a4) {
    fn_801B6EC8(a3, a4);
}

// 0x801DDF24
void SetTimeout(ScriptCtx* a3, f32 f1) {
    if (a3 == 0) return;
    *(f32*)((u8*)a3 + 0x4C) = f1;
    *(f32*)((u8*)a3 + 0x50) = f1;
}

// 0x8020A69C
void PauseSFX(u32 a3) {
    lbl_805FBBB1 = (u8)a3;
    AudioSetPaused(gAudio, (int)a3);
}

// 0x8020A6B0
void SuspendSFX(u32 a3) {
    lbl_805FBBB1 = (u8)a3;
    gSfxMuted = (u8)a3;
    Audio_SetSfxSuspended(gAudio, (s32)a3);
}

// 0x80190E48
void UIText_SetString(u32 a3, BOOL a4) {
    UIText_SetStringCommon(a3, (char*)(uintptr_t)a4, 0);
}
