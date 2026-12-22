// Misc decompiled functions (batch miss143): zone-slot refresh, world segment query, matchup/options
// per-frame timers, axis-angle matrix, basis orthonormalisation, 4bpp texture upload, GX viewport
// setup and render-target palette tables.
#include <math.h>

#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "revolution.h"

extern "C" {
#include "game/script_callbacks.h"
}

// C++ linkage, as in small_8015.cpp which defines them.
void Image_RowsToTilesAndFlush(u8* p, u32 unused4, u32 flush);                       // 0x8015A2E8

extern "C" {
u8*   GetGlobalSettings(void);

s32   PathSegment_Advance(u8* hit, u8* query);                                // 0x80138A88 (query callback)

u8*   Image_GetLinearLevel(u8* p, s32 a, s32* out, s32 b);                     // 0x8015A210

void  TriTree_SegmentQuery(u8* shape, f32* a, f32* b, void* cb, u8* q);        // 0x8016BB04
void  TriTree_SegmentQueryTwoSided(u8* shape, f32* a, f32* b, void* cb, u8* q);        // 0x8016C2AC

extern u8      gWorldState[];       // 0x803E6D00

extern u8      gRenderTargetTables[];      // 0x80401C30 (three pointers to 256-entry colour tables)
extern u8      lbl_8040ACB0[];      // 0x8040ACB0

extern s32     sZoneBudget;        // 0x805FB30C (world object count)

extern u8      gRendFrameCount[];      // 0x805FB518

}

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

extern "C" {

// 0x80138C40
// Segment query from p0 to p1 against the collision shapes of the active world objects (type 6
// slots within the settings range). Fills `out` (if given) with the nearest hit record and returns
// whether anything was hit. arg3 supplies the filter masks at +0x50/+0x54.
s32 World_SegmentQuery(u8* unused0, f32* p0, f32* p1, u8* out, u8* unused4, s32 flag, s32 unused6) {
    u8 q[0x6C];
    s32 hit = 0;
    f32 dx = p0[0] - p1[0];
    f32 dy = p0[1] - p1[1];
    f32 dz = p0[2] - p1[2];

    for (s32 k = 0; k < 0x6C; k++) q[k] = 0;
    *(s32*)(q + 0x50) = *(s32*)(out + 0x50);
    *(s32*)(q + 0x54) = *(s32*)(out + 0x54);
    *(f32*)(q + 0x18) = 1.1f;

    if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f &&
        dz <= 0.0001f && dz >= -0.0001f) {
        return 0;
    }

    for (s32 i = 0; i < sZoneBudget; i++) {
        u8* obj = (*(u8***)(gWorldState + 0xD4))[i];
        if (obj == NULL) continue;
        BOOL inRange = 0;
        if (i >= 0) {
            s32 sum = GS(0x4C);
            sum = GS(0x34) + sum;
            sum = GS(0x50) + sum;
            sum = GS(0x54) + sum;
            sum = GS(0x58) + sum;
            sum = GS(0x5C) + sum;
            sum = GS(0x60) + sum;
            sum = GS(0x64) + sum;
            sum = GS(0x38) + sum;
            sum = GS(0x3C) + sum;
            sum = GS(0x40) + sum;
            sum = GS(0x44) + sum;
            sum = GS(0x48) + sum;
            if (i < sum) inRange = 1;
        }
        BOOL isType6 = inRange ? (*(s32*)(*(u8**)(gWorldState + 0xB0) + i * 0x30 + 4) == 6) : 0;
        if (!isType6) continue;

        obj = (*(u8***)(gWorldState + 0xD4))[i];
        u8* shape = *(u8**)(obj + 0x4C);
        if (*(s32*)(shape + 0x1C) == 0) continue;
        *(u8**)(q + 0x4C) = obj;
        if (flag != 0) {
            TriTree_SegmentQueryTwoSided(*(u8**)(shape + 0x1C), p0, p1, (void*)PathSegment_Advance, q);
        } else {
            TriTree_SegmentQuery(*(u8**)(shape + 0x1C), p0, p1, (void*)PathSegment_Advance, q);
        }
        if (*(f32*)(q + 0x18) < 1.1f) {
            hit = 1;
            if (out != NULL) {
                *(s32*)(out + 0x48) = *(s32*)(q + 0x48);
                *(f32*)(out + 0x00) = *(f32*)(q + 0x00);
                *(f32*)(out + 0x04) = *(f32*)(q + 0x04);
                *(f32*)(out + 0x08) = *(f32*)(q + 0x08);
                *(f32*)(out + 0x0C) = *(f32*)(q + 0x0C);
                *(f32*)(out + 0x10) = *(f32*)(q + 0x10);
                *(f32*)(out + 0x14) = *(f32*)(q + 0x14);
                *(f32*)(out + 0x18) = *(f32*)(q + 0x18);
            }
        }
    }
    return hit;
}

// 0x80157324
// Converts the three 256-entry colour tables (ARGB-style words) into the uploaded palette
// blocks: swaps the red and blue bytes and forces alpha to 0xFF, then flushes each block.
void Palette_ConvertTables(void) {
    s32 sp8;
    u8** tables = (u8**)gRenderTargetTables;
    u8* block = lbl_8040ACB0 + (*(u32*)gRendFrameCount & 1) * 0x60;
    for (s32 t = 0; t < 3; t++) {
        u32* d = (u32*)Image_GetLinearLevel(block, 0, &sp8, 6);
        u32* s = (u32*)tables[t];
        for (s32 n = 0; n < 256; n++) {
            u32 x = s[n];
            // Texture data is in console byte order on every platform: alpha, then the low,
            // middle and third byte of the table entry.
            u8* o = (u8*)&d[n];
            o[0] = 0xFF;
            o[1] = (u8)x;
            o[2] = (u8)(x >> 8);
            o[3] = (u8)(x >> 16);
        }
        Image_RowsToTilesAndFlush(block, 0, 1);
        block += 0x20;
    }
}

}  // extern "C"
