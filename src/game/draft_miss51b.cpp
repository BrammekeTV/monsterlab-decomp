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

#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "game/part.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/view.h"
#include "game/character.h"
#include "engine/rend.h"
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
#include "engine/engine.h"
#include <stddef.h>

extern "C" {
void Entity_Update(u8* obj, f32 dt);                                             // 0x801B4C6C
}

// Virtual method in vtable slot 0xB8 that returns a u8* (the draft's unkB8).
typedef u8* (*VFnB8)(u8* self);

extern "C" {
// 0x80062D38
void GameEntity_Update(u8* obj, f32 dt) {
    Entity_Update(obj, dt);  // f1 passes through untouched (li r4, 0 is not an argument)
    u8* t = (*(VFnB8*)(*(u8**)obj + 0xB8))(obj);
    if (t != NULL) {
        *(u32*)(t + 0x20) = *(u32*)(t + 0x00);
        *(u32*)(t + 0x24) = *(u32*)(t + 0x04);
        *(u32*)(t + 0x28) = *(u32*)(t + 0x08);
        *(u32*)(t + 0x2C) = *(u32*)(t + 0x0C);
        *(u32*)(t + 0x30) = *(u32*)(t + 0x10);
        *(u32*)(t + 0x34) = *(u32*)(t + 0x14);
        *(u32*)(t + 0x38) = *(u32*)(t + 0x18);
        *(u32*)(t + 0x3C) = *(u32*)(t + 0x1C);
    }
}
}
