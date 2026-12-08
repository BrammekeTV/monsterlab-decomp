// Castle minigame / effect object teardown, reset and update functions (0x8008xxxx-0x800Axxxx).
#include "types.h"
#include "engine/math.h"

extern "C" {

void Quat_GetMatrixAxis(f32* out, u8* quat);         // 0x801455E0
void fn_80146180(void* quat, const Vec3* axis, f32 angle);  // 0x80146180

u8* fn_801C3DB8(u8* table, u32 key);          // 0x801C3DB8
void* fn_801C3F6C(u8* table, u8* entry);      // 0x801C3F6C
void EffectTrail_Restart(u8* obj);                    // 0x801C42A8
void fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 e);  // 0x801C4B90
void EffectBeam_Start(u8* a);                       // 0x801C5C60
void EffectBeam_SetEndpoints(u8* obj, f32* a, f32* b);    // 0x801C5C74

extern u8 gEffectTable[];     // 0x8047C7AC

extern f32 lbl_805FDF98;  // 0.0
extern f32 lbl_805FDF9C;  // 1.0
extern f32 lbl_805FDFB0;  // 0.5
extern f32 lbl_805FDFB8;  // 2.0
extern f32 lbl_805FDFC0;  // 0.0
extern f32 lbl_805FDFC4;  // 1.0
extern f32 lbl_805FDFCC;
extern f32 lbl_805FDFD0;
extern f32 lbl_805FDFD4;  // 10.0
extern f32 lbl_805FDFD8;  // 35.0

// 0x800AB6A0
// Sets up a sweep box from the endpoints at +0x264/+0x270: length 2*field14, a perpendicular
// extent (normalized cross with the up vector scaled by half the length), then looks up the
// scene entry for arg1 and pushes the box corners into its collision shape.
// (The original has an unreachable first path, skipped by a branch; omitted.)
void GrowJuiceProjectile_SetupSweepBox(u8* arg0, u32 arg1) {
    f32 zero = lbl_805FDF98;
    f32 one = lbl_805FDF9C;
    f32 dx = *(f32*)(arg0 + 0x264) - *(f32*)(arg0 + 0x270);
    f32 dy = *(f32*)(arg0 + 0x268) - *(f32*)(arg0 + 0x274);
    f32 dz = *(f32*)(arg0 + 0x26C) - *(f32*)(arg0 + 0x278);
    *(f32*)(arg0 + 0x288) = lbl_805FDFB8 * *(f32*)(arg0 + 0x14);
    *(u8*)(arg0 + 0x28C) = 0;

    f32 cx = dy * one - dz * zero;
    f32 cy = dz * zero - dx * one;
    f32 cz = dx * zero - dy * zero;
    *(f32*)(arg0 + 0x298) = cx;
    *(f32*)(arg0 + 0x29C) = cy;
    *(f32*)(arg0 + 0x2A0) = cz;
    f32 len2 = cz * cz + (cx * cx + cy * cy);
    f32 nx, ny, nz;
    if (zero == len2) {
        nx = ny = nz = zero;
    } else {
        // The original refines frsqrte twice; the result is 1 / sqrt to float precision.
        f32 r = (f32)(1.0 / sqrt((f64)len2));
        nx = cx * r;
        ny = cy * r;
        nz = cz * r;
    }
    f32 half = lbl_805FDFB0 * *(f32*)(arg0 + 0x288);
    *(f32*)(arg0 + 0x298) = nx * half;
    *(f32*)(arg0 + 0x29C) = ny * half;
    *(f32*)(arg0 + 0x2A0) = nz * half;

    u8* entry = fn_801C3DB8(gEffectTable, arg1);
    if (entry == NULL) return;
    if (*(s32*)(entry + 0x4C) != 0) {
        *(void**)(arg0 + 0x294) = fn_801C3F6C(gEffectTable, entry);
    } else {
        *(void**)(arg0 + 0x290) = fn_801C3F6C(gEffectTable, entry);
    }
    u8* shape = *(u8**)(arg0 + 0x290);
    if (shape != NULL) {
        f32 hi[3], lo[3];
        EffectTrail_Restart(shape);
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        shape = *(u8**)(arg0 + 0x290);
        fn_801C4B90(shape, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)shape + 4)));
        shape = *(u8**)(arg0 + 0x290);
        fn_801C4B90(shape, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)shape + 4)));
        return;
    }
    u8* shape2 = *(u8**)(arg0 + 0x294);
    if (shape2 != NULL) {
        f32 hi[3], lo[3];
        EffectBeam_Start(shape2);
        hi[0] = *(f32*)(arg0 + 0x27C) + *(f32*)(arg0 + 0x298);
        hi[1] = *(f32*)(arg0 + 0x280) + *(f32*)(arg0 + 0x29C);
        hi[2] = *(f32*)(arg0 + 0x284) + *(f32*)(arg0 + 0x2A0);
        lo[0] = *(f32*)(arg0 + 0x27C) - *(f32*)(arg0 + 0x298);
        lo[1] = *(f32*)(arg0 + 0x280) - *(f32*)(arg0 + 0x29C);
        lo[2] = *(f32*)(arg0 + 0x284) - *(f32*)(arg0 + 0x2A0);
        EffectBeam_SetEndpoints(*(u8**)(arg0 + 0x294), hi, lo);
    }
}

