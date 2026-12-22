#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "types.h"
#include "game/part.h"
#include <string.h>
#include "engine/math.h"
#include "game/node_ref.h"
#include "game/clip_ring.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
s32   Experiment_GetGrade(void* ray);                                       // 0x80070458 (ignores its argument)

void  ScopedLockCtor(ScopedLock* l);                                 // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                      // 0x801F53B0

u8*   fn_8006FBDC(void);                                             // 0x8006FBDC

void  fn_800712B4(void);                                             // 0x800712B4

void  fn_800712B8(void);                                             // 0x800712B8

extern const u32 lbl_805FDDC0[];     // 0x805FDDC0 (pickup sound ids)

extern const f32 lbl_80346398[];     // 0x80346398

extern const f32 lbl_803462E8[];     // 0x803462E8

extern const f32 lbl_803463A8[];     // 0x803463A8
}

static const u32 kHashAstralAvatar = 0x64073331u;    // "astral_avatar"

extern "C" {
void*  MemAllocSmall(u32 size);

void   TrackPieceGroups_Build(u8* self, u8* tbl, s32 n);                         // 0x800C2180

extern u8 gWorldState[];                 // 0x803E6D00 (first word: world block pointer)

extern u8 gAstralObstacleList[];
}

extern "C++" s32 gZoneResourceSize;      // 0x805FB94C

static const u32 kHashObstacle01   = 0xC78ADFBEu;  // "astral_obstacle_01A"

static const u32 kHashObstacle02   = 0xECA78C7Du;  // "astral_obstacle_02A"

static const u32 kHashObstacle03   = 0xF5BCBD3Cu;  // "astral_obstacle_03A"

static const u32 kHashObstacle04   = 0xBAFD2BFBu;  // "astral_obstacle_04A"

static const u32 kHashObstacle05   = 0xA3E61ABAu;  // "astral_obstacle_05A"

static const u32 kHashObstacle06   = 0x88CB4979u;  // "astral_obstacle_06A"

typedef void (*ObjVFnArg)(u8* self, s32 a);

typedef void (*VCallIntFn)(void* obj, s32 a);         // vtable +0x14 / +0x18

typedef s32  (*VGetIntFn)(void* obj);                 // vtable +0x34 / +0xBC

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);               // 0x80145EE8
}

static const u32 kHashAstralPickup  = 0xEAE9C331u;  // "astral_pickupA"

static const u32 kHashAstralCurved  = 0x05B0C2D7u;  // "astral_curvedA"

extern "C" {
void    KPADSetPosParam(s32 a, f32 b, f32 c);                    // 0x8027D270

u8*     MotionRecognizers_GetList(void);                                   // 0x801B3308

void    PtrListAddUnique(u8* p, u8* q);                           // 0x801B3310

extern f32  lbl_805FDD18;       // 0x805FDD18 (float constant)

extern f32  lbl_805FDD1C;       // 0x805FDD1C (float constant)

extern f32  lbl_805FDD20;       // 0x805FDD20 (float constant)

extern f32  lbl_805FDD24;       // 0x805FDD24 (float constant)

extern f32  lbl_803462F8[];     // 0x803462F8 (f32 table)

extern u8   gScriptCtx[];     // 0x803C4298 (level info block)

u8*   CameraMode_Construct(u8* arg0, s32 arg1);                          // 0x800DEC78

extern u8 gCIAstralVtable[];           // 0x8035CEF8 (vtable)

extern u8 gRingBufferVector3Vtable[];           // 0x8035CF68 (vtable of the subobject at +0x98)

void  fn_8009C1E8(f32* out, u8* p);                               // 0x8009C1E8

s32   CameraMode_Update(u8* p, f32 dt);                                 // 0x800DECD8

void  Quat_GetMatrixAxis(f32* out, u8* quat);                         // 0x801455E0

void  fn_801458B0(f32* quat, f32* a, f32* b);                     // 0x801458B0

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);               // 0x80145F9C

f64   fn_8033F1F4(f64 x);                                         // 0x8033F1F4 (MSL acos)

u8*     NISCamera_GetProp(u8* p);                                     // 0x800E4BFC

void    fn_800E4CB0(u8* arg0);                                  // 0x800E4CB0

u8*     World_FindObjectKind15(u32 a0);                                    // 0x800E4D7C

void    AnimActor_Update(u8* obj, f32 t);                            // 0x8018A948

u8*     AnimDefFindByHandle(u8* defs, s32 idx);                         // 0x801AC184

extern f32 lbl_803462C8[];          // 0x803462C8 (f32 table, element 0 is also a scalar)

extern f32 lbl_805FDC50;            // 0x805FDC50 (float, 0.0)

void  operator_delete(void* p);                  // 0x801D426C

void  MemFreeSmall(void* p);                     // 0x801D4340

u8*   SphereGraph_Delete(u8* p, s32 del);               // 0x800DE5E4

u8*  GameEntity_Delete(u8* p, s32 del);                                 // 0x80062CE0 (base dtor)

u8*  SpikeRecognizer_Delete(u8* p, s32 del);                                // 0x801F9598

u8*  ScreenspacePositionDetector_Delete(u8* p, s32 del);                                // 0x801F6238
}

extern "C++" u8 gEntityAstralAvatarVtable[];    // 0x8035CBA8 (vtable)

extern "C" {
void  ExperimentBase_Delete(u8* p, s32 a);                                // 0x8006FAF4

u8*   AstralObstacleList_Delete(u8* p, s32 del);                              // 0x8009B2AC

u8* AstralTrack_Delete(u8* arg0, s32 arg1);                              // 0x8009BE68

extern u8  gAstralExperimentVtable[];   // 0x8035C890 (vtable)
}

// Defined in small_800C.cpp without an extern "C" block, so C++ linkage.
extern "C++" u8* ExWorldTrackItem_Delete(u8* p, s32 del);  // 0x800C5EE4

extern "C" {
extern u32 lbl_805FDDC8[];  // 0x805FDDC8, prop state table indexed by state id

BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408

void* fn_8032F028(void* mem, void* ctor, s32 a, s32 size, s32 count);   // 0x8032F028

void* memcpy(void* d, const void* s, size_t n);   // 0x80004338
}

typedef f32 (*GetFloatFn)(void* self);

typedef void (*VecOutFn)(void* out, void* self, f32 t);

extern "C" {
u32     RandomU32(void);                                                                 // 0x80143460

u8*     fn_8009EC0C(u8* a3);                                                             // 0x8009EC0C

void    ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                                                  // 0x801C83AC

void    PtrArray_Remove(u8* p, u8* key);                                                     // 0x801B3378

void    FrameFx_RequestStop(u8* p, s32 h);                                                       // 0x80162990

f32     TrackRing_GetTotalLength(u8* a);                                                              // 0x800C3E84

void    TrackRing_AttachSorted(u8* a, u8* b, f32 c);                                                // 0x800C324C

extern u8  gFrameFx[];   // 0x8040E5F0 (frame effects object)

extern u8  gParticleEffectMgr[];   // 0x8047C760 (effect manager)

void QuatGetForward(Vec3* out, const Quat* q);                              // 0x801454CC

f32 cosf(f32 x);

f32 sinf(f32 x);

void DistanceTrackRing_GetRotationAt(u8* outQuat, u8* pos, f32 t);  // 0x800C597C

extern f32 lbl_805FDC68;  // 10.0

extern f32 lbl_805FDC90;  // 45.0

extern f32 lbl_805FDC94;  // 1/90

extern f32 lbl_805FDC98;  // pi/2

extern f32 lbl_805FDC9C;  // 2.0

extern f32 lbl_805FDCA0;  // 120.0

typedef f32 (*FnF32Obj)(u8*);

typedef void (*FnVecOut)(f32*, u8*, f32);

extern f32 lbl_80346378[];     // 0x80346378 (float table indexed by Experiment_GetGrade)

extern f32 lbl_80346388[];     // 0x80346388 (float table indexed by Experiment_GetGrade)

extern f32 lbl_805FDC5C;       // 0x805FDC5C (0.5)

extern f32 lbl_805FDC7C;       // 0x805FDC7C (1 / 2^32)

extern f32 lbl_805FDC80;       // 0x805FDC80

void  AstralAvatar_UpdateRiftMeter(u8* p, f32 dt);                                    // 0x8009CE40

BOOL  FrameFx_IsLive(u8* p, s32 h);                                     // 0x80162B30

extern f32 lbl_805FDD00;         // 6.0

extern f32 lbl_805FDD28;         // 4.0

extern f32 lbl_805FDD40;

void  StickRead(s32 channel, f32* x, f32* y);                    // 0x80147704

extern f32 lbl_80346338[];  // 0x80346338

extern f32 lbl_80346358[];  // 0x80346358

extern f32 lbl_80346438[];  // 0x80346438

extern f32 lbl_80346448[];  // 0x80346448

extern f32 lbl_80346458[];  // 0x80346458

extern f32 lbl_80346468[];  // 0x80346468

extern s32 lbl_803463B8[];  // 0x803463B8

s32  FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);  // 0x8016195C

extern f32 lbl_805FDD54;

extern f32 lbl_805FDD60;

extern f32 lbl_805FDD64;

extern f32 lbl_805FDD68;

extern f32 lbl_805FDD6C;

extern f32 lbl_805FDD70;

extern f32 lbl_80346318[];

f32 fn_8033F200(f32 a, f32 b);                                                                // 0x8033F200 (fmod)
}

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

void  PlayExperimentSound(void* owner, u32 id, s32 vol);

void  TimedRumble(s32 chan, f32 strength, u32 a2);

s32   AstralAvatar_TestClearance(u8* p, u8* q, f32* out);                      // 0x8009D130

extern f32 lbl_80346328[];      // 0x80346328

extern f32 lbl_80346348[];      // 0x80346348

extern f32 lbl_80346368[];      // 0x80346368

extern f32 lbl_80346498[];      // 0x80346498

extern f32 lbl_803464A8[];      // 0x803464A8

extern f32 lbl_805FDD78;        // 0x805FDD78 (0.0)

extern f32 lbl_805FDDB0;        // 0x805FDDB0 (100000.0)

extern f32 lbl_805FDDB4;        // 0x805FDDB4 (100.0)

extern f32 lbl_805FDDB8;        // 0x805FDDB8 (0.2)
}

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void StopExperimentSound(void*, u32);

extern "C" void app_PlayMusic(u32, f32);

extern f32 lbl_805FDC58;

extern "C" {
void AstralRift_Clear(u8* arg0);  // 0x8009A354

void AstralAvatar_SetParams(u8* p, u8* arg1);  // 0x8009C414

void* AstralRift_FindFollowCamera(u8* p);  // 0x8009A47C

void AstralAvatar_Reset(u8* arg0);  // 0x8009C4EC

void AstralObstacleList_Collect(u8* self);  // 0x8009B320

void AstralPickUp_SetKind(u8* arg0, s32 arg1);  // 0x8009E2AC

void AstralAvatar_UpdateEaseLevel(u8* p, f32 dt);  // 0x8009CBE8
}

// Zone resource block for zone index idx (world block +0x1A4 array, stride gZoneResourceSize).
static inline u8* ZoneRes(s32 idx) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + idx * gZoneResourceSize;
}

// Object and its record (stride 0x40) for combined index i of a zone: first the static list
// (+0x94 entries), then the dynamic one (+0x98 entries).
static inline void ZoneObjAt(u8* res, s32 i, u8** obj, u8** rec) {
    s32 first = *(s32*)(res + 0x94);
    if (i < first) {
        *obj = ((u8**)*(u8**)(res + 0x120))[i];
        *rec = *(u8**)(res + 0x8C) + i * 0x40;
    } else {
        s32 j = i - first;
        *obj = ((u8**)*(u8**)(res + 0x12C))[j];
        *rec = *(u8**)(res + 0x90) + j * 0x40;
    }
}

