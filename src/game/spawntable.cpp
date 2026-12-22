#include <string.h>
#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/part.h"
#include <math.h>
#include <stdlib.h>
#include "revolution.h"
#include "game/character.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* CharacterFind(s32 id);                                          // 0x800E876C

extern u8* gSpawnTable;           // 0x805FB188 (spawn record table)

void operator_delete(void* p);                             // 0x801D426C

s32    WorldGetPhase(void* world);                                     // 0x800D83A8

BOOL   Character_IsControlLocked(void* chr);
}

extern u8           gGame[];

extern void* gObjDb;                   // 0x805FB180

extern u8 gWorldState[];               // 0x803E6D00

extern "C++" void* SpawnHelperAttached(void* a, void* owner, void* b);   // 0x8000C508 (game_spawn.cpp)

extern "C" {
s32 ObjDbPickFreeNodeInGroup(void* db, s32 id);         // 0x800D4730

u8* ObjDbLookup(void* db, s32 id);         // 0x800D39BC

u8* ObjRefDtor(u8* ref, s32 flags);        // 0x800D50D0

void SpawnTableDropCoffin(u8* tbl, s32 idx);  // 0x800D76FC

void SpawnTableSpawnMonster(u8* arg0, s32 arg1);  // 0x800D795C

// Record accessor with the original's clamp quirk: an index outside [0, count] yields the
// table itself instead of an entry.
static u8* SpawnRecord(u8* tbl, s32 idx) {
    s32 count = *(s32*)(tbl + 0x320);
    s32 c = idx < 0 ? 0 : (idx > count ? count : idx);
    return idx != c ? tbl : tbl + idx * 0x28;
}

// Copies a 0x28-byte spawn record field by field (the byte at +0x20 only, not the padding).
static void CopySpawnRecord(u8* dst, const u8* src) {
    *(u32*)(dst + 0x00) = *(const u32*)(src + 0x00);
    *(u32*)(dst + 0x04) = *(const u32*)(src + 0x04);
    *(u32*)(dst + 0x08) = *(const u32*)(src + 0x08);
    *(f32*)(dst + 0x0C) = *(const f32*)(src + 0x0C);
    *(f32*)(dst + 0x10) = *(const f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(const f32*)(src + 0x14);
    *(u32*)(dst + 0x18) = *(const u32*)(src + 0x18);
    *(u32*)(dst + 0x1C) = *(const u32*)(src + 0x1C);
    *(u8*)(dst + 0x20) = *(const u8*)(src + 0x20);
    *(u32*)(dst + 0x24) = *(const u32*)(src + 0x24);
}

// Timed-entry table row: 0x28 bytes each, count at +0x320; out-of-range indexes fall back to row 0.
static inline u8* TimedEntry(u8* tbl, s32 i) {
    s32 count = *(s32*)(tbl + 0x320);
    s32 j = (i < 0) ? 0 : (i > count ? count : i);
    return (i != j) ? tbl : tbl + i * 0x28;
}
}

extern "C" {
// 0x800D6DDC
void SpawnTableDestroy(void) {
    if (gSpawnTable != NULL) {
        operator_delete(gSpawnTable);
    }
    gSpawnTable = NULL;
}

// 0x800D6E90
// Per-frame tick of the timed entries (0x28 bytes each, count at +0x320) while the world phase
// is 2 and the current character is not in the state tested by Character_IsControlLocked: active entries
// (flag byte +0x20 set, word +0x24 zero) count down the float at +0x14 and, on reaching zero,
// are handled by SpawnTableSpawnMonster (when +0x1C is -1 and +0x18 is not) or SpawnTableDropCoffin.
void SpawnTableUpdate(u8* self, f32 dt) {
    if (Character_IsControlLocked(*(void**)(gGame + 0xD614))) return;
    if (WorldGetPhase(gGame + 0xD5F0) != 2) return;
    u8* e = self;
    for (s32 i = 0; i < *(s32*)(self + 0x320); i++, e += 0x28) {
        if (*(u8*)(e + 0x20) == 0) continue;
        if (*(s32*)(e + 0x24) != 0) continue;
        *(f32*)(e + 0x14) = *(f32*)(e + 0x14) - dt;
        if (*(f32*)(e + 0x14) <= 0.0f) {
            if (*(s32*)(e + 0x1C) == -1 && *(s32*)(e + 0x18) != -1) {
                SpawnTableSpawnMonster(self, i);
            } else {
                SpawnTableDropCoffin(self, i);
            }
        }
    }
}

// 0x800D70EC
// Upserts a 0x28-byte record into the table at gSpawnTable (count at +0x320, max 20): replaces
// the entry whose first word matches, else appends. The float argument is not used.
void SpawnTableUpsert(s32* rec, f32 unused) {
    u8* tbl = gSpawnTable;
    if (tbl == NULL) return;
    u32 key = *(u32*)rec;
    s32 count = *(s32*)(tbl + 0x320);
    s32 found = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(tbl + i * 0x28) == key) {
            found = i;
            break;
        }
    }
    if (found >= 0) {
        CopySpawnRecord(gSpawnTable + found * 0x28, (u8*)rec);
        return;
    }
    u8* t = gSpawnTable;
    if (*(s32*)(t + 0x320) >= 0x14) return;
    s32 n = *(s32*)(t + 0x320);
    CopySpawnRecord(t + n * 0x28, (u8*)rec);
    *(s32*)(t + 0x320) = *(s32*)(t + 0x320) + 1;
}

