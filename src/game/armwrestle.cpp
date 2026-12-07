#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
Vec3  QuatGetAxisY(const Quat* q);                                   // 0x801452A8

s32   Experiment_GetGrade(void* ray);                                       // 0x80070458 (ignores its argument)

void fn_80146180(void*, const Vec3*, f32);  // 0x80146180

extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

extern const f32 lbl_803460B8[];     // 0x803460B8

extern const f32 lbl_803460C8[];     // 0x803460C8

extern const f32 lbl_803460D8[];     // 0x803460D8
}

// Flags on a scene object definition: position/orientation dirty bits (0x8000, 0x4000, 0x10000000).
static inline void MarkTransformDirty(u8* def) {
    *(u32*)(def + 0x20) |= 0x8000;
    *(u32*)(def + 0x20) |= 0x10000000;
    *(u32*)(def + 0x20) |= 0x4000;
    *(u32*)(def + 0x20) |= 0x10000000;
}

extern "C" {
// 0x800B746C
// Arm wrestle: rotates the arm right (angle at +0x2C4 shrinks, floored at -0.5555556), rebuilds the
// arm quaternion at +0x27C and copies it into the scene object's orientation.
void ArmWrestleArmMoveRight(void* a0) {
    u8* p = (u8*)a0;
    f32 scale = 1.0f;
    if (scale > 10.0f) scale = 10.0f;
    f32 angle = *(f32*)(p + 0x2C4) - 0.011111111f * (5.0f * scale) * *(f32*)(gWorldState + 0xC);
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x2C4) = angle;
    if (angle < -0.5555556f) *(f32*)(p + 0x2C4) = -0.5555556f;
    Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
    fn_80146180((Quat*)(p + 0x27C), &axis, *(f32*)(p + 0x2C4));
    u8* def = *(u8**)(p + 4);
    *(f32*)(def + 0xC) = *(f32*)(p + 0x27C);
    *(f32*)(def + 0x10) = *(f32*)(p + 0x280);
    *(f32*)(def + 0x14) = *(f32*)(p + 0x284);
    *(f32*)(def + 0x18) = *(f32*)(p + 0x288);
    MarkTransformDirty(*(u8**)(p + 4));
}

// 0x800B75B4
// Arm wrestle: moves the arm "up": lowers +0x2F4, raises +0x2F0; +0x2F4 is floored at 0.
void ArmWrestleArmMoveUp(void* a0) {
    u8* p = (u8*)a0;
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 speed = 0.0f;
    if (speed == speed) speed = lbl_803460B8[Experiment_GetGrade(NULL)];
    f32 step = speed * dt;
    f32 down = *(f32*)(p + 0x2F4) - step;
    *(f32*)(p + 0x2F4) = down;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) + step;
    if (down < 0.0f) *(f32*)(p + 0x2F4) = 0.0f;
}

// 0x800B7644
// Arm wrestle: rotates the arm left (angle at +0x2C4 grows, capped at 0.5555556), rebuilds the arm
// quaternion at +0x27C and copies it into the scene object's orientation.
void ArmWrestleArmMoveLeft(void* a0) {
    u8* p = (u8*)a0;
    f32 scale = 1.0f;
    if (scale > 10.0f) scale = 10.0f;
    f32 angle = *(f32*)(p + 0x2C4) + 0.011111111f * (5.0f * scale) * *(f32*)(gWorldState + 0xC);
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x2C4) = angle;
    if (angle > 0.5555556f) *(f32*)(p + 0x2C4) = 0.5555556f;
    Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
    fn_80146180((Quat*)(p + 0x27C), &axis, *(f32*)(p + 0x2C4));
    u8* def = *(u8**)(p + 4);
    *(f32*)(def + 0xC) = *(f32*)(p + 0x27C);
    *(f32*)(def + 0x10) = *(f32*)(p + 0x280);
    *(f32*)(def + 0x14) = *(f32*)(p + 0x284);
    *(f32*)(def + 0x18) = *(f32*)(p + 0x288);
    MarkTransformDirty(*(u8**)(p + 4));
}

// 0x800B778C
// Arm wrestle: moves the arm "down": raises +0x2F4, lowers +0x2F0, clamped to [0, table limit].
void ArmWrestleArmMoveDown(void* a0) {
    u8* p = (u8*)a0;
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 speed = 0.0f;
    if (speed == speed) speed = lbl_803460C8[Experiment_GetGrade(NULL)];
    f32 step = speed * dt;
    *(f32*)(p + 0x2F4) = *(f32*)(p + 0x2F4) + step;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) - step;
    f32 limit = lbl_803460D8[Experiment_GetGrade(NULL)];
    if (*(f32*)(p + 0x2F4) > limit) *(f32*)(p + 0x2F4) = lbl_803460D8[Experiment_GetGrade(NULL)];
    if (*(f32*)(p + 0x2F0) < 0.0f) *(f32*)(p + 0x2F0) = 0.0f;
}
}

// 0x800B8C2C
s32 ArmWrestleMechArmIsWhichArm(void* a3) {
    return *(s32*)((u8*)a3 + 0x2E0);
}

#include <string.h>
#include "engine/math.h"
#include "game/character.h"
#include "game/clip_ring.h"

extern "C" {
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x80209E70

void   ArmWrestleMechArm_UpdateGauge(u8* p, f32 v);                      // 0x800B8830

void*  MemAllocCounted(s32 n);                             // 0x801D40E0

void*  AudioListeners_Reset(void* v);                           // 0x80209814

u32    SoundVoice_IsActive(s32 handle);                        // 0x8020A9A8

extern void* gVoiceSfxHandle;           // 0x805FBBAC (voice SFX handle)

extern "C++" void* gEventMgr;        // 0x805FB6C8
}

typedef u8* (*GetRootFn)(u8* obj);          // vtable slot 0xC: the object's flag block (or NULL)

extern "C" {
s32 fn_801B5510(u8* a, u8* b, s32 c, f32* v, s32 d);          // 0x801B5510

u32 AttachedEffects_FindRecord(u8* p, u32 hash);                             // 0x801EC880

extern f32 lbl_805FE208;           // 0x805FE208 (0.0f)
}

struct ScopedLock { u8 pad[4]; };

extern "C" {
void  ScopedLockCtor(ScopedLock* l);                              // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                   // 0x801F53B0

void  ArmWrestleHand_Init(u8* e, u32 a, u32 b);                             // 0x800B7B08

void  fn_800B7F8C(u8* e, u32 a, u32 b, u32 c);                    // 0x800B7F8C

s32   fn_800B8624(u8* a, u8* b);                                  // 0x800B8624

s32   fn_800B8708(u8* a, u8* b, u32 hash);                        // 0x800B8708

void  fn_800B8A3C(u8* e, s32 idx);                                // 0x800B8A3C
}

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

typedef void (*FnV2)(void* self, s32 a);

// Hashes of the part names that SessionBegin / ArmWrestle_SetupRig sort the arm and light objects by.
static const u32 kHashWrestlingArmA     = 0xB90A07A0u;  // "wrestling_armA"

static const u32 kHashWrestlingArmHandA = 0x8E7FD4E3u;  // "wrestling_arm_handA"

static const u32 kHashGooArmA           = 0xB8E87466u;  // "goo_armA"

static const u32 kHashLightBaseA        = 0x5C07B860u;  // "light_baseA"

static const u32 kHashLight02A          = 0x1CE74895u;  // "light_02A"

static const u32 kHashLight01A          = 0x37CA1B56u;  // "light_01A"

static const u32 kHashLight03A          = 0x05FC79D4u;  // "light_03A"

static const u32 kHashArmBolt01A        = 0x93226470u;  // "wrestling_arm_bolt01A"

static const u32 kHashArmBolt02A        = 0xB80F37B3u;  // "wrestling_arm_bolt02A"

static const u32 kHashArmBolt03A        = 0xA11406F2u;  // "wrestling_arm_bolt03A"

static const u32 kHashArmGooPotA        = 0x8CFF596Cu;  // "arm_goo_potA"

static const u32 kHashConnecter         = 0xAAA1B30Bu;  // "connecter"

static const u32 kHashBAse              = 0xF62113D5u;  // "BAse"

struct Locator;

extern "C" {
Locator* WorldFindLocator(void* world, u32 hash);         // 0x8012AA50

f32   fn_800B7464(u8* p);                                                  // 0x800B7464

void  Quat_GetMatrixAxis(f32* out, u8* quat);                                     // 0x801455E0

s32   fn_801B5420(u8* a, u8* b, s32 c, f32* d, f32* e, s32 f);            // 0x801B5420

void  Prop_Update(u8* p, f32 delta);                            // 0x8006AADC
}

