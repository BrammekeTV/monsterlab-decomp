// Round 35 of leaves: small named script functions that wrap a game helper: Lightning Tower and Troublescope
// stat getters, event sends, save-cell and FSM cell wrappers, journal and merchant wrappers, ingredient
// selection, multiplayer flag checks and global sound calls. script_callbacks.h gives them the C linkage the
// script tables reference.
#include "types.h"
#include "game/script_callbacks.h"

extern "C" BOOL CharacterPlayLimbAnim(void*, const char*, s32, s32);

extern "C" void EventSendTo(void*, u32, void*, u32, int, int);

extern "C" s32 VideoIsPal50(u8*);

extern "C" s32 TriggerDoAction(void*, void*, void*);

extern "C" void SetMasterVolumeFractionClamped(f32);
extern "C" void Entity_SetSpawnCount(void*, s32);
extern "C" void Audio_SetSfxSuspended(u8*, s32);

extern "C" void UIText_SetStringCommon(u32, char*, s32);

extern u8* gOperatingTable;

extern u8 gVideo[];
extern u8 gAudio[];
extern void* gEventMgr;
extern u8 gStrHanging[];

extern u8 lbl_805FBBB1;
extern u8 gSfxMuted;

// 0x8001E3A4
void LightningTowerResetAnim(void) {  // lint:ok CharacterPlayLimbAnim is CharacterPlayLimbAnim in the asm
    if (gOperatingTable == 0) return;
    u8* t = *(u8**)gOperatingTable;
    if (t == 0) return;
    CharacterPlayLimbAnim(t, (const char*)((char*)gStrHanging), 0, 1);
}

// 0x801B6D80
void BroadcastToDstGroup(void* a3, u32 a4) {
    if (a3 == 0) return;
    u32 grp = *(u32*)((u8*)a3 + 0xF8);
    if (grp == 0) return;
    EventSendTo(gEventMgr, grp, a3, a4, 0, 0);
}


// Game helpers.
// 0x800E75D8
BOOL IsVideoModePAL(void) {
    return VideoIsPal50(gVideo);
}

// 0x801DC19C
void TestScriptCallback(void* a3, u32 a4, void* a5) {  // lint:ok callers ignore the result of TriggerDoAction
    TriggerDoAction((void*)(uintptr_t)a4, a3, a5);
}

// 0x801DC31C
void SetGlobalSfxVolume(f32 f1) {
    SetMasterVolumeFractionClamped(f1);
}

// 0x801DDF20
void SetSpawnCount(void* a3, s32 a4) {
    Entity_SetSpawnCount(a3, a4);
}

// 0x801DDF24
void SetTimeout(ScriptCtx* a3, f32 f1) {
    if (a3 == 0) return;
    *(f32*)((u8*)a3 + 0x4C) = f1;
    *(f32*)((u8*)a3 + 0x50) = f1;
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
