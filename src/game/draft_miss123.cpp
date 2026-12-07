// Misc decompiled functions: character aim checks, lob launch, experiment actor tracking,
// light prop motion, rect conversion, turntable slot setup, experiment ring/orbit update, ...
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {

void ScopedLockCtor(ScopedLock* l);                                   // 0x801F5384
void ScopedLockDtor(ScopedLock* l, s32 flags);                        // 0x801F53B0

void* MemAllocCounted(s32 n);                                             // 0x801D40E0 (operator new)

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

extern void* gLab;                  // 0x805FBBC8
extern u8 gWorldState[];            // 0x803E6D00

extern u8 gScriptCtx[];           // 0x803C4298

extern u8* gTrackedActor;            // 0x805FB120 (tracked actor)
extern u8* gCurrentExperiment;            // 0x805FB134 (experiment object)
extern s32 gExperimentGrade;            // 0x805FB124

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

}  // extern "C"
