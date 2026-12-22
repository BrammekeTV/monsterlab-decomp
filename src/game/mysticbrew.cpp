#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32 MysticBrewProjectile_Launch(u8* proj, f32* a, f32* b, s32 code, f32 f1, f32 f2);  // 0x800BE3A8

s32 MysticBrewProjectile_Hide(s32 p);                                        // 0x800BF18C

void fn_801B6F34(u8* p);                                    // 0x801B6F34

extern f32 lbl_805FE280;                 // 0x805FE280

extern f32 lbl_805FE284;                 // 0x805FE284

extern f32 lbl_805FE2C8;                 // 0x805FE2C8

extern f32 lbl_805FE2F0;                 // 0x805FE2F0

extern f32 lbl_805FE308;                 // 0x805FE308

extern f32 lbl_805FE330;                 // 0x805FE330

// Sets the three hide-position floats in the flag word, then the object is hidden.
static void MysticBrewHideFlags(u8* obj) {
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}
}

extern "C" {
// 0x800BD490
// Hides the ghost: clears its state, puts the object at a fixed hidden position and frees its
// attached handle, then runs the common hide routine.
void MysticBrewGhost_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(u8*)(p + 0x298) = 0;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE280;
    *(f32*)(obj + 0x4) = lbl_805FE284;
    *(f32*)(obj + 0x8) = lbl_805FE280;
    MysticBrewHideFlags(obj);
    s32 h = *(s32*)(p + 0x29C);
    *(s32*)(p + 0x2A0) = 0;
    if (h != 0) {
        MysticBrewProjectile_Hide(h);
        *(s32*)(p + 0x29C) = 0;
    }
    fn_801B6F34((u8*)a0);
}

// 0x800BD558
// Fires the ghost's projectile: builds two position vectors (object and target) and calls the
// projectile spawner with a kind code picked from the projectile type at +0x264.
void MysticBrewGhost_FireProjectile(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL || *(s32*)(p + 0x29C) == 0) return;
    s32 kind = *(s32*)(p + 0x264);
    s32 code = (s32)0xE1571BAAu;
    if (kind == 3) {
        code = (s32)0x194DFC87u;
    } else if (kind == 2) {
        code = (s32)0x7F751A38u;
    }
    u8* obj = *(u8**)(p + 0x4);
    u8* tgt = *(u8**)(*(u8**)(p + 0x2A0) + 0x4);
    f32 va[3];
    f32 vb[3];
    va[0] = *(f32*)(obj + 0x0);
    va[1] = *(f32*)(obj + 0x4);
    va[2] = *(f32*)(obj + 0x8);
    vb[0] = *(f32*)(tgt + 0x0);
    vb[1] = *(f32*)(tgt + 0x4);
    vb[2] = *(f32*)(tgt + 0x8);
    MysticBrewProjectile_Launch(*(u8**)(p + 0x29C), va, vb, code, *(f32*)(p + 0x274), *(f32*)(p + 0x278));
    *(s32*)(p + 0x29C) = 0;
}

// 0x800BE000
// Hides the power-up: resets its kind, moves the object to a fixed hidden position, then runs
// the common hide routine.
void MysticBrewPowerUp_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(u8*)(p + 0x264) = 0;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE2C8;
    *(f32*)(obj + 0x4) = lbl_805FE2F0;
    *(f32*)(obj + 0x8) = lbl_805FE2C8;
    MysticBrewHideFlags(obj);
    fn_801B6F34((u8*)a0);
}

// 0x800BF218
// Hides the projectile: marks it as hidden, moves the object to a fixed hidden position, then
// runs the common hide routine.
void MysticBrewProjectile_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(s32*)(p + 0x290) = 1;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE308;
    *(f32*)(obj + 0x4) = lbl_805FE308;
    *(f32*)(obj + 0x8) = lbl_805FE330;
    MysticBrewHideFlags(obj);
    fn_801B6F34((u8*)a0);
}
}

#include "game/clip_ring.h"
#include <string.h>
#include "engine/math.h"
#include <math.h>
#include <stdint.h>

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

typedef void (*VFnInt)(u8* self, s32 v);              // virtual slot with one int argument

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C

extern "C" {
void fn_800BE3A4(u8* obj);                                       // 0x800BE3A4

void fn_800BF6FC(u8* obj);                                       // 0x800BF6FC

void MysticBrewZones_SetupZone(u8* list, u8* obj, s32 idx);                    // 0x800BFBB0

void ScopedLockCtor(ScopedLock* l);                              // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                   // 0x801F53B0

extern u8 gWorldState[];     // 0x803E6D00
}

extern u8 lbl_80346D40[];         // 0x80346D40 (s32 table)

extern "C" {
s32   Experiment_GetGrade(void* ray);                                  // 0x80070458

// Per-ray-result tables of f32 (indexed by the Experiment_GetGrade result).
extern f32 lbl_80346D70[];        // 0x80346D70

extern f32 lbl_80346D80[];        // 0x80346D80

extern f32 lbl_80346D90[];        // 0x80346D90

extern f32 lbl_80346DA0[];        // 0x80346DA0

extern f32 lbl_80346DB0[];        // 0x80346DB0

extern f32 lbl_80346DC0[];        // 0x80346DC0

extern f32 lbl_80346DD0[];        // 0x80346DD0

extern f32 lbl_80346DE0[];        // 0x80346DE0

extern f32 lbl_80346DF0[];        // 0x80346DF0

extern f32 lbl_80346E00[];        // 0x80346E00

extern f32 lbl_80346E10[];        // 0x80346E10

extern f32 lbl_80346E20[];        // 0x80346E20

extern f32 lbl_80346E40[];        // 0x80346E40

extern f32 lbl_80346E50[];        // 0x80346E50

extern f32 lbl_80346E60[];        // 0x80346E60

void  GameFlowSignal(s32 id, s32 arg1, s32 arg2);                 // 0x8000C7F4

void  StickRead(s32 channel, f32* x, f32* y);                     // 0x80147704

BOOL  PadButtonPressedEdge(s32 button);                                    // 0x80147554

u8*   Experiment_ApplyLevelCamera(void);                                          // 0x80073454 (camera/frustum block)

void  ScreenPointToWorldAtPoint(f32* out, u8* cam, f32* pt, f32* a, f32* b, f32 x, f32 y);   // 0x80073F58 (only f1, f2 are read)

void  ExperimentHudSetTwoDigitCounter(u8* p, s32 a);                                  // 0x800715B8

void  MysticBrew_ShowModeWidget(u8* p, u32 a);                                  // 0x800716D0

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                           // 0x800712BC

void  FloatStoreClamped(u8* p, f32 v);                                  // 0x80070FAC

void  MysticBrew_UpdateObjects(u8* p, f32 dt);                                 // 0x800BB658

void  MysticBrew_SpawnPowerUp(u8* p);                                         // 0x800BC388

void  MysticBrewGhost_LoadProjectile(u8* self, u8* other);                           // 0x800BD3D4

void  MysticBrew_RandomPowerUpOffset(f32* out, u8* a);                               // 0x800BE148

void  MysticBrewVortex_SetMeter(u8* p, f32 a);                                  // 0x800BF878

void  MysticBrewZones_AimAt(u8* p, f32* pos);                               // 0x800C0660

extern f32 lbl_80346D50[];          // 0x80346D50

extern f32 lbl_80346ED0[];          // 0x80346ED0

extern f32 lbl_80346F00[];          // 0x80346F00

extern f32 lbl_80346F10[];          // 0x80346F10

extern s32 gScreenWidth;            // 0x805F9388

extern s32 gScreenHeight;           // 0x805F938C

extern u8  gScriptCtx[];          // 0x803C4298

void  fn_800BD440(u8* p);                                    // 0x800BD440

void  fn_800BD468(u8* p);                                    // 0x800BD468

u8*   MysticBrewGhost_GetCollisionSphere(u8* p);                                    // 0x800BD644

void  MysticBrewPowerUp_OnCollected(u8* p);                                    // 0x800BDFD8

u8*   MysticBrewPowerUp_GetCollisionSphere(u8* p);                                    // 0x800BE0B8

u8*   MysticBrewProjectile_UpdateCollisionSphere(u8* p);                                    // 0x800BF2AC

void  MysticBrewVortex_AddMeter(u8* target, f32 v);                        // 0x800BF710

u8*   MysticBrewVortex_GetCollisionSphere(u8* p);                                    // 0x800BF7F0

void  MysticBrewZones_SwitchActive(u8* p, s32 mode, f32 v);                   // 0x800C09D8

extern f32 lbl_80346F70[];   // 0x80346F70

extern f32 lbl_80346F80[];   // 0x80346F80

extern f32 lbl_80346F90[];   // 0x80346F90

void  ExperimentBase_Delete(u8* p, s32 a);                                // 0x8006FAF4

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

u8*   MysticBrewZones_Delete(u8* p, s32 del);                             // 0x800BFA58

void  operator_delete(void* p);                                 // 0x801D426C

extern u8  gMysticBrewExperimentVtable[];   // 0x8035E870 (vtable)

u8*  GameEntity_Delete(u8* p, s32 del);                  // 0x80062CE0 (base dtor)
}

// Record fields used here: 0x264..0x284 hold the cached vectors, 0x264 is an active flag.
extern "C++" void* gEventMgr;  // 0x805FB6C8

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);

void  fn_801458B0(f32* quat, f32* a, f32* b);                       // 0x801458B0 (look-at quaternion)
}

// Data labels (float/int constants and tables).
extern u8* gTrackedActor;

extern f32 lbl_805FE23C;

extern f32 lbl_805FE240;

extern f32 lbl_805FE244;

extern f32 lbl_805FE32C;

// Virtual / slot calls: `(*(Fn*)(*(u8**)obj + OFF))(obj, ...)`, or the object-field form used
// where the asm loads the slot base straight from a field (no extra dereference).
typedef f32  (*VFnF32)(u8*);

extern "C" {
void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);   // 0x801BA2FC

void  ExperimentBase_Reset(u8* p);                                                     // 0x80070460

u32 RandomU32(void);                                                                          // 0x80143460

void MysticBrew_RandomGhostOffset(f32* out, f32* ref);                                                         // 0x800BD6D4

void fn_801B7020(u8* p);                                                                      // 0x801B7020

extern s32 lbl_80346E70[];  // 0x80346E70

extern s32 lbl_80346E80[];  // 0x80346E80

extern s32 lbl_80346E90[];  // 0x80346E90

extern f32 lbl_80346EC0[];  // 0x80346EC0

extern f32 lbl_80346F20[];  // 0x80346F20

extern f32 lbl_80346F30[];  // 0x80346F30

extern f32 lbl_805FE230;  // 0x805FE230 (0.0)

extern f32 lbl_805FE288;  // 0x805FE288 (RandomU32 scale)

extern f32 lbl_805FE28C;  // 0x805FE28C (-1.0)

extern f32 lbl_805FE290;  // 0x805FE290 (2.0)

extern f32 lbl_805FE2CC;  // 0x805FE2CC (RandomU32 scale)

extern f32 lbl_805FE2D0;  // 0x805FE2D0 (-1.0)

extern f32 lbl_805FE2D4;  // 0x805FE2D4 (2.0)
}

static const u32 kEvtOrbLaunched = 0x3ABE6EA2u;

extern "C" {
void  MysticBrewVortex_ResetMeter(u8* p);                                           // 0x800BF700

u8*   MotionRecognizers_GetList(void);                                            // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                                  // 0x801B3378
}

extern f32 lbl_80346D60[];          // 0x80346D60 (f32 table indexed by Experiment_GetGrade)

extern f32 lbl_80346E30[];          // 0x80346E30 (f32 table indexed by Experiment_GetGrade)

extern f32 lbl_805FE234;            // 0x805FE234 (default value for +0x90)

extern f32 lbl_805FE320;            // 0x805FE320 (1.0)

extern f32 lbl_805FE324;            // 0x805FE324 (scale)

extern "C" {
extern f32 lbl_805FE2A8;     // 1.0f

void ExperimentBase_UpdateHints(u8* p, f32 dt);           // 0x800704AC

extern f32 lbl_805FE248;

void MysticBrewZones_SetPosition(u8* arg0, f32* arg1);

s32 MysticBrewZones_IsReady(u8* p);

void PtrListAddUnique(u8* p, u8* q);

extern s32 lbl_80346EA0[];

extern s32 lbl_80346EB0[];

extern f32 lbl_80346EE0[];

void fn_80146180(void* quat, const Vec3* axis, f32 angle);                                      // 0x80146180 (rotate quat about axis)

u8*  fn_8006FBDC(void);                                                                         // 0x8006FBDC

f32 MysticBrewVortex_GetMeter(u8* p);   // 0x800BF870
}

extern u8 lbl_805FE268[];

extern "C" void app_PlayMusic(u32, f32);

extern f32 lbl_805FE238;

extern "C" {
void MysticBrew_Clear(u8* arg0);  // 0x800BA2E8

s32 MysticBrewGhost_Init(u8* obj, s32 mode);  // 0x800BCA44

void MysticBrewPowerUp_SetKind(u8* arg0, s32 arg1);  // 0x800BD948
}

extern "C" void MysticBrewGhost_Reset(u8* a3);  // 0x800BCC10

extern "C" void MysticBrewPowerUp_Reset(u8* a3);  // 0x800BD978

extern "C" {
s32 MysticBrew_SpawnGhost(u8* p);  // 0x800BC050

s32 MysticBrew_IsSpawnPointClear(u8* arg0, f32* pos);  // 0x800BC704

void MysticBrewPowerUp_Launch(u8* p, f32* pos, f32 radius);  // 0x800BD984

void MysticBrewProjectile_LaunchAimed(u8* arg0, f32* from, f32* to);  // 0x800BE5EC

void MysticBrewGhost_Spawn(u8* arg0, f32* arg1, u8* arg2);  // 0x800BCC24
}

// Marks the object's body (+4) as moved: sets the four dirty flags at +0x20.
static inline void MarkMoved(u8* obj) {
    u8* body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x8000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x4000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
}

extern "C" {
// Finds the first of the 0x32 slot pointers at +0x170 whose state (+0x290) is not 2..5.
static u8* FindIdleSlot(u8* arg0) {
    for (s32 i = 0; i < 0x32; i++) {
        u8* e = *(u8**)(arg0 + 0x170 + i * 4);
        if ((u32)(*(s32*)(e + 0x290) - 2) > 3u) return e;
    }
    return NULL;
}
}

// Moving-sphere test between two objects (centre +0x20, radius +0x3C, previous centre +0x14).
// Returns 1 and the hit time *t (0..) if `other` and `self` touch.
static s32 SweepTest(const u8* other, const u8* self, f32* t) {
    f32 dx = *(f32*)(other + 0x20) - *(f32*)(self + 0x20);
    f32 dy = *(f32*)(other + 0x24) - *(f32*)(self + 0x24);
    f32 dz = *(f32*)(other + 0x28) - *(f32*)(self + 0x28);
    f32 r  = *(f32*)(other + 0x3c) + *(f32*)(self + 0x3c);
    f32 sx = *(f32*)(self + 0x14) - *(f32*)(self + 0x20);
    f32 sy = *(f32*)(self + 0x18) - *(f32*)(self + 0x24);
    f32 sz = *(f32*)(self + 0x1c) - *(f32*)(self + 0x28);
    f32 ox = *(f32*)(other + 0x14) - *(f32*)(other + 0x20);
    f32 oy = *(f32*)(other + 0x18) - *(f32*)(other + 0x24);
    f32 oz = *(f32*)(other + 0x1c) - *(f32*)(other + 0x28);
    f32 vx = ox - sx;
    f32 vy = oy - sy;
    f32 vz = oz - sz;
    f32 c = (dz * dz + (dx * dx + dy * dy)) - r * r;
    if (c < 0.0f) {
        *t = 0.0f;      // already overlapping
        return 1;
    }
    f32 a = vz * vz + (vx * vx + vy * vy);
    if (a < 0.0001f) return 0;
    f32 b = vz * dz + (vx * dx + vy * dy);
    if (b >= 0.0f) return 0;
    f32 disc = b * b - a * c;
    if (disc < 0.0f) return 0;
    f32 root = (disc <= 0.0f) ? 0.0f : sqrtf(disc);
    *t = (-b - root) / a;
    return 1;
}

