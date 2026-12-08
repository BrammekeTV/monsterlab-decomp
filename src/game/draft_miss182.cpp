// Mixed batch: operating table / lightning manager init, limb fall step, lob shot script callbacks,
// footstep effect, ray query cast, network chunk dispatcher, heap realloc, save play-time badges and
// the Home Button menu loader.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct Locator;
struct StringTable;

typedef u8*  (*GetObjFn)(u8*);                                   // object vtable +0xC / +0xCC / +0x10
typedef u8   (*CastFn)(u8*, u8*, u8*, u8*, s32, s32, s32);       // ray query vtable +0x14

extern "C++" {

}

extern "C" {
void*  CharacterFind(s32 id);                                         // 0x800E876C

void   MtxFromLocatorRotation(f32 out[12], const void* rot);          // 0x80143CA8
void   NoticePosted(u8* p, s32 idx);                                  // 0x8022DF3C

Locator* WorldFindLocator(void* world, u32 hash);                     // 0x8012AA50

void   QuatFromMtx(Quat* out, const f32 m[12]);                       // 0x801456E4
void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3);          // 0x8004D2C8
s32    CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);          // 0x8004D3F8

void   fn_800D83B8(u8* a3, s32 a4);                                   // 0x800D83B8

s32    SaveFindPartsOfDef(u8* p, s32 a);                                     // 0x8011BC40

u8*    OperatingTable_Init(u8* p);                                            // 0x8001B20C (constructor)
u8*    OperatingTable_FindZoneObjects(u8* p);                                            // 0x8001BA70

void*  MemAllocCounted(s32 n);                                            // 0x801D40E0 (alloc)

u8*    FighterSlot_Init(u8* p, u8* a, u8* b);                              // 0x8020E7EC (b is a pointer: the old decl takes s32)

extern u8  gGame[];                      // 0x803B53A0

extern u8  gWorldState[];                // 0x803E6D00 (first word points to the world block)

extern s32 gCombatPartZoneLoaded[];               // 0x803C4E28

extern const char gEmptyString[];        // 0x805F8200 (empty string)

extern u8* lbl_805FAF78;                 // 0x805FAF78 (lightning manager)
extern s32 lbl_805FB034;                 // 0x805FB034
extern s32 lbl_805FB038;                 // 0x805FB038

extern u8* gSaveSystem;                 // 0x805FBBE0 (save block pointer)
}

extern "C++" StringTable* gStringTable;  // 0x805FB910

// Moves the table object onto the locator 0x42BCE9A5 (position and orientation), marks it moved and
// clears its flag byte at +0xC83.
static void PlaceOnTableLocator(u8* t) {
    u8* loc = (u8*)WorldFindLocator(gWorldState, 0x42BCE9A5u);
    if (loc != NULL) {
        u8* d = *(u8**)(*(u8**)t + 4);
        *(f32*)(d + 0x0) = *(f32*)(loc + 0x8);
        *(f32*)(d + 0x4) = *(f32*)(loc + 0xC);
        *(f32*)(d + 0x8) = *(f32*)(loc + 0x10);
        f32 m[12] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f };
        f32 rot[3];
        rot[0] = *(f32*)(loc + 0x14) * 0.63661975f;
        rot[1] = *(f32*)(loc + 0x18) * 0.63661975f;
        rot[2] = *(f32*)(loc + 0x1C) * 0.63661975f;
        MtxFromLocatorRotation(m, rot);
        QuatFromMtx((Quat*)(*(u8**)(*(u8**)t + 4) + 0xC), m);
    }
    u8* d2 = *(u8**)(*(u8**)t + 4);
    *(u32*)(d2 + 0x20) = *(u32*)(d2 + 0x20) | 0x8000;
    *(u8*)(*(u8**)t + 0xC83) = 0;
}

