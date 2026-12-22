#include <math.h>
#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"
#include <stdlib.h>
#include <string.h>
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* SpikeRecognizer_Construct(u8* p, s32 a4);                                   // 0x801F9544

u8* CyclicRotationRecognizer_Construct(u8* p, s32 a);                                    // 0x801F9D3C
}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C (defined in world_alloc.cpp)

extern "C" {
extern u8 gWorldState[];             // 0x803E6D00

extern u8 gScriptCtx[];            // level info block

extern u8 gFieldRepairChallengeFieldRepairVtable[];

extern f32 lbl_80347528[];           // float tables

extern f32 lbl_80347538[];

extern u8 gFieldRepairHealthPoints[];

extern s32 gChallengeMusicHash;

extern u8* gFieldRepair;

void  operator_delete(void* p);                                 // 0x801D426C

void  PtrArray_Remove(u8* p, u8* key);                              // 0x801B3378

u8*   SpikeRecognizer_Delete(u8* p, s32 del);                              // 0x801F9598

u8*   CyclicRotationRecognizer_Delete(u8* p, s32 del);                              // 0x801FA048

u8*   Challenge_Delete(u8* p, s32 del);                              // 0x800216B8
}

extern "C++" {
extern u8 lbl_805F83E0[];
}

extern "C" {
void   Challenge_UpdateHints(u8* p, f32 v);                                     // 0x80021F2C

extern f32 lbl_805FCBB0;          // 0x805FCBB0 (float threshold)

extern f32 lbl_805FCBE4;          // 0x805FCBE4 (float reset value)
}

// C++ linkage, as defined in game_ui.cpp and engine.cpp.
extern void* gEventMgr;     // 0x805FB6C8

extern "C" {
void     CatchMinigame_UpdateBase(void* g, f32 dt);     // 0x800224C4

void     EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);

void     Challenge_ResetHintTimer(u8* p);                            // 0x800223DC

void Challenge_PlayChatter2(void);

void UIPlayAnim(void* el, u32 anim);                // 0x8019BE40

extern f32 lbl_805FCBB4;                              // 0x805FCBB4 (float)

extern f64 lbl_805FCBB8;                              // 0x805FCBB8 (double)

extern f32 lbl_805FCBC0;                              // 0x805FCBC0 (float)

extern f32 lbl_805FCBC8;                              // 0x805FCBC8 (float, range low)

extern f32 lbl_805FCBCC;                              // 0x805FCBCC (float, range high)

void StickRead(s32 channel, f32* x, f32* y);

extern f64 lbl_805FCC10;   // 0x805FCC10 (double, stick threshold low)

extern f64 lbl_805FCC18;   // 0x805FCC18 (double, stick threshold high)

void  CatchMinigame_UpdatePointer(void* g);                                            // 0x800223E8

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                         // 0x80209E70

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                                    // 0x801A8654

void* MemAllocCounted(s32 n);                                                              // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                                            // 0x80209814

void  SoundVoiceHandle_Release(s32 handle);                                                         // 0x8020A398

s32   SoundVoice_IsActive(s32 handle);                                                         // 0x8020A9A8

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

extern f32 lbl_805FCBC4;            // 0.04f

typedef void (*VFnInt)(u8* obj, s32 a);   // second-vtable (+0x138) slots 0x2C / 0x30

typedef void (*VFnSelf)(u8* obj);
}

typedef void (*ElemFn)(u8*, s32);          // UI element virtual (slot 0x2C / 0x30 of the table at +0x138)

extern "C" {
void* ScreenSetFindElement(void* set, u32 hash);              // 0x80198F18

void* ScreenSetsCurrent(void* sets);                          // 0x8018D1E4

u32   StringHash(const char* s);                              // 0x801EB704

extern f32  gFieldRepairWheelCenter[];         // 0x803C4D48 (wheel center, 3 floats)

extern f32  lbl_80357858[];         // 0x80357858 (wheel marker angle offsets)

extern u8   lbl_805FAFDC;           // 0x805FAFDC

extern f32  lbl_805FCBF8;           // 0x805FCBF8

extern f32  lbl_805FCBFC;           // 0x805FCBFC

extern f64  lbl_805FCC00;           // 0x805FCC00

extern f32  lbl_805FCC08;           // 0x805FCC08

extern f32  lbl_805FCC0C;           // 0x805FCC0C
}

