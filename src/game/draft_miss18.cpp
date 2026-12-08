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

void   BufferFree(void* p);                                          // 0x801D4980
void   MonsterBuildPreset(u8* m, s32 preset);                        // 0x8021E4B0

void   ScopedLockCtor(ScopedLock* l);                                // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                     // 0x801F53B0

int    SysSprintf(char* buf, const char* fmt, ...);                  // 0x80142EFC
void   WaypointParamsInit(void* params, int a);                      // 0x801ED314
s32    WorldGetPhase(void* world);                                   // 0x800D83A8
BOOL   ZoneIsLoaded(void* world, s32 zone);                          // 0x8012F408
void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);  // 0x8032F2E0
void   PartDestroy(PartInstance* p, s32 del);                        // 0x8021D374
void   operator_delete(void* p);                                     // 0x801D426C

void   LimbRelease(u8* p);                                           // 0x8003DCE0
void   CharacterSetLimb(u8* p, s32 idx, void* elem);                      // 0x8004C718
void* CharacterQueueLimbAnim(u8* arg0, const char* arg1, s32 arg2, s32 arg3);         // 0x8004D2C8
void   CharacterClearPendingLimbAnims(u8* p);                                           // 0x8004D39C
void   LT_UpdateSlotPart(u8* mgr, s32 idx, u8* slot);                      // 0x8001D718
void   GameDbRelease(void);                                            // 0x8005230C
u8*   Entity_Dynamic_Construct(u8* p, s32 type, u8* rec, s32 reset);                                           // 0x8005CA88
void*  AiCharacterFindNearestTarget(u8* p);                                            // 0x80060A28
void   fn_800D83B8(u8* a3, s32 a4);                                  // 0x800D83B8
void*  TextureLoadShared(const char* name);                                // 0x80109330 (texture lookup by name)

BOOL   fn_80142358(void);                                            // 0x80142358
u64    TimeStamp_ElapsedMicros(u8* timer);                                       // 0x801425DC
void   fn_8015EB28(u8* a, f32* outA, f32* outB);                     // 0x8015EB28
void   DebugDrawZcullStats(void);                                            // 0x8016D8C4
void   fn_8016DAE8(void);                                            // 0x8016DAE8
void   fn_80188E5C(u8* p);                                           // 0x80188E5C
void   ScreenText_Printf(const char* fmt, ...);                            // 0x80188F00

void   fn_801EE078(void* params, u8* path, s32 a);                   // 0x801EE078
u8*    Fighter_Init(u8* p, s32 a);                                    // 0x8020E530 (a is really an owner pointer)
void   FighterSlot_Delete(u8* p, s32 del);                                  // 0x8020E864
void   OwnedMonster_Delete(u8* p, s32 del);                                  // 0x8020EB44
s32    fn_80333424(const char* s, void* file);                       // 0x80333424 (fputs-like)
void*  MemAllocCounted(s32 n);                                           // 0x801D40E0

extern u8   gGame[];                       // 0x803B53A0
extern u8   gWorldState[];                 // 0x803E6D00 (first word: pointer to the world block)
extern s32  gCombatPartZoneLoaded[];                // 0x803C4E28 (combat part zone-loaded flags)
extern u8   gInput[];                // 0x803F22D8
extern const char gDefectTexturePathPieces[];          // 0x8036CF70 (defect texture path pieces)
extern const char gStrEndTest[];          // 0x80375E18 ("EndTest\n")
extern const char gStrNotFound[];          // 0x80354800 ("Not found")
extern const char gStrNotFoundUpper[];          // 0x8035480C ("NOT FOUND")
extern const char gEmptyString[];          // 0x805F8200 (empty string)
extern u8   lbl_80359ED8[];                // 0x80359ED8 (vtable)
extern const char lbl_80359ECC[];          // 0x80359ECC ("projectile")
extern u8   gFrameStats[];                // 0x80412998 (render stats block)
extern u8*  lbl_805FAF78;                  // 0x805FAF78 (operating table / lightning manager)

