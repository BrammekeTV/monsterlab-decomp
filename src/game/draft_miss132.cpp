// Misc decompiled functions: reactor-leak meter update, screen-set push, skeleton matrix helpers,
// and the experiment-object constructors (instrument, welding, dance, ...).
#include <math.h>
#include <stdint.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u32   RandomU32(void);                                                // 0x80143460
s32   Experiment_GetGrade(void* ray);                                        // 0x80070458

u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74
void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  Welding_FindZoneObjects(u8* self);                                          // 0x800784EC
void  Welding_BuildPlates(u8* p);                                             // 0x80078BB8
void  Welding_LayoutPlates(u8* p);                                             // 0x80079004

void  Welding_FindGun(u8* obj);                                           // 0x8007B20C
void  fn_8007C4AC(u8* p);                                             // 0x8007C4AC
u8*   Welding_DeletingDtor(u8* p, s32 del);                                    // 0x8007C4CC
u8*   WeldingMeter_Construct(u8* self);                                          // 0x8007CED8

void  RobotEvolution_Init(u8* p);                                             // 0x8008F068
void  RobotEvolutionRobot_Construct(u8* p);                                             // 0x8009210C
u8*   RobotEvolutionRobot_Delete(u8* p, s32 del);                                    // 0x8009215C
void  RobotEvolutionRobot_Reset(u8* p);                                             // 0x800923DC
void  RobotEvolutionSmasher_Construct(u8* p);                                             // 0x800938A4
u8*   RobotEvolutionSmasher_Delete(u8* p, s32 del);                                    // 0x800938E0
void  fn_80091D04(u8* p);                                             // 0x80091D04
void* RobotEvolutionDoor_Delete(void* p, s32 del);                                  // 0x80091D28
void  RobotEvolutionDoor_Reset(u8* p);                                             // 0x80091E44
void  RobotEvolutionSmasher_Reset(u8* p);                                             // 0x80093A88
void  ReactorLeak_Init(u8* self);                                          // 0x800943CC
void  fn_80097574(u8* p);                                             // 0x80097574
u8*   fn_80097590(u8* p, s32 del);                                    // 0x80097590

void  AstralRift_SetupZone(u8* self);                                          // 0x80099D08
u8*   AstralObstacleList_Construct(u8* p);                                             // 0x8009B264
void AstralObstacleList_Collect(u8* self);                                             // 0x8009B320
u8*   AstralTrack_Construct(u8* p);                                             // 0x8009BE14

u8*   NISCamera_GetProp(u8* p);                                             // 0x800E4BFC
void fn_800E4CB0(u8* arg0);                                      // 0x800E4CB0
u8*   World_FindObjectKind15(u32 a0);                                            // 0x800E4D7C
void  AnimActor_Update(u8* obj, f32 t);                                    // 0x8018A948

u8*   AnimDefFindByHandle(u8* defs, s32 idx);                                 // 0x801AC184
void* MemAllocCounted(s32 n);                                             // 0x801D40E0

u8* PlanarTiltDetector_Construct(u8* arg0, s32 arg1);                                      // 0x801F6848

void  DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                                      // 0x801F94B0
u8*   SpikeRecognizer_Construct(u8* p, s32 a4);                                     // 0x801F9544

u8*   ExperimentResult_Init(u8* p);                                             // 0x802168DC
void  __construct_array(void* arr, void (*ctor)(void), void (*dtor)(void), s32 size, s32 count);  // 0x8032F1E8

extern u8  gWorldState[];         // 0x803E6D00 (first word = world block pointer)

extern f32 lbl_803462C8[];        // 0x803462C8

extern u8  lbl_8035AD08[];        // 0x8035AD08 (vtable)

extern u8  lbl_8035BC90[];        // 0x8035BC90 (vtable)
extern u8  lbl_8035C208[];        // 0x8035C208 (vtable)
extern u8  lbl_8035C890[];        // 0x8035C890 (vtable)
extern u8  gScriptCtx[];        // 0x803C4298 (+0x38 = controller)

extern u8  gWeldingState[];        // 0x805FB140 (welding object pointer slot)

}

extern "C++" s32   gZoneResourceSize;   // 0x805FB94C

static const u32 kHashCastleArcWelderA = 0x832EC9EBu;  // "castle_arc_welderA"
static const u32 kHashScrewBoltA       = 0x9EEDA0B8u;  // "screw_boltA"
static const u32 kHashScrewFlatA       = 0x71003AC5u;  // "screw_flatA"
static const u32 kHashScrewPhilA       = 0x9DCA0651u;  // "screw_philA"

typedef u8*  (*GetObjFn)(u8* self);