extern "C++" void* gScreenSets;          // 0x805FB654

extern "C" {
extern f32 lbl_805FCBF0;     // 0x805FCBF0 (5.0f)

extern f32 lbl_805FCBF4;     // 0x805FCBF4 (-5.0f)
}

typedef void (*FnObjS32)(void* self, s32 a);

extern "C" {
s32 FieldRepairSlot_GetState(u8* p);  // 0x8002C73C

void FieldRepair_ReadStick(u8* arg0);  // 0x8002DC04

f32 FieldRepair_PickSlot(u8* arg0);  // 0x8002D6E4

void FieldRepair_SpinWheel(u8* arg0, f32 dt);  // 0x8002D83C

void FieldRepair_UpdateIndicators(u8* arg0, f32 farg0);  // 0x8002DA94
}

// Finds the zone object whose name hash (+0x9C -> +8) equals `hash`; stores the last match in *out.
static void FindZoneObj(u8** out, u32 hash) {
    u8* rec = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
        for (s32 j = 0; j < *(s32*)(rec + 0x98); j++) {
            u8* obj = (*(u8***)(rec + 0x12C))[j];
            u8* nm = *(u8**)(obj + 0x9C);
            u32 h = nm != NULL ? *(u32*)(nm + 8) : 0;
            if (h == hash) *out = obj;
        }
    }
}

