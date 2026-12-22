// Script callbacks that forward to a hand-decompiled function, from several systems: the brain
// head's trap door, the brazier symbols of the brazier puzzle, the Wii selector (pause and
// activate), the challenge cursor, the monster-voice and time-pressure queries, a looping
// entity sound and the projectile attached to a prop. Each one passes its arguments on unchanged
// to the implementation at the address in the comment.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void BrainHead_GoToTrapDoorImpl(u8* p);         // 0x80083C80  brain head: go to the trap door (draft_miss53a.cpp)
s32  BrazierSymbol_GetStatus(u8* p);         // 0x8008E290  brazier symbol status (draft_miss53b.cpp)
void Prop_RemoveAttachedProjectile(u8* p);         // 0x8006B974  remove the projectile attached to a prop (small_8006c.cpp)
void Entity_StopLoopingSound(u8* p);         // 0x801B69F8  stop an entity's looping sound effect (draft_miss10.cpp)
void WiiSelector_SetPaused(s32 v);         // 0x8012660C  pause the Wii selector (draft_miss61b.cpp)
void WiiSelector_SetActive(s32 v);         // 0x80126684  activate the Wii selector (draft_miss61b.cpp)
void ShowChallengeCursor(void);          // 0x80022D34  create the challenge cursor (small_8002.cpp)
void HideChallengeCursor(void);          // 0x80022D88  delete the challenge cursor (small_8002.cpp)
s32  ChallengeRollMonsterVoice(void);          // 0x80021DD0  the monster has a voice (small_8002b.cpp)
s32  ChallengeRollTimePressure(void);          // 0x80021E30  the timer is a time-pressure timer (draft_8002d.cpp)
}

// The script passes the object address as an integer (Win32 build: pointers are 32-bit).
static inline u8* ScriptObject(u32 a) { return (u8*)(uintptr_t)a; }

// 0x80083D64
void BrainHeadGoToTrapDoor(u32 a3) {
    BrainHead_GoToTrapDoorImpl(ScriptObject(a3));
}

// 0x8008E8C4
s32 BrazierSymbolGetSymbolStatus(void* a3) {
    return BrazierSymbol_GetStatus((u8*)a3);
}

// 0x800ED1F8
void PropRemoveAttachedProjectile(u32 a3) {
    Prop_RemoveAttachedProjectile(ScriptObject(a3));
}

// 0x800E95BC
void StopEntityLoopingSoundFX(void* a3) {
    Entity_StopLoopingSound((u8*)a3);
}

// 0x800F85B4
void SetWiiSelectorPaused(u32 a3) {
    WiiSelector_SetPaused((s32)a3);
}

// 0x800F85B8
void SetWiiSelectorActive(u32 a3) {
    WiiSelector_SetActive((s32)a3);
}

// 0x800EFE2C
void SetChallengeCursor(void) {
    ShowChallengeCursor();
}

// 0x800EFE30
void DeleteChallengeCursor(void) {
    HideChallengeCursor();
}

// 0x800EFE4C
s32 HasMonsterVoice(void) {
    return ChallengeRollMonsterVoice();
}

// 0x800EFEB0
s32 HasTimePressure(void) {
    return ChallengeRollTimePressure();
}
