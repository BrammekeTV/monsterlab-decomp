#include "types.h"
#include "engine/engine.h"
#include "engine/math.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "game/part.h"
#include <math.h>
#include "port/port.h"
#include "engine/rend.h"
#include <stdlib.h>
#include "game/node_ref.h"
#include "game/character.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8   gSgPassTypeFuncs[];     // 0x80348F38 (dispatch table)

typedef s32 (*QueryFn)(void* obj, s32 what);

void  TaskList_UnlinkEntry(u8* list, u8* entry);                          // 0x801E93EC



extern u8* gTaskTable;         // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C, generation counter at +0x8380)
}

typedef u8 (*PoolCb)(u8* self, void* arg, f32 dt);

extern "C" {
extern f32 lbl_805FFB68;                                 // 0x805FFB68

extern f32 lbl_805FFB6C;                                 // 0x805FFB6C

extern f32 lbl_805FFB70;                                 // 0x805FFB70

typedef u8* (*VFn)(u8*);

extern f32  lbl_80600098;       // 0x80600098 (0.0f)

typedef void (*StoreFn)(void* obj, s32 what, s32 bits);
}

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

// Callback stored in gScriptFuncs[i].fn used by the interpolation tasks: (value, user data, task).
typedef void (*TaskValueFn)(void* value, void* arg, void* task);

extern "C" {
u8*    WaypointRef_GetRecord(u8* key);                                             // 0x801C6BCC

void   ZoneRefList_PickNext(u8* out, u8* rec, u8* color, s32 a);                  // 0x801C6C80

s32    PathFollower_SetupInterpTasks(u8* task, f32 t);                                     // 0x801EAFA4

extern ScriptFunc gScriptFuncs[];          // 0x80484230

extern f32  lbl_80600028;                  // 0x80600028 (0.0)

extern f32  lbl_8060002C;                  // 0x8060002C (0.0001)

extern f32  lbl_80600030;                  // 0x80600030 (-0.0001)

extern f32  lbl_80600034;                  // 0x80600034 (1.0)

u32 StringHash(const char* s);                                 // 0x801EB704

BOOL ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

s32 TaskList_RemoveHandle(void* list, void* handle);                     // 0x801E9678

void* TaskList_FindByKey(void* p, u32 hash, s32 size);                // 0x801E9D18

// Globals.
extern u8 gWorldState[];                 // 0x803E6D00

s32   NodeRef_Resolve(u8* ref);                                        // 0x801EDF58 (current zone index)

f32 NodeRef_GetFloat(u8* obj);                    // 0x801EDD00

void NodeRef_GetPosition(f32* out, u8* a1);          // 0x801ED788
}

typedef void (*OverlayFn)(void*, s32, u32);   // overlay table (gSgPassTypeFuncs) +0x24: (target, id, float bits)

extern "C" {
extern const char gStrFadeToOverlayAlphaTask[];       // 0x80383E58 ("FadeToOverlayAlphaTask")

extern s8    lbl_805FB6C1;              // 0x805FB6C1 (hash cached flag)

extern u32   gHashFadeToOverlayAlphaTask;              // 0x80601104 (cached "FadeToOverlayAlphaTask" hash)

s32 fn_801B8184(u8* p, u8* a4);                                      // 0x801B8184 (stored as callback)

extern u8  gHashMoveEntityTaskCached;                                      // 0x805FB6C0 (MoveEntityTask hash cached flag)

extern u32 gHashMoveEntityTask;                                      // 0x80601100 (cached MoveEntityTask hash)
}

typedef u8* (*GetObjFn)(u8* obj);

typedef u8* (*VFnRetPtr)(u8*);

extern "C" {
void*  EntityHandle_Resolve(void* anim, s32 a);                             // 0x801B7198
}

extern "C" s32 TriggerDoAction(void*, void*, void*);

extern "C" {
s32 FadeToOverlayAlphaTask_Callback(u8* arg0, u8* arg1, f32 farg0);  // 0x801B7E7C

s32 FadeToOverlayAlphaTask_Update(u8* arg0, u8* arg1, f32 farg0);  // 0x801B7F40

s32 BounceAlphaTask_Step(u8* arg0, f32 dt);  // 0x801F1EB0

s32 TweenTask_Step(u8* arg0, f32 dt);  // 0x801F2118
}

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
                    u8* self = PoolRec(gTaskTable, h);
                    s32 found = 0;
                    if (self != NULL) {
                        u8* cur = PoolRec(gTaskTable, *owner);
                        while (cur != NULL) {
                            if (cur == self) {
                                found = 1;
                                break;
                            }
                            cur = PoolRecChecked(gTaskTable, *(u16*)(cur + 0x78));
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
        u8* pool = gTaskTable;
        if (*(s32*)(pool + 0x837C) < 0) {
            PoolReclaim(pool);
        }
        if (*(s32*)(pool + 0x837C) >= 0) {
            h = PoolPop(pool);
        } else {
            h = 0xFFFF;
        }
    }

    u8* e = PoolRec(gTaskTable, h);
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
    if (PoolRec(gTaskTable, link) == NULL) {
        // list was empty
        u16 nh = *(u16*)(e + 0x7C);
        *(u16*)(list + 2) = nh;
        *(u16*)(list + 0) = nh;
    } else {
        u8* r = PoolRec(gTaskTable, link);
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
            TaskList_UnlinkEntry(list, e);
        }
    } else {
        e[0x7F] = 0x10;
    }
    *out = *(u16*)(e + 0x7C);
    *(s32*)(list + 8) = *(s32*)(list + 8) - 1;
}

extern "C" {
// Clears the 0x80-byte overlay-tween descriptor and sets the common defaults: update callback at
// +0x6C, 0xFFFF handles at +0x78/+0x7A/+0x7C.
static void ShaderTweenDescInit(u8* d, void (*cb)(void)) {
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    memset(d, 0, 0x64);
    *(u32*)(d + 0x64) = 0;
    *(s32*)(d + 0x68) = 0;
    *(f32*)(d + 0x70) = 0.0f;
    *(u16*)(d + 0x78) = 0xFFFF;
    *(u16*)(d + 0x7A) = 0xFFFF;
    *(u16*)(d + 0x7C) = 0xFFFF;
    *(s32*)(d + 0x74) = 0;
    *(u8*)(d + 0x7E) = 0;
    *(u8*)(d + 0x7F) = 0;
    *(void (**)(void))(d + 0x6C) = cb;
}
}