extern u8 lbl_8035E2B8[];           // 0x8035E2B8 (vtable)

extern "C" {
void  operator_delete(void* p);                                        // 0x801D426C

void  ExperimentBase_Delete(u8* p, s32 a);                                       // 0x8006FAF4

u8*   ArmWrestle_DeletingDtor(u8* p, s32 del);                                     // 0x800B59A8

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                     // 0x801F6238

u8*   SpikeRecognizer_Delete(u8* p, s32 del);                                     // 0x801F9598

u8*   CyclicRotationRecognizer_Delete(u8* p, s32 del);                                     // 0x801FA048

u8* GameEntity_Delete(u8* p, s32 del);                          // 0x80062CE0

BOOL fn_801B50B0(void* unused, u8* obj);                  // 0x801B50B0

extern u8 lbl_8035E568[];

void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);

void  ExperimentBase_Reset(u8* p);

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);

extern f32 lbl_805FE11C;

extern f32 lbl_805FE15C;

extern f32 lbl_80346268[];

extern f32 lbl_805FE108;

extern f32 lbl_805FE118;

void  ArmWrestle_AssignSlotKinds(u8* p);                                           // 0x800B33CC

void  fn_801FA0A0(u8* p, f32 v);                                    // 0x801FA0A0

void  AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                   // 0x8020B1C8

u8*   fn_801B3308(void);                                            // 0x801B3308

void  PtrListAddUnique(u8* p, u8* q);                                    // 0x801B3310

int   SysSprintf(char* buf, const char* fmt, ...);

void  ArmWrestleHand_Release(u8* p);                                           // 0x800B7B50

void  ArmWrestleLightBase_ReleaseLights(u8* p);                                           // 0x800B9008

void  fn_801B3378(u8* p, u8* key);                                  // 0x801B3378

void  fn_8020B1D4(void* handle, s32 a);                             // 0x8020B1D4

typedef void (*VCallThis)(u8* self);

extern u8  lbl_8035E378[];   // 0x8035E378 (vtable)

extern f32 lbl_805FE178;     // 0x805FE178

extern f32 lbl_805FE17C;     // 0x805FE17C
}

extern f32 lbl_805FE1C8;

extern f32 lbl_805FE200;

extern f32 lbl_80346068[];

typedef void (*VFnVoidInt)(u8*, s32);

extern "C" {
void  UISetProgress(void* widget, f32 t);                                     // 0x801A3FA0

void* UIWidgetFindChild(void* widget, u32 hash);                              // 0x80199AEC

void* ExperimentHud_FindWidget(void);                                                      // 0x80070F4C

s32 UISlider_SetMinValueImpl(u8* w, f32 t);                                              // 0x801A403C

s32 UISlider_SetMaxValueImpl(u8* w, f32 t);                                              // 0x801A4050

void  EulerToQuat(Quat* out, const Vec3* euler);                    // 0x80145B00

void  fn_801458B0(f32* quat, f32* a, f32* b);                       // 0x801458B0
}

extern f32 lbl_805FE20C;            // 0x805FE20C (1.0)

extern f32 lbl_805FE220;            // 0x805FE220 (lower dead-zone bound)

extern f32 lbl_805FE224;            // 0x805FE224 (upper dead-zone bound)

extern f32 lbl_805FE228;            // 0x805FE228 (degrees-to-quarter-turn scale)

extern f32 lbl_805FE22C;            // 0x805FE22C (fade speed)

extern "C" {
void UISetText(void* el, const char* text, s32 a);                      // 0x8019EFC8

void WiiMoteCheckSpike(u8* p, f32 dt);                                        // 0x800B49B8

void ArmWrestle_UpdateStatusHud(u8* p, f32 dt);                                        // 0x800B5478

s32 fn_800B66D0(u8* p);                                                 // 0x800B66D0

f32 fn_800B71A8(u8* p);                                                 // 0x800B71A8

f32 ArmWrestleArm_GetGauge2(u8* p);                                                 // 0x800B7380

f32 ArmWrestleArm_GetGauge1(u8* p);                                                 // 0x800B7388

extern f32 lbl_80346258[];              // 0x80346258

extern f32 lbl_80346278[];              // 0x80346278

extern f32 lbl_80346288[];              // 0x80346288
}

typedef f32 (*FnF32Obj)(u8*);

extern "C" {
u32  RandomU32(void);                                                // 0x80143460

s32  fn_800B66F0(u8* p, s32 mode);                                   // 0x800B66F0

extern f32 lbl_80346038[];                  // 0x80346038 (per-difficulty table)

extern f32 lbl_80346048[];                  // 0x80346048 (per-difficulty table)

extern f32 lbl_80346208[];                  // 0x80346208 (per-difficulty table)

void  ArmWrestleArm_UpdateTilt(u8* p, f32 dt);                                                             // 0x800B6A88

extern f32 lbl_80346098[];      // 0x80346098 (f32 table indexed by Experiment_GetGrade)

void ArmWrestle_Shutdown(u8* arg0);  // 0x800B3180

void ArmWrestle_SetupRig(u8* a);  // 0x800B28E0

void ArmWrestleArm_Init(u8* self);  // 0x800B61C0

s32 ArmWrestleHand_LockOnto(u8* self, u8* other, u32 hash);  // 0x800B7C74

void ArmWrestleLightBase_Init(u8* arg0);  // 0x800B8D5C

void ArmWrestleArm_Reset(u8* arg0);  // 0x800B60A0

void ArmWrestleMechArm_Reset(u8* arg0);  // 0x800B8180

void ArmWrestleArm_UpdateLean(u8* arg0, f32 farg0);  // 0x800B6E48

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
}

// Sends event 'hash' from arg0 to the global event manager with bit 0 of the flags word at
// (*(arg0+4))+0x20 set for the duration of the send (unless it was already set).
static void SendEventFlagged(u8* arg0, u32 hash) {
    u8* d = *(u8**)(arg0 + 0x4);
    u32 fl = *(u32*)(d + 0x20);
    if (!(fl & 1)) {
        *(u32*)(d + 0x20) = fl | 1;
        EventSend(gEventMgr, arg0, NULL, hash, 0, 0, 1, 0);
        u8* d2 = *(u8**)(arg0 + 0x4);
        *(u32*)(d2 + 0x20) = *(u32*)(d2 + 0x20) & 0xFFFFFFFEu;
    } else {
        EventSend(gEventMgr, arg0, NULL, hash, 0, 0, 1, 0);
    }
}
}

// Sets or clears flag bits in the object's root block (vtable slot 0xC, +8) and in its child (+4, +0x20).
static void ObjSetFlags(u8* o, u32 rootBits, u32 childBits, bool set) {
    if ((*(GetRootFn*)(*(u8**)o + 0xC))(o) != NULL) {
        u8* r = (*(GetRootFn*)(*(u8**)o + 0xC))(o);
        if (set) *(u32*)(r + 0x8) |= rootBits;
        else *(u32*)(r + 0x8) &= ~rootBits;
    }
    u8* c = *(u8**)(o + 0x4);
    if (set) *(u32*)(c + 0x20) |= childBits;
    else *(u32*)(c + 0x20) &= ~childBits;
}

// Zone record for zone index z (zone table pointer at world+0x1A4, gZoneResourceSize each).
static inline u8* ZoneInfo(s32 z) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
}

// Zone j-th object: the first *(Z+0x94) come from the static list, the rest from the dynamic list.
static inline u8* ZoneObj(u8* Z, s32 j, u8** rec) {
    s32 n = *(s32*)(Z + 0x94);
    if (j < n) {
        *rec = *(u8**)(Z + 0x8C) + j * 0x40;
        return ((u8**)*(void**)(Z + 0x120))[j];
    }
    *rec = *(u8**)(Z + 0x90) + (j - n) * 0x40;
    return ((u8**)*(void**)(Z + 0x12C))[j - n];
}

// Walks the linked list at p+0xB0 (node: +4 entry, +8 next; entry: +4 object) and sets or
// clears bit 0 of each object's flags at +0x20.
static void SetListObjBit0(u8* p, s32 on) {
    u8* node = *(u8**)(p + 0xB0);
    while (node != NULL) {
        u8* entry = *(u8**)(node + 4);
        if (entry != NULL) {
            u8* obj = *(u8**)(entry + 4);
            if (on) {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 1;
            } else {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) & ~1;
            }
        }
        node = *(u8**)(node + 8);
    }
}

