// Misc decompiled functions: RNG (Mersenne Twister), matrix stack push, fade quad draw,
// character facing, ... Verified against the asm (tools/dump.sh).
#include <math.h>
#include <string.h>

#include "revolution.h"
#include "types.h"
#include "engine/math.h"
#include "engine/rend.h"
#include "game/character.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  EntitySyncTransform(void* entity, int a);                // 0x801B4F4C

void  Mat3_Orthonormalize(f32* m);                                     // 0x801443B0 (matrix op, result unused)
void  fn_8014474C(u8* src, f32* out);                          // 0x8014474C

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);            // 0x80145F9C

void  Entity_GetBoneMatrix(u8* obj, u8* out, s32 idx);                  // 0x801B55F4

extern u32 gRngMag01[];          // 0x805FA0F0 (MT19937 mag01 table)

}

extern "C" {

extern "C" {

}

// 0x80220C8C
// Mersenne Twister (MT19937) step. State: 624 words at +0, position at +0x9C0 (0x271 = not
// seeded yet, seed in +0x9C4, which is expanded with an LCG first), tempered output.
u32 RngNext(void* rng) {
    u32* mt = (u32*)rng;
    s32 pos = *(s32*)((u8*)rng + 0x9C0);
    if (pos >= 0x270) {
        if (pos == 0x271) {
            u32 seed = *(u32*)((u8*)rng + 0x9C4);
            for (s32 i = 0; i < 0x270; i++) {
                mt[i] = seed & 0xFFFF0000u;
                seed = seed * 0x10DCDu + 1;
                mt[i] |= seed >> 16;
                seed = seed * 0x10DCDu + 1;
            }
            *(s32*)((u8*)rng + 0x9C0) = 0x270;
            *(u32*)((u8*)rng + 0x9C4) = seed + 1;
        }
        for (s32 i = 0; i < 0x26F; i++) {
            u32 y = (mt[i] & 0x80000000u) | (mt[i + 1] & 0x7FFFFFFFu);
            u32 m = (i < 227) ? mt[i + 397] : mt[i - 227];
            mt[i] = m ^ (y >> 1) ^ gRngMag01[y & 1];
        }
        u32 y = (mt[0x26F] & 0x80000000u) | (mt[0] & 0x7FFFFFFFu);
        *(s32*)((u8*)rng + 0x9C0) = 0;
        mt[0x26F] = mt[396] ^ (y >> 1) ^ gRngMag01[y & 1];
    }
    pos = *(s32*)((u8*)rng + 0x9C0);
    *(s32*)((u8*)rng + 0x9C0) = pos + 1;
    u32 y = mt[pos];
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680u;
    y ^= (y << 15) & 0xEFC60000u;
    return y ^ (y >> 18);
}

// Sets the three entity update flag pairs used after moving a linked entity and syncs it.
static void LinkSyncEntity(u8* a) {
    u8* pa = *(u8**)(a + 4);
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x10000000;
    pa = *(u8**)(a + 4);
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(pa + 4) + 0x20) |= 0x10000000;
}

