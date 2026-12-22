// Misc. game code (script callbacks, part UI image, book screen switch, particles, path
// helpers, voice SFX, PlayAnim tail calls). Original: 0x8010FB48-0x8010FF78 (sound/book),
// 0x8013A654-0x8013F394 (friend list / screen helpers), 0x800D5724-0x800D648C (path),
// 0x800F1E3C (part UI image), 0x80174FF0 (particles), 0x8020E7B4 (part slot name),
// 0x801C71EC (zone check), 0x80103788-0x801037D8 (PlayAnim tail calls).
#include "types.h"
#include <string.h>
#include "game/part.h"
#include "game/character.h"

extern void*       gLab;                      // 0x805FBBC8

extern u8          gSgPassTypeFuncs[];            // 0x80348F38 (particle dispatch table)

extern "C" {
#include "game/script_callbacks.h"

}

extern "C" {

void   AnimTrack_Advance(void* sys, f32 dt);
s32    NodeGraphFindExitToNode(PathFollower* p, u8* cur, s32 node, s32 a);

// 0x80174FF0
// Calls AnimTrack_Advance on the system's list, then for every element of the list at +0x7C calls
// the dispatch entry gSgPassTypeFuncs[sys->type].unk24 with (sys+8, element word, element+8, offset, dt).
void ParticleSystemUpdateExtra(u8* sys, f32 dt) {
    AnimTrack_Advance(*(void**)(sys + 0x7C), dt);
    s32 i = 0;
    while (i < *(s32*)(*(u8**)(sys + 0x7C) + 0x10)) {
        u8* list = *(u8**)(sys + 0x7C);
        s32 off = i * *(s32*)(list + 0x18);
        u8* elem = list + *(s32*)(list + 0x8) + off;
        s32 type = *(u8*)(sys + 0xC);
        typedef void (*ParticleElemFn)(s32 sysField, s32 elemA, s32 elemB, s32 off, f32 dt);
        ParticleElemFn fn = (ParticleElemFn)(uintptr_t)*(u32*)(gSgPassTypeFuncs + type * 4 + 0x24);
        fn(*(s32*)(sys + 0x8), *(s32*)elem, *(s32*)(elem + 0x8), off, dt);
        i += 1;
    }
}

// 0x800D648C
// Resets the path visit table (0x3FC bytes at +4), marks +0x400, copies the path's first
// node word to +4, and searches from the path's first node unless it already is `node`.
s32 PathFindNode(PathFollower* p, s32 node, int a) {
    u8* pu = (u8*)p;
    if (node == 0) return -1;
    memset(pu + 4, 0, 0x3FC);
    *(s32*)(pu + 0x400) = 1;
    u8* st = *(u8**)pu;
    *(s32*)(pu + 4) = *(s32*)(st + 0x14);
    u8* cur = *(u8**)(st + 0x14);
    if (cur != NULL && *(u32*)cur != (u32)node) {
        return NodeGraphFindExitToNode(p, cur, node, a);
    }
    return -1;
}

}  // extern "C"
