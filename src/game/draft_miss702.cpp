// Small functions batch miss702 (0x8004-0x800Dxxxx). Verified against the asm.
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VoidSelfIntFn)(u8* self, s32 a);
typedef void (*ObjVisitFn)(u8* self, u8* other);

extern "C++" void* gEventMgr;

extern "C" {

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);

void ScopedLockCtor(ScopedLock* l);
void ScopedLockDtor(ScopedLock* l, s32 flags);

s32 TriggerDoAction(void* action, void* a1, void* a2);

void Vec3Copy(Vec3* out, const Vec3* v);
void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);
u8* fn_800526DC(u8* a3);
u32 fn_80053ACC(u8* c, s32 mask);
void Entity_Dynamic_Update(u8* p, f32 t, s32 flag);
u8* LightAttachToZoneWorld(u8* attachment);
void fn_800645AC(u8* a3, u8* a4);
void Projectile_UpdateNode(u8* arg0, f32 dt);
void Projectile_OrientToVelocity(u8* p);
void Projectile_UpdateTimer(u8* p, f32 t);
s32 fn_80065F40(u8* p);
void Projectile_Move(u8* arg0, f32 farg0);
u32 fn_80065FE4(u8* a3);
s32 Vec3IsNearZero(const f32* v);
void Projectile_ApplyVectorToChildren(u8* list, const f32* vec);
void Projectile_ComputeHalfExtent(u8* p);

s32 PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit);

s32 fn_801B52AC(u8* p);

extern f32 lbl_805FD468;

// 0x80065D1C
// Per-frame update of a moving object: steps its timer and position, and sends the
// junction/move helpers depending on the flags at +0x244 and the timer at +0x230.
void Projectile_Update(u8* arg0, f32 dt) {
    if (fn_80053ACC(arg0, 1) == 0) return;

    if (*(f32*)(arg0 + 0x230) <= lbl_805FD468 && !(*(u32*)(arg0 + 0x244) & 0x20000)) {
        Projectile_UpdateTimer(arg0, dt);
        return;
    }

    u8* o228 = *(u8**)(arg0 + 0x228);
    if (*(s32*)(o228 + 0xB4) == 0) fn_80065F40(arg0);

    if (fn_80065FE4(arg0) == 0) {
        *(f32*)(arg0 + 0x230) = *(f32*)(arg0 + 0x230) - dt;
    }
    Projectile_Move(arg0, dt);
    Projectile_OrientToVelocity(arg0);

    if (*(void**)(arg0 + 0x25C) != NULL) {
        u8* a = fn_800526DC(arg0);
        fn_800645AC(*(u8**)(arg0 + 0x25C), a);
        LightAttachToZoneWorld(*(u8**)(arg0 + 0x25C));
    }

    if (*(s32*)(arg0 + 0x234) != 0 || *(s32*)(arg0 + 0x238) != 0) {
        Projectile_ComputeHalfExtent(arg0);
    }

    if (*(void**)(arg0 + 0xA8) != NULL && !(*(u32*)(arg0 + 0x244) & 0x1000)) {
        Vec3 tmp;
        Vec3Sub(&tmp, *(Vec3**)(arg0 + 4), (Vec3*)(arg0 + 0x1A0));
        if (Vec3IsNearZero((const f32*)&tmp) == 0) {
            Projectile_ApplyVectorToChildren(*(u8**)(arg0 + 0xA8), (const f32*)&tmp);
        }
    }

    Vec3Copy((Vec3*)(arg0 + 0x1A0), *(Vec3**)(arg0 + 4));
    Vec3Copy((Vec3*)(arg0 + 0x18), *(Vec3**)(arg0 + 4));
    Projectile_UpdateNode(arg0, dt);
    Entity_Dynamic_Update(arg0, dt, 0);
}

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

// 0x80095160
// Sends the "done" event to the object at +0x90, then to every object in the list at +0x9C
// (count at +0x1B4) and to the one at +0x94. Each target is updated under a scoped lock.
void ReactorLeak_OnGameplayEnter(u8* arg0) {
    u8* a = *(u8**)(arg0 + 0x90);
    if (a != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VoidSelfIntFn*)(*(u8**)a + 0x14))(a, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x90), NULL, 0x437B3D65u, 0, 0, 1, 0);
    }

    s32 count = *(s32*)(arg0 + 0x1B4);
    for (s32 i = 0; i < count; i++) {
        u8* o = *(u8**)(arg0 + 4 * i + 0x9C);
        if (o != NULL) {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VoidSelfIntFn*)(*(u8**)o + 0x14))(o, 1);
            ScopedLockDtor(&lock, -1);
            EventSend(gEventMgr, o, NULL, 0x437B3D65u, 0, 0, 1, 0);
        }
    }

    u8* b = *(u8**)(arg0 + 0x94);
    if (b != NULL) {
        ScopedLock lock;
        ScopedLockCtor(&lock);
        (*(VoidSelfIntFn*)(*(u8**)b + 0x14))(b, 1);
        ScopedLockDtor(&lock, -1);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, 0x437B3D65u, 0, 0, 1, 0);
    }
}

}  // extern "C"
