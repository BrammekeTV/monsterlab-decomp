// Functions of src/game/draft_miss212.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Misc functions across 0x800Axxxx-0x801Fxxxx: selection list setup, battle HUD owners, menu
// registration, boss prop constructor/camera helpers, std::map copy, object slot setup, path follower.
#include "game/clip_ring.h"
#include <string.h>

#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef u8* (*VFnRetPtr)(u8* self);                   // virtual slot returning a pointer
typedef void (*VFnSelf)(u8* self);                    // virtual slot taking only the sub-object
typedef void (*VFnSelfArg)(u8* self, u8* arg);        // virtual slot with one pointer argument
typedef void (*VFnSelfFloat)(u8* self, f32 v);        // virtual slot with one float argument
typedef void (*VFnGetVec)(f32* out, u8* self);        // virtual slot writing a vec3
typedef void (*VFnGetVecF)(f32* out, u8* self, f32 a, f32 b);  // same, with two float arguments
typedef void (*VFnVec2)(u8* self, f32* a, f32* b);    // virtual slot taking two vec3 pointers
typedef void (*VFnVec1)(u8* self, f32* a);            // virtual slot taking one vec3 pointer
typedef void (*VFnInt)(u8* self, s32 v);              // virtual slot with one int argument

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C
extern "C++" u8* PathTrackRing_Construct(u8* p);  // 0x800C42B8 (defined in small_800C.cpp)

