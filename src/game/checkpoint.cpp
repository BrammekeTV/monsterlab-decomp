#include "types.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8          gGame[];               // 0x803B53A0

s32   fn_8012F59C(void* world, s32 zone);                               // 0x8012F59C

void  fn_801B4C40(u8* ent);                                             // 0x801B4C40

BOOL  ZoneIsLoaded(void* world, s32 zone);                              // 0x8012F408

void* memcpy(void* d, const void* s, size_t n);

extern u8   gWorldState[];          // 0x803E6D00
}

extern "C++" s32   gZoneResourceSize;   // 0x805FB94C

extern "C" {
// 0x800126A0
// Gathers the zone-1 entity list into `out`: first the +0x90 block (count at +0x98), then the
// +0x8C block (count at +0x94); stores counts in p+0x4/+0x58 and total in p+0x8 (0 if it
// would not fit in `cap`). Pokes every loaded entity that has a non-zero field +4 first.
void Checkpoint_GatherZoneEntities(u8* p, s32 unused, u8* out, u32 cap) {
    u8* z = *(u8**)(*(u8**)gWorldState + 0x1a4) + (s32)(1 * gZoneResourceSize);
    u32 total = 0;
    if (fn_8012F59C(gWorldState, 1) != 0 || ZoneIsLoaded(gWorldState, 1) != 0) {
        u8* zz = *(u8**)(*(u8**)gWorldState + 0x1a4) + (s32)(1 * gZoneResourceSize);
        s32 n = *(s32*)(zz + 0x94) + *(s32*)(zz + 0x98);
        for (s32 i = 0; i < n; i++) {
            u8* zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + (s32)(1 * gZoneResourceSize);
            s32 split = *(s32*)(zr + 0x94);
            u8* ent;
            if (i < split) ent = *(u8**)(*(u8**)(zr + 0x120) + i * 4);
            else           ent = *(u8**)(*(u8**)(zr + 0x12c) + (i - split) * 4);
            if (ent != NULL && *(s32*)(ent + 4) != 0) fn_801B4C40(ent);
        }
    }
    *(s32*)(p + 0x4) = 0;
    u32 sum = (u32)(*(s32*)(z + 0x98) + *(s32*)(z + 0x94));
    *(s32*)(p + 0x58) = *(s32*)(z + 0x98);
    if (sum < cap) {
        memcpy(out, *(void**)(z + 0x90), (u32)*(s32*)(z + 0x98) << 6);
        memcpy(out + ((u32)(*(s32*)(p + 0x4) + *(s32*)(p + 0x58)) << 6), *(void**)(z + 0x8c),
               (u32)*(s32*)(z + 0x94) << 6);
        total = sum;
    }
    *(u32*)(p + 0x8) = total;
}

// 0x800EF880
// Copies the checkpoint memory-card block sent (a0->+8) into the game state.
void CheckpointMCSentCallback(u32 a0) {
    memcpy(gGame + 0xFD8, *(void**)((u8*)(uintptr_t)a0 + 8), 0xB470);
}

// 0x800EF89C
// Copies the received checkpoint memory-card block (a0->+8) into the game state.
void CheckpointMCReceivedCallback(u32 a0) {
    memcpy(gGame + 0xFD8, *(void**)((u8*)(uintptr_t)a0 + 8), 0xB470);
}
}

extern "C" void fn_801BB530(u8*, u8*);

// 0x801B4C40
extern "C" void fn_801B4C40(u8* a3) {
    u8* p = *(u8**)(a3 + 0xA4);
    if (p == 0) return;
    u8* q = *(u8**)p;
    if (q == 0) return;
    fn_801BB530(q, (u8*)(*(s32*)(a3 + 4) + 55));
}