// Reciprocal square root, refined like the frsqrte + two Newton steps in the original.
static f32 RSqrtRefined(f32 x) { return (f32)(1.0 / sqrt((f64)x)); }

extern "C" {
// Random float in [-1, 1) from a 32-bit random number.
static inline f32 RandSigned(void) {
    return lbl_805FE2D0 + lbl_805FE2D4 * (lbl_805FE2CC * (f32)RandomU32());
}
}

// Marks a scene object's transform dirty (four flag ORs at +0x20, as the original emits them).
static inline void XformTouch(u8* xf) {
    *(u32*)(xf + 0x20) |= 0x8000;
    *(u32*)(xf + 0x20) |= 0x10000000;
    *(u32*)(xf + 0x20) |= 0x4000;
    *(u32*)(xf + 0x20) |= 0x10000000;
}

extern "C" {
// Rotates the position trail (+0x14 into +0x20) of the object reached through the one-element
// containers at +0x8C; the new position is the owner's transform position.
static inline void RotateTrail(u8* arg0) {
    u8* h = *(u8**)(arg0 + 0x8C);
    if (h != NULL) {
        if (*(u32*)(h + 0x10) == 1) {
            u8* p = **(u8***)(h + 0xC);
            if (p != NULL) {
                if (*(u32*)(p + 0x28) == 1) {
                    u8* q = **(u8***)(p + 0x24);
                    if (*(s32*)(q + 0xC) == 0) {
                        *(f32*)(q + 0x20) = *(f32*)(q + 0x14);
                        *(f32*)(q + 0x24) = *(f32*)(q + 0x18);
                        *(f32*)(q + 0x28) = *(f32*)(q + 0x1C);
                        u8* xf = *(u8**)(arg0 + 0x4);
                        *(f32*)(q + 0x14) = *(f32*)(xf + 0x0);
                        *(f32*)(q + 0x18) = *(f32*)(xf + 0x4);
                        *(f32*)(q + 0x1C) = *(f32*)(xf + 0x8);
                        if (*(s32*)(arg0 + 0x290) != 5) {
                            *(f32*)(q + 0x24) = lbl_805FE308;
                            *(f32*)(q + 0x18) = lbl_805FE308;
                        }
                    }
                }
            }
        }
    }
}
}

// Marks the render object's transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

extern "C" {
// 0x800B9D10
// Deleting destructor: sets vtable, tears down sub-objects at +0x3BC and +0x240, then frees if del > 0.
u8* MysticBrew_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gMysticBrewExperimentVtable;
        MysticBrew_Clear(arg0);
        ScreenspacePositionDetector_Delete(arg0 + 0x3BC, -1);
        MysticBrewZones_Delete(arg0 + 0x240, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800B9D94
// Walks all zone objects flagged 0x40 and files them by script hash into the owner's slot arrays
// (fighters, props, lists), tagging each with the owner id 0x2A75F102 or 0x83B4950A, setting the
// 0x400000 flag at +0x15C and calling the matching registration helper. Unknown kinds get their
// virtual slot 0x18 called under a scoped lock.
void MysticBrew_SetupZone(u8* p) {
    u8* a27 = p;
    u8* a26 = p;
    u8* a25 = p;
    u8* a24 = p;
    u8* a23 = p;
    u8* a22 = p;
    u8* a21 = p;
    u8* a20 = p;
    u8* a19 = p;
    u8* a18 = p;
    u8* zone0 = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(zone0 + 0x94) + *(s32*)(zone0 + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
        s32 nA = *(s32*)(zone + 0x94);
        u8* obj;
        u8* desc;
        if (i < nA) {
            obj = *(u8**)(*(u8**)(zone + 0x120) + i * 4);
            desc = *(u8**)(zone + 0x8C) + i * 0x40;
        } else {
            s32 k = i - nA;
            obj = *(u8**)(*(u8**)(zone + 0x12C) + k * 4);
            desc = *(u8**)(zone + 0x90) + (k << 6);
        }
        if (!(*(u32*)(desc + 0x1C) & 0x40) || obj == NULL) continue;
        u8* o = *(u8**)(obj + 0x9C);
        u32 tag = (o != NULL) ? *(u32*)(o + 8) : 0;
        switch (tag) {
        case 0xE4A6E770u:
        case 0xCF8BB4B3u:
        case 0xD69085F2u: {
            *(u32*)(obj + 0xF0) = 0x2A75F102u;
            *(u8**)(a27 + 0x94) = obj;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            u8* o2 = *(u8**)(obj + 0x9C);
            u32 t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
            if (t2 == 0xE4A6E770u) {
                u8* x = *(u8**)(a27 + 0x94);
                *(u8**)(a26 + 0xDC) = x;
                MysticBrewGhost_Init(x, 1);
                a26 += 4;
            } else {
                t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
                if (t2 == 0xCF8BB4B3u) {
                    u8* x = *(u8**)(a27 + 0x94);
                    *(u8**)(a25 + 0x10C) = x;
                    MysticBrewGhost_Init(x, 2);
                    a25 += 4;
                } else {
                    t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
                    if (t2 == 0xD69085F2u) {
                        u8* x = *(u8**)(a27 + 0x94);
                        *(u8**)(a24 + 0xF4) = x;
                        MysticBrewGhost_Init(x, 3);
                        a24 += 4;
                    }
                }
            }
            a27 += 4;
            break;
        }
        case 0xFD1C7B99u:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            MysticBrewZones_SetupZone(p + 0x240, obj, 1);
            break;
        case 0xD631285Au:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            MysticBrewZones_SetupZone(p + 0x240, obj, 2);
            break;
        case 0xCF2A191Bu:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            MysticBrewZones_SetupZone(p + 0x240, obj, 3);
            break;
        case 0x806B8FDCu:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            MysticBrewZones_SetupZone(p + 0x240, obj, 0);
            break;
        case 0x119F7A86u:
        case 0x47C5DD00u:
        case 0x3AB22945u:
        case 0x08844BC7u: {
            *(u32*)(obj + 0xF0) = 0x2A75F102u;
            *(u8**)(a23 + 0x130) = obj;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            u8* o2 = *(u8**)(obj + 0x9C);
            u32 t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
            if (t2 == 0x3AB22945u) {
                u8* x = *(u8**)(a23 + 0x130);
                *(u8**)(a22 + 0x160) = x;
                MysticBrewPowerUp_SetKind(x, 0);
                a22 += 4;
            } else {
                t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
                if (t2 == 0x119F7A86u) {
                    u8* x = *(u8**)(a23 + 0x130);
                    *(u8**)(a21 + 0x158) = x;
                    MysticBrewPowerUp_SetKind(x, 1);
                    a21 += 4;
                } else {
                    t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
                    if (t2 == 0x08844BC7u) {
                        u8* x = *(u8**)(a23 + 0x130);
                        *(u8**)(a20 + 0x150) = x;
                        MysticBrewPowerUp_SetKind(x, 2);
                        a20 += 4;
                    } else {
                        t2 = (o2 != NULL) ? *(u32*)(o2 + 8) : 0;
                        if (t2 == 0x47C5DD00u) {
                            u8* x = *(u8**)(a23 + 0x130);
                            *(u8**)(a19 + 0x168) = x;
                            MysticBrewPowerUp_SetKind(x, 3);
                            a19 += 4;
                        }
                    }
                }
            }
            a23 += 4;
            break;
        }
        case 0x7CA3BE1Cu:
            *(u32*)(obj + 0xF0) = 0x2A75F102u;
            *(u8**)(a18 + 0x170) = obj;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            fn_800BE3A4(*(u8**)(a18 + 0x170));
            a18 += 4;
            break;
        case 0x9E8C9E77u:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u8**)(p + 0x238) = obj;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            fn_800BF6FC(*(u8**)(p + 0x238));
            break;
        case 0xE59ED039u:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            *(u8**)(p + 0x23C) = obj;
            *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
            break;
        case 0xD88D8126u:
            *(u32*)(obj + 0xF0) = 0x83B4950Au;
            break;
        default: {
            ScopedLock lock;
            ScopedLockCtor(&lock);
            (*(VFnInt*)(*(u8**)obj + 0x18))(obj, 1);
            ScopedLockDtor(&lock, -1);
            break;
        }
        }
    }
}

// 0x800BA2E8
// Releases and clears every slot of the object table: three groups of six, two groups of two,
// the plain pointer ranges, the single block at +0x238, and the key at +0x3BC in the global list.
void MysticBrew_Clear(u8* arg0) {
    s32 i;
    for (i = 0; i < 6; i++) {
        MysticBrewGhost_Reset(((u8**)(arg0 + 0xDC))[i]);
        ((u8**)(arg0 + 0xDC))[i] = NULL;
        MysticBrewGhost_Reset(((u8**)(arg0 + 0x10C))[i]);
        ((u8**)(arg0 + 0x10C))[i] = NULL;
        MysticBrewGhost_Reset(((u8**)(arg0 + 0xF4))[i]);
        ((u8**)(arg0 + 0xF4))[i] = NULL;
    }
    for (i = 0; i < 18; i++) {
        ((u8**)(arg0 + 0x94))[i] = NULL;
    }
    for (i = 0; i < 2; i++) {
        MysticBrewPowerUp_Reset(((u8**)(arg0 + 0x160))[i]);
        ((u8**)(arg0 + 0x160))[i] = NULL;
        MysticBrewPowerUp_Reset(((u8**)(arg0 + 0x158))[i]);
        ((u8**)(arg0 + 0x158))[i] = NULL;
        MysticBrewPowerUp_Reset(((u8**)(arg0 + 0x150))[i]);
        ((u8**)(arg0 + 0x150))[i] = NULL;
        MysticBrewPowerUp_Reset(((u8**)(arg0 + 0x168))[i]);
        ((u8**)(arg0 + 0x168))[i] = NULL;
    }
    for (i = 0; i < 8; i++) {
        ((u8**)(arg0 + 0x130))[i] = NULL;
    }
    for (i = 0; i < 50; i++) {
        ((u8**)(arg0 + 0x170))[i] = NULL;
    }
    if (*(u8**)(arg0 + 0x238) != NULL) {
        MysticBrewVortex_ResetMeter(*(u8**)(arg0 + 0x238));
    }
    *(u8**)(arg0 + 0x238) = NULL;
    *(u8**)(arg0 + 0x23C) = NULL;
    *(f32*)(arg0 + 0x90) = lbl_805FE234;
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x3BC);
    *(u8**)(arg0 + 0x488) = NULL;
}

// 0x800BA51C
// Reset/roll of the target: notifies two events, copies a position into the object,
// raycasts, and picks one of the table entries (with a random offset inside its range).
void MysticBrew_ResetGame(u8* arg0) {
    MysticBrew_Clear(arg0);
    EventSendTo(gEventMgr, 0x83B4950Au, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0x2A75F102u, NULL, 0x9B51AA64u, 0, 0);
    MysticBrew_SetupZone(arg0);

    f32* src = *(f32**)(*(u8**)(arg0 + 0x238) + 4);
    f32 pos[3] = {src[0], src[1], src[2]};
    MysticBrewZones_SetPosition(arg0 + 0x240, pos);
    s32 rayHandle = MysticBrewZones_IsReady(arg0 + 0x240);

    *(f32*)(arg0 + 0x90) = lbl_805FE234;
    // The ray argument is the value left in r3 by MysticBrewZones_IsReady.
    s32 hit = Experiment_GetGrade((void*)(intptr_t)rayHandle);

    *(f32*)(arg0 + 0x3AC) = lbl_80346EC0[hit];
    *(f32*)(arg0 + 0x3B0) = lbl_80346ED0[hit];
    *(f32*)(arg0 + 0x3B4) = lbl_80346EE0[hit];
    *(f32*)(arg0 + 0x3B8) = lbl_80346F00[hit];
    *(s32*)(arg0 + 0x128) = 0;
    *(s32*)(arg0 + 0x124) = 0;
    s32 cur = lbl_80346EA0[hit];
    *(s32*)(arg0 + 0x12C) = cur;

    u32 rnd = RandomU32();
    u32 span = (u32)(lbl_80346EB0[hit] - cur + 1);
    *(s32*)(arg0 + 0x12C) = cur + (s32)(rnd % span);

    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x3BC);
}
}

// 0x800BA680
extern "C" void MysticBrew_StartMusic(void) {
    app_PlayMusic(0x05F60DC3, lbl_805FE238);
}

