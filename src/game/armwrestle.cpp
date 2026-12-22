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

u8*    AudioListeners_Reset(u8* v);                           // 0x80209814

u32    SoundVoice_IsActive(s32 handle);                        // 0x8020A9A8

extern void* gVoiceSfxHandle;           // 0x805FBBAC (voice SFX handle)

extern "C++" void* gEventMgr;        // 0x805FB6C8
}

typedef u8* (*GetRootFn)(u8* obj);          // vtable slot 0xC: the object's flag block (or NULL)

extern "C" {
s32 Entity_AttachToBoneIndex(u8* a, u8* b, s32 c, f32* v, s32 d);          // 0x801B5510

s32 AttachedEffects_FindRecord(u8* p, u32 hash);                             // 0x801EC880

extern f32 lbl_805FE208;           // 0x805FE208 (0.0f)
}

struct ScopedLock { u8 pad[4]; };

extern "C" {
void  ScopedLockCtor(ScopedLock* l);                              // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                   // 0x801F53B0

void  ArmWrestleHand_Init(u8* e, u32 a, u32 b);                             // 0x800B7B08

void  Wrestling_PlayArmExtension(u8* e, u32 a, u32 b, u32 c);                    // 0x800B7F8C

s32   ArmWrestleMechArm_AttachHand(u8* a, u8* b);                                  // 0x800B8624

s32   ArmWrestleMechArm_AttachPart(u8* a, u8* b, u32 hash);                        // 0x800B8708

void  ArmWrestleMechArm_SetSide(u8* e, s32 idx);                                // 0x800B8A3C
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
void*    WorldFindLocator(u8* world, u32 hash);         // 0x8012AA50

f32   ArmWrestleArm_GetPivotDistance(u8* p);                                                  // 0x800B7464

void  Quat_GetMatrixAxis(f32* out, u8* quat);                                     // 0x801455E0

s32   Entity_AttachToBoneWithRotation(u8* a, u8* b, s32 c, f32* d, f32* e, s32 f);            // 0x801B5420

void  Prop_Update(u8* p, f32 delta);                            // 0x8006AADC
}

extern u8 gArmWrestleExperimentVtable[];           // 0x8035E2B8 (vtable)

extern "C" {
void  operator_delete(void* p);                                        // 0x801D426C

void  ExperimentBase_Delete(u8* p, s32 a);                                       // 0x8006FAF4

u8*   ArmWrestle_DeletingDtor(u8* p, s32 del);                                     // 0x800B59A8

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                     // 0x801F6238

u8*   SpikeRecognizer_Delete(u8* p, s32 del);                                     // 0x801F9598

u8*   CyclicRotationRecognizer_Delete(u8* p, s32 del);                                     // 0x801FA048

u8* GameEntity_Delete(u8* p, s32 del);                          // 0x80062CE0

BOOL Entity_Detach(void* unused, u8* obj);                  // 0x801B50B0

extern u8 gEntityArmWrestleHandVtable[];

void  EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);

void  ExperimentBase_Reset(u8* p);

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);

extern f32 lbl_805FE11C;

extern f32 lbl_805FE15C;

extern f32 lbl_80346268[];

extern f32 lbl_805FE108;

extern f32 lbl_805FE118;

void  ArmWrestle_AssignSlotKinds(u8* p);                                           // 0x800B33CC

void  CyclicRotationRecognizer_SetMaxAge(u8* p, f32 v);                                    // 0x801FA0A0

void  AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                   // 0x8020B1C8

u8*   MotionRecognizers_GetList(void);                                            // 0x801B3308

void  PtrListAddUnique(u8* p, u8* q);                                    // 0x801B3310

int   SysSprintf(char* buf, const char* fmt, ...);

void  ArmWrestleHand_Release(u8* p);                                           // 0x800B7B50

void  ArmWrestleLightBase_ReleaseLights(u8* p);                                           // 0x800B9008

void  PtrArray_Remove(u8* p, u8* key);                                  // 0x801B3378

void  Sound_ClearReverb(void* handle, s32 a);                             // 0x8020B1D4

typedef void (*VCallThis)(u8* self);

extern u8  gEntityArmWrestleArmVtable[];   // 0x8035E378 (vtable)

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

s32 ArmWrestleArm_GetAlignedLightKind(u8* p);                                                 // 0x800B66D0

f32 ArmWrestleArm_GetHeight(u8* p);                                                 // 0x800B71A8

f32 ArmWrestleArm_GetGauge2(u8* p);                                                 // 0x800B7380

f32 ArmWrestleArm_GetGauge1(u8* p);                                                 // 0x800B7388

extern f32 lbl_80346258[];              // 0x80346258

extern f32 lbl_80346278[];              // 0x80346278

extern f32 lbl_80346288[];              // 0x80346288
}

typedef f32 (*FnF32Obj)(u8*);

