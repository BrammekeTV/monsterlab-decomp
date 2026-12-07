// Battle / UI per-frame functions (0x8002xxxx - 0x8005xxxx).
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*ObjFn)(u8*, u8*);           // object virtual taking one pointer

typedef void (*PropSetFn)(u8*, s32, u32);  // dispatch table entry: set property (object, id, float bits)
typedef u8* (*ObjGetFn)(u8*);              // object virtual returning a pointer

extern "C" {
u8*   CharacterGetGround(u8* c);                              // 0x8005A520
void  CharacterSetMoved(u8* c);                               // 0x800533C8
void  CharacterSetRotated(u8* c);                             // 0x800533EC

BOOL  PadButtonHeld(s32 button);                              // 0x801474EC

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
void  CharacterFireSlotTriggers(u8* obj, s32 slot, u8* other);              // 0x8005379C
u32   fn_80053ACC(u8* c, s32 mask);                           // 0x80053ACC
void  fn_80053AE8(u8* a3, s32 a4);                            // 0x80053AE8
u32   fn_80054A30(u8* c);                                     // 0x80054A30
void  CollisionPrimitive_LineSeg_ConstructEmpty(u8* a3);                                    // 0x8005678C
u8*   CollisionPrimitive_LineSeg_Delete(u8* p, s32 del);                            // 0x800567A4
void   fn_800567FC(u8* a3, u8* a4);                            // 0x800567FC
void   fn_80056818(u8* a3, u8* a4);                            // 0x80056818
BOOL  fn_80056834(u8* obj);                                   // 0x80056834
u32    Prop_IsHighlighted(u8* obj);                                   // 0x8006C65C

void  fn_801458B0(f32* quat, f32* a, f32* b);                 // 0x801458B0
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);   // 0x80146180

s32   PhysicsBodyListsCollide(u8* a, u32 hashA, u8* b, u32 hashB, u8* outA, u8* outB, s32 c, u8* d, u8 e);   // 0x801B19C4
s32   PhysicsBodiesCollide(u8* listA, u32 idA, u8* listB, u32 idB, u8* outA, u8* outB, f32 limit);   // 0x801B1DD4
s32   fn_801B52AC(u8* p);                                     // 0x801B52AC
s32   EntityFilter_Passes(u8* p, u8* obj);                            // 0x801B7A4C

s32   fn_801DA780(u8* a3);                                    // 0x801DA780
u8*   fn_801DA788(u8* a3, s32 i);                             // 0x801DA788

extern u8*  gBattle;                // 0x805FBBB8
extern u8   gWorldState[];          // 0x803E6D00 (first word: world block pointer)
extern u8   lbl_80348F38[];         // 0x80348F38 (dispatch table: +0x24 set property, indexed by type byte * 4)

extern s32  gBattleDebugCameraAngles[];         // 0x803C4E50 (debug angle table, degrees)

extern u8   lbl_805FB044;           // 0x805FB044
extern s32  lbl_805FB048;           // 0x805FB048
extern s32  lbl_805FB04C;           // 0x805FB04C
extern u8   lbl_805FB050;           // 0x805FB050
extern u8   lbl_805FB051;           // 0x805FB051

extern f32  lbl_805FD098;           // 0x805FD098
extern f32  lbl_805FD0B4;           // 0x805FD0B4
extern f32  lbl_805FD0B8;           // 0x805FD0B8

extern f32  lbl_805FD358;           // 0x805FD358
}

