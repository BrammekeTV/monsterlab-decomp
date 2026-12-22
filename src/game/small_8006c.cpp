// Small functions in 0x8006xxxx-0x8006Cxxx: random float helper, projectile script callbacks,
// entity event/animation helpers and the item-slot release helpers.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern f32 lbl_805FD4C8;            // 0x805FD4C8 (float scale for the random value)
extern f32 lbl_805FD4D8;            // 0x805FD4D8 (threshold for fn_80067BB0)
extern f32 lbl_805FD4E8;            // 0x805FD4E8 (threshold for Prop_IsDead)
extern f32 lbl_805FD4EC;            // 0x805FD4EC (float argument for Prop_TriggerExplode)
extern f32 lbl_805FD568;            // 0x805FD568 (float constant stored into prop fields)
extern u8  gCollisionPrimitiveSphereVtable[];          // 0x80383A88 (vtable)
extern u8  gEntityHazardPropVtable[];          // 0x8035A170 (vtable)
extern u8  gEntityChallengeProjectorVtable[];          // 0x8035A268 (vtable)
extern u8  gParticleEffectMgr[];          // 0x8047C760 (effect manager, see debris.cpp)

// ScopedLock is a 4-byte RAII guard (see props.cpp / small_800Fc.cpp).
struct ScopedLock { u8 pad[4]; };

// Virtual slot signatures used by the calls below (self pointer first, float last).
typedef void*  (*VFnRetPtr0)(u8* self);
typedef void   (*VFnVoid0)(u8* self);
typedef void   (*VFnDel)(u8* self, s32 flag);
typedef void*  (*VFnSlot50)(u8* self, u8* obj, s32 a, s32 b, s32 c, f32 f);
typedef void   (*VFnSlot50Void)(u8* self, u8* obj, s32 kind, s32 b, void* c, f32 f);

extern "C" {
u32   RandomU32(void);                                       // 0x80143460
void  ScopedLockCtor(ScopedLock* l);                         // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);              // 0x801F53B0
void  Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58
void  Projectile_ReleaseAttachments(u8* p, s32 a1);                            // 0x80068B50
void  Entity_Teardown(u8* p);                                    // 0x801B4520
void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                    // 0x8012F8B8
s32   AnimSetFindClip(void* set, s32 anim);                  // 0x801AC2FC
void  PropPlayAnim(void* prop, int a, int b, BOOL once);     // 0x80069350
void  AnimPlayer_SetTimeFraction(void* p, f32 t);                           // 0x8018BEA4
void  AnimPlayerRestart(void* p);                                  // 0x8018C3D0
void  Entity_HandleEvent(u8* obj, u8* ev);                          // 0x801B5D94
void  Prop_ApplyHighlight(u8* p);                                    // 0x8006C3FC
void Prop_SetHighlightColours(u8* self, u32 mode);                                    // 0x8006C6C0
void  ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                        // 0x801C83AC (small_800D.cpp)
void  fn_801C849C(u8* mgr, u8* item);                        // 0x801C849C
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);        // 0x800690D4 (base ctor)
s32   Prop_Reset(u8* p, s32 a1, s32 a2);                                    // 0x80069180
void  Entity_Prop_Activate(u8* p, s32 a1);                            // 0x80069638
void  fn_801BB478(u8* p, s32 a1);                            // 0x801BB478
void  Prop_Despawn(u8* p, s32 a1);                            // 0x800696C4
s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner); // 0x801C80E0
u8*   GameEntity_Delete(u8* p, s32 del);                           // 0x80062CE0 (base dtor)
void  operator_delete(void* p);                              // 0x801D426C

typedef void* (*SpawnFn)(void*, u32, const f32*, void*);

// 0x800677D0
// Returns a random float between lo and hi: lo + (hi - lo) * scaled RandomU32().
f32 RandomFloatRange(f32 lo, f32 hi) {
    u32 u = RandomU32();
    f32 span = hi - lo;
    f32 scale = lbl_805FD4C8 * (f32)u;
    return lo + span * scale;
}