extern "C" {
u32  RandomU32(void);                                                // 0x80143460

s32  ArmWrestleArm_CompareToLight(u8* p, s32 mode);                                   // 0x800B66F0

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
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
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
        *(void**)(arg0 + 0x4) = gArmWrestleExperimentVtable;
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
    CyclicRotationRecognizer_SetMaxAge(arg0 + 0x360, 0.2f);
    CyclicRotationRecognizer_SetMaxAge(arg0 + 0x514, 0.2f);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x1F0);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x2AC);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x360);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x460);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x514);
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
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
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
            Wrestling_PlayArmExtension(obj, kHashConnecter, 0xC0D24151u, 0xE6A2C82Au);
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

    *(u32*)(a + 0x1D8) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x94) + 0x94, 0xE3D96AECu);
    *(u32*)(a + 0x1DC) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x94) + 0x94, 0x58115C13u);
    *(u32*)(a + 0x1E0) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x98) + 0x94, 0xC0D24151u);
    *(u32*)(a + 0x1E4) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x9C) + 0x94, 0xC0D24151u);
    *(u32*)(a + 0x1E8) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x98) + 0x94, 0xE6A2C82Au);
    *(u32*)(a + 0x1EC) = (u32)AttachedEffects_FindRecord(*(u8**)(a + 0x9C) + 0x94, 0xE6A2C82Au);
    for (s32 k = 0; k < 2; k++) ArmWrestleMechArm_SetSide(*(u8**)(a + 0x98 + k * 4), k);
    ArmWrestleHand_LockOnto(*(u8**)(a + 0xA0), *(u8**)(a + 0x94), 0xE3D96AECu);
    ArmWrestleHand_LockOnto(*(u8**)(a + 0xA4), *(u8**)(a + 0x94), 0x58115C13u);
    ArmWrestleMechArm_AttachHand(*(u8**)(a + 0x98), *(u8**)(a + 0xA0));
    ArmWrestleMechArm_AttachHand(*(u8**)(a + 0x9C), *(u8**)(a + 0xA4));
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x98), *(u8**)(a + 0x148), 0x1C928056u);
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x98), *(u8**)(a + 0x14C), 0x8570E657u);
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x98), *(u8**)(a + 0x150), 0x44FE3997u);
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x9C), *(u8**)(a + 0x154), 0x1C928056u);
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x9C), *(u8**)(a + 0x158), 0x8570E657u);
    ArmWrestleMechArm_AttachPart(*(u8**)(a + 0x9C), *(u8**)(a + 0x15C), 0x44FE3997u);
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
// five sub-objects, then calls Sound_ClearReverb(voice SFX handle, 0) (handle created on first use).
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
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1F0);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x2AC);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x360);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x460);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x514);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    Sound_ClearReverb(gVoiceSfxHandle, 0);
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
    if (ArmWrestleArm_GetHeight(*(u8**)(arg0 + 0x94)) > lbl_80346258[n2]) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
    }
    if ((*(f32*)(arg0 + 0x674) > 10.0f || (*(FnF32Obj*)(*(u8**)(arg0 + 4) + 0x64))(arg0) < 100.0f) &&
        *(u8**)(arg0 + 0x94) != NULL) {
        u8* sub = (u8*)(uintptr_t)ArmWrestleArm_GetAlignedLightKind(*(u8**)(arg0 + 0x94));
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
        *(void**)arg0 = (void*)gEntityArmWrestleArmVtable;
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
        if (ArmWrestleArm_CompareToLight(arg0, 1) == 1) {
            f32 v = *(f32*)(arg0 + 0x29C);
            if (v > 0.0f) *(f32*)(arg0 + 0x29C) = v * -1.0f;
        } else if (ArmWrestleArm_CompareToLight(arg0, 1) == 2) {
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
        *(u8**)(arg0 + 0x0) = gEntityArmWrestleHandVtable;
        if (h != NULL) {
            Entity_Detach(h, arg0);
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
// if it is still zero, builds the offset vectors and asks Entity_AttachToBoneWithRotation whether the path is clear.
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
    idx = (u32)AttachedEffects_FindRecord(other + 0x94, hash);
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
    dz = dz - ArmWrestleArm_GetPivotDistance(tgt);
    d[2] = dz;
    mpos = *(u8**)(self + 0x4);
    ent = *(u8**)(self + 0x98) + *(s32*)(self + 0x26C) * 0xC8;
    v[0] = *(f32*)(ent + 0x5C) - *(f32*)(mpos + 0x0);
    v[1] = *(f32*)(ent + 0x60) - *(f32*)(mpos + 0x4);
    v[2] = *(f32*)(ent + 0x64) - *(f32*)(mpos + 0x8);
    if (Entity_AttachToBoneWithRotation(*(u8**)(self + 0x268), self, *(s32*)(self + 0x270), d, v, 1) == 1) {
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
        Entity_Detach(*(void**)(arg0 + 0x28C), arg0);
        u8* sub = *(u8**)(arg0 + 0x4);
        *(u32*)(sub + 0x20) |= 0x1u;
        *(void**)(arg0 + 0x28C) = NULL;
    }
    u8* node = *(u8**)(arg0 + 0xB0);
    while (node != NULL) {
        u8* item = *(u8**)(node + 0x4);
        u8* next = *(u8**)(node + 0x8);
        if (item != NULL) {
            Entity_Detach(arg0, item);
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
    *(Locator**)(arg0 + 0x270) = (Locator*)WorldFindLocator((u8*)gWorldState, 0x372667E6u);
    u8* b = (u8*)(Locator*)WorldFindLocator((u8*)gWorldState, 0xB0381BDCu);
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
// object and hands the position to Entity_AttachToBoneIndex.
void ArmWrestleLightBase_AttachLight(u8* arg0, s32 arg1, u8* arg2) {
    u8* entry = *(u8**)(arg0 + 0x98) + (u32)AttachedEffects_FindRecord(arg0 + 0x94, 0x2974C997u) * 0xC8;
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
    Entity_AttachToBoneIndex(arg0, arg2, key, pos, 1);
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

extern "C" {
u8*    ExperimentBase_Construct(u8* self, s32 type);                // 0x8006FA74 (base ctor, returns self)

void   fn_80075264(u8* p, s32 v);                      // 0x80075264

void   ArmWrestle_Init(u8* p);                             // 0x800B2740

void   ArmWrestleCodeList_Construct(u8* p);                             // 0x800B5990

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                      // 0x801F61AC

u8*    SpikeRecognizer_Construct(u8* p, s32 a4);                     // 0x801F9544

u8*    CyclicRotationRecognizer_Construct(u8* p, s32 a);                      // 0x801F9D3C

extern u8 gScriptCtx[];            // 0x803C4298 (+0x38 = controller)

u32    ArmWrestleLightBase_IsLit(u8* p);                                         // 0x800B9A78

s32   ArmWrestleLightBase_GetKind(u8* obj);                                       // 0x800B964C

void  ArmWrestleLightBase_SetLit(u8* obj, s32 a, s32 b);                         // 0x800B999C

void  ArmWrestleLightBase_SetTargetAngle(u8* obj, f32 a);                                // 0x800B990C

f32   ArmWrestleArm_GetTilt(u8* p);                                         // 0x800B68B8

f64   floor(f64 x);                                         // 0x8033ED6C (MSL floor)

extern f32 lbl_80346218[];                // 0x80346218

extern f32 lbl_803460E8[];                // 0x803460E8

extern f32 lbl_80346148[];                // 0x80346148

extern f32 lbl_80346158[];                // 0x80346158

extern f32 lbl_803461A8[];                // 0x803461A8

extern f32 lbl_803461B8[];                // 0x803461B8

extern f32 lbl_803460F8[];                // 0x803460F8

extern f32 lbl_80346168[];                // 0x80346168

extern f32 lbl_80346178[];                // 0x80346178

extern f32 lbl_803461C8[];                // 0x803461C8

extern f32 lbl_803461D8[];                // 0x803461D8

extern f32 lbl_80346108[];                // 0x80346108

extern f32 lbl_80346188[];                // 0x80346188

extern f32 lbl_80346198[];                // 0x80346198

extern f32 lbl_803461E8[];                // 0x803461E8

extern f32 lbl_803461F8[];                // 0x803461F8
}

typedef void (*VFnMode)(u8* self, s32 mode);

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)
}

extern u8  gEntityArmWrestleMechArmVtable[];          // 0x8035E678 (vtable)

extern u8  gEntityArmWrestleLightVtable[];          // 0x8035E778 (vtable)

extern "C" {
BOOL    PadButtonPressedEdge(s32 button);                                                         // 0x80147554

extern f32 lbl_805FE148;     // 0x805FE148

extern f64 lbl_805FE150;     // 0x805FE150 (double)

extern f32 lbl_805FE158;     // 0x805FE158

extern f32 lbl_805FE170;     // 0x805FE170

void  ArmWrestleArm_UpdateState(u8* p, f32 dt);                              // 0x800B63F4

s32   fn_800B6848(u8* p);                                      // 0x800B6848

s32   ArmWrestleArm_ClassifyGauges(u8* p);                                      // 0x800B6850

f32   ArmWrestleArm_GetUserForce(u8* p);                                      // 0x800B7198

f32   ArmWrestleArm_GetComputerForce(u8* p);                                      // 0x800B71A0

s32   ArmWrestleArm_IsGauge2Full(u8* p);                                      // 0x800B73A0

s32   ArmWrestleArm_IsGauge1Full(u8* p);                                      // 0x800B73D0

void  fn_800B79D8(u8* p, f32 dt);                              // 0x800B79D8

void  fn_800B7C64(u8* p, f32 dt);                              // 0x800B7C64

void  ArmWrestleMechArm_UpdateMotion(u8* child, f32 delta);                       // 0x800B82E0

void  ArmWrestleMechArm_SetState(u8* arg0, s32 arg1, f32 farg0, f32 farg1);   // 0x800B8A68

extern u8  lbl_8035E138[];   // 0x8035E138 (format strings)
}

typedef void (*SlotFn_i)(u8*, s32);

extern "C" {
void  ArmWrestleArm_SetAlignedLightKind(u8* p, s32 v);                                   // 0x800B665C

void  ArmWrestleArm_SetAlignedLightSlot(u8* p, s32 v);                                   // 0x800B66D8

u32   ArmWrestleArm_SetLightSlot(u8* p, u8* slot, s32 idx);                       // 0x800B66E0

void  ArmWrestleArm_SetLightIndex(u8* p, s32 idx, s32 value);                      // 0x800B7428

void  ArmWrestleLightBase_UpdateTurn(u8* obj, f32 dt);                                // 0x800B9138

f32   ArmWrestleLightBase_GetAngle(u8* obj);                                        // 0x800B9914

u32    ArmWrestleLightBase_IsEnabled(u8* obj);                                        // 0x800B998C

extern f32 lbl_805FE130;     // scale applied to the lbl_80346208 table

extern s32 lbl_80346248[];

s32 ArmWrestle_CountHoldSteps(u8* arg0, s32* arg1, f32 t);  // 0x800B4070
}

extern "C" f32 ArmWrestleArm_GetGaugeTotal2(u8* a3);  // 0x800B7390

extern "C" f32 ArmWrestleArm_GetGaugeTotal1(u8* a3);  // 0x800B7398

extern "C" {
void ArmWrestleCodeList_AdvanceSequence(u8* arg0);  // 0x800B5CB0

// Clamped scene level (0..3) from the Experiment_GetGrade getter.
static s32 SceneLevel() {
    s32 v = Experiment_GetGrade(NULL);
    if (v < 0) v = 0;
    else if (v > 3) v = 3;
    return v;
}

// Uniform random in [0, 1).
static f32 RandUnit() {
    return 2.3283064e-10f * (f32)RandomU32();
}
}

// Sends mode 2 through the slot-0x30 virtual of the sub-vtable stored at +0x138.
static void SetObjMode2(u8* obj) {
    (*(VFnMode*)(*(u8**)(obj + 0x138) + 0x30))(obj, 2);
}

extern "C" {
// Clamp a Experiment_GetGrade result to the 0..3 table range.
static s32 ClampIdx3(s32 v) {
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

// Maps the 0..3 index to the button id used by ArmWrestleCodeList_AdvanceSequence.
static s32 ButtonIdForIndex(s32 idx) {
    if (idx == 0) return 0x1089;
    if (idx == 1) return 0x108A;
    if (idx == 2) return 0x109C;
    return 0x109B;
}
}

extern "C" {
// 0x800B2384
// Constructor: base init (type 10), clears the 4 records of 0x14 bytes at +0xBC, builds sub-objects
// at +0x1F0/+0x2AC/+0x360/+0x460/+0x514 and +0x620, clears the float slots, then ArmWrestle_Init.
u8* ArmWrestle_Construct(u8* arg0) {
    u8* e;
    ExperimentBase_Construct(arg0, 0xA);
    *(void**)(arg0 + 0x4) = gArmWrestleExperimentVtable;
    *(f32*)(arg0 + 0x90) = 0.0f;
    *(s32*)(arg0 + 0x94) = 0;
    *(s32*)(arg0 + 0xA8) = 0;
    *(s32*)(arg0 + 0xAC) = 0;
    *(f32*)(arg0 + 0xB0) = 0.0f;
    *(f32*)(arg0 + 0xB4) = 0.0f;
    *(f32*)(arg0 + 0xB8) = 0.0f;
    for (e = arg0 + 0xBC; e < arg0 + 0x10C; e += 0x14) {
        *(s32*)(e + 0x0) = 0;
        *(s32*)(e + 0x4) = 0;
        *(f32*)(e + 0x8) = 0.0f;
        *(f32*)(e + 0xC) = 0.0f;
        *(f32*)(e + 0x10) = 0.0f;
    }
    ScreenspacePositionDetector_Construct(arg0 + 0x1F0, *(s32*)(gScriptCtx + 0x38));
    SpikeRecognizer_Construct(arg0 + 0x2AC, *(s32*)(gScriptCtx + 0x38));
    CyclicRotationRecognizer_Construct(arg0 + 0x360, *(s32*)(gScriptCtx + 0x38));
    SpikeRecognizer_Construct(arg0 + 0x460, *(s32*)(gScriptCtx + 0x38));
    CyclicRotationRecognizer_Construct(arg0 + 0x514, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x614) = 0;
    ArmWrestleCodeList_Construct(arg0 + 0x620);
    *(f32*)(arg0 + 0x674) = 0.0f;
    *(f32*)(arg0 + 0x678) = 0.0f;
    *(f32*)(arg0 + 0x67C) = 0.0f;
    *(f32*)(arg0 + 0x680) = 0.0f;
    *(f32*)(arg0 + 0x704) = 0.0f;
    *(f32*)(arg0 + 0x788) = 0.0f;
    *(f32*)(arg0 + 0x80C) = 0.0f;
    *(f32*)(arg0 + 0x890) = 0.0f;
    *(f32*)(arg0 + 0x994) = 0.0f;
    *(f32*)(arg0 + 0xA24) = 0.0f;
    *(f32*)(arg0 + 0xA28) = 0.0f;
    *(s32*)(arg0 + 0x148) = 0;
    *(s32*)(arg0 + 0x14C) = 0;
    *(s32*)(arg0 + 0x150) = 0;
    *(s32*)(arg0 + 0x154) = 0;
    *(s32*)(arg0 + 0x158) = 0;
    *(s32*)(arg0 + 0x15C) = 0;
    ArmWrestle_Init(arg0);
    fn_80075264(arg0, 0x37A);
    *(s32*)(arg0 + 0x8) = 0x157;
    *(s32*)(arg0 + 0xC) = 0x158;
    *(u32*)(arg0 + 0x30) = 0xAF93C5C3u;
    *(u32*)(arg0 + 0x34) = 0x369A9479u;
    return arg0;
}

// 0x800B387C
// Picks a new slot for the animation record `arg1` (records are 0x14 bytes apart from arg0): by
// the current record kind (0/1/2) it re-rolls two random timer values at +0xB0/+0xB4 from
// difficulty tables, then chooses a free slot (flag +0x160 per slot) at random, avoiding the
// slot returned by ArmWrestle_CountHoldSteps, and updates the slot index at +0xAC.
void ArmWrestle_PickHoldSlot(u8* arg0, s32 arg1) {
    s32 chosen = 0;                  // r27
    f32 a = lbl_80346208[SceneLevel()];
    f32 sum = a + lbl_80346218[SceneLevel()];
    s32 half = (s32)(f32)floor((f64)(50.0f / sum));    // r29
    s32 slots = half * 2 + 1;                                // r26
    u8* rec = arg0 + arg1 * 0x14;                            // r30
    u8* obj = *(u8**)(rec + 0xa8);
    if (obj == NULL) return;

    s32 kind = ArmWrestleLightBase_GetKind(obj);
    if (kind >= 0 && kind <= 2) {
        const f32* cmp;
        const f32* lo0; const f32* hi0;
        const f32* lo1; const f32* hi1;
        if (kind == 0) {
            cmp = lbl_803460E8; lo0 = lbl_80346148; hi0 = lbl_80346158; lo1 = lbl_803461A8; hi1 = lbl_803461B8;
        } else if (kind == 1) {
            cmp = lbl_803460F8; lo0 = lbl_80346168; hi0 = lbl_80346178; lo1 = lbl_803461C8; hi1 = lbl_803461D8;
        } else {
            cmp = lbl_80346108; lo0 = lbl_80346188; hi0 = lbl_80346198; lo1 = lbl_803461E8; hi1 = lbl_803461F8;
        }
        s32 i = SceneLevel();
        f32 chance = 0.0f + 0.99f * RandUnit();
        ArmWrestleLightBase_SetLit(*(u8**)(rec + 0xa8), chance < cmp[i], 0);
        i = SceneLevel();
        s32 j = SceneLevel();
        f32 hi = hi0[j];
        f32 lo = lo0[i];
        *(f32*)(arg0 + arg1 * 0x14 + 0xb0) = lo + ((hi - lo) * RandUnit());
        i = SceneLevel();
        j = SceneLevel();
        hi = hi1[j];
        lo = lo1[i];
        *(f32*)(arg0 + arg1 * 0x14 + 0xb4) = lo + ((hi - lo) * RandUnit());
    }

    if (ArmWrestleLightBase_IsLit(*(u8**)(rec + 0xa8)) != 0 || ArmWrestleLightBase_GetKind(*(u8**)(rec + 0xa8)) == 1) {
        s32 sp8 = 0;
        f32 t = ArmWrestleArm_GetTilt(*(u8**)(arg0 + 0x94));   // f1 is passed straight through to ArmWrestle_CountHoldSteps
        s32 have = ArmWrestle_CountHoldSteps(arg0, &sp8, t);
        if (have != 0) sp8 += half;
        s32 freeCount = 0;
        for (s32 i = 0; i < slots; i++) {
            if (*(s32*)(arg0 + i * 4 + 0x160) == 0) {
                if (ArmWrestleLightBase_GetKind(*(u8**)(rec + 0xa8)) == 0) {
                    if (have == 0 || sp8 != i) freeCount++;
                } else {
                    freeCount++;
                }
            }
        }
        s32 done = 0;
        if (freeCount <= 0) {
            done = 1;
            chosen = *(s32*)(rec + 0xac);
        }
        while (done == 0) {
            chosen = (s32)(RandomU32() % (u32)slots);
            if (*(s32*)(arg0 + chosen * 4 + 0x160) == 0) {
                done = 1;
                if (ArmWrestleLightBase_GetKind(*(u8**)(rec + 0xa8)) == 0 && have != 0 && chosen == sp8) done = 0;
            }
        }
        *(s32*)(arg0 + *(s32*)(rec + 0xac) * 4 + 0x160) = 0;
        *(s32*)(rec + 0xac) = chosen;
        *(s32*)(arg0 + chosen * 4 + 0x160) = 1;
        s32 rel = *(s32*)(rec + 0xac) - half;
        f32 lv = lbl_80346208[SceneLevel()];
        lv += lbl_80346218[SceneLevel()];
        ArmWrestleLightBase_SetTargetAngle(*(u8**)(rec + 0xa8), 0.011111111f * ((f32)rel * lv));
    }
}

// 0x800B4070
// Finds how many whole steps of lbl_80346218 fit in the span from the table at lbl_80346208 for arg0's hit;
// on success writes a signed step count (scaled by the sign of t) to *arg1 and returns 1.
s32 ArmWrestle_CountHoldSteps(u8* arg0, s32* arg1, f32 t) {
    s32 i0 = ClampIdx3(Experiment_GetGrade(arg0));
    f32 f31 = lbl_80346208[i0];
    s32 i1 = ClampIdx3(Experiment_GetGrade((void*)(uintptr_t)i0));
    f32 f3 = lbl_80346218[i1];
    f32 v = (f32)((f64)fabsf(lbl_805FE148 * t) - lbl_805FE150 * (f64)f31);
    s32 count = 0;
    s32 flag = 0;
    if (v <= lbl_805FE108) {
        flag = 1;
    } else {
        while (v > lbl_805FE108) {
            v = v - f3;
            if (v > lbl_805FE108) count++;
            if (v < f31) flag = 1;
            v = v - f31;
        }
    }
    if (flag == 0) return 0;
    f32 sg = lbl_805FE108;
    if (lbl_805FE108 != t) {
        sg = (t >= lbl_805FE108) ? lbl_805FE11C : lbl_805FE158;
    }
    *arg1 = (s32)((f32)count * sg);
    return 1;
}
}

// 0x800B42EC
extern "C" void ArmWrestle_OnIntroExit(void) {
    EventSendTo(gEventMgr, 0x016A38A5, (void*)0, 0xF15918A6, 0, 0);
}

extern "C" {
// 0x800B4664
// Ticks the five hold-slot timers (+0xA8 object, +0xB0 hold timer, +0xB4 release timer), then
// picks the slot whose value is closest to the current target (within the difficulty-scaled
// window) and pushes the per-slot state to the owner's table at +0x94.
void ArmWrestle_UpdateHoldSlots(u8* arg0, f32 dt) {
    for (s32 i = 0; i < 5; i++) {
        u8* s = arg0 + i * 0x14;
        if (*(u8**)(s + 0xA8) == NULL) continue;
        f32 hold = *(f32*)(s + 0xB0);
        if (hold <= lbl_805FE108) {
            f32 rel = *(f32*)(s + 0xB4) - dt;
            *(f32*)(s + 0xB4) = rel;
            if (rel <= lbl_805FE108) ArmWrestle_PickHoldSlot(arg0, i);
            else ArmWrestleLightBase_SetLit(*(u8**)(s + 0xA8), 0, 0);
        } else {
            *(f32*)(s + 0xB0) = hold - dt;
            ArmWrestleLightBase_SetLit(*(u8**)(s + 0xA8), 1, 0);
        }
    }
    u8* tbl = *(u8**)(arg0 + 0x94);
    f32 target = ArmWrestleArm_GetTilt(tbl);
    s32 bestId = -1;
    s32 bestSlot = -1;
    // Experiment_GetGrade argument is a leftover register; the function ignores it.
    s32 level = Experiment_GetGrade(NULL);
    if (level < 0) level = 0;
    else if (level > 3) level = 3;
    f32 best = lbl_805FE130 * lbl_80346208[level];
    for (s32 j = 0; j < 5; j++) {
        u8* s = arg0 + j * 0x14;
        u8* obj = *(u8**)(s + 0xA8);
        if (obj != NULL) {
            ArmWrestleLightBase_UpdateTurn(obj, dt);
            if (ArmWrestleLightBase_IsLit(*(u8**)(s + 0xA8)) != 0) {
                f32 d = (f32)fabs(ArmWrestleLightBase_GetAngle(*(u8**)(s + 0xA8)) - target);
                if (d < best) {
                    best = d;
                    bestId = ArmWrestleLightBase_GetKind(*(u8**)(s + 0xA8));
                    bestSlot = j;
                }
            }
            if (ArmWrestleLightBase_IsEnabled(*(u8**)(s + 0xA8)) != 0 || ArmWrestleLightBase_GetKind(*(u8**)(s + 0xA8)) == 1) {
                ArmWrestleArm_SetLightIndex(*(u8**)(arg0 + 0x94), ArmWrestleLightBase_GetKind(*(u8**)(s + 0xA8)), j);
            }
        }
        ArmWrestleArm_SetLightSlot(*(u8**)(arg0 + 0x94), arg0 + 0xA8 + j * 0x14, j);
    }
    ArmWrestleArm_SetAlignedLightKind(*(u8**)(arg0 + 0x94), bestId);
    ArmWrestleArm_SetAlignedLightSlot(*(u8**)(arg0 + 0x94), bestSlot);
}

// 0x800B4874
// Sends mode 2 to the four objects held at +0xA38, +0xA3C, +0xA40 and +0xA44.
void ArmWrestle_OnGameplayExit(u8* p) {
    SetObjMode2(*(u8**)(p + 0xA38));
    SetObjMode2(*(u8**)(p + 0xA3C));
    SetObjMode2(*(u8**)(p + 0xA40));
    SetObjMode2(*(u8**)(p + 0xA44));
}
}

// 0x800B48FC
extern "C" void ArmWrestle_BeginSuccess(u8* a3) {
    f32 t0 = lbl_805FE108;
    *(f32*)(a3 + 0x8c) = t0;
}

// 0x800B4940
extern "C" void ArmWrestle_BeginFailure(u8* a3) {
    f32 t0 = lbl_805FE108;
    *(f32*)(a3 + 0x8c) = t0;
}

extern "C" {
// 0x800B5478
// Per-frame update of the status HUD: ticks the child widgets, picks the label text for the
// current mode into +0x894 and updates the two icon widgets and the stat line (+0x998).
void ArmWrestle_UpdateStatusHud(u8* arg0, f32 dt) {
#define WSLOT(w, off) (*(SlotFn_i*)(*(u8**)((w) + 0x138) + (off)))
    ArmWrestleArm_UpdateState(*(u8**)(arg0 + 0x94), dt);
    for (s32 i = 0; i < 2; i++) {
        fn_800B7C64(*(u8**)(arg0 + 0xA0 + i * 4), dt);
        ArmWrestleMechArm_UpdateMotion(*(u8**)(arg0 + 0x98 + i * 4), dt);
        for (s32 j = 0; j < 3; j++) {
            fn_800B79D8(*(u8**)(arg0 + 0x148 + i * 0xC + j * 4), dt);
        }
    }
    ArmWrestle_UpdateHoldSlots(arg0, dt);

    u8* w;
    w = *(u8**)(arg0 + 0xA3C); WSLOT(w, 0x30)(w, 2);
    w = *(u8**)(arg0 + 0xA38); WSLOT(w, 0x30)(w, 2);
    w = *(u8**)(arg0 + 0xA44); WSLOT(w, 0x30)(w, 2);
    w = *(u8**)(arg0 + 0xA40); WSLOT(w, 0x30)(w, 2);

    if (fn_800B6848(*(u8**)(arg0 + 0x94)) == 3) {
        f32 val;
        if (ArmWrestleArm_ClassifyGauges(*(u8**)(arg0 + 0x94)) == 1) {
            val = ArmWrestleArm_GetGaugeTotal1(*(u8**)(arg0 + 0x94));
        } else {
            val = ArmWrestleArm_GetGaugeTotal2(*(u8**)(arg0 + 0x94));
        }
        s32 sel = 0;
        if (ArmWrestleArm_ClassifyGauges(*(u8**)(arg0 + 0x94)) == 1) {
            sel = 0;
        } else if (ArmWrestleArm_ClassifyGauges(*(u8**)(arg0 + 0x94)) == 2) {
            sel = 1;
        }
        s32 idx = Experiment_GetGrade(NULL);
        if (idx < 0) idx = 0;
        else if (idx > 3) idx = 3;
        if (sel == 0) {
            SysSprintf((char*)(arg0 + 0x894), (const char*)(lbl_8035E138 + 0xC0), val, lbl_80346098[idx]);
            w = *(u8**)(arg0 + 0xA44); WSLOT(w, 0x2C)(w, 2);
            w = *(u8**)(arg0 + 0xA40); WSLOT(w, 0x30)(w, 2);
        } else {
            SysSprintf((char*)(arg0 + 0x894), (const char*)(lbl_8035E138 + 0xE4), val, lbl_80346098[idx]);
            w = *(u8**)(arg0 + 0xA44); WSLOT(w, 0x30)(w, 2);
            w = *(u8**)(arg0 + 0xA40); WSLOT(w, 0x2C)(w, 2);
        }
    } else {
        if (ArmWrestleArm_CompareToLight(*(u8**)(arg0 + 0x94), 0) == 0) {
            SysSprintf((char*)(arg0 + 0x894), (const char*)(lbl_8035E138 + 0x10C));
            w = *(u8**)(arg0 + 0xA3C); WSLOT(w, 0x2C)(w, 2);
            w = *(u8**)(arg0 + 0xA38); WSLOT(w, 0x2C)(w, 2);
        } else {
            s32 sel = 0;
            if (ArmWrestleArm_CompareToLight(*(u8**)(arg0 + 0x94), 0) == 2) {
                sel = 1;
            } else if (ArmWrestleArm_CompareToLight(*(u8**)(arg0 + 0x94), 0) == 1) {
                sel = 0;
            }
            if (sel == 0) {
                SysSprintf((char*)(arg0 + 0x894), (const char*)(lbl_8035E138 + 0x124));
                w = *(u8**)(arg0 + 0xA3C); WSLOT(w, 0x2C)(w, 2);
                w = *(u8**)(arg0 + 0xA38); WSLOT(w, 0x30)(w, 2);
            } else {
                SysSprintf((char*)(arg0 + 0x894), (const char*)(lbl_8035E138 + 0x140));
                w = *(u8**)(arg0 + 0xA3C); WSLOT(w, 0x30)(w, 2);
                w = *(u8**)(arg0 + 0xA38); WSLOT(w, 0x2C)(w, 2);
            }
        }
    }

    s32 kindA = ArmWrestleArm_IsGauge1Full(*(u8**)(arg0 + 0x94));
    f32 fa = ArmWrestleArm_GetGaugeTotal1(*(u8**)(arg0 + 0x94));
    f32 fb = ArmWrestleArm_GetGauge1(*(u8**)(arg0 + 0x94));
    ArmWrestleMechArm_SetState(*(u8**)(arg0 + 0x98), kindA, fb, fa);
    s32 kindB = ArmWrestleArm_IsGauge2Full(*(u8**)(arg0 + 0x94));
    f32 fc = ArmWrestleArm_GetGaugeTotal2(*(u8**)(arg0 + 0x94));
    f32 fd = ArmWrestleArm_GetGauge2(*(u8**)(arg0 + 0x94));
    ArmWrestleMechArm_SetState(*(u8**)(arg0 + 0x9C), kindB, fd, fc);

    f32 s3 = ArmWrestleArm_GetHeight(*(u8**)(arg0 + 0x94));
    f32 s2 = ArmWrestleArm_GetUserForce(*(u8**)(arg0 + 0x94));
    f32 s1 = ArmWrestleArm_GetComputerForce(*(u8**)(arg0 + 0x94));
    SysSprintf((char*)(arg0 + 0x998), (const char*)(lbl_8035E138 + 0x158), s1, s2, s3);
#undef WSLOT
}

// State 1: clears the code list at +0x4..+0x28 and fills it with random item codes
// (count from a lookup table). State 2: counts +0x2C down by dt.
// 0x800B59E8
void ArmWrestleCodeList_Update(u8* p, f32 dt) {
    s32 kind;
    s32 total;
    s32 i;
    u8* cur;

    ArmWrestleCodeList_AdvanceSequence(p);
    kind = *(s32*)p;
    if (kind == 2) {
        *(f32*)(p + 0x2C) = *(f32*)(p + 0x2C) - dt;
        return;
    }
    if (kind != 1) {
        return;
    }
    *(s32*)p = 2;
    *(s32*)(p + 0x30) = 0;
    for (i = 0x4; i <= 0x28; i += 4) {
        *(s32*)(p + i) = 0;
    }
    total = lbl_80346248[Experiment_GetGrade((void*)2)];
    cur = p;
    for (i = 0; i < total; i++) {
        s32 r = (s32)(RandomU32() & 3);
        s32 code = 0;
        switch (r) {
        case 0: code = 0x1089; break;
        case 1: code = 0x108A; break;
        case 2: code = 0x109C; break;
        case 3: code = 0x109B; break;
        }
        cur += 4;
        *(s32*)cur = code;
    }
}

// Converts the code list at +0x4.. (after the count at +0x30) to a text string at +0x34.
// Each code writes one letter at +0x34 + 2k followed by 0x3E (or 0 for the last).
// 0x800B5B54
void* ArmWrestleCodeList_BuildText(u8* p) {
    s32 count;
    s32 off = 0;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        *(u8*)(p + 0x34 + i) = 0x20;
    }
    count = *(s32*)(p + 0x30);
    if (count < 0xA) {
        u8* entry = p + count * 4;
        s32 wOff = count * 2;
        s32 n;
        for (n = 0xA - count; n > 0; n--) {
            s32 code = *(s32*)(entry + 4);
            u8 ch;
            off = wOff;
            if (code == 0x1089) {
                ch = 0x41;
            } else if (code == 0x108A) {
                ch = 0x42;
            } else if (code == 0x109C) {
                ch = 0x43;
            } else if (code == 0x109B) {
                ch = 0x5A;
            } else {
                *(u8*)(p + wOff + 0x35) = 0;
                return p + 0x34;
            }
            *(u8*)(p + wOff + 0x34) = ch;
            *(u8*)(p + wOff + 0x35) = 0x3E;
            wOff += 2;
            entry += 4;
        }
    }
    *(u8*)(p + off + 0x35) = 0;
    return p + 0x34;
}

// 0x800B5CB0
// Advances the four-step input sequence (state 2): tracks which button ids are held and moves the
// sequence index forward on a match, or resets the state.
void ArmWrestleCodeList_AdvanceSequence(u8* arg0) {
    if (*(s32*)arg0 != 2) return;
    s32 held = 0;
    s32 anyHeld = 0;
    for (s32 r27 = 0; r27 < 4; r27++) {
        s32 id = ButtonIdForIndex(r27);
        if (PadButtonPressedEdge(id + *(s32*)(gScriptCtx + 0x38) * 16)) {
            held = ButtonIdForIndex(r27);
            if (anyHeld == 0) anyHeld = 1;
        }
    }
    if (*(f32*)(arg0 + 0x2C) <= lbl_805FE170) {
        *(s32*)arg0 = 4;
        return;
    }
    if (anyHeld == 0) return;
    s32 idx = *(s32*)(arg0 + 0x30);
    if (held == *(s32*)(arg0 + 4 + idx * 4)) {
        s32 nidx = idx + 1;
        *(s32*)(arg0 + 0x30) = nidx;
        if (nidx >= 10 || *(s32*)(arg0 + 4 + nidx * 4) == 0) {
            *(f32*)(arg0 + 0x2C) = lbl_805FE170;
            *(s32*)arg0 = 3;
        }
    } else {
        *(f32*)(arg0 + 0x2C) = lbl_805FE170;
        *(s32*)arg0 = 4;
    }
}

// 0x800B5E64
// Ctor: base ctor, then vtable and default state (timers at -1, scale 1.0 at +0x288).
void* ArmWrestleArm_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gEntityArmWrestleArmVtable;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x29C) = 0.0f;
    *(f32*)(p + 0x2A0) = 0.0f;
    *(f32*)(p + 0x2A4) = 0.0f;
    *(f32*)(p + 0x2A8) = 0.0f;
    *(f32*)(p + 0x2AC) = 0.0f;
    *(s32*)(p + 0x2B0) = 0;
    *(s32*)(p + 0x2B4) = 0;
    *(s32*)(p + 0x2B8) = -1;
    *(s32*)(p + 0x2C0) = -1;
    *(f32*)(p + 0x2C4) = 0.0f;
    *(f32*)(p + 0x2C8) = 0.0f;
    *(f32*)(p + 0x2CC) = 0.0f;
    *(f32*)(p + 0x2D0) = 0.0f;
    *(f32*)(p + 0x2D4) = 0.0f;
    *(f32*)(p + 0x2D8) = 0.0f;
    *(f32*)(p + 0x2F0) = 0.0f;
    *(f32*)(p + 0x2F4) = 0.0f;
    *(s32*)(p + 0x2F8) = -1;
    *(s32*)(p + 0x2FC) = -1;
    *(s32*)(p + 0x300) = -1;
    return arg0;
}
}

// 0x800B7380
extern "C" f32 ArmWrestleArm_GetGauge2(u8* a3) {
    return *(f32*)(a3 + 0x2D0);
}

// 0x800B7388
extern "C" f32 ArmWrestleArm_GetGauge1(u8* a3) {
    return *(f32*)(a3 + 0x2CC);
}

// 0x800B7390
extern "C" f32 ArmWrestleArm_GetGaugeTotal2(u8* a3) {
    return *(f32*)(a3 + 0x2D8);
}

// 0x800B7398
extern "C" f32 ArmWrestleArm_GetGaugeTotal1(u8* a3) {
    return *(f32*)(a3 + 0x2D4);
}

// 0x800B7400
// Adds f1 * f2 to the float at +0x2D8 and returns the product.
extern "C" f32 ArmWrestleArm_AddGaugeTotal2(u8* a3, f32 f1, f32 f2) {
    f32 product = f1 * f2;
    *(f32*)(a3 + 0x2D8) = *(f32*)(a3 + 0x2D8) + product;
    return product;
}

// 0x800B7414
// Adds f1 * f2 to the float at +0x2D4 and returns the product.
extern "C" f32 ArmWrestleArm_AddGaugeTotal1(u8* a3, f32 f1, f32 f2) {
    f32 product = f1 * f2;
    *(f32*)(a3 + 0x2D4) = *(f32*)(a3 + 0x2D4) + product;
    return product;
}

extern "C" {
// 0x800B7E34
// Ctor: base ctor, then vtable, flag bytes at +0x264, +0x2C4, +0x2E8 and default state.
void* ArmWrestleMechArm_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8*)(p + 0x264) = 1;
    *(u8**)(p + 0x0) = gEntityArmWrestleMechArmVtable;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 1.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(s32*)(p + 0x28C) = 0;
    *(s32*)(p + 0x290) = -1;
    *(s32*)(p + 0x294) = -1;
    *(s32*)(p + 0x298) = -1;
    *(f32*)(p + 0x29C) = 0.0f;
    *(f32*)(p + 0x2A0) = 0.0f;
    *(f32*)(p + 0x2A8) = 0.0f;
    *(f32*)(p + 0x2AC) = 0.0f;
    *(f32*)(p + 0x2B0) = 0.0f;
    *(f32*)(p + 0x2B4) = 0.0f;
    *(f32*)(p + 0x2B8) = 0.0f;
    *(s32*)(p + 0x2BC) = -1;
    *(s32*)(p + 0x2C0) = -1;
    *(u8*)(p + 0x2C4) = 0;
    *(s32*)(p + 0x2E0) = 0;
    *(s32*)(p + 0x2E4) = 1;
    *(u8*)(p + 0x2E8) = 0;
    *(f32*)(p + 0x2EC) = 0.0f;
    return arg0;
}

// 0x800B8C54
// Ctor: base ctor, then vtable and default state (flags at +0x2A8, +0x2A9 set to 1).
void* ArmWrestleLightBase_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gEntityArmWrestleLightVtable;
    *(s32*)(p + 0x278) = 0;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x28C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 0.0f;
    *(f32*)(p + 0x298) = 1.0f;
    *(f32*)(p + 0x29C) = 0.0f;
    *(f32*)(p + 0x2A0) = 0.0f;
    *(f32*)(p + 0x2A4) = 0.0f;
    *(u8*)(p + 0x2A8) = 1;
    *(u8*)(p + 0x2A9) = 1;
    *(f32*)(p + 0x2AC) = 1.0f;
    return arg0;
}
}