// 0x800D76FC
// Spawns the attached helper for a timed entry: resolves its object id (+0x4) from the source id
// (+0x8) when set, then spawns at a point 25 units above the object's path position and stores
// the result at +0x24.
void SpawnTableDropCoffin(u8* tbl, s32 idx) {
    if (gSpawnTable == NULL) return;
    if (*(s32*)(TimedEntry(tbl, idx) + 0x8) != 0) {
        u8* dst = TimedEntry(tbl, idx);
        *(s32*)(dst + 0x4) = ObjDbPickFreeNodeInGroup(gObjDb, *(s32*)(TimedEntry(tbl, idx) + 0x8));
    }
    void* owner = *(void**)(*(u8**)gWorldState + 0x74);
    u8* obj = ObjDbLookup(gObjDb, *(s32*)(TimedEntry(tbl, idx) + 0x4));
    u8 ref[0x404];
    memcpy(ref, obj, 0x404);
    Vec3* pos = PathGetPosition((PathFollower*)ref);
    f32 x = pos->x, y = pos->y, z = pos->z;
    f32 spawn[3];
    f32 off[3];
    f32 zTop = 25.0f + z;
    spawn[0] = x;
    spawn[1] = y;
    spawn[2] = zTop;
    off[0] = x - x;
    off[1] = y - y;
    off[2] = z - zTop;
    u8* e = TimedEntry(tbl, idx);
    *(void**)(e + 0x24) = SpawnHelperAttached(spawn, owner, off);
    ObjRefDtor(ref, -1);
}

// 0x800D795C
// Spawns the monster described by spawn record arg1 of table arg0 (database, random or plain
// spawn at its node), re-applies the movement AI for certain monster kinds, then restores the
// saved word at +8.
void SpawnTableSpawnMonster(u8* arg0, s32 arg1) {
    *(u8*)(SpawnRecord(arg0, arg1) + 0x20) = 0;
    void* ch = CharacterFind(*(s32*)SpawnRecord(arg0, arg1));
    if (ch == NULL) return;
    s32 saved = *(s32*)(SpawnRecord(arg0, arg1) + 0x8);
    u8* r = SpawnRecord(arg0, arg1);
    if (*(s32*)(r + 0x1C) != -1) {
        SpawnDatabaseMonsterAtNode(ch, *(u32*)(r + 0x1C), *(u32*)(r + 0x4),
                                   (s32)*(f32*)(r + 0xC), (s32)*(f32*)(r + 0x10));
    } else if (*(s32*)(r + 0x18) != -1 && *(s32*)(r + 0x4) != 0) {
        SpawnRandomMonsterAtNode(ch, *(u32*)(r + 0x18), *(u32*)(r + 0x4),
                                 (s32)*(f32*)(r + 0xC), (s32)*(f32*)(r + 0x10));
    } else if (*(s32*)(r + 0x4) != 0) {
        SpawnMonsterAtNode(ch, *(u32*)(r + 0x4), (s32)*(f32*)(r + 0xC), (s32)*(f32*)(r + 0x10));
        if (*(u32*)(*(u8**)((u8*)ch + 0x4) + 0x1C) & 0x10) {
            u32 kind = *(u32*)((u8*)ch + 0x6B4);
            if (kind == 0x4B9FE6EBu || kind == 0x711A757Du) {
                SetEntityMovementAI(ch, 0xE6BE4FBEu, 0);
            }
        }
    }
    if (saved != 0) {
        *(s32*)(SpawnRecord(arg0, arg1) + 0x8) = saved;
    }
}
}