extern "C" {

// 0x8001B310
// Creates the lightning manager (operating table) on first use: allocates and builds it, creates the
// main table object, looks up the five characters at +0xC04.., sets up the five selector records at
// +0x8.. (0x1A4 bytes each) and the table's effect hashes.
void InitializeOperatingTable(void) {
    if (lbl_805FAF78 == NULL) {
        for (s32 i = 0; i < 10; i++) gCombatPartZoneLoaded[i] = 0;
        lbl_805FB038 = 10;
        lbl_805FB034 = 0;
        u8* mem = (u8*)MemAllocCounted(0xC48);
        if (mem != NULL) mem = OperatingTable_Init(mem);
        lbl_805FAF78 = mem;
    }
    u8* t = lbl_805FAF78;
    if (t == NULL) return;

    *(u8**)t = OperatingTable_FindZoneObjects(t);
    u8* st = (u8*)gStringTable;
    u8* base = *(u8**)st;
    if (base != NULL && *(u32*)(st + 0xC) > 0x682u) {
        *(const char**)(t + 0xA90) = *(const char**)(base + 0x1A08);
    } else {
        *(const char**)(t + 0xA90) = gEmptyString;
    }
    if (*(u8**)t != NULL) {
        PlaceOnTableLocator(t);
        CharacterQueueLimbAnim(*(u8**)t, "hanging", 0, 1);
        KillHighlights();
    }

    u8* tt = lbl_805FAF78;
    *(void**)(tt + 0xC04) = CharacterFind((s32)0x5DABD780);
    *(void**)(tt + 0xC08) = CharacterFind(0x07406296);
    *(void**)(tt + 0xC14) = CharacterFind(0x08CA9823);
    s32 sel[5];
    sel[0] = 0x48;
    sel[1] = 0x72;
    sel[2] = 0;   // never read: characters 2 and 3 are not created here
    sel[3] = 0;
    sel[4] = 0x96;
    for (s32 i = 0; i < 5; i++) {
        u8* c = *(u8**)(tt + i * 4 + 0xC04);
        if (c != NULL) {
            *(s32*)(tt + i * 0x30 + 0x83C) = sel[i];
            u8* rec = (u8*)MemAllocCounted(0x40);
            if (rec != NULL) {
                u8* owner = *(u8**)(tt + i * 4 + 0xC04);
                if (owner != NULL) owner += 0x264;
                rec = FighterSlot_Init(rec, tt + i * 0x30 + 0x83C, owner);
            }
            c = *(u8**)(tt + i * 4 + 0xC04);
            *(u8**)(c + 0x268) = rec;
            c = *(u8**)(tt + i * 4 + 0xC04);
            u8* ent = (*(GetObjFn*)(*(u8**)c + 0xCC))(c);
            *(s32*)(ent + 0x4) = i;
        }
    }

    u8* sl = lbl_805FAF78;
    for (s32 j = 0; j < 5; j++) {
        u8* s = sl + j * 0x1A4;
        if ((u32)(j - 2) <= 1u) {
            s32 v = SaveFindPartsOfDef(s + 8, 2);
            *(s32*)(s + 0x1A0) = v;
            *(s32*)(s + 0x1A0) = *(s32*)(s + 0x1A0) + SaveFindPartsOfDef(s + 8 + v * 4, 3);
        } else {
            *(s32*)(s + 0x1A0) = SaveFindPartsOfDef(s + 8, j);
        }
        s32 n = *(s32*)(s + 0x1A0);
        *(s32*)(s + n * 4 + 8) = -1;
        *(s32*)(s + 0x1A0) = n + 1;
        *(s32*)(s + 0x198) = n;
        *(s32*)(s + 0x19C) = n;
    }

    u8* t2 = lbl_805FAF78;
    if (*(u8**)t2 != NULL) {
        PlaceOnTableLocator(t2);
    }
    LightningTowerShowMonster(0);
    if (lbl_805FAF78 != NULL) {
        u8* obj = *(u8**)lbl_805FAF78;
        if (obj != NULL) CharacterPlayLimbAnim(obj, "hanging", 0, 1);
    }
    *(s32*)(lbl_805FAF78 + 0xAE4) = 1;
    fn_800D83B8(gGame + 0xD5F0, 7);
    *(u8*)(lbl_805FAF78 + 0xC18) = 1;
    *(u32*)(lbl_805FAF78 + 0xC1C) = 0xC83D3EE7u;
    *(u32*)(lbl_805FAF78 + 0xC2C) = 0xF5D84CD2u;
    *(u32*)(lbl_805FAF78 + 0xC20) = 0xE8D268F2u;
    *(u32*)(lbl_805FAF78 + 0xC24) = 0xEBB4BC19u;
    *(u32*)(lbl_805FAF78 + 0xC28) = 0x28C540ACu;
    *(u32*)(lbl_805FAF78 + 0xC30) = 0x51A47EE5u;
    *(u32*)(lbl_805FAF78 + 0xC40) = 0xBA4581F0u;
    *(u32*)(lbl_805FAF78 + 0xC34) = 0xBCDA44A1u;
    *(u32*)(lbl_805FAF78 + 0xC38) = 0x9D8A82EFu;
    *(u32*)(lbl_805FAF78 + 0xC3C) = 0x3FB16D4Eu;
}

// 0x801B203C
// Casts the ray query q through the object list of a world: finds the world entry whose hash (+0x8)
// equals `filter`, then runs the query's virtual test (vtable +0x14) against each active object of
// that entry. A hit fills `hit` / `hit2` (hit entity, entry, object). For query types 5 and 6 the
// closest hit (smallest depth at +0x18) is kept and the search continues over all objects.
BOOL RayQueryCast(u8* q, void* world, u32 filter, u8* hit, u8* hit2) {
    u8* w = (u8*)world;
    if (w == NULL) return 0;
    u8* entry = NULL;
    s32 n = *(s32*)(w + 0x10);
    for (s32 i = 0; i < n; i++) {
        u8* e = *(u8**)(*(u8**)(w + 0xC) + i * 4);
        if (e != NULL && filter == *(u32*)(e + 0x8)) {
            entry = *(u8**)(*(u8**)(w + 0xC) + i * 4);
            break;
        }
    }
    if (entry == NULL || *(u8*)(entry + 0x1C) == 0) return 0;
    BOOL result = 0;
    if (q == NULL) return 0;
    if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u) {
        *(f32*)(hit + 0x18) = 10000000.0f;
    }
    u32 count = *(u32*)(entry + 0x28);
    u32 save[27] = { 0 };   // copy of the hit record while the next object is tested
    for (u32 i = 0; i < count; i++) {
        u8* obj;
        if (i >= *(u32*)(entry + 0x28)) obj = NULL;
        else obj = *(u8**)(*(u8**)(entry + 0x24) + i * 4);
        if (obj == NULL || *(u8*)(obj + 0x38) == 0) continue;
        if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u) memcpy(save, hit, 0x6C);
        if ((*(CastFn*)(*(u8**)q + 0x14))(q, hit, obj, hit2, 0, 0, 0) == 0) continue;
        if ((u32)(*(s32*)(q + 0xC) - 5) <= 1u && *(f32*)(hit + 0x18) > *(f32*)&save[6]) {
            memcpy(hit, save, 0x6C);   // not closer than the previous hit: restore it
        }
        result = 1;
        *(s32*)(hit + 0x5C) = *(s32*)(*(u8**)(entry + 0x4) + 0x8);
        *(u8**)(hit + 0x58) = q;
        *(u8**)(hit + 0x60) = *(u8**)(entry + 0x4);
        *(u8**)(hit + 0x64) = entry;
        *(u8**)(hit + 0x68) = obj;
        *(u8**)(hit2 + 0x5C) = NULL;
        *(u8**)(hit2 + 0x58) = obj;
        *(u8**)(hit2 + 0x60) = NULL;
        *(u8**)(hit2 + 0x64) = NULL;
        *(u8**)(hit2 + 0x68) = q;
        s32 type = *(s32*)(q + 0xC);
        if (type != 6 && type != 5) break;
    }
    return result;
}

}  // extern "C"