#include "revolution.h"

extern "C" {
void  Entity_LinkChild(void* a, void* b, void* c, s32 d);                      // 0x801B737C

void  AttachLink_UpdateChild(void* p);                                               // 0x801B75AC
}

extern f32 lbl_805FE194;

extern f32 lbl_805FE198;

extern f32 lbl_805FE19C;

extern f32 lbl_805FE1A0;

extern f32 lbl_803460A8[];

extern "C" {
void*  ObjAlloc(u32 size);                                         // 0x801D4414

s32    Skeleton_FindBoneByHash(u8* p, s32 key);                                // 0x8018BDE0

void AttachLink_InitWithRotation(u8* self, u8* a, u8* b, s32 idx, f32* pos, f32* e);  // 0x801B7484
}

// 0x800B5990
extern "C" void ArmWrestleCodeList_Construct(u8* a3) {
    f32 t0 = lbl_805FE170;
    *(s32*)(a3 + 0x0) = 0;
    *(f32*)(a3 + 0x2c) = t0;
    *(s32*)(a3 + 0x30) = 0;
}

// 0x800B5B20
extern "C" void ArmWrestleCodeList_Start(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2C) = f1;
    *(s32*)(a3 + 0x0) = 1;
}

// 0x800B5B30
extern "C" void ArmWrestleCodeList_Stop(u8* a3) {
    f32 t0 = lbl_805FE170;
    *(s32*)(a3 + 0x0) = 0;
    *(f32*)(a3 + 0x2c) = t0;
}

