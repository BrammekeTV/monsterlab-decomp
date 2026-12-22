// Functions of src/game/draft_miss46.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Decompiled functions (batch miss46). Verified against the asm.
#include <math.h>
#include <string.h>
#include "types.h"
#include "game/part.h"
#include "engine/engine.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

// Defined with C++ linkage in save.cpp (SaveGameRead/Write are also passed r6 = 1, unused).
extern "C++" {
extern void* gScreenSets;                                        // 0x805FB654
extern void* gEventMgr;                                          // 0x805FB6C8
BOOL SaveFileExists(const char* dir, const char* file);          // 0x80011960
s32 SaveGameRead(const char* name, void* data, u32 size);        // 0x800113CC
s32 SaveGameWrite(const char* name, const void* data, u32 size); // 0x80011024
void SaveResetBanner(void);                                      // 0x80011018
s32 SaveSetupBanner(void);                                       // 0x800118C4
}

extern "C" {
void fn_8006D248(u8* obj, s32 value);        // 0x8006D248 (stores value at obj+0x268)
s32 fn_8006FA5C(void* obj, s32 flags);      // 0x8006FA5C
void* Lab_GetHudConfig(void);                     // 0x800701A4
u32 ExperimentUIScreenHash(s32 flags);                 // 0x80070270
void AnimTrack_SeekKeys(u8* p);                    // 0x8016A43C
void AnimTrack_Sample(u8* p);                    // 0x8016A788
BOOL StatusFlags_Test(s32 flags);                // 0x801F56FC
BOOL fn_80142358(void);                     // 0x80142358
u32 NetError_IsActive(void);                      // 0x80142468
extern u8* gSaveSystem;
// Generated leaf functions (src/leaf) and lab_books_f.cpp; they receive the page query result.
s32 LabBooks_GetKeyIngredientImage(s32 a3);  // 0x80120444
s32 LabBooks_GetKeyIngredientName(s32 a3);  // 0x80120474
s32 LabBooks_GetSecondaryIngredientImage(s32 a3);  // 0x801204A4
s32 LabBooks_GetSecondaryIngredientName(s32 a3);  // 0x801204D4
s32 PartsBook_CurrentKeyIngredientImage(u8* a3);  // 0x8011BE84
s32 PartsBook_CurrentKeyIngredientName(u8* a3);  // 0x8011BEB0
s32 PartsBook_CurrentSecondaryIngredientImage(u8* a3);  // 0x8011BEDC
s32 PartsBook_CurrentSecondaryIngredientName(u8* a3);  // 0x8011BF08
u32 LabBooks_HasSecondaryIngredient(s32 a3);  // 0x801203F0
s32 PartsBook_CurrentHasSecondaryIngredient(u8* p);   // 0x8011BE4C
extern u8* gLabBooksSections;
u8* Task_GetById(u8* base, u16* id);      // 0x801E7424
BOOL Task_IsValidId(u8* base, u16* id);     // 0x801E7460
s32 TaskList_RemoveHandle(void* list, void* handle);  // 0x801E9678
u32 StringHash(const char* s);
void* CharacterFind(s32 id);
void* EventPost(s32 id, void* sender);
void ScopedLockCtor(ScopedLock* l);
void ScopedLockDtor(ScopedLock* l, s32 flags);
void EulerToQuat(Quat* out, const Vec3* euler);
void __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0
void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8
void* SaveSnapshot_Init(void* p);                // 0x8022ED60
u8* SaveSnapshot_Delete(u8* p, s32 del);           // 0x8022ED98
void SaveCaptureSnapshot(u8* slot);                 // 0x8022F50C
void SaveManager_FillSaveBuffer(s32 v, u8* save);          // 0x80123954
void SysExit_SetEnabled(s32 a3);                  // 0x80142870
s32 SaveManager_CheckBannerFile(void);                     // 0x80206DA4
s32 NANDOpen(const char* name, u8* handle, s32 a);  // 0x80266BA4
s32 fn_80265F80(u8* h, void* buf, u32 n);  // 0x80265F80
s32 NANDClose(u8* handle);               // 0x80266E24
s32 NANDDelete(void* p);                  // 0x80265D78
u32 Crc32Update(s32 seed, void* data, u32 len);  // 0x80143974
void* MemAllocSmall(u32 size);             // 0x801D41CC
void MemFreeSmall(void* p);                // 0x801D4340
void fn_800FB438(s32 a3);                  // 0x800FB438
void fn_800FB450(s32 a3);                  // 0x800FB450
extern s32 gSaveCurrentSlot;
extern s32 gSaveContinueSlot;
extern u8 gSaveErrorFlag;
extern const char gSaveDirString[];
extern const char* lbl_805F8FD0;
extern u8 gNetPlayerData[];
extern u8 gWorldState[];
extern u8 gGame[];
extern void* gObjDb;
extern u8 gSgPassTypeFuncs[];                    // 0x80348F38 (overlay dispatch table)
extern u8* gOperatingTable;                     // monster-builder UI state
u8* LabAllocMonster(u8* inv);
void MonsterSetName(void* monster, const char* name);
void SaveCountMonstersSaved(u8* save, s32 a);            // 0x80226C3C
s32 ScriptType_GetWordCount(s32 t);                      // 0x801DC430
s32 fn_801DC3AC(s32 t);                      // 0x801DC3AC
s32 fn_801DC4D4(s32 t);                      // 0x801DC4D4

s32 WorldGetPhase(void* world);
u8* ObjDbLookup(void* db, s32 id);
u8* ObjRefDtor(u8* ref, s32 flags);
Vec3* PathGetPosition(PathFollower* p);
s32 ObjDbReleasePath(void* db, void* path, f32 a, f32 b);  // 0x800D3C60
void fn_80053550(u8* ent, s32 a);             // 0x80053550
void CharacterBindNearestNode(u8* arg0);                  // 0x80053418
u8* fn_8015EC9C(u8* tbl, f32 a, f32 b);      // 0x8015EC9C
extern u8 gLightFogSettings[];
u8* Entity_CompositeCharacterPart_SetActive(u8* obj, s32 flag, s32 a2);   // 0x8004EDD0

BOOL ZoneIsLoaded(void* world, s32 zone);
void TaskList_AddTail(void* out, void* list, void* owner, void* anim);  // 0x801E8D74
s32  TweenTask_Update(u8* task, f32 dt);                   // 0x801F2018 (tween update callback)
s32 BounceAlphaTask_Callback(u8* obj, f32 dt);                 // 0x801F1D64 (tween update callback)
f32 NodeRef_GetFloat(u8* obj);                    // 0x801EDD00
void NodeRef_GetPosition(f32* out, u8* a1);          // 0x801ED788
s32 NodeRef_Resolve(u8* ref);                      // 0x801EDF58
void ScreenSetsActivate(void* sets, u32 hash);       // 0x8018D70C

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0
u32 Spawn_801F38F8(u8* a3);                             // 0x801F38F8
void BufferFree(void* p);                            // 0x801D4980
void operator_delete(void* p);                       // 0x801D426C
s32 AsyncFileQueue_PushType3(u8* arg0, s32 arg1);                                // 0x801E4E20
void AsyncFile_DrainFinished(u8* q, s32* handle);                          // 0x801E5220

extern u8 gConversationStarted;

extern const char gStrPageOneOfOne[];                    // "1 / 1"

extern u8 gParticleEffectMgr[];
extern u8 gAsyncFileQueue[];
void* CharacterSetPresetMonster(u8*, s32, s32);                      // 0x8004D968
void SpawnRecord_Init(s32* rec);                          // 0x800D6B0C (resets a spawn record)
void SpawnTableUpsert(s32* rec, f32 amount);              // 0x800D70EC (registers a spawn record)
s32 ObjDbPickFreeNodeInGroup(void* db, s32 id);                   // 0x800D4730
s32 PartGetCurrentHealth(u8* p);  // 0x8021EF68
s32  Image_InitHeader(u8* target, s32 w, s32 h, s32 fmt, s32 a, s32 b, const char* name);  // 0x801499F8
u32* ColorTable_FillRamp(s32 table, s32 enable);                    // 0x80156F70
u8* Rend_BuildScreenGrid(s32 a);                             // 0x80156AC0
void Rend_RegisterDrawSyncHandler(RendVideo* video, s32 a, void (*cb)(void));  // 0x8015D2B8
void fn_80157494(void);                              // 0x80157494
extern u8 gRenderTargetTables[];                            // 0x80401C30 (render target table)
extern const char gRendTargetNames[];                    // 0x803765C0 (target name strings)
extern const char gStrHdrRed[];                    // "hdrRed"
extern const char gStrHdrBlue[];                    // "hdrBlue"
extern void* lbl_805FB528;
extern void* lbl_805FB52C;
extern u8* gTaskTable;
extern u32 gLightningHashCache;
extern u8 gLightningHashCached;
extern const char gLightningEffectName[];
}