extern s32  lbl_805FB034;                  // 0x805FB034
extern s32  lbl_805FB038;                  // 0x805FB038 (number of combat part zones)
extern u8   gLabBooksSections[];                // 0x805FB248 (lab books section table pointer)
extern u8   lbl_805FB24C;                  // 0x805FB24C
extern const char* gDefectText;           // 0x805FB258 (last defect text)
extern s32  gConnectionFlags;                  // 0x805FB418 (connection state flags)
extern s32  gTextureLoadCounter;                  // 0x805FB4B0
extern s32  lbl_805FB4B4;                  // 0x805FB4B4
extern u8   gRendThreadState[];                // 0x805FB594
extern s32  lbl_805FB5C4;                  // 0x805FB5C4
extern s32  lbl_805FB5C8;                  // 0x805FB5C8
extern s32  lbl_805FB5CC;                  // 0x805FB5CC
extern s32  lbl_805FB5D0;                  // 0x805FB5D0
extern s32  gFrameTimeRingIndex;                  // 0x805FB5E0 (frame time ring index)
extern s32  gFrameTimeRingCount;                  // 0x805FB5E4 (ring count)
extern u32  gStatsPrevTimeHi;                  // 0x805FB5E8 (last timestamp, high word)
extern u32  gStatsPrevTimeLo;                  // 0x805FB5EC (last timestamp, low word)
extern u8   gStatsTimer[];                // 0x805FB5F0 (timer object)
extern s32  lbl_805FB628;                  // 0x805FB628
extern s32  lbl_805FB62C;                  // 0x805FB62C
extern s32  lbl_805FB630;                  // 0x805FB630
extern s32  lbl_805FB644;                  // 0x805FB644
}

extern "C++" s32 gZoneResourceSize;        // 0x805FB94C
struct StringTable;
extern "C++" StringTable* gStringTable;    // 0x805FB910
extern "C++" void* gStringTable2;         // 0x805FB90C

typedef void (*VFn)(void* self);
typedef void (*VFnA)(void* self, s32 a);

typedef s32 (*VIntFn)(void* self);

