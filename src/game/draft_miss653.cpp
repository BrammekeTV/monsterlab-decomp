// Weapon / camera-aim functions in 0x8009xxxx-0x800Cxxxx (aim update, slot sync, bounce reflection).
#include "types.h"
#include "engine/math.h"

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190

s32   MysticBrewProjectile_SweepPointLists(u8* shape, u8* arg1, u8* pos, f32* normalOut, u8* flagOut);   // 0x800C0C30

extern f32 lbl_805FE348;     // 0.0
extern f32 lbl_805FE354;     // 2.0
extern f32 lbl_805FE368;     // 0.4
extern f32 lbl_805FE36C;     // 0.6
extern f32 lbl_805FE370;     // 144.0
extern f32 lbl_805FE374;     // 12.0
}

extern "C++" void* gEventMgr;   // 0x805FB6C8

extern "C" {

// 0x800C0168
// Bounce response for the active shape (index at +0): asks the shape for its contact normal,
// sends the hit/miss event to the matching listener, reflects the direction (arg2) about the
// normal into arg4 and blends in the shape's travel vector (+0x140..+0x154), capping the
// result at length 12.  Returns 1 when a contact was found.  *arg5 is set to 1 for shape 3.
s32 MysticBrewProjectile_Bounce(u8* arg0, u8* arg1, u8* arg2, u8* arg3, u8* arg4, u8* arg5) {
    if (arg1 == NULL) return 0;
    *arg5 = 0;
    if (*(s32*)arg0 == 3) *arg5 = 1;
    u8 front = 1;
    Vec3 n;
    n.z = lbl_805FE348;
    n.y = lbl_805FE348;
    n.x = lbl_805FE348;
    if (MysticBrewProjectile_SweepPointLists(arg0 + *(s32*)arg0 * 0x48 + 0x14, arg1, arg3, &n.x, &front) == 0) return 0;

    void* listener = *(void**)(arg0 + *(s32*)arg0 * 4 + 0x4);
    if (front != 0) EventSend(gEventMgr, listener, NULL, 0xD69D8CB9u, 0, 0, 1, 0);
    else            EventSend(gEventMgr, listener, NULL, 0xFE41E291u, 0, 0, 1, 0);

    f32* d = (f32*)arg2;
    f32* out = (f32*)arg4;
    f32 dot = n.z * d[2] + (n.x * d[0] + n.y * d[1]);
    f32 px = n.x * dot;
    f32 py = n.y * dot;
    f32 pz = n.z * dot;
    f32 rx = d[0] - px * lbl_805FE354;
    f32 ry = d[1] - py * lbl_805FE354;
    f32 rz = d[2] - pz * lbl_805FE354;
    out[0] = rx;
    out[1] = ry;
    out[2] = rz;

    Vec3 v;
    v.x = *(f32*)(arg0 + 0x14C) - *(f32*)(arg0 + 0x140);
    v.y = *(f32*)(arg0 + 0x150) - *(f32*)(arg0 + 0x144);
    v.z = *(f32*)(arg0 + 0x154) - *(f32*)(arg0 + 0x148);
    if (front == 0) {
        v.x = -v.x;
        v.y = -v.y;
        v.z = -v.z;
    }
    f32 lv2 = v.z * v.z + (v.x * v.x + v.y * v.y);
    f32 lenV = (lv2 <= lbl_805FE348) ? lbl_805FE348 : sqrtf(lv2);   // original: frsqrte, two Newton steps
    f32 lo2 = out[2] * out[2] + (out[0] * out[0] + out[1] * out[1]);
    f32 lenO = (lo2 <= lbl_805FE348) ? lbl_805FE348 : sqrtf(lo2);
    if (lenV / (lenV + lenO) <= lbl_805FE368) {
        out[0] = out[0] + v.x;
        out[1] = out[1] + v.y;
        out[2] = out[2] + v.z;
    } else {
        f32 scale = (lbl_805FE368 * lenO) / lbl_805FE36C;
        Vec3 vn = Vec3Normalized(v);
        out[0] = out[0] + vn.x * scale;
        out[1] = out[1] + vn.y * scale;
        out[2] = out[2] + vn.z * scale;
    }
    f32 l2 = out[2] * out[2] + (out[0] * out[0] + out[1] * out[1]);
    if (l2 > lbl_805FE370) {
        Vec3 on = Vec3Normalized(Vec3{ out[0], out[1], out[2] });
        out[0] = on.x * lbl_805FE374;
        out[1] = on.y * lbl_805FE374;
        out[2] = on.z * lbl_805FE374;
    }
    return 1;
}

}  // extern "C"
