#include "types.h"
#include <math.h>
#include "game/node_ref.h"
#include <string.h>
#include "engine/engine.h"
#include "game/game.h"
#include "game/fp_convert.h"
#include <stdint.h>
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32 PointInPolygon(void*, f32*);  // 0x80031114

typedef s32  (*VCall18Fn)(void* obj, s32 a, void* b, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7);

typedef s32  (*VCall18bFn)(void* obj, s32 a, f32 f1, f32 f2);

void* MemAllocSmall(u32 size);                                    // 0x801D41CC

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void Vec2Array_Init(u8* p);                                          // 0x8003107C

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

void* MemAllocCounted(s32 n);                                         // 0x801D40E0

const char* FormatHashString(u32 hash);                                // 0x801EB708

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028
}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C (defined in world_alloc.cpp)

extern "C" {
extern u8 gWorldState[];             // 0x803E6D00

extern u8 gBugCachingChallengeBugCatchingVtable[];

extern s32 gChallengeMusicHash;

extern void* gBugCatching;

void    operator_delete(void* p);                            // 0x801D426C

extern u8   gBugCachingChallengeFlyVtable[];     // 0x80357680 (vtable)

extern u8   gBugCachingChallengeButterFlyVtable[];     // 0x803576D0 (vtable)

extern f32  lbl_805FCB00;       // 0x805FCB00 (float constant)

extern f32  lbl_805FCB30;       // 0x805FCB30 (float constant)

u8* PathSegment_Init(u8* p);                // 0x8002BFDC

u8* PathSegment_Delete(u8* p, s32 v);        // 0x8002C040

extern u8 gBugCachingChallengeBugVtable[];   // 0x8035763C (vtable)

extern f32 lbl_805FCAA8;   // 0x805FCAA8 (float constant, read as f32)

extern f32 lbl_805FCAAC;   // 0x805FCAAC (float constant, read as f32)

extern f32 lbl_805FCAB0;   // 0x805FCAB0 (float constant, read as f32)
}

typedef s32 (*CountFn)(u8* obj);

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

u32  RandomU32(void);                                       // 0x80143460

f32  cosf(f32 x);                                           // 0x8033EC98 (MSL)

f32  sqrtf(f32 x);

f64  fn_8033F20C(f64 x, f64 y);                             // 0x8033F20C (pow)

f32  fn_8033F200(f32 a, f32 b);                             // 0x8033F200

void BugCatchTarget_UpdateState(u8* e, u8* a, u8* b, u8* c, u8* d, f32 dt);  // 0x8002A31C

void BugCatchTarget_SetCaught(u8* a, u8* b);                             // 0x8002AA64
}

extern "C++" void* gEventMgr;                               // 0x805FB6C8

extern "C" {
typedef void (*VCallS32)(u8*, s32);

void*    ScreenSetFindElement(void* set, u32 hash);       // 0x8018D2B0

void*    ScreenSetsCurrent(void* sets);                   // 0x8018D1E4

u32      StringHash(const char* s);                       // 0x801EB704

void*    UIAnim_FindByName(void* set, u32 hash);                // 0x80198F1C

s32      UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);

s32      fn_8019BC80(u8* arg0, u32 arg1);

void     UIParticleEffect_SetVisible(u8* obj, s32 a1);                    // 0x801A8654

extern s32 gScreenHeight;

extern s32 gScreenWidth;
}

extern "C++" void* gScreenSets;  // 0x805FB654

typedef s32 (*VFn1)(void* obj, s32 a);

#define EL_VCALL2C(el, arg) ((*(VFn1*)(*(u8**)((u8*)(el) + 0x138) + 0x2C))((el), (arg)))

typedef void (*VFnI)(u8*, s32);

#define ELEM_CALL2C(el, arg) ((*(VFnI*)(*(u8**)((el) + 0x138) + 0x2c))((el), (arg)))

extern "C" {
u8*   Challenge_Delete(u8* p, s32 del);                              // 0x800216B8 (base destructor)

void  Vec2Array_Delete(u8* p, s32 del);                              // 0x80031090 (base destructor)

void  fn_8032F358(void* obj, void* cb);                         // 0x8032F358

u8*   MotionRecognizers_GetList(void);                                        // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                              // 0x801B3378

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

u8*   AxialDirectionSpikeRecognizer_Delete(u8* p, s32 del);                              // 0x801F81E0

void  Challenge_PlayChatter2(void);                                        // 0x80023160

extern u8  gBugCatchingChatter2Played;     // 0x805FAFC4 (flag, byte)

extern s32 lbl_805FAFD0;     // 0x805FAFD0

extern f32 lbl_805FCA38;     // 0x805FCA38

extern f32 lbl_805FCAA0;     // 0x805FCAA0

extern f32 lbl_805FCB74;     // 0x805FCB74

void   PathSegment_SetLine(u8* p, u8* a, u8* b);                              // 0x8002C080

u8*    PathSegment_GetPoint(u8* p);                                            // 0x8002C614

void PtrListAddUnique(u8* p, u8* q);                                 // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                            // 0x801F61AC

u8* AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                 // 0x801F8110

void MultidirectionalSpikeRecognizer_SetDistance(u8* obj, f32* dir, f32 v);                     // 0x801F903C

extern u8 gScriptCtx[];           // 0x803C4298 (level info block; +0x1C u8 mode, +0x38 pad chan)

extern f32 lbl_805FCB40;            // 0x805FCB40 (0.0f)

extern f32 lbl_805FCB44;            // 0x805FCB44 (-1.0f)

extern f64 lbl_805FCB48;            // 0x805FCB48 (0.5)

extern f32 lbl_805FCB58;            // 0x805FCB58 (25.0f)

extern f64 lbl_805FCB60;            // 0x805FCB60 (0.6)
}

extern s32 gBugCatchFramesPerStep;

extern "C" {
void PathSegment_StepLine(f32* out, u8* p, f32 v);

void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);                       // 0x801F916C
}

typedef void (*ElemVFn)(u8*, s32);

extern "C" {
void PathSegment_SetBezier(u8* a, u8* b, u8* c, u8* d);                          // 0x8002C15C
}

// Value of the unsigned-int to float scale used by RandomU32 callers (1 / 2^32).
static const f32 kRandUnit = 2.3283064e-10f;

extern "C" void Challenge_StopTimer(u8*);

extern "C" void Challenge_ClearResult(void);

extern "C" void Challenge_ResetHintTimer(u8*);

extern "C" {
u8* BugCatchCurvedTarget_Init(u8* p);  // 0x8002AB00

u8* BugCatchCurvedTarget_Delete(u8* p, s32 del);  // 0x8002AB4C

u8* BugCatchStraightTarget_Init(u8* p);  // 0x8002B4D0

u8* BugCatchStraightTarget_Delete(u8* p, s32 del);  // 0x8002B514

u8* BugCatchHand_Delete(u8* p, s32 del);  // 0x8002B8C4

void BugCatchTarget_MoveElements(u8* arg0, f32 x, f32 y);  // 0x8002A028

void BugCatchTarget_SetShadowZ(u8* self, f32 v);  // 0x8002A158

void BugCatchTarget_ShowGoo(u8* arg0);  // 0x8002A8D8

void BugCatchTarget_ShowSplat(u8* arg0);  // 0x8002A9E0

s32 BugCatchTarget_Overlaps(u8* arg0, u8* arg1);  // 0x8002AA8C

s32 BugCatchHand_Grab(u8* arg0);  // 0x8002BC20

void BugCatchHand_ShowSmashDust(u8* arg0);  // 0x8002BDD4

void BugCatchHand_SetMarker(u8* arg0, f32* arg1, u8* el);  // 0x8002BE88

// Pushes an (x, y) pair into child+0x68/+0x6C, keeps child+0x70, then calls the
// slot-0x2C function of child+0x138 with (child, 0x18, x, keep).
static void PushPairToChild(u8* child, f32 x, f32 y) {
    f32 keep = *(f32*)(child + 0x70);
    *(f32*)(child + 0x68) = x;
    *(f32*)(child + 0x6C) = y;
    *(f32*)(child + 0x70) = keep;
    u8* slot = *(u8**)(child + 0x138);
    (*(void (**)(u8*, s32, f32, f32))(slot + 0x2C))(child, 0x18, x, keep);
}
}

// Helper: object's vtable slot 0x14 (returns an item count).
static s32 ObjCount14(u8* obj) {
    return (*(s32 (**)(void*))(*(u8**)obj + 0x14))(obj);
}

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

// Picks a random point inside the arena box (x in +0x1C..+0x24, z in +0x20..+0x28, fixed height from
// the object at +0x104) until the point list at +0x124 accepts it. The point is stored at dst
// (x, z, height); when the neighbouring point at ref exists, points closer than 100 units to it
// are rejected.
static void PickSpawnPoint(u8* arg0, s32 dst, s32 ref) {
    for (;;) {
        f32 hiX = *(f32*)(arg0 + 0x28);
        f32 height = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        f32 loX = *(f32*)(arg0 + 0x20);
        f32 z = loX + ((hiX - loX) * (kRandUnit * (f32)RandomU32()));
        f32 hiZ = *(f32*)(arg0 + 0x24);
        f32 loZ = *(f32*)(arg0 + 0x1C);
        *(f32*)(arg0 + dst + 4) = z;
        *(f32*)(arg0 + dst + 8) = height;
        f32 x = loZ + ((hiZ - loZ) * (kRandUnit * (f32)RandomU32()));
        *(f32*)(arg0 + dst) = x;
        if (arg0 + ref != NULL) {
            f32 dx = *(f32*)(arg0 + ref) - x;
            f32 dz = *(f32*)(arg0 + ref + 4) - z;
            f32 dh = *(f32*)(arg0 + ref + 8) - height;
            if (((dh * dh) + ((dx * dx) + (dz * dz))) < 10000.0f) {
                continue;
            }
        }
        if (PointInPolygon(*(u8**)(arg0 + 0x124), (f32*)(arg0 + dst)) != 0) {
            break;
        }
    }
}