extern "C" {

// 0x80077D1C
// Welding-object constructor: base setup, two sub-objects and an array of twenty, clears the
// "active" bit of every prop in the world's zones, creates the helper, then scans zone 1's objects
// for the arc welder (stored at +0x75C) and the screws/bolts (their flag bits are cleared).
u8* Welding_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 0);
    *(s32*)(arg0 + 0x8C) = 0;
    *(void**)(arg0 + 0x4) = (void*)lbl_8035AD08;
    fn_8007C4AC(arg0 + 0x1D0);
    fn_8007C4AC(arg0 + 0x210);
    *(s32*)(arg0 + 0x250) = 0;
    __construct_array(arg0 + 0x258, (void (*)(void))fn_8007C4AC, (void (*)(void))Welding_DeletingDtor, 0x40, 0x14);
    *(s32*)(arg0 + 0x758) = 0;
    *(void**)(arg0 + 0x75C) = NULL;
    *(void**)(arg0 + 0x760) = NULL;
    *(s32*)(arg0 + 0x10C4) = 0;
    *(s32*)(arg0 + 0x10C8) = 0;
    *(s32*)(arg0 + 0x10CC) = 0;
    *(s32*)(arg0 + 0x10E8) = 0;
    *(s32*)(arg0 + 0x10EC) = 0;
    *(s32*)(arg0 + 0x10F0) = 0;
    *(u8**)gWeldingState = arg0;
    *(s32*)(arg0 + 0x8C) = 0xF;
    for (s32 i = 0; i <= *(s32*)(*(u8**)gWorldState + 0x4); i++) {
        for (u8 j = 0; j < *(u8*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + i * gZoneResourceSize + 0xA4); ) {
            u8* e = *(u8**)(*(u8**)(*(u8**)gWorldState + 0x1A4) + i * gZoneResourceSize + 0xA0) + (u8)j * 0x4C;
            j++;
            *(u32*)(e + 0x30) &= ~1u;
        }
    }
    u8* helper = (u8*)MemAllocCounted(0x24);
    if (helper != NULL) helper = WeldingMeter_Construct(helper);
    *(u8**)(arg0 + 0x760) = helper;
    Welding_FindZoneObjects(arg0);
    Welding_BuildPlates(arg0);
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 0x4); i++) {
        for (s32 k = 0; k < *(s32*)(zone + 0x98); k++) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + k * 4);
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            switch (type) {
            case kHashCastleArcWelderA:
                *(u8**)(arg0 + 0x75C) = obj;
                Welding_FindGun(obj);
                break;
            case kHashScrewBoltA:
            case kHashScrewFlatA:
            case kHashScrewPhilA: {
                u8* st = (*(GetObjFn*)(*(u8**)obj + 0xC))(obj);
                if (st != NULL) {
                    st = (*(GetObjFn*)(*(u8**)obj + 0xC))(obj);
                    *(u32*)(st + 0x8) &= ~2u;
                }
                u8* link = *(u8**)(obj + 0x4);
                *(u32*)(link + 0x20) &= ~2u;
                break;
            }
            }
        }
    }
    Welding_LayoutPlates(arg0);
    fn_80075264(arg0, 0x3A0);
    *(s32*)(arg0 + 0x8) = 0x1091;
    *(s32*)(arg0 + 0xC) = 0x1092;
    *(u32*)(arg0 + 0x30) = 0xEC5A0BBEu;
    *(u32*)(arg0 + 0x34) = 0x75535A04u;
    return arg0;
}