// 0x800B5B44
extern "C" f32 ArmWrestleCodeList_GetTimeLeft(u8* a3) {
    return *(f32*)(a3 + 0x2C);
}

// 0x800B5B4C
extern "C" s32 fn_800B5B4C(u8* a3) {
    return *(s32*)(a3 + 0);
}

// 0x800B6328
// Stores a4 at +0x2DC of the entry a5 of the table at a3 and returns that entry's address.
extern "C" u8* ArmWrestleArm_InitLightSlot(u8* a3, u8* a4, s32 a5) {
    u8* entry = a3 + ((u32)a5 << 2);
    *(u8**)(entry + 0x2DC) = a4;
    return entry;
}

extern "C" {
// 0x800B6510
// Drains +0x2F4 by delta = m * farg0, where m is farg1 or, when farg1 is the 0 constant, a table value
// picked by Experiment_GetGrade. Adds delta to +0x2F0 and clamps +0x2F4 at 0.
void ArmWrestleArm_Raise(u8* p, f32 farg0, f32 farg1) {
    f32 m = farg1;
    if (farg1 == lbl_805FE178) {
        m = lbl_803460B8[Experiment_GetGrade(p)];
    }
    f32 delta = m * farg0;
    f32 left = *(f32*)(p + 0x2F4) - delta;
    *(f32*)(p + 0x2F4) = left;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) + delta;
    if (left < lbl_805FE178) {
        *(f32*)(p + 0x2F4) = lbl_805FE178;
    }
}