extern "C" {
// Creates the voice SFX handle gVoiceSfxHandle once (inlined in the asm at every use).
static inline void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

extern "C" {
// 0x8002C63C
// Starts a record (only while its state at +0xC is 0): stores the inputs, saves the target's
// +0x68..+0x70 vector, applies a scale to the target's +0x78 value and plays the state anim.
void FieldRepairSlot_Start(u8* p, u8 flag, u8* target, s32 arg3, f32 scale) {
    if (*(s32*)(p + 0xc) != 0) {
        return;
    }
    *(s32*)(p + 0xc) = 1;
    *(u8*)(p + 0x19) = flag;
    *(u8**)(p + 0x1c) = target;
    *(s32*)(p + 0x20) = arg3;
    *(f32*)(p + 0x0) = *(f32*)(target + 0x68);
    *(f32*)(p + 0x4) = *(f32*)(target + 0x6c);
    *(f32*)(p + 0x8) = *(f32*)(target + 0x70);
    *(f32*)(target + 0x68) = lbl_805FCBB4;
    *(f32*)(p + 0x10) = scale;
    *(u8*)(p + 0x18) = (u8)(scale >= lbl_805FCBB8);
    *(f32*)(p + 0x14) = *(f32*)(*(u8**)(p + 0x1c) + 0x78);
    if (*(u8*)(p + 0x19) == 0) {
        *(u8*)(p + 0x18) = 1;
        *(f32*)(p + 0x10) = lbl_805FCBC0;
    }
    *(f32*)(*(u8**)(p + 0x1c) + 0x78) = *(f32*)(p + 0x10) * *(f32*)(p + 0x14);
    s32 anim = FieldRepairSlot_GetState(p);
    if ((u32)anim != (u32)*(s32*)(p + 0x24) && anim != 0) {
        *(s32*)(p + 0x24) = anim;
        UIPlayAnim(*(u8**)(p + 0x1c), (u32)anim);
    }
    u8* obj = *(u8**)(p + 0x1c);
    u8* sub = *(u8**)(obj + 0x138);
    ((void (*)(u8*, s32))(*(void**)(sub + 0x2c)))(obj, 0x18);
}

// 0x8002C73C
// Returns a state code for the record at p: 0 is the "inactive" code, the range checks pick
// among the codes using the value at +0x10 and the game-db thresholds.
s32 FieldRepairSlot_GetState(u8* p) {
    if (*(u8*)(p + 0x19) == 0) {
        return 0x35C15887;
    }
    f32 v = *(f32*)(p + 0x10);
    if (v > lbl_805FCBC8 && v < lbl_805FCBCC) {
        return 0x97D63107;
    }
    u8* rec = *(u8**)(gGameDb->data + 0x99D0);
    f32 lo = *(f32*)(rec + 0xe4);
    if (v < lo) {
        return 0x0B559F67;
    }
    f32 mid = *(f32*)(rec + 0xdc);
    if (v < mid) {
        return 0xC6DD51E0;
    }
    f32 d = v - lbl_805FCBC0;
    if (d > lbl_805FCBC8 && d < lbl_805FCBCC) {
        return 0x73B3A02B;
    }
    return 0x0B1C0C07;
}

// 0x8002C83C
// Constructor of a controller object (hash 0xE718CB83): clears a table of 5 entries (stride 0x28),
// finds the zone object with name hash 0x954E0F3A ("field_repairA"), copies two float vectors and sets defaults.
u8* FieldRepair_Init(u8* p) {
    Challenge_Init(p, 8, 0xE718CB83);
    *(s32*)(p + 0x9C) = 0;
    *(void**)(p + 4) = gFieldRepairChallengeFieldRepairVtable;
    *(u8*)(p + 0xA0) = 0;
    *(f32*)(p + 0xA4) = 0.0f;
    *(s32*)(p + 0xA8) = 4;
    *(f32*)(p + 0xAC) = 0.0f;
    *(s32*)(p + 0xB0) = 0;
    *(s32*)(p + 0xB4) = 0;
    *(u8*)(p + 0xF0) = 0;
    *(s32*)(p + 0xF4) = 0;
    for (u8* e = p + 0xF8; e < p + 0x1C0; e += 0x28) {
        *(s32*)(e + 0xC) = 0;
        *(f32*)(e + 0x14) = 0.0f;
        *(f32*)(e + 0x10) = 0.0f;
        *(s32*)(e + 0x1C) = 0;
        *(s32*)(e + 0x20) = 0;
        *(s32*)(e + 0x24) = 0;
        *(u8*)(e + 0x19) = 0;
    }
    CyclicRotationRecognizer_Construct(p + 0x21C, *(s32*)(gScriptCtx + 0x38));
    SpikeRecognizer_Construct(p + 0x31C, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x3D4) = 0;
    *(f32*)(p + 0x3D0) = 1.0f;
    gFieldRepair = p;
    u8* found = NULL;
    *(s32*)(p + 0x94) = -1;
    *(s32*)(p + 0x98) = -1;
    *(s32*)(p + 0x90) = 0;
    gChallengeMusicHash = 0x49D29DC3;
    *(f32*)(p + 0xBC) = 15.0f;
    *(f32*)(p + 0xB8) = 3.0f;
    *(f32*)(p + 0xC0) = 1.5f;
    FindZoneObj(&found, 0x954E0F3Au);
    *(u8**)(p + 0x9C) = found;
    *(s32*)(p + 0x1C0) = 0;
    *(s32*)(p + 0x1C4) = 0;
    *(s32*)(p + 0x1C8) = 0;
    *(s32*)(p + 0x1CC) = 0;
    *(s32*)(p + 0x1D0) = 0;
    *(s32*)(p + 0x1D4) = 0;
    *(s32*)(p + 0x1D8) = 0;
    *(s32*)(p + 0x1DC) = 0;
    for (s32 o = 0x1E0; o <= 0x218; o += 4) *(f32*)(p + o) = 0.0f;
    *(f32*)(p + 0xC4) = lbl_80347528[0];
    *(f32*)(p + 0xD4) = lbl_80347538[0];
    *(f32*)(p + 0xC8) = lbl_80347528[1];
    *(f32*)(p + 0xD8) = lbl_80347538[1];
    *(f32*)(p + 0xCC) = lbl_80347528[2];
    *(f32*)(p + 0xDC) = lbl_80347538[2];
    *(f32*)(p + 0xD0) = lbl_80347528[3];
    *(f32*)(p + 0xE0) = lbl_80347538[3];
    *(s32*)(p + 0xE4) = 1;
    *(s32*)(p + 0xE8) = 4;
    *(f32*)(p + 0xEC) = 0.008333334f;
    *(s32*)(p + 0x2B4) = 0;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x21C);
    *(s32*)(p + 0x3B4) = 1;
    *(f32*)(p + 0x3B0) = 0.1f;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x31C);
    fn_80075264(p, 0x3CD);
    *(s32*)(p + 8) = 0x3DF;
    *(s32*)(p + 0xC) = 0x3E0;
    *(u32*)(p + 0x30) = 0x2EDE86EEu;
    *(u32*)(p + 0x34) = 0xB7D7D754u;
    ((f32*)gFieldRepairHealthPoints)[0] = 0.1f;
    ((f32*)gFieldRepairHealthPoints)[1] = 0.5f;
    ((f32*)gFieldRepairHealthPoints)[2] = 0.3f;
    ((f32*)gFieldRepairHealthPoints)[3] = 1.0f;
    ((f32*)gFieldRepairHealthPoints)[4] = 0.9f;
    return p;
}