extern "C" {
void* MemAllocCounted(s32 n);                                           // 0x801D40E0

// Index accessor of the spawn record table: out-of-range indexes give the table base.
static inline u8* SpawnRecAt(u8* tbl, s32 count, s32 i) {
    return (i < 0 || i > count) ? tbl : tbl + i * 0x28;
}
}

extern "C" {
// 0x800D6B44
// (Re)creates the 20-entry spawn record table (0x28-byte records, count at +0x320) at gSpawnTable.
u8* SpawnTableCreate(void) {
    if ((*(void**)&gSpawnTable) != NULL) operator_delete((*(void**)&gSpawnTable));
    (*(void**)&gSpawnTable) = NULL;
    u8* t = (u8*)MemAllocCounted(0x324);
    if (t != NULL) {
        for (s32 i = 0; i < 20; i++) {
            u8* r = t + i * 0x28;
            *(s32*)(r + 0x0) = 0;
            *(s32*)(r + 0x4) = 0;
            *(s32*)(r + 0x8) = 0;
            *(f32*)(r + 0xc) = 0.0f;
            *(f32*)(r + 0x10) = 0.0f;
            *(f32*)(r + 0x14) = 0.0f;
            *(s32*)(r + 0x18) = -1;
            *(s32*)(r + 0x1c) = -1;
            *(u8*)(r + 0x20) = 0;
            *(s32*)(r + 0x24) = 0;
        }
        *(s32*)(t + 0x320) = 0;
    }
    (*(void**)&gSpawnTable) = t;
    *(s32*)(t + 0x320) = 0;
    return t;
}

// 0x800D7288
// Removes the spawn record whose first word equals handle, moving the last record into its slot.
void SpawnTableRemove(s32 handle) {
    u8* tbl = (u8*)(*(void**)&gSpawnTable);
    if (tbl == NULL) return;
    s32 found = -1;
    s32 n = *(s32*)(tbl + 0x320);
    for (s32 i = 0; i < n; i++) {
        u8* r = SpawnRecAt(tbl, *(s32*)((u8*)(*(void**)&gSpawnTable) + 0x320), i);
        if ((u32)handle == *(u32*)r) { found = i; break; }
    }
    if (found < 0) return;
    u8* t = (u8*)(*(void**)&gSpawnTable);
    s32 count = *(s32*)(t + 0x320);
    if (found >= count) return;
    s32 last = count - 1;
    *(s32*)(t + 0x320) = last;
    if (found == last) return;
    u8* src = t + last * 0x28;
    u8* dst = t + found * 0x28;
    *(u32*)(dst + 0x0) = *(u32*)(src + 0x0);
    *(s32*)(dst + 0x4) = *(s32*)(src + 0x4);
    *(s32*)(dst + 0x8) = *(s32*)(src + 0x8);
    *(f32*)(dst + 0xc) = *(f32*)(src + 0xc);
    *(f32*)(dst + 0x10) = *(f32*)(src + 0x10);
    *(f32*)(dst + 0x14) = *(f32*)(src + 0x14);
    *(s32*)(dst + 0x18) = *(s32*)(src + 0x18);
    *(s32*)(dst + 0x1c) = *(s32*)(src + 0x1c);
    *(u8*)(dst + 0x20) = *(u8*)(src + 0x20);
    *(s32*)(dst + 0x24) = *(s32*)(src + 0x24);
}

// 0x800D75D0
// Finds the active spawn record (flag byte +0x20) whose owner (+0x24) is obj, clears it via
// SpawnTableSpawnMonster and zeroes its owner.
void SpawnTableCoffinLanded(u8* arg0) {
    u8* tbl = (u8*)(*(void**)&gSpawnTable);
    if (tbl == NULL) return;
    s32 n = *(s32*)(tbl + 0x320);
    for (s32 i = 0; i < n; i++) {
        s32 count = *(s32*)(tbl + 0x320);
        u8* r = SpawnRecAt(tbl, count, i);
        if (*(u8*)(r + 0x20) != 0) {
            r = SpawnRecAt(tbl, count, i);
            if (*(u8**)(r + 0x24) == arg0) {
                SpawnTableSpawnMonster(tbl, i);
                u8* t2 = (u8*)(*(void**)&gSpawnTable);
                u8* r2 = SpawnRecAt(t2, *(s32*)(t2 + 0x320), i);
                *(s32*)(r2 + 0x24) = 0;
                return;
            }
        }
    }
}
}
