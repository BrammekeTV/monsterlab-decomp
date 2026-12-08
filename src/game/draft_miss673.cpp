// Experiment-station helpers in 0x8008xxxx-0x8009xxxx (series sum, nearest-target search, meter / sound updates).
#include "types.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   Experiment_GetGrade(void* ray);                                   // 0x80070458 (ignores its argument)

void  UISetProgress(void* obj, f32 t);
void* UIWidgetFindChild(void* widget, u32 hash);                 // 0x80199AEC

void* ExperimentHud_FindWidget(void);                                         // 0x80070F4C
void  ReactorFastener_GetLocatorPos(u8* out, u8* obj);                            // 0x80097BCC
s32   FrameFx_StartEffect(void* p, s32 a, s32 b, void* c);              // 0x8016195C
void  FrameFx_RequestStop(u8* p, s32 h);                                 // 0x80162990
f64   fn_8033F1F4(f64 x);                                        // 0x8033F1F4 (MSL acos)

extern f32 lbl_805FDB28;   // 0x805FDB28
extern f32 lbl_805FDB38;   // 0x805FDB38
extern f32 lbl_805FDB64;   // 0x805FDB64
extern f32 lbl_805FDB78;   // 0x805FDB78

extern f32 lbl_805FDB84;   // 0x805FDB84

extern f32 lbl_805FDD18;   // 0x805FDD18

extern f32 lbl_805FDD24;   // 0x805FDD24
extern f32 lbl_805FDD50;   // 0x805FDD50
extern f32 lbl_805FDD54;   // 0x805FDD54

extern f32 lbl_803462D8[];  // 0x803462D8
extern f32 lbl_803462E8[];  // 0x803462E8
extern f32 lbl_80346308[];  // 0x80346308

extern u8  gFrameFx[];  // 0x8040E5F0 (frame effects object)
}

static const u32 kHashAstralRiftMeter = 0xEB3D5086u;  // "astral_rift_meter"

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

extern "C" {

// 0x800964AC
// Returns the live candidate (slot list at +0x9C, count at +0x1B4) whose direction from ReactorFastener_GetLocatorPos is
// closest to straight up (smallest angle); skips +0x1D8 and, when mode != 0, +0x1DC.
u8* ReactorLeak_FindTopFastener(u8* p, s32 mode) {
    f32 zero = lbl_805FDB28;
    f32 one = lbl_805FDB64;
    f32 upX = zero;
    f32 upY = one;
    f32 best = lbl_805FDB78;
    u8* found = NULL;
    for (s32 i = 0; i < *(s32*)(p + 0x1B4); i++) {
        u8* cand = *(u8**)(p + i * 4 + 0x9C);
        s32 ok = 0;
        if (*(u8*)(cand + 0x26E) != 0 && *(u8*)(cand + 0x26C) > 0 && cand != *(u8**)(p + 0x1D8)) {
            ok = 1;
        }
        if (mode != 0 && cand == *(u8**)(p + 0x1DC)) ok = 0;
        if (ok != 0) {
            f32 v[3];
            ReactorFastener_GetLocatorPos((u8*)v, cand);
            f32 dot = v[2] * upX + (v[0] * upX + v[1] * upY);
            f32 lenA = SqrtGuard(v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]));
            f32 sq = upX * upX;
            f32 lenB = SqrtGuard(sq + (sq + upY * upY));
            f32 prod = lenA * lenB;
            f32 ang;
            if (prod <= zero) {
                ang = zero;
            } else {
                f32 c = dot / prod;
                if (c < lbl_805FDB38) c = lbl_805FDB38;
                else if (c > one) c = one;
                ang = lbl_805FDB84 * (f32)fn_8033F1F4((f64)c);
            }
            if (ang < best) {
                found = cand;
                best = ang;
            }
        }
    }
    return found;
}