// 0x80067BB0
// Does nothing unless f1 is above lbl_805FD4D8. Otherwise reads the kind from obj's record
// (+0x228; kind 0xC when there is no record), copies the record value (+8) into the item's
// slot +0x60C or +0x1A8 (by the item's flags) and calls the item's virtual slot 0x50.
void fn_80067BB0(u8* obj, u8* item, s32 a2, void* a3, f32 t) {
    if (t <= lbl_805FD4D8) return;
    u8* rec = *(u8**)(obj + 0x228);
    s32 kind;
    if (rec == 0) {
        kind = 0xc;
    } else {
        u8* sub = *(u8**)(rec + 0x14c);
        kind = *(s32*)(sub + 0x4c);
    }
    // The original reads rec+8 unconditionally, so rec is assumed non-null here.
    s32 flags = *(s32*)(*(u8**)(item + 4) + 0x1c);
    if (flags & 0x10) {
        *(u32*)(item + 0x60c) = *(u32*)(rec + 8);
    } else if (flags & 0x40) {
        *(u32*)(item + 0x1a8) = *(u32*)(rec + 8);
    }
    (*(VFnSlot50Void*)(*(u8**)item + 0x50))(item, obj, kind, (s32)(s8)a2, a3, t);
}

// 0x80068AE0
// Runs under a scoped lock: a nonzero flag calls Projectile_ReleaseAttachments(obj, 1), a zero flag calls Entity_UnregisterOnDespawn(obj).
void Projectile_Despawn(u8* obj, s32 flag) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    if (flag != 0) Projectile_ReleaseAttachments(obj, 1);
    if (flag == 0) Entity_UnregisterOnDespawn(obj, 0);
    ScopedLockDtor(&lock, -1);
}

// 0x80068DF0
// Calls Projectile_ReleaseAttachments(obj, 1), then Entity_Teardown(obj).
void Projectile_Teardown(u8* obj) {
    Projectile_ReleaseAttachments(obj, 1);
    Entity_Teardown(obj);
}

// 0x80068F78
// Script callback (type 0x7): calls Entity_ConstructByType(obj, 0, 7); if the record at obj+0x22C exists,
// clears its +4 word and sets its vtable to gCollisionPrimitiveSphereVtable. Always returns true.
u32 FixUpProjectileEntityCallback(u32 a0, u32 a1) {
    u8* obj = (u8*)a0;
    Entity_ConstructByType(obj, 0, 7);
    u8* rec = *(u8**)(obj + 0x22c);
    if (rec != 0) {
        *(u32*)(rec + 4) = 0;
        *(void**)rec = gCollisionPrimitiveSphereVtable;
    }
    return 1;
}

// 0x80068FD4
// Script callback (type 0x7): calls the object's virtual slot 0x8 with flag -1. Always returns true.
u32 DemolishProjectileEntityCallback(u32 a0, u32 a1) {
    u8* obj = (u8*)a0;
    (*(VFnDel*)(*(u8**)obj + 0x8))(obj, -1);
    return 1;
}

// 0x80069028
// Returns 1 when the float at sub+0x24 (sub = obj+4) is at most lbl_805FD4E8 and the byte at
// sub+0x35 is at least obj+0x1A4 minus one; otherwise 1 only when sub+0x35 is nonzero and
// bit 0x20 of sub+0x20 is set.
s32 Prop_IsDead(u8* obj) {
    u8* sub = *(u8**)(obj + 4);
    f32 f = *(f32*)(sub + 0x24);
    bool c1 = (f <= lbl_805FD4E8);
    s32 idx = *(s32*)(obj + 0x1a4) - 1;
    s32 b = *(u8*)(sub + 0x35);
    if (b >= idx && c1) return 1;
    if (b == 0) return 0;
    if ((*(u32*)(sub + 0x20) & 0x20) == 0) return 0;
    return 1;
}

// 0x80069090
// Proceeds only when both low bits of sub+0x20 (sub = obj+4) are set. Then clears obj+0x1A8 and
// calls the object's virtual slot 0x50 with (obj, 7, 0, 0, lbl_805FD4EC). Otherwise returns obj.
void* Prop_TriggerExplode(u8* obj) {
    u8* sub = *(u8**)(obj + 4);
    if (((~*(u32*)(sub + 0x20)) & 3) != 0) return obj;
    *(u32*)(obj + 0x1a8) = 0;
    return (*(VFnSlot50*)(*(u8**)obj + 0x50))(obj, obj, 7, 0, 0, lbl_805FD4EC);
}

