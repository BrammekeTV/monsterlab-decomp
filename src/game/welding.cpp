#include <math.h>
#include <string.h>
#include "types.h"
#include "engine/math.h"
#include "game/part.h"
#include <stddef.h>
#include <stdint.h>
#include "game/clip_ring.h"
#include <stdlib.h>
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
f64  floor(f64 x);                                              // 0x8033ED6C (floor)

void fn_8007C5B4(u8* obj, u8* a, u8* b);

void fn_8007A3F4(u8* obj, u8* a, u8* b);

u8* fn_8007C5E4(u8* obj, s32* w, s32* h);

void fn_8007A418(u8* obj, u8* a, u8* b);
}

extern f32 lbl_803474D8[];

extern f32 lbl_803474E8[];

extern f32 lbl_805FD748;

extern f32 lbl_805FD74C;

extern "C" {
s32 Experiment_GetGrade(void* ray);

u32    StringHash(const char* s);                                     // 0x801EB704

void fn_8007A4B4(u8* obj, u8* src);                                            // 0x8007A4B4

u8*    MotionRecognizers_GetList(void);                                             // 0x801B3308

void   PtrListAddUnique(u8* p, u8* q);                                     // 0x801B3310

void   KPADSetPosParam(s32 a, f32 b, f32 c);                              // 0x8027D270

extern u8 gWorldState[];                 // 0x803E6D00 (first word: world block pointer)

extern const char* lbl_805F8958;
}

extern "C++" s32 gZoneResourceSize;      // 0x805FB94C

extern "C" {
void* fn_80070400(u8* obj);                                           // 0x80070400

s32   rand(void);                                                     // 0x80337150

extern s32 lbl_803474F8[];                // 0x803474F8

extern s32 lbl_80347504[];                // 0x80347504

extern s32 lbl_80347510[];                // 0x80347510

extern s32 lbl_8034751C[];                // 0x8034751C

extern s32 gExperimentGrade;                  // 0x805FB124 (difficulty index)
}

typedef u8*  (*GetSubFn)(u8* self);

extern "C" {
u8*   Image_GetLinearLevel(u8* p, s32 a, s32* out, s32 b);               // 0x8015A210

u8*   Image_Lock(u8* p);                                // 0x8015A340
}

void  Image_RowsToTilesAndFlush(u8* p, u32 unused4, u32 flush);               // 0x8015A2E8 (C++ linkage)

void  Image_Unlock(u8* p, u32 flush);                            // 0x8015A368 (C++ linkage)

extern "C" {
int  SysSprintf(char* buf, const char* fmt, ...);

u8*  Entity_GetName(u8* a3);                                   // 0x801B6E74

extern const char* lbl_805F8908;                            // 0x805F8908

extern const char* lbl_805F890C;                            // 0x805F890C

extern const char* lbl_805F8910;                            // 0x805F8910

extern const char* lbl_805F8914;                            // 0x805F8914

extern const char* lbl_805F8918;                            // 0x805F8918

extern const char* lbl_805F891C;                            // 0x805F891C

extern const char* lbl_805F8920;                            // 0x805F8920

extern const char* lbl_805F8924;                            // 0x805F8924

extern const char* lbl_805F8928;                            // 0x805F8928

extern const char* lbl_8035ABB4[3];                         // 0x8035ABB4

typedef u8* (*VCallPtr)(u8*);

extern u8 gScriptCtx[];          // 0x803C4298 (+0x4: object, +0x8: camera, +0x38: pad channel)

extern u8 gWeldingExperimentVtable[];          // vtable

extern u8 gWeldingState[];          // pointer slot (welding state)

u8*    Welding_DeletingDtor(u8* p, s32 del);                        // 0x8007C4CC

void   ExperimentBase_Delete(u8* p, s32 a);                          // 0x8006FAF4

void   WeldingGun_ResetPointer(u8* p);                                 // 0x8007B150

u8*    fn_8007CF54(u8* p, s32 del);                       // 0x8007CF54

void   __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void   BufferFree(void* p);

void   operator_delete(void* p);

void PathCamera_Advance(u8* p, f32 delta);                                                        // 0x800D9044
}

extern u8 gLightFogSettings[];         // record used by the transform helpers

extern "C++" void* gEventMgr;           // 0x805FB6C8

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32 fn_8000849C(u8* p);                 // 0x8000849C

void Welding_BuildPlates(u8* p);                // 0x80078BB8

f64 fn_8033E8EC(f64 x);                 // 0x8033E8EC

void CameraSetFov(void* camera, f32 fov);   // 0x801D8ACC

s32 PathCamera_RebuildSegments(u8* arg0, void* arg1, s32 arg2);   // 0x800D8FC4

extern u8 gCamera[];               // 0x8047C640 (camera)

extern f32 lbl_805FB144;                // 0x805FB144

u8* fn_8015EC9C(u8* tbl, f32 a, f32 b);   // 0x8015EC9C (stub, returns tbl)

s32 AttachedEffects_FindRecord(u8* p, u32 hash);       // 0x801EC880

void fn_80145F9C(f32* out, f32* a, f32* b, f32 t);   // 0x80145F9C

extern f32 lbl_806010E0[2];             // 0x806010E0 (x, z)

extern f32 lbl_806010E8[2];             // 0x806010E8 (x, z)

extern f32 lbl_80347450[3];             // 0x80347450

extern f32 lbl_8034745C[3];             // 0x8034745C

extern f32 lbl_80347468[3];             // 0x80347468

extern f32 lbl_80347474[3];             // 0x80347474

extern f32 lbl_80347480[3];             // 0x80347480

extern f32 lbl_8034748C[3];             // 0x8034748C

f32  PadRegReadFloat(s32 a);                                         // 0x80147800
}

extern "C" f32 PortPointer3DScale(void);   // PC port (port_gfx_d3d11.cpp)

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);    // 0x80145EE8

s32   WeldingGun_WeldPlate(u8* pair, u8* flag, u8* state, u8* b);              // 0x8007AE90

void  fn_8007C8CC(f32* out, u8* obj, f32* pt);                      // 0x8007C8CC
}

extern f32   lbl_80347498[];        // float table (fill rate)

extern f32   gWeldingGunDrainRateByGrade[];        // float table (drain rate)

extern "C" {
typedef u8* (*GetObjFn)(u8* self);

void  fn_801B4EA4(u8* obj, s32 flag);                               // 0x801B4EA4

void* fn_801DA758(void* v);                                         // 0x801DA758

void   fn_8007A42C(u8* obj, f32* outA, f32* outB);                     // 0x8007A42C

s32    fn_8007C5D8(u8* obj);                                           // 0x8007C5D8

void* ScreenSetFindElement(void* set, u32 hash);           // 0x80198F18

void* ScreenSetsCurrent(void* sets);                       // 0x8018D1E4

void FloatStoreClamped(u8* p, f32 v);                            // 0x80070FAC

void fn_800712B4(void);                                    // 0x800712B4

void fn_800712B8(void);                                    // 0x800712B8

extern u32 lbl_80347D60[];     // 0x80347D60 (5 element hashes, experiment screen)

extern f32 lbl_803474C8[];     // 0x803474C8 (3 floats: meter colour r,g,b)

extern f32 lbl_805FD750;       // 0x805FD750 (100.0)

extern f32 lbl_805FD760;       // 0x805FD760 (1.0)

extern f32 lbl_805FD764;       // 0x805FD764 (score multiplier)

extern f32 lbl_805FD768;       // 0x805FD768 (score multiplier)

extern f32 lbl_805FD76C;       // 0x805FD76C (meter scale)
}

extern "C++" void* gScreenSets;   // 0x805FB654

extern "C" {
void* MemAllocDefault(u32 size);                                                              // 0x801D4650

u8*   PathCamera_Create(u8* arg0, u8* arg1, s32 arg2);                                              // 0x800D887C

u8*   PathCamera_GetPosition(u8* a, u8* out);                                                            // 0x800D8F70

f32   Camera_GetFov(u8* p);                                                                     // 0x801D8AD4

extern u8  gWeldingCameraVtable[];      // 0x8035ADA0 (vtable)
}

typedef void (*VirtFloatFn)(u8*, f32);

extern f32 lbl_805FD6F0;

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void WeldingGun_DecreaseHeat(u8*);

extern "C" void WeldingGun_UpdateShake(u8*);

extern "C" void WeldingGun_ResetShakeCount(u8* a3);  // 0x8007C110

extern "C" void WeldingGun_ResetOverheat(u8* a3);  // 0x8007C12C

extern "C" {
void WeldLightingSetWeldPreset(u8*);  // 0x8007C140

void WeldLightingStop(u8* arg0);  // 0x8007C3B0

void WeldingGun_PlaceAtIntroPos(u8* arg0, u8* arg1);  // 0x8007B560

void WeldingPlate_Place(u8* arg0, f32* arg1);  // 0x8007C958
}

extern "C" f32 WeldingMeter_GetScaledValue(u8* a3);  // 0x8007CF94

extern "C" {
void WeldingPlate_ClearMask(u8* arg0);  // 0x8007C50C

void WeldingPlate_SetVisibleMode(u8* arg0, s32 arg1);  // 0x8007CB68

s32 WeldingGun_WeldPlates(u8* arg0, u8** arg1, s32 arg2, u8* arg3);  // 0x8007BEE4
}

extern "C" f32 WeldingMeter_GetValue(u8* a3);  // 0x8007CFA4

extern "C" {
void WeldingGun_AimToQuat(f32* arg0, u8* arg1, f32 farg0, f32 farg1);  // 0x8007B7BC

void WeldingGun_GetAimOffset(f32* arg0, u8* arg1, u8* arg2);  // 0x8007B9E4
}

// floor(n * frac) as an int.
static inline s32 FloorMul(s32 n, f32 frac) {
    return (s32)(f32)floor((f64)((f32)n * frac));
}

// Zone resource block for zone index idx (world block +0x1A4 array, stride gZoneResourceSize).
static inline u8* ZoneRes(s32 idx) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + idx * gZoneResourceSize;
}

// Sets (on) or clears bit 1 of the node flags (+0x20) and of the sub-object flags (+8) for a chunk.
static inline void SetChunkBit(u8* o, bool on) {
    if (o) {
        if ((*(GetSubFn*)(*(u8**)o + 0xC))(o) != NULL) {
            u8* sub = (*(GetSubFn*)(*(u8**)o + 0xC))(o);
            if (on) *(u32*)(sub + 0x8) |= 2;
            else *(u32*)(sub + 0x8) &= ~2u;
        }
        u8* node = *(u8**)(o + 0x4);
        if (on) *(u32*)(node + 0x20) |= 2;
        else *(u32*)(node + 0x20) &= ~2u;
    }
}

static inline void SetChunkBitNoNull(u8* o, bool on) {
    if ((*(GetSubFn*)(*(u8**)o + 0xC))(o) != NULL) {
        u8* sub = (*(GetSubFn*)(*(u8**)o + 0xC))(o);
        if (on) *(u32*)(sub + 0x8) |= 2;
        else *(u32*)(sub + 0x8) &= ~2u;
    }
    u8* node = *(u8**)(o + 0x4);
    if (on) *(u32*)(node + 0x20) |= 2;
    else *(u32*)(node + 0x20) &= ~2u;
}

// One of the 16-bit palette entries is either RGB5 (bit 15 set) or RGB4A3. Sets / clears one color
// channel group of an entry: mask5 applies in RGB5 form, mask4 in RGB4A3 form.
// The palette is the console's own data (the graphics chip reads it): its entries stay big-endian
// in memory on every machine, so they are read and written a byte at a time.
static inline u16 PalGet(const u16* e) {
    const u8* b = (const u8*)e;
    return (u16)((b[0] << 8) | b[1]);
}