extern "C" {
// 0x800BA690
// Re-seeds the transform at the object's +0x4 slot from the global pose record, offsetting it
// along the pose's Y axis, and resets the scale/flags of the object.
void MysticBrew_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    EventSendTo(gEventMgr, 0x83B4950AU, NULL, 0xCA90298EU, 0, 0);
    if (gTrackedActor != NULL) {
        u8* q = *(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4);
        Quat in = { *(f32*)(q + 0xC), *(f32*)(q + 0x10), *(f32*)(q + 0x14), *(f32*)(q + 0x18) };
        Vec3 axis = QuatGetAxisY(&in);
        f32 s = lbl_805FE23C;
        f32 nx = *(f32*)(q + 0x0) + axis.x * s;
        f32 ny = *(f32*)(q + 0x4) + axis.y * s;
        f32 nz = *(f32*)(q + 0x8) + axis.z * s;
        u8* U = *(u8**)(gTrackedActor + 0x4);
        *(f32*)(U + 0x0) = nx;
        *(f32*)(U + 0x4) = ny;
        *(f32*)(U + 0x8) = nz;
        U = *(u8**)(gTrackedActor + 0x4);
        *(s32*)(U + 0x20) |= 0x8000;
        *(s32*)(U + 0x20) |= 0x10000000;
        *(s32*)(U + 0x20) |= 0x4000;
        *(s32*)(U + 0x20) |= 0x10000000;
    }
    f32 hv = *(f32*)(arg0 + 0x90);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(hv), (s32)(hv < lbl_805FE240));
    f32 rate = (*(VFnF32*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    FloatStoreClamped(arg0, rate / lbl_805FE244);
    ExperimentHudSetTwoDigitCounter(arg0, 0);
    MysticBrew_ShowModeWidget(arg0, 0U);
}

// 0x800BA864
// Advances the 0x124 step index when the position crosses its target this frame, then
// advances the 0x128 counter up to 0x124 by calling MysticBrew_SpawnGhost once per missing step.
void MysticBrew_UpdateHints(u8* arg0, f32 farg0) {
    s32 cur = *(s32*)(arg0 + 0x124);
    s32 lim = *(s32*)(arg0 + 0x12C);
    f32 pos = *(f32*)(arg0 + 0x6C);
    f32 posEnd = pos + farg0;
    f32 target = (lbl_805FE248 * (f32)(cur + 1)) / (f32)(lim + 1);
    s32 n;
    s32 mn;
    s32 count;
    s32 k;

    if (pos <= target && posEnd >= target && cur < lim) {
        *(s32*)(arg0 + 0x124) = cur + 1;
    }
    ExperimentBase_UpdateHints(arg0, farg0);
    n = *(s32*)(arg0 + 0x124);
    mn = *(s32*)(arg0 + 0x128);
    if (mn < n) {
        count = n - mn;
        for (k = 0; k < count; k++) {
            if (MysticBrew_SpawnGhost(arg0) != 0) {
                *(s32*)(arg0 + 0x128) += 1;
            }
        }
    }
    MysticBrew_UpdateObjects(arg0, farg0);
}

// 0x800BAA84
// Per-frame update of the aiming/targeting object: counts the timers (+0x90, +0x3AC..+0x3B8)
// down, signals win / out-of-time when the main timer runs out, projects the aim point to the
// screen, reads the stick to nudge the target, fires a shot on the buttons, places the crosshair
// widget at +0x478, and re-arms the three spawn timers when they expire.
void MysticBrew_UpdateGame(u8* arg0, f32 dt) {
    typedef f32  (*VFnTimer)(u8*);
    typedef void (*VFnNotify)(u8*, s32);

    f32 t90 = *(f32*)(arg0 + 0x90) - dt;
    *(f32*)(arg0 + 0x90) = t90;
    *(f32*)(arg0 + 0x3b0) = *(f32*)(arg0 + 0x3b0) - dt;
    *(f32*)(arg0 + 0x3ac) = *(f32*)(arg0 + 0x3ac) - dt;
    *(f32*)(arg0 + 0x3b4) = *(f32*)(arg0 + 0x3b4) - dt;
    *(f32*)(arg0 + 0x3b8) = *(f32*)(arg0 + 0x3b8) - dt;
    if (t90 <= 0.0f) {
        if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) > 0.0f) GameFlowSignal((s32)0xC608C842, 0, 0);   // won
        else                                                          GameFlowSignal(0x117741C3, 0, 0);          // out of time
    }
    if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) <= 0.0f) {
        if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) > 0.0f) GameFlowSignal((s32)0xC608C842, 0, 0);
        else                                                          GameFlowSignal(0x117741C3, 0, 0);
    }
    MysticBrewVortex_SetMeter(*(u8**)(arg0 + 0x238), dt * lbl_80346D50[Experiment_GetGrade(NULL)]);

    f32 ray[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };   // 0x184..0x198: ray points
    u8* cam = Experiment_ApplyLevelCamera();
    f32 halfW = 0.5f * (f32)gScreenWidth;
    f32 halfH = 0.5f * (f32)gScreenHeight;
    u8* target = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
    f32 sx = *(f32*)(arg0 + 0x46c) * *(f32*)(arg0 + 0x44c);
    f32 sy = *(f32*)(arg0 + 0x470) * *(f32*)(arg0 + 0x450);
    f32 pt[3];                       // 0x154..0x15c
    pt[0] = *(f32*)(target + 0x0);
    pt[1] = *(f32*)(target + 0x4);
    pt[2] = *(f32*)(target + 0x8);
    f32 hit[3];                      // 0x160..0x168
    ScreenPointToWorldAtPoint(hit, cam, pt, &ray[3], &ray[0], halfW + (halfW * sx), halfH + (halfH * sy));
    *(f32*)(arg0 + 0x47c) = hit[0];
    *(f32*)(arg0 + 0x480) = hit[1];
    *(f32*)(arg0 + 0x484) = hit[2];

    f32 stickX = 0.0f;               // 0x10
    f32 stickY = 0.0f;               // 0xc
    StickRead(*(s32*)(gScriptCtx + 0x38) * 16 + 0xe, &stickX, &stickY);
    if (fabsf(stickY) >= 0.2f || fabsf(stickX) >= 0.2f) {
        u8* tp = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
        f32 np[3];                   // 0x178..0x180
        np[0] = *(f32*)(tp + 0x0) + stickX;
        np[1] = *(f32*)(tp + 0x4) + 0.0f;
        np[2] = *(f32*)(tp + 0x8) + stickY;
        MysticBrewZones_AimAt(arg0 + 0x240, np);
    }

    s32 pad = *(s32*)(gScriptCtx + 0x38);
    if (PadButtonPressedEdge(pad * 16 + 0x1039) != 0 || PadButtonPressedEdge(pad * 16 + 0x108a) != 0) {
        if (*(s32*)(arg0 + 0x488) > 0) {
            u8* idle = FindIdleSlot(arg0);
            if (idle != NULL) {
                f32 b[3] = { ray[0], ray[1], ray[2] };   // 0xd4 (copy of 0x130..)
                f32 a[3] = { ray[3], ray[4], ray[5] };   // 0xc8
                MysticBrewProjectile_LaunchAimed(idle, a, b);
                s32 left = *(s32*)(arg0 + 0x488) - 1;
                *(s32*)(arg0 + 0x488) = left;
                ExperimentHudSetTwoDigitCounter(arg0, left);
                MysticBrew_ShowModeWidget(arg0, *(s32*)(arg0 + 0x488) > 0);
                u8* w = *(u8**)(arg0 + 0x478);
                if (w != NULL) {
                    // Rewrite the widget's 4-float colour (+0x80) with alpha 1 while shots remain.
                    f32 c3 = (*(s32*)(arg0 + 0x488) > 0) ? 1.0f : 0.0f;
                    *(f32*)(w + 0x8c) = c3;
                    w = *(u8**)(arg0 + 0x478);
                    (*(VFnNotify*)(*(u8**)(w + 0x138) + 0x2c))(w, 0x38);
                }
            }
        }
    }

    if (*(s32*)(arg0 + 0x488) > 0) {
        u8* w = *(u8**)(arg0 + 0x478);
        f32 hw = *(f32*)(w + 0x74) / 2.0f;
        f32 hh = *(f32*)(w + 0x78) / 2.0f;
        f32 px = halfW + (halfW * sx);
        f32 py = halfH + (halfH * sy);
        *(f32*)(w + 0x68) = px - hw;
        *(f32*)(w + 0x6c) = py - hh;
        *(f32*)(w + 0x70) = 1.0f;
        w = *(u8**)(arg0 + 0x478);
        (*(VFnNotify*)(*(u8**)(w + 0x138) + 0x2c))(w, 0x38);
    }

    f32 t = *(f32*)(arg0 + 0x90);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(t), t < 10.0f);
    FloatStoreClamped(arg0, (*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) / 100.0f);
    MysticBrew_UpdateObjects(arg0, dt);

    if (*(f32*)(arg0 + 0x3b0) <= 0.0f) {
        // Best (largest +0x268) of the 18 candidate objects at +0x94 whose state byte (+0x298) is 1.
        u8* best = NULL;
        f32 bestVal = 0.0f;
        for (s32 i = 0; i < 18; i++) {
            u8* e = *(u8**)(arg0 + 0x94 + i * 4);
            if (*(u8*)(e + 0x298) == 1) {
                f32 v = *(f32*)(e + 0x268);
                if (v > bestVal) {
                    bestVal = v;
                    best = e;
                }
            }
        }
        if (best != NULL) {
            u8* idle = FindIdleSlot(arg0);
            MysticBrewGhost_LoadProjectile(best, idle);
            *(f32*)(arg0 + 0x3b0) = 5.0f * lbl_80346ED0[Experiment_GetGrade(NULL)];
        }
    }
    if (*(f32*)(arg0 + 0x3ac) <= 0.0f) MysticBrew_SpawnGhost(arg0);
    if (*(f32*)(arg0 + 0x3b4) <= 0.0f) MysticBrew_SpawnPowerUp(arg0);
    if (*(f32*)(arg0 + 0x3b8) <= 0.0f) {
        s32 lvl = Experiment_GetGrade(NULL);
        for (s32 k = 0; k < 2; k++) {
            u8* obj = *(u8**)(arg0 + 0x168 + k * 4);
            if (*(u8*)(obj + 0x264) == 0) {
                f32 pos[3] = { 0.0f, 0.0f, 0.0f };   // 0x80..0x88
                f32 v = lbl_80346F10[lvl];
                s32 ok = 0;
                for (s32 tries = 0; tries < 10; tries++) {
                    f32 cand[3];
                    MysticBrew_RandomPowerUpOffset(cand, *(u8**)(*(u8**)(arg0 + 0x238) + 0x4));
                    pos[0] = cand[0];
                    pos[1] = cand[1];
                    pos[2] = cand[2];
                    if (MysticBrew_IsSpawnPointClear(arg0, pos) != 0) {
                        MysticBrewPowerUp_Launch(obj, pos, v);
                        ok = 1;
                        break;
                    }
                }
                if (ok != 0) *(f32*)(arg0 + 0x3b8) = lbl_80346F00[lvl];
                break;
            }
        }
    }
}
}

// 0x800BB620
extern "C" f32 MysticBrew_GetMeter(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x238);
    if (sub == 0) return *(f32*)lbl_805FE268;
    return MysticBrewVortex_GetMeter(sub);
}

extern "C" {
// 0x800BB7D0
// Tests the object arg1 against the hit objects of arg0 (two lists of 18 and 8, then the
// single one at +0x238); on the first hit within this step applies its effect and returns 1.
s32 MysticBrew_TestProjectileHit(u8* arg0, u8* arg1) {
    if (arg1 == NULL) return 0;
    u8* self = MysticBrewProjectile_UpdateCollisionSphere(arg1);
    if (self == NULL) return 0;
    f32 t = 0.0f;
    if ((u32)(*(s32*)(arg1 + 0x290) - 4) <= 1u) {
        for (s32 i = 0; i < 0x12; i++) {
            u8* obj = *(u8**)(arg0 + 0x94 + i * 4);
            u8* other = MysticBrewGhost_GetCollisionSphere(obj);
            if (*(u8*)(obj + 0x298) != 0 && other != NULL) {
                if (SweepTest(other, self, &t) && t <= 1.0f) {
                    obj = *(u8**)(arg0 + 0x94 + i * 4);
                    MysticBrewVortex_SetMeter(*(u8**)(arg0 + 0x238), *(f32*)(obj + 0x27c));
                    if (*(s32*)(arg1 + 0x290) == 5) fn_800BD440(*(u8**)(arg0 + 0x94 + i * 4));
                    else fn_800BD468(*(u8**)(arg0 + 0x94 + i * 4));
                    return 1;
                }
            }
        }
        for (s32 i = 0; i < 8; i++) {
            u8* obj = *(u8**)(arg0 + 0x130 + i * 4);
            u8* other = MysticBrewPowerUp_GetCollisionSphere(obj);
            if (*(u8*)(obj + 0x264) != 0 && other != NULL) {
                if (SweepTest(other, self, &t) && t <= 1.0f) {
                    switch (*(s32*)(obj + 0x268)) {
                    case 1:
                        MysticBrewZones_SwitchActive(arg0 + 0x240, 2, lbl_80346F90[Experiment_GetGrade(obj)]);
                        break;
                    case 2:
                        MysticBrewZones_SwitchActive(arg0 + 0x240, 3, lbl_80346F70[Experiment_GetGrade(obj)]);
                        break;
                    case 0:
                        MysticBrewZones_SwitchActive(arg0 + 0x240, 1, lbl_80346F80[Experiment_GetGrade(obj)]);
                        break;
                    case 3: {
                        s32 v = *(s32*)(arg0 + 0x488) + 1;
                        if (v < 0) v = 0;
                        else if (v > 5) v = 5;
                        *(s32*)(arg0 + 0x488) = v;
                        ExperimentHudSetTwoDigitCounter(arg0, v);
                        MysticBrew_ShowModeWidget(arg0, v > 0);
                        u8* o = *(u8**)(arg0 + 0x478);
                        if (o != NULL) {
                            f32 x = *(f32*)(o + 0x80);
                            f32 y = *(f32*)(o + 0x84);
                            f32 z = *(f32*)(o + 0x88);
                            f32 w = (*(s32*)(arg0 + 0x488) > 0) ? 1.0f : 0.0f;
                            *(f32*)(o + 0x80) = x;
                            *(f32*)(o + 0x84) = y;
                            *(f32*)(o + 0x88) = z;
                            *(f32*)(o + 0x8c) = w;
                            o = *(u8**)(arg0 + 0x478);
                            typedef void (*Fn)(u8*, s32, f32, f32, f32);
                            (*(Fn*)(*(u8**)(o + 0x138) + 0x2c))(o, 0x38, z, y, x);
                        }
                        break;
                    }
                    }
                    MysticBrewPowerUp_OnCollected(*(u8**)(arg0 + 0x130 + i * 4));
                    return 1;
                }
            }
        }
    }
    u8* other = MysticBrewVortex_GetCollisionSphere(*(u8**)(arg0 + 0x238));
    if (other != NULL) {
        if (SweepTest(other, self, &t) && t <= 1.0f) {
            MysticBrewVortex_AddMeter(*(u8**)(arg0 + 0x238), *(f32*)(arg1 + 0x288));
            return 1;
        }
    }
    return 0;
}

// 0x800BC050
// Weighted pick among three groups of six slots (+0xDC/+0xF4/+0x10C) for a free one (flag +0x298
// clear); tries up to 10 random positions for it, and on success arms +0x3AC. Returns 1 on success.
s32 MysticBrew_SpawnGhost(u8* p) {
    static const s32 kOffs[3] = {0xDC, 0xF4, 0x10C};
    s32 idx = Experiment_GetGrade(p);
    s32 w[3];
    w[0] = lbl_80346E70[idx];
    w[1] = lbl_80346E80[idx];
    w[2] = lbl_80346E90[idx];
    for (;;) {
        s32 w01 = w[0] + w[1];
        u32 total = (u32)(w[2] + w01);
        if (total == 0) return 0;
        s32 r = (s32)(RandomU32() % total);
        s32 g;
        if (r < w[0]) g = 0;
        else if (r < w01) g = 1;
        else if (r < (s32)total) g = 2;
        else continue;
        u8* obj = NULL;
        for (s32 i = 0; i < 6; i++) {
            u8* cand = *(u8**)(p + kOffs[g] + i * 4);
            if (*(u8*)(cand + 0x298) == 0) {
                obj = cand;
                break;
            }
        }
        if (obj == NULL) {
            w[g] = 0;
            continue;
        }
        f32 pos[3];
        pos[2] = lbl_805FE230;
        pos[1] = lbl_805FE230;
        pos[0] = lbl_805FE230;
        for (s32 tries = 0; tries < 10; tries++) {
            f32 tmp[3];
            MysticBrew_RandomGhostOffset(tmp, *(f32**)(*(u8**)(p + 0x238) + 4));
            pos[0] = tmp[0];
            pos[1] = tmp[1];
            pos[2] = tmp[2];
            if (MysticBrew_IsSpawnPointClear(p, pos) != 0) {
                MysticBrewGhost_Spawn(obj, pos, *(u8**)(p + 0x238));
                *(f32*)(p + 0x3AC) = lbl_80346EC0[idx];
                return 1;
            }
        }
        return 0;
    }
}

// 0x800BC6BC
// Scans up to 50 pointers in the table at +0x170 and returns the first whose state at
// +0x290 is outside 2..5, or NULL.
u8* MysticBrew_FindFreeProjectile(u8* arg0) {
    s32 i;
    u8* obj;

    for (i = 0; i < 0x32; i++) {
        obj = *(u8**)(arg0 + 0x170 + i * 4);
        if ((u32)(*(s32*)(obj + 0x290) - 2) > 3U) {
            return *(u8**)(arg0 + 0x170 + i * 4);
        }
    }
    return NULL;
}

// 0x800BC704
// Returns 0 when any live object in the 18-slot list (+0x94) or any of the eight slots at
// +0x130 lies within the Experiment_GetGrade-scaled radius of point pos, else 1.
s32 MysticBrew_IsSpawnPointClear(u8* arg0, f32* pos) {
    f32 r = lbl_80346D60[Experiment_GetGrade(arg0)];
    f32 r2 = r * r;
    u8** list = (u8**)(arg0 + 0x94);
    s32 i;
    for (i = 0; i < 18; i++) {
        u8* o = list[i];
        if (*(u8*)(o + 0x298) == 1) {
            f32 dx = *(f32*)(o + 0x28C) - pos[0];
            f32 dy = *(f32*)(o + 0x290) - pos[1];
            f32 dz = *(f32*)(o + 0x294) - pos[2];
            if (dz * dz + (dx * dx + dy * dy) < r2) {
                return 0;
            }
        }
    }
    u8** objs = (u8**)(arg0 + 0x130);
    for (i = 0; i < 8; i++) {
        u8* o = objs[i];
        if (*(u8*)(o + 0x264) != 0) {
            u8* xf = *(u8**)(o + 0x4);
            f32 dx = *(f32*)(xf + 0x0) - pos[0];
            f32 dy = *(f32*)(xf + 0x4) - pos[1];
            f32 dz = *(f32*)(xf + 0x8) - pos[2];
            if (dz * dz + (dx * dx + dy * dy) < r2) {
                return 0;
            }
        }
    }
    return 1;
}

// 0x800BC9E4
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* MysticBrewGhost_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800BCA44
// Parks the object far below the world, ray-tests the scene and loads five per-hit-type floats
// (+0x26C..+0x27C) from the table set selected by mode (1..3).
s32 MysticBrewGhost_Init(u8* obj, s32 mode) {
    *(s32*)(obj + 0x264) = mode;
    u8* pos = *(u8**)(obj + 4);
    *(u8*)(obj + 0x298) = 0;
    *(f32*)(pos + 0x0) = 0.0f;
    *(f32*)(pos + 0x4) = -100.0f;
    *(f32*)(pos + 0x8) = 0.0f;
    MarkMoved(obj);
    *(f32*)(obj + 0x268) = 0.0f;
    s32 hit = Experiment_GetGrade(obj);
    s32 m = *(s32*)(obj + 0x264);
    if (m == 1) {
        *(f32*)(obj + 0x26C) = lbl_80346D70[hit];
        *(f32*)(obj + 0x270) = lbl_80346DA0[hit];
        *(f32*)(obj + 0x274) = lbl_80346DD0[hit];
        *(f32*)(obj + 0x278) = lbl_80346E00[hit];
        *(f32*)(obj + 0x27C) = lbl_80346E40[hit];
    } else if (m == 2) {
        *(f32*)(obj + 0x26C) = lbl_80346D90[hit];
        *(f32*)(obj + 0x270) = lbl_80346DC0[hit];
        *(f32*)(obj + 0x274) = lbl_80346DF0[hit];
        *(f32*)(obj + 0x278) = lbl_80346E20[hit];
        *(f32*)(obj + 0x27C) = lbl_80346E60[hit];
    } else if (m == 3) {
        *(f32*)(obj + 0x26C) = lbl_80346D80[hit];
        *(f32*)(obj + 0x270) = lbl_80346DB0[hit];
        *(f32*)(obj + 0x274) = lbl_80346DE0[hit];
        *(f32*)(obj + 0x278) = lbl_80346E10[hit];
        *(f32*)(obj + 0x27C) = lbl_80346E50[hit];
    }
    fn_801B6F34(obj);
    return 1;
}
}

