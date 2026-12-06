// Catch minigame (digging) screen update functions in 0x8002xxxx.
#include "types.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
void  CatchMinigame_UpdateBase(void* g, f32 dt);                                       // 0x800224C4
void  CatchMinigame_UpdatePointer(void* g);                                            // 0x800223E8
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                         // 0x80209E70
u32   RandomU32(void);                                                                 // 0x80143460

void  UIPlayAnim(void* el, u32 anim);                                                  // 0x8019BE40

void  PathSegment_SetLine(u8* p, u8* a, u8* b);                                                // 0x8002C080
s32   FieldRepairSlot_GetState(u8* p);                                                              // 0x8002C73C
f32   FieldRepair_PickSlot(u8* p);                                                              // 0x8002D6E4
void  FieldRepair_SpinWheel(u8* p, f32 dt);                                                      // 0x8002D83C
void  FieldRepair_UpdateIndicators(u8* p, f32 dt);                                                      // 0x8002DA94
void  FieldRepair_ReadStick(u8* p);                                                              // 0x8002DC04
s32   fn_80031114(void* list, f32* v);                                                 // 0x80031114

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                                    // 0x801A8654

void* fn_801D40E0(s32 n);                                                              // 0x801D40E0

void* fn_80209814(void* v);                                                            // 0x80209814
void  fn_8020A398(s32 handle);                                                         // 0x8020A398
s32   fn_8020A9A8(s32 handle);                                                         // 0x8020A9A8

extern "C++" void* gEventMgr;       // 0x805FB6C8

extern u8*  lbl_805FAFD8;           // 0x805FAFD8 (current catch pointer object)
extern void* lbl_805FBBAC;          // 0x805FBBAC (voice SFX handle)
extern f32  lbl_80357748[];         // 0x80357748 (per-slot meter values)

extern f32 lbl_805FCAA8;            // 0.0f
extern f32 lbl_805FCAD8;            // 2.3283064e-10f (1 / 2^32)
extern f32 lbl_805FCAE8;            // 3.1f
extern f32 lbl_805FCAEC;            // 20.0f

extern f32 lbl_805FCBB0;            // 0.0f
extern f32 lbl_805FCBC0;            // 1.0f
extern f32 lbl_805FCBC4;            // 0.04f
extern f32 lbl_805FCBC8;            // -0.0001f
extern f32 lbl_805FCBCC;            // 0.0001f
extern f32 lbl_805FCBE4;            // 0.5f

typedef void (*VFnInt)(u8* obj, s32 a);   // second-vtable (+0x138) slots 0x2C / 0x30
typedef void (*VFnSelf)(u8* obj);
typedef s32  (*VFnSelfRet)(u8* obj);

// Creates the voice SFX handle lbl_805FBBAC once (inlined in the asm at every use).
static inline void EnsureVoiceSfxHandle(void) {
    if (lbl_805FBBAC == NULL) {
        void* v = fn_801D40E0(1);
        if (v != NULL) v = fn_80209814(v);
        lbl_805FBBAC = v;
    }
}

// Uniform random float in [0, 1) from the engine RNG.
#define RAND01() (lbl_805FCAD8 * (f32)RandomU32())