// 0x8002CB58
// Deleting destructor: stores gFieldRepairChallengeFieldRepairVtable at +0x4, tears down the sub-objects at +0x21C and +0x31C,
// clears +0x9C and gFieldRepair, runs Challenge_Delete on the object, frees if del > 0. Returns p.
u8* FieldRepair_Delete(u8* p, s32 del) {
    if (p != NULL) {
        *(u8**)(p + 0x4) = gFieldRepairChallengeFieldRepairVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x21C);
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x31C);
        *(s32*)(p + 0x9C) = 0;
        gFieldRepair = NULL;
        SpikeRecognizer_Delete(p + 0x31C, -1);
        CyclicRotationRecognizer_Delete(p + 0x21C, -1);
        Challenge_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x8002CEC0
// Decrements the timer at +0xEC by farg0 (reset to lbl_805FCBE4 when it goes <= threshold), then Challenge_UpdateHints.
void FieldRepair_UpdateHints(u8* arg0, f32 farg0) {
    f32 t;

    FieldRepair_ReadStick(arg0);
    t = *(f32*)(arg0 + 0xEC) - farg0;
    *(f32*)(arg0 + 0xEC) = t;
    if (!(t > lbl_805FCBB0)) {
        *(f32*)(arg0 + 0xEC) = lbl_805FCBE4;
    }
    Challenge_UpdateHints(arg0, farg0);
}

// 0x8002CF2C
// Runs the base init, a catch-minigame update step, then sends event 0xF15918A6 to the object's target at +0x9C.
void FieldRepair_ResetHintTimer(u8* arg0) {
    Challenge_ResetHintTimer(arg0);
    CatchMinigame_UpdateBase(arg0, lbl_805FCBB0);
    EventSend(gEventMgr, *(u8**)(arg0 + 0x9C), NULL, 0xF15918A6U, 0, 0, 1, 0);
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
        if (SoundVoice_IsActive(*(s32*)(arg0 + 0x98)) != 0) SoundVoiceHandle_Release(*(s32*)(arg0 + 0x98));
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
    ((f32*)gFieldRepairHealthPoints)[idx] = *(f32*)(arg0 + *(s32*)(arg0 + 0xA8) * 0x28 + 0x108);
    FieldRepair_UpdateIndicators(arg0, dt);
    f32 timer = *(f32*)(arg0 + 0xEC) - dt;
    *(f32*)(arg0 + 0xEC) = timer;
    if (!(timer > lbl_805FCBB0)) *(f32*)(arg0 + 0xEC) = lbl_805FCBE4;
    (*(VFnSelf*)(*(u8**)(arg0 + 4) + 0x6C))(arg0);
    if ((f32)fabs(*(f32*)(gFieldRepair + 0xAC)) > lbl_805FCBB0) {
        EnsureVoiceSfxHandle();
        if (SoundVoice_IsActive(*(s32*)(arg0 + 0x98)) == 0) {
            EnsureVoiceSfxHandle();
            *(s32*)(arg0 + 0x98) = PlaySound(0xC7D94A2Du, 0, 0, 0, 0, 0);
        }
    } else if (*(s32*)(arg0 + 0x90) == 0) {
        EnsureVoiceSfxHandle();
        if (SoundVoice_IsActive(*(s32*)(arg0 + 0x98)) != 0) SoundVoiceHandle_Release(*(s32*)(arg0 + 0x98));
        *(s32*)(arg0 + 0x98) = -1;
    }
}

// 0x8002D508
void FieldRepairSetHealthPoints(s32 arg0, f32 farg0, u32 arg1) {
    lbl_805F83E0[arg0] = (u8)arg1;
    ((f32*)gFieldRepairHealthPoints)[arg0] = farg0;
}

// 0x8002D524
f32 FieldRepairGetHealthPoints(s32 arg0) {
    return ((f32*)gFieldRepairHealthPoints)[arg0];
}

