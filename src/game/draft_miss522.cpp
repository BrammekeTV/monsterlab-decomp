// Small functions from the miss522 batch: deleting destructors that call the base dtor
// and free the block when del > 0, a few object teardown helpers and a battle frame update.
#include "types.h"

extern "C" {
u8*  GameEntity_Delete(u8* p, s32 del);                  // 0x80062CE0 (base dtor)
u8*  SphereGraph_Delete(u8* p, s32 del);                  // 0x800DE5E4 (base dtor)
void World_Teardown(void* world);                     // 0x80128C20
s32  Battle_DebugTweakCamera(s32 idx);                         // 0x8003E560
void BattleScene_Update(u8* p, f32 dt);                   // 0x80040E4C
void BattleUpdate(u8* b, f32 dt);     // 0x80210060 (battle_object.cpp, C++ linkage)
void operator_delete(void* p);                     // 0x801D426C
extern u8* gBattle;                                // 0x805FBBB8
extern u8* gBattleScene;                           // 0x805FB014 (battle camera object)
}

extern "C" {

// 0x800BF69C
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* Entity_MysticBrewVortex_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800CD944
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* StitchingBackground_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800DF4F0
// Deleting destructor: base dtor on the subobject at +0xC, then free if del > 0.
u8* CIFixedEyeLook_Delete(u8* p, s32 del) {
    if (p != NULL) {
        SphereGraph_Delete(p + 0xC, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801292D4
// Teardown: if the flag byte at +0x4 is set, run the cleanup routine, then free if del > 0.
u8* fn_801292D4(u8* p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x4) != 0) {
            World_Teardown(p);
        }
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8003F700
// Per-frame battle update: runs the battle update and the two Battle_DebugTweakCamera calls while a battle
// exists, and the camera update when the battle camera object is set.
// Virtual (CombatContext vtable lbl_803584A0, slot 0xC; called as (context, dt) by fn at draft_miss192.cpp): the
// PowerPC code never reads r3, but the context pointer is an argument all the same.
void CombatContext_Update(void* context, f32 farg0) {
    (void)context;
    if (gBattle != NULL) {
        BattleUpdate(gBattle, farg0);
        Battle_DebugTweakCamera(0);
        Battle_DebugTweakCamera(1);
    }
    if (gBattleScene != NULL) {
        BattleScene_Update(gBattleScene, farg0);
    }
}

}  // extern "C"
