// Functions of src/game/draft_miss48.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Decompiled functions: UI script callbacks, spawn helpers, lightning/laser, camera/NIS misc.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "game/character.h"
#include "engine/engine.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4
void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18
void        UI_8018D2B8(const char* fmt, ...);             // 0x8018D2B8 (debug log)
void        fn_8018D370(const char* fmt, ...);             // 0x8018D370 (debug log)
const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)
const char* UITextGetString(void* text);                   // 0x8019F3AC
u32         fn_801A65A0(void* obj);                        // 0x801A65A0
u32         fn_801A665C(void* obj);                        // 0x801A665C
u8*         fn_801A7250(u8* grid);                         // 0x801A7250
u8*         UIGridItem_FindGroupType(u8* a, s32 idx);                   // 0x801A9EFC
s32 fn_801A6B9C(u8* grid, s32 a);                  // 0x801A6B9C


void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)
s32   WorldGetPhase(void* world);                           // 0x800D83A8
BOOL  ZoneIsLoaded(void* world, s32 zone);                  // 0x8012F408
void  Session_8018DEF4(void* sets);                              // 0x8018DEF4
void fn_800D816C(u8* arg0, s32 arg1);                        // 0x800D816C
void  ConversationHideHUDInfo(void);                        // 0x8004xxxx (draft_miss9.cpp)
void  SessionResetUnk204(u8* s);                            // 0x80013684
void  fn_8020A474(s32 handle);                              // 0x8020A474
void  UnPauseAllExplorationEnemies(void);                   // 0x80016DB0
void  GameFlowSignal(s32 id, s32 a, s32 b);                 // 0x8000C7F4
BOOL  PathIsAtJunction(PathFollower* p);                    // 0x800D5924
void  PathSetNodeLoopEffect(u8* arg0, s32 arg1);
void  fn_80016FD0(Character* c, int animate);
void* ScreenSetFindWidget(void* set, u32 hash);             // 0x80198E34
void  ScreenSetsFlush(void* sets);
u8*   fn_800C79C0(u8* a);                                    // 0x800C79C0
u8*   fn_800C73EC(u8* h);                                    // 0x800C73EC
s32   fn_801B5510(u8* a, u8* b, s32 c, f32* v, s32 d);      // 0x801B5510
void  LabBooks_802188A8(u8* lab, u8* entry);                      // 0x802188A8 (stores r4 at lab+0x48)
u8*   ObjDbLookup(void* db, s32 id);
u8*   ObjRefDtor(u8* ref, s32 flags);
Vec3* PathGetPosition(PathFollower* p);                     // 0x800D5xxx
void  CharacterBindNearestNode(u8* arg0);                                // 0x80053418
void* CharacterSetRandomMonster(u8*, s32, s32);                           // 0x8004D7E0
s32   PartGetCurrentHealth(const PartInstance* p);          // 0x8021EF68
void  SpawnRecord_Init(s32* rec);                                // 0x800D6B0C (resets a spawn record)
void  SpawnTableUpsert(s32* rec, f32 amount);                    // 0x800D70EC (registers a spawn record)
s32   ObjDbPickFreeNodeInGroup(void* db, s32 id);                        // 0x800D4730