extern "C" {

// 0x8001C968
// Script callback: gives the current fighter object (first word of the manager) an empty monster:
// builds preset 0 at +0x898, allocates its 0x68-byte record and resets the five per-slot counters.
void CreateEmptyMonster(void) {
    u8* mgr = lbl_805FAF78;
    if (mgr != NULL && *(u8**)mgr != NULL) {
        u8* obj = *(u8**)mgr;
        CharacterQueueLimbAnim(obj, "hanging", 0, 1);
        obj = *(u8**)lbl_805FAF78;
        if ((*(s32(**)(void*))(*(u8**)obj + 0xF0))(obj) == 0) {
            obj = *(u8**)lbl_805FAF78;
            if (!(*(s32*)(*(u8**)(obj + 0x4) + 0x1C) & 0x4000)) {
                *(f32*)(obj + 0x9F4) = 6.0f;
            } else {
                *(f32*)(obj + 0x9F4) = 3.5f;
            }
            MonsterBuildPreset(*(u8**)lbl_805FAF78 + 0x898, 0);
            *(u8*)(*(u8**)lbl_805FAF78 + 0xC84) = 1;
            u8* rec = (u8*)MemAllocCounted(0x68);
            if (rec != NULL) {
                u8* owner = *(u8**)lbl_805FAF78;
                if (owner != NULL) owner += 0xC48;
                Fighter_Init(rec, (s32)(intptr_t)owner);  // lint:ok owner pointer passed through an s32 parameter
            }
            *(s32*)(rec + 0x14) = *(s32*)(*(u8**)lbl_805FAF78 + 0x8DC);
            *(u8**)(*(u8**)lbl_805FAF78 + 0xC4C) = rec;
        }
        for (s32 i = 0; i < 5; i++) {
            u8* slot = lbl_805FAF78 + i * 0x1A4;
            *(s32*)(slot + 0x198) = *(s32*)(slot + 0x1A0) - 1;
            LT_UpdateSlotPart(lbl_805FAF78, i, slot);
        }
        *(s32*)(lbl_805FAF78 + 0xBF8) = 0;
        *(s32*)(lbl_805FAF78 + 0xAD8) = -1;
    }
}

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

// 0x8016DAF4
// Per-frame debug overlay: records the frame time in a 32-entry ring (clamped to 0x7FFFFFFF),
// snapshots and clears the render counters, then prints vertex/strip and FPS lines.
void DebugDrawStats(void) {
    char sp210[0x100];
    char sp110[0x100];
    char sp10[0x100];
    f32 spC;
    f32 sp8;

    u64 t = TimeStamp_ElapsedMicros(gStatsTimer);
    u32 lo = (u32)t;
    u32 hi = (u32)(t >> 32);
    u64 prev = ((u64)gStatsPrevTimeHi << 32) | gStatsPrevTimeLo;
    u64 diff = t - prev;
    s32 delta = 0x7FFFFFFF;
    if (diff <= 0x7FFFFFFFu) delta = (s32)diff;
    gStatsPrevTimeLo = lo;
    s32 idx = gFrameTimeRingIndex + 1;
    gStatsPrevTimeHi = hi;
    gFrameTimeRingIndex = idx;
    if (idx >= 0x20) {
        idx = 0;
        gFrameTimeRingIndex = 0;
    }
    *(s32*)(gFrameStats + 0xD8 + idx * 4) = delta;
    if (gFrameTimeRingCount < 0x20) gFrameTimeRingCount += 1;

    u8* src = gFrameStats + 0x50;
    u8* dst = gFrameStats + 0x94;
    for (s32 off = 0; off <= 0x3C; off += 4) {
        if (off != 0x38) *(s32*)(dst + off) = *(s32*)(src + off);
    }
    *(s32*)(dst + 0x38) = gTextureLoadCounter;
    *(s32*)(dst + 0x40) = lbl_805FB4B4;
    gTextureLoadCounter = 0;
    lbl_805FB4B4 = 0;
    memset(src, 0, 0x44);

    sp210[0] = 0;
    if (lbl_805FB5C4 != 0) {
        s32 tristrips = *(s32*)(dst + 0x1C) + *(s32*)(dst + 0x2C);
        s32 verts = *(s32*)(dst + 0x18) + *(s32*)(dst + 0x28);
        f32 avg = 0.0f;
        if (tristrips > 0) {
            avg = ((f32)verts / (f32)tristrips) - 2.0f;
        }
        SysSprintf(sp110, "%d verts, %d tristrips, avg strip=%.2f tris", verts, tristrips, avg);
        strcat(sp210, sp110);
    }
    if (lbl_805FB5CC != 0) {
        fn_8015EB28(gRendThreadState, &spC, &sp8);
        SysSprintf(sp10, "  FPS=%.1f/%d (%.2fmsec)", spC, (s32)(0.5f + sp8), 1000.0f / spC);
        strcat(sp210, sp10);
    }
    if (sp210[0] != 0) {
        s32 v = lbl_805FB644;
        lbl_805FB62C = 0;
        lbl_805FB628 = v;
        lbl_805FB630 = -1;
        ScreenText_Printf("%s", sp210, v);
    }
    if (lbl_805FB5C8 != 0) DebugDrawZcullStats();
    if (lbl_805FB5D0 != 0) fn_8016DAE8();
    fn_80188E5C(NULL);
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

// 0x8010C818
// Script callback (type 0x7): a0 points to an object pointer; runs its virtual slot 0x40, frees the
// buffer and clears the pointer. Returns true.
u32 /*0x06*/ DemolishPooledEntityCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8** slot = (u8**)(uintptr_t)a0;
    u8* obj = *slot;
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x40))(obj);
        BufferFree(obj);
        *slot = NULL;
    }
    return 1;
}

// 0x8010C7C0
// Script callback (type 0x7): a0 points to an object pointer; runs its virtual slot 0x10 and frees
// the buffer (the pointer is left as is). Returns true.
u32 /*0x06*/ DemolishRenderObjectCallback(u32 /*0x08*/ a0, u32 /*0x08*/ a1) {
    u8** slot = (u8**)(uintptr_t)a0;
    u8* obj = *slot;
    if (obj != NULL) {
        (*(VFn*)(*(u8**)obj + 0x10))(obj);
        BufferFree(obj);
    }
    return 1;
}