extern "C" {
// 0x801B7C5C
// Ping-pong a value (float at +0x30 of obj's virtual slot 0xC result) between 0 and 1 by dt * speed (p+0).
// Returns 2.
s32 BounceOverlayAlphaTask_Update(u8* p, u8* obj, f32 dt) {
    if (*(u8*)(p + 0x7F) != 0x20) return 2;
    f32 speed = *(f32*)(p + 0x0);
    f32 cur = *(f32*)((*(VFn*)(*(u8**)obj + 0xC))(obj) + 0x30);
    f32 step = dt * speed;
    f32 v;
    if (*(s32*)(p + 0x10) != 0) {
        v = cur + step;
        if (v >= lbl_805FFB70) {
            *(s32*)(p + 0x10) = 0;
            v = lbl_805FFB6C - v;
        }
    } else {
        v = cur - step;
        if (!(v >= lbl_805FFB68)) {
            v = -v;
            *(s32*)(p + 0x10) = 1;
        }
    }
    *(f32*)((*(VFn*)(*(u8**)obj + 0xC))(obj) + 0x30) = v;
    return 2;
}

// 0x801B7D5C
// Initialises a fade-to-overlay-alpha task record (0x64 bytes zeroed, flags/ids at +0x64..+0x7F),
// with start value a1, duration a2 and its reciprocal at +8 (0 if a2 <= 0); the mode at +0x10 is
// 1 if a3 != 0 else 2. Type hash "FadeToOverlayAlphaTask" is cached on first use. Returns the record.
u8* FadeToOverlayAlphaTask_InitRecord(u8* arg0, u32 a3, f32 a1, f32 a2) {
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    memset(arg0, 0, 0x64);
    f32 inv = 0.0f;
    *(u32*)(arg0 + 0x64) = 0;
    *(u32*)(arg0 + 0x68) = 0;
    *(f32*)(arg0 + 0x70) = 0.0f;
    *(u16*)(arg0 + 0x78) = 0xFFFF;
    *(u16*)(arg0 + 0x7A) = 0xFFFF;
    *(u16*)(arg0 + 0x7C) = 0xFFFF;
    *(u32*)(arg0 + 0x74) = 0;
    *(u8*)(arg0 + 0x7E) = 0;
    *(u8*)(arg0 + 0x7F) = 0;
    *(void**)(arg0 + 0x6C) = (void*)FadeToOverlayAlphaTask_Callback;   // lint:ok callback slot
    *(f32*)(arg0 + 0x0) = a1;
    *(f32*)(arg0 + 0x4) = a2;
    if (a2 > 0.0f) inv = 1.0f / a2;
    *(f32*)(arg0 + 0x8) = inv;
    *(s32*)(arg0 + 0x10) = (a3 != 0) ? 1 : 2;
    if (lbl_805FB6C1 == 0) {
        gHashFadeToOverlayAlphaTask = StringHash(gStrFadeToOverlayAlphaTask);
        lbl_805FB6C1 = 1;
    }
    *(u32*)(arg0 + 0x64) = gHashFadeToOverlayAlphaTask;
    return arg0;
}

// 0x801B7E7C
// Dispatches on the kind byte at +0x7F. Kind 0x20 forwards to FadeToOverlayAlphaTask_Update with the caller's dt (f1); kinds 0x8 and 0x10
// return the stored value at +0x10, and kind 0x10 also updates the distance at +0xC from the
// object reached through arg1's vtable slot 0xC. Kind 0x40 returns 3, others return 0.
s32 FadeToOverlayAlphaTask_Callback(u8* arg0, u8* arg1, f32 farg0) {
    u8 kind = *(u8*)(arg0 + 0x7F);
    switch (kind) {
    case 0x20:
        return FadeToOverlayAlphaTask_Update(arg0, arg1, farg0);
    case 0x10:
    case 0x8:
        if (kind == 0x10) {
            u8* obj = (*(GetObjFn*)(*(u8**)arg1 + 0xC))(arg1);
            f32 dist = *(f32*)(arg0 + 0x0) - *(f32*)(obj + 0x30);
            *(f32*)(arg0 + 0xC) = dist;
            if (lbl_805FFB68 == dist) return 3;
        }
        return *(s32*)(arg0 + 0x10);
    case 0x40:
        return 3;
    default:
        return 0;
    }
}

// Advances a float parameter of arg0 by farg0 * (arg0 +0xC * arg0 +0x8) and clamps it to
// arg0 +0x0 when it overshoots, while arg1 supplies the current value via its vtable (slot 0xC).
// Returns 3 when the step has finished, or arg0's +0x10 otherwise.
// 0x801B7F40
s32 FadeToOverlayAlphaTask_Update(u8* arg0, u8* arg1, f32 farg0) {
    f32 var_f31;
    s32 var_r31 = 0;

    if (*(f32*)(arg0 + 0x70) < *(f32*)(arg0 + 0x4)) {
        f32 step = *(f32*)(arg0 + 0xC) * *(f32*)(arg0 + 0x8);
        u8* cur = (*(VFnRetPtr*)(*(u8**)arg1 + 0xC))(arg1);
        var_f31 = farg0 * step + *(f32*)(cur + 0x30);
        if ((*(f32*)(arg0 + 0xC) > lbl_805FFB68 && var_f31 > *(f32*)(arg0 + 0x0)) ||
            (*(f32*)(arg0 + 0xC) < lbl_805FFB68 && var_f31 < *(f32*)(arg0 + 0x0))) {
            var_f31 = *(f32*)(arg0 + 0x0);
        }
    } else {
        var_f31 = *(f32*)(arg0 + 0x0);
        var_r31 = 1;
    }
    {
        u8* cur = (*(VFnRetPtr*)(*(u8**)arg1 + 0xC))(arg1);
        *(f32*)(cur + 0x30) = var_f31;
    }
    if (var_r31 != 0) {
        return 3;
    }
    return *(s32*)(arg0 + 0x10);
}

// 0x801B8040
// Initializes a MoveEntityTask: from point (a), to point (b), duration dur (+0x28 = 1/dur), mode flag, owner.
u8* MoveEntityTask_InitRecord(u8* p, f32* a, f32* b, u32 owner, s32 flag, f32 dur) {
    *(u16*)(p + 0x78) = 0xFFFF;
    *(u16*)(p + 0x7a) = 0xFFFF;
    *(u16*)(p + 0x7c) = 0xFFFF;
    memset(p, 0, 0x64);
    f32 inv = lbl_805FFB68;
    *(void**)(p + 0x6c) = NULL;
    *(s32*)(p + 0x64) = 0;
    *(s32*)(p + 0x68) = 0;
    *(f32*)(p + 0x70) = inv;
    *(u16*)(p + 0x78) = 0xFFFF;
    *(u16*)(p + 0x7a) = 0xFFFF;
    *(u16*)(p + 0x7c) = 0xFFFF;
    *(s32*)(p + 0x74) = 0;
    *(u8*)(p + 0x7e) = 0;
    *(u8*)(p + 0x7f) = 0;
    *(void**)(p + 0x6c) = (void*)fn_801B8184;
    *(f32*)(p + 0x0) = a[0];
    *(f32*)(p + 0x4) = a[1];
    *(f32*)(p + 0x8) = a[2];
    *(f32*)(p + 0xc) = b[0];
    *(f32*)(p + 0x10) = b[1];
    *(f32*)(p + 0x14) = b[2];
    *(f32*)(p + 0x24) = dur;
    if (dur > inv) inv = lbl_805FFB70 / dur;
    *(f32*)(p + 0x28) = inv;
    *(s32*)(p + 0x2c) = flag ? 1 : 2;
    *(u32*)(p + 0x30) = owner;
    if ((s8)gHashMoveEntityTaskCached == 0) {
        gHashMoveEntityTask = StringHash("MoveEntityTask");
        gHashMoveEntityTaskCached = 1;
    }
    *(u32*)(p + 0x64) = gHashMoveEntityTask;
    return p;
}

// 0x801B8474
// Task update for a "play effect" event record (UI event block, byte +0x7F == 0x20). Fields of the
// record: +0 u16 handle, +4 u32 anim id, +8 u8 key0, +9 u8 key1, +A u16 key2, +C s32 script index.
// Looks up the anim object, runs the script callback gScriptFuncs[idx].fn(rec, anim, ev, entry)
// when the key resolves and the index is not -1, then adds the handle to the anim's list at +0xFC.
s32 PlayEffectTask_Update(u8* arg0) {
    if (*(u8*)(arg0 + 0x7F) != 0x20) {
        return 1;
    }
    u32 animId = *(u32*)(arg0 + 4);
    u8* anim = (u8*)EntityHandle_Resolve(&animId, 0);
    if (anim != NULL) {
        u8 key[4];
        key[0] = *(u8*)(arg0 + 8);
        key[1] = *(u8*)(arg0 + 9);
        *(u16*)(key + 2) = *(u16*)(arg0 + 0xA);
        u8* rec = WaypointRef_GetRecord(key);
        if (rec != NULL) {
            s32 idx = *(s32*)(arg0 + 0xC);
            if (idx != -1) {
                ScriptFunc* ent = &gScriptFuncs[idx];
                typedef void (*ScriptCb)(u8*, u8*, u8*, ScriptFunc*);
                ((ScriptCb)ent->fn)(rec, anim, arg0, ent);
            }
        }
        u16 handle = *(u16*)(arg0 + 0);
        TaskList_RemoveHandle(anim + 0xFC, &handle);
    }
    return 3;
}

// 0x801DB518
// Sets overlay alpha 1 - (distance from the shader object to the entity) / range (id 0x10 on the
// overlay target a2). Range is the object's own radius (NodeRef_GetFloat), else a3, else 1.0.
void ShaderSetOverlayAlphaFromDistance(void* a0, u32 a1, u32 a2, f32 a3) {
    u8* ent = (u8*)a0;
    u8* obj = (u8*)(uintptr_t)a1;
    u8* tgt = (u8*)(uintptr_t)a2;
    if (tgt == NULL || ent == NULL || *(u16*)(obj + 0x2) == 0xFFFF) return;
    f32 range = NodeRef_GetFloat(obj);
    if (range <= 0.0f) {
        if (a3 > 0.0f) range = a3;
        else range = 1.0f;
    }
    u32 key = *(u32*)obj;
    f32 pos[3];
    NodeRef_GetPosition(pos, (u8*)&key);
    u8* st = *(u8**)(ent + 0x4);
    f32 dx = *(f32*)(st + 0x0) - pos[0];
    f32 dy = *(f32*)(st + 0x4) - pos[1];
    f32 dz = *(f32*)(st + 0x8) - pos[2];
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 dist = 0.0f;
    if (!(len2 <= 0.0f)) {
        // asm: frsqrte plus two Newton steps times len2; sqrt equals it to float precision
        dist = (f32)sqrt((double)len2);
    }
    f32 rem = range - dist;
    f32 alpha;
    if (rem <= 0.0f) alpha = 0.0f;
    else if (rem > a3) alpha = 1.0f;
    else alpha = rem / a3;
    (*(OverlayFn*)(gSgPassTypeFuncs + *(u8*)(tgt + 0xC) * 4 + 0x24))(*(void**)(tgt + 0x8), 0x10, *(u32*)&alpha);
}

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
}

