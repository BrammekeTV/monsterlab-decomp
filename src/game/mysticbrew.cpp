#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32 MysticBrewProjectile_Launch(u8* proj, f32* a, f32* b, s32 code, f32 f1, f32 f2);  // 0x800BE3A8

s32 MysticBrewProjectile_Hide(s32 p);                                        // 0x800BF18C

void fn_801B6F34(u8* p);                                    // 0x801B6F34

extern f32 lbl_805FE280;                 // 0x805FE280

extern f32 lbl_805FE284;                 // 0x805FE284

extern f32 lbl_805FE2C8;                 // 0x805FE2C8

extern f32 lbl_805FE2F0;                 // 0x805FE2F0

extern f32 lbl_805FE308;                 // 0x805FE308

extern f32 lbl_805FE330;                 // 0x805FE330

// Sets the three hide-position floats in the flag word, then the object is hidden.
static void MysticBrewHideFlags(u8* obj) {
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}
}

extern "C" {
// 0x800BD490
// Hides the ghost: clears its state, puts the object at a fixed hidden position and frees its
// attached handle, then runs the common hide routine.
void MysticBrewGhost_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(u8*)(p + 0x298) = 0;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE280;
    *(f32*)(obj + 0x4) = lbl_805FE284;
    *(f32*)(obj + 0x8) = lbl_805FE280;
    MysticBrewHideFlags(obj);
    s32 h = *(s32*)(p + 0x29C);
    *(s32*)(p + 0x2A0) = 0;
    if (h != 0) {
        MysticBrewProjectile_Hide(h);
        *(s32*)(p + 0x29C) = 0;
    }
    fn_801B6F34((u8*)a0);
}

// 0x800BD558
// Fires the ghost's projectile: builds two position vectors (object and target) and calls the
// projectile spawner with a kind code picked from the projectile type at +0x264.
void MysticBrewGhost_FireProjectile(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL || *(s32*)(p + 0x29C) == 0) return;
    s32 kind = *(s32*)(p + 0x264);
    s32 code = (s32)0xE1571BAAu;
    if (kind == 3) {
        code = (s32)0x194DFC87u;
    } else if (kind == 2) {
        code = (s32)0x7F751A38u;
    }
    u8* obj = *(u8**)(p + 0x4);
    u8* tgt = *(u8**)(*(u8**)(p + 0x2A0) + 0x4);
    f32 va[3];
    f32 vb[3];
    va[0] = *(f32*)(obj + 0x0);
    va[1] = *(f32*)(obj + 0x4);
    va[2] = *(f32*)(obj + 0x8);
    vb[0] = *(f32*)(tgt + 0x0);
    vb[1] = *(f32*)(tgt + 0x4);
    vb[2] = *(f32*)(tgt + 0x8);
    MysticBrewProjectile_Launch(*(u8**)(p + 0x29C), va, vb, code, *(f32*)(p + 0x274), *(f32*)(p + 0x278));
    *(s32*)(p + 0x29C) = 0;
}

// 0x800BE000
// Hides the power-up: resets its kind, moves the object to a fixed hidden position, then runs
// the common hide routine.
void MysticBrewPowerUp_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(u8*)(p + 0x264) = 0;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE2C8;
    *(f32*)(obj + 0x4) = lbl_805FE2F0;
    *(f32*)(obj + 0x8) = lbl_805FE2C8;
    MysticBrewHideFlags(obj);
    fn_801B6F34((u8*)a0);
}

// 0x800BF218
// Hides the projectile: marks it as hidden, moves the object to a fixed hidden position, then
// runs the common hide routine.
void MysticBrewProjectile_PositionToHide(void* a0) {
    u8* p = (u8*)a0;
    if (p == NULL) return;
    *(s32*)(p + 0x290) = 1;
    u8* obj = *(u8**)(p + 0x4);
    *(f32*)(obj + 0x0) = lbl_805FE308;
    *(f32*)(obj + 0x4) = lbl_805FE308;
    *(f32*)(obj + 0x8) = lbl_805FE330;
    MysticBrewHideFlags(obj);
    fn_801B6F34((u8*)a0);
}
}
