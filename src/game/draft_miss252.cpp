// World slot / zone distance helpers, minigame object setup and world reset (0x8008, 0x800A-0x800B,
// 0x8001, 0x8012-0x8013).
#include <string.h>

#include "types.h"
#include "engine/math.h"
#include "game/character.h"

typedef u8*  (*GetObjFn)(void* self);              // vtable + 0x10 in the wrestling prop

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                                // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);                   // 0x80069350

u32   StringHash(const char* s);                                           // 0x801EB704

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                        // 0x801EC880

}

extern "C" {

// 0x800B7F8C
// Starts the arm-extension attack: stores the start position at +0x2D4, the two slot indices
// (looked up by hash) at +0x290/+0x294 and the id at +0x298, plays "wrestling_arm_extension" if
// the model has an animation set, and initialises the motion state from the distance between
// the two slots' x coordinates.
void Wrestling_PlayArmExtension(u8* self, s32 id, u32 hashA, u32 hashB) {
    u8* pos = *(u8**)(self + 0x4);
    u8* model;
    u8* slots;
    f32 dx;
    f32 len2;
    f32 len;
    f32 dist;

    *(f32*)(self + 0x2D4) = *(f32*)(pos + 0x0);
    *(f32*)(self + 0x2D8) = *(f32*)(pos + 0x4);
    *(f32*)(self + 0x2DC) = *(f32*)(pos + 0x8);
    *(u32*)(self + 0x290) = (u32)AttachedEffects_FindRecord(self + 0x94, hashA);
    model = *(u8**)(self + 0x9C);
    *(u32*)(self + 0x294) = (u32)AttachedEffects_FindRecord(self + 0x94, hashB);
    *(s32*)(self + 0x298) = id;
    *(f32*)(self + 0x27C) = 1.0f;
    *(f32*)(self + 0x280) = 0.0f;
    *(f32*)(self + 0x284) = 0.0f;
    *(f32*)(self + 0x288) = 1.0f;
    if (model != NULL && *(void**)(model + 0x48) != NULL) {
        u8* r;
        u8* a;
        u8* b;
        PropPlayAnim(self, AnimSetFindClip(*(void**)(model + 0x48), StringHash("wrestling_arm_extension")), 0, 1);
        r = (*(GetObjFn*)(*(u8**)self + 0x10))(self);
        a = *(u8**)r;
        b = *(u8**)(a + 0x14);
        *(s32*)(b + 0x20) = 1;
    }
    slots = *(u8**)(self + 0x98);
    dx = *(f32*)(slots + *(s32*)(self + 0x290) * 0xC8 + 0x5C) - *(f32*)(slots + *(s32*)(self + 0x294) * 0xC8 + 0x5C);
    len2 = dx * dx;
    len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
    dist = fabsf(len);
    *(f32*)(self + 0x2B4) = 0.0f;
    *(f32*)(self + 0x2B0) = 0.7f;
    *(f32*)(self + 0x2AC) = dist;
    *(f32*)(self + 0x2A0) = dist;
    *(f32*)(self + 0x29C) = dist;
    *(f32*)(self + 0x2B8) = 0.0f;
    *(f32*)(self + 0x2C8) = 0.0f;
    *(f32*)(self + 0x2CC) = 0.0f;
    *(f32*)(self + 0x2D0) = 0.0f;
    *(u8*)(self + 0x2E8) = 0;
    *(f32*)(self + 0x2EC) = 0.0f;
    *(u8*)(self + 0x2C4) = 0;
}

}  // extern "C"