// 0x800BCC10
extern "C" void MysticBrewGhost_Reset(u8* a3) {
    f32 t0 = lbl_805FE280;
    *(s32*)(a3 + 0x264) = 0;
    *(f32*)(a3 + 0x268) = t0;
}

extern "C" {
// 0x800BCC24
// Spawns/places an effect object at pos with a random initial direction (+0x280) and an
// orientation quat facing away from ref's position, then notifies it (event 0x3ABE6EA2).
void MysticBrewGhost_Spawn(u8* arg0, f32* arg1, u8* arg2) {
    f32 px = arg1[0];
    f32 py = arg1[1];
    f32 pz = arg1[2];
    u8* t = *(u8**)(arg0 + 0x4);
    *(u8*)(arg0 + 0x298) = 1;
    *(f32*)(t + 0x0) = px;
    *(f32*)(t + 0x4) = py;
    *(f32*)(t + 0x8) = pz;
    MarkXformDirty(*(u8**)(arg0 + 0x4));
    *(u8**)(arg0 + 0x2A0) = arg2;
    *(f32*)(arg0 + 0x28C) = px;
    *(f32*)(arg0 + 0x290) = py;
    *(f32*)(arg0 + 0x294) = pz;

    // Random vector in [-1, 1]^3, then normalised (zero stays zero).
    f32 rz = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
    f32 ry = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
    f32 rx = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
    *(f32*)(arg0 + 0x284) = ry;
    *(f32*)(arg0 + 0x288) = rz;
    *(f32*)(arg0 + 0x280) = rx;
    f32 n[3];
    f32 sq = rz * rz + (rx * rx + ry * ry);
    if (lbl_805FE280 == sq) {
        n[2] = lbl_805FE280;
        n[1] = lbl_805FE280;
        n[0] = lbl_805FE280;
    } else {
        f32 inv = 1.0f / sqrtf(sq);   // original: frsqrte with two Newton steps
        n[0] = rx * inv;
        n[1] = ry * inv;
        n[2] = rz * inv;
    }
    *(f32*)(arg0 + 0x280) = n[0];
    *(f32*)(arg0 + 0x288) = n[2];
    *(f32*)(arg0 + 0x284) = n[1];

    // Unit vector from ref's position to pos.
    u8* rp = *(u8**)(arg2 + 0x4);
    f32 dx = arg1[0] - *(f32*)(rp + 0x0);
    f32 dy = arg1[1] - *(f32*)(rp + 0x4);
    f32 dz = arg1[2] - *(f32*)(rp + 0x8);
    f32 d[3];
    f32 sq2 = dz * dz + (dx * dx + dy * dy);
    if (lbl_805FE280 == sq2) {
        d[2] = lbl_805FE280;
        d[1] = lbl_805FE280;
        d[0] = lbl_805FE280;
    } else {
        f32 inv = 1.0f / sqrtf(sq2);
        d[0] = dx * inv;
        d[1] = dy * inv;
        d[2] = dz * inv;
    }

    f32 q[4];
    f32 side[3];
    if (arg1[0] < *(f32*)(*(u8**)(arg2 + 0x4) + 0x0)) {
        side[0] = lbl_805FE2A8 * d[2] - lbl_805FE280 * d[1];
        side[1] = lbl_805FE280 * d[0] - lbl_805FE280 * d[2];
        side[2] = lbl_805FE280 * d[1] - lbl_805FE2A8 * d[0];
    } else {
        side[0] = d[1] * lbl_805FE280 - d[2] * lbl_805FE2A8;
        side[1] = d[2] * lbl_805FE280 - d[0] * lbl_805FE280;
        side[2] = d[0] * lbl_805FE2A8 - d[1] * lbl_805FE280;
    }
    fn_801458B0(q, d, side);

    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = q[0];
    *(f32*)(o + 0x10) = q[1];
    *(f32*)(o + 0x14) = q[2];
    *(f32*)(o + 0x18) = q[3];
    MarkXformDirty(*(u8**)(arg0 + 0x4));
    EventSend(gEventMgr, arg0, NULL, 0x3ABE6EA2u, 0, 0, 1, 0);
    fn_801B6F34(arg0);
    *(f32*)(arg0 + 0x268) = lbl_805FE280;
}

// 0x800BD064
// Moves the orb along its velocity (+0x280..0x288, speed +0x270) for dt. If it leaves the sphere
// of radius +0x26C around +0x28C, it is pulled back to the surface and given a new random heading.
void MysticBrewGhost_UpdateDrift(u8* p, f32 dt) {
    if (*(u8*)(p + 0x298) == 0) return;
    f32 rad = *(f32*)(p + 0x26C);
    f32 step = dt * *(f32*)(p + 0x270);
    *(f32*)(p + 0x268) = *(f32*)(p + 0x268) + dt;
    f32 vx = *(f32*)(p + 0x280) * step;
    f32 vy = *(f32*)(p + 0x284) * step;
    f32 vz = *(f32*)(p + 0x288) * step;
    f32* pos = *(f32**)(p + 4);
    f32 nx = pos[0] + vx;
    f32 ny = pos[1] + vy;
    f32 nz = pos[2] + vz;
    f32 dx = nx - *(f32*)(p + 0x28C);
    f32 dy = ny - *(f32*)(p + 0x290);
    f32 dz = nz - *(f32*)(p + 0x294);
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (len2 > rad * rad) {
        f32 ux, uy, uz;
        if (len2 == lbl_805FE280) {
            ux = lbl_805FE280;
            uy = lbl_805FE280;
            uz = lbl_805FE280;
        } else {
            f32 inv = RSqrtRefined(len2);
            ux = dx * inv;
            uy = dy * inv;
            uz = dz * inv;
        }
        f32 rr = *(f32*)(p + 0x26C);
        nx = *(f32*)(p + 0x28C) + ux * rr;
        ny = *(f32*)(p + 0x290) + uy * rr;
        nz = *(f32*)(p + 0x294) + uz * rr;
        f32 hz = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
        f32 hy = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
        f32 hx = lbl_805FE28C + lbl_805FE290 * (lbl_805FE288 * (f32)RandomU32());
        *(f32*)(p + 0x284) = hy;
        *(f32*)(p + 0x288) = hz;
        *(f32*)(p + 0x280) = hx;
        f32 hl2 = (hz * hz) + ((hx * hx) + (hy * hy));
        f32 ox, oy, oz;
        if (hl2 == lbl_805FE280) {
            ox = lbl_805FE280;
            oy = lbl_805FE280;
            oz = lbl_805FE280;
        } else {
            f32 inv = RSqrtRefined(hl2);
            ox = hx * inv;
            oy = hy * inv;
            oz = hz * inv;
        }
        *(f32*)(p + 0x280) = ox;
        *(f32*)(p + 0x284) = oy;
        *(f32*)(p + 0x288) = oz;
    }
    f32* dst = *(f32**)(p + 4);
    dst[0] = nx;
    dst[1] = ny;
    dst[2] = nz;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x10000000;
    fn_801B7020(p);
}

// 0x800BD8E8
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* MysticBrewPowerUp_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800BD948
// Stores the state id at +0x268, clears the flag at +0x270, and sets it to 1 when
// the state's entry in the lbl_80346D40 table equals 2.
void MysticBrewPowerUp_SetKind(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x268) = arg1;
    *(s32*)(arg0 + 0x270) = 0;
    if (*(s32*)(lbl_80346D40 + arg1 * 4) != 2) return;
    *(s32*)(arg0 + 0x270) = 1;
}
}

// 0x800BD978
extern "C" void MysticBrewPowerUp_Reset(u8* a3) {
    *(s32*)(a3 + 0x268) = -1;
}

extern "C" {
// 0x800BD984
// Launches the orb at pos with radius, flags it active (+0x264); in mode 1 (+0x270) it also picks
// a random heading (+0x274..0x27C), a velocity toward pos (+0x280..0x288) and the leash centre
// (+0x28C/+0x290). Then sends the launch event and runs the follow-up.
void MysticBrewPowerUp_Launch(u8* p, f32* pos, f32 radius) {
    f32* dst = *(f32**)(p + 4);
    dst[0] = pos[0];
    dst[1] = pos[1];
    dst[2] = pos[2];
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(p + 4) + 0x20) |= 0x10000000;
    *(u8*)(p + 0x264) = 1;
    *(f32*)(p + 0x26C) = radius;
    if (*(s32*)(p + 0x270) == 1) {
        s32 idx = Experiment_GetGrade(p);
        f32 hz = lbl_805FE2D0 + lbl_805FE2D4 * (lbl_805FE2CC * (f32)RandomU32());
        f32 hy = lbl_805FE2D0 + lbl_805FE2D4 * (lbl_805FE2CC * (f32)RandomU32());
        *(f32*)(p + 0x278) = hy;
        *(f32*)(p + 0x27C) = hz;
        f32 hx = lbl_805FE2D0 + lbl_805FE2D4 * (lbl_805FE2CC * (f32)RandomU32());
        *(f32*)(p + 0x274) = hx;
        f32 hl2 = (hz * hz) + ((hx * hx) + (hy * hy));
        f32 ox, oy, oz;
        if (hl2 == lbl_805FE2C8) {
            ox = lbl_805FE2C8;
            oy = lbl_805FE2C8;
            oz = lbl_805FE2C8;
        } else {
            f32 inv = RSqrtRefined(hl2);
            ox = hx * inv;
            oy = hy * inv;
            oz = hz * inv;
        }
        *(f32*)(p + 0x274) = ox;
        *(f32*)(p + 0x278) = oy;
        *(f32*)(p + 0x27C) = oz;
        *(f32*)(p + 0x280) = pos[0];
        *(f32*)(p + 0x284) = pos[1];
        *(f32*)(p + 0x288) = pos[2];
        *(f32*)(p + 0x28C) = lbl_80346F30[idx];
        *(f32*)(p + 0x290) = lbl_80346F20[idx];
    }
    EventSend(gEventMgr, p, NULL, kEvtOrbLaunched, 0, 0, 1, 0);
    fn_801B6F34(p);
}

// 0x800BDC14
// Counts the timer at +0x26C down by dt while the active flag at +0x264 is set; when it reaches
// zero or below, sends event 0x2B5DB1E2 to the event manager.
void MysticBrewPowerUp_UpdateTimer(u8* arg0, f32 dt) {
    if (*(u8*)(arg0 + 0x264) == 0) {
        return;
    }
    f32 v = *(f32*)(arg0 + 0x26c) - dt;
    *(f32*)(arg0 + 0x26c) = v;
    if (!(v <= lbl_805FE2C8)) {
        return;
    }
    EventSend(gEventMgr, arg0, NULL, 0x2B5DB1E2u, 0, 0, 1, 0);
}

