// Drafts miss654: camera collision sweep, path nearest-segment search, aim camera update,
// flicker timer, UI text element draw, and a post-order tree walk.
#include "types.h"
#include "revolution.h"
#include <math.h>
#include <string.h>

extern "C" {
#include "game/script_callbacks.h"
}

typedef u8* (*VFnObjRetPtr)(u8*);

extern "C" {
void   EntitySyncTransform(void* entity, int a);                  // 0x801B4F4C
void   EulerToQuat(Quat* out, const Vec3* euler);                 // 0x80145B00
void   EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

u8*    Experiment_ApplyLevelCamera(void);                                         // 0x80073454 (camera/frustum block)
f32    CameraPointDepthFraction(u8* camera, f32* vec);                         // 0x800734B4
void   ScreenPointToWorld(f32* out, f64 t, f32 x, f32 y, u8* cam, f32* nearOut, f32* farOut);  // 0x80073B68

u8*    StitchingItem_AsStaple(u8* h);                                        // 0x800C73EC

void   fn_80146180(void* quat, const Vec3* axis, f32 angle);      // 0x80146180 (rotate quat about axis)
BOOL   PadButtonPressedEdge(s32 button);                                   // 0x80147554
s32    fn_80156A80(void);                                         // 0x80156A80 (screen width)
s32    fn_80156A88(void);                                         // 0x80156A88 (screen height)
void   AnimPlayer_SetTimeFraction(u8* p, f32 t);                                 // 0x8018BEA4

void   AttachedEffects_Update(u8* a, u8* b);                                 // 0x801EC080

extern u8  gScriptCtx[];          // 0x803C4298

extern f32 lbl_805FE510;            // 0x805FE510 (0.0f)
extern f32 lbl_805FE514;            // 0x805FE514 (1.0f)
extern f32 lbl_805FE518;            // 0x805FE518 (2/pi)
extern f32 lbl_805FE520;            // 0x805FE520
extern f32 lbl_805FE538;            // 0x805FE538

}
extern "C++" void* gEventMgr;       // 0x805FB6C8

extern "C++" s32   gScreenWidth;    // 0x805F9388
extern "C++" s32   gScreenHeight;   // 0x805F938C

