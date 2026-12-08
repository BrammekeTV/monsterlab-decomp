#include "types.h"
#include "engine/math.h"
#include "game/part.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                              // 0x801C83AC

void* MemAllocCounted(s32 n);                                          // 0x801D40E0

u8*   fn_800D4B68(u8* p);                                          // 0x800D4B68

u8*   fn_800D4B74(u8* p, s32 del);                                          // 0x800D4B74

u8*   fn_800D4BB4(u8* p);                                          // 0x800D4BB4

u8*   fn_800D4BE8(u8* p, s32 del);                                          // 0x800D4BE8

u8*   NodeRecord_Init(u8* p);                                          // 0x800D4C64

void  fn_800D50C4(u8* p);                                          // 0x800D50C4

void  PathBindNode(u8* holder, u8* obj, u8* data);                  // 0x800D5110

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count); // 0x8032F1E8

extern void* gObjDb;

extern u8  lbl_8035FC08[];          // 0x8035FC08 (object db vtable)

extern u8  gParticleEffectMgr[];          // 0x8047C760 (effect manager)

extern f32 lbl_805FE5F8;            // 0x805FE5F8 (initial best distance)

typedef void (*DbDtorFn)(void* self, s32 del);

// Object db layout: entries of 0x1AC bytes at +0x13284, count at +0x2DCD8, vtable at +0x36458.
// Entry pointer with the index clamped to [0, count]; an index outside that range gives entry 0.
static inline u8* ObjDbEntry(u8* db, s32 idx) {
    s32 count = *(s32*)(db + 0x2DCD8);
    s32 c = idx < 0 ? 0 : (idx > count ? count : idx);
    return idx != c ? db + 0x13284 : db + 0x13284 + idx * 0x1AC;
}

// Releases every entry's +0x50 item to the effect manager, then deletes the db through its vtable.
static inline void ObjDbDestroy(void) {
    u8* db = (u8*)gObjDb;
    if (db != NULL) {
        for (s32 i = *(s32*)(db + 0x2DCD8) - 1; i > -1; i--) {
            u8* e = ObjDbEntry((u8*)gObjDb, i);
            if (*(u8**)(e + 0x50) != NULL) {
                ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(ObjDbEntry((u8*)gObjDb, i) + 0x50));
                *(u8**)(ObjDbEntry((u8*)gObjDb, i) + 0x50) = NULL;
            }
        }
        if (gObjDb != NULL) {
            u8* d = (u8*)gObjDb;
            (*(DbDtorFn*)(*(u8**)(d + 0x36458) + 0x8))(d, 1);
        }
    }
    gObjDb = NULL;
}
}

