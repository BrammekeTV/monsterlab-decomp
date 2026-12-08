#include <math.h>
#include <string.h>
#include "types.h"
#include "engine/math.h"
#include "revolution.h"
#include "engine/rend.h"
#include "game/character.h"
#include <stdio.h>
#include "game/node_ref.h"
#include <stddef.h>
#include <stdint.h>
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void AnimActor_Update(u8* obj, f32 t);

f32 fn_8018BE30(void*, f32);

void AnimPlayerRestart(void* p);

s32  fn_801DA780(u8* a3);

u8*  fn_801DA788(u8* a3, s32 i);

extern u8 lbl_80348F38[];           // 0x80348F38 (overlay dispatch table)
}

typedef u8*  (*GetObjFn)(u8*);

typedef void (*OverlayFn)(void*, s32, u32);

extern "C++" void* gEventMgr;   // 0x805FB6C8

extern "C" {
void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC

int   SysSprintf(char* buf, const char* fmt, ...);

s32 TriggerDoAction(void* action, void* a1, void* a2);       // 0x801E0054

void  AnimActor_PlayClip(u8* obj, u8* entry, s32 a, s32 b, f32 c, f32 d);   // 0x8018B2CC

u8*   fn_8018C47C(u8* obj);                                    // 0x8018C47C

u8*   AnimDefFindByHandle(u8* defs, s32 idx);                          // 0x801AC184

void* AnimSet_GetSubAnim(u8* anim, s32 a);                            // 0x801AC460

void  fn_801B1778(void* p, s32 a);                             // 0x801B1778

void  fn_801DA344(u8* obj, u8* prop);                          // 0x801DA344

void  fn_801DA750(u8* obj, s32 state);                         // 0x801DA750

void  EffectRows_FreeAllItems(void* p);                                    // 0x801ED130

extern f32 lbl_805FD4E8;            // 0x805FD4E8 (0.0)

extern f32 lbl_805FD500;            // 0x805FD500 (0.075)

extern f32 lbl_805FD504;            // 0x805FD504 (0.99)

extern f32 lbl_805FD508;            // 0x805FD508 (1.0)

void* EventPost(s32 id, void* sender);                                // 0x801F3918

s32   World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);  // 0x80138C40

void  fn_801458B0(f32* quat, f32* a, f32* b);                         // 0x801458B0

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);                   // 0x80145F9C

void  fn_801B55F4(u8* obj, u8* out, s32 idx);                         // 0x801B55F4

void  EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b);                           // 0x801C5C74

void  fn_801C5CC0(u8* obj, f32* a, f32* b);                           // 0x801C5CC0

extern u8 gWorldState[];                  // 0x803E6D00

extern u8 gScriptCtx[];                 // 0x803C4298

extern s32 gLaserLocators[];                 // 0x805FB1D8 (2 entries of 4 bytes: u16 flags, u8 locator index)

extern s32 gLaserEffects[];                // 0x805FB1E0 (2 effect objects)

extern f32 lbl_805FD520;                  // 0x805FD520

extern f32 lbl_805FD540;                  // 0x805FD540

extern f32 lbl_805FD544;                  // 0x805FD544

extern f32 lbl_805FD548;                  // 0x805FD548

extern f32 lbl_805FD54C;                  // 0x805FD54C

extern f32 lbl_805FD550;                  // 0x805FD550

extern f32 lbl_805FD554;                  // 0x805FD554

extern f32 lbl_805FD558;                  // 0x805FD558

extern f32 lbl_805FD55C;                  // 0x805FD55C

extern f32 lbl_805FD560;                  // 0x805FD560

extern f32 lbl_805FD52C;                  // 0x805FD52C
}

extern "C++" u8* fn_801B55A8(u8* ent);    // 0x801B55A8 (C++ linkage; returns the locator count as an integer value)

typedef s32  (*IsDoneFn)(u8* self);

typedef f32* (*GetTargetFn)(u8* self, u8* a, u8* b);

extern "C" {
BOOL   PropIncrementState(void* prop);                           // 0x80069FDC

void   Entity_Static_Update(u8* p, f32 t);                             // 0x8006F67C

void   AttachedEffects_Update(u8* a, u8* b);                                // 0x801EC080

void  Impact_PlaySoundAndEffect(s32 action, void* obj, void* other, const f32* pos);

u8*  AnimSetGetClip(void* set, s32 index);                        // 0x801AC164

s32  AnimSet_BindSubAnim(u8* p, u8* obj, u8* target);                     // 0x801AC51C

void* SpawnHelper(void* owner, void* arg);                              // 0x8000C478 (arg is a pointer here, s32 elsewhere)

void  QuatFromMtx(Quat* out, const f32 m[12]);                          // 0x801456E4

s32   AttachedEffects_FindRecord(u8* p, u32 hash);                                     // 0x801EC880

s32   Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6);   // 0x80065200

void BufferFree(void* p);

void EntityGroups_Free(void* p);                  // 0x801B1668

void Entity_Teardown(u8* p);                    // 0x801B4520
}

extern "C++" f32   GetOne(void);        // 0x80014208 (session.cpp defines it with C++ linkage)

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

s32  PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);                                 // 0x80209ABC

void Entity_TakeDamage(u8* arg0, u8* arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0);                // 0x801B62D8

extern u8  gFlag805FB948;       // 0x805FB948

extern f32 lbl_8035A080[];      // 0x8035A080 (4 floats)

extern u32 gEngineFrameCounter;        // 0x805FB854 (32-bit frame counter)

extern u32 gWorldLockFlag;        // 0x805FB9A4 (lock flag)
}

struct ScopedLock { u8 pad[4]; };   // as in props.cpp

typedef u8* (*GetFn)(void*);                       // object vtable +0xC / +0xCC: returns a sub-object

typedef void (*VisFn)(void*, s32);                 // object vtable slot (self, arg)

extern "C" {
void   ScopedLockCtor(ScopedLock* l);                                     // 0x801F5384

void   ScopedLockDtor(ScopedLock* l, s32 flags);                          // 0x801F53B0

void Prop_UpdateNode(u8* arg0, f32 dt);  // 0x8006A764

void Prop_UpdateLocatorBeams(u8* self);  // 0x8006B244

void Prop_BounceInBox(u8* arg0, f32 t);  // 0x8006C068
}

static inline u32 F32Bits(f32 f) {
    u32 r;
    memcpy(&r, &f, 4);
    return r;
}

// Clamp p into the range spanned by a and b (either order).
static inline f32 ClampBetween(f32 p, f32 a, f32 b) {
    f32 lo = b;
    f32 hi = a;
    if (!(b < a)) {
        lo = a;
        hi = b;
    }
    if (p < lo) return lo;
    if (p > hi) return hi;
    return p;
}

// Rotates the actor velocity (actor + 0xC0..) by the node quaternion (node + 0xC..) and moves the node
// by it, scaled per axis by arg0 + 0x8/0xC/0x10.
static void MoveNodeByActorVelocity(u8* arg0, u8* node, u8* actor) {
    f32 qx = *(f32*)(node + 0xC);
    f32 qy = *(f32*)(node + 0x10);
    f32 qz = *(f32*)(node + 0x14);
    f32 qw = *(f32*)(node + 0x18);
    f32 vx = *(f32*)(actor + 0xC0);
    f32 vy = *(f32*)(actor + 0xC4);
    f32 vz = *(f32*)(actor + 0xC8);
    f32 zero = 0.0f;
    f32 nqx = -qx;
    f32 nqy = -qy;
    f32 nqz = -qz;
    // t = q * (0, v)
    f32 t0 = ((qy * vz) + ((qw * vx) + (qx * zero))) - (qz * vy);
    f32 t3 = (((qw * zero) - (qx * vx)) - (qy * vy)) - (qz * vz);
    f32 t1 = (qz * vx) + ((qy * zero) + ((qw * vy) - (qx * vz)));
    f32 t2 = (qz * zero) + (((qw * vz) + (qx * vy)) - (qy * vx));
    // r = t * conj(q)
    f32 rx = ((t1 * nqz) + ((t3 * nqx) + (t0 * qw))) - (t2 * nqy);
    f32 ry = (t2 * nqx) + ((t1 * qw) + ((t3 * nqy) - (t0 * nqz)));
    f32 rz = (t2 * qw) + (((t3 * nqz) + (t0 * nqy)) - (t1 * nqx));
    *(f32*)(node + 0x0) = *(f32*)(node + 0x0) + (rx * *(f32*)(arg0 + 0x8));
    *(f32*)(node + 0x4) = *(f32*)(node + 0x4) + (ry * *(f32*)(arg0 + 0xC));
    *(f32*)(node + 0x8) = *(f32*)(node + 0x8) + (rz * *(f32*)(arg0 + 0x10));
}

