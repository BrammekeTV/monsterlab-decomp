// Robot evolution experiment (0x8009xxxx): lab object setup/teardown, difficulty-scaled score
// percentage, HUD update, stick-driven slot selection, per-frame update, and end-of-round handling.
#include "types.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

typedef f32 (*VGetScoreFn)(void* obj);                      // vtable +0x64: current score (<= 0 means lost)

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                                       // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);
u32   RandomU32(void);                                                            // 0x80143460

void  RobotEvolutionDoor_SendClose(u8* p, s32 a);                                                  // 0x80091F28

void  RobotEvolutionRobot_SetTexture(u8* p, void* tex, f32* color, s32 flag);                        // 0x800925C0

void  fn_80092C40(u8* p, s32 a);                                                  // 0x80092C40

BOOL  fn_80216C80(u8* lab, s32 level);                                            // 0x80216C80
f32   fn_802170E8(u8* lab, s32 level);                                            // 0x802170E8

}

static const u32 kEventStart       = 0xC608C842u;
static const u32 kEventLose        = 0x117741C3u;

extern "C" {

// 0x80090154
// Resets the three slots and event targets (mode 1), then plays the intro clip on the prop.
void RobotEvolution_BeginSuccess(u8* p) {
    u8* a = p + 0xA8;
    u8* b = p + 0x1F8;
    *(f32*)(p + 0x8C) = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        fn_80092C40(a, 1);
        RobotEvolutionDoor_SendClose(b, 1);
        a += 0x48;
        b += 0x14;
    }
    u8* prop = *(u8**)(p + 0xA4);
    u8* x = *(u8**)(prop + 0x9C);
    if (x != NULL) {
        u8* set = *(u8**)(x + 0x48);
        if (set != NULL) PropPlayAnim(prop, AnimSetFindClip(set, (s32)0xCD668510u), 0, TRUE);
    }
}

// 0x80090248
// Same as RobotEvolution_BeginSuccess but with mode 0.
void RobotEvolution_BeginFailure(u8* p) {
    u8* a = p + 0xA8;
    u8* b = p + 0x1F8;
    *(f32*)(p + 0x8C) = 0.0f;
    for (s32 i = 0; i < 3; i++) {
        fn_80092C40(a, 0);
        RobotEvolutionDoor_SendClose(b, 0);
        a += 0x48;
        b += 0x14;
    }
    u8* prop = *(u8**)(p + 0xA4);
    u8* x = *(u8**)(prop + 0x9C);
    if (x != NULL) {
        u8* set = *(u8**)(x + 0x48);
        if (set != NULL) PropPlayAnim(prop, AnimSetFindClip(set, (s32)0xCD668510u), 0, TRUE);
    }
}

// 0x80091950
// Starts the round: ends it at once if the level exceeds the lab's limit, picks the round time and
// a random wobble direction, sets up the gauge texture/colour and the three slot textures.
void RobotEvolution_StartRound(u8* p) {
    if (*(s32*)(p + 0x354) > *(s32*)(p + 0x2A8)) {
        if ((*(VGetScoreFn*)(*(u8**)(p + 0x4) + 0x64))(p) > 0.0f) {
            GameFlowSignal((s32)kEventStart, 0, 0);
        } else {
            GameFlowSignal((s32)kEventLose, 0, 0);
        }
    }
    fn_80216C80(p + 0x2A8, *(s32*)(p + 0x354));
    *(f32*)(p + 0x800) = 0.011111111f * fn_802170E8(p + 0x2A8, *(s32*)(p + 0x354));
    if (RandomU32() & 1) *(f32*)(p + 0x800) = *(f32*)(p + 0x800) * -1.0f;
    s32 colorIdx = *(s32*)(p + 0x314);
    *(f32*)(p + 0x804) = 0.0f;
    u8* tex = (u8*)UITextureList_GetTexture(0xB0B94AB0u, *(s32*)(p + 0x318));
    *(u8**)(p + 0x358) = tex;
    *(s32*)(tex + 0x24) = *(s32*)(tex + 0x24) + 1;
    UIImage_SetTexture(0x7DBA57FFu, (BOOL)(intptr_t)*(u8**)(p + 0x358));
    UIElement_SetColor(0x7DBA57FFu, (BOOL)(intptr_t)(p + colorIdx * 0x10 + 0x234));
    for (s32 i = 0; i < 3; i++) {
        s32 idx = *(s32*)(p + i * 0x1C + 0x2C0);
        u8* t = (u8*)UITextureList_GetTexture(0xB0B94AB0u, *(s32*)(p + i * 0x1C + 0x2C4));
        u8* col = p + idx * 0x10;
        f32 c[4];
        c[0] = *(f32*)(col + 0x234);
        c[1] = *(f32*)(col + 0x238);
        c[2] = *(f32*)(col + 0x23C);
        c[3] = *(f32*)(col + 0x240);
        RobotEvolutionRobot_SetTexture(p + 0xA8 + i * 0x48, t, c, *(s32*)(p + 0x324) == i);
    }
}

}  // extern "C"