extern "C" {

// 0x800CCAF4
// Aim camera update: projects the target to the screen, clamps the cursor to the screen range,
// converts it back to a world point and moves the entity at +0x274 there, then re-orients it and
// its linked entity (+0x268) from the Euler angles with the aim angle (+0x7D0), and finally calls
// virtual slot 0x10 and passes its result to AnimPlayer_SetTimeFraction with the cursor Y fraction.
void Stitching_Aim_Update(u8* arg0, f32 farg0) {
    f32 world[3];
    f32 vec[3];
    f32 w;
    f32 h;
    f32 x;
    f32 y;
    f32 zero;
    f32 extra;
    f32 aim;
    f32 sx;
    f32 sy;
    f32 frac;
    u8* ent;
    u8* xf;
    u8* link;
    Vec3 euler;
    Vec3 axis;
    Quat q;

    if (*(s32*)(arg0 + 0x7C8) == 0) {
        u8* v3;
        *(u8**)(arg0 + 0x7C8) = Experiment_ApplyLevelCamera();
        v3 = *(u8**)(*(u8**)(arg0 + 0x274) + 0x4);
        vec[0] = *(f32*)(v3 + 0x0);
        vec[1] = *(f32*)(v3 + 0x4);
        vec[2] = *(f32*)(v3 + 0x8);
        *(f32*)(arg0 + 0x7CC) = (f32)CameraPointDepthFraction(*(u8**)(arg0 + 0x7C8), vec);
    }
    zero = lbl_805FE510;
    {
        f32 sw = lbl_805FE520 * (f32)gScreenWidth;
        f32 sh = lbl_805FE520 * (f32)gScreenHeight;
        f32 c308 = *(f32*)(arg0 + 0x308);
        f32 c30C = *(f32*)(arg0 + 0x30C);
        extra = lbl_805FE538 * (lbl_805FE518 * *(f32*)(arg0 + 0x314));
        sx = sw + sw * (*(f32*)(arg0 + 0x328) * c308);
        sy = sh + sh * (*(f32*)(arg0 + 0x32C) * c30C);
    }
    *(f32*)(arg0 + 0x7B8) = sx;
    *(f32*)(arg0 + 0x7BC) = sy;
    *(f32*)(arg0 + 0x7C0) = zero;

    // clamp cursor X to [0, width] (or [width, 0] when the width is not positive)
    x = *(f32*)(arg0 + 0x7B8);
    w = (f32)fn_80156A80();
    if (zero < w) {
        if (x >= zero) {
            y = (x > w) ? w : x;
        } else {
            y = zero;
        }
    } else {
        if (x >= w) {
            y = (x > zero) ? zero : x;
        } else {
            y = w;
        }
    }
    *(f32*)(arg0 + 0x7B8) = y;

    // clamp cursor Y likewise
    x = *(f32*)(arg0 + 0x7BC);
    h = (f32)fn_80156A88();
    if (zero < h) {
        if (x >= zero) {
            y = (x > h) ? h : x;
        } else {
            y = zero;
        }
    } else {
        if (x >= h) {
            y = (x > zero) ? zero : x;
        } else {
            y = h;
        }
    }
    *(f32*)(arg0 + 0x7BC) = y;

    ScreenPointToWorld(world, (f64)*(f32*)(arg0 + 0x7CC), *(f32*)(arg0 + 0x7B8), y,
                *(u8**)(arg0 + 0x7C8), NULL, NULL);

    if (*(u8*)(arg0 + 0x3C4) != 0) {
        f32 v = *(f32*)(arg0 + 0x3C8);
        if (v > zero) {
            *(f32*)(arg0 + 0x33C) = v;
        }
    }
    if (*(u8*)(arg0 + 0x3C4) != 0) {
        u8* tgt = *(u8**)(arg0 + 0x274);
        if (*(s32*)(tgt + 0x268) != 0) {
            EventSend(gEventMgr, tgt, NULL, 0x617478B3u, 0, 0, 0, 0);
        }
    } else {
        PadButtonPressedEdge(*(s32*)(gScriptCtx + 0x38) * 16 + 0x109B);
    }

    // move the entity's transform to the world point
    ent = *(u8**)(arg0 + 0x274);
    xf = *(u8**)(ent + 0x4);
    *(f32*)(xf + 0x0) = world[0];
    *(f32*)(xf + 0x4) = world[1];
    *(f32*)(xf + 0x8) = world[2];
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;

    ent = *(u8**)(arg0 + 0x274);
    aim = *(f32*)(arg0 + 0x7D0);
    euler.x = *(f32*)(ent + 0xD4) * lbl_805FE518;
    euler.y = *(f32*)(ent + 0xD8) * lbl_805FE518;
    euler.z = *(f32*)(ent + 0xDC) * lbl_805FE518;
    EulerToQuat(&q, &euler);
    axis.x = zero;
    axis.y = lbl_805FE514;
    axis.z = zero;
    fn_80146180(&q, &axis, aim);
    xf = *(u8**)(ent + 0x4);
    *(f32*)(xf + 0xC) = q.x;
    *(f32*)(xf + 0x10) = q.y;
    *(f32*)(xf + 0x14) = q.z;
    *(f32*)(xf + 0x18) = q.w;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;

    if (*(u8**)(ent + 0x268) != NULL) {
        link = StitchingItem_AsStaple(*(u8**)(ent + 0x268));
        if (link != NULL) {
            euler.x = *(f32*)(link + 0xD4) * lbl_805FE518;
            euler.y = *(f32*)(link + 0xD8) * lbl_805FE518;
            euler.z = *(f32*)(link + 0xDC) * lbl_805FE518;
            EulerToQuat(&q, &euler);
            axis.x = zero;
            axis.y = lbl_805FE514;
            axis.z = zero;
            fn_80146180(&q, &axis, aim + extra);
            xf = *(u8**)(link + 0x4);
            *(f32*)(xf + 0xC) = q.x;
            *(f32*)(xf + 0x10) = q.y;
            *(f32*)(xf + 0x14) = q.z;
            *(f32*)(xf + 0x18) = q.w;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x10000000;
        }
    }
    EntitySyncTransform(ent, 0);
    AttachedEffects_Update(ent + 0x94, ent);
    frac = *(f32*)(arg0 + 0x7BC);
    frac = frac / (f32)fn_80156A88();
    AnimPlayer_SetTimeFraction((*(VFnObjRetPtr*)(*(u8**)arg0 + 0x10))(arg0), frac);
}

}  // extern "C"
