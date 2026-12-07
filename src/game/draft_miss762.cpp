// Drafts miss762: hard cases skipped earlier (jump tables, tail calls, float-heavy bodies).
#include <math.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);   // 0x801BA190
void  GameFlowSignal(s32 id, s32 a, s32 b);                     // 0x8000C7F4

s32   Experiment_GetGrade(void* ray);                                  // 0x80070458 (ignores its argument)

void  fn_800712B4(void);                                        // 0x800712B4
void  fn_800712B8(void);                                        // 0x800712B8

void  Stitching_Flicker_Update(u8* p, f32 x);                                // 0x800CFDCC
void* Stitching_FindCamera(void);                                        // 0x800CF71C
void  fn_80146180(void* quat, const Vec3* axis, f32 angle);     // 0x80146180 (rotate quat about axis)

extern f32 lbl_80347290[];      // 0x80347290
extern u8  gScriptCtx[];      // 0x803C4298 (+0x4/+0x8: objects with vtables, +0x38: pad channel)

extern f32 lbl_805FE558;        // 0x805FE558 (0.0)
extern f32 lbl_805FE594;        // 0x805FE594 (-70.0)
extern f32 lbl_805FE598;        // 0x805FE598 (1.0)
extern f32 lbl_805FE5A4;        // 0x805FE5A4 (0.2)

extern f32 lbl_805FF6F8;       // 0x805FF6F8 (1.0)

extern u8* gSgMem;       // 0x805FB608 (heap object: slot +0 = alloc)

int   SysSprintf(char* buf, const char* fmt, ...);              // 0x80142EF8

BOOL  PadButtonHeld(s32 button);                                // 0x801474EC
BOOL  PadButtonPressedEdge(s32 button);                                  // 0x80147554
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x80209E70
void* MemAllocCounted(s32 n);                                       // 0x801D40E0
void* AudioListeners_Reset(void* v);                                     // 0x80209814
void  FloatStoreClamped(u8* p, f32 v);                                // 0x80070FAC
void  ArmWrestleCodeList_Update(u8* p, f32 dt);                               // 0x800B59E8
void  fn_800B5B20(u8* p, f32 v);                                // 0x800B5B20
void  fn_800B5B30(u8* p);                                       // 0x800B5B30
f32   fn_800B5B44(u8* p);                                       // 0x800B5B44
s32   fn_800B5B4C(u8* p);                                       // 0x800B5B4C
void* ArmWrestleCodeList_BuildText(u8* p);                                       // 0x800B5B54
void  fn_800B6510(u8* p, f32 a, f32 b);                         // 0x800B6510
void  fn_800B6598(u8* p, f32 a, f32 b);                         // 0x800B6598
s32   fn_800B66D0(u8* p);                                       // 0x800B66D0
s32   fn_800B6848(u8* p);                                       // 0x800B6848
void  fn_800B68C0(u8* p, s32 mode, f32 a, f32 b);               // 0x800B68C0
void  ArmWrestleArm_ChargeGauge2(u8* p, f32 unused, f32 scale);                // 0x800B71B0
void  ArmWrestleArm_ChargeGauge1(u8* p, f32 unused, f32 scale);                // 0x800B7228
void  ArmWrestleArm_DrainGauge2(u8* p, f32 scale);                            // 0x800B72A0
void  ArmWrestleArm_DrainGauge1(u8* p, f32 scale);                            // 0x800B7310
f32   ArmWrestleArm_AddGaugeTotal2(u8* p, f32 a, f32 b);                         // 0x800B7400
f32   ArmWrestleArm_AddGaugeTotal1(u8* p, f32 a, f32 b);                         // 0x800B7414
s32   fn_800B964C(u8* obj);                                     // 0x800B964C
void  fn_800B999C(u8* obj, s32 a, s32 b);                       // 0x800B999C
void  fn_800712B4(void);                                        // 0x800712B4
void  fn_800712B8(void);                                        // 0x800712B8

