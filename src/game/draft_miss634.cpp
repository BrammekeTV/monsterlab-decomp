// Drafts miss634: animation blend position, clip ring walk, camera ray sweep, spawn timer, camera FOV.
#include "types.h"

extern "C" {
u32   RandomU32(void);                                      // 0x80143460

extern u8* gSpawnTable;            // 0x805FB188 (spawn record table)

extern f32 lbl_805FE644;            // 0x805FE644 (RandomU32 scale)

}

// Element of the 0x28-byte spawn record table; an index outside 0..count gives the table base.
static u8* SpawnRecAt(u8* tbl, s32 count, s32 i) {
    s32 c = (i < 0) ? 0 : ((i > count) ? count : i);
    return (i == c) ? tbl + i * 0x28 : tbl;
}

extern "C" {

// 0x800D7394
// Finds the spawn record whose handle (+0) is arg0 and gives it a random timer between its
// floats at +0xC and +0x10 (stored at +0x14), sets its flag byte (+0x20) and clears +0x24.
void SpawnTableStartRespawnTimer(u8* arg0) {
    u8* tbl = gSpawnTable;
    if (tbl == NULL) {
        return;
    }
    s32 found = -1;
    s32 n = *(s32*)(tbl + 0x320);
    for (s32 i = 0; i < n; i++) {
        u8* r = SpawnRecAt(tbl, *(s32*)(tbl + 0x320), i);
        if (arg0 == *(u8**)r) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return;
    }
    u8* t0 = gSpawnTable;
    s32 c0 = *(s32*)(t0 + 0x320);
    f32 lo = *(f32*)(SpawnRecAt(t0, c0, found) + 0xC);
    f32 hi = *(f32*)(SpawnRecAt(tbl, c0, found) + 0x10);
    u8* rec = SpawnRecAt(tbl, c0, found);
    *(f32*)(rec + 0x14) = lo + ((hi - lo) * (lbl_805FE644 * (f32)RandomU32()));
    u8* t1 = gSpawnTable;
    *(u8*)(SpawnRecAt(t1, *(s32*)(t1 + 0x320), found) + 0x20) = 1;
    u8* t2 = gSpawnTable;
    *(s32*)(SpawnRecAt(t2, *(s32*)(t2 + 0x320), found) + 0x24) = 0;
}

}  // extern "C"
