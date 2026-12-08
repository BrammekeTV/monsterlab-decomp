// Decompiled functions (batch miss46). Verified against the asm.
#include <math.h>
#include <string.h>
#include "types.h"
#include "port/port.h"
#include "game/part.h"
#include "engine/engine.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

// Defined with C++ linkage in save.cpp (SaveGameRead/Write are also passed r6 = 1, unused).
extern "C++" {

}

extern "C" {

void* EventPost(s32 id, void* sender);

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0
u32 fn_801F38F8(u8* a3);                             // 0x801F38F8

extern u8 gParticleEffectMgr[];

}

extern "C" {

extern "C" {

}

// 0x801DBF3C
// Spawns effect a1 attached to an entity (only if it has no owner at +0xA8): posts event 0x6A
// (or 0x69 with the handle at +0x30) and spawns the effect at the entity (a2 = 0) or its
// state position (a2 = 1).
void SpawnAttachedParticle(void* a0, u32 a1, u32 a2) {
    u8* e = (u8*)a0;
    if (e == NULL || *(s32*)(e + 0xA8) != 0) return;
    if (fn_801F38F8(e) != 0) {
        u8* ev = (u8*)EventPost(0x6A, e);
        if (ev != NULL) {
            *(u32*)(ev + 0x4) = a1;
            *(s32*)(ev + 0x8) = 1;
            *(u32*)(ev + 0xC) = a2;
        }
    } else if (*(s32*)(e + 0x30) != -1) {
        u8* ev = (u8*)EventPost(0x69, NULL);
        if (ev != NULL) {
            *(u32*)(ev + 0x8) = a1;
            *(s32*)(ev + 0xC) = 1;
            *(s32*)(ev + 0x4) = *(s32*)(e + 0x30);
            *(u32*)(ev + 0x10) = a2;
        }
    }
    f32 pos[4];
    if (a2 == 0) {
        pos[0] = *(f32*)(e + 0x18);
        pos[1] = *(f32*)(e + 0x1C);
        pos[2] = *(f32*)(e + 0x20);
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a1, pos, (u8**)(e + 0xA8));
    } else if (a2 == 1) {
        u8* st = *(u8**)(e + 0x4);
        pos[0] = *(f32*)(st + 0x0);
        pos[1] = *(f32*)(st + 0x4);
        pos[2] = *(f32*)(st + 0x8);
        pos[3] = 0.0f;
        SpawnEffectAt(gParticleEffectMgr, a1, pos, (u8**)(e + 0xA8));
    }
}

} // extern C