// 0x801E9E4C
extern "C" void InterpolateVector3Task_DefaultSetVector3Callback(void) {}

// 0x801EA598
extern "C" void InterpolateQuaternionTask_DefaultSetQuaternionCallback(void) {}

// 0x801EB310
extern "C" void InterpolateToNextWaypointTask_DefaultReachedWaypointCallback(u8* a3) {
    if (((*(u32*)(a3 + 0x40) >> 27) & 0xF) == 0) return;
    TriggerDoAction(a3 + 0x40, 0, 0);
}

extern "C" {
// 0x801EB330
// Waypoint task callback: given the next waypoint position v, state (record being built) and task.
// When the task progress reaches 1/(first float of the task) the waypoint is reached: the three
// color records of the state shift down, the new one is resolved, the state's next-waypoint flag
// is raised if PathFollower_SetupInterpTasks fails, and the state's callback is called; otherwise the callback
// of the task is called with the position.
void InterpolateToNextWaypointTask_SetVector3Callback(f32* v, u8* state, u8* task) {
    f32 x = *(f32*)task;
    f32 inv;
    if (x > lbl_80600030 && x < lbl_8060002C) {
        inv = lbl_80600028;
    } else {
        inv = lbl_80600034 / x;
    }
    f32 progress = *(f32*)(task + 0x70);
    if (progress >= inv) {
        u16 h1 = *(u16*)(state + 0xA);
        u8 b1 = state[0x9];
        u8 b0 = state[0x8];
        u16 h2 = *(u16*)(state + 0xE);
        u8 b3 = state[0xD];
        u8 b2 = state[0xC];
        u16 h3 = *(u16*)(state + 0x12);
        u8 b5 = state[0x11];
        u8 b4 = state[0x10];
        *(u16*)(state + 0x6) = h1;
        state[0x5] = b1;
        state[0x4] = b0;
        *(u16*)(state + 0xA) = h2;
        state[0x9] = b3;
        state[0x8] = b2;
        *(u16*)(state + 0xE) = h3;
        state[0xD] = b5;
        state[0xC] = b4;
        u8 key[4];
        *(u16*)(key + 2) = h3;
        key[1] = state[0xD];
        key[0] = state[0xC];
        u8* rec = WaypointRef_GetRecord(key);
        if (rec != NULL) {
            u8 col[4];
            u8 out[4];
            *(u16*)(col + 2) = *(u16*)(state + 0xE);
            col[1] = state[0xD];
            col[0] = state[0xC];
            ZoneRefList_PickNext(out, rec, col, 0);
            *(u16*)(state + 0x12) = *(u16*)(out + 2);
            state[0x11] = out[1];
            state[0x10] = out[0];
        }
        if (PathFollower_SetupInterpTasks(state, progress - inv) == 0) {
            *(u32*)(state + 0x38) |= 4;
        }
        void* arg = *(void**)(state + 0x40);
        u8 cur[4];
        *(u16*)(cur + 2) = *(u16*)(state + 0x6);
        cur[1] = state[0x5];
        cur[0] = state[0x4];
        u8* r = WaypointRef_GetRecord(cur);
        ((TaskValueFn)gScriptFuncs[*(s32*)(state + 0x48)].fn)(r, arg, state);
        return;
    }
    f32 pos[3];
    pos[0] = v[0];
    pos[1] = v[1];
    pos[2] = v[2];
    ((TaskValueFn)gScriptFuncs[*(s32*)(state + 0x1C)].fn)(pos, *(void**)(state + 0x40), task);
}

// 0x801F1D64
// Per-frame tween callback for a bouncing alpha task (ref obj, kind byte at +0x7F):
//   0x20: delegates to BounceAlphaTask_Step;  0x08: returns 2;  0x40: returns 3;  0x10: bounce step:
// reads the current value (from the dispatch-table entry of obj+0 slot 0x30, or from the state
// at obj+4 +0x9C), clamps it into [obj+0xC, obj+0x10], writes it back (slot 0x24 or the state)
// and returns 2 (3 when no target exists); anything else returns 0.
s32 BounceAlphaTask_Callback(u8* obj, f32 dt) {
    switch (*(u8*)(obj + 0x7F)) {
        case 0x20:
            return BounceAlphaTask_Step(obj, dt);
        case 0x08:
            return 2;
        case 0x10: {
            u8* tgt = *(u8**)obj;
            f32 v;
            if (tgt != NULL) {
                typedef s32 (*GetFn)(void*, s32);
                GetFn get = *(GetFn*)(gSgPassTypeFuncs + *(u8*)(tgt + 0xC) * 4 + 0x30);
                s32 bits = get(*(void**)(tgt + 0x8), 0x10);
                memcpy(&v, &bits, 4);
            } else {
                u8* st = *(u8**)(obj + 4);
                if (st == NULL) return 3;
                v = *(f32*)(st + 0x9C);
            }
            f32 hi = *(f32*)(obj + 0x10);
            f32 lo = *(f32*)(obj + 0xC);
            if (v >= hi) v = hi;
            f32 r = (lo <= v) ? v : lo;
            tgt = *(u8**)obj;
            if (tgt != NULL) {
                typedef void (*SetFn)(void*, s32, s32);
                SetFn set = *(SetFn*)(gSgPassTypeFuncs + *(u8*)(tgt + 0xC) * 4 + 0x24);
                s32 bits;
                memcpy(&bits, &r, 4);
                set(*(void**)(tgt + 0x8), 0x10, bits);
            } else {
                *(f32*)(*(u8**)(obj + 4) + 0x9C) = r;
            }
            return 2;
        }
        case 0x40:
            return 3;
        default:
            return 0;
    }
}

// 0x801F1EB0
// Bounce step of a scalar value (on the object at +4, or through a type-dispatched accessor on the
// handle at +0): adds dt * speed(+8) going up (+0x18 set) or subtracts it going down, reflecting
// at the limits +0xC (low) and +0x10 (high). Returns 2 (3 when there is no target, 2 when the
// state byte at +0x7F is neither 0 nor 0x20).
s32 BounceAlphaTask_Step(u8* arg0, f32 dt) {
    u8 mode = *(u8*)(arg0 + 0x7F);
    if (mode != 0x20 && mode != 0) {
        return 2;
    }
    u8* target = *(u8**)(arg0 + 0x4);
    if (target == NULL && *(u8**)(arg0 + 0x0) == NULL) {
        return 3;
    }
    f32 cur;
    if (target != NULL) {
        cur = *(f32*)(target + 0x9C);
    } else {
        u8* h = *(u8**)(arg0 + 0x0);
        u8* tbl = gSgPassTypeFuncs + *(u8*)(h + 0xC) * 4;
        typedef s32 (*GetFn)(void* sub, s32 mode);
        s32 bits = (*(GetFn*)(tbl + 0x30))(*(void**)(h + 0x8), 0x10);
        cur = *(f32*)&bits;
    }
    f32 step = dt * *(f32*)(arg0 + 0x8);
    f32 v;
    if (*(u8*)(arg0 + 0x18) != 0) {
        v = cur + step;
        f32 hi = *(f32*)(arg0 + 0x10);
        if (v >= hi) {
            *(u8*)(arg0 + 0x18) = 0;
            v = 2.0f * hi - v;
        }
    } else {
        v = cur - step;
        f32 lo = *(f32*)(arg0 + 0xC);
        if (v < lo) {
            *(u8*)(arg0 + 0x18) = 1;
            v = lo + (lo - v);
        }
    }
    target = *(u8**)(arg0 + 0x4);
    if (target != NULL) {
        *(f32*)(target + 0x9C) = v;
    } else {
        u8* h = *(u8**)(arg0 + 0x0);
        u8* tbl = gSgPassTypeFuncs + *(u8*)(h + 0xC) * 4;
        typedef void (*SetFn)(void* sub, s32 mode, s32 bits);
        (*(SetFn*)(tbl + 0x24))(*(void**)(h + 0x8), 0x10, *(s32*)&v);
    }
    return 2;
}

// 0x801F2018
// Tween task update: returns 0 = keep, 2 = running, 3 = done.
s32 TweenTask_Update(u8* task, f32 dt) {
    f32 base;
    u8* src;
    u8* obj;
    f32 d;
    switch (*(u8*)(task + 0x7F)) {
    case 0x20:
        return TweenTask_Step(task, dt);
    case 0x08:
        return 2;
    case 0x10:
        src = *(u8**)(task + 0x4);
        if (src != NULL) {
            base = *(f32*)(src + 0x9C);
        } else {
            obj = *(u8**)task;
            if (obj == NULL) {
                return 3;
            }
            {
                u8* tbl = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
                s32 v = (*(QueryFn*)(tbl + 0x30))(*(void**)(obj + 0x8), 0x10);
                base = *(f32*)&v;
            }
        }
        d = *(f32*)(task + 0x8) - base;
        *(f32*)(task + 0x14) = d;
        if (d == 0.0f) {
            return 3;
        }
        return 2;
    case 0x40:
        return 3;
    default:
        return 0;
    }
}

// 0x801F2118
// Tween step: moves the value (at +0x9C of the target, or read through the dispatch table) toward
// the goal at +0x8 by dt * speed * direction. Returns 3 = done / nothing to do, 2 = running.
s32 TweenTask_Step(u8* arg0, f32 dt) {
    u8* target = *(u8**)(arg0 + 0x4);
    f32 base;
    if (target == NULL && *(u8**)(arg0 + 0x0) == NULL) {
        return 3;
    }
    if (target != NULL) {
        base = *(f32*)(target + 0x9C);
    } else {
        u8* obj = *(u8**)(arg0 + 0x0);
        u8* tbl = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
        s32 bits = (*(QueryFn*)(tbl + 0x30))(*(void**)(obj + 0x8), 0x10);
        base = *(f32*)&bits;
    }
    s32 done = 0;
    f32 value;
    if (!(*(f32*)(arg0 + 0x70) < *(f32*)(arg0 + 0xC))) {
        value = *(f32*)(arg0 + 0x8);
        done = 1;
    } else {
        f32 dir = *(f32*)(arg0 + 0x14);
        f32 speed = *(f32*)(arg0 + 0x10);
        value = base + dt * (dir * speed);
        if ((dir > lbl_80600098 && value > *(f32*)(arg0 + 0x8)) ||
            (*(f32*)(arg0 + 0x14) < lbl_80600098 && value < *(f32*)(arg0 + 0x8))) {
            value = *(f32*)(arg0 + 0x8);
        }
    }
    u8* obj = *(u8**)(arg0 + 0x0);
    if (obj != NULL) {
        u8* tbl = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
        (*(StoreFn*)(tbl + 0x24))(*(void**)(obj + 0x8), 0x10, *(s32*)&value);
    } else {
        *(f32*)(*(u8**)(arg0 + 0x4) + 0x9C) = value;
    }
    if (done != 0) {
        return 3;
    }
    return 2;
}

// 0x801F2288
// Starts a bouncing overlay-alpha tween on shader object a1 in the current zone: period from a2
// (at least 0.01), alpha range between a3 and a4 (each clamped to 0..1).
void ShaderStartBouncingOverlayAlpha(u32 a0, u32 a1, f32 a2, f32 a3, f32 a4) {
    u8* obj = (u8*)(uintptr_t)a1;
    u8 desc[0x80];
    u8 out[8];
    if (obj == NULL) return;
    s32 zone = NodeRef_Resolve((u8*)(uintptr_t)a0);
    if (ZoneIsLoaded(gWorldState, zone) == 0) return;
    u8* entry = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;
    if (a2 <= 0.01f) a2 = 0.01f;
    f32 inv = 1.0f / a2;
    ShaderTweenDescInit(desc, (void (*)(void))BounceAlphaTask_Callback);
    *(f32*)(desc + 0x8) = 2.0f * inv;
    if (a3 >= 1.0f) a3 = 1.0f;
    f32 lo = 0.0f;
    if (0.0f <= a3) lo = a3;
    if (a4 >= 1.0f) a4 = 1.0f;
    f32 hi = 0.0f;
    if (0.0f <= a4) hi = a4;
    *(u32*)(desc + 0x0) = a1;
    *(s32*)(desc + 0x4) = 0;
    f32 mn = (lo < hi) ? lo : hi;
    *(f32*)(desc + 0xC) = mn;
    f32 mx = lo;
    if (lo <= hi) mx = hi;
    *(f32*)(desc + 0x10) = mx;
    *(u8*)(desc + 0x18) = 1;
    *(f32*)(desc + 0x14) = mx - mn;
    *(u32*)(desc + 0x64) = StringHash((const char*)(obj + 0x80));
    TaskList_AddTail(out, entry, NULL, desc);
}

// 0x801F248C
// Removes the bouncing overlay entry for the name at a1+0x80 in the zone given by byte +1 of a0.
void ShaderStopBouncingOverlayAlpha(void* a0, void* a1) {
    if (a1 == NULL) {
        return;
    }
    u8 zone = *((u8*)a0 + 0x1);
    if (ZoneIsLoaded(gWorldState, zone) == 0) {
        return;
    }
    u8* list = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;
    u8* node = (u8*)TaskList_FindByKey(list, StringHash((const char*)((u8*)a1 + 0x80)), 0xF8);
    if (node != NULL) {
        u16 id = *(u16*)(node + 0x7C);
        TaskList_RemoveHandle(list, &id);
    }
}

// 0x801F252C
// Starts a fade of the overlay alpha on shader object a1 in the zone of a0 (zone id at a0+1):
// target alpha a2, duration a3 (negative treated as 0; rate 1/a3 when positive).
void ShaderFadeToOverlayAlpha(u32 a0, u32 a1, f32 a2, f32 a3) {
    u8* obj = (u8*)(uintptr_t)a1;
    u8 desc[0x80];
    u8 out[8];
    f32 target = a2;
    if (obj == NULL) return;
    s32 zone = *(u8*)((u8*)(uintptr_t)a0 + 1);
    if (ZoneIsLoaded(gWorldState, zone) == 0) return;
    u8* entry = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;
    ShaderTweenDescInit(desc, (void (*)(void))TweenTask_Update);
    *(u32*)(desc + 0x0) = a1;
    *(s32*)(desc + 0x4) = 0;
    *(f32*)(desc + 0x8) = target;
    f32 dur = 0.0f;
    if (0.0f <= a3) dur = a3;
    *(f32*)(desc + 0xC) = dur;
    f32 rate = 0.0f;
    if (dur > 0.0f) rate = 1.0f / a3;
    *(f32*)(desc + 0x10) = rate;
    *(u32*)(desc + 0x64) = StringHash((const char*)(obj + 0x80));
    TaskList_AddTail(out, entry, NULL, desc);
}

// 0x801F26A0
// Script callback: starts a bouncing alpha on overlay mesh a1 in the current zone: period from a2
// (min 0.01), alpha oscillating between a3 and a4 (both clamped to 0..1) via BounceAlphaTask_Callback.
void MeshStartBouncingOverlayAlpha(void* a0, void* a1, f32 a2, f32 a3, f32 a4) {
    if (a1 == NULL) return;
    s32 zone = NodeRef_Resolve((u8*)(uintptr_t)a0);
    if (ZoneIsLoaded(gWorldState, zone) == 0) return;
    u8* list = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;

    f32 period = (a2 > 0.01f) ? a2 : 0.01f;
    f32 inv = 1.0f / period;

    u8 anim[0x80];
    memset(anim, 0, 0x64);
    // Pointer slots first: they are 8 bytes wide on x64 and overlap the following float.
    *(void**)(anim + 0x4) = a1;
    *(void**)(anim + 0x6C) = (void*)BounceAlphaTask_Callback;
    *(u32*)(anim + 0x64) = 0;
    *(s32*)(anim + 0x68) = 0;
    *(f32*)(anim + 0x70) = 0.0f;
    *(u16*)(anim + 0x78) = 0xFFFF;
    *(u16*)(anim + 0x7A) = 0xFFFF;
    *(u16*)(anim + 0x7C) = 0xFFFF;
    *(s32*)(anim + 0x74) = 0;
    *(u8*)(anim + 0x7E) = 0;
    *(u8*)(anim + 0x7F) = 0;
    *(f32*)(anim + 0x8) = 2.0f * inv;

    if (a3 >= 1.0f) a3 = 1.0f;
    f32 lo = (0.0f <= a3) ? a3 : 0.0f;
    if (a4 >= 1.0f) a4 = 1.0f;
    f32 hi = (0.0f <= a4) ? a4 : 0.0f;

    *(s32*)(anim + 0x0) = 0;
    f32 mn = (lo < hi) ? lo : hi;
    *(f32*)(anim + 0xC) = mn;
    f32 mx = (lo <= hi) ? hi : lo;
    *(f32*)(anim + 0x10) = mx;
    *(u8*)(anim + 0x18) = 1;
    *(f32*)(anim + 0x14) = mx - mn;

    u8* rec = *(u8**)((u8*)a1 + 0x10);
    const char* name = (rec != NULL) ? *(const char**)(rec + 0x5C) : NULL;
    *(u32*)(anim + 0x64) = (name != NULL) ? StringHash(name) : 0;
    u8 handle[8];
    TaskList_AddTail(handle, list, NULL, anim);
}

// 0x801F28C8
// Stops the bouncing alpha on an overlay mesh: looks up the mesh entry by its name in the zone list.
void MeshStopBouncingOverlayAlpha(void* a0, void* a1) {
    if (a1 == NULL) return;
    u8 zone = *(u8*)((u8*)a0 + 0x1);
    if (ZoneIsLoaded(gWorldState, (s32)zone) == 0) return;
    u8* world = *(u8**)gWorldState;
    u8* list = *(u8**)(world + 0x1C8) + zone * 0xC;
    u8* rec = *(u8**)((u8*)a1 + 0x10);
    const char* name = (rec != NULL) ? *(const char**)(rec + 0x5C) : NULL;
    if (name == NULL) return;
    u8* entry = (u8*)TaskList_FindByKey(list, StringHash(name), 0xF8);
    if (entry == NULL) return;
    u16 handle = *(u16*)(entry + 0x7C);
    TaskList_RemoveHandle(list, &handle);
}

// 0x801F2984
// Script callback: fades an overlay mesh (a1) in the zone of entity a0 to alpha a2 over time a3 by
// starting a fade task (TweenTask_Update) on the zone's task list.
void MeshFadeToOverlayAlpha(void* a0, void* a1, f32 a2, f32 a3) {
    if (a1 == NULL) return;
    u8 zone = *(u8*)((u8*)a0 + 0x1);
    if (ZoneIsLoaded(gWorldState, (s32)zone) == 0) return;
    u8* list = *(u8**)(*(u8**)gWorldState + 0x1C8) + zone * 0xC;

    u8 anim[0x80];
    memset(anim, 0, 0x64);
    // Pointer slots first: they are 8 bytes wide on x64 and overlap the following float.
    *(void**)(anim + 0x4) = a1;
    *(void**)(anim + 0x6C) = (void*)TweenTask_Update;
    *(u16*)(anim + 0x78) = 0xFFFF;
    *(u16*)(anim + 0x7A) = 0xFFFF;
    *(u16*)(anim + 0x7C) = 0xFFFF;
    *(u32*)(anim + 0x64) = 0;
    *(s32*)(anim + 0x68) = 0;
    *(f32*)(anim + 0x70) = 0.0f;
    *(s32*)(anim + 0x74) = 0;
    *(u8*)(anim + 0x7E) = 0;
    *(u8*)(anim + 0x7F) = 0;
    *(s32*)(anim + 0x0) = 0;
    *(f32*)(anim + 0x8) = a2;
    f32 dur = (0.0f <= a3) ? a3 : 0.0f;
    *(f32*)(anim + 0xC) = dur;
    f32 rate = 0.0f;
    if (dur > 0.0f) rate = 1.0f / a3;
    *(f32*)(anim + 0x10) = rate;

    u8* rec = *(u8**)((u8*)a1 + 0x10);
    const char* name = (rec != NULL) ? *(const char**)(rec + 0x5C) : NULL;
    *(u32*)(anim + 0x64) = (name != NULL) ? StringHash(name) : 0;
    u8 handle[8];
    TaskList_AddTail(handle, list, NULL, anim);
}
}

