// Catch minigame / battle reaction / character physics functions (batch miss741).
#include "types.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void CatchMinigame_UpdateBase(void* g, f32 dt);                        // 0x800224C4

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);            // 0x80209E70
u32 RandomU32(void);                                                   // 0x80143460

s32 UISetTexture(u8* el, s32 tex);                                     // 0x801A11FC
void PathSegment_SetBezier(u8* a, u8* b, u8* c, u8* d);                          // 0x8002C15C
s32 fn_80031114(u8* list, f32* v);                                     // 0x80031114
void TomatoSlap_LaunchTomato(u8* arg0, s32 arg1);                                  // 0x8003ABDC
void TomatoSlap_UpdateSlotElements(u8* arg0, f32 dt);                                    // 0x8003AEF4
void TomatoSlap_UpdateFlyEffects(u8* arg0, f32 dt);                                    // 0x8003B2DC
void TomatoSlap_UpdateDirection(u8* arg0);                                            // 0x8003B834
void TomatoSlap_FindNearestTarget(u8* arg0);                                            // 0x8003C048
void TomatoSlap_UpdateHighlights(u8* arg0);                                            // 0x8003C478
void TomatoSlap_UpdateShake(u8* arg0, f32 dt);                                    // 0x8003C888
void fn_8003CA78(u8* p);                                               // 0x8003CA78
s32 fn_8003CAE0(u8* p);                                                // 0x8003CAE0
u8 fn_8003CB08(u8* p);                                                 // 0x8003CB08
void TomatoSlapMob_Update(u8* p, f32 dt);                                       // 0x8003CBB0
u8* TomatoSlapMob_GetPosition(u8* p);                                                // 0x8003CF14

s32 UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);                         // 0x8019BBA4

void* fn_801D40E0(s32 n);                                              // 0x801D40E0
void* fn_80209814(void* v);                                            // 0x80209814
void fn_8020A398(s32 handle);                                          // 0x8020A398

extern u8 lbl_803C4298[];                                              // 0x803C4298
}

extern "C++" void* lbl_805FBBAC;        // 0x805FBBAC (voice SFX handle)

// Value of the unsigned-int to float scale used by RandomU32 callers (1 / 2^32).
static const f32 kRandUnit = 2.3283064e-10f;

// Picks a random point inside the arena box (x in +0x1C..+0x24, z in +0x20..+0x28, fixed height from
// the object at +0x104) until the point list at +0x124 accepts it. The point is stored at dst
// (x, z, height); when the neighbouring point at ref exists, points closer than 100 units to it
// are rejected.
static void PickSpawnPoint(u8* arg0, s32 dst, s32 ref) {
    for (;;) {
        f32 hiX = *(f32*)(arg0 + 0x28);
        f32 height = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        f32 loX = *(f32*)(arg0 + 0x20);
        f32 z = loX + ((hiX - loX) * (kRandUnit * (f32)RandomU32()));
        f32 hiZ = *(f32*)(arg0 + 0x24);
        f32 loZ = *(f32*)(arg0 + 0x1C);
        *(f32*)(arg0 + dst + 4) = z;
        *(f32*)(arg0 + dst + 8) = height;
        f32 x = loZ + ((hiZ - loZ) * (kRandUnit * (f32)RandomU32()));
        *(f32*)(arg0 + dst) = x;
        if (arg0 + ref != NULL) {
            f32 dx = *(f32*)(arg0 + ref) - x;
            f32 dz = *(f32*)(arg0 + ref + 4) - z;
            f32 dh = *(f32*)(arg0 + ref + 8) - height;
            if (((dh * dh) + ((dx * dx) + (dz * dz))) < 10000.0f) {
                continue;
            }
        }
        if (fn_80031114(*(u8**)(arg0 + 0x124), (f32*)(arg0 + dst)) != 0) {
            break;
        }
    }
}

