// Audio/world functions in 0x801F-0x8020: world data teardown, path-segment side test, DSP voice load/start, reverb preset.
#include <stdint.h>
#include "types.h"
#include "revolution.h"

extern "C" {

u8*    fn_801483BC(s32 idx);

extern f32  lbl_8060022C;           // 0x8060022C (0.0)
extern f32  lbl_80600224;           // 0x80600224 (-1.0)

}

// Sign of an edge (A -> B, both relative to the point) against the plane with normal (nx,ny,nz):
// -1 if A is in front and B behind (or on), 1 for the reverse, else 0.
static s32 PlaneSide(f32 nx, f32 ny, f32 nz, const f32* a, const f32* b) {
    f32 da = (nz * a[2]) + ((nx * a[0]) + (ny * a[1]));
    f32 db = (nz * b[2]) + ((nx * b[0]) + (ny * b[1]));
    if (da > 0.0f && db <= 0.0f) return -1;
    if (da < 0.0f && db >= 0.0f) return 1;
    return 0;
}

extern "C" {

// 0x801F95F0
// Walks the recorded path points (newest first) and checks whether the segment to the next point
// crosses the three axis planes around the position at +0x9C; on a crossing the progress at +0xAC is
// clamped to >= 0. When progress reaches the limit at +0xA8 the done flag (+0x90) is set.
// Recogniser update, vtable slot 0x10: called by MotionRecognizer_Update with (this, f1 = dt); the asm reads no r4.
void SpikeRecognizer_Recognize(u8* p, f32 dt) {
    f32 prog = *(f32*)(p + 0xAC);
    if (prog >= lbl_8060022C) *(f32*)(p + 0xAC) = prog + dt;

    u8* path = fn_801483BC(*(s32*)(p + 0x4));
    s32 i = *(s32*)(path + 0x14) - 1;
    for (; i >= 0; i--) {
        s32 head = *(s32*)(path + 0x10);
        s32 cnt = *(s32*)(path + 0xC);
        s32 alt = *(s32*)(p + 0x98);
        u8* base = *(u8**)(path + 0x4);
        f32 a[3], b[3], limit;
        u8* e = base + ((head + i) % cnt) * 0x84;
        if (alt == 0) {
            b[0] = *(f32*)(e + 0xC);  b[1] = *(f32*)(e + 0x10); b[2] = *(f32*)(e + 0x14);
            limit = *(f32*)(e + 0x1C);
        } else {
            b[0] = *(f32*)(e + 0x68); b[1] = *(f32*)(e + 0x6C); b[2] = *(f32*)(e + 0x70);
            limit = *(f32*)(e + 0x78);
        }
        e = base + ((head + i + 1) % cnt) * 0x84;
        if (alt == 0) {
            a[0] = *(f32*)(e + 0xC);  a[1] = *(f32*)(e + 0x10); a[2] = *(f32*)(e + 0x14);
        } else {
            a[0] = *(f32*)(e + 0x68); a[1] = *(f32*)(e + 0x6C); a[2] = *(f32*)(e + 0x70);
        }
        f32 px = *(f32*)(p + 0x9C), py = *(f32*)(p + 0xA0), pz = *(f32*)(p + 0xA4);
        b[0] -= px; b[1] -= py; b[2] -= pz;
        a[0] -= px; a[1] -= py; a[2] -= pz;
        if (limit >= *(f32*)(p + 0xB0)) {
            if (PlaneSide(0.0f, -1.0f, 0.0f, a, b) == 0 &&
                PlaneSide(1.0f, 0.0f, 0.0f, a, b) == 0 &&
                PlaneSide(0.0f, 0.0f, -1.0f, a, b) == 0) {
                continue;
            }
            if (*(f32*)(p + 0xAC) < lbl_8060022C) *(f32*)(p + 0xAC) = lbl_8060022C;
            break;
        }
    }
    if (*(f32*)(p + 0xAC) >= *(f32*)(p + 0xA8)) {
        *(u8*)(p + 0x90) = 1;
        *(f32*)(p + 0xAC) = lbl_80600224;
    }
}

}  // extern "C"
