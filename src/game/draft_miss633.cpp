// Small functions in 0x800B9138-0x800C324C (camera-follow target helper, grow-juice style
// object bookkeeping, sorted-by-key object list).
#include "types.h"
#include "engine/math.h"

extern "C" {

void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

void  Quat_GetMatrixAxis(f32* out, u8* quat);                              // 0x801455E0

}

extern "C++" void* gEventMgr;                                       // 0x805FB6C8

extern f32 lbl_805FE348;            // 0x805FE348 (timer threshold)
extern f32 lbl_805FE350;            // 0x805FE350 (vertical drop)
extern f32 lbl_805FE354;            // 0x805FE354 (scale)

// Marks a scene object's transform dirty (four flag ORs at +0x20, as the original emits them).
static inline void XformTouch(u8* xf) {
    *(u32*)(xf + 0x20) |= 0x8000;
    *(u32*)(xf + 0x20) |= 0x10000000;
    *(u32*)(xf + 0x20) |= 0x4000;
    *(u32*)(xf + 0x20) |= 0x10000000;
}

extern "C" {

// 0x800BFF64
// Counts down the timer at +0x168 by dt. When it expires and a target is selected (index at
// +0x0 into the list at +0x4), drops the target's transform to its saved position minus a
// vertical offset, snaps the first entry's transform to its saved position, clears the
// selection and sends event 0x5520DBE9. Then advances the follow position at +0x14C along the
// axis of the quaternion at +0x158.
void MysticBrewZones_Update(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x168) - dt;
    *(f32*)(arg0 + 0x168) = t;
    if (t < lbl_805FE348) {
        s32 idx = *(s32*)(arg0 + 0x0);
        if (idx != 0) {
            u8** list = (u8**)(arg0 + 0x4);
            u8* target = list[idx];
            if (target != NULL) {
                f32 sy = *(f32*)(target + 0xCC);
                f32 sx = *(f32*)(target + 0xC8);
                f32 sz = *(f32*)(target + 0xD0);
                u8* xf = *(u8**)(target + 0x4);
                *(f32*)(xf + 0x0) = sx;
                *(f32*)(xf + 0x4) = sy - lbl_805FE350;
                *(f32*)(xf + 0x8) = sz;
                XformTouch(*(u8**)(target + 0x4));
            }
            *(s32*)(arg0 + 0x0) = 0;
            u8* first = list[0];
            if (first != NULL) {
                u8* xf = *(u8**)(first + 0x4);
                *(f32*)(xf + 0x0) = *(f32*)(first + 0xC8);
                *(f32*)(xf + 0x4) = *(f32*)(first + 0xCC);
                *(f32*)(xf + 0x8) = *(f32*)(first + 0xD0);
                XformTouch(*(u8**)(first + 0x4));
            }
            EventSend(gEventMgr, list[*(s32*)(arg0 + 0x0)], NULL, 0x5520DBE9u, 0, 0, 1, 0);
        }
    }
    f32 ax = *(f32*)(arg0 + 0x14C);
    f32 ay = *(f32*)(arg0 + 0x150);
    f32 az = *(f32*)(arg0 + 0x154);
    *(f32*)(arg0 + 0x140) = ax;
    *(f32*)(arg0 + 0x144) = ay;
    *(f32*)(arg0 + 0x148) = az;
    f32 k = lbl_805FE354;
    f32 axis[3];
    Quat_GetMatrixAxis(axis, arg0 + 0x158);
    f32 mx = axis[0] * k;
    f32 my = axis[1] * k;
    f32 mz = axis[2] * k;
    *(f32*)(arg0 + 0x14C) = *(f32*)(arg0 + 0x134) + mx;
    *(f32*)(arg0 + 0x150) = *(f32*)(arg0 + 0x138) + my;
    *(f32*)(arg0 + 0x154) = *(f32*)(arg0 + 0x13C) + mz;
}

}  // extern "C"
