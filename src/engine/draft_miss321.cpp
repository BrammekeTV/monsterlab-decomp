// Drafts miss321: OBB-vs-OBB separating-axis test (0x801C10B4), ribbon/trail draw (0x801C4338) and
// particle emitter step (0x801C9260).
#include <math.h>

#include "types.h"
#include "revolution.h"

extern "C" {

u8*  EffectHandlePool_Find(u8* table, s32 handle, f32* v);                // 0x8016056C
void ParticleEffect_SpawnAlongSegment(u8* obj, s32 count, void* fxMgr);                          // 0x801C85F0 (spawns count particles)

extern u8  gEffectHandlePool[];     // 0x8040E260 (effect handle pool)

}

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

// Builds the orthonormal frame (w, n, m) around the direction v (n = v normalised, w = n x up with
// up = +Z, or +Y when n is parallel to it, m = w x n) and applies it to d:
// out = w * d[0] + n * d[1] + m * d[2].
static void FrameTransform(const f32* v, const f32* d, f32* out) {
    f32 len2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 r = RSqrtRefined(len2);
        nx = v[0] * r;
        ny = v[1] * r;
        nz = v[2] * r;
    }
    f32 ux = 0.0f, uy = 0.0f, uz = 1.0f;
    f32 dot = fabsf(uz * nz + (ux * nx + uy * ny)) - 1.0f;
    if (dot > -0.0001f && dot < 0.0001f) {
        ux = 0.0f;
        uy = 1.0f;
        uz = 0.0f;
    }
    f32 wx = ny * uz - nz * uy;
    f32 wy = nz * ux - nx * uz;
    f32 wz = nx * uy - ny * ux;
    f32 mx = wy * nz - wz * ny;
    f32 my = wz * nx - wx * nz;
    f32 mz = wx * ny - wy * nx;
    out[0] = 0.0f + (mx * d[2] + (wx * d[0] + nx * d[1]));
    out[1] = 0.0f + (my * d[2] + (wy * d[0] + ny * d[1]));
    out[2] = 0.0f + (mz * d[2] + (wz * d[0] + nz * d[1]));
}

