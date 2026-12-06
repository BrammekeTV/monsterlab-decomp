// Missing functions batch 241: projectile/camera-follow object setup (GrowJuiceProjectile_Hide ... GrowJuiceWeaponBase_Place),
// slot registration, controller lookup (SawBlade_ReadTilt) and the path database helpers (ObjDbAddNodeToGroup, NodeRecordCopy).
#include <math.h>
#include "types.h"
#include "engine/math.h"

extern "C" {

void  GrowJuiceProjectile_ReleaseTrails(u8* obj);                                      // 0x800ABA44

u8*   fn_801483BC(s32 idx);                                      // 0x801483BC

extern u8 gWorldState[];       // 0x803E6D00
extern f32 lbl_80346B68[];     // 0x80346B68 (thresholds)
extern f32 lbl_80346B8C[];     // 0x80346B8C (values matching the thresholds)
extern u8 lbl_803C4298[];      // 0x803C4298 (+0x38 = controller index)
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

// 0x800A6F00
// Reads the current history entry (0x84-byte ring at +4) of the controller selected by lbl_803C4298+0x38,
// takes -value at +0x14 clamped to [-1, 1], and returns the signed table value of the highest threshold
// in lbl_80346B68 that its magnitude exceeds (0 if none). Returns 0 with no history.
f32 SawBlade_ReadTilt(void) {
    f32 sp[6];
    u8* ctl = fn_801483BC(*(s32*)(lbl_803C4298 + 0x38));
    if (*(s32*)(ctl + 0x14) == 0) {
        return 0.0f;
    }
    s32 head = *(s32*)(ctl + 0x10);
    s32 cap = *(s32*)(ctl + 0xC);
    u8* e = *(u8**)(ctl + 0x4) + (head % cap) * 0x84;
    f32 y = *(f32*)(e + 0x14);
    f32 x = *(f32*)(e + 0x10);
    f32 neg = -y;
    f32 z = *(f32*)(e + 0xC);
    sp[0] = z;
    sp[1] = x;
    sp[2] = y;
    sp[3] = z;
    sp[4] = x;
    sp[5] = y;
    f32 c = -1.0f;
    if (!(neg < -1.0f)) c = neg;
    f32 v = 1.0f;
    if (!(c > 1.0f)) v = c;
    f32 r = 0.0f;
    for (s32 i = 8; i >= 0; i--) {
        if ((f32)fabs(v) > lbl_80346B68[i]) {
            r = lbl_80346B8C[i];
            break;
        }
    }
    if (v < 0.0f) r = -r;
    return r;
}

}  // extern "C"