// Shared by the two light-prop updates: alpha byte at node + 0x38 from the actor's fade (0..1 -> 0..255).
static void SetNodeAlpha(u8* arg0) {
    f32 a = 255.0f * fn_8018BE30(*(void**)(arg0 + 0xA0), 0.0f);
    if (a >= 255.0f) a = 254.999f;
    *(u8*)(*(u8**)(arg0 + 0x4) + 0x38) = (u8)(s32)a;
}

// Normalizes a quaternion stored as 4 floats (no zero guard in the original).
static inline void QuatNormalize4(f32* q) {
    f32 s = (q[3] * q[3]) + ((q[2] * q[2]) + ((q[0] * q[0]) + (q[1] * q[1])));
    f32 inv = 1.0f / sqrtf(s);
    q[0] *= inv;
    q[1] *= inv;
    q[2] *= inv;
    q[3] *= inv;
}

// Loads the 12-float locator entry selected by the 4-byte slot (u16 flags at +0, index at +2):
// from the object's locator list (flag 1) or from its local table at +0x98 (flag 2).
static inline bool LoadLocatorEntry(u8* self, const u8* slot, f32* e) {
    u16 h = *(u16*)(slot + 0);
    s32 idx = (h & 1) ? (s32) * (u8*)(slot + 2) : -1;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(self)) {
            fn_801B55F4(self, (u8*)e, idx);
            return true;
        }
        return false;
    }
    s32 j = (h & 2) ? (s32) * (u8*)(slot + 2) : -1;
    if (j != -1) {
        u8* src = *(u8**)(self + 0x98) + j * 0xC8;
        for (s32 k = 0; k < 12; k++) e[k] = *(f32*)(src + 0x38 + k * 4);
        return true;
    }
    return false;
}

extern "C" {
// 0x800694A8
// Sets the animation state byte, clears bit 0 of the flags at +0x15C, and if the clip at the
// current index exists, updates it and marks its flag bit 1 when the clip has flag 8.
void Prop_SetAnimState(u8* arg0, s8 arg1) {
    u8* set = *(u8**)(*(u8**)(arg0 + 0x9C) + 0x48);
    if (set != NULL) {
        *(s8*)(*(u8**)(arg0 + 0x4) + 0x39) = arg1;
        *(s32*)(arg0 + 0x15C) = *(s32*)(arg0 + 0x15C) & ~1;
        u8* clip = AnimSetGetClip(set, (s32)arg1);
        if (clip != NULL) {
            AnimSet_BindSubAnim(clip, *(u8**)(arg0 + 0xA0), arg0);
            if (*(s32*)(clip + 0xC) & 8) {
                u8* obj = *(u8**)(arg0 + 0x4);
                *(s32*)(obj + 0x2C) = *(s32*)(obj + 0x2C) | 2;
            }
        }
    }
}

// 0x800698DC
// Frees the buffer table at +0x194 and the object at +0x8C, then releases the slot at +0x160.
void Prop_Teardown(u8* arg0) {
    if (*(u8**)(arg0 + 0x194) != NULL && *(s32*)(arg0 + 0x1A4) > 1) {
        s32 off = 0;
        for (s32 i = 0; i < *(s32*)(arg0 + 0x1A4); i++) {
            u8* e = *(u8**)(*(u8**)(arg0 + 0x194) + off);
            if (e != NULL) {
                EntityGroups_Free(e);
                BufferFree(*(void**)(*(u8**)(arg0 + 0x194) + off));
                *(void**)(*(u8**)(arg0 + 0x194) + off) = NULL;
            }
            off += 4;
        }
        BufferFree(*(void**)(arg0 + 0x194));
        *(void**)(arg0 + 0x194) = NULL;
        *(void**)(arg0 + 0x8C) = NULL;
    } else {
        u8* m = *(u8**)(arg0 + 0x8C);
        if (m != NULL) {
            EntityGroups_Free(m);
            *(void**)(arg0 + 0x8C) = NULL;
        }
    }
    Entity_Teardown(arg0);
    u8* o = *(u8**)(arg0 + 0x160);
    if (o != NULL) {
        (*(void (**)(void*))(*(u8**)o + 0x58))(o);
    }
    *(void**)(arg0 + 0x160) = NULL;
    *(s32*)(arg0 + 0x164) = -1;
}

// 0x800699E4
// Switches prop `prop` to its animation/state number `state` (table at +0x1A0, count +0x1A4):
// moves the def flags over, binds the new state's anim (looked up in the anim def table, with the
// prop's render object at +0xA0 restarted on it), and when a flagged state is reached runs the
// enter actions / sends the finished event. Does nothing for an out-of-range state.
void Prop_SetState(u8* prop, u32 state, f32 t) {
    typedef u8* (*PropVFn)(void*);
    s32 idx = (s32)state;
    if (idx >= *(s32*)(prop + 0x1A4)) return;

    u8* tbl = *(u8**)(prop + 0x1A0);
    s32 off = idx * 4;
    u8* newState = *(u8**)(tbl + off);
    u8* firstState = *(u8**)tbl;
    u8* def = *(u8**)(prop + 4);
    def[0x36] = def[0x35];
    def = *(u8**)(prop + 4);
    def[0x35] = (u8)state;
    def = *(u8**)(prop + 4);
    *(u32*)(def + 0x20) &= 0xFFFFFFDFu;

    u32 carry = *(u32*)(*(u8**)(prop + 0x9C) + 0xC) & 0xFFFDFADCu;
    if ((carry & 2) && (*(PropVFn*)(*(u8**)prop + 0xC))(prop) != NULL) {
        u8* r = (*(PropVFn*)(*(u8**)prop + 0xC))(prop);
        *(u32*)(r + 8) |= 2;
    }
    def = *(u8**)(prop + 4);
    *(u32*)(def + 0x20) |= carry;
    *(u8**)(prop + 0x9C) = newState;
    // The next mask only keeps bit 0x20, so the follow-up "carry & 2" test of the asm is dead.
    carry = *(u32*)(newState + 0xC) & 0x20;
    def = *(u8**)(prop + 4);
    *(u32*)(def + 0x20) |= carry;
    def = *(u8**)(prop + 4);
    *(u32*)(def + 0x20) |= 0x8000;
    def = *(u8**)(prop + 4);
    *(u32*)(def + 0x20) |= 0x4000;

    u8* obj = *(u8**)(prop + 0x90);
    fn_801DA750(obj, idx);
    def = *(u8**)(prop + 4);
    (*(void (**)(void*, void*, void*, void*))(*(u8**)obj + 0x14))(obj, def, prop + 8, def + 0xC);

    u8* tbl2 = *(u8**)(prop + 0x194);
    if (tbl2 != NULL) *(u8**)(prop + 0x8C) = *(u8**)(tbl2 + off);
    if (*(u8**)(prop + 0x8C) != NULL) fn_801B1778(*(u8**)(prop + 0x8C), 1);

    u8* cur = *(u8**)(prop + 0x9C);
    u32 f15C = *(u32*)(cur + 0xBC);
    *(u32*)(prop + 0x15C) = f15C;
    if (cur[0x1C] != 0) {
        if (*(u8**)(prop + 0xA0) != NULL) {
            u8* defs = *(u8**)(newState + 0x48);
            if (defs == NULL && firstState != NULL) {
                defs = *(u8**)(firstState + 0x48);
                *(u8**)(newState + 0x48) = defs;
            }
            if (defs == NULL) {
                char buf[0x80];
                SysSprintf(buf, "ERROR - attempt to animate prop (%s) without anim def table ...\n", prop + 0x108);
                return;
            }
            u8* anim = AnimDefFindByHandle(defs, *(s32*)(newState + 0x10));
            if (anim == NULL) anim = *(u8**)(defs + 0xC) + def[0x39] * 0x44;
            if (anim == NULL) {
                char buf[0x58];
                SysSprintf(buf, "ERROR - unable to find anim [%d] for prop (%s) ...\n", (s32)state, prop + 0x108);
                return;
            }
            u8* clip = (u8*)AnimSet_GetSubAnim(anim, *(u16*)(*(u8**)(prop + 4) + 0x32));
            if (clip == NULL && *(s32*)*(u8**)(prop + 0xA0) != 0) clip = fn_8018C47C(*(u8**)(prop + 0xA0));
            if (clip != NULL) {
                u32 fl = 0;
                if (!(*(u32*)(prop + 0x15C) & 0x80)) {
                    fl |= 8;
                    *(u32*)(*(u8**)(prop + 4) + 0x2C) |= 2;
                }
                if (*(u32*)(*(u8**)(prop + 4) + 0x2C) & 2) fl |= 8;
                AnimActor_PlayClip(*(u8**)(prop + 0xA0), clip, (s32)(fl | 0x10000), 0, lbl_805FD500, lbl_805FD500);
                *(u32*)(*(u8**)(prop + 0xA0) + 0xF0) = fl;
                *(u32*)(*(u8**)(prop + 0xA0) + 0xF0) &= 0xFFFFFFEFu;
                AnimPlayerRestart(*(u8**)(prop + 0xA0));
                u8* ro = *(u8**)(prop + 0xA0);
                f32 saved = *(f32*)(ro + 0xB0);
                *(f32*)(ro + 0xB0) = t * *(f32*)(clip + 0x20);
                u32 old15C = *(u32*)(prop + 0x15C);
                *(u32*)(prop + 0x15C) = old15C & ~1u;
                Prop_UpdateNode(prop, lbl_805FD504);
                *(f32*)(*(u8**)(prop + 0xA0) + 0xB0) = saved;
                *(f32*)(*(u8**)(prop + 0xA0) + 0xB8) = fn_8018BE30(*(u8**)(prop + 0xA0), lbl_805FD4E8);
                if (old15C & 1) *(u32*)(prop + 0x15C) |= 1;
                *(u32*)(*(u8**)(prop + 4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(prop + 4) + 0x20) |= 0x4000;
            }
        }
    } else {
        *(u32*)(prop + 0x15C) = f15C | 1;
    }

    u32 w = *(u32*)(*(u8**)(prop + 0x9C) + 0x14);
    if (w != 0) *(u32*)(prop + 0xF0) = w;
    w = *(u32*)(*(u8**)(prop + 0x9C) + 0x18);
    if (w != 0) *(u32*)(prop + 0xF4) = w;
    fn_801DA344(obj, prop);

    def = *(u8**)(prop + 4);
    if (*(u32*)(def + 0x20) & 0x20) {
        if (*(f32*)(def + 0x24) <= lbl_805FD4E8) *(f32*)(def + 0x24) = lbl_805FD508;
        if (idx != 0) {
            if (!(*(u32*)(*(u8**)(prop + 4) + 0x20) & 0x40000)) {
                s32 cnt = *(s32*)(prop + 0x1A4);
                s32 allDone = 1;
                s32 o = off;
                for (s32 i = idx; i < cnt; i++) {
                    u8* s = *(u8**)(*(u8**)(prop + 0x1A0) + o);
                    if (!(*(u32*)(s + 0xC) & 0x20)) allDone = 0;
                    o += 4;
                }
                if (allDone != 0) {
                    u32 ev = *(u32*)(prop + 0xF8);
                    if (ev != 0) EventSendTo(gEventMgr, ev, prop, 0xEDA76DD2u, 0, 0);
                    *(u32*)(*(u8**)(prop + 4) + 0x20) |= 0x40000;
                }
            }
            if (!(*(u32*)(*(u8**)(prop + 4) + 0x20) & 0x08000000)) {
                EffectRows_FreeAllItems(prop + 0x94);
                u8* s = *(u8**)(prop + 0x9C);
                if (s != NULL && ((*(u32*)(s + 0x78) >> 27) & 0xF)) TriggerDoAction(s + 0x78, prop, NULL);
                if ((*(u32*)(prop + 0x48) >> 27) & 0xF) TriggerDoAction(prop + 0x48, prop, NULL);
                *(u32*)(*(u8**)(prop + 4) + 0x20) |= 0x08000000;
            }
        }
    }
}

// 0x80069EEC
// Prop kill step: if the prop's flags (bits 0..1) are set, invalidates its timer, sends the death
// event once, then calls vtable +0x18 (state 2), under the lock when it is not already held.
void Prop_Kill(u8* arg0) {
    ScopedLock lock;

    u8* rec = *(u8**)(arg0 + 0x4);
    if (*(u32*)(rec + 0x20) & 3) {
        *(f32*)(rec + 0x24) = -1.0f;
        if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x40000)) {
            s32 target = *(s32*)(arg0 + 0xF8);
            if (target != 0) {
                EventSendTo(gEventMgr, (u32)target, arg0, 0xEDA76DD2u, 0, 0);
            }
            u8* r2 = *(u8**)(arg0 + 0x4);
            *(u32*)(r2 + 0x20) = *(u32*)(r2 + 0x20) | 0x40000;
        }
        if (gWorldLockFlag != 0) {
            (*(VisFn*)(*(u8**)arg0 + 0x18))(arg0, 2);
            return;
        }
        if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
            gWorldLockFlag = 0;
        }
        ScopedLockCtor(&lock);
        (*(VisFn*)(*(u8**)arg0 + 0x18))(arg0, 2);
        ScopedLockDtor(&lock, -1);
    }
}

