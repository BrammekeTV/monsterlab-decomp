// Misc decompiled functions: character aim checks, lob launch, experiment actor tracking,
// light prop motion, rect conversion, turntable slot setup, experiment ring/orbit update, ...
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {

void EulerToQuat(Quat* out, const Vec3* euler);

s32  RaySceneTest(void* ray);                                         // 0x80070458 (really returns lbl_805FB124)
void ScopedLockCtor(ScopedLock* l);                                   // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                        // 0x801F53B0

void PlayExperimentSound(void* owner, u32 id, s32 vol);
void StopExperimentSound(void* owner, u32 id);

void* fn_801D40E0(s32 n);                                             // 0x801D40E0 (operator new)

f64  floor(f64 x);                                              // 0x8033ED6C (floor)

void fn_8007C5B4(u8* obj, u8* a, u8* b);
void fn_8007A3F4(u8* obj, u8* a, u8* b);
void fn_8007C5E4(u8* obj, s32* w, s32* h);
void fn_8007A418(u8* obj, u8* a, u8* b);
void fn_800690D4(u8* p, s32 a, void* params, s32 b);                  // 0x800690D4 (base ctor)
void fn_800980F8(u8* p, s32 b);                                       // 0x800980F8
void fn_800712B4(void);                                               // 0x800712B4
void fn_800712B8(void);                                               // 0x800712B8
void fn_80070FD8(u8* obj);                                            // 0x80070FD8

s32  LabExperimentGrade(u8* lab);

u8* fn_80077D1C(u8* p);   // 0x80077D1C
u8* fn_800756E0(u8* p);   // 0x800756E0
u8* fn_8009F8E8(u8* p);   // 0x8009F8E8
u8* fn_8007D4DC(u8* p);   // 0x8007D4DC
u8* fn_8008ED38(u8* p);   // 0x8008ED38
u8* fn_800940BC(u8* p);   // 0x800940BC
u8* fn_80099AF4(u8* p);   // 0x80099AF4
u8* fn_800A79A0(u8* p);   // 0x800A79A0
u8* fn_80086BE8(u8* p);   // 0x80086BE8
u8* fn_800B2384(u8* p);   // 0x800B2384
u8* fn_800B9AA0(u8* p);   // 0x800B9AA0
u8* fn_800CE480(u8* p);   // 0x800CE480
u8* fn_800D02C0(u8* p);   // 0x800D02C0

extern s32 gScreenHeight;           // 0x805F938C
extern s32 gScreenWidth;            // 0x805F9388
extern void* gLab;                  // 0x805FBBC8
extern u8 gWorldState[];            // 0x803E6D00

extern f32 lbl_80346FA0[];          // 0x80346FA0
extern f32 lbl_80347040[];          // 0x80347040
extern f32 lbl_80347050[];          // 0x80347050
extern f32 lbl_80347060[];          // 0x80347060
extern u8 lbl_803C4298[];           // 0x803C4298

extern u8* lbl_805FB120;            // 0x805FB120 (tracked actor)
extern u8* lbl_805FB134;            // 0x805FB134 (experiment object)
extern s32 lbl_805FB124;            // 0x805FB124
extern u8 lbl_8035B8F0[];            // 0x8035B8F0 (vtable)
}

typedef void (*VFn)(u8*, s32);
typedef void (*VFn0)(u8*);

static const u32 kHashRattle = 0x1228CC56u;    // "reactor_leak_plate_rattle_01"
static const u32 kHashTestObj = 0x7330664Au;   // "test_object_01A"