extern "C" {
// Sets the four flag bits the render/update code uses on a sub-object at +0x20.
static void SetSubFlags(u8* sub) {
    *(u32*)(sub + 0x20) |= 0x8000;
    *(u32*)(sub + 0x20) |= 0x10000000;
    *(u32*)(sub + 0x20) |= 0x4000;
    *(u32*)(sub + 0x20) |= 0x10000000;
}
}

// Calls slot `off` of the widget's +0x138 table with (widget, 2).
static void WidgetCall2(void* w, s32 off) {
    (*(VFnVoidInt*)(*(u8**)((u8*)w + 0x138) + off))((u8*)w, 2);
}

extern "C" {
// Sets the three progress-bar fields of a UI widget to their start values.
static void SetupProgressWidget(void* w) {
    UISlider_SetMinValueImpl((u8*)w, lbl_805FE108);
    UISlider_SetMaxValueImpl((u8*)w, lbl_805FE118);
    UISetProgress(w, lbl_805FE108);
}
}

// Marks a scene object's transform dirty (four flag ORs at +0x20, as the original emits them).
static inline void XformTouch(u8* xf) {
    *(u32*)(xf + 0x20) |= 0x8000;
    *(u32*)(xf + 0x20) |= 0x10000000;
    *(u32*)(xf + 0x20) |= 0x4000;
    *(u32*)(xf + 0x20) |= 0x10000000;
}

// Which side the steer value points to: 0 = dead zone, 1 = positive, 2 = negative.
static s32 SteerSide(u8* p) {
    f32 a = fabsf(*(f32*)(p + 0x2C4));
    if (a < 0.011111111f * lbl_80346208[Experiment_GetGrade(NULL)]) return 0;
    return *(f32*)(p + 0x2C4) > 0.0f ? 1 : 2;
}

extern "C" {
// 0x800B268C
// Deleting destructor: sets the vtable, runs the base and member destructors, frees if del > 0.
u8* ArmWrestle_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = lbl_8035E2B8;
        ArmWrestle_Shutdown(arg0);
        ArmWrestle_DeletingDtor(arg0 + 0x620, -1);
        CyclicRotationRecognizer_Delete(arg0 + 0x514, -1);
        SpikeRecognizer_Delete(arg0 + 0x460, -1);
        CyclicRotationRecognizer_Delete(arg0 + 0x360, -1);
        SpikeRecognizer_Delete(arg0 + 0x2AC, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0x1F0, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800B2740
// Init/reset: runs vtable slot 0x54 (via the table pointer at +4) and two helpers, resets a few
// state fields, sets two gauge floats to 0.2, registers five sub-objects with the manager, clears
// seven name buffers, sets the +0x67C rate from a table by Experiment_GetGrade() (clamped to 0..3) and
// triggers sound 0xA5237C5F on the voice SFX handle (created on first use).
void ArmWrestle_Init(u8* arg0) {
    (*(VCallThis*)(*(u8**)(arg0 + 4) + 0x54))(arg0);
    ArmWrestle_SetupRig(arg0);
    ArmWrestle_AssignSlotKinds(arg0);
    *(s32*)(arg0 + 0x344) = 0;
    *(f32*)(arg0 + 0x674) = 50.0f;
    *(s32*)(arg0 + 0x3F8) = 0;
    *(s32*)(arg0 + 0x4F8) = 1;
    *(s32*)(arg0 + 0x5AC) = 1;
    fn_801FA0A0(arg0 + 0x360, 0.2f);
    fn_801FA0A0(arg0 + 0x514, 0.2f);
    PtrListAddUnique(fn_801B3308(), arg0 + 0x1F0);
    PtrListAddUnique(fn_801B3308(), arg0 + 0x2AC);
    PtrListAddUnique(fn_801B3308(), arg0 + 0x360);
    PtrListAddUnique(fn_801B3308(), arg0 + 0x460);
    PtrListAddUnique(fn_801B3308(), arg0 + 0x514);
    SysSprintf((char*)(arg0 + 0x684), "");
    SysSprintf((char*)(arg0 + 0x708), "");
    SysSprintf((char*)(arg0 + 0x78C), "");
    SysSprintf((char*)(arg0 + 0x810), "");
    SysSprintf((char*)(arg0 + 0x894), "");
    SysSprintf((char*)(arg0 + 0x914), "");
    SysSprintf((char*)(arg0 + 0x998), "");
    s32 d = Experiment_GetGrade(NULL);
    if (d < 0) d = 0;
    else if (d > 3) d = 3;
    *(f32*)(arg0 + 0x67C) = 0.5f * lbl_80346268[d];
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
}

// 0x800B28E0
// Sorts a freshly loaded zone-1 model's objects by part-name hash into the arm / light /
// bolt slots of the wrestling-arm rig (flagging each as claimed), then wires the rig up.
void ArmWrestle_SetupRig(u8* a) {
    u8* arm = a;
    u8* hand = a + 8;
    u8* lightBase = a;
    s32 nArm = 0, nBase = 0, nHandLeft = 2, nL2 = 0, nL1 = 0, nL3 = 0;
    u8* z1 = ZoneInfo(1);
    s32 total = *(s32*)(z1 + 0x94) + *(s32*)(z1 + 0x98);

    for (s32 i = 0; i < total; i++) {
        u8* rec;
        u8* obj = ZoneObj(ZoneInfo(1), i, &rec);
        if (!(*(u32*)(rec + 0x1C) & 0x40) || obj == NULL) continue;
        u8* mdl = *(u8**)(obj + 0x9C);
        u32 hash = mdl ? *(u32*)(mdl + 8) : 0;
        switch (hash) {
        case kHashWrestlingArmA:
            if (nArm >= 2) break;
            *(u8**)(arm + 0x98) = obj;
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            fn_800B7F8C(obj, kHashConnecter, 0xC0D24151u, 0xE6A2C82Au);
            arm += 4;
            nArm++;
            break;
        case kHashWrestlingArmHandA:
            if (nHandLeft <= 0) break;
            *(u8**)(hand + 0x9C) = obj;
            nHandLeft--;
            hand -= 4;
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            ArmWrestleHand_Init(obj, kHashBAse, 0x07F0CBA7u);
            break;
        case kHashGooArmA:
            *(u8**)(a + 0x94) = obj;
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            ArmWrestleArm_Init(obj);
            break;
        case kHashLightBaseA:
            if (nBase < 5) {
                *(u8**)(lightBase + 0xA8) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
                *(u32*)(obj + 0xF4) = 0x016A38A5;
                ArmWrestleLightBase_Init(obj);
                lightBase += 0x14;
                nBase++;
            } else {
                *(u32*)(obj + 0x15C) |= 0x400000;
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(FnV2*)(*(u8**)obj + 0x18))(obj, 1);
                ScopedLockDtor(&lock, -1);
            }
            break;
        case kHashLight02A:
            if (nL2 < 5) {
                s32 off = nL2 * 0xC;
                nL2++;
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u8**)(a + off + 0x114) = obj;
            }
            break;
        case kHashLight01A:
            if (nL1 < 5) {
                s32 off = nL1 * 0xC;
                nL1++;
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u8**)(a + off + 0x10C) = obj;
            }
            break;
        case kHashLight03A:
            if (nL3 < 5) {
                s32 off = nL3 * 0xC;
                nL3++;
                *(u32*)(obj + 0x15C) |= 0x400000;
                *(u8**)(a + off + 0x110) = obj;
            }
            break;
        case kHashArmBolt01A:
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            if (*(u8**)(a + 0x148) == NULL) *(u8**)(a + 0x148) = obj;
            else if (*(u8**)(a + 0x154) == NULL) *(u8**)(a + 0x154) = obj;
            break;
        case kHashArmBolt02A:
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            if (*(u8**)(a + 0x14C) == NULL) *(u8**)(a + 0x14C) = obj;
            else if (*(u8**)(a + 0x158) == NULL) *(u8**)(a + 0x158) = obj;
            break;
        case kHashArmBolt03A:
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            if (*(u8**)(a + 0x150) == NULL) *(u8**)(a + 0x150) = obj;
            else if (*(u8**)(a + 0x15C) == NULL) *(u8**)(a + 0x15C) = obj;
            break;
        case kHashArmGooPotA:
            *(u32*)(obj + 0x15C) |= 0x400000;
            *(u32*)(obj + 0xF0) = mdl ? *(u32*)(mdl + 8) : 0;
            *(u32*)(obj + 0xF4) = 0x016A38A5;
            *(u32*)(obj + 0x15C) |= 0x400000;
            break;
        default:
            *(u32*)(obj + 0x15C) |= 0x400000;
            break;
        }
    }

    *(u32*)(a + 0x1D8) = AttachedEffects_FindRecord(*(u8**)(a + 0x94) + 0x94, 0xE3D96AECu);
    *(u32*)(a + 0x1DC) = AttachedEffects_FindRecord(*(u8**)(a + 0x94) + 0x94, 0x58115C13u);
    *(u32*)(a + 0x1E0) = AttachedEffects_FindRecord(*(u8**)(a + 0x98) + 0x94, 0xC0D24151u);
    *(u32*)(a + 0x1E4) = AttachedEffects_FindRecord(*(u8**)(a + 0x9C) + 0x94, 0xC0D24151u);
    *(u32*)(a + 0x1E8) = AttachedEffects_FindRecord(*(u8**)(a + 0x98) + 0x94, 0xE6A2C82Au);
    *(u32*)(a + 0x1EC) = AttachedEffects_FindRecord(*(u8**)(a + 0x9C) + 0x94, 0xE6A2C82Au);
    for (s32 k = 0; k < 2; k++) fn_800B8A3C(*(u8**)(a + 0x98 + k * 4), k);
    ArmWrestleHand_LockOnto(*(u8**)(a + 0xA0), *(u8**)(a + 0x94), 0xE3D96AECu);
    ArmWrestleHand_LockOnto(*(u8**)(a + 0xA4), *(u8**)(a + 0x94), 0x58115C13u);
    fn_800B8624(*(u8**)(a + 0x98), *(u8**)(a + 0xA0));
    fn_800B8624(*(u8**)(a + 0x9C), *(u8**)(a + 0xA4));
    fn_800B8708(*(u8**)(a + 0x98), *(u8**)(a + 0x148), 0x1C928056u);
    fn_800B8708(*(u8**)(a + 0x98), *(u8**)(a + 0x14C), 0x8570E657u);
    fn_800B8708(*(u8**)(a + 0x98), *(u8**)(a + 0x150), 0x44FE3997u);
    fn_800B8708(*(u8**)(a + 0x9C), *(u8**)(a + 0x154), 0x1C928056u);
    fn_800B8708(*(u8**)(a + 0x9C), *(u8**)(a + 0x158), 0x8570E657u);
    fn_800B8708(*(u8**)(a + 0x9C), *(u8**)(a + 0x15C), 0x44FE3997u);
}

