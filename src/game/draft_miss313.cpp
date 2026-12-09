// Object reset / waypoint-zone / projectile-aim helpers in 0x8005xxxx - 0x8006xxxx.
#include "types.h"
#include "engine/math.h"

extern "C" {

u8*  fn_801C3DB8(u8* table, u32 key);                                                        // 0x801C3DB8
void* fn_801C3F6C(u8* table, u8* entry);                                                     // 0x801C3F6C
void EffectTrail_Restart(u8* obj);                                                                   // 0x801C42A8
void fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 e);                              // 0x801C4B90
void EffectBeam_Start(u8* a);                                                                     // 0x801C5C60
void EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b);                                                   // 0x801C5C74

extern u8  gScriptCtx[];      // 0x803C4298

extern u8  gEffectTable[];      // 0x8047C7AC

}

extern "C" {

// 0x800637AC
// Sets up the projectile's collision capsule: builds its side vector (+0x188), either from the
// cross product of the aim direction with the target / launch point or with the up axis, scales
// it by half the def's width, then registers the capsule with the collision manager.
// Returns 0 if the def's collision entry is missing, otherwise 1.
s32 fn_800637AC(u8* p, u8* arg1) {
    u8* def = *(u8**)(p + 0x228);
    u32 flags;
    f32 n[3];
    f32 len2;

    if (*(s32*)(def + 0xE8) == 0) return 1;

    flags = *(u32*)(p + 0x244);
    if (flags & 0x2000) {
        // Direction towards the camera target.
        u8* tr = *(u8**)(p + 0x4);
        u8* tgt = *(u8**)(*(u8**)(gScriptCtx + 4) + 4);
        f32 d[3];
        f32 v[3];
        f32 c[3];
        d[0] = *(f32*)(tgt + 0x0) - *(f32*)(tr + 0x0);
        d[1] = *(f32*)(tgt + 0x4) - *(f32*)(tr + 0x4);
        d[2] = *(f32*)(tgt + 0x8) - *(f32*)(tr + 0x8);
        if (flags & 0x20000) {
            v[0] = *(f32*)(p + 0x1A0) - *(f32*)(tr + 0x0);
            v[1] = *(f32*)(p + 0x1A4) - *(f32*)(tr + 0x4);
            v[2] = *(f32*)(p + 0x1A8) - *(f32*)(tr + 0x8);
        } else {
            v[0] = *(f32*)(p + 0x1AC);
            v[1] = *(f32*)(p + 0x1B0);
            v[2] = *(f32*)(p + 0x1B4);
        }
        c[0] = d[1] * v[2] - d[2] * v[1];
        c[1] = d[2] * v[0] - d[0] * v[2];
        c[2] = d[0] * v[1] - d[1] * v[0];
        len2 = c[2] * c[2] + (c[0] * c[0] + c[1] * c[1]);
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            n[0] = c[0] * inv;
            n[1] = c[1] * inv;
            n[2] = c[2] * inv;
        }
        {
            f32 s = 0.5f * *(f32*)(def + 0xEC);
            *(f32*)(p + 0x188) = n[0] * s;
            *(f32*)(p + 0x18C) = n[1] * s;
            *(f32*)(p + 0x190) = n[2] * s;
        }
    } else {
        // Side vector = v x (0,0,1), normalised, then scaled.
        f32 v[3];
        f32 x, y, z;
        if (flags & 0x20000) {
            u8* tr = *(u8**)(p + 0x4);
            v[0] = *(f32*)(p + 0x1A0) - *(f32*)(tr + 0x0);
            v[1] = *(f32*)(p + 0x1A4) - *(f32*)(tr + 0x4);
            v[2] = *(f32*)(p + 0x1A8) - *(f32*)(tr + 0x8);
        } else {
            v[0] = *(f32*)(p + 0x1AC);
            v[1] = *(f32*)(p + 0x1B0);
            v[2] = *(f32*)(p + 0x1B4);
        }
        *(f32*)(p + 0x188) = v[1] * 1.0f - v[2] * 0.0f;
        *(f32*)(p + 0x18C) = v[2] * 0.0f - v[0] * 1.0f;
        *(f32*)(p + 0x190) = v[0] * 0.0f - v[1] * 0.0f;
        x = *(f32*)(p + 0x188);
        y = *(f32*)(p + 0x18C);
        z = *(f32*)(p + 0x190);
        len2 = z * z + (x * x + y * y);
        if (len2 == 0.0f) {
            n[0] = 0.0f;
            n[1] = 0.0f;
            n[2] = 0.0f;
        } else {
            f32 inv = 1.0f / sqrtf(len2);
            n[0] = x * inv;
            n[1] = y * inv;
            n[2] = z * inv;
        }
        *(f32*)(p + 0x188) = n[0];
        *(f32*)(p + 0x18C) = n[1];
        *(f32*)(p + 0x190) = n[2];
        {
            f32 s = 0.5f * *(f32*)(*(u8**)(p + 0x228) + 0xEC);
            *(f32*)(p + 0x188) = n[0] * s;
            *(f32*)(p + 0x18C) = n[1] * s;
            *(f32*)(p + 0x190) = n[2] * s;
        }
    }

    {
        u8* entry = fn_801C3DB8(gEffectTable, *(u32*)(*(u8**)(p + 0x228) + 0xE8));
        if (entry == NULL) return 0;
        if (*(s32*)(entry + 0x4C) != 0) {
            *(void**)(p + 0x238) = fn_801C3F6C(gEffectTable, entry);
        } else {
            *(void**)(p + 0x234) = fn_801C3F6C(gEffectTable, entry);
        }
    }

    if (*(u8**)(p + 0x234) != NULL) {
        u8* obj = *(u8**)(p + 0x234);
        u8* tr;
        f32 hi[3];
        f32 lo[3];
        EffectTrail_Restart(obj);
        tr = *(u8**)(p + 0x4);
        hi[0] = *(f32*)(tr + 0x0) + *(f32*)(p + 0x188);
        hi[1] = *(f32*)(tr + 0x4) + *(f32*)(p + 0x18C);
        hi[2] = *(f32*)(tr + 0x8) + *(f32*)(p + 0x190);
        tr = *(u8**)(p + 0x4);
        lo[0] = *(f32*)(tr + 0x0) - *(f32*)(p + 0x188);
        lo[1] = *(f32*)(tr + 0x4) - *(f32*)(p + 0x18C);
        lo[2] = *(f32*)(tr + 0x8) - *(f32*)(p + 0x190);
        obj = *(u8**)(p + 0x234);
        fn_801C4B90(obj, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)obj + 0x4)));
    } else if (*(u8**)(p + 0x238) != NULL) {
        u8* tr;
        f32 hi[3];
        f32 lo[3];
        EffectBeam_Start(*(u8**)(p + 0x238));
        tr = *(u8**)(p + 0x4);
        hi[0] = *(f32*)(tr + 0x0) + *(f32*)(p + 0x188);
        hi[1] = *(f32*)(tr + 0x4) + *(f32*)(p + 0x18C);
        hi[2] = *(f32*)(tr + 0x8) + *(f32*)(p + 0x190);
        tr = *(u8**)(p + 0x4);
        lo[0] = *(f32*)(tr + 0x0) - *(f32*)(p + 0x188);
        lo[1] = *(f32*)(tr + 0x4) - *(f32*)(p + 0x18C);
        lo[2] = *(f32*)(tr + 0x8) - *(f32*)(p + 0x190);
        EffectBeam_SetEndpoints(*(u8**)(p + 0x238), hi, lo);
    }
    return 1;
}

}  // extern "C"
