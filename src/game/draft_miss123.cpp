// Misc decompiled functions: character aim checks, lob launch, experiment actor tracking,
// light prop motion, rect conversion, turntable slot setup, experiment ring/orbit update, ...
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {

void EulerToQuat(Quat* out, const Vec3* euler);

void ScopedLockCtor(ScopedLock* l);                                   // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                        // 0x801F53B0

void* MemAllocCounted(s32 n);                                             // 0x801D40E0 (operator new)

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                  // 0x800690D4 (base ctor)

void fn_80070FD8(u8* obj);                                            // 0x80070FD8

s32  LabExperimentGrade(u8* lab);

u8* Welding_Construct(u8* p);   // 0x80077D1C
u8* SpiritDrums_Construct(u8* p);   // 0x800756E0
u8* CastleSaw_Construct(u8* p);   // 0x8009F8E8
u8* BrainToss_Construct(u8* p);   // 0x8007D4DC
u8* RobotEvolution_Construct(u8* p);   // 0x8008ED38
u8* ReactorLeak_Construct(u8* p);   // 0x800940BC
u8* AstralRift_Construct(u8* p);   // 0x80099AF4
u8* GrowJuice_Construct(u8* p);   // 0x800A79A0
u8* Brazier_Construct(u8* p);   // 0x80086BE8
u8* ArmWrestle_Construct(u8* p);   // 0x800B2384
u8* MysticBrew_Construct(u8* p);   // 0x800B9AA0
u8* Stitching_Construct(u8* p);   // 0x800CE480
u8* GestureTest_Construct(u8* p);   // 0x800D02C0

extern s32 gScreenHeight;           // 0x805F938C
extern s32 gScreenWidth;            // 0x805F9388
extern void* gLab;                  // 0x805FBBC8
extern u8 gWorldState[];            // 0x803E6D00

extern u8 gScriptCtx[];           // 0x803C4298

extern u8* gTrackedActor;            // 0x805FB120 (tracked actor)
extern u8* gCurrentExperiment;            // 0x805FB134 (experiment object)
extern s32 gExperimentGrade;            // 0x805FB124
extern u8 lbl_8035B8F0[];            // 0x8035B8F0 (vtable)
}

typedef void (*VFn)(u8*, s32);
typedef void (*VFn0)(u8*);

static const u32 kHashTestObj = 0x7330664Au;   // "test_object_01A"

// Type-1 check on the experiment object: returns NULL when the tag at +0 is not 1.
static inline u8* AsExperiment(u8* p) {
    if (p != NULL && *(s32*)p != 1) return NULL;
    return p;
}

extern "C" {

// 0x8006FD18
// Experiment setup: caches the lab grade, creates the experiment object for the current experiment type
// (gScriptCtx + 0x1C) into gCurrentExperiment, remembers and notifies the "test_object_01A" actor, then
// resets the experiment object's fields.
void Experiment_Setup(void) {
    gExperimentGrade = LabExperimentGrade((u8*)gLab);
    u8* obj;
    switch (gScriptCtx[0x1C]) {
    case 8:  obj = (u8*)MemAllocCounted(0xA48);  if (obj != NULL) obj = ArmWrestle_Construct(obj); gCurrentExperiment = obj; break;
    case 9:  obj = (u8*)MemAllocCounted(0x1C4);  if (obj != NULL) obj = AstralRift_Construct(obj); gCurrentExperiment = obj; break;
    case 12: obj = (u8*)MemAllocCounted(0x3B0);  if (obj != NULL) obj = BrainToss_Construct(obj); gCurrentExperiment = obj; break;
    case 13: obj = (u8*)MemAllocCounted(0x83C);  if (obj != NULL) obj = Brazier_Construct(obj); gCurrentExperiment = obj; break;
    case 15: obj = (u8*)MemAllocCounted(0x3D14); if (obj != NULL) obj = GestureTest_Construct(obj); gCurrentExperiment = obj; break;
    case 16: obj = (u8*)MemAllocCounted(0x738);  if (obj != NULL) obj = GrowJuice_Construct(obj); gCurrentExperiment = obj; break;
    case 19: obj = (u8*)MemAllocCounted(0x48C);  if (obj != NULL) obj = MysticBrew_Construct(obj); gCurrentExperiment = obj; break;
    case 21: obj = (u8*)MemAllocCounted(0x6E4);  if (obj != NULL) obj = ReactorLeak_Construct(obj); gCurrentExperiment = obj; break;
    case 22: obj = (u8*)MemAllocCounted(0x828);  if (obj != NULL) obj = RobotEvolution_Construct(obj); gCurrentExperiment = obj; break;
    case 23: obj = (u8*)MemAllocCounted(0xD04);  if (obj != NULL) obj = CastleSaw_Construct(obj); gCurrentExperiment = obj; break;
    case 25: obj = (u8*)MemAllocCounted(0x6E0);  if (obj != NULL) obj = SpiritDrums_Construct(obj); gCurrentExperiment = obj; break;
    case 26: obj = (u8*)MemAllocCounted(0x3C10); if (obj != NULL) obj = Stitching_Construct(obj); gCurrentExperiment = obj; break;
    case 27: obj = (u8*)MemAllocCounted(0x111C); if (obj != NULL) obj = Welding_Construct(obj); gCurrentExperiment = obj; break;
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
                gTrackedActor = actor;
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFn*)(*(u8**)actor + 0x18))(actor, 0);
                ScopedLockDtor(&lock, -1);
            }
        }
    }

    if (gCurrentExperiment != NULL) {
        u8* p = AsExperiment(gCurrentExperiment);
        (*(VFn0*)(*(u8**)(p + 0x4) + 0x54))(p);
    }
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x74) = 0.0f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x78) = 0.0f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x7C) = 0.5f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x80) = 0.5f;
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x84) = 0.5f;
    fn_80070FD8(AsExperiment(gCurrentExperiment));
    *(f32*)(AsExperiment(gCurrentExperiment) + 0x88) = 0.0f;
}

// 0x8008B430
// Constructor: base ctor, vtable, then the 3x3 grid of slot positions (screen layout with 5% side
// margins, 5% top and 20% bottom) and their orientation quats from nine Euler triples.
u8* BrazierWand_Construct(u8* arg0, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(arg0, a, params, b);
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

}  // extern "C"