// 0x800B2F98
// Clears the UI widget slots at +0xA2C..+0xA44 and, when the HUD root exists, looks up the
// widgets, sets the progress bars and the per-widget states.
void ArmWrestle_SetupHud(u8* arg0) {
    *(void**)(arg0 + 0xA2C) = NULL;
    *(void**)(arg0 + 0xA30) = NULL;
    *(void**)(arg0 + 0xA34) = NULL;
    *(void**)(arg0 + 0xA38) = NULL;
    *(void**)(arg0 + 0xA3C) = NULL;
    *(void**)(arg0 + 0xA40) = NULL;
    *(void**)(arg0 + 0xA44) = NULL;
    void* p = ExperimentHud_FindWidget();
    if (p == NULL) return;
    void* w = UIWidgetFindChild(p, 0x57EFBC28U);
    *(void**)(arg0 + 0xA2C) = w;
    if (w != NULL) SetupProgressWidget(w);
    w = UIWidgetFindChild(p, 0xCEE6ED92U);
    *(void**)(arg0 + 0xA30) = w;
    if (w != NULL) SetupProgressWidget(w);
    w = UIWidgetFindChild(p, 0x552FC6C7U);
    *(void**)(arg0 + 0xA34) = w;
    if (w != NULL) {
        s32 idx = Experiment_GetGrade(w);
        if (lbl_80346068[idx] <= lbl_805FE108) {
            WidgetCall2(w, 0x30);
        } else {
            WidgetCall2(w, 0x2C);
        }
    }
    w = UIWidgetFindChild(p, 0xD40638A9U);
    *(void**)(arg0 + 0xA38) = w;
    WidgetCall2(w, 0x30);
    w = UIWidgetFindChild(p, 0x218007DCU);
    *(void**)(arg0 + 0xA3C) = w;
    WidgetCall2(w, 0x30);
    w = UIWidgetFindChild(p, 0x58F351CCU);
    *(void**)(arg0 + 0xA40) = w;
    WidgetCall2(w, 0x30);
    w = UIWidgetFindChild(p, 0xAD756EB9U);
    *(void**)(arg0 + 0xA44) = w;
    WidgetCall2(w, 0x30);
}

// 0x800B3180
// Shutdown: sends six events to the event manager, releases the handles in the slot tables
// (+0x98 x2, +0xA0 x2, +0x94, +0xA8 stride 0x14 x5), clears the state fields and unregisters the
// five sub-objects, then calls fn_8020B1D4(voice SFX handle, 0) (handle created on first use).
void ArmWrestle_Shutdown(u8* arg0) {
    EventSendTo(gEventMgr, 0xB90A07A0u, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0x8E7FD4E3u, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0xB8E87466u, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0x93226470u, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0xB80F37B3u, NULL, 0x9B51AA64u, 0, 0);
    EventSendTo(gEventMgr, 0xA11406F2u, NULL, 0x9B51AA64u, 0, 0);
    for (s32 i = 0; i < 2; i++) {
        u8* h = *(u8**)(arg0 + 0x98 + i * 4);
        if (h != NULL) {
            ArmWrestleMechArm_Reset(h);
            *(s32*)(arg0 + 0x98 + i * 4) = 0;
        }
    }
    for (s32 i = 0; i < 2; i++) {
        u8* h = *(u8**)(arg0 + 0xA0 + i * 4);
        if (h != NULL) {
            ArmWrestleHand_Release(h);
            *(s32*)(arg0 + 0xA0 + i * 4) = 0;
        }
    }
    if (*(u8**)(arg0 + 0x94) != NULL) {
        ArmWrestleArm_Reset(*(u8**)(arg0 + 0x94));
        *(s32*)(arg0 + 0x94) = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        u8* h = *(u8**)(arg0 + 0xA8 + i * 0x14);
        if (h != NULL) {
            ArmWrestleLightBase_ReleaseLights(h);
        }
        *(s32*)(arg0 + 0x10C + i * 0xC) = 0;
        *(s32*)(arg0 + 0x110 + i * 0xC) = 0;
        *(s32*)(arg0 + 0x114 + i * 0xC) = 0;
    }
    *(s32*)(arg0 + 0x148) = 0;
    *(s32*)(arg0 + 0x14C) = 0;
    *(s32*)(arg0 + 0x150) = 0;
    *(s32*)(arg0 + 0x154) = 0;
    *(s32*)(arg0 + 0x158) = 0;
    *(s32*)(arg0 + 0x15C) = 0;
    *(f32*)(arg0 + 0x674) = 0.0f;
    *(f32*)(arg0 + 0x678) = 0.0f;
    *(f32*)(arg0 + 0x67C) = 0.0f;
    *(f32*)(arg0 + 0x680) = 0.0f;
    *(f32*)(arg0 + 0x704) = 0.0f;
    fn_801B3378(fn_801B3308(), arg0 + 0x1F0);
    fn_801B3378(fn_801B3308(), arg0 + 0x2AC);
    fn_801B3378(fn_801B3308(), arg0 + 0x360);
    fn_801B3378(fn_801B3308(), arg0 + 0x460);
    fn_801B3378(fn_801B3308(), arg0 + 0x514);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
    fn_8020B1D4(gVoiceSfxHandle, 0);
}

// 0x800B41EC
// Starts the music, sends the two events and runs the state setup with the int part of +0x674 and a flag.
void ArmWrestle_Reset(u8 * p) {
    s32 n;

    app_PlayMusic(0xA34C55EDU, lbl_805FE11C);
    ExperimentBase_Reset(p);
    EventSendTo(gEventMgr, 0x016A38A5U, NULL, 0xCA90298EU, 0, 0);
    // fctiw of the float at +0x674 goes through the stack; the C cast truncates instead of rounding to nearest.
    n = (s32)*(f32*)(p + 0x674);
    ExperimentHudSetCountdown(p, n, *(f32*)(p + 0x674) < lbl_805FE15C);
    ArmWrestle_SetupHud(p);
}

