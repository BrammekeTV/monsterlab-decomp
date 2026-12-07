// Drafts miss443: aim-ray target/spark spawn (0x800893C4), camera-follow tracker (0x8009EC30),
// and the larger object routines 0x8009FE24, 0x800B387C, 0x800BAA84.
#include "game/clip_ring.h"
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
u32   RandomU32(void);                                            // 0x80143460
s32   Experiment_GetGrade(void* ray);                                    // 0x80070458

u32    fn_800B9A78(u8* p);                                         // 0x800B9A78
s32   fn_800B964C(u8* obj);                                       // 0x800B964C
void  fn_800B999C(u8* obj, s32 a, s32 b);                         // 0x800B999C
void  fn_800B990C(u8* obj, f32 a);                                // 0x800B990C
f32   fn_800B68B8(u8* p);                                         // 0x800B68B8
s32   ArmWrestle_CountHoldSteps(u8* p, s32* out, f32 t);                               // 0x800B4070
f64   floor(f64 x);                                         // 0x8033ED6C (MSL floor)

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

}

extern "C" {

// Clamped scene level (0..3) from the Experiment_GetGrade getter.
static s32 SceneLevel() {
    s32 v = Experiment_GetGrade(NULL);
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
// slot returned by ArmWrestle_CountHoldSteps, and updates the slot index at +0xAC.
void ArmWrestle_PickHoldSlot(u8* arg0, s32 arg1) {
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
        f32 t = fn_800B68B8(*(u8**)(arg0 + 0x94));   // f1 is passed straight through to ArmWrestle_CountHoldSteps
        s32 have = ArmWrestle_CountHoldSteps(arg0, &sp8, t);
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

}  // extern "C"