extern "C" {
// 0x80028038
// Constructor of a controller object (hash 0x5D705BF5): clears state, finds the zone object with
// name hash 0xD717DA31, allocates two object arrays (0x128 / 0x12C byte elements) and a 0xC-byte helper.
u8* BugCatching_Init(u8* p) {
    Challenge_Init(p, 1, 0x5D705BF5);
    *(void**)(p + 4) = gBugCachingChallengeBugCatchingVtable;
    *(s32*)(p + 0x90) = 0;
    *(u8*)(p + 0x94) = 0;
    *(s32*)(p + 0x98) = 0;
    *(s32*)(p + 0xA0) = 0;
    *(s32*)(p + 0xA4) = 0;
    *(s32*)(p + 0xA8) = 0;
    *(u8*)(p + 0xAC) = 0;
    *(f32*)(p + 0xB0) = 0.0f;
    *(s32*)(p + 0xB4) = 0;
    *(f32*)(p + 0xB8) = 0.0f;
    *(f32*)(p + 0xBC) = 0.0f;
    *(s32*)(p + 0xEC) = 0;
    *(s32*)(p + 0xF0) = 0;
    *(s32*)(p + 0xF4) = 0;
    *(s32*)(p + 0xF8) = 0;
    *(u8*)(p + 0xFC) = 0;
    *(u8*)(p + 0xFD) = 0;
    *(f32*)(p + 0x100) = -1.0f;
    *(s32*)(p + 0x104) = 0;
    *(s32*)(p + 0x114) = 0;
    *(s32*)(p + 0x118) = 0;
    *(s32*)(p + 0x11C) = 0;
    *(s32*)(p + 0x120) = 0;
    gBugCatching = p;
    gChallengeMusicHash = 0xA750E8D9;
    *(s32*)(p + 0xC0) = 0x1E;
    *(s32*)(p + 0xC4) = 3;
    *(s32*)(p + 0xC8) = 0xA;
    *(s32*)(p + 0xCC) = 0xD;
    *(f32*)(p + 0xD0) = 30.0f;
    *(s32*)(p + 0xD4) = 1;
    *(s32*)(p + 0xD8) = 0x14;
    {
        u8* rec = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
        for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
            for (s32 j = 0; j < *(s32*)(rec + 0x98); j++) {
                u8* obj = (*(u8***)(rec + 0x12C))[j];
                u8* nm = *(u8**)(obj + 0x9C);
                FormatHashString(nm != NULL ? *(u32*)(nm + 8) : 0);
                nm = *(u8**)(obj + 0x9C);
                u32 h = nm != NULL ? *(u32*)(nm + 8) : 0;
                if (h == 0xD717DA31u) *(u8**)(p + 0x90) = obj;
            }
        }
    }
    s32 n1 = *(s32*)(p + 0xC0);
    *(void**)(p + 0xA4) = fn_8032F028(MemAllocSmall(n1 * 0x128 + 0x10), (void*)BugCatchStraightTarget_Init, (void*)BugCatchStraightTarget_Delete, 0x128, n1);
    s32 n2 = *(s32*)(p + 0xC4);
    *(void**)(p + 0xA8) = fn_8032F028(MemAllocSmall(n2 * 0x12C + 0x10), (void*)BugCatchCurvedTarget_Init, (void*)BugCatchCurvedTarget_Delete, 0x12C, n2);
    void* h = MemAllocCounted(0xC);
    if (h != NULL) Vec2Array_Init((u8*)h);
    *(void**)(p + 0xF8) = h;
    fn_80075264(p, 0x3C5);
    *(s32*)(p + 8) = 0x2A5;
    *(s32*)(p + 0xC) = 0x2A6;
    *(u32*)(p + 0x30) = 0xC76D213Eu;
    *(u32*)(p + 0x34) = 0x5E647084u;
    return p;
}

// 0x80028288
// Destructor for the object at p: resets its vtable and sub-object pointers, runs the base
// destructor and frees the object when del > 0. Returns p.
u8* BugCatching_Delete(u8* p, s32 del) {
    if (p != NULL) {
        *(void**)(p + 0x4) = gBugCachingChallengeBugCatchingVtable;
        gBugCatching = NULL;
        fn_8032F358(*(void**)(p + 0xA4), (void*)BugCatchStraightTarget_Delete);
        fn_8032F358(*(void**)(p + 0xA8), (void*)BugCatchCurvedTarget_Delete);
        BugCatchHand_Delete(*(u8**)(p + 0xA0), 1);
        Vec2Array_Delete(*(u8**)(p + 0xF8), 1);
        *(s32*)(p + 0x90) = 0;
        *(s32*)(p + 0x98) = 0;
        Challenge_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}
}

// 0x80028970
extern "C" void BugCatching_ResetHintTimer(u8* a3) {
    Challenge_ResetHintTimer(a3);
}

extern "C" {
// 0x80028A84
// Per-frame update of the two-sided element manager: advances the scroll offsets, steps the
// 0x128-stride and 0x12C-stride element lists, tracks the progress meter and fires the
// completion/failure events.
void BugCatching_UpdateTargets(u8* p, f32 dt) {
    f32 sp18 = 0.0f;
    f32 sp1C = 0.0f;
    s32 i;

    if (*(u8*)(p + 0xAC) == 0) {
        u8* r4 = *(u8**)(p + 0xA0);
        if (r4 && *(s32*)(p + 0x120) == 0) BugCatchHand_Grab(r4);
    }
    f32 step = dt * *(f32*)(p + 0xD0);
    *(f32*)(p + 0xB8) = *(f32*)(p + 0xB8) + step;
    *(f32*)(p + 0xBC) = *(f32*)(p + 0xBC) + step;

    if (*(f32*)(p + 0x100) >= 0.0f) {
        f32 c = 0.6f;
        f32 f3 = 1.0f - c * c;
        f32 root = 0.0f;
        if (f3 > 0.0f) root = sqrtf(f3);
        f32 t = 12.566371f * (3.0f - *(f32*)(p + 0x100));
        f32 co = cosf(1.5707964f * (0.63661975f * (root * t)));
        f32 pw = (f32)fn_8033F20C(2.0, (f64)(-c * t));
        f32 amp = pw * co;
        u8* obj = *(u8**)(p + 0x104);
        *(f32*)(p + 0x100) = *(f32*)(p + 0x100) - dt;
        sp18 = 22.0f * amp;
        sp1C = 16.0f * amp;
        if (RandomU32() & 1) sp18 = sp18 * -1.0f;
        if (RandomU32() & 1) sp1C = sp1C * -1.0f;
        *(f32*)(obj + 0x68) = sp18 + *(f32*)(p + 0x108);
        *(f32*)(obj + 0x6C) = sp1C + *(f32*)(p + 0x10C);
        u8* o2 = *(u8**)(p + 0x104);
        (*(VCallS32*)(*(u8**)(o2 + 0x138) + 0x2C))(o2, 0x18);
    }

    // first list (stride 0x128)
    for (i = 0; i < *(s32*)(p + 0xC0); i++) {
        u8* shared = *(u8**)(p + 0xA0);
        u8* e = *(u8**)(p + 0xA4) + i * 0x128;
        BugCatchTarget_UpdateState(e, p + 0xB8, shared + 0x40, shared + 0x30, shared + 0x38, dt);
        e = *(u8**)(p + 0xA4) + i * 0x128;
        s32 type = *(s32*)(e + 0x18);
        if (type == 5) {
            s32 cnt = *(s32*)(p + 0xB4) + 1;
            s32 mx = *(s32*)(p + 0xCC);
            *(s32*)(p + 0xB4) = cnt;
            if (cnt < mx) mx = cnt;
            s32 a = *(s32*)(p + 0xEC);
            s32 b = *(s32*)(p + 0xF0);
            *(s32*)(p + 0xB4) = mx;
            a = a + 1;
            *(s32*)(p + 0xEC) = a;
            e = *(u8**)(p + 0xA4) + i * 0x128;
            BugCatchTarget_SetShadowZ(e, 49.0f - (f32)(a + b) / 10.0f);
            BugCatchTarget_ShowGoo(*(u8**)(p + 0xA4) + i * 0x128);
            BugCatchTarget_ShowSplat(*(u8**)(p + 0xA4) + i * 0x128);
        } else if ((u32)(type - 6) <= 1u) {
            if (*(f32*)(p + 0x100) >= 0.0f) {
                f32 x = *(f32*)(e + 0x2C);
                f32 y = *(f32*)(e + 0x30);
                BugCatchTarget_MoveElements(e, x + sp18, y + sp1C);
            }
        }
    }

    // second list (stride 0x12C)
    for (i = 0; i < *(s32*)(p + 0xC4); i++) {
        u8* shared = *(u8**)(p + 0xA0);
        u8* e = *(u8**)(p + 0xA8) + i * 0x12C;
        BugCatchTarget_UpdateState(e, p + 0xBC, shared + 0x40, shared + 0x30, shared + 0x38, dt);
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if (*(s32*)(e + 0x18) == 5) {
            BugCatchTarget_SetCaught(e, NULL);
            s32 b = *(s32*)(p + 0xF0) + 1;
            s32 a = *(s32*)(p + 0xEC);
            *(s32*)(p + 0xF0) = b;
            e = *(u8**)(p + 0xA8) + i * 0x12C;
            BugCatchTarget_SetShadowZ(e, 49.0f - (f32)(a + b) / 10.0f);
            BugCatchTarget_ShowGoo(*(u8**)(p + 0xA8) + i * 0x12C);
            BugCatchTarget_ShowSplat(*(u8**)(p + 0xA8) + i * 0x12C);
        }
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if (*(s32*)(e + 0x18) == 7) {
            s32 j;
            for (j = 0; j < *(s32*)(p + 0xC0); j++) {
                u8* ej = *(u8**)(p + 0xA4) + j * 0x128;
                u32 tj = (u32)(*(s32*)(ej + 0x18) - 5);
                if (tj <= 1u) {
                    if (BugCatchTarget_Overlaps(ej, e)) {
                        BugCatchTarget_SetCaught(*(u8**)(p + 0xA4) + j * 0x128, e);
                        s32 n = *(s32*)(p + 0xB4) - 1;
                        *(s32*)(p + 0xB4) = n > 0 ? n : 0;
                    }
                }
            }
        }
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if ((u32)(*(s32*)(e + 0x18) - 6) <= 1u) {
            if (*(f32*)(p + 0x100) >= 0.0f) {
                f32 x = *(f32*)(e + 0x2C);
                f32 y = *(f32*)(e + 0x30);
                BugCatchTarget_MoveElements(e, x + sp18, y + sp1C);
            }
        }
    }

    f32 timer = *(f32*)(p + 0x6C);
    if (timer < 0.0f) {
        EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0x117741C3u, 0, 0, 1, 0);
    } else if (*(s32*)(p + 0xB4) >= *(s32*)(p + 0xCC)) {
        if (*(u8*)(p + 0xAC) == 0) {
            *(f32*)(p + 0xB0) = 0.0f;
            *(u8*)(p + 0xAC) = 1;
            for (i = 0; i < *(s32*)(p + 0xC4); i++) {
                u8* e = *(u8**)(p + 0xA8) + i * 0x12C;
                if (*(s32*)(e + 0x18) == 7) {
                    f32 cur = *(f32*)(p + 0xB0);
                    f32 v = *(f32*)(e + 0x10);
                    if (!(v > cur)) v = cur;
                    *(f32*)(p + 0xB0) = v;
                }
            }
        } else {
            f32 left = *(f32*)(p + 0xB0);
            if (left <= 0.0f) {
                EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0xC608C842u, 0, 0, 1, 0);
            } else {
                *(f32*)(p + 0xB0) = left - dt;
            }
        }
    }

    s32 prog = *(s32*)(p + 0xB4);
    s32 total = *(s32*)(p + 0xCC);
    if (prog < 0) prog = 0;
    f32 limit = *(f32*)(p + 0x9C);
    *(s32*)(p + 0xB4) = prog;
    f32 frac = (limit * (f32)prog) / (f32)total;
    if (frac >= limit) frac = limit;
    u8* bar = *(u8**)(p + 0x98);
    *(f32*)(bar + 0x74) = frac;
    bar = *(u8**)(p + 0x98);
    (*(VCallS32*)(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);

    *(f32*)(p + 0xB8) = fn_8033F200(*(f32*)(p + 0xB8), 1.0f);
    *(f32*)(p + 0xBC) = fn_8033F200(*(f32*)(p + 0xBC), 1.0f);
    u8* shared = *(u8**)(p + 0xA0);
    if (*(s32*)(shared + 0x4C) == 4 && *(s32*)(p + 0xEC) == *(s32*)(p + 0x114) &&
        *(s32*)(p + 0xF0) == *(s32*)(p + 0x118)) {
        BugCatchHand_ShowSmashDust(shared);
    }
    typedef void (*VF)(u8*);
    (*(VF*)(*(u8**)(p + 0x4) + 0x6C))(p);
}
}

