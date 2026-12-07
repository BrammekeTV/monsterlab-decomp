// Small field accessors and setters (real bodies, not tail calls), sixth batch. Each one reads
// or writes the field at the offset in its comment of the object passed in as an address (the
// Win32 build's pointers are 32-bit). Callers pass the object first, then the value.
#include "types.h"

// 0x801D0040
extern "C" s32 ParticleDef_GetShapeKind(u8* a3) {
    return *(s32*)(a3 + 0x198);
}

// 0x801D0048
extern "C" u8* ParticleDef_GetSpeeds(u8* a3) {
    return a3 + 0x164;
}

// 0x801D0050
extern "C" f32 ParticleDef_GetSpeedVariance(u8* a3) {
    return *(f32*)(a3 + 0x17C);
}

// 0x801D007C
extern "C" u8* fn_801D007C(u8* a3) {
    return a3 + 0x2C;
}

// 0x801D010C
extern "C" u8* fn_801D010C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801D0224
extern "C" u8* fn_801D0224(u8* a3) {
    return a3 + 0x30;
}

// 0x801D0338
extern "C" f32 Vec4GetX(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801D0368
extern "C" void Vec4SetX(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x801D0370
extern "C" f32 Vec4GetY(u8* a3) {
    return *(f32*)(a3 + 0x4);
}

// 0x801D0378
extern "C" void Vec4SetY(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x801D0380
extern "C" f32 Vec4GetZ(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x801D0388
extern "C" void Vec4SetZ(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x801D0390
extern "C" s32 fn_801D0390(u8* a3) {
    return *(s32*)(a3 + 0x19C);
}

// 0x801D04A8
extern "C" u8* ParticleDef_GetBoxMax(u8* a3) {
    return a3 + 0x5C;
}

// 0x801D04B0
extern "C" u8* ParticleDef_GetBoxMin(u8* a3) {
    return a3 + 0x4C;
}

// 0x801D04B8
extern "C" void Vec4SetW(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

// 0x801D0504
extern "C" u8* fn_801D0504(u8* a3) {
    return a3 + 0x6C;
}

// 0x801D0530
extern "C" f32 Vec4GetW(u8* a3) {
    return *(f32*)(a3 + 0xC);
}

// 0x801D089C
extern "C" u8* ParticleDef_GetColorVariance(u8* a3) {
    return a3 + 0x7C;
}

// 0x801D08C8
extern "C" u8* ParticleDef_GetSizeVariance(u8* a3) {
    return a3 + 0x8C;
}

// 0x801D0954
extern "C" f32 fn_801D0954(u8* a3) {
    return *(f32*)(a3 + 0x180);
}

// 0x801D095C
extern "C" f32 ParticleDef_GetLifetimeVariance(u8* a3) {
    return *(f32*)(a3 + 0x18C);
}

// 0x801D0964
extern "C" void Particle_SetLifeLeft(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xA0) = f1;
}

// 0x801D096C
extern "C" void fn_801D096C(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x98) = a4;
}

// 0x801D0998
extern "C" s32 ParticleDef_GetLinkedEffect(u8* a3) {
    return *(s32*)(a3 + 0x1E8);
}

// 0x801D09A0
extern "C" void fn_801D09A0(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x90) = a4;
}

// 0x801D09A8
extern "C" s32 fn_801D09A8(u8* a3) {
    return *(s32*)(a3 + 0x1EC);
}

// 0x801DA344
extern "C" void fn_801DA344(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x48) = a4;
}

// 0x801DA750
extern "C" void fn_801DA750(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x50) = a4;
}

// 0x801DA780
extern "C" s32 fn_801DA780(u8* a3) {
    return *(s32*)(a3 + 0x54);
}
