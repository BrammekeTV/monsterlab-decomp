// Small functions from the 0x8008-0x800C range (ray scene pick, UI widget setup, plane/ring
// buffer queries, event dispatch, quaternion helpers). Written from the asm; functional, not
// byte-matching.
#include "types.h"
#include "engine/math.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };

extern "C++" u8 gWorldState[];
extern "C++" void* gVoiceSfxHandle;

extern u8 gParticleEffectMgr[];

extern f32 lbl_805FDC50;
extern f32 lbl_805FDC68;
extern f32 lbl_805FDC6C;
extern f32 lbl_805FDC70;
extern f32 lbl_805FDC74;
extern f32 lbl_803462C8[];

extern f32 lbl_805FE178;
extern f32 lbl_805FE194;
extern f32 lbl_805FE198;
extern f32 lbl_805FE19C;
extern f32 lbl_805FE1A0;

extern f32 lbl_80346388[];
extern f32 lbl_80346478[];
extern f32 lbl_80346488[];

extern f32 lbl_803460A8[];

// Virtual / slot calls: `(*(Fn*)(*(u8**)obj + OFF))(obj, ...)`, or the object-field form used
// where the asm loads the slot base straight from a field (no extra dereference).
typedef f32  (*VFnF32)(u8*);
typedef f32  (*VFnF32Arg)(u8*, f32);
typedef u8*  (*VFnPtr)(u8*);
typedef void (*VFnVoid)(u8*);
typedef void (*VFnVoidArg)(u8*, u8*);
typedef void (*VFnVoidInt)(u8*, s32);
typedef void (*VFnVoidF)(u8*, f32);

extern "C" {

f32   TrackRing_GetTotalLength(u8* arg0);                                                  // 0x800C3E84
void* CharacterFind(s32 id);                                                // 0x800E876C

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                                // 0x80070458
void  ScopedLockCtor(ScopedLock* l);                                          // 0x801F5384
void  ScopedLockDtor(ScopedLock* l, s32 flags);                               // 0x801F53B0
s32   SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0

void* WorldFindLocator(u8* world, u32 hash);                                // 0x8012AA50

void  FloatStoreClamped(u8* p, f32 v);                                              // 0x80070FAC
void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                                       // 0x800712BC

u8*   Experiment_ApplyLevelCamera(void);                                                      // 0x80073454

void* AstralRift_FindFollowCamera(u8* p);                                                     // 0x8009A47C
void  AstralRift_UpdatePickupSpawn(u8* p, f32 dt);                                             // 0x8009AC44
void  AstralRift_SpinRings(u8* p, f32 dt);                                             // 0x8009AEA0
void  AstralAvatar_Update(void* h, f32 t);                                            // 0x8009C618
void  fn_800C176C(f32* out, u8* obj);                                         // 0x800C176C
u8*   World_FindObjectKind15(u32 a0);                                                    // 0x800E4D7C

void* MemAllocCounted(s32 n);                                                     // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                                                   // 0x80209814

s32 fn_800B66F0(u8* p, s32 mode);                                           // 0x800B66F0

// 0x8009A7C4
// Sets up the spawn/locator state: three effect spawns at the locators, the picked
// timing values, and a locked call on the character found by id.
void AstralRift_OnIntroExit(u8* arg0) {
    (*(VFnVoidArg*)(*(u8**)(arg0 + 0x170) + 0xC))(arg0 + 0x9C, arg0 + 0x180);
    (*(VFnVoid*)(*(u8**)(arg0 + 0x170) + 0x18))(arg0 + 0x9C);
    (*(VFnVoid*)(*(u8**)(arg0 + 0x170) + 0x18))(arg0 + 0x9C);
    u8* r = (*(VFnPtr*)(*(u8**)(arg0 + 0x4) + 0x54))(arg0);
    s32 i = Experiment_GetGrade(r);
    *(f32*)(arg0 + 0x1C0) = lbl_80346478[i];
    s32 j = Experiment_GetGrade(NULL);
    *(s32*)(arg0 + 0x98) = -1;
    *(f32*)(arg0 + 0x94) = lbl_80346388[j];
    *(void**)(arg0 + 0x1A4) = WorldFindLocator((u8*)gWorldState, 0x3C49F42CU);
    *(void**)(arg0 + 0x1A8) = WorldFindLocator((u8*)gWorldState, 0x4B4EC4BAU);
    void* loc3 = WorldFindLocator((u8*)gWorldState, 0xD2479500U);
    *(void**)(arg0 + 0x1AC) = loc3;
    // Last r3 value of the locator lookups; passed through to World_FindObjectKind15 below.
    intptr_t lastRet = (intptr_t)loc3;
    f32 zero = lbl_805FDC50;
    for (s32 k = 0; k < 3; k++) {
        u8* loc = (u8*)*(void**)(arg0 + 0x1A4 + k * 4);
        if (loc != NULL) {
            *(s32*)(arg0 + 0x1B0 + k * 4) = 0;
            f32 pos[4];
            pos[0] = *(f32*)(loc + 0x8);
            pos[1] = *(f32*)(loc + 0xC);
            pos[2] = *(f32*)(loc + 0x10);
            pos[3] = zero;
            lastRet = (intptr_t)SpawnEffectAt(gParticleEffectMgr, 0xBE21A016U, pos, (u8**)(arg0 + 0x1B0 + k * 4));
        }
    }
    *(f32*)(arg0 + 0x1BC) = zero;
    *(u8*)(World_FindObjectKind15((u32)lastRet) + 0x54) = 0;
    *(u8*)((u8*)AstralRift_FindFollowCamera(arg0) + 0x54) = 1;
    u8* ch = (u8*)CharacterFind(0x6D235EC6);
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(VFnVoidInt*)(*(u8**)ch + 0x18))(ch, 0);
    ScopedLockDtor(&lock, -1);
    AstralAvatar_Update(*(void**)(arg0 + 0x198), zero);
}

