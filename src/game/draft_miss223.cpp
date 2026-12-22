// Battle setup callbacks (0x8004xxxx), saw-path difficulty switch, tree copy, attachment helpers.
#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {

void EulerToQuat(Quat* out, const Vec3* euler);               // 0x80145B00

void fn_801458B0(Quat* q, const Vec3* a, const Vec3* b);      // 0x801458B0
void fn_80146180(void* quat, const Vec3* axis, f32 angle);    // 0x80146180

extern f32 lbl_805FE208;           // 0x805FE208 (0.0f)
extern f32 lbl_805FE20C;           // 0x805FE20C (1.0f)
extern f32 lbl_805FE228;           // 0x805FE228 (2/pi)
}

extern "C" {

// 0x800B9654
// Orbit-camera style attachment: builds the rotation quat at +0x27C from the euler angles of the
// target block (+0x270, scaled by 2/pi), spins it about the axis of the quat at +0x28C, places the
// child (+4) at target position + axis * distance (+0x274), then re-aims the quat and copies it into the child.
void ArmWrestleLightBase_PlaceAtAngle(u8* arg0, f32 farg0) {
    f32 z = lbl_805FE208;
    f32 one = lbl_805FE20C;
    f32 k = lbl_805FE228;
    *(f32*)(arg0 + 0x2A0) = farg0;
    u8* target = *(u8**)(arg0 + 0x270);
    *(f32*)(arg0 + 0x29C) = farg0;
    *(f32*)(arg0 + 0x27C) = z;
    *(f32*)(arg0 + 0x280) = z;
    *(f32*)(arg0 + 0x284) = z;
    *(f32*)(arg0 + 0x288) = one;
    Vec3 euler;
    euler.x = *(f32*)(target + 0x14) * k;
    euler.y = *(f32*)(target + 0x18) * k;
    euler.z = *(f32*)(target + 0x1C) * k;
    EulerToQuat((Quat*)(arg0 + 0x27C), &euler);
    Vec3 spinAxis = QuatGetAxisY((Quat*)(arg0 + 0x28C));
    fn_80146180(arg0 + 0x27C, &spinAxis, *(f32*)(arg0 + 0x29C));
    u8* base = *(u8**)(arg0 + 0x270);
    Vec3 dir = QuatGetAxisY((Quat*)(arg0 + 0x27C));
    f32 dist = *(f32*)(arg0 + 0x274);
    f32 dx = dir.x * dist;
    f32 dy = dir.y * dist;
    f32 dz = dir.z * dist;
    u8* child = *(u8**)(arg0 + 0x4);
    *(f32*)(child + 0x0) = dx + *(f32*)(base + 0x8);
    *(f32*)(child + 0x4) = dy + *(f32*)(base + 0xC);
    *(f32*)(child + 0x8) = dz + *(f32*)(base + 0x10);
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    Vec3 n = Vec3Normalized(QuatGetAxisY((Quat*)(arg0 + 0x27C)));
    Vec3 c;
    c.x = n.y * z - n.z * z;
    c.y = n.z * one - n.x * z;
    c.z = n.x * z - n.y * one;
    fn_801458B0((Quat*)(arg0 + 0x27C), &c, &n);
    u8* t = *(u8**)(arg0 + 0x4);
    *(f32*)(t + 0xC) = *(f32*)(arg0 + 0x27C);
    *(f32*)(t + 0x10) = *(f32*)(arg0 + 0x280);
    *(f32*)(t + 0x14) = *(f32*)(arg0 + 0x284);
    *(f32*)(t + 0x18) = *(f32*)(arg0 + 0x288);
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
}

}  // extern "C"