extern "C" {
// True for the six astral_obstacle_0xA object types.
static inline bool IsAstralObstacle(u32 h) {
    return h == kHashObstacle01 || h == kHashObstacle02 || h == kHashObstacle03 ||
           h == kHashObstacle04 || h == kHashObstacle05 || h == kHashObstacle06;
}
}

// Hamilton product a*b in the engine's operation order.
static inline Quat QuatMulRaw(const Quat& a, const Quat& b) {
    Quat r;
    r.x = ((a.y * b.z) + ((a.w * b.x) + (a.x * b.w))) - (a.z * b.y);
    r.y = (a.z * b.x) + ((a.y * b.w) + ((a.w * b.y) - (a.x * b.z)));
    r.z = (a.z * b.w) + (((a.w * b.z) + (a.x * b.y)) - (a.y * b.x));
    r.w = (((a.w * b.w) - (a.x * b.x)) - (a.y * b.y)) - (a.z * b.z);
    return r;
}

// Flags the scene node (obj+4) as moved/rotated so it gets re-uploaded (four flag ors).
static inline void NodeMarkDirty(u8* obj) {
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
}

static inline u8* ZoneRecord(void) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
}

static inline s32 ZoneEntryCount(void) {
    u8* res = ZoneRecord();
    return *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
}

// Object and flag record of zone entry i (first the static list, then the dynamic one).
static inline void ZoneEntry(s32 i, u8** obj, u8** rec) {
    u8* res = ZoneRecord();
    s32 first = *(s32*)(res + 0x94);
    if (i < first) {
        *obj = ((u8**)*(u8**)(res + 0x120))[i];
        *rec = *(u8**)(res + 0x8C) + i * 0x40;
    } else {
        s32 j = i - first;
        *obj = ((u8**)*(u8**)(res + 0x12C))[j];
        *rec = *(u8**)(res + 0x90) + j * 0x40;
    }
}

// Script object type hash (info at +0x9C, hash at +8), 0 if there is no info block.
static inline u32 ObjTypeHash(u8* obj) {
    u8* info = *(u8**)(obj + 0x9C);
    return info != NULL ? *(u32*)(info + 0x8) : 0;
}

extern "C" {
// Sets the four flag bits the render/update code uses on a sub-object at +0x20.
static void SetSubFlags(u8* sub) {
    *(u32*)(sub + 0x20) |= 0x8000;
    *(u32*)(sub + 0x20) |= 0x10000000;
    *(u32*)(sub + 0x20) |= 0x4000;
    *(u32*)(sub + 0x20) |= 0x10000000;
}

// Sets the four "dirty" flag bits in the transform block's flags word (+0x20), one OR at a time.
static void MarkTransformDirty(u8* obj) {
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}

// Quaternion product r = a * b (x, y, z, w order), in the operation order the game uses.
static void QuatMulXyzw(const f32* a, const f32* b, f32* r) {
    f32 ax = a[0], ay = a[1], az = a[2], aw = a[3];
    f32 bx = b[0], by = b[1], bz = b[2], bw = b[3];
    f32 w = ((aw * bw - ax * bx) - ay * by) - az * bz;
    f32 x = (ay * bz + (aw * bx + ax * bw)) - az * by;
    f32 y = az * bx + (ay * bw + (aw * by - ax * bz));
    f32 z = az * bw + ((aw * bz + ax * by) - ay * bx);
    r[0] = x;
    r[1] = y;
    r[2] = z;
    r[3] = w;
}

// Camera offset behind the orientation q: -p[0x2F8] along the forward vector plus -p[0x2FC]
// along the second axis, times 4, clamped to a length of 6. Writes v[0..2].
static void CameraOffset(u8* p, f32* q, f32* v) {
    f32 axis[3];
    Vec3 fwd;
    Quat_GetMatrixAxis(axis, (u8*)q);
    QuatGetForward(&fwd, (const Quat*)q);
    f32 n1 = -*(f32*)(p + 0x2F8);
    f32 n2 = -*(f32*)(p + 0x2FC);
    f32 x = (fwd.x * n1 + axis[0] * n2) * lbl_805FDD28;
    f32 y = (fwd.y * n1 + axis[1] * n2) * lbl_805FDD28;
    f32 z = (fwd.z * n1 + axis[2] * n2) * lbl_805FDD28;
    f32 len2 = z * z + (x * x + y * y);
    f32 len = lbl_805FDD18;
    if (len2 > lbl_805FDD18) len = sqrtf(len2);
    if (len > lbl_805FDD00) {
        f32 l2 = z * z + (x * x + y * y);
        f32 nx = lbl_805FDD18, ny = lbl_805FDD18, nz = lbl_805FDD18;
        if (l2 != lbl_805FDD18) {
            f32 inv = 1.0f / sqrtf(l2);
            nx = x * inv;
            ny = y * inv;
            nz = z * inv;
        }
        x = nx * lbl_805FDD00;
        y = ny * lbl_805FDD00;
        z = nz * lbl_805FDD00;
    }
    v[0] = x;
    v[1] = y;
    v[2] = z;
}
}

extern "C" {
// 0x80099C84
// Deleting destructor: sets vtable, tears down sub-objects at +0x180 and +0x9C, then frees if del > 0.
u8* AstralRift_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gAstralExperimentVtable;
        AstralRift_Clear(arg0);
        AstralObstacleList_Delete(arg0 + 0x180, -1);
        AstralTrack_Delete(arg0 + 0x9C, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x80099D08
// Astral zone setup: counts the pickup objects, allocates the pickup list, then binds the avatar
// (scaled 5x, handed to AstralAvatar_SetParams), collects the pickups (hidden) and turns the curved
// objects; finally sends flagged helper objects far away.
void AstralRift_SetupZone(u8* arg0) {
    *(s32*)(arg0 + 0x1A0) = 0;
    s32 total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            if (ObjTypeHash(obj) == kHashAstralPickup) *(s32*)(arg0 + 0x1A0) += 1;
        }
    }
    if (*(s32*)(arg0 + 0x1A0) > 0) *(void**)(arg0 + 0x19C) = MemAllocSmall(*(s32*)(arg0 + 0x1A0) * sizeof(void*));

    s32 np = 0;
    total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if (!(*(u32*)(rec + 0x1C) & 0x40) || obj == NULL) continue;
        u32 type = ObjTypeHash(obj);
        if (type == kHashAstralAvatar) {
            *(u8**)(arg0 + 0x198) = obj;
            u8* node = *(u8**)(obj + 4);
            *(f32*)(node + 0) = 0.0f;
            *(f32*)(node + 4) = 0.0f;
            *(f32*)(node + 8) = 0.0f;
            NodeMarkDirty(obj);
            u8* av = *(u8**)(arg0 + 0x198);
            *(f32*)(av + 0x8) = 5.0f;
            *(f32*)(av + 0xC) = 5.0f;
            *(f32*)(av + 0x10) = 5.0f;
            NodeMarkDirty(av);
            AstralAvatar_SetParams(*(u8**)(arg0 + 0x198), arg0);
        } else if (type == kHashAstralPickup) {
            u8** list = *(u8***)(arg0 + 0x19C);
            list[np] = obj;
            *(u32*)(list[np] + 0x15C) |= 0x400000;
            u8* o = (*(u8***)(arg0 + 0x19C))[np];
            ScopedLock sl;
            ScopedLockCtor(&sl);
            (*(VCallIntFn*)(*(u8**)o + 0x18))(o, 0);
            ScopedLockDtor(&sl, -1);
            u8* o2 = (*(u8***)(arg0 + 0x19C))[np];
            np++;
            *(u8*)(o2 + 0x270) = 0;
        } else if (type == kHashAstralCurved) {
            Vec3 axis = { 0.0f, 1.0f, 0.0f };
            Quat r;
            QuatFromAxisAngle(&r, &axis, 0.5f);
            u8* node = *(u8**)(obj + 4);
            Quat a = { *(f32*)(node + 0xC), *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
            Quat m = QuatMulRaw(r, a);
            *(f32*)(node + 0xC)  = m.x;
            *(f32*)(node + 0x10) = m.y;
            *(f32*)(node + 0x14) = m.z;
            *(f32*)(node + 0x18) = m.w;
            NodeMarkDirty(obj);
        }
    }

    total = ZoneEntryCount();
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneEntry(i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x20000) && obj != NULL) {
            (*(VGetIntFn*)(*(u8**)obj + 0xBC))(obj);
            u8* node = *(u8**)(obj + 4);
            *(f32*)(node + 0) = -20.0f;
            *(f32*)(node + 4) = -20.0f;
            *(f32*)(node + 8) = -20.0f;
            NodeMarkDirty(obj);
        }
    }
}

// 0x8009A354
// Resets the state of an object: clears two floats, runs two notify callbacks, frees the item list,
// and clears the three pending item slots.
void AstralRift_Clear(u8* arg0) {
    f32 z = lbl_805FDC50;
    *(f32*)(arg0 + 0x1C0) = z;
    *(f32*)(arg0 + 0x90) = z;
    *(f32*)(arg0 + 0x94) = z;
    ((void (*)(void*))*(void**)(*(u8**)(arg0 + 0x170) + 0x10))(arg0 + 0x9C);
    ((void (*)(void*))*(void**)(*(u8**)(arg0 + 0x18C) + 0x10))(arg0 + 0x180);
    AstralAvatar_Reset(*(u8**)(arg0 + 0x198));
    *(void**)(arg0 + 0x198) = NULL;
    u8* arr = *(u8**)(arg0 + 0x19C);
    if (arr != NULL) {
        for (s32 i = 0; i < *(s32*)(arg0 + 0x1A0); i++) {
            u8* e = *(u8**)(arr + i * 4);
            *(u8*)(e + 0x270) = 0;
        }
        MemFreeSmall(*(void**)(arg0 + 0x19C));
        *(void**)(arg0 + 0x19C) = NULL;
        *(s32*)(arg0 + 0x1A0) = 0;
    }
    *(u8*)(*(u8**)(gScriptCtx + 4) + 0xFC) = 0;
    fn_8009EC0C((u8*)AstralRift_FindFollowCamera(arg0));
    for (s32 i = 0; i < 3; i++) {
        *(s32*)(arg0 + 0x1A4 + i * 4) = 0;
        u8* item = *(u8**)(arg0 + 0x1B0 + i * 4);
        if (item != NULL) {
            ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, item);
            *(void**)(arg0 + 0x1B0 + i * 4) = NULL;
        }
    }
}

// Finds the first object of type 0x11 in the loaded zones (the argument is not read).
// 0x8009A47C
void* AstralRift_FindFollowCamera(u8* p) {
    (void)p;
    u8* found = NULL;
    s32 zone = 0;
    while (zone <= *(s32*)(*(u8**)gWorldState + 0x4) && found == NULL) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* zlist = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 idx = 0;
            s32 off = 0;
            while (idx < *(u8*)(zlist + 0xAC) && found == NULL) {
                u8* e = *(u8**)(*(u8**)(zlist + 0xA8) + off);
                if (*(s32*)(e + 0x8) == 0x11) {
                    found = e;
                }
                idx += 1;
                off += 4;
            }
        }
        zone += 1;
    }
    return found;
}