static inline void PalPut(u16* e, u16 v) {
    u8* b = (u8*)e;
    b[0] = (u8)(v >> 8);
    b[1] = (u8)v;
}

static inline void PalSet(u16* e, u16 mask5, u16 mask4) {
    u16 v = PalGet(e);
    if (((v >> 15) & 1) == 1) PalPut(e, (u16)(v | mask5));
    else PalPut(e, (u16)(v | mask4));
}

static inline void PalClear(u16* e, u16 mask5, u16 mask4) {
    u16 v = PalGet(e);
    if (((v >> 15) & 1) == 1) PalPut(e, (u16)(v & ~mask5));
    else PalPut(e, (u16)(v & ~mask4));
}

// Entry k of the corner palette: 'on' bits select which of R, G, B are saturated.
static inline void PalCorner(u16* e, bool r, bool g, bool b) {
    if (r) PalSet(e, 0x7C00, 0xF00); else PalClear(e, 0x7C00, 0xF00);
    if (g) PalSet(e, 0x03E0, 0x00F0); else PalClear(e, 0x03E0, 0x00F0);
    if (b) PalSet(e, 0x001F, 0x000F); else PalClear(e, 0x001F, 0x000F);
}

extern "C" {
// Finds the 0x4C-byte record whose hash (at +0x2C) matches; the record table is at zone+0xA0,
// its count (byte) at zone+0xA4.
static u8* FindZoneRecord(u8* zone, u32 hash) {
    u8* recs = *(u8**)(zone + 0xA0);
    s32 n = *(u8*)(zone + 0xA4);
    s32 i;
    for (i = 0; i < n; i++) {
        if (hash == *(u32*)(recs + i * 0x4C + 0x2C)) return recs + i * 0x4C;
    }
    return NULL;
}

// Clears bit 1 of the flag word (+0x20) of the object's secondary data after clearing bit 1 of the
// word at +8 of the object returned by its virtual slot 0xC (when non-null).
static void ClearObjFlag2(u8* o) {
    if ((*(VCallPtr*)(*(u8**)o + 0xC))(o)) {
        u8* r = (*(VCallPtr*)(*(u8**)o + 0xC))(o);
        *(u32*)(r + 0x8) = *(u32*)(r + 0x8) & ~2u;
    }
    u8* d = *(u8**)(o + 0x4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) & ~2u;
}

// Computes the vector from the record's position (+0xC..) to the object's position (obj[1]+0..).
static void ZoneDelta(f32* out, u8* rec, u8* pos) {
    f32 ox = *(f32*)(rec + 0xC);
    f32 oy = *(f32*)(rec + 0x10);
    f32 oz = *(f32*)(rec + 0x14);
    out[0] = *(f32*)(pos + 0x0) - ox;
    out[1] = *(f32*)(pos + 0x4) - oy;
    out[2] = *(f32*)(pos + 0x8) - oz;
}
}

// Marks the entity record as moved (flags +0x20: 0x8000, 0x10000000, 0x4000, 0x10000000).
static void MarkMoved(u8* o) {
    *(u32*)(o + 0x20) |= 0x8000;
    *(u32*)(o + 0x20) |= 0x10000000;
    *(u32*)(o + 0x20) |= 0x4000;
    *(u32*)(o + 0x20) |= 0x10000000;
}

extern "C" {
// Sets or clears bit 1 of the flags at +8 of the object returned by vtable slot 0xC (if any),
// and of the flags at +0x20 of the object at +4.
static void SetObjHidden(u8* o, BOOL set) {
    if ((*(GetObjFn*)(*(u8**)o + 0xC))(o) != NULL) {
        u8* v = (*(GetObjFn*)(*(u8**)o + 0xC))(o);
        if (set) *(u32*)(v + 0x8) |= 2;
        else *(u32*)(v + 0x8) &= 0xFFFFFFFD;
    }
    u8* t = *(u8**)(o + 4);
    if (set) *(u32*)(t + 0x20) |= 2;
    else *(u32*)(t + 0x20) &= 0xFFFFFFFD;
}
}

// Welding.
// 0x80077BC0
extern "C" void WeldingGunHeatDecrease(u8* a3) { WeldingGun_DecreaseHeat(*(u8**)(a3 + 0x10)); }

// 0x80077C48
extern "C" s32 WeldingOverDangerZone(void) { return 0; }

// 0x80077CC8
extern "C" void WeldingUpdateShake(u8* a3) { WeldingGun_UpdateShake(*(u8**)(a3 + 0x10)); }

// 0x80077CD0
extern "C" void WeldingResetShakeCount(u8* a3) { WeldingGun_ResetShakeCount(*(u8**)(a3 + 0x10)); }

// 0x80077CDC
extern "C" void WeldingResetOverheatCounter(u8* a3) { WeldingGun_ResetOverheat(*(u8**)(a3 + 0x10)); }

// 0x80077CE4
extern "C" void StartWeldLightingEffect(u8* a3) { WeldLightingSetWeldPreset(*(u8**)(a3 + 0x10)); }

// 0x80077CF4
extern "C" void StopWeldLightingEffect(u8* a3) { WeldLightingStop(*(u8**)(a3 + 0x10)); }

extern "C" {
// 0x80078014
// Deleting destructor for the menu object: resets the vtable and globals, releases the
// sub-objects and arrays, and frees the object itself when arg1 > 0. Returns arg0.
u8* Welding_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* h = *(u8**)(arg0 + 0x760);
        *(void**)(arg0 + 0x4) = gWeldingExperimentVtable;
        if (h != NULL) {
            fn_8007CF54(h, 1);
            *(void**)(arg0 + 0x760) = NULL;
        }
        *(void**)(gScriptCtx + 0x4) = *(void**)(gScriptCtx + 0x8);
        u8* arr = *(u8**)(arg0 + 0x758);
        (*(void (**)(u8*, s32))(*(u8**)arr + 0x8))(arr, -1);
        BufferFree(*(void**)(arg0 + 0x758));
        WeldingGun_ResetPointer(*(u8**)(arg0 + 0x75C));
        *(void**)gWeldingState = NULL;
        __destroy_arr(arg0 + 0x258, (void (*)(void*, s32))Welding_DeletingDtor, 0x40, 0x14);
        Welding_DeletingDtor(arg0 + 0x210, -1);
        Welding_DeletingDtor(arg0 + 0x1D0, -1);
        ExperimentBase_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x8007810C
// Builds the follow camera: collects +0x1D8, the +0x90 array entries' field 8 and +0x218 into a list, allocates
// the 0x40-byte camera object into +0x758, sets its vtable, defaults, FOV and a derived constant, registers it
// in gScriptCtx+4 and runs its virtual slot 0x98; if a global object exists, copies its position over.
void Welding_SetupCamera(u8* arg0) {
    u8* sp18[16];  // slots as in the asm frame at sp+0x18
    u8 sp8[16];
    s32 i;
    sp18[0] = *(u8**)(arg0 + 0x1D8);
    for (i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        sp18[i + 1] = *(u8**)(*(u8**)(arg0 + 0x90 + i * 4) + 0x8);
    }
    sp18[*(s32*)(arg0 + 0x8C) + 1] = *(u8**)(arg0 + 0x218);
    u8* cam = (u8*)MemAllocDefault(0x40);
    *(u8**)(arg0 + 0x758) = cam;
    if (cam != NULL) {
        PathCamera_Create(cam, (u8*)sp18, *(s32*)(arg0 + 0x8C) + 2);
        *(u8**)(cam + 0x0) = gWeldingCameraVtable;
        *(f32*)(cam + 0x24) = 0.0f;
        *(f32*)(cam + 0x28) = 11.25f;
        *(f32*)(cam + 0x2C) = 0.0f;
        *(f32*)(cam + 0x3C) = Camera_GetFov(gCamera);
        CameraSetFov(gCamera, 1.5707964f * (0.63661975f * (2.0f * (f32)fn_8033E8EC((f64)((0.5f * 4.8f) / *(f32*)(cam + 0x28))))));
        lbl_805FB144 = 90.0f * (0.63661975f * (2.0f * (f32)fn_8033E8EC((f64)((0.5f * 6.4f) / *(f32*)(cam + 0x28)))));
    }
    *(u8**)(gScriptCtx + 0x4) = *(u8**)(arg0 + 0x758);
    u8* c2 = *(u8**)(arg0 + 0x758);
    (*(VirtFloatFn*)(*(u8**)c2 + 0x98))(c2, 0.0f);
    if (*(u8**)gWeldingState != NULL) {
        PathCamera_GetPosition(*(u8**)(*(u8**)gWeldingState + 0x758), sp8);
        WeldingGun_PlaceAtIntroPos(*(u8**)(*(u8**)gWeldingState + 0x75C), sp8);
    }
}

// 0x800782AC
// Picks, per row (3 rows of 20 candidates at +0xFD4, stride 0x50, modulus at +0x1110+4*row), random
// distinct-neighbour entries, then interleaves the rows randomly into out1 (value) / out2 (row index).
void Welding_PickRandomPlates(u8* self, s32* out1, s32* out2) {
    s32 rows[3][20];
    s32 cnt[3];
    s32 a0[4] = { lbl_803474F8[0], lbl_80347504[0], lbl_80347510[0], lbl_8034751C[0] };
    s32 a1[4] = { lbl_803474F8[1], lbl_80347504[1], lbl_80347510[1], lbl_8034751C[1] };
    s32 a2[4] = { lbl_803474F8[2], lbl_80347504[2], lbl_80347510[2], lbl_8034751C[2] };
    cnt[0] = a0[gExperimentGrade];
    cnt[1] = a1[gExperimentGrade];
    cnt[2] = a2[gExperimentGrade];

    for (s32 i = 0; i < 3; i++) {
        s32 n = cnt[i];
        s32* row = rows[i];
        for (s32 j = 0; j < n; j++) {
            s32 ok;
            do {
                s32 mod = *(s32*)(self + 0x1110 + i * 4);
                s32 r = rand() % mod;
                row[j] = *(s32*)(self + i * 0x50 + r * 4 + 0xFD4);
                s32 lo = (j - 3) & ~((j - 3) >> 31);
                s32 hi = j + 3;
                ok = 1;
                if (hi > n) hi = n;
                for (s32 k = lo; k < hi; k++) {
                    if (k != j && row[j] == row[k]) {
                        ok = 0;
                        break;
                    }
                }
            } while (ok == 0);
        }
    }

    s32 left = *(s32*)(self + 0x8C);
    while (left > 0) {
        s32 r;
        s32 v;
        do {
            r = rand() % 3;
            v = cnt[r];
        } while (v == 0);
        cnt[r] = v - 1;
        left--;
        *out1 = rows[r][v - 1];
        out1++;
        *out2 = r;
        out2++;
    }
}

// 0x800784EC
// Looks up the zone records and objects named by the two name-pairs (and the 3 x 100 numbered
// "slot" names) and stores the pointers plus the object-to-record offset vectors.
void Welding_FindZoneObjects(u8* p) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    u8* rec;
    s32 i, j, k;
    u32 hA = StringHash(lbl_805F8918);
    u32 hB = StringHash(lbl_805F891C);
    u32 hKey = StringHash(lbl_805F8914);

    rec = FindZoneRecord(zone, hKey);
    if (rec) *(u8**)(p + 0x10CC) = rec;
    for (i = 0; i < *(s32*)(zone + 0x98); i++) {
        u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        u32 h = *(u32*)(obj + 0x2C);
        Entity_GetName(obj);
        if (hB == h) *(u8**)(p + 0x10C8) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        if (hA == h) *(u8**)(p + 0x10C4) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
    }
    {
        u8* r = *(u8**)(p + 0x10CC);
        u8* o8 = *(u8**)(p + 0x10C8);
        ZoneDelta((f32*)(p + 0x10DC), *(u8**)r, *(u8**)(o8 + 4));
        u8* o4 = *(u8**)(p + 0x10C4);
        if (o4) ZoneDelta((f32*)(p + 0x10D0), *(u8**)r, *(u8**)(o4 + 4));
    }

    hA = StringHash(lbl_805F8924);
    hB = StringHash(lbl_805F8928);
    hKey = StringHash(lbl_805F8920);
    rec = FindZoneRecord(zone, hKey);
    if (rec) *(u8**)(p + 0x10F0) = rec;
    for (i = 0; i < *(s32*)(zone + 0x98); i++) {
        u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        u32 h = *(u32*)(obj + 0x2C);
        if (hB == h) *(u8**)(p + 0x10EC) = obj;
        if (hA == h) *(u8**)(p + 0x10E8) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
    }
    {
        u8* r = *(u8**)(p + 0x10F0);
        u8* o8 = *(u8**)(p + 0x10EC);
        ZoneDelta((f32*)(p + 0x1100), *(u8**)r, *(u8**)(o8 + 4));
        u8* o4 = *(u8**)(p + 0x10E8);
        if (o4) ZoneDelta((f32*)(p + 0x10F4), *(u8**)r, *(u8**)(o4 + 4));
    }

    // three groups of up to 100 numbered slots
    for (k = 0; k < 3; k++) {
        u8* a = p + k * 0x50;          // pointer arrays (+0x764 / +0x854 / +0x944 / +0xFD4)
        u8* cntp = p + k * 4 + 0x1110; // slot counter
        u8* vecA = p + 0xD04 + k * 0xF0;
        u8* vecB = p + 0xA34 + k * 0xF0;
        *(s32*)cntp = 0;
        for (j = 0; j < 100; j++) {
            char bufA[64];
            char bufB[64];
            char bufC[64];
            s32 q1 = j / 10;
            s32 q2 = j % 10;
            SysSprintf(bufA, lbl_805F8908, q1, q2, lbl_8035ABB4[k]);
            SysSprintf(bufB, lbl_805F8910, q1, q2, lbl_8035ABB4[k]);
            SysSprintf(bufC, lbl_805F890C, q1, q2, lbl_8035ABB4[k]);
            u32 hC = StringHash(bufC);
            u32 hB2 = StringHash(bufB);
            u32 hKey2 = StringHash(bufA);
            s32 c = *(s32*)cntp;
            *(u8**)(a + c * 4 + 0x854) = NULL;
            c = *(s32*)cntp;
            *(u8**)(a + c * 4 + 0x764) = NULL;
            *(u8**)(a + c * 4 + 0x944) = NULL;
            rec = FindZoneRecord(zone, hKey2);
            if (rec) *(u8**)(a + *(s32*)cntp * 4 + 0x944) = rec;
            for (i = 0; i < *(s32*)(zone + 0x98); i++) {
                u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                u32 h = *(u32*)(obj + 0x2C);
                Entity_GetName(obj);
                if (hB2 == h) {
                    *(u8**)(a + *(s32*)cntp * 4 + 0x854) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                    ClearObjFlag2(*(u8**)(a + *(s32*)cntp * 4 + 0x854));
                }
                if (hC == h) {
                    *(u8**)(a + *(s32*)cntp * 4 + 0x764) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                    ClearObjFlag2(*(u8**)(a + *(s32*)cntp * 4 + 0x764));
                }
            }
            c = *(s32*)cntp;
            if (*(u8**)(a + c * 4 + 0x944) && *(u8**)(a + c * 4 + 0x854) && *(u8**)(a + c * 4 + 0x764)) {
                *(s32*)(a + c * 4 + 0xFD4) = j;
                c = *(s32*)cntp;
                ZoneDelta((f32*)(vecA + c * 0xC), **(u8***)(a + c * 4 + 0x944),
                          *(u8**)(*(u8**)(a + c * 4 + 0x854) + 4));
                c = *(s32*)cntp;
                u8* o = *(u8**)(a + c * 4 + 0x764);
                if (o) {
                    ZoneDelta((f32*)(vecB + c * 0xC), **(u8***)(a + c * 4 + 0x944), *(u8**)(o + 4));
                }
                *(s32*)cntp = *(s32*)cntp + 1;
            }
        }
    }
}
}

