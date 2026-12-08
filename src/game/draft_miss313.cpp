// Object reset / waypoint-zone / projectile-aim helpers in 0x8005xxxx - 0x8006xxxx.
#include "types.h"
#include "engine/math.h"

extern "C" {

s32  World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);              // 0x80138C40

u8*  fn_801C3DB8(u8* table, u32 key);                                                        // 0x801C3DB8
void* fn_801C3F6C(u8* table, u8* entry);                                                     // 0x801C3F6C
void EffectTrail_Restart(u8* obj);                                                                   // 0x801C42A8
void fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 e);                              // 0x801C4B90
void EffectBeam_Start(u8* a);                                                                     // 0x801C5C60
void EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b);                                                   // 0x801C5C74

void* memset(void* p, int c, unsigned long n);

extern u8  gWorldState[];       // 0x803E6D00 (first word: world block pointer)
extern u8  gScriptCtx[];      // 0x803C4298

extern u8  gEffectTable[];      // 0x8047C7AC

}

static const u32 kHashGoo     = 0x1B164D9Cu;  // "goo"
static const u32 kHashGrass   = 0x5F595D43u;  // "grass"
static const u32 kHashWater   = 0x0C67D66Au;  // "water"
static const u32 kHashWood    = 0x0A08F4B9u;  // "wood"
static const u32 kHashMat5    = 0xB5CE36F5u;
static const u32 kHashMetal   = 0x37363679u;  // "metal"
static const u32 kHashTile    = 0x401A44B0u;  // "tile"
static const u32 kHashDirt    = 0xAEF20C02u;  // "dirt"
static const u32 kHashMat9    = 0x1A811CBEu;
static const u32 kHashDefault = 0xDC1BFEC5u;  // "default"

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

// 0x8006784C
// Traces a short ray along the object's velocity (+0x1AC) and, on a hit, records the ground
// material hash (+0x14C), the impact point (+0x1B8), normal (+0x1C4) and distance (+0x230).
void fn_8006784C(u8* p) {
    u32 flags = *(u32*)(p + 0x244);

    if ((flags & 0x8000) && *(s32*)(p + 0x248) != 0 && (flags & 0x10000)) return;

    {
        f32 hit[27];
        f32 start[3];
        f32 end[3];
        u8* tr;
        u8* def;
        f32 s;

        memset(hit, 0, sizeof(hit));
        *(s32*)((u8*)hit + 0x54) = 4;

        tr = *(u8**)(p + 0x4);
        start[0] = *(f32*)(tr + 0x0);
        start[1] = *(f32*)(tr + 0x4);
        start[2] = *(f32*)(tr + 0x8);
        def = *(u8**)(p + 0x228);
        s = *(f32*)(def + 0xD0);
        {
            f32 dx = *(f32*)(p + 0x1AC) * s;
            f32 dy = *(f32*)(p + 0x1B0) * s;
            f32 dz = *(f32*)(p + 0x1B4) * s;
            tr = *(u8**)(p + 0x4);
            end[0] = *(f32*)(tr + 0x0) + dx;
            end[1] = *(f32*)(tr + 0x4) + dy;
            end[2] = *(f32*)(tr + 0x8) + dz;
        }
        *(u32*)(p + 0x244) &= 0xFBFFFFFF;
        if (World_SegmentQuery((u8*)gWorldState, start, end, (u8*)hit, NULL, 0, 0) == 0) return;

        {
            u32 mat = (*(u32*)((u8*)hit + 0x48) >> 12) & 0xF;
            u32 hash;
            switch (mat) {
            case 1:  hash = kHashGoo;   break;
            case 2:  hash = kHashGrass; break;
            case 3:  hash = kHashWater; break;
            case 4:  hash = kHashWood;  break;
            case 5:  hash = kHashMat5;  break;
            case 6:  hash = kHashMetal; break;
            case 7:  hash = kHashTile;  break;
            case 8:  hash = kHashDirt;  break;
            case 9:  hash = kHashMat9;  break;
            default: hash = kHashDefault; break;
            }
            *(u32*)(p + 0x14C) = hash;
        }
        {
            f32 k = 0.1f;
            f32 ox = hit[3] * k;
            f32 oy = hit[4] * k;
            f32 oz = hit[5] * k;
            u32 f2 = *(u32*)(p + 0x244);
            *(f32*)(p + 0x1B8) = hit[0] + ox;
            *(f32*)(p + 0x1BC) = hit[1] + oy;
            *(f32*)(p + 0x1C0) = hit[2] + oz;
            *(f32*)(p + 0x1C4) = hit[3];
            *(f32*)(p + 0x1C8) = hit[4];
            *(f32*)(p + 0x1CC) = hit[5];
            *(u32*)(p + 0x244) = f2 | 0x4000000;
            *(f32*)(p + 0x230) = hit[6] * *(f32*)(*(u8**)(p + 0x228) + 0xD0);
        }
    }
}

}  // extern "C"