// 0x801B75AC
// Makes the entity at +4 follow the source entity at +0 (attachment / bone index +0xC; -1 =
// the entity's own transform). Copies position (plus the offset vector +0x10 transformed by the
// bone matrix, and +0x20 added when mode byte +0x1D is 1) and, when +0x1D is 0, the rotation
// (optionally slerped towards the bone rotation when +0x1C is set), then marks the target's
// transform dirty and syncs it.
void AttachLink_UpdateChild(void* sp) {
    u8* a = (u8*)sp;
    u8* dstEnt = *(u8**)(a + 4);
    if (dstEnt == NULL) return;
    u8* srcEnt = *(u8**)a;
    if (srcEnt == NULL) return;
    s32 bone = *(s32*)(a + 0xC);
    if (bone > -1) {
        f32 m[12];
        f32 q[4];
        f32 qa[4];
        Entity_GetBoneMatrix(srcEnt, (u8*)m, bone);
        Mat3_Orthonormalize(m);
        fn_8014474C((u8*)m, q);
        u8* dq = *(u8**)(*(u8**)(a + 4) + 4);
        qa[0] = *(f32*)(dq + 0xC);
        qa[1] = *(f32*)(dq + 0x10);
        qa[2] = *(f32*)(dq + 0x14);
        qa[3] = *(f32*)(dq + 0x18);
        f32 dot = qa[3] * q[3] + (qa[2] * q[2] + (qa[0] * q[0] + qa[1] * q[1]));
        if (dot > 1.0f) dot = 1.0f;
        if (dot < 0.0f) {
            q[0] = q[0] * -1.0f;
            q[1] = q[1] * -1.0f;
            q[2] = q[2] * -1.0f;
            q[3] = q[3] * -1.0f;
        }
        if (*(u8*)(a + 0x1C) != 0) {
            f32 s[4];
            fn_80145F9C(s, qa, q, 0.05f);
            f32 len2 = s[3] * s[3] + (s[2] * s[2] + (s[0] * s[0] + s[1] * s[1]));
            f32 inv = 1.0f / sqrtf(len2);
            s[0] = s[0] * inv;
            s[1] = s[1] * inv;
            s[2] = s[2] * inv;
            s[3] = s[3] * inv;
            if (*(u8*)(a + 0x1D) == 0) {
                u8* t = *(u8**)(*(u8**)(a + 4) + 4);
                *(f32*)(t + 0xC) = s[0];
                *(f32*)(t + 0x10) = s[1];
                *(f32*)(t + 0x14) = s[2];
                *(f32*)(t + 0x18) = s[3];
            }
        } else if (*(u8*)(a + 0x1D) == 0) {
            u8* t = *(u8**)(*(u8**)(a + 4) + 4);
            *(f32*)(t + 0xC) = q[0];
            *(f32*)(t + 0x10) = q[1];
            *(f32*)(t + 0x14) = q[2];
            *(f32*)(t + 0x18) = q[3];
        }
        f32 ox = *(f32*)(a + 0x10);
        f32 oy = *(f32*)(a + 0x14);
        f32 oz = *(f32*)(a + 0x18);
        f32 px = m[9] + ((m[6] * oz) + ((m[0] * ox) + (m[3] * oy)));
        f32 py = m[10] + ((m[7] * oz) + ((m[1] * ox) + (m[4] * oy)));
        f32 pz = m[11] + ((m[8] * oz) + ((m[2] * ox) + (m[5] * oy)));
        if (*(u8*)(a + 0x1D) == 1) {
            px = px + *(f32*)(a + 0x20);
            py = py + *(f32*)(a + 0x24);
            pz = pz + *(f32*)(a + 0x28);
        }
        u8* t = *(u8**)(*(u8**)(a + 4) + 4);
        *(f32*)(t + 0x0) = px;
        *(f32*)(t + 0x4) = py;
        *(f32*)(t + 0x8) = pz;
        LinkSyncEntity(a);
        EntitySyncTransform(*(u8**)(a + 4), 0);
        u8* ent = *(u8**)(a + 4);
        u8* tr = *(u8**)(ent + 4);
        *(f32*)(ent + 0x18) = *(f32*)(tr + 0x0);
        *(f32*)(ent + 0x1C) = *(f32*)(tr + 0x4);
        *(f32*)(ent + 0x20) = *(f32*)(tr + 0x8);
        return;
    }
    if (*(u8*)(a + 0x1D) == 0) {
        u8* st = *(u8**)(srcEnt + 4);
        u8* dt = *(u8**)(dstEnt + 4);
        *(f32*)(dt + 0xC) = *(f32*)(st + 0xC);
        *(f32*)(dt + 0x10) = *(f32*)(st + 0x10);
        *(f32*)(dt + 0x14) = *(f32*)(st + 0x14);
        *(f32*)(dt + 0x18) = *(f32*)(st + 0x18);
    }
    u8* sp2 = *(u8**)(*(u8**)a + 4);
    u8* dp2 = *(u8**)(*(u8**)(a + 4) + 4);
    *(f32*)(dp2 + 0x0) = *(f32*)(sp2 + 0x0);
    *(f32*)(dp2 + 0x4) = *(f32*)(sp2 + 0x4);
    *(f32*)(dp2 + 0x8) = *(f32*)(sp2 + 0x8);
    LinkSyncEntity(a);
    EntitySyncTransform(*(u8**)(a + 4), 0);
}


}  // extern "C"