// 0x80029164
extern "C" void BugCatching_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80029170
extern "C" void BugCatching_ClearResult(void) {
    Challenge_ClearResult();
}

extern "C" {
// 0x80029334
// If the float at +0x6C is in (0, 0.5 * (+0x78)) and the count at +0xB4 is below half of +0xCC,
// fires Challenge_PlayChatter2 once (guarded by gBugCatchingChatter2Played).
void BugCatching_PlayChatter2(u8* arg0) {
    f32 v;
    s32 half;
    s32 cap;

    v = *(f32*)(arg0 + 0x6C);
    if (v > lbl_805FCA38 && v < *(f32*)(arg0 + 0x78) * lbl_805FCAA0) {
        cap = *(s32*)(arg0 + 0xCC);
        half = (s32)(((u32)cap >> 31) + cap) >> 1;
        if (*(s32*)(arg0 + 0xB4) < half && gBugCatchingChatter2Played == 0) {
            Challenge_PlayChatter2();
            gBugCatchingChatter2Played = 1;
        }
    }
}

// Initialises a battle object: clears its fields, sets 5.0 / 0.5 timers and
// clears one s32 per entry in the count reported by the vtable.
// 0x800293C8
void BugCatchTarget_Init(u8* arg0) {
    s32 i;
    s32 off;
    *(f32*)(arg0 + 0x4) = *(f32*)((u8*)&lbl_805FCAA8);
    *(void**)arg0 = gBugCachingChallengeBugVtable;
    *(s32*)(arg0 + 0x8) = 0;
    *(f32*)(arg0 + 0xC) = *(f32*)((u8*)&lbl_805FCAA8);
    *(s32*)(arg0 + 0x18) = 0;
    *(f32*)(arg0 + 0x34) = *(f32*)((u8*)&lbl_805FCAA8);
    *(s32*)(arg0 + 0xB4) = 0;
    PathSegment_Init(arg0 + 0xB8);
    *(s32*)(arg0 + 0x10C) = 0;
    *(s32*)(arg0 + 0x110) = 0;
    *(s32*)(arg0 + 0x11C) = 0;
    *(s32*)(arg0 + 0x124) = 0;
    *(f32*)(arg0 + 0x10) = *(f32*)((u8*)&lbl_805FCAAC);
    *(f32*)(arg0 + 0x14) = *(f32*)((u8*)&lbl_805FCAB0);
    i = 0;
    off = 0;
    while (i < (*(CountFn*)(*(u8**)arg0 + 0x14))(arg0)) {
        *(s32*)(arg0 + off + 0x104) = 0;
        i += 1;
        off += 4;
    }
    *(f32*)(arg0 + 0x1C) = *(f32*)((u8*)&lbl_805FCAA8);
    *(f32*)(arg0 + 0x20) = *(f32*)((u8*)&lbl_805FCAA8);
    *(f32*)(arg0 + 0x24) = *(f32*)((u8*)&lbl_805FCAA8);
    *(f32*)(arg0 + 0x28) = *(f32*)((u8*)&lbl_805FCAA8);
    *(f32*)(arg0 + 0x2C) = *(f32*)((u8*)&lbl_805FCAA8);
    *(f32*)(arg0 + 0x30) = *(f32*)((u8*)&lbl_805FCAA8);
}

// 0x800294BC
// Bug-catching setup: stores the owner/target pointers, derives two radii from the target's
// size (max of +0x74/+0x78 scaled by 0.6/0.7 and halved), offsets the second object's +0x70,
// randomizes a speed factor, then finds the "bug_catchingA" object in the current zone.
void BugCatchTarget_Setup(u8* arg0, u8* arg1, u8* arg2, u8* arg3, s32 arg4) {
    *(u8**)(arg0 + 0x114) = arg2;
    *(u8**)(arg0 + 0x118) = arg3;
    *(s32*)(arg0 + 0x8) = arg4;
    *(u8**)(arg0 + 0x104) = arg1;

    f32 a = *(f32*)(arg1 + 0x74);
    f32 b = *(f32*)(arg1 + 0x78);
    f32 m = (a > b) ? a : b;
    *(f32*)(arg0 + 0x34) = (f32)(0.6 * (f64)m * 0.5);

    u8* o2 = *(u8**)(arg0 + 0x114);
    f32 c = *(f32*)(o2 + 0x74);
    f32 d = *(f32*)(o2 + 0x78);
    f32 m2 = (c > d) ? c : d;
    *(f32*)(arg0 + 0x38) = (f32)(0.7 * (f64)m2 * 0.5);

    *(f32*)(*(u8**)(arg0 + 0x114) + 0x70) = (f32)(0.1 + (f64)*(f32*)(*(u8**)(arg0 + 0x104) + 0x70));

    f32 r = 2.3283064e-10f * (f32)RandomU32();
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0x34) * (1.0f + (1.0f + ((5.0f - 1.0f) * r)));

    u32 hash = StringHash("bug_catchingA");
    u8* slot = *(u8**)(*(u8**)gWorldState + 0x1A4) + ((gZoneResourceSize * 2) - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 0x4); i++) {
        for (s32 j = 0; j < *(s32*)(slot + 0x98); j++) {
            u8* ent = *(u8**)(*(u8**)(slot + 0x12C) + j * 4);
            u8* info = *(u8**)(ent + 0x9C);
            u32 h = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            if (hash == h) *(u8**)(arg0 + 0x120) = ent;
        }
    }
}