// 0x800B4314
// Per-frame update of the grow-juice HUD/flow: counts the timers, signals game-flow win/lose
// events from the level's value against the per-difficulty thresholds, drains/clamps the +0x67C
// meter and refreshes the two progress bars and the text label.
void ArmWrestle_UpdateGame(u8* arg0, f32 farg0) {
    f32 f3 = *(f32*)(arg0 + 0x674) - farg0;
    *(f32*)(arg0 + 0x674) = f3;
    *(f32*)(arg0 + 0x678) = *(f32*)(arg0 + 0x678) + farg0;
    if (f3 <= 0.0f) {
        s32 n = Experiment_GetGrade(NULL);
        if (n < 0) n = 0;
        else if (n > 3) n = 3;
        f32 v = (*(FnF32Obj*)(*(u8**)(arg0 + 4) + 0x64))(arg0);
        if (v >= lbl_80346278[n]) {
            GameFlowSignal((s32)0xC608C842u, 0, 0);
        } else {
            GameFlowSignal(0x117741C3, 0, 0);
        }
    }
    if ((*(FnF32Obj*)(*(u8**)(arg0 + 4) + 0x64))(arg0) <= 0.0f) {
        GameFlowSignal(0x117741C3, 0, 0);
    }
    s32 n2 = Experiment_GetGrade(NULL);
    if (n2 < 0) n2 = 0;
    else if (n2 > 3) n2 = 3;
    if (fn_800B71A8(*(u8**)(arg0 + 0x94)) > lbl_80346258[n2]) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
    }
    if ((*(f32*)(arg0 + 0x674) > 10.0f || (*(FnF32Obj*)(*(u8**)(arg0 + 4) + 0x64))(arg0) < 100.0f) &&
        *(u8**)(arg0 + 0x94) != NULL) {
        u8* sub = (u8*)(uintptr_t)fn_800B66D0(*(u8**)(arg0 + 0x94));
        if (sub != NULL) {
            s32 n3 = Experiment_GetGrade(NULL);
            if (n3 < 0) n3 = 0;
            else if (n3 > 3) n3 = 3;
            *(f32*)(arg0 + 0x67C) = *(f32*)(arg0 + 0x67C) - (farg0 * lbl_80346288[n3]);
            s32 n4 = Experiment_GetGrade(NULL);
            if (n4 < 0) n4 = 0;
            else if (n4 > 3) n4 = 3;
            f32 lim = lbl_80346268[n4];
            f32 cur = *(f32*)(arg0 + 0x67C);
            f32 out;
            if (lim > 0.0f) {
                if (cur < 0.0f) out = 0.0f;
                else out = (cur > lim) ? lim : cur;
            } else {
                if (cur < lim) out = lim;
                else out = (cur > 0.0f) ? 0.0f : cur;
            }
            *(f32*)(arg0 + 0x67C) = out;
        }
    }
    WiiMoteCheckSpike(arg0, farg0);
    ArmWrestle_UpdateStatusHud(arg0, farg0);
    void* hud = ExperimentHud_FindWidget();
    if (hud != NULL) {
        if (*(void**)(arg0 + 0xA2C) != NULL) {
            UISetProgress(*(void**)(arg0 + 0xA2C), 100.0f * ArmWrestleArm_GetGauge1(*(u8**)(arg0 + 0x94)));
        }
        if (*(void**)(arg0 + 0xA30) != NULL) {
            UISetProgress(*(void**)(arg0 + 0xA30), 100.0f * ArmWrestleArm_GetGauge2(*(u8**)(arg0 + 0x94)));
        }
        void* label = UIWidgetFindChild(hud, 0x31AA5D1Au);
        if (label != NULL) {
            UISetText(label, (const char*)(arg0 + 0x914), 0);
        }
    }
    f32 t = *(f32*)(arg0 + 0x674);
    ExperimentHudSetCountdown(arg0, (s32)t, t < 10.0f);
}

// 0x800B58B8
// Same as Brazier_GetMeter but for the record at +0x67C with the second ratio table.
f32 ArmWrestle_GetMeter(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    if (idx < 0) {
        idx = 0;
    } else if (idx > 3) {
        idx = 3;
    }
    f32 v = lbl_805FE118 * (*(f32*)(arg0 + 0x67C) / lbl_80346268[idx]);
    if (v < lbl_805FE108) {
        return lbl_805FE108;
    }
    if (v > lbl_805FE118) {
        return lbl_805FE118;
    }
    return v;
}

// 0x800B5F20
// Initializes an object: sets its vtable, copies its position into the sub-object, and resets the
// motion state. If arg1 > 0 the object is freed afterwards. Returns arg0.
u8* ArmWrestleArm_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = (void*)lbl_8035E378;
        u8* sub = *(u8**)(arg0 + 0x4);
        *(f32*)(sub + 0x0) = *(f32*)(arg0 + 0x264);
        *(f32*)(sub + 0x4) = *(f32*)(arg0 + 0x268);
        *(f32*)(sub + 0x8) = *(f32*)(arg0 + 0x26C);
        SetSubFlags(*(u8**)(arg0 + 0x4));
        *(f32*)(arg0 + 0x27C) = lbl_805FE178;
        *(f32*)(arg0 + 0x280) = lbl_805FE178;
        *(f32*)(arg0 + 0x284) = lbl_805FE178;
        *(f32*)(arg0 + 0x288) = lbl_805FE17C;
        *(f32*)(arg0 + 0x2C4) = lbl_805FE178;
        *(f32*)(arg0 + 0x2CC) = lbl_805FE178;
        *(f32*)(arg0 + 0x2D0) = lbl_805FE178;
        *(s32*)(arg0 + 0x2B0) = 0;
        *(s32*)(arg0 + 0x2B8) = -1;
        *(s32*)(arg0 + 0x2C0) = -1;
        *(s32*)(arg0 + 0x2F8) = -1;
        *(s32*)(arg0 + 0x2FC) = -1;
        *(s32*)(arg0 + 0x300) = -1;
        *(s32*)(arg0 + 0x2B4) = 0;
        u8* sub2 = *(u8**)(arg0 + 0x4);
        *(f32*)(sub2 + 0xC) = lbl_805FE178;
        *(f32*)(sub2 + 0x10) = *(f32*)(arg0 + 0x280);
        *(f32*)(sub2 + 0x14) = *(f32*)(arg0 + 0x284);
        *(f32*)(sub2 + 0x18) = *(f32*)(arg0 + 0x288);
        SetSubFlags(*(u8**)(arg0 + 0x4));
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x800B60A0
// Resets the object: copies its position (+0x264..) into the node at +4, marks the node dirty and
// clears the motion fields.
void ArmWrestleArm_Reset(u8* arg0) {
    u8* node = *(u8**)(arg0 + 0x4);
    *(f32*)(node + 0x0) = *(f32*)(arg0 + 0x264);
    *(f32*)(node + 0x4) = *(f32*)(arg0 + 0x268);
    *(f32*)(node + 0x8) = *(f32*)(arg0 + 0x26c);
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(f32*)(arg0 + 0x27c) = 0.0f;
    node = *(u8**)(arg0 + 0x4);
    *(f32*)(arg0 + 0x280) = 0.0f;
    *(f32*)(arg0 + 0x284) = 0.0f;
    *(f32*)(arg0 + 0x288) = 1.0f;
    *(f32*)(arg0 + 0x2c4) = 0.0f;
    *(f32*)(arg0 + 0x2cc) = 0.0f;
    *(f32*)(arg0 + 0x2d0) = 0.0f;
    *(s32*)(arg0 + 0x2b0) = 0;
    *(s32*)(arg0 + 0x2b8) = -1;
    *(s32*)(arg0 + 0x2c0) = -1;
    *(s32*)(arg0 + 0x2f8) = -1;
    *(s32*)(arg0 + 0x2fc) = -1;
    *(s32*)(arg0 + 0x300) = -1;
    *(s32*)(arg0 + 0x2b4) = 0;
    *(f32*)(node + 0xc) = 0.0f;
    *(f32*)(node + 0x10) = *(f32*)(arg0 + 0x280);
    *(f32*)(node + 0x14) = *(f32*)(arg0 + 0x284);
    *(f32*)(node + 0x18) = *(f32*)(arg0 + 0x288);
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
}