extern "C" {
// Callees
s32 ScrubChallenge_RemoveImageEntry(u8* p, s32 a, s32 b);                          // 0x800381B8

u8* AccelerometerMotionRecognizer_Construct(u8* p, s32 a4);                                  // 0x801FA7CC
u8* ExperimentBase_Construct(u8* p, s32 n);                                   // 0x8006FA74
void TrackPieceGroups_Construct(u8* p);                                         // 0x800C20FC
void TrackPieceGroups_Build(u8* p, u8* tbl, s32 n);                         // 0x800C2180
void CastleSaw_FindProps(u8* p);                                         // 0x800A0FB4
u8* CastleSaw_TreeFindInsertPos(u8* p, u32* keyp, void** outNode, u8* outLeft, u8* outAll);  // 0x800A3128
u8* CastleSaw_TreeInsertNode(u8* tree, u8* parent, s32 left, s32 setRoot, s32* value);    // 0x800A29BC
void CastleSaw_RegisterPaths(u8* p);                                         // 0x800A11F4
void SawBlade_SendEvent(u8* p, s32 a);                                  // 0x800A71C8
void fn_80075264(u8* p, s32 a);                                  // 0x80075264
f64 Thunk___ieee754_acos_8033F1F4(f64 x);                                          // 0x8033F1F4
void* MemAllocCounted(s32 n);                                        // 0x801D40E0
void operator_delete(void* p);                                   // 0x801D426C
s32 fn_80336BF8(u8* file, const char* fmt, ...);                 // 0x80336BF8
void fn_8033B09C(void);                                          // 0x8033B09C
void CastleSaw_TreeFreeSubtree(u8* tree, u8* node);                            // 0x800A3188
void CastleSaw_PropMap_CopySubtree(u8* tree, u8* dst, u8* src, s32 side);          // 0x800A5828
s32 GrowJuiceTentacle_ClearVisibleComponents(u8* t);                                          // 0x800AEF38
s32 GrowJuiceTentacle_AddVisibleEndComponent(u8* t, s32 a, u32 hash);                         // 0x800AEF98
s32 GrowJuiceTentacle_AddVisibleComponent(u8* t, s32 a, s32 b, u32 hash);                  // 0x800AEF48
void ArmWrestleLightBase_AttachLight(u8* obj, s32 idx, s32 val);                     // 0x800B8E8C
void ArmWrestleLightBase_SetActiveLight(u8* obj, s32 v);                                // 0x800B9548
s32 ArmWrestleLightBase_GetKind(u8* obj);                                        // 0x800B964C
void ArmWrestleLightBase_PlaceAtAngle(u8* obj, f32 v);                                // 0x800B9654
void ArmWrestleLightBase_SetEnabled(u8* obj, s32 v);                                // 0x800B991C
void ArmWrestleLightBase_SetTurnSpeed(u8* obj, f32 v);                                // 0x800B9994
void ArmWrestleLightBase_SetLit(u8* obj, s32 a, s32 b);                         // 0x800B999C
u8* ArmWrestleArm_InitLightSlot(u8* base, u8* slot, s32 idx);                    // 0x800B6328
s32 MysticBrewGhost_Init(u8* obj, s32 idx);                              // 0x800BCA44
void MysticBrewPowerUp_SetKind(u8* obj, s32 idx);                              // 0x800BD948
void fn_800BE3A4(u8* obj);                                       // 0x800BE3A4
void fn_800BF6FC(u8* obj);                                       // 0x800BF6FC
void MysticBrewZones_SetupZone(u8* list, u8* obj, s32 idx);                    // 0x800BFBB0
void ScopedLockCtor(ScopedLock* l);                              // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                   // 0x801F53B0
s32 Experiment_GetGrade(void* ray);                                     // 0x80070458 (ignores its argument)
void Stitching_TileGroups_Build(u8* t, s32 v);                                   // 0x800CD490
void Stitching_Tile_Setup(u8* obj, u8* dst, s32 idx);                     // 0x800C8E54
void Stitching_TileGrid_Add(u8* list, u8* obj);                             // 0x800CDC9C (appends obj to the 9-entry list: count at +0, entries from +4)
void Stitching_Objects_Init(u8* a, u8* b);                                  // 0x800C75E8
void Stitching_TileGrid_Layout(u8* a, f32* b);                                 // 0x800CD9F0
s32 Stitching_Aim_Init(u8* obj, u8* b);                                 // 0x800CC854
void PathAdvanceWaypoint(u8** p);                                        // 0x800D6A24
const char* PartSlotName(s32 slot);                              // 0x8020E7B4
char* BattleSideLabel(s32 idx, u8* buf);                             // 0x80040EFC
void DebugMenu_AddEntry(u8* menu, const char* name, void* a, void* b, void* c, void* d, void* e, void* user);  // 0x801B381C
u8* DebugMenuSelection_Init(u8* p, u8* owner);                               // 0x8003F91C
u8* AiSelectionCallback_Init(u8* p, u8* owner);                               // 0x8020BCEC
u8* HudSelection_Init(u8* p, u8* owner);                               // 0x80040090
void QueuedSelection_Init(u8* p, u8* owner);                              // 0x80040638
u8* PlayerChargeCallback_Init(u8* p, s32 arg1);                                  // 0x8004421C
void ChargeCallback_Init(u8* p, s32 a2);                                 // 0x8020F498
u8* NoChargeCallback_Init(u8* p, s32 a2);                                  // 0x800444FC

// Menu callbacks registered by DebugCombatOMaticOptionsMenu
void CombatOMatic_ForcedChargeText(u8* p);   // 0x800440E0
void CombatOMatic_ForcedChargeStep(u8* p);   // 0x8004415C (second entry point at +8)
void CombatOMatic_ApplyForcedCharge(u8* p);   // 0x80044098
void CombatOMatic_OnResetBattle(void);    // 0x800433F8
void CombatOMatic_UsePrescripted(u8* p);   // 0x80043824
void CombatOMatic_OwnerNameText(u8* p);   // 0x80043800
void CombatOMatic_ToggleSideOwner(u8* p);   // 0x800436A0
void CombatOMatic_NumberItemText(u8* p);   // 0x80044010
void CombatOMatic_NumberItemPrev(u8* p);   // 0x8004405C
u32 CombatOMatic_NumberItemNext(u8* p);    // 0x80044078
void CombatOMatic_GenerateOpponent(u8* p);   // 0x80043E94
void CombatOMatic_PartItemText(u8* p);   // 0x80043400
void CombatOMatic_PartItemNext(u8* p);   // 0x800434C8
void CombatOMatic_PartItemPrev(u8* p);   // 0x80043500
void CombatOMatic_PartItemApply(u8* p);   // 0x80043538
void CombatOMatic_ModItemText(u8* p);   // 0x80043964
void CombatOMatic_ModItemPrev(u8* p);   // 0x80043CE8
void CombatOMatic_ModItemNext(u8* p);   // 0x80043CF0
void CombatOMatic_ModItemApply(u8* p);   // 0x80043CF8

// Data
extern s32 lbl_8034760C[];   // 0x8034760C
extern s32 lbl_80347698[];   // 0x80347698

extern u8* gCombatOMaticOwners[];   // 0x803C51D8 (table of object pointers)
extern u8* gBattle;
extern u8 gWorldState[];     // 0x803E6D00
extern u8 gCyclicRotationRecognizerVtable[];    // 0x80386428 (vtable)
extern u8 gBuzzSawExperimentVtable[];    // 0x8035CF88 (vtable)
extern u8 gBuzzsawTrackVtable[];    // 0x8035D020 (vtable)
extern u8 gBuzzsawTileSetPoolVtable[];    // 0x8035D080 (vtable)
extern u8 lbl_803C6C08[];    // 0x803C6C08
extern u8 gScriptCtx[];    // 0x803C4298
extern u8* gCastleSaw;     // 0x805FB158
extern u8* gSawPathTree;     // 0x805FB160
extern u8* gSawObstacleTree;     // 0x805FB164
extern u8 __files[];         // 0x803B4978
extern char gCombatOMaticMenuLabels[];  // 0x803587F0 (menu label strings)
extern char lbl_805F85A0[];  // 0x805F85A0 (" ")
extern u8* lbl_805FB078[];   // 0x805FB078
extern u8* lbl_805FB080[];   // 0x805FB080
extern u8* lbl_805FB088;     // 0x805FB088
extern f32 lbl_80346108[];   // 0x80346108
extern f32 lbl_803460E8[];   // 0x803460E8
extern f32 lbl_803460F8[];   // 0x803460F8
extern s32 lbl_80346118[];   // 0x80346118
extern s32 lbl_80346128[];   // 0x80346128
extern s32 lbl_80346138[];   // 0x80346138
extern f32 lbl_80346158[];   // 0x80346158
extern f32 lbl_80346178[];   // 0x80346178
extern f32 lbl_80346198[];   // 0x80346198
}

