// Missing functions batch 18: operating table (lightning manager) setup/teardown, entity part and
// pooled entity callbacks, lab book teardown, rematch queries, debug stats overlay, defect textures.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
#include "game/script_callbacks.h"

void   ScopedLockCtor(ScopedLock* l);                                // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                     // 0x801F53B0

int    SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EFC

s32    WorldGetPhase(void* world);                                   // 0x800D83A8

void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0
void   PartDestroy(PartInstance* p, s32 del);                        // 0x8021D374
void   operator_delete(void* p);                                     // 0x801D426C

void   LimbRelease(u8* p);                                           // 0x8003DCE0
void   CharacterSetLimb(u8* p, s32 idx, void* elem);                      // 0x8004C718

void   CharacterClearPendingLimbAnims(u8* p);                                           // 0x8004D39C

u8*   Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                           // 0x8005CA88

void   fn_800D83B8(u8* a3, s32 a4);                                  // 0x800D83B8
void*  TextureLoadShared(const char* name);                                // 0x80109330 (texture lookup by name)

void   FighterSlot_Delete(u8* p, s32 del);                                  // 0x8020E864
void   OwnedMonster_Delete(u8* p, s32 del);                                  // 0x8020EB44

extern u8   gGame[];                       // 0x803B53A0
extern u8   gWorldState[];                 // 0x803E6D00 (first word: pointer to the world block)
extern s32  gCombatPartZoneLoaded[];                // 0x803C4E28 (combat part zone-loaded flags)

extern const char gDefectTexturePathPieces[];          // 0x8036CF70 (defect texture path pieces)

extern const char gStrNotFound[];          // 0x80354800 ("Not found")
extern const char gStrNotFoundUpper[];          // 0x8035480C ("NOT FOUND")
extern const char gEmptyString[];          // 0x805F8200 (empty string)
extern u8   lbl_80359ED8[];                // 0x80359ED8 (vtable)
extern const char lbl_80359ECC[];          // 0x80359ECC ("projectile")

extern u8*  lbl_805FAF78;                  // 0x805FAF78 (operating table / lightning manager)

extern s32  lbl_805FB034;                  // 0x805FB034
extern s32  lbl_805FB038;                  // 0x805FB038 (number of combat part zones)

extern const char* gDefectText;           // 0x805FB258 (last defect text)

}

struct StringTable;
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" void* gStringTable2;         // 0x805FB90C

typedef void (*VFnA)(void* self, s32 a);

extern "C" {

// 0x80068EE8
// Script callback (type 0x7): constructs a projectile entity (base ctor, vtable lbl_80359ED8, child
// flags |= 0x80 and state 7), sets bits 3 of +0xB8 and names it "projectile". Always returns true.
u32 /*0x06*/ CreateProjectileEntityCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8* obj = (u8*)(uintptr_t)a0;
    if (obj != NULL) {
        Entity_Dynamic_Construct(obj, 7, NULL, 0);
        u8* child = *(u8**)(obj + 0x4);
        *(void**)obj = lbl_80359ED8;
        if (child != NULL) {
            *(u32*)(child + 0x1C) |= 0x80;
            *(u8*)(*(u8**)(obj + 0x4) + 0x34) = 7;
        }
    }
    *(u32*)(obj + 0xB8) |= 3;
    strcpy((char*)(obj + 0x108), lbl_80359ECC);
    return 1;
}

// 0x8001B898
// Script callback: tears down the operating table manager: clears the zone-loaded flags, leaves the
// phase-7 world state, releases the five slot records and finally deletes the manager.
void DeInitializeOperatingTable(void) {
    if (lbl_805FAF78 != NULL) {
        for (s32 i = 0; i < 10; i++) gCombatPartZoneLoaded[i] = 0;
        lbl_805FB038 = 0;
        lbl_805FB034 = 0;
        if (WorldGetPhase(gGame + 0xD5F0) == 7) {
            fn_800D83B8(gGame + 0xD5F0, *(s32*)(*(u8**)gWorldState + 0x1E0));
        }
        if (*(u8**)lbl_805FAF78 != NULL) {
            CharacterClearPendingLimbAnims(*(u8**)lbl_805FAF78);
        }
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)lbl_805FAF78;
            u8* rec = *(u8**)(obj + 0xC50 + i * 4);
            if (rec != NULL) {
                CharacterSetLimb(obj, i, NULL);
                LimbRelease(rec);
            }
        }
        *(s32*)(lbl_805FAF78 + 0xAE4) = 0;
        if (*(u8**)lbl_805FAF78 != NULL) {
            *(u8**)lbl_805FAF78 = NULL;
        }
        u8* mgr = lbl_805FAF78;
        if (mgr != NULL) {
            u8* obj = *(u8**)mgr;
            if (obj != NULL) {
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFnA*)(*(u8**)obj + 0x18))(obj, 0);
                ScopedLockDtor(&lock, -1);
                u8* slot = mgr;
                for (s32 i = 0; i < 5; i++) {
                    u8* rec = *(u8**)(slot + 0x1A4);
                    if (rec != NULL) {
                        FighterSlot_Delete(rec, 1);
                        *(s32*)(slot + 0x1A4) = 0;
                    }
                    slot += 0x1A4;
                }
            }
            OwnedMonster_Delete(mgr + 0x940, -1);
            __destroy_arr(mgr + 0x83C, (void (*)(void*, s32))PartDestroy, 0x30, 5);
            operator_delete(mgr);
        }
        lbl_805FAF78 = NULL;
    }
}

// 0x80116A20
// Looks up the texture of defect `arg0`: builds "<prefix><formatted defect record>" and finds it by
// name (falling back to "<prefix><default suffix>"), and stores the defect's display text (string
// table lookup of its name hash) in gDefectText.
void* DefectGetTexture(s32 arg0) {
    char sp128[0x100];
    char sp28[0x100];

    u8* e = *(u8**)(gGameDb->data + 0x31E8) + (arg0 << 5);
    u32 hash = *(u32*)(e + 0x8);
    SysSprintf(sp128, gDefectTexturePathPieces + 0x58, (s32)*(s8*)(e + 0x1C), *(s32*)(e + 0x14), *(s32*)(e + 0x10),
               *(s32*)(e + 0xC), *(s32*)(e + 0x8), *(s32*)(e + 0x4));
    strcpy(sp28, gDefectTexturePathPieces + 0x48);
    strcat(sp28, sp128);
    void* tex = TextureLoadShared(sp28);
    s32 id = TextIdFromHash(hash);
    const char* str;
    if (id == -1) {
        str = gStrNotFound;
    } else if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        u32 i = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && i < *(u32*)((u8*)gStringTable2 + 0xC)) str = arr[i];
        else str = gEmptyString;
    } else {
        const char** arr = *(const char***)((u8*)gStringTable + 0x0);
        if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) {
            str = arr[id];
        } else {
            str = gEmptyString;
            if (id == -1) str = gStrNotFoundUpper;
        }
    }
    gDefectText = str;
    if (tex == NULL) {
        strcpy(sp28, gDefectTexturePathPieces + 0x48);
        strcat(sp28, gDefectTexturePathPieces + 0x68);
        tex = TextureLoadShared(sp28);
    }
    return tex;
}

}  // extern "C"
