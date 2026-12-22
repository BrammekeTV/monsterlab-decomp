// Misc decompiled functions: ray-test spawn positions, grid placement, world size, alert lookup,
// zone teardown, vector/matrix orthogonalisation helpers.
#include <math.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

void  fn_8003DA7C(void);                                        // 0x8003DA7C

u32   ObjDbClearCounts(void* db);                                    // 0x800D3D50 (clears three counters of the object database)
void  PathCheckFullyConnected(void* db);                                    // 0x800D3D6C
void  ObjDbAddPath(void* db, u8* p);                             // 0x800D41F4
void  ObjDbAddNode(void* db, u8* p);                             // 0x800D424C

void  fn_801070B0(s32 a);                                       // 0x801070B0
void  Entity_ConstructByType(u8* p, s32 a1, s32 a2);                       // 0x8012F8B8
void  Zone_TeardownObjects(u8* self, u8* zones);                         // 0x8012FD0C
void  fn_8012FFA4(void);                                        // 0x8012FFA4

void  RenderObjectWorld_Construct(u8* p);                                       // 0x801DA81C
void  fn_801DB160(u8* p);                                       // 0x801DB160
void  TaskList_Release(void* p);                                     // 0x801E7E28

extern u8    gGame[];             // 0x803B53A0

extern void* gObjDb;              // 0x805FB180

}

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

extern "C" {

// 0x8013006C
// Tears down the loaded world: frees the zone resources, the two owned objects (+0x1B0, +0x1BC),
// releases each zone's +0x50 resource, and (when the object DB is live and not in mode gGame+0xFE0)
// re-registers the world's two object lists with it.
void WorldUnloadLevel(u8* self) {
    fn_8012FFA4();
    Zone_TeardownObjects(self, *(u8**)(*(u8**)self + 0x1A4));
    TaskList_Release(*(void**)(*(u8**)self + 0x1C8));
    u8* obj = **(u8***)(*(u8**)self + 0x1B0);
    if (obj != NULL) {
        RenderObjectWorld_Construct(obj);
        fn_801DB160(obj);
    }
    obj = **(u8***)(*(u8**)self + 0x1BC);
    if (obj != NULL) {
        RenderObjectWorld_Construct(obj);
        fn_801DB160(obj);
    }
    s32 i;
    for (i = 0; i <= *(s32*)(*(u8**)self + 4); i++) {
        u8* res = *(u8**)(*(u8**)(*(u8**)self + 0x1A4) + i * gZoneResourceSize + 0x50);
        if (res != NULL) Entity_ConstructByType(res, 1, 0);
    }
    fn_801070B0(0);
    if (gObjDb != NULL && *(s32*)(gGame + 0xFE0) == 0) {
        ObjDbClearCounts(gObjDb);
        for (i = 0; i < *(s32*)(*(u8**)self + 0x30); i++) {
            ObjDbAddNode(gObjDb, *(u8**)(*(u8**)(*(u8**)self + 0x2C) + i * 4));
        }
        for (i = 0; i < *(s32*)(*(u8**)self + 0x3C); i++) {
            ObjDbAddPath(gObjDb, *(u8**)(*(u8**)(*(u8**)self + 0x38) + i * 4));
        }
        PathCheckFullyConnected(gObjDb);
    }
    fn_8003DA7C();
}

}  // extern "C"
