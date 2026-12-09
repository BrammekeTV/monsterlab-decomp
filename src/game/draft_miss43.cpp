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

BOOL   Task_IsValidId(u8* base, u16* id);                                // 0x801E7460
void   TaskList_AddHead(u8* out, u8* slot, u8* obj, u8* anim);             // 0x801E86FC
s32    fn_801E9678(void* list, void* handle);                         // 0x801E9678
void*  TaskList_FindByKey(void* p, u32 hash, s32 size);                      // 0x801E9D18
void   fn_801EB568(u8* p, s32 a, const f32* v3, s32 b, const f32* v4, f32 f);   // 0x801EB568
s32 fn_801EB5B0(u8* arg0, u8* arg1);                                             // 0x801EB5B0 (animation callback)

extern u8*  lbl_805FB8D8;           // 0x805FB8D8 (animation slot table, 0x80 bytes per entry)

}

static const u32 kHashFollowWaypointPath = 0x80B4120Fu;   // "FollowWaypointPath"
static const u32 kHashPause              = 0x20CE505Du;   // "PAUSe"

static const u32 kHashWaypointAnim       = 0x9028DA4Eu;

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

// 0x801B8B3C
// Pauses the FollowWaypointPath animation of the object: finds its slot, queues the PAUSe
// handle, then fills a fresh animation record from the object's position and orientation and
// runs TaskList_AddHead on it, then sets bits 0x10000000, 0x8000 and 0x4000 in the flags at def+0x20.
void PauseFollowingWaypointPath(void* a0, f32 a1) {
    u8* obj = (u8*)a0;
    u8* follow = (u8*)TaskList_FindByKey(obj + 0xFC, kHashFollowWaypointPath, 0x70);
    if (follow == NULL) return;
    u16 id = *(u16*)(follow + 0x7C);
    u8* tbl = lbl_805FB8D8;
    u16 idCopy = id;
    u8* slot;
    if (Task_IsValidId(tbl, &idCopy) != 0) {
        slot = tbl + ((id & 0xFF) << 7);
    } else {
        slot = NULL;
    }
    u8 anim[0x80];
    memset(anim, 0, 0x64);
    *(s32*)(anim + 0x64) = 0;
    *(s32*)(anim + 0x68) = 0;
    *(void**)(anim + 0x6C) = (void*)&fn_801EB5B0;   // lint:ok callback slot (32-bit on the GC layout)
    *(f32*)(anim + 0x70) = 0.0f;
    *(s32*)(anim + 0x74) = 0;
    *(u16*)(anim + 0x78) = 0xFFFF;
    *(u16*)(anim + 0x7A) = 0xFFFF;
    *(u16*)(anim + 0x7C) = 0xFFFF;
    *(u8*)(anim + 0x7E) = 0;
    *(u8*)(anim + 0x7F) = 0;
    u8* pause = (u8*)TaskList_FindByKey(slot, kHashPause, 0xF8);
    if (pause != NULL) {
        u16 handle = *(u16*)(pause + 0x7C);
        fn_801E9678(slot, &handle);
    }
    u8* wp = (u8*)TaskList_FindByKey(slot, kHashWaypointAnim, 0x78);
    if (wp == NULL) return;
    f32 v4[4];
    f32 v3[3];
    u8* def = *(u8**)(obj + 0x4);
    v4[0] = *(f32*)(def + 0xC);
    v4[1] = *(f32*)(def + 0x10);
    v4[2] = *(f32*)(def + 0x14);
    v4[3] = *(f32*)(def + 0x18);
    def = *(u8**)(obj + 0x4);
    v3[0] = *(f32*)(def + 0x0);
    v3[1] = *(f32*)(def + 0x4);
    v3[2] = *(f32*)(def + 0x8);
    fn_801EB568(anim, *(s32*)(wp + 0x1C), v3, *(s32*)(wp + 0x2C), v4, a1);
    u8 result[0x10];
    TaskList_AddHead(result, slot, obj, anim);
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
}

}  // extern "C"