extern "C" {
u32   RandomU32(void);                                                      // 0x80143460

void* SpawnHelper(void* owner, s32 arg);                                    // 0x8000C478

s32   Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200

void  Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                               // 0x801B55F4

u8*   Lightning_CreateStrand(u8* list, s32 a, u8* b, u8* c, s32 d, s32 e);             // 0x801BE620 (spawns a list entry, returns it)

void  LightningTree_Free(u8* list, u8* item);                                      // 0x801BF398 (removes an entry from the list)

s32   NodeRef_IsValid(u8* ref);                                                 // 0x801ED368

s32   NodeRef_GetHandle(u8* ref);                                                 // 0x801ED538
}

extern "C++" u8* Entity_GetBoneCount(u8* ent);   // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

extern u8 gEffectEntryList[];   // 0x8047C790 (effect entry list)

static const f32 kU32ToUnit = 2.3283064e-10f;   // 1 / 2^32

// Normalizes (x, y, z) into out; a zero-length vector gives (0, 0, 0).
static void Normalize3(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = (z * z) + ((x * x) + (y * y));
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        out[0] = x * inv;
        out[1] = y * inv;
        out[2] = z * inv;
    }
}

// Reads a locator's 12 floats (+0x38..+0x64 of a 0xC8-byte record, or from the object's locator
// table) for the reference stored at p+off (flags u16, index byte at off+2). False if invalid.
static bool FetchLocator(u8* world, u8* p, s32 off, f32* out) {
    u16 fl = *(u16*)(p + off);
    s32 idx = (fl & 1) ? *(u8*)(p + off + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)Entity_GetBoneCount(world)) {
            Entity_GetBoneMatrix(world, (u8*)out, idx);
            return true;
        }
        return false;
    }
    idx = (fl & 2) ? *(u8*)(p + off + 2) : -1;
    if (idx == -1) return false;
    u8* rec = *(u8**)(world + 0x98) + idx * 0xC8;
    for (s32 i = 0; i < 12; i++) out[i] = *(f32*)(rec + 0x38 + i * 4);
    return true;
}

