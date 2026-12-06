// Functions of src/game/draft_miss60.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Mixed functions: id-name record reset, quaternion axis, widget child lists, robot answer
// reveal, and assorted 0x8007xxxx - 0x8011xxxx helpers (draft_miss60).
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C++" void*        gScreenSets;     // 0x805FB654
extern "C++" StringTable* gStringTable;    // 0x805FB910

static const u32 kHashEnhancement = 0xDCAEC94Cu;  // "Enhancement"
static const u32 kHashDefect      = 0xCA64FF01u;  // "defect"
static const u32 kHashInstalled   = 0x1C6314F7u;  // "installed"
static const u32 kHashProjection  = 0x8B9BD519u;  // "Projection"

// C++ linkage, as in small_8015.cpp.
void   fn_8015A2E8(u8* p, u32 unused4, u32 flush);                     // 0x8015A2E8

extern "C" {
void*  IdPoolNext(void* pool);                                         // 0x801E6EB0
void*  MemAllocDefault(u32 size);                                      // 0x801D4650
s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);         // 0x80209E70
s32    RaySceneTest(void* ray);                                        // 0x80070458
BOOL   SavePartTierOwned(u8* s, u32 part, s32 tier);
void   ScopedLockCtor(ScopedLock* l);                                  // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                       // 0x801F53B0
void*  ScreenSetFindElement(void* set, u32 hash);                      // 0x80198F18
void*  ScreenSetFindWidget(void* set, u32 hash);                       // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                  // 0x8018D1E4
void   SirFinishLoad(void* loader, void** handle);                     // 0x801E6C44
void*  SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138
int    SysSprintf(char* buf, const char* fmt, ...);

s32    TextIdFromHash(u32 hash);                                       // 0x80120D34
void   TextureRelease(void* tex);                                      // 0x80184028
u32    RandomU32(void);
void   UIElement_PlayUIAnim(u32 element, u32 anim);
void   UIImage_SetTexture(u32 a0, BOOL a1);                            // 0x80191B68
void   UIScreen_PopScreen(u32 hash);
void   UIScreen_Push(u32 hash);
s32    WorldGetPhase(void* world);                                     // 0x800D83A8
BOOL   ZoneIsLoaded(void* world, s32 zone);                            // 0x8012F408

BOOL   EntityRefreshLinks(void* entity);                               // 0x8012CDFC
void   SpawnEntity(void* a0);

void*  CharacterFind(s32 id);                                          // 0x800E876C

BOOL   fn_8004D170(void* chr);
void   CharacterSetMonster(u8* c, u8* monster);
void*  CharacterBuildFighter(void* c, s32 a, s32 b);
void   fn_8007A42C(u8* obj, f32* outA, f32* outB);                     // 0x8007A42C
s32    fn_8007C5D8(u8* obj);                                           // 0x8007C5D8
f32    fn_800C7408(u8* obj, f32* pos);                                 // 0x800C7408
void   fn_800C719C(u8* entry);                                         // 0x800C719C
void   SpawnTableDropCoffin(u8* tbl, s32 idx);                                  // 0x800D76FC
void   SpawnTableSpawnMonster(u8* tbl, s32 idx);                                  // 0x800D795C
s32    fn_800DE780(u8* self, void* a, f32* pa, f32* pb, f32* out, f32 dt, f32 fa, f32 fb);  // 0x800DE780
void   fn_800E6684(u8* self);                                          // 0x800E6684
void   fn_800E6CD0(u8* self);                                          // 0x800E6CD0
s32    LabBooks_80109A0C(s32 id);                                            // 0x80109A0C
void   LabBooks_80116E54(u8* p, s32 a, s32 b);
void   LabBooks_80116EF0(u8* p, s32 a);
void   LabBooks_8011813C(u8* p);
void   LabBooks_8011A04C(void);
s32    Spawn_8012E420(u8* world, u8* obj, s32 a, s32 b);                  // 0x8012E420
u8*    fn_8015A210(u8* p, s32 a, s32* out, s32 b);                     // 0x8015A210
void   fn_8016964C(u8* mgr, u8* tex);                                  // 0x8016964C
u8*    LabBooks_8016A08C(const char* name);                                  // 0x8016A08C
s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2);                       // 0x8016B5E0
u8*    fn_8016B724(u8* obj, s32 a, const char* name);                  // 0x8016B724
void   UIElement_CreateBaseRefused(u8* parent, u8* w);                                 // 0x8019BE68
u8*    GameFlow_80198E20(u8* set);                                           // 0x80198E20
BOOL   ScreenSet_HasScreen(void* set, void* w);                                // 0x80198C34
ScriptValue LabBooks_801A1208(u8* el);                                       // 0x801A1208
s32    fn_801A3010(void* obj, void* data);
void   Entity_801B4EA4(u8* obj, s32 flag);                                 // 0x801B4EA4
s32    fn_801D0C04(u8* obj, f64 dt);                                   // 0x801D0C04
void*  fn_801D40E0(s32 n);                                             // 0x801D40E0
u8*    fn_801DB2E4(u8* p, u32 key);                                    // 0x801DB2E4
void*  fn_801DB194(u8* tmpl);                                          // 0x801DB194
s32    LabBooks_801E6BD0(void* pool, u32* key);                              // 0x801E6BD0
u32    fn_801EC880(u8* p, u32 hash);                                   // 0x801EC880
void   fn_801EC8C4(u8* p, u32 a, u32 b);                               // 0x801EC8C4
void*  Spawn_80209814(void* v);                                           // 0x80209814
void   LabBooks_80218588(u8* lab, s32 id);
void   SetObj_54_802186D0(u8* lab, s32 id);
u8     LabBooks_8021EE94(u8* p);
void   SaveRemoveNotice(u8* p, u32 id);
}

