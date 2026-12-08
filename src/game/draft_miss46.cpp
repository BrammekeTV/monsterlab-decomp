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

s32 fn_8006FA5C(void* obj, s32 flags);      // 0x8006FA5C
s32* Lab_GetHudConfig(void);                     // 0x800701A4
u32 ExperimentUIScreenHash(s32 flags);                 // 0x80070270

BOOL StatusFlags_Test(s32 flags);                // 0x801F56FC
BOOL fn_80142358(void);                     // 0x80142358
u32 fn_80142468(void);                      // 0x80142468
extern u8* gSaveSystem;

u32 StringHash(const char* s);

void* EventPost(s32 id, void* sender);

extern u8 gWorldState[];

extern u8 lbl_80348F38[];                    // 0x80348F38 (overlay dispatch table)
extern u8* lbl_805FAF78;                     // monster-builder UI state
u8* LabAllocMonster(u8* inv);
void MonsterSetName(void* monster, const char* name);
s32 fn_80226C3C(u8* save, s32 a);            // 0x80226C3C
s32 fn_801DC430(s32 t);                      // 0x801DC430
s32 fn_801DC3AC(s32 t);                      // 0x801DC3AC
s32 fn_801DC4D4(s32 t);                      // 0x801DC4D4

BOOL ZoneIsLoaded(void* world, s32 zone);
void TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74
s32  TweenTask_Update(u8* task, f32 dt);                   // 0x801F2018 (tween update callback)
s32 BounceAlphaTask_Callback(u8* obj, f32 dt);                 // 0x801F1D64 (tween update callback)
f32 NodeRef_GetFloat(u8* obj);                    // 0x801EDD00
void NodeRef_GetPosition(f32* out, u8* a1);          // 0x801ED788
s32 NodeRef_Resolve(u8* ref);                      // 0x801EDF58

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0
u32 fn_801F38F8(u8* a3);                             // 0x801F38F8

extern u8 gParticleEffectMgr[];

}

typedef void (*OverlayFn)(void*, s32, u32);   // overlay table (lbl_80348F38) +0x24: (target, id, float bits)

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
void SaveManager_SaveData(void);  // 0x80123B78
}

// 0x8013FC1C
// After a multiplayer fight: save options or save data unless the game is quitting.
void PostMultiplayerFight(void) {
    if (IsGameFlowQuiting() != 0) return;
    BOOL c1 = StatusFlags_Test(0x10) && fn_80142358();
    BOOL c2 = FALSE;
    BOOL any;
    if (c1) {
        any = TRUE;
    } else {
        c2 = (StatusFlags_Test(4) || StatusFlags_Test(8)) && fn_80142358();
        any = c2 || fn_80142468() == 1;
    }
    if (any && IsMultiPlayer() != 0) return;
    if ((StatusFlags_Test(4) || StatusFlags_Test(8)) && fn_80142358()) return;
    if (*(s32*)(gSaveSystem + 0x138) == 1) {
        SaveManager_SaveOptions();
        return;
    }
    SaveManager_SaveData();
}