// 0x800BDC68
// Drifting point: advances the object's position by dir*speed*dt; if it ends up farther than
// the allowed radius from its anchor (+0x280), it is clamped onto the sphere and a new random
// unit direction is picked. Then writes the position into the scene node and flags it dirty.
void MysticBrewPowerUp_UpdateDrift(u8* arg0, f32 dt) {
    if (*(u8*)(arg0 + 0x264) != 0 && *(s32*)(arg0 + 0x270) == 1) {
        f32 step = dt * *(f32*)(arg0 + 0x28C);
        u8* node = *(u8**)(arg0 + 0x4);
        f32 px = *(f32*)(node + 0x0) + *(f32*)(arg0 + 0x274) * step;
        f32 py = *(f32*)(node + 0x4) + *(f32*)(arg0 + 0x278) * step;
        f32 pz = *(f32*)(node + 0x8) + *(f32*)(arg0 + 0x27C) * step;
        Vec3 d;
        d.x = px - *(f32*)(arg0 + 0x280);
        d.y = py - *(f32*)(arg0 + 0x284);
        d.z = pz - *(f32*)(arg0 + 0x288);
        f32 radius = *(f32*)(arg0 + 0x290);
        if (d.z * d.z + (d.x * d.x + d.y * d.y) > radius * radius) {
            Vec3 n = Vec3Normalized(d);
            f32 r = *(f32*)(arg0 + 0x290);
            px = *(f32*)(arg0 + 0x280) + n.x * r;
            py = *(f32*)(arg0 + 0x284) + n.y * r;
            pz = *(f32*)(arg0 + 0x288) + n.z * r;
            // New random direction, stored normalised (x from the 3rd draw, y 2nd, z 1st).
            f32 rz = RandSigned();
            f32 ry = RandSigned();
            f32 rx = RandSigned();
            *(f32*)(arg0 + 0x278) = ry;
            *(f32*)(arg0 + 0x27C) = rz;
            *(f32*)(arg0 + 0x274) = rx;
            Vec3 dir;
            dir.x = rx;
            dir.y = ry;
            dir.z = rz;
            Vec3 nd = Vec3Normalized(dir);
            *(f32*)(arg0 + 0x274) = nd.x;
            *(f32*)(arg0 + 0x278) = nd.y;
            *(f32*)(arg0 + 0x27C) = nd.z;
        }
        node = *(u8**)(arg0 + 0x4);
        *(f32*)(node + 0x0) = px;
        *(f32*)(node + 0x4) = py;
        *(f32*)(node + 0x8) = pz;
        node = *(u8**)(arg0 + 0x4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(arg0 + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(arg0 + 0x4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(arg0 + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    fn_801B6F34(arg0);
}
}

// 0x800BE094
s32 MysticBrewPowerUp_IsShieldTypePowerUp(void* a3) {
    if (a3 == 0) return 0;
    if (*(u32*)((u8*)a3 + 0x268) > 2u) return 0;
    return 1;
}

extern "C" {
// 0x800BE344
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* MysticBrewProjectile_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800BE3A8
// Launches projectile arg0 from point arg1 toward arg2: stores speed fields (+0x288 = farg1,
// +0x28C = arg3, +0x290 = 3), flattens y (both points' y set to 0), sets the velocity (+0x264) to
// the normalised direction * farg0 and the orientation to a look-at of that velocity, marks the
// object dirty, sends event arg3 to it and calls fn_801B6F34.
s32 MysticBrewProjectile_Launch(u8* arg0, f32* arg1, f32* arg2, s32 arg3, f32 farg0, f32 farg1) {
    f32 x1 = arg1[0];
    f32 dx = arg2[0] - x1;
    arg1[1] = 0.0f;
    u8* obj = *(u8**)(arg0 + 4);
    *(f32*)(arg0 + 0x288) = farg1;
    f32 y1 = arg1[1];
    f32 z1 = arg1[2];
    *(s32*)(arg0 + 0x290) = 3;
    f32 dz = arg2[2] - z1;
    *(s32*)(arg0 + 0x28C) = arg3;
    *(f32*)(obj + 0x0) = x1;
    *(f32*)(obj + 0x4) = y1;
    *(f32*)(obj + 0x8) = z1;
    f32 dy = 0.0f - y1;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    arg2[1] = 0.0f;
    f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    f32 n[3];
    if (len2 == 0.0f) {
        n[0] = 0.0f;
        n[1] = 0.0f;
        n[2] = 0.0f;
    } else {
        f32 inv = (f32)(1.0 / sqrt((double)len2));   // original: frsqrte + 2 Newton steps
        n[0] = dx * inv;
        n[1] = dy * inv;
        n[2] = dz * inv;
    }
    f32 vx = n[0] * farg0;
    f32 vy = n[1] * farg0;
    f32 vz = n[2] * farg0;
    *(f32*)(arg0 + 0x264) = vx;
    *(f32*)(arg0 + 0x268) = vy;
    *(f32*)(arg0 + 0x26C) = vz;
    f32 quat[4], up[3] = {0.0f, 1.0f, 0.0f};
    fn_801458B0(quat, (f32*)(arg0 + 0x264), up);
    u8* p = *(u8**)(arg0 + 4);
    *(f32*)(p + 0xC) = quat[0];
    *(f32*)(p + 0x10) = quat[1];
    *(f32*)(p + 0x14) = quat[2];
    *(f32*)(p + 0x18) = quat[3];
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    EventSend(gEventMgr, arg0, NULL, (u32)arg3, 0, 0, 1, 0);
    fn_801B6F34(arg0); return 0;  // r3 is left over from the callee
}

// 0x800BE5EC
// Sets mode 5, stores from/to at +0x270/+0x27C and a table value at +0x288, places the
// transform at from, aims the orientation along to - from (scaled by 18, kept at +0x264),
// sends event 0x221E3DE2 to itself, and rotates the position trail of the linked object (twice).
void MysticBrewProjectile_LaunchAimed(u8* arg0, f32* from, f32* to) {
    *(s32*)(arg0 + 0x290) = 5;
    f32 tbl = lbl_80346E30[Experiment_GetGrade(arg0)];
    *(f32*)(arg0 + 0x270) = from[0];
    u8* xf = *(u8**)(arg0 + 0x4);
    *(f32*)(arg0 + 0x274) = from[1];
    *(f32*)(arg0 + 0x278) = from[2];
    *(f32*)(arg0 + 0x27C) = to[0];
    *(f32*)(arg0 + 0x288) = tbl;
    *(f32*)(arg0 + 0x280) = to[1];
    *(f32*)(arg0 + 0x284) = to[2];
    Vec3 d;
    d.x = to[0] - from[0];
    d.y = to[1] - from[1];
    *(f32*)(xf + 0x0) = from[0];
    d.z = to[2] - from[2];
    *(f32*)(xf + 0x4) = from[1];
    *(f32*)(xf + 0x8) = from[2];
    XformTouch(*(u8**)(arg0 + 0x4));
    Vec3 n = Vec3Normalized(d);
    f32 sx = n.x * lbl_805FE324;
    f32 sy = n.y * lbl_805FE324;
    f32 sz = n.z * lbl_805FE324;
    *(f32*)(arg0 + 0x264) = sx;
    *(f32*)(arg0 + 0x268) = sy;
    *(f32*)(arg0 + 0x26C) = sz;
    f32 q[4];
    q[0] = lbl_805FE308;
    q[1] = lbl_805FE308;
    q[2] = lbl_805FE308;
    q[3] = lbl_805FE320;
    f32 up[3];
    up[0] = lbl_805FE308;
    up[1] = lbl_805FE320;
    up[2] = lbl_805FE308;
    fn_801458B0(q, (f32*)(arg0 + 0x264), up);
    u8* xf2 = *(u8**)(arg0 + 0x4);
    *(f32*)(xf2 + 0xC) = q[0];
    *(f32*)(xf2 + 0x10) = q[1];
    *(f32*)(xf2 + 0x14) = q[2];
    *(f32*)(xf2 + 0x18) = q[3];
    XformTouch(*(u8**)(arg0 + 0x4));
    EventSend(gEventMgr, arg0, NULL, 0x221E3DE2u, 0, 0, 1, 0);
    fn_801B6F34(arg0);
    RotateTrail(arg0);
    RotateTrail(arg0);
}

// 0x800BF044
// Returns 1 when the target at +0x4 is within the range for the current +0x290 type: type 4 =
// sphere (squared distance to arg1 >= 255), type 5 = box (point beyond the +0x270..+0x284 range).
s32 MysticBrewProjectile_IsOutOfRange(u8* arg0, f32* arg1) {
    s32 type = *(s32*)(arg0 + 0x290);
    if (type == 4) {
        u8* p = *(u8**)(arg0 + 0x4);
        f32 dx = *(f32*)(p + 0x0) - arg1[0];
        f32 dy = *(f32*)(p + 0x4) - arg1[1];
        f32 dz = *(f32*)(p + 0x8) - arg1[2];
        f32 d2 = (dx * dx + dy * dy) + dz * dz;
        if (d2 >= lbl_805FE32C) return 1;
        return 0;
    }
    if (type == 5) {
        u8* p = *(u8**)(arg0 + 0x4);
        f32 lo0 = *(f32*)(arg0 + 0x270);
        f32 lo1 = *(f32*)(arg0 + 0x274);
        f32 lo2 = *(f32*)(arg0 + 0x278);
        f32 rx = *(f32*)(arg0 + 0x27C) - lo0;
        f32 ry = *(f32*)(arg0 + 0x280) - lo1;
        f32 rz = *(f32*)(arg0 + 0x284) - lo2;
        f32 px = *(f32*)(p + 0x0) - lo0;
        f32 py = *(f32*)(p + 0x4) - lo1;
        f32 pz = *(f32*)(p + 0x8) - lo2;
        f32 pos2 = (px * px + py * py) + pz * pz;
        f32 rng2 = (rx * rx + ry * ry) + rz * rz;
        if (pos2 > rng2) return 1;
        return 0;
    }
    return 0;
}

// 0x800BF370
// Spawns a projectile object: copies the owner's aim quat rotated about +Y by farg0, copies
// owner fields, sets its direction (owner vec at +0x264 length * aim axis) and position
// (arg1 + axis * farg1), then sends the spawn event. Returns 1 if spawned, 0 if no slot.
s32 MysticBrewProjectile_SpawnChild(u8* arg0, f32* arg1, f32 farg0, f32 farg1) {
    u8* mgr = fn_8006FBDC();
    u8* obj = MysticBrew_FindFreeProjectile(mgr);
    if (obj == NULL) return 0;

    f32 q[4];
    u8* ownerXf = *(u8**)(arg0 + 0x4);
    q[0] = *(f32*)(ownerXf + 0xC);
    q[1] = *(f32*)(ownerXf + 0x10);
    q[2] = *(f32*)(ownerXf + 0x14);
    q[3] = *(f32*)(ownerXf + 0x18);
    Vec3 up = { 0.0f, 1.0f, 0.0f };
    fn_80146180(q, &up, farg0);

    u8* xf = *(u8**)(obj + 0x4);
    *(f32*)(xf + 0xC) = q[0];
    *(f32*)(xf + 0x10) = q[1];
    *(f32*)(xf + 0x14) = q[2];
    *(f32*)(xf + 0x18) = q[3];
    MarkXformDirty(*(u8**)(obj + 0x4));

    *(s32*)(obj + 0x290) = *(s32*)(arg0 + 0x290);
    *(f32*)(obj + 0x288) = *(f32*)(arg0 + 0x288);

    Vec3 axis = QuatGetAxisY((const Quat*)q);

    f32 vx = *(f32*)(arg0 + 0x264);
    f32 vy = *(f32*)(arg0 + 0x268);
    f32 vz = *(f32*)(arg0 + 0x26C);
    f32 lenSq = vz * vz + (vx * vx + vy * vy);
    f32 len = 0.0f;
    if (lenSq > 0.0f) len = sqrtf(lenSq);

    *(f32*)(obj + 0x264) = axis.x * len;
    *(f32*)(obj + 0x268) = axis.y * len;
    *(f32*)(obj + 0x26C) = axis.z * len;

    f32 ox = arg1[0] + axis.x * farg1;
    f32 oy = arg1[1] + axis.y * farg1;
    f32 oz = arg1[2] + axis.z * farg1;
    xf = *(u8**)(obj + 0x4);
    *(f32*)(xf + 0x0) = ox;
    *(f32*)(xf + 0x4) = oy;
    *(f32*)(xf + 0x8) = oz;
    MarkXformDirty(*(u8**)(obj + 0x4));

    EventSend(gEventMgr, obj, NULL, 0x96C877C4u, 0, 0, 1, 0);
    fn_801B6F34(obj);
    return 1;
}
}

#include "game/fp_convert.h"
#include "revolution.h"

extern "C" {
void* ScreenSetFindWidget(void* set, u32 hash);                     // 0x80198E34

void* ScreenSetsCurrent(void* sets);                                // 0x8018D1E4

void* UIWidgetFindChild(void* widget, u32 hash);

void* Lab_GetHudConfig(void);                                            // 0x800701A4 (jump table; per-lab-state HUD config or NULL)

extern "C++" void* gScreenSets;         // 0x805FB654

typedef void (*WFn)(void* self, s32 a);

u8*    ExperimentBase_Construct(u8* self, s32 type);                // 0x8006FA74 (base ctor, returns self)

void   fn_80075264(u8* p, s32 v);                      // 0x80075264

void   MysticBrew_SetupZone(u8* p);                             // 0x800B9D94

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                      // 0x801F61AC
}

extern f32 lbl_805FE348;

extern f32 lbl_805FE34C;

// 0x800C0B54 (C++ linkage in small_800C.cpp)
void fn_800C0B54(u8* p);

extern "C" {
void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);

u8* fn_800C0BA4(void*, s32);

u8*   PhysicsBody_FindShapeByKey(u8* p, u32 key);                              // 0x801B161C

u8*   ChildNodes_FindByHash(u8* p, u32 key);                              // 0x801B1724
}

extern f32 lbl_805FE33C;                // float constant (lower clamp)

extern f32 lbl_805FE340;                // float constant (upper clamp)

extern "C" {
void*  ExperimentHud_FindWidget(void);                                  // 0x80070F4C

void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);
}

extern f32 lbl_805FE258;

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)
}

extern u8  gEntityMysticBrewGhostVtable[];          // 0x8035E910 (vtable)

extern u8  gEntityMysticBrewPowerUpVtable[];          // 0x8035EA08 (vtable)

extern u8  gEntityMysticBrewProjectileVtable[];          // 0x8035EB08 (vtable)

extern "C" {
void  EulerToQuat(Quat* out, const Vec3* euler);                  

f64   fn_8033F1F4(f64 x);                                           // 0x8033F1F4 (MSL acos)

extern f32 lbl_805FE378;  // 0x805FE378 (-1.0)

extern f32 lbl_805FE37C;  // 0x805FE37C (2/pi)

void  Quat_GetMatrixAxis(f32* out, u8* quat);                              // 0x801455E0
}

extern f32 lbl_805FE350;            // 0x805FE350 (vertical drop)

extern f32 lbl_805FE354;            // 0x805FE354 (scale)

extern "C" {
void   ScalarSet(f32* out, f32 v);                                // 0x80053250

void   Vec3Assign(Vec3* out, const Vec3* v);                      // 0x80053354

void   Vec3Copy(Vec3* out, const Vec3* v);                        // 0x80052640

void   Vec3MulScalar(Vec3* out, const Vec3* v, const f32* s);     // 0x80053224

void   Vec3Negate(Vec3* out, const Vec3* v);                      // 0x80053324

void   Vec3NormalizeTo(Vec3* out, const Vec3* v);                 // 0x80055D9C

void   Vec3SetY(Vec3* v, f32 y);

void   Vec3SetZero(Vec3* out);                                    // 0x800531A8

void   Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);          // 0x80053370

void   Vec3Add(Vec3* out, const Vec3* a, const Vec3* b);      // 0x80054484 (a + b)

f32    Vec3AngleBetween(const Vec3* a, const Vec3* b);                 // 0x8005B4A4 (dot)

f32    Vec3LengthSafe(Vec3* v);                                      // 0x8007DD7C

void   Vec3SetUnitY(Vec3* out);                                    // 0x800C09C0

s32    SegmentTouchesTaperedCapsule(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32 farg0, f32 farg1, f32 farg2);  // 0x800C10D0

void   Vec3Cross(Vec3* out, const Vec3* a, const Vec3* b);      // 0x800C11A4 (cross product)

f32    SinQuarterTurns(f32 x);                                        // 0x800C11F0

f32    fn_800C121C(u8* a3, u8* a4);                               // 0x800C121C

s32    MovingSpheresHitTime(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32* arg4, f32 farg0, f32 farg1);  // 0x800C124C
}

extern u8  lbl_805FE338[];

extern "C" {
void MysticBrewZones_Init(u8* arg0);  // 0x800BF97C

// Looks up the HUD screen widget with the given name hash if the current lab state's HUD
// config has `flag` set; NULL otherwise.
static u8* HudScreen(u32 flag, u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return NULL;
    u8* cfg = (u8*)Lab_GetHudConfig();
    if (cfg == NULL) return NULL;
    if (*(u32*)(cfg + 0x10) & flag) return (u8*)ScreenSetFindWidget(set, hash);
    return NULL;
}

// Widget vtable (pointer at +0x138): slot +0x2C show, +0x30 hide, both (widget, mode).
static inline void WidgetShow(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x2C))(w, a); }

static inline void WidgetHide(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x30))(w, a); }
}

// Appends v to the 8-byte-stride slot list at ent+base (count stored at ent+cntOff, max 8).
static inline void PushSlot(u8* ent, u32 base, u32 cntOff, u8* v) {
    s32 n = *(s32*)(ent + cntOff);
    if (n < 8) {
        *(u8**)(ent + base + n * 8) = v;
        *(s32*)(ent + cntOff) = *(s32*)(ent + cntOff) + 1;
    }
}

extern "C" {
// Shared helper for the two spin-offset functions: scrambles a random offset of the
// base vector and rotates a fixed axis by it. lo and span are in degrees (scaled by 1/90).
static void SpinOffset(f32* out, const f32* base, f32 lo, f32 span) {
    f32 mag = 0.011111111f * (lo + (span * (2.3283064e-10f * (f32)RandomU32())));
    f32 scale = 7.5f + (1.0f * (2.3283064e-10f * (f32)RandomU32()));
    Quat q;
    f32 a[3] = {0.0f, 0.0f, 1.0f};
    f32 b[3] = {0.0f, 1.0f, 0.0f};
    fn_801458B0((f32*)&q, a, b);
    Vec3 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    fn_80146180(&q, &up, (RandomU32() & 1) ? mag : -mag);
    Vec3 ay = QuatGetAxisY(&q);
    out[0] = base[0] + ay.x * scale;
    out[1] = base[1] + ay.y * scale;
    out[2] = base[2] + ay.z * scale;
}
}