// 0x80029724
// Picks the spawn slots of the minigame targets: optionally one random point just outside one
// of the four edges of the play area (+0x1C..+0x28 bounds, chosen at random), then random points
// inside the bounds (kept only if fn_80031114 accepts them) until ten are stored at +0x3C (12
// bytes each, z from the pointer object's +0x70). Then PathSegment_SetLine on the path at +0xB8, and
// every child at +0x104 / +0x114 is placed at the first point (+0x3C/+0x40).
void BugCatchTarget_PickPoints(u8* arg0) {
    *(s32*)(arg0 + 0xB4) = 0;
    if (*(s32*)(arg0 + 0x18) != 0) {
        f32 x = lbl_805FCAA8;
        f32 y = lbl_805FCAA8;
        s32 side = (s32)(lbl_805FCAA8 + lbl_805FCAE8 * RAND01());
        switch (side % 4) {
        case 0: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = *(f32*)(arg0 + 0x1C) - lbl_805FCAEC;
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 1: {
            f32 hi = *(f32*)(arg0 + 0x28);
            x = lbl_805FCAEC + *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x20);
            y = lo + (hi - lo) * RAND01();
            break;
        }
        case 2: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = *(f32*)(arg0 + 0x20) - lbl_805FCAEC;
            x = lo + (hi - lo) * RAND01();
            break;
        }
        case 3: {
            f32 hi = *(f32*)(arg0 + 0x24);
            f32 lo = *(f32*)(arg0 + 0x1C);
            y = lbl_805FCAEC + *(f32*)(arg0 + 0x20);
            x = lo + (hi - lo) * RAND01();
            break;
        }
        }
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
    }
    while (*(s32*)(arg0 + 0xB4) < 10) {
        f32 z = *(f32*)(*(u8**)(arg0 + 0x104) + 0x70);
        f32 yhi = *(f32*)(arg0 + 0x28);
        f32 ylo = *(f32*)(arg0 + 0x20);
        f32 y = ylo + (yhi - ylo) * RAND01();
        f32 xhi = *(f32*)(arg0 + 0x24);
        f32 xlo = *(f32*)(arg0 + 0x1C);
        f32 x = xlo + (xhi - xlo) * RAND01();
        u8* slot = arg0 + *(s32*)(arg0 + 0xB4) * 0xC;
        *(f32*)(slot + 0x3C) = x;
        *(f32*)(slot + 0x40) = y;
        *(f32*)(slot + 0x44) = z;
        if (fn_80031114(*(void**)(arg0 + 0x124), (f32*)(arg0 + *(s32*)(arg0 + 0xB4) * 0xC + 0x3C)) != 0) {
            *(s32*)(arg0 + 0xB4) = *(s32*)(arg0 + 0xB4) + 1;
        }
    }
    PathSegment_SetLine(arg0 + 0xB8, arg0 + 0x3C, arg0 + 0x48);
    *(s32*)(arg0 + 0xB4) = 2;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x3C);
    *(f32*)(arg0 + 0x30) = *(f32*)(arg0 + 0x40);
    for (s32 i = 0; i < (*(VFnSelfRet*)(*(u8**)arg0 + 0x14))(arg0); i++) {
        u8* el = *(u8**)(arg0 + 0x104 + i * 4);
        f32 ex = *(f32*)(arg0 + 0x2C);
        f32 ey = *(f32*)(arg0 + 0x30);
        f32 ez = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = ex;
        *(f32*)(el + 0x6C) = ey;
        *(f32*)(el + 0x70) = ez;
        el = *(u8**)(arg0 + 0x104 + i * 4);
        (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
    }
    u8* last = *(u8**)(arg0 + 0x114);
    f32 lx = *(f32*)(arg0 + 0x2C);
    f32 ly = *(f32*)(arg0 + 0x30);
    f32 lz = *(f32*)(last + 0x70);
    *(f32*)(last + 0x68) = lx;
    *(f32*)(last + 0x6C) = ly;
    *(f32*)(last + 0x70) = lz;
    last = *(u8**)(arg0 + 0x114);
    (*(VFnInt*)(*(u8**)(last + 0x138) + 0x2C))(last, 0x18);
}