// 0x800B6598
// Advances the value at +0x2F4 by a ray-table step (scaled by farg0) and clamps +0x2F4 and +0x2F0.
void ArmWrestleArm_Lower(u8* arg0, f32 farg0, f32 farg1) {
    void* r3 = arg0;
    f32 step = farg1;
    if (farg1 == lbl_805FE178) {
        s32 idx = Experiment_GetGrade(r3);
        step = lbl_803460C8[idx];
        r3 = (void*)(uintptr_t)idx;   // the asm passes the index on as r3
    }
    f32 delta = step * farg0;
    *(f32*)(arg0 + 0x2F4) = *(f32*)(arg0 + 0x2F4) + delta;
    *(f32*)(arg0 + 0x2F0) = *(f32*)(arg0 + 0x2F0) - delta;
    s32 idx2 = Experiment_GetGrade(r3);
    if (*(f32*)(arg0 + 0x2F4) > lbl_803460D8[idx2]) {
        s32 idx3 = Experiment_GetGrade((void*)(uintptr_t)idx2);
        *(f32*)(arg0 + 0x2F4) = lbl_803460D8[idx3];
    }
    if (*(f32*)(arg0 + 0x2F0) < lbl_805FE178) {
        *(f32*)(arg0 + 0x2F0) = lbl_805FE178;
    }
}
}

