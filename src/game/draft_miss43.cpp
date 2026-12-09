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

}

extern "C" {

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