// 0x8008ED38
// Constructor for an experiment object (vtable lbl_8035BC90): base setup, three arrays of three
// sub-objects (+0xA8, +0x180, +0x1F8), a controller-bound sub-object at +0x35C, zeroed state.
u8* RobotEvolution_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 4);
    *(void**)(arg0 + 0x4) = (void*)lbl_8035BC90;
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0xA4) = 0;
    __construct_array(arg0 + 0xA8, (void (*)(void))RobotEvolutionRobot_Construct, (void (*)(void))RobotEvolutionRobot_Delete, 0x48, 3);
    __construct_array(arg0 + 0x180, (void (*)(void))RobotEvolutionSmasher_Construct, (void (*)(void))RobotEvolutionSmasher_Delete, 0x28, 3);
    __construct_array(arg0 + 0x1F8, (void (*)(void))fn_80091D04, (void (*)(void))RobotEvolutionDoor_Delete, 0x14, 3);
    ExperimentResult_Init(arg0 + 0x2A8);
    *(s32*)(arg0 + 0x354) = 1;
    *(s32*)(arg0 + 0x358) = 0;
    DirectionalSpikeRecognizer_Construct(arg0 + 0x35C, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x7E0) = -1;
    *(u8*)(arg0 + 0x7E4) = 0;
    *(f32*)(arg0 + 0x7E8) = 0.0f;
    *(f32*)(arg0 + 0x7EC) = 0.0f;
    *(f32*)(arg0 + 0x7F0) = 0.0f;
    *(s32*)(arg0 + 0x7F4) = 0;
    *(s32*)(arg0 + 0x7F8) = 0;
    *(s32*)(arg0 + 0x7FC) = 0;
    *(f32*)(arg0 + 0x800) = 0.0f;
    *(f32*)(arg0 + 0x804) = 0.0f;
    *(s32*)(arg0 + 0x818) = 0;
    *(s32*)(arg0 + 0x81C) = 0;
    *(s32*)(arg0 + 0x820) = 0;
    *(s32*)(arg0 + 0x824) = 0;
    for (s32 i = 0; i < 3; i++) {
        *(s32*)(arg0 + i * 4 + 0x98) = 0;
        RobotEvolutionRobot_Reset(arg0 + i * 0x48 + 0xA8);
        RobotEvolutionSmasher_Reset(arg0 + i * 0x28 + 0x180);
        RobotEvolutionDoor_Reset(arg0 + i * 0x14 + 0x1F8);
    }
    for (s32 o = 0x284; o <= 0x2A4; o += 4) *(s32*)(arg0 + o) = 0;
    RobotEvolution_Init(arg0);
    fn_80075264(arg0, 0x3A1);
    *(s32*)(arg0 + 0x8) = 0xFCC;
    *(s32*)(arg0 + 0xC) = 0xFCD;
    *(u32*)(arg0 + 0x30) = 0x4436EAC4u;
    *(u32*)(arg0 + 0x34) = 0xDD3FBB7Eu;
    return arg0;
}

// 0x800940BC
// Constructor for an experiment object (vtable lbl_8035C208): base setup, two controller-bound
// sub-objects (+0x1E0, +0x294), a random float at +0x368 in [0,1), an array of 27 at +0x384 and a
// zeroed block (+0x9C..+0x1D7).
u8* ReactorLeak_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 5);
    *(void**)(arg0 + 0x4) = (void*)lbl_8035C208;
    *(s32*)(arg0 + 0x90) = 0;
    *(s32*)(arg0 + 0x94) = 0;
    *(s32*)(arg0 + 0x98) = 0;
    *(s32*)(arg0 + 0x1B4) = 0;
    *(s32*)(arg0 + 0x1D8) = 0;
    *(s32*)(arg0 + 0x1DC) = 0;
    SpikeRecognizer_Construct(arg0 + 0x1E0, *(s32*)(gScriptCtx + 0x38));
    PlanarTiltDetector_Construct(arg0 + 0x294, *(s32*)(gScriptCtx + 0x38));
    *(f32*)(arg0 + 0x358) = 0.0f;
    *(f32*)(arg0 + 0x35C) = 0.0f;
    *(f32*)(arg0 + 0x360) = 0.0f;
    *(f32*)(arg0 + 0x364) = 0.0f;
    u32 rnd = RandomU32();
    *(f32*)(arg0 + 0x36C) = 0.0f;
    *(u8*)(arg0 + 0x370) = 0;
    *(f32*)(arg0 + 0x374) = 0.0f;
    *(f32*)(arg0 + 0x378) = 0.0f;
    *(f32*)(arg0 + 0x368) = 2.3283064e-10f * (f32)rnd;
    *(s32*)(arg0 + 0x37C) = 0;
    __construct_array(arg0 + 0x384, (void (*)(void))fn_80097574, (void (*)(void))fn_80097590, 0x20, 0x1B);
    for (s32 o = 0x9C; o < 0x1D8; o += 4) *(s32*)(arg0 + o) = 0;
    ReactorLeak_Init(arg0);
    fn_80075264(arg0, 0x3A3);
    *(s32*)(arg0 + 0x8) = 0xFB9;
    *(s32*)(arg0 + 0xC) = 0xFBA;
    *(u32*)(arg0 + 0x30) = 0xBA036DE3u;
    *(u32*)(arg0 + 0x34) = 0x230A3C59u;
    return arg0;
}

// 0x80099AF4
// Constructor for an experiment object (vtable lbl_8035C890): base setup, sub-objects at +0x9C and
// +0x180, zeroed state, then looks up the prop of the +0x180 sub-object, sets flag bit 0x10000 on
// its animation entry and bit 1 of its +0x15C word, and kicks its first object with time 0.
u8* AstralRift_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 0xC);
    *(void**)(arg0 + 0x4) = (void*)lbl_8035C890;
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

}  // extern "C"
