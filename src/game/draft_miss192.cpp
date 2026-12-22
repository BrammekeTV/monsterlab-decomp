// Missing functions batch 192: file wrapper open, conversation intro, part/limb setup helpers.
#include <math.h>
#include <string.h>

#include "types.h"
#include "game/character.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VFnI)(u8*, s32);
typedef void (*VFnIF)(u8*, s32, f32);
typedef void (*VFnF)(u8*, f32);

extern "C" {

void ScopedLockCtor(ScopedLock* l);                             // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                  // 0x801F53B0

void Battle_ReapplyStoredFighters(void);                                         // 0x8003E0A4
u8* BattleScene_Init(u8* p);                                         // 0x80040824
void BattleScene_Start(u8* arg0, u8* arg1, u8* arg2);                         // 0x80040ACC
u8* AttackSequence_Init(u8* p);                                         // 0x800497F4

void fn_801458B0(f32* quat, f32* a, f32* b);                    // 0x801458B0

void* MemAllocCounted(s32 n);                                       // 0x801D40E0

void BattleIntroOutro_BaseInit(u8* p);                                         // 0x8020F2A4
void BattleAddListener(u8* battle, s32 x);                             // 0x80213130
void BattleSetIntroOutro(u8* battle, u8* x);                             // 0x80213150

extern u8 gGame[];

extern s32 kBossLevels[];

extern u8 gScriptCtx[];
extern s32 gCombatPartZoneLoaded[];

extern u8* gCombatContext;
extern u8* gBattleScene;
extern u8* gStoredFighterA;
extern u8* gStoredFighterB;
extern u8 gStoredFightersReapplied;
extern u8 gStoredFightersSetUp;
extern u8 gIsBossFight;
extern s32 gCombatPartZonesExpected;

extern f32 lbl_803475E0[];

}

extern "C++" u8* gBattle;                                       // 0x805FBBB8

extern "C" {

// Marks the object's transform (at +4) dirty: ORs the four update flags into +0x20.
static void ObjTransformDirty(u8* o) {
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
}

// 0x8003CF7C
// Per-frame update of the two-fighter camera object: (once all slots are filled and the
// scene is active) on the first frame builds the camera/battle objects, aims the camera at the
// midpoint of the two fighters, then ticks the camera object with dt.
void BattleCamera_Update(f32 dt) {
    if (gStoredFightersSetUp == 0) {
        return;
    }
    for (s32 i = 0; i < gCombatPartZonesExpected; i++) {
        if (gCombatPartZoneLoaded[i] == 0) {
            return;
        }
    }
    if (gStoredFightersReapplied == 0) {
        Battle_ReapplyStoredFighters();
        u8* g = *(u8**)(gGame + 0xD614);
        if (*(u32*)(g + 0x2C) == 0xC595F858u) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VFnI*)(*(u8**)g + 0x18))(g, 1);
            ScopedLockDtor(&lock, -1);
        }
        if (gScriptCtx[0x1C] != 0x1C) {
            u8* obj = (u8*)MemAllocCounted(0x4F8);
            if (obj != NULL) {
                obj = BattleScene_Init(obj);
            }
            gBattleScene = obj;
            BattleScene_Start(obj, gStoredFighterA, gStoredFighterB);
        } else if (gBattle != NULL) {
            u8* a = (u8*)MemAllocCounted(0x48);
            u8* a2 = a;
            if (a != NULL) {
                a2 = AttackSequence_Init(a);
            }
            BattleAddListener(gBattle, (s32)a2);
            u8* b = (u8*)MemAllocCounted(4);
            u8* b2 = b;
            if (b != NULL) {
                BattleIntroOutro_BaseInit(b);
                b2 = b;
            }
            BattleSetIntroOutro(gBattle, b2);
        }
        u8* f1 = *(u8**)(gStoredFighterA + 0x1C);
        if (f1 != NULL) f1 -= 0xC48;
        (*(VFnIF*)(*(u8**)f1 + 0x20))(f1, 0, 0.0f);
        u8* f2 = *(u8**)(gStoredFighterB + 0x1C);
        if (f2 != NULL) f2 -= 0xC48;
        (*(VFnIF*)(*(u8**)f2 + 0x20))(f2, 0, 0.0f);

        u8* o2 = *(u8**)(gStoredFighterB + 0x1C);
        if (o2 != NULL) o2 -= 0xC48;
        u8* pos2 = *(u8**)(o2 + 0x4);
        u8* o1 = *(u8**)(gStoredFighterA + 0x1C);
        f32 x2 = *(f32*)(pos2 + 0x0);
        f32 y2 = *(f32*)(pos2 + 0x4);
        f32 z2 = *(f32*)(pos2 + 0x8);
        if (o1 != NULL) o1 -= 0xC48;
        u8* pos1 = *(u8**)(o1 + 0x4);
        f32 x1 = *(f32*)(pos1 + 0x0);
        f32 y1 = *(f32*)(pos1 + 0x4);
        f32 z1 = *(f32*)(pos1 + 0x8);
        f32 dx = x2 - x1;
        f32 dy = y2 - y1;
        f32 dz = z2 - z1;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 dir[3];
        if (len2 == 0.0f) {
            dir[0] = 0.0f;
            dir[1] = 0.0f;
            dir[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);  // original: frsqrte with two Newton steps
            dir[0] = dx * inv;
            dir[1] = dy * inv;
            dir[2] = dz * inv;
        }
        f32 mx = (x2 + x1) / 2.0f;
        f32 my = (y2 + y1) / 2.0f;
        f32 mz = (z2 + z1) / 2.0f;
        u8* cam = *(u8**)(gBattleScene + 0x4D4);
        u8* t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0x0) = mx;
        *(f32*)(t + 0x4) = my;
        *(f32*)(t + 0x8) = mz;
        ObjTransformDirty(cam);
        f32 up[3];
        up[0] = 0.0f;
        up[1] = 0.0f;
        up[2] = 1.0f;
        f32 quat[4];
        fn_801458B0(quat, dir, up);
        cam = *(u8**)(gBattleScene + 0x4D4);
        t = *(u8**)(cam + 0x4);
        *(f32*)(t + 0xC) = quat[0];
        *(f32*)(t + 0x10) = quat[1];
        *(f32*)(t + 0x14) = quat[2];
        *(f32*)(t + 0x18) = quat[3];
        ObjTransformDirty(cam);
        if (((u8*)&gIsBossFight)[0] != 0) {
            for (s32 i = 0; i < 6; i++) {
                if (gScriptCtx[0x1C] == kBossLevels[i]) {
                    f32 k = lbl_803475E0[i];
                    f32 ox = dir[0] * k;
                    f32 oy = dir[1] * k;
                    f32 oz = dir[2] * k;
                    f32 tx = x2 + ox;
                    f32 ty = y2 + oy;
                    f32 tz = z2 + oz;
                    u8* o = *(u8**)(gStoredFighterB + 0x1C);
                    if (o != NULL) o -= 0xC48;
                    u8* tp = *(u8**)(o + 0x4);
                    *(f32*)(tp + 0x0) = tx;
                    *(f32*)(tp + 0x4) = ty;
                    *(f32*)(tp + 0x8) = tz;
                    ObjTransformDirty(o);
                    break;
                }
            }
        }
    }
    if (gCombatContext != NULL) {
        (*(VFnF*)(*(u8**)gCombatContext + 0xC))(gCombatContext, dt);
    }
}

}  // extern "C"