extern "C" {

// 0x801C9260
// Emitter step for a particle emitter node (def at +0x5C). Does nothing when the node is disabled
// (flag 0x4), not active (flag 0x2 clear) or its timer at +0x4 is above zero. Otherwise works out
// how many spawn intervals (+0xC) fit in the elapsed negative time, rewinds the timer, derives the
// movement since the previous frame (corrected by frames built around the direction vectors at
// +0x40 and +0x30 unless the def offsets at +0x3C..0x48 are all near zero), scales the spawn count
// by how far the emitter moved against def+0x1E0, clamps it to 100 and the def cap (+0x1AC), spawns
// that many particles with ParticleEffect_SpawnAlongSegment and latches the current position/direction as the previous.
// arg1 (owner / fxMgr) is forwarded to ParticleEffect_SpawnAlongSegment; farg0 (dt) is unused.
void fn_801C9260(u8* arg0, u8* arg1, f32 farg0) {
    u32 flags = *(u32*)arg0;
    if (flags & 4) return;
    f32 t = *(f32*)(arg0 + 0x4);
    if (!(t <= 0.0f)) return;
    if (!(flags & 2)) return;

    f32 negT = -t;
    f32 interval = *(f32*)(arg0 + 0xC);
    s32 n = (s32)(1.0f + negT / interval);
    u8* def = *(u8**)(arg0 + 0x5C);

    f32 delta[4];
    delta[0] = *(f32*)(arg0 + 0x10) - *(f32*)(arg0 + 0x20);
    delta[1] = *(f32*)(arg0 + 0x14) - *(f32*)(arg0 + 0x24);
    delta[2] = *(f32*)(arg0 + 0x18) - *(f32*)(arg0 + 0x28);
    delta[3] = *(f32*)(arg0 + 0x1C) - *(f32*)(arg0 + 0x2C);
    *(f32*)(arg0 + 0x4) = interval - (negT - (f32)(n - 1) * interval);

    f32 o0 = *(f32*)(def + 0x3C);
    f32 o1 = *(f32*)(def + 0x40);
    f32 o2 = *(f32*)(def + 0x44);
    f32 o3 = *(f32*)(def + 0x48);
    bool offsetZero = o0 <= 0.0001f && o0 >= -0.0001f && o1 <= 0.0001f && o1 >= -0.0001f &&
                      o2 <= 0.0001f && o2 >= -0.0001f && o3 <= 0.0001f && o3 >= -0.0001f;
    if (!offsetZero) {
        f32 d[3];
        d[0] = *(f32*)(def + 0x2C);
        d[1] = *(f32*)(def + 0x30);
        d[2] = *(f32*)(def + 0x34);
        f32 d3 = *(f32*)(def + 0x38);
        f32 prev[3];
        f32 cur[3];
        FrameTransform((f32*)(arg0 + 0x40), d, prev);
        FrameTransform((f32*)(arg0 + 0x30), d, cur);
        f32 p0 = prev[0] + *(f32*)(arg0 + 0x20);
        f32 p1 = prev[1] + *(f32*)(arg0 + 0x24);
        f32 p2 = prev[2] + *(f32*)(arg0 + 0x28);
        f32 p3 = d3 + *(f32*)(arg0 + 0x2C);
        f32 c0 = cur[0] + *(f32*)(arg0 + 0x10);
        f32 c1 = cur[1] + *(f32*)(arg0 + 0x14);
        f32 c2 = cur[2] + *(f32*)(arg0 + 0x18);
        f32 c3 = d3 + *(f32*)(arg0 + 0x1C);
        delta[0] = c0 - p0;
        delta[1] = c1 - p1;
        delta[2] = c2 - p2;
        delta[3] = c3 - p3;
    }

    f32 scale;
    f32 ref = *(f32*)(def + 0x1E0);
    if (ref == 0.0f) {
        scale = 1.0f;
    } else {
        f32 dist2 = delta[2] * delta[2] + (delta[0] * delta[0] + delta[1] * delta[1]);
        if (dist2 < ref * ref) {
            scale = 1.0f;
        } else {
            f32 dist = 0.0f;
            if (dist2 > 0.0f) dist = (f32)sqrt((f64)dist2);
            scale = dist / ref;
            if (!(scale > 1.0f)) scale = 1.0f;
        }
    }

    s32 cnt = (s32)((f32)n * scale);
    s32 cap = *(s32*)(def + 0x1AC);
    if (cap > 0) {
        s32 live = *(s32*)(arg0 + 0x64);
        if (cnt + live > cap) cnt = cap - live;
    }
    if (cnt > 0x64) cnt = 0x64;
    if (cnt < 0) cnt = 0;
    if (cnt > 0) ParticleEffect_SpawnAlongSegment(arg0, cnt, arg1);  // arg1 (owner / fxMgr) is passed through unchanged

    f32 px = *(f32*)(arg0 + 0x10);
    *(f32*)(arg0 + 0x20) = px;
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x1C);
    *(f32*)(arg0 + 0x40) = *(f32*)(arg0 + 0x30);
    *(f32*)(arg0 + 0x44) = *(f32*)(arg0 + 0x34);
    *(f32*)(arg0 + 0x48) = *(f32*)(arg0 + 0x38);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x3C);
    if (*(s32*)(arg0 + 0x78) != 0) {
        f32 pos[3];
        pos[0] = px;
        pos[1] = *(f32*)(arg0 + 0x14);
        pos[2] = *(f32*)(arg0 + 0x18);
        EffectHandlePool_Find(gEffectHandlePool, *(s32*)(arg0 + 0x78), pos);
    }
}

}  // extern "C"