extern u8           gGame[];
extern u8           gIdPool[];                // 0x8048A8F0
extern void*        gLab;                     // 0x805FBBC8
extern StringTable* gStringTable2;            // 0x805FB90C
extern u8           gWorldState[];            // 0x803E6D00
extern f32          lbl_803473A0[];
extern f32          lbl_803473B0[];
extern f32          lbl_803473C0[];
extern const char   lbl_80354800[];           // "Not found"
extern const char   lbl_8035480C[];           // "NOT FOUND"
extern const char   lbl_8036C8DC[];           // 0x8036C8DC (name for the ".sir" format)

extern s32          lbl_803C4E28[];
extern u8*          lbl_803C6A70[3];
extern u8           lbl_803C75C8[];           // 0x803C75C8 (0x7D0 records of 0x40 bytes)
extern char         lbl_803C7130[];           // 0x803C7130 (asset name buffer)
extern u8           lbl_803E6B28[];
extern u8           lbl_803E6B34[];
extern const char   lbl_805F8200[];           // empty string
extern const char   lbl_805F8EB8[];           // ".sir" file name format
extern const char   lbl_805F8EDC[];           // id-name buffer format
extern s32          lbl_805FB034;
extern s32          lbl_805FB038;
extern u8*          lbl_805FB220;             // texture load buffer
extern u8           lbl_805FB228;
extern s32          lbl_805FB22C;
extern s32          lbl_805FB234;
extern u8*          lbl_805FB298;
extern u8*          lbl_805FB29C;
extern u8*          lbl_805FB2A0;
extern u8*          lbl_805FB5A8;             // texture manager
extern void*        lbl_805FBBAC;             // voice SFX handle
extern u8*          lbl_805FBBE0;             // save block pointer

// Creates the voice SFX handle lbl_805FBBAC once (see small_801Dc.cpp).
static void EnsureVoiceSfxHandle(void) {
    if (lbl_805FBBAC == NULL) {
        void* v = fn_801D40E0(1);
        if (v != NULL) v = Spawn_80209814(v);
        lbl_805FBBAC = v;
    }
}