// 0x8002D6E4
// Picks one of four slots from the signed value at +0x2EC (mode at +0x2E8) and
// stores the chosen index at +0xB0; returns a signed 5.0 / -5.0 / 0.0 result.
f32 FieldRepair_PickSlot(u8* arg0) {
    s32 mode = *(s32*)(arg0 + 0x2E8);
    f32 v;
    if (mode == 1) {
        v = *(f32*)(arg0 + 0x2EC);
    } else if (mode == 2) {
        v = -*(f32*)(arg0 + 0x2EC);
    } else {
        v = lbl_805FCBB0;
    }
    if (v != v) {   // NaN guard
        v = lbl_805FCBB0;
    }
    f32 av = (v < 0.0f) ? -v : v;
    *(s32*)(arg0 + 0xB0) = 0;
    if (av > *(f32*)(arg0 + 0xD4)) *(s32*)(arg0 + 0xB0) = 0;
    if (av > *(f32*)(arg0 + 0xD4 + *(s32*)(arg0 + 0xB0) * 4)) *(s32*)(arg0 + 0xB0) = 1;
    if (av > *(f32*)(arg0 + 0xD4 + *(s32*)(arg0 + 0xB0) * 4)) *(s32*)(arg0 + 0xB0) = 2;
    if (av > *(f32*)(arg0 + 0xD4 + *(s32*)(arg0 + 0xB0) * 4)) *(s32*)(arg0 + 0xB0) = 3;
    if (v > lbl_805FCBC8 && v < lbl_805FCBCC) {
        *(s32*)(arg0 + 0xB0) = 0;
        return lbl_805FCBB0;
    }
    if (v > lbl_805FCBB0) {
        *(s32*)(arg0 + 0xB0) = 2;
        return lbl_805FCBF0;
    }
    *(s32*)(arg0 + 0xB0) = 2;
    return lbl_805FCBF4;
}

// 0x8002D83C
// Spins the wheel element (+0xF4) by its speed (+0xAC) * scale (+0x3D0) * dt, wrapping at the
// full-turn constant, then places the three marker elements (+0x1C0..) on a circle around the
// "fr_wheel_center_marker" element (position cached in gFieldRepairWheelCenter on first use).
void FieldRepair_SpinWheel(u8* arg0, f32 dt) {
    u8* wheel = *(u8**)(arg0 + 0xF4);
    if (wheel == NULL) return;

    f32 ang = *(f32*)(wheel + 0x98) + *(f32*)(arg0 + 0x3D0) * (lbl_805FCBF8 * (*(f32*)(arg0 + 0xAC) * dt));
    if (!(ang < lbl_805FCBFC)) {
        ang -= lbl_805FCBFC;
    }
    f32 zero = lbl_805FCBB0;
    *(f32*)(wheel + 0x90) = zero;
    *(f32*)(wheel + 0x94) = zero;
    *(f32*)(wheel + 0x98) = ang;
    wheel = *(u8**)(arg0 + 0xF4);
    (*(ElemFn*)(*(u8**)(wheel + 0x138) + 0x2C))(wheel, 0x18);

    if (lbl_805FAFDC == 0) {
        void* sets = gScreenSets;
        u32 hash = StringHash("fr_wheel_center_marker");
        u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(sets), hash);
        gFieldRepairWheelCenter[0] = *(f32*)(el + 0x68);
        gFieldRepairWheelCenter[1] = *(f32*)(el + 0x6C);
        gFieldRepairWheelCenter[2] = *(f32*)(el + 0x70);
        lbl_805FAFDC = 1;
    }

    f32 radius = (f32)(lbl_805FCC00 * (f64)*(f32*)(*(u8**)(arg0 + 0xF4) + 0x74));
    for (s32 i = 0; i < 3; i++) {
        u8* marker = *(u8**)(arg0 + 0x1C0 + i * 4);
        f32 z = *(f32*)(marker + 0x70);
        f32 a = lbl_805FCC08 * (lbl_805FCC0C * (ang + lbl_80357858[i]));
        f32 c = cosf(a);
        f32 s = sinf(a);
        marker = *(u8**)(arg0 + 0x1C0 + i * 4);
        f32 y = radius * c + zero * s;
        f32 x = zero * c + radius * -s;
        *(f32*)(marker + 0x68) = gFieldRepairWheelCenter[0] + x;
        *(f32*)(marker + 0x6C) = gFieldRepairWheelCenter[1] + y;
        *(f32*)(marker + 0x70) = gFieldRepairWheelCenter[2] + z;
    }
}