// 0x800B61C0
// Resets the aim object: copies its position to +0x264, clears the state fields, looks up the
// ray-scene scale, and moves the entity back along its forward vector by that scale.
void ArmWrestleArm_Init(u8* self) {
    u8* pos = *(u8**)(self + 0x4);
    f32 fwd[3];
    f32 scale;
    *(f32*)(self + 0x264) = *(f32*)(pos + 0x0);
    *(f32*)(self + 0x268) = *(f32*)(pos + 0x4);
    *(f32*)(self + 0x26C) = *(f32*)(pos + 0x8);
    scale = lbl_803460D8[Experiment_GetGrade(self)];
    *(f32*)(self + 0x2F4) = scale;
    *(f32*)(self + 0x28C) = 0.0f;
    *(f32*)(self + 0x290) = 1.0f;
    *(f32*)(self + 0x294) = 0.0f;
    *(f32*)(self + 0x298) = 1.0f;
    *(f32*)(self + 0x2A8) = 0.0f;
    *(f32*)(self + 0x2AC) = 0.0f;
    *(f32*)(self + 0x2F0) = 0.0f;
    *(f32*)(self + 0x304) = 0.0f;
    *(s32*)(self + 0x308) = -1;
    *(s32*)(self + 0x2DC) = 0;
    *(s32*)(self + 0x2E0) = 0;
    *(s32*)(self + 0x2E4) = 0;
    *(s32*)(self + 0x2E8) = 0;
    *(s32*)(self + 0x2EC) = 0;
    Quat_GetMatrixAxis(fwd, self + 0x27C);
    pos = *(u8**)(self + 0x4);
    *(f32*)(pos + 0x0) = *(f32*)(self + 0x264) - fwd[0] * scale;
    *(f32*)(pos + 0x4) = *(f32*)(self + 0x268) - fwd[1] * scale;
    *(f32*)(pos + 0x8) = *(f32*)(self + 0x26C) - fwd[2] * scale;
    pos = *(u8**)(self + 0x4);
    *(u32*)(pos + 0x20) |= 0x8000;
    pos = *(u8**)(self + 0x4);
    *(u32*)(pos + 0x20) |= 0x10000000;
    pos = *(u8**)(self + 0x4);
    *(u32*)(pos + 0x20) |= 0x4000;
    pos = *(u8**)(self + 0x4);
    *(u32*)(pos + 0x20) |= 0x10000000;
}

// 0x800B6338
// Marks the list objects at p+0xB0 with bit 0, runs the vtable update at +0x74 with delta, then clears the bits again.
void ArmWrestleArm_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B63F4
// Per-frame update of the two timers at +0x2D4/+0x2D8: when flag +0x2CC or +0x2D0 is set, enters state 3 (timers
// reset), and leaves it (state 0, flags cleared) once a timer exceeds its table limit. Then runs
// ArmWrestleArm_UpdateTilt and advances the clock at +0x304 by dt.
void ArmWrestleArm_UpdateState(u8* arg0, f32 farg0) {
    ArmWrestleArm_UpdateLean(arg0, farg0);
    if (*(f32*)(arg0 + 0x2CC) >= 1.0f || *(f32*)(arg0 + 0x2D0) >= 1.0f) {
        if (*(s32*)(arg0 + 0x2B4) != 3) {
            *(s32*)(arg0 + 0x2B4) = 3;
            *(f32*)(arg0 + 0x2D4) = 0.0f;
            *(f32*)(arg0 + 0x2D8) = 0.0f;
        } else {
            if ((*(f32*)(arg0 + 0x2CC) >= 1.0f && *(f32*)(arg0 + 0x2D4) > lbl_80346098[Experiment_GetGrade(NULL /* stale r3 */)])
                || (*(f32*)(arg0 + 0x2D0) >= 1.0f && *(f32*)(arg0 + 0x2D8) > lbl_80346098[Experiment_GetGrade(NULL /* stale r3 */)])) {
                *(s32*)(arg0 + 0x2B4) = 0;
                *(f32*)(arg0 + 0x2CC) = 0.0f;
                *(f32*)(arg0 + 0x2D0) = 0.0f;
            }
        }
    }
    ArmWrestleArm_UpdateTilt(arg0, farg0);
    *(f32*)(arg0 + 0x304) = *(f32*)(arg0 + 0x304) + farg0;
}

// 0x800B6E48
// Steering/lean state machine (states 0 idle, 1 roll new target, 2 ease toward it) plus the
// direction latch at +0x2B0.
void ArmWrestleArm_UpdateLean(u8* arg0, f32 farg0) {
    s32 state = *(s32*)(arg0 + 0x2B4);
    *(f32*)(arg0 + 0x2A8) = *(f32*)(arg0 + 0x2A8) + farg0;
    *(f32*)(arg0 + 0x2AC) = *(f32*)(arg0 + 0x2AC) + farg0;
    switch (state) {
    case 2: {
        if (*(f32*)(arg0 + 0x2A8) >= lbl_80346038[Experiment_GetGrade(NULL)]) {
            f32 v = *(f32*)(arg0 + 0x29C);
            v = v - (1.5f * v * farg0);
            *(f32*)(arg0 + 0x29C) = v;
            if (v <= 10.0f) {
                *(s32*)(arg0 + 0x2B4) = 0;
                *(f32*)(arg0 + 0x29C) = 0.0f;
                *(f32*)(arg0 + 0x2AC) = 0.0f;
            }
        }
        if (fn_800B66F0(arg0, 1) == 1) {
            f32 v = *(f32*)(arg0 + 0x29C);
            if (v > 0.0f) *(f32*)(arg0 + 0x29C) = v * -1.0f;
        } else if (fn_800B66F0(arg0, 1) == 2) {
            f32 v = *(f32*)(arg0 + 0x29C);
            if (v < 0.0f) *(f32*)(arg0 + 0x29C) = v * -1.0f;
        }
        f32 v = *(f32*)(arg0 + 0x29C);
        if (v > 0.0f) {
            EventSend(gEventMgr, arg0, NULL, 0x82D4D48Fu, 0, 0, 1, 0);
        } else if (v < 0.0f) {
            EventSend(gEventMgr, arg0, NULL, 0x678C8AE2u, 0, 0, 1, 0);
        }
        f32 w = *(f32*)(arg0 + 0x29C);
        if (w > -0.0001f && w < 0.0001f) {
            EventSend(gEventMgr, arg0, NULL, 0xC1CFD89Fu, 0, 0, 1, 0);
        }
        break;
    }
    case 0:
        EventSend(gEventMgr, arg0, NULL, 0xC1CFD89Fu, 0, 0, 1, 0);
        if (*(f32*)(arg0 + 0x2AC) >= lbl_80346048[Experiment_GetGrade(NULL)]) {
            *(s32*)(arg0 + 0x2B4) = 1;
        }
        break;
    case 1: {
        u32 r = RandomU32();
        *(f32*)(arg0 + 0x2A8) = 0.0f;
        *(s32*)(arg0 + 0x2B4) = 2;
        *(f32*)(arg0 + 0x29C) = 20.0f + 20.0f * (2.3283064e-10f * (f32)r);
        break;
    }
    }
    if (*(s32*)(arg0 + 0x2B0) != SteerSide(arg0)) {
        *(s32*)(arg0 + 0x2B0) = SteerSide(arg0);
    }
}

