// Drafts miss664: clip-node update, closest points between two clip lines, input-driven vector
// cycling, two camera-follow helpers (0x800E region) and the sound/effect string spawner.
#include <math.h>
#include <string.h>
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*FnVec)(u8* self, f32* v);

extern "C" {

void  GestureTest_DrawOverlay(u8* p, f32 dt);                           // 0x800D1D3C
void  GestureTest_PickOrthogonalDir(u8* p);                                   // 0x800D28B8
void  fn_800DA8F0(u8* query, u8* result);                   // 0x800DA8F0
s32   CameraMode_Update(u8* p, f32 dt);                           // 0x800DECD8
BOOL  PadButtonPressedEdge(s32 button);                              // 0x80147554

void  fn_801B55F4(u8* obj, u8* out, s32 idx);               // 0x801B55F4
void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

f32   fn_801F60F8(f32 farg0, f32 farg1);                    // 0x801F60F8
void  fn_801F6B78(u8* p, f32* v);                           // 0x801F6B78

extern u8  lbl_803C4298[];          // 0x803C4298 (+0x8: camera)

extern f32 lbl_805FE5DC;            // 0x805FE5DC (-0.0001)
extern f32 lbl_805FE5E0;            // 0x805FE5E0 (0.0001)
extern f32 lbl_805FE9A0;            // 0x805FE9A0 (0.0)
extern f32 lbl_805FE9B8;            // 0x805FE9B8 (-2 pi)
extern f32 lbl_805FE9BC;            // 0x805FE9BC (2 pi)
extern f32 lbl_805FE9C0;            // 0x805FE9C0 (-pi)
extern f32 lbl_805FE9C4;            // 0x805FE9C4 (pi)
extern f32 lbl_805FE9C8;            // 0x805FE9C8 (300.0)
extern f32 lbl_805FEA20;            // 0x805FEA20 (15.0)
extern f32 lbl_805FEA24;            // 0x805FEA24 (5.0)
extern f32 lbl_805FEA28;            // 0x805FEA28 (0.0)
extern f32 lbl_805FEA2C;            // 0x805FEA2C (1.0)
extern f32 lbl_805FEA30;            // 0x805FEA30 (3.0)
extern f32 lbl_805FEA34;            // 0x805FEA34 (2/pi)
extern f32 lbl_805FEA38;            // 0x805FEA38 (pi/2)

}
// 0x801B55A8: defined elsewhere with C++ linkage; returns the locator count as an integer value.
extern "C++" u8* fn_801B55A8(u8* ent);

// Cycle-vector helpers of GestureTest_UpdateGame: six vec3 at +0x188, current index +0x180, chosen index +0x184.
static void CycleStep(u8* p, s32 off) {
    s32 i = *(s32*)(p + off) + 1;
    *(s32*)(p + off) = i;
    if (i >= 6) {
        *(s32*)(p + off) = 0;
    }
}

// Dot product of the chosen vector (+0x184) with the current one (+0x180) is near zero.
static BOOL CycleOrthogonal(u8* p) {
    f32* a = (f32*)(p + 0x188 + *(s32*)(p + 0x180) * 0xC);
    f32* b = (f32*)(p + 0x188 + *(s32*)(p + 0x184) * 0xC);
    f32 d = (b[2] * a[2]) + ((b[0] * a[0]) + (b[1] * a[1]));
    return d > lbl_805FE5DC && d < lbl_805FE5E0;
}

// Feeds the current vector to the members at +0x150C and +0x2908.
static void CycleFeed(u8* p) {
    f32 v[3];
    f32* a = (f32*)(p + 0x188 + *(s32*)(p + 0x180) * 0xC);
    v[0] = a[0];
    v[1] = a[1];
    v[2] = a[2];
    fn_801F6B78(p + 0x150C, v);
    fn_801F6B78(p + 0x2908, v);
}

