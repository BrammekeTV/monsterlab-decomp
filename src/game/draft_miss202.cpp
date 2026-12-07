// Object constructors in 0x8002xxxx..0x8003xxxx (UI/minigame controller objects) and fn_801CA30C.
#include <math.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* MemAllocSmall(u32 size);                                    // 0x801D41CC

void* memset(void* p, int c, unsigned long n);

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028

// element constructors / destructors passed to the array helpers
void fn_800259D8(u8* p);

}

// defined in small_8003c.cpp (C++ linkage)
extern "C++" {

}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C (defined in world_alloc.cpp)

extern "C" {

extern u8 gWorldState[];             // 0x803E6D00
extern u8 gScriptCtx[];            // level info block

extern u8 lbl_80357408[];

extern s32 lbl_805FAFA0;

extern void* lbl_805FAFB8;

}

// Finds the zone object whose name hash (+0x9C -> +8) equals `hash`; stores the last match in *out.
static void FindZoneObj(u8** out, u32 hash) {
    u8* rec = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
        for (s32 j = 0; j < *(s32*)(rec + 0x98); j++) {
            u8* obj = (*(u8***)(rec + 0x12C))[j];
            u8* nm = *(u8**)(obj + 0x9C);
            u32 h = nm != NULL ? *(u32*)(nm + 8) : 0;
            if (h == hash) *out = obj;
        }
    }
}

extern "C" {

// 0x80025A28
// Constructor of the skull-puzzle controller (UI_MSA_SkullPuzzle): clears state, replaces the
// global instance (deleting the old one), finds the "ancient_puzzleA" zone object.
u8* SkullPuzzle_Init(u8* p) {
    Challenge_Init(p, 2, 0x0F2194DF);
    *(void**)(p + 4) = lbl_80357408;
    *(u8*)(p + 0x90) = 0;
    *(s32*)(p + 0x94) = 0;
    *(s32*)(p + 0x98) = -1;
    *(s32*)(p + 0xB0) = 0;
    *(s32*)(p + 0xB4) = 0;
    *(u8*)(p + 0xB8) = 0;
    *(u8*)(p + 0xB9) = 0;
    *(s32*)(p + 0xBC) = 1;
    *(s32*)(p + 0xC0) = 0;
    *(s32*)(p + 0xC4) = 0;
    *(s32*)(p + 0xC8) = 0;
    ScreenspacePositionDetector_Construct(p + 0xCC, *(s32*)(gScriptCtx + 0x38));
    if (lbl_805FAFB8 != NULL) {
        void* o = lbl_805FAFB8;
        (*(void (**)(void*, s32))(*(u8**)((u8*)o + 4) + 8))(o, 1);
    }
    lbl_805FAFB8 = p;
    lbl_805FAFA0 = 0x7B794FF5;
    FindZoneObj((u8**)(p + 0x94), 0x5B78F414u);  // "ancient_puzzleA"
    *(void**)(p + 0xB0) = fn_8032F028(MemAllocSmall(0x250), (void*)fn_800259D8, NULL, 0x48, 8);
    memset(p + 0x18C, 0, 0x50);
    fn_80075264(p, 0x3C1);
    *(s32*)(p + 8) = 0x14F;
    *(s32*)(p + 0xC) = 0x150;
    *(u32*)(p + 0x30) = 0x9DCDDE25u;
    *(u32*)(p + 0x34) = 0x04C48F9Fu;
    memset(p + 0x1DC, 0, 0x18);
    memset(p + 0x1F4, 0, 0x3C);
    return p;
}

// 0x801CA30C
// Builds an orthonormal basis from the direction vector in arg1 (x,y,z,w; normalised, with an
// up vector of +Z, or +Y when the direction is parallel to it) and uses it to rotate the local
// offset stored at (obj+0x5C)+0x1BC; the result is written as a position to arg0+0x30 and +0x40.
void fn_801CA30C(u8* arg0, f32* arg1) {
    f32 x = arg1[0];
    f32 y = arg1[1];
    f32 z = arg1[2];
    f32 len2 = z * z + (x * x + y * y);
    f32 ux = 0.0f;
    f32 uy = 0.0f;
    f32 uz = 1.0f;
    f32 dx, dy, dz;
    if (len2 == 0.0f) {
        dx = 0.0f;
        dy = 0.0f;
        dz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(len2);
        dx = x * inv;
        dy = y * inv;
        dz = z * inv;
    }
    f32 t = fabsf(uz * dz + (ux * dx + uy * dy)) - 1.0f;
    if (t > -0.0001f && t < 0.0001f) {
        ux = 0.0f;
        uy = 1.0f;
        uz = 0.0f;
    }
    u8* o = *(u8**)(arg0 + 0x5C);
    f32 vy = *(f32*)(o + 0x1C0);
    f32 vx = *(f32*)(o + 0x1BC);
    f32 vz = *(f32*)(o + 0x1C4);
    f32 A = dy * uz - dz * uy;
    f32 B = dz * ux - dx * uz;
    f32 C = dx * uy - dy * ux;
    f32 D = B * dz - C * dy;
    f32 E = C * dx - A * dz;
    f32 F = A * dy - B * dx;
    f32 out0 = 0.0f + (D * vz + (A * vx + dx * vy));
    f32 out1 = 0.0f + (E * vz + (B * vx + dy * vy));
    f32 out2 = 0.0f + (F * vz + (C * vx + dz * vy));
    *(f32*)(arg0 + 0x40) = out0;
    *(f32*)(arg0 + 0x44) = out1;
    *(f32*)(arg0 + 0x48) = out2;
    *(f32*)(arg0 + 0x4C) = 0.0f;
    *(f32*)(arg0 + 0x30) = out0;
    *(f32*)(arg0 + 0x34) = out1;
    *(f32*)(arg0 + 0x38) = out2;
    *(f32*)(arg0 + 0x3C) = 0.0f;
}

}  // extern "C"