// 0x800B7A64
u8* ArmWrestleHand_Delete(u8* arg0, s32 arg1) {
    u8* h;
    u8* o;

    if (arg0 != NULL) {
        h = *(u8**)(arg0 + 0x268);
        *(u8**)(arg0 + 0x0) = lbl_8035E568;
        if (h != NULL) {
            fn_801B50B0(h, arg0);
            o = *(u8**)(arg0 + 0x4);
            *(s32*)(o + 0x20) |= 1;
            *(void**)(arg0 + 0x268) = NULL;
        }
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800B7BA8
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleHand_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B7C74
// Locks onto target `other` (+0x268): seeds the aim point at +0x274 from the target's slot entry
// if it is still zero, builds the offset vectors and asks fn_801B5420 whether the path is clear.
// On success clears bit 0 of the entity flags and returns 1, else 0.
s32 ArmWrestleHand_LockOnto(u8* self, u8* other, u32 hash) {
    u32 idx;
    u8* tgt;
    u8* tpos;
    u8* mpos;
    u8* ent;
    f32 d[3];
    f32 v[3];
    f32 dz;

    *(u8**)(self + 0x268) = other;
    idx = AttachedEffects_FindRecord(other + 0x94, hash);
    if (*(f32*)(self + 0x274) == 0.0f && *(f32*)(self + 0x278) == 0.0f && *(f32*)(self + 0x27C) == 0.0f) {
        u8* e = *(u8**)(*(u8**)(self + 0x268) + 0x98) + idx * 0xC8;
        *(f32*)(self + 0x274) = *(f32*)(e + 0x5C);
        *(f32*)(self + 0x278) = *(f32*)(e + 0x60);
        *(f32*)(self + 0x27C) = *(f32*)(e + 0x64);
    }
    tgt = *(u8**)(self + 0x268);
    tpos = *(u8**)(tgt + 0x4);
    d[0] = *(f32*)(self + 0x274) - *(f32*)(tpos + 0x0);
    d[1] = *(f32*)(self + 0x278) - *(f32*)(tpos + 0x4);
    dz = *(f32*)(self + 0x27C) - *(f32*)(tpos + 0x8);
    dz = dz - fn_800B7464(tgt);
    d[2] = dz;
    mpos = *(u8**)(self + 0x4);
    ent = *(u8**)(self + 0x98) + *(s32*)(self + 0x26C) * 0xC8;
    v[0] = *(f32*)(ent + 0x5C) - *(f32*)(mpos + 0x0);
    v[1] = *(f32*)(ent + 0x60) - *(f32*)(mpos + 0x4);
    v[2] = *(f32*)(ent + 0x64) - *(f32*)(mpos + 0x8);
    if (fn_801B5420(*(u8**)(self + 0x268), self, *(s32*)(self + 0x270), d, v, 1) == 1) {
        u8* p = *(u8**)(self + 0x4);
        *(u32*)(p + 0x20) &= 0xFFFFFFFEu;
        return 1;
    }
    return 0;
}

// 0x800B8180
// Clears the pending item at +0x28C (sets its object flag), then walks the list at +0xB0
// and sets the flag bit 0x1 on each item's object.
void ArmWrestleMechArm_Reset(u8* arg0) {
    if (*(void**)(arg0 + 0x28C) != NULL) {
        fn_801B50B0(*(void**)(arg0 + 0x28C), arg0);
        u8* sub = *(u8**)(arg0 + 0x4);
        *(u32*)(sub + 0x20) |= 0x1u;
        *(void**)(arg0 + 0x28C) = NULL;
    }
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* item = *(u8**)(node + 0x4);
        u8* next = *(u8**)(node + 0x8);
        if (item != NULL) {
            fn_801B50B0(arg0, item);
            u8* sub = *(u8**)(item + 0x4);
            *(u32*)(sub + 0x20) |= 0x1u;
        }
        node = next;
    }
}

// 0x800B8224
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleMechArm_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B82E0
// Per-frame update: accumulates dt at +0x268, tracks the range (min +0x29C, max +0x2A0, span +0x2A4)
// of the distance between the current and previous entry (0xC8 bytes each, table at +0x98, field
// +0x5C), and fires a stop/start event pair (with the loop sound at +0x2C0) when the current entry's
// value stops/starts changing against the last-seen value at +0x2C8.
void ArmWrestleMechArm_UpdateMotion(u8* arg0, f32 dt) {
    f32 len = 0.0f;
    u8* tbl;
    u8* cur;
    f32 diff;
    f32 d2;
    f32 delta;
    *(f32*)(arg0 + 0x268) = *(f32*)(arg0 + 0x268) + dt;
    tbl = *(u8**)(arg0 + 0x98);
    diff = *(f32*)(tbl + *(s32*)(arg0 + 0x290) * 0xC8 + 0x5C) -
           *(f32*)(tbl + *(s32*)(arg0 + 0x294) * 0xC8 + 0x5C);
    d2 = diff * diff;
    if (!(d2 <= 0.0f)) len = sqrtf(d2);
    len = (f32)fabs(len);
    *(f32*)(arg0 + 0x2AC) = len;
    if (len > *(f32*)(arg0 + 0x2A0)) *(f32*)(arg0 + 0x2A0) = len;
    if (*(f32*)(arg0 + 0x2AC) < *(f32*)(arg0 + 0x29C)) *(f32*)(arg0 + 0x29C) = *(f32*)(arg0 + 0x2AC);
    *(f32*)(arg0 + 0x2A4) = *(f32*)(arg0 + 0x2A0) - *(f32*)(arg0 + 0x29C);
    cur = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x294) * 0xC8;
    delta = *(f32*)(cur + 0x5C) - *(f32*)(arg0 + 0x2C8);
    if (*(u8*)(arg0 + 0x264) != 0) ArmWrestleMechArm_UpdateGauge(arg0, delta);
    if (delta > -0.0001f && delta < 0.0001f) {
        if (*(u8*)(arg0 + 0x2C4) != 0) {
            EnsureVoiceHandle();
            if (SoundVoice_IsActive(*(s32*)(arg0 + 0x2C0)) == 0) {
                EnsureVoiceHandle();
                *(s32*)(arg0 + 0x2C0) = PlaySound(0x52CAA3D4u, 0, 0, 0, 0, 0);
            }
        }
        *(u8*)(arg0 + 0x2C4) = 0;
        SendEventFlagged(arg0, 0x3B28BA37u);
    } else {
        *(u8*)(arg0 + 0x2C4) = 1;
        SendEventFlagged(arg0, 0x0C95C5BFu);
    }
    *(f32*)(arg0 + 0x2C8) = *(f32*)(cur + 0x5C);
    *(f32*)(arg0 + 0x2CC) = *(f32*)(cur + 0x60);
    *(f32*)(arg0 + 0x2D0) = *(f32*)(cur + 0x64);
}

// 0x800B8A68
// Sets the state byte at +0x2E8 and picks an event hash from the arguments, then sends that event
// to the object list at +0xB0 and to the object at +0x28C.
void ArmWrestleMechArm_SetState(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    u32 ev;
    if (arg1 != 0) {
        *(u8*)(arg0 + 0x2E8) = (u8)arg1;
        ev = 0xB79D93B4U;
    } else {
        if (farg0 >= lbl_805FE200) {
            ev = 0x1E7FD221U;
        } else if (farg0 > lbl_805FE1C8) {
            ev = 0xC2689D6BU;
        } else {
            ev = 0x8F4CEA5EU;
        }
    }
    if (arg1 != 0 && *(f32*)(arg0 + 0x2EC) != farg1) {
        *(f32*)(arg0 + 0x2EC) = farg1;
        ev = 0xABB71F82U;
    }
    if (*(u8*)(arg0 + 0x2E8) == 1 && arg1 == 0) {
        *(u8*)(arg0 + 0x2E8) = 0;
        ev = 0x9C12D5FDU;
        *(f32*)(arg0 + 0x2EC) = lbl_805FE1C8;
    }
    if (ev != 0) {
        u8* node = *(u8**)(arg0 + 0xB0);
        while (node != NULL) {
            u8* obj = *(u8**)(node + 0x4);
            if (obj != NULL) {
                u8* sub = *(u8**)(obj + 0x4);
                if (!(*(s32*)(sub + 0x20) & 1)) {
                    *(s32*)(sub + 0x20) |= 1;
                    EventSend(gEventMgr, obj, NULL, ev, 0, 0, 1, 0);
                    sub = *(u8**)(obj + 0x4);
                    *(s32*)(sub + 0x20) &= ~1;
                } else {
                    EventSend(gEventMgr, obj, NULL, ev, 0, 0, 1, 0);
                }
            }
            node = *(u8**)(node + 0x8);
        }
        u8* owner = *(u8**)(arg0 + 0x28C);
        u8* sub2 = *(u8**)(owner + 0x4);
        *(s32*)(sub2 + 0x20) |= 1;
        EventSend(gEventMgr, owner, NULL, ev, 0, 0, 1, 0);
        sub2 = *(u8**)(*(u8**)(arg0 + 0x28C) + 0x4);
        *(s32*)(sub2 + 0x20) &= ~1;
    }
}