// Teardown: clears the flag at +0x120, calls the base cleanup on +0xB8 and frees
// the object when arg1 > 0 (deleting destructor). Returns arg0.
// 0x80029660
u8* BugCatchTarget_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(s32*)(arg0 + 0x120) = 0;
        PathSegment_Delete(arg0 + 0xB8, -1);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80029B28
// Copies the position from arg1 into obj+0x48, then reseats the position of every sub-object.
void BugCatchTarget_SetPosition(u8* obj, u8* arg1) {
    u8* p = PathSegment_GetPoint(obj + 0xB8);
    f32 x = *(f32*)(p + 0x0);
    f32 y = *(f32*)(p + 0x4);
    f32 z = *(f32*)(p + 0x8);
    (*(void (**)(void*, f32, f32))(*(u8**)obj + 0x18))(obj, y, x);
    *(f32*)(obj + 0x3C) = x;
    *(f32*)(obj + 0x40) = y;
    *(f32*)(obj + 0x44) = z;
    *(f32*)(obj + 0x48) = *(f32*)(arg1 + 0x0);
    *(f32*)(obj + 0x4C) = *(f32*)(arg1 + 0x4);
    *(f32*)(obj + 0x50) = *(f32*)(arg1 + 0x8);
    PathSegment_SetLine(obj + 0xB8, obj + 0x3C, obj + 0x48);
    *(s32*)(obj + 0xB4) = 2;
    *(f32*)(obj + 0x2C) = *(f32*)(obj + 0x3C);
    *(f32*)(obj + 0x30) = *(f32*)(obj + 0x40);
    for (s32 i = 0; i < ObjCount14(obj); i++) {
        u8* sub = *(u8**)(obj + i * 4 + 0x104);
        *(f32*)(sub + 0x68) = *(f32*)(obj + 0x2C);
        *(f32*)(sub + 0x6C) = *(f32*)(obj + 0x30);
        (*(void (**)(void*, s32, f32, f32))(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x18, *(f32*)(obj + 0x30), *(f32*)(sub + 0x70));
    }
    u8* t = *(u8**)(obj + 0x114);
    *(f32*)(t + 0x68) = *(f32*)(obj + 0x2C);
    *(f32*)(t + 0x6C) = *(f32*)(obj + 0x30);
    (*(void (**)(void*, s32, f32, f32))(*(u8**)(t + 0x138) + 0x2C))(t, 0x18, *(f32*)(obj + 0x30), *(f32*)(t + 0x70));
}

// 0x80029CA0
// Passes the child at +0xB8 and the current slot (index +0xB4, 0xC-byte entries at +0x3C) to PathSegment_SetLine, advances the index mod 10.
void BugCatchTarget_NextSegment(u8* arg0) {
    s32 t;

    PathSegment_SetLine(arg0 + 0xB8, PathSegment_GetPoint(arg0 + 0xB8), arg0 + (*(s32*)(arg0 + 0xB4) * 0xC) + 0x3C);
    t = *(s32*)(arg0 + 0xB4) + 1;
    *(s32*)(arg0 + 0xB4) = t;
    if (t >= 0xA) {
        *(s32*)(arg0 + 0xB4) = 0;
    }
}

// 0x80029D08
// Advances the timer while in state 3/4, re-seeds the track slots and pushes the position
// values into each track object.
void BugCatchTarget_Update(u8* p, f32 dt) {
    s32 st = *(s32*)(p + 0x18);
    if (st == 3 || st == 4) {
        s32 idx = *(s32*)(p + 0x110);
        u8* sub = *(u8**)(p + 0x104 + idx * 4);
        (*(void (**)(void*, s32))(*(u8**)(sub + 0x138) + 0x30))(sub, 2);
        s32 old = *(s32*)(p + 0x10C);
        *(s32*)(p + 0x10C) = old + 1;
        s32 count = (*(s32 (**)(void*, s32))(*(u8**)p + 0x14))(p, old);
        if (*(s32*)(p + 0x10C) >= gBugCatchFramesPerStep * count) *(s32*)(p + 0x10C) = 0;
        idx = *(s32*)(p + 0x10C) / gBugCatchFramesPerStep;
        *(s32*)(p + 0x110) = idx;
        sub = *(u8**)(p + 0x104 + idx * 4);
        (*(void (**)(void*, s32))(*(u8**)(sub + 0x138) + 0x2C))(sub, 2);

        f32 out[3];  // the callee (PathSegment_StepLine) fills three floats
        PathSegment_StepLine(out, p + 0xB8, dt * (*(f32*)(p + 0x4) * (f32)(*(s32*)(p + 0x8))));
        *(f32*)(p + 0x2C) = out[0];
        *(f32*)(p + 0x30) = out[1];

        s32 i = 0;
        while (i < (*(s32 (**)(void*))(*(u8**)p + 0x14))(p)) {
            u8* s = *(u8**)(p + 0x104 + i * 4);
            f32 f1v = *(f32*)(p + 0x30);
            f32 f2v = *(f32*)(s + 0x70);
            f32 f0v = *(f32*)(p + 0x2C);
            *(f32*)(s + 0x68) = f0v;
            *(f32*)(s + 0x6C) = f1v;
            *(f32*)(s + 0x70) = f2v;
            (*(void (**)(void*, s32, f32, f32))(*(u8**)(s + 0x138) + 0x2C))(s, 0x18, f1v, f2v);
            i++;
        }

        u8* last = *(u8**)(p + 0x114);
        f32 f1l = *(f32*)(p + 0x30);
        f32 f2l = *(f32*)(last + 0x70);
        f32 f0l = *(f32*)(p + 0x2C);
        *(f32*)(last + 0x68) = f0l;
        *(f32*)(last + 0x6C) = f1l;
        *(f32*)(last + 0x70) = f2l;
        (*(void (**)(void*, s32, f32, f32))(*(u8**)(last + 0x138) + 0x2C))(last, 0x18, f1l, f2l);

        if (*(f32*)(p + 0xE4) >= *(f32*)(p + 0xE0)) {
            (*(void (**)(void*))(*(u8**)p + 0x1C))(p);
        }
    }
}

// 0x80029F30
// Stores the (x, y) pair from arg1 at +0x2C/+0x30 of the owner, then pushes it to every child
// in the pointer list at +0x104 (count from the owner's slot 0x14) and to the child at +0x114.
void BugCatchTarget_SetXY(u8* arg0, u8* arg1) {
    s32 i = 0;
    *(f32*)(arg0 + 0x30) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg1 + 0x0);
    while (i < (*(s32 (**)(u8*))(*(u8**)arg0 + 0x14))(arg0)) {
        PushPairToChild(*(u8**)(arg0 + 0x104 + i * 4), *(f32*)(arg0 + 0x2C), *(f32*)(arg0 + 0x30));
        i++;
    }
    PushPairToChild(*(u8**)(arg0 + 0x114), *(f32*)(arg0 + 0x2C), *(f32*)(arg0 + 0x30));
}

// 0x8002A028
// Moves every child element (+0x104.., count from vtable slot +0x14) and the one at +0x114 to (x, y),
// keeping z, and triggers effect 0x18 on each.
void BugCatchTarget_MoveElements(u8* arg0, f32 x, f32 y) {
    s32 i = 0;
    u8* pp = arg0;
    while (i < (*(s32 (**)(void*))(*(u8**)arg0 + 0x14))(arg0)) {
        u8* el = *(u8**)(pp + 0x104);
        f32 z = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = x;
        *(f32*)(el + 0x6C) = y;
        *(f32*)(el + 0x70) = z;
        el = *(u8**)(pp + 0x104);
        EL_VCALL2C(el, 0x18);
        pp += 4;
        i++;
    }
    u8* el = *(u8**)(arg0 + 0x114);
    f32 z = *(f32*)(el + 0x70);
    *(f32*)(el + 0x68) = x;
    *(f32*)(el + 0x6C) = y;
    *(f32*)(el + 0x70) = z;
    el = *(u8**)(arg0 + 0x114);
    EL_VCALL2C(el, 0x18);
}

// 0x8002A158
// Stores v at +0x70 of the child element (+0x114) and sends it message 0x18.
void BugCatchTarget_SetShadowZ(u8* self, f32 v) {
    *(f32*)(*(u8**)(self + 0x114) + 0x70) = v;
    u8* el = *(u8**)(self + 0x114);
    ELEM_CALL2C(el, 0x18);
}
}

// 0x8002A7F8
// Appends a word to the list at 0x104 (the count lives at 0x110) and returns the slot it wrote.
extern "C" u8* BugCatchTarget_AddElement(u8* a3, s32 a4) {
    s32 count = *(s32*)(a3 + 0x110) + 1;
    *(s32*)(a3 + 0x110) = count;
    u8* slot = a3 + ((u32)count << 2);
    *(s32*)(slot + 0x104) = a4;
    return slot;
}

extern "C" {
// 0x8002A8D8
// Shows the "bug_goo" element above the owner's element (+0x104, z + 2) and starts "bug_goo_anim" on it.
void BugCatchTarget_ShowGoo(u8* arg0) {
    void* sets = gScreenSets;
    u32 h0 = StringHash("bug_goo_anim");
    u8* anim = (u8*)UIAnim_FindByName(ScreenSetsCurrent(sets), h0);
    sets = gScreenSets;
    u32 h1 = StringHash("bug_goo");
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(sets), h1);
    if (*(s32*)(el + 0x10) != 0) {
        fn_8019BC80(el, 1);
    }
    EL_VCALL2C(el, 0x1A);
    u8* src = *(u8**)(arg0 + 0x104);
    f32 z = (f32)(2.0 + (f64)*(f32*)(src + 0x70));
    f32 x = *(f32*)(src + 0x68);
    f32 y = *(f32*)(src + 0x6C);
    *(f32*)(el + 0x68) = x;
    *(f32*)(el + 0x6C) = y;
    *(f32*)(el + 0x70) = z;
    UIElement_AttachAnimPlayer(el, anim, 10);
}