extern "C" {

// 0x8002B098
// Advances the 10-entry point ring at +0x3C (12 bytes each): while the cursor at +0xB4 is 5, refills
// the two slots at +0x48 and +0x3C with fresh random points, then feeds the three ring neighbours
// to PathSegment_SetBezier (result at +0xB8) and moves the cursor on, wrapping at 10.
void BugCatchCurvedTarget_NextSegment(u8* arg0) {
    if (*(s32*)(arg0 + 0xB4) == 5) {
        if (fn_80031114(*(u8**)(arg0 + 0x124), (f32*)(arg0 + 0x48)) == 0) {
            PickSpawnPoint(arg0, 0x48, 0x60);
        }
        if (fn_80031114(*(u8**)(arg0 + 0x124), (f32*)(arg0 + 0x3C)) == 0) {
            PickSpawnPoint(arg0, 0x3C, 0x54);
        }
    }
    s32 cur = *(s32*)(arg0 + 0xB4);
    PathSegment_SetBezier(arg0 + 0xB8,
                arg0 + (((cur + 9) % 10) * 0xC) + 0x3C,
                arg0 + (cur * 0xC) + 0x3C,
                arg0 + (((cur + 1) % 10) * 0xC) + 0x3C);
    s32 next = *(s32*)(arg0 + 0xB4) + 1;
    *(s32*)(arg0 + 0xB4) = next;
    if (next >= 10) {
        *(s32*)(arg0 + 0xB4) = 0;
    }
}

// 0x8003A858
// Catch minigame per-frame update: ticks the 7 target slots (0x34 bytes each from +0x90), handles
// a finished slot (respawn + sfx), ends the game when no slot is alive, counts down the texture
// timer, spawns a new target when the spawn timer expires, then runs the sub-updates.
void TomatoSlap_Update(u8* arg0, f32 dt) {
    CatchMinigame_UpdateBase(arg0, dt);
    u8* slots = arg0 + 0x90;
    s32 anyAlive = 0;
    *(f32*)(arg0 + 0x3B0) = *(f32*)(arg0 + 0x3B0) + dt;
    for (s32 i = 0; i < 7; i++) {
        u8* slot = slots + i * 0x34;
        TomatoSlapMob_Update(slot, dt);
        if (fn_8003CB08(slot) != 0) {
            TomatoSlap_LaunchTomato(arg0, i);
            if (lbl_805FBBAC == NULL) {
                void* v = fn_801D40E0(1);
                if (v != NULL) {
                    v = fn_80209814(v);
                }
                lbl_805FBBAC = v;
            }
            PlaySound(0x9A15501FU, 0, 0, 0, 0, 0);
        }
        if (*(u8*)(arg0 + i * 0x34 + 0xBE) == 0) {
            anyAlive = 1;
        }
    }
    if (anyAlive == 0) {
        StopRumble(*(s32*)(lbl_803C4298 + 0x38));
        UIElement_SetVisibleFlag(0x9D841CAAU, 0U);  // "timer"
        UIElement_SetVisibleFlag(0x0CAF9C6FU, 0U);
        GameFlowSignal((s32)0xC608C842U, 0, 0);
        fn_8020A398(*(s32*)(arg0 + 0x3C4));
        return;
    }
    f32 texTimer = *(f32*)(arg0 + 0x958);
    if (texTimer > 0.0f) {
        texTimer -= dt;
        *(f32*)(arg0 + 0x958) = texTimer;
        if (texTimer < 0.0f) {
            UISetTexture(*(u8**)(arg0 + 0x924), *(s32*)(arg0 + 0x3C8));
            UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x924), *(u8**)(arg0 + 0x940), 10);
            *(f32*)(arg0 + 0x958) = 0.0f;
        }
    }
    if (*(f32*)(arg0 + 0x3B0) >= *(f32*)(arg0 + 0x3AC) && *(s32*)(arg0 + 0x3A4) < *(s32*)(arg0 + 0x3A8)) {
        s32 free[7] = {0, 0, 0, 0, 0, 0, 0};
        s32 nFree = 0;
        for (s32 i = 0; i < 7; i++) {
            if (fn_8003CAE0(slots + i * 0x34) == 0) {
                free[nFree] = i;
                nFree++;
            }
        }
        if (nFree > 0) {
            u32 r = RandomU32();
            *(f32*)(arg0 + 0x3B0) = *(f32*)(arg0 + 0x3B0) - *(f32*)(arg0 + 0x3AC);
            fn_8003CA78(arg0 + (free[r % (u32)nFree] * 0x34) + 0x90);
            *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) + 1;
        }
    }
    TomatoSlap_UpdateDirection(arg0);
    TomatoSlap_UpdateSlotElements(arg0, dt);
    TomatoSlap_UpdateFlyEffects(arg0, dt);
    TomatoSlap_FindNearestTarget(arg0);
    TomatoSlap_UpdateHighlights(arg0);
    if (*(f32*)(arg0 + 0x6C) <= 0.0f) {
        StopRumble(*(s32*)(lbl_803C4298 + 0x38));
        GameFlowSignal(0x117741C3, 0, 0);
    }
    (*(void (**)(u8*))(*(u8**)(arg0 + 4) + 0x6C))(arg0);
    TomatoSlap_UpdateShake(arg0, dt);
    s32 total = *(s32*)(arg0 + 0x984);
    f32 maxW = *(f32*)(arg0 + 0x9B8);
    f32 w = (maxW * (f32)(total - *(s32*)(arg0 + 0x3B8))) / (f32)total;
    if (w > maxW) {
        w = maxW;
    }
    f32 cx = *(f32*)(arg0 + 0x9BC);
    f32 cy = *(f32*)(arg0 + 0x9C0);
    f32 cz = *(f32*)(arg0 + 0x9C4);
    u8* bar = *(u8**)(arg0 + 0x9B4);
    *(f32*)(bar + 0x68) = cx;
    *(f32*)(bar + 0x6C) = cy;
    *(f32*)(bar + 0x70) = cz;
    bar = *(u8**)(arg0 + 0x9B4);
    *(f32*)(bar + 0x74) = w;
    bar = *(u8**)(arg0 + 0x9B4);
    (*(void (**)(u8*, s32))(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);
}

