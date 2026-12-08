// Drafts miss623: sphere sweep test (0x800B1AD0), spawn-slot pickers (0x800BC050, 0x800BC388),
// roaming-orb step (0x800BD064) and orb launch (0x800BD984).
#include <math.h>

#include "types.h"

extern "C" {
u32 RandomU32(void);                                                                          // 0x80143460
s32 Experiment_GetGrade(void* ray);                                                                  // 0x80070458

s32 MysticBrew_IsSpawnPointClear(u8* p, f32* pos);                                                             // 0x800BC704

void MysticBrew_RandomPowerUpOffset(f32* out, u8* ref);                                                         // 0x800BE148
void MysticBrewPowerUp_Launch(u8* obj, f32* pos, f32 radius);                                              // 0x800BD984

extern f32 lbl_80346EE0[];  // 0x80346EE0
extern f32 lbl_80346EF0[];  // 0x80346EF0

extern s32 lbl_80346F40[];  // 0x80346F40
extern s32 lbl_80346F50[];  // 0x80346F50
extern s32 lbl_80346F60[];  // 0x80346F60

extern f32 lbl_805FE230;  // 0x805FE230 (0.0)

}

extern "C" {

// 0x800BC388
// Same idea as MysticBrew_SpawnGhost for three groups of two slots (+0x150/+0x160/+0x158, flag +0x264):
// launches a free one at a random valid position with the radius from lbl_80346EF0, arms +0x3B4.
void MysticBrew_SpawnPowerUp(u8* p) {
    static const s32 kOffs[3] = {0x150, 0x160, 0x158};
    s32 idx = Experiment_GetGrade(p);
    s32 w0 = lbl_80346F40[idx];
    s32 w01 = w0 + lbl_80346F50[idx];
    s32 r = (s32)(RandomU32() % (u32)(lbl_80346F60[idx] + w01));
    s32 g;
    if (r < w0) g = 0;
    else if (r < w01) g = 1;
    else g = 2;
    u8* obj = NULL;
    for (s32 i = 0; i < 2; i++) {
        u8* cand = *(u8**)(p + kOffs[g] + i * 4);
        if (*(u8*)(cand + 0x264) == 0) {
            obj = cand;
            break;
        }
    }
    if (obj == NULL) return;
    f32 radius = lbl_80346EF0[idx];
    f32 pos[3];
    pos[2] = lbl_805FE230;
    pos[1] = lbl_805FE230;
    pos[0] = lbl_805FE230;
    for (s32 tries = 0; tries < 10; tries++) {
        f32 tmp[3];
        MysticBrew_RandomPowerUpOffset(tmp, (u8*)(*(f32**)(*(u8**)(p + 0x238) + 4)));
        pos[0] = tmp[0];
        pos[1] = tmp[1];
        pos[2] = tmp[2];
        if (MysticBrew_IsSpawnPointClear(p, pos) != 0) {
            MysticBrewPowerUp_Launch(obj, pos, radius);
            *(f32*)(p + 0x3B4) = lbl_80346EE0[idx];
            return;
        }
    }
}

}  // extern "C"
