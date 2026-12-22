// Functions of src/game/draft_miss43.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Missing functions batch 43: sound/animation script callbacks (PlayStrikeSoundFX, PlayInjuredAnimation,
// PlaySustainedAnimation, PlayMovie, ...), positional camera shake, waypoint-path pause, path search,
// particle emitter transform.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"
#include "game/character.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

void QueueMovie(const char* name, u32 duration);   // 0x8000F86C (C++ linkage, game_flow.cpp)

extern "C" {
void   CharacterStartReaction(void* ch);                              // 0x8004E3D0
void*  ChoiceDestroy(void* c, s32 del);                               // 0x8020F394
void*  EventPost(s32 id, void* sender);                               // 0x801F3918
const char* GetText(s32 id);                                          // 0x801401FC
void   LimbPlayReaction(void* limb, u8* reaction, BOOL special);      // 0x8004F398
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70
s32    PlaySoundAt(u8* sound, s32 owner, u8* pos, s32 b); // 0x80209ABC
void   ReactionBuildHit(void* round, u8* out, s32 side);              // 0x80214F5C
s32    RoundGetAttacker(void* round);                                 // 0x80214F48
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0
void   TargetListDecode(void* t, const u32* mask, s32 side);          // 0x80216240
void*  TargetListDestroy(void* t, s32 del);                           // 0x80216200
void   TargetListInit(void* t);                                       // 0x802161DC
s32    NetScriptCall_Queue(u8* camera, u8* movieArgs);                        // 0x8000B0E4
s32    NodeGraphFindExitToNode(PathFollower* p, u8* cur, s32 node, s32 a);        // 0x800D5FDC
s32    NodeGraphFindExitToward(PathFollower* p, u8* cur, s32 node, s32 a);        // 0x800D61D8
void   AnimTrack_Advance(void* sys, f32 dt);                                        // 0x8016A64C
void*  MemAllocCounted(s32 n);                                            // 0x801D40E0
s32    ScriptTableFindIndex(void* hash);                                       // 0x801DC9B0 (takes a u32 hash)
void   NetScriptCall_Init(u8* out, s32 a, s32 b);                            // 0x801DFAC0
s32    NetScriptCall_GetMode(void);                                             // 0x801DFAE0
BOOL   Task_IsValidId(u8* base, u16* id);                                // 0x801E7460
void   TaskList_AddHead(u8* out, u8* slot, u8* obj, u8* anim);             // 0x801E86FC
s32    TaskList_RemoveHandle(void* list, void* handle);                         // 0x801E9678
void*  TaskList_FindByKey(void* p, u32 hash, s32 size);                      // 0x801E9D18
void   PauseAnim_Init(u8* p, s32 a, const f32* v3, s32 b, const f32* v4, f32 f);   // 0x801EB568
s32 PauseAnim_Callback(u8* arg0, u8* arg1);                                             // 0x801EB5B0 (animation callback)
s32    AttachedEffects_FindRecord(u8* p, u32 hash);                                  // 0x801EC880
BOOL   NetDriver_IsServerOrOffline(void);                                             // 0x801F5220
u32    Spawn_801F38F8(u8* a3);                                           // 0x801F38F8
u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814
void   SoundVoiceHandle_Release(s32 handle);                                       // 0x8020A398
BOOL   FighterPartIsBroken(u8** slot);                                        // 0x80212E28
s32    GameDbFindStrikeSound(GameDb* db, s32 a, s32 b);                         // 0x802166AC

extern u8*  gBattle;                // 0x805FBBB8
extern u8   gGame[];                // 0x803B53A0
extern u8   gScriptCtx[];         // 0x803C4298 (+4: camera object with vtable)
extern u8   gParticleEffectMgr[];         // 0x8047C760 (effect manager)
extern s32  gPlayMovieScriptIndex;           // 0x805FB1D0 (script function index of PlayMovie)
extern u8*  gTaskTable;           // 0x805FB8D8 (animation slot table, 0x80 bytes per entry)
extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)
}

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;   // "FollowWaypointPath"
static const u32 kHashPause              = 0x20CE505Du;   // "PAUSe"
static const u32 kHashPlayMovie          = 0x0FBC624Au;   // "PlayMovie"
static const u32 kHashWaypointAnim       = 0x9028DA4Eu;

typedef u8* (*ObjGetFn)(u8*);
typedef void (*CamSetFn)(u8*, f32);
// Camera slot 0xA8 (fn_800DE49C) stores the clamped amount and returns nothing: see draft_miss14.cpp VFnRet.
typedef void (*CamSetRetFn)(u8*, f32);

// Lazily creates the voice SFX handle (inlined in the original).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// The character of the fighter opposing the owner of the battle object a0 (Fighter +0x1C points
// 0xC48 bytes into the character); *side receives that fighter's index.
static u8* OpponentCharacter(u8* a0, s32* side) {
    u8* o = (*(ObjGetFn*)(*(u8**)a0 + 0xCC))(a0);
    u8* c = *(u8**)(*(u8**)(o + 0x24) + 0x1C);
    if (c != NULL) c -= 0xC48;
    u8* info = (*(ObjGetFn*)(*(u8**)c + 0xF0))(c);
    s32 s = 1 - *(s32*)(info + 0x44);
    u8* t = *(u8**)(((u8**)(gBattle + 0xA00))[s] + 0x1C);
    if (t != NULL) t -= 0xC48;
    *side = s;
    return t;
}

extern "C" {









// 0x800F4B94
// Spawns effect a1 at the emitter named a2 (record 0xC8 bytes, position at +0x5C) of the object,
// unless the object is a battle character whose slot reports busy.
void PlayUnattachedParticleEffectAtEmitter(void* a0, u32 a1, u32 a2) {
    u8* obj = (u8*)a0;
    if (obj == NULL) return;
    if ((*(u32*)(*(u8**)(obj + 0x4) + 0x1C) & 0x1000) &&
        (*(ObjGetFn*)(*(u8**)obj + 0xCC))(obj) != NULL && gBattle != NULL &&
        FighterPartIsBroken((u8**)((*(ObjGetFn*)(*(u8**)obj + 0xCC))(obj) + 0x28)) != 0) {
        return;
    }
    u8* list = obj + 0x94;
    s32 idx = AttachedEffects_FindRecord(list, a2);
    if (idx < 0) return;
    u8* emitter = *(u8**)(list + 0x4) + idx * 0xC8;
    f32 posAndScale[4];
    posAndScale[0] = *(f32*)(emitter + 0x5C);
    posAndScale[1] = *(f32*)(emitter + 0x60);
    posAndScale[2] = *(f32*)(emitter + 0x64);
    posAndScale[3] = 0.0f;
    SpawnEffectAt(gParticleEffectMgr, a1, posAndScale, 0);
}


}  // extern "C"
