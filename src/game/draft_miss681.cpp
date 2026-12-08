#include "types.h"

extern "C" {

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);

void* MemAllocCounted(s32 n);

void* AudioListeners_Reset(void* v);

extern u8* lbl_805FAFE8;

extern void* gVoiceSfxHandle;

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if that
// returned something). Same helper as in small_801Dc.cpp.
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = AudioListeners_Reset(v);
        gVoiceSfxHandle = v;
    }
}

}  // extern "C"

extern "C" {

// 0x80031F84
// Adds delta to the global progress counter (+0xD0), recomputes the clamped fraction (+0xB0 scaled
// by progress over +0x9C) into the object at +0xAC, pushes its position (+0xB4..+0xBC) there,
// calls its show slot, bumps the event counter and plays the chime.
void GemMiningAddProgress(s32 arg0) {
    u8* g = *(u8**)((u8*)&lbl_805FAFE8);
    *(s32*)(g + 0xD0) += arg0;
    f32 b0 = *(f32*)(g + 0xB0);
    f32 frac = (b0 * (f32)*(s32*)(g + 0xD0)) / (f32)*(s32*)(g + 0x9C);
    if (!(frac < b0)) frac = b0;
    *(f32*)(*(u8**)(g + 0xAC) + 0x74) = frac;
    f32 x = *(f32*)(g + 0xB4);
    f32 y = *(f32*)(g + 0xB8);
    f32 z = *(f32*)(g + 0xBC);
    u8* obj = *(u8**)(g + 0xAC);
    *(f32*)(obj + 0x68) = x;
    *(f32*)(obj + 0x6C) = y;
    *(f32*)(obj + 0x70) = z;
    obj = *(u8**)(g + 0xAC);
    (*(void (**)(void*, s32, f32, f32))(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A, y, x);
    *(s32*)(g + 0xE4) += 1;
    EnsureVoiceSfxHandle();
    PlaySound(0x11550A70u, 0, 0, 0, 0, 0);
}

}  // extern "C"
