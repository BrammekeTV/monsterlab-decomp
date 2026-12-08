// Engine functions in 0x801E86FC-0x801EC080: effect-pool list insertion (head / tail) and the
// per-frame matrix + effect-slot update of an attached-effect manager.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void  fn_801E93EC(u8* list, u8* entry);                          // 0x801E93EC
void* memset(void* p, int c, unsigned long n);
void* memcpy(void* d, const void* s, unsigned long n);

extern u8* lbl_805FB8D8;         // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C, generation counter at +0x8380)
}

typedef u8 (*PoolCb)(u8* self, void* arg, f32 dt);

// Pool entry for a handle (low byte = slot, high byte = generation), without checking that the
// slot still carries that handle. NULL when the handle is invalid.
static u8* PoolRec(u8* pool, u16 h) {
    u32 idx = h & 0xFF;
    if (idx < 0xFF && (h & 0xFF00) != 0) return pool + (idx << 7);
    return NULL;
}

// Same, but also requires the slot to still carry exactly this handle.
static u8* PoolRecChecked(u8* pool, u16 h) {
    u32 idx = h & 0xFF;
    if (idx < 0xFF && (h & 0xFF00) != 0 && *(u16*)(pool + (idx << 7) + 0x7C) == h) return pool + (idx << 7);
    return NULL;
}

// Returns the pool slot named by e's own handle to the free list (clears the record).
static void PoolFree(u8* pool, u8* e) {
    e[0x7F] = 0x80;
    u16 h = *(u16*)(e + 0x7C);
    if (PoolRecChecked(pool, h) != NULL) {
        u8* t = pool + ((u32)(h & 0xFF) << 7);
        memset(t, 0, 0x64);
        *(s32*)(t + 0x64) = 0;
        *(s32*)(t + 0x68) = 0;
        *(s32*)(t + 0x6C) = 0;
        *(f32*)(t + 0x70) = 0.0f;
        *(u16*)(t + 0x78) = 0xFFFF;
        *(u16*)(t + 0x7A) = 0xFFFF;
        *(u16*)(t + 0x7C) = 0xFFFF;
        *(u8**)(t + 0x74) = NULL;
        t[0x7E] = 0;
        t[0x7F] = 0;
        if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
            s32 n = *(s32*)(pool + 0x837C) + 1;
            *(s32*)(pool + 0x837C) = n;
            *(s32*)(pool + n * 4 + 0x7F80) = (s32)(u8)h;
        }
    }
}

// Pool is full: scans all in-use entries and frees the stale ones (handle index does not match its
// slot, no owner list and not freshly allocated, or no longer linked in its owner list).
static void PoolReclaim(u8* pool) {
    u8* e = pool;
    for (s32 i = 0; i < 0xFF; i++) {
        u8 st = e[0x7F];
        if (st != 0) {
            u16 h = *(u16*)(e + 0x7C);
            s32 stale;
            if (i != (s32)(u8)h) {
                stale = 1;
            } else {
                u16* owner = *(u16**)(e + 0x74);
                if (owner == NULL) {
                    stale = (st != 1) ? 1 : 0;
                } else {
                    u8* self = PoolRec(lbl_805FB8D8, h);
                    s32 found = 0;
                    if (self != NULL) {
                        u8* cur = PoolRec(lbl_805FB8D8, *owner);
                        while (cur != NULL) {
                            if (cur == self) {
                                found = 1;
                                break;
                            }
                            cur = PoolRecChecked(lbl_805FB8D8, *(u16*)(cur + 0x78));
                        }
                    }
                    stale = (found == 0) ? 1 : 0;
                }
            }
            if (stale != 0) PoolFree(pool, e);
        }
        e += 0x80;
    }
}

// Takes a slot off the free list and returns its fresh handle (generation 1..0xFF in the high byte).
static u16 PoolPop(u8* pool) {
    s32 gen = *(s32*)(pool + 0x8380);
    u8* top = pool + *(s32*)(pool + 0x837C) * 4;
    s32 idx = *(s32*)(top + 0x7F80);
    *(s32*)(top + 0x7F80) = -1;
    s32 g2 = *(s32*)(pool + 0x8380) + 1;
    *(s32*)(pool + 0x8380) = g2;
    *(s32*)(pool + 0x837C) = *(s32*)(pool + 0x837C) - 1;
    if (g2 > 0xFF) *(s32*)(pool + 0x8380) = 1;
    u16 h = (u16)(((gen & 0xFF) << 8) | (idx & 0xFF));
    u8* e = pool + (idx << 7);
    *(u16*)(e + 0x7C) = h;
    e[0x7F] = 1;
    return h;
}