// 0x8009A548
// Actor setup: when lbl_803462C8[0] > lbl_805FDC50 stores lbl_803462C8[ray index] at +0x8C; runs
// AstralRift_SetupZone and AstralObstacleList_Collect, then sets flags on the child object from World_FindObjectKind15.
void AstralRift_ResetGame(u8* arg0) {
    AstralRift_Clear(arg0);
    void* ray = NULL;  // Experiment_GetGrade ignores its argument
    if (lbl_803462C8[0] > lbl_805FDC50) {
        *(f32*)(arg0 + 0x8C) = lbl_803462C8[Experiment_GetGrade(ray)];
    }
    AstralRift_SetupZone(arg0);
    AstralObstacleList_Collect(arg0 + 0x180);
    // r3 for this call is not set by the asm (AstralObstacleList_Collect returns void), so it is passed as 0.
    u8* p = World_FindObjectKind15(0);
    u8* c = NISCamera_GetProp(p);
    u8* child = AnimDefFindByHandle(*(u8**)(*(u8**)(c + 0x9C) + 0x48), *(s32*)(p + 0x5C));
    *(s32*)(child + 0xC) |= 0x10000;
    *(u8*)(p + 0x54) = 1;
    u8* o = NISCamera_GetProp(p);
    u8* ret = ((u8*(*)(u8*))(*(void**)(*(u8**)o + 0x10)))(o);
    fn_800E4CB0(p);
    AnimActor_Update(ret, lbl_805FDC50);
    u8* q = NISCamera_GetProp(p);
    *(s32*)(q + 0x15C) |= 1;
}
}

// 0x8009A634
extern "C" f32 AstralRift_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0x1C0);
}

// 0x8009A64C
extern "C" void AstralRift_StartMusic(void) {
    app_PlayMusic(0xADA72C85, lbl_805FDC58);
}

// 0x8009A7C0
extern "C" void AstralRift_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x8009A9B0
extern "C" void AstralRift_PlayLoopSound(void) {
    PlayExperimentSound((void*)0, 0x8144FA8F, 0);
}

// 0x8009ABAC
extern "C" void AstralRift_StopLoopSound(void) {
    StopExperimentSound((void*)0, 0x8144FA8F);
}

extern "C" {
// 0x8009AC44
// Spawn timer: counts down the timer at +0x94 (unless the value at [+0x198]+0x3EC is >= 0); when
// it expires, picks the first free slot of the array at +0x19C, rolls its kind against a table
// and, if a position along the path at +0x9C fits, places the slot (position + orientation).
void AstralRift_UpdatePickupSpawn(u8* arg0, f32 dt) {
    f32 pos[3];
    f32 quat[4];

    if (!(*(f32*)(*(u8**)(arg0 + 0x198) + 0x3EC) >= lbl_805FDC50)) {
        *(f32*)(arg0 + 0x94) = *(f32*)(arg0 + 0x94) - dt;
    }
    if (!(*(f32*)(arg0 + 0x94) < lbl_805FDC50)) return;

    u8* slot = NULL;
    s32 i = 0;
    s32 off = 0;
    while (i < *(s32*)(arg0 + 0x1A0) && slot == NULL) {
        u8* cand = *(u8**)(*(u8**)(arg0 + 0x19C) + off);
        if (*(u8*)(cand + 0x270) == 0) {
            slot = cand;
            u32 rnd = RandomU32();
            f32 roll = lbl_805FDC7C * (f32)rnd;
            // the asm calls Experiment_GetGrade with no argument (r3 is leftover)
            f32 limit = lbl_80346378[Experiment_GetGrade(0)];
            AstralPickUp_SetKind(cand, roll < limit ? 0 : 1);
        }
        off += 4;
        i += 1;
    }
    if (slot != NULL) {
        u8* path = arg0 + 0x9C;
        f32 len = TrackRing_GetTotalLength(path);
        u8* tbl = *(u8**)(arg0 + 0x170);
        f32 step = lbl_805FDC80 * len;
        f32 t = (*(f32(**)(u8*))(tbl + 0x20))(path) + step;

        s32 count = *(s32*)(arg0 + 0xF8);
        if (count > 1) {
            u8* q = arg0 + 4;
            u8* cur = NULL;
            s32 k = 1;
            for (s32 left = count - 1; left != 0; left--) {
                if (k == 1) cur = *(u8**)(q + 0xA4);
                f32 a = *(f32*)(cur + 0x264);
                cur = *(u8**)(q + 0xA8);
                if (t < a) {
                    t = lbl_805FDC5C * (a + *(f32*)(cur + 0x264));
                    break;
                }
                q += 4;
                k += 1;
            }
        }
        if (t + step < len) {
            (*(void (**)(f32*, u8*, f32))(tbl + 0x24))(pos, path, t);
            *(f32*)(slot + 0x274) = pos[0];
            *(f32*)(slot + 0x278) = pos[1];
            *(f32*)(slot + 0x27C) = pos[2];
            DistanceTrackRing_GetRotationAt((u8*)quat, path, t);
            *(f32*)(slot + 0x280) = quat[0];
            *(f32*)(slot + 0x284) = quat[1];
            *(f32*)(slot + 0x288) = quat[2];
            *(f32*)(slot + 0x28C) = quat[3];
            TrackRing_AttachSorted(path, slot, t);
        }
    }
    // the asm calls Experiment_GetGrade with no argument (r3 is leftover)
    *(f32*)(arg0 + 0x94) = lbl_80346388[Experiment_GetGrade(0)];
}

// 0x8009AEA0
// Spins three orbiting effect rings: each ring's transform point is moved around the axis of the
// base orientation and its position copied to every sub-entry.
void AstralRift_SpinRings(u8* arg0, f32 dt) {
    f32 pos[3];     // sp68
    f32 axis[3];    // sp48
    u8 quat[16];    // sp58
    Vec3 fwd;       // sp3C
    u8* base = arg0;

    f32 t = lbl_805FDC68 + (*(FnF32Obj*)(*(u8**)(arg0 + 0x170) + 0x20))(arg0 + 0x9C);
    (*(FnVecOut*)(*(u8**)(arg0 + 0x170) + 0x24))(pos, arg0 + 0x9C, t);
    DistanceTrackRing_GetRotationAt(quat, arg0 + 0x9C, t);
    Quat_GetMatrixAxis(axis, quat);
    QuatGetForward(&fwd, (const Quat*)quat);

    f32 angle = *(f32*)(arg0 + 0x1BC) + lbl_805FDC90 * dt;
    *(f32*)(arg0 + 0x1BC) = angle;
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(base + 0x1B0) != 0) {
            u8* tr = *(u8**)(base + 0x1A4);
            f32 a = lbl_805FDC94 * angle;
            *(f32*)(tr + 0x8) = pos[0];
            *(f32*)(tr + 0xC) = pos[1];
            *(f32*)(tr + 0x10) = pos[2];
            f32 c = cosf(lbl_805FDC98 * a);
            f32 cx = axis[0] * c;
            f32 cy = axis[1] * c;
            f32 cz = axis[2] * c;
            f32 s = sinf(lbl_805FDC98 * a);
            f32 sx = fwd.x * s;
            f32 sy = fwd.y * s;
            f32 sz = fwd.z * s;
            tr = *(u8**)(base + 0x1A4);
            *(f32*)(tr + 0x8) = *(f32*)(tr + 0x8) + (sx + cx) * lbl_805FDC9C;
            *(f32*)(tr + 0xC) = *(f32*)(tr + 0xC) + (sy + cy) * lbl_805FDC9C;
            *(f32*)(tr + 0x10) = *(f32*)(tr + 0x10) + (sz + cz) * lbl_805FDC9C;
            tr = *(u8**)(base + 0x1A4);
            u8* list = *(u8**)(base + 0x1B0);
            f32 px = *(f32*)(tr + 0x8);
            f32 py = *(f32*)(tr + 0xC);
            f32 pz = *(f32*)(tr + 0x10);
            u8* slot = list;
            for (s32 k = 0; k < *(s32*)(list + 0xC); k++) {
                u8* e = *(u8**)(slot + 0x14);
                if (e != NULL) {
                    *(f32*)(e + 0x10) = px;
                    *(f32*)(e + 0x14) = py;
                    *(f32*)(e + 0x18) = pz;
                    *(f32*)(e + 0x1C) = lbl_805FDC50;
                }
                slot += 4;
            }
        }
        angle += lbl_805FDCA0;
        base += 4;
    }
}

// 0x8009B320
// Counts the astral obstacles of the second zone into +0x14, allocates the pointer array at +0x10
// and fills it, flagging each (0x400000), running its virtual +0x18 hook and clearing byte +0x270.
void AstralObstacleList_Collect(u8* self) {
    TrackPieceGroups_Build(self, gAstralObstacleList, 6);
    *(s32*)(self + 0x14) = 0;
    u8* res = ZoneRes(1);
    s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneObjAt(ZoneRes(1), i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            if (IsAstralObstacle(type)) *(s32*)(self + 0x14) = *(s32*)(self + 0x14) + 1;
        }
    }
    // original allocates count * 4 (32-bit pointers)
    *(void**)(self + 0x10) = MemAllocSmall(*(s32*)(self + 0x14) * sizeof(u8*));
    res = ZoneRes(1);
    total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
    s32 k = 0;
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneObjAt(ZoneRes(1), i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            if (IsAstralObstacle(type)) {
                u8** arr = (u8**)*(u8**)(self + 0x10);
                arr[k] = obj;
                *(u32*)(arr[k] + 0x15C) |= 0x400000;
                u8* o = ((u8**)*(u8**)(self + 0x10))[k];
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(ObjVFnArg*)(*(u8**)o + 0x18))(o, 0);
                ScopedLockDtor(&lock, -1);
                *(u8*)(((u8**)*(u8**)(self + 0x10))[k] + 0x270) = 0;
                k++;
            }
        }
    }
}

// 0x8009BBCC
// Picks one free entry of the list at +0x10 (count at +0x14), at random, and gives it a new
// position from arg1's method 0xD0 (float) and 0xD8 (vector); then sets its flag bits.
void AstralObstacleList_PlaceRandomFree(u8* arg0, u8* arg1, u8* arg2) {
    s32 count = *(s32*)(arg0 + 0x14);
    s32 freeCount = 0;
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(*(u8**)(arg0 + 0x10) + i * 4);
        if (*(u8*)(e + 0x270) == 0) freeCount++;
    }
    u32 rnd = RandomU32();
    s32 pick = (freeCount > 0) ? (s32)(rnd % (u32)freeCount) : (s32)rnd;
    for (s32 k = 0; k < count; k++) {
        u8* e = *(u8**)(*(u8**)(arg0 + 0x10) + k * 4);
        if (*(u8*)(e + 0x270) != 0) continue;
        if (pick > 0) {
            pick--;
            continue;
        }
        f32 t = (*(GetFloatFn*)(*(u8**)arg1 + 0xD0))(arg1);
        f32 c = TrackRing_GetTotalLength(arg2);
        TrackRing_AttachSorted(arg2, e, t + (c - t));
        f32 tmp[4];
        (*(VecOutFn*)(*(u8**)arg1 + 0xD8))(tmp, arg1, t);
        u8* sub = *(u8**)(e + 0x4);
        *(f32*)(sub + 0xC) = tmp[0];
        *(f32*)(sub + 0x10) = tmp[1];
        *(f32*)(sub + 0x14) = tmp[2];
        *(f32*)(sub + 0x18) = tmp[3];
        SetSubFlags(*(u8**)(e + 0x4));
        return;
    }
}