// 0x80078BB0
extern "C" u8* WeldingGet(void) {
    return *(u8**)gWeldingState;
}

extern "C" {
// 0x80079004
// Recomputes the cached point arrays of the object: arg0+0xE0 / +0xEC hold fn_8007C8CC results
// for the source point and each of the n (at +0x8C) child objects (pointers at +0x90, stride 4),
// the last child's result goes to a local that is then pushed to the +0x210 object; then each
// distinct child (first occurrence only) is updated with WeldingPlate_Place.
void Welding_LayoutPlates(u8* arg0) {
    f32 pt[3], r0[3], rl[3], tmp[3], last[3];
    u8* src = **(u8***)(arg0 + 0x1D8);
    pt[0] = *(f32*)(src + 0xC);
    pt[1] = *(f32*)(src + 0x10);
    pt[2] = *(f32*)(src + 0x14);
    fn_8007C8CC(r0, arg0 + 0x1D0, pt);
    *(f32*)(arg0 + 0xE0) = r0[0];
    *(f32*)(arg0 + 0xE4) = r0[1];
    *(f32*)(arg0 + 0xE8) = r0[2];
    WeldingPlate_Place(arg0 + 0x1D0, pt);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        u8* child = *(u8**)(arg0 + 0x90 + i * 4);
        f32* in = (f32*)(arg0 + 0xE0 + i * 0xC);
        if (i + 1 >= *(s32*)(arg0 + 0x8C)) {
            fn_8007C8CC(rl, child, in);
            last[0] = rl[0];
            last[1] = rl[1];
            last[2] = rl[2];
        } else {
            fn_8007C8CC(tmp, child, in);
            *(f32*)(arg0 + 0xEC + i * 0xC) = tmp[0];
            *(f32*)(arg0 + 0xF0 + i * 0xC) = tmp[1];
            *(f32*)(arg0 + 0xF4 + i * 0xC) = tmp[2];
        }
    }
    WeldingPlate_Place(arg0 + 0x210, last);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        s32 j = 0;
        for (; j < i; j++) {
            if (*(u8**)(arg0 + 0x90 + i * 4) == *(u8**)(arg0 + 0x90 + j * 4)) break;
        }
        if (j == i) {
            WeldingPlate_Place(*(u8**)(arg0 + 0x90 + i * 4), (f32*)(arg0 + 0xE0 + i * 0xC));
        }
    }
}
}

// The wrappers below hand a field of their object on to a float getter.
// 0x80079190
extern "C" f32 Welding_GetQuality(void) {
    return WeldingMeter_GetScaledValue(*(u8**)(*(u8**)gWeldingState + 0x760));
}

extern "C" {
// 0x800792B8
// Resets and re-registers the view list: clears the 0x8C entries, the two extra items, then
// collects their +0x8 words and recomputes the camera/viewport field of view from the sizes of
// the layout node (+0x758).
void Welding_ResetPlates(u8* arg0) {
    s32 list[22];
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) {
        WeldingPlate_ClearMask(*(u8**)(arg0 + 0x90 + i * 4));
        WeldingPlate_SetVisibleMode(*(u8**)(arg0 + 0x90 + i * 4), 2);
    }
    WeldingPlate_ClearMask(arg0 + 0x1D0);
    WeldingPlate_ClearMask(arg0 + 0x210);
    fn_8000849C(gScriptCtx);
    *(s32*)(arg0 + 0x8C) = 0xF;
    Welding_BuildPlates(arg0);
    Welding_LayoutPlates(arg0);
    list[0] = *(s32*)(arg0 + 0x1D8);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x8C); i++) list[i + 1] = *(s32*)(*(u8**)(arg0 + 0x90 + i * 4) + 0x8);
    list[*(s32*)(arg0 + 0x8C) + 1] = *(s32*)(arg0 + 0x218);
    u8* node = *(u8**)(arg0 + 0x758);
    s32 count = *(s32*)(arg0 + 0x8C) + 2;
    CameraSetFov(gCamera, 1.5707964f * (2.0f * (0.63661975f * (f32)fn_8033E8EC((0.5f * 4.8f) / *(f32*)(node + 0x28)))));
    f32 a = (f32)fn_8033E8EC((0.5f * 6.4f) / *(f32*)(node + 0x28));
    f32 b = 0.63661975f * a;
    f32 c = 2.0f * b;
    lbl_805FB144 = 90.0f * c;
    PathCamera_RebuildSegments(node, list, count);
}

// 0x80079440
// Classifies the colors of a 4-bit palette texture (0 = transparent/dark, 1 / 4 = red- or
// blue-dominant, 2 / 3 = green-dominant), overwrites the palette with the eight RGB cube corners,
// remaps every pixel's two nibbles through the class table and returns how many nibbles were class 0
// or 4.
s32 WeldingPlate_ClassifyTexture(u8* p) {
    u8 table[256];
    u16* pal = (u16*)Image_Lock(p);
    u32 v = (u32)*(u16*)p ^ 0x80;
    u32 neg = (u32)(((s32)v >> 1) - (s32)(v & 0x80)) >> 31;
    s32 n = *(u8*)(p + 0xD) * 8;
    for (s32 i = 0; i < n; i++) {
        u8 cls;
        bool done = false;
        u16 e = pal != NULL ? PalGet(&pal[i]) : 0;
        if (pal != NULL) {
            u8 alpha = ((e >> 15) & 1) ? 7 : (u8)((e >> 12) & 7);
            if (alpha == 0) {
                table[i] = 0;
                continue;
            }
            u8 g = ((e >> 15) & 1) == 1 ? (u8)((e >> 5) & 0x1F) : (u8)((e >> 4) & 0xF);
            if (g > 4) {
                u8 r = ((e >> 15) & 1) == 1 ? (u8)((e >> 10) & 0x1F) : (u8)((e >> 8) & 0xF);
                cls = r > 4 ? 3 : 2;
                done = true;
            }
        }
        if (!done) {
            // The original reads these from a NULL base (low memory) when there is no palette;
            // use 0 there.
            u8 r = 0;
            u8 b = 0;
            if (pal != NULL) {
                r = ((e >> 15) & 1) == 1 ? (u8)((e >> 10) & 0x1F) : (u8)((e >> 8) & 0xF);
                b = ((e >> 15) & 1) == 1 ? (u8)(e & 0x1F) : (u8)(e & 0xF);
            }
            if (r > 4 || b > 4) cls = r > b ? 1 : 4;
            else cls = 0;
        }
        table[i] = cls;
    }
    if (pal != NULL) {
        if (neg == 0) PalPut(&pal[0], (u16)(PalGet(&pal[0]) | 0x8000));
        else PalPut(&pal[0], (u16)(PalGet(&pal[0]) & 0x0FFF));
        PalClear(&pal[0], 0x7C00, 0xF00);
        PalClear(&pal[0], 0x03E0, 0x00F0);
        PalClear(&pal[0], 0x001F, 0x000F);
        for (s32 k = 1; k < 8; k++) {
            PalPut(&pal[k], (u16)(PalGet(&pal[k]) | 0x8000));
            PalCorner(&pal[k], (k & 1) != 0, (k & 2) != 0, (k & 4) != 0);
        }
    }
    Image_Unlock(p, 1);
    s32 count = 0;
    s32 stride;
    u8* pix = Image_GetLinearLevel(p, 0, &stride, 0);
    for (s32 y = 0; y < (s32)*(u16*)(p + 2); y++) {
        u8* row = pix + y * stride;
        for (s32 x = 0; x < (s32)(*(u16*)p >> 1); x++) {
            u8 b = *row;
            u8 hi = table[b >> 4];
            u8 lo = table[b & 0xF];
            if (hi == 0 || hi == 4) count++;
            if (lo == 0 || lo == 4) count++;
            *row = (u8)(((hi & 0xFF) << 4) | lo);
            row++;
        }
    }
    Image_RowsToTilesAndFlush(p, 0, 1);
    return count;
}