// 0x8002A9E0
// Plays effect 0x1A on the element at +0x118 and moves it to the position of the element at +0x104 (z = 20).
void BugCatchTarget_ShowSplat(u8* arg0) {
    u8* el = *(u8**)(arg0 + 0x118);
    EL_VCALL2C(el, 0x1A);
    u8* src = *(u8**)(arg0 + 0x104);
    f32 x = *(f32*)(src + 0x68);
    f32 y = *(f32*)(src + 0x6C);
    el = *(u8**)(arg0 + 0x118);
    *(f32*)(el + 0x68) = x;
    *(f32*)(el + 0x6C) = y;
    *(f32*)(el + 0x70) = 20.0f;
    UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x118), 1);
}

// 0x8002AA8C
// True when the two objects (center +0x2C/+0x30, radius +0x38) overlap on both axes.
s32 BugCatchTarget_Overlaps(u8* arg0, u8* arg1) {
    f32 r = *(f32*)(arg0 + 0x38) + *(f32*)(arg1 + 0x38);
    if (fabsf(*(f32*)(arg1 + 0x2C) - *(f32*)(arg0 + 0x2C)) < r &&
        fabsf(*(f32*)(arg1 + 0x30) - *(f32*)(arg0 + 0x30)) < r) {
        return 1;
    }
    return 0;
}

// 0x8002AB00
u8* BugCatchCurvedTarget_Init(u8* p) {
    BugCatchTarget_Init(p);
    *(void**)p = gBugCachingChallengeFlyVtable;
    *(f32*)(p + 0x4) = lbl_805FCB00;
    *(s32*)(p + 0xB4) = 0;
    return p;
}

// 0x8002AB4C
u8* BugCatchCurvedTarget_Delete(u8* p, s32 del) {
    if (p != NULL) {
        BugCatchTarget_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8002ABA4
// Sets the state flag at +0x18, re-rolls the index at +8 with RandomU32, then runs the
// per-entry virtual at slot 0x2C on each entry of the list at +0x104 (returns 1).
s32 BugCatchCurvedTarget_Respawn(u8* p) {
    (*(void (**)(u8*))(*(u8**)p + 0x18))(p);
    *(s32*)(p + 0x18) = 1;

    u8* o = *(u8**)(p + 0x114);
    s32 n = (RandomU32() & 3) + *(s32*)(p + 0x8);
    *(s32*)(p + 0x8) = n - 2;
    (*(void (**)(u8*, s32))(*(u8**)(o + 0x138) + 0x30))(o, 2);

    s32 i = 0;
    while (i < (*(s32 (**)(u8*))(*(u8**)p + 0x14))(p)) {
        u8* e = *(u8**)(p + 0x104 + i * 4);
        (*(void (**)(u8*, s32))(*(u8**)(e + 0x138) + 0x2C))(e, 0x18);
        i++;
    }
    return 1;
}

// 0x8002B098
// Advances the 10-entry point ring at +0x3C (12 bytes each): while the cursor at +0xB4 is 5, refills
// the two slots at +0x48 and +0x3C with fresh random points, then feeds the three ring neighbours
// to PathSegment_SetBezier (result at +0xB8) and moves the cursor on, wrapping at 10.
void BugCatchCurvedTarget_NextSegment(u8* arg0) {
    if (*(s32*)(arg0 + 0xB4) == 5) {
        if (PointInPolygon(*(u8**)(arg0 + 0x124), (f32*)(arg0 + 0x48)) == 0) {
            PickSpawnPoint(arg0, 0x48, 0x60);
        }
        if (PointInPolygon(*(u8**)(arg0 + 0x124), (f32*)(arg0 + 0x3C)) == 0) {
            PickSpawnPoint(arg0, 0x3C, 0x54);
        }
    }
    s32 cur = *(s32*)(arg0 + 0xB4);
    PathSegment_SetBezier(arg0 + 0xB8,
                arg0 + (((cur + 9) % 10) * 0xC) + 0x3C,
                arg0 + (cur * 0xC) + 0x3C,
                arg0 + (((cur + 1) % 10) * 0xC) + 0x3C);
    s32 next = *(s32*)(arg0 + 0xB4) + 1;
    *(s32*)(arg0 + 0xB4) = next;
    if (next >= 10) {
        *(s32*)(arg0 + 0xB4) = 0;
    }
}

// 0x8002B4D0
u8* BugCatchStraightTarget_Init(u8* p) {
    BugCatchTarget_Init(p);
    *(void**)p = gBugCachingChallengeButterFlyVtable;
    *(f32*)(p + 0x4) = lbl_805FCB30;
    return p;
}

// 0x8002B514
u8* BugCatchStraightTarget_Delete(u8* p, s32 del) {
    if (p != NULL) {
        BugCatchTarget_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8002B58C
// Sets up the grab-hand object: bounds from the two rectangles, grab cone/shadow sub-objects
// facing down (0,-1,0), the "hand" screen element and the matching zone entry.
u8* BugCatchHand_Init(u8* arg0, void* arg1, s32 arg2, u8* arg3, u8* arg4, u8* arg5) {
    f32 dir[3];
    u8* set;
    s32 zoneIdx;
    s32 i;

    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0x14) = arg2;
    *(f32*)(arg0 + 0x18) = lbl_805FCB40;
    *(s32*)(arg0 + 0x1C) = *(s32*)(arg3 + 0x0);
    *(s32*)(arg0 + 0x20) = *(s32*)(arg3 + 0x4);
    *(s32*)(arg0 + 0x24) = *(s32*)(arg4 + 0x0);
    *(s32*)(arg0 + 0x28) = *(s32*)(arg4 + 0x4);
    *(s32*)(arg0 + 0x2C) = 0;
    *(s32*)(arg0 + 0x48) = 0;
    *(s32*)(arg0 + 0x4C) = 2;
    AxialDirectionSpikeRecognizer_Construct(arg0 + 0x54, *(s32*)(gScriptCtx + 0x38));
    ScreenspacePositionDetector_Construct(arg0 + 0x4D8, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x594) = 0;
    *(s32*)(arg0 + 0x598) = 0;
    *(s32*)(arg0 + 0x59C) = 0;
    *(s32*)(arg0 + 0x5A0) = 0;
    *(s32*)(arg0 + 0x5A4) = 0;
    *(s32*)(arg0 + 0x5A8) = 0;
    *(s32*)(arg0 + 0x5AC) = 0;
    *(s32*)(arg0 + 0x5B0) = 0;
    *(s32*)(arg0 + 0x5B4) = 0;
    *(f32*)(arg0 + 0x5B8) = lbl_805FCB40;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x4D8);

    // Direction (0,-1,0) built from integer constants, then normalised.
    f32 vx = (f32)0;
    f32 vy = (f32)-1;
    f32 vz = (f32)0;
    *(s32*)(arg0 + 0xEC) = 1;
    *(f32*)(arg0 + 0xF0) = lbl_805FCB40;
    *(f32*)(arg0 + 0xF4) = lbl_805FCB44;
    *(f32*)(arg0 + 0xF8) = lbl_805FCB40;
    f32 len2 = vz * vz + (vx * vx + vy * vy);
    if (lbl_805FCB40 == len2) {
        dir[0] = lbl_805FCB40;
        dir[1] = lbl_805FCB40;
        dir[2] = lbl_805FCB40;
    } else {
        f32 r = RSqrtRefined(len2);
        dir[0] = vx * r;
        dir[1] = vy * r;
        dir[2] = vz * r;
    }
    MultidirectionalSpikeRecognizer_SetDistance(arg0 + 0x54, dir, lbl_805FCB58);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x54);

    set = (u8*)ScreenSetsCurrent(gScreenSets);
    *(void**)(arg0 + 0x48) = ScreenSetFindElement(set, StringHash("hand"));
    *(u8**)(arg0 + 0x2C) = arg5;
    *(s32*)(arg0 + 0xC) = 5;
    *(void**)(arg0 + 0x0) = arg1;

    // Grow the hit rectangle by 0.6 * 0.5 * (width at +0x74 of the owner).
    f32 grow = (f32)((f64)lbl_805FCB60 * (f64)*(f32*)((u8*)arg1 + 0x74) * (f64)lbl_805FCB48);
    f32 l = *(f32*)(arg0 + 0x1C);
    f32 t = *(f32*)(arg0 + 0x20);
    f32 rr = *(f32*)(arg0 + 0x24);
    f32 b = *(f32*)(arg0 + 0x28);
    *(f32*)(arg0 + 0x18) = grow;
    *(f32*)(arg0 + 0x1C) = l + grow;
    *(f32*)(arg0 + 0x20) = t + grow;
    *(f32*)(arg0 + 0x24) = rr - grow;
    *(f32*)(arg0 + 0x28) = b - grow;

    // Find the zone object whose type hash is the "hand" marker and remember it at +0x50.
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    for (zoneIdx = 0; zoneIdx < *(s32*)(*(u8**)gWorldState + 0x4); zoneIdx++) {
        for (i = 0; i < *(s32*)(zone + 0x98); i++) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
            u8* info = *(u8**)(obj + 0x9C);
            u32 h = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            FormatHashString(h);
            info = *(u8**)(obj + 0x9C);
            h = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            if (h == 0xD717DA31u) {
                *(u8**)(arg0 + 0x50) = obj;
            }
        }
    }
    *(void**)(arg0 + 0x594) = ScreenSetFindElement(set, StringHash("InvisibleHand"));
    return arg0;
}