extern "C" {
// 0x800716D0
// arg1 == 1 shows widget 0xFBB7DDF8 and hides 0xAEE238D4, otherwise the reverse; then hides
// 0xF0414F47 and 0xA514AA6B.
void MysticBrew_ShowModeWidget(u8* arg0, u32 arg1) {
    u8* screen = HudScreen(0x4000, 0x4AD84AA2);
    if (screen == NULL) return;
    u8* a = (u8*)UIWidgetFindChild(screen, 0xAEE238D4);
    u8* b = (u8*)UIWidgetFindChild(screen, 0xFBB7DDF8);
    if (arg1 == 1) {
        WidgetShow(b, 2);
        WidgetHide(a, 2);
    } else {
        WidgetHide(b, 2);
        WidgetShow(a, 2);
    }
    WidgetHide((u8*)UIWidgetFindChild(screen, 0xF0414F47), 2);
    WidgetHide((u8*)UIWidgetFindChild(screen, 0xA514AA6B), 2);
}

// 0x800B9AA0
// Constructor: base init (type 11), clears the state block (+0x94..+0x120, +0x124..+0x16C, +0x238,
// +0x488), vtable gMysticBrewExperimentVtable, sub-object at +0x240 and +0x3BC; difficulty-indexed tuning values
// (+0x3AC..+0x3B8) and a random counter at +0x12C within [lo, hi].
u8* MysticBrew_Construct(u8* arg0) {
    f32 pos[3];
    u8* target;
    s32 idx;
    s32 lo;
    s32 i;
    ExperimentBase_Construct(arg0, 0xB);
    *(void**)(arg0 + 0x4) = gMysticBrewExperimentVtable;
    *(f32*)(arg0 + 0x90) = 0.0f;
    MysticBrewZones_Init(arg0 + 0x240);
    ScreenspacePositionDetector_Construct(arg0 + 0x3BC, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x488) = 0;
    for (i = 0x94; i <= 0x120; i += 4) *(s32*)(arg0 + i) = 0;
    for (i = 0x150; i <= 0x16C; i += 4) *(s32*)(arg0 + i) = 0;
    for (i = 0x130; i <= 0x14C; i += 4) *(s32*)(arg0 + i) = 0;
    *(s32*)(arg0 + 0x238) = 0;
    *(s32*)(arg0 + 0x23C) = 0;
    MysticBrew_SetupZone(arg0);
    target = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
    pos[0] = *(f32*)(target + 0x0);
    pos[1] = *(f32*)(target + 0x4);
    pos[2] = *(f32*)(target + 0x8);
    MysticBrewZones_SetPosition(arg0 + 0x240, pos);
    MysticBrewZones_IsReady(arg0 + 0x240);
    *(f32*)(arg0 + 0x90) = 70.0f;
    idx = Experiment_GetGrade(NULL);
    lo = lbl_80346EA0[idx];
    *(f32*)(arg0 + 0x3AC) = lbl_80346EC0[idx];
    *(f32*)(arg0 + 0x3B0) = lbl_80346ED0[idx];
    *(f32*)(arg0 + 0x3B4) = lbl_80346EE0[idx];
    *(f32*)(arg0 + 0x3B8) = lbl_80346F00[idx];
    *(s32*)(arg0 + 0x124) = 0;
    *(s32*)(arg0 + 0x128) = 0;
    *(s32*)(arg0 + 0x12C) = lo;
    *(s32*)(arg0 + 0x12C) = *(s32*)(arg0 + 0x12C) + RandomU32() % (u32)(lbl_80346EB0[idx] - lo + 1);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x3BC);
    fn_80075264(arg0, 0x376);
    *(s32*)(arg0 + 0x8) = 0x83D;
    *(s32*)(arg0 + 0xC) = 0x83E;
    *(u32*)(arg0 + 0x30) = 0x45965FC6u;
    *(u32*)(arg0 + 0x34) = 0xDC9F0E7Cu;
    return arg0;
}

// 0x800BA988
// Per-frame widget update: looks up the child widget at +0x478 once, updates the enable flag
// from +0x488, and writes the flag (1.0 or 0.0) into the widget's +0x8C slot, then calls its slot-0x2C update.
void MysticBrew_OnGameplayEnter(u8* arg0) {
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;
    void* root = ExperimentHud_FindWidget();
    if (root != NULL) {
        *(void**)(arg0 + 0x478) = UIWidgetFindChild(root, 0x13902A64u);
    }
    ExperimentHudSetTwoDigitCounter(arg0, *(s32*)(arg0 + 0x488));
    MysticBrew_ShowModeWidget(arg0, *(s32*)(arg0 + 0x488) > 0);
    u8* w = *(u8**)(arg0 + 0x478);
    if (w != NULL) {
        sp8 = *(f32*)(w + 0x80);
        spC = *(f32*)(w + 0x84);
        sp10 = *(f32*)(w + 0x88);
        sp14 = (*(s32*)(arg0 + 0x488) > 0) ? lbl_805FE238 : lbl_805FE230;
        *(f32*)(w + 0x80) = sp8;
        *(f32*)(w + 0x84) = spC;
        *(f32*)(w + 0x88) = sp10;
        *(f32*)(w + 0x8C) = sp14;
        u8* o = *(u8**)(arg0 + 0x478);
        (*(void (**)(u8*, s32, f32, f32, f32))(*(u8**)(o + 0x138) + 0x2C))(o, 0x38, sp10, spC, sp8);
    }
}

// 0x800BB420
// Sends two events to the event manager, then sets the position at +0x240 from the
// vector at *(+0x238)+4 offset by two constants, and clears +0x8C to lbl_805FE230.
void MysticBrew_BeginSuccess(u8* arg0) {
    f32 pos[3];
    u8* src;

    EventSendTo(gEventMgr, 0x83B4950AU, NULL, 0x9B51AA64U, 0, 0);
    EventSendTo(gEventMgr, 0x2A75F102U, NULL, 0x9B51AA64U, 0, 0);
    src = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
    pos[0] = *(f32*)(src + 0x0) + lbl_805FE230;
    pos[1] = *(f32*)(src + 0x4) + lbl_805FE230;
    pos[2] = *(f32*)(src + 0x8) + lbl_805FE238;
    MysticBrewZones_AimAt(arg0 + 0x240, pos);
    *(f32*)(arg0 + 0x8C) = lbl_805FE230;
}

// 0x800BB520
// Same body as MysticBrew_BeginSuccess (duplicate of the same routine at a second address).
void MysticBrew_BeginFailure(u8* arg0) {
    f32 pos[3];
    u8* src;

    EventSendTo(gEventMgr, 0x83B4950AU, NULL, 0x9B51AA64U, 0, 0);
    EventSendTo(gEventMgr, 0x2A75F102U, NULL, 0x9B51AA64U, 0, 0);
    src = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
    pos[0] = *(f32*)(src + 0x0) + lbl_805FE230;
    pos[1] = *(f32*)(src + 0x4) + lbl_805FE230;
    pos[2] = *(f32*)(src + 0x8) + lbl_805FE238;
    MysticBrewZones_AimAt(arg0 + 0x240, pos);
    *(f32*)(arg0 + 0x8C) = lbl_805FE230;
}

// 0x800BB5E8
// Adds dt to the timer at +0x8c; when it reaches lbl_805FE258, signals the game flow.
void MysticBrew_UpdateFailure(u8* p, f32 dt) {
    f32 v = *(f32*)(p + 0x8c) + dt;
    *(f32*)(p + 0x8c) = v;
    if (v >= lbl_805FE258) GameFlowSignal((s32)0x88C6E941u, 0, 0);
}
}

// 0x800BB638
extern "C" f32 MysticBrew_GetScore(u8* a3) {
    u8* sub = *(u8**)(a3 + 0x238);
    if (sub == 0) return lbl_805FE230;
    return MysticBrewVortex_GetMeter(sub);
}

extern "C" {
// 0x800BC99C
// Ctor: base ctor, then vtable and two zeroed slots.
void* MysticBrewGhost_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(s32*)(p + 0x29C) = 0;
    *(u8**)(p + 0x0) = gEntityMysticBrewGhostVtable;
    *(s32*)(p + 0x2A0) = 0;
    return arg0;
}

// 0x800BD894
// Ctor: base ctor, then vtable, flag byte 0 at +0x264, index -1 at +0x268, 0.0 at +0x26C.
void* MysticBrewPowerUp_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gEntityMysticBrewPowerUpVtable;
    *(u8*)(p + 0x264) = 0;
    *(s32*)(p + 0x268) = -1;
    *(f32*)(p + 0x26C) = 0.0f;
    return arg0;
}

// 0x800BE148
// Same as MysticBrew_RandomGhostOffset with a 45 + 90*rand degree spin.
void MysticBrew_RandomPowerUpOffset(f32* arg0, u8* arg1) {
    SpinOffset(arg0, (const f32*)arg1, 45.0f, 90.0f);
}

// 0x800BE308
// Ctor: base ctor, then vtable.
void* MysticBrewProjectile_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gEntityMysticBrewProjectileVtable;
    return arg0;
}
}

// The next two write one constant into both float fields at +0x264 and +0x268.
// 0x800BF700
extern "C" void MysticBrewVortex_ResetMeter(u8* a3) {
    f32 v = *(f32*)lbl_805FE338;
    *(f32*)(a3 + 0x264) = v;
    *(f32*)(a3 + 0x268) = v;
}

extern "C" {
// 0x800BF710
// Adds delta to the value at +0x264, clamps it to [lbl_805FE33C, lbl_805FE340], and fires
// the two change events (below the lower bound, and above the stored maximum at +0x268).
void MysticBrewVortex_AddMeter(u8* p, f32 delta) {
    if (delta < lbl_805FE33C) {
        EventSend(gEventMgr, p, NULL, 0x80E3B472u, 0, 0, 1, 0);
        *(f32*)(p + 0x268) = *(f32*)(p + 0x264);
    }
    f32 v = delta + *(f32*)(p + 0x264);
    f32 clamped;
    if (v < lbl_805FE33C) {
        clamped = lbl_805FE33C;
    } else if (v > lbl_805FE340) {
        clamped = lbl_805FE340;
    } else {
        clamped = v;
    }
    *(f32*)(p + 0x264) = clamped;
    if (clamped > *(f32*)(p + 0x268)) {
        EventSend(gEventMgr, p, NULL, 0xAE21DFE0u, 0, 0, 1, 0);
    }
}
}

// 0x800BF870
extern "C" f32 MysticBrewVortex_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0x264);
}

extern "C" {
// 0x800BF878
// Sets the value at +0x264, clamped to 0..100; sends the low-value event when it drops below
// zero and the high-value event when it rises above the stored maximum at +0x268.
void MysticBrewVortex_SetMeter(u8* arg0, f32 farg0) {
    if (farg0 < lbl_805FE33C) {
        EventSend(gEventMgr, arg0, NULL, 0x80E3B472U, 0, 0, 1, 0);
        *(f32*)(arg0 + 0x268) = *(f32*)(arg0 + 0x264);
    }
    f32 t = farg0 + *(f32*)(arg0 + 0x264);
    f32 v = t;
    if (t < lbl_805FE33C) {
        v = lbl_805FE33C;
    } else if (t > lbl_805FE340) {
        v = lbl_805FE340;
    }
    *(f32*)(arg0 + 0x264) = v;
    if (v > *(f32*)(arg0 + 0x268)) {
        EventSend(gEventMgr, arg0, NULL, 0xAE21DFE0U, 0, 0, 1, 0);
    }
}

// 0x800BF97C
// Initialises a block: sets the -1 state, runs the array setup with the two callbacks and zeroes the float fields.
void MysticBrewZones_Init(u8* arg0) {
    *(s32*)(arg0 + 0x0) = -1;
    __construct_array(arg0 + 0x14, (void (*)(void))fn_800C0B54, (void (*)(void*, s32))((void (*)(void))fn_800C0BA4), 0x48, 4);
    *(f32*)(arg0 + 0x134) = lbl_805FE348;
    *(f32*)(arg0 + 0x138) = lbl_805FE348;
    *(f32*)(arg0 + 0x13C) = lbl_805FE348;
    *(f32*)(arg0 + 0x140) = lbl_805FE348;
    *(f32*)(arg0 + 0x144) = lbl_805FE348;
    *(f32*)(arg0 + 0x148) = lbl_805FE348;
    *(f32*)(arg0 + 0x14C) = lbl_805FE348;
    *(f32*)(arg0 + 0x150) = lbl_805FE348;
    *(f32*)(arg0 + 0x154) = lbl_805FE348;
    *(f32*)(arg0 + 0x158) = lbl_805FE348;
    *(f32*)(arg0 + 0x15C) = lbl_805FE348;
    *(f32*)(arg0 + 0x160) = lbl_805FE348;
    *(f32*)(arg0 + 0x164) = lbl_805FE34C;
    *(f32*)(arg0 + 0x168) = lbl_805FE348;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
}

// 0x800BFA58
// Deleting destructor: destroys the 4-element array at +0x14 (0x48-byte elements), frees if del > 0.
u8* MysticBrewZones_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        __destroy_arr(arg0 + 0x14, (void (*)(void*, s32))fn_800C0BA4, 0x48u, 4u);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800BFAC0
// Sets the position from arg1 and, if an owner object is attached, copies its offset and sets four state flags on it.
void MysticBrewZones_SetPosition(u8* arg0, f32* arg1) {
    u8* owner;
    u8* obj;
    *(s32*)(arg0 + 0x0) = 0;
    *(f32*)(arg0 + 0x134) = arg1[0];
    *(f32*)(arg0 + 0x138) = arg1[1];
    *(f32*)(arg0 + 0x13C) = arg1[2];
    *(f32*)(arg0 + 0x140) = lbl_805FE348;
    *(f32*)(arg0 + 0x144) = lbl_805FE348;
    *(f32*)(arg0 + 0x148) = lbl_805FE348;
    *(f32*)(arg0 + 0x14C) = lbl_805FE348;
    *(f32*)(arg0 + 0x150) = lbl_805FE348;
    *(f32*)(arg0 + 0x154) = lbl_805FE348;
    *(f32*)(arg0 + 0x158) = lbl_805FE348;
    *(f32*)(arg0 + 0x15C) = lbl_805FE348;
    *(f32*)(arg0 + 0x160) = lbl_805FE348;
    *(f32*)(arg0 + 0x164) = lbl_805FE34C;
    *(f32*)(arg0 + 0x168) = lbl_805FE348;
    owner = *(u8**)(arg0 + 0x4);
    if (owner != NULL) {
        obj = *(u8**)(owner + 0x4);
        *(f32*)(obj + 0x0) = *(f32*)(owner + 0xC8);
        *(f32*)(obj + 0x4) = *(f32*)(owner + 0xCC);
        *(f32*)(obj + 0x8) = *(f32*)(owner + 0xD0);
        obj = *(u8**)(owner + 0x4);
        *(s32*)(obj + 0x20) |= 0x8000;
        obj = *(u8**)(owner + 0x4);
        *(s32*)(obj + 0x20) |= 0x10000000;
        obj = *(u8**)(owner + 0x4);
        *(s32*)(obj + 0x20) |= 0x4000;
        obj = *(u8**)(owner + 0x4);
        *(s32*)(obj + 0x20) |= 0x10000000;
    }
}

// 0x800BFBB0
// Registers obj in slot idx of the list (obj pointers at +4+idx*4): places its body 100 units
// below it, clears the entry's slot lists (0x48 bytes per entry) and refills them with the
// child nodes looked up by hash under obj+0x8C (which hashes depend on idx 0..3).
void MysticBrewZones_SetupZone(u8* list, u8* obj, s32 idx) {
    *(u8**)(list + idx * 4 + 4) = obj;
    if (obj != NULL) {
        u8* o = *(u8**)(list + idx * 4 + 4);
        f32 y = *(f32*)(o + 0xCC);
        f32 x = *(f32*)(o + 0xC8);
        f32 z = *(f32*)(o + 0xD0);
        f32 ym = y - 100.0f;
        u8* pos = *(u8**)(o + 4);
        *(f32*)(pos + 0x0) = x;
        *(f32*)(pos + 0x4) = ym;
        *(f32*)(pos + 0x8) = z;
        MarkMoved(o);
    }
    s32 off = idx * 0x48;
    u8* ent = list + off;
    *(s32*)(ent + 0x14) = 0;
    *(s32*)(ent + 0x1C) = 0;
    *(s32*)(ent + 0x24) = 0;
    *(s32*)(ent + 0x2C) = 0;
    *(s32*)(ent + 0x34) = 0;
    *(s32*)(ent + 0x3C) = 0;
    *(s32*)(ent + 0x44) = 0;
    *(s32*)(ent + 0x4C) = 0;
    *(s32*)(ent + 0x54) = 0;
    *(s32*)(ent + 0x18) = 0;
    *(s32*)(ent + 0x20) = 0;
    *(s32*)(ent + 0x28) = 0;
    *(s32*)(ent + 0x30) = 0;
    *(s32*)(ent + 0x38) = 0;
    *(s32*)(ent + 0x40) = 0;
    *(s32*)(ent + 0x48) = 0;
    *(s32*)(ent + 0x50) = 0;
    *(s32*)(ent + 0x58) = 0;
    u8* src = *(u8**)(obj + 0x8C);
    if (src == NULL) return;
    u8* node = ChildNodes_FindByHash(src, 0xF62113D5u);  // "BAse"
    if (node == NULL) node = ChildNodes_FindByHash(src, 0x4C7ED036u);
    if (node == NULL) return;
    if (idx == 1) {
        u8* a = PhysicsBody_FindShapeByKey(node, 0x8C9E3783u);
        PushSlot(ent, 0x14, 0x54, a);
        u8* b = PhysicsBody_FindShapeByKey(node, 0x15976639u);
        PushSlot(ent, 0x14, 0x54, b);
    } else if (idx == 2) {
        u8* a = PhysicsBody_FindShapeByKey(node, 0x5BC47CC3u);
        PushSlot(ent, 0x14, 0x54, a);
        u8* b = PhysicsBody_FindShapeByKey(node, 0xC2CD2D79u);
        PushSlot(ent, 0x14, 0x54, b);
        u8* c = PhysicsBody_FindShapeByKey(node, 0x325CED02u);
        PushSlot(ent, 0x18, 0x58, c);
        u8* d = PhysicsBody_FindShapeByKey(node, 0xAC3878A1u);
        PushSlot(ent, 0x18, 0x58, d);
    } else if (idx == 3) {
        u8* a = PhysicsBody_FindShapeByKey(node, 0x93A3A7D2u);
        PushSlot(ent, 0x14, 0x54, a);
        u8* b = PhysicsBody_FindShapeByKey(node, 0x0AAAF668u);
        PushSlot(ent, 0x14, 0x54, b);
    } else if (idx == 0) {
        u8* a = PhysicsBody_FindShapeByKey(node, 0xECBBA032u);
        PushSlot(ent, 0x14, 0x54, a);
        u8* b = PhysicsBody_FindShapeByKey(node, 0x75B2F188u);
        PushSlot(ent, 0x14, 0x54, b);
    }
}

// 0x800BFF64
// Counts down the timer at +0x168 by dt. When it expires and a target is selected (index at
// +0x0 into the list at +0x4), drops the target's transform to its saved position minus a
// vertical offset, snaps the first entry's transform to its saved position, clears the
// selection and sends event 0x5520DBE9. Then advances the follow position at +0x14C along the
// axis of the quaternion at +0x158.
void MysticBrewZones_Update(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x168) - dt;
    *(f32*)(arg0 + 0x168) = t;
    if (t < lbl_805FE348) {
        s32 idx = *(s32*)(arg0 + 0x0);
        if (idx != 0) {
            u8** list = (u8**)(arg0 + 0x4);
            u8* target = list[idx];
            if (target != NULL) {
                f32 sy = *(f32*)(target + 0xCC);
                f32 sx = *(f32*)(target + 0xC8);
                f32 sz = *(f32*)(target + 0xD0);
                u8* xf = *(u8**)(target + 0x4);
                *(f32*)(xf + 0x0) = sx;
                *(f32*)(xf + 0x4) = sy - lbl_805FE350;
                *(f32*)(xf + 0x8) = sz;
                XformTouch(*(u8**)(target + 0x4));
            }
            *(s32*)(arg0 + 0x0) = 0;
            u8* first = list[0];
            if (first != NULL) {
                u8* xf = *(u8**)(first + 0x4);
                *(f32*)(xf + 0x0) = *(f32*)(first + 0xC8);
                *(f32*)(xf + 0x4) = *(f32*)(first + 0xCC);
                *(f32*)(xf + 0x8) = *(f32*)(first + 0xD0);
                XformTouch(*(u8**)(first + 0x4));
            }
            EventSend(gEventMgr, list[*(s32*)(arg0 + 0x0)], NULL, 0x5520DBE9u, 0, 0, 1, 0);
        }
    }
    f32 ax = *(f32*)(arg0 + 0x14C);
    f32 ay = *(f32*)(arg0 + 0x150);
    f32 az = *(f32*)(arg0 + 0x154);
    *(f32*)(arg0 + 0x140) = ax;
    *(f32*)(arg0 + 0x144) = ay;
    *(f32*)(arg0 + 0x148) = az;
    f32 k = lbl_805FE354;
    f32 axis[3];
    Quat_GetMatrixAxis(axis, arg0 + 0x158);
    f32 mx = axis[0] * k;
    f32 my = axis[1] * k;
    f32 mz = axis[2] * k;
    *(f32*)(arg0 + 0x14C) = *(f32*)(arg0 + 0x134) + mx;
    *(f32*)(arg0 + 0x150) = *(f32*)(arg0 + 0x138) + my;
    *(f32*)(arg0 + 0x154) = *(f32*)(arg0 + 0x13C) + mz;
}