extern f32 lbl_803462B8[];     // 0x803462B8
extern f32 lbl_80346088[];     // 0x80346088
extern f32 lbl_80346298[];     // 0x80346298
extern f32 lbl_803462A8[];     // 0x803462A8
extern f32 lbl_80346228[];     // 0x80346228
extern f32 lbl_80346238[];     // 0x80346238
extern f32 lbl_80346058[];     // 0x80346058
extern f32 lbl_805FE108;       // 0x805FE108 (0.0)
extern f32 lbl_805FE114;       // 0x805FE114 (0.5)
extern f32 lbl_805FE118;       // 0x805FE118 (100.0)
extern f32 lbl_805FE11C;       // 0x805FE11C (1.0)
extern f32 lbl_805FE160;       // 0x805FE160 (15.0)
extern f32 lbl_805FE164;       // 0x805FE164 (2.0)
extern f32 lbl_805FE168;       // 0x805FE168 (0.25)
extern f32 lbl_805FE16C;       // 0x805FE16C (20.0)
extern void* gVoiceSfxHandle;     // 0x805FBBAC (voice SFX handle)

}

extern "C" {

// 0x800CF2F8
// Per-frame step of a camera-attached effect: pushes the scale/offset through the vtable of the
// block at +0x3020, moves the level objects (gScriptCtx +4/+8), sets the effect record's position
// (+0x58) and rotation (+0x64), advances the timer at +0x8C and signals the game flow after 0.2 s.
void Stitching_UpdateSuccess(u8* arg0, f32 dt) {
    typedef void (*VFnF)(void* self, f32 v);
    typedef void (*VFnOut)(f32* out, void* self);
    typedef void (*VFnP2)(void* self, f32* a, f32* b);
    typedef void (*VFnP1)(void* self, f32* a);

    f32 pos[3];
    f32 off[3];
    f32 quat[4];
    f32 axis[3];
    void* blk = arg0 + 0x3020;

    (*(VFnF*)(*(u8**)(arg0 + 0x30F4) + 0x1C))(blk, dt * lbl_80347290[Experiment_GetGrade(0)]);
    pos[0] = lbl_805FE558;
    pos[1] = lbl_805FE594;
    pos[2] = lbl_805FE558;
    (*(VFnF*)(*(u8**)(arg0 + 0x30F4) + 0x20))(blk, lbl_805FE558);
    (*(VFnOut*)(*(u8**)(arg0 + 0x30F4) + 0x24))(off, blk);
    pos[0] = pos[0] + off[0];
    pos[1] = pos[1] + off[1];
    pos[2] = pos[2] + off[2];

    void* o4 = *(void**)(gScriptCtx + 0x4);
    (*(VFnP2*)(*(u8**)o4 + 0x2C))(o4, pos, off);
    o4 = *(void**)(gScriptCtx + 0x4);
    (*(VFnP1*)(*(u8**)o4 + 0x1C))(o4, pos);
    void* o8 = *(void**)(gScriptCtx + 0x8);
    (*(VFnF*)(*(u8**)o8 + 0x98))(o8, lbl_805FE558);
    Stitching_Flicker_Update(arg0 + 0x90, dt);

    u8* rec = (u8*)Stitching_FindCamera();
    quat[0] = lbl_805FE558;
    quat[1] = lbl_805FE558;
    quat[2] = lbl_805FE558;
    quat[3] = lbl_805FE598;
    axis[0] = lbl_805FE558;
    axis[1] = lbl_805FE598;
    axis[2] = lbl_805FE558;
    fn_80146180(quat, (const Vec3*)axis, *(f32*)(arg0 + 0xA0));
    *(f32*)(rec + 0x58) = pos[0];
    *(f32*)(rec + 0x5C) = pos[1];
    *(f32*)(rec + 0x60) = pos[2];
    *(f32*)(rec + 0x64) = quat[0];
    *(f32*)(rec + 0x68) = quat[1];
    *(f32*)(rec + 0x6C) = quat[2];
    *(f32*)(rec + 0x70) = quat[3];

    f32 t = *(f32*)(arg0 + 0x8C) + dt;
    *(f32*)(arg0 + 0x8C) = t;
    if (t >= lbl_805FE5A4) {
        GameFlowSignal((s32)0x88C6E941, 0, 0);
    }
}

// Clamps the Experiment_GetGrade result to the 0..3 table range.
static s32 ClampIdx3(s32 v) {
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

// Makes sure the shared voice SFX handle exists.
static void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = AudioListeners_Reset(h);
        gVoiceSfxHandle = h;
    }
}