// 0x8009C384
// Deleting destructor: sets its vtable, runs the helper AstralAvatar_Reset on it, destroys the two
// embedded sub-objects at +0x324 and +0x268, base dtor GameEntity_Delete and frees if del > 0.
u8* AstralAvatar_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)arg0 = gEntityAstralAvatarVtable;
        AstralAvatar_Reset(arg0);
        SpikeRecognizer_Delete(arg0 + 0x324, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0x268, -1);
        GameEntity_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009C414
// Stores the float parameters for the object at p and points its two sub-objects at the
// level info block.
void AstralAvatar_SetParams(u8* p, u8* arg1) {
    KPADSetPosParam(*(s32*)(gScriptCtx + 0x38), lbl_805FDD18, lbl_805FDD1C);
    *(void**)(p + 0x264) = arg1;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x268);
    *(s32*)(p + 0x3BC) = 1;
    *(f32*)(p + 0x3B8) = lbl_805FDD20;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x324);
    u8* ray = *(u8**)(p + 0x4);
    *(f32*)(p + 0x3D8) = *(f32*)(ray + 0xC);
    *(f32*)(p + 0x3DC) = *(f32*)(ray + 0x10);
    *(f32*)(p + 0x3E0) = *(f32*)(ray + 0x14);
    *(f32*)(p + 0x3E4) = *(f32*)(ray + 0x18);
    f32 hit = lbl_803462F8[Experiment_GetGrade(ray)];
    *(f32*)(p + 0x3EC) = lbl_805FDD24;
    *(f32*)(p + 0x3E8) = hit;
    *(u8*)(p + 0x3F0) = 0;
    *(f32*)(p + 0x3F4) = lbl_805FDD1C;
    *(s32*)(p + 0x3F8) = 0;
    *(s32*)(p + 0x3FC) = 0;
    *(s32*)(p + 0x400) = 0;
}

// 0x8009C4EC
// Resets the sub-object transform and flags, rebuilds two matrices, and releases three handles.
void AstralAvatar_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x264) = 0;
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x268);
    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x324);
    *(f32*)(arg0 + 0x3E8) = lbl_805FDD18;
    *(f32*)(arg0 + 0x3EC) = lbl_805FDD24;
    *(u8*)(arg0 + 0x3F0) = 0;
    *(f32*)(arg0 + 0x3F4) = lbl_805FDD1C;
    u8* sub = *(u8**)(arg0 + 0x4);
    *(f32*)(sub + 0xC) = *(f32*)(arg0 + 0x3D8);
    *(f32*)(sub + 0x10) = *(f32*)(arg0 + 0x3DC);
    *(f32*)(sub + 0x14) = *(f32*)(arg0 + 0x3E0);
    *(f32*)(sub + 0x18) = *(f32*)(arg0 + 0x3E4);
    SetSubFlags(*(u8**)(arg0 + 0x4));
    if (*(s32*)(arg0 + 0x3F8) != 0) {
        FrameFx_RequestStop(gFrameFx, *(s32*)(arg0 + 0x3F8));
        *(s32*)(arg0 + 0x3F8) = 0;
    }
    if (*(s32*)(arg0 + 0x3FC) != 0) {
        FrameFx_RequestStop(gFrameFx, *(s32*)(arg0 + 0x3FC));
        *(s32*)(arg0 + 0x3FC) = 0;
    }
    if (*(s32*)(arg0 + 0x400) != 0) {
        FrameFx_RequestStop(gFrameFx, *(s32*)(arg0 + 0x400));
        *(s32*)(arg0 + 0x400) = 0;
    }
}

// 0x8009C618
// Per-frame camera follow for p: while the +0x3F0 flag is set it only waits for the handle at
// +0x3F8 to finish (then releases it). Otherwise it runs the sub-updates, takes the target's
// orientation (turned by -p[0x304] about +Y when the target object has its flag set), places the
// camera object at p+4 (rotation = target * p[0x3D8..], position = target + CameraOffset).
void AstralAvatar_Update(u8* p, f32 dt) {
    f32 cur[4];     // x, y, z, w
    f32 rot[4];
    f32 axis[3];
    f32 pos[3];
    f32 off[3];

    if (*(u8*)(p + 0x3F0) != 0) {
        if (*(s32*)(p + 0x3F8) != 0) {
            if (FrameFx_IsLive(gFrameFx, *(s32*)(p + 0x3F8)) == 0) {
                *(u8*)(p + 0x3F0) = 0;
                *(s32*)(p + 0x3F8) = 0;
                FrameFx_RequestStop(gFrameFx, *(s32*)(p + 0x3FC));
                *(s32*)(p + 0x3FC) = 0;
            }
        }
        return;
    }

    AstralAvatar_UpdateRiftMeter(p, dt);
    if (*(u8*)(p + 0x3F0) == 0) AstralAvatar_UpdateEaseLevel(p, dt);
    fn_8009C1E8(cur, *(u8**)(p + 0x264) + 0x9C);
    u8* tgt = (u8*)AstralRift_FindFollowCamera(*(u8**)(p + 0x264));
    if (tgt != NULL && *(u8*)(tgt + 0x5D) != 0) {
        axis[0] = lbl_805FDD18;
        axis[1] = lbl_805FDD1C;
        axis[2] = lbl_805FDD18;
        QuatFromAxisAngle((Quat*)rot, (const Vec3*)axis, lbl_805FDD40 * -*(f32*)(p + 0x304));
        QuatMulXyzw(cur, rot, cur);
    }
    f32 base[4];
    base[0] = *(f32*)(p + 0x3D8);
    base[1] = *(f32*)(p + 0x3DC);
    base[2] = *(f32*)(p + 0x3E0);
    base[3] = *(f32*)(p + 0x3E4);
    u8* obj = *(u8**)(p + 4);
    f32 q[4];
    QuatMulXyzw(cur, base, q);
    *(f32*)(obj + 0xC) = q[0];
    *(f32*)(obj + 0x10) = q[1];
    *(f32*)(obj + 0x14) = q[2];
    *(f32*)(obj + 0x18) = q[3];
    MarkTransformDirty(*(u8**)(p + 4));

    u8* tobj = *(u8**)(p + 0x264) + 0x9C;
    ClipRingPoint(pos, tobj);
    CameraOffset(p, cur, off);

    obj = *(u8**)(p + 4);
    *(f32*)(obj + 0) = pos[0] + off[0];
    *(f32*)(obj + 4) = pos[1] + off[1];
    *(f32*)(obj + 8) = pos[2] + off[2];
    MarkTransformDirty(*(u8**)(p + 4));
}

// 0x8009CBE8
// Eases the level at +0x3F4 toward 1 (down with a stop/play sound pair when it reaches 1, up otherwise) and
// pushes a stick-driven value to the owner's (+0x264) callback at slot +0x1C of the table at (+0x9C)+0xD4.
void AstralAvatar_UpdateEaseLevel(u8* p, f32 dt) {
    f32 stick[2];  // stick[0] = x (sp 0xC), stick[1] = y (sp 0x8)
    f32 cur = *(f32*)(p + 0x3F4);
    f32 one = lbl_805FDD1C;
    if (cur > one) {
        f32 v = *(f32*)(p + 0x3F4) - dt * lbl_80346338[Experiment_GetGrade(p)];
        f32 out = lbl_805FDD1C;
        if (!(out > v)) out = v;
        *(f32*)(p + 0x3F4) = out;
        if (lbl_805FDD1C == (f32)out) {
            StopExperimentSound(NULL, 0x27B8449Du);
            PlayExperimentSound(NULL, 0xC265C05Fu, 0);
        }
    } else if (cur < one) {
        f32 v = *(f32*)(p + 0x3F4) + dt * lbl_80346358[Experiment_GetGrade(p)];
        f32 out = lbl_805FDD1C;
        if (out >= v) out = v;
        *(f32*)(p + 0x3F4) = out;
    }
    stick[1] = lbl_805FDD18;
    stick[0] = lbl_805FDD18;
    StickRead(*(s32*)(gScriptCtx + 0x38) * 0x10 + 0xE, &stick[0], &stick[1]);
    f32 a = lbl_80346438[Experiment_GetGrade(NULL)];  // r3 leftover from StickRead
    f32 b = lbl_80346438[Experiment_GetGrade(NULL)];  // r3 leftover
    f32 c = lbl_80346448[Experiment_GetGrade(NULL)];  // r3 leftover
    s32 lvl = *(s32*)(*(u8**)(p + 0x264) + 0x17C);
    b = c - b;
    s32 div = lbl_803463B8[Experiment_GetGrade(NULL)];  // r3 leftover
    f32 y = stick[1];
    f32 total = a + b * ((f32)lvl / (f32)div);
    if (y > lbl_805FDD18) {
        y = y * lbl_80346458[Experiment_GetGrade(NULL)];  // r3 leftover
    } else {
        y = y * lbl_80346468[Experiment_GetGrade(NULL)];  // r3 leftover
    }
    u8* obj = *(u8**)(p + 0x264) + 0x9C;
    total = (total + y) * *(f32*)(p + 0x3F4);
    (*(void (**)(u8*, f32))(*(u8**)(obj + 0xD4) + 0x1C))(obj, total * dt);
}

// 0x8009D710
// Sets the flag at 0x3F0 and builds two effect parameter blocks from a ray-scene lookup.
void AstralAvatar_BeginEffectWait(u8* arg0) {
    f32 vecA[7];  // stack 0x30..0x48
    f32 vecB[6];  // stack 0x18..0x2C (last slot is an integer 1)
    f32 t;

    *(u8*)(arg0 + 0x3F0) = 1;
    vecA[0] = lbl_805FDD60;
    vecA[1] = lbl_805FDD18;
    vecA[2] = lbl_805FDD18;
    vecA[3] = lbl_805FDD1C;
    vecA[4] = lbl_805FDD1C;
    t = lbl_80346318[Experiment_GetGrade(arg0)];
    vecA[5] = lbl_805FDD20 * t;
    vecA[6] = lbl_805FDD64 * t;
    *(s32*)(arg0 + 0x3F8) = FrameFx_StartEffect(gFrameFx, 4, 0, vecA);

    vecB[0] = lbl_805FDD1C;
    vecB[1] = lbl_805FDD54;
    vecB[2] = lbl_805FDD68;
    vecB[3] = lbl_805FDD6C;
    vecB[4] = lbl_805FDD70;
    *(s32*)&vecB[5] = 1;
    *(s32*)(arg0 + 0x3FC) = FrameFx_StartEffect(gFrameFx, 0xD, 1, vecB);
    *(f32*)(arg0 + 0x3F4) = lbl_805FDD1C;
}