// 0x8006A200
// Copies the field at +0x60 of arg1's record (at +0x9C) into +0x14C, fires the action at +0x88
// with a copy of the vector arg2, then triggers the two action slots on arg1 when their bits are set.
void Prop_OnCollide(u8* p, u8* arg1, u8* arg2) {
    if (arg1 != NULL) {
        u8* t = *(u8**)(arg1 + 0x9C);
        if (t != NULL) {
            *(s32*)(p + 0x14C) = *(s32*)(t + 0x60);
        }
    }
    if (*(s32*)(p + 0x88) != 0) {
        f32 pos[3];
        pos[0] = *(f32*)(arg2 + 0x0);
        pos[1] = *(f32*)(arg2 + 0x4);
        pos[2] = *(f32*)(arg2 + 0x8);
        Impact_PlaySoundAndEffect(*(s32*)(p + 0x88), p, arg1, pos);
    }
    if (arg1 != NULL) {
        u8* t = *(u8**)(arg1 + 0x9C);
        if (t != NULL && ((((u32)*(s32*)(t + 0x74)) >> 0x1B) & 0xF)) {
            TriggerDoAction(t + 0x74, arg1, p);
        }
        if ((((u32)*(s32*)(arg1 + 0x44)) >> 0x1B) & 0xF) {
            TriggerDoAction(arg1 + 0x44, arg1, p);
        }
    }
}

// The player entity of the world block. Read only where the original reads it: not every path may touch it.
#define PLAYER (*(u8**)(*(u8**)gWorldState + 0x8))

