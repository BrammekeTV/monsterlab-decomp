// Mixed small functions from 0x8002xxxx-0x8005xxxx (spawn-point picker, grid marker,
// HUD widget placement, floating numbers, camera quat blend, object death).
#include "types.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                              // 0x80143460

void  BugCatchTarget_SetXY(u8* p, void* vec);                                // 0x80029F30
void  PathSegment_SetBezier(u8* a, u8* b, u8* c, u8* d);                      // 0x8002C15C (signature from asm)
void   fn_8002C428(u8* out, u8* in);                                 // 0x8002C428
s32   PointInPolygon(void* list, f32* v);                              // 0x80031114

extern f32 lbl_805FCB04;            // 2.3283064e-10 (1 / 2^32)
extern f32 lbl_805FCB08;            // 10000.0
extern f32 lbl_805FCB18;            // 0.0
extern f32 lbl_805FCB1C;            // 3.1
extern f32 lbl_805FCB20;            // 20.0

}

extern "C" {

// 0x8002AC78
// Picks up to 10 random points in the rectangle (+0x1C..+0x24 / +0x20..+0x28): the first two on a
// random edge just outside it, the rest inside and at least 100 apart, each accepted by PointInPolygon.
// Then builds the path data from them.
void BugCatchCurvedTarget_PickPoints(u8* arg0) {
    f32 sp20[3];
    *(s32*)(arg0 + 0xB4) = 0;
    if (*(s32*)(arg0 + 0x18) != 0) {
        f32 x = lbl_805FCB18;
        f32 y = lbl_805FCB18;
        s32 n = (s32)(lbl_805FCB18 + lbl_805FCB1C * (lbl_805FCB04 * (f32)RandomU32()));
        switch (n % 4) {
        case 0: {
            x = *(f32*)(arg0 + 0x1C) - lbl_805FCB20;
            f32 hi = *(f32*)(arg0 + 0x28);
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * (lbl_805FCB04 * (f32)RandomU32());
            break;
        }
        case 1: {
            x = lbl_805FCB20 + *(f32*)(arg0 + 0x24);
            f32 hi = *(f32*)(arg0 + 0x28);
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * (lbl_805FCB04 * (f32)RandomU32());
            break;
        }
        case 2: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = *(f32*)(arg0 + 0x20) - lbl_805FCB20;
            x = lo + (hi - lo) * (lbl_805FCB04 * (f32)RandomU32());
            break;
        }
        case 3: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = lbl_805FCB20 + *(f32*)(arg0 + 0x20);
            x = lo + (hi - lo) * (lbl_805FCB04 * (f32)RandomU32());
            break;
        }
        }
        // Same point stored twice (z from the object at +0x104, +0x70).
        u8* p = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        *(f32*)(p + 0x3C) = x;
        *(f32*)(p + 0x40) = y;
        *(f32*)(p + 0x44) = z;
        s32 n2 = *(s32*)(arg0 + 0xB4) + 1;
        *(s32*)(arg0 + 0xB4) = n2;
        z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        p = arg0 + n2 * 0xC;
        *(f32*)(p + 0x3C) = x;
        *(f32*)(p + 0x40) = y;
        *(f32*)(p + 0x44) = z;
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
    }
    while (*(s32*)(arg0 + 0xB4) < 10) {
        s32 cnt = *(s32*)(arg0 + 0xB4);
        u8* prev = NULL;
        if (cnt >= 1) prev = arg0 + (cnt - 1) * 0xC + 0x3C;
        f32* cur = (f32*)(arg0 + cnt * 0xC + 0x3C);
        for (;;) {
            f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
            f32 xlo = *(f32*)(arg0 + 0x20);
            f32 xhi = *(f32*)(arg0 + 0x28);
            f32 px = xlo + (xhi - xlo) * (lbl_805FCB04 * (f32)RandomU32());
            f32 ylo = *(f32*)(arg0 + 0x1C);
            f32 yhi = *(f32*)(arg0 + 0x24);
            f32 py = ylo + (yhi - ylo) * (lbl_805FCB04 * (f32)RandomU32());
            cur[0] = py;
            cur[1] = px;
            cur[2] = z;
            if (prev != NULL) {
                f32 dx = *(f32*)(prev + 0x0) - cur[0];
                f32 dy = *(f32*)(prev + 0x4) - cur[1];
                f32 dz = *(f32*)(prev + 0x8) - cur[2];
                if (dz * dz + (dx * dx + dy * dy) < lbl_805FCB08) continue;  // too close to the previous point
            }
            if (PointInPolygon(*(void**)(arg0 + 0x124), cur) != 0) break;
        }
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
    }
    PathSegment_SetBezier(arg0 + 0xB8, arg0 + 0x3C, arg0 + 0x48, arg0 + 0x54);
    *(s32*)(arg0 + 0xB4) = 2;
    fn_8002C428((u8*)sp20, arg0 + 0xB8);
    BugCatchTarget_SetXY(arg0, sp20);
}

}  // extern "C"