// Steps the current index up to three times until its vector is near-orthogonal to the chosen
// one and feeds it; falls back to GestureTest_PickOrthogonalDir when none is.
static void CycleFindOrthogonal(u8* p) {
    for (s32 n = 0; n < 3; n++) {
        CycleStep(p, 0x180);
        if (CycleOrthogonal(p)) {
            CycleFeed(p);
            return;
        }
    }
    GestureTest_PickOrthogonalDir(p);
}

// Clamps an angle to +-2pi, wraps it into +-pi and clamps again.
static f32 NormalizeAngle(f32 a) {
    f32 c = lbl_805FE9B8;
    if (!(a < c)) {
        c = lbl_805FE9BC;
        if (!(a > c)) {
            c = a;
        }
    }
    if (c < lbl_805FE9C0) {
        c += lbl_805FE9BC;
    } else if (c > lbl_805FE9C4) {
        c -= lbl_805FE9BC;
    }
    f32 r = lbl_805FE9C0;
    if (!(c < r)) {
        r = lbl_805FE9C4;
        if (!(c > r)) {
            r = c;
        }
    }
    return r;
}

// Query and result blocks of the camera collision (fn_800DA8F0), built on the stack.
struct CamQuery {
    f32 from[3];    // 0x00
    f32 to[3];      // 0x0C
    f32 f18;        // 0x18
    f32 f1C;        // 0x1C
    u8  b20;        // 0x20
    s32 w24;        // 0x24
    s32 w28;        // 0x28
    s32 w2C;        // 0x2C
};
struct CamResult {
    u8  hit;        // 0x00
    f32 v04[3];     // 0x04
    f32 v10[3];     // 0x10
    f32 pos[3];     // 0x1C
};

extern "C" {

// 0x800D163C
// Debug/menu input: buttons 4 and 5 fire two game-flow signals; button 6 steps the chosen index
// (+0x184) and button 7 the current index (+0x180) through the six vec3 at +0x188 until a
// near-orthogonal pair is found and feeds it to +0x150C and +0x2908 (button 6 then sends the
// chosen vector to the four members +0x1464/+0x150C/+0x2860/+0x2908 through vtable +0x10).
// Always ends with GestureTest_DrawOverlay(dt).
void GestureTest_UpdateGame(u8* arg0, f32 dt) {
    if (PadButtonPressedEdge(4)) {
        GameFlowSignal((s32)0xC608C842u, 0, 0);
    } else if (PadButtonPressedEdge(5)) {
        GameFlowSignal((s32)0x117741C3u, 0, 0);
    } else if (PadButtonPressedEdge(6)) {
        CycleStep(arg0, 0x184);
        if (!CycleOrthogonal(arg0)) {
            CycleFindOrthogonal(arg0);
        }
        f32 v[3];
        f32* sel = (f32*)(arg0 + 0x188 + *(s32*)(arg0 + 0x184) * 0xC);
        v[0] = sel[0];
        v[1] = sel[1];
        v[2] = sel[2];
        (*(FnVec*)(*(u8**)(arg0 + 0x1464) + 0x10))(arg0 + 0x1464, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x150C) + 0x10))(arg0 + 0x150C, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x2860) + 0x10))(arg0 + 0x2860, v);
        (*(FnVec*)(*(u8**)(arg0 + 0x2908) + 0x10))(arg0 + 0x2908, v);
    } else if (PadButtonPressedEdge(7)) {
        CycleFindOrthogonal(arg0);
    }
    GestureTest_DrawOverlay(arg0, dt);
}