// 0x8009CE40
// Timer/meter update for the experiment station: +0x3EC is a countdown (negative = idle), +0x3E8 the meter.
// While the countdown is running the meter drains and the effect handle (+0x400) is released at the end;
// otherwise a held button (+0x3B4) with a non-empty meter starts the countdown, sound and screen effect.
// The meter is shown on the astral_rift_meter widget.
void AstralAvatar_UpdateRiftMeter(u8* p, f32 dt) {
    f32 zero = lbl_805FDD18;
    if (*(f32*)(p + 0x3EC) >= zero) {
        s32 held = 0;
        if (*(u8*)(p + 0x3B4) != 0) {
            f32 t = *(f32*)(p + 0x3B8);
            if (t > zero) *(f32*)(p + 0x32C) = t;
        }
        if (*(u8*)(p + 0x3B4) != 0) held = 1;
        if (held != 0 || *(f32*)(p + 0x3E8) <= lbl_805FDD18) {
            *(f32*)(p + 0x3EC) = lbl_805FDD24;
        } else {
            f32 lim;
            f32 v;
            f32 out;
            *(f32*)(p + 0x3EC) = *(f32*)(p + 0x3EC) - dt;
            lim = lbl_803462E8[Experiment_GetGrade(p)];
            out = lbl_805FDD18;
            v = *(f32*)(p + 0x3E8) + -dt;
            if (out < lim) {
                if (v >= out) {
                    if (v > lim) v = lim;
                    out = v;
                }
            } else {
                if (v >= lim) {
                    if (v > out) v = out;
                    lim = v;
                }
                out = lim;
            }
            *(f32*)(p + 0x3E8) = out;
        }
        if (*(f32*)(p + 0x3EC) < lbl_805FDD18) {
            PlayExperimentSound(NULL, 0x3925C988u, 0);
            s32 h = *(s32*)(p + 0x400);
            if (h != 0) {
                FrameFx_RequestStop(gFrameFx, h);
                *(s32*)(p + 0x400) = 0;
            }
        }
    } else {
        s32 held = 0;
        if (*(u8*)(p + 0x3B4) != 0) {
            f32 t = *(f32*)(p + 0x3B8);
            if (t > zero) *(f32*)(p + 0x32C) = t;
        }
        if (*(u8*)(p + 0x3B4) != 0) held = 1;
        if (held != 0 && *(f32*)(p + 0x3E8) > lbl_805FDD18) {
            f32 fx[10];
            *(f32*)(p + 0x3EC) = lbl_803462D8[Experiment_GetGrade(p)];
            PlayExperimentSound(NULL, 0x3925C988u, 0);
            fx[4] = lbl_805FDD50;
            fx[5] = lbl_805FDD54;
            fx[0] = lbl_805FDD24;
            fx[1] = lbl_805FDD24;
            fx[2] = lbl_805FDD24;
            fx[3] = lbl_805FDD24;
            fx[6] = lbl_805FDD24;
            fx[7] = lbl_805FDD24;
            fx[8] = lbl_805FDD24;
            fx[9] = lbl_805FDD24;
            *(s32*)(p + 0x400) = FrameFx_StartEffect(gFrameFx, 0xF, 0, &fx[4]);
        } else {
            f32 lim;
            f32 v;
            f32 out;
            f32 step = dt * lbl_80346308[Experiment_GetGrade(p)];
            out = lbl_805FDD18;
            v = *(f32*)(p + 0x3E8) + step;
            lim = lbl_803462E8[Experiment_GetGrade(NULL)];  // r3 leftover
            if (out < lim) {
                if (v >= out) {
                    if (v > lim) v = lim;
                    out = v;
                }
            } else {
                if (v >= lim) {
                    if (v > out) v = out;
                    lim = v;
                }
                out = lim;
            }
            *(f32*)(p + 0x3E8) = out;
        }
    }
    void* w = ExperimentHud_FindWidget();
    if (w != NULL) {
        UISetProgress(UIWidgetFindChild(w, kHashAstralRiftMeter), *(f32*)(p + 0x3E8));
    }
}

}  // extern "C"
