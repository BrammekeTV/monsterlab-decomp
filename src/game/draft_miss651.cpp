// Battle / UI per-frame functions (0x8002xxxx - 0x8005xxxx).
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*ObjFn)(u8*, u8*);           // object virtual taking one pointer

extern "C" {
u8*   CharacterGetGround(u8* c);                              // 0x8005A520
void  CharacterSetMoved(u8* c);                               // 0x800533C8
void  CharacterSetRotated(u8* c);                             // 0x800533EC

void* PhysicsBodyGet(void* handle);                           // 0x801B1840

void  RayHitInit(u8* hit);                                    // 0x80055CD8
BOOL  RayQueryCast(u8* q, void* world, u32 filter, u8* hit, u8* hit2);   // 0x801B203C

void  ScalarSet(f32* out, f32 v);                             // 0x80053250

void  Vec3AddTo(Vec3* v, const Vec3* d);                      // 0x800544FC
void  Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);  // 0x80053224
void  Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);       // 0x80053370

u8*   fn_800526DC(u8* c);                                     // 0x800526DC
f32   fn_8005334C(u8* a3);                                    // 0x8005334C
u8*   fn_80053410(u8* c);                                     // 0x80053410
void  CharacterFireSlotTriggers(u8* obj, s32 slot, void* other);              // 0x8005379C
u32   fn_80053ACC(u8* c, s32 mask);                           // 0x80053ACC
void  fn_80053AE8(u8* a3, s32 a4);                            // 0x80053AE8
u32   fn_80054A30(u8* c);                                     // 0x80054A30
void  CollisionPrimitive_LineSeg_ConstructEmpty(u8* a3);                                    // 0x8005678C
u8*   CollisionPrimitive_LineSeg_Delete(u8* p, s32 del);                            // 0x800567A4
void   fn_800567FC(u8* a3, u8* a4);                            // 0x800567FC
void   fn_80056818(u8* a3, u8* a4);                            // 0x80056818
BOOL  fn_80056834(u8* obj);                                   // 0x80056834

s32   PhysicsBodyListsCollide(u8* a, u32 hashA, u8* b, u32 hashB, u8* outA, u8* outB, s32 c, s32 d, u8 e);   // 0x801B19C4
s32   PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit);   // 0x801B1DD4
s32   fn_801B52AC(u8* p);                                     // 0x801B52AC
s32   EntityFilter_Passes(u8* p, u8* obj);                            // 0x801B7A4C

extern u8   gWorldState[];          // 0x803E6D00 (first word: world block pointer)

extern f32  lbl_805FD358;           // 0x805FD358
}

extern "C" {

// 0x8005628C
// Collision response between two characters, dispatched on the type of the second (fn_801B52AC):
// type 4 (solid), 6 (swept) and 8 (trigger). Types 4 / 6 run the part-vs-part hit test
// (PhysicsBodyListsCollide) and notify both objects (virtual 0x5C / 0x60), then call virtual 0xBC (arg0, arg1).
void CharacterBase_Collide(u8* arg0, u8* arg1) {
    u8 hitA[0x6C], hitB[0x6C];
    RayHitInit(hitA);
    RayHitInit(hitB);
    s32 type = fn_801B52AC(arg1);

    if (type == 4) {
        if (fn_80053ACC(arg0, 0x40000000) != 0) return;
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u8* extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
        s32 airborne = 0;
        if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0x7F20C9C6u, h0, h1, airborne, (s32)extra, 0) != 0) {
            (*(ObjFn*)(*(u8**)arg0 + 0x5C))(arg0, h0);
            (*(ObjFn*)(*(u8**)arg1 + 0x5C))(arg1, h1);
        } else {
            extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
            airborne = 0;
            if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
            if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, (s32)extra, 0) != 0) {
                CharacterFireSlotTriggers(arg0, 6, arg1);
                CharacterFireSlotTriggers(arg1, 6, arg0);
            }
        }
        (*(ObjFn*)(*(u8**)arg0 + 0xBC))(arg0, arg1);
        return;
    }

    if (type == 6) {
        if (fn_80053ACC(arg0, 0x02000000) != 0) return;
        s32 blocked = 0;
        if (arg0 == *(u8**)(*(u8**)gWorldState + 8)) {
            // Player character: sweep from the previous to the current position first.
            u8 query[0x6C], sweepA[0x6C], sweepB[0x6C];
            CollisionPrimitive_LineSeg_ConstructEmpty(query);
            *(s32*)(query + 0xC) = 5;
            RayHitInit(sweepA);
            RayHitInit(sweepB);
            u8* body = (u8*)PhysicsBodyGet(*(void**)(arg0 + 0x8C));
            fn_800567FC(query, body + 0x20);
            Vec3 delta;
            Vec3Sub(&delta, (const Vec3*)(body + 0x14), (const Vec3*)(body + 0x20));
            fn_80056818(query, (u8*)&delta);
            if (RayQueryCast(query, *(void**)(arg1 + 0x8C), 0xF62113D5u, sweepA, sweepB) != 0) {
                if (fn_80053ACC(arg1, 0x02000000) == 0) {
                    f32 scale;
                    ScalarSet(&scale, lbl_805FD358);
                    Vec3 d, push;
                    Vec3Sub(&d, (const Vec3*)sweepA, (const Vec3*)(body + 0x14));
                    Vec3MulScalar(&push, &d, &scale);
                    Vec3AddTo((Vec3*)fn_800526DC(arg0), &push);
                    Vec3AddTo((Vec3*)(body + 0x14), &push);
                    CharacterSetMoved(arg0);
                    CharacterSetRotated(arg0);
                } else {
                    blocked = 1;
                    CharacterFireSlotTriggers(arg0, 6, arg1);
                    CharacterFireSlotTriggers(arg1, 6, arg0);
                }
            }
            CollisionPrimitive_LineSeg_Delete(query, -1);
        }
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u8* extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
        s32 airborne = 0;
        if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, (s32)extra, 0) != 0) {
            (*(ObjFn*)(*(u8**)arg0 + 0x60))(arg0, h0);
            fn_80053AE8(arg0 + 0x838, 0x10);
            if (blocked == 0) {
                CharacterFireSlotTriggers(arg0, 6, arg1);
                CharacterFireSlotTriggers(arg1, 6, arg0);
            }
        }
        (*(ObjFn*)(*(u8**)arg0 + 0xBC))(arg0, arg1);
        return;
    }

    if (type == 8) {
        if (fn_80053ACC(arg1, 0x04000000) != 0) return;
        if (fn_80056834(arg1) == 0) return;
        u8* link = *(u8**)(arg1 + 0x204);
        if (link != NULL && EntityFilter_Passes(link, arg0) == 0) return;
        u8 h0[0x6C], h1[0x6C];
        RayHitInit(h0);
        RayHitInit(h1);
        u32 filter = 0x7F20C9C6u;
        if (PhysicsBodyGet(*(void**)fn_80053410(arg0)) == NULL) filter = 0xF62113D5u;
        // f1 (limit) is the f32 return value of fn_8005334C, passed straight through
        f32 limit = fn_8005334C(arg0);
        if (PhysicsBodiesCollide(*(u8**)(arg0 + 0x8C), filter, *(u8**)(arg1 + 0x8C), 0x4C7ED036u, h0, h1, limit) != 0) {
            (*(ObjFn*)(*(u8**)arg1 + 0xBC))(arg1, h1);
        }
    }
}

}  // extern "C"