static inline f32 Clamp01(f32 v) {
    if (v < 0.0f) return 0.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

// floor(n * frac) as an int.
static inline s32 FloorMul(s32 n, f32 frac) {
    return (s32)(f32)floor((f64)((f32)n * frac));
}

// Number of occupied slots (slot + 0x26C > 0) among the *(p + 0x1B4) pointers at p + 0x9C.
static s32 CountActiveSlots(u8* p) {
    s32 n = 0;
    s32 cnt = *(s32*)(p + 0x1B4);
    for (s32 i = 0; i < cnt; i++) {
        u8* slot = *(u8**)(p + 0x9C + i * 4);
        if (slot != NULL && *(u8*)(slot + 0x26C) > 0) n++;
    }
    return n;
}

// Type-1 check on the experiment object: returns NULL when the tag at +0 is not 1.
static inline u8* AsExperiment(u8* p) {
    if (p != NULL && *(s32*)p != 1) return NULL;
    return p;
}

extern "C" {

// 0x8006FD18
// Experiment setup: caches the lab grade, creates the experiment object for the current experiment type
// (lbl_803C4298 + 0x1C) into lbl_805FB134, remembers and notifies the "test_object_01A" actor, then
// resets the experiment object's fields.
void fn_8006FD18(void) {
    lbl_805FB124 = LabExperimentGrade((u8*)gLab);
    u8* obj;
    switch (lbl_803C4298[0x1C]) {
    case 8:  obj = (u8*)fn_801D40E0(0xA48);  if (obj != NULL) obj = fn_800B2384(obj); lbl_805FB134 = obj; break;
    case 9:  obj = (u8*)fn_801D40E0(0x1C4);  if (obj != NULL) obj = fn_80099AF4(obj); lbl_805FB134 = obj; break;
    case 12: obj = (u8*)fn_801D40E0(0x3B0);  if (obj != NULL) obj = fn_8007D4DC(obj); lbl_805FB134 = obj; break;
    case 13: obj = (u8*)fn_801D40E0(0x83C);  if (obj != NULL) obj = fn_80086BE8(obj); lbl_805FB134 = obj; break;
    case 15: obj = (u8*)fn_801D40E0(0x3D14); if (obj != NULL) obj = fn_800D02C0(obj); lbl_805FB134 = obj; break;
    case 16: obj = (u8*)fn_801D40E0(0x738);  if (obj != NULL) obj = fn_800A79A0(obj); lbl_805FB134 = obj; break;
    case 19: obj = (u8*)fn_801D40E0(0x48C);  if (obj != NULL) obj = fn_800B9AA0(obj); lbl_805FB134 = obj; break;
    case 21: obj = (u8*)fn_801D40E0(0x6E4);  if (obj != NULL) obj = fn_800940BC(obj); lbl_805FB134 = obj; break;
    case 22: obj = (u8*)fn_801D40E0(0x828);  if (obj != NULL) obj = fn_8008ED38(obj); lbl_805FB134 = obj; break;
    case 23: obj = (u8*)fn_801D40E0(0xD04);  if (obj != NULL) obj = fn_8009F8E8(obj); lbl_805FB134 = obj; break;
    case 25: obj = (u8*)fn_801D40E0(0x6E0);  if (obj != NULL) obj = fn_800756E0(obj); lbl_805FB134 = obj; break;
    case 26: obj = (u8*)fn_801D40E0(0x3C10); if (obj != NULL) obj = fn_800CE480(obj); lbl_805FB134 = obj; break;
    case 27: obj = (u8*)fn_801D40E0(0x111C); if (obj != NULL) obj = fn_80077D1C(obj); lbl_805FB134 = obj; break;
    default: break;
    }

    u8* list = *(u8**)(*(u8**)gWorldState + 0x1A4);
    s32 total = *(s32*)(list + 0x94) + *(s32*)(list + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* l = *(u8**)(*(u8**)gWorldState + 0x1A4);
        s32 cnt = *(s32*)(l + 0x94);
        u8* actor;
        u8* rec;
        if (i < cnt) {
            actor = *(u8**)(*(u8**)(l + 0x120) + i * 4);
            rec = *(u8**)(l + 0x8C) + i * 0x40;
        } else {
            s32 j = i - cnt;
            actor = *(u8**)(*(u8**)(l + 0x12C) + j * 4);
            rec = *(u8**)(l + 0x90) + j * 0x40;
        }
        if ((*(s32*)(rec + 0x1C) & 0x40) && (*(s32*)(rec + 0x20) & 1) && actor != NULL) {
            u8* sub = *(u8**)(actor + 0x9C);
            u32 hash = sub != NULL ? *(u32*)(sub + 0x8) : 0;
            if (hash == kHashTestObj) {
                lbl_805FB120 = actor;
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFn*)(*(u8**)actor + 0x18))(actor, 0);
                ScopedLockDtor(&lock, -1);
            }
        }
    }

    if (lbl_805FB134 != NULL) {
        u8* p = AsExperiment(lbl_805FB134);
        (*(VFn0*)(*(u8**)(p + 0x4) + 0x54))(p);
    }
    *(f32*)(AsExperiment(lbl_805FB134) + 0x74) = 0.0f;
    *(f32*)(AsExperiment(lbl_805FB134) + 0x78) = 0.0f;
    *(f32*)(AsExperiment(lbl_805FB134) + 0x7C) = 0.5f;
    *(f32*)(AsExperiment(lbl_805FB134) + 0x80) = 0.5f;
    *(f32*)(AsExperiment(lbl_805FB134) + 0x84) = 0.5f;
    fn_80070FD8(AsExperiment(lbl_805FB134));
    *(f32*)(AsExperiment(lbl_805FB134) + 0x88) = 0.0f;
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

// 0x8008B430
// Constructor: base ctor, vtable, then the 3x3 grid of slot positions (screen layout with 5% side
// margins, 5% top and 20% bottom) and their orientation quats from nine Euler triples.
u8* fn_8008B430(u8* arg0, s32 a, void* params, s32 b) {
    fn_800690D4(arg0, a, params, b);
    *(void**)arg0 = lbl_8035B8F0;
    *(s32*)(arg0 + 0x264) = -1;
    *(u8*)(arg0 + 0x268) = 1;
    *(f32*)(arg0 + 0x26C) = 0.0f;
    *(f32*)(arg0 + 0x270) = 0.0f;
    *(f32*)(arg0 + 0x274) = 0.0f;
    *(f32*)(arg0 + 0x278) = 1.0f;
    *(f32*)(arg0 + 0x27C) = 0.0f;
    *(f32*)(arg0 + 0x280) = 0.0f;
    *(f32*)(arg0 + 0x284) = 0.0f;
    *(f32*)(arg0 + 0x288) = 0.0f;
    *(f32*)(arg0 + 0x28C) = 1.0f;
    *(u8*)(arg0 + 0x290) = 0;
    *(s32*)(arg0 + 0x35C) = 0;
    *(s32*)(arg0 + 0x360) = -1;
    *(s32*)(arg0 + 0x364) = 0;
    *(s32*)(arg0 + 0x368) = 0;
    *(s32*)(arg0 + 0x36C) = -1;
    *(s32*)(arg0 + 0x370) = 0;
    *(s32*)(arg0 + 0x374) = 0;
    *(s32*)(arg0 + 0x378) = 0;
    *(s32*)(arg0 + 0x4CC) = 0;

    f32 W = (f32)gScreenWidth;
    f32 H = (f32)gScreenHeight;
    f32 L = (5.0f * W) / 100.0f;
    f32 R = (5.0f * W) / 100.0f;
    f32 T = (5.0f * H) / 100.0f;
    f32 B = (20.0f * H) / 100.0f;
    f32 cw = ((W - L) - R) / 3.0f;
    f32 ch = ((H - T) - B) / 3.0f;
    f32 halfw = cw * 0.5f;
    f32 halfh = ch * 0.5f;
    f32 col0 = L + halfw;
    f32 col1 = halfw + (L + cw);
    f32 col2 = halfw + (L + (2.0f * cw));
    f32 row0 = T + halfh;
    f32 row1 = halfh + (T + ch);
    f32 row2 = halfh + (T + (2.0f * ch));
    // slot i: quat at +0x37C + i * 0x18, screen position (x, y) at +0x38C + i * 0x18
    *(f32*)(arg0 + 0x38C) = col0;  *(f32*)(arg0 + 0x390) = row0;
    *(f32*)(arg0 + 0x3A4) = col1;  *(f32*)(arg0 + 0x3A8) = row0;
    *(f32*)(arg0 + 0x3BC) = col2;  *(f32*)(arg0 + 0x3C0) = row0;
    *(f32*)(arg0 + 0x3D4) = col0;  *(f32*)(arg0 + 0x3D8) = row1;
    *(f32*)(arg0 + 0x3EC) = col1;  *(f32*)(arg0 + 0x3F0) = row1;
    *(f32*)(arg0 + 0x404) = col2;  *(f32*)(arg0 + 0x408) = row1;
    *(f32*)(arg0 + 0x41C) = col0;  *(f32*)(arg0 + 0x420) = row2;
    *(f32*)(arg0 + 0x434) = col1;  *(f32*)(arg0 + 0x438) = row2;
    *(f32*)(arg0 + 0x44C) = col2;  *(f32*)(arg0 + 0x450) = row2;

    // Euler angle triples (x, y, z) at +0x454 + i * 0xC
    static const f32 kEuler[9][3] = {
        { -0.33333334f, 0.0f, 0.7777778f },
        { -0.22222222f, 0.0f, 0.0f },
        { -0.33333334f, 0.0f, -0.7777778f },
        { -0.8888889f, 0.0f, 0.8888889f },
        { -0.8888889f, 0.0f, 0.0f },
        { -0.8888889f, 0.0f, -0.8888889f },
        { -0.6666667f, 0.0f, 0.5f },
        { -0.6666667f, 0.0f, 0.0f },
        { -0.6666667f, 0.0f, -0.5f },
    };
    for (s32 i = 0; i < 9; i++) {
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x0) = kEuler[i][0];
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x4) = kEuler[i][1];
        *(f32*)(arg0 + 0x454 + i * 0xC + 0x8) = kEuler[i][2];
    }
    for (s32 i = 0; i < 9; i++) {
        EulerToQuat((Quat*)(arg0 + 0x37C + i * 0x18), (const Vec3*)(arg0 + 0x454 + i * 0xC));
    }
    return arg0;
}