// 0x8002CF8C
// Per-frame update of the catch minigame: places the five slot elements (+0xF8, stride 0x28),
// ends the round (stops the loop sound, sends an event, hides the element groups) once every slot
// is full or the pointer is below zero; otherwise advances the active slot (fill meter +0x108,
// anim at +0x11C), the timer at +0xEC, and starts/stops the looping voice sound by the catch
// pointer object's speed.
void FieldRepair_Update(u8* arg0, f32 dt) {
    CatchMinigame_UpdatePointer(arg0);
    CatchMinigame_UpdateBase(arg0, dt);
    s32 allFull = 1;
    {
        u8* p = arg0;
        for (s32 i = 0; i < 5; i++) {
            f32 x = *(f32*)(p + 0xF8);
            f32 y = *(f32*)(p + 0xFC);
            f32 z = *(f32*)(p + 0x100);
            u8* el = *(u8**)(p + 0x114);
            *(f32*)(el + 0x68) = x;
            *(f32*)(el + 0x6C) = y;
            *(f32*)(el + 0x70) = z;
            el = *(u8**)(p + 0x114);
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
            if (*(f32*)(p + 0x108) < lbl_805FCBC0) allFull = 0;
            p += 0x28;
        }
    }
    if (allFull != 0 || *(f32*)(arg0 + 0x6C) < lbl_805FCBB0) {
        EnsureVoiceSfxHandle();
        if (fn_8020A9A8(*(s32*)(arg0 + 0x98)) != 0) fn_8020A398(*(s32*)(arg0 + 0x98));
        *(s32*)(arg0 + 0x98) = -1;
        EventSend(gEventMgr, *(void**)(arg0 + 0x9C), NULL, 0x7A104E9Du, 0, 0, 1, 0);
        for (s32 i = 0; i < 3; i++) {
            u8* el = *(u8**)(arg0 + 0x1C0 + i * 4);
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
            UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x1C0 + i * 4), 0);
        }
        for (s32 i = 0; i < 5; i++) {
            u8* el = *(u8**)(arg0 + 0x1CC + i * 4);
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x30))(el, 0x1A);
            UIParticleEffect_SetVisible(*(u8**)(arg0 + 0x1CC + i * 4), 0);
        }
        return;
    }
    FieldRepair_ReadStick(arg0);
    *(f32*)(arg0 + 0xA4) = *(f32*)(arg0 + 0xA4) + dt;
    f32 speed = FieldRepair_PickSlot(arg0);
    *(f32*)(arg0 + 0xAC) = speed;
    s32 nearZero = 0;
    if (speed > lbl_805FCBC8 && speed < lbl_805FCBCC) nearZero = 1;
    {
        u8* el = *(u8**)(arg0 + 0x3D4);
        if (nearZero == 0) {
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        } else {
            (*(VFnInt*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
    FieldRepair_SpinWheel(arg0, dt);
    s32 idx = *(s32*)(arg0 + 0xA8);
    u8* slot = arg0 + idx * 0x28;
    f32 step = dt * (f32)fabs(*(f32*)(arg0 + 0xAC));
    if (*(u8*)(slot + 0x111) != 0) {
        f32 fill = *(f32*)(slot + 0x108) + lbl_805FCBC4 * step;
        *(f32*)(slot + 0x108) = fill;
        if (!(fill < lbl_805FCBC0)) fill = lbl_805FCBC0;
        u8* s2 = arg0 + idx * 0x28;
        *(f32*)(s2 + 0x108) = fill;
        *(f32*)(*(u8**)(s2 + 0x114) + 0x78) = fill * *(f32*)(s2 + 0x10C);
        u32 anim = (u32)FieldRepairSlot_GetState(s2 + 0xF8);
        if (anim != *(u32*)(s2 + 0x11C) && anim != 0) {
            *(u32*)(s2 + 0x11C) = anim;
            UIPlayAnim(*(void**)(s2 + 0x114), anim);
        }
        u8* el = *(u8**)(s2 + 0x114);
        (*(VFnInt*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
    }
    lbl_80357748[idx] = *(f32*)(arg0 + *(s32*)(arg0 + 0xA8) * 0x28 + 0x108);
    FieldRepair_UpdateIndicators(arg0, dt);
    f32 timer = *(f32*)(arg0 + 0xEC) - dt;
    *(f32*)(arg0 + 0xEC) = timer;
    if (!(timer > lbl_805FCBB0)) *(f32*)(arg0 + 0xEC) = lbl_805FCBE4;
    (*(VFnSelf*)(*(u8**)(arg0 + 4) + 0x6C))(arg0);
    if ((f32)fabs(*(f32*)(lbl_805FAFD8 + 0xAC)) > lbl_805FCBB0) {
        EnsureVoiceSfxHandle();
        if (fn_8020A9A8(*(s32*)(arg0 + 0x98)) == 0) {
            EnsureVoiceSfxHandle();
            *(s32*)(arg0 + 0x98) = PlaySound(0xC7D94A2Du, 0, 0, 0, 0, 0);
        }
    } else if (*(s32*)(arg0 + 0x90) == 0) {
        EnsureVoiceSfxHandle();
        if (fn_8020A9A8(*(s32*)(arg0 + 0x98)) != 0) fn_8020A398(*(s32*)(arg0 + 0x98));
        *(s32*)(arg0 + 0x98) = -1;
    }
}

}  // extern "C"