// 0x8006A2D0
// Damage entry point: applies amount farg0 (arg2 = damage kind) from attacker arg1 to arg0.
// Runs the hit triggers, decides whether the hit counts (armour/immunity), subtracts the amount
// from the health at +4->+0x24, records who hit us (+0x198), fires the hit/sound triggers and
// sets the hit-flash colour on the object at +0x90.
void Prop_TakeDamage(u8* arg0, u8* arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    f32 dmg = farg0;

    if (arg1 != NULL && (*(s32*)(*(u8**)(arg1 + 0x4) + 0x1C) & 0x80)) {
        if (arg1 == arg0) return;
        if (*(u8**)(arg1 + 0x23C) == arg0) return;
    }

    if (arg1 != NULL && ((*(s32*)(arg0 + 0x15C) & 0x20) || *(s32*)(arg0 + 0x18C) != 0) &&
        (gFlag805FB948 == 0 || gWorldLockFlag == 0)) {
        dmg *= GetOne();   // the asm passes (arg1, arg0); GetOne ignores them
    }
    Entity_TakeDamage(arg0, arg1, arg2, arg3, arg4, dmg);

    s32 ok1 = 1;
    s32 ok2 = 1;
    *(s32*)(arg0 + 0xC0) = arg2;
    if ((*(u32*)(arg0 + 0x38) >> 27) & 0xF) {
        ok1 = TriggerDoAction(arg0 + 0x38, arg0, arg1);
    }
    if (ok1 == 1) {
        u8* a = *(u8**)(arg0 + 0x9C);
        if (a != NULL && ((*(u32*)(a + 0x68) >> 27) & 0xF)) {
            ok2 = TriggerDoAction(a + 0x68, arg0, arg1);
        }
    }

    s32 counts;
    if (!(ok1 == 1 && ok2 == 1)) {
        counts = 0;
    } else if (*(s32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x20) {
        counts = 0;
    } else if ((*(s32*)(arg0 + 0x15C) & 0x801E) && arg1 != NULL && arg1 != PLAYER &&
               (!(*(s32*)(*(u8**)(arg1 + 0x4) + 0x1C) & 0x80) ||
                *(s32*)(*(u8**)(arg1 + 0x228) + 0xB4) == 0)) {
        counts = 0;
    } else {
        counts = 1;
    }
    if (counts == 0) dmg = lbl_805FD4E8;

    if (*(s32*)(arg0 + 0x15C) & 0x100) {
        s32* hook = *(s32**)(arg0 + 0xA4);
        if (hook != NULL && *hook != 0) {
            u8* st = *(u8**)(arg0 + 0x4);
            s32 bits;
            memcpy(&bits, &dmg, 4);
            *(s32*)(st + 0x2C) = *(s32*)(st + 0x2C) | 0x10;
            EventSend(gEventMgr, arg0, arg0, 0x39E30270u, arg2, bits, 1, 0);
        }
    }

    if (counts == 0) return;
    if (dmg == lbl_805FD4E8) return;

    *(s32*)(arg0 + 0xC0) = arg2;
    *(void**)(arg0 + 0x198) = NULL;
    if (arg1 != NULL &&
        (arg1 == PLAYER || ((*(s32*)(*(u8**)(arg1 + 0x4) + 0x1C) & 0x80) &&
                            *(s32*)(*(u8**)(arg1 + 0x228) + 0xB4) != 0))) {
        *(u8**)(arg0 + 0x198) = PLAYER;
    }
    if (arg1 != NULL && (*(s32*)(*(u8**)(arg1 + 0x4) + 0x1C) & 0x40)) {
        u8* by = *(u8**)(arg1 + 0x198);
        if (by != NULL &&
            (by == PLAYER || ((*(s32*)(*(u8**)(by + 0x4) + 0x1C) & 0x80) &&
                              *(s32*)(*(u8**)(by + 0x228) + 0xB4) != 0))) {
            *(void**)(arg0 + 0x198) = *(void**)(arg1 + 0x198);
        }
    }
    if (*(s32*)(arg0 + 0x15C) & 0x801E) {
        *(u8**)(arg0 + 0x198) = PLAYER;
    }

    u8* st = *(u8**)(arg0 + 0x4);
    *(f32*)(st + 0x24) = *(f32*)(st + 0x24) - dmg;

    u32 frame = gEngineFrameCounter;
    if (frame - *(u32*)(arg0 + 0xC4) > 3) {
        u8* a = *(u8**)(arg0 + 0x9C);
        if (a != NULL && ((*(u32*)(a + 0x6C) >> 27) & 0xF)) {
            TriggerDoAction(a + 0x6C, arg0, arg1);
        }
        if ((*(u32*)(arg0 + 0x3C) >> 27) & 0xF) {
            TriggerDoAction(arg0 + 0x3C, arg0, arg1);
        }
    }
    u8* a2 = *(u8**)(arg0 + 0x9C);
    *(u32*)(arg0 + 0xC4) = frame;
    if (a2 != NULL && ((*(u32*)(a2 + 0x70) >> 27) & 0xF)) {
        TriggerDoAction(a2 + 0x70, arg0, arg1);
    }
    if ((*(u32*)(arg0 + 0x40) >> 27) & 0xF) {
        TriggerDoAction(arg0 + 0x40, arg0, arg1);
    }
    PlaySoundAt((u8*)(*(void**)(*(u8**)(arg0 + 0x9C) + 0x2C)), 0, (u8*)(*(u8**)(arg0 + 0x4)), 0);

    u8* flash = *(u8**)(arg0 + 0x90);
    if (flash != NULL && arg2 != 9 && arg2 != 4) {
        *(f32*)(flash + 0x1C) = lbl_8035A080[0];
        *(f32*)(flash + 0x20) = lbl_8035A080[1];
        *(f32*)(flash + 0x24) = lbl_8035A080[2];
        *(f32*)(flash + 0x28) = lbl_8035A080[3];
    }
}
#undef PLAYER

// 0x8006A764
// Same node update as Projectile_UpdateNode for the other prop type: gated by flags at +0x15C (1, 0x04000000,
// 0x00200000, 0x00400000) instead of +0x244.
void Prop_UpdateNode(u8* arg0, f32 dt) {
    u8* actor = *(u8**)(arg0 + 0xA0);
    if (actor == NULL) return;
    s32 f = *(s32*)(arg0 + 0x15C);
    if ((f & 1) != 0 || (f & 0x04000000)) return;
    AnimActor_Update(actor, dt);
    SetNodeAlpha(arg0);
    u8* node;
    if (*(s32*)(*(u8**)(arg0 + 0xA0) + 0xF0) & 0x10) {
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x10000000;
    } else {
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(arg0 + 0x4);
        *(s32*)(node + 0x20) |= 0x4000;
    }
    s32 f2 = *(s32*)(arg0 + 0x15C);
    if (f2 & 0x00200000) return;
    actor = *(u8**)(arg0 + 0xA0);
    s32 af = *(s32*)(actor + 0xF0);
    if ((af & 0x10) && !(af & 8)) {
        if (!(f2 & 0x00400000)) {
            u8* n = *(u8**)(arg0 + 0x4);
            *(f32*)(n + 0x0) = *(f32*)(arg0 + 0xC8);
            *(f32*)(n + 0x4) = *(f32*)(arg0 + 0xCC);
            *(f32*)(n + 0x8) = *(f32*)(arg0 + 0xD0);
        }
        AnimPlayerRestart(*(void**)(arg0 + 0xA0));
    } else {
        MoveNodeByActorVelocity(arg0, *(u8**)(arg0 + 0x4), actor);
    }
}

// 0x8006AADC
// Per-frame prop update: snaps the prop's anchor point and linked entries to its transform, runs
// the state machine forward, and refreshes its bounding sphere.
void Prop_Update(u8* arg0, f32 dt) {
    u8* t = *(u8**)(arg0 + 0x4);
    if (!(*(u32*)(t + 0x20) & 1)) {
        return;
    }
    if (*(u32*)(*(u8**)(arg0 + 0x9C) + 0x8) == 0x1AC481C5u) {
        Prop_UpdateLocatorBeams(arg0);
    }
    t = *(u8**)(arg0 + 0x4);
    if (*(u32*)(t + 0x20) & 0x04000000) {
        Prop_UpdateNode(arg0, dt);
        f32 half = 0.5f * *(f32*)(arg0 + 0x14);   // lbl_805FD520
        t = *(u8**)(arg0 + 0x4);
        f32 dx = 0.0f * half;                      // lbl_805FD4E8
        f32 dz = 1.0f * half;                      // lbl_805FD508
        f32 x = *(f32*)(t + 0x0) + dx;
        f32 y = *(f32*)(t + 0x4) + dx;
        f32 z = *(f32*)(t + 0x8) + dz;
        *(f32*)(arg0 + 0x18) = x;
        *(f32*)(arg0 + 0x1C) = y;
        *(f32*)(arg0 + 0x20) = z;
        Entity_Static_Update(arg0, dt);
        AttachedEffects_Update(arg0 + 0x94, arg0);
        return;
    }
    u8* list = *(u8**)(arg0 + 0xA8);
    if (list != NULL) {
        f32 x = *(f32*)(t + 0x0);
        f32 y = *(f32*)(t + 0x4);
        f32 z = *(f32*)(t + 0x8);
        for (s32 i = 0; i < *(s32*)(list + 0xC); i++) {
            u8* e = *(u8**)(list + 0x14 + i * 4);
            if (e != NULL) {
                *(f32*)(e + 0x10) = x;
                *(f32*)(e + 0x14) = y;
                *(f32*)(e + 0x18) = z;
                *(f32*)(e + 0x1C) = 0.0f;          // lbl_805FD4E8
            }
        }
    }
    if (*(u8*)(arg0 + 0x220) != 0) {
        Prop_BounceInBox(arg0, dt);
    }
    t = *(u8**)(arg0 + 0x4);
    if (*(f32*)(t + 0x24) <= 0.0f && !(*(u32*)(t + 0x20) & 0x20)) {
        s32 n = 0;
        do {
            if (!PropIncrementState(arg0)) {
                break;
            }
            t = *(u8**)(arg0 + 0x4);
            if (*(u32*)(t + 0x20) & 0x20) {
                break;
            }
            if (*(f32*)(t + 0x24) > 0.0f) {
                break;
            }
            n++;
        } while (n < 0xA);
    }
    Prop_UpdateNode(arg0, dt);
    f32 half = 0.5f * *(f32*)(arg0 + 0x14);       // lbl_805FD520
    f32 dz = 0.0f * half;                          // lbl_805FD4E8
    f32 dx = 1.0f * half;                          // lbl_805FD508
    t = *(u8**)(arg0 + 0x4);
    f32 x = *(f32*)(t + 0x0) + dz;
    f32 y = *(f32*)(t + 0x4) + dz;
    f32 z = *(f32*)(t + 0x8) + dx;
    *(f32*)(arg0 + 0x18) = x;
    *(f32*)(arg0 + 0x1C) = y;
    *(f32*)(arg0 + 0x20) = z;
    AttachedEffects_Update(arg0 + 0x94, arg0);
    Entity_Static_Update(arg0, dt);
    *(s32*)(arg0 + 0x1A8) = 0;
}

// 0x8006AD84
// Steers the chunk's facing quaternion (+0x17C) toward the locator target over dt, drops the
// steering object when done, mirrors the facing into the node and posts event 0x29 for the camera.
void Prop_TrackTarget(u8* self, f32 dt) {
    if (*(u8**)(self + 0x18C) == NULL) return;
    if ((*(IsDoneFn*)(*(u8**)self + 0x4C))(self) != 0) return;

    f32 e[12];
    if (!LoadLocatorEntry(self, self + 0x178, e)) return;

    u8* steer = *(u8**)(self + 0x18C);
    f32* tgt = (*(GetTargetFn*)(*(u8**)steer + 0x44))(steer, self + 0x18, self);
    Vec3 d = { tgt[0] - e[9], tgt[1] - e[10], tgt[2] - e[11] };
    Vec3 n = Vec3Normalized(d);
    f32 dir[3] = { n.x, n.y, n.z };
    f32 up[3] = { 0.0f, 0.0f, 1.0f };
    f32 q[4];
    fn_801458B0(q, dir, up);
    QuatNormalize4(q);
    f32 out[4];
    fn_80145F9C(out, (f32*)(self + 0x17C), q, *(f32*)(self + 0x24) * dt);
    *(f32*)(self + 0x17C) = out[0];
    *(f32*)(self + 0x180) = out[1];
    *(f32*)(self + 0x184) = out[2];
    *(f32*)(self + 0x188) = out[3];
    steer = *(u8**)(self + 0x18C);
    if ((*(IsDoneFn*)(*(u8**)steer + 0x4C))(steer) != 0) *(u8**)(self + 0x18C) = NULL;

    if (*(u32*)(self + 0x15C) & 0x800000) {
        u8* p = *(u8**)(self + 0x4);
        *(f32*)(p + 0xC) = *(f32*)(self + 0x17C);
        *(f32*)(p + 0x10) = *(f32*)(self + 0x180);
        *(f32*)(p + 0x14) = *(f32*)(self + 0x184);
        *(f32*)(p + 0x18) = *(f32*)(self + 0x188);
        *(f32*)(*(u8**)(self + 0x4) + 0xC) = 0.0f;
        *(f32*)(*(u8**)(self + 0x4) + 0x10) = 0.0f;
        p = *(u8**)(self + 0x4);
        QuatNormalize4((f32*)(p + 0xC));
        p = *(u8**)(self + 0x4);
        *(u32*)(p + 0x20) |= 0x8000;
        p = *(u8**)(self + 0x4);
        *(u32*)(p + 0x20) |= 0x10000000;
        p = *(u8**)(self + 0x4);
        *(u32*)(p + 0x20) |= 0x4000;
        p = *(u8**)(self + 0x4);
        *(u32*)(p + 0x20) |= 0x10000000;
    }
    if (*(u32*)(*(u8**)(self + 0x9C) + 0x8) == 0x1AC481C5u && !(*(u32*)(*(u8**)(self + 0x4) + 0x20) & 0x04000000)) {
        u8* ev = (u8*)EventPost(0x29, self);
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = *(f32*)(self + 0x17C);
            *(f32*)(ev + 0x8) = *(f32*)(self + 0x180);
            *(f32*)(ev + 0xC) = *(f32*)(self + 0x184);
            *(f32*)(ev + 0x10) = *(f32*)(self + 0x188);
        }
    }
}