// 0x8002B8C4
// Deleting destructor: clears +0x48, tears down the sub-objects at +0x4D8 and +0x54, frees if del > 0.
u8* BugCatchHand_Delete(u8* p, s32 del) {
    if (p != NULL) {
        *(s32*)(p + 0x48) = 0;
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x4D8);
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x54);
        ScreenspacePositionDetector_Delete(p + 0x4D8, -1);
        AxialDirectionSpikeRecognizer_Delete(p + 0x54, -1);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x8002B94C
// Per-frame update of a two-state slider object: on state 1 it fires an event and rumbles when the
// element is idle; otherwise it re-centres the element on screen, tracks the pointer and sends a
// left/right event depending on the sign of the pointer's y.
void BugCatchHand_Update(u8* arg0, f32 dt) {
    (void)dt;
    s32 state = *(s32*)(arg0 + 0x4C);
    if (state == 1) {
        if (*(s32*)(*(u8**)(arg0 + 0x48) + 0x10) == 0) {
            *(s32*)(arg0 + 0x4C) = 4;
            EventSend(gEventMgr, *(void**)(arg0 + 0x50), NULL, 0x93A9FBA8u, 0, 0, 1, 0);
            TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.1f, 4);
            u8* p = *(u8**)(arg0 + 0x48);
            u8* el = *(u8**)(arg0 + *(s32*)(arg0 + 0x8) * 4);
            f32 v[3];
            v[0] = *(f32*)(p + 0x68);
            v[1] = *(f32*)(p + 0x6C);
            v[2] = *(f32*)(el + 0x70);
            BugCatchHand_SetMarker(arg0, v, el);
        }
        return;
    }
    if (state == 4) {
        *(s32*)(arg0 + 0x4C) = 0;
    } else if (*(s32*)(*(u8**)(arg0 + 0x48) + 0x10) == 0) {
        f32 px = *(f32*)(arg0 + 0x568);
        f32 py = *(f32*)(arg0 + 0x56C);
        f32 halfW = 0.5f * (f32)gScreenWidth;
        f32 halfH = 0.5f * (f32)gScreenHeight;
        f32 sy = *(f32*)(arg0 + 0x58C) * py;
        f32 sx = *(f32*)(arg0 + 0x588) * px;
        u8* el = *(u8**)(arg0 + *(s32*)(arg0 + 0x8) * 4);
        f32 v[3];
        v[0] = halfW + halfW * sx;
        v[1] = halfH + halfH * sy;
        v[2] = *(f32*)(el + 0x70);
        BugCatchHand_SetMarker(arg0, v, el);
        *(s32*)(arg0 + 0x8) = 0;
        u8* o = *(u8**)arg0;
        (*(ElemVFn*)(*(u8**)(o + 0x138) + 0x2C))(o, 2);
    }
    if (*(u8*)(arg0 + 0xE4) != 0) {
        f32 t = *(f32*)(arg0 + 0xE8);
        if (t > 0.0f) *(f32*)(arg0 + 0x5C) = t;
    }
    if (*(u8*)(arg0 + 0xE4) != 0) {
        f32 v[3];
        MultidirectionalSpikeRecognizer_PickDirection(v, arg0 + 0x54, 0);
        fn_8019BC80(*(u8**)(arg0 + 0x48), 1);
        fn_8019BC80(*(u8**)arg0, 1);
        if (v[1] < 0.0f) {
            EventSend(gEventMgr, *(void**)(arg0 + 0x50), NULL, 0xC8FF2C8Cu, 0, 0, 1, 0);
            *(s32*)(arg0 + 0x4C) = 1;
        }
        if (v[1] > 0.0f) {
            EventSend(gEventMgr, *(void**)(arg0 + 0x50), NULL, 0xC486AEE5u, 0, 0, 1, 0);
            *(s32*)(arg0 + 0x4C) = 0;
        }
    }
}

// 0x8002BC20
// Projects the point at +0x568 (scaled by +0x588) onto the screen, hands it with the current element to
// BugCatchHand_SetMarker, clears +0x8 and fires effect 2 on the object at +0x0.
s32 BugCatchHand_Grab(u8* arg0) {
    f32 px = *(f32*)(arg0 + 0x568);
    f32 py = *(f32*)(arg0 + 0x56C);
    f32 pz = *(f32*)(arg0 + 0x570);
    f32 w = 0.5f * (f32)gScreenWidth;
    f32 h = 0.5f * (f32)gScreenHeight;
    f32 sx = *(f32*)(arg0 + 0x588) * px;
    f32 sy = *(f32*)(arg0 + 0x58C) * py;
    u8* el = *(u8**)(arg0 + *(s32*)(arg0 + 0x8) * 4);
    f32 ez = *(f32*)(el + 0x70);
    f32 X = w + w * sx;
    f32 Y = h + h * sy;
    f32 v[12];
    v[0] = X; v[1] = Y; v[2] = ez;
    v[3] = X; v[4] = Y; v[5] = 0.0f;
    v[6] = px; v[7] = py; v[8] = pz;
    v[9] = X; v[10] = Y; v[11] = 0.0f;
    BugCatchHand_SetMarker(arg0, v, el);
    *(s32*)(arg0 + 0x8) = 0;
    u8* o = *(u8**)arg0;
    return EL_VCALL2C(o, 2);
}

// 0x8002BD60
// Resets the index at +0x8 to 0, sets lbl_805FAFD0 to 10, and computes a 3-float vector from
// the bounds at +0x1C..+0x28 and the element's float at +0x70, then calls BugCatchHand_SetMarker.
void BugCatchHand_Reset(u8* arg0) {
    f32 v[3];
    u8* el;
    s32 idx;

    *(s32*)(arg0 + 0x8) = 0;
    lbl_805FAFD0 = 0xA;
    idx = *(s32*)(arg0 + 0x8);
    el = *(u8**)(arg0 + idx * 4);
    v[2] = *(f32*)(el + 0x70);
    v[1] = (*(f32*)(arg0 + 0x20) + *(f32*)(arg0 + 0x28)) * lbl_805FCB74;
    v[0] = (*(f32*)(arg0 + 0x1C) + *(f32*)(arg0 + 0x24)) * lbl_805FCB74;
    BugCatchHand_SetMarker(arg0, v, el);
}

// 0x8002BDD4
// Places the "bug_smash_pfx_dust" element at the smash position and starts it.
void BugCatchHand_ShowSmashDust(u8* arg0) {
    void* sets = gScreenSets;
    u32 h = StringHash("bug_smash_pfx_dust");
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(sets), h);
    EL_VCALL2C(el, 0x1A);
    u8* src = *(u8**)arg0;
    f32 x = *(f32*)(src + 0x68);
    f32 y = *(f32*)(src + 0x6C);
    *(f32*)(el + 0x68) = x;
    *(f32*)(el + 0x6C) = y;
    *(f32*)(el + 0x70) = 0.05f;
    UIParticleEffect_SetVisible(el, 1);
}

// 0x8002BE88
// Updates the screen-space marker: copies v[0..1] into +0x40/+0x44 when the list at +0x2C accepts
// it, pushes the position into the current element and the objects at +0x0 / +0x48 via their
// virtual slot 0x2C, then rebuilds the bounds rect (+0x30..+0x3C) from the radius at +0x18.
void BugCatchHand_SetMarker(u8* arg0, f32* arg1, u8* el) {
    (void)el;
    if (PointInPolygon(*(void**)(arg0 + 0x2C), arg1) != 0) {
        *(f32*)(arg0 + 0x40) = arg1[0];
        *(f32*)(arg0 + 0x44) = arg1[1];
    }
    f32 f6 = *(f32*)(arg0 + 0x40);
    f32 f7 = *(f32*)(arg0 + 0x44);
    u8* cur = *(u8**)(arg0 + *(s32*)(arg0 + 0x8) * 4);
    u8* obj = *(u8**)(arg0 + 0x0);
    f32 f3 = *(f32*)(cur + 0x70);
    f32 f5 = *(f32*)(cur + 0x68);
    f32 f4 = *(f32*)(cur + 0x6C);
    *(f32*)(obj + 0x68) = f6;
    *(f32*)(obj + 0x6C) = f7;
    *(f32*)(obj + 0x70) = f3;
    obj = *(u8**)(arg0 + 0x0);
    (*(VCall18Fn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x18, obj, f7, f6, f3, f4, f5, f6, f7);

    u8* o2 = *(u8**)(arg0 + 0x48);
    f32 z = *(f32*)(o2 + 0x70);
    *(f32*)(o2 + 0x68) = f6;
    *(f32*)(o2 + 0x6C) = f7;
    o2 = *(u8**)(arg0 + 0x48);
    (*(VCall18bFn*)(*(u8**)(o2 + 0x138) + 0x2C))(o2, 0x18, f6, z);

    f32 x = *(f32*)(arg0 + 0x40);
    f32 r = *(f32*)(arg0 + 0x18);
    f32 y = *(f32*)(arg0 + 0x44);
    *(f32*)(arg0 + 0x30) = x - r;
    *(f32*)(arg0 + 0x34) = y - r;
    *(f32*)(arg0 + 0x38) = x + r;
    *(f32*)(arg0 + 0x3C) = y + r;
}
}