// 0x800E3304
// Camera-follow helper: writes the camera's eye point (+0x80) to arg1 and the unit direction to
// the look-at point (+0x98) to arg2, then turns the camera yaw (+0xB8) towards the heading of the
// object's vector at +0x28 (flipped to face away from the direction), scaled by 300 * (+0x58) *
// (+0x44) * speed (length of the vec3 at (+0x2C0)+0x770) * dt. Only runs when +0x55 is set.
// Always returns 0.
s32 CIDirectionGuide_Update(u8* arg0, f32* arg1, f32* arg2, f32 dt) {
    if (CameraMode_Update(arg0, dt) == 0) {
        return 0;
    }
    if (*(u8*)(arg0 + 0x55) != 0) {
        u8* cam = *(u8**)(lbl_803C4298 + 0x8);
        f32 ex = *(f32*)(cam + 0x80);
        f32 ey = *(f32*)(cam + 0x84);
        f32 ez = *(f32*)(cam + 0x88);
        f32 dx = *(f32*)(cam + 0x98) - ex;
        f32 dy = *(f32*)(cam + 0x9C) - ey;
        f32 dz = *(f32*)(cam + 0xA0) - ez;
        arg1[0] = ex;
        arg1[1] = ey;
        arg1[2] = ez;
        f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
        arg2[0] = dx;
        arg2[1] = dy;
        arg2[2] = dz;
        f32 ux, uy, uz;
        if (lbl_805FE9A0 == len2) {
            ux = lbl_805FE9A0;
            uy = lbl_805FE9A0;
            uz = lbl_805FE9A0;
        } else {
            f32 inv = (f32)(1.0 / sqrt((f64)len2));
            ux = dx * inv;
            uy = dy * inv;
            uz = dz * inv;
        }
        arg2[0] = ux;
        arg2[1] = uy;
        arg2[2] = uz;
        f32 vx = *(f32*)(arg0 + 0x28);
        f32 vy = *(f32*)(arg0 + 0x2C);
        f32 vz = *(f32*)(arg0 + 0x30);
        f32 dotFwd = (vz * uz) + ((vx * ux) + (vy * uy));
        f32 dotBack = (vz * -uz) + ((vx * -ux) + (vy * -uy));
        if (dotBack > dotFwd) {
            vx = -vx;
            vy = -vy;
            vz = -vz;
        }
        f32 yaw = NormalizeAngle(fn_801F60F8(vy, vx));
        cam = *(u8**)(lbl_803C4298 + 0x8);
        f32 turn = NormalizeAngle(yaw - *(f32*)(cam + 0xB4));
        u8* sp = *(u8**)(cam + 0x2C0);
        f32 sx = *(f32*)(sp + 0x770);
        f32 sy = *(f32*)(sp + 0x774);
        f32 sz = *(f32*)(sp + 0x778);
        f32 s2 = (sz * sz) + ((sx * sx) + (sy * sy));
        f32 speed = lbl_805FE9A0;
        if (s2 > lbl_805FE9A0) {
            speed = (f32)sqrt((f64)s2);
        }
        f32 k = lbl_805FE9C8 * *(f32*)(arg0 + 0x58);
        k = k * *(f32*)(arg0 + 0x44);
        k = k * speed;
        k = turn * k;
        k = k * dt;
        *(f32*)(cam + 0xB8) = *(f32*)(cam + 0xB8) + k;
    }
    return 0;
}