// 0x8006B244
// For each of the two locator slots: casts a 60 unit ray along the facing axis from the locator
// position and updates the effect object's end caps (a +/-0.25 wide pair) at the start and the hit.
void Prop_UpdateLocatorBeams(u8* self) {
    for (s32 i = 0; i < 2; i++) {
        f32 e[12];
        if (!LoadLocatorEntry(self, ((u8*)gLaserLocators) + i * 4, e)) continue;

        f32 p[3] = { e[9], e[10], e[11] };
        Vec3 axis = QuatGetAxisY((const Quat*)(self + 0x17C));
        f32 end[3] = { p[0] + axis.x * 60.0f, p[1] + axis.y * 60.0f, p[2] + axis.z * 60.0f };
        f32 hit[3];
        if (World_SegmentQuery((u8*)gWorldState, p, end, (u8*)hit, NULL, 1, 0) != 0) {
            end[0] = hit[0];
            end[1] = hit[1];
            end[2] = hit[2];
        }
        if (((u8**)gLaserEffects)[i] != NULL) {
            u8* tp = *(u8**)(*(u8**)(gScriptCtx + 4) + 4);
            f32 vx = *(f32*)(tp + 0x0) - p[0];
            f32 vy = *(f32*)(tp + 0x4) - p[1];
            f32 vz = *(f32*)(tp + 0x8) - p[2];
            f32 cx = (vy * e[5]) - (vz * e[4]);
            f32 cy = (vz * e[3]) - (vx * e[5]);
            f32 cz = (vx * e[4]) - (vy * e[3]);
            Vec3 n = Vec3Normalized(Vec3{ cx, cy, cz });
            f32 hx = n.x * 0.25f;
            f32 hy = n.y * 0.25f;
            f32 hz = n.z * 0.25f;
            f32 a[3] = { p[0] + hx, p[1] + hy, p[2] + hz };
            f32 b[3] = { p[0] - hx, p[1] - hy, p[2] - hz };
            EffectBeam_SetEndpoints(((u8**)gLaserEffects)[i], a, b);
            f32 a2[3] = { end[0] + hx, end[1] + hy, end[2] + hz };
            f32 b2[3] = { end[0] - hx, end[1] - hy, end[2] - hz };
            fn_801C5CC0(((u8**)gLaserEffects)[i], a2, b2);
        }
    }
}

// 0x8006B6E0
// Returns the position (Vec3) to use for the object: either the one selected by index at +0x17A
// (via fn_801B55F4 when the index is in range, or the entry at +0x98 when the second flag is set),
// or the object own position at +0x18. The selected position is copied into a scratch buffer
// (the original returns a pointer into its stack frame; the caller reads it immediately).
f32* Prop_GetPosition(u8* arg0) {
    static f32 sBuf[12];
    u16 flags = *(u16*)(arg0 + 0x178);
    s32 idx = (flags & 1) ? *(u8*)(arg0 + 0x17A) : -1;
    s32 found;
    if (idx != -1) {
        if (idx < (s32)(intptr_t)fn_801B55A8(arg0)) { // lint:ok (asm compares as signed int)
            fn_801B55F4(arg0, (u8*)sBuf, idx);
            found = 1;
        } else {
            found = 0;
        }
    } else {
        s32 idx2 = (flags & 2) ? *(u8*)(arg0 + 0x17A) : -1;
        if (idx2 != -1) {
            u8* t = *(u8**)(arg0 + 0x98) + idx2 * 0xC8;
            for (s32 k = 0; k < 12; k++) {
                sBuf[k] = *(f32*)(t + 0x38 + k * 4);
            }
            found = 1;
        } else {
            found = 0;
        }
    }
    if (found != 0) {
        return &sBuf[9];
    }
    return (f32*)(arg0 + 0x18);
}