// Sets the three "moved" flags on the owner's transform record (+4), as the asm does one by one.
static void MarkMoved(u8* arg0) {
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 4) + 0x20) |= 0x10000000;
}

// 0x800AC0F0
// Per-frame update of the flying object: state 1 lifts it with gravity-like drag and spins it,
// raising by the clamped height fraction; state 3 pushes it along its rotation axis.
void GrowJuiceSeed_Update(u8* arg0, f32 dt) {
    s32 state = *(s32*)(arg0 + 0x264);
    if (state == 1) {
        u8* pos = *(u8**)(arg0 + 0x4);
        s32 mode = *(s32*)(arg0 + 0x268);
        f32 px = *(f32*)(pos + 0x0);
        f32 py = *(f32*)(pos + 0x4);
        f32 pz = *(f32*)(pos + 0x8);
        f32 v = *(f32*)(arg0 + 0x26C) * dt;
        *(f32*)(arg0 + 0x294) = px;
        *(f32*)(arg0 + 0x298) = py;
        *(f32*)(arg0 + 0x29C) = pz;
        if (mode == 0) {
            v -= lbl_805FDFCC * *(f32*)(arg0 + 0x270) * dt;
        } else if (mode == 1) {
            v -= lbl_805FDFD0 * *(f32*)(arg0 + 0x270) * dt;
        }
        *(f32*)(arg0 + 0x270) = *(f32*)(arg0 + 0x270) + dt;
        f32 axis[3];
        axis[0] = lbl_805FDFC0;
        axis[1] = lbl_805FDFC0;
        axis[2] = lbl_805FDFC4;
        pz += v;
        fn_80146180(arg0 + 0x278, (const Vec3*)axis, *(f32*)(arg0 + 0x274) * dt);
        f32 frac = pz / lbl_805FDFD4;
        f32 clamped;
        if (frac < lbl_805FDFC0) {
            clamped = lbl_805FDFC0;
        } else if (frac > lbl_805FDFC4) {
            clamped = lbl_805FDFC4;
        } else {
            clamped = frac;
        }
        Vec3 up = QuatGetAxisY((const Quat*)(arg0 + 0x278));
        f32 ox = up.x * clamped;
        f32 oy = up.y * clamped;
        f32 oz = up.z * clamped;
        pos = *(u8**)(arg0 + 0x4);
        *(f32*)(pos + 0x0) = *(f32*)(arg0 + 0x288) + ox;
        *(f32*)(pos + 0x4) = *(f32*)(arg0 + 0x28C) + oy;
        *(f32*)(pos + 0x8) = pz + oz;
        MarkMoved(arg0);
    } else if (state == 3) {
        f32 step = lbl_805FDFD8 * dt;
        f32 dir[3];
        Quat_GetMatrixAxis(dir, *(u8**)(arg0 + 0x4) + 0xC);
        u8* pos = *(u8**)(arg0 + 0x4);
        f32 nx = *(f32*)(pos + 0x0) + dir[0] * step;
        f32 ny = *(f32*)(pos + 0x4) + dir[1] * step;
        f32 nz = *(f32*)(pos + 0x8) + dir[2] * step;
        *(f32*)(pos + 0x0) = nx;
        *(f32*)(pos + 0x4) = ny;
        *(f32*)(pos + 0x8) = nz;
        MarkMoved(arg0);
    }
}

}  // extern "C"
