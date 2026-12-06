// Fixed m2c drafts (batch miss732).
#include "types.h"
#include "game/fp_convert.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

extern "C" {

void ExperimentBase_Reset(u8* p);                                          // 0x80070460
void ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                            // 0x800712BC
void BrainToss_BroadcastEvent(u8* p, u32 hash);
void AimMinigame_Update(u8* g);

extern f32 lbl_803464E4[];                                        // 0x803464E4

}

extern "C++" u8 gWorldState[];                                    // 0x803E6D00

extern "C" {

// 0x8007E0DC
// Aim-minigame setup: places the target entity (arg0+0x29C) at a world-state record xy
// position offset by the (cos/sin-blended) aim vector times a scale, flags it dirty, then runs
// AimMinigame_Update.
void BrainToss_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    BrainToss_BroadcastEvent(arg0, 0xCA90298Eu);
    f32 f324 = *(f32*)(arg0 + 0x324);
    ExperimentHudSetCountdown(arg0, (s32)f324, f324 <= 10.0f);
    f32 scale = lbl_803464E4[1] * *(f32*)(arg0 + 0xB4);
    f32 c = cosf(0.0f);
    f32 ax = *(f32*)(arg0 + 0x9C);
    f32 ay = *(f32*)(arg0 + 0xA0);
    f32 s = sinf(0.0f);
    f32 bx = *(f32*)(arg0 + 0x90);
    f32 by = *(f32*)(arg0 + 0x94);
    f32 vx = bx * s + ax * c;
    f32 vy = by * s + ay * c;

    // find the world-state record with hash 0xAAE1A370
    u8* ws = *(u8**)gWorldState;
    u32 count = *(u32*)(ws + 0x24);
    s32 idx = -1;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(*(u8**)(ws + 0x28) + i * 0x20) == 0xAAE1A370u) {
            idx = (s32)i;
            break;
        }
    }
    u8* rec;
    if (idx >= 0 && idx < *(s32*)(ws + 0x24)) rec = *(u8**)(ws + 0x28) + idx * 0x20;
    else rec = 0;

    u8* tgt = *(u8**)(arg0 + 0x29C);
    u8* ent = *(u8**)(tgt + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(rec + 0x8) - vx * scale;
    *(f32*)(ent + 0x4) = *(f32*)(rec + 0xC) - vy * scale;
    *(f32*)(ent + 0x8) = 0.0f;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    AimMinigame_Update(arg0);
}

}  // extern "C"
