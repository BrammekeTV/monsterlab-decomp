// Small field accessors (real bodies, not tail calls), fourth batch. Each one returns a word
// field of the object passed in as an address, or the address of a sub-block inside it, at the
// offset named in its comment (the Win32 build's pointers are 32-bit).
#include "types.h"

// 0x8015ECA0
extern "C" u8* fn_8015ECA0(u8* a3) {
    return a3 + 0xA0;
}

// 0x8016EB4C
extern "C" u8* fn_8016EB4C(u8* a3) {
    return a3 + 0x18;
}

// 0x8019956C
extern "C" u8* UIElement_GetMatrix(u8* a3) {
    return a3 + 0xF0;
}

// 0x8019555C
extern "C" s32 fn_8019555C(u8* a3) {
    return *(s32*)(a3 + 0x0);
}

// 0x80197FD8
extern "C" s32 fn_80197FD8(u8* a3) {
    return *(s32*)(a3 + 0x8);
}

// 0x8019DC48
extern "C" s32 fn_8019DC48(u8* a3) {
    return *(s32*)(a3 + 0x1EC);
}

// 0x8019DC50
extern "C" s32 fn_8019DC50(u8* a3) {
    return *(s32*)(a3 + 0x1E8);
}

// 0x801A7DB8
extern "C" s32 fn_801A7DB8(u8* a3) {
    return *(s32*)(a3 + 0x1B4);
}

// 0x801AA784
extern "C" s32 fn_801AA784(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

// 0x801AA78C
extern "C" s32 fn_801AA78C(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

// 0x801AB7E8
extern "C" s32 fn_801AB7E8(u8* a3) {
    return *(s32*)(a3 + 0x1C);
}

// 0x801ADF4C
extern "C" u8* fn_801ADF4C(u8* a3) {
    return a3 + 0x3C;
}

// 0x801ADF54
extern "C" u8* fn_801ADF54(u8* a3) {
    return a3 + 0x48;
}

// 0x801B6E74
extern "C" u8* fn_801B6E74(u8* a3) {
    return a3 + 0x108;
}

// 0x801B6E7C
extern "C" s32 fn_801B6E7C(u8* a3) {
    return *(s32*)(a3 + 0x90);
}

// 0x801B6E84
extern "C" s32 fn_801B6E84(u8* a3) {
    return *(s32*)(a3 + 0xA0);
}

// 0x801BBFC8
extern "C" s32 fn_801BBFC8(u8* a3) {
    return *(s32*)(a3 + 0x10);
}

// 0x801BC790
extern "C" s32 fn_801BC790(u8* a3) {
    return *(s32*)(a3 + 0xC);
}

// 0x801CB94C
extern "C" u8* fn_801CB94C(u8* a3) {
    return a3 + 0x18;
}

// 0x801CBD28
extern "C" u8* fn_801CBD28(u8* a3) {
    return a3 + 0x10;
}

// 0x801CC8A4
extern "C" u8* fn_801CC8A4(u8* a3) {
    return *(u8**)(a3 + 0x60);
}

// 0x801CCDBC
extern "C" s32 fn_801CCDBC(u8* a3) {
    return *(s32*)(a3 + 0x1A0);
}

// 0x801CE328
extern "C" u8* fn_801CE328(u8* a3) {
    return *(u8**)(a3 + 0x90);
}

// 0x801CE380
extern "C" u8* fn_801CE380(u8* a3) {
    return *(u8**)(a3 + 0x94);
}

// 0x801CE388
extern "C" u8* fn_801CE388(u8* a3) {
    return a3 + 0x20;
}

// 0x801CE390
extern "C" u8* Particle_GetVelocity(u8* a3) {
    return a3 + 0x30;
}

// 0x801CE3A0
extern "C" u8* ParticleDef_GetColorCurve(u8* a3) {
    return a3 + 0xBC;
}

// 0x801CE3C8
extern "C" u8* Particle_GetColor(u8* a3) {
    return a3 + 0x40;
}

// 0x801CE480
extern "C" u8* fn_801CE480(u8* a3) {
    return a3 + 0x14C;
}

// 0x801CE494
extern "C" u8* fn_801CE494(u8* a3) {
    return a3 + 0xA4;
}