// 0x800B66D0
extern "C" s32 ArmWrestleArm_GetAlignedLightKind(u8* a3) {
    return *(s32*)(a3 + 0x2B8);
}

// 0x800B66D8
extern "C" void ArmWrestleArm_SetAlignedLightSlot(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x2C0) = a4;
}

extern "C" {
// 0x800B66F0
// Scans the 5 slots at +0x2DC for the entry of kind arg1; returns 0 if it is within tolerance of +0x2C4,
// else 1/2 (above/below) when the slot index equals the selected index (+0x2F8/+0x2FC/+0x300 for kind 0/1/2),
// default 1.
s32 ArmWrestleArm_CompareToLight(u8* arg0, s32 arg1) {
    s32 sel = -1;
    switch (arg1) {
    case 0: sel = *(s32*)(arg0 + 0x2F8); break;
    case 1: sel = *(s32*)(arg0 + 0x2FC); break;
    case 2: sel = *(s32*)(arg0 + 0x300); break;
    }
    s32 result = 1;
    u8* slot = arg0;
    s32 i;
    for (i = 0; i < 5; i++) {
        u8** ent = *(u8***)(slot + 0x2DC);
        if (ent != NULL && arg1 == ArmWrestleLightBase_GetKind(*ent)) {
            f32 pos = ArmWrestleLightBase_GetAngle(**(u8***)(slot + 0x2DC));
            result = 0;
            f32 diff = pos - *(f32*)(arg0 + 0x2C4);
            f32 ad = (f32)fabs(diff);
            if (ad < 0.011111111f * lbl_80346208[Experiment_GetGrade(NULL /* stale r3 */)]) {
                result = 0;
            } else if (sel == i) {
                if (diff > 0.0f) {
                    result = 1;
                } else {
                    result = 2;
                }
            }
        }
        slot += 4;
    }
    return result;
}
}

