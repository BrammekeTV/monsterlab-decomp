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

extern "C++" {

}

extern "C" {
void*  CharacterFind(s32 id);                                         // 0x800E876C

void   MtxFromLocatorRotation(f32 out[12], const void* rot);          // 0x80143CA8
void   NoticePosted(u8* p, s32 idx);                                  // 0x8022DF3C

void*    WorldFindLocator(u8* world, u32 hash);                     // 0x8012AA50

void   QuatFromMtx(Quat* out, const f32 m[12]);                       // 0x801456E4
void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3);          // 0x8004D2C8
BOOL   CharacterPlayLimbAnim(void* c, const char* name, s32 a, s32 b);          // 0x8004D3F8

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

extern u8* gOperatingTable;                 // 0x805FAF78 (lightning manager)
extern s32 gCombatPartZonesRequested;                 // 0x805FB034
extern s32 gCombatPartZonesExpected;                 // 0x805FB038

extern u8* gSaveSystem;                 // 0x805FBBE0 (save block pointer)
}

extern "C++" StringTable* gStringTable;  // 0x805FB910

// Moves the table object onto the locator 0x42BCE9A5 (position and orientation), marks it moved and
// clears its flag byte at +0xC83.
static void PlaceOnTableLocator(u8* t) {
    u8* loc = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0x42BCE9A5u);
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
    if (gOperatingTable == NULL) {
        for (s32 i = 0; i < 10; i++) gCombatPartZoneLoaded[i] = 0;
        gCombatPartZonesExpected = 10;
        gCombatPartZonesRequested = 0;
        u8* mem = (u8*)MemAllocCounted(0xC48);
        if (mem != NULL) mem = OperatingTable_Init(mem);
        gOperatingTable = mem;
    }
    u8* t = gOperatingTable;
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

    u8* tt = gOperatingTable;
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

    u8* sl = gOperatingTable;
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

    u8* t2 = gOperatingTable;
    if (*(u8**)t2 != NULL) {
        PlaceOnTableLocator(t2);
    }
    LightningTowerShowMonster(0);
    if (gOperatingTable != NULL) {
        u8* obj = *(u8**)gOperatingTable;
        if (obj != NULL) (s32)CharacterPlayLimbAnim(obj, "hanging", 0, 1);
    }
    *(s32*)(gOperatingTable + 0xAE4) = 1;
    fn_800D83B8(gGame + 0xD5F0, 7);
    *(u8*)(gOperatingTable + 0xC18) = 1;
    *(u32*)(gOperatingTable + 0xC1C) = 0xC83D3EE7u;
    *(u32*)(gOperatingTable + 0xC2C) = 0xF5D84CD2u;
    *(u32*)(gOperatingTable + 0xC20) = 0xE8D268F2u;
    *(u32*)(gOperatingTable + 0xC24) = 0xEBB4BC19u;
    *(u32*)(gOperatingTable + 0xC28) = 0x28C540ACu;
    *(u32*)(gOperatingTable + 0xC30) = 0x51A47EE5u;
    *(u32*)(gOperatingTable + 0xC40) = 0xBA4581F0u;
    *(u32*)(gOperatingTable + 0xC34) = 0xBCDA44A1u;
    *(u32*)(gOperatingTable + 0xC38) = 0x9D8A82EFu;
    *(u32*)(gOperatingTable + 0xC3C) = 0x3FB16D4Eu;
}

}  // extern "C"