// 0x800B8D5C
// Resets the follow state and caches the distance between two world locators at +0x274.
void ArmWrestleLightBase_Init(u8* arg0) {
    *(f32*)(arg0 + 0x28C) = 0.0f;
    *(f32*)(arg0 + 0x290) = 1.0f;
    *(f32*)(arg0 + 0x294) = 0.0f;
    *(f32*)(arg0 + 0x298) = 1.0f;
    *(u8*)(arg0 + 0x2A8) = 1;
    *(u8*)(arg0 + 0x2A9) = 1;
    *(f32*)(arg0 + 0x2AC) = 1.0f;
    *(Locator**)(arg0 + 0x270) = WorldFindLocator(gWorldState, 0x372667E6u);
    u8* b = (u8*)WorldFindLocator(gWorldState, 0xB0381BDCu);
    u8* a = *(u8**)(arg0 + 0x270);
    f32 dx = *(f32*)(a + 0x8) - *(f32*)(b + 0x8);
    f32 dy = *(f32*)(a + 0xC) - *(f32*)(b + 0xC);
    f32 dz = *(f32*)(a + 0x10) - *(f32*)(b + 0x10);
    f32 sq = dz * dz + (dx * dx + dy * dy);
    f32 len = 0.0f;
    if (!(sq <= 0.0f)) len = sqrtf(sq);
    *(f32*)(arg0 + 0x274) = len;
}

// 0x800B8E8C
// Attaches an object to slot arg1 (+0x264 table): looks up the bone-like entry (hash 0x2974C997,
// entries of 0xC8 bytes at +0x98), transforms the zero vector by its matrix (+8..+0x34), hides the
// object and hands the position to fn_801B5510.
void ArmWrestleLightBase_AttachLight(u8* arg0, s32 arg1, u8* arg2) {
    u8* entry = *(u8**)(arg0 + 0x98) + AttachedEffects_FindRecord(arg0 + 0x94, 0x2974C997u) * 0xC8;
    f32 z = lbl_805FE208;
    s32 key = *(s32*)(entry + 0x4);
    *(u8**)(arg0 + arg1 * 4 + 0x264) = arg2;
    f32 px = *(f32*)(entry + 0x2C) + (*(f32*)(entry + 0x20) * z + (*(f32*)(entry + 0x8) * z + *(f32*)(entry + 0x14) * z));
    f32 py = *(f32*)(entry + 0x30) + (*(f32*)(entry + 0x24) * z + (*(f32*)(entry + 0xC) * z + *(f32*)(entry + 0x18) * z));
    f32 pz = *(f32*)(entry + 0x34) + (*(f32*)(entry + 0x28) * z + (*(f32*)(entry + 0x10) * z + *(f32*)(entry + 0x1C) * z));
    ObjSetFlags(arg2, 2, 2, false);
    f32 pos[3];
    pos[0] = px;
    pos[1] = py;
    pos[2] = pz;
    fn_801B5510(arg0, arg2, key, pos, 1);
}

// 0x800B907C
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleLightBase_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B9138
// Moves +0x29C toward the target at +0x2A0 (speed +0x2A4); while they differ, rebuilds the
// quaternion at +0x27C from the owner's Euler angles and the axis, positions the object's
// transform from it, and aligns the orientation. Then fades +0x2AC up or down by +0x2A9 and
// writes it into the +0x44 float of the sub-block at +0x90 of the object in slot +0x278.
void ArmWrestleLightBase_UpdateTurn(u8* arg0, f32 dt) {
    s32 settled = 0;
    f32 diff = *(f32*)(arg0 + 0x29C) - *(f32*)(arg0 + 0x2A0);
    if (diff > lbl_805FE220 && diff < lbl_805FE224) {
        settled = 1;
    }
    if (settled == 0) {
        f32 target = *(f32*)(arg0 + 0x2A0);
        f32 cur = *(f32*)(arg0 + 0x29C);
        f32 step = *(f32*)(arg0 + 0x2A4) * dt;
        if (fabsf(target - cur) < step) {
            *(f32*)(arg0 + 0x29C) = target;
        } else if (target > cur) {
            *(f32*)(arg0 + 0x29C) = cur + step;
        } else {
            *(f32*)(arg0 + 0x29C) = cur - step;
        }
        f32 zero = lbl_805FE208;
        f32 one = lbl_805FE20C;
        *(f32*)(arg0 + 0x27C) = zero;
        u8* owner = *(u8**)(arg0 + 0x270);
        *(f32*)(arg0 + 0x280) = zero;
        *(f32*)(arg0 + 0x284) = zero;
        *(f32*)(arg0 + 0x288) = one;
        Vec3 euler;
        euler.x = *(f32*)(owner + 0x14) * lbl_805FE228;
        euler.y = *(f32*)(owner + 0x18) * lbl_805FE228;
        euler.z = *(f32*)(owner + 0x1C) * lbl_805FE228;
        EulerToQuat((Quat*)(arg0 + 0x27C), &euler);
        Vec3 axis = QuatGetAxisY((const Quat*)(arg0 + 0x28C));
        fn_80146180(arg0 + 0x27C, &axis, *(f32*)(arg0 + 0x29C));
        u8* owner2 = *(u8**)(arg0 + 0x270);
        Vec3 fwd = QuatGetAxisY((const Quat*)(arg0 + 0x27C));
        f32 dist = *(f32*)(arg0 + 0x274);
        f32 px = fwd.x * dist;
        f32 py = fwd.y * dist;
        f32 pz = fwd.z * dist;
        u8* xf = *(u8**)(arg0 + 0x4);
        *(f32*)(xf + 0x0) = px + *(f32*)(owner2 + 0x8);
        *(f32*)(xf + 0x4) = py + *(f32*)(owner2 + 0xC);
        *(f32*)(xf + 0x8) = pz + *(f32*)(owner2 + 0x10);
        XformTouch(*(u8**)(arg0 + 0x4));
        Vec3 dir = Vec3Normalized(QuatGetAxisY((const Quat*)(arg0 + 0x27C)));
        // side = dir x (1, 0, 0)
        f32 side[3];
        side[0] = dir.y * zero - dir.z * zero;
        side[1] = dir.z * one - dir.x * zero;
        side[2] = dir.x * zero - dir.y * one;
        fn_801458B0((f32*)(arg0 + 0x27C), side, &dir.x);
        u8* xf2 = *(u8**)(arg0 + 0x4);
        *(f32*)(xf2 + 0xC) = *(f32*)(arg0 + 0x27C);
        *(f32*)(xf2 + 0x10) = *(f32*)(arg0 + 0x280);
        *(f32*)(xf2 + 0x14) = *(f32*)(arg0 + 0x284);
        *(f32*)(xf2 + 0x18) = *(f32*)(arg0 + 0x288);
        XformTouch(*(u8**)(arg0 + 0x4));
    }
    if (*(s32*)(arg0 + 0x278) != -1) {
        if (*(u8*)(arg0 + 0x2A9) != 0) {
            f32 v = *(f32*)(arg0 + 0x2AC);
            if (v < lbl_805FE20C) {
                *(f32*)(arg0 + 0x2AC) = v + lbl_805FE22C * dt;
            }
            if (*(f32*)(arg0 + 0x2AC) > lbl_805FE20C) {
                *(f32*)(arg0 + 0x2AC) = lbl_805FE20C;
            }
        } else {
            f32 v = *(f32*)(arg0 + 0x2AC);
            if (v > lbl_805FE208) {
                *(f32*)(arg0 + 0x2AC) = v - lbl_805FE22C * dt;
            }
            if (*(f32*)(arg0 + 0x2AC) < lbl_805FE208) {
                *(f32*)(arg0 + 0x2AC) = lbl_805FE208;
            }
        }
        f32 fade = *(f32*)(arg0 + 0x2AC);
        u8* sub = ((u8**)(arg0 + 0x264))[*(s32*)(arg0 + 0x278)];
        sub = *(u8**)(sub + 0x90);
        f32 a = *(f32*)(sub + 0x38);
        f32 b = *(f32*)(sub + 0x3C);
        f32 c = *(f32*)(sub + 0x40);
        *(f32*)(sub + 0x38) = a;
        *(f32*)(sub + 0x3C) = b;
        *(f32*)(sub + 0x40) = c;
        *(f32*)(sub + 0x44) = fade;
    }
}

// 0x800B9548
// Switches the active slot (+0x278): hides the old slot's object (table at +0x264) and shows the new one.
void ArmWrestleLightBase_SetActiveLight(u8* arg0, s32 arg1) {
    s32 old = *(s32*)(arg0 + 0x278);
    if (old != -1) {
        u8* o = *(u8**)(arg0 + old * 4 + 0x264);
        ObjSetFlags(o, 2, 2, false);
    }
    *(s32*)(arg0 + 0x278) = arg1;
    if (arg1 != -1) {
        u8* o = *(u8**)(arg0 + arg1 * 4 + 0x264);
        ObjSetFlags(o, 2, 2, true);
    }
}
}