// Stops every active object in the five 0x14-byte slots at +0xA8 (state 2) and clears its timer at +0xB0.
static void ClearPowerupSlots(u8* p) {
    f32 zero = lbl_805FE108;
    u8* s = p;
    for (s32 i = 0; i < 5; i++) {
        u8* o = *(u8**)(s + 0xA8);
        if (o != NULL && fn_800B964C(o) == 2) {
            *(f32*)(s + 0xB0) = zero;
            fn_800B999C(*(u8**)(s + 0xA8), 0, 0);
        }
        s += 0x14;
    }
}

// 0x800B49B8
// Per-frame update of the shake / cyclic-motion minigame state in arg0: ages the six timers,
// turns a spike (Wii remote button 0x1039 / Nunchuk 0x103B or a recognized gesture) into a hit
// on the object at +0x94, applies the score changes and wind/shake feedback for each state of
// that object, formats the two cyclic-motion debug lines and runs the power-up (+0x620) result
// handling (succeed = state 3, failed = state 4).
void WiiMoteCheckSpike(u8* arg0, f32 dt) {
    s32 hitA = 0;
    s32 hitB = 0;
    u8* obj;

    *(s32*)(arg0 + 0x614) = *(s32*)(arg0 + 0x618);
    ArmWrestleCodeList_Update(arg0 + 0x620, dt);
    *(f32*)(arg0 + 0xA18) = *(f32*)(arg0 + 0xA18) + dt;
    *(f32*)(arg0 + 0xA20) = *(f32*)(arg0 + 0xA20) + dt;
    *(f32*)(arg0 + 0xA1C) = *(f32*)(arg0 + 0xA1C) + dt;
    *(f32*)(arg0 + 0x994) = *(f32*)(arg0 + 0x994) + dt;
    *(f32*)(arg0 + 0xA24) = *(f32*)(arg0 + 0xA24) + dt;
    *(f32*)(arg0 + 0xA28) = *(f32*)(arg0 + 0xA28) + dt;

    obj = *(u8**)(arg0 + 0x94);
    if (fn_800B6848(obj) != 3) {
        // Wii remote spike
        if (*(u8*)(arg0 + 0x33C) != 0) {
            f32 v = *(f32*)(arg0 + 0x340);
            if (v > lbl_805FE108) *(f32*)(arg0 + 0x2B4) = v;
        }
        s32 spike = 0;
        if (*(u8*)(arg0 + 0x33C) != 0 || PadButtonPressedEdge(*(s32*)(gScriptCtx + 0x38) * 16 + 0x1039) != 0) {
            spike = 1;
        }
        if (spike != 0) {
            *(f32*)(arg0 + 0x680) = lbl_805FE114;
            SysSprintf((char*)(arg0 + 0x684), "WiiMote: Spike Motion Detected!");
            f32 rate = lbl_805FE160 / dt;
            fn_800B68C0(*(u8**)(arg0 + 0x94), 2, rate, dt);
            ArmWrestleArm_ChargeGauge2(*(u8**)(arg0 + 0x94), rate, dt);
            *(s32*)(arg0 + 0x618) = 0;
            hitA = 1;
        }
        // Nunchuk spike
        if (*(u8*)(arg0 + 0x4F0) != 0) {
            f32 v = *(f32*)(arg0 + 0x4F4);
            if (v > lbl_805FE108) *(f32*)(arg0 + 0x468) = v;
        }
        spike = 0;
        if (*(u8*)(arg0 + 0x4F0) != 0 || PadButtonPressedEdge(*(s32*)(gScriptCtx + 0x38) * 16 + 0x103B) != 0) {
            spike = 1;
        }
        if (spike != 0) {
            *(f32*)(arg0 + 0x788) = lbl_805FE114;
            SysSprintf((char*)(arg0 + 0x78C), "Nunchuk: Spike Motion Detected!");
            f32 rate = lbl_805FE160 / dt;
            fn_800B68C0(*(u8**)(arg0 + 0x94), 1, rate, dt);
            ArmWrestleArm_ChargeGauge1(*(u8**)(arg0 + 0x94), rate, dt);
            hitB = 1;
            *(s32*)(arg0 + 0x618) = 1;
        }
    }

    if (*(s32*)(arg0 + 0x618) != *(s32*)(arg0 + 0x614)) {
        if (fn_800B66D0(*(u8**)(arg0 + 0x94)) == 0) {
            s32 i = ClampIdx3(Experiment_GetGrade(0));
            *(f32*)(arg0 + 0x67C) = *(f32*)(arg0 + 0x67C) + lbl_803462B8[i];
            fn_800712B8();
            fn_800B6510(*(u8**)(arg0 + 0x94), dt, lbl_805FE108);
            EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, 0x8D10DAEBu, 0, 0, 1, 0);
        }
    }
    if (hitA != 0) *(f32*)(arg0 + 0xA24) = lbl_805FE108;
    if (hitB != 0) *(f32*)(arg0 + 0xA28) = lbl_805FE108;

    if (fn_800B6848(*(u8**)(arg0 + 0x94)) != 3) {
        s32 i = ClampIdx3(Experiment_GetGrade(0));
        if (*(f32*)(arg0 + 0xA24) > lbl_80346088[i]) {
            ArmWrestleArm_DrainGauge2(*(u8**)(arg0 + 0x94), dt);
        }
        i = ClampIdx3(Experiment_GetGrade(0));
        if (*(f32*)(arg0 + 0xA28) > lbl_80346088[i]) {
            ArmWrestleArm_DrainGauge1(*(u8**)(arg0 + 0x94), dt);
        }
    }
    if (hitA == 0 && hitB == 0) {
        fn_800B68C0(*(u8**)(arg0 + 0x94), 0, lbl_805FE108, dt);
    }

    // cyclic-motion debug lines (Wii remote at +0x708, Nunchuk at +0x810)
    s32 dirA = *(s32*)(arg0 + 0x42C);
    *(f32*)(arg0 + 0x704) = lbl_805FE164;
    if (dirA == 2) {
        SysSprintf((char*)(arg0 + 0x708), "Cycl-freq %.3f %s\n", *(f32*)(arg0 + 0x430), "CW");
    } else if (dirA == 1) {
        SysSprintf((char*)(arg0 + 0x708), "Cycl-freq %.3f %s\n", *(f32*)(arg0 + 0x430), "CCW");
    } else {
        SysSprintf((char*)(arg0 + 0x708), "Cycl-freq %.3f %s\n", *(f32*)(arg0 + 0x430), "NaN");
    }
    s32 dirB = *(s32*)(arg0 + 0x5E0);
    *(f32*)(arg0 + 0x80C) = lbl_805FE164;
    if (dirB == 2) {
        SysSprintf((char*)(arg0 + 0x810), "Cycl-freq %.3f Dir: %s\n", *(f32*)(arg0 + 0x5E4), "CW");
    } else if (dirB == 1) {
        SysSprintf((char*)(arg0 + 0x810), "Cycl-freq %.3f Dir: %s\n", *(f32*)(arg0 + 0x5E4), "CCW");
    } else {
        SysSprintf((char*)(arg0 + 0x810), "Cycl-freq %.3f Dir: %s\n", *(f32*)(arg0 + 0x5E4), "NaN");
    }

    // state 3: the cyclic motion hits the object
    if (fn_800B6848(*(u8**)(arg0 + 0x94)) == 3) {
        s32 m = *(s32*)(arg0 + 0x42C);
        f32 f = *(f32*)(arg0 + 0x430);
        s32 hit = 0;
        if (m == 1 || m == 2) {
            f32 v = *(f32*)(arg0 + 0x430);
            hit = v > lbl_80346058[ClampIdx3(Experiment_GetGrade(0))];
        }
        if (hit == 0) {
            hit = PadButtonHeld(*(s32*)(gScriptCtx + 0x38) * 16 + 0x1039) != 0;
        }
        if (hit != 0) {
            ArmWrestleArm_AddGaugeTotal2(*(u8**)(arg0 + 0x94), f - lbl_80346058[ClampIdx3(Experiment_GetGrade(0))], dt);
        }
        m = *(s32*)(arg0 + 0x5E0);
        f = *(f32*)(arg0 + 0x5E4);
        hit = 0;
        if (m == 1 || m == 2) {
            f32 v = *(f32*)(arg0 + 0x5E4);
            hit = v > lbl_80346058[ClampIdx3(Experiment_GetGrade(0))];
        }
        if (hit == 0) {
            hit = PadButtonHeld(*(s32*)(gScriptCtx + 0x38) * 16 + 0x103B) != 0;
        }
        if (hit != 0) {
            ArmWrestleArm_AddGaugeTotal1(*(u8**)(arg0 + 0x94), f - lbl_80346058[ClampIdx3(Experiment_GetGrade(0))], dt);
        }
    }

    if (fn_800B66D0(*(u8**)(arg0 + 0x94)) == 0) {
        if (*(f32*)(arg0 + 0xA18) > lbl_805FE168) {
            s32 i = ClampIdx3(Experiment_GetGrade(0));
            *(f32*)(arg0 + 0x67C) = *(f32*)(arg0 + 0x67C) + dt * lbl_80346298[i];
            fn_800712B8();
        }
    } else {
        *(f32*)(arg0 + 0xA18) = lbl_805FE108;
    }

    if (fn_800B66D0(*(u8**)(arg0 + 0x94)) == 1 || fn_800B6848(*(u8**)(arg0 + 0x94)) == 3) {
        if (*(f32*)(arg0 + 0xA1C) > lbl_805FE168) {
            s32 i = ClampIdx3(Experiment_GetGrade(0));
            *(f32*)(arg0 + 0x67C) = *(f32*)(arg0 + 0x67C) - dt * lbl_803462A8[i];
            fn_800712B4();
            if (*(f32*)(arg0 + 0xA1C) > lbl_805FE11C) {
                fn_800B6598(*(u8**)(arg0 + 0x94), dt, lbl_805FE108);
                *(f32*)(arg0 + 0xA1C) = lbl_805FE108;
                EventSend(gEventMgr, *(u8**)(arg0 + 0x94), NULL, 0x0114FDB1u, 0, 0, 1, 0);
            }
        }
    } else {
        *(f32*)(arg0 + 0xA1C) = lbl_805FE108;
    }

    if (fn_800B66D0(*(u8**)(arg0 + 0x94)) == 2) {
        if (*(f32*)(arg0 + 0xA20) > lbl_805FE168 && fn_800B5B4C(arg0 + 0x620) == 0) {
            *(f32*)(arg0 + 0xA20) = lbl_805FE108;
            s32 i = ClampIdx3(Experiment_GetGrade(0));
            fn_800B5B20(arg0 + 0x620, lbl_80346228[i]);
            EnsureVoiceHandle();
            PlaySound(0xFED75A95u, 0, 0, 0, 0, 0);
        }
    } else {
        *(f32*)(arg0 + 0xA20) = lbl_805FE108;
    }

    // power-up status line
    if (fn_800B5B44(arg0 + 0x620) > lbl_805FE108) {
        if (fn_800B5B4C(arg0 + 0x620) == 2) {
            f32 left = fn_800B5B44(arg0 + 0x620);
            SysSprintf((char*)(arg0 + 0x914), "POWERUP, Press %s! %.2f seconds left\n", ArmWrestleCodeList_BuildText(arg0 + 0x620), left);
        }
    } else if (*(f32*)(arg0 + 0x994) > lbl_805FE164) {
        SysSprintf((char*)(arg0 + 0x914), "");
    }

    if (fn_800B5B4C(arg0 + 0x620) == 3) {
        SysSprintf((char*)(arg0 + 0x914), "POWERUP SUCCEED!\n");
        *(f32*)(arg0 + 0x67C) = *(f32*)(arg0 + 0x67C) + lbl_805FE16C;
        s32 i = ClampIdx3(Experiment_GetGrade(0));
        fn_800B6510(*(u8**)(arg0 + 0x94), lbl_805FE11C, lbl_80346238[i]);
        fn_800712B8();
        ClearPowerupSlots(arg0);
        fn_800B5B30(arg0 + 0x620);
        EnsureVoiceHandle();
        PlaySound(0x057B8DDCu, 0, 0, 0, 0, 0);
        *(f32*)(arg0 + 0x994) = lbl_805FE108;
    } else if (fn_800B5B4C(arg0 + 0x620) == 4) {
        SysSprintf((char*)(arg0 + 0x914), "POWERUP FAILED!\n");
        ClearPowerupSlots(arg0);
        fn_800B5B30(arg0 + 0x620);
        EnsureVoiceHandle();
        PlaySound(0x48EB5531u, 0, 0, 0, 0, 0);
        *(f32*)(arg0 + 0x994) = lbl_805FE108;
    }

    // slot +0x64 of the object's vtable (at +4) returns a value in percent
    f32 pct = (*(f32 (**)(void*))(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    FloatStoreClamped(arg0, pct / lbl_805FE118);
}

// 0x80176458
// Reads a 0x68-byte record from the byte stream *arg1 into a new heap record owned by arg0:
// flag bytes, small ints, then four float triples (each followed by 1.0) and three more floats.
void fn_80176458(u8* arg0, u8** arg1) {
    u8* r = (*(u8* (**)(s32, s32, s32, u8*, s32))gSgMem)(0x68, 0x10, 0x12, arg0 + 0x80, 0);
    *(u8**)(r + 0x0) = arg0;
    u8* s;
#define RD_FLAG(off) s = *arg1; *arg1 = s + 1; *(u8*)(r + (off)) = (*s != 0)
#define RD_BYTE(off) s = *arg1; *arg1 = s + 1; *(s32*)(r + (off)) = *s
    RD_FLAG(0x4);
    RD_FLAG(0x5);
    RD_BYTE(0x54);
    RD_FLAG(0x58);
    RD_FLAG(0x64);
    RD_FLAG(0x65);
    RD_FLAG(0x59);
    RD_FLAG(0x5A);
    RD_BYTE(0x5C);
    RD_BYTE(0x60);
    RD_FLAG(0x66);
    RD_FLAG(0x67);
#undef RD_FLAG
#undef RD_BYTE
    // the first float triple starts at the next 4-byte boundary
    s = (u8*)(((uintptr_t)*arg1 + 3) & ~(uintptr_t)3);
    for (s32 g = 0; g < 4; g++) {
        u8* d = r + 0x8 + g * 0x10;
        if (g != 0) s = *arg1;
        *(f32*)(d + 0x0) = *(f32*)(s + 0x0);
        *(f32*)(d + 0x4) = *(f32*)(s + 0x4);
        *(f32*)(d + 0x8) = *(f32*)(s + 0x8);
        *(f32*)(d + 0xC) = lbl_805FF6F8;
        *arg1 = s + 0xC;
    }
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x48) = *(f32*)s;
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x4C) = *(f32*)s;
    s = *arg1; *arg1 = s + 4; *(f32*)(r + 0x50) = *(f32*)s;
}

}  // extern "C"