extern "C" {
void CatchMinigame_UpdatePointer(void* g);

void CatchMinigame_UpdateBase(void* g, f32 dt);

void Challenge_LatchCountdown(void* a0);

void BugCatching_UpdateTargets(u8* p, f32 v);

void BugCatchHand_Update(u8* p, f32 dt);   // 0x8002B94C, result unused here

extern f64 lbl_805FCA48;

extern f32 lbl_805FCA58;
}

extern "C" {
// 0x80028974
// Per-frame update of the catch minigame: updates the base and pointer state, arms the
// almost-caught flag when the ratio of +0xB4 / +0xCC drops below one half at stage 10,
// then updates the timer-driven part while the object at +0xAC is not active.
void BugCatching_Update(u8* arg0, f32 farg0) {
    CatchMinigame_UpdatePointer(arg0);
    CatchMinigame_UpdateBase(arg0, farg0);
    if (*(u8*)(arg0 + 0xFC) == 0 && (s32)*(f32*)(arg0 + 0x6C) == 10) {
        f32 ratio = (f32)*(s32*)(arg0 + 0xB4) / (f32)*(s32*)(arg0 + 0xCC);
        if (ratio < lbl_805FCA48) {
            *(u8*)(arg0 + 0xFC) = 1;
            Challenge_LatchCountdown(arg0);
        }
    }
    *(s32*)(arg0 + 0x120) = 1;
    if (*(u8*)(arg0 + 0xAC) == 0) {
        BugCatchHand_Update(*(u8**)(arg0 + 0xA0), farg0);
        if (*(u8*)(arg0 + 0xFD) != 0) {
            *(u8*)(arg0 + 0xFD) = 0;
            *(f32*)(arg0 + 0x100) = lbl_805FCA58;
        }
    }
    BugCatching_UpdateTargets(arg0, farg0);
}
}

#include <stdlib.h>

extern "C" {
f64   fn_8033F45C(f64 x);                                          // 0x8033F45C (sqrt)

extern f32 lbl_805FCADC;      // 0x805FCADC
}

typedef void (*VFnF)(u8*, f32);

typedef s32  (*VFnR)(u8*);

typedef void (*VFnP)(u8*, f32*);

#define ELEM_CALL30(el, arg) ((*(VFnI*)(*(u8**)((el) + 0x138) + 0x30))((el), (arg)))

extern "C" {
extern f32 lbl_805FCAD8;            // 2.3283064e-10f (1 / 2^32)

extern f32 lbl_805FCAE8;            // 3.1f

extern f32 lbl_805FCAEC;            // 20.0f

typedef void (*VFnInt)(u8* obj, s32 a);   // second-vtable (+0x138) slots 0x2C / 0x30

typedef s32  (*VFnSelfRet)(u8* obj);
}

#define RAND01() (lbl_805FCAD8 * (f32)RandomU32())

extern "C" {
// True when the circle at (+0x2c, +0x30) with radius +0x34 overlaps the rectangle [c, d].
static inline BOOL CircleInRect(u8* self, f32* c, f32* d) {
    f32 x = *(f32*)(self + 0x2c);
    f32 r = *(f32*)(self + 0x34);
    if (x - r > d[0]) return FALSE;
    if (x + r < c[0]) return FALSE;
    f32 y = *(f32*)(self + 0x30);
    if (y - r > d[1]) return FALSE;
    if (y + r < c[1]) return FALSE;
    return TRUE;
}

// Switch to state 5: tell every child element (message 0x1a), set the final element's
// parameter and message 0x3a, then run the element's update (vtable slot 0xc).
static void EnterState5(u8* self, f32 dt) {
    *(s32*)(self + 0x18) = 5;
    u8* p = self;
    for (s32 i = 0; i < (*(VFnR*)(*(u8**)self + 0x14))(self); i++) {
        u8* child = *(u8**)(p + 0x104);
        ELEM_CALL30(child, 0x1a);
        p += 4;
    }
    *(f32*)(*(u8**)(self + 0x114) + 0x8c) = lbl_805FCADC;
    u8* el = *(u8**)(self + 0x114);
    ELEM_CALL2C(el, 0x3a);
    (*(VFnF*)(*(u8**)self + 0xc))(self, dt);
}
}

extern "C" {
// 0x800296C4
// Sets the object's index field at +0x124 and its four bounds (+0x1C..+0x28) from the two corner points
// arg1 and arg2, shrunk by half the size stored in the owner record at +0x104 (+0x74 width, +0x78 height).
void BugCatchTarget_SetBounds(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    *(s32*)(arg0 + 0x124) = arg3;
    u8* owner = *(u8**)(arg0 + 0x104);
    *(f32*)(arg0 + 0x1C) = *(f32*)(arg1 + 0x0) + (*(f32*)(owner + 0x74) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg2 + 0x0) - (*(f32*)(owner + 0x74) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x4) + (*(f32*)(owner + 0x78) * lbl_805FCAB0);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg2 + 0x4) - (*(f32*)(owner + 0x78) * lbl_805FCAB0);
}

// 0x80029724
// Picks the spawn slots of the minigame targets: optionally one random point just outside one
// of the four edges of the play area (+0x1C..+0x28 bounds, chosen at random), then random points
// inside the bounds (kept only if PointInPolygon accepts them) until ten are stored at +0x3C (12
// bytes each, z from the pointer object's +0x70). Then PathSegment_SetLine on the path at +0xB8, and
// every child at +0x104 / +0x114 is placed at the first point (+0x3C/+0x40).
void BugCatchTarget_PickPoints(u8* arg0) {
    *(s32*)(arg0 + 0xB4) = 0;
    if (*(s32*)(arg0 + 0x18) != 0) {
        f32 x = lbl_805FCAA8;
        f32 y = lbl_805FCAA8;
        s32 side = (s32)(lbl_805FCAA8 + lbl_805FCAE8 * RAND01());
        switch (side % 4) {
        case 0: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = *(f32*)(arg0 + 0x1C) - lbl_805FCAEC;
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 1: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = lbl_805FCAEC + *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 2: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = *(f32*)(arg0 + 0x20) - lbl_805FCAEC;
            x = lo + (hi - lo) * RAND01();
            break;
        }
        case 3: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = lbl_805FCAEC + *(f32*)(arg0 + 0x20);
            x = lo + (hi - lo) * RAND01();
            break;
        }
        }
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
    }
    while (*(s32*)(arg0 + 0xB4) < 10) {
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        f32 yhi = *(f32*)(arg0 + 0x28);
        f32 ylo = *(f32*)(arg0 + 0x20);
        f32 y = ylo + (yhi - ylo) * RAND01();
        f32 xhi = *(f32*)(arg0 + 0x24);
        f32 xlo = *(f32*)(arg0 + 0x1C);
        f32 x = xlo + (xhi - xlo) * RAND01();
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        if (PointInPolygon(*(void**)(arg0 + 0x124), (f32*)(arg0 + *(s32*)(arg0 + 0xB4) * 0xC + 0x3C)) != 0) {
            *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
        }
    }
    PathSegment_SetLine(arg0 + 0xB8, arg0 + 0x3C, arg0 + 0x48);
    *(s32*)(arg0 + 0xB4) = 2;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x3C);
    *(f32*)(arg0 + 0x30) = *(f32*)(arg0 + 0x40);
    for (s32 i = 0; i < (*(VFnSelfRet*)(*(u8**)arg0 + 0x14))(arg0); i++) {
        u8* el = *(u8**)(arg0 + 0x104 + i * 4);
        f32 ex = *(f32*)(arg0 + 0x2C);
        f32 ey = *(f32*)(arg0 + 0x30);
        f32 ez = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = ex;
        *(f32*)(el + 0x6C) = ey;
        *(f32*)(el + 0x70) = ez;
        el = *(u8**)(arg0 + 0x104 + i * 4);
        (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
    }
    u8* last = *(u8**)(arg0 + 0x114);
    f32 lx = *(f32*)(arg0 + 0x2C);
    f32 ly = *(f32*)(arg0 + 0x30);
    f32 lz = *(f32*)(last + 0x70);
    *(f32*)(last + 0x68) = lx;
    *(f32*)(last + 0x6C) = ly;
    *(f32*)(last + 0x70) = lz;
    last = *(u8**)(arg0 + 0x114);
    (*(VFnInt*)(*(u8**)(last + 0x138) + 0x2C))(last, 0x18);
}