extern u8 gGame[];                         // 0x803B53A0
extern u8 gWorldState[];                   // 0x803E6D00
extern u8 lbl_803C4298[];                  // 0x803C4298 (+4 camera object, +8 camera target data)
extern u8 lbl_805FB0E1;
extern s32* lbl_805FB0F4;
extern u32 lbl_805FB0F0;
extern void* lbl_805FB0DC;
extern u8 lbl_805FB0E0;
extern s32 lbl_805FB0E8;
extern s32 lbl_805FB0F8;
extern f32 lbl_805FE510;                   // 0.0f
extern f32 lbl_805FEB0C;                   // 0.0f
extern f32 lbl_805FEB80;                   // 0.8f
extern f32 lbl_805FEB48;                   // 2.0f
extern const char lbl_80381868[];          // 0x80381868 (string block)
extern f32 lbl_805FF8A0;                   // 0x805FF8A0 (0.0f)
extern f32 lbl_805FF8A4;                   // 0x805FF8A4 (1.0f)
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void* EventPost(s32 id, void* sender);                      // 0x801F3918 (returns payload)
s32   WorldGetPhase(void* world);                           // 0x800D83A8
BOOL  ZoneIsLoaded(void* world, s32 zone);                  // 0x8012F408
void  Session_8018DEF4(void* sets);                              // 0x8018DEF4
void fn_800D816C(u8* arg0, s32 arg1);                        // 0x800D816C
void  SessionResetUnk204(u8* s);                            // 0x80013684
void  fn_8020A474(s32 handle);                              // 0x8020A474
BOOL  PathIsAtJunction(PathFollower* p);                    // 0x800D5924
void  PathSetNodeLoopEffect(u8* arg0, s32 arg1);
void  fn_80016FD0(Character* c, int animate);
void* ScreenSetFindWidget(void* set, u32 hash);             // 0x80198E34
void  ScreenSetsFlush(void* sets);
u8*   fn_800C79C0(u8* a);                                    // 0x800C79C0
u8*   fn_800C73EC(u8* h);                                    // 0x800C73EC
s32   fn_801B5510(u8* a, u8* b, s32 c, f32* v, s32 d);      // 0x801B5510
void  LabBooks_802188A8(u8* lab, u8* entry);                      // 0x802188A8 (stores r4 at lab+0x48)
u8*   ObjDbLookup(void* db, s32 id);
u8*   ObjRefDtor(u8* ref, s32 flags);
Vec3* PathGetPosition(PathFollower* p);
void  CharacterBindNearestNode(u8* arg0);                                // 0x80053418
void* CharacterSetRandomMonster(u8*, s32, s32);                           // 0x8004D7E0
s32   PartGetCurrentHealth(const PartInstance* p);          // 0x8021EF68
void  SpawnRecord_Init(s32* rec);                                // 0x800D6B0C (resets a spawn record)
void  SpawnTableUpsert(s32* rec, f32 amount);                    // 0x800D70EC (registers a spawn record)
s32   ObjDbPickFreeNodeInGroup(void* db, s32 id);                        // 0x800D4730
u8*   fn_801D40E0(s32 n);                                   // 0x801D40E0 (alloc)
u8*   SaveGetCurrentMonster(u8* s);
s32   SysSprintf(char* buf, const char* fmt, ...);          // 0x80142EFC
void  fn_8001F6A4(u8* t);                                   // 0x8001F6A4
s32   fn_801138F8(void);                                    // 0x801138F8
void  fn_8013E454(u8* mon);                                  // 0x8013E454
u8    PartGetTier(const PartInstance* p);
s8    PartGetQuality(const PartInstance* p);

