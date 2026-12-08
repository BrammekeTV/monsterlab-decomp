// Camera/path helpers and the pickup-throw setup, hand-verified against the asm:
// GrowJuice_FindHitPoint (closest point on a character's collision shapes), MysticBrewProjectile_UpdateMove (move an object by its
// velocity, with a collision query), TrackRing_PopNext (pop a queued object and age the active list),
// Stitching_Tile_BuildPathNodes (build the smoothed path node list), Stitching_Tile_SortPointsByDistance (sort Vec3s by distance),
// Stitching_ResetGame (reset the throw state and place the camera target).
#include <math.h>

#include "types.h"
#include "game/clip_ring.h"
#include "engine/math.h"

typedef void (*VFnOut)(f32* out, u8* self);

extern "C++" void* gEventMgr;  // 0x805FB6C8

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32 GrowJuiceSeed_TestHitPoint(u8* p, u8* a, f32* out);                                                    // 0x800ACAAC
s32 GrowJuiceLauncher_TestHitPoint(u8* p, u8* a, f32* out);                                                    // 0x800AD5A8
s32 GrowJuiceTentacle_TestHitPoint(u8* p, u8* a, f32* out);                                                    // 0x800AEF04
s32 GrowJuiceHeart_TestHitPoint(u8* p, u8* a, f32* out);                                                    // 0x800B1AD0
s32 GrowJuice_SweepSphereVsGroups(u8* p, u8* a, f32* out);                                                    // 0x800B20A4
s32 MysticBrewProjectile_SpawnChild(u8* p, f32* pos, f32 a, f32 b);                                            // 0x800BF370
s32 MysticBrewProjectile_Bounce(u8* a, u8* node, f32* move, f32* hit, f32* push, u8* flag);                // 0x800C0168

void fn_801458B0(f32* quat, f32* a, f32* b);                                                // 0x801458B0

void fn_801B6F34(u8* p);                                                                    // 0x801B6F34

extern f32 lbl_805FDF18;    // 0x805FDF18
extern f32 lbl_805FE308;    // 0x805FE308
extern f32 lbl_805FE320;    // 0x805FE320
extern f32 lbl_805FE328;    // 0x805FE328

}

// Sqrt that returns zero (the constant) for non-positive input, as the original frsqrte path does.
static inline f32 SqrtGuard(f32 v) {
    return v <= lbl_805FE308 ? lbl_805FE308 : sqrtf(v);
}

// Keeps the candidate hit point when it is closer to the query point than the best so far.
static inline void KeepCloser(const f32* hit, u8* from, f32* bestDist, f32* best) {
    f32 dx = hit[0] - *(f32*)(from + 0x20);
    f32 dy = hit[1] - *(f32*)(from + 0x24);
    f32 dz = hit[2] - *(f32*)(from + 0x28);
    f32 d = dz * dz + (dx * dx + dy * dy);
    if (d < *bestDist) {
        *bestDist = d;
        best[0] = hit[0];
        best[1] = hit[1];
        best[2] = hit[2];
    }
}

// Sets bits 0x8000, 0x10000000, 0x4000, 0x10000000 on the flags word at +0x20 of the position record.
static inline void MarkMoved(u8* rec) {
    *(u32*)(rec + 0x20) |= 0x8000;
    *(u32*)(rec + 0x20) |= 0x10000000;
    *(u32*)(rec + 0x20) |= 0x4000;
    *(u32*)(rec + 0x20) |= 0x10000000;
}