extern "C" {
// 0x800D3428
// Recreates the global object db: destroys the old one, allocates 0x3645C bytes and constructs the
// two arrays (20 entries of 0x428 at +0x428 with a busy-flag byte per entry at +0x5748, and 0xFF
// entries of 0xDC at +0x575C), initialises every 0x1AC entry at +0x13284, and clears the count.
void ObjDbCreate(void) {
    ObjDbDestroy();
    u8* p = (u8*)MemAllocCounted(0x3645C);
    if (p != NULL) {
        *(u8**)(p + 0x36458) = lbl_8035FC08;
        fn_800D50C4(p);
        u8* arrA = p + 0x428;
        __construct_array((u8*)arrA, (void (*)(void))fn_800D4BB4, (void (*)(void*, s32))((void (*)(void))fn_800D4BE8), 0x428, 0x14);
        for (s32 i = 0; i < 0x14; i++) {
            *(u8*)(arrA + 0x5320 + i) = 0;
        }
        u8* arrB = p + 0x575C;
        __construct_array((u8*)arrB, (void (*)(void))fn_800D4B68, (void (*)(void*, s32))((void (*)(void))fn_800D4B74), 0xDC, 0xFF);
        *(s32*)(arrB + 0xDB24) = 0;
        for (u8* e = p + 0x13284; e < p + 0x2DCD8; e += 0x1AC) {
            NodeRecord_Init(e);
        }
        *(s32*)(p + 0x2DCD8) = 0;
        *(s32*)(p + 0x36454) = 0;
    }
    gObjDb = p;
}

// 0x800D36A0
// Destroys the global object db (see ObjDbDestroy) and clears gObjDb.
void ObjDbShutdown(void) {
    ObjDbDestroy();
}

// 0x800D39BC
// Finds the entry whose first word equals the id (searching from the last entry) and binds it to
// the holder at +0x404 via PathBindNode. Returns the db.
u8* ObjDbLookup(void* db_, s32 arg1) {
    u8* db = (u8*)db_;
    s32 i = *(s32*)(db + 0x2DCD8) - 1;
    while (i > -1) {
        if ((u32)arg1 == *(u32*)ObjDbEntry(db, i)) {
            break;
        }
        i--;
    }
    if (i >= 0) {
        PathBindNode(db, db + 0x404, ObjDbEntry(db, i));
    }
    return db;
}

// 0x800D3AC4
// Finds the entry nearest (squared distance, entry +0x34 vs pos) to pos, claims a free slot of the
// 20 busy-flagged ones, binds it to that entry and returns slot+0x24, or NULL.
u8* ObjDbBindNearestNode(u8* arg0, f32* arg1) {
    f32 d[3];
    f32 best = lbl_805FE5F8;
    u8* found = NULL;

    for (s32 i = *(s32*)(arg0 + 0x2DCD8) - 1; i > -1; i--) {
        u8* e = ObjDbEntry(arg0, i);
        f32 dx = *(f32*)(e + 0x34) - arg1[0];
        f32 dy = *(f32*)(e + 0x38) - arg1[1];
        f32 dz = *(f32*)(e + 0x3C) - arg1[2];
        d[0] = dx;
        d[1] = dy;
        d[2] = dz;
        f32 dist = (dz * dz) + ((dx * dx) + (dy * dy));
        if (dist < best) {
            found = e;
            best = dist;
        }
    }
    if (found == NULL) {
        return NULL;
    }
    u8* slot = NULL;
    for (s32 i = 0; i < 0x14; i++) {
        if (*(u8*)(arg0 + 0x5748 + i) == 0) {
            *(u8*)(arg0 + 0x5748 + i) = 1;
            slot = arg0 + 0x428 + i * 0x428;
            break;
        }
    }
    if (slot == NULL) {
        return NULL;
    }
    PathBindNode(slot + 0x24, slot, found);
    return slot + 0x24;
}

// 0x800D3C60
// Searches 20 in-use slots (flag byte at +0x5748, slot k at +(k+1)*0x428) in ascending order for
// the one whose field at +0x24 equals path. On a match clears its flag and returns db + k,
// otherwise returns db. f1/f2 (a, b) are not read by the asm.
s32 ObjDbReleasePath(void* db, void* path, f32 a, f32 b) {
    u8* arg0 = (u8*)db;
    u8* arg1 = (u8*)path;
    (void)a;
    (void)b;
    for (s32 k = 0; k < 0x14; k++) {
        if (*(u8*)(arg0 + 0x5748 + k) == 0) continue;
        if (arg1 == arg0 + (k + 1) * 0x428 + 0x24) {
            *(u8*)(arg0 + 0x5748 + k) = 0;
            return (s32)(uintptr_t)(arg0 + k);  // lint:ok (guest address value, as the caller uses it)
        }
    }
    return (s32)(uintptr_t)arg0;  // lint:ok (guest address value)
}
}

// 0x800D3D50
extern "C" u32 ObjDbClearCounts(u8* a3) {
    u8* b = a3 + 0x30000;
    *(s32*)(a3 + 0x10000 + 12928) = 0;
    *(s32*)(b - 9000) = 0;
    *(s32*)(b + 25684) = 0;
    return (u32)b;
}
