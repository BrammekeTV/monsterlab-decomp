// Hand-written functions in 0x8003xxxx - 0x8008xxxx (jump tables, float-heavy, leftover-register args).
#include <math.h>

#include "types.h"

extern "C" {

void  operator_delete(void* p);                              // 0x801D426C

void* BattleScene_Delete(u8* arg0, s32 arg1);                       // 0x80040A08

extern u8   gCombatContextVtable[];         // 0x803584A0 (vtable)
extern s32  gCombatPartZoneLoaded[];         // 0x803C4E28 (combat part zone-loaded flags)
extern void* gCombatContext;          // 0x805FB010
extern u8*  gBattleScene;           // 0x805FB014 (battle camera object)
extern u8*  lbl_805FB018;           // 0x805FB018
extern u8* gStoredFighterA;          // 0x805FB01C
extern u8* gStoredFighterB;          // 0x805FB020
extern u8   gStoredFightersReapplied;           // 0x805FB024
extern u8   gStoredFightersSetUp;           // 0x805FB025
extern s32  gNextCombatType;           // 0x805FB028
extern s32  gCurrentTutorialConversation;           // 0x805FB02C
extern u8   gIsBossFight;           // 0x805FB030
extern s32  gCombatPartZonesRequested;           // 0x805FB034
extern s32  gCombatPartZonesExpected;           // 0x805FB038 (number of combat part zones)

extern u8   gBattleMirrorY;           // 0x805FB1C0
extern u8   gBattleMirrorX;           // 0x805FB1C1
}

extern "C++" u8*   gBattle;         // 0x805FBBB8

typedef void (*SlotFn)(void* self, s32 a);   // virtual slot taking one int argument

extern "C" {

// 0x8003E3A4
// Deleting destructor of the battle-setup singleton: sets the vtable, destroys the battle
// (gBattle, virtual slot 8), clears the battle flags and globals, frees the camera object and
// the buffer at lbl_805FB018, zeroes the combat part zone flags and frees the object if del > 0.
u8* CombatContext_Delete(u8* p, s32 del) {
    if (p == NULL) return p;
    *(u8**)p = gCombatContextVtable;
    if (gBattle != NULL) {
        (*(SlotFn*)(*(u8**)gBattle + 8))(gBattle, 1);
        gBattle = NULL;
    }
    gBattleMirrorY = 0;
    gBattleMirrorX = 0;
    if (gBattleScene != NULL) {
        BattleScene_Delete(gBattleScene, 1);
        gBattleScene = NULL;
    }
    if (lbl_805FB018 != NULL) {
        operator_delete(lbl_805FB018);
        lbl_805FB018 = NULL;
    }
    gCombatContext = NULL;
    (*(void**)&gStoredFighterA) = NULL;
    (*(void**)&gStoredFighterB) = NULL;
    gStoredFightersReapplied = 0;
    gStoredFightersSetUp = 0;
    gNextCombatType = 0;
    gCurrentTutorialConversation = 0;
    gIsBossFight = 0;
    for (s32 i = 0; i < gCombatPartZonesExpected; i++) gCombatPartZoneLoaded[i] = 0;
    gCombatPartZonesExpected = 0;
    gCombatPartZonesRequested = 0;
    if (del > 0) operator_delete(p);
    return p;
}

}  // extern "C"