// Refreshes the beam's start (+0x10) and end (+0x1C) points from the things it is attached to.
// Returns 2 = keep going, 3 = finished.
static s32 UpdateBeamEnds(u8* p) {
    u8* world = *(u8**)(p + 0x68);
    if (world != NULL && (*(u32*)(*(u8**)(world + 4) + 0x20) & 3) == 0) return 3;

    u32 flags = *(u32*)(p + 0x50);
    f32 v[3];
    if (flags & 8) {
        // Both ends come from two references (+8 and +0xC).
        if (!NodeRef_IsValid(p + 8)) return 3;
        if (!NodeRef_IsValid(p + 0xC)) return 3;
        NodeRef_GetPosition(v, p + 8);
        *(f32*)(p + 0x10) = v[0];
        *(f32*)(p + 0x14) = v[1];
        *(f32*)(p + 0x18) = v[2];
        NodeRef_GetPosition(v, p + 0xC);
        *(f32*)(p + 0x1C) = v[0];
        *(f32*)(p + 0x20) = v[1];
        *(f32*)(p + 0x24) = v[2];
        return 2;
    }
    if (world == NULL) return 3;

    f32 loc[12] = {};
    if (!FetchLocator(world, p, 0, loc)) return 3;
    *(f32*)(p + 0x10) = loc[9];
    *(f32*)(p + 0x14) = loc[10];
    *(f32*)(p + 0x18) = loc[11];

    flags = *(u32*)(p + 0x50);
    if (flags & 2) {
        // End point from a second locator.
        if (!FetchLocator(world, p, 4, loc)) return 3;
        *(f32*)(p + 0x1C) = loc[9];
        *(f32*)(p + 0x20) = loc[10];
        *(f32*)(p + 0x24) = loc[11];
        return 2;
    }
    if (!(flags & 4)) return 3;

    // End point from a reference (+0xC), nudged by the target's height and a random sideways jitter.
    if (!NodeRef_IsValid(p + 0xC)) return 3;
    NodeRef_GetPosition(v, p + 0xC);
    *(f32*)(p + 0x1C) = v[0];
    *(f32*)(p + 0x20) = v[1];
    *(f32*)(p + 0x24) = v[2];

    s32 id = NodeRef_GetHandle(p + 0xC);
    u8* target = (u8*)EntityHandle_Resolve(&id, 0);
    if (target != NULL && (*(u32*)(*(u8**)(target + 4) + 0x1C) & 0x10)) {
        f32 drop = -*(f32*)(target + 0x7D4);
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + 0.0f;
        *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + 0.0f;
        *(f32*)(p + 0x24) = *(f32*)(p + 0x24) + drop;
    }

    f32 spread = *(f32*)(p + 0x3C);
    if (spread > 0.0f) {
        f32 jx = 0.1f + 0.9f * (kU32ToUnit * (f32)RandomU32());
        f32 jy = 0.1f + 0.9f * (kU32ToUnit * (f32)RandomU32());
        switch (RandomU32() & 3) {
        case 1: jx = -jx; break;
        case 2: jy = -jy; break;
        case 3: jx = -jx; jy = -jy; break;
        default: break;
        }
        f32 n[3];
        Normalize3(n, jx, jy, 0.0f);
        f32 dx = n[0] * spread;
        f32 dy = n[1] * spread;
        f32 dz = n[2] * spread;
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x1C) + dx;
        *(f32*)(p + 0x20) = *(f32*)(p + 0x20) + dy;
        *(f32*)(p + 0x24) = *(f32*)(p + 0x24) + dz;
    }
    return 2;
}

