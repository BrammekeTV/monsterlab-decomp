// Miscellaneous game-object constructors, state updaters and helpers (0x8008xxxx-0x800Axxxx).
// Verified against the asm with tools/dump.sh.
#include "types.h"

extern "C++" s32   gZoneResourceSize;          // 0x805FB94C
extern "C++" u8    gWorldState[];              // 0x803E6D00

extern "C++" u8    lbl_803C4298[];             // object table (+0x38 used)

extern "C++" u8    lbl_8035CBA8[];             // vtable
extern "C++" u8    lbl_8035CCA0[];             // vtable
extern "C++" u8    lbl_8035CDE8[];             // vtable

// fn_800C5E90 is defined in small_800C.cpp with C++ linkage, so it is declared outside extern "C".
u8*   fn_800C5E90(u8* p, s32 a, void* params, s32 b);            // 0x800C5E90 (base ctor)

extern "C" {
void  fn_800690D4(u8* p, s32 a, void* params, s32 b);            // 0x800690D4 (base ctor)

BOOL  ZoneIsLoaded(void* world, s32 zone);                       // 0x8012F408

u8* fn_801F61AC(u8* arg0, s32 arg1);                                 // 0x801F61AC
u8*   fn_801F9544(u8* p, s32 a4);                                // 0x801F9544

}

extern "C" {

// Finds the first object of type 0x11 in the loaded zones (the argument is not read).
// 0x8009A47C
void* AstralRift_FindFollowCamera(u8* p) {
    (void)p;
    u8* found = NULL;
    s32 zone = 0;
    while (zone <= *(s32*)(*(u8**)gWorldState + 0x4) && found == NULL) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* zlist = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 idx = 0;
            s32 off = 0;
            while (idx < *(u8*)(zlist + 0xAC) && found == NULL) {
                u8* e = *(u8**)(*(u8**)(zlist + 0xA8) + off);
                if (*(s32*)(e + 0x8) == 0x11) {
                    found = e;
                }
                idx += 1;
                off += 4;
            }
        }
        zone += 1;
    }
    return found;
}

// 0x8009C2C8
void* fn_8009C2C8(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    fn_800690D4(p, a, params, b);
    *(void**)p = lbl_8035CBA8;
    *(s32*)(p + 0x264) = 0;
    fn_801F61AC(p + 0x268, *(s32*)(lbl_803C4298 + 0x38));
    fn_801F9544(p + 0x324, *(s32*)(lbl_803C4298 + 0x38));
    *(f32*)(p + 0x3E8) = 0.0f;
    *(f32*)(p + 0x3EC) = 0.0f;
    *(u8*)(p + 0x3F0) = 0;
    *(f32*)(p + 0x3F4) = 1.0f;
    *(s32*)(p + 0x3F8) = 0;
    *(s32*)(p + 0x3FC) = 0;
    *(s32*)(p + 0x400) = 0;
    u8* src = *(u8**)(p + 0x4);
    *(f32*)(p + 0x3D8) = *(f32*)(src + 0xC);
    *(f32*)(p + 0x3DC) = *(f32*)(src + 0x10);
    *(f32*)(p + 0x3E0) = *(f32*)(src + 0x14);
    *(f32*)(p + 0x3E4) = *(f32*)(src + 0x18);
    return obj;
}

// 0x8009D834
void* fn_8009D834(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    fn_800C5E90(p, a, params, b);
    *(void**)p = lbl_8035CCA0;
    *(f32*)(p + 0x274) = 0.0f;
    *(u8*)(p + 0x278) = 0;
    return obj;
}

// 0x8009E164
void* fn_8009E164(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    fn_800C5E90(p, a, params, b);
    *(void**)p = lbl_8035CDE8;
    *(f32*)(p + 0x274) = 0.0f;
    *(f32*)(p + 0x278) = 0.0f;
    *(f32*)(p + 0x27C) = 0.0f;
    *(f32*)(p + 0x290) = 0.0f;
    *(f32*)(p + 0x294) = 12.0f;
    *(f32*)(p + 0x298) = 0.0f;
    *(s32*)(p + 0x29C) = -1;
    return obj;
}

typedef u8* (*PtrRetFn)(u8*);
typedef void (*VoidFn)(u8*);

// Tears down the three sub-object slots: each slot's object gets its virtual 0xC0 call and is
// cleared. The vtable at +0x0 is used to fetch the owned child before the flag at +0x8 is cleared.
// 0x800A424C
void SawPath_ReleaseObstacles(u8* arg0) {
    if ((*(PtrRetFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* o = (*(PtrRetFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(s32*)(o + 0x8) &= ~2;
    }
    u8* t4 = *(u8**)(arg0 + 0x4);
    *(s32*)(t4 + 0x20) &= ~2;
    *(u8*)(arg0 + 0x364) = 0;
    for (s32 i = 0; i < 3; i++) {
        u8* base = arg0 + 0x28 * i;
        for (s32 j = 0; j < *(s32*)(arg0 + 4 * i + 0x264); j++) {
            u8* obj = *(u8**)(base + 4 * j + 0x2E8);
            (*(VoidFn*)(*(u8**)obj + 0xC0))(obj);
            *(u8**)(base + 4 * j + 0x2E8) = NULL;
        }
    }
}

}  // extern "C"
