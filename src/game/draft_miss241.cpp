// Missing functions batch 241: projectile/camera-follow object setup (GrowJuiceProjectile_Hide ... GrowJuiceWeaponBase_Place),
// slot registration, controller lookup (SawBlade_ReadTilt) and the path database helpers (ObjDbAddNodeToGroup, NodeRecordCopy).
#include <math.h>
#include "types.h"
#include "engine/math.h"

extern "C" {

extern u8 gWorldState[];       // 0x803E6D00

}

// Sets the four "position/orientation changed" flag bits on the object's scene record.

extern "C" {

// 0x800D8100
// Copies the world's value at +0x1F4 into the record at +0x44.
void fn_800D8100(u8* rec) {
    *(s32*)(rec + 0x44) = *(s32*)(*(u8**)gWorldState + 0x1F4);
}

}  // extern "C"
