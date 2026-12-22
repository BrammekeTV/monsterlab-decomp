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

u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74
void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

void  Welding_FindZoneObjects(u8* self);                                          // 0x800784EC
void  Welding_BuildPlates(u8* p);                                             // 0x80078BB8
void  Welding_LayoutPlates(u8* p);                                             // 0x80079004

void  Welding_FindGun(u8* obj);                                           // 0x8007B20C
void  fn_8007C4AC(u8* p);                                             // 0x8007C4AC
u8*   Welding_DeletingDtor(u8* p, s32 del);                                    // 0x8007C4CC
u8*   WeldingMeter_Construct(u8* self);                                          // 0x8007CED8

void* MemAllocCounted(s32 n);                                             // 0x801D40E0

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8

extern u8  gWorldState[];         // 0x803E6D00 (first word = world block pointer)

extern u8  gWeldingExperimentVtable[];        // 0x8035AD08 (vtable)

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
    *(void**)(arg0 + 0x4) = (void*)gWeldingExperimentVtable;
    fn_8007C4AC(arg0 + 0x1D0);
    fn_8007C4AC(arg0 + 0x210);
    *(s32*)(arg0 + 0x250) = 0;
    __construct_array((u8*)(arg0 + 0x258), (void (*)(void))fn_8007C4AC, (void (*)(void*, s32))((void (*)(void))Welding_DeletingDtor), 0x40, 0x14);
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

}  // extern "C"