// 0x8002DA94
// Per-frame update of the 3 front and 5 back indicator objects; fades the timer f1 by farg0.
void FieldRepair_UpdateIndicators(u8* arg0, f32 farg0) {
    f32 v = *(f32*)(gFieldRepair + 0xAC);
    if ((v < 0.0f ? -v : v) > lbl_805FCBB0) {
        for (s32 i = 0; i < 3; i++) {
            u8* obj = *(u8**)(arg0 + 0x1C0 + i * 4);
            ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x1A);
            UIParticleEffect_SetVisible(obj, 1);
        }
    } else {
        for (s32 i = 0; i < 3; i++) {
            u8* obj = *(u8**)(arg0 + 0x1C0 + i * 4);
            ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x30)))(obj, 2);
            UIParticleEffect_SetVisible(obj, 0);
        }
    }
    f32 t = *(f32*)(arg0 + 0xC0);
    if (t > lbl_805FCBB0) {
        *(f32*)(arg0 + 0xC0) = t - farg0;
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)(arg0 + 0x1CC + i * 4);
            ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x1A);
            UIParticleEffect_SetVisible(obj, 1);
        }
    } else {
        for (s32 i = 0; i < 5; i++) {
            u8* obj = *(u8**)(arg0 + 0x1CC + i * 4);
            ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x30)))(obj, 0x1A);
            UIParticleEffect_SetVisible(obj, 0);
        }
    }
}

// 0x8002DC04
// Reads the stick direction into the active slot index at +0xA8 and tells the slot's sub-object.
void FieldRepair_ReadStick(u8* arg0) {
    u8* e = arg0 + *(s32*)(arg0 + 0xA8) * 0x28;
    u8* sub = *(u8**)(e + 0x118);
    (*(void (**)(void*, s32))(*(u8**)(sub + 0x138) + 0x30))(sub, 2);
    f32 sx = lbl_805FCBB0;
    f32 sy = lbl_805FCBB0;
    StickRead((*(s32*)(gScriptCtx + 0x38) << 4) + 0x109D, &sx, &sy);
    if (sx < lbl_805FCC10) {
        *(s32*)(arg0 + 0xA8) = 3;
    } else if (sx > lbl_805FCC18) {
        *(s32*)(arg0 + 0xA8) = 2;
    } else if (sy < lbl_805FCC10) {
        *(s32*)(arg0 + 0xA8) = 1;
    } else if (sy > lbl_805FCC18) {
        *(s32*)(arg0 + 0xA8) = 0;
    } else {
        *(s32*)(arg0 + 0xA8) = 4;
    }
    u8* e2 = arg0 + *(s32*)(arg0 + 0xA8) * 0x28;
    if (*(u8*)(e2 + 0x111) != 0) {
        u8* s2 = *(u8**)(e2 + 0x118);
        (*(void (**)(void*, s32))(*(u8**)(s2 + 0x138) + 0x2C))(s2, 2);
    }
}

// 0x8002DE24
// Fires Challenge_PlayChatter2 once when the float at +0x6C drops below 0x78 times the threshold.
void FieldRepair_PlayChatter2(u8* arg0) {
    if (*(f32*)(arg0 + 0x6C) < *(f32*)(arg0 + 0x78) * lbl_805FCBE4 && *(u8*)(arg0 + 0xF0) == 0) {
        Challenge_PlayChatter2();
        *(u8*)(arg0 + 0xF0) = 1;
    }
}
}

// 0x8002D6D8
extern "C" void FieldRepairParticleOn(void) {}

// 0x8002D6DC
extern "C" void FieldRepairParticleUpdate(void) {}

// 0x8002D6E0
extern "C" void FieldRepairParticleOff(void) {}

typedef s32 (*VFnIFF)(void* self, s32 a, f32 f1, f32 f2);  // vtable slot (self, int, float, float)

extern "C" {
void    Challenge_StartTimer(u8* p, f32 v);               // 0x800223F0

int     SysSprintf(char* buf, const char* fmt, ...);

void    Challenge_PlayStartVoice(void);

void    FieldRepairSlot_Start(u8* p, u8 flag, u8* target, s32 arg3, f32 scale);  // 0x8002C63C (float in f1, after the integer registers)
}

