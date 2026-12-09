#include "types.h"
#include "revolution.h"
#include "game/node_ref.h"
#include "game/part.h"
#include <string.h>
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void*        gEventMgr;       // 0x805FB6C8

extern "C" {
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

BOOL   ZoneIsLoaded(void* world, s32 zone);                                                     // 0x8012F408

void   NodePool_FreeItem(void* list, void* item);                                                     // 0x801EBA20

extern u8          gWorldState[];            // 0x803E6D00

s32   EventTargetAccepts(u8* sender, u32 id);                        // 0x801B9F14
}

extern "C" {
// 0x801B9CBC
// Event ring buffer filter: stores the callback at +0xC28, resets the output ring (+0x81C head,
// +0x820 tail, +0x824 count) and walks the input ring (64 slots of 16 bytes at +0x10, read index
// +4, write index +0xC). Each entry passing cb() is appended to the output ring at +0x828 (the
// head advances when it is full). Finally +0x824 = output tail and the read index is set to the
// write index.
void EventMgrFilterQueue(u8* mgr, BOOL (*cb)(void**)) {
    *(void**)(mgr + 0xC28) = (void*)cb;   // lint:ok callback slot
    u32 rd = *(u32*)(mgr + 4);
    *(u32*)(mgr + 0x824) = 0;
    *(u32*)(mgr + 0x820) = 0;
    *(u32*)(mgr + 0x81C) = 0;
    while (rd != *(u32*)(mgr + 0xC)) {
        u8* ent = mgr + 0x10 + rd * 16;
        rd++;
        if (rd == 0x40) rd = 0;
        if (cb((void**)ent) != 0) {
            u32 tail = *(u32*)(mgr + 0x820);
            u8* dst = mgr + 0x828 + tail * 16;
            u32 w0 = *(u32*)(ent + 0);
            u32 w1 = *(u32*)(ent + 4);
            u32 w2 = *(u32*)(ent + 8);
            u32 w3 = *(u32*)(ent + 12);
            tail++;
            *(u32*)(mgr + 0x820) = tail;
            if (tail == 0x40) *(u32*)(mgr + 0x820) = 0;
            if (*(u32*)(mgr + 0x820) == *(u32*)(mgr + 0x81C)) {
                u32 head = *(u32*)(mgr + 0x81C) + 1;
                *(u32*)(mgr + 0x81C) = head;
                if (head == 0x40) *(u32*)(mgr + 0x81C) = 0;
            }
            *(u32*)(dst + 0) = w0;
            *(u32*)(dst + 4) = w1;
            *(u32*)(dst + 8) = w2;
            *(u32*)(dst + 12) = w3;
        }
    }
    *(u32*)(mgr + 0x824) = *(u32*)(mgr + 0x820);
    *(u32*)(mgr + 4) = *(u32*)(mgr + 0xC);
}

// 0x801B9DD0
// Drains a 0x40-entry ring of 0x10-byte records at +0x81C: while the read index differs from the
// write index at +0x824, copies the record into the tail slot at +0x8, advances both indices and
// bumps the head at +0x4 when the tail catches it. Clears +0xC28 first.
void EventMgrRestoreQueue(u8* arg0) {
    u32 idx;

    idx = *(u32*)(arg0 + 0x81C);
    *(s32*)(arg0 + 0xC28) = 0;
    while (idx != *(u32*)(arg0 + 0x824)) {
        u8* src = arg0 + 0x81C + idx * 0x10;
        u8* dst;
        u8* dst2;
        u32 tail;

        idx += 1;
        if (idx == 0x40) {
            idx = 0;
        }
        tail = *(u32*)(arg0 + 0x8);
        dst = arg0 + tail * 0x10;
        tail += 1;
        *(u32*)(arg0 + 0x8) = tail;
        if (tail == 0x40) {
            *(u32*)(arg0 + 0x8) = 0;
        }
        if (*(u32*)(arg0 + 0x8) == *(u32*)(arg0 + 0x4)) {
            u32 head = *(u32*)(arg0 + 0x4) + 1;
            *(u32*)(arg0 + 0x4) = head;
            if (head == 0x40) {
                *(u32*)(arg0 + 0x4) = 0;
            }
        }
        dst2 = dst + 0x10;
        if (dst2 != NULL) {
            *(u32*)(dst2 + 0x0) = *(u32*)(src + 0xC);
            *(u32*)(dst2 + 0x4) = *(u32*)(src + 0x10);
            *(u32*)(dst2 + 0x8) = *(u32*)(src + 0x14);
            *(u32*)(dst2 + 0xC) = *(u32*)(src + 0x18);
        }
    }
}

// 0x801B9FA4
// Drains two 0x40-entry ring buffers (head at +4 / +0x410, tail at +0xC / +0x418, 16-byte entries)
// of the queue p, invoking cb(target, e[0x10], e[0x14], e[0x18], extra) for matching entries.
// The first ring matches entries whose target (+0xC) is `sender`; the second (only with a real sender)
// matches the sender's two ids at +0xF0/+0xF4 when EventTargetAccepts(sender, e[0x10]) is 0.
void EventMgrDispatchTo(u8* p, u8* sender, void (*cb)(u8*, s32, s32, s32, u8*), u8* extra) {
    u8* target = sender;
    u8* owner;
    if (sender == NULL) {
        target = extra;
        owner = extra;
    } else {
        owner = **(u8***)(sender + 0xa4);
    }
    if (cb == NULL) return;
    u32 head = *(u32*)(p + 0x4);
    u8* ring = p + 4;
    while (head != *(u32*)(ring + 0x8) && !(*(s32*)(owner + 0x28) & 0x200)) {
        u8* e = ring + head * 16;
        head++;
        if (head == 0x40) head = 0;
        if (*(u8**)(e + 0xc) == target) {
            cb(target, *(s32*)(e + 0x10), *(s32*)(e + 0x14), *(s32*)(e + 0x18), extra);
        }
    }
    if (sender == NULL) return;
    u32 id0 = *(u32*)(target + 0xf0);
    u32 id1 = *(u32*)(target + 0xf4);
    if (id0 == 0 && id1 == 0) return;
    u32 head2 = *(u32*)(p + 0x410);
    u8* ring2 = p + 0x410;
    while (head2 != *(u32*)(ring2 + 0x8)) {
        u8* e = ring2 + head2 * 16;
        head2++;
        if (head2 == 0x40) head2 = 0;
        u32 v = *(u32*)(e + 0xc);
        if (v == id0 || v == id1) {
            if (EventTargetAccepts(target, *(u32*)(e + 0x10)) == 0) {
                cb(target, *(s32*)(e + 0x10), *(s32*)(e + 0x14), *(s32*)(e + 0x18), extra);
            }
        }
    }
}

// 0x801BA108
// Checks the pending-event ring buffer (head +0x410, tail +0x418, 0x40 entries of 16 bytes)
// for an event matching the entity's ids (+0xEC/+0xF0/+0xF4) and flags the entity (+0x4)->0x20
// with 0x200 on the first match.
void EventMgrFlushFor(u8* arg0, u8* arg1) {
    u32 idB = *(u32*)(arg1 + 0xF0);
    u32 idA = *(u32*)(arg1 + 0xEC);
    u32 idC = *(u32*)(arg1 + 0xF4);
    if (idB == 0 && idC == 0) return;
    u32 head = *(u32*)(arg0 + 0x410);
    u32 tail = *(u32*)(arg0 + 0x418);
    while (head != tail) {
        u8* ent = arg0 + 0x410 + head * 16;
        head++;
        if (head == 0x40) head = 0;
        if ((*(u32*)(ent + 0x10) == idA && *(u32*)(ent + 0xC) == idB) || *(u32*)(ent + 0xC) == idC) {
            u8* ctl = *(u8**)(arg1 + 0x4);
            *(s32*)(ctl + 0x20) = *(s32*)(ctl + 0x20) | 0x200;
            return;
        }
    }
}

// 0x801BA4B4
// Ticks the delayed-event list: counts each entry's timer (+0x14) down by dt; at zero it sends
// the event (if the target's zone is still loaded) and either removes the entry or re-arms the
// timer with its repeat interval (+0x18); entries with a dead target are removed.
void EventMgrTick(void* mgr, f32 dt) {
    u8* link = *(u8**)(*(u8**)mgr + 0x14);
    u8* it = link != NULL ? link + 8 : NULL;
    while (it != NULL) {
        u8* nextLink = *(u8**)(it - 4);
        u8* next = nextLink != NULL ? nextLink + 8 : NULL;
        f32 t = *(f32*)(it + 0x14) - dt;
        *(f32*)(it + 0x14) = t;
        if (t <= 0.0f) {
            if (*(void**)(it + 0x0) != NULL && ZoneIsLoaded(gWorldState, *(s32*)(it + 0x4))) {
                EventSend(gEventMgr, *(void**)(it + 0x0), NULL, *(u32*)(it + 0x8), *(s32*)(it + 0xC),
                          *(s32*)(it + 0x10), 1, 0);
                f32 repeat = *(f32*)(it + 0x18) - 0.0f;
                if (repeat > -0.0001f && repeat < 0.0001f) {
                    NodePool_FreeItem(*(void**)mgr, it);
                } else {
                    *(f32*)(it + 0x14) = *(f32*)(it + 0x18);
                }
            } else {
                NodePool_FreeItem(*(void**)mgr, it);
            }
        }
        it = next;
    }
}
}

extern "C" {
// 0x801B9F14
// Returns 1 when the object at +0x4 may be used for arg1. Sets flag 0x200 on the first match and
// returns 1. Otherwise, when the pointer at +0xA4 holds a non-zero word, returns the inverse of the
// active flag, or 1 when the flag 0x100 or 0x400 is set. Returns 1 otherwise.
s32 EventTargetAccepts(u8* arg0, u32 arg1) {
    u8* obj;
    s32 flags;
    s32 r7;
    s32* p;

    if (arg0 == NULL) {
        return 1;
    }
    obj = *(u8**)(arg0 + 0x4);
    flags = *(s32*)(obj + 0x20);
    r7 = flags & 0x100;
    if (r7 != 0 && !(flags & 0x200) && arg1 == *(u32*)(arg0 + 0xEC)) {
        *(s32*)(obj + 0x20) = flags | 0x200;
        return 1;
    }
    p = *(s32**)(arg0 + 0xA4);
    if (p != NULL && *p != 0) {
        if (r7 != 0) {
            return 1;
        }
        if (flags & 0x400) {
            return 1;
        }
        return (flags & 1) ^ 1;
    }
    return 1;
}
}