// 0x80074990
// Pushes the experiment result UI screens for each flag that is set, then the final screen.
void PushExperimentUI(void) {
    static const s32 kFlags[] = { 1, 2, 0x4000, 4, 8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200,
                                  0x400, 0x800, 0x1000, 0x2000, 0x8000 };
    s32 first = *Lab_GetHudConfig();
    if (first != 0) UIScreen_Push((u32)first);
    for (u32 i = 0; i < sizeof(kFlags) / sizeof(kFlags[0]); i++) {
        if (fn_8006FA5C(Lab_GetHudConfig(), kFlags[i]) != 0) UIScreen_Push(ExperimentUIScreenHash(kFlags[i]));
    }
    UIScreen_Push(0xC62FBC4Eu);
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

// 0x801DC658
// Finalizes a script signature record: +0xC = sum of per-type argument sizes (-2 on type 0xA),
// +8 = arg count clamped to 8, +0x10 = per-arg flag bits (0x10000<<i for type 0x10, 0x100<<i for
// 0x17, 1<<i when fn_801DC3AC, 0x01000000<<i when fn_801DC4D4), types are stored from +0x14.
void ScriptSigFinalize(u8* a) {
    *(s32*)(a + 0xC) = 0;
    u8* p = a;
    u32 i = 0;
    while (i < *(u32*)(a + 0x8) && *(s32*)(a + 0xC) != -2) {
        s32 t = *(s32*)(p + 0x14);
        if (t == 0xA) {
            *(s32*)(a + 0xC) = -2;
        } else {
            *(s32*)(a + 0xC) = *(s32*)(a + 0xC) + fn_801DC430(t);
        }
        p += 4;
        i++;
    }
    if (*(u32*)(a + 0x8) > 8) *(u32*)(a + 0x8) = 8;
    p = a;
    *(s32*)(a + 0x10) = 0;
    for (u32 k = 0; k < *(u32*)(a + 0x8); k++) {
        s32 t = *(s32*)(p + 0x14);
        if (t == 0x10) {
            *(s32*)(a + 0x10) |= 0x10000 << k;
        } else if (t == 0x17) {
            *(s32*)(a + 0x10) |= 0x100 << k;
        } else if (fn_801DC3AC(t) != 0) {
            *(s32*)(a + 0x10) |= 1 << k;
        }
        if (fn_801DC4D4(t) != 0) *(s32*)(a + 0x10) |= 0x01000000 << k;
        p += 4;
    }
}

// Clears the 0x80-byte overlay-tween descriptor and sets the common defaults: update callback at
// +0x6C, 0xFFFF handles at +0x78/+0x7A/+0x7C.
static void ShaderTweenDescInit(u8* d, void (*cb)(void)) {
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    memset(d, 0, 0x64);
    *(u32*)(d + 0x64) = 0;
    *(s32*)(d + 0x68) = 0;
    *(f32*)(d + 0x70) = 0.0f;
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    *(s32*)(d + 0x74) = 0;
    *(u8*)(d + 0x7E) = 0;
    *(u8*)(d + 0x7F) = 0;
    *(void (**)(void))(d + 0x6C) = cb;
}

// 0x801F252C
// Starts a fade of the overlay alpha on shader object a1 in the zone of a0 (zone id at a0+1):
// target alpha a2, duration a3 (negative treated as 0; rate 1/a3 when positive).
void ShaderFadeToOverlayAlpha(u32 a0, u32 a1, f32 a2, f32 a3) {
    u8* obj = (u8*)(uintptr_t)a1;
    u8 desc[0x80];
    u8 out[8];
    f32 target = a2;
    if (obj == NULL) return;
    s32 zone = *(u8*)((u8*)(uintptr_t)a0 + 1);
    if (ZoneIsLoaded(gWorldState, zone) == 0) return;
    u8* entry = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;
    ShaderTweenDescInit(desc, (void (*)(void))TweenTask_Update);
    *(u32*)(desc + 0x0) = a1;
    *(s32*)(desc + 0x4) = 0;
    *(f32*)(desc + 0x8) = target;
    f32 dur = 0.0f;
    if (0.0f <= a3) dur = a3;
    *(f32*)(desc + 0xC) = dur;
    f32 rate = 0.0f;
    if (dur > 0.0f) rate = 1.0f / a3;
    *(f32*)(desc + 0x10) = rate;
    *(u32*)(desc + 0x64) = StringHash((const char*)(obj + 0x80));
    TaskList_AddTail(out, entry, NULL, desc);
}

// 0x801DB518
// Sets overlay alpha 1 - (distance from the shader object to the entity) / range (id 0x10 on the
// overlay target a2). Range is the object's own radius (NodeRef_GetFloat), else a3, else 1.0.
void ShaderSetOverlayAlphaFromDistance(void* a0, u32 a1, u32 a2, f32 a3) {
    u8* ent = (u8*)a0;
    u8* obj = (u8*)(uintptr_t)a1;
    u8* tgt = (u8*)(uintptr_t)a2;
    if (tgt == NULL || ent == NULL || *(u16*)(obj + 0x2) == 0xFFFF) return;
    f32 range = NodeRef_GetFloat(obj);
    if (range <= 0.0f) {
        if (a3 > 0.0f) range = a3;
        else range = 1.0f;
    }
    u32 key = *(u32*)obj;
    f32 pos[3];
    NodeRef_GetPosition(pos, (u8*)&key);
    u8* st = *(u8**)(ent + 0x4);
    f32 dx = *(f32*)(st + 0x0) - pos[0];
    f32 dy = *(f32*)(st + 0x4) - pos[1];
    f32 dz = *(f32*)(st + 0x8) - pos[2];
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 dist = 0.0f;
    if (!(len2 <= 0.0f)) {
        // asm: frsqrte plus two Newton steps times len2; sqrt equals it to float precision
        dist = (f32)sqrt((double)len2);
    }
    f32 rem = range - dist;
    f32 alpha;
    if (rem <= 0.0f) alpha = 0.0f;
    else if (rem > a3) alpha = 1.0f;
    else alpha = rem / a3;
    (*(OverlayFn*)(lbl_80348F38 + *(u8*)(tgt + 0xC) * 4 + 0x24))(*(void**)(tgt + 0x8), 0x10, *(u32*)&alpha);
}

// 0x801F2288
// Starts a bouncing overlay-alpha tween on shader object a1 in the current zone: period from a2
// (at least 0.01), alpha range between a3 and a4 (each clamped to 0..1).
void ShaderStartBouncingOverlayAlpha(u32 a0, u32 a1, f32 a2, f32 a3, f32 a4) {
    u8* obj = (u8*)(uintptr_t)a1;
    u8 desc[0x80];
    u8 out[8];
    if (obj == NULL) return;
    s32 zone = NodeRef_Resolve((u8*)(uintptr_t)a0);
    if (ZoneIsLoaded(gWorldState, zone) == 0) return;
    u8* entry = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;
    if (a2 <= 0.01f) a2 = 0.01f;
    f32 inv = 1.0f / a2;
    ShaderTweenDescInit(desc, (void (*)(void))BounceAlphaTask_Callback);
    *(f32*)(desc + 0x8) = 2.0f * inv;
    if (a3 >= 1.0f) a3 = 1.0f;
    f32 lo = 0.0f;
    if (0.0f <= a3) lo = a3;
    if (a4 >= 1.0f) a4 = 1.0f;
    f32 hi = 0.0f;
    if (0.0f <= a4) hi = a4;
    *(u32*)(desc + 0x0) = a1;
    *(s32*)(desc + 0x4) = 0;
    f32 mn = (lo < hi) ? lo : hi;
    *(f32*)(desc + 0xC) = mn;
    f32 mx = lo;
    if (lo <= hi) mx = hi;
    *(f32*)(desc + 0x10) = mx;
    *(u8*)(desc + 0x18) = 1;
    *(f32*)(desc + 0x14) = mx - mn;
    *(u32*)(desc + 0x64) = StringHash((const char*)(obj + 0x80));
    TaskList_AddTail(out, entry, NULL, desc);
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