// 0x8009D880
// Deleting destructor: ExWorldTrackItem_Delete on arg0, frees arg0 when arg1 > 0.
u8* AstralObstacle_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        ExWorldTrackItem_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009DF34
// Applies one hit of the experiment to the current object: nudges the +0x1C0 meter (clamped to
// 0..100) by a table value picked from Experiment_GetGrade, and either rumbles and signals the object
// (when AstralAvatar_TestClearance reports a clear result) or plays the failure sounds and stores a table value at +0x3F4.
void AstralObstacle_ApplyResult(u8* arg0) {
    f32 out;
    u8* p = fn_8006FBDC();
    u8* o = *(u8**)(p + 0x198);

    out = lbl_805FDDB0;
    if (AstralAvatar_TestClearance(o, arg0, &out) != 0) {
        f32 d = lbl_80346498[Experiment_GetGrade(0)];
        if (d > lbl_805FDD78) {
            fn_800712B8();
        } else if (d < lbl_805FDD78) {
            fn_800712B4();
        }
        f32 v = *(f32*)(p + 0x1C0) + d;
        f32 r;
        if (v < lbl_805FDD78) {
            r = lbl_805FDD78;
        } else if (v > lbl_805FDDB4) {
            r = lbl_805FDDB4;
        } else {
            r = v;
        }
        *(f32*)(p + 0x1C0) = r;
        TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FDDB8, 4);
        EventSend(gEventMgr, o, NULL, 0x603649F2u, 0, 0, 1, 0);
        AstralAvatar_BeginEffectWait(o);
    } else {
        f32 d = lbl_803464A8[Experiment_GetGrade(0)];
        if (d > lbl_805FDD78) {
            fn_800712B8();
        } else if (d < lbl_805FDD78) {
            fn_800712B4();
        }
        f32 v = *(f32*)(p + 0x1C0) + d;
        f32 r;
        if (v < lbl_805FDD78) {
            r = lbl_805FDD78;
        } else if (v > lbl_805FDDB4) {
            r = lbl_805FDDB4;
        } else {
            r = v;
        }
        *(f32*)(p + 0x1C0) = r;
        PlayExperimentSound(NULL, 0xEFDBA405u, 0);
        if (out < lbl_80346368[Experiment_GetGrade(0)]) {
            *(f32*)(o + 0x3F4) = lbl_80346348[Experiment_GetGrade(0)];
        } else {
            PlayExperimentSound(NULL, 0x2A2C19C0u, 0);
            PlayExperimentSound(NULL, 0x27B8449Du, 0);
            *(f32*)(o + 0x3F4) = lbl_80346328[Experiment_GetGrade(0)];
        }
    }
}

// 0x8009E1D4
// Deleting destructor: ExWorldTrackItem_Delete on arg0, frees arg0 when arg1 > 0.
u8* AstralPickUp_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        ExWorldTrackItem_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009E2AC
// Stores the state index at +0x29C and moves the prop to its table state when it differs.
void AstralPickUp_SetKind(u8* arg0, s32 arg1) {
    u32 temp_r31;

    temp_r31 = lbl_805FDDC8[arg1];
    *(s32*)(arg0 + 0x29C) = arg1;
    if (temp_r31 != (u32)GetPropCurrentState((u32)(uintptr_t)arg0)) {
        SetPropState(arg0, temp_r31, 0);
    }
}

// 0x8009E308
// Bobbing/spinning motion of the attached transform while the manager's value at +0x3EC is negative;
// otherwise clears the active flag (bit 0 of +0x15C).
void AstralPickUp_UpdateMotion(u8* p, f32 dt) {
    u8* mgr = fn_8006FBDC();
    f32 gate = *(f32*)(*(u8**)(mgr + 0x198) + 0x3EC);
    if (!(gate >= 0.0f)) {
        f32 offX = 0.0f;
        f32 offY = 0.0f;
        f32 offZ = 0.0f;
        *(u32*)(p + 0x15C) = *(u32*)(p + 0x15C) | 1;
        *(f32*)(p + 0x290) = *(f32*)(p + 0x290) + dt;
        f32 per = *(f32*)(p + 0x294);
        f32 ph = fn_8033F200(*(f32*)(p + 0x290), per) / *(f32*)(p + 0x294);
        offX = sinf(1.5707964f * (0.63661975f * (6.2831855f * ph))) * (0.75f * 6.0f);
        f32 half = 0.5f * *(f32*)(p + 0x294);
        f32 ph2 = fn_8033F200(*(f32*)(p + 0x290), half) / (0.5f * *(f32*)(p + 0x294));
        offZ = sinf(1.5707964f * (0.63661975f * (6.2831855f * ph2))) * (0.2f * 6.0f);
        f32 px = *(f32*)(p + 0x274) + offX;
        f32 py = *(f32*)(p + 0x278) + offY;
        f32 pz = *(f32*)(p + 0x27C) + offZ;
        u8* xf = *(u8**)(p + 4);
        *(f32*)(xf + 0) = px;
        *(f32*)(xf + 4) = py;
        *(f32*)(xf + 8) = pz;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x8000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x4000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;

        *(f32*)(p + 0x298) = *(f32*)(p + 0x298) + 15.0f * dt;
        Vec3 axis;
        axis.x = 0.0f;
        axis.y = 0.0f;
        axis.z = 1.0f;
        Quat spin;
        QuatFromAxisAngle(&spin, &axis, 0.63661975f * *(f32*)(p + 0x298));

        // rot = base * spin, base quaternion at +0x280 (x, y, z, w)
        f32 bw = *(f32*)(p + 0x28C);
        f32 bx = *(f32*)(p + 0x280);
        f32 by = *(f32*)(p + 0x284);
        f32 bz = *(f32*)(p + 0x288);
        xf = *(u8**)(p + 4);
        f32 qx = (by * spin.z) + ((bw * spin.x) + (bx * spin.w)) - (bz * spin.y);
        f32 qy = (bz * spin.x) + ((by * spin.w) + ((bw * spin.y) - (bx * spin.z)));
        f32 qz = (bz * spin.w) + (((bw * spin.z) + (bx * spin.y)) - (by * spin.x));
        f32 qw = (((bw * spin.w) - (bx * spin.x)) - (by * spin.y)) - (bz * spin.z);
        *(f32*)(xf + 0xC) = qx;
        *(f32*)(xf + 0x10) = qy;
        *(f32*)(xf + 0x14) = qz;
        *(f32*)(xf + 0x18) = qw;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x8000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x4000;
        xf = *(u8**)(p + 4);
        *(u32*)(xf + 0x20) = *(u32*)(xf + 0x20) | 0x10000000;
        return;
    }
    *(u32*)(p + 0x15C) = *(u32*)(p + 0x15C) & ~1u;
}

// 0x8009E600
// Astral avatar picked up a pickup (kind at +0x29C: 0 = energy, 1 = health): plays the sound,
// deactivates the pickup, then adds the table amount to the player's stat (clamped) and records the pickup.
void AstralPickUpCollisionCallback(void* a0, void* a1) {
    u8* pickup = (u8*)a0;
    u8* other = *(u8**)((u8*)a1 + 0x9C);
    s32 id = 0;
    if (other != NULL) id = *(s32*)(other + 8);
    if ((u32)id != kHashAstralAvatar) return;

    PlayExperimentSound(NULL, lbl_805FDDC0[*(s32*)(pickup + 0x29C)], 0);
    *(u8*)(pickup + 0x270) = 0;
    *(u8*)(pickup + 0x268) = 1;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(void (**)(u8*, s32))(*(u8**)pickup + 0x18))(pickup, 0);
    ScopedLockDtor(&lock, -1);

    u8* player = fn_8006FBDC();
    s32 kind = *(s32*)(pickup + 0x29C);
    if (kind == 0) {
        f32 amount = lbl_80346398[Experiment_GetGrade(NULL)];
        u8* stats = *(u8**)(player + 0x198);
        f32 v = *(f32*)(stats + 0x3E8) + amount;
        f32 limit = lbl_803462E8[Experiment_GetGrade(NULL)];
        f32 result;
        if (0.0f < limit) {
            if (v < 0.0f) {
                result = 0.0f;
            } else {
                result = v > limit ? limit : v;
            }
        } else {
            if (v < limit) {
                result = limit;
            } else {
                result = v > 0.0f ? 0.0f : v;
            }
        }
        *(f32*)(stats + 0x3E8) = result;
    } else if (kind == 1) {
        f32 amount = lbl_803463A8[Experiment_GetGrade(NULL)];
        if (amount > 0.0f) {
            fn_800712B8();
        } else if (amount < 0.0f) {
            fn_800712B4();
        }
        f32 v = *(f32*)(player + 0x1C0) + amount;
        f32 result;
        if (v < 0.0f) {
            result = 0.0f;
        } else {
            result = v > 100.0f ? 100.0f : v;
        }
        *(f32*)(player + 0x1C0) = result;
    }
    s32 k = *(s32*)(pickup + 0x29C);
    *(s32*)(player + 0x98) = k;
    *(f32*)(player + 0x90) = (k != -1) ? 3.0f : -1.0f;
}

// 0x8009E818
// Constructor: base init with kind 0x11, sets the vtables and clears the fields.
void AstralFollowCamera_Construct(u8* p) {
    CameraMode_Construct(p, 0x11);
    *(void**)p = gCIAstralVtable;
    *(s32*)(p + 0x58) = 0;
    *(void**)(p + 0x98) = gRingBufferVector3Vtable;
    *(s32*)(p + 0x9C) = 0;
    *(s32*)(p + 0xA0) = 0;
    *(s32*)(p + 0xA4) = 0;
    *(s32*)(p + 0xA8) = 0;
    *(s32*)(p + 0xAC) = 0;
    *(s32*)(p + 0xB0) = 1;
}

