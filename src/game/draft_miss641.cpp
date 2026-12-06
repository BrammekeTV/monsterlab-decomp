// Catch minigame (digging) screen update functions in 0x8002xxxx.
#include "types.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

extern "C" {

u32   RandomU32(void);                                                                 // 0x80143460

void  PathSegment_SetLine(u8* p, u8* a, u8* b);                                                // 0x8002C080

s32   fn_80031114(void* list, f32* v);                                                 // 0x80031114

extern f32 lbl_805FCAA8;            // 0.0f
extern f32 lbl_805FCAD8;            // 2.3283064e-10f (1 / 2^32)
extern f32 lbl_805FCAE8;            // 3.1f
extern f32 lbl_805FCAEC;            // 20.0f

typedef void (*VFnInt)(u8* obj, s32 a);   // second-vtable (+0x138) slots 0x2C / 0x30

typedef s32  (*VFnSelfRet)(u8* obj);

// Uniform random float in [0, 1) from the engine RNG.
#define RAND01() (lbl_805FCAD8 * (f32)RandomU32())

// 0x80029724
// Picks the spawn slots of the minigame targets: optionally one random point just outside one
// of the four edges of the play area (+0x1C..+0x28 bounds, chosen at random), then random points
// inside the bounds (kept only if fn_80031114 accepts them) until ten are stored at +0x3C (12
// bytes each, z from the pointer object's +0x70). Then PathSegment_SetLine on the path at +0xB8, and
// every child at +0x104 / +0x114 is placed at the first point (+0x3C/+0x40).
void BugCatchTarget_PickPoints(u8* arg0) {
    *(s32*)(arg0 + 0xB4) = 0;
    if (*(s32*)(arg0 + 0x18) != 0) {
        f32 x = lbl_805FCAA8;
        f32 y = lbl_805FCAA8;
        s32 side = (s32)(lbl_805FCAA8 + lbl_805FCAE8 * RAND01());
        switch (side % 4) {
        case 0: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = *(f32*)(arg0 + 0x1C) - lbl_805FCAEC;
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 1: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = lbl_805FCAEC + *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 2: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = *(f32*)(arg0 + 0x20) - lbl_805FCAEC;
            x = lo + (hi - lo) * RAND01();
            break;
        }
        case 3: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = lbl_805FCAEC + *(f32*)(arg0 + 0x20);
            x = lo + (hi - lo) * RAND01();
            break;
        }
        }
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
    }
    while (*(s32*)(arg0 + 0xB4) < 10) {
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        f32 yhi = *(f32*)(arg0 + 0x28);
        f32 ylo = *(f32*)(arg0 + 0x20);
        f32 y = ylo + (yhi - ylo) * RAND01();
        f32 xhi = *(f32*)(arg0 + 0x24);
        f32 xlo = *(f32*)(arg0 + 0x1C);
        f32 x = xlo + (xhi - xlo) * RAND01();
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        if (fn_80031114(*(void**)(arg0 + 0x124), (f32*)(arg0 + *(s32*)(arg0 + 0xB4) * 0xC + 0x3C)) != 0) {
            *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
        }
    }
    PathSegment_SetLine(arg0 + 0xB8, arg0 + 0x3C, arg0 + 0x48);
    *(s32*)(arg0 + 0xB4) = 2;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x3C);
    *(f32*)(arg0 + 0x30) = *(f32*)(arg0 + 0x40);
    for (s32 i = 0; i < (*(VFnSelfRet*)(*(u8**)arg0 + 0x14))(arg0); i++) {
        u8* el = *(u8**)(arg0 + 0x104 + i * 4);
        f32 ex = *(f32*)(arg0 + 0x2C);
        f32 ey = *(f32*)(arg0 + 0x30);
        f32 ez = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = ex;
        *(f32*)(el + 0x6C) = ey;
        *(f32*)(el + 0x70) = ez;
        el = *(u8**)(arg0 + 0x104 + i * 4);
        (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
    }
    u8* last = *(u8**)(arg0 + 0x114);
    f32 lx = *(f32*)(arg0 + 0x2C);
    f32 ly = *(f32*)(arg0 + 0x30);
    f32 lz = *(f32*)(last + 0x70);
    *(f32*)(last + 0x68) = lx;
    *(f32*)(last + 0x6C) = ly;
    *(f32*)(last + 0x70) = lz;
    last = *(u8**)(arg0 + 0x114);
    (*(VFnInt*)(*(u8**)(last + 0x138) + 0x2C))(last, 0x18);
}

}  // extern "C"