// Shared body of TaskList_AddHead / TaskList_AddTail: allocates a pool entry from the template `tmpl`
// (an effect record: 0x64 bytes of data, owner at +0x68, callback at +0x6C, time at +0x70),
// links it into the list at the head or the tail, runs its callback once, and writes the handle
// to *out (0xFFFF when no entry could be allocated).
static void PoolSpawn(u16* out, u8* list, void* owner, u8* tmpl, s32 atTail) {
    *(s32*)(list + 8) = *(s32*)(list + 8) + 1;
    u16 h = 0xFFFF;
    if (*(PoolCb*)(tmpl + 0x6C) != NULL) {
        u8* pool = lbl_805FB8D8;
        if (*(s32*)(pool + 0x837C) < 0) {
            PoolReclaim(pool);
        }
        if (*(s32*)(pool + 0x837C) >= 0) {
            h = PoolPop(pool);
        } else {
            h = 0xFFFF;
        }
    }

    u8* e = PoolRec(lbl_805FB8D8, h);
    if (e != NULL) {
        memcpy(e, tmpl, 0x64);
        *(u32*)(e + 0x64) = *(u32*)(tmpl + 0x64);
        *(u32*)(e + 0x68) = *(u32*)(tmpl + 0x68);
        *(u32*)(e + 0x6C) = *(u32*)(tmpl + 0x6C);
        *(f32*)(e + 0x70) = *(f32*)(tmpl + 0x70);
        e[0x7E] = tmpl[0x7E];
        e[0x7F] = tmpl[0x7F];
        *(u8**)(e + 0x74) = list;
    }
    if (e == NULL) {
        *out = 0xFFFF;
        *(s32*)(list + 8) = *(s32*)(list + 8) - 1;
        return;
    }

    *(void**)(e + 0x68) = owner;
    u16 link = *(u16*)(list + (atTail ? 2 : 0));
    if (PoolRec(lbl_805FB8D8, link) == NULL) {
        // list was empty
        u16 nh = *(u16*)(e + 0x7C);
        *(u16*)(list + 2) = nh;
        *(u16*)(list + 0) = nh;
    } else {
        u8* r = PoolRec(lbl_805FB8D8, link);
        if (atTail) {
            *(u16*)(r + 0x78) = *(u16*)(e + 0x7C);
            *(u16*)(e + 0x7A) = *(u16*)(r + 0x7C);
            *(u16*)(list + 2) = *(u16*)(e + 0x7C);
        } else {
            *(u16*)(r + 0x7A) = *(u16*)(e + 0x7C);
            *(u16*)(e + 0x78) = *(u16*)(r + 0x7C);
            *(u16*)(list + 0) = *(u16*)(e + 0x7C);
        }
    }
    *(u16*)(list + 4) = (u16)(*(u16*)(list + 4) + 1);
    e[0x7F] = 8;
    s32 res = 3;
    if (*(PoolCb*)(e + 0x6C) != NULL) {
        *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + 0.0f;
        res = (*(PoolCb*)(e + 0x6C))(e, *(void**)(e + 0x68), 0.0f);
        e[0x7E] = (u8)res;
    }
    if (res == 3) {
        if (e[0x7F] != 0x80) {
            e[0x7F] = 0x40;
            if (*(PoolCb*)(e + 0x6C) != NULL) {
                *(f32*)(e + 0x70) = *(f32*)(e + 0x70) + 0.0f;
                e[0x7E] = (*(PoolCb*)(e + 0x6C))(e, *(void**)(e + 0x68), 0.0f);
            }
            e[0x7F] = 0x80;
        }
        if (*(u16*)(list + 6) & 1) {
            *(u16*)(list + 6) = *(u16*)(list + 6) | 2;
        } else {
            fn_801E93EC(list, e);
        }
    } else {
        e[0x7F] = 0x10;
    }
    *out = *(u16*)(e + 0x7C);
    *(s32*)(list + 8) = *(s32*)(list + 8) - 1;
}

extern "C" {

// 0x801E86FC
// Allocates an effect-pool entry from the template `tmpl` and links it at the HEAD of the entry
// list `list` (head at +0, tail at +2, count at +4, flags at +6, busy counter at +8), runs its
// callback once and stores the new handle in *out (0xFFFF on failure).
void TaskList_AddHead(void* out, void* list, void* owner, void* tmpl) {
    PoolSpawn((u16*)out, (u8*)list, owner, (u8*)tmpl, 0);
}

// 0x801E8D74
// Same as TaskList_AddHead but appends the new entry at the TAIL of the list.
void TaskList_AddTail(void* out, void* list, void* owner, void* tmpl) {
    PoolSpawn((u16*)out, (u8*)list, owner, (u8*)tmpl, 1);
}

}  // extern "C"