extern "C" {
// 0x8002CBFC
// Screen-driven setup of the object's UI element sets: looks up the element for each of the
// five part slots (with its float offset and byte index), caches the element pointers and
// their positions, forces the X of each cached element, then copies the slot positions
// into the sub-objects and updates them.
void FieldRepair_Start(u8* obj) {
    u8* set;
    u8* el;
    u8* e5;
    u8* e6;
    u8* q;
    u8* sub;
    char buf[0x100];   // asm: 0x100 bytes at sp+0x18; the names are up to 34 characters ("fr_paper_doll_sparks_particle_%d")
    s32 i;

    Challenge_PlayStartVoice();
    Challenge_StartTimer(obj, *(f32*)(obj + 0xBC));
    set = (u8*)ScreenSetsCurrent(gScreenSets);

    e6 = (u8*)ScreenSetFindElement(set, 0xF92AEDD9u);
    e5 = (u8*)ScreenSetFindElement(set, 0xF190AAEFu);
    FieldRepairSlot_Start(obj + 0xF8, lbl_805F83E0[0], e5, (s32)(intptr_t)e6, *(f32*)(gFieldRepairHealthPoints + 0x0));

    e6 = (u8*)ScreenSetFindElement(set, 0x24106BEEu);
    e5 = (u8*)ScreenSetFindElement(set, 0xD56BDF97u);
    FieldRepairSlot_Start(obj + 0x198, lbl_805F83E0[4], e5, (s32)(intptr_t)e6, *(f32*)(gFieldRepairHealthPoints + 0x10));

    e6 = (u8*)ScreenSetFindElement(set, 0xCF9F95F2u);
    e5 = (u8*)ScreenSetFindElement(set, 0x5B354D6Cu);
    FieldRepairSlot_Start(obj + 0x148, lbl_805F83E0[2], e5, (s32)(intptr_t)e6, *(f32*)(gFieldRepairHealthPoints + 0x8));

    e6 = (u8*)ScreenSetFindElement(set, 0xCA398B22u);
    e5 = (u8*)ScreenSetFindElement(set, 0x6BD28D6Cu);
    FieldRepairSlot_Start(obj + 0x170, lbl_805F83E0[3], e5, (s32)(intptr_t)e6, *(f32*)(gFieldRepairHealthPoints + 0xC));

    e6 = (u8*)ScreenSetFindElement(set, 0xD9C5BBCCu);
    e5 = (u8*)ScreenSetFindElement(set, 0xAB7B1FF9u);
    FieldRepairSlot_Start(obj + 0x120, lbl_805F83E0[1], e5, (s32)(intptr_t)e6, *(f32*)(gFieldRepairHealthPoints + 0x4));

    *(void**)(obj + 0xF4) = ScreenSetFindElement(set, 0xA33E6DBFu);

    for (i = 0; i < 5; i++) {
        SysSprintf(buf, (const char*)(gFieldRepairHealthPoints + 0x14), i);
        el = (u8*)ScreenSetFindElement(set, StringHash(buf));
        *(void**)(obj + 0x1CC + i * 4) = el;
        *(f32*)(obj + 0x1E0 + i * 12) = *(f32*)(el + 0x68);
        *(f32*)(obj + 0x1E4 + i * 12) = *(f32*)(el + 0x6C);
        *(f32*)(obj + 0x1E8 + i * 12) = *(f32*)(el + 0x70);
        *(f32*)(el + 0x68) = lbl_805FCBB4;
    }

    for (i = 0; i < 3; i++) {
        SysSprintf(buf, (const char*)(gFieldRepairHealthPoints + 0x38), i);
        el = (u8*)ScreenSetFindElement(set, StringHash(buf));
        *(void**)(obj + 0x1C0 + i * 4) = el;
    }

    *(void**)(obj + 0x3D4) = ScreenSetFindElement(set, 0x82BC0ED5u);

    q = obj;
    for (i = 0; i < 5; i++) {
        sub = *(u8**)(q + 0x114);
        *(f32*)(sub + 0x68) = *(f32*)(q + 0xF8);
        *(f32*)(sub + 0x6C) = *(f32*)(q + 0xFC);
        *(f32*)(sub + 0x70) = *(f32*)(q + 0x100);
        sub = *(u8**)(q + 0x114);
        (*(VFnIFF*)(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x18, *(f32*)(q + 0xFC), *(f32*)(q + 0xF8));
        q += 0x28;
    }
}
}