extern "C" {







// Returns the entry (0x14 bytes each, state word at +0x10 in {2,3,5}) closest to pos according to
// fn_800C7408, or NULL when no entry is in an active state.
static u8* NearestActiveEntry(u8* entries, s32 count, f32* pos) {
    u8* best = NULL;
    f32 bestDist = 0.0f;
    u8* e = entries;
    for (s32 i = 0; i < count; i++, e += 0x14) {
        s32 st = *(s32*)(e + 0x10);
        if (st == 2 || st == 3 || st == 5) {
            f32 p[3];
            p[0] = pos[0];
            p[1] = pos[1];
            p[2] = pos[2];
            if (best == NULL) {
                best = e;
                bestDist = fn_800C7408(e, p);
            } else {
                f32 d = fn_800C7408(e, p);
                if (d < bestDist) {
                    best = e;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}



// Ring-buffer slot check used by fn_800C7C98: is `idx` inside the occupied span [S+8, S+0xC]
// (wrapping at the capacity S+0x10)?
static BOOL RingIndexValid(u8* s, s32 idx) {
    s32 cap = *(s32*)(s + 0x10);
    if (idx < 0 || !(idx < cap)) return FALSE;
    s32 lo = *(s32*)(s + 0x8);
    s32 hi = *(s32*)(s + 0xC);
    s32 x = idx;
    if (hi < lo) {
        if (idx <= hi) x = idx + cap;
        hi += cap;
    }
    return lo <= x && x <= hi;
}






// Clears an id-name record: fresh pool marker, zeroed fields, name buffer reset.
static void ResetIdRecord(u8* rec) {
    *(void**)rec = IdPoolNext(gIdPool);
    *(s32*)(rec + 0x4) = 0;
    *(s32*)(rec + 0x38) = 0;
    SysSprintf((char*)(rec + 8), lbl_805F8EDC);
    *(s32*)(rec + 0x3C) = 0;
}

// Moves the current id-record index forward, wrapping 0x7D0 back to 1.
static void AdvanceIdRecord(void) {
    u32 next = (u32)lbl_805FB22C + 1;
    lbl_805FB22C = (s32)next;
    if (next >= 0x7D0u) lbl_805FB22C = 1;
}




// Entry `idx` (0x1C bytes) of the ring buffer at self+0xAF8, or NULL when the index is not in
// the occupied span.
static u8* RingEntry(u8* self, s32 idx) {
    if (!RingIndexValid(self + 0xAF8, idx)) return NULL;
    return *(u8**)(self + 0xB0C) + idx * 0x1C;
}



// Entry following `e` in the ring buffer at self+0xAF8, or NULL after the newest entry.
static u8* RingNext(u8* self, u8* e) {
    u8* data = *(u8**)(self + 0xB0C);
    s32 idx = (s32)((e - data) / 0x1C);
    if (idx == *(s32*)(self + 0xB04)) return NULL;
    s32 next = (idx + 1) % *(s32*)(self + 0xB08);
    return RingIndexValid(self + 0xAF8, next) ? data + next * 0x1C : NULL;
}





// 0x80118C54
// Checks the save block's 0x69 owned-item slots (0xC bytes each at lbl_805FBBE0+0xBE8: kind at
// +0, index at +4, flag byte at +8) against database entry `idx` of the 0xC-byte table at
// data+0x3E60. mode 1: true if an owned kind-1 slot's row (data+0x5328, 0x18 bytes) has the
// entry's key (+8) at +0xC. mode 0: collects the 0x24-byte rows of table data+0x6C18 whose +0xC
// is idx and true if an owned kind-0 slot's row (data+0x4F00, 0x10 bytes) starts with one of
// their +0x10 values. The first argument is unused.
s32 IngredientsBook_HasValidIngredient(u8* unused, s32 idx, s32 mode) {
    (void)unused;
    u8* data = gGameDb->data;
    u8* entry = *(u8**)(data + 0x3E60) + idx * 0xC;
    s32 key = *(s32*)(entry + 8);
    if (mode == 1) {
        u8* slot = lbl_805FBBE0 + 0xBE8;
        for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
            if (*(u8*)(slot + 8) != 0 && *(s32*)slot == 1) {
                u8* row = *(u8**)(data + 0x5328) + *(s32*)(slot + 4) * 0x18;
                if (*(s32*)(row + 0xC) == key) return 1;
            }
        }
        return 0;
    }
    if (mode != 0) return 0;
    s32 keys[0x9C];
    s32 count = 0;
    for (s32 i = 0; i < 0x9C; i++) {
        u8* row = *(u8**)(data + 0x6C18) + i * 0x24;
        keys[count] = *(s32*)(row + 0x10);
        if (idx == *(s32*)(row + 0xC)) count++;
    }
    u8* slot = lbl_805FBBE0 + 0xBE8;
    for (s32 i = 0; i < 0x69; i++, slot += 0xC) {
        if (*(u8*)(slot + 8) != 0 && *(s32*)slot == 0) {
            u8* row = *(u8**)(data + 0x4F00) + *(s32*)(slot + 4) * 0x10;
            s32 v = *(s32*)row;
            for (s32 j = 0; j < count; j++) {
                if (v == keys[j]) return 1;
            }
        }
    }
    return 0;
}


// 0x801198A0
// Part `part` at tier `tier` was acquired: finds the first save slot (0x69 of 0xC bytes at
// lbl_805FBBE0+0xBE8) of kind 0 whose index equals the part row's key (+0x10 of the 0x24-byte
// row at data+0x6C18), marks it in lbl_803E6B28 (+4) when its flag byte is set and notifies the
// lab. If that part tier is then owned, finds the matching row (same tier byte, +0xC, +8 vs the
// part's +8/+0x14) among the first 0x3C rows at data+0x5328 and does the same for the kind-1
// slot with that row index in lbl_803E6B34. Finally calls LabBooks_8011A04C.
void IngredientSelection_SetFromRecipe(s32 part, s32 tier) {
    u8* row = *(u8**)(gGameDb->data + 0x6C18) + part * 0x24;
    s32 key = *(s32*)(row + 0x10);
    s32 i = 0;
    while (i < 0x69 && *(s32*)(lbl_803E6B28 + 4) == -1) {
        u8* slot = lbl_805FBBE0 + i * 0xC;
        if (*(s32*)(slot + 0xBEC) == key && *(s32*)(slot + 0xBE8) == 0) {
            if (*(u8*)(slot + 0xBF0) != 0) {
                *(s32*)(lbl_803E6B28 + 4) = i;
                if ((u8*)gLab != NULL) LabBooks_80218588((u8*)gLab, i);
            }
            i = 0x69;
        }
        i++;
    }
    if (*(s32*)(lbl_803E6B28 + 4) != -1 && SavePartTierOwned(lbl_805FBBE0, (u32)part, (u8)tier) != 0) {
        s32 found = 0x3C;
        for (s32 j = 0; j < 0x3C; j++) {
            u8* r = *(u8**)(gGameDb->data + 0x5328) + j * 0x18;
            if (*(s8*)(r + 0x13) == tier && *(s32*)(r + 0xC) == *(s32*)(row + 8) &&
                *(s32*)(r + 0x8) == *(s32*)(row + 0x14)) {
                found = j;
                j = 0x3C;
            }
        }
        i = 0;
        while (i < 0x69 && *(s32*)(lbl_803E6B34 + 4) == -1) {
            u8* slot = lbl_805FBBE0 + i * 0xC;
            if (*(s32*)(slot + 0xBEC) == found && *(s32*)(slot + 0xBE8) == 1) {
                if (*(u8*)(slot + 0xBF0) != 0) {
                    *(s32*)(lbl_803E6B34 + 4) = found;
                    if ((u8*)gLab != NULL) SetObj_54_802186D0((u8*)gLab, found);
                }
                i = 0x69;
            }
            i++;
        }
    }
    LabBooks_8011A04C();
}


// String for a text hash (or the "Not found" marker strings): the high bit of the id selects the
// second string table.
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return lbl_80354800;
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        if (gStringTable2->strings != NULL && ((u32)id & 0x7FFFFFFFu) < gStringTable2->count) {
            return gStringTable2->strings[(u32)id & 0x7FFFFFFFu];
        }
        return lbl_805F8200;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) {
        return gStringTable->strings[id];
    }
    if (id == -1) return lbl_8035480C;
    return lbl_805F8200;
}

// String 0x43F of the main string table, or empty.
static const char* TextOther(void) {
    if (gStringTable->strings != NULL && gStringTable->count > 0x43F) {
        return gStringTable->strings[0x43F];
    }
    return lbl_805F8200;
}



// 0x8011C318
// Caches the three status icon textures (elements "Enhancement", "defect", "installed") and
// fills the list rows (0x60 bytes each, count copied from the save block's +0x10EC) with the
// icon matching each owned part: +0x24 = enhancement icon if the part has an enhancement
// (+8), else defect icon if it has a defect (+4); +0x28 = installed icon when LabBooks_8021EE94
// says the part is installed.
void LabBooks_8011C318(u8* self) {
    void* set = ScreenSetsCurrent(gScreenSets);
    void* el = ScreenSetFindElement(set, kHashEnhancement);
    if (el != NULL) lbl_805FB298 = (u8*)LabBooks_801A1208((u8*)el);
    el = ScreenSetFindElement(set, kHashDefect);
    if (el != NULL) lbl_805FB29C = (u8*)LabBooks_801A1208((u8*)el);
    el = ScreenSetFindElement(set, kHashInstalled);
    if (el != NULL) lbl_805FB2A0 = (u8*)LabBooks_801A1208((u8*)el);
    *(s32*)(self + 0x25A4) = *(s32*)(lbl_805FBBE0 + 0x10EC);
    u8* row = self;
    for (s32 i = 0; i < *(s32*)(self + 0x25A4); i++, row += 0x60) {
        u8* part = *(u8**)(lbl_805FBBE0 + 0xA58 + i * 4);
        if (*(s32*)(part + 8) != -1) {
            *(u8**)(row + 0x24) = lbl_805FB298;
        } else if (*(s32*)(part + 4) != -1) {
            *(u8**)(row + 0x24) = lbl_805FB29C;
        }
        if (LabBooks_8021EE94(part) != 0) *(u8**)(row + 0x28) = lbl_805FB2A0;
    }
}



}  // extern "C"