// 0x800B6848
extern "C" s32 fn_800B6848(u8* a3) {
    return *(s32*)(a3 + 0x2B4);
}

// 0x800B68B8
extern "C" f32 ArmWrestleArm_GetTilt(u8* a3) {
    return *(f32*)(a3 + 0x2C4);
}

extern "C" {
// 0x800B68C0
// Adjusts the value at +0x2A0 by the event amount (arg1 2 = add, 1 = subtract), decays it,
// fires a sound on a large jump, and syncs +0x2A4 to it.
void ArmWrestleArm_ApplyUserForce(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg1 == 2) {
        *(f32*)(arg0 + 0x2A0) = *(f32*)(arg0 + 0x2A0) + farg0 * farg1;
    } else if (arg1 == 1) {
        *(f32*)(arg0 + 0x2A0) = *(f32*)(arg0 + 0x2A0) - farg0 * farg1;
    }
    f32 v = *(f32*)(arg0 + 0x2A0);
    v = v - (lbl_805FE194 * v * farg1);
    *(f32*)(arg0 + 0x2A0) = v;
    s32 r0 = 0;
    if (v > lbl_805FE198 && v < lbl_805FE19C) r0 = 1;
    if (r0 != 0) *(f32*)(arg0 + 0x2A0) = lbl_805FE178;

    s32 r3 = ArmWrestleArm_CompareToLight(arg0, 0);
    if (r3 == 0 && *(f32*)(arg0 + 0x2A0) != lbl_805FE178) {
        f32 v2 = *(f32*)(arg0 + 0x2A0);
        s32 idx = Experiment_GetGrade(0);
        v2 = v2 - (farg1 * (v2 * lbl_803460A8[idx]));
        *(f32*)(arg0 + 0x2A0) = v2;
        s32 r0b = 0;
        if (v2 > lbl_805FE198 && v2 < lbl_805FE19C) r0b = 1;
        if (r0b != 0) *(f32*)(arg0 + 0x2A0) = lbl_805FE178;
    }

    f32 a4 = *(f32*)(arg0 + 0x2A4);
    f32 a0 = *(f32*)(arg0 + 0x2A0);
    if ((a4 * a0) < lbl_805FE178 && fabsf(a0 - a4) > lbl_805FE1A0) {
        if (gVoiceSfxHandle == NULL) {
            void* h = MemAllocCounted(1);
            if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
            gVoiceSfxHandle = h;
        }
        PlaySound(0x42A93043U, 0, 0, 0, 0, 1);
    }
    f32 cur = *(f32*)(arg0 + 0x2A0);
    if (fabsf(cur - *(f32*)(arg0 + 0x2A4)) > lbl_805FE1A0) {
        *(f32*)(arg0 + 0x2A4) = cur;
    }
}
}

// 0x800B7198
extern "C" f32 ArmWrestleArm_GetUserForce(u8* a3) {
    return *(f32*)(a3 + 0x2A0);
}

// 0x800B71A0
extern "C" f32 ArmWrestleArm_GetComputerForce(u8* a3) {
    return *(f32*)(a3 + 0x29C);
}

// 0x800B71A8
extern "C" f32 ArmWrestleArm_GetHeight(u8* a3) {
    return *(f32*)(a3 + 0x2F0);
}