// 0x8010FE38
// Script callback: destroys the lab book section table: closes the current section's object (when a
// section is selected), releases both section objects, deletes the table and clears its pointer.
void DestroyLabBooks(void) {
    u8* top = *(u8**)gLabBooksSections;
    if (top != NULL) {
        s32 cur = *(s32*)top;
        if (cur != -1) {
            u8* sub = *(u8**)(*(u8**)(top + 4 + cur * 4) + 0x4);
            (*(VFn*)(*(u8**)sub + 0x10))(sub);
        }
        u8* table = *(u8**)gLabBooksSections;
        if (table != NULL) {
            for (s32 i = 0; i < 2; i++) {
                u8* sec = *(u8**)(table + 4 + i * 4);
                if (sec != NULL) {
                    (*(VFnA*)(*(u8**)sec + 0x8))(sec, 1);
                    *(u8**)(table + 4 + i * 4) = NULL;
                }
            }
            operator_delete(table);
        }
        *(u8**)gLabBooksSections = NULL;
    }
    if (lbl_805FB24C != 0) GameDbRelease();
}

// 0x8013FD7C
// Script callback: true when the connection flag 4 is set and fn_80142358 reports true.
ScriptValue DidOpponentAcceptRematch(void) {
    if ((gConnectionFlags & 4) && fn_80142358() != 0) return 1;
    return 0;
}

// 0x8013FD3C
// Script callback: true when the connection flag 2 is set and fn_80142358 reports true.
ScriptValue DidOpponentDeclineRematch(void) {
    if ((gConnectionFlags & 2) && fn_80142358() != 0) return 1;
    return 0;
}

// 0x800F68A8
// Script callback: clears byte +0x54 of every object in every loaded zone's object list.
void DisableAllCameraInfluenceInZone(void) {
    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            for (s32 i = 0; i < *(u8*)(res + 0xAC); i++) {
                u8* obj = *(u8**)(*(u8**)(res + 0xA8) + i * 4);
                if (obj != NULL) {
                    *(u8*)(obj + 0x54) = 0;
                }
            }
        }
    }
}

// 0x800EF354
// Script callback: makes enemy a0 fire lightning at the target position read from a1. Looks up (and
// caches at +0xA14) the active target object; fires only while that object's virtual slot 0x4C is 0.
void EnemyFireLightningAtActiveTarget(u32 /*0x2F*/ a0, u32 /*0x30*/ a1, u32 a2, u32 /*0x38*/ a3, f32 a4, f32 a5) {
    u8* enemy = (u8*)(uintptr_t)a0;
    if (*(void**)(enemy + 0xA14) == NULL) {
        *(void**)(enemy + 0xA14) = AiCharacterFindNearestTarget(enemy);
    }
    u8* target = *(u8**)(enemy + 0xA14);
    if (target != NULL && (*(VIntFn*)(*(u8**)target + 0x4C))(target) == 0) {
        s32 params = 0x0000FFFF;  // node reference word: kind byte 0, byte 1 = 0, halfword at +2 = 0xFFFF
        u8* pb = (u8*)&params;
        WaypointParamsInit(pb, 6);
        fn_801EE078(pb, target, 0);
        s32 sp8 = *(s32*)pb;
        s32 spC = *(s32*)(uintptr_t)a1;
        FireLightningAtTarget(enemy, (u32)(uintptr_t)&spC, a2, a3, a4, a5, (u32)(uintptr_t)&sp8);  // lint:ok header takes u32 for these pointer args
    }
}

// 0x80142F90
// Script callback: clears the word at gInput+0x304 and, when the log file handle in the first
// word is set, writes the line "EndTest\n" to it.
void EndTest(void) {
    void* file = *(void**)gInput;
    *(s32*)(gInput + 0x304) = 0;
    if (file == NULL) return;
    fn_80333424(gStrEndTest, file);
}

}  // extern "C"