// 0x8009E8E4
// Deleting destructor: resets the vtables of the object at p, frees the buffers it owns, runs
// the base destructor on the subobject at +0xC, and frees p when del > 0. Returns p.
u8* AstralFollowCamera_Delete(u8* p, s32 del) {
    if (p != 0) {
        *(void**)(p + 0x0) = (void*)gCIAstralVtable;
        *(s32*)(p + 0x58) = 0;
        *(u8*)(*(u8**)(gScriptCtx + 0x4) + 0xFC) = 0;
        if (p + 0x98 != 0) {
            u8* q = *(u8**)(p + 0x9C);
            *(void**)(p + 0x98) = (void*)gRingBufferVector3Vtable;
            if (q != 0) {
                MemFreeSmall(q - 0x10);
            }
            *(void**)(p + 0x9C) = 0;
            if (*(u8**)(p + 0xA0) != 0) {
                MemFreeSmall(*(u8**)(p + 0xA0));
                *(void**)(p + 0xA0) = 0;
            }
            *(s32*)(p + 0xA4) = 0;
        }
        SphereGraph_Delete(p + 0xC, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x8009E9C0
// Attaches the camera target arg1 (+0x58): if the byte at +0x5C is set, clears bit 1 on the
// flags of arg1 attachment (+0x198) and its record, else sets it. Resets the six 3-float
// rows at +0x60..+0x94 (identity-like: w = 1 in rows 4 and 6) and allocates the 5-entry ring
// of 12-byte positions (+0x9C) and ids (+0xA0) filled with zeros and increasing ids.
void AstralFollowCamera_AttachTarget(u8* arg0, u8* arg1) {
    typedef u8* (*VGet)(u8*);
    u8 enabled = *(u8*)(arg0 + 0x5C);
    *(u8**)(arg0 + 0x58) = arg1;
    u8* att = *(u8**)(arg1 + 0x198);
    if (enabled != 0) {
        if ((*(VGet*)(*(u8**)att + 0xC))(att) != NULL) {
            u8* p = (*(VGet*)(*(u8**)att + 0xC))(att);
            *(u32*)(p + 0x8) &= ~2u;
        }
        *(u32*)(*(u8**)(att + 0x4) + 0x20) &= ~2u;
    } else {
        if ((*(VGet*)(*(u8**)att + 0xC))(att) != NULL) {
            u8* p = (*(VGet*)(*(u8**)att + 0xC))(att);
            *(u32*)(p + 0x8) |= 2;
        }
        *(u32*)(*(u8**)(att + 0x4) + 0x20) |= 2;
    }
    *(f32*)(arg0 + 0x60) = 0.0f;
    *(f32*)(arg0 + 0x64) = 0.0f;
    *(f32*)(arg0 + 0x68) = 0.0f;
    *(f32*)(arg0 + 0x6C) = 0.0f;
    *(f32*)(arg0 + 0x70) = 0.0f;
    *(f32*)(arg0 + 0x74) = 0.0f;
    *(f32*)(arg0 + 0x78) = 0.0f;
    *(f32*)(arg0 + 0x7C) = 0.0f;
    *(f32*)(arg0 + 0x80) = 0.0f;
    *(f32*)(arg0 + 0x84) = 1.0f;
    *(f32*)(arg0 + 0x88) = 0.0f;
    *(f32*)(arg0 + 0x8C) = 0.0f;
    *(f32*)(arg0 + 0x90) = 0.0f;
    *(f32*)(arg0 + 0x94) = 1.0f;
    *(s32*)(arg0 + 0xA4) = 5;
    *(void**)(arg0 + 0x9C) = fn_8032F028(MemAllocSmall(5 * 0xC + 0x10), NULL, 0, 0xC, 5);
    *(void**)(arg0 + 0xA0) = MemAllocSmall(*(s32*)(arg0 + 0xA4) * 4);
    f32 zero[3] = {0.0f, 0.0f, 0.0f};
    for (s32 i = 0; i < *(s32*)(arg0 + 0xA4); i++) {
        s32 cnt = *(s32*)(arg0 + 0xA4);
        *(s32*)(arg0 + 0xAC) = 1;
        s32 head = (cnt + *(s32*)(arg0 + 0xA8) - 1) % cnt;
        *(s32*)(arg0 + 0xA8) = head;
        memcpy(*(u8**)(arg0 + 0x9C) + head * 0xC, zero, 0xC);
        *(s32*)(*(u8**)(arg0 + 0xA0) + *(s32*)(arg0 + 0xA8) * 4) = *(s32*)(arg0 + 0xB0);
        s32 id = *(s32*)(arg0 + 0xB0) + 1;
        *(s32*)(arg0 + 0xB0) = id;
        if (id == 0) *(s32*)(arg0 + 0xB0) = id + 1;
    }
}

// 0x8009EC30
// Camera-follow tracker: samples the followed object's position, stores the heading in a ring
// buffer, and (per flag bytes 0x5C/0x5D/0x5E) derives eye position, look direction and the
// smoothed orientation quaternion. Returns 0 when inactive.
s32 AstralFollowCamera_Update(u8* arg0, f32* arg1, f32* arg2, f32 dt) {
    typedef void (*VFnA)(u8*);
    typedef void (*VFnB)(f32*, u8*);

    if (*(u8*)(arg0 + 0x54) == 0 || *(u8**)(arg0 + 0x58) == NULL) return 0;
    if (CameraMode_Update(arg0, dt) == 0) return 0;

    u8* r31 = *(u8**)(*(u8**)(arg0 + 0x58) + 0x198);
    u8* tgt = *(u8**)(r31 + 0x4);
    f32 pos[3];                      // 0x134..0x13c
    pos[0] = *(f32*)(tgt + 0x0);
    pos[1] = *(f32*)(tgt + 0x4);
    pos[2] = *(f32*)(tgt + 0x8);
    f32 dx = pos[0] - *(f32*)(arg0 + 0x60);
    f32 dy = pos[1] - *(f32*)(arg0 + 0x64);
    f32 dz = pos[2] - *(f32*)(arg0 + 0x68);
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 heading[3];                  // 0x128..0x130
    if (len2 == 0.0f) {
        heading[0] = heading[1] = heading[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        heading[0] = dx * inv;
        heading[1] = dy * inv;
        heading[2] = dz * inv;
    }

    // Push the heading into the ring buffer (newest at the lowest index).
    s32 cap = *(s32*)(arg0 + 0xa4);
    *(s32*)(arg0 + 0xac) = 1;
    s32 idx = ((cap + *(s32*)(arg0 + 0xa8)) - 1) % cap;
    *(s32*)(arg0 + 0xa8) = idx;
    memcpy(*(u8**)(arg0 + 0x9c) + idx * 0xc, heading, 0xc);
    (*(s32**)(arg0 + 0xa0))[*(s32*)(arg0 + 0xa8)] = *(s32*)(arg0 + 0xb0);
    s32 serial = *(s32*)(arg0 + 0xb0) + 1;
    *(s32*)(arg0 + 0xb0) = serial;
    if (serial == 0) *(s32*)(arg0 + 0xb0) = serial + 1;

    arg2[0] = 0.0f;
    arg2[1] = 0.0f;
    arg2[2] = 0.0f;
    f32 q[4];                        // 0x118..0x124
    fn_8009C1E8(q, *(u8**)(arg0 + 0x58) + 0x9c);
    f32 e[3];                        // 0x108..0x110
    Quat_GetMatrixAxis(e, (u8*)q);
    if (*(u8*)(arg0 + 0x5c) != 0) {
        arg1[0] = pos[0];
        arg1[1] = pos[1];
        arg1[2] = pos[2];
        if (*(u8*)(arg0 + 0x5d) != 0) {
            f32 f13 = *(f32*)(r31 + 0x3d8);
            f32 f12 = *(f32*)(r31 + 0x3dc);
            f32 f11 = *(f32*)(r31 + 0x3e0);
            f32 f3  = *(f32*)(r31 + 0x3e4);
            u8* t5 = *(u8**)(r31 + 0x4);
            f32 f1 = -f13;
            f32 f2 = -f11;
            f32 f0 = -f12;
            f32 a = *(f32*)(t5 + 0xc);
            f32 b = *(f32*)(t5 + 0x10);
            f32 c = *(f32*)(t5 + 0x14);
            f32 d = *(f32*)(t5 + 0x18);
            f32 q2[4];               // 0xf8..0x104
            q2[0] = ((b * f2) + ((d * f1) + (a * f3))) - (c * f0);
            q2[1] = (c * f1) + ((b * f3) + ((d * f0) - (a * f2)));
            q2[2] = (c * f3) + (((d * f2) + (a * f0)) - (b * f1));
            q2[3] = (((d * f3) - (a * f1)) - (b * f0)) - (c * f2);
            f32 out[3];              // 0x74..0x7c
            Quat_GetMatrixAxis(out, (u8*)q2);
            e[0] = out[0];
            e[1] = out[1];
            e[2] = out[2];
        }
        if (*(u8*)(arg0 + 0x5e) != 0) {
            // Average the buffered headings.
            for (s32 i = 0; i < *(s32*)(arg0 + 0xa4); i++) {
                s32 n = *(s32*)(arg0 + 0xa4);
                u8* h = *(u8**)(arg0 + 0x9c) + ((*(s32*)(arg0 + 0xa8) + i) % n) * 0xc;
                arg2[0] = arg2[0] + *(f32*)(h + 0x0);
                arg2[1] = arg2[1] + *(f32*)(h + 0x4);
                arg2[2] = arg2[2] + *(f32*)(h + 0x8);
            }
            f32 ax = arg2[0], ay = arg2[1], az = arg2[2];
            f32 l2 = (az * az) + ((ax * ax) + (ay * ay));
            f32 nrm[3];
            if (l2 == 0.0f) {
                nrm[0] = nrm[1] = nrm[2] = 0.0f;
            } else {
                f32 inv2 = 1.0f / sqrtf(l2);
                nrm[0] = ax * inv2;
                nrm[1] = ay * inv2;
                nrm[2] = az * inv2;
            }
            arg2[0] = nrm[0];
            arg2[1] = nrm[1];
            arg2[2] = nrm[2];
            f32 q3[4];               // 0xe8..0xf4
            fn_801458B0(q3, arg2, e);

            // w of (q * conj(stored 0x88)); acos of it (result unused).
            f32 g12 = -*(f32*)(arg0 + 0x88);
            f32 g9  = -*(f32*)(arg0 + 0x8c);
            f32 g30 = -*(f32*)(arg0 + 0x90);
            f32 g0  = *(f32*)(arg0 + 0x94);
            f32 w1 = (((q[3] * g0) - (q[0] * g12)) - (q[1] * g9)) - (q[2] * g30);
            f32 cl = -1.0f;
            if (!(w1 < -1.0f)) {
                cl = 1.0f;
                if (!(w1 > 1.0f)) cl = w1;
            }
            fn_8033F1F4((f64)cl);

            // Angle between the smoothed orientation (0x78) and the new one.
            f32 h12 = -*(f32*)(arg0 + 0x78);
            f32 h9  = -*(f32*)(arg0 + 0x7c);
            f32 h31 = -*(f32*)(arg0 + 0x80);
            f32 h0  = *(f32*)(arg0 + 0x84);
            f32 w2 = (((q3[3] * h0) - (q3[0] * h12)) - (q3[1] * h9)) - (q3[2] * h31);
            cl = -1.0f;
            if (!(w2 < -1.0f)) {
                cl = 1.0f;
                if (!(w2 > 1.0f)) cl = w2;
            }
            f32 angle = (f32)fabs((2.0f * (0.63661975f * (f32)fn_8033F1F4((f64)cl))) - 2.0f);
            if (angle > 0.055555556f) {
                // Limit the turn rate.
                f32 lim[4];          // 0xb8..0xc4
                fn_80145F9C(lim, (f32*)(arg0 + 0x78), q3, 0.055555556f / angle);
                q3[0] = lim[0];
                q3[1] = lim[1];
                q3[2] = lim[2];
                q3[3] = lim[3];
                Vec3 up = QuatGetAxisY((const Quat*)q3);
                arg2[0] = up.x;
                arg2[1] = up.y;
                arg2[2] = up.z;
            }
            *(f32*)(arg0 + 0x78) = q3[0];
            *(f32*)(arg0 + 0x7c) = q3[1];
            *(f32*)(arg0 + 0x80) = q3[2];
            *(f32*)(arg0 + 0x84) = q3[3];
        }
    } else {
        u8* sub = *(u8**)(arg0 + 0x58) + 0x9c;
        f32 p[3];                    // 0x2c..0x34
        ClipRingPoint(p, sub);
        arg1[0] = p[0];
        arg1[1] = p[1];
        arg1[2] = p[2];
        f32 o0 = arg2[0] * 20.0f;
        f32 o1 = arg2[1] * 20.0f;
        f32 o2 = arg2[2] * 20.0f;
        arg1[0] = p[0] - o0;
        arg1[1] = p[1] - o1;
        arg1[2] = p[2] - o2;
    }

    // If the direction is (near) zero, fall back to the sub-object's own direction (vtable +0x28).
    if (arg2[0] <= 0.0001f && arg2[0] >= -0.0001f &&
        arg2[1] <= 0.0001f && arg2[1] >= -0.0001f &&
        arg2[2] <= 0.0001f && arg2[2] >= -0.0001f) {
        u8* sub = *(u8**)(arg0 + 0x58) + 0x9c;
        f32 v[3];                    // 0x8..0x10
        (*(VFnB*)(*(u8**)(sub + 0xd4) + 0x28))(v, sub);
        f32 l2 = (v[2] * v[2]) + ((v[0] * v[0]) + (v[1] * v[1]));
        f32 nv[3];
        if (l2 == 0.0f) {
            nv[0] = nv[1] = nv[2] = 0.0f;
        } else {
            f32 inv3 = 1.0f / sqrtf(l2);
            nv[0] = v[0] * inv3;
            nv[1] = v[1] * inv3;
            nv[2] = v[2] * inv3;
        }
        arg2[0] = nv[0];
        arg2[1] = nv[1];
        arg2[2] = nv[2];
    }

    u8* cam = *(u8**)(gScriptCtx + 4);
    *(u8*)(cam + 0xfc) = 1;
    cam = *(u8**)(gScriptCtx + 4);
    *(f32*)(cam + 0xf0) = e[0];
    *(f32*)(cam + 0xf4) = e[1];
    *(f32*)(cam + 0xf8) = e[2];
    *(f32*)(arg0 + 0x60) = pos[0];
    *(f32*)(arg0 + 0x64) = pos[1];
    *(f32*)(arg0 + 0x68) = pos[2];
    *(f32*)(arg0 + 0x6c) = arg2[0];
    *(f32*)(arg0 + 0x70) = arg2[1];
    *(f32*)(arg0 + 0x74) = arg2[2];
    *(f32*)(arg0 + 0x88) = q[0];
    *(f32*)(arg0 + 0x8c) = q[1];
    *(f32*)(arg0 + 0x90) = q[2];
    *(f32*)(arg0 + 0x94) = q[3];
    return 1;
}
}

#include "game/fp_convert.h"

extern "C" {
u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  AstralRift_SetupZone(u8* self);                                          // 0x80099D08

u8*   AstralObstacleList_Construct(u8* p);                                             // 0x8009B264

u8*   AstralTrack_Construct(u8* p);                                             // 0x8009BE14
}

typedef u8*  (*GetObjFn)(u8* self);

extern "C" {
void  fn_800C2174(u8* a3, void* a4, s32 a5);                    // 0x800C2174

extern u8  lbl_803C6B90[];                                      // 0x803C6B90

extern s32 lbl_805FDCB0;                                        // 0x805FDCB0

extern s32 lbl_805FDCB4;                                        // 0x805FDCB4

extern s32 lbl_805FDCB8;                                        // 0x805FDCB8

extern s32 lbl_805FDCBC;                                        // 0x805FDCBC

extern s32 lbl_805FDCC0;                                        // 0x805FDCC0

extern s32 lbl_805FDCC8;                                        // 0x805FDCC8

extern f32 lbl_805FDCCC;                                        // 0x805FDCCC (float constant)

extern f32 lbl_805FDCE0;                                        // 0x805FDCE0 (float constant)

void   ExWorldTrackItem_Reset(u8* p);                                            // 0x800C5F50

extern f32 lbl_80346428[];        // 0x80346428 (float divisor table)

typedef u8* (*GetFn)(u8*);
}

// DistanceTrackRing_Delete is defined with C linkage in small_800C.cpp.
extern "C" u8* DistanceTrackRing_Delete(u8* p, s32 del);                   // 0x800C52F0 (deleting dtor)

extern "C++" u8    gEntityAstralPortalVtable[];             // vtable

extern "C++" u8    gEntityAstralPickUpVtable[];             // vtable

// ExWorldTrackItem_Construct is defined in small_800C.cpp with C++ linkage, so it is declared outside extern "C".
u8*   ExWorldTrackItem_Construct(u8* p, s32 a, void* params, s32 b);            // 0x800C5E90 (base ctor)

extern "C" {
void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);            // 0x800690D4 (base ctor)

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                                 // 0x801F61AC

u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                // 0x801F9544

void ExWorldTrackItem_Init(u8* p);                       // 0x800C5F44

extern f32 lbl_805FDDD0;                       // 0x805FDDD0

s32   AnimSetFindClip(void* set, s32 anim);                     // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);        // 0x80069350

extern f32 lbl_805FDD7C;

extern f32 lbl_805FDD80;

extern f32 lbl_803463F8[];

extern f32 lbl_80346418[];
}

extern "C" {
// 0x80099AF4
// Constructor for an experiment object (vtable gAstralExperimentVtable): base setup, sub-objects at +0x9C and
// +0x180, zeroed state, then looks up the prop of the +0x180 sub-object, sets flag bit 0x10000 on
// its animation entry and bit 1 of its +0x15C word, and kicks its first object with time 0.
u8* AstralRift_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 0xC);
    *(void**)(arg0 + 0x4) = (void*)gAstralExperimentVtable;
    *(f32*)(arg0 + 0x8C) = 0.0f;
    *(f32*)(arg0 + 0x94) = 0.0f;
    *(s32*)(arg0 + 0x98) = -1;
    AstralTrack_Construct(arg0 + 0x9C);
    AstralObstacleList_Construct(arg0 + 0x180);
    *(s32*)(arg0 + 0x198) = 0;
    *(s32*)(arg0 + 0x19C) = 0;
    *(s32*)(arg0 + 0x1A0) = 0;
    *(f32*)(arg0 + 0x1BC) = 0.0f;
    *(f32*)(arg0 + 0x1C0) = 0.0f;
    *(s32*)(arg0 + 0x1A4) = 0;
    *(s32*)(arg0 + 0x1B0) = 0;
    *(s32*)(arg0 + 0x1A8) = 0;
    *(s32*)(arg0 + 0x1B4) = 0;
    *(s32*)(arg0 + 0x1AC) = 0;
    *(s32*)(arg0 + 0x1B8) = 0;
    if (lbl_803462C8[0] > 0.0f) {
        *(f32*)(arg0 + 0x8C) = lbl_803462C8[Experiment_GetGrade(NULL)];
    }
    AstralRift_SetupZone(arg0);
    AstralObstacleList_Collect(arg0 + 0x180);
    u8* prop = World_FindObjectKind15(0);  // TODO: asm passes whatever AstralObstacleList_Collect leaves in r3 (unknown)
    u8* anim = AnimDefFindByHandle(*(u8**)(*(u8**)(NISCamera_GetProp(prop) + 0x9C) + 0x48), *(s32*)(prop + 0x5C));
    *(u32*)(anim + 0xC) |= 0x10000;
    *(u8*)(prop + 0x54) = 1;
    u8* holder = NISCamera_GetProp(prop);
    u8* obj = (*(GetObjFn*)(*(u8**)holder + 0x10))(holder);
    fn_800E4CB0(prop);
    AnimActor_Update(obj, 0.0f);
    u8* blk = NISCamera_GetProp(prop);
    *(u32*)(blk + 0x15C) |= 1;
    fn_80075264(arg0, 0x379);
    *(s32*)(arg0 + 0x8) = 0x15C;
    *(s32*)(arg0 + 0xC) = 0x15D;
    *(u32*)(arg0 + 0x30) = 0x62455C26u;
    *(u32*)(arg0 + 0x34) = 0xFB4C0D9Cu;
    return arg0;
}
}