// arg0 is never read by the asm; kept to match the prototype in small_8007b.cpp.
// 0x80079CBC
void Welding_UpdateGunWeld(u8* arg0) {
    u8* blk = *(u8**)gWeldingState;
    s32 n = *(s32*)(blk + 0x8C);
    u8* sp[24];   // original frame holds about 21 words; n is small in practice
    u8** table = (u8**)(blk + 0x90);
    sp[0] = blk + 0x1D0;
    sp[n + 1] = blk + 0x210;
    for (s32 k = 0; k < n; k++) {
        sp[k + 1] = table[k];
    }
    WeldingGun_WeldPlates(*(u8**)(blk + 0x75C), sp, n + 2, *(u8**)(blk + 0x758));
}
}

// 0x80079E18
extern "C" void Welding_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// 0x80079FBC
extern "C" f32 Welding_GetMeter(u8* a3) {
    return WeldingMeter_GetValue(*(u8**)(a3 + 0x760));
}

extern "C" {
// 0x8007A1D0
// Transforms the point at +0x24 (plus a scaled offset from a table entry) into the output vec3 at +0x4.
void WeldingCamera_UpdatePosition(u8* arg0, f32 dt) {
    u8* e;
    u8* dst;
    f32 t;
    f32 x;
    f32 y;
    f32 z;

    PathCamera_Advance(arg0, dt);  // f1 passes through untouched (vtable slot 0x98 callers load it)
    e = *(u8**)(arg0 + 0x8) + *(s32*)(arg0 + 0x10) * 0x1C;
    t = *(f32*)(arg0 + 0x14) / *(f32*)(e + 0x18);
    x = *(f32*)(e + 0x0) + *(f32*)(e + 0xC) * t + *(f32*)(arg0 + 0x24);
    y = *(f32*)(e + 0x4) + *(f32*)(e + 0x10) * t + *(f32*)(arg0 + 0x28);
    z = *(f32*)(e + 0x8) + *(f32*)(e + 0x14) * t + *(f32*)(arg0 + 0x2C);
    dst = *(u8**)(arg0 + 0x4);
    *(f32*)(dst + 0x0) = x;
    *(f32*)(dst + 0x4) = y;
    *(f32*)(dst + 0x8) = z;
}

// 0x8007A68C
// Copies a rectangle of a scaled 4-bit bitmap into a packed 4-bit mask: for each cell, the source
// nibble's bit 1 (or bit 1 derived from bit 0 for odd columns) is OR-ed into the destination, and
// a source nibble with bit 0 set updates *flag (set to 1) and *state (0, or 2 when it was already
// non-zero and the destination nibble has bit 2).
void WeldingPlate_StampMask(u8* self, u8* rect, u8* flag, s32* state) {
    f32 sx, sy;
    s32 srcStride, dstStride;
    u8* srcObj = *(u8**)(self + 4);
    u8* srcImg = *(u8**)(srcObj + 4) + 4;
    u8* dstImg = *(u8**)(*(u8**)self + 0x24) + 4;
    fn_8007A42C(srcObj, &sx, &sy);
    u8* src = Image_GetLinearLevel(srcImg, 0, &srcStride, 1);
    u8* dst = Image_GetLinearLevel(dstImg, 0, &dstStride, 0);
    s32 rx = *(s32*)(rect + 0x0);
    s32 ry = *(s32*)(rect + 0x4);
    s32 dx = *(s32*)(rect + 0x8);
    s32 dy = *(s32*)(rect + 0xC);
    s32 w = *(s32*)(rect + 0x10);
    s32 h = *(s32*)(rect + 0x14);
    for (s32 y = 0; y < h; y++) {
        u8* srcRow = src + srcStride * (s32)(sy * (f32)(ry + y)) + ((s32)(sx * (f32)rx) >> 1);
        u8* dstRow = dst + dstStride * (dy + y) + (dx >> 1);
        for (s32 x = 0; x < w; x++) {
            s32 odd = ((x + dx) & 1) ^ 1;
            u8 sb = srcRow[(s32)(sx * (f32)(x + rx)) >> 1];
            s32 sn = sb & 0xF;
            s32 bits = sb & 2;
            if (odd != 0) bits = (sn * 0x10) & 0x20;
            s32 i = x >> 1;
            dstRow[i] |= (u8)bits;
            if (sn & 1) {
                u8 db = dstRow[i];
                s32 dn = db & 0xF;
                if (odd != 0) dn = (db >> 4) & 0xF;
                if (dn & 1) {
                    *state = 0;
                    *flag = 1;
                } else if ((dn & 4) && *state != 0) {
                    *state = 2;
                    *flag = 1;
                } else {
                    *flag = 1;
                }
            }
        }
    }
    Image_RowsToTilesAndFlush(srcImg, 0, 0);
    Image_RowsToTilesAndFlush(dstImg, 0, 1);
}

// 0x8007A8D0
// Converts two world-space rects (a2..a5 are the corner points) into the pixel rects stored in out:
// out[0..5] from the first viewport pair, out[6]/[7] the viewport size.
void WeldingPlate_WorldRectsToPixels(u8* arg0, u8* out, f32* a2, f32* a3, f32* a4, f32* a5) {
    f32 A[2];
    f32 B[2];
    f32 C[2];
    f32 D[2];
    s32 w;
    s32 h;
    f32 fw;
    f32 fh;
    fn_8007C5B4(*(u8**)arg0, (u8*)A, (u8*)B);
    fn_8007A3F4(*(u8**)(arg0 + 4), (u8*)C, (u8*)D);
    fn_8007C5E4(*(u8**)arg0, &w, &h);
    fn_8007A418(*(u8**)(arg0 + 4), (u8*)&fw, (u8*)&fh);
    s32 W = (s32)fw;
    s32 H = (s32)fh;
    *(s32*)(out + 0x18) = W;
    *(s32*)(out + 0x1C) = H;

    f32 dy = D[1] - C[1];
    f32 dx = D[0] - C[0];
    s32 v = FloorMul(W, (a2[1] - C[1]) / dy);
    *(s32*)(out + 0x0) = v;
    if (v < 0) *(s32*)(out + 0x0) = 0;
    *(s32*)(out + 0x10) = FloorMul(W, (a3[1] - C[1]) / dy) - *(s32*)(out + 0x0);
    v = FloorMul(H, (a2[0] - C[0]) / dx);
    *(s32*)(out + 0x4) = v;
    if (v < 0) *(s32*)(out + 0x4) = 0;
    *(s32*)(out + 0x14) = FloorMul(H, (a3[0] - C[0]) / dx) - *(s32*)(out + 0x4);

    f32 dy2 = B[1] - A[1];
    f32 dx2 = B[0] - A[0];
    *(s32*)(out + 0x8) = FloorMul(w, (a4[1] - A[1]) / dy2);
    s32 r5 = FloorMul(w, (a5[1] - A[1]) / dy2) - *(s32*)(out + 0x8);
    if (r5 + *(s32*)(out + 0x8) > w) r5 = w - *(s32*)(out + 0x8);
    if (r5 + *(s32*)(out + 0x0) > W) r5 = W - *(s32*)(out + 0x0);
    *(s32*)(out + 0x10) = r5;
    *(s32*)(out + 0xC) = h - FloorMul(h, (a5[0] - A[0]) / dx2);
    s32 r6 = (h - FloorMul(h, (a4[0] - A[0]) / dx2)) - *(s32*)(out + 0xC);
    if (r6 + *(s32*)(out + 0x4) > H) r6 = H - *(s32*)(out + 0x4);
    if (r6 + *(s32*)(out + 0xC) > h) r6 = h - *(s32*)(out + 0x8);
    *(s32*)(out + 0x14) = r6;
}

// 0x8007AC80
// Offsets rect corners A,B by the object's position, clamps them to the bounds C (max of the
// lower) / D (min of the upper) given limits E / F, and returns 1 (with the offset removed and
// the corners rewritten as A = (-B.x, ..), B = (-A.x, ..)) when the clipped rect is non-empty.
s32 WeldingPlate_ClipRect(u8* self, f32* a, f32* b, f32* c, f32* d, f32* e, f32* f) {
    u8* sub = *(u8**)(*(u8**)(*(u8**)(self + 4)) + 4);
    f32 px = *(f32*)(sub + 0x0);
    f32 pz = *(f32*)(sub + 0x8);
    fn_8007C5D8(*(u8**)self);
    a[0] = a[0] + px;
    b[0] = b[0] + px;
    a[1] = a[1] + pz;
    b[1] = b[1] + pz;
    f32 v;
    v = c[0]; if (!(v > e[0])) v = e[0]; c[0] = v;
    v = d[0]; if (!(v < f[0])) v = f[0]; d[0] = v;
    v = a[0]; if (!(v > c[0])) v = c[0]; c[0] = v; a[0] = v;
    v = b[0]; if (!(v < d[0])) v = d[0]; d[0] = v; b[0] = v;
    v = a[1]; if (!(v > c[1])) v = c[1]; c[1] = v; a[1] = v;
    v = b[1]; if (!(v < d[1])) v = d[1]; d[1] = v; b[1] = v;
    if (!(d[0] - c[0] > 0.0f) || !(d[1] - c[1] > 0.0f)) return 0;
    a[0] = a[0] - px;
    b[0] = b[0] - px;
    a[1] = a[1] - pz;
    b[1] = b[1] - pz;
    f32 nbx = -b[0];
    f32 nax = -a[0];
    a[0] = nbx;
    b[0] = nax;
    return 1;
}

// 0x8007B20C
// Looks the object named by lbl_805F8958 up in the zone lists, registers it via fn_8007A4B4 and
// flags the brain as active.
void Welding_FindGun(u8* self) {
    u32 hash = StringHash(lbl_805F8958);
    KPADSetPosParam(0, 0.0f, 0.45f);
    s32 found = 0;
    for (s32 z = 0; z < *(s32*)(*(u8**)gWorldState + 0x4) + 1; z++) {
        for (s32 j = 0; j < *(s32*)(ZoneRes(z) + 0x98); j++) {
            u8* obj = ((u8**)*(u8**)(ZoneRes(z) + 0x12C))[j];
            if (hash == *(u32*)(obj + 0x2C)) {
                fn_8007A4B4(self + 0x264, obj);  // lwzx r4: r4 is the matched object at the bl
                found = 1;
                break;
            }
        }
        if (found) break;
    }
    *(s32*)(self + 0x338) = 1;
    *(u32*)(self + 0x15C) |= 0x200000;
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0x2A0);
}

