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

extern "C" {

u32    RandomU32(void);

s32    PointVsTaperedCapsule(u8* self, void* a, f32* pa, f32* pb, f32* out, f32 dt, f32 fa, f32 fb);  // 0x800DE780

s32    VerletSystem_Step(u8* obj, f64 dt);                                   // 0x801D0C04

}

extern "C" {

extern "C" {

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

// 0x800C7C98
// Walks the ring buffer of object pointers in the block at +0x2F04 (+0x64) from its newest slot
// backwards to the oldest, and returns the object whose position (obj->+4) is nearest to pos.
u8* fn_800C7C98(u8* self, f32* pos) {
    u8* best = NULL;
    f32 bestDist = 0.0f;
    u8* s = *(u8**)(self + 0x2F04) + 0x64;
    if (s == NULL) return best;
    u8* item = NULL;
    if (*(s32*)(s + 0x8) >= 0 && *(s32*)(s + 0xC) >= 0) {
        s32 idx = *(s32*)(s + 0xC);
        u8** slot = RingIndexValid(s, idx) ? *(u8***)(s + 0x14) + idx : NULL;
        *(u8***)(s + 0x18) = slot;
        item = slot != NULL ? *slot : NULL;
    }
    while (item != NULL) {
        u8* p = *(u8**)(item + 4);
        f32 dx = pos[0] - *(f32*)(p + 0);
        f32 dy = pos[1] - *(f32*)(p + 4);
        f32 dz = pos[2] - *(f32*)(p + 8);
        f32 d = dz * dz + (dx * dx + dy * dy);
        if (best == NULL) {
            best = item;
            bestDist = d;
        } else if (d < bestDist) {
            best = item;
            bestDist = d;
        }
        u8** cur = *(u8***)(s + 0x18);
        if (cur == NULL) {
            item = NULL;
        } else {
            u8** base = *(u8***)(s + 0x14);
            s32 pos2 = (s32)(cur - base);
            u8** slot;
            if (pos2 == *(s32*)(s + 0x8)) {
                slot = NULL;
            } else {
                s32 prev = pos2 - 1;
                if (prev < 0) prev = *(s32*)(s + 0x10) - 1;
                slot = RingIndexValid(s, prev) ? base + prev : NULL;
            }
            *(u8***)(s + 0x18) = slot;
            item = slot != NULL ? *slot : NULL;
        }
    }
    return best;
}

// 0x800DE678
// Tests every segment (a byte pair of node indices at +0xC, count at +8, nodes of 0x14 bytes at
// +4) with PointVsTaperedCapsule and keeps the hit with the smallest distance (float at +4 of the 5-float
// result block `best`, preset to 9999). Returns 1 if any segment hit.
s32 SphereGraph_TestSegments(u8* self, void* arg1, f32* best, f32 dt) {
    f32 hit[5];
    s32 found = 0;
    best[1] = 9999.0f;
    for (s32 i = 0; i < *(s32*)(self + 0x8); i++) {
        u8* nodes = *(u8**)(self + 0x4);
        u8* idx = *(u8**)(self + 0xC) + i * 2;
        u8* nodeA = nodes + idx[0] * 0x14;
        u8* nodeB = nodes + idx[1] * 0x14;
        if (PointVsTaperedCapsule(self, arg1, (f32*)(nodeA + 4), (f32*)(nodeB + 4), hit, dt,
                        *(f32*)(nodeA + 0x10), *(f32*)(nodeB + 0x10)) != 0 &&
            hit[1] < best[1]) {
            found = 1;
            best[0] = hit[0];
            best[1] = hit[1];
            best[2] = hit[2];
            best[3] = hit[3];
            best[4] = hit[4];
        }
    }
    return found;
}

// 0x8010A76C
// Random jitter of the entries (0x28 bytes each, count at +0x24) while flag 2 of +0x30 is set:
// counts down the timer at +0x44 (dt clamped to 0..1/30 s); when it expires picks a random
// entry with a zero state byte (+0x24, up to 5 tries) and a new timer of 3..10 s. The picked
// entry's vector at +0x18 is offset by random amounts in [20, 100] * scale (+0x3C) for the
// duration of VerletSystem_Step and then restored. Sets +0x48 to 1.
void fn_8010A76C(u8* self, f32 dt) {
    if ((*(s32*)(self + 0x30) & 2) == 0) return;
    f32 d = 0.0f;
    if (!(dt < 0.0f)) {
        d = 0.0333333f;
        if (dt <= d) d = dt;
    }
    s32 pick = -1;
    f32 saved[3];
    saved[0] = 0.0f;
    saved[1] = 0.0f;
    saved[2] = 0.0f;
    f32 timer = *(f32*)(self + 0x44) - d;
    *(f32*)(self + 0x44) = timer;
    if (timer <= 0.0f) {
        s32 tries = 5;
        s32 i;
        do {
            tries--;
            i = rand() % *(s32*)(self + 0x24);
        } while (*(u8*)(*(u8**)self + i * 0x28 + 0x24) != 0 && tries > 0);
        if (tries > 0) pick = i;
        *(f32*)(self + 0x44) = 3.0f + 7.0f * (2.3283064e-10f * (f32)RandomU32());
    }
    if (pick >= 0) {
        f32 scale = *(f32*)(self + 0x3C);
        f32 hi = 100.0f * scale;
        f32 lo = 20.0f * scale;
        u8* e = *(u8**)self + pick * 0x28;
        saved[0] = *(f32*)(e + 0x18);
        saved[1] = *(f32*)(e + 0x1C);
        saved[2] = *(f32*)(e + 0x20);
        f32 ox = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        f32 oy = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        e = *(u8**)self + pick * 0x28;
        f32 r3 = (f32)RandomU32();
        *(f32*)(e + 0x18) = *(f32*)(e + 0x18) + ox;
        *(f32*)(e + 0x1C) = *(f32*)(e + 0x1C) + oy;
        f32 oz = lo + (hi - lo) * (2.3283064e-10f * r3);
        *(f32*)(e + 0x20) = *(f32*)(e + 0x20) + oz;
    }
    VerletSystem_Step(self, d);
    if (pick >= 0) {
        u8* e = *(u8**)self + pick * 0x28;
        *(f32*)(e + 0x18) = saved[0];
        *(f32*)(e + 0x1C) = saved[1];
        *(f32*)(e + 0x20) = saved[2];
    }
    *(u8*)(self + 0x48) = 1;
}

}  // extern "C"
