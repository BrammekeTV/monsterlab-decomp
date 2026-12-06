#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
Vec3  QuatGetAxisY(const Quat* q);                                   // 0x801452A8

s32   RaySceneTest(void* ray);                                       // 0x80070458 (ignores its argument)

void  fn_80146180(Quat* out, const Vec3* axis, f32 angle);           // 0x80146180

extern u8  gWorldState[];            // 0x803E6D00 (+0xC frame delta)

extern const f32 lbl_803460B8[];     // 0x803460B8

extern const f32 lbl_803460C8[];     // 0x803460C8

extern const f32 lbl_803460D8[];     // 0x803460D8
}

// Flags on a scene object definition: position/orientation dirty bits (0x8000, 0x4000, 0x10000000).
static inline void MarkTransformDirty(u8* def) {
    *(u32*)(def + 0x20) |= 0x8000;
    *(u32*)(def + 0x20) |= 0x10000000;
    *(u32*)(def + 0x20) |= 0x4000;
    *(u32*)(def + 0x20) |= 0x10000000;
}

extern "C" {
// 0x800B746C
// Arm wrestle: rotates the arm right (angle at +0x2C4 shrinks, floored at -0.5555556), rebuilds the
// arm quaternion at +0x27C and copies it into the scene object's orientation.
void ArmWrestleArmMoveRight(void* a0) {
    u8* p = (u8*)a0;
    f32 scale = 1.0f;
    if (scale > 10.0f) scale = 10.0f;
    f32 angle = *(f32*)(p + 0x2C4) - 0.011111111f * (5.0f * scale) * *(f32*)(gWorldState + 0xC);
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x2C4) = angle;
    if (angle < -0.5555556f) *(f32*)(p + 0x2C4) = -0.5555556f;
    Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
    fn_80146180((Quat*)(p + 0x27C), &axis, *(f32*)(p + 0x2C4));
    u8* def = *(u8**)(p + 4);
    *(f32*)(def + 0xC) = *(f32*)(p + 0x27C);
    *(f32*)(def + 0x10) = *(f32*)(p + 0x280);
    *(f32*)(def + 0x14) = *(f32*)(p + 0x284);
    *(f32*)(def + 0x18) = *(f32*)(p + 0x288);
    MarkTransformDirty(*(u8**)(p + 4));
}

// 0x800B75B4
// Arm wrestle: moves the arm "up": lowers +0x2F4, raises +0x2F0; +0x2F4 is floored at 0.
void ArmWrestleArmMoveUp(void* a0) {
    u8* p = (u8*)a0;
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 speed = 0.0f;
    if (speed == speed) speed = lbl_803460B8[RaySceneTest(NULL)];
    f32 step = speed * dt;
    f32 down = *(f32*)(p + 0x2F4) - step;
    *(f32*)(p + 0x2F4) = down;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) + step;
    if (down < 0.0f) *(f32*)(p + 0x2F4) = 0.0f;
}

// 0x800B7644
// Arm wrestle: rotates the arm left (angle at +0x2C4 grows, capped at 0.5555556), rebuilds the arm
// quaternion at +0x27C and copies it into the scene object's orientation.
void ArmWrestleArmMoveLeft(void* a0) {
    u8* p = (u8*)a0;
    f32 scale = 1.0f;
    if (scale > 10.0f) scale = 10.0f;
    f32 angle = *(f32*)(p + 0x2C4) + 0.011111111f * (5.0f * scale) * *(f32*)(gWorldState + 0xC);
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x280) = 0.0f;
    *(f32*)(p + 0x284) = 0.0f;
    *(f32*)(p + 0x288) = 1.0f;
    *(f32*)(p + 0x2C4) = angle;
    if (angle > 0.5555556f) *(f32*)(p + 0x2C4) = 0.5555556f;
    Vec3 axis = QuatGetAxisY((const Quat*)(p + 0x28C));
    fn_80146180((Quat*)(p + 0x27C), &axis, *(f32*)(p + 0x2C4));
    u8* def = *(u8**)(p + 4);
    *(f32*)(def + 0xC) = *(f32*)(p + 0x27C);
    *(f32*)(def + 0x10) = *(f32*)(p + 0x280);
    *(f32*)(def + 0x14) = *(f32*)(p + 0x284);
    *(f32*)(def + 0x18) = *(f32*)(p + 0x288);
    MarkTransformDirty(*(u8**)(p + 4));
}

// 0x800B778C
// Arm wrestle: moves the arm "down": raises +0x2F4, lowers +0x2F0, clamped to [0, table limit].
void ArmWrestleArmMoveDown(void* a0) {
    u8* p = (u8*)a0;
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 speed = 0.0f;
    if (speed == speed) speed = lbl_803460C8[RaySceneTest(NULL)];
    f32 step = speed * dt;
    *(f32*)(p + 0x2F4) = *(f32*)(p + 0x2F4) + step;
    *(f32*)(p + 0x2F0) = *(f32*)(p + 0x2F0) - step;
    f32 limit = lbl_803460D8[RaySceneTest(NULL)];
    if (*(f32*)(p + 0x2F4) > limit) *(f32*)(p + 0x2F4) = lbl_803460D8[RaySceneTest(NULL)];
    if (*(f32*)(p + 0x2F0) < 0.0f) *(f32*)(p + 0x2F0) = 0.0f;
}
}

// 0x800B8C2C
s32 ArmWrestleMechArmIsWhichArm(void* a3) {
    return *(s32*)((u8*)a3 + 0x2E0);
}