// 0x8006B808
// Spawns the child object for slot `spec` of the 0x37645F52-type object `obj` (default: the
// current slot's +0xC4), replacing the previous child (+0x160) and aligning its orientation.
void Prop_AttachProjectile(u8* p, u8* obj, u8* spec) {
    u8* slot = *(u8**)(*(u8**)(p + 0x1a0) + *(u8*)(*(u8**)(p + 4) + 0x35) * 4);
    if (obj == NULL) obj = *(u8**)(slot + 0xc4);
    s32 idx;
    if (*(u16*)spec & 1) idx = *(u8*)(spec + 2);
    else idx = -1;
    if (idx < 0) idx = (u32)AttachedEffects_FindRecord(p + 0x94, *(s32*)(slot + 0xcc));
    if (obj == NULL) return;
    if (*(u32*)obj != 0x37645F52u) return;
    if (idx < 0) return;
    u8* entry = *(u8**)(p + 0x98) + idx * 0xc8 + 0x5c;
    if (*(u8**)(obj + 0x120) != NULL) obj = *(u8**)(obj + 0x120);
    u8* child = (u8*)SpawnHelper(obj, 0);
    if (child == NULL) return;
    u8* old = *(u8**)(p + 0x160);
    if (old != NULL) (*(void (**)(u8*))(*(u8**)old + 0x58))(old);
    *(u8**)(p + 0x160) = child;
    *(s32*)(p + 0x164) = idx;
    f32 zero[3];
    zero[2] = 0.0f;
    zero[1] = 0.0f;
    zero[0] = 0.0f;
    Prop_OnHit(*(u8**)(p + 0x160), entry, zero, NULL, 0, 0x80, 0x80);
    QuatFromMtx((Quat*)(*(u8**)(*(u8**)(p + 0x160) + 4) + 0xc),
                (const f32*)(*(u8**)(p + 0x98) + *(s32*)(p + 0x164) * 0xc8 + 0x38));
}
}

// 0x8006B9CC
// 1 when the object's sub-record (at +0x160, then +0x4) has bit 2 set in its word at +0x20, else 0.
extern "C" s32 Prop_HasAttachedProjectile(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x160);
    if (sub == 0) {
        return 0;
    }
    u8* rec = *(u8**)(sub + 0x4);
    if ((*(u32*)(rec + 0x20) & 2) == 0) {
        return 0;
    }
    return 1;
}

extern "C" {
// 0x8006C068
// Bounces the position at +0x210 (velocity * dt-like step from +0x228/+0x234 ...) off the box
// limits at +0x244/+0x254 (x), +0x248/+0x258 (y), +0x24C/+0x25C (z), then pushes the new position into
// every attached overlay entry (ids 0x135..0x137).
void Prop_BounceInBox(u8* arg0, f32 t) {
    f32 x = *(f32*)(arg0 + 0x210) + (*(f32*)(arg0 + 0x234) * *(f32*)(arg0 + 0x228));
    f32 y = *(f32*)(arg0 + 0x214) + (*(f32*)(arg0 + 0x238) * *(f32*)(arg0 + 0x22C));
    f32 z = *(f32*)(arg0 + 0x218) + (*(f32*)(arg0 + 0x23C) * *(f32*)(arg0 + 0x230));
    f32 w = *(f32*)(arg0 + 0x21C) + 0.0f;
    if ((x > *(f32*)(arg0 + 0x244)) || (x < *(f32*)(arg0 + 0x254))) {
        x = ClampBetween(x, *(f32*)(arg0 + 0x244), *(f32*)(arg0 + 0x254));
    }
    if ((y > *(f32*)(arg0 + 0x248)) || (y < *(f32*)(arg0 + 0x258))) {
        y = ClampBetween(y, *(f32*)(arg0 + 0x248), *(f32*)(arg0 + 0x258));
    }
    if ((z > *(f32*)(arg0 + 0x24C)) || (z < *(f32*)(arg0 + 0x25C))) {
        z = ClampBetween(z, *(f32*)(arg0 + 0x24C), *(f32*)(arg0 + 0x25C));
    }
    *(f32*)(arg0 + 0x210) = x;
    *(f32*)(arg0 + 0x214) = y;
    *(f32*)(arg0 + 0x218) = z;
    *(f32*)(arg0 + 0x21C) = w;
    // (the original also kept dead locals with the clamped velocity flipped by -1)

    for (s32 i = 0; i < fn_801DA780((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0)); i++) {
        s32 off = 0;
        for (s32 j = 0; j < *(s32*)(*(u8**)(fn_801DA788((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0), i) + 0x10) + 0x6C); j++) {
            u8* e = *(u8**)(*(u8**)(fn_801DA788((*(GetObjFn*)(*(u8**)arg0 + 0xC))(arg0), i) + 0x10) + off + 0x70);
            if (e != NULL) {
                u8 type = *(u8*)(e + 0xC);
                OverlayFn fn = (OverlayFn)*(void**)(lbl_80348F38 + type * 4 + 0x24);
                fn(*(void**)(e + 0x8), 0x135, F32Bits(*(f32*)(arg0 + 0x210)));
                fn = (OverlayFn)*(void**)(lbl_80348F38 + *(u8*)(e + 0xC) * 4 + 0x24);
                fn(*(void**)(e + 0x8), 0x136, F32Bits(*(f32*)(arg0 + 0x214)));
                fn = (OverlayFn)*(void**)(lbl_80348F38 + *(u8*)(e + 0xC) * 4 + 0x24);
                fn(*(void**)(e + 0x8), 0x137, F32Bits(*(f32*)(arg0 + 0x218)));
            }
            off += 8;
        }
    }
}

// 0x8006C3FC
// Sets the object's white tint (0x210..0x21C) and unit scale (0x228..0x230), then pushes the world
// vector at world+0x1F8 into every overlay entry of every group (overlay ids 0x135..0x137).
void Prop_ApplyHighlight(u8* arg0) {
    f32 c = 0.003921569f * (f32)255;

    *(f32*)(arg0 + 0x210) = c;
    *(f32*)(arg0 + 0x228) = 1.0f;
    *(f32*)(arg0 + 0x214) = c;
    *(f32*)(arg0 + 0x22C) = 1.0f;
    *(f32*)(arg0 + 0x218) = c;
    *(f32*)(arg0 + 0x21C) = c;
    *(f32*)(arg0 + 0x230) = 1.0f;
    u8* world = *(u8**)gWorldState;
    f32 vx = *(f32*)(world + 0x1F8);
    f32 vy = *(f32*)(world + 0x1FC);
    f32 vz = *(f32*)(world + 0x200);

    for (s32 i = 0; i < fn_801DA780((*(GetFn*)(*(u8**)arg0 + 0xC))(arg0)); i++) {
        s32 off = 0;
        for (s32 j = 0; j < *(s32*)(*(u8**)(fn_801DA788((*(GetFn*)(*(u8**)arg0 + 0xC))(arg0), i) + 0x10) + 0x6C); j++) {
            u8* e = *(u8**)(*(u8**)(fn_801DA788((*(GetFn*)(*(u8**)arg0 + 0xC))(arg0), i) + 0x10) + off + 0x70);
            if (e != NULL) {
                f32 t = vx;
                (*(OverlayFn*)(lbl_80348F38 + *(u8*)(e + 0xC) * 4 + 0x24))(*(void**)(e + 0x8), 0x135, *(u32*)&t);
                t = vy;
                (*(OverlayFn*)(lbl_80348F38 + *(u8*)(e + 0xC) * 4 + 0x24))(*(void**)(e + 0x8), 0x136, *(u32*)&t);
                t = vz;
                (*(OverlayFn*)(lbl_80348F38 + *(u8*)(e + 0xC) * 4 + 0x24))(*(void**)(e + 0x8), 0x137, *(u32*)&t);
            }
            off += 8;
        }
    }
}
}

