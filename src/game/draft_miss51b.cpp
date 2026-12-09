// Small game-logic functions from 0x80053558-0x80074DA0 (effect/anim state resets, zone and
// distance checks, event dispatch, camera hookup). Verified against the asm.
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32 AttachedEffects_FindRecord(u8* p, u32 hash);                                            // 0x801EC880
void AttachedEffects_ReleaseRecord(u8* p, s32 idx);                                            // 0x801ECFA0

void Entity_Static_Update(u8* p, f32 dt);                                               // 0x8006F67C
}

extern "C" {

// 0x800596F0
void CharacterShowQuestGiverEffect(u8* arg0, s32 arg1) {
    s32 idx = (s32)(u32)AttachedEffects_FindRecord(arg0 + 0x94, 0xCC70BCDEu);
    if (idx >= 0) {
        AttachedEffects_ReleaseRecord(arg0 + 0x94, idx);
    }
    if (*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 1) {
        PlayAttachedParticleEffectAtEmitter(arg0, 0x9AD02496u, 0xCC70BCDEu);
    }
    if (arg1 != 0) {
        *(s32*)(arg0 + 0x9FC) = 1;
    }
}

}  // extern "C"
