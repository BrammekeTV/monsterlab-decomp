// Drafts miss443: aim-ray target/spark spawn (0x800893C4), camera-follow tracker (0x8009EC30),
// and the larger object routines 0x8009FE24, 0x800B387C, 0x800BAA84.
#include "game/clip_ring.h"
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                            // 0x80143460
s32   RaySceneTest(void* ray);                                    // 0x80070458

u8    fn_800B9A78(u8* p);                                         // 0x800B9A78
s32   fn_800B964C(u8* obj);                                       // 0x800B964C
void  fn_800B999C(u8* obj, s32 a, s32 b);                         // 0x800B999C
void  fn_800B990C(u8* obj, f32 a);                                // 0x800B990C
f32   fn_800B68B8(u8* p);                                         // 0x800B68B8
s32   fn_800B4070(u8* p, s32* out, f32 t);                               // 0x800B4070
f64   floor(f64 x);                                         // 0x8033ED6C (MSL floor)
void  GameFlowSignal(s32 id, s32 arg1, s32 arg2);                 // 0x8000C7F4
void  StickRead(s32 channel, f32* x, f32* y);                     // 0x80147704
BOOL  fn_80147554(s32 button);                                    // 0x80147554
u8*   fn_80073454(void);                                          // 0x80073454 (camera/frustum block)
void  ScreenPointToWorldAtPoint(f32* out, u8* cam, f32* pt, f32* a, f32* b, f32 x, f32 y);   // 0x80073F58 (only f1, f2 are read)
void  ExperimentHudSetTwoDigitCounter(u8* p, s32 a);                                  // 0x800715B8
void  fn_800716D0(u8* p, u32 a);                                  // 0x800716D0
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                           // 0x800712BC
void  fn_80070FAC(u8* p, f32 v);                                  // 0x80070FAC
void  MysticBrew_UpdateObjects(u8* p, f32 dt);                                 // 0x800BB658
s32   MysticBrew_SpawnGhost(u8* p);                                         // 0x800BC050
void  MysticBrew_SpawnPowerUp(u8* p);                                         // 0x800BC388
s32   MysticBrew_IsSpawnPointClear(u8* p, f32* out);                               // 0x800BC704
void  fn_800BD3D4(u8* self, u8* other);                           // 0x800BD3D4
void  MysticBrewPowerUp_Launch(u8* obj, f32* pos, f32 v);                      // 0x800BD984
void  fn_800BE148(f32* out, u8* a);                               // 0x800BE148
void  MysticBrewProjectile_LaunchAimed(u8* obj, f32* a, f32* b);                       // 0x800BE5EC
void  fn_800BF878(u8* p, f32 a);                                  // 0x800BF878
void  fn_800C0660(u8* p, f32* pos);                               // 0x800C0660

extern f32 lbl_80346208[];                // 0x80346208
extern f32 lbl_80346218[];                // 0x80346218
extern f32 lbl_803460E8[];                // 0x803460E8
extern f32 lbl_80346148[];                // 0x80346148
extern f32 lbl_80346158[];                // 0x80346158
extern f32 lbl_803461A8[];                // 0x803461A8
extern f32 lbl_803461B8[];                // 0x803461B8
extern f32 lbl_803460F8[];                // 0x803460F8
extern f32 lbl_80346168[];                // 0x80346168
extern f32 lbl_80346178[];                // 0x80346178
extern f32 lbl_803461C8[];                // 0x803461C8
extern f32 lbl_803461D8[];                // 0x803461D8
extern f32 lbl_80346108[];                // 0x80346108
extern f32 lbl_80346188[];                // 0x80346188
extern f32 lbl_80346198[];                // 0x80346198
extern f32 lbl_803461E8[];                // 0x803461E8
extern f32 lbl_803461F8[];                // 0x803461F8
extern f32 lbl_80346D50[];          // 0x80346D50
extern f32 lbl_80346ED0[];          // 0x80346ED0
extern f32 lbl_80346F00[];          // 0x80346F00
extern f32 lbl_80346F10[];          // 0x80346F10
extern s32 gScreenWidth;            // 0x805F9388
extern s32 gScreenHeight;           // 0x805F938C

extern u8  lbl_803C4298[];          // 0x803C4298

}