// 0x8006C65C
extern "C" u32 Prop_IsHighlighted(u8* a3) {
    return *(u8*)(a3 + 0x220);
}

// 0x8006C6AC
extern "C" void Prop_ClearHighlight(u8* a3) {
    a3[0x220] = 0;
    *(s32*)(a3 + 0x224) = -1;
    Prop_ApplyHighlight(a3);
}

extern "C" {
// 0x8006C6C0
// Sets the three RGBA-style 4-float colour/param records at +0x234, +0x244 and +0x254 for mode 0..8
// (any other mode uses the default record set).
void Prop_SetHighlightColours(u8* self, u32 mode) {
    f32 z = lbl_805FD4E8;
    f32 a[4], b[4], c[4];
    switch (mode) {
    case 0:
        a[0] = z; a[1] = z; a[2] = z; a[3] = z;
        b[0] = lbl_805FD540; b[1] = lbl_805FD540; b[2] = lbl_805FD540; b[3] = z;
        c[0] = z; c[1] = z; c[2] = z; c[3] = z;
        break;
    case 1:
        a[0] = lbl_805FD544; a[1] = lbl_805FD544; a[2] = lbl_805FD544; a[3] = z;
        b[0] = lbl_805FD548; b[1] = lbl_805FD548; b[2] = lbl_805FD548; b[3] = z;
        c[0] = lbl_805FD54C; c[1] = lbl_805FD54C; c[2] = lbl_805FD54C; c[3] = z;
        break;
    case 2:
        a[0] = z; a[1] = lbl_805FD550; a[2] = z; a[3] = z;
        b[0] = lbl_805FD508; b[1] = lbl_805FD52C; b[2] = z; b[3] = z;
        c[0] = lbl_805FD508; c[1] = lbl_805FD554; c[2] = z; c[3] = z;
        break;
    case 3:
        a[0] = z; a[1] = lbl_805FD550; a[2] = z; a[3] = z;
        b[0] = lbl_805FD520; b[1] = lbl_805FD558; b[2] = lbl_805FD540; b[3] = z;
        c[0] = lbl_805FD520; c[1] = z; c[2] = lbl_805FD540; c[3] = z;
        break;
    case 4:
        a[0] = lbl_805FD55C; a[1] = z; a[2] = z; a[3] = z;
        b[0] = lbl_805FD560; b[1] = lbl_805FD540; b[2] = lbl_805FD540; b[3] = z;
        c[0] = lbl_805FD554; c[1] = lbl_805FD540; c[2] = lbl_805FD540; c[3] = z;
        break;
    case 5:
        a[0] = lbl_805FD560; a[1] = lbl_805FD560; a[2] = lbl_805FD560; a[3] = z;
        b[0] = lbl_805FD560; b[1] = lbl_805FD560; b[2] = lbl_805FD560; b[3] = z;
        c[0] = lbl_805FD560; c[1] = lbl_805FD560; c[2] = lbl_805FD560; c[3] = z;
        break;
    case 6:
        a[0] = z; a[1] = z; a[2] = z; a[3] = z;
        b[0] = lbl_805FD508; b[1] = z; b[2] = z; b[3] = z;
        c[0] = lbl_805FD508; c[1] = z; c[2] = z; c[3] = z;
        break;
    case 7:
        a[0] = z; a[1] = z; a[2] = z; a[3] = z;
        b[0] = lbl_805FD508; b[1] = lbl_805FD560; b[2] = lbl_805FD560; b[3] = z;
        c[0] = lbl_805FD508; c[1] = lbl_805FD560; c[2] = lbl_805FD560; c[3] = z;
        break;
    case 8:
        a[0] = lbl_805FD560; a[1] = lbl_805FD560; a[2] = lbl_805FD560; a[3] = z;
        b[0] = lbl_805FD560; b[1] = lbl_805FD560; b[2] = lbl_805FD560; b[3] = z;
        c[0] = lbl_805FD560; c[1] = lbl_805FD560; c[2] = lbl_805FD560; c[3] = z;
        break;
    default:
        a[0] = z; a[1] = z; a[2] = lbl_805FD544; a[3] = z;
        b[0] = lbl_805FD560; b[1] = lbl_805FD560; b[2] = lbl_805FD560; b[3] = z;
        c[0] = z; c[1] = z; c[2] = z; c[3] = z;
        break;
    }
    for (s32 k = 0; k < 4; k++) {
        *(f32*)(self + 0x234 + k * 4) = a[k];
    }
    for (s32 k = 0; k < 4; k++) {
        *(f32*)(self + 0x244 + k * 4) = b[k];
    }
    for (s32 k = 0; k < 4; k++) {
        *(f32*)(self + 0x254 + k * 4) = c[k];
    }
}
}

typedef void (*ObjVisitFn)(u8* self, u8* other);

extern "C" {
s32 PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit);

s32 fn_801B52AC(u8* p);
}

extern "C" {
// 0x8006BDF4
// Pairwise interaction between two objects: when fn_801B52AC(arg1) == 6 and the distance test
// passes, fires the trigger actions attached to both; otherwise forwards to arg1's handler.
void Prop_Collide(u8* arg0, u8* arg1) {
    if (fn_801B52AC(arg1) != 6) {
        (*(ObjVisitFn*)(*(u8**)arg1 + 0x28))(arg1, arg0);
        return;
    }

    // Two 0x6C-byte result records (zeroed); type field 7 at +0x54.
    u8 recA[0x6C] = {};
    u8 recB[0x6C] = {};
    *(s32*)(recA + 0x54) = 7;
    *(s32*)(recB + 0x54) = 7;

    if (PhysicsBodiesCollide(*(u8**)(arg0 + 0x8C), 0xF62113D5u, *(u8**)(arg1 + 0x8C), 0xF62113D5u,
                    recA, recB, *(f32*)(arg0 + 0x28)) == 0) {
        return;
    }

    u8* a = *(u8**)(arg0 + 0x9C);
    if (a != NULL && ((*(u32*)(a + 0x7C) >> 27) & 0xF) != 0) {
        TriggerDoAction(a + 0x7C, arg0, arg1);
    }
    if (((*(u32*)(arg0 + 0x4C)) >> 27) & 0xF) {
        TriggerDoAction(arg0 + 0x4C, arg0, arg1);
    }
    a = *(u8**)(arg1 + 0x9C);
    if (a != NULL && ((*(u32*)(a + 0x7C) >> 27) & 0xF) != 0) {
        TriggerDoAction(a + 0x7C, arg1, arg0);
    }
    if (((*(u32*)(arg1 + 0x4C)) >> 27) & 0xF) {
        TriggerDoAction(arg1 + 0x4C, arg1, arg0);
    }
}
}

extern "C" {
void  Prop_SetState(u8* prop, u32 state, f32 t);                          // 0x800699E4

void  GameEntity_Reset(u8* p, s32 a, s32 b);                                 // 0x80062DC4

void  Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58

void   EffectTable_FreeBeam(u8* tbl, void* handle);                                 // 0x801C3E88

void  fn_801E839C(u8* p);                                               // 0x801E839C

BOOL  NetDriver_IsServerOrOffline(void);                                                // 0x801F5220

extern u8   gEffectTable[];         // 0x8047C7AC
}