// 0x800C0660
// Aims the object's orientation (quat at +0x158) toward the target point arg1: the angle between
// +Z and (target - object position at +0x134), scaled by 2/pi, signed by which side of x it is
// on, is applied as a rotation about +Z on top of the base euler angles of the active child.
// The quat is then copied into the four child nodes and they are flagged dirty.
void MysticBrewZones_AimAt(u8* arg0, f32* arg1) {
    Vec3 d;
    d.x = arg1[0] - *(f32*)(arg0 + 0x134);
    d.y = arg1[1] - *(f32*)(arg0 + 0x138);
    d.z = arg1[2] - *(f32*)(arg0 + 0x13C);

    // |(0,0,1)| and the dot product with it (the reference axis).
    f32 dot = lbl_805FE348 * d.x + lbl_805FE348 * d.y;
    dot = lbl_805FE34C * d.z + dot;
    f32 lenA = lbl_805FE348;
    f32 lenSqA = lbl_805FE34C * lbl_805FE34C + (lbl_805FE348 * lbl_805FE348 + lbl_805FE348 * lbl_805FE348);
    if (!(lenSqA <= lbl_805FE348)) lenA = sqrtf(lenSqA);
    f32 lenD = lbl_805FE348;
    f32 lenSqD = d.z * d.z + (d.x * d.x + d.y * d.y);
    if (!(lenSqD <= lbl_805FE348)) lenD = sqrtf(lenSqD);

    f32 angle = lbl_805FE348;
    f32 lens = lenA * lenD;
    if (!(lens <= lbl_805FE348)) {
        f32 c = dot / lens;
        if (c < lbl_805FE378) c = lbl_805FE378;
        else if (c > lbl_805FE34C) c = lbl_805FE34C;
        if (c < lbl_805FE378) c = lbl_805FE378;
        else if (c > lbl_805FE34C) c = lbl_805FE34C;
        angle = lbl_805FE37C * (f32)fn_8033F1F4((f64)c);
    }
    if (arg1[0] < *(f32*)(arg0 + 0x134)) angle = -angle;

    u8* child = *(u8**)(arg0 + 4 + *(s32*)arg0 * 4);
    Vec3 euler;
    euler.x = *(f32*)(child + 0xD4) * lbl_805FE37C;
    euler.y = *(f32*)(child + 0xD8) * lbl_805FE37C;
    euler.z = *(f32*)(child + 0xDC) * lbl_805FE37C;
    EulerToQuat((Quat*)(arg0 + 0x158), &euler);

    Vec3 axis;
    axis.x = lbl_805FE348;
    axis.y = lbl_805FE348;
    axis.z = lbl_805FE34C;
    fn_80146180(arg0 + 0x158, &axis, angle);

    for (s32 i = 0; i < 4; i++) {
        u8* slot = *(u8**)(arg0 + 4 + i * 4);
        u8* node = *(u8**)(slot + 4);
        *(f32*)(node + 0xC) = *(f32*)(arg0 + 0x158);
        *(f32*)(node + 0x10) = *(f32*)(arg0 + 0x15C);
        *(f32*)(node + 0x14) = *(f32*)(arg0 + 0x160);
        *(f32*)(node + 0x18) = *(f32*)(arg0 + 0x164);
        node = *(u8**)(slot + 4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(slot + 4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(slot + 4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(slot + 4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    fn_801B7020(*(u8**)(arg0 + 4 + *(s32*)arg0 * 4));
}

// 0x800C09D8
// Switches the active entry of a pointer table (index at +0): the old entry's node is parked 100 units
// below its target and flagged, the new entry's node is moved onto its target; stores the new blend value.
void MysticBrewZones_SwitchActive(u8* arg0, s32 arg1, f32 farg0) {
    u8* old = *(u8**)(arg0 + *(s32*)(arg0 + 0x0) * 4 + 0x4);
    if (old != NULL) {
        f32 tx = *(f32*)(old + 0xC8);
        f32 ty = *(f32*)(old + 0xCC);
        f32 tz = *(f32*)(old + 0xD0);
        u8* node = *(u8**)(old + 0x4);
        *(f32*)(node + 0x0) = tx;
        *(f32*)(node + 0x4) = ty - 100.0f;
        *(f32*)(node + 0x8) = tz;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(old + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    *(s32*)(arg0 + 0x0) = arg1;
    u8* cur = *(u8**)(arg0 + arg1 * 4 + 0x4);
    if (cur != NULL) {
        u8* node = *(u8**)(cur + 0x4);
        *(f32*)(node + 0x0) = *(f32*)(cur + 0xC8);
        *(f32*)(node + 0x4) = *(f32*)(cur + 0xCC);
        *(f32*)(node + 0x8) = *(f32*)(cur + 0xD0);
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x8000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x4000;
        node = *(u8**)(cur + 0x4);
        *(u32*)(node + 0x20) |= 0x10000000;
    }
    *(f32*)(arg0 + 0x168) = farg0;
}

// 0x800C0C30
// Sweeps the moving sphere arg1 (position +0x20, previous +0x14, radius +0x3C) against the two
// point lists hanging off arg0 (list k at +k*4, entry count at +0x40+k*4, entries 8 bytes apart,
// radius at +0x3C). Writes the contact point to arg2 and the contact normal to arg3, sets *arg4
// to 1 for list 0 and 0 for list 1; returns 1 on contact.
s32 MysticBrewProjectile_SweepPointLists(u8* arg0, u8* arg1, Vec3* arg2, Vec3* arg3, u8* arg4) {
    Vec3 dir;
    Vec3 edge, edgeDir, perp, perpDir, n0, n1, tmp0, tmp1, rel, relA, relB, diff, pt;
    Vec3 cross, crossN, back, hit, hitN, scaled, scaledPt, offA, offB, towardsA, towardsB;
    Vec3 sweepN, sweepOff, sweepPos, zeroVec, hitRel, hitRelN;
    f32 sc0, sc1, sc2, sc3, sc4, sc5;
    u8 flags[8];
    f32 zero;
    s32 k;
    s32 off;
    u8* list;

    *arg4 = 1;
    Vec3Sub(&dir, (Vec3*)(arg1 + 0x14), (Vec3*)(arg1 + 0x20));
    zero = lbl_805FE348;
    list = arg0;
    off = 0;
    for (k = 0; k < 2; k++, off += 4, list += 4) {
        if (k != 0) {
            *arg4 = 0;
        }
        if (*(s32*)(list + 0x40) >= 2) {
            u8* pairs = arg0 + off;
            u8* ent = pairs;
            s32 i;
            s32 best;
            // flags[i]: segment i passes the sphere test
            for (i = 0; i < 7; i++) {
                flags[i] = 0;
            }
            for (i = 0; i < *(s32*)(list + 0x40) - 1; i++) {
                u8* p0 = *(u8**)(ent + 0x0);
                u8* p1;
                Vec3SetY((Vec3*)(p0 + 0x14), zero);
                Vec3SetY((Vec3*)(*(u8**)(ent + 0x8) + 0x14), zero);
                p1 = *(u8**)(ent + 0x8);
                p0 = *(u8**)(ent + 0x0);
                // r7 (p0) is also still live in the original call, the callee only takes four pointers
                flags[i] = (u8)SegmentTouchesTaperedCapsule(p0 + 0x14, p1 + 0x14, arg1 + 0x20, (u8*)&dir,
                                           *(f32*)(p0 + 0x3C), *(f32*)(p1 + 0x3C),
                                           *(f32*)(arg1 + 0x3C));
                ent += 8;
            }
            ent = pairs;
            best = -1;
            for (i = 0; i < *(s32*)(list + 0x40) - 1; i++, ent += 8) {
                if (flags[i] == 0) {
                    continue;
                }
                Vec3Sub(&edge, (Vec3*)(*(u8**)(ent + 0x8) + 0x14), (Vec3*)(*(u8**)(ent + 0x0) + 0x14));
                Vec3NormalizeTo(&edgeDir, &edge);
                ScalarSet(&sc0, *(f32*)(*(u8**)(ent + 0x0) + 0x3C));
                Vec3SetUnitY(&perp);
                Vec3Cross(&perpDir, &edgeDir, &perp);
                Vec3MulScalar(&offA, &perpDir, &sc0);
                ScalarSet(&sc1, *(f32*)(*(u8**)(ent + 0x8) + 0x3C));
                Vec3Negate(&n0, &edgeDir);
                Vec3SetUnitY(&n1);
                Vec3Cross(&tmp0, &n1, &n0);
                Vec3MulScalar(&offB, &tmp0, &sc1);
                Vec3Add(&towardsA, (Vec3*)(*(u8**)(ent + 0x0) + 0x14), &offA);
                Vec3Add(&towardsB, (Vec3*)(*(u8**)(ent + 0x8) + 0x14), &offB);
                Vec3Sub(&cross, &towardsB, &towardsA);
                Vec3SetUnitY(&tmp1);
                Vec3Cross(&crossN, &cross, &tmp1);
                Vec3NormalizeTo(&back, &crossN);
                Vec3Copy(arg3, &back);
                Vec3Assign(&relA, (Vec3*)(arg1 + 0x20));
                Vec3Assign(&relB, &towardsA);
                Vec3Sub(&rel, &relA, &relB);
                Vec3Sub(&diff, &relA, &relB);
                {
                    f32 dist = Vec3LengthSafe(&diff);
                    f32 d1 = SinQuarterTurns(Vec3AngleBetween(&cross, &dir));
                    f32 d2 = SinQuarterTurns(Vec3AngleBetween(&rel, &cross));
                    ScalarSet(&sc2, (dist * d2) / d1);
                    Vec3NormalizeTo(&sweepN, &dir);
                    Vec3MulScalar(&sweepOff, &sweepN, &sc2);
                    Vec3Add(&hit, &relA, &sweepOff);
                    ScalarSet(&sc3, *(f32*)(arg1 + 0x3C) / d1);
                }
                Vec3NormalizeTo(&hitN, &dir);
                Vec3MulScalar(&scaled, &hitN, &sc3);
                Vec3Sub(&pt, &hit, &scaled);
                Vec3Copy(arg2, &pt);
                Vec3Sub(&hitRel, arg2, &towardsA);
                if (fn_800C121C((u8*)&cross, (u8*)&hitRel) < zero) {
                    best = i;
                    continue;
                }
                Vec3Sub(&hitRelN, arg2, &towardsB);
                Vec3Negate(&back, &cross);
                if (fn_800C121C((u8*)&back, (u8*)&hitRelN) < zero) {
                    best = i + 1;
                    continue;
                }
                return 1;
            }
            if (best != -1) {
                u8* hitEnt = *(u8**)(arg0 + best * 8 + off);
                sc4 = zero;
                Vec3SetZero(&zeroVec);
                MovingSpheresHitTime(arg1 + 0x20, hitEnt + 0x14, (u8*)&dir, (u8*)&zeroVec, &sc4,
                            *(f32*)(arg1 + 0x3C), *(f32*)(hitEnt + 0x3C));
                ScalarSet(&sc5, sc4);
                Vec3MulScalar(&scaledPt, &dir, &sc5);
                Vec3Add(&sweepPos, (Vec3*)(arg1 + 0x20), &scaledPt);
                Vec3Copy(arg2, &sweepPos);
                Vec3Sub(&tmp0, arg2, (Vec3*)(*(u8**)(arg0 + best * 8 + off) + 0x14));
                Vec3NormalizeTo(&sweepN, &tmp0);
                Vec3Copy(arg3, &sweepN);
                return 1;
            }
        }
    }
    return 0;
}
}

extern "C" {
s32 MysticBrew_TestProjectileHit(u8* p, u8* item);                            // 0x800BB7D0

void MysticBrewGhost_UpdateDrift(u8* e, f32 dt);                              // 0x800BD064

void MysticBrewPowerUp_UpdateTimer(u8* e, f32 dt);                              // 0x800BDC14

void MysticBrewPowerUp_UpdateDrift(u8* item, f32 dt);                           // 0x800BDC68

void MysticBrewProjectile_UpdateMove(u8* item, u8* ctx, u8* flag, f32 dt);        // 0x800BE9E0

s32 MysticBrewProjectile_IsOutOfRange(u8* item, f32* vec);                   // 0x800BF044

void MysticBrewProjectile_OnFinished(u8* item);                                  // 0x800BF158

void MysticBrewZones_Update(u8* p, f32 dt);                                      // 0x800BFF64

extern f32 lbl_80346EF0[];  // 0x80346EF0

extern s32 lbl_80346F40[];  // 0x80346F40

extern s32 lbl_80346F50[];  // 0x80346F50

extern s32 lbl_80346F60[];  // 0x80346F60
}

extern "C" {
// 0x800BB658
// Per-frame update of the 18 + 8 + 50 entry tables: calls the per-entry update helpers with dt.
void MysticBrew_UpdateObjects(u8* p, f32 dt) {
    s32 i;
    MysticBrewZones_Update(p + 0x240, dt);
    for (i = 0; i < 0x12; i++) {
        u8* e = *(u8**)(p + 4 * i + 0x94);
        if (*(u8*)(e + 0x298) != 0) {
            MysticBrewGhost_UpdateDrift(e, dt);
        }
    }
    for (i = 0; i < 8; i++) {
        u8* e = *(u8**)(p + 4 * i + 0x130);
        if (*(u8*)(e + 0x264) != 0) {
            MysticBrewPowerUp_UpdateTimer(e, dt);
            MysticBrewPowerUp_UpdateDrift(e, dt);
        }
    }
    for (i = 0; i < 0x32; i++) {
        u8* e = *(u8**)(p + 4 * i + 0x170);
        if ((u32)(*(s32*)(e + 0x290) - 3) <= 2U) {
            u8 flag = 0;
            MysticBrewProjectile_UpdateMove(e, p + 0x240, &flag, dt);
            if (flag == 0) {
                if (MysticBrew_TestProjectileHit(p, e) != 0) {
                    MysticBrewProjectile_OnFinished(e);
                } else {
                    u8* src = *(u8**)(*(u8**)(p + 0x238) + 4);
                    f32 vec[3];
                    vec[0] = *(f32*)(src + 0x0);
                    vec[1] = *(f32*)(src + 0x4);
                    vec[2] = *(f32*)(src + 0x8);
                    if (MysticBrewProjectile_IsOutOfRange(e, (f32*)vec) != 0) {
                        MysticBrewProjectile_OnFinished(e);
                    }
                }
            }
        }
    }
}

// 0x800BC388
// Same idea as MysticBrew_SpawnGhost for three groups of two slots (+0x150/+0x160/+0x158, flag +0x264):
// launches a free one at a random valid position with the radius from lbl_80346EF0, arms +0x3B4.
void MysticBrew_SpawnPowerUp(u8* p) {
    static const s32 kOffs[3] = {0x150, 0x160, 0x158};
    s32 idx = Experiment_GetGrade(p);
    s32 w0 = lbl_80346F40[idx];
    s32 w01 = w0 + lbl_80346F50[idx];
    s32 r = (s32)(RandomU32() % (u32)(lbl_80346F60[idx] + w01));
    s32 g;
    if (r < w0) g = 0;
    else if (r < w01) g = 1;
    else g = 2;
    u8* obj = NULL;
    for (s32 i = 0; i < 2; i++) {
        u8* cand = *(u8**)(p + kOffs[g] + i * 4);
        if (*(u8*)(cand + 0x264) == 0) {
            obj = cand;
            break;
        }
    }
    if (obj == NULL) return;
    f32 radius = lbl_80346EF0[idx];
    f32 pos[3];
    pos[2] = lbl_805FE230;
    pos[1] = lbl_805FE230;
    pos[0] = lbl_805FE230;
    for (s32 tries = 0; tries < 10; tries++) {
        f32 tmp[3];
        MysticBrew_RandomPowerUpOffset(tmp, (u8*)(*(f32**)(*(u8**)(p + 0x238) + 4)));
        pos[0] = tmp[0];
        pos[1] = tmp[1];
        pos[2] = tmp[2];
        if (MysticBrew_IsSpawnPointClear(p, pos) != 0) {
            MysticBrewPowerUp_Launch(obj, pos, radius);
            *(f32*)(p + 0x3B4) = lbl_80346EE0[idx];
            return;
        }
    }
}
}

extern "C" {
// 0x801BFE38: ray/ray closest-approach style test; r3/r5/r6 are pointers, r4 a float vector,
// r7/r8 receive the two parameters, returns the squared distance in f1.
f32    SegmentSegmentDistSq(u8* a, f32* b, u8* c, u8* d, f32* outT0, f32* outT1);
}

extern "C" void MysticBrewProjectile_SetLoaded(u8* a3);  // 0x800BF180

// Shared walk used by 0x800BE0B8, 0x800BF2AC and 0x800BF7F0: self+0x8C -> node list head
// (+0xC) -> node (+0x24) -> record. Returns the record, or NULL when a link is missing or
// the node type word (+0x28 / +0x10) is not 1.
static u8* ResolveSlotRecord(u8* self) {
    u8* obj = *(u8**)(self + 0x8C);
    if (obj == NULL) return NULL;
    if (*(u32*)(obj + 0x10) != 1) return NULL;
    u8* node = *(u8**)(*(u8**)(obj + 0xC));
    if (node == NULL) return NULL;
    if (*(u32*)(node + 0x28) != 1) return NULL;
    return *(u8**)(*(u8**)(node + 0x24));
}

extern "C" {
// 0x800BD3D4
// If arg1 is set, stores it at +0x29C, runs MysticBrewProjectile_SetLoaded on it, zeroes the float at +0x268 and
// sends the 0x367FA727 event.
void MysticBrewGhost_LoadProjectile(u8* arg0, u8* arg1) {
    if (arg1 != NULL) {
        *(u8**)(arg0 + 0x29C) = arg1;
        MysticBrewProjectile_SetLoaded(arg1);
        *(f32*)(arg0 + 0x268) = lbl_805FE280;
        EventSend(gEventMgr, arg0, NULL, 0x367FA727U, 0, 0, 1, 0);
    }
}
}

// 0x800BD440
extern "C" void fn_800BD440(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xC6827D7D, 0, 0, 1, 0);
}

// 0x800BD468
extern "C" void fn_800BD468(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0x88DEB2D1, 0, 0, 1, 0);
}

extern "C" {
// 0x800BD644
// Walks the chain at +0x8C -> +0xC -> +0x24 (each node tagged 1 at +0x10 / +0x28) to a leaf
// whose +0xC is 0; when the byte at +0x298 is set its two floats are reset. Returns the leaf or NULL.
u8* MysticBrewGhost_GetCollisionSphere(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x8C);
    if (temp == NULL) {
        return NULL;
    }
    if (*(s32*)(temp + 0x10) != 1) {
        return NULL;
    }
    u8* n = *(u8**)(*(u8**)(temp + 0xC));
    if (n == NULL) {
        return NULL;
    }
    if (*(s32*)(n + 0x28) != 1) {
        return NULL;
    }
    u8* leaf = *(u8**)(*(u8**)(n + 0x24));
    if (*(s32*)(leaf + 0xC) != 0) {
        return NULL;
    }
    if (*(u8*)(arg0 + 0x298) != 0) {
        *(f32*)(leaf + 0x24) = lbl_805FE280;
        *(f32*)(leaf + 0x18) = lbl_805FE280;
    }
    return leaf;
}
}

// 0x800BDFD8
extern "C" void MysticBrewPowerUp_OnCollected(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xB47A4644, 0, 0, 1, 0);
}

extern "C" {
// 0x800BE0B8
// Returns the slot record of self when it is not yet armed (+0xC == 0); clears its two
// float fields when self's flag byte at +0x264 is set.
u8* MysticBrewPowerUp_GetCollisionSphere(u8* p) {
    u8* rec = ResolveSlotRecord(p);
    if (rec == NULL) return NULL;
    if (*(s32*)(rec + 0xC) != 0) return NULL;
    if (*(u8*)(p + 0x264) != 0) {
        *(f32*)(rec + 0x24) = lbl_805FE2C8;
        *(f32*)(rec + 0x18) = lbl_805FE2C8;
    }
    return rec;
}
}

// 0x800BF158
extern "C" void MysticBrewProjectile_OnFinished(u8* a3) {
    EventSend(gEventMgr, a3, (void*)0, 0xB47A4644, 0, 0, 1, 0);
}

// 0x800BF180
extern "C" void MysticBrewProjectile_SetLoaded(u8* a3) {
    *(s32*)(a3 + 0x290) = 2;
}

extern "C" {
// 0x800BF2AC
// Shifts the slot record's current vector (+0x14..) into its previous slot (+0x20..) and
// loads a new vector from self+0x4; clears the +0x18/+0x24 fields unless self+0x290 == 5.
u8* MysticBrewProjectile_UpdateCollisionSphere(u8* p) {
    u8* rec = ResolveSlotRecord(p);
    if (rec == NULL) return NULL;
    if (*(s32*)(rec + 0xC) != 0) return NULL;
    *(f32*)(rec + 0x20) = *(f32*)(rec + 0x14);
    *(f32*)(rec + 0x24) = *(f32*)(rec + 0x18);
    *(f32*)(rec + 0x28) = *(f32*)(rec + 0x1C);
    u8* src = *(u8**)(p + 0x4);
    *(f32*)(rec + 0x14) = *(f32*)(src + 0x0);
    *(f32*)(rec + 0x18) = *(f32*)(src + 0x4);
    *(f32*)(rec + 0x1C) = *(f32*)(src + 0x8);
    if (*(s32*)(p + 0x290) != 5) {
        *(f32*)(rec + 0x24) = lbl_805FE308;
        *(f32*)(rec + 0x18) = lbl_805FE308;
    }
    return rec;
}

// 0x800BF7F0
// Zeroes the slot record's +0x24 and +0x18 float fields and returns the record.
u8* MysticBrewVortex_GetCollisionSphere(u8* p) {
    u8* rec = ResolveSlotRecord(p);
    if (rec == NULL) return NULL;
    if (*(s32*)(rec + 0xC) != 0) return NULL;
    *(f32*)(rec + 0x24) = lbl_805FE33C;
    *(f32*)(rec + 0x18) = lbl_805FE33C;
    return rec;
}

// 0x800C10D0
// Ray/sphere style test between two points: true if the closest-approach squared distance is within
// (farg2 + lerp(farg0, farg1, t))^2. arg2/arg3 are the caller's leftover r5/r6, forwarded to SegmentSegmentDistSq.
s32 SegmentTouchesTaperedCapsule(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 t1 = 0.0f;
    f32 t0 = 0.0f;
    f32 d[3];
    d[0] = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    d[1] = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    d[2] = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 dist2 = SegmentSegmentDistSq(arg0, d, arg2, arg3, &t1, &t0);
    f32 r = farg2 + ((1.0f - t1) * farg0 + t1 * farg1);
    return dist2 <= r * r;
}
}

// 0x800C121C
// Returns the dot product of the vectors a3 and a4 (three floats each), summed as (x0 + x1) + x2.
extern "C" f32 fn_800C121C(u8* a3, u8* a4) {
    f32 p0 = *(f32*)(a3 + 0x0) * *(f32*)(a4 + 0x0);
    f32 p1 = *(f32*)(a3 + 0x4) * *(f32*)(a4 + 0x4);
    f32 p2 = *(f32*)(a3 + 0x8) * *(f32*)(a4 + 0x8);
    return (p0 + p1) + p2;
}

extern "C" {
// 0x800C124C
// Ray vs sphere: points arg0/arg1 give the sphere offset, arg2/arg3 the ray direction, radius
// farg0 + farg1. Writes the first hit parameter to *arg4; returns 1 on hit (or already inside), else 0.
s32 MovingSpheresHitTime(u8* arg0, u8* arg1, u8* arg2, u8* arg3, f32* arg4, f32 farg0, f32 farg1) {
    f32 rad = farg1 + farg0;
    f32 cx = *(f32*)(arg1 + 0x0) - *(f32*)(arg0 + 0x0);
    f32 cy = *(f32*)(arg1 + 0x4) - *(f32*)(arg0 + 0x4);
    f32 cz = *(f32*)(arg1 + 0x8) - *(f32*)(arg0 + 0x8);
    f32 dx = *(f32*)(arg3 + 0x0) - *(f32*)(arg2 + 0x0);
    f32 dy = *(f32*)(arg3 + 0x4) - *(f32*)(arg2 + 0x4);
    f32 dz = *(f32*)(arg3 + 0x8) - *(f32*)(arg2 + 0x8);
    f32 c = (cz * cz + (cx * cx + cy * cy)) - rad * rad;
    if (c < 0.0f) {
        *arg4 = 0.0f;
        return 1;
    }
    f32 a = dz * dz + (dx * dx + dy * dy);
    if (a < 0.0001f) {
        return 0;
    }
    f32 b = dz * cz + (dx * cx + dy * cy);
    if (b >= 0.0f) {
        return 0;
    }
    f32 disc = b * b - a * c;
    if (disc < 0.0f) {
        return 0;
    }
    f32 root = 0.0f;
    if (disc > 0.0f) {
        root = sqrtf(disc);  // original: frsqrte with two Newton steps
    }
    *arg4 = (-b - root) / a;
    return 1;
}
}

extern "C" {
extern s32 lbl_803C6DB8;

extern s32 lbl_803C6DD8;

extern s32 lbl_803C6DF8;
}

// 0x800BB650
extern "C" f32 fn_800BB650(void) {
    return lbl_805FE244;
}

extern "C" {
// 0x800BD874
void fn_800BD874(void) {
    *(f32*)((u8*)&lbl_803C6DB8 + 0x0) = lbl_805FE280;
    *(f32*)((u8*)&lbl_803C6DB8 + 0x4) = lbl_805FE2A8;
    *(f32*)((u8*)&lbl_803C6DB8 + 0x8) = lbl_805FE280;
}

// 0x800BF634
void fn_800BF634(void) {
    *(f32*)((u8*)&lbl_803C6DD8 + 0x0) = lbl_805FE308;
    *(f32*)((u8*)&lbl_803C6DD8 + 0x4) = lbl_805FE320;
    *(f32*)((u8*)&lbl_803C6DD8 + 0x8) = lbl_805FE308;
}

// 0x800C13B8
void fn_800C13B8(void) {
    *(f32*)((u8*)&lbl_803C6DF8 + 0x0) = lbl_805FE348;
    *(f32*)((u8*)&lbl_803C6DF8 + 0x4) = lbl_805FE34C;
    *(f32*)((u8*)&lbl_803C6DF8 + 0x8) = lbl_805FE348;
}
}