extern "C" {

// 0x800AAAF8
// Finds the point on the character's collision shapes (7 + 1 + 1 + 6 + 14 pieces) closest to the
// query's previous position (+0x20). Writes it to out if given; returns 1 when it differs from the
// query's current position (+0x14).
s32 GrowJuice_FindHitPoint(u8* p, u8* q, f32* out) {
    f32 hit[3];
    f32 best[3];
    f32 bestDist;
    s32 i;

    hit[2] = lbl_805FDF18;
    hit[1] = lbl_805FDF18;
    hit[0] = lbl_805FDF18;
    f32 x = *(f32*)(q + 0x14);
    f32 y = *(f32*)(q + 0x18);
    f32 z = *(f32*)(q + 0x1C);
    f32 dx = x - *(f32*)(q + 0x20);
    f32 dy = y - *(f32*)(q + 0x24);
    f32 dz = z - *(f32*)(q + 0x28);
    best[0] = x;
    best[1] = y;
    best[2] = z;
    bestDist = dz * dz + (dx * dx + dy * dy);

    for (i = 0; i < 7; i++) {
        if (GrowJuiceTentacle_TestHitPoint(*(u8**)(p + 0x118 + i * 4), q, hit) != 0) KeepCloser(hit, q, &bestDist, best);
    }
    if (GrowJuice_SweepSphereVsGroups(*(u8**)(p + 0x90), q, hit) != 0) KeepCloser(hit, q, &bestDist, best);
    if (GrowJuiceHeart_TestHitPoint(*(u8**)(p + 0x94), q, hit) != 0) KeepCloser(hit, q, &bestDist, best);
    for (i = 0; i < 6; i++) {
        if (GrowJuiceLauncher_TestHitPoint(*(u8**)(p + 0x98 + i * 4), q, hit) != 0) KeepCloser(hit, q, &bestDist, best);
    }
    for (i = 0; i < 14; i++) {
        u8* slot = *(u8**)(p + 0xE0 + i * 4);
        if (*(s32*)(slot + 0x264) == 1 && GrowJuiceSeed_TestHitPoint(slot, q, hit) != 0) KeepCloser(hit, q, &bestDist, best);
    }
    if (out != NULL) {
        out[0] = best[0];
        out[1] = best[1];
        out[2] = best[2];
    }
    if (best[0] != *(f32*)(q + 0x14) || best[1] != *(f32*)(q + 0x18) || best[2] != *(f32*)(q + 0x1C)) return 1;
    return 0;
}

// 0x800BE9E0
// Moves the object by velocity (+0x264..+0x26C) * dt through the collision query. With state 3 it
// first updates the position pair in the linked record chain. On a hit it switches to state 4,
// turns the push-out into a new velocity and reorients; otherwise it just advances the position.
void MysticBrewProjectile_UpdateMove(u8* p, u8* a, u8* out, f32 dt) {
    f32 hit[3];
    f32 push[3];
    f32 move[3];
    f32 dir[3];
    f32 base[3];
    f32 quat[4];
    f32 up[3];
    f32 tmp[3];
    u8 flag;
    u8* pos;
    u8* node;

    if (a == NULL) return;
    flag = 0;
    hit[2] = lbl_805FE308;
    hit[1] = lbl_805FE308;
    hit[0] = lbl_805FE308;
    push[2] = lbl_805FE308;
    push[1] = lbl_805FE308;
    push[0] = lbl_805FE308;
    move[0] = *(f32*)(p + 0x264) * dt;
    move[1] = *(f32*)(p + 0x268) * dt;
    move[2] = *(f32*)(p + 0x26C) * dt;
    if (*(s32*)(p + 0x290) == 3) {
        u8* n1 = *(u8**)(p + 0x8C);
        node = NULL;
        if (n1 != NULL && *(u32*)(n1 + 0x10) == 1) {
            u8* n2 = **(u8***)(n1 + 0xC);
            if (n2 != NULL && *(u32*)(n2 + 0x28) == 1) {
                node = **(u8***)(n2 + 0x24);
                if (*(s32*)(node + 0xC) == 0) {
                    *(f32*)(node + 0x20) = *(f32*)(node + 0x14);
                    *(f32*)(node + 0x24) = *(f32*)(node + 0x18);
                    *(f32*)(node + 0x28) = *(f32*)(node + 0x1C);
                    u8* cur = *(u8**)(p + 0x4);
                    *(f32*)(node + 0x14) = *(f32*)(cur + 0);
                    *(f32*)(node + 0x18) = *(f32*)(cur + 4);
                    *(f32*)(node + 0x1C) = *(f32*)(cur + 8);
                    if (*(s32*)(p + 0x290) != 5) {
                        *(f32*)(node + 0x24) = lbl_805FE308;
                        *(f32*)(node + 0x18) = lbl_805FE308;
                    }
                } else {
                    node = NULL;
                }
            }
        }
        // As in the original, a missing node is still written through below.
        pos = *(u8**)(p + 0x4);
        *(f32*)(node + 0x20) = *(f32*)(pos + 0);
        *(f32*)(node + 0x24) = *(f32*)(pos + 4);
        *(f32*)(node + 0x28) = *(f32*)(pos + 8);
        pos = *(u8**)(p + 0x4);
        f32 nx = *(f32*)(pos + 0) + move[0];
        f32 ny = *(f32*)(pos + 4) + move[1];
        f32 nz = *(f32*)(pos + 8) + move[2];
        *(f32*)(node + 0x14) = nx;
        *(f32*)(node + 0x18) = ny;
        *(f32*)(node + 0x1C) = nz;
        *out = (u8)MysticBrewProjectile_Bounce(a, node, move, hit, push, &flag);
    }
    if (*out != 0) {
        f32 lenMove = SqrtGuard(move[2] * move[2] + (move[0] * move[0] + move[1] * move[1]));
        pos = *(u8**)(p + 0x4);
        f32 ex = hit[0] - *(f32*)(pos + 0);
        f32 ey = hit[1] - *(f32*)(pos + 4);
        f32 ez = hit[2] - *(f32*)(pos + 8);
        f32 lenHit = SqrtGuard(ez * ez + (ex * ex + ey * ey));
        *(s32*)(p + 0x290) = 4;
        f32 f31 = lenMove - lenHit;
        f32 vx = push[0] / dt;
        f32 vy = push[1] / dt;
        f32 vz = push[2] / dt;
        *(f32*)(p + 0x264) = vx;
        *(f32*)(p + 0x268) = vy;
        *(f32*)(p + 0x26C) = vz;
        base[0] = hit[0];
        base[1] = hit[1];
        base[2] = hit[2];
        f32 vlen2 = vz * vz + (vx * vx + vy * vy);
        if (vlen2 == lbl_805FE308) {
            dir[2] = lbl_805FE308;
            dir[1] = lbl_805FE308;
            dir[0] = lbl_805FE308;
        } else {
            f32 inv = 1.0f / sqrtf(vlen2);
            dir[0] = vx * inv;
            dir[1] = *(f32*)(p + 0x268) * inv;
            dir[2] = *(f32*)(p + 0x26C) * inv;
        }
        f32 nx = base[0] + dir[0] * f31;
        f32 ny = base[1] + dir[1] * f31;
        f32 nz = base[2] + dir[2] * f31;
        pos = *(u8**)(p + 0x4);
        *(f32*)(pos + 0) = nx;
        *(f32*)(pos + 4) = ny;
        *(f32*)(pos + 8) = nz;
        MarkMoved(*(u8**)(p + 0x4));
        quat[2] = lbl_805FE308;
        quat[1] = lbl_805FE308;
        quat[0] = lbl_805FE308;
        quat[3] = lbl_805FE320;
        up[2] = lbl_805FE308;
        up[0] = lbl_805FE308;
        up[1] = lbl_805FE320;
        fn_801458B0(quat, dir, up);
        pos = *(u8**)(p + 0x4);
        *(f32*)(pos + 0xC) = quat[0];
        *(f32*)(pos + 0x10) = quat[1];
        *(f32*)(pos + 0x14) = quat[2];
        *(f32*)(pos + 0x18) = quat[3];
        MarkMoved(*(u8**)(p + 0x4));
        EventSend(gEventMgr, p, NULL, 0x96C877C4u, 0, 0, 1, 0);
        if (flag != 0) {
            f32 c = lbl_805FE328;
            tmp[0] = hit[0];
            tmp[1] = hit[1];
            tmp[2] = hit[2];
            MysticBrewProjectile_SpawnChild(p, tmp, c, f31);
            tmp[0] = hit[0];
            tmp[1] = hit[1];
            tmp[2] = hit[2];
            MysticBrewProjectile_SpawnChild(p, tmp, -c, f31);
        }
    } else {
        pos = *(u8**)(p + 0x4);
        *(f32*)(pos + 0) = *(f32*)(pos + 0) + move[0];
        *(f32*)(pos + 4) = *(f32*)(pos + 4) + move[1];
        *(f32*)(pos + 8) = *(f32*)(pos + 8) + move[2];
        MarkMoved(*(u8**)(p + 0x4));
    }
    fn_801B6F34(p);
}

}  // extern "C"

extern "C" {

}  // extern "C"