// 0x80069538
// If obj+0x9C has a set (+0x48) and the set has a clip for anim, plays that clip on the prop
// (no loop, not once). Otherwise does nothing.
void Prop_PlayClip(u8* obj, s32 anim) {
    u8* c = *(u8**)(obj + 0x9c);
    if (c == 0) return;
    void* set = *(void**)(c + 0x48);
    if (set == 0) return;
    s32 clip = AnimSetFindClip(set, anim);
    if (clip < 0) return;
    PropPlayAnim(obj, clip, 0, 0);
}

// 0x80069598
// Same lookup as Prop_PlayClip (obj+0x9C -> set +0x48), then plays the clip on the prop with
// both flags set, without the negative check.
void Prop_PlayClipForced(u8* obj, s32 anim) {
    u8* c = *(u8**)(obj + 0x9c);
    if (c == 0) return;
    void* set = *(void**)(c + 0x48);
    if (set == 0) return;
    s32 clip = AnimSetFindClip(set, anim);
    PropPlayAnim(obj, clip, 1, 1);
}

// 0x800695F0
// Calls the object's virtual slot 0x10; if it returns a non-null object, calls AnimPlayer_SetTimeFraction on it with t.
void Prop_SetClipTimeFraction(u8* obj, f32 t) {
    void* r = (*(VFnRetPtr0*)(*(u8**)obj + 0x10))(obj);
    if (r != 0) AnimPlayer_SetTimeFraction(r, t);
}

// 0x8006B974
// Calls the virtual slot 0x58 of the held child at +0x160 (if any), then clears +0x160 and sets +0x164 to -1.
void Prop_RemoveAttachedProjectile(u8* obj) {
    u8* h = *(u8**)(obj + 0x160);
    if (h != 0) {
        (*(VFnVoid0*)(*(u8**)h + 0x58))(h);
    }
    *(void**)(obj + 0x160) = 0;
    *(s32*)(obj + 0x164) = -1;
}

// 0x8006BFF8
// Event handler. When the event word's 7-bit field at bits 5..11 is 0x5F and obj+0xA0 is set,
// calls AnimPlayerRestart on that pointer. Then calls Entity_HandleEvent(obj, ev).
void Prop_HandleEvent(u8* obj, u8* ev) {
    u32 w = *(u32*)ev;
    u32 kind = (w >> 20) & 0x7f;
    if (kind == 0x5f) {
        u8* p = *(u8**)(obj + 0xa0);
        if (p != 0) AnimPlayerRestart(p);
    }
    Entity_HandleEvent(obj, ev);
}

// 0x8006C66C
// Sets the byte at +0x220 to 1, stores the state at +0x224, then picks the state's tint colours
// (Prop_SetHighlightColours: r4 still holds the state) and refreshes the object (Prop_ApplyHighlight).
void Prop_SetHighlight(u8* obj, s32 state) {
    *(s32*)(obj + 0x224) = state;
    *(u8*)(obj + 0x220) = 1;
    Prop_SetHighlightColours(obj, (u32)state);
    Prop_ApplyHighlight(obj);
}

// 0x8006CC14
// If obj+0xA8 holds an item, hands it to the manager gParticleEffectMgr (ParticleEffectMgr_ReleaseGroup when a1 != 0,
// otherwise fn_801C849C) and clears +0xA8.
void EntityReleaseParticleEffect(u8* obj, s32 a1) {
    u8* item = *(u8**)(obj + 0xa8);
    if (item == 0) return;
    if (a1 != 0) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
    } else {
        fn_801C849C(gParticleEffectMgr, item);
    }
    *(void**)(obj + 0xa8) = 0;
}

// 0x8006CCC4
// Init: runs the base init Entity_Prop_Construct(obj, a1, a2, a3), sets the vtable to gEntityHazardPropVtable, and if a
// sub-object is attached at +4, sets flag 0x8000 in its +0x1C and byte 0x0F at its +0x34. Returns obj.
u8* Entity_Hazard_Prop_Construct(u8* obj, s32 a1, void* a2, s32 a3) {
    Entity_Prop_Construct(obj, a1, a2, a3);
    *(void**)obj = gEntityHazardPropVtable;
    u8* sub = *(u8**)(obj + 4);
    if (sub != 0) {
        *(u32*)(sub + 0x1c) |= 0x8000;
        *(u8*)(sub + 0x34) = 0x0f;
    }
    return obj;
}

// 0x8006CD24
// Calls Prop_Reset(obj), sets the float at +0x264 to lbl_805FD568, sets bit 0x02000000 in
// sub+0x20 (sub = obj+4) and returns 1.
s32 Hazard_Reset(u8* obj, s32 a1, s32 a2) {
    Prop_Reset(obj, a1, a2);
    *(f32*)(obj + 0x264) = lbl_805FD568;
    u8* sub = *(u8**)(obj + 4);
    *(u32*)(sub + 0x20) |= 0x02000000;
    return 1;
}