extern "C" {

// 0x8003E560
// Debug camera/angle tweaking for fighter slot `idx` (pad buttons 0x1086/0x1087/0x1088 cycle and
// nudge gBattleDebugCameraAngles angles, 0x1085 reads the axis), then for each of the five entries of the
// fighter table feeds the resulting Y axis and the world's two vectors into the parts' hit
// records (property ids 0x135-0x137 and 0x13A-0x13C) when the world flag word has both low bits.
// Always returns 0.
s32 Battle_DebugTweakCamera(s32 idx) {
    if (lbl_805FB044 != 0) return 0;

    u8** table = *(u8***)(gBattle + idx * 4 + 0xA00);
    if (lbl_805FB050 != 0) {
        if (PadButtonHeld(0x1086)) {
            if (!(lbl_805FB048 & 0x1086)) {
                lbl_805FB048 |= 0x1086;
                lbl_805FB04C = (lbl_805FB04C + 1) % 4;
            }
        } else {
            lbl_805FB048 &= ~0x1086;
        }
        if (PadButtonHeld(0x1087)) {
            s32 k = lbl_805FB04C;
            gBattleDebugCameraAngles[k] = (gBattleDebugCameraAngles[k] + 1) % 360;
        }
        if (PadButtonHeld(0x1088)) {
            s32 k = lbl_805FB04C;
            gBattleDebugCameraAngles[k] = (gBattleDebugCameraAngles[k] - 1) % 360;
        }
    }

    u8* owner = table[7];   // +0x1C
    if (owner == NULL) return 0;
    owner -= 0xC48;
    f32 angX = *(f32*)(owner + 0xE0);
    f32 angY = *(f32*)(owner + 0xE4);

    f32 zero = lbl_805FD098;
    f32 one = lbl_805FD0B4;
    Quat q;
    Vec3 up = { zero, one, zero };
    Vec3 fwd = { zero, zero, one };
    fn_801458B0((f32*)&q, (f32*)&fwd, (f32*)&up);
    Vec3 axisX = { one, zero, zero };
    fn_80146180(&q, &axisX, lbl_805FD0B8 * ((f32)gBattleDebugCameraAngles[idx + 2] + angX));
    Vec3 axisY = { zero, one, zero };
    fn_80146180(&q, &axisY, lbl_805FD0B8 * ((f32)gBattleDebugCameraAngles[idx] + angY));
    if (lbl_805FB050 != 0 && PadButtonHeld(0x1085)) {
        QuatGetAxisY(&q);
    }

    u8* world = *(u8**)gWorldState;
    if (*(s32*)(world + 0x1A7C) < 1) return 0;

    f32 v1[3], v0[3];
    v1[0] = *(f32*)(world + 0x204);
    v1[1] = *(f32*)(world + 0x208);
    v1[2] = *(f32*)(world + 0x20C);
    v0[0] = *(f32*)(world + 0x1F8);
    v0[1] = *(f32*)(world + 0x1FC);
    v0[2] = *(f32*)(world + 0x200);

    for (s32 e = 0; e < 5; e++) {
        u8* slot = table[e];
        u8* fighter = slot != NULL ? *(u8**)(slot + 0x20) : NULL;
        if (fighter != NULL) fighter -= 0x264;
        if (fighter == NULL || Prop_IsHighlighted(fighter) != 0) continue;

        u8* list = (*(ObjGetFn*)(*(u8**)fighter + 0xC))(fighter);
        for (s32 a = 0; a < fn_801DA780(list); a++) {
            Vec3 dir = QuatGetAxisY(&q);
            u8* rec = fn_801DA788(list, a);
            *(f32*)(rec + 0xA4) = dir.x;
            *(f32*)(rec + 0xA8) = dir.y;
            *(f32*)(rec + 0xAC) = dir.z;
            if (lbl_805FB051 != 0 || (*(u32*)(world + 0xA20) & 3) != 3) continue;

            s32 off = 0;
            for (s32 p = 0; p < *(s32*)(*(u8**)(fn_801DA788(list, a) + 0x10) + 0x6C); p++) {
                u8* part = *(u8**)(*(u8**)(fn_801DA788(list, a) + 0x10) + off + 0x70);
                if (part != NULL && *(u8*)(part + 0xC) == 1) {
                    f32 vals[6] = { v0[0], v0[1], v0[2], v1[0], v1[1], v1[2] };
                    static const s32 ids[6] = { 0x135, 0x136, 0x137, 0x13A, 0x13B, 0x13C };
                    for (s32 k = 0; k < 6; k++) {
                        // property value goes in r5 as the raw float bits
                        u32 bits = *(u32*)&vals[k];
                        (*(PropSetFn*)(lbl_80348F38 + *(u8*)(part + 0xC) * 4 + 0x24))(*(u8**)(part + 8), ids[k], bits);
                    }
                }
                off += 8;
            }
        }
    }
    return 0;
}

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
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0x7F20C9C6u, h0, h1, airborne, extra, 0) != 0) {
            (*(ObjFn*)(*(u8**)arg0 + 0x5C))(arg0, h0);
            (*(ObjFn*)(*(u8**)arg1 + 0x5C))(arg1, h1);
        } else {
            extra = fn_80054A30(arg0) != 0 ? arg0 + 0x7A4 : NULL;
            airborne = 0;
            if (fn_80054A30(arg0) != 0 && CharacterGetGround(arg0) == NULL) airborne = 1;
            if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, extra, 0) != 0) {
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
        if (PhysicsBodyListsCollide(*(u8**)(arg0 + 0x8C), 0x7F20C9C6u, *(u8**)(arg1 + 0x8C), 0xF62113D5u, h0, h1, airborne, extra, 0) != 0) {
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