typedef u8* (*GetFn)(void*);                  // object vtable +0xC: returns a sub-object
typedef void (*OverlayFn)(void*, s32, u32);   // overlay table (gSgPassTypeFuncs) +0x24: (target, id, float bits)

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

typedef s32 (*RecipeVFn)(void* obj, u32 hash);

// Shared body of the Recipes_Get*/Has* script callbacks: gLabBooksSections is a stack of recipe-page
// objects (count/index at +0, objects from +4). If the "Recipes" page (hash 0x9C2C1CAF) is at
// index 1 and accepts the query, run onRecipes; else if the "parts" page (0x9E14654E) is at
// index 0, run onParts. Returns 0 when neither applies.
static inline bool RecipePageActive(u8* st, s32 idx, u32 hash) {
    if (st == NULL || *(s32*)st != idx) return false;
    void* obj = *(void**)(st + idx * 4 + 4);
    return (*(RecipeVFn*)(*(u8**)obj + 0x24))(obj, hash) != 0;
}

static inline s32 RecipePageQuery(void* obj, u32 hash) {
    if (obj == NULL) return 0;
    return (*(RecipeVFn*)(*(u8**)obj + 0x28))(obj, hash);
}

extern "C" {









// 0x801151F4
ScriptValue Recipes_GetKeyIngredientImage(void) {
    u8* st = gLabBooksSections;
    if (RecipePageActive(st, 1, 0x9C2C1CAFu)) {
        if (st != NULL) { s32 r = RecipePageQuery(*(void**)(st + 8), 0x9C2C1CAFu); if (r != 0) return (ScriptValue)LabBooks_GetKeyIngredientImage(r); }
        return 0;
    }
    st = gLabBooksSections;
    if (RecipePageActive(st, 0, 0x9E14654Eu)) {
        s32 r = RecipePageQuery(st ? *(void**)(st + 4) : NULL, 0x9E14654Eu);
        if (r != 0) return (ScriptValue)PartsBook_CurrentKeyIngredientImage((u8*)(intptr_t)r);
        return 0;
    }
    return 0;
}

// 0x80115370
ScriptValue Recipes_GetKeyIngredientName(void) {
    u8* st = gLabBooksSections;
    if (RecipePageActive(st, 1, 0x9C2C1CAFu)) {
        if (st != NULL) { s32 r = RecipePageQuery(*(void**)(st + 8), 0x9C2C1CAFu); if (r != 0) return (ScriptValue)LabBooks_GetKeyIngredientName(r); }
        return 0;
    }
    st = gLabBooksSections;
    if (RecipePageActive(st, 0, 0x9E14654Eu)) {
        s32 r = RecipePageQuery(st ? *(void**)(st + 4) : NULL, 0x9E14654Eu);
        if (r != 0) return (ScriptValue)PartsBook_CurrentKeyIngredientName((u8*)(intptr_t)r);
        return 0;
    }
    return 0;
}

// 0x801154EC
ScriptValue Recipes_GetSecondaryIngredientImage(void) {
    u8* st = gLabBooksSections;
    if (RecipePageActive(st, 1, 0x9C2C1CAFu)) {
        if (st != NULL) { s32 r = RecipePageQuery(*(void**)(st + 8), 0x9C2C1CAFu); if (r != 0) return (ScriptValue)LabBooks_GetSecondaryIngredientImage(r); }
        return 0;
    }
    st = gLabBooksSections;
    if (RecipePageActive(st, 0, 0x9E14654Eu)) {
        s32 r = RecipePageQuery(st ? *(void**)(st + 4) : NULL, 0x9E14654Eu);
        if (r != 0) return (ScriptValue)PartsBook_CurrentSecondaryIngredientImage((u8*)(intptr_t)r);
        return 0;
    }
    return 0;
}

// 0x80115668
ScriptValue Recipes_GetSecondaryIngredientName(void) {
    u8* st = gLabBooksSections;
    if (RecipePageActive(st, 1, 0x9C2C1CAFu)) {
        if (st != NULL) { s32 r = RecipePageQuery(*(void**)(st + 8), 0x9C2C1CAFu); if (r != 0) return (ScriptValue)LabBooks_GetSecondaryIngredientName(r); }
        return 0;
    }
    st = gLabBooksSections;
    if (RecipePageActive(st, 0, 0x9E14654Eu)) {
        s32 r = RecipePageQuery(st ? *(void**)(st + 4) : NULL, 0x9E14654Eu);
        if (r != 0) return (ScriptValue)PartsBook_CurrentSecondaryIngredientName((u8*)(intptr_t)r);
        return 0;
    }
    return 0;
}

// 0x80115078
s32 Recipes_HasSecondaryIngredient(void) {
    u8* st = gLabBooksSections;
    if (RecipePageActive(st, 1, 0x9C2C1CAFu)) {
        if (st != NULL) { s32 r = RecipePageQuery(*(void**)(st + 8), 0x9C2C1CAFu); if (r != 0) return LabBooks_HasSecondaryIngredient(r); }
        return 0;
    }
    st = gLabBooksSections;
    if (RecipePageActive(st, 0, 0x9E14654Eu)) {
        s32 r = RecipePageQuery(st ? *(void**)(st + 4) : NULL, 0x9E14654Eu);
        if (r != 0) return PartsBook_CurrentHasSecondaryIngredient((u8*)(intptr_t)r);
        return 0;
    }
    return 0;
}





extern "C" void PortModGrantSaved(void);   // src/port/port_modgrant.cpp




// Show/hide an entity: bit 2 of the sub-object's flags (+8) and of the entity state flags (+0x20).
static void EntitySetShown(u8* e, s32 shown) {
    GetFn getSub = *(GetFn*)(*(u8**)e + 0xC);
    if (shown) {
        if (getSub(e) != NULL) {
            u8* sub = (*(GetFn*)(*(u8**)e + 0xC))(e);
            *(s32*)(sub + 0x8) |= 2;
        }
        *(s32*)(*(u8**)(e + 0x4) + 0x20) |= 2;
    } else {
        if (getSub(e) != NULL) {
            u8* sub = (*(GetFn*)(*(u8**)e + 0xC))(e);
            *(s32*)(sub + 0x8) &= 0xFFFFFFFD;
        }
        *(s32*)(*(u8**)(e + 0x4) + 0x20) &= 0xFFFFFFFD;
    }
}


// Maps a brightness level (0..10) onto the colour-curve entries at gLightFogSettings: entry +4 gets a
// gamma in [1.0, 1.4] and entry +8 a bias in [-0.15, 0.15] taken from the world block (+0x1A84/+0x1A88),
// interpolated around the middle level.
static void ApplyBrightness(u32 level) {
    s32 lv = 10;
    if (level < 10) lv = (s32)level;
    f32 t = (f32)lv / 10.0f;
    u8* world = *(u8**)gWorldState;
    f32 g = *(f32*)(world + 0x1A84);
    f32 gamma = 1.0f;
    if (!(g < 1.0f)) {
        gamma = 1.4f;
        if (!(g > 1.4f)) gamma = g;
    }
    f32 b = *(f32*)(world + 0x1A88);
    f32 bias = -0.15f;
    if (!(b < -0.15f)) {
        bias = 0.15f;
        if (!(b > 0.15f)) bias = b;
    }
    if (t < 0.5f) {
        f32 u = t / 0.5f;
        f32 v = 1.4f + u * (gamma - 1.4f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, 1.4f, u) + 4) = v;
        u = t / 0.5f;
        v = -0.15f + u * (bias - -0.15f);
        *(f32*)(fn_8015EC9C(gLightFogSettings, -0.15f, u) + 8) = v;
    } else {
        f32 u = (t - 0.5f) / 0.5f;
        f32 v = gamma + u * (1.0f - gamma);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 4) = v;
        u = (t - 0.5f) / 0.5f;
        v = bias + u * (0.15f - bias);
        *(f32*)(fn_8015EC9C(gLightFogSettings, u, 0.5f) + 8) = v;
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




// Frees a counted buffer {ptr, count, kind}: kinds 1 and 2 are released with BufferFree.
static inline void SirFreeBuf(u8* ptr, s32 kind) {
    if (ptr != NULL) {
        if (kind == 2) BufferFree(ptr);
        else if (kind == 1) BufferFree(ptr);
    }
}




} // extern C