// Tracked difficulty-style index (0..3) from Experiment_GetGrade, clamped.
static inline s32 ClampedRayScene(void) {
    s32 v = Experiment_GetGrade(NULL);
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

// Pointer to the target point of a path follower state (idx -4/-3 pick the end/start node).
static inline u8* PathTarget(u8* s) {
    s32 idx = *(s32*)(s + 0xC);
    if (idx == -4) return *(u8**)(*(u8**)(s + 0x10) + 8) + 0x34;
    if (idx == -3) return *(u8**)(*(u8**)(s + 0x10) + 4) + 0x34;
    u8* base = *(u8**)(s + 0x10);
    u8* tgt = base + 0x18;
    s32 n = *(s32*)(base + 0xD8);
    s32 c = (idx < 0) ? 0 : ((idx > n) ? n : idx);
    if (idx == c) tgt += idx * 0x10;
    return tgt;
}

// Post-order delete of the top four levels of a std::map tree (root = depth 0); children of the
// depth-3 nodes go through CastleSaw_TreeFreeSubtree.
static void EraseSlice(u8* tree, u8* n, s32 depth) {
    if (n == NULL) return;
    for (s32 k = 0; k < 2; k++) {
        u8* c = *(u8**)(n + k * 4);
        if (depth < 3) {
            EraseSlice(tree, c, depth + 1);
        } else if (c != NULL) {
            CastleSaw_TreeFreeSubtree(tree, c);
        }
    }
    operator_delete(n);
}

extern "C" {






// 0x800ADDB8
// Registers a script move's keyframe/segment list for a given move hash: stores the move hash and
// state 1 (0 for one move, 2 for another), then chains GrowJuiceTentacle_AddVisibleEndComponent/GrowJuiceTentacle_AddVisibleComponent entries over the
// handle slots at +0x334..+0x35C with the move's two segment hashes.
void GrowJuiceTentacle_SetVisibleComponentsImpl(u8* p, u32 hash) {
    *(u32*)(p + 0x268) = hash;
    *(s32*)(p + 0x264) = 1;
    u8* t = p + 0x27C;
    GrowJuiceTentacle_ClearVisibleComponents(t);
    if (hash == 0xC2FDDCDCu) {
        *(s32*)(p + 0x264) = 0;
        return;
    }
    if (hash == 0xB5FAEC4Au) {
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x354), *(s32*)(p + 0x350), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x350), *(s32*)(p + 0x34C), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x34C), *(s32*)(p + 0x338), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xF33A3517u);
        return;
    }
    if (hash == 0x2CF3BDF0u) {
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0xE4BE349Fu);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x354), *(s32*)(p + 0x350), 0xE4BE349Fu);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x350), *(s32*)(p + 0x34C), 0xE4BE349Fu);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x34C), *(s32*)(p + 0x348), 0xE4BE349Fu);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x348), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x348), *(s32*)(p + 0x344), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x344), *(s32*)(p + 0x340), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x340), *(s32*)(p + 0x33C), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x33C), *(s32*)(p + 0x338), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xA59B7005u);
        return;
    }
    if (hash == 0x39214CD8u) {
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x348), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x348), *(s32*)(p + 0x344), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x344), *(s32*)(p + 0x340), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x340), *(s32*)(p + 0x33C), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x33C), *(s32*)(p + 0x338), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xF33A3517u);
        return;
    }
    if (hash == 0x5BF48D66u) {
        *(s32*)(p + 0x264) = 2;
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0x78BD9EA9u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x354), *(s32*)(p + 0x350), 0x78BD9EA9u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x350), *(s32*)(p + 0x34C), 0x78BD9EA9u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x34C), *(s32*)(p + 0x348), 0x78BD9EA9u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x348), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x348), *(s32*)(p + 0x344), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x344), *(s32*)(p + 0x340), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x340), *(s32*)(p + 0x33C), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x33C), *(s32*)(p + 0x338), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x338), *(s32*)(p + 0x334), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x334), 0xA59B7005u);
        return;
    }
    if (hash == 0xF27D9F7Du) {
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x348), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x348), *(s32*)(p + 0x344), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x344), *(s32*)(p + 0x340), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x340), *(s32*)(p + 0x33C), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x33C), *(s32*)(p + 0x338), 0x5AFD6859u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x338), *(s32*)(p + 0x334), 0xA59B7005u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x334), 0xA59B7005u);
        return;
    }
    if (hash == 0x6B74CEC7u) {
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x35C), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x338), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleComponent(t, *(s32*)(p + 0x338), *(s32*)(p + 0x334), 0xF33A3517u);
        GrowJuiceTentacle_AddVisibleEndComponent(t, *(s32*)(p + 0x334), 0xF33A3517u);
    }
}






}  // extern "C"