// 0x800B7464
extern "C" f32 ArmWrestleArm_GetPivotDistance(u8* a3) {
    return *(f32*)(a3 + 0x2F4);
}

// 0x800B79D8
extern "C" void fn_800B79D8(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x264) = *(f32*)(a3 + 0x264) + f1;
}

// 0x800B7C64
extern "C" void fn_800B7C64(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x264) = *(f32*)(a3 + 0x264) + f1;
}

extern "C" {
// 0x800B8708
// Tests the record named by hash arg2 (position = its translation row at +0x2C..0x34) against arg1; on a hit
// clears bit 0 of arg1's entity flags.
s32 ArmWrestleMechArm_AttachPart(u8* arg0, u8* arg1, u32 arg2) {
    f32 v[3];
    u32 idx = (u32)AttachedEffects_FindRecord(arg0 + 0x94, arg2);
    u8* rec = *(u8**)(arg0 + 0x98) + idx * 0xC8;
    f32 z = 0.0f;
    v[0] = *(f32*)(rec + 0x2C) + (*(f32*)(rec + 0x20) * z + (*(f32*)(rec + 0x8) * z + *(f32*)(rec + 0x14) * z));
    v[1] = *(f32*)(rec + 0x30) + (*(f32*)(rec + 0x24) * z + (*(f32*)(rec + 0xC) * z + *(f32*)(rec + 0x18) * z));
    v[2] = *(f32*)(rec + 0x34) + (*(f32*)(rec + 0x28) * z + (*(f32*)(rec + 0x10) * z + *(f32*)(rec + 0x1C) * z));
    if (Entity_AttachToBoneIndex(arg0, arg1, *(s32*)(rec + 0x4), v, 1) != 0) {
        u8* e = *(u8**)(arg1 + 0x4);
        *(u32*)(e + 0x20) &= 0xFFFFFFFE;
        return 1;
    }
    return 0;
}
}

// 0x800B8A3C
// Stores a4 at +0x2E0. When a4 is 0 the flag at +0x2E4 becomes -1; when it is 1 the flag becomes 1.
extern "C" void ArmWrestleMechArm_SetSide(u8* a3, s32 a4) {
    if (a4 == 0) {
        *(s32*)(a3 + 0x2E4) = -1;
    } else if (a4 == 1) {
        *(s32*)(a3 + 0x2E4) = 1;
    }
    *(s32*)(a3 + 0x2E0) = a4;
}

// 0x800B964C
extern "C" s32 ArmWrestleLightBase_GetKind(u8* a3) {
    return *(s32*)(a3 + 0x278);
}

// 0x800B990C
extern "C" void ArmWrestleLightBase_SetTargetAngle(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2A0) = f1;
}

// 0x800B9914
extern "C" f32 ArmWrestleLightBase_GetAngle(u8* a3) {
    return *(f32*)(a3 + 0x29C);
}

// 0x800B998C
extern "C" u32 ArmWrestleLightBase_IsEnabled(u8* a3) {
    return *(u8*)(a3 + 0x2A8);
}

// 0x800B9994
extern "C" void ArmWrestleLightBase_SetTurnSpeed(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x2A4) = f1;
}

extern "C" {
// 0x800B999C
// Stores the flag byte at +0x2A9 (cleared when the byte at +0x2A8 is 0). When arg2 is set and
// a current entry exists, writes the chosen float (1.0 or 0.0 by the flag) to +0x2AC and to the
// entry's sub-record at +0x44.
void ArmWrestleLightBase_SetLit(u8* arg0, s32 arg1, s32 arg2) {
    f32 v;
    s32 idx;
    u8* rec;
    u8* sub;

    *(u8*)(arg0 + 0x2A9) = (u8)arg1;
    if (*(u8*)(arg0 + 0x2A8) == 0) {
        *(u8*)(arg0 + 0x2A9) = 0;
    }
    if (arg2 == 0) return;

    if (*(u8*)(arg0 + 0x2A9) != 0) {
        v = lbl_805FE20C;
    } else {
        v = lbl_805FE208;
    }
    idx = *(s32*)(arg0 + 0x278);
    if (idx == -1) return;

    *(f32*)(arg0 + 0x2AC) = v;
    rec = *(u8**)(arg0 + 0x264 + idx * 4);
    sub = *(u8**)(rec + 0x90);
    *(f32*)(sub + 0x44) = v;
}
}

// 0x800B9A78
extern "C" u32 ArmWrestleLightBase_IsLit(u8* a3) {
    return *(u8*)(a3 + 0x2A9);
}

extern "C" {
// 0x801B5420
// Tries to start a path/probe effect for object a: the object's vfunc 0x10 yields a lookup source;
// Skeleton_FindBoneByHash(src, c) must be >= 0. Allocates a 0x2C-byte record (flag byte +0x1C = f), then
// AttachLink_InitWithRotation fills it in. Returns 1 when started, 0 otherwise.
s32 Entity_AttachToBoneWithRotation(u8* a, u8* b, s32 c, f32* d, f32* e, s32 f) {
    typedef u8* (*SrcFn)(u8*);
    SrcFn src = *(SrcFn*)(*(u8**)a + 0x10);
    if (src(a) == NULL) {
        return 0;
    }
    if (Skeleton_FindBoneByHash(src(a), c) < 0) {
        return 0;
    }
    u8* rec = (u8*)ObjAlloc(0x2C);
    if (rec == NULL) {
        return 0;
    }
    *(u8*)(rec + 0x1C) = (u8)f;
    AttachLink_InitWithRotation(rec, a, b, Skeleton_FindBoneByHash(src(a), c), d, e);
    return 1;
}

// 0x801B7484
// Sets up a node from a, b with start vector pos (+0x10) and end vector e (+0x20), then finalizes it.
void AttachLink_InitWithRotation(u8* self, u8* a, u8* b, s32 idx, f32* pos, f32* e) {
    if (a == NULL) {
        return;
    }
    Entity_LinkChild(self, a, b, 0);
    *(f32*)(self + 0x10) = pos[0];
    *(f32*)(self + 0x14) = pos[1];
    *(f32*)(self + 0x18) = pos[2];
    *(s32*)(self + 0xC) = idx;
    *(f32*)(self + 0x20) = e[0];
    *(f32*)(self + 0x24) = e[1];
    *(f32*)(self + 0x28) = e[2];
    *(u8*)(self + 0x1D) = 1;
    AttachLink_UpdateChild(self);
}
}

// 0x801FA0A0
extern "C" void CyclicRotationRecognizer_SetMaxAge(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xF8) = f1;
}

extern "C" {
extern u8 lbl_803C6D48[];

extern s32 lbl_803C6D78;

extern s32 lbl_803C6D88;

extern f32 lbl_805FE1CC;
}

extern "C" {
// 0x800B7914
void fn_800B7914(void) {
    f32 x = lbl_805FE178, y = lbl_805FE17C;
    *(f32*)(lbl_803C6D48 + 0x0) = x;
    *(f32*)(lbl_803C6D48 + 0x4) = y;
    *(f32*)(lbl_803C6D48 + 0x8) = x;
}

// 0x800B8C34
void fn_800B8C34(void) {
    *(f32*)((u8*)&lbl_803C6D78 + 0x0) = lbl_805FE1C8;
    *(f32*)((u8*)&lbl_803C6D78 + 0x4) = lbl_805FE1CC;
    *(f32*)((u8*)&lbl_803C6D78 + 0x8) = lbl_805FE1C8;
}

// 0x800B9A80
void fn_800B9A80(void) {
    *(f32*)((u8*)&lbl_803C6D88 + 0x0) = lbl_805FE208;
    *(f32*)((u8*)&lbl_803C6D88 + 0x4) = lbl_805FE20C;
    *(f32*)((u8*)&lbl_803C6D88 + 0x8) = lbl_805FE208;
}
}
