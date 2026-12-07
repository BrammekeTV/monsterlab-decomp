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

void  fn_800BD3D4(u8* self, u8* other);                           // 0x800BD3D4

void  MysticBrew_RandomPowerUpOffset(f32* out, u8* a);                               // 0x800BE148

void  MysticBrewVortex_SetMeter(u8* p, f32 a);                                  // 0x800BF878

void  MysticBrewZones_AimAt(u8* p, f32* pos);                               // 0x800C0660

extern f32 lbl_80346D50[];          // 0x80346D50

extern f32 lbl_80346ED0[];          // 0x80346ED0

extern f32 lbl_80346F00[];          // 0x80346F00

extern f32 lbl_80346F10[];          // 0x80346F10

extern s32 gScreenWidth;            // 0x805F9388

extern s32 gScreenHeight;           // 0x805F938C

extern u8  lbl_803C4298[];          // 0x803C4298

void  fn_800BD440(u8* p);                                    // 0x800BD440

void  fn_800BD468(u8* p);                                    // 0x800BD468

u8*   fn_800BD644(u8* p);                                    // 0x800BD644

void  fn_800BDFD8(u8* p);                                    // 0x800BDFD8

u8*   fn_800BE0B8(u8* p);                                    // 0x800BE0B8

u8*   fn_800BF2AC(u8* p);                                    // 0x800BF2AC

void  MysticBrewVortex_AddMeter(u8* target, f32 v);                        // 0x800BF710

u8*   fn_800BF7F0(u8* p);                                    // 0x800BF7F0

void  MysticBrewZones_SwitchActive(u8* p, s32 mode, f32 v);                   // 0x800C09D8

extern f32 lbl_80346F70[];   // 0x80346F70

extern f32 lbl_80346F80[];   // 0x80346F80

extern f32 lbl_80346F90[];   // 0x80346F90

void  ExperimentBase_Delete(u8* p, s32 a);                                // 0x8006FAF4

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

u8*   MysticBrewZones_Delete(u8* p, s32 del);                             // 0x800BFA58

void  operator_delete(void* p);                                 // 0x801D426C

extern u8  lbl_8035E870[];   // 0x8035E870 (vtable)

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

u8*   fn_801B3308(void);                                            // 0x801B3308

void  fn_801B3378(u8* p, u8* key);                                  // 0x801B3378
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
        *(void**)(arg0 + 0x4) = lbl_8035E870;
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
    fn_801B3378(fn_801B3308(), arg0 + 0x3BC);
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

    PtrListAddUnique(fn_801B3308(), arg0 + 0x3BC);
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
        u8* q = *(u8**)(*(u8**)(lbl_803C4298 + 0x4) + 0x4);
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
    StickRead(*(s32*)(lbl_803C4298 + 0x38) * 16 + 0xe, &stickX, &stickY);
    if (fabsf(stickY) >= 0.2f || fabsf(stickX) >= 0.2f) {
        u8* tp = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
        f32 np[3];                   // 0x178..0x180
        np[0] = *(f32*)(tp + 0x0) + stickX;
        np[1] = *(f32*)(tp + 0x4) + 0.0f;
        np[2] = *(f32*)(tp + 0x8) + stickY;
        MysticBrewZones_AimAt(arg0 + 0x240, np);
    }

    s32 pad = *(s32*)(lbl_803C4298 + 0x38);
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
            fn_800BD3D4(best, idle);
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
    u8* self = fn_800BF2AC(arg1);
    if (self == NULL) return 0;
    f32 t = 0.0f;
    if ((u32)(*(s32*)(arg1 + 0x290) - 4) <= 1u) {
        for (s32 i = 0; i < 0x12; i++) {
            u8* obj = *(u8**)(arg0 + 0x94 + i * 4);
            u8* other = fn_800BD644(obj);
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
            u8* other = fn_800BE0B8(obj);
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
                    fn_800BDFD8(*(u8**)(arg0 + 0x130 + i * 4));
                    return 1;
                }
            }
        }
    }
    u8* other = fn_800BF7F0(*(u8**)(arg0 + 0x238));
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