extern u8 gGame[];                         // 0x803B53A0
extern u8 gWorldState[];                   // 0x803E6D00
extern u8 lbl_803C4298[];                  // 0x803C4298 (+4 camera object, +8 camera target data)
extern u8 lbl_805FB0E1;
extern s32* lbl_805FB0F4;
extern u32 lbl_805FB0F0;
extern void* lbl_805FB0DC;
extern u8 lbl_805FB0E0;
extern s32 lbl_805FB0E8;
extern s32 lbl_805FB0F8;
extern f32 lbl_805FE510;                   // 0.0f
extern f32 lbl_805FEB0C;                   // 0.0f
extern f32 lbl_805FEB80;                   // 0.8f
extern f32 lbl_805FEB48;                   // 2.0f
extern u8* lbl_805FAF80;
extern s32 lbl_805FAF84;
extern u8* lbl_805FBBE0;                   // save block pointer
extern s32 lbl_805F90A0;
extern char lbl_803F2210[];
extern const char lbl_805F828C[];          // "%d/%d"
extern f32 lbl_805FB3F0;
extern f32 lbl_805FB3F4;
extern f32 lbl_805FB3F8;
extern f32 lbl_805FB3FC;
void  ScopedLockCtor(ScopedLock* l);
void  ScopedLockDtor(ScopedLock* l, s32 flags);
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0
extern u8 lbl_8047C760[];
extern f32 lbl_805FD598;                   // 0.0f
extern f32 lbl_805FD5A0;                   // 0.0001f
extern f32 lbl_805FD5A4;                   // -0.0001f
extern f32 lbl_805FD5A8;                   // 1.0f
void  Entity_801B55F4(u8* obj, u8* out, s32 idx);               // 0x801B55F4
void  fn_800E9E54(f32* out, u8* ent, u8* loc, u32 hash);    // 0x800E9E54
s32   Spawn_80065200(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200
void* SpawnHelper(void* owner, s32 arg);                    // 0x8000C478
u32   RandomU32(void);                                      // 0x80143460
extern f32 lbl_805FEB04;                   // 1.0f
extern f32 lbl_805FEB1C;                   // 2^-32
extern f32 lbl_805FEB38;                   // 0.7853982f (pi/4)
s32   fn_801ED368(u8* ref);                                 // 0x801ED368
u32   fn_801ED2FC(u8* ref);                                 // 0x801ED2FC
s32   fn_801ED538(u8* ref);                                 // 0x801ED538
void* fn_801B7198(void* anim, s32 a);                       // 0x801B7198
void  fn_801ED788(f32* out, u8* a1);                        // 0x801ED788
s32   fn_8012EE30(u8* world, f32* pos);                     // 0x8012EE30
void  Spawn_801B1778(void* p, s32 a);                          // 0x801B1778
void  fn_801E8D74(void* out, void* list, void* owner, void* anim);   // 0x801E8D74
u8* fn_801C3EA4(u8* table, s32 key);                            // 0x801C3EA4
s32   Spawn_801C5C60(s32 a);                                   // 0x801C5C60
s32   fn_800D59D4(u8* a3);                                  // 0x800D59D4
void* CharacterSetPresetMonster(u8*, s32, s32);                           // 0x8004D968
s32  fn_800ED944(u8* p, void* owner, f32 dt);                       // 0x800ED944 (lightning callback)
u32   StringHash(const char* s);
extern u8 lbl_8047C7AC[];
extern s32 lbl_805FB1D8[];
extern s32 lbl_805FB1E0[];
extern s32 lbl_805FB6B8;
extern u32 lbl_805FB1EC;
extern u8 lbl_805FB1F0;
extern const char lbl_8036045C[];
s32 fn_801F1EB0(u8* arg0, f32 dt);                                 // 0x801F1EB0
s32   fn_800FB444(void);                                    // 0x800FB444
s32   fn_800FB45C(void);                                    // 0x800FB45C
void fn_80206F14(u8* p, const char* title, const char* subtitle);   // 0x80206F14
u32   fn_80143974(s32 seed, void* data, u32 len);           // 0x80143974 (checksum)
void* MemAllocSmall(u32 size);                              // 0x801D41CC
void  MemFreeSmall(void* p);                                // 0x801D4340
char* fn_80338BC0(char* s, const char* sub);                // 0x80338BC0 (MSL strstr)
void  RendBeginFrame(void);                                 // 0x8014F0A0
void  RendEndFrame(void);                                   // 0x801508AC
void  RendClear(int flags, int a, int b, f32 depth);        // 0x801534F0
void  fn_80150148(void);
void  fn_801FC0A0(void);
void  fn_801FC1EC(void);
void  fn_80188ED4(s32 a);                                   // 0x80188ED4
void  fn_80188E5C(u8* p);                                   // 0x80188E5C
void  fn_80188EDC(const char* text, s32* w, s32* h);        // 0x80188EDC (text size)
void  Session_80188F00(const char* fmt, ...);                    // 0x80188F00
extern u8 lbl_80556E80[];
extern u8 lbl_80348F38[];                  // dispatch table
extern u8 lbl_80412BE0[];                  // screen size record
extern const char lbl_805F8200[];
extern const char lbl_805F8FD4[];
extern const char lbl_805F96C0[];          // default system message
extern const char lbl_805F96C8[];          // line separator
extern const char lbl_805F96CC[];          // line format
extern f32 lbl_80600078;
extern s32 lbl_805FB51C;
extern s32 lbl_805FB63C;
extern s32 lbl_805FB630;
extern s32 lbl_805FB628;
extern s32 lbl_805FB62C;
extern s32 lbl_805FBA30;
// @@DECLS@@
}
extern "C++" {
extern "C" void fn_80142970(void);                                    // 0x80142970 (runs registered per-frame callbacks)
u8*   fn_801B55A8(u8* ent);                                  // 0x801B55A8 (locator count, returned as an integer value)
f32   ComputeLobSpeed(const Vec3* from, const Vec3* to, f32 angle, f32 gravity);   // 0x80019FB0
}
struct StringTable;
extern "C++" StringTable* gStringTable;      // 0x805FB910
extern "C++" void* gScreenSets;            // 0x805FB654
extern "C++" void* gEventMgr;              // 0x805FB6C8
extern "C++" void* gObjDb;
extern "C++" s32   gZoneResourceSize;      // 0x805FB94C
extern "C++" void* gLab;                   // 0x805FBBC8

