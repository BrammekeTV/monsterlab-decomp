// UI anim track stepping, list membership filter, bezier smoothing, text measuring, effect spawn.
#include "types.h"
#include "engine/engine.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                   // 0x80143460

void* NodePool_AllocItem(void* p);                              // 0x801EB94C
void  EffectBeam_Init(u8* node, u8* src);                    // 0x801C5AAC

extern u8 lbl_805FB6F8;                                  // 0x805FB6F8

extern f32 lbl_805FFCB4;                                 // 0x805FFCB4
extern f32 lbl_805FFCB8;                                 // 0x805FFCB8
extern f32 lbl_805FFCD0;                                 // 0x805FFCD0
extern f32 lbl_805FFCD4;                                 // 0x805FFCD4
extern f32 lbl_805FFCD8;                                 // 0x805FFCD8

// 0x801C3F6C
// Spawns an effect node for def: optionally randomizes the def's colour (+4) with a random unit vector,
// then allocates from the pool at +0x7C (or +0x78 for plain nodes) and initialises flags.
void* fn_801C3F6C(u8* self, u8* def) {
    void* result = 0;
    if (def == 0) return 0;
    if (lbl_805FB6F8 != 0) {
        Vec3 r;
        r.x = lbl_805FFCB8 * (f32)RandomU32();
        r.y = lbl_805FFCB8 * (f32)RandomU32();
        r.z = lbl_805FFCB8 * (f32)RandomU32();
        Vec3 n = Vec3Normalized(r);
        s32 c[4];
        c[0] = (s32)(lbl_805FFCD0 * n.x);
        c[1] = (s32)(lbl_805FFCD0 * n.y);
        c[2] = (s32)(lbl_805FFCD0 * n.z);
        c[3] = (s32)(lbl_805FFCD0 * lbl_805FFCB4);
        for (s32 i = 0; i < 4; i++) {
            if (c[i] < 0) c[i] = 0;
            else if (c[i] > 0xFF) c[i] = 0xFF;
        }
        *(u32*)(def + 0x4) = (u32)c[0] | ((u32)c[1] << 8) | ((u32)c[2] << 16) | ((u32)c[3] << 24);
    }
    if (*(s32*)(def + 0x4C) != 0) {
        u8* node = (u8*)NodePool_AllocItem(*(void**)(def + 0x7C));
        result = node;
        if (node != 0) EffectBeam_Init(node, def);
    } else {
        u8* node = (u8*)NodePool_AllocItem(*(void**)(def + 0x78));
        result = node;
        if (node != 0) {
            *(u32*)(node + 0x4) = 0;
            *(u8**)(node + 0x0) = def;
            if (*(s32*)(def + 0x28) != 0) {
                *(u32*)(node + 0x4) |= 0x4;
            } else {
                *(u32*)(node + 0x4) &= ~0x4u;
            }
            u8* d = *(u8**)(node + 0x0);
            f32 a = *(f32*)(d + 0x40);
            f32 b = *(f32*)(d + 0x44);
            f32 e = *(f32*)(d + 0x48);
            if (e * e + (a * a + b * b) > lbl_805FFCD4) {
                *(u32*)(node + 0x4) |= 0x10;
            }
            if (fabsf(*(f32*)(*(u8**)(node + 0x0) + 0x3C)) > lbl_805FFCD8) {
                *(u32*)(node + 0x4) |= 0x20;
            }
        }
    }
    return result;
}

}  // extern "C"