// 0x8009A9C4
// Per-frame update: ticks the timer at +0x8C, then either fires the end-of-state signal or
// runs the movement/tick helpers.
void AstralRift_UpdateGame(u8* arg0, f32 farg0) {
    *(f32*)(arg0 + 0x8C) = *(f32*)(arg0 + 0x8C) - farg0;
    f32 pct = (*(VFnF32*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    FloatStoreClamped(arg0, pct / lbl_805FDC6C);
    if (pct <= lbl_805FDC50) {
        GameFlowSignal(0x117741C3, 0, 0);
        return;
    }
    bool cond;
    if ((*(f32*)lbl_803462C8) > lbl_805FDC50) {
        cond = *(f32*)(arg0 + 0x8C) <= lbl_805FDC50;
    } else {
        f32 pos = TrackRing_GetTotalLength(arg0 + 0x9C);
        f32 d = (*(VFnF32*)(*(u8**)(arg0 + 0x170) + 0x20))(arg0 + 0x9C) - pos;
        cond = d > lbl_805FDC70 && d < lbl_805FDC74;
    }
    if (cond) {
        s32 idx = Experiment_GetGrade(NULL);
        if (*(f32*)(arg0 + 0x1C0) >= lbl_80346488[idx]) {
            GameFlowSignal(-0x39F737BE, 0, 0);
        } else {
            GameFlowSignal(0x117741C3, 0, 0);
        }
        return;
    }
    f32 v = *(f32*)(arg0 + 0x8C);
    ExperimentHudSetCountdown(arg0, (s32)v, (s32)(v <= lbl_805FDC68));
    (*(VFnVoidF*)(*(u8**)(arg0 + 0x170) + 0x14))(arg0 + 0x9C, farg0);
    AstralRift_UpdatePickupSpawn(arg0, farg0);
    AstralAvatar_Update(*(void**)(arg0 + 0x198), farg0);
    AstralRift_SpinRings(arg0, farg0);
}

// 0x800B68C0
// Adjusts the value at +0x2A0 by the event amount (arg1 2 = add, 1 = subtract), decays it,
// fires a sound on a large jump, and syncs +0x2A4 to it.
void fn_800B68C0(u8* arg0, s32 arg1, f32 farg0, f32 farg1) {
    if (arg1 == 2) {
        *(f32*)(arg0 + 0x2A0) = *(f32*)(arg0 + 0x2A0) + farg0 * farg1;
    } else if (arg1 == 1) {
        *(f32*)(arg0 + 0x2A0) = *(f32*)(arg0 + 0x2A0) - farg0 * farg1;
    }
    f32 v = *(f32*)(arg0 + 0x2A0);
    v = v - (lbl_805FE194 * v * farg1);
    *(f32*)(arg0 + 0x2A0) = v;
    s32 r0 = 0;
    if (v > lbl_805FE198 && v < lbl_805FE19C) r0 = 1;
    if (r0 != 0) *(f32*)(arg0 + 0x2A0) = lbl_805FE178;

    s32 r3 = fn_800B66F0(arg0, 0);
    if (r3 == 0 && *(f32*)(arg0 + 0x2A0) != lbl_805FE178) {
        f32 v2 = *(f32*)(arg0 + 0x2A0);
        s32 idx = Experiment_GetGrade(0);
        v2 = v2 - (farg1 * (v2 * lbl_803460A8[idx]));
        *(f32*)(arg0 + 0x2A0) = v2;
        s32 r0b = 0;
        if (v2 > lbl_805FE198 && v2 < lbl_805FE19C) r0b = 1;
        if (r0b != 0) *(f32*)(arg0 + 0x2A0) = lbl_805FE178;
    }

    f32 a4 = *(f32*)(arg0 + 0x2A4);
    f32 a0 = *(f32*)(arg0 + 0x2A0);
    if ((a4 * a0) < lbl_805FE178 && fabsf(a0 - a4) > lbl_805FE1A0) {
        if (gVoiceSfxHandle == NULL) {
            void* h = MemAllocCounted(1);
            if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
            gVoiceSfxHandle = h;
        }
        PlaySound(0x42A93043U, 0, 0, 0, 0, 1);
    }
    f32 cur = *(f32*)(arg0 + 0x2A0);
    if (fabsf(cur - *(f32*)(arg0 + 0x2A4)) > lbl_805FE1A0) {
        *(f32*)(arg0 + 0x2A4) = cur;
    }
}

// 0x800C2AB0
// Returns 1 when the arg1 point lies beyond the plane table at +0xC0 in both the current view
// vector and the target position, after the ring buffer at +0x6C..+0x74 has enough entries.
s32 fn_800C2AB0(u8* arg0, u8* arg1) {
    s32 r6 = *(s32*)(arg0 + 0x6C);
    s32 count = 0;
    if (r6 >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 x = *(s32*)(arg0 + 0x70);
        if (x < r6) x += *(s32*)(arg0 + 0x74);
        count = x - r6 + 1;
    }
    if (count <= *(s32*)(arg0 + 0xD0)) return 0;
    if (*(u8*)(arg1 + 0x26D) == 0) return 0;

    u8* base = Experiment_ApplyLevelCamera();
    f32 v[3];
    fn_800C176C(v, arg1);
    s32 found1 = 0;
    for (s32 i = 0; i < 6; i++) {
        f32* pl = (f32*)(base + 0xC0 + i * 0x10);
        if (v[0] * pl[0] + v[1] * pl[1] + v[2] * pl[2] > pl[3]) {
            found1 = 1;
            break;
        }
    }
    if (!found1) return 0;

    f32* pos = *(f32**)(arg1 + 0x4);
    for (s32 i = 0; i < 6; i++) {
        f32* pl = (f32*)(base + 0xC0 + i * 0x10);
        if (pos[0] * pl[0] + pos[1] * pl[1] + pos[2] * pl[2] > pl[3]) return 1;
    }
    return 0;
}

}  // extern "C"