// PC port: the weld lands under the pointer (WeldingGun_GetAimOffset). On the console the aim offset is the remote's
// pointer times a fixed gain: the gun ends up 1/0.7 as far from the middle as the pointer (the Wii draws no cursor over
// it), and in widescreen the clamp at 0.7 keeps it from the sides of the picture. With a mouse the cursor is on screen, so
// the offset is solved for instead: the point of the gun's plane (y 0) that the view shows under the pointer, less where
// the weld point (the brush, +0x264's object) sat from the gun at the last placement, so that the weld point is under it.
// View_ProjectPointRatios gives ratios of the drawn picture at every aspect (a widened view's frustum is built widened,
// PortCullHalfWidth). Not in a savestate: it is set again at the next placement.
extern "C" void PortPointerPictureRatio(f32 px, f32 py, f32* rx, f32* ry);   // PC port (port_gfx_d3d11.cpp)
void View_ProjectPointRatios(f32* out, u8* view, const f32* pos);              // 0x8016F854
extern void* gCurrentCamera;
static f32 sWeldBrushDx, sWeldBrushDy;   // the weld point's ratios across the picture less the gun's
static void WeldAimNoteBrush(const f32* brush, f32 gx, f32 gz) {
    if (!gCurrentCamera) return;
    f32 g[3] = {gx, 0.0f, gz}, rg[3], rb[3];
    View_ProjectPointRatios(rg, (u8*)gCurrentCamera, g);
    View_ProjectPointRatios(rb, (u8*)gCurrentCamera, brush);
    sWeldBrushDx = rb[0] - rg[0];
    sWeldBrushDy = rb[1] - rg[1];
}
static void WeldAimUnderPointer(f32* off, f32 px, f32 py, const f32* base) {
    if (!gCurrentCamera || !base) return;
    f32 tx, ty;
    PortPointerPictureRatio(px, py, &tx, &ty);
    if (tx < 0.0f) tx = 0.0f;
    if (tx > 1.0f) tx = 1.0f;
    if (ty < 0.0f) ty = 0.0f;
    if (ty > 1.0f) ty = 1.0f;
    tx -= sWeldBrushDx;
    ty -= sWeldBrushDy;
    f32 ox = off[0], oz = off[2];
    for (s32 it = 0; it < 6; it++) {                 // Newton's method on the two ratios
        const f32 h = 0.05f;
        f32 p0[3] = {base[0] + ox, 0.0f, base[2] + oz}, p1[3] = {p0[0] + h, 0.0f, p0[2]}, p2[3] = {p0[0], 0.0f, p0[2] + h};
        f32 r0[3], r1[3], r2[3];
        View_ProjectPointRatios(r0, (u8*)gCurrentCamera, p0);
        const f32 ex = r0[0] - tx, ey = r0[1] - ty;
        if (fabsf(ex) < 1e-4f && fabsf(ey) < 1e-4f) break;
        View_ProjectPointRatios(r1, (u8*)gCurrentCamera, p1);
        View_ProjectPointRatios(r2, (u8*)gCurrentCamera, p2);
        const f32 a = (r1[0] - r0[0]) / h, b = (r2[0] - r0[0]) / h, c = (r1[1] - r0[1]) / h, d = (r2[1] - r0[1]) / h;
        const f32 det = a * d - b * c;
        if (fabsf(det) < 1e-6f) return;              // (the view does not see the plane: keep the console's aim)
        ox -= (d * ex - b * ey) / det;
        oz -= (a * ey - c * ex) / det;
        if (fabsf(ox) > 10.0f || fabsf(oz) > 10.0f) return;
    }
    off[0] = ox;
    off[2] = oz;
}

// 0x8007B320
// Places the linked object (+0x4) at the offset computed by WeldingGun_GetAimOffset plus arg1, sets its
// orientation block (+0xC..) from WeldingGun_AimToQuat, then moves the secondary object (+0x264->+0x4)
// by the part-table delta (record hash 0x1EB241CB, +0x5C/+0x64 minus the primary's old position).
void WeldingGun_PlaceAtAim(u8* arg0, u8* arg1) {
    f32 off[3] = {0.0f, 0.0f, 0.0f};
    f32 q[4];
    WeldingGun_GetAimOffset(off, arg0, arg1);
    WeldingGun_AimToQuat(q, arg0, off[0], off[2]);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = q[0];
    *(f32*)(o + 0x10) = q[1];
    *(f32*)(o + 0x14) = q[2];
    *(f32*)(o + 0x18) = q[3];
    MarkMoved(*(u8**)(arg0 + 0x4));
    u8* rec = *(u8**)(arg0 + 0x98) + (u32)AttachedEffects_FindRecord(arg0 + 0x94, 0x1EB241CBu) * 0xC8;
    f32 rx = *(f32*)(rec + 0x5C);
    f32 rz = *(f32*)(rec + 0x64);
    o = *(u8**)(arg0 + 0x4);
    f32 ox = *(f32*)(o + 0x0);
    f32 oz = *(f32*)(o + 0x8);
    f32 x = off[0] + *(f32*)(arg1 + 0x0);
    f32 z = off[2] + *(f32*)(arg1 + 0x8);
    *(f32*)(o + 0x0) = x;
    *(f32*)(o + 0x4) = 0.0f;
    *(f32*)(o + 0x8) = z;
    MarkMoved(*(u8**)(arg0 + 0x4));
    u8* o2 = *(u8**)(*(u8**)(arg0 + 0x264) + 0x4);
    *(f32*)(o2 + 0x0) = (rx - ox) + x;
    *(f32*)(o2 + 0x4) = 0.0f + 0.0f;
    *(f32*)(o2 + 0x8) = (rz - oz) + z;
    MarkMoved(o2);
    WeldAimNoteBrush((f32*)o2, x, z);   // PC port: where the weld point sits from the gun, for the next aim
}

// 0x8007B560
// Places the linked object (+0x4) at the fixed point lbl_806010E0 plus arg1 (y = 0) and
// refreshes its orientation block from WeldingGun_AimToQuat(0, 0).
void WeldingGun_PlaceAtIntroPos(u8* arg0, u8* arg1) {
    f32 q[4];
    u8* o = *(u8**)(arg0 + 0x4);
    f32 x = lbl_806010E0[0] + *(f32*)(arg1 + 0x0);
    f32 z = lbl_806010E0[1] + *(f32*)(arg1 + 0x8);
    *(f32*)(o + 0x0) = x;
    *(f32*)(o + 0x4) = 0.0f;
    *(f32*)(o + 0x8) = z;
    MarkMoved(*(u8**)(arg0 + 0x4));
    WeldingGun_AimToQuat(q, arg0, 0.0f, 0.0f);
    o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = q[0];
    *(f32*)(o + 0x10) = q[1];
    *(f32*)(o + 0x14) = q[2];
    *(f32*)(o + 0x18) = q[3];
    MarkMoved(*(u8**)(arg0 + 0x4));
}

// 0x8007B690
// Same as WeldingGun_PlaceAtIntroPos but the base point is the origin.
void WeldingGun_PlaceAtOutroPos(u8* arg0, u8* arg1) {
    f32 q[4];
    f32 x = 0.0f + *(f32*)(arg1 + 0x0);
    f32 z = 0.0f + *(f32*)(arg1 + 0x8);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = x;
    *(f32*)(o + 0x4) = 0.0f;
    *(f32*)(o + 0x8) = z;
    MarkMoved(*(u8**)(arg0 + 0x4));
    WeldingGun_AimToQuat(q, arg0, 0.0f, 0.0f);
    o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = q[0];
    *(f32*)(o + 0x10) = q[1];
    *(f32*)(o + 0x14) = q[2];
    *(f32*)(o + 0x18) = q[3];
    MarkMoved(*(u8**)(arg0 + 0x4));
}

// 0x8007B7BC
// Builds the orientation quaternion *arg0 from a normalised 2D input: x in [-3.2, 3.2] and
// y in [-2.4, 2.4] are clamped to 0..1, each selects a slerp between two fixed rotations
// (about Z for x, about X for y), and the two results are multiplied.
void WeldingGun_AimToQuat(f32* arg0, u8* arg1, f32 farg0, f32 farg1) {
    f32 tx, ty;
    if (farg0 <= -3.2f) {
        tx = 0.0f;
    } else if (farg0 >= 3.2f) {
        tx = 1.0f;
    } else {
        tx = (farg0 - -3.2f) / 6.4f;
    }
    if (farg1 <= -2.4f) {
        ty = 0.0f;
    } else if (farg1 >= 2.4f) {
        ty = 1.0f;
    } else {
        ty = (farg1 - -2.4f) / 4.8f;
    }
    Vec3 axisZ = {0.0f, 0.0f, 1.0f};
    Vec3 axisX = {1.0f, 0.0f, 0.0f};
    Quat q70, q60, q50;
    f32 qa[4], qb[4];
    QuatFromAxisAngle((Quat*)arg0, &axisZ, 2.1111112f);
    QuatFromAxisAngle(&q70, &axisZ, 1.3333334f);
    QuatFromAxisAngle(&q60, &axisX, 0.44444445f);
    QuatFromAxisAngle(&q50, &axisX, -0.11111111f);
    fn_80145F9C(qa, (f32*)&q70, arg0, tx);
    arg0[0] = qa[0];
    arg0[1] = qa[1];
    arg0[2] = qa[2];
    arg0[3] = qa[3];
    fn_80145F9C(qb, (f32*)&q50, (f32*)&q60, ty);
    f32 a = qb[0], b = qb[1], c = qb[2], d = qb[3];
    f32 w = arg0[3], x = arg0[0], y = arg0[1], z = arg0[2];
    f32 nx = ((y * c) + ((w * a) + (x * d))) - (z * b);
    f32 ny = (z * a) + ((y * d) + ((w * b) - (x * c)));
    f32 nw = (((w * d) - (x * a)) - (y * b)) - (z * c);
    f32 nz = (z * d) + (((w * c) + (x * b)) - (y * a));
    arg0[0] = nx;
    arg0[1] = ny;
    arg0[3] = nw;
    arg0[2] = nz;
}

// 0x8007B9E4
// Writes the three-float aim vector from the two aim axes (player slot 0x38 of the level
// info block), each clamped to +-0.7 and scaled. arg1/arg2 are not read by the body (kept to
// match the declaration in draft_miss54.cpp).
void WeldingGun_GetAimOffset(f32* arg0, u8* arg1, u8* arg2) {
    f32 x = PadRegReadFloat((*(s32*)(gScriptCtx + 0x38) * 0x10) + 0x1093);
    f32 y = PadRegReadFloat((*(s32*)(gScriptCtx + 0x38) * 0x10) + 0x1094);
    const f32 px = x, py = y;    // PC port: the pointer, for WeldAimUnderPointer
    x *= PortPointer3DScale();   // PC port: the pointer's x as on the 3D picture (widescreen narrows only the 2D layer)
    if (x < -0.7f) {
        x = -0.7f;
    }
    if (x > 0.7f) {
        x = 0.7f;
    }
    if (y < -0.7f) {
        y = -0.7f;
    }
    if (y > 0.7f) {
        y = 0.7f;
    }
    arg0[0] = x * -(3.2f / 0.7f);
    arg0[1] = 0.0f;
    arg0[2] = y * -(2.4f / 0.7f);
    WeldAimUnderPointer(arg0, px, py, (const f32*)arg2);   // PC port: the weld point under the pointer, 1:1
}

