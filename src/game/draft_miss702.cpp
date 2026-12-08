// Small functions batch miss702 (0x8004-0x800Dxxxx). Verified against the asm.
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void Vec3Copy(Vec3* out, const Vec3* v);
void Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);
u8* fn_800526DC(u8* a3);
u32 fn_80053ACC(u8* c, s32 mask);
void Entity_Dynamic_Update(u8* p, f32 t, s32 flag);
u8* LightAttachToZoneWorld(u8* attachment);
void fn_800645AC(u8* a3, u8* a4);
void Projectile_UpdateNode(u8* arg0, f32 dt);
void Projectile_OrientToVelocity(u8* p);
void Projectile_UpdateTimer(u8* p, f32 t);
s32 fn_80065F40(u8* p);
void Projectile_Move(u8* arg0, f32 farg0);
u32 fn_80065FE4(u8* a3);
s32 Vec3IsNearZero(const f32* v);
void Projectile_ApplyVectorToChildren(u8* list, const f32* vec);
void Projectile_ComputeHalfExtent(u8* p);

extern f32 lbl_805FD468;

// 0x80065D1C
// Per-frame update of a moving object: steps its timer and position, and sends the
// junction/move helpers depending on the flags at +0x244 and the timer at +0x230.
void Projectile_Update(u8* arg0, f32 dt) {
    if (fn_80053ACC(arg0, 1) == 0) return;

    if (*(f32*)(arg0 + 0x230) <= lbl_805FD468 && !(*(u32*)(arg0 + 0x244) & 0x20000)) {
        Projectile_UpdateTimer(arg0, dt);
        return;
    }

    u8* o228 = *(u8**)(arg0 + 0x228);
    if (*(s32*)(o228 + 0xB4) == 0) fn_80065F40(arg0);

    if (fn_80065FE4(arg0) == 0) {
        *(f32*)(arg0 + 0x230) = *(f32*)(arg0 + 0x230) - dt;
    }
    Projectile_Move(arg0, dt);
    Projectile_OrientToVelocity(arg0);

    if (*(void**)(arg0 + 0x25C) != NULL) {
        u8* a = fn_800526DC(arg0);
        fn_800645AC(*(u8**)(arg0 + 0x25C), a);
        LightAttachToZoneWorld(*(u8**)(arg0 + 0x25C));
    }

    if (*(s32*)(arg0 + 0x234) != 0 || *(s32*)(arg0 + 0x238) != 0) {
        Projectile_ComputeHalfExtent(arg0);
    }

    if (*(void**)(arg0 + 0xA8) != NULL && !(*(u32*)(arg0 + 0x244) & 0x1000)) {
        Vec3 tmp;
        Vec3Sub(&tmp, *(Vec3**)(arg0 + 4), (Vec3*)(arg0 + 0x1A0));
        if (Vec3IsNearZero((const f32*)&tmp) == 0) {
            Projectile_ApplyVectorToChildren(*(u8**)(arg0 + 0xA8), (const f32*)&tmp);
        }
    }

    Vec3Copy((Vec3*)(arg0 + 0x1A0), *(Vec3**)(arg0 + 4));
    Vec3Copy((Vec3*)(arg0 + 0x18), *(Vec3**)(arg0 + 4));
    Projectile_UpdateNode(arg0, dt);
    Entity_Dynamic_Update(arg0, dt, 0);
}

}  // extern "C"