// 0x8003ABDC
// Catch minigame: launches target slot `arg1` from a random spawn side. Picks the left/right side
// (biased, forced to flip after 10 repeats), finds the first free sprite on that side, places it at
// the slot's position, and sets its speed and fly-in offsets.
void TomatoSlap_LaunchTomato(u8* arg0, s32 arg1) {
    f32 scale = *(f32*)(arg0 + 0x380);
    u8** sprites = (u8**)(arg0 + 0x244);
    u8** other = (u8**)(arg0 + 0x214);
    u8* offs = arg0 + 0x2E8;
    u8* busy = arg0 + 0x29A;
    f32* speeds = (f32*)(arg0 + 0x360);
    f32 base = *(f32*)(arg0 + 0x38C);
    f32 speed = (*(f32*)(arg0 + 0x388) + (2.0f * (base * (0.01f * (f32)(RandomU32() % 100u))))) - base;
    s32 side = !((0.0f + (1.0f * (kRandUnit * (f32)RandomU32()))) < 0.45f);
    if (side == *(s32*)(arg0 + 0x39C)) {
        s32 repeats = *(s32*)(arg0 + 0x3A0) + 1;
        *(s32*)(arg0 + 0x3A0) = repeats;
        if (repeats > 9) {
            side = (side == 0);
        }
    }
    *(s32*)(arg0 + 0x39C) = side;
    if (side == 0) {
        scale = *(f32*)(arg0 + 0x378);
        sprites = (u8**)(arg0 + 0x1FC);
        offs = arg0 + 0x2A0;
        other = (u8**)(arg0 + 0x214);
        busy = arg0 + 0x294;
        speeds = (f32*)(arg0 + 0x348);
    }
    for (s32 i = 0; i < 6; i++) {
        if (*(f32*)(sprites[i] + 0x68) == -1000.0f && busy[i] == 0 &&
            (side != 0 || !(*(f32*)(other[i] + 0x68) > -1000.0f))) {
            u8* slot = arg0 + (arg1 * 0x34) + 0x90;
            UIElement_SetPos(*(u32*)sprites[i], (f32*)TomatoSlapMob_GetPosition(slot));
            u8* sp = sprites[i];
            *(f32*)(sp + 0x70) = 45.0f;
            *(f32*)(sp + 0x74) = scale;
            *(f32*)(sp + 0x78) = scale;
            *(f32*)(sp + 0x7C) = 1.0f;
            s32 targetX = (s32)(RandomU32() % 400u) + 0x78;
            s32 targetY = (s32)(RandomU32() % 290u) + 0x5A;
            s32 dx = (s32)(((f32)targetX - *(f32*)TomatoSlapMob_GetPosition(slot)) / speed);
            f32 curY = *(f32*)(TomatoSlapMob_GetPosition(slot) + 4);
            speeds[i] = speed;
            *(f32*)(offs + i * 0xC) = (f32)dx;
            s32 dy = (s32)(((f32)targetY - curY) / speed);
            *(f32*)(offs + i * 0xC + 4) = (f32)dy;
            *(f32*)(offs + i * 0xC + 8) = 0.0f;
            sp = sprites[i];
            (*(void (**)(u8*, s32))(*(u8**)(sp + 0x138) + 0x2C))(sp, 0x18);
            return;
        }
    }
}

}  // extern "C"