// 0x8007BABC
// Advances the blend timer (+0x390) and moves the linked object (+0x4) from the fixed point
// lbl_806010E0 toward the offset from WeldingGun_GetAimOffset (plus arg1), interpolating the orientation
// with fn_80145F9C. Sends event 0x20B1A890 once the timer reaches 1.
void WeldingGun_BlendFromIntroPos(u8* arg0, u8* arg1, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x390) + dt;
    f32 off[3];
    f32 qa[4], qb[4], qr[4];
    *(f32*)(arg0 + 0x390) = t;
    WeldingGun_GetAimOffset(off, arg0, arg1);
    WeldingGun_AimToQuat(qa, arg0, 0.0f, 0.0f);
    WeldingGun_AimToQuat(qb, arg0, off[0], off[2]);
    fn_80145F9C(qr, qa, qb, t);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = qr[0];
    *(f32*)(o + 0x10) = qr[1];
    *(f32*)(o + 0x14) = qr[2];
    *(f32*)(o + 0x18) = qr[3];
    MarkMoved(*(u8**)(arg0 + 0x4));
    f32 gx = lbl_806010E0[0];
    f32 gz = lbl_806010E0[1];
    f32 x = ((off[0] - gx) * t + gx) + *(f32*)(arg1 + 0x0);
    f32 z = ((off[2] - gz) * t + gz) + *(f32*)(arg1 + 0x8);
    o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = x;
    *(f32*)(o + 0x4) = 0.0f;
    *(f32*)(o + 0x8) = z;
    MarkMoved(*(u8**)(arg0 + 0x4));
    if (t >= 1.0f) EventSend(gEventMgr, arg0, NULL, 0x20B1A890u, 0, 0, 1, 0);
}

// 0x8007BCCC
// Reverse of WeldingGun_BlendFromIntroPos: moves from the WeldingGun_GetAimOffset offset toward the fixed point
// lbl_806010E8, then sends event 0x20B1A890 once the timer reaches 1.
void WeldingGun_BlendToOutroPos(u8* arg0, u8* arg1, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x390) + dt;
    f32 off[3];
    f32 qa[4], qb[4], qr[4];
    *(f32*)(arg0 + 0x390) = t;
    WeldingGun_GetAimOffset(off, arg0, arg1);
    WeldingGun_AimToQuat(qa, arg0, 0.0f, 0.0f);
    WeldingGun_AimToQuat(qb, arg0, off[0], off[2]);
    fn_80145F9C(qr, qb, qa, t);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0xC) = qr[0];
    *(f32*)(o + 0x10) = qr[1];
    *(f32*)(o + 0x14) = qr[2];
    *(f32*)(o + 0x18) = qr[3];
    MarkMoved(*(u8**)(arg0 + 0x4));
    f32 gx = lbl_806010E8[0];
    f32 gz = lbl_806010E8[1];
    f32 x = ((gx - off[0]) * t + off[0]) + *(f32*)(arg1 + 0x0);
    f32 y = ((0.0f - off[1]) * t + off[1]);
    f32 z = ((gz - off[2]) * t + off[2]) + *(f32*)(arg1 + 0x8);
    (void)y;
    o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = x;
    *(f32*)(o + 0x4) = 0.0f;
    *(f32*)(o + 0x8) = z;
    MarkMoved(*(u8**)(arg0 + 0x4));
    if (t >= 1.0f) EventSend(gEventMgr, arg0, NULL, 0x20B1A890u, 0, 0, 1, 0);
}

// 0x8007BEE4
// Tests every distinct object in list (n entries) with WeldingGun_WeldPlate (pair = {object, arg0+0x264}),
// sets the state flag at +0x290 to 1 if any test succeeded (0 otherwise), then moves the gauge
// at +0x298 up (state 0, clamped to 1.0) or down (state 1, clamped to 0.0) by delta * table[Experiment_GetGrade].
s32 WeldingGun_WeldPlates(u8* arg0, u8** arg1, s32 arg2, u8* arg3) {
    s32 done[14];
    u8 flag = 0;
    s32 cnt = 0;
    *(s32*)(arg0 + 0x290) = 1;
    for (s32 i = 0; i < arg2; i++) {
        s32 j = 0;
        for (; j < cnt; j++) {
            if (arg1[done[j]] == arg1[i]) break;
        }
        if (j == cnt) {
            u8* pair[2];   // fn_8007A680(pair, arg1[i], arg0 + 0x264) stores these two words
            pair[0] = arg1[i];
            pair[1] = arg0 + 0x264;
            if (WeldingGun_WeldPlate((u8*)pair, &flag, arg0 + 0x290, arg3) != 0) {
                done[cnt++] = i;
            }
        }
    }
    if (flag == 0) {
        *(s32*)(arg0 + 0x290) = 0;
    }
    s32 idx;
    if (*(s32*)(arg0 + 0x290) == 0) {
        f32 dt = *(f32*)(gWorldState + 0xC);
        idx = Experiment_GetGrade(gWorldState);
        f32 v = *(f32*)(arg0 + 0x298) + dt * lbl_80347498[idx];
        *(f32*)(arg0 + 0x298) = v;
        if (v > 1.0f) *(f32*)(arg0 + 0x298) = 1.0f;
    } else {
        f32 dt = *(f32*)(gWorldState + 0xC);
        idx = Experiment_GetGrade(gWorldState);
        f32 v = *(f32*)(arg0 + 0x298) - dt * gWeldingGunDrainRateByGrade[idx];
        *(f32*)(arg0 + 0x298) = v;
        if (v < 0.0f) *(f32*)(arg0 + 0x298) = 0.0f;
    }
    return idx;
}
}

// 0x8007C110
extern "C" void WeldingGun_ResetShakeCount(u8* a3) {
    *(s32*)(a3 + 0x29C) = 0;
}

// 0x8007C124
extern "C" u32 WeldingGun_ShookThisFrame(u8* a3) {
    return *(u8*)(a3 + 0x354);
}

// 0x8007C12C
extern "C" void WeldingGun_ResetOverheat(u8* a3) {
    f32 t0 = lbl_805FD6F0;
    *(f32*)(a3 + 0x298) = t0;
}

// 0x8007C138
extern "C" f32 WeldingGun_GetHeat(u8* a3) {
    return *(f32*)(a3 + 0x298);
}

extern "C" {
// 0x8007C140
// Fills the shared parameter table gLightFogSettings (three 4-float rows at +0x60/+0x70/+0x80 and
// two scalars) with preset A.
void WeldLightingSetWeldPreset(u8*) {
    u8* t;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x60) = lbl_80347450[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x64) = lbl_80347450[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x68) = lbl_80347450[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x6C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x70) = lbl_80347468[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x74) = lbl_80347468[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x78) = lbl_80347468[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x7C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x80) = lbl_8034745C[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x84) = lbl_8034745C[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x88) = lbl_8034745C[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x8C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x24) = 2.4f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x1C) = 0.5f;
}

// 0x8007C278
// Same as WeldLightingSetWeldPreset with preset B.
void WeldLightingSetBrokenGunPreset(u8*) {
    u8* t;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x60) = lbl_80347474[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x64) = lbl_80347474[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x68) = lbl_80347474[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x6C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x70) = lbl_8034748C[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x74) = lbl_8034748C[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x78) = lbl_8034748C[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x7C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x80) = lbl_80347480[0];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x84) = lbl_80347480[1];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x88) = lbl_80347480[2];
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x8C) = 1.0f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x24) = 1.4f;
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f); *(f32*)(t + 0x1C) = 0.9f;
}

// fn_8015EC9C is a bare blr (returns its first argument, the record table), so the record
// is taken directly. The float arguments of the original are never read.
// 0x8007C3B0
void WeldLightingStop(u8* arg0) {
    u8* rec = gLightFogSettings;
    *(f32*)(rec + 0x60) = *(f32*)(arg0 + 0x358);
    *(f32*)(rec + 0x64) = *(f32*)(arg0 + 0x35C);
    *(f32*)(rec + 0x68) = *(f32*)(arg0 + 0x360);
    *(f32*)(rec + 0x6C) = *(f32*)(arg0 + 0x364);
    *(f32*)(rec + 0x70) = *(f32*)(arg0 + 0x368);
    *(f32*)(rec + 0x74) = *(f32*)(arg0 + 0x36C);
    *(f32*)(rec + 0x78) = *(f32*)(arg0 + 0x370);
    *(f32*)(rec + 0x7C) = *(f32*)(arg0 + 0x374);
    *(f32*)(rec + 0x80) = *(f32*)(arg0 + 0x378);
    *(f32*)(rec + 0x84) = *(f32*)(arg0 + 0x37C);
    *(f32*)(rec + 0x88) = *(f32*)(arg0 + 0x380);
    *(f32*)(rec + 0x8C) = *(f32*)(arg0 + 0x384);
    *(f32*)(rec + 0x24) = *(f32*)(arg0 + 0x388);
    *(f32*)(rec + 0x1C) = *(f32*)(arg0 + 0x38C);
}

// 0x8007C50C
// Clears bits 0xDD of every byte of the cell table at +0x24 (table base from Image_GetLinearLevel),
// then flags the table dirty through Image_RowsToTilesAndFlush.
void WeldingPlate_ClearMask(u8* arg0) {
    s32 stride;
    u8* base = Image_GetLinearLevel(*(u8**)(arg0 + 0x24) + 4, 0, &stride, 0);
    for (s32 row = 0; row < (s32)*(u16*)(*(u8**)(arg0 + 0x24) + 6); ++row) {
        u8* p = base + row * stride;
        for (s32 col = 0; col < (s32)(*(u16*)(*(u8**)(arg0 + 0x24) + 4) >> 1); ++col) {
            *p &= 0xDD;
            ++p;
        }
    }
    Image_RowsToTilesAndFlush(*(u8**)(arg0 + 0x24) + 4, 0, 1);
}

// 0x8007C5FC
// Initializes a pair record: owner objects (a2 at +0, a1 at +4), mode a3 (+8) and two 3-float vectors
// (+0xC, +0x18); builds the sub-object at +0x24 and flips the visibility bit 2 on the pair
// depending on whether a2 is NULL. Returns the result of WeldingPlate_ClassifyTexture on the new sub-object.
s32 WeldingPlate_Init(u8* self, u8* a1, u8* a2, s32 a3, f32* v1, f32* v2) {
    *(s32*)(self + 0x8) = a3;
    *(u8**)(self + 0x4) = a1;
    *(u8**)(self + 0x0) = a2;
    *(f32*)(self + 0xC) = v1[0];
    *(f32*)(self + 0x10) = v1[1];
    *(f32*)(self + 0x14) = v1[2];
    *(f32*)(self + 0x18) = v2[0];
    *(f32*)(self + 0x1C) = v2[1];
    *(f32*)(self + 0x20) = v2[2];
    s32 mode = (a2 == NULL) ? 1 : 0;
    u8* sub = (u8*)fn_80070400(*(u8**)(self + 0x4));
    *(u8**)(self + 0x24) = sub;
    s32 ret = WeldingPlate_ClassifyTexture(sub + 4);
    switch (mode) {
    case 0: {
        u8* first = *(u8**)(self + 0x0);
        SetChunkBit(first, true);
        u8* second = *(u8**)(self + 0x4);
        SetChunkBitNoNull(second, false);
        break;
    }
    case 1: {
        u8* first = *(u8**)(self + 0x0);
        SetChunkBit(first, false);
        u8* second = *(u8**)(self + 0x4);
        SetChunkBitNoNull(second, true);
        break;
    }
    case 2: {
        u8* first = *(u8**)(self + 0x0);
        SetChunkBit(first, false);
        u8* second = *(u8**)(self + 0x4);
        SetChunkBitNoNull(second, false);
        break;
    }
    }
    return ret;
}

