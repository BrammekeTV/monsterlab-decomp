// Functions of src/game/draft_miss8.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Miscellaneous functions from the eighth "missing" draft batch: reaction names for limbs, prop
// hit handling and state steps, HUD tint pushes, small object-array helpers, conversation HUD
// hooks, effect spawn/despawn and a callback-table removal.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

typedef u8* (*GetFn)(void*);                       // object vtable +0xC / +0xCC: returns a sub-object
typedef void (*VisFn)(void*, s32);                 // object vtable slot (self, arg)
typedef void (*UIAngleFn)(void*, s32, f32, f32);   // UI element (+0x138) vtable +0x2C
typedef void (*OverlayFn)(void*, s32, u32);        // overlay table (gSgPassTypeFuncs) +0x24: (target, id, float bits)

extern "C" {
void   BufferFree(void* p);                                               // 0x801D4980
void*  EventPost(s32 id, void* sender);                                   // 0x801F3918
void   EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC
void   HudShowConversation(void* hud, s32 conversation);                  // 0x8001B0B8
void   HudUpdateScreens(void* screens, f32 dt);                           // 0x801BB5BC
void*  MemAllocSmall(u32 size);                                           // 0x801D41CC
s32    PlaySoundAt(u8* sound, s32 owner, u8* pos, s32 b);     // 0x80209ABC
u32    RandomU32(void);                                                   // 0x80143460
void   ReactionBuildNamed(char* out, s32 limb, void* fighter, s32 reaction);   // 0x802156B0
s32    Experiment_GetGrade(void* ray);                                           // 0x80070458
void   ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0
u32    StringHash(const char* s);                                         // 0x801EB704
int    SysSprintf(char* buf, const char* fmt, ...);                       // 0x80142EFC
void*  UIWidgetFindChild(void* widget, u32 hash);                         // 0x80199AEC
void   Session_8001B09C(u8* hud, s32 a);                                       // 0x8001B09C
s32    fn_8001B094(u8* hud);                                              // 0x8001B094
u8*    Hud_FindConversation(u8* hud, u32 key);                                     // 0x8001B044
void   Hud_PushConversation(void* hud);                                            // 0x8001B128
void   Hud_PopConversation(u8* hud);                                              // 0x8001B164
s32 LimbPlayAnimHash(u8* arg0, u32 arg1, s32 arg2);                    // 0x8004EED0
u8*    Entity_Game_Construct(u8* p, s32 type, u8* rec, s32 reset);                                                // 0x80062C80
s32    Spawn_80063D6C(u8* self, u8* a, void* pos, u8* b, s32 c, s32 d, s32 e);   // 0x80063D6C
void   Spawn_800645C8(u8* self, void* pos);                                  // 0x800645C8
void   ProjectileAnimate(u8* self, s32 a, s32 b, s32 c);                        // 0x800653F4
void*  ExperimentHud_FindWidget(void);                                                 // 0x80070F4C
void   TrackPiece_Init(u8* p);                                                // 0x800C148C
u8*    ObjDbBindNearestNode(u8* db, f32* pos);                                     // 0x800D3AC4
u32    fn_800D5660(u8* a3);                                               // 0x800D5660
s32    fn_800D5680(u8* a3);                                               // 0x800D5680
s32    fn_800D56A0(u8* a3);                                               // 0x800D56A0
s32    fn_800D56C0(u8* a3);                                               // 0x800D56C0
void   SphereGraph_Construct(u8* p);                                                // 0x800DE5B4
void   ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                                    // 0x801C83AC
void*  MemAllocCounted(s32 n);                                                // 0x801D40E0
s32    GetObj_54_801DA780(u8* a3);                                               // 0x801DA780
u8*    fn_801DA788(u8* a3, s32 i);                                        // 0x801DA788
u32    Spawn_801F38F8(u8* a3);                                               // 0x801F38F8
u8*    AudioListeners_Reset(u8* v);                                              // 0x80209814
void   operator_delete(void* p);                                          // 0x801D426C

extern "C++" void* gEventMgr;                // 0x805FB6C8
extern "C++" s32   gZoneResourceSize;        // 0x805FB94C
extern void* gLab;                           // 0x805FBBC8
extern void* gObjDb;                         // 0x805FB180
extern u8 gLevelFlags[];                     // 0x80369D60: 0x20 bytes per level
extern u8 gWorldState[];                     // 0x803E6D00 (first word: pointer to the world block)
extern u8 kSawBladeMaxPower[];                    // 0x80346AB8 (f32 table)
extern u8 gSgPassTypeFuncs[];                    // 0x80348F38 (overlay dispatch table)
extern u8 gEntityStaticVtable[];                    // 0x8035A4C8 (vtable)
extern u8 gCIDynamicVtable[];                    // 0x8035FDF8 (vtable)
extern u8 gScriptCtx[];                    // 0x803C4298
extern void* gFrameCallbacks[];                 // 0x803F2830 (callback table)
extern u8 gParticleEffectMgr[];                    // 0x8047C760 (effect manager)
extern void* gQuestCounterState;                   // 0x805FB1C8 (state record pointer)
extern s32 gFrameCallbackCount;                     // 0x805FB458 (callback table count)
extern u32 gWorldLockFlag;                     // 0x805FB9A4 (lock flag)
extern void* gVoiceSfxHandle;                   // 0x805FBBAC (voice SFX handle)
extern f32 lbl_805FE8B0;                     // 0x805FE8B0
extern f32 lbl_805FEAF8;                     // 0x805FEAF8
extern u8 lbl_803C68B0[];                    // 0x803C68B0
extern u8 lbl_803C6900[];                    // 0x803C6900
extern u8 lbl_803C6970[];                    // 0x803C6970
extern u8 lbl_803C69E8[];                    // 0x803C69E8
extern u8 lbl_803C6A38[];                    // 0x803C6A38
extern u8 lbl_803C6AA0[];                    // 0x803C6AA0
extern u8 lbl_803C6B30[];                    // 0x803C6B30
extern u8 lbl_803C6BF0[];                    // 0x803C6BF0
extern u8 lbl_803C6C78[];                    // 0x803C6C78
extern u8 lbl_803C6D18[];                    // 0x803C6D18
extern u8 lbl_803C6D98[];                    // 0x803C6D98
extern u8 lbl_803C6F10[];                    // 0x803C6F10
extern u8 lbl_803C6F40[];                    // 0x803C6F40

static const u32 kHashBuzzsawNeedle = 0x1C42349Au;   // "Buzzsaw_needle"

// 0x8004F310
// Builds the name of limb reaction `arg1` (limb `arg2`) for the fighter and starts it on the limb.
void LimbPlayReactionNamed(u8* arg0, s32 arg1, s32 arg2, s32 arg3) {
    char name[0x80];

    u8* fighter = (*(GetFn*)(*(u8**)arg0 + 0xCC))(arg0);
    ReactionBuildNamed(name, arg2, fighter, arg1);
    LimbPlayAnimHash(arg0, StringHash(name), arg3);
}




















}  // extern "C"