// Removes the beam's list entry (+0x40) if it has one.
static void DropBeamEntry(u8* p) {
    u8* ent = *(u8**)(p + 0x40);
    if (ent != NULL) {
        LightningTree_Free(gEffectEntryList, ent);
        *(u8**)(p + 0x40) = NULL;
    }
}

extern "C" {
// 0x800ED944
// Per-frame update of a lightning/beam effect (callback of the effect entry); state byte at +0x7F:
// 0x08 keep, 0x10 follow the endpoints and spawn the beam entry, 0x20 follow the endpoints with a
// periodic re-spawn (and a hit on the target), 0x40 remove the entry, 0x80/other finished.
// Returns 2 (keep updating) or 3 (finished).
// The pool calls it as (entry, owner, dt) (dt in f1 on the Wii). The owner argument must be in the
// signature: without it `dt` reads the owner pointer on x86 and the respawn timer never advances.
s32 LightningEffectTask_Callback(u8* p, void* /*owner*/, f32 dt) {
    switch (*(u8*)(p + 0x7F)) {
    case 0x08:
        return 2;

    case 0x10: {
        s32 status = UpdateBeamEnds(p);
        if (status != 3) {
            u8* ent = Lightning_CreateStrand(gEffectEntryList, *(s32*)(p + 0x48), p + 0x10, p + 0x1C, 0, 0);
            *(u8**)(p + 0x40) = ent;
            if (ent == NULL) status = 3;
        } else {
            *(u8**)(p + 0x40) = NULL;
        }
        return status;
    }

    case 0x20: {
        u32 flags = *(u32*)(p + 0x50);
        if (!(flags & 1) && *(f32*)(p + 0x70) >= *(f32*)(p + 0x28)) {
            // Strike: hit the target along the beam.
            void* owner = *(void**)(p + 0x44);
            if (owner != NULL) {
                void* shot = SpawnHelper(owner, 0);
                if (shot != NULL) {
                    f32 dx = *(f32*)(p + 0x1C) - *(f32*)(p + 0x10);
                    f32 dy = *(f32*)(p + 0x20) - *(f32*)(p + 0x14);
                    f32 dz = *(f32*)(p + 0x24) - *(f32*)(p + 0x18);
                    f32 dir[3];
                    Normalize3(dir, dx, dy, dz);
                    Prop_OnHit((u8*)shot, p + 0x1C, dir, *(u8**)(p + 0x68), 0, 0, 0);
                }
            }
            if (*(f32*)(p + 0x38) != 0.0f || *(f32*)(p + 0x34) != 0.0f) {
                // Re-roll the time until the next respawn between +0x34 and +0x38 and drop the old entry.
                if (*(u8**)(p + 0x40) != NULL) {
                    LightningTree_Free(gEffectEntryList, *(u8**)(p + 0x40));
                    *(u8**)(p + 0x40) = NULL;
                    f32 hi = *(f32*)(p + 0x38);
                    f32 lo = *(f32*)(p + 0x34);
                    *(f32*)(p + 0x2C) = lo + (hi - lo) * (kU32ToUnit * (f32)RandomU32());
                }
                f32 t = *(f32*)(p + 0x30) + dt;
                *(f32*)(p + 0x30) = t;
                if (t > *(f32*)(p + 0x2C)) {
                    *(f32*)(p + 0x30) = 0.0f;
                    *(f32*)(p + 0x70) = 0.0f;
                    *(u8**)(p + 0x40) = Lightning_CreateStrand(gEffectEntryList, *(s32*)(p + 0x48), p + 0x10, p + 0x1C, 0, 0);
                }
                return 2;
            }
            DropBeamEntry(p);
            return 3;
        }

        if (*(u8**)(p + 0x40) == NULL) return 3;
        if (UpdateBeamEnds(p) == 3) {
            DropBeamEntry(p);
            return 3;
        }
        // Move the live beam entry's first and last points to the new endpoints.
        u8* ent = *(u8**)(p + 0x40);
        *(f32*)(ent + 0x4C) = *(f32*)(p + 0x10);
        *(f32*)(ent + 0x50) = *(f32*)(p + 0x14);
        *(f32*)(ent + 0x54) = *(f32*)(p + 0x18);
        u8* ent2 = *(u8**)(p + 0x40);
        u8* last = ent2 + (*(s32*)(ent2 + 0x38) - 1) * 0xC;
        *(f32*)(last + 0x4C) = *(f32*)(p + 0x1C);
        *(f32*)(last + 0x50) = *(f32*)(p + 0x20);
        *(f32*)(last + 0x54) = *(f32*)(p + 0x24);
        return 2;
    }

    case 0x40:
        DropBeamEntry(p);
        return 3;

    default:
        return 3;
    }
}
}

