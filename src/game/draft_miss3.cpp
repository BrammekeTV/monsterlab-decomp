// Miscellaneous functions from the third "missing" draft batch: logging stub, zone lookup,
// effect list removal, exploration pause/unpause, path exits, heap alloc/free, save options.
#include <stdint.h>

#include "types.h"
#include "game/part.h"

typedef s32 (*VFnThisS32)(void*);

extern "C" {

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

BOOL  PathAtWaypoint(void* p);                                    // 0x800D56E0

s32   fn_80160BD4(u8* mgr, s32 a, u8* item, void* c, u8* link);   // 0x80160BD4

void  EffectItem_Detach(u8* item, u8* mgr);                             // 0x801C7E9C

void  NodePool_FreeItem(void* list, void* item);                        // 0x801EBA20

// Defined in save.cpp with C++ linkage (r6 = 1 is also passed to the Read/Write calls, unused).
}
extern "C++" {

}
extern "C" {
extern "C++" void* gEventMgr;      // 0x805FB6C8

extern u8   gGame[];               // 0x803B53A0

extern u8   gParticleEffectMgr[];        // 0x8047C760 (effect manager)

}

extern "C" {

// 0x800D675C
// Takes exit `exit` (clamped to 0..3) of the junction the follower stands at, if that exit exists and
// is not blocked (blocked exits are allowed when allowBlocked is set). Returns TRUE when taken.
BOOL PathTakeExit(void* path, s32 exit, s32 allowBlocked) {
    s32 e = exit < 0 ? 0 : (exit > 3 ? 3 : exit);
    u8* node = *(u8**)path;
    u8* junction = *(u8**)(node + 0x14);
    u32 mask = 0;
    if (junction != NULL) {
        for (s32 i = 0; i < 4; i++) {
            if (*(s32*)(junction + 0x4 + i * 4) != 0 &&
                (*(s32*)(junction + 0x24 + i * 4) == 0 || allowBlocked != 0)) {
                mask |= 1u << i;
            }
        }
    }
    if (((1u << e) & mask) == 0) return 0;

    u8* from = *(u8**)(node + 0x14);
    u8* target = *(u8**)(from + e * 4 + 0x4);
    *(u8**)(node + 0x10) = target;
    if (from == *(u8**)(target + 0x4)) {
        *(u8*)(*(u8**)path + 0x4) = 1;
        *(s32*)(*(u8**)path + 0xC) = 0;
    } else {
        *(u8*)(*(u8**)path + 0x4) = 0;
        *(s32*)(*(u8**)path + 0xC) = *(s32*)(target + 0xD8) - 1;
    }
    *(u8**)(*(u8**)path + 0x14) = NULL;
    return 1;
}

// 0x800F6BBC
// Sends the resume event to every exploration character with flag 0x10: the "move on" event when
// it has no path or is not at a waypoint, the "wait" event when it has a path but is not at one.
void UnPauseAllExplorationCharacters(void) {
    u8** slot = (u8**)(gGame + 0x140);
    for (s32 i = 0; i < 0x20; i++, slot++) {
        u8* ch = *slot;
        if (ch != NULL && (*(VFnThisS32*)(*(u8**)ch + 0x4C))(ch) == 0) {
            u8* c = *slot;
            if (*(u32*)(*(u8**)(c + 0x4) + 0x1C) & 0x10) {
                u8* path = *(u8**)(c + 0xA00);
                if (path != NULL && PathAtWaypoint(path) != 0) {
                    EventSend(gEventMgr, *slot, NULL, 0x33EE55C6u, 0, 0, 0, 0);
                } else if (path != NULL) {
                    EventSend(gEventMgr, *slot, NULL, 0xF4D7ABu, 0, 0, 0, 0);
                } else {
                    EventSend(gEventMgr, *slot, NULL, 0x33EE55C6u, 0, 0, 0, 0);
                }
            }
        }
    }
}

// 0x8016195C
// Takes a free 0xD8-byte slot from the free list (head index at +0x3600, next link at +0xC8),
// fills it in and starts it via fn_80160BD4. On failure the slot goes back on the free list
// (its generation +0xC0 bumped by 0x40). Returns the slot's generation on success, else 0.
s32 FrameFx_StartEffect(u8* mgr, s32 a, s32 b, void* c) {
    s32 head = *(s32*)(mgr + 0x3600);
    u8* item;
    if (head < 0) {
        item = NULL;
    } else {
        item = mgr + head * 0xD8;
        *(s32*)(mgr + 0x3600) = *(s32*)(item + 0xC8);
    }
    if (item == NULL) return 0;
    *(s32*)(item + 0xC4) = a;
    *(s32*)(item + 0xC8) = 0;
    *(s32*)(item + 0xCC) = b;
    *(s32*)(item + 0xD0) = 1;
    *(u8*)(item + 0xD4) = 0;
    if (fn_80160BD4(mgr, a, item, c, item + 0xC8) == 0) {
        s32 gen = *(s32*)(item + 0xC0) + 0x40;
        *(s32*)(item + 0xC0) = gen;
        *(s32*)(item + 0xD0) = 0;
        *(s32*)(item + 0xC8) = *(s32*)(mgr + 0x3600);
        *(s32*)(mgr + 0x3600) = gen & 0x3F;
        return 0;
    }
    return *(s32*)(item + 0xC0);
}

// 0x801C849C
// Like ParticleEffectMgr_ReleaseGroup, but only notifies members whose definition flag (bit 8 of +0x1A8) is set, and
// instead of dropping the group it marks it finished (+8) and flags each member with 4.
void fn_801C849C(u8* mgr, u8* item) {
    if (*(u8*)(item + 0x8) != 0) return;
    for (s32 i = 0; i < *(s32*)(item + 0xC); i++) {
        u8* m = *(u8**)(item + 0x14 + i * 4);
        if (m != NULL && ((*(u32*)(*(u8**)(m + 0x5C) + 0x1A8) >> 8) & 1)) EffectItem_Detach(m, mgr);
    }
    if (*(u8*)(item + 0x8) != 0) return;
    s32* link = *(s32**)(item + 0x0);
    if (link != NULL) {
        *link = 0;
        *(s32**)(item + 0x0) = NULL;
    }
    for (s32 i = 0; i < *(s32*)(item + 0xC); i++) {
        u8* m = *(u8**)(item + 0x14 + i * 4);
        if (m != NULL) *(s32*)(m + 0x68) = 0;
    }
    *(u8*)(item + 0x8) = 1;
    for (s32 i = 0; i < *(s32*)(item + 0xC); i++) {
        u8* m = *(u8**)(item + 0x14 + i * 4);
        if (m != NULL) *(u32*)m |= 4;
    }
    NodePool_FreeItem(*(void**)(mgr + 0xC), item);
    *(s32*)(mgr + 0x0) = *(s32*)(mgr + 0x0) - 1;
}

}  // extern "C"