// 0x800968C4
// Experiment slot meter update: counts occupied slots, then drives the meter at +0x35C from the table
// entry for the current grade (rising/falling plays the matching tick), advances the selected slot
// (+0x1D8) and starts/stops the plate rattle sound when the occupied count changes between zero/non-zero.
void fn_800968C4(u8* arg0) {
    s32 before = CountActiveSlots(arg0);
    if (*(u8**)(arg0 + 0x1D8) == NULL) return;

    *(f32*)(arg0 + 0x374) = -1.0f;
    *(f32*)(*(u8**)(arg0 + 0x90) + 0x274) = 0.08f;
    RaySceneTest(*(void**)(arg0 + 0x90));
    f32 f30 = lbl_80346FA0[RaySceneTest(NULL)];
    u8* sel = *(u8**)(arg0 + 0x1D8);
    if (*(u8*)(sel + 0x26C) > 0) {
        f32 d = lbl_80347040[RaySceneTest(NULL)];
        if (d > 0.0f) {
            fn_800712B8();
        } else if (d < 0.0f) {
            fn_800712B4();
        }
        *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d);
        sel = *(u8**)(arg0 + 0x1D8);
        fn_800980F8(sel, *(u8*)(sel + 0x26C) - 1);
        sel = *(u8**)(arg0 + 0x1D8);
        if (*(u8*)(sel + 0x26C) == 0) {
            f32 d2 = lbl_80347060[RaySceneTest(NULL)];
            if (d2 > 0.0f) {
                fn_800712B8();
            } else if (d2 < 0.0f) {
                fn_800712B4();
            }
            *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d2);
            if (f30 >= 0.0f && *(u8*)(arg0 + 0x370) == 0) {
                *(f32*)(arg0 + 0x36C) = f30;
                *(u8*)(arg0 + 0x370) = 1;
            }
        }
    } else {
        f32 d = lbl_80347050[RaySceneTest(NULL)];
        if (d > 0.0f) {
            fn_800712B8();
        } else if (d < 0.0f) {
            fn_800712B4();
        }
        *(f32*)(arg0 + 0x35C) = Clamp01(*(f32*)(arg0 + 0x35C) + d);
        sel = *(u8**)(arg0 + 0x1D8);
        if (*(u8*)(sel + 0x26C) == 0) fn_800980F8(sel, 1);
    }

    if (before == 0) {
        if (CountActiveSlots(arg0) > 0) {
            PlayExperimentSound(NULL, kHashRattle, 1);
            return;
        }
    }
    if (before > 0) {
        if (CountActiveSlots(arg0) == 0) StopExperimentSound(NULL, kHashRattle);
    }
}

}  // extern "C"