// 0x8009A63C
extern "C" f32 AstralRift_GetScore(u8* a3) {
    return *(f32*)(a3 + 0x1C0);
}

// 0x8009ABBC
extern "C" void AstralRift_BeginSuccess(u8* a3) {
    f32 t0 = lbl_805FDC50;
    *(f32*)(a3 + 0x90) = t0;
}

// 0x8009AC00
extern "C" void AstralRift_BeginFailure(u8* a3) {
    f32 t0 = lbl_805FDC50;
    *(f32*)(a3 + 0x90) = t0;
}

extern "C" {
// 0x8009BD6C
// Resets the float triple at lbl_803C6B90 and registers six entries in the table at gAstralObstacleList.
void AstralObstacleList_Init(void) {
    *(f32*)(lbl_803C6B90 + 0x0) = lbl_805FDCCC;
    *(f32*)(lbl_803C6B90 + 0x4) = lbl_805FDCE0;
    *(f32*)(lbl_803C6B90 + 0x8) = lbl_805FDCCC;
    fn_800C2174(gAstralObstacleList,        &lbl_805FDCB0, 1);
    fn_800C2174(gAstralObstacleList + 0x8,  &lbl_805FDCB4, 1);
    fn_800C2174(gAstralObstacleList + 0x10, &lbl_805FDCB8, 1);
    fn_800C2174(gAstralObstacleList + 0x18, &lbl_805FDCBC, 1);
    fn_800C2174(gAstralObstacleList + 0x20, &lbl_805FDCC0, 2);
    fn_800C2174(gAstralObstacleList + 0x28, &lbl_805FDCC8, 1);
}

// 0x8009BE68
// Deleting destructor: base dtor (DistanceTrackRing_Delete) on the object, then frees it if del > 0. Returns the object.
u8* AstralTrack_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        DistanceTrackRing_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8009C2C8
void* AstralAvatar_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)p = gEntityAstralAvatarVtable;
    *(s32*)(p + 0x264) = 0;
    ScreenspacePositionDetector_Construct(p + 0x268, *(s32*)(gScriptCtx + 0x38));
    SpikeRecognizer_Construct(p + 0x324, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(p + 0x3E8) = 0.0f;
    *(f32*)(p + 0x3EC) = 0.0f;
    *(u8*)(p + 0x3F0) = 0;
    *(f32*)(p + 0x3F4) = 1.0f;
    *(s32*)(p + 0x3F8) = 0;
    *(s32*)(p + 0x3FC) = 0;
    *(s32*)(p + 0x400) = 0;
    u8* src = *(u8**)(p + 0x4);
    *(f32*)(p + 0x3D8) = *(f32*)(src + 0xC);
    *(f32*)(p + 0x3DC) = *(f32*)(src + 0x10);
    *(f32*)(p + 0x3E0) = *(f32*)(src + 0x14);
    *(f32*)(p + 0x3E4) = *(f32*)(src + 0x18);
    return obj;
}

// 0x8009D834
void* AstralObstacle_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    ExWorldTrackItem_Construct(p, a, params, b);
    *(void**)p = gEntityAstralPortalVtable;
    *(f32*)(p + 0x274) = 0.0f;
    *(u8*)(p + 0x278) = 0;
    return obj;
}

// 0x8009D8D8
void AstralObstacle_Init(u8* p) {
    u32 r;
    s32 idx1;
    s32 idx2;
    f32 scale;
    u8* t;
    u8* set;
    s32 clip;
    u8* obj;

    ExWorldTrackItem_Init(p);
    r = RandomU32();
    idx1 = Experiment_GetGrade((void*)(uintptr_t)r);
    scale = (lbl_805FDD7C * (f32)r) * lbl_80346418[idx1];
    idx2 = Experiment_GetGrade((void*)(uintptr_t)idx1);
    *(f32*)(p + 0x274) = lbl_803463F8[idx2] + scale;
    if (RandomU32() & 1) {
        *(f32*)(p + 0x274) = *(f32*)(p + 0x274) * lbl_805FDD80;
    }
    t = *(u8**)(p + 0x9C);
    *(u8*)(p + 0x278) = 0;
    *(s32*)(p + 0x15C) &= ~1;
    if (t != NULL) {
        set = *(u8**)(t + 0x48);
        if (set != NULL) {
            clip = AnimSetFindClip(set, 0x548FB9CB);
            if (clip >= 0) {
                PropPlayAnim(p, clip, 1, FALSE);
                *(u8*)(p + 0x278) = 1;
            }
        }
    }
    obj = (*(u8* (**)(void*))(*(u8**)p + 0x10))(p);
    if (obj != NULL) {
        *(f32*)(obj + 0xB0) = *(f32*)(obj + 0xB0) * lbl_80346428[Experiment_GetGrade(obj)];
    }
}

// 0x8009DA24
// Divides the float at +0xB0 of the sub-object returned by virtual slot 0x10 by a table entry.
void AstralObstacle_Reset(u8* arg0) {
    u8* sub = (*(GetFn*)(*(u8**)arg0 + 0x10))(arg0);
    if (sub != NULL) {
        *(f32*)(sub + 0xB0) = *(f32*)(sub + 0xB0) / lbl_80346428[Experiment_GetGrade(sub)];
    }
    ExWorldTrackItem_Reset(arg0);
}

// 0x8009E164
void* AstralPickUp_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    ExWorldTrackItem_Construct(p, a, params, b);
    *(void**)p = gEntityAstralPickUpVtable;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 12.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(s32*)(p + 0x29C) = -1;
    return obj;
}

// 0x8009E22C
void AstralPickUp_Init(u8* arg0) {
    ExWorldTrackItem_Init(arg0);
    *(f32*)(arg0 + 0x298) = lbl_805FDDD0;
}