extern "C" {

// Clamped scene level (0..3) from the RaySceneTest getter.
static s32 SceneLevel() {
    s32 v = RaySceneTest(NULL);
    if (v < 0) v = 0;
    else if (v > 3) v = 3;
    return v;
}

// Uniform random in [0, 1).
static f32 RandUnit() {
    return 2.3283064e-10f * (f32)RandomU32();
}

// 0x800B387C
// Picks a new slot for the animation record `arg1` (records are 0x14 bytes apart from arg0): by
// the current record kind (0/1/2) it re-rolls two random timer values at +0xB0/+0xB4 from
// difficulty tables, then chooses a free slot (flag +0x160 per slot) at random, avoiding the
// slot returned by fn_800B4070, and updates the slot index at +0xAC.
void fn_800B387C(u8* arg0, s32 arg1) {
    s32 chosen = 0;                  // r27
    f32 a = lbl_80346208[SceneLevel()];
    f32 sum = a + lbl_80346218[SceneLevel()];
    s32 half = (s32)(f32)floor((f64)(50.0f / sum));    // r29
    s32 slots = half * 2 + 1;                                // r26
    u8* rec = arg0 + arg1 * 0x14;                            // r30
    u8* obj = *(u8**)(rec + 0xa8);
    if (obj == NULL) return;

    s32 kind = fn_800B964C(obj);
    if (kind >= 0 && kind <= 2) {
        const f32* cmp;
        const f32* lo0; const f32* hi0;
        const f32* lo1; const f32* hi1;
        if (kind == 0) {
            cmp = lbl_803460E8; lo0 = lbl_80346148; hi0 = lbl_80346158; lo1 = lbl_803461A8; hi1 = lbl_803461B8;
        } else if (kind == 1) {
            cmp = lbl_803460F8; lo0 = lbl_80346168; hi0 = lbl_80346178; lo1 = lbl_803461C8; hi1 = lbl_803461D8;
        } else {
            cmp = lbl_80346108; lo0 = lbl_80346188; hi0 = lbl_80346198; lo1 = lbl_803461E8; hi1 = lbl_803461F8;
        }
        s32 i = SceneLevel();
        f32 chance = 0.0f + 0.99f * RandUnit();
        fn_800B999C(*(u8**)(rec + 0xa8), chance < cmp[i], 0);
        i = SceneLevel();
        s32 j = SceneLevel();
        f32 hi = hi0[j];
        f32 lo = lo0[i];
        *(f32*)(arg0 + arg1 * 0x14 + 0xb0) = lo + ((hi - lo) * RandUnit());
        i = SceneLevel();
        j = SceneLevel();
        hi = hi1[j];
        lo = lo1[i];
        *(f32*)(arg0 + arg1 * 0x14 + 0xb4) = lo + ((hi - lo) * RandUnit());
    }

    if (fn_800B9A78(*(u8**)(rec + 0xa8)) != 0 || fn_800B964C(*(u8**)(rec + 0xa8)) == 1) {
        s32 sp8 = 0;
        f32 t = fn_800B68B8(*(u8**)(arg0 + 0x94));   // f1 is passed straight through to fn_800B4070
        s32 have = fn_800B4070(arg0, &sp8, t);
        if (have != 0) sp8 += half;
        s32 freeCount = 0;
        for (s32 i = 0; i < slots; i++) {
            if (*(s32*)(arg0 + i * 4 + 0x160) == 0) {
                if (fn_800B964C(*(u8**)(rec + 0xa8)) == 0) {
                    if (have == 0 || sp8 != i) freeCount++;
                } else {
                    freeCount++;
                }
            }
        }
        s32 done = 0;
        if (freeCount <= 0) {
            done = 1;
            chosen = *(s32*)(rec + 0xac);
        }
        while (done == 0) {
            chosen = (s32)(RandomU32() % (u32)slots);
            if (*(s32*)(arg0 + chosen * 4 + 0x160) == 0) {
                done = 1;
                if (fn_800B964C(*(u8**)(rec + 0xa8)) == 0 && have != 0 && chosen == sp8) done = 0;
            }
        }
        *(s32*)(arg0 + *(s32*)(rec + 0xac) * 4 + 0x160) = 0;
        *(s32*)(rec + 0xac) = chosen;
        *(s32*)(arg0 + chosen * 4 + 0x160) = 1;
        s32 rel = *(s32*)(rec + 0xac) - half;
        f32 lv = lbl_80346208[SceneLevel()];
        lv += lbl_80346218[SceneLevel()];
        fn_800B990C(*(u8**)(rec + 0xa8), 0.011111111f * ((f32)rel * lv));
    }
}

// Finds the first of the 0x32 slot pointers at +0x170 whose state (+0x290) is not 2..5.
static u8* FindIdleSlot(u8* arg0) {
    for (s32 i = 0; i < 0x32; i++) {
        u8* e = *(u8**)(arg0 + 0x170 + i * 4);
        if ((u32)(*(s32*)(e + 0x290) - 2) > 3u) return e;
    }
    return NULL;
}

// 0x800BAA84
// Per-frame update of the aiming/targeting object: counts the timers (+0x90, +0x3AC..+0x3B8)
// down, signals win / out-of-time when the main timer runs out, projects the aim point to the
// screen, reads the stick to nudge the target, fires a shot on the buttons, places the crosshair
// widget at +0x478, and re-arms the three spawn timers when they expire.
void MysticBrew_UpdateGame(u8* arg0, f32 dt) {
    typedef f32  (*VFnTimer)(u8*);
    typedef void (*VFnNotify)(u8*, s32);

    f32 t90 = *(f32*)(arg0 + 0x90) - dt;
    *(f32*)(arg0 + 0x90) = t90;
    *(f32*)(arg0 + 0x3b0) = *(f32*)(arg0 + 0x3b0) - dt;
    *(f32*)(arg0 + 0x3ac) = *(f32*)(arg0 + 0x3ac) - dt;
    *(f32*)(arg0 + 0x3b4) = *(f32*)(arg0 + 0x3b4) - dt;
    *(f32*)(arg0 + 0x3b8) = *(f32*)(arg0 + 0x3b8) - dt;
    if (t90 <= 0.0f) {
        if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) > 0.0f) GameFlowSignal((s32)0xC608C842, 0, 0);   // won
        else                                                          GameFlowSignal(0x117741C3, 0, 0);          // out of time
    }
    if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) <= 0.0f) {
        if ((*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) > 0.0f) GameFlowSignal((s32)0xC608C842, 0, 0);
        else                                                          GameFlowSignal(0x117741C3, 0, 0);
    }
    fn_800BF878(*(u8**)(arg0 + 0x238), dt * lbl_80346D50[RaySceneTest(NULL)]);

    f32 ray[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };   // 0x184..0x198: ray points
    u8* cam = fn_80073454();
    f32 halfW = 0.5f * (f32)gScreenWidth;
    f32 halfH = 0.5f * (f32)gScreenHeight;
    u8* target = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
    f32 sx = *(f32*)(arg0 + 0x46c) * *(f32*)(arg0 + 0x44c);
    f32 sy = *(f32*)(arg0 + 0x470) * *(f32*)(arg0 + 0x450);
    f32 pt[3];                       // 0x154..0x15c
    pt[0] = *(f32*)(target + 0x0);
    pt[1] = *(f32*)(target + 0x4);
    pt[2] = *(f32*)(target + 0x8);
    f32 hit[3];                      // 0x160..0x168
    ScreenPointToWorldAtPoint(hit, cam, pt, &ray[3], &ray[0], halfW + (halfW * sx), halfH + (halfH * sy));
    *(f32*)(arg0 + 0x47c) = hit[0];
    *(f32*)(arg0 + 0x480) = hit[1];
    *(f32*)(arg0 + 0x484) = hit[2];

    f32 stickX = 0.0f;               // 0x10
    f32 stickY = 0.0f;               // 0xc
    StickRead(*(s32*)(lbl_803C4298 + 0x38) * 16 + 0xe, &stickX, &stickY);
    if (fabsf(stickY) >= 0.2f || fabsf(stickX) >= 0.2f) {
        u8* tp = *(u8**)(*(u8**)(arg0 + 0x238) + 0x4);
        f32 np[3];                   // 0x178..0x180
        np[0] = *(f32*)(tp + 0x0) + stickX;
        np[1] = *(f32*)(tp + 0x4) + 0.0f;
        np[2] = *(f32*)(tp + 0x8) + stickY;
        fn_800C0660(arg0 + 0x240, np);
    }

    s32 pad = *(s32*)(lbl_803C4298 + 0x38);
    if (fn_80147554(pad * 16 + 0x1039) != 0 || fn_80147554(pad * 16 + 0x108a) != 0) {
        if (*(s32*)(arg0 + 0x488) > 0) {
            u8* idle = FindIdleSlot(arg0);
            if (idle != NULL) {
                f32 b[3] = { ray[0], ray[1], ray[2] };   // 0xd4 (copy of 0x130..)
                f32 a[3] = { ray[3], ray[4], ray[5] };   // 0xc8
                MysticBrewProjectile_LaunchAimed(idle, a, b);
                s32 left = *(s32*)(arg0 + 0x488) - 1;
                *(s32*)(arg0 + 0x488) = left;
                ExperimentHudSetTwoDigitCounter(arg0, left);
                fn_800716D0(arg0, *(s32*)(arg0 + 0x488) > 0);
                u8* w = *(u8**)(arg0 + 0x478);
                if (w != NULL) {
                    // Rewrite the widget's 4-float colour (+0x80) with alpha 1 while shots remain.
                    f32 c3 = (*(s32*)(arg0 + 0x488) > 0) ? 1.0f : 0.0f;
                    *(f32*)(w + 0x8c) = c3;
                    w = *(u8**)(arg0 + 0x478);
                    (*(VFnNotify*)(*(u8**)(w + 0x138) + 0x2c))(w, 0x38);
                }
            }
        }
    }

    if (*(s32*)(arg0 + 0x488) > 0) {
        u8* w = *(u8**)(arg0 + 0x478);
        f32 hw = *(f32*)(w + 0x74) / 2.0f;
        f32 hh = *(f32*)(w + 0x78) / 2.0f;
        f32 px = halfW + (halfW * sx);
        f32 py = halfH + (halfH * sy);
        *(f32*)(w + 0x68) = px - hw;
        *(f32*)(w + 0x6c) = py - hh;
        *(f32*)(w + 0x70) = 1.0f;
        w = *(u8**)(arg0 + 0x478);
        (*(VFnNotify*)(*(u8**)(w + 0x138) + 0x2c))(w, 0x38);
    }

    f32 t = *(f32*)(arg0 + 0x90);
    ExperimentHudSetCountdown(arg0, (s32)lrintf(t), t < 10.0f);
    fn_80070FAC(arg0, (*(VFnTimer*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0) / 100.0f);
    MysticBrew_UpdateObjects(arg0, dt);

    if (*(f32*)(arg0 + 0x3b0) <= 0.0f) {
        // Best (largest +0x268) of the 18 candidate objects at +0x94 whose state byte (+0x298) is 1.
        u8* best = NULL;
        f32 bestVal = 0.0f;
        for (s32 i = 0; i < 18; i++) {
            u8* e = *(u8**)(arg0 + 0x94 + i * 4);
            if (*(u8*)(e + 0x298) == 1) {
                f32 v = *(f32*)(e + 0x268);
                if (v > bestVal) {
                    bestVal = v;
                    best = e;
                }
            }
        }
        if (best != NULL) {
            u8* idle = FindIdleSlot(arg0);
            fn_800BD3D4(best, idle);
            *(f32*)(arg0 + 0x3b0) = 5.0f * lbl_80346ED0[RaySceneTest(NULL)];
        }
    }
    if (*(f32*)(arg0 + 0x3ac) <= 0.0f) MysticBrew_SpawnGhost(arg0);
    if (*(f32*)(arg0 + 0x3b4) <= 0.0f) MysticBrew_SpawnPowerUp(arg0);
    if (*(f32*)(arg0 + 0x3b8) <= 0.0f) {
        s32 lvl = RaySceneTest(NULL);
        for (s32 k = 0; k < 2; k++) {
            u8* obj = *(u8**)(arg0 + 0x168 + k * 4);
            if (*(u8*)(obj + 0x264) == 0) {
                f32 pos[3] = { 0.0f, 0.0f, 0.0f };   // 0x80..0x88
                f32 v = lbl_80346F10[lvl];
                s32 ok = 0;
                for (s32 tries = 0; tries < 10; tries++) {
                    f32 cand[3];
                    fn_800BE148(cand, *(u8**)(*(u8**)(arg0 + 0x238) + 0x4));
                    pos[0] = cand[0];
                    pos[1] = cand[1];
                    pos[2] = cand[2];
                    if (MysticBrew_IsSpawnPointClear(arg0, pos) != 0) {
                        MysticBrewPowerUp_Launch(obj, pos, v);
                        ok = 1;
                        break;
                    }
                }
                if (ok != 0) *(f32*)(arg0 + 0x3b8) = lbl_80346F00[lvl];
                break;
            }
        }
    }
}

}  // extern "C"