// 0x8002A180
// Refreshes the sub-object positions, advances the random offset at +0x8, and returns 1.
s32 BugCatchTarget_Respawn(u8* arg0) {
    f32 out[3];  // the callee (PathSegment_StepLine) fills three floats
    (*(void (**)(void*))(*(u8**)arg0 + 0x18))(arg0);
    PathSegment_StepLine(out, arg0 + 0xB8, lbl_805FCAA8);
    *(f32*)(arg0 + 0x2C) = out[0];
    *(f32*)(arg0 + 0x30) = out[1];
    for (s32 i = 0; i < ObjCount14(arg0); i++) {
        u8* sub = *(u8**)(arg0 + i * 4 + 0x104);
        *(f32*)(sub + 0x68) = *(f32*)(arg0 + 0x2C);
        *(f32*)(sub + 0x6C) = *(f32*)(arg0 + 0x30);
        (*(void (**)(void*, s32, f32, f32))(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x18, *(f32*)(arg0 + 0x30), *(f32*)(sub + 0x70));
    }
    u8* t = *(u8**)(arg0 + 0x114);
    *(f32*)(t + 0x68) = *(f32*)(arg0 + 0x2C);
    *(f32*)(t + 0x6C) = *(f32*)(arg0 + 0x30);
    (*(void (**)(void*, s32, f32, f32))(*(u8**)(t + 0x138) + 0x2C))(t, 0x18, *(f32*)(arg0 + 0x30), *(f32*)(t + 0x70));
    *(s32*)(arg0 + 0x18) = 1;
    s32 r = (s32)(RandomU32() & 3) + *(s32*)(arg0 + 0x8);
    *(s32*)(arg0 + 0x8) = r - 2;
    u8* t2 = *(u8**)(arg0 + 0x114);
    (*(void (**)(void*, s32, s32))(*(u8**)(t2 + 0x138) + 0x30))(t2, 2, r);
    for (s32 i = 0; i < ObjCount14(arg0); i++) {
        u8* sub = *(u8**)(arg0 + i * 4 + 0x104);
        (*(void (**)(void*, s32))(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x18);
    }
    return 1;
}

// 0x8002A31C
// UI element state machine (state at +0x18). a points at the element's countdown amount, b is
// the target point, c/d the min/max corners of the capture rectangle.
void BugCatchTarget_UpdateState(u8* self, u8* a, u8* b, u8* c, u8* d, f32 dt) {
    switch (*(s32*)(self + 0x18)) {
    case 1: {
        s32 idx = *(s32*)(self + 0x110);
        *(s32*)(self + 0x18) = 2;
        u8* child = *(u8**)(self + 0x104 + idx * 4);
        ELEM_CALL2C(child, 0x18);
        break;
    }
    case 2: {
        s32 idx = *(s32*)(self + 0x110);
        *(s32*)(self + 0x18) = 3;
        u8* child = *(u8**)(self + 0x104 + idx * 4);
        ELEM_CALL2C(child, 2);
        break;
    }
    case 5:
        *(s32*)(self + 0x18) = 6;
        break;
    case 7: {
        f32 k = lbl_805FCAA8;
        f32 t = *(f32*)(self + 0x10) - dt;
        if (k > t) t = k;
        *(f32*)(self + 0x10) = t;
        if (t <= lbl_805FCAA8) {
            void* set = ScreenSetsCurrent(gScreenSets);
            void* w = UIAnim_FindByName(set, 0x01CEB043u);
            UIElement_AttachAnimPlayer(*(u8**)(self + 0x114), (u8*)w, 10);
            *(s32*)(self + 0x18) = 8;
        }
        u8* el = *(u8**)(self + 0x114);
        ELEM_CALL2C(el, 0x38);
        break;
    }
    case 3: {
        s32 type = *(s32*)(*(u8**)(self + 0x11c) + 0x4c);
        if (type == 4 && CircleInRect(self, (f32*)c, (f32*)d)) {
            EnterState5(self, dt);
            break;
        }
        if (type == 4) {
            f32 dx = *(f32*)(self + 0x2c) - ((f32*)b)[0];
            f32 dy = *(f32*)(self + 0x30) - ((f32*)b)[1];
            f32 dist = (f32)fn_8033F45C(dx * dx + dy * dy);
            if (dist < *(f32*)(self + 0xc)) *(s32*)(self + 0x18) = 4;
        }
        (*(VFnF*)(*(u8**)self + 0xc))(self, dt);
        break;
    }
    case 4: {
        s32 type = *(s32*)(*(u8**)(self + 0x11c) + 0x4c);
        if (type == 4 && CircleInRect(self, (f32*)c, (f32*)d)) {
            EnterState5(self, dt);
            break;
        }
        f32 x = *(f32*)(self + 0x2c);
        f32 y = *(f32*)(self + 0x30);
        f32 nx = x + (x - ((f32*)b)[0]);
        f32 ny = y + (y - ((f32*)b)[1]);
        f32 lo = *(f32*)(self + 0x1c);
        if (nx >= lo) lo = nx;
        f32 outX = *(f32*)(self + 0x24);
        if (lo <= outX) outX = lo;
        f32 lo2 = *(f32*)(self + 0x20);
        if (ny >= lo2) lo2 = ny;
        f32 outY = *(f32*)(self + 0x28);
        if (lo2 <= outY) outY = lo2;
        s32 idx = *(s32*)(self + 0x110);
        f32 pos[3];
        pos[0] = outX;
        pos[1] = outY;
        pos[2] = *(f32*)(*(u8**)(self + 0x104 + idx * 4) + 0x70);
        (*(VFnP*)(*(u8**)self + 0x20))(self, pos);
        *(s32*)(self + 0x18) = 3;
        (*(VFnF*)(*(u8**)self + 0xc))(self, dt);
        break;
    }
    case 8: {
        f32 t = *(f32*)(self + 0x14) - dt;
        *(f32*)(self + 0x14) = t;
        if (t > lbl_805FCAA8) break;
        if (*(f32*)a <= lbl_805FCADC) break;
        if ((*(VFnR*)(*(u8**)self + 0x10))(self) != 0) *(f32*)a = *(f32*)a - lbl_805FCADC;
        break;
    }
    default:
        break;
    }
}

// 0x8002A814
// Advances the cycle counter at +0x10C and wraps it, then refreshes the current slot at +0x110.
void BugCatchCurvedTarget_AdvanceCycle(u8* p) {
    u8* t = *(u8**)(p + *(s32*)(p + 0x110) * 4 + 0x104);
    (*(void (**)(u8*, s32))(*(u8**)(t + 0x138) + 0x30))(t, 2);

    s32 cnt = *(s32*)(p + 0x10C);
    *(s32*)(p + 0x10C) = cnt + 1;
    s32 n = (*(s32 (**)(u8*, s32))(*(u8**)p + 0x14))(p, cnt);
    if (*(s32*)(p + 0x10C) >= *(s32*)((u8*)&gBugCatchFramesPerStep) * n) {
        *(s32*)(p + 0x10C) = 0;
    }

    s32 idx = *(s32*)(p + 0x10C) / *(s32*)((u8*)&gBugCatchFramesPerStep);
    *(s32*)(p + 0x110) = idx;
    u8* u = *(u8**)(p + idx * 4 + 0x104);
    (*(void (**)(u8*, s32))(*(u8**)(u + 0x138) + 0x2C))(u, 2);
}
}

// 0x8002AA64
extern "C" void BugCatchTarget_SetCaught(u8* a3, u8* a4) {
    *(s32*)(a3 + 0x18) = 7;
    if (a4 != 0) {
        *(f32*)(a3 + 0x10) = *(f32*)(a4 + 0x10);
        return;
    }
    *(f32*)(a3 + 0x10) = lbl_805FCAAC;
}

#include "revolution.h"

extern "C" {
extern f32 lbl_806001DC;
}

// 0x8002A178
extern "C" void fn_8002A178(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x11C) = a4;
}

// 0x8002A8CC
extern "C" void BugCatchTarget_InitFramesPerStep(void) {
    gBugCatchFramesPerStep = 5;
}

extern "C" {
// 0x801F903C
// Sets the 26 floats at +0x2B4..+0x318 to farg0 when the vector arg1 is zero; otherwise sets the
// entry at +0x2B4 + 4*i to farg0 for every i whose 3-float record at +0xA8 + 12*i equals arg1.
void MultidirectionalSpikeRecognizer_SetDistance(u8* arg0, f32* arg1, f32 farg0) {
    if (arg1[0] == lbl_806001DC && arg1[1] == lbl_806001DC && arg1[2] == lbl_806001DC) {
        for (s32 off = 0x2B4; off <= 0x318; off += 4) {
            *(f32*)(arg0 + off) = farg0;
        }
        return;
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x1E0); i++) {
        f32* ent = (f32*)(arg0 + 0xA8 + i * 0xC);
        if (arg1[0] == ent[0] && arg1[1] == ent[1] && arg1[2] == ent[2]) {
            *(f32*)(arg0 + 0x2B4 + i * 4) = farg0;
        }
    }
}
}

extern "C" {
extern u8 lbl_803C4CF8[];           // 0x803C4CF8

extern u8 lbl_803C4D08[];           // 0x803C4D08

extern u8 lbl_803C4D28[];           // 0x803C4D28

extern f32 lbl_805FCB18;  // 0x805FCB18 (float constant)

extern f32 lbl_805FCB24;  // 0x805FCB24 (float constant)

extern f32 lbl_805FCB7C;  // 0x805FCB7C (float constant)
}

extern "C" {
// 0x8002AAE0
void fn_8002AAE0(void) {
    u8* g = lbl_803C4CF8;
    *(f32*)(g + 0x0) = lbl_805FCAA8;
    *(f32*)(g + 0x4) = lbl_805FCADC;
    *(f32*)(g + 0x8) = lbl_805FCAA8;
}

// 0x8002B4B0
void fn_8002B4B0(void) {
    u8* g = lbl_803C4D08;
    *(f32*)(g + 0x0) = lbl_805FCB18;
    *(f32*)(g + 0x4) = lbl_805FCB24;
    *(f32*)(g + 0x8) = lbl_805FCB18;
}

// 0x8002BFBC
void fn_8002BFBC(void) {
    u8* g = lbl_803C4D28;
    *(f32*)(g + 0x0) = lbl_805FCB40;
    *(f32*)(g + 0x4) = lbl_805FCB7C;
    *(f32*)(g + 0x8) = lbl_805FCB40;
}
}