// 0x8007C958
// Places the two attached objects at arg1 plus their offsets (flagging them dirty), then rebuilds
// the box at +0x28..+0x34 from the second object's bounds shifted by its position.
void WeldingPlate_Place(u8* arg0, f32* arg1) {
    u8* a = *(u8**)arg0;
    if (a != NULL) {
        f32 x = arg1[0] + *(f32*)(arg0 + 0xc);
        f32 y = arg1[1] + *(f32*)(arg0 + 0x10);
        f32 z = arg1[2] + *(f32*)(arg0 + 0x14);
        u8* in = *(u8**)(a + 4);
        *(f32*)(in + 0x0) = x;
        *(f32*)(in + 0x4) = y;
        *(f32*)(in + 0x8) = z;
        *(u32*)(*(u8**)(a + 4) + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(a + 4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(a + 4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(a + 4) + 0x20) |= 0x10000000;
        fn_801B4EA4(a, 0);
    }
    u8* b = *(u8**)(arg0 + 4);
    {
        f32 x = arg1[0] + *(f32*)(arg0 + 0x18);
        f32 y = arg1[1] + *(f32*)(arg0 + 0x1c);
        f32 z = arg1[2] + *(f32*)(arg0 + 0x20);
        u8* in = *(u8**)(b + 4);
        *(f32*)(in + 0x0) = x;
        *(f32*)(in + 0x4) = y;
        *(f32*)(in + 0x8) = z;
        *(u32*)(*(u8**)(b + 4) + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(b + 4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(b + 4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(b + 4) + 0x20) |= 0x10000000;
        fn_801B4EA4(b, 0);
    }
    u8* bb = *(u8**)(arg0 + 4);
    typedef void* (*GetFn)(u8*);
    u8* bounds = *(u8**)((u8*)fn_801DA758((*(GetFn*)(*(u8**)bb + 0xc))(bb)) + 0x10);
    f32 b30 = *(f32*)(bounds + 0x30);
    f32 b38 = *(f32*)(bounds + 0x38);
    f32 b3c = *(f32*)(bounds + 0x3c);
    f32 b44 = *(f32*)(bounds + 0x44);
    u8* pos = *(u8**)(*(u8**)(arg0 + 4) + 4);
    f32 px = *(f32*)(pos + 0x0);
    f32 pz = *(f32*)(pos + 0x8);
    *(f32*)(arg0 + 0x28) = b30 + px;
    *(f32*)(arg0 + 0x2c) = b38 + pz;
    *(f32*)(arg0 + 0x30) = b3c + px;
    *(f32*)(arg0 + 0x34) = b44 + pz;
}

// 0x8007CB68
// Swaps which of the two linked objects (at +0 optional, at +4) is hidden: mode 0 hides the
// first and shows the second, mode 1 the opposite, mode 2 shows both; other modes do nothing.
void WeldingPlate_SetVisibleMode(u8* arg0, s32 arg1) {
    if (arg1 == 1) {
        u8* a = *(u8**)arg0;
        if (a != NULL) SetObjHidden(a, FALSE);
        SetObjHidden(*(u8**)(arg0 + 4), TRUE);
    } else if (arg1 >= 0 && arg1 < 1) {
        u8* a = *(u8**)arg0;
        if (a != NULL) SetObjHidden(a, TRUE);
        SetObjHidden(*(u8**)(arg0 + 4), FALSE);
    } else if (arg1 == 2) {
        u8* a = *(u8**)arg0;
        if (a != NULL) SetObjHidden(a, FALSE);
        SetObjHidden(*(u8**)(arg0 + 4), FALSE);
    }
}

// 0x8007CED8
// Resets the ray-probe block and stores the two per-hit-type float values looked up from Experiment_GetGrade.
u8* WeldingMeter_Construct(u8* arg0) {
    s32 hit;
    *(f32*)(arg0 + 0x0) = lbl_805FD748;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(f32*)(arg0 + 0x14) = lbl_805FD74C;
    *(s32*)(arg0 + 0x20) = 0;
    hit = Experiment_GetGrade(arg0);
    *(f32*)(arg0 + 0x18) = lbl_803474D8[hit];
    *(f32*)(arg0 + 0x1C) = lbl_803474E8[hit];
    return arg0;
}
}

// 0x8007CF94
extern "C" f32 WeldingMeter_GetScaledValue(u8* a3) {
    return *(f32*)(a3 + 0x14) / lbl_805FD750;
}

// 0x8007CFA4
extern "C" f32 WeldingMeter_GetValue(u8* a3) {
    return *(f32*)(a3 + 0x14);
}

extern "C" {
// 0x8007D004
// Tallies the cells of a grid (two flag nibbles per byte, clearing the counted bits with 0xDD),
// then moves the meter at +0x14 by the weighted counts and clamps it to 0..100.
void WeldingMeter_TallyCells(u8* arg0, u8* arg1, s32 arg2, s32 arg3) {
    s32 sp8;
    if (arg3 == 0) return;

    u8* base = Image_GetLinearLevel(arg1, 0, &sp8, 0);
    s32 neg = 0;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    for (s32 row = 0; row < arg3; row++) {
        u8* p = base + sp8 * arg2 + row * sp8;
        for (s32 i = 0; i < (s32)(*(u16*)arg1 >> 1); i++) {
            u8 b = *p;
            u32 lo = b & 0xF;
            if (!((b >> 4) & 1)) {
                *(s32*)(arg0 + 0x4) += 1;
                if ((b >> 5) & 1) *(s32*)(arg0 + 0x8) += 1;
                else neg += 1;
            }
            if (!(lo & 1)) {
                *(s32*)(arg0 + 0x4) += 1;
                if ((lo >> 1) & 1) *(s32*)(arg0 + 0x8) += 1;
                else neg += 1;
            }
            *p = *p & 0xDD;
            p += 1;
        }
    }
    Image_RowsToTilesAndFlush(arg1, 0, 1);

    s32 total = *(s32*)(arg0 + 0x4);
    s32 good = *(s32*)(arg0 + 0x8);
    f32 mulGood = lbl_805FD760;
    f32 mulBad = mulGood;
    *(s32*)(arg0 + 0xC) += total;
    *(s32*)(arg0 + 0x10) += good;
    if (total > 0) {
        if (total == good) {
            mulGood = lbl_805FD764;
            fn_800712B8();
        } else if (good == 0) {
            mulBad = lbl_805FD768;
            fn_800712B4();
        }
    }
    f32 scale = *(f32*)(arg0 + 0x0);
    f32 v = (*(f32*)(arg0 + 0x14) + mulGood * (*(f32*)(arg0 + 0x18) * ((f32)good * scale)))
          - mulBad * (*(f32*)(arg0 + 0x1C) * ((f32)neg * scale));
    *(f32*)(arg0 + 0x14) = v;
    if (v > lbl_805FD750) {
        *(f32*)(arg0 + 0x14) = lbl_805FD750;
        return;
    }
    if (v < lbl_805FD748) {
        *(f32*)(arg0 + 0x14) = lbl_805FD748;
    }
}

// 0x8007D24C
void WeldingMeter_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x14) = 50.0f;
    s32 idx = Experiment_GetGrade(arg0);
    *(f32*)(arg0 + 0x18) = lbl_803474D8[idx];
    *(f32*)(arg0 + 0x1C) = lbl_803474E8[idx];
}

// 0x8007D2C8
// Experiment screen: when the current screen set is UI_MSA_Experiments, lights the first N element
// widgets (N = 0..5 from the meter value) with the meter colour and hides the rest.
void Welding_UpdateMeterHud(u8* arg0) {
    u32 hashes[5];
    void* sets = ScreenSetsCurrent(gScreenSets);
    if (*(u32*)sets != 0xF611F736u) return;  // UI_MSA_Experiments

    f32 pct = *(f32*)(arg0 + 0x14) / lbl_805FD750;
    FloatStoreClamped(WeldingGet(), pct);
    s32 n = (s32)(lbl_805FD76C * WeldingGun_GetHeat(*(u8**)(WeldingGet() + 0x75C)));
    if (n > 5) n = 5;
    *(s32*)(arg0 + 0x20) = n;

    f32 r = lbl_805FD748;
    f32 g = r;
    f32 b = r;
    for (s32 i = 0; i < 5; i++) hashes[i] = lbl_80347D60[i];
    if (n < 6) {
        if (n >= 1) {
            r = lbl_803474C8[0];
            g = lbl_803474C8[1];
            b = lbl_803474C8[2];
        }
    }
    f32 a = lbl_805FD760;

    s32 i = 0;
    for (; i < n; i++) {
        u8* el = (u8*)ScreenSetFindElement(sets, hashes[i]);
        if (el != NULL) {
            (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x2C))(el, 0x22);
            *(f32*)(el + 0x80) = r;
            *(f32*)(el + 0x84) = g;
            *(f32*)(el + 0x88) = b;
            *(f32*)(el + 0x8C) = a;
        }
    }
    for (; n < 5; n++) {
        u8* el = (u8*)ScreenSetFindElement(sets, hashes[n]);
        if (el != NULL) {
            (*(void (**)(u8*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
}
}

extern "C" {
void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

void fn_8007A394(u8* a);                // 0x8007A394 (writes the fields at +0, +4, +8, +0x1C, +0x20)

u8* SpikeRecognizer_Construct(u8* p, s32 a4);         // 0x801F9544

extern u8 gEntityWeldingGunVtable[];               // 0x8035AED8 (vtable)

f32 fn_8007CFAC(u8* p);   // 0x8007CFAC
}

extern "C" f32 Welding_GetQuality(void);

extern "C" u32 WeldingGun_ShookThisFrame(u8*);

// 0x80077CC0
s32 WeldingShakeThisFrame(ScriptCtx* a3) {  // lint:ok the callee is WeldingGun_ShookThisFrame in the asm
    return WeldingGun_ShookThisFrame(*(u8**)((u8*)a3 + 0x10));
}

// 0x80077CD8
f32 WeldingQualityLevel(void) {  // lint:ok Welding_GetQuality is Welding_GetQuality in the asm
    return Welding_GetQuality();
}

// 0x80079FC4
extern "C" f32 Welding_GetScore(u8* a3) {
    return fn_8007CFAC(*(u8**)(a3 + 0x760));
}

// 0x8007A29C
u32 WeldingPS2WeldButtonJustPressed(void) { return 0; }

// 0x8007A2A4
u32 WeldingPS2WeldButtonReleased(void) { return 0; }

extern "C" {
// 0x8007AFC4
// Constructor: base ctor, vtable, then caches 14 float parameters from the gLightFogSettings
// table (the lookups are stubs that return the table itself).
void* WeldingGun_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(void**)arg0 = gEntityWeldingGunVtable;
    fn_8007A394(arg0 + 0x264);
    *(s32*)(arg0 + 0x29C) = 0;
    *(f32*)(arg0 + 0x298) = 0.0f;
    SpikeRecognizer_Construct(arg0 + 0x2A0, *(s32*)(gScriptCtx + 0x38));
    u8* t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x358) = *(f32*)(t + 0x60);
    *(f32*)(arg0 + 0x35C) = *(f32*)(t + 0x64);
    *(f32*)(arg0 + 0x360) = *(f32*)(t + 0x68);
    *(f32*)(arg0 + 0x364) = *(f32*)(t + 0x6C);
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x368) = *(f32*)(t + 0x70);
    *(f32*)(arg0 + 0x36C) = *(f32*)(t + 0x74);
    *(f32*)(arg0 + 0x370) = *(f32*)(t + 0x78);
    *(f32*)(arg0 + 0x374) = *(f32*)(t + 0x7C);
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x378) = *(f32*)(t + 0x80);
    *(f32*)(arg0 + 0x37C) = *(f32*)(t + 0x84);
    *(f32*)(arg0 + 0x380) = *(f32*)(t + 0x88);
    *(f32*)(arg0 + 0x384) = *(f32*)(t + 0x8C);
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x388) = *(f32*)(t + 0x24);
    t = fn_8015EC9C(gLightFogSettings, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x38C) = *(f32*)(t + 0x1C);
    return arg0;
}
}