// 0x8006CE08
// Releases the item at obj+0xA8 through fn_801C849C (manager gParticleEffectMgr) and clears +0xA8.
void Hazard_StopEffect(u8* obj) {
    u8* item = *(u8**)(obj + 0xa8);
    if (item != 0) {
        fn_801C849C(gParticleEffectMgr, item);
        *(void**)(obj + 0xa8) = 0;
    }
}

// 0x8006CE50
// If obj+0xA4 points to a block whose first pointer is set, calls fn_801BB478(that, 1). Then clears
// the float at +0x264 to lbl_805FD568 and the word at +0x268, and calls Entity_Prop_Activate(obj, a1).
void Entity_Hazard_Prop_Activate(u8* obj, s32 a1) {
    u8* p = *(u8**)(obj + 0xa4);
    if (p != 0 && *(u8**)p != 0) {
        fn_801BB478(*(u8**)p, 1);
    }
    *(f32*)(obj + 0x264) = lbl_805FD568;
    *(s32*)(obj + 0x268) = 0;
    Entity_Prop_Activate(obj, a1);
}

// 0x8006CEC0
// Releases the item at obj+0xA8 through ParticleEffectMgr_ReleaseGroup (manager gParticleEffectMgr) if set and clears +0xA8,
// then calls Prop_Despawn(obj, a1).
void Hazard_Despawn(u8* obj, s32 a1) {
    u8* item = *(u8**)(obj + 0xa8);
    if (item != 0) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
        *(void**)(obj + 0xa8) = 0;
    }
    Prop_Despawn(obj, a1);
}

// 0x8006CB78
// Releases any held effect, then spawns a replacement at the object's scene
// position and stores its handle in the object's effect slot.
void EntitySpawnParticleEffect(u8* obj, u32 effect) {
    u8* old = *(u8**)(obj + 0xA8);
    if (old != NULL) {
        ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, old);
        *(void**)(obj + 0xA8) = NULL;
    }
    if (effect != 0) {
        u8* node = *(u8**)(obj + 4);
        f32 pos[4] = { *(f32*)(node + 0), *(f32*)(node + 4), *(f32*)(node + 8), lbl_805FD4E8 };
        ((SpawnFn)SpawnEffectAt)(gParticleEffectMgr, effect, pos, obj + 0xA8);  // 4th arg: handle slot
    }
}

// 0x8006CD70
// Releases the held effect and immediately spawns a new effect at the object's
// scene position, using the same handle slot.
void Hazard_StartEffect(u8* obj, u32 effect) {
    u8* old = *(u8**)(obj + 0xA8);
    if (old != NULL) {
        fn_801C849C(gParticleEffectMgr, old);
        *(void**)(obj + 0xA8) = NULL;
    }
    u8* node = *(u8**)(obj + 4);
    f32 pos[4] = { *(f32*)(node + 0), *(f32*)(node + 4), *(f32*)(node + 8), lbl_805FD568 };
    ((SpawnFn)SpawnEffectAt)(gParticleEffectMgr, effect, pos, obj + 0xA8);  // 4th arg: handle slot
}

// 0x8006CF24
// Runs the common base destructor and frees the object when requested.
u8* Hazard_Delete(u8* obj, s32 del) {
    if (obj != NULL) {
        GameEntity_Delete(obj, 0);
        if (del > 0) operator_delete(obj);
    }
    return obj;
}

// 0x8006CFA4
// Constructs the effect-bearing entity and marks its scene node with the
// effect-attachment mode.
u8* Entity_Challenge_Projector_Construct(u8* obj, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(obj, a, params, b);
    *(void**)obj = gEntityChallengeProjectorVtable;
    u8* node = *(u8**)(obj + 4);
    if (node != NULL) {
        *(u32*)(node + 0x1C) |= 0x10000;
        *(u8*)(node + 0x34) = 0x10;
    }
    return obj;
}

// 0x8006D004
// Starts the effect-bearing entity and enables its scene-node update bit.
s32 Entity_Challenge_Projector_Reset(u8* obj, s32 a, s32 b) {
    Prop_Reset(obj, a, b);
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x02000000;
    return 1;
}
}