// 0x8009E260
void AstralPickUp_Reset(u8* arg0) {
    ExWorldTrackItem_Reset(arg0);
    if (GetPropCurrentState((u32)(uintptr_t)arg0) != 0) {
        SetPropState(arg0, 0U, 0);
    }
}
}

extern "C" {
void  fn_801B7020(u8* p);                                            // 0x801B7020

u8*   CollisionPrimitive_Construct(u8* obj, u8* src, s32 n);                          // 0x801ACFC4 (returns obj; r4/r5 go on to its init call)

void* CollisionPrimitive_Delete(u8* obj, s32 mode);                                // 0x801ACCA0

extern f32 lbl_805FDD58;         // 0.0001

extern f32 lbl_805FDD5C;         // 100000.0

void* CharacterFind(s32 id);                                    // 0x800E876C

void* UIWidgetFindChild(void* widget, u32 hash);               // 0x80199AEC

void  ExperimentBase_Reset(u8* p);                                      // 0x80070460

void* ExperimentHud_FindWidget(void);                                       // 0x80070F4C

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                        // 0x800712BC

s32   UISlider_SetMinValueImpl(u8* a3, f32 f1);                             // 0x801A403C

s32   UISlider_SetMaxValueImpl(u8* a3, f32 f1);                             // 0x801A4050

// Hash of UI widget "astral_rift_meter".
static const u32 kHashAstralRiftMeter = 0xEB3D5086u;   // "astral_rift_meter"

// Hash of character "astral_intro".
static const u32 kHashAstralIntro = 0x6D235EC6u;       // "astral_intro"
}

extern "C" {
// Refreshes the HUD widget, then resets the child block at +0x54 and the character state.
// 0x8009A65C
void AstralRift_Reset(u8* p) {
    f32 f;
    void* hud;
    u8* w;
    u8* o;
    u8* q;
    u8* o3;
    ScopedLock lk;

    ExperimentBase_Reset(p);
    f = *(f32*)(p + 0x8C);
    ExperimentHudSetCountdown(p, (s32)f, (s32)(f <= lbl_805FDC68));
    hud = ExperimentHud_FindWidget();
    if (hud != NULL) {
        w = (u8*)UIWidgetFindChild(hud, kHashAstralRiftMeter);
        UISlider_SetMaxValueImpl(w, lbl_803462E8[Experiment_GetGrade((void*)(intptr_t)UISlider_SetMinValueImpl(w, lbl_805FDC50))]);
    }
    o = (u8*)AstralRift_FindFollowCamera(p);
    *(u8*)(o + 0x54) = 0;
    q = World_FindObjectKind15((u32)o);
    *(u8*)(q + 0x54) = 1;
    o = NISCamera_GetProp(q);
    (*(void (**)(void*))(*(u8**)o + 0x10))(o);
    fn_800E4CB0(q);
    o = NISCamera_GetProp(q);
    *(s32*)(o + 0x15C) &= ~1;
    o3 = (u8*)CharacterFind((s32)kHashAstralIntro);
    ScopedLockCtor(&lk);
    (*(void (**)(void*, s32))(*(u8**)o3 + 0x14))(o3, 1);
    ScopedLockDtor(&lk, -1);
    (*(void (**)(void*, u32))(*(u8**)o3 + 0x84))(o3, 0x3B03C373u);
    (*(void (**)(void*, f32))(*(u8**)o3 + 0x90))(o3, lbl_805FDC50);
}

// 0x8009D130
// Tests whether the camera for the viewer p stays clear of the geometry of q: builds a query
// object, places it at the target position plus CameraOffset, and over every sub-shape of q's
// object list takes the smallest clearance (radius - (distance - 0.0001)). Stores it to *out
// (100000.0 when nothing was hit) and returns 1 when no shape was hit.
s32 AstralAvatar_TestClearance(u8* p, u8* q, f32* out) {
    alignas(16) u8 query[0x40];
    u8 params[0x40];
    f32 tpos[3];
    f32 rotq[4];
    f32 off[3];
    f32 hitA[7];
    f32 hitB[7];

    for (s32 i = 0; i < 0x40; i++) params[i] = 0;   // asm zeroes the used fields only
    CollisionPrimitive_Construct(query, params, 0);
    (*(void (**)(u8*, u8*, s32, s32))(*(u8**)query + 0xC))(query, params, 0, 0);

    f32 t = *(f32*)(q + 0x264);
    u8* tobj = *(u8**)(p + 0x264) + 0x9C;
    (*(void (**)(f32*, u8*, f32))(*(u8**)(tobj + 0xD4) + 0x24))(tpos, tobj, t);
    DistanceTrackRing_GetRotationAt((u8*)rotq, *(u8**)(p + 0x264) + 0x9C, t);
    CameraOffset(p, rotq, off);

    *(f32*)(query + 0x14) = tpos[0] + off[0];
    *(f32*)(query + 0x18) = tpos[1] + off[1];
    *(f32*)(query + 0x1C) = tpos[2] + off[2];
    *(f32*)(query + 0x3C) = lbl_805FDD58;
    fn_801B7020(q);

    s32 result = 1;
    u8* list = *(u8**)(q + 0x8C);
    f32 best = lbl_805FDD5C;
    for (u32 i = 0; i < *(u32*)(list + 0x10); i++) {
        u8* group = (i >= *(u32*)(list + 0x10)) ? NULL : *(u8**)(*(u8**)(list + 0xC) + i * 4);
        if (*(s32*)(group + 0x28) == 0) continue;
        for (u32 j = 0; j < *(u32*)(group + 0x28); j++) {
            for (s32 k = 0; k < 7; k++) {
                hitA[k] = lbl_805FDD18;
                hitB[k] = lbl_805FDD18;
            }
            u8* shape = (j >= *(u32*)(group + 0x28)) ? NULL : *(u8**)(*(u8**)(group + 0x24) + j * 4);
            s32 hit = (*(s32 (**)(u8*, f32*, u8*, f32*, s32, s32, s32))(*(u8**)shape + 0x14))(
                shape, hitA, query, hitB, 0, 0, 0);
            if (hit != 0) {
                result = 0;
                f32 dx = *(f32*)(shape + 0x14) - *(f32*)(query + 0x14);
                f32 dy = *(f32*)(shape + 0x18) - *(f32*)(query + 0x18);
                f32 dz = *(f32*)(shape + 0x1C) - *(f32*)(query + 0x1C);
                f32 rad = *(f32*)(shape + 0x3C);
                f32 len2 = dz * dz + (dx * dx + dy * dy);
                f32 len = lbl_805FDD18;
                if (len2 > lbl_805FDD18) len = sqrtf(len2);
                f32 clear = rad - (len - lbl_805FDD58);
                if (clear < best) best = clear;
            }
        }
    }
    *out = best;
    CollisionPrimitive_Delete(query, 0);
    return result;
}
}

static const u32 kHashCastleSaw = 0x5AADD230u;       // "castle_saw"

extern "C" {
void  fn_8006FA44(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);            // 0x8006FA44

extern u8   lbl_803C6BF0[];   // 0x803C6BF0 (block passed to fn_8006FA44)

extern u8   lbl_803C6C08[];   // 0x803C6C08 (three 8-byte pairs)

extern f32  lbl_803C6C2C[];   // 0x803C6C2C (3-float table)

extern u8   lbl_805F8B08[];   // 0x805F8B08 (symbol address used as value)

extern u8   lbl_805F8B0C[];   // 0x805F8B0C

extern u8   lbl_805F8B10[];   // 0x805F8B10

extern f32  lbl_805FDE40;     // 0x805FDE40

extern f32  lbl_805FDE50;     // 0x805FDE50
}

extern u8 gSpecialCameraSlerping;

extern f32 lbl_805FEA54;

extern "C" {
s32 NodeRef_GetHandle(u8* p);

void* EntityHandle_Resolve(void* anim, s32 a);
}

// Clears a field and a byte of the second object of the table at gScriptCtx, returning that object.
// 0x8009EC0C
extern "C" u8* fn_8009EC0C(u8* a3) {
    *(s32*)(a3 + 0x58) = 0;
    u8* o = *(u8**)(gScriptCtx + 4);
    o[0xFC] = 0;
    return o;
}

extern "C" {
// 0x800A3418
// Sets the 3-float table to {a, b, a}, registers the saw hashes, and fills three pointer pairs.
void fn_800A3418(void) {
    f32 a = lbl_805FDE40;
    lbl_803C6C2C[0] = a;
    lbl_803C6C2C[1] = lbl_805FDE50;
    lbl_803C6C2C[2] = a;
    fn_8006FA44(lbl_803C6BF0, 0x27A7F2C6, 3, (s32)kHashCastleSaw, (s32)0x85AB5092u, (s32)0x8D4B9D04u);
    fn_800C2174(lbl_803C6C08, lbl_805F8B08, 1);
    fn_800C2174(lbl_803C6C08 + 0x8, lbl_805F8B0C, 1);
    fn_800C2174(lbl_803C6C08 + 0x10, lbl_805F8B10, 1);
}
}

// 0x800C5F44
extern "C" void ExWorldTrackItem_Init(u8* a3) {
    *(u8*)(a3 + 0x268) = 0;
}

// 0x800C5F50
extern "C" void ExWorldTrackItem_Reset(u8* a3) {
    *(u8*)(a3 + 0x270) = 0;
}

extern "C" {
// 0x800E4CB0
// Looks up the anim for the handle at +0x58; if an index is set at +0x5C, flags the item and fires the state callbacks.
void fn_800E4CB0(u8* arg0) {
    s32 handle;
    u8* anim;
    u8* item;
    u8* b;
    handle = NodeRef_GetHandle(arg0 + 0x58);
    anim = (u8*)EntityHandle_Resolve(&handle, 0);
    if (anim != NULL) {
        if (*(s32*)(arg0 + 0x5C) != 0) {
            item = AnimDefFindByHandle(*(u8**)(*(u8**)(anim + 0x9C) + 0x48), *(s32*)(arg0 + 0x5C));
            *(s32*)(item + 0xC) |= 0x10000;
            (*(void (**)(u8*, s32))(*(u8**)anim + 0x84))(anim, *(s32*)(arg0 + 0x5C));
            gSpecialCameraSlerping = 0;
            b = *(u8**)(gScriptCtx + 0x4);
            (*(void (**)(u8*))(*(u8**)b + 0x10))(b);
        }
        (*(void (**)(u8*, f32))(*(u8**)anim + 0x90))(anim, lbl_805FEA54);
    }
}
}

extern "C" {
extern u8 lbl_803C6BB0[];

extern u8 lbl_803C6BD0[];

extern f32 lbl_805FDDF4;
}

extern "C" {
// 0x80099AD8
// Returns 1 when the float global lbl_803462C8 is greater than 0.0.
s32 fn_80099AD8(void) {
    return (*(f32*)lbl_803462C8) > lbl_805FDC50;
}

// 0x8009D814
void fn_8009D814(void) {
    f32 x = lbl_805FDD18, y = lbl_805FDD1C;
    *(f32*)(lbl_803C6BB0 + 0x0) = x;
    *(f32*)(lbl_803C6BB0 + 0x4) = y;
    *(f32*)(lbl_803C6BB0 + 0x8) = x;
}

// 0x8009E7F8
void fn_8009E7F8(void) {
    f32 x = lbl_805FDDD0, y = lbl_805FDDF4;
    *(f32*)(lbl_803C6BD0 + 0x0) = x;
    *(f32*)(lbl_803C6BD0 + 0x4) = y;
    *(f32*)(lbl_803C6BD0 + 0x8) = x;
}
}