// 0x800E3CF8
// Camera-follow helper for a tracked entity: looks up the entity by the handle at +0x6C, builds
// a point in front of the camera target (+0x60/+0x64 distance), turns the offset to the
// entity's anchor (locator or entity point) by the angle +0x34, and writes the direction to arg2
// and the point pulled back by (+0x58) along it to arg1 (through the camera collision query
// when +0x56 is set). Returns 1 on success, 0 when the entity is missing or the update is idle.
s32 EntityCamera_Update(u8* arg0, f32* arg1, f32* arg2, f32 dt) {
    if (CameraMode_Update(arg0, dt) == 0) {
        return 0;
    }
    u8* ent;
    if (*(s32*)(arg0 + 0x68) != 0) {
        u32 handle = *(u32*)(arg0 + 0x6C);
        ent = (u8*)EntityHandle_Resolve(&handle, 0);
    } else {
        ent = NULL;
    }
    if (ent == NULL) {
        return 0;
    }
    u8* entPos = *(u8**)(ent + 0x4);
    u8* tgt = *(u8**)(*(u8**)(lbl_803C4298 + 0x8) + 0x2C0);
    u8* tp = *(u8**)(tgt + 0x4);
    // (the original also evaluates a distance falloff ratio from the two points here; unused)
    f32 off = lbl_805FEA30 * lbl_805FEA28;
    f32 t = *(f32*)(arg0 + 0x64) + off;
    f32 zero = lbl_805FEA28;
    f32 px = *(f32*)(tp + 0x0) + zero * t;
    f32 py = *(f32*)(tp + 0x4) + zero * t;
    f32 pz = *(f32*)(tp + 0x8) + lbl_805FEA2C * t;
    f32 rx, ry, rz;
    if (*(s32*)(arg0 + 0x70) != 0) {
        u16 flags = *(u16*)(arg0 + 0x74);
        s32 idx = (flags & 1) ? *(u8*)(arg0 + 0x76) : -1;
        f32 rec[12] = { 0 };   // locator record (uninitialized on the stack in the original)
        if (idx != -1) {
            if (idx < (s32)(intptr_t)fn_801B55A8(ent)) {
                fn_801B55F4(ent, (u8*)rec, idx);
            }
        } else {
            s32 idx2 = (flags & 2) ? *(u8*)(arg0 + 0x76) : -1;
            if (idx2 != -1) {
                u8* e2 = *(u8**)(ent + 0x98) + idx2 * 0xC8;
                for (s32 i = 0; i < 12; i++) {
                    rec[i] = *(f32*)(e2 + 0x38 + i * 4);
                }
            }
        }
        rx = rec[9] - px;
        ry = rec[10] - py;
        rz = rec[11] - pz;
    } else {
        f32 t2 = *(f32*)(arg0 + 0x60) + lbl_805FEA28;
        f32 ox = *(f32*)(entPos + 0x0) + zero * t2;
        f32 oy = *(f32*)(entPos + 0x4) + zero * t2;
        f32 oz = *(f32*)(entPos + 0x8) + lbl_805FEA2C * t2;
        rx = ox - px;
        ry = oy - py;
        rz = oz - pz;
    }
    f32 ang = lbl_805FEA38 * (lbl_805FEA34 * *(f32*)(arg0 + 0x34));
    f32 c = (f32)cosf(ang);
    f32 s = (f32)sinf(ang);
    f32 nx = (rx * c) + (ry * -s);
    f32 ny = (ry * c) + (rx * s);
    f32 len2 = (rz * rz) + ((nx * nx) + (ny * ny));
    f32 ux, uy, uz;
    if (lbl_805FEA28 == len2) {
        ux = lbl_805FEA28;
        uy = lbl_805FEA28;
        uz = lbl_805FEA28;
    } else {
        f32 inv = (f32)(1.0 / sqrt((f64)len2));
        ux = nx * inv;
        uy = ny * inv;
        uz = rz * inv;
    }
    f32 back = *(f32*)(arg0 + 0x58) + off;
    f32 qx = px - ux * back;
    f32 qy = py - uy * back;
    f32 qz = pz - uz * back;
    if (*(u8*)(arg0 + 0x56) != 0) {
        CamQuery q;
        CamResult r;
        q.from[0] = px;
        q.from[1] = py;
        q.from[2] = pz;
        q.to[0] = qx;
        q.to[1] = qy;
        q.to[2] = qz;
        q.f18 = lbl_805FEA2C;
        q.f1C = lbl_805FEA28;
        q.b20 = 1;
        q.w24 = 4;
        q.w28 = 0;
        q.w2C = 2;
        r.hit = 0;
        r.v04[0] = lbl_805FEA28; r.v04[1] = lbl_805FEA28; r.v04[2] = lbl_805FEA28;
        r.v10[0] = lbl_805FEA28; r.v10[1] = lbl_805FEA28; r.v10[2] = lbl_805FEA28;
        r.pos[0] = lbl_805FEA28; r.pos[1] = lbl_805FEA28; r.pos[2] = lbl_805FEA28;
        fn_800DA8F0((u8*)&q, (u8*)&r);
        arg1[0] = r.pos[0];
        arg1[1] = r.pos[1];
        arg1[2] = r.pos[2];
    } else {
        arg1[0] = qx;
        arg1[1] = qy;
        arg1[2] = qz;
    }
    arg2[0] = ux;
    arg2[1] = uy;
    arg2[2] = uz;
    return 1;
}

}  // extern "C"
