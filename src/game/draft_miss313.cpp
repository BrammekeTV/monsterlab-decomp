// Object reset / waypoint-zone / projectile-aim helpers in 0x8005xxxx - 0x8006xxxx.
#include "types.h"
#include "engine/math.h"

extern "C" {

s32  World_SegmentQuery(u8* world, f32* a, f32* b, u8* hit, u8* p, s32 c, s32 d);              // 0x80138C40

void* memset(void* p, int c, unsigned long n);

extern u8  gWorldState[];       // 0x803E6D00 (first word: world block pointer)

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