#include "system/sys.h"

extern "C" {
s32   BounceOverlayAlphaTask_UpdateThunk(u8* a, void* b, f32 dt);                    // 0x801B7C58


extern u8        gOverlayAlphaBounceStopped;

extern u32       lbl_806010F8;

extern const char lbl_80383E20[];

s32 fn_801B82A8(u8* p, u8* a4);  // 0x801B82A8
}

extern "C" {
// 0x801B7B60
void BounceOverlayAlphaTask_Init(void* anim, s32 mode, f32 rate) {
    u8* obj = (u8*)anim;
    f32 scaled;

    *(u16*)(obj + 0x78) = 0xFFFF;
    *(u16*)(obj + 0x7A) = 0xFFFF;
    *(u16*)(obj + 0x7C) = 0xFFFF;
    memset(obj, 0, 0x64);
    scaled = rate * lbl_805FFB6C;
    *(void**)(obj + 0x6C) = NULL;
    *(s32*)(obj + 0x64) = 0;
    *(s32*)(obj + 0x68) = 0;
    *(f32*)(obj + 0x70) = lbl_805FFB68;
    *(u16*)(obj + 0x78) = 0xFFFF;
    *(u16*)(obj + 0x7A) = 0xFFFF;
    *(u16*)(obj + 0x7C) = 0xFFFF;
    *(s32*)(obj + 0x74) = 0;
    *(u8*)(obj + 0x7E) = 0;
    *(u8*)(obj + 0x7F) = 0;
    *(void**)(obj + 0x6C) = (void*)BounceOverlayAlphaTask_UpdateThunk;
    *(f32*)(obj + 0x0) = scaled;
    *(s32*)(obj + 0x10) = mode;
    if (gOverlayAlphaBounceStopped == 0) {
        lbl_806010F8 = StringHash(lbl_80383E20);
        gOverlayAlphaBounceStopped = 1;
    }
    *(u32*)(obj + 0x64) = lbl_806010F8;
}

// 0x801B8184
// Callback keyed on the type byte at +0x7F: 0x20 -> fn_801B82A8; 0x10/0x08 -> +0x2C (for 0x10, 3 when the
// extent from +0x00 to +0x0C is tiny on all axes; the extent is stored at +0x18); 0x40 -> 3; else 0.
s32 fn_801B8184(u8* p, u8* a4) {
    switch (*(u8*)(p + 0x7F)) {
    case 0x20:
        return fn_801B82A8(p, a4);
    case 0x10:
    case 0x8:
        if (*(u8*)(p + 0x7F) == 0x10) {
            f32 dx = *(f32*)(p + 0xC) - *(f32*)(p + 0x0);
            f32 dy = *(f32*)(p + 0x10) - *(f32*)(p + 0x4);
            f32 dz = *(f32*)(p + 0x14) - *(f32*)(p + 0x8);
            *(f32*)(p + 0x18) = dx;
            *(f32*)(p + 0x1C) = dy;
            *(f32*)(p + 0x20) = dz;
            if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f &&
                dz <= 0.0001f && dz >= -0.0001f)
                return 3;
            return *(s32*)(p + 0x2C);
        }
        return *(s32*)(p + 0x2C);
    case 0x40:
        return 3;
    }
    return 0;
}