extern "C" {
// 0x80069180
// Resets the object's runtime fields from its def (+0x9C), applies the def's flags/opacity,
// fires the def's and the object's trigger actions, then runs GameEntity_Reset(p, 0, a2).
s32 Prop_Reset(u8* p, s32 unused, s32 a2) {
    u8* def = *(u8**)(p + 0x9c);
    *(s32*)(p + 0x198) = 0;
    *(f32*)(p + 0x168) = 0.0f;
    *(f32*)(p + 0x16c) = 0.0f;
    *(f32*)(p + 0x170) = 0.0f;
    *(f32*)(p + 0x174) = 0.0f;
    *(f32*)(p + 0x19c) = 0.0f;
    *(f32*)(p + 0x1b0) = 0.0f;
    *(f32*)(p + 0x1b4) = 0.0f;
    *(f32*)(p + 0x1b8) = 0.0f;
    *(f32*)(p + 0x1bc) = 0.0f;
    *(f32*)(p + 0x1c0) = 0.0f;
    if (def != NULL) {
        f32 v = *(f32*)(def + 0x24);
        *(f32*)(p + 0x158) = v;
        if (a2 == 0) *(f32*)(*(u8**)(p + 4) + 0x24) = v;
        def = *(u8**)(p + 0x9c);
        *(s32*)(p + 0x15c) = *(s32*)(def + 0xbc);
        if (*(u8*)(def + 0x1c) != 0 && (*(s32 (**)(u8*))(*(u8**)p + 0x10))(p) != 0 &&
            !(*(u32*)(p + 0x15c) & 1)) {
            u8* st = *(u8**)(p + 4);
            *(u32*)(st + 0x20) |= 0x8000;
            st = *(u8**)(p + 4);
            *(u32*)(st + 0x20) |= 0x4000;
        }
        f32 alpha = 0.0f;
        if (*(s32*)(p + 0xa0) != 0) alpha = (f32)*(u8*)(*(u8**)(p + 4) + 0x38) / 255.0f;
        Prop_SetState(p, *(u8*)(*(u8**)(p + 4) + 0x35), alpha);
        u8* d2 = *(u8**)(p + 0x9c);
        if (d2 != NULL && ((*(u32*)(d2 + 0x98) >> 27) & 0xF)) TriggerDoAction(d2 + 0x98, p, NULL);
        if ((*(u32*)(p + 0x68) >> 27) & 0xF) TriggerDoAction(p + 0x68, p, NULL);
    }
    if (*(u32*)(*(u8**)(p + 0x9c) + 8) == 0x1AC481C5u) {
        gLaserLocators[0] = 0;
        gLaserEffects[0] = 0;
        gLaserLocators[1] = 0;
        gLaserEffects[1] = 0;
    }
    GameEntity_Reset(p, 0, a2);
    return 1; // asm returns r3 as left by the call chain (ends in Entity_Reset, which returns 1)
}

// 0x800696C4
// Despawn/disable hook: clears the motion fields, fires the def's and object's trigger actions
// and, for mode 2, the "gone" actions; for any mode releases the attachment at +0x160 and
// clears the two cached effect handles of the 0x1AC481C5 object type.
void Prop_Despawn(u8* p, s32 mode) {
    if (*(s32*)(p + 4) == 0) return;
    *(f32*)(p + 0x168) = 0.0f;
    *(f32*)(p + 0x16c) = 0.0f;
    *(f32*)(p + 0x170) = 0.0f;
    *(f32*)(p + 0x174) = 0.0f;
    Entity_UnregisterOnDespawn(p, mode);
    u8* def = *(u8**)(p + 0x9c);
    if (def != NULL && ((*(u32*)(def + 0x84) >> 27) & 0xF)) TriggerDoAction(def + 0x84, p, NULL);
    if ((*(u32*)(p + 0x54) >> 27) & 0xF) TriggerDoAction(p + 0x54, p, NULL);
    if (mode != 0 && mode == 2) {
        if (!(*(u32*)(*(u8**)(p + 4) + 0x20) & 0x08000000)) {
            EffectRows_FreeAllItems(p + 0x94);
            u8* d2 = *(u8**)(p + 0x9c);
            if (d2 != NULL && ((*(u32*)(d2 + 0x78) >> 27) & 0xF)) TriggerDoAction(d2 + 0x78, p, NULL);
            if ((*(u32*)(p + 0x48) >> 27) & 0xF) TriggerDoAction(p + 0x48, p, NULL);
            *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x08000000;
        }
        fn_801E839C(p + 0xfc);
        *(u8*)(*(u8**)(p + 4) + 0x35) = 0;
        *(u8*)(*(u8**)(p + 4) + 0x36) = 0;
        if (NetDriver_IsServerOrOffline() != 0 || *(u32*)(p + 0xec) == 0x6C938971u) {
            u8* st = *(u8**)(p + 4);
            if (*(s32*)(st + 0x28) > 0) *(u32*)(st + 0x20) |= 0x20000;
        }
    }
    if (mode != 0) {
        s32 saved = gWorldLockFlag;
        gWorldLockFlag = 0;
        u8* o = *(u8**)(p + 0x160);
        if (o != NULL) (*(void (**)(u8*))(*(u8**)o + 0x58))(o);
        *(u8**)(p + 0x160) = NULL;
        *(s32*)(p + 0x164) = -1;
        gWorldLockFlag = saved;
    }
    if (*(u32*)(*(u8**)(p + 0x9c) + 8) == 0x1AC481C5u && mode != 0) {
        for (s32 i = 0; i < 2; i++) {
            if (gLaserEffects[i] != 0) {
                EffectTable_FreeBeam(gEffectTable, (void*)(intptr_t)gLaserEffects[i]);
                gLaserEffects[i] = 0;
            }
            gLaserLocators[i] = 0;
        }
    }
}
}

extern "C" {
s32    fn_80063D6C(u8* self, u8* a, void* pos, u8* b, s32 c, s32 d, s32 e);   // 0x80063D6C

void   fn_800645C8(u8* self, void* pos);                                  // 0x800645C8

void   ProjectileAnimate(u8* self, s32 a, s32 b, s32 c);                        // 0x800653F4

void*  MemAllocCounted(s32 n);                                                // 0x801D40E0

u32    fn_801F38F8(u8* a3);                                               // 0x801F38F8

u8*    AudioListeners_Reset(u8* v);                                              // 0x80209814

extern void* gVoiceSfxHandle;                   // 0x805FBBAC (voice SFX handle)
}

extern "C" {
// 0x80065200
// Prop hit: runs the hit test under the lock, plays the hit sound, calls the prop's vtable +0x14
// handler and posts an event with the prop's two vectors. Returns 0 when the test fails, else 1.
s32 Prop_OnHit(u8* arg0, u8* arg1, void* arg2, u8* arg3, s32 arg4, s32 arg5, s32 arg6) {
    ScopedLock lock;

    ScopedLockCtor(&lock);
    if (fn_80063D6C(arg0, arg1, arg2, arg3, arg4, arg5, arg6) == 0) {
        ScopedLockDtor(&lock, -1);
        return 0;
    }
    fn_800645C8(arg0, arg2);
    u8* snd = *(u8**)(*(u8**)(arg0 + 0x228) + 0x108);
    if (snd != NULL) {
        if (*(u8*)(snd + 0x5) & 1) {
            if (*(s32*)(arg0 + 0x250) < 0) {
                if (gVoiceSfxHandle == NULL) {
                    void* v = MemAllocCounted(1);
                    if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                    gVoiceSfxHandle = v;
                }
                *(s32*)(arg0 + 0x250) = PlaySoundAt((u8*)(*(u8**)(*(u8**)(arg0 + 0x228) + 0x108)), (s32)arg0, (u8*)(*(void**)(arg0 + 0x4)), 0);
            }
        } else {
            PlaySoundAt((u8*)snd, (s32)NULL, (u8*)(*(void**)(arg0 + 0x4)), 0);
        }
    }
    (*(VisFn*)(*(u8**)arg0 + 0x14))(arg0, 0);
    s32 x = *(s32*)(*(u8**)(arg0 + 0x228) + 0x10);
    if (x != 0) {
        ProjectileAnimate(arg0, x, 1, 1);
    }
    ScopedLockDtor(&lock, -1);
    if (!(*(u32*)(*(u8**)(arg0 + 0x4) + 0x20) & 0x04000000)) {
        u8* ev;
        if (*(u8**)(arg0 + 0x23C) != NULL && fn_801F38F8(*(u8**)(arg0 + 0x23C)) != 0) {
            ev = (u8*)EventPost(0, *(u8**)(arg0 + 0x23C));
        } else {
            ev = (u8*)EventPost(0, NULL);
        }
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = *(f32*)(arg0 + 0x194);
            *(f32*)(ev + 0x8) = *(f32*)(arg0 + 0x198);
            *(f32*)(ev + 0xC) = *(f32*)(arg0 + 0x19C);
            *(f32*)(ev + 0x10) = *(f32*)(arg0 + 0x1AC);
            *(f32*)(ev + 0x14) = *(f32*)(arg0 + 0x1B0);
            *(f32*)(ev + 0x18) = *(f32*)(arg0 + 0x1B4);
            *(u8**)(ev + 0x1C) = *(u8**)(arg0 + 0x228);
            *(s32*)(ev + 0x20) = *(s32*)(arg0 + 0x30);
        }
    }
    return 1;
}
}