extern "C" {
void GameFlowSignal(s32 id, s32 arg1, s32 arg2);

void fn_800D8CB0(u8* a, f32* o0, f32* o1, f32* o2, f32* o3); // 0x800D8CB0

f32 fn_800D8F90(u8* a);                     // 0x800D8F90

s32 WeldingPlate_TallyIntoMeter(u8* p, s32 h, f32 t);       // 0x8007CDBC

s32 fn_8007D2C4(s32 h, f32 t);              // 0x8007D2C4

void Welding_UpdateMeterHud(u8* p);                     // 0x8007D2C8

extern f32 lbl_805FD68C;   // 0x805FD68C

extern f32 lbl_805FD6B8;   // 0x805FD6B8
}

extern "C" {
// 0x80079ADC
// Updates the object list at +0x90 against the current frame value and signals the game flow when done.
void Welding_UpdateGame(u8* arg0, f32 farg0) {
    f32 sp14, spC, sp10, sp8;
    u8 sp18[16];
    PathCamera_GetPosition(*(u8**)(arg0 + 0x758), sp18);
    fn_800D8CB0(*(u8**)(arg0 + 0x758), &sp14, &spC, &sp10, &sp8);
    for (s32 i = *(s32*)(arg0 + 0x250); i < *(s32*)(arg0 + 0x8C); i++) {
        u8* p = *(u8**)(arg0 + i * 4 + 0x90);
        if (WeldingPlate_TallyIntoMeter(p, *(s32*)(arg0 + 0x760), sp14) != 0) {
            s32 n = *(s32*)(arg0 + 0x8C);
            for (s32 j = i + 1; j < n; j++) {
                if (*(u8**)(arg0 + i * 4 + 0x90) == *(u8**)(arg0 + j * 4 + 0x90)) {
                    WeldingPlate_Place(*(u8**)(arg0 + j * 4 + 0x90), (f32*)(arg0 + j * 0xC + 0xE0));
                    break;
                }
            }
            *(s32*)(arg0 + 0x250) = *(s32*)(arg0 + 0x250) + 1;
        }
    }
    WeldingPlate_TallyIntoMeter(arg0 + 0x1D0, *(s32*)(arg0 + 0x760), sp14);
    WeldingPlate_TallyIntoMeter(arg0 + 0x210, *(s32*)(arg0 + 0x760), sp14);
    fn_8007D2C4(*(s32*)(arg0 + 0x760), farg0);
    Welding_UpdateMeterHud(*(u8**)(arg0 + 0x760));
    if (fn_800D8F90(*(u8**)(arg0 + 0x758)) == lbl_805FD6B8) {
        GameFlowSignal(-0x39F737BE, 0, 0);
    }
    if (WeldingMeter_GetScaledValue((u8*)(*(s32*)(arg0 + 0x760))) <= lbl_805FD68C) {
        GameFlowSignal(0x117741C3, 0, 0);
    }
}
}

#include "game/node_ref.h"

extern "C" {
s32   WeldingPlate_ClassifyTexture(u8* p);                  // 0x80079440

extern f32       lbl_805FD688;

extern f32       lbl_805FD6C8;
}

extern f32 lbl_805FD6C4;

// 0x8007A394
extern "C" void fn_8007A394(u8* a3) {
    f32 t0 = lbl_805FD6C4;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(f32*)(a3 + 0x1c) = t0;
    *(f32*)(a3 + 0x20) = t0;
}

// 0x8007A3F4
extern "C" void fn_8007A3F4(u8* a3, u8* out1, u8* out2) {
    f32 v0 = *(f32*)(a3 + 0xC);
    f32 v1 = *(f32*)(a3 + 0x10);
    f32 v2 = *(f32*)(a3 + 0x14);
    f32 v3 = *(f32*)(a3 + 0x18);
    *(f32*)out1 = v0;
    *(f32*)(out1 + 0x4) = v1;
    *(f32*)out2 = v2;
    *(f32*)(out2 + 0x4) = v3;
}

// 0x8007A418
extern "C" void fn_8007A418(u8* a3, u8* a4, u8* a5) {
    *(f32*)(a4 + 0x0) = *(f32*)(a3 + 0x1C);
    *(f32*)(a5 + 0x0) = *(f32*)(a3 + 0x20);
}

extern "C" {
// 0x8007A4B4
void fn_8007A4B4(u8* obj, u8* src) {
    u8* tmp;
    u16 sx;
    u16 sy;
    f32 hw;
    f32 hh;
    f32 a;
    f32 b;

    *(void**)(obj + 0x0) = src;
    tmp = (u8*)fn_80070400(src);
    *(void**)(obj + 0x4) = tmp;

    hw = *(f32*)(obj + 0x1C);
    hh = *(f32*)(obj + 0x20);
    a = lbl_805FD6C8 * hw;
    b = lbl_805FD6C8 * hh;

    sx = *(u16*)(tmp + 0x4);
    sy = *(u16*)(tmp + 0x6);
    *(f32*)(obj + 0x28) = (f32)sx / hw;
    *(f32*)(obj + 0x24) = (f32)sy / hh;

    WeldingPlate_ClassifyTexture(tmp + 0x4);

    *(f32*)(obj + 0x14) = a * lbl_805FD688;
    *(f32*)(obj + 0xC) = -a * lbl_805FD688;
    *(f32*)(obj + 0x10) = -b * lbl_805FD688;
    *(f32*)(obj + 0x18) = b * lbl_805FD688;
}
}

// 0x8007C4AC
extern "C" void fn_8007C4AC(u8* a3) {
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(s32*)(a3 + 0x8) = 0;
    *(s32*)(a3 + 0x24) = 0;
    *(s32*)(a3 + 0x38) = 0;
    *(u8*)(a3 + 0x3C) = 0;
}

// 0x8007C5B4
extern "C" void fn_8007C5B4(u8* a3, u8* out1, u8* out2) {
    f32 v0 = *(f32*)(a3 + 0x28);
    f32 v1 = *(f32*)(a3 + 0x2C);
    f32 v2 = *(f32*)(a3 + 0x30);
    f32 v3 = *(f32*)(a3 + 0x34);
    *(f32*)out1 = v0;
    *(f32*)(out1 + 0x4) = v1;
    *(f32*)out2 = v2;
    *(f32*)(out2 + 0x4) = v3;
}

// 0x8007C5D8
extern "C" s32 fn_8007C5D8(u8* a3) {
    // Two hops: the pointer at +4 names a block whose +4 word is the value.
    u8* block = *(u8**)(a3 + 4);
    return *(s32*)(block + 4);
}

// 0x8007C5E4
// Stores the two halfwords at +0x4 and +0x6 of the block at +0x24 of a3 into a4 and a5; returns that block.
extern "C" u8* fn_8007C5E4(u8* a3, s32* a4, s32* a5) {
    u8* block = *(u8**)(a3 + 0x24);
    *a4 = *(u16*)(block + 0x4);
    *a5 = *(u16*)(block + 0x6);
    return block;
}

extern "C" {
// 0x8007C8CC
void fn_8007C8CC(f32* arg0, u8* arg1, f32* arg2) {
    u8* a = *(u8**)(arg1 + 0x8);
    u8* b = *(u8**)a;
    s32 n = *(s32*)(a + 0x24);
    u8* e = b + (n - 1) * 0x28;
    f32 x = arg2[0] - *(f32*)(b + 0xC);
    f32 y = arg2[1] - *(f32*)(b + 0x10);
    f32 z = arg2[2] - *(f32*)(b + 0x14);

    arg0[0] = *(f32*)(e + 0xC) + x;
    arg0[1] = *(f32*)(e + 0x10) + y;
    arg0[2] = *(f32*)(e + 0x14) + z;
}

// 0x8007CF54
// Deleting-destructor tail: frees p when del > 0, returns p.
u8* fn_8007CF54(u8* p, s32 del) {
    if (p != NULL && del > 0) {
        operator_delete(p);
    }
    return p;
}

// 0x8007CFAC
f32 fn_8007CFAC(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0x10);
}
}

// 0x8007D2BC
extern "C" void fn_8007D2BC(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x8007D2C4
extern "C" s32 fn_8007D2C4(s32 a3, f32 f1) {
    (void)f1;
    return a3;
}

extern f32 lbl_805FF6F8;                 // 0x805FF6F8 (threshold, 1.0f)

extern f32 lbl_805FF6FC;                 // 0x805FF6FC (0.0f)

extern "C" {
extern f32 lbl_805FD6F4;  // float constant (declared in small_8007c.cpp)

extern f32 lbl_803C6940[];  // 0x803C6940

extern u8 lbl_803C6960[];  // 0x803C6960 (3-float record)
}

// 0x8007BED8
extern "C" void fn_8007BED8(u8* a3) {
    f32 t0 = lbl_805FD6F0;
    *(f32*)(a3 + 0x390) = t0;
}

extern "C" {
// 0x8007C48C
void fn_8007C48C(void) {
    lbl_803C6940[0] = lbl_805FD6F0;
    lbl_803C6940[1] = lbl_805FD6F4;
    lbl_803C6940[2] = lbl_805FD6F0;
}

// 0x8007D4BC
void fn_8007D4BC(void) {
    *(f32*)(lbl_803C6960 + 0x0) = lbl_805FD748;
    *(f32*)(lbl_803C6960 + 0x4) = lbl_805FD760;
    *(f32*)(lbl_803C6960 + 0x8) = lbl_805FD748;
}

// 0x80176D18
// Picks the animation class byte at +0xD of the owner record from the state at +0x54 and the
// owner's byte +0x34, and sets the flag byte at +0xE (moving and byte +5 set).
void SgPass0_UpdateOwnerClass(u8* arg0) {
    u8* owner = *(u8**)(arg0 + 0x0);
    u8* sub = *(u8**)(owner + 0x1C);
    s32 v = 0;
    if (sub != NULL) v = *(u8*)(sub + 0x34);
    s32 state = *(s32*)(arg0 + 0x54);
    s8 cls;
    if (state == 7) {
        cls = (v != 0) ? 2 : 1;
    } else if (state == 0) {
        if (*(f32*)(arg0 + 0x4C) < lbl_805FF6F8) {
            cls = 3;
        } else if (v == 1) {
            cls = 2;
        } else if (v == 2) {
            cls = 3;
        } else {
            cls = 1;
        }
    } else {
        cls = 3;
    }
    *(s8*)(owner + 0xD) = cls;
    f32 x = *(f32*)(arg0 + 0x38);
    f32 y = *(f32*)(arg0 + 0x3C);
    f32 z = *(f32*)(arg0 + 0x40);
    s32 zero = 0;
    if (lbl_805FF6FC == x && lbl_805FF6FC == y && lbl_805FF6FC == z) zero = 1;
    u8 flag = *(u8*)(arg0 + 0x5);
    *(u8*)(*(u8**)(arg0 + 0x0) + 0xE) = (u8)((zero == 0) && (flag != 0));
}
}