// 0x801B82A8
// Sets the target's position (a4->+4 transform at +0/+4/+8) from the anim state: while the timer at
// +0x70 is still running (or +0x30 is set) it counts down by 4*+0x24 and offsets +0..+8 by the +0x18..
// vector scaled by sin(1.5708 * timer * +0x28); otherwise it uses the vector at +0xC. Sets the
// 0x10008000/0x4000 flag bits in the target (+0x20) and returns 3 (done) or the value at +0x2C.
s32 fn_801B82A8(u8* p, u8* a4) {
    s32 done = 0;
    f32 v0 = 0.0f, v1 = 0.0f, v2 = 0.0f;
    if (*(s32*)(p + 0x30) != 0 || !(*(f32*)(p + 0x70) >= *(f32*)(p + 0x24))) {
        f32 step = 4.0f * *(f32*)(p + 0x24);
        f32 t = *(f32*)(p + 0x70);
        if (t > step) *(f32*)(p + 0x70) = t - step;
        f32 s = sinf(1.5707964f * (*(f32*)(p + 0x70) * *(f32*)(p + 0x28)));
        f32 dx = *(f32*)(p + 0x18) * s;
        f32 dy = *(f32*)(p + 0x1c) * s;
        f32 dz = *(f32*)(p + 0x20) * s;
        v0 = *(f32*)(p + 0x0) + dx;
        v1 = *(f32*)(p + 0x4) + dy;
        v2 = *(f32*)(p + 0x8) + dz;
    } else {
        v0 = *(f32*)(p + 0xc);
        v1 = *(f32*)(p + 0x10);
        v2 = *(f32*)(p + 0x14);
        done = 1;
    }
    u8* t = *(u8**)(a4 + 4);
    *(f32*)(t + 0) = v0;
    *(f32*)(t + 4) = v1;
    *(f32*)(t + 8) = v2;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(a4 + 4) + 0x20) |= 0x10000000;
    if (done != 0) return 3;
    return *(s32*)(p + 0x2c);
}
}

#include <stdarg.h>
#include <stdio.h>

extern "C++" s32   gZoneResourceSize;  // 0x805FB94C

extern "C" {
u8*    GetGlobalSettings(void);                                  // 0x801D2BF8

ScriptValue ScriptHook_Run(u8* a, u8* b, u32* code);               // 0x801E1BD4

extern u8*  gGlobalBinaryField844;            // 0x805FB888 (table for zone id 0x1FF)
}

// Sum of the global settings counters used to bound the zone id.
static inline s32 GlobalSetting(u32 off) { return *(s32*)(GetGlobalSettings() + off); }

extern "C" {
// 0x801E0054
// Runs a trigger action word: bits 1-4 give the kind, the low 18 bits the index. Kind 2 runs the
// action from a zone's action table (zone id in bits 5-13); kind 4 calls a registered script
// function (types 0x16 / 0x1D return a value, 0x2F / 0x4E do not). The result (r3) is not used by callers.
s32 TriggerDoAction(void* action, void* a1, void* a2) {
    u8* obj = (u8*)a1;
    ScriptValue result = 0;
    u32 w = *(u32*)action;
    u32 kind = (w >> 27) & 0xF;
    u32 idx = w & 0x3FFFF;
    if (kind == 2) {
        s32 zone = (s32)((w >> 18) & 0x1FF);
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* tbl = NULL;
            if (zone == 0x1FF) {
                tbl = gGlobalBinaryField844;
            } else if (zone >= 0) {
                s32 sum = GlobalSetting(0x80);
                sum += GlobalSetting(0x68);
                sum += GlobalSetting(0x84);
                sum += GlobalSetting(0x88);
                sum += GlobalSetting(0x8C);
                sum += GlobalSetting(0x90);
                sum += GlobalSetting(0x94);
                sum += GlobalSetting(0x98);
                sum += GlobalSetting(0x6C);
                sum += GlobalSetting(0x70);
                sum += GlobalSetting(0x74);
                sum += GlobalSetting(0x78);
                sum += GlobalSetting(0x7C);
                if (zone < sum + 1) {
                    tbl = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
                    tbl = *(u8**)(tbl + 0xD4);
                }
            }
            if (tbl != NULL && idx < *(u32*)tbl) {
                result = ScriptHook_Run(obj, (u8*)a2, *(u32**)(*(u8**)(tbl + 0x4) + idx * 4));
            }
        }
    } else if (kind == 4) {
        // The index can only be -1 here if the mask were wider; kept as in the original.
        u32 type = (idx == 0xFFFFFFFFu) ? 0 : gScriptFuncs[idx].type;
        ScriptFunc* f = &gScriptFuncs[idx];
        typedef ScriptValue (*ScriptCb)(void*, ScriptFunc*);
        switch (type) {
        case 0x2F:
            if (obj != NULL) ((ScriptCb)f->fn)(obj, f);
            break;
        case 0x16:
            if (obj != NULL) result = ((ScriptCb)f->fn)(obj, f);
            break;
        case 0x4E:
            if (obj != NULL) {
                u8** slot = *(u8***)(obj + 0xA4);
                if (slot != NULL && *slot != NULL) ((ScriptCb)f->fn)(*slot, f);
            }
            break;
        case 0x1D:
            if (obj != NULL) {
                u8** slot = *(u8***)(obj + 0xA4);
                if (slot != NULL && *slot != NULL) result = ((ScriptCb)f->fn)(*slot, f);
            }
            break;
        }
    }
    return (s32)result;
}
}
