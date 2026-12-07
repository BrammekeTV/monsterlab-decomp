// Missing functions batch 241: projectile/camera-follow object setup (GrowJuiceProjectile_Hide ... GrowJuiceWeaponBase_Place),
// slot registration, controller lookup (SawBlade_ReadTilt) and the path database helpers (ObjDbAddNodeToGroup, NodeRecordCopy).
#include <math.h>
#include "types.h"
#include "engine/math.h"

extern "C" {

void  GrowJuiceProjectile_ReleaseTrails(u8* obj);                                      // 0x800ABA44

extern u8 gWorldState[];       // 0x803E6D00

}

// Sets the four "position/orientation changed" flag bits on the object's scene record.
#define MARK_DIRTY(a)                                           \
    do {                                                        \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x8000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x4000;           \
        *(u32*)(*(u8**)((a) + 0x4) + 0x20) |= 0x10000000;       \
    } while (0)

extern "C" {

// 0x800D8100
// Copies the world's value at +0x1F4 into the record at +0x44.
void fn_800D8100(u8* rec) {
    *(s32*)(rec + 0x44) = *(s32*)(*(u8**)gWorldState + 0x1F4);
}

// 0x800AB028
// Hides the object: runs GrowJuiceProjectile_ReleaseTrails, parks its scene record at (-0, -0, -1) and flags it dirty.
void GrowJuiceProjectile_Hide(u8* obj) {
    GrowJuiceProjectile_ReleaseTrails(obj);
    u8* rec = *(u8**)(obj + 0x4);
    *(f32*)(rec + 0x0) = -0.0f;
    *(f32*)(rec + 0x4) = -0.0f;
    *(f32*)(rec + 0x8) = -1.0f;
    MARK_DIRTY(obj);
}

}  // extern "C"
