// Small functions from the miss522 batch: deleting destructors that call the base dtor
// and free the block when del > 0, a few object teardown helpers and a battle frame update.
#include "types.h"

extern "C" {

u8*  SphereGraph_Delete(u8* p, s32 del);                  // 0x800DE5E4 (base dtor)
void World_Teardown(void* world);                     // 0x80128C20

void operator_delete(void* p);                     // 0x801D426C

}

extern "C" {

// 0x800DF4F0
// Deleting destructor: base dtor on the subobject at +0xC, then free if del > 0.
u8* CIFixedEyeLook_Delete(u8* p, s32 del) {
    if (p != NULL) {
        SphereGraph_Delete(p + 0xC, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x801292D4
// Teardown: if the flag byte at +0x4 is set, run the cleanup routine, then free if del > 0.
u8* fn_801292D4(u8* p, s32 del) {
    if (p != NULL) {
        if (*(u8*)(p + 0x4) != 0) {
            World_Teardown(p);
        }
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

}  // extern "C"
