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

extern u8* gSaveSystem;

void* EventPost(s32 id, void* sender);

extern u8* lbl_805FAF78;                     // monster-builder UI state
u8* LabAllocMonster(u8* inv);
void MonsterSetName(void* monster, const char* name);
void fn_80226C3C(u8* save, s32 a);            // 0x80226C3C

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0
u32 fn_801F38F8(u8* a3);                             // 0x801F38F8

extern u8 gParticleEffectMgr[];

}

// Current value of a monster-builder slot list: the item at index +0x190 when it is within the
// count at +0x198, else -1.
static inline s32 SaveMonsterSlotValue(u8* slot) {
    s32 count = *(s32*)(slot + 0x198);
    if (count > 0) {
        s32 idx = *(s32*)(slot + 0x190);
        if (idx < count) return *(s32*)(slot + idx * 4);
    }
    return -1;
}

extern "C" {

extern "C" {

}

// 0x8001E03C
// Commits the monster being built in the lab UI (lbl_805FAF78) into the save: a new monster
// when the selected slot (+0xAD8) is negative, else updates the existing one, then sets its name.
void SaveMonster(void) {
    u8* ui = lbl_805FAF78;
    u8* save;
    if (*(s32*)ui == 0) return;
    s32 sel = *(s32*)(ui + 0xAD8);
    if (sel < 0) {
        u8* mon = LabAllocMonster(gSaveSystem + 0xA30);
        for (s32 i = 0; i < 5; i++) {
            u8* cur = lbl_805FAF78;
            (*(void (**)(void*, s32))(*(u8**)(cur + 0x940) + 0x18))(cur + 0x940, i);
            u8* slot = lbl_805FAF78 + i * 0x1A4 + 8;
            s32 v = SaveMonsterSlotValue(slot);
            if (v >= 0) {
                s32 v2 = SaveMonsterSlotValue(slot);
                (*(void (**)(void*, s32, s32))(*(u8**)mon + 0x14))(mon, i, *(s32*)(gSaveSystem + v2 * 4 + 0xA58));
            }
        }
        MonsterSetName(mon, (const char*)(lbl_805FAF78 + 0xAE8));
        fn_80226C3C(gSaveSystem, 1);
        *(u8**)(gSaveSystem + 0x114) = mon;
        return;
    }
    save = gSaveSystem;
    u8* mon = *(u8**)(save + sel * 4 + 0xA30);
    if (mon == NULL) return;
    for (s32 i = 0; i < 5; i++) (*(void (**)(void*, s32))(*(u8**)mon + 0x18))(mon, i);
    for (s32 i = 0; i < 5; i++) {
        s32 part = 0;
        u8* ui2 = lbl_805FAF78;
        u8* slot = ui2 + i * 0x1A4 + 8;
        if (SaveMonsterSlotValue(slot) >= 0 && *(s32*)(ui2 + i * 4 + 0x944) != 0) {
            s32 v2 = SaveMonsterSlotValue(slot);
            part = *(s32*)(gSaveSystem + v2 * 4 + 0xA58);
        }
        if (part != 0) {
            (*(void (**)(void*, s32))(*(u8**)(ui2 + 0x940) + 0x18))(ui2 + 0x940, i);
            (*(void (**)(void*, s32, s32))(*(u8**)mon + 0x14))(mon, i, part);
        }
    }
    MonsterSetName(mon, (const char*)(lbl_805FAF78 + 0xAE8));
    *(u8**)(gSaveSystem + 0x114) = mon;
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