typedef void (*ElemVecFn)(void* el, s32 code, const f32* v);
typedef void (*ElemFloatFn)(void* el, f32 v);

// Element lookup in the current screen set, logging with the strings at lbl_80381868.
static u8* FindElement48(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        fn_8018D370(lbl_80381868 + 0x40);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UI_8018D2B8(lbl_80381868 + 0x238, FormatHashString(hash));
        return NULL;
    }
    return el;
}

// Returns the grid element for hash, or NULL (logs) if it is not a grid (type 4).
static u8* FindGrid48(u32 hash) {
    u8* el = FindElement48(hash);
    if (el == NULL) return NULL;
    if (*(s32*)(el + 0x60) != 4) {
        fn_8018D370(lbl_80381868 + 0x558, FormatHashString(hash));
        return NULL;
    }
    return el;
}

// Resolves the child locator selected by spec (u16 flags at +0: bit 0 = bone index in byte +2,
// bit 1 = locator-table index in byte +2) into out (0x30 bytes; position at +0x24). False if
// the index is out of range / unset.
static BOOL GetChildLocator48(u8* ent, u8* spec, u8* out) {
    u16 flags = *(u16*)spec;
    s32 idx = (flags & 1) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(ent)) {
            Entity_801B55F4(ent, out, idx);
            return 1;
        }
        return 0;
    }
    idx = (flags & 2) ? (s32)*(u8*)(spec + 2) : -1;
    if (idx != -1) {
        u8* r = *(u8**)(ent + 0x98) + idx * 0xC8;
        for (s32 i = 0; i < 12; i++) *(f32*)(out + i * 4) = *(f32*)(r + 0x38 + i * 4);
        return 1;
    }
    return 0;
}

// Hash of the lightning effect name, computed once and cached in lbl_805FB1EC.
static u32 LightningHash48(void) {
    if ((s8)lbl_805FB1F0 == 0) {
        lbl_805FB1EC = StringHash(lbl_8036045C);
        lbl_805FB1F0 = 1;
    }
    return lbl_805FB1EC;
}

// @@HELPERS@@
// Hides the conversation widget (hash 0xE7667FBE) in the HUD screen set via its vtable slot 0x2C.
static void ConversationHideWidget48(void) {
    u8* set = *(u8**)((u8*)gScreenSets + 0x88);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
        if (w != NULL) {
            (*(void (**)(void*, s32))(*(u8**)(w + 0x138) + 0x2c))(w, 2);
        }
    }
}

extern "C" {















// 0x8001EE48
// Creates the troublescope state (0x3C bytes) once: current monster, its index in the save's
// monster list (-1 if absent), the monster count and the "%d/%d" counter text.
void Troublescope_Init(void) {
    if (lbl_805FAF80 != NULL) return;
    u8* t = (u8*)fn_801D40E0(0x3C);
    if (t != NULL) *(s32*)(t + 0x4) = 0;
    lbl_805FAF80 = t;
    *(s32*)(t + 0x8) = 0;
    *(s32*)(lbl_805FAF80 + 0xC) = 0;
    *(s32*)(lbl_805FAF80 + 0x1C) = 0;
    *(s32*)(lbl_805FAF80 + 0x20) = 0;
    u8* cur = SaveGetCurrentMonster(lbl_805FBBE0);
    *(u8**)(lbl_805FAF80 + 0x4) = cur;
    u8* st = lbl_805FAF80;
    s32 count = *(s32*)(lbl_805FBBE0 + 0x10E8);
    s32 found = -1;
    cur = *(u8**)(st + 0x4);
    for (s32 i = 0; i < count; i++) {
        if (*(u8**)(lbl_805FBBE0 + 0xA30 + i * 4) == cur) { found = i; break; }
    }
    *(s32*)(st + 0x10) = found;
    *(s32*)(lbl_805FAF80 + 0x14) = *(s32*)(lbl_805FAF80 + 0x10);
    lbl_805FAF84 = 0;
    *(s32*)(lbl_805FAF80 + 0x18) = *(s32*)(lbl_805FBBE0 + 0x10E8);
    u8* s = lbl_805FAF80;
    SysSprintf((char*)(s + 0x34), lbl_805F828C, *(s32*)(s + 0x10) + 1, *(s32*)(s + 0x18));
    fn_8001F6A4(lbl_805FAF80);
}

















// @@APPEND@@
}  // extern "C"
