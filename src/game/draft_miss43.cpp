// Missing functions batch 43: sound/animation script callbacks (PlayStrikeSoundFX, PlayInjuredAnimation,
// PlaySustainedAnimation, PlayMovie, ...), positional camera shake, waypoint-path pause, path search,
// particle emitter transform.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"
#include "game/character.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32    NodeGraphFindExitToNode(PathFollower* p, u8* cur, s32 node, s32 a);        // 0x800D5FDC
s32    NodeGraphFindExitToward(PathFollower* p, u8* cur, s32 node, s32 a);        // 0x800D61D8
void   AnimTrack_Advance(void* sys, f32 dt);                                        // 0x8016A64C

}

extern "C" {

// 0x80174DF4
// Builds the emitter's 3x4 UV transform in params from five keyframe floats of the emitter's
// data (angle in degrees, then four scale/offset values); the first argument is unused.
void ParticleEmitterUpdate(u8* system, void* emitter, void* params, f32 dt) {
    u8* e = (u8*)emitter;
    u8* out = (u8*)params;
    AnimTrack_Advance(e, dt);
    u8* base = e + *(s32*)(e + 0x8);
    s32 stride = *(s32*)(e + 0x18);
    f32 v0 = *(f32*)(base + 0x8);
    f32 angle = 1.5707964f * (0.011111111f * v0);
    f32 v1 = *(f32*)(base + stride + 0x8);
    f32 v2 = *(f32*)(base + stride * 2 + 0x8);
    f32 v3 = *(f32*)(base + stride * 3 + 0x8);
    f32 v4 = *(f32*)(base + stride * 4 + 0x8);
    f32 c = cosf(angle);
    f32 s = sinf(angle);
    f32 nc = -c;
    f32 ns = -s;
    f32 m00 = c * v1;
    f32 m03 = s * v2;
    f32 hs = 0.5f * s;
    f32 m01 = ns * v1;
    f32 m10 = c * v2;
    f32 t = ((0.5f * nc) + (c * v3)) + (ns * v2);
    f32 m21 = 0.5f + (hs + ((ns * v4) + t));
    f32 u = (hs + (ns * v3)) + (nc * v2);
    f32 m22 = 0.5f + ((0.5f * c) + ((nc * v4) + u));
    *(f32*)(out + 0x0) = m00;
    *(f32*)(out + 0x8) = 0.0f;
    *(f32*)(out + 0xC) = m03;
    *(f32*)(out + 0x14) = 0.0f;
    *(f32*)(out + 0x18) = 0.0f;
    *(f32*)(out + 0x1C) = 0.0f;
    *(f32*)(out + 0x20) = 1.0f;
    *(f32*)(out + 0x2C) = 0.0f;
    *(f32*)(out + 0x4) = m01;
    *(f32*)(out + 0x10) = m10;
    *(f32*)(out + 0x24) = m21;
    *(f32*)(out + 0x28) = m22;
}

// 0x800D6534
// Starts a path search from p's current node toward the node of `other`. Gives -1 when other is
// missing, p has no node, both are at the same position, or no target node is known.
s32 PathFindToward(PathFollower* p, PathFollower* other, int a) {
    u8* pu = (u8*)p;
    if (other == NULL) return -1;
    u8* st = *(u8**)pu;
    u8* ost = *(u8**)other;
    f32 dx = *(f32*)(st + 0x18) - *(f32*)(ost + 0x18);
    f32 dy = *(f32*)(st + 0x1C) - *(f32*)(ost + 0x1C);
    f32 dz = *(f32*)(st + 0x20) - *(f32*)(ost + 0x20);
    if (*(s32*)(st + 0x14) == 0) return -1;
    BOOL samePos = FALSE;
    if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f &&
        dz <= 0.0001f && dz >= -0.0001f) {
        samePos = TRUE;
    }
    if (samePos) return -1;
    s32* targetNode = *(s32**)(ost + 0x14);
    if (targetNode != NULL) {
        s32 node = *targetNode;
        if (node == 0) return -1;
        memset(pu + 4, 0, 0x3FC);
        *(s32*)(pu + 0x400) = 1;
        *(s32*)(pu + 4) = *(s32*)(*(u8**)pu + 0x14);
        u8* cur = *(u8**)(*(u8**)pu + 0x14);
        if (cur != NULL && *(u32*)cur != (u32)node) {
            return NodeGraphFindExitToNode(p, cur, node, a);
        }
        return -1;
    }
    // No node on the target: search with the node id from the target's alternate list at +0x10.
    memset(pu + 4, 0, 0x3FC);
    *(s32*)(pu + 0x400) = 1;
    *(s32*)(pu + 4) = *(s32*)(*(u8**)pu + 0x14);
    u8* ost2 = *(u8**)other;
    BOOL hasAlt = FALSE;
    if (*(s32*)(ost2 + 0x14) == 0) {
        hasAlt = TRUE;
        if (*(s32*)(ost2 + 0x10) == 0) hasAlt = FALSE;
    }
    u8* cur = *(u8**)(*(u8**)pu + 0x14);
    s32 node = 0;
    if (hasAlt) node = **(s32**)(ost2 + 0x10);
    return NodeGraphFindExitToward(p, cur, node, a);
}

}  // extern "C"
