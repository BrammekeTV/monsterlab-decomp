#include <math.h>
#include "types.h"
#include <string.h>
#include "engine/math.h"
#include "game/part.h"
#include "game/fp_convert.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

u8* AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                   // 0x801F8110

void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);     // 0x8032F1E8
}

extern "C++" {
void TomatoSlapMob_Construct(u8* p);

void* TomatoSlapMob_Delete(void* p, s32 del);
}

extern "C" {
extern u8 gScriptCtx[];            // level info block

extern u8 gAngryMobVtable[];

extern s32 gChallengeMusicHash;

extern u32 gCursorElementHash;
}

extern "C++" void* gScreenSets;    // 0x805FB654

extern "C" {
extern const char lbl_803582D0[];  // "Mob%d_%d_%d" format string

extern const char gStrFlicker[];  // "Flicker" name string

extern f32 lbl_805FD08C;           // float constant (100.0f)

void*  ScreenSetsCurrent(void* sets);                      // 0x8018D1E4

void*  ScreenSetFindElement(void* set, u32 hash);          // 0x80198F18

void*  UIAnim_FindByName(void* set, u32 hash);                   // 0x80198F1C

u32    StringHash(const char* s);

int    SysSprintf(char* buf, const char* fmt, ...);

u32    RandomU32(void);

void  operator_delete(void* p);                                        // 0x801D426C

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count); // 0x8032F2E0

u8*   Challenge_Delete(u8* p, s32 del);                                     // 0x800216B8

void  PtrArray_Remove(u8* p, u8* key);                                     // 0x801B3378

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                     // 0x801F6238

u8*   AxialDirectionSpikeRecognizer_Delete(u8* p, s32 del);                                     // 0x801F81E0

void Challenge_PlayStartVoice(void);                                   // 0x80021ECC

void Challenge_StartTimer(u8* p, f32 v);                           // 0x800223F0

extern f32 lbl_805FCFC4;

void  Challenge_PlayChatter2(void);

s32   UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);

extern f32 lbl_805FCFAC;

extern f32 lbl_805FCFB8;

extern f32 lbl_805FD070;
}

typedef void (*ObjVFn)(u8*, s32);            // vtable slot 0x2C: (object, message code)

typedef void (*ObjVFn0)(u8*);                // vtable slot 0x64

extern "C" {
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);   // 0x80209E70

void* MemAllocCounted(s32 n);                                        // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                      // 0x80209814

extern void* gVoiceSfxHandle;            // 0x805FBBAC (voice SFX handle)

extern f32 lbl_805FCFD0;   // 0.4

extern f32 lbl_805FCFEC;   // 1.0

extern f32 lbl_805FCFF4;   // -1000.0 (element parked off screen)

extern f32 lbl_805FD008;   // 10.0

extern f32 lbl_805FD00C;   // 2.1

extern f32 lbl_805FD010;   // 85.0

extern f32 lbl_805FD014;   // 0.2

extern f64 lbl_805FD028;   // 0.01

extern f32 lbl_805FD030;   // 0.1

extern f32 lbl_805FD034;
}

typedef void (*ElemFn)(u8*, s32);          // UI element virtual (slot 0x2C / 0x30 of the table at +0x138)

typedef void (*ObjFnI)(u8*, s32);          // object virtual taking one int

typedef u8* (*ObjGetFn)(u8*);              // object virtual returning a pointer

extern "C" {
void  SoundVoiceHandle_Release(s32 handle);                                // 0x8020A398

extern f32  lbl_805FCFE4;           // 0x805FCFE4

extern f32  lbl_805FD018;           // 0x805FD018


ScriptValue fn_801A1208(u8* el);                                        // 0x801A1208 (ScriptValue: image element -> texture)

extern f32 lbl_805FCF98;              // 0x805FCF98 (25.0f)

extern f32 lbl_805FCF9C;              // 0x805FCF9C (300.0f)

extern f32 lbl_805FCFA0;              // 0x805FCFA0 (35.0f)

extern f32 lbl_805FCFA4;              // 0x805FCFA4 (330.0f)

extern f32 lbl_805FCFC8;              // 0x805FCFC8 (1.55f)

extern f32 lbl_805FCFCC;              // 0x805FCFCC (0.6f)

extern f32 lbl_805FCFD4;              // 0x805FCFD4 (700.0f)

void Challenge_ResetHintTimer(u8* p);

s32 UISetTexture(u8*, s32);  // 0x801A11FC

void     MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);

f32      fn_801AB7F0(u8* a3);
}

typedef void (*ElemVFn)(u8*, s32);

extern "C" {
extern f32 lbl_803475C0[];                                        // 0x803475C0 (RGBA, 4 floats)
}

typedef void (*VCallFn)(void*, s32);

extern "C" {
void CatchMinigame_UpdateBase(void* g, f32 dt);                        // 0x800224C4

void TomatoSlapMob_BeginThrow(u8* p);                                               // 0x8003CA78

s32 TomatoSlapMob_IsBusy(u8* p);                                                // 0x8003CAE0

u32 TomatoSlapMob_TakeThrowRequest(u8* p);                                                 // 0x8003CB08

void TomatoSlapMob_Update(u8* p, f32 dt);                                       // 0x8003CBB0
}

// Value of the unsigned-int to float scale used by RandomU32 callers (1 / 2^32).
static const f32 kRandUnit = 2.3283064e-10f;

extern "C" {
f64   fn_8033F20C(f64 x, f64 y);                             // 0x8033F20C (pow)
}

typedef void (*SlotFn)(void* self, s32 a);   // virtual slot taking one int argument

extern "C" void Challenge_UpdateHints(u8*, f32);

extern "C" void Challenge_StopTimer(u8*);

extern "C" void Challenge_PlayChatter3(void);                    // 0x80023044

extern "C" {
void TomatoSlap_SetupScreen(u8* arg0);  // 0x8003A2B4

void TomatoSlapMob_FindElements(u8* arg0, s32 arg1, s32 arg2);  // 0x8003CE20

void TomatoSlap_LaunchTomato(u8* arg0, s32 arg1);  // 0x8003ABDC

void TomatoSlap_UpdateSlotElements(u8* arg0, f32 dt);  // 0x8003AEF4

void TomatoSlap_UpdateFlyEffects(u8* arg0, f32 dt);  // 0x8003B2DC

void TomatoSlap_UpdateDirection(u8* arg0);  // 0x8003B834

void TomatoSlap_FindNearestTarget(u8* arg0);  // 0x8003C048

void TomatoSlap_UpdateHighlights(u8* arg0);  // 0x8003C478

void TomatoSlap_UpdateShake(u8* p, f32 dt);  // 0x8003C888
}

extern "C" u8* TomatoSlapMob_GetPosition(u8* a3);  // 0x8003CF14

extern "C" {
void TomatoSlapMob_Reset(u8* p);  // 0x8003CB1C

void TomatoSlap_OnHit(u8* arg0, s32 arg1);  // 0x8003B994

void TomatoSlap_PickTarget(u8* arg0);  // 0x8003BC78
}

// Creates the voice SFX handle once.
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

extern "C" {
// Creates the voice SFX bank object on first use (shared by the sound calls below).
static inline void EnsureVoiceBank(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if that
// returned something). Same helper as in small_801Dc.cpp.
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

extern "C" {
// 0x80039CF8
// Constructor of a controller object (hash 0xB8221B4C): allocates a 7-element array of 0x34-byte
// entries, sets layout floats, clears state and registers two sub-objects.
u8* TomatoSlap_Construct(u8* p) {
    Challenge_Init(p, 5, 0xB8221B4C);
    *(void**)(p + 4) = gAngryMobVtable;
    __construct_array(p + 0x90, (void (*)(void))((void*)TomatoSlapMob_Construct), (void (*)(void*, s32))((void*)TomatoSlapMob_Delete), 0x34, 7);
    *(f32*)(p + 0x378) = 25.0f;
    *(f32*)(p + 0x37C) = 300.0f;
    *(f32*)(p + 0x380) = 35.0f;
    *(f32*)(p + 0x384) = 330.0f;
    *(f32*)(p + 0x388) = 1.5f;
    *(f32*)(p + 0x38C) = 0.0f;
    *(f32*)(p + 0x390) = 0.75f;
    *(f32*)(p + 0x394) = 0.8f;
    *(s32*)(p + 0x398) = 0;
    *(s32*)(p + 0x39C) = -1;
    *(s32*)(p + 0x3A0) = 0;
    *(s32*)(p + 0x3A4) = 0;
    *(s32*)(p + 0x3A8) = 3;
    *(f32*)(p + 0x3AC) = 0.5f;
    *(f32*)(p + 0x3B0) = 0.0f;
    *(s32*)(p + 0x3B4) = 0;
    *(s32*)(p + 0x3B8) = 0;
    *(s32*)(p + 0x3D8) = 0;
    *(s32*)(p + 0x3DC) = -1;
    *(s32*)(p + 0x3E0) = -1;
    AxialDirectionSpikeRecognizer_Construct(p + 0x3E4, *(s32*)(gScriptCtx + 0x38));
    ScreenspacePositionDetector_Construct(p + 0x868, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x924) = 0;
    *(s32*)(p + 0x928) = 0;
    *(s32*)(p + 0x92C) = 0;
    *(s32*)(p + 0x930) = 0;
    *(s32*)(p + 0x934) = 0;
    *(s32*)(p + 0x938) = 0;
    *(s32*)(p + 0x944) = 0;
    *(s32*)(p + 0x948) = 0;
    *(s32*)(p + 0x94C) = 0;
    *(s32*)(p + 0x950) = 0;
    *(f32*)(p + 0x954) = 0.5f;
    *(s32*)(p + 0x95C) = 0;
    *(s32*)(p + 0x960) = 0;
    *(s32*)(p + 0x964) = 0;
    *(s32*)(p + 0x968) = 0;
    *(s32*)(p + 0x96C) = 0;
    *(s32*)(p + 0x970) = 0;
    *(s32*)(p + 0x974) = 0;
    *(s32*)(p + 0x97C) = 0;
    *(f32*)(p + 0x980) = 0.0f;
    *(s32*)(p + 0x984) = 0;
    *(u8*)(p + 0x988) = 0;
    *(s32*)(p + 0x98C) = 0;
    *(s32*)(p + 0x990) = 0;
    *(u8*)(p + 0x994) = 0;
    *(s32*)(p + 0x998) = 0;
    *(f32*)(p + 0x99C) = 0.0f;
    *(s32*)(p + 0x9AC) = 0;
    *(s32*)(p + 0x9B0) = 0;
    *(s32*)(p + 0x9B4) = 0;
    *(f32*)(p + 0x9B8) = 256.0f;
    *(f32*)(p + 0x9BC) = 0.0f;
    *(f32*)(p + 0x9C0) = 0.0f;
    *(f32*)(p + 0x9C4) = 0.0f;
    gChallengeMusicHash = 0x68BAEC35;
    (*(s32*)&gCursorElementHash) = 0x2E7C2F6E;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x868);
    *(s32*)(p + 0x47C) = 1;
    *(f32*)(p + 0x480) = 0.0f;
    *(f32*)(p + 0x484) = -1.0f;
    *(f32*)(p + 0x488) = 0.0f;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x3E4);
    *(s32*)(p + 0x344) = -1;
    *(s32*)(p + 0x340) = -1;
    *(s32*)(p + 0x33C) = -1;
    *(s32*)(p + 0x338) = -1;
    *(s32*)(p + 0x334) = -1;
    *(s32*)(p + 0x330) = -1;
    *(s32*)(p + 0x25C) = 0;
    *(s32*)(p + 0x260) = 0;
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x268) = 0;
    *(s32*)(p + 0x26C) = 0;
    *(s32*)(p + 0x270) = 0;
    *(s32*)(p + 0x274) = 0;
    *(s32*)(p + 0x278) = 0;
    fn_80075264(p, 0x3C2);
    *(s32*)(p + 8) = 0x153;
    *(s32*)(p + 0xC) = 0x154;
    *(u32*)(p + 0x30) = 0xEF56F69Fu;
    *(u32*)(p + 0x34) = 0x765FA725u;
    return p;
}

// 0x80039F7C
// Deleting destructor: sets the vtable, destroys the two sub-objects and the 7-entry array at +0x90,
// runs the base destructor, and frees the object when del > 0.
u8* TomatoSlap_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gAngryMobVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x868);
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x3E4);
        ScreenspacePositionDetector_Delete(arg0 + 0x868, -1);
        AxialDirectionSpikeRecognizer_Delete(arg0 + 0x3E4, -1);
        __destroy_arr(arg0 + 0x90, (void (*)(void*, s32))TomatoSlapMob_Delete, 0x34, 7);
        Challenge_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8003A0A0
// Picks and plays the hit sound for the current value at +0x3B8 against the thresholds at
// +0x3BC (high) and +0x3C0 (mid), storing the sound handle at +0x3C4.
void TomatoSlap_PlayScoreSound(u8* arg0) {
    Challenge_ResetHintTimer(arg0);
    s32 v = *(s32*)(arg0 + 0x3B8);
    if (v > *(s32*)(arg0 + 0x3BC)) {
        EnsureVoiceSfxHandle();
        *(s32*)(arg0 + 0x3C4) = PlaySound(0xC6055425u, 0, 0, 0, 1, 0);
        return;
    }
    if (v > *(s32*)(arg0 + 0x3C0)) {
        EnsureVoiceSfxHandle();
        *(s32*)(arg0 + 0x3C4) = PlaySound(0x9A5F41CEu, 0, 0, 0, 1, 0);
        return;
    }
    EnsureVoiceSfxHandle();
    *(s32*)(arg0 + 0x3C4) = PlaySound(0xEA2B9788u, 0, 0, 0, 1, 0);
}
}

// 0x8003A1C8
extern "C" void TomatoSlap_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

extern "C" {
// 0x8003A1CC
void TomatoSlap_Start(u8* arg0) {
    u8* w;

    TomatoSlap_SetupScreen(arg0);
    Challenge_PlayStartVoice();
    Challenge_StartTimer(arg0, lbl_805FCFC4);
    UIElement_SetVisibleFlag(0x0CAF9C6FU, 1U);
    *(void**)(arg0 + 0x9AC) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0xB7F7A96FU);
    *(void**)(arg0 + 0x9B0) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0xCA7FD799U);
    w = *(u8**)(arg0 + 0x9AC);
    *(f32*)(arg0 + 0x9A0) = *(f32*)(w + 0x68);
    *(f32*)(arg0 + 0x9A4) = *(f32*)(w + 0x6C);
    *(f32*)(arg0 + 0x9A8) = *(f32*)(w + 0x70);
}
}

// 0x8003A278
extern "C" void TomatoSlap_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

extern "C" {
// 0x8003A2B4
// Setup of the slap minigame screen: tuning constants (+0x378..+0x3C0, +0x954/958), the seven
// lane records via TomatoSlapMob_FindElements, per-slot flags (+0xBC/+0xBE, lanes 5 and 6 inactive) and their
// element visibility, the fixed elements (+0x25C..+0x278 by hash, fx_punch/fx_slap/fx_hit), the
// six Tomato/TomatoSplat/TomatoHighlight/Pipe/Highlight element sets, the Monster* hand elements and
// textures, the Impact elements, the cleared 6-byte flags and the "ShowMeter" element (+0x9B4), whose
// original position is saved the first time and which is then moved to x = 700 with width 0.
void TomatoSlap_SetupScreen(u8* arg0) {
    char buf[32];

    *(f32*)(arg0 + 0x378) = lbl_805FCF98;
    *(f32*)(arg0 + 0x37C) = lbl_805FCF9C;
    *(f32*)(arg0 + 0x380) = lbl_805FCFA0;
    *(f32*)(arg0 + 0x384) = lbl_805FCFA4;
    *(f32*)(arg0 + 0x388) = lbl_805FCFC8;
    *(s32*)(arg0 + 0x3A8) = 6;
    *(f32*)(arg0 + 0x3AC) = lbl_805FCFCC;
    *(f32*)(arg0 + 0x394) = lbl_805FCFD0;
    *(f32*)(arg0 + 0x954) = lbl_805FCFB8;
    *(s32*)(arg0 + 0x3BC) = 4;
    *(s32*)(arg0 + 0x3C0) = 2;
    *(f32*)(arg0 + 0x958) = lbl_805FCFAC;

    void* set = ScreenSetsCurrent(gScreenSets);
    TomatoSlapMob_FindElements(arg0 + 0x90, 0, 0);
    TomatoSlapMob_FindElements(arg0 + 0xC4, 0, 1);
    TomatoSlapMob_FindElements(arg0 + 0xF8, 1, 0);
    TomatoSlapMob_FindElements(arg0 + 0x12C, 2, 0);
    TomatoSlapMob_FindElements(arg0 + 0x160, 2, 1);
    TomatoSlapMob_FindElements(arg0 + 0x194, 3, 0);
    TomatoSlapMob_FindElements(arg0 + 0x1C8, 3, 1);

    *(s32*)(arg0 + 0x3B8) = 0;
    for (s32 i = 0; i < 7; i++) {
        u8* slot = arg0 + i * 0x34;
        u8 off = (u8)(i >= 5);
        *(u8*)(slot + 0xBE) = off;
        *(u8*)(slot + 0xBC) = off;
        u8* el = *(u8**)(slot + 0x98);
        if (off == 0) {
            *(s32*)(arg0 + 0x3B8) = *(s32*)(arg0 + 0x3B8) + 1;
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        } else {
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
    *(s32*)(arg0 + 0x984) = *(s32*)(arg0 + 0x3B8);

    *(void**)(arg0 + 0x25C) = ScreenSetFindElement(set, 0x22CE8C5Au);
    *(void**)(arg0 + 0x260) = ScreenSetFindElement(set, 0x55C9BCCCu);
    *(void**)(arg0 + 0x264) = ScreenSetFindElement(set, 0xCCC0ED76u);
    *(void**)(arg0 + 0x268) = ScreenSetFindElement(set, 0xBBC7DDE0u);
    *(void**)(arg0 + 0x26C) = ScreenSetFindElement(set, 0x25A34843u);
    *(void**)(arg0 + 0x270) = ScreenSetFindElement(set, 0x52A478D5u);
    *(void**)(arg0 + 0x274) = ScreenSetFindElement(set, 0xCBAD296Fu);
    *(void**)(arg0 + 0x278) = ScreenSetFindElement(set, 0xBCAA19F9u);
    *(void**)(arg0 + 0x944) = ScreenSetFindElement(set, StringHash("fx_punch"));
    *(void**)(arg0 + 0x948) = ScreenSetFindElement(set, StringHash("fx_slap"));
    *(void**)(arg0 + 0x94C) = ScreenSetFindElement(set, StringHash("fx_hit"));

    for (s32 i = 0; i < 6; i++) {
        u8* slot = arg0 + i * 4;
        SysSprintf(buf, "Tomato_%d", i);
        *(void**)(slot + 0x1FC) = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "TomatoSplat_%d", i);
        *(void**)(slot + 0x214) = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "TomatoHighlight_%d", i);
        *(void**)(slot + 0x22C) = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "Pipe_%d", i);
        *(void**)(slot + 0x244) = ScreenSetFindElement(set, StringHash(buf));
        SysSprintf(buf, "Highlight_%d", i);
        *(void**)(slot + 0x27C) = ScreenSetFindElement(set, StringHash(buf));
    }

    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x3E4);
    u8* hand = (u8*)ScreenSetFindElement(set, StringHash("MonsterHand"));
    *(u8**)(arg0 + 0x924) = hand;
    *(void**)(arg0 + 0x3C8) = (void*)fn_801A1208(hand);
    *(void**)(arg0 + 0x3CC) = (void*)fn_801A1208((u8*)ScreenSetFindElement(set, StringHash("MonsterPunch")));
    *(void**)(arg0 + 0x3D0) = (void*)fn_801A1208((u8*)ScreenSetFindElement(set, StringHash("MonsterSlap")));
    *(void**)(arg0 + 0x3D4) = (void*)fn_801A1208((u8*)ScreenSetFindElement(set, StringHash("MonsterSlapFlip")));
    *(void**)(arg0 + 0x928) = ScreenSetFindElement(set, StringHash("MonsterHandInvis"));
    *(void**)(arg0 + 0x92C) = UIAnim_FindByName(set, StringHash("Impact"));
    *(void**)(arg0 + 0x930) = ScreenSetFindElement(set, StringHash("ImpactScanlines"));
    *(void**)(arg0 + 0x934) = UIAnim_FindByName(set, StringHash("MonsterHandWaveLeft"));
    *(void**)(arg0 + 0x938) = UIAnim_FindByName(set, StringHash("MonsterHandWaveRight"));
    *(void**)(arg0 + 0x93C) = UIAnim_FindByName(set, StringHash("MonsterHandPunch"));
    *(void**)(arg0 + 0x940) = UIAnim_FindByName(set, StringHash("MonsterHandReset"));
    memset(arg0 + 0x294, 0, 6);
    memset(arg0 + 0x29A, 0, 6);

    u8* meter = (u8*)ScreenSetFindElement(set, StringHash("ShowMeter"));
    *(u8**)(arg0 + 0x9B4) = meter;
    // Save the meter's original position the first time (while the saved x/y/z are all 0).
    if (*(f32*)(arg0 + 0x9BC) == lbl_805FCFAC && *(f32*)(arg0 + 0x9C0) == lbl_805FCFAC &&
        *(f32*)(arg0 + 0x9C4) == lbl_805FCFAC) {
        *(f32*)(arg0 + 0x9BC) = *(f32*)(meter + 0x68);
        *(f32*)(arg0 + 0x9C0) = *(f32*)(meter + 0x6C);
        *(f32*)(arg0 + 0x9C4) = *(f32*)(meter + 0x70);
        *(f32*)(arg0 + 0x9B8) = *(f32*)(meter + 0x74);
    }
    *(f32*)(*(u8**)(arg0 + 0x9B4) + 0x74) = lbl_805FCFAC;
    *(f32*)(*(u8**)(arg0 + 0x9B4) + 0x68) = lbl_805FCFD4;
    meter = *(u8**)(arg0 + 0x9B4);
    (*(ElemFn*)(*(u8**)(meter + 0x138) + 0x2C))(meter, 0x18);
}

// 0x8003A858
// Catch minigame per-frame update: ticks the 7 target slots (0x34 bytes each from +0x90), handles
// a finished slot (respawn + sfx), ends the game when no slot is alive, counts down the texture
// timer, spawns a new target when the spawn timer expires, then runs the sub-updates.
void TomatoSlap_Update(u8* arg0, f32 dt) {
    CatchMinigame_UpdateBase(arg0, dt);
    u8* slots = arg0 + 0x90;
    s32 anyAlive = 0;
    *(f32*)(arg0 + 0x3B0) = *(f32*)(arg0 + 0x3B0) + dt;
    for (s32 i = 0; i < 7; i++) {
        u8* slot = slots + i * 0x34;
        TomatoSlapMob_Update(slot, dt);
        if (TomatoSlapMob_TakeThrowRequest(slot) != 0) {
            TomatoSlap_LaunchTomato(arg0, i);
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) {
                    v = (void*)AudioListeners_Reset((u8*)v);
                }
                gVoiceSfxHandle = v;
            }
            PlaySound(0x9A15501FU, 0, 0, 0, 0, 0);
        }
        if (*(u8*)(arg0 + i * 0x34 + 0xBE) == 0) {
            anyAlive = 1;
        }
    }
    if (anyAlive == 0) {
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        UIElement_SetVisibleFlag(0x9D841CAAU, 0U);  // "timer"
        UIElement_SetVisibleFlag(0x0CAF9C6FU, 0U);
        GameFlowSignal((s32)0xC608C842U, 0, 0);
        SoundVoiceHandle_Release(*(s32*)(arg0 + 0x3C4));
        return;
    }
    f32 texTimer = *(f32*)(arg0 + 0x958);
    if (texTimer > 0.0f) {
        texTimer -= dt;
        *(f32*)(arg0 + 0x958) = texTimer;
        if (texTimer < 0.0f) {
            UISetTexture((u8*)(*(u8**)(arg0 + 0x924)), *(s32*)(arg0 + 0x3C8));
            UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x924), *(u8**)(arg0 + 0x940), 10);
            *(f32*)(arg0 + 0x958) = 0.0f;
        }
    }
    if (*(f32*)(arg0 + 0x3B0) >= *(f32*)(arg0 + 0x3AC) && *(s32*)(arg0 + 0x3A4) < *(s32*)(arg0 + 0x3A8)) {
        s32 free[7] = {0, 0, 0, 0, 0, 0, 0};
        s32 nFree = 0;
        for (s32 i = 0; i < 7; i++) {
            if (TomatoSlapMob_IsBusy(slots + i * 0x34) == 0) {
                free[nFree] = i;
                nFree++;
            }
        }
        if (nFree > 0) {
            u32 r = RandomU32();
            *(f32*)(arg0 + 0x3B0) = *(f32*)(arg0 + 0x3B0) - *(f32*)(arg0 + 0x3AC);
            TomatoSlapMob_BeginThrow(arg0 + (free[r % (u32)nFree] * 0x34) + 0x90);
            *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) + 1;
        }
    }
    TomatoSlap_UpdateDirection(arg0);
    TomatoSlap_UpdateSlotElements(arg0, dt);
    TomatoSlap_UpdateFlyEffects(arg0, dt);
    TomatoSlap_FindNearestTarget(arg0);
    TomatoSlap_UpdateHighlights(arg0);
    if (*(f32*)(arg0 + 0x6C) <= 0.0f) {
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        GameFlowSignal(0x117741C3, 0, 0);
    }
    (*(void (**)(u8*))(*(u8**)(arg0 + 4) + 0x6C))(arg0);
    TomatoSlap_UpdateShake(arg0, dt);
    s32 total = *(s32*)(arg0 + 0x984);
    f32 maxW = *(f32*)(arg0 + 0x9B8);
    f32 w = (maxW * (f32)(total - *(s32*)(arg0 + 0x3B8))) / (f32)total;
    if (w > maxW) {
        w = maxW;
    }
    f32 cx = *(f32*)(arg0 + 0x9BC);
    f32 cy = *(f32*)(arg0 + 0x9C0);
    f32 cz = *(f32*)(arg0 + 0x9C4);
    u8* bar = *(u8**)(arg0 + 0x9B4);
    *(f32*)(bar + 0x68) = cx;
    *(f32*)(bar + 0x6C) = cy;
    *(f32*)(bar + 0x70) = cz;
    bar = *(u8**)(arg0 + 0x9B4);
    *(f32*)(bar + 0x74) = w;
    bar = *(u8**)(arg0 + 0x9B4);
    (*(void (**)(u8*, s32))(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);
}

// 0x8003ABDC
// Catch minigame: launches target slot `arg1` from a random spawn side. Picks the left/right side
// (biased, forced to flip after 10 repeats), finds the first free sprite on that side, places it at
// the slot's position, and sets its speed and fly-in offsets.
void TomatoSlap_LaunchTomato(u8* arg0, s32 arg1) {
    f32 scale = *(f32*)(arg0 + 0x380);
    u8** sprites = (u8**)(arg0 + 0x244);
    u8** other = (u8**)(arg0 + 0x214);
    u8* offs = arg0 + 0x2E8;
    u8* busy = arg0 + 0x29A;
    f32* speeds = (f32*)(arg0 + 0x360);
    f32 base = *(f32*)(arg0 + 0x38C);
    f32 speed = (*(f32*)(arg0 + 0x388) + (2.0f * (base * (0.01f * (f32)(RandomU32() % 100u))))) - base;
    s32 side = !((0.0f + (1.0f * (kRandUnit * (f32)RandomU32()))) < 0.45f);
    if (side == *(s32*)(arg0 + 0x39C)) {
        s32 repeats = *(s32*)(arg0 + 0x3A0) + 1;
        *(s32*)(arg0 + 0x3A0) = repeats;
        if (repeats > 9) {
            side = (side == 0);
        }
    }
    *(s32*)(arg0 + 0x39C) = side;
    if (side == 0) {
        scale = *(f32*)(arg0 + 0x378);
        sprites = (u8**)(arg0 + 0x1FC);
        offs = arg0 + 0x2A0;
        other = (u8**)(arg0 + 0x214);
        busy = arg0 + 0x294;
        speeds = (f32*)(arg0 + 0x348);
    }
    for (s32 i = 0; i < 6; i++) {
        if (*(f32*)(sprites[i] + 0x68) == -1000.0f && busy[i] == 0 &&
            (side != 0 || !(*(f32*)(other[i] + 0x68) > -1000.0f))) {
            u8* slot = arg0 + (arg1 * 0x34) + 0x90;
            UIElement_SetPos(*(u32*)sprites[i], (f32*)TomatoSlapMob_GetPosition(slot));
            u8* sp = sprites[i];
            *(f32*)(sp + 0x70) = 45.0f;
            *(f32*)(sp + 0x74) = scale;
            *(f32*)(sp + 0x78) = scale;
            *(f32*)(sp + 0x7C) = 1.0f;
            s32 targetX = (s32)(RandomU32() % 400u) + 0x78;
            s32 targetY = (s32)(RandomU32() % 290u) + 0x5A;
            s32 dx = (s32)(((f32)targetX - *(f32*)TomatoSlapMob_GetPosition(slot)) / speed);
            f32 curY = *(f32*)(TomatoSlapMob_GetPosition(slot) + 4);
            speeds[i] = speed;
            *(f32*)(offs + i * 0xC) = (f32)dx;
            s32 dy = (s32)(((f32)targetY - curY) / speed);
            *(f32*)(offs + i * 0xC + 4) = (f32)dy;
            *(f32*)(offs + i * 0xC + 8) = 0.0f;
            sp = sprites[i];
            (*(void (**)(u8*, s32))(*(u8**)(sp + 0x138) + 0x2C))(sp, 0x18);
            return;
        }
    }
}

// 0x8003AEF4
// Per-frame update of the six slot elements (pairs at +0x1FC and +0x214): the active ones slide
// along their velocity until their timer runs out and are then parked; the idle ones grow/shrink
// toward the slot, play the hit sound when the timer completes and rumble the pad.
void TomatoSlap_UpdateSlotElements(u8* arg0, f32 dt) {
    for (s32 i = 0; i < 6; i++) {
        u8* p4 = arg0 + i * 4;
        u8* p12 = arg0 + i * 12;
        u8* b = *(u8**)(p4 + 0x214);
        if (*(f32*)(b + 0x68) > lbl_805FCFF4) {
            f32 t = *(f32*)(p12 + 0x2A8) + dt;
            *(f32*)(p12 + 0x2A8) = t;
            if (t >= *(f32*)(p4 + 0x348)) {
                *(f32*)(*(u8**)(p4 + 0x214) + 0x68) = lbl_805FCFF4;
            } else {
                b = *(u8**)(p4 + 0x214);
                if (t > lbl_805FCFAC) {
                    f32 x = *(f32*)(b + 0x68) + dt * *(f32*)(p12 + 0x2A0);
                    f32 y = *(f32*)(b + 0x6C) + dt * *(f32*)(p12 + 0x2A4);
                    f32 size[3];
                    *(f32*)(b + 0x68) = x;
                    *(f32*)(b + 0x6C) = y;
                    *(f32*)(b + 0x70) = lbl_805FD008;
                    u8* a = *(u8**)(p4 + 0x1FC);
                    size[0] = lbl_805FD00C * *(f32*)(a + 0x74);
                    size[1] = lbl_805FD00C * *(f32*)(a + 0x78);
                    size[2] = lbl_805FD00C * *(f32*)(a + 0x7C);
                    UIElement_SetSize(**(u32**)(p4 + 0x214), size);
                }
            }
            b = *(u8**)(p4 + 0x214);
            (*(ObjVFn*)(*(u8**)(b + 0x138) + 0x2C))(b, 8);
        } else {
            u8* a = *(u8**)(p4 + 0x1FC);
            if (*(f32*)(a + 0x68) > lbl_805FCFF4) {
                f32 t = *(f32*)(p12 + 0x2A8);
                u8* flag = arg0 + i + 0x294;
                bool done = false;
                if (*flag != 0) {
                    t = t - dt;
                    if (t <= lbl_805FCFAC) {
                        *(f32*)(a + 0x68) = lbl_805FCFF4;
                        *flag = 0;
                        *(f32*)(p12 + 0x2A8) = lbl_805FCFAC;
                        a = *(u8**)(p4 + 0x1FC);
                        (*(ObjVFn*)(*(u8**)(a + 0x138) + 0x2C))(a, 8);
                        *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) - 1;
                        done = true;
                    }
                } else {
                    t = t + dt;
                }
                if (!done) {
                    *(f32*)(p12 + 0x2A8) = t;
                    f32 limit = *(f32*)(p4 + 0x348);
                    if (t >= limit) {
                        EnsureVoiceHandle();
                        PlaySound(0xB36206DBu, 0, 0, 0, 0, 0);
                        (*(ObjVFn0*)(*(u8**)(arg0 + 4) + 0x64))(arg0);
                        a = *(u8**)(p4 + 0x1FC);
                        UIElement_SetPos(**(u32**)(p4 + 0x214), (f32*)(a + 0x68));
                        *(f32*)(*(u8**)(p4 + 0x1FC) + 0x68) = lbl_805FCFF4;
                        *(f32*)(p12 + 0x2A0) = lbl_805FCFAC;
                        *(f32*)(p12 + 0x2A4) = lbl_805FD010;
                        *(f32*)(p12 + 0x2A8) = -*(f32*)(arg0 + 0x954);
                        a = *(u8**)(p4 + 0x1FC);
                        f32 size[3];
                        size[0] = lbl_805FD00C * *(f32*)(a + 0x74);
                        size[1] = lbl_805FD00C * *(f32*)(a + 0x78);
                        size[2] = lbl_805FD00C * *(f32*)(a + 0x7C);
                        UIElement_SetSize(**(u32**)(p4 + 0x214), size);
                        b = *(u8**)(p4 + 0x214);
                        (*(ObjVFn*)(*(u8**)(b + 0x138) + 0x2C))(b, 8);
                        a = *(u8**)(p4 + 0x1FC);
                        (*(ObjVFn*)(*(u8**)(a + 0x138) + 0x2C))(a, 8);
                        *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) - 1;
                        TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FD014, 4);
                    } else {
                        a = *(u8**)(p4 + 0x1FC);
                        f32 x = *(f32*)(a + 0x68) + dt * *(f32*)(p12 + 0x2A0);
                        f32 y = *(f32*)(a + 0x6C) + dt * *(f32*)(p12 + 0x2A4);
                        f32 z = *(f32*)(a + 0x70);
                        *(f32*)(a + 0x68) = x;
                        *(f32*)(a + 0x6C) = y;
                        *(f32*)(a + 0x70) = z;
                        f32 lo = *(f32*)(arg0 + 0x378);
                        f32 hi = *(f32*)(arg0 + 0x37C);
                        f32 s = lo + (hi - lo) * (t / limit);
                        a = *(u8**)(p4 + 0x1FC);
                        *(f32*)(a + 0x74) = s;
                        *(f32*)(a + 0x78) = s;
                        *(f32*)(a + 0x7C) = lbl_805FCFEC;
                        a = *(u8**)(p4 + 0x1FC);
                        (*(ObjVFn*)(*(u8**)(a + 0x138) + 0x2C))(a, 8);
                    }
                }
            }
        }
    }
}

// 0x8003B2DC
// Per-frame update of the six pickup/fly-in effect slots. Slot i has an element at +0x244+4i
// (position at +0x68), an "outgoing" flag byte at +0x29A+i, a timer at +0x2F0+12i (velocity
// at +0x2E8/+0x2EC), a target time at +0x360+4i and a result index at +0x330+4i. A flagged slot
// counts down: at zero it retires its result entry (TomatoSlapMob_Reset, sound, counters) and hides.
// An unflagged slot counts up, moves along its velocity and lerps its scale (+0x380..+0x384);
// when the timer reaches the target it completes (counter changes, sound, rumble).
void TomatoSlap_UpdateFlyEffects(u8* arg0, f32 dt) {
    f32 zero = lbl_805FCFAC;
    f32 hidden = lbl_805FCFF4;
    f32 three = lbl_805FD018;
    f32 one = lbl_805FCFEC;
    f32 step = lbl_805FCFE4;

    for (s32 i = 0; i < 6; i++) {
        u8* slotEl = *(u8**)(arg0 + 0x244 + i * 4);
        if (!(*(f32*)(slotEl + 0x68) > hidden)) continue;

        u8* fx = arg0 + i * 0xC;
        f32 t = *(f32*)(fx + 0x2F0);
        f32 tn;
        if (*(u8*)(arg0 + 0x29A + i) != 0) {
            tn = t - dt;
            if (tn <= zero) {
                s32 res = *(s32*)(arg0 + 0x330 + i * 4);
                if (res != -1) {
                    TomatoSlapMob_Reset(arg0 + res * 0x34 + 0x90);
                    *(s32*)(arg0 + 0x950) = 2;
                    f32 py = ((f32*)TomatoSlapMob_GetPosition(arg0 + *(s32*)(arg0 + 0x330 + i * 4) * 0x34 + 0x90))[1];
                    s32 sel = *(s32*)(arg0 + 0x950);
                    f32 px = *(f32*)TomatoSlapMob_GetPosition(arg0 + *(s32*)(arg0 + 0x330 + i * 4) * 0x34 + 0x90);
                    u8* el;
                    switch (sel) {
                    case 0:
                        el = *(u8**)(arg0 + 0x944);
                        *(f32*)(el + 0x68) = px;
                        *(f32*)(el + 0x6C) = py;
                        *(f32*)(el + 0x70) = zero;
                        el = *(u8**)(arg0 + 0x944);
                        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
                        break;
                    case 1:
                        el = *(u8**)(arg0 + 0x948);
                        *(f32*)(el + 0x68) = px;
                        *(f32*)(el + 0x6C) = py;
                        *(f32*)(el + 0x70) = zero;
                        el = *(u8**)(arg0 + 0x948);
                        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
                        break;
                    case 2:
                        el = *(u8**)(arg0 + 0x94C);
                        *(f32*)(el + 0x68) = px;
                        *(f32*)(el + 0x6C) = py;
                        *(f32*)(el + 0x70) = zero;
                        el = *(u8**)(arg0 + 0x94C);
                        (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
                        break;
                    default:
                        break;
                    }
                    s32 oldCount = *(s32*)(arg0 + 0x3B8);
                    *(s32*)(arg0 + 0x3B8) = oldCount - 1;
                    *(s32*)(arg0 + 0x330 + i * 4) = -1;
                    // virtual slot 0x60 of the object itself; the old count is left in r4 (passed on)
                    (*(ObjFnI*)(*(u8**)(arg0 + 4) + 0x60))(arg0, oldCount);
                    EnsureVoiceBank();
                    PlaySound(0x9825C47Eu, 0, 0, 0, 0, 0);
                    s32 cnt = *(s32*)(arg0 + 0x3B8);
                    if (cnt == *(s32*)(arg0 + 0x3BC)) {
                        SoundVoiceHandle_Release(*(s32*)(arg0 + 0x3C4));
                        EnsureVoiceBank();
                        *(s32*)(arg0 + 0x3C4) = PlaySound(0x9A5F41CEu, 0, 0, 0, 1, 0);
                    } else if (cnt == *(s32*)(arg0 + 0x3C0)) {
                        SoundVoiceHandle_Release(*(s32*)(arg0 + 0x3C4));
                        EnsureVoiceBank();
                        *(s32*)(arg0 + 0x3C4) = PlaySound(0xEA2B9788u, 0, 0, 0, 1, 0);
                    }
                }
                *(f32*)(*(u8**)(arg0 + 0x244 + i * 4) + 0x68) = hidden;
                *(u8*)(arg0 + 0x29A + i) = 0;
                *(f32*)(fx + 0x2F0) = zero;
                u8* el = *(u8**)(arg0 + 0x244 + i * 4);
                (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 8);
                *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) - 1;
                continue;
            }
        } else {
            tn = t + dt;
        }

        *(f32*)(fx + 0x2F0) = tn;
        if (tn >= *(f32*)(arg0 + 0x360 + i * 4)) {
            (*(ObjGetFn*)(*(u8**)(arg0 + 4) + 0x68))(arg0);
            *(s32*)(arg0 + 0x998) = 1;
            *(f32*)(arg0 + 0x99C) = three;
            UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x930), *(u8**)(arg0 + 0x92C), 0xA);
            *(f32*)(*(u8**)(arg0 + 0x244 + i * 4) + 0x68) = hidden;
            *(f32*)(fx + 0x2E8) = zero;
            *(f32*)(fx + 0x2EC) = zero;
            *(f32*)(fx + 0x2F0) = zero;
            u8* el = *(u8**)(arg0 + 0x244 + i * 4);
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 8);
            s32 n = *(s32*)(arg0 + 0x3B4);
            if (n < 8) {
                el = *(u8**)(arg0 + 0x25C + n * 4);
                (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
                *(s32*)(arg0 + 0x3B4) = *(s32*)(arg0 + 0x3B4) + 1;
            }
            *(s32*)(arg0 + 0x3A4) = *(s32*)(arg0 + 0x3A4) - 1;
            EnsureVoiceBank();
            PlaySound(0xBE4A33CCu, 0, 0, 0, 0, 0);
            TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FCFD0, 4);
        } else {
            u8* el = *(u8**)(arg0 + 0x244 + i * 4);
            f32 px = *(f32*)(el + 0x68) + dt * *(f32*)(fx + 0x2E8);
            f32 py = *(f32*)(el + 0x6C) + dt * *(f32*)(fx + 0x2EC);
            f32 pz = *(f32*)(el + 0x70);
            *(f32*)(el + 0x68) = px;
            *(f32*)(el + 0x6C) = py;
            *(f32*)(el + 0x70) = pz;
            f32 frac = tn / *(f32*)(arg0 + 0x360 + i * 4);
            f32 s0 = *(f32*)(arg0 + 0x380);
            f32 sc = s0 + (*(f32*)(arg0 + 0x384) - s0) * frac;
            el = *(u8**)(arg0 + 0x244 + i * 4);
            *(f32*)(el + 0x74) = sc;
            *(f32*)(el + 0x78) = sc;
            *(f32*)(el + 0x7C) = one;
            el = *(u8**)(arg0 + 0x244 + i * 4);
            *(f32*)(el + 0x98) = *(f32*)(el + 0x98) + step;
            el = *(u8**)(arg0 + 0x244 + i * 4);
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 8);
        }
    }
}

// 0x8003B834
// Updates the highlight: a timer at +0x478 feeds +0x3EC, a 2D direction from MultidirectionalSpikeRecognizer_PickDirection
// selects one of four textures (plus the matching UIElement_AttachAnimPlayer / fn_801AB7F0 calls).
void TomatoSlap_UpdateDirection(u8* arg0) {
    if (*(u8*)(arg0 + 0x474) != 0) {
        f32 t = *(f32*)(arg0 + 0x478);
        if (t > lbl_805FCFAC) {
            *(f32*)(arg0 + 0x3EC) = t;
        }
    }
    s32 v;
    if (*(u8*)(arg0 + 0x474) != 0) {
        f32 out[3];   // MultidirectionalSpikeRecognizer_PickDirection writes three floats; x and y are used
        MultidirectionalSpikeRecognizer_PickDirection(out, arg0 + 0x3E4, 0);
        if (!(out[1] >= lbl_805FCFAC)) {
            v = 2;
        } else if (out[1] > lbl_805FCFAC) {
            v = 1;
        } else if (!(out[0] >= lbl_805FCFAC)) {
            v = 8;
        } else if (out[0] > lbl_805FCFAC) {
            v = 4;
        } else {
            v = 0;
        }
    } else {
        v = 0;
    }
    if (v & 0xC) {
        TomatoSlap_OnHit(arg0, v);
        if (v & 4) {
            UISetTexture((u8*)(*(void**)(arg0 + 0x924)), *(s32*)(arg0 + 0x3D4));
            UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x924), *(u8**)(arg0 + 0x934), 0xA);
            *(f32*)(arg0 + 0x958) = fn_801AB7F0(*(u8**)(arg0 + 0x934));
            return;
        }
        UISetTexture((u8*)(*(void**)(arg0 + 0x924)), *(s32*)(arg0 + 0x3D0));
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x924), *(u8**)(arg0 + 0x938), 0xA);
        *(f32*)(arg0 + 0x958) = fn_801AB7F0(*(u8**)(arg0 + 0x934));
        return;
    }
    if (v & 3) {
        TomatoSlap_PickTarget(arg0);
        UISetTexture((u8*)(*(void**)(arg0 + 0x924)), *(s32*)(arg0 + 0x3CC));
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x924), *(u8**)(arg0 + 0x93C), 0xA);
        *(f32*)(arg0 + 0x958) = fn_801AB7F0(*(u8**)(arg0 + 0x934));
    }
}

// 0x8003B994
// Called when a gem is hit: moves the slot element at +0x948 to the position of the one at +0x924,
// rumbles, and for the current kind (+0x3DC) marks entry +0x3E0 as flying off (speed to the
// off-screen x of 768 or -128 depending on arg1), then plays the hit sound; plays the miss sound
// when nothing was selected.
void TomatoSlap_OnHit(u8* arg0, s32 arg1) {
    f32 target = 768.0f;
    if (arg1 == 4) target = -128.0f;
    if (*(s32*)(arg0 + 0x3D8) != 0 && *(s32*)(arg0 + 0x3E0) >= 0) {
        u8* src = *(u8**)(arg0 + 0x924);
        *(s32*)(arg0 + 0x950) = 1;
        f32 y = *(f32*)(src + 0x6C);
        f32 x = *(f32*)(src + 0x68);
        // (the original dispatches through a compiler-folded switch whose 0x944/0x94C arms are
        // unreachable: only the +0x948 element is ever used)
        u8* el = *(u8**)(arg0 + 0x948);
        *(f32*)(el + 0x68) = x;
        *(f32*)(el + 0x6C) = y;
        *(f32*)(el + 0x70) = 0.0f;
        el = *(u8**)(arg0 + 0x948);
        (*(ElemVFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
        TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.2f, 4);
        s32 kind = *(s32*)(arg0 + 0x3DC);
        if (kind == 0) {
            *(u8*)(arg0 + *(s32*)(arg0 + 0x3E0) + 0x29A) = 1;
            s32 idx = *(s32*)(arg0 + 0x3E0);
            f32 spd = *(f32*)(arg0 + 0x390);
            u8* slot = *(u8**)(arg0 + idx * 4 + 0x244);
            *(f32*)(arg0 + idx * 0xC + 0x2E8) = (target - *(f32*)(slot + 0x68)) / spd;
            *(f32*)(arg0 + *(s32*)(arg0 + 0x3E0) * 0xC + 0x2F0) = *(f32*)(arg0 + 0x390);
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0xBC8DC241u, 0, 0, 0, 0, 0);
        } else if (kind == 1) {
            *(u8*)(arg0 + *(s32*)(arg0 + 0x3E0) + 0x294) = 1;
            s32 idx = *(s32*)(arg0 + 0x3E0);
            f32 spd = *(f32*)(arg0 + 0x390);
            u8* slot = *(u8**)(arg0 + idx * 4 + 0x1FC);
            *(f32*)(arg0 + idx * 0xC + 0x2A0) = (target - *(f32*)(slot + 0x68)) / spd;
            *(f32*)(arg0 + *(s32*)(arg0 + 0x3E0) * 0xC + 0x2A8) = *(f32*)(arg0 + 0x390);
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0xB36206DBu, 0, 0, 0, 0, 0);
        }
    } else {
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x16CB5F04u, 0, 0, 0, 0, 0);
    }
}

// 0x8003BC78
// Picks the next target: lists the free slots (7 entries of 0x34 bytes, flags at +0xBC/+0xBD),
// shuffles them, then either starts the hit on the chosen slot (mode 0) or the miss (mode 1);
// plays the failure sound when there is no current target.
void TomatoSlap_PickTarget(u8* arg0) {
    s32 freeSlots[7];
    s32 n = 0;
    for (s32 i = 0; i < 7; i++) freeSlots[i] = 0;
    for (s32 i = 0; i < 7; i++) {
        u8* slot = arg0 + i * 0x34;
        if (*(u8*)(slot + 0xBC) == 0 && *(u8*)(slot + 0xBD) == 0) {
            freeSlots[n] = i;
            n++;
        }
    }
    if (n > 0) {
        for (s32 k = 0; k < 3; k++) {
            u32 a = RandomU32() % (u32)n;
            u32 b = RandomU32() % (u32)n;
            if ((s32)a != (s32)b) {
                s32 tmp = freeSlots[a];
                freeSlots[a] = freeSlots[b];
                freeSlots[b] = tmp;
            }
        }
    }
    if (*(s32*)(arg0 + 0x3D8) != 0 && *(s32*)(arg0 + 0x3E0) >= 0) {
        u8* cur = *(u8**)(arg0 + 0x924);
        *(s32*)(arg0 + 0x950) = 0;
        f32 cy = *(f32*)(cur + 0x6C);
        f32 cx = *(f32*)(cur + 0x68);
        // (the original selects the marker by a constant 0, so only the +0x944 marker is live)
        u8* marker = *(u8**)(arg0 + 0x944);
        *(f32*)(marker + 0x68) = cx;
        *(f32*)(marker + 0x6C) = cy;
        *(f32*)(marker + 0x70) = lbl_805FCFAC;
        marker = *(u8**)(arg0 + 0x944);
        (*(ObjVFn*)(*(u8**)(marker + 0x138) + 0x2C))(marker, 0x1A);
        TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FCFD0, 4);
        s32 mode = *(s32*)(arg0 + 0x3DC);
        if (mode == 0) {
            s32 idx = *(s32*)(arg0 + 0x3E0);
            s32 pick = freeSlots[0];
            *(u8*)(arg0 + idx + 0x29A) = 1;
            u8* slot = arg0 + pick * 0x34;
            *(s32*)(arg0 + *(s32*)(arg0 + 0x3E0) * 4 + 0x330) = pick;
            *(u8*)(slot + 0xBD) = 1;
            f32 speed = *(f32*)(arg0 + 0x390);
            u8* from = *(u8**)(arg0 + *(s32*)(arg0 + 0x3E0) * 4 + 0x244);
            u8* to = TomatoSlapMob_GetPosition(slot + 0x90);
            f32 dx = *(f32*)(to + 0x0) - *(f32*)(from + 0x68);
            f32 dy = *(f32*)(to + 0x4) - *(f32*)(from + 0x6C);
            f32 dz = *(f32*)(to + 0x8) - *(f32*)(from + 0x70);
            u8* vel = arg0 + *(s32*)(arg0 + 0x3E0) * 0xC;
            *(f32*)(vel + 0x2E8) = dx / speed;
            *(f32*)(vel + 0x2EC) = dy / speed;
            *(f32*)(vel + 0x2F0) = dz / speed;
            vel = arg0 + *(s32*)(arg0 + 0x3E0) * 0xC;
            *(f32*)(vel + 0x2F0) = *(f32*)(arg0 + 0x390);
            EnsureVoiceHandle();
            PlaySound(0x9918C391u, 0, 0, 0, 0, 0);
        } else if (mode == 1) {
            EnsureVoiceHandle();
            PlaySound(0x6BC403E0u, 0, 0, 0, 0, 0);
            *(f32*)(arg0 + *(s32*)(arg0 + 0x3E0) * 0xC + 0x2A8) = *(f32*)(arg0 + 0x388);
        }
    } else {
        EnsureVoiceHandle();
        PlaySound(0x16CB5F04u, 0, 0, 0, 0, 0);
    }
}

// 0x8003C048
// Picks the slot element closest to the player marker (+0x924) among those that have just
// become ready: parks the six element pairs, then for each ready slot copies its position into
// the companion element and keeps the nearest one within reach (kind 1 = +0x1FC, kind 0 = +0x244)
// in +0x3D8/+0x3DC/+0x3E0.
void TomatoSlap_FindNearestTarget(u8* arg0) {
    f32 zero = lbl_805FCFAC;
    f32 best = zero;
    *(u8**)(arg0 + 0x3D8) = NULL;
    *(s32*)(arg0 + 0x3DC) = -1;
    u8* player = *(u8**)(arg0 + 0x924);
    f32 px = *(f32*)(player + 0x68);
    f32 py = *(f32*)(player + 0x6C);
    f32 playerR = *(f32*)(player + 0x74);

    for (s32 i = 0; i < 6; i++) {
        u8* p4 = arg0 + i * 4;
        u8* p12 = arg0 + i * 12;
        u8* d = *(u8**)(p4 + 0x27C);
        *(f32*)(d + 0x68) = lbl_805FCFF4;
        u8* b = *(u8**)(p4 + 0x22C);
        *(f32*)(b + 0x68) = lbl_805FCFF4;
        d = *(u8**)(p4 + 0x27C);
        (*(ObjVFn*)(*(u8**)(d + 0x138) + 0x2C))(d, 8);
        b = *(u8**)(p4 + 0x22C);
        (*(ObjVFn*)(*(u8**)(b + 0x138) + 0x2C))(b, 8);

        if (*(u8*)(arg0 + i + 0x294) == 0 &&
            *(f32*)(p12 + 0x2A8) >= *(f32*)(arg0 + 0x394) * *(f32*)(p4 + 0x348)) {
            u8* a = *(u8**)(p4 + 0x1FC);
            b = *(u8**)(p4 + 0x22C);
            f32 ax = *(f32*)(a + 0x68);
            f32 ay = *(f32*)(a + 0x6C);
            f32 az = *(f32*)(a + 0x70);
            *(f32*)(b + 0x68) = ax;
            *(f32*)(b + 0x6C) = ay;
            *(f32*)(b + 0x70) = az;
            a = *(u8**)(p4 + 0x1FC);
            *(f32*)(*(u8**)(p4 + 0x22C) + 0x70) = (f32)((f64)*(f32*)(a + 0x70) - lbl_805FD028);
            a = *(u8**)(p4 + 0x1FC);
            u8* pl = *(u8**)(arg0 + 0x924);
            f32 ax2 = *(f32*)(a + 0x68);
            f32 ay2 = *(f32*)(a + 0x6C);
            f32 dx = ax2 - *(f32*)(pl + 0x68);
            f32 dy = ay2 - *(f32*)(pl + 0x6C);
            f32 dz = zero - zero;
            f32 reach = (*(f32*)(a + 0x74) + playerR) * lbl_805FCFB8;
            if (dz * dz + (dx * dx + dy * dy) <= reach * reach) {
                f32 ex = ax2 - px;
                f32 ey = ay2 - py;
                f32 d2 = zero * zero + (ex * ex + ey * ey);
                if (*(u8**)(arg0 + 0x3D8) == NULL || d2 < best) {
                    best = d2;
                    *(u8**)(arg0 + 0x3D8) = a;
                    *(s32*)(arg0 + 0x3DC) = 1;
                    *(s32*)(arg0 + 0x3E0) = i;
                }
            }
        }
        if (*(u8*)(arg0 + i + 0x29A) == 0 &&
            *(f32*)(p12 + 0x2F0) >= *(f32*)(arg0 + 0x394) * *(f32*)(p4 + 0x360)) {
            u8* c = *(u8**)(p4 + 0x244);
            d = *(u8**)(p4 + 0x27C);
            f32 cx = *(f32*)(c + 0x68);
            f32 cy = *(f32*)(c + 0x6C);
            f32 cz = *(f32*)(c + 0x70);
            *(f32*)(d + 0x68) = cx;
            *(f32*)(d + 0x6C) = cy;
            *(f32*)(d + 0x70) = cz;
            c = *(u8**)(p4 + 0x244);
            *(f32*)(*(u8**)(p4 + 0x27C) + 0x70) = *(f32*)(c + 0x70) - lbl_805FD030;
            c = *(u8**)(p4 + 0x244);
            u8* pl = *(u8**)(arg0 + 0x924);
            f32 cx2 = *(f32*)(c + 0x68);
            f32 cy2 = *(f32*)(c + 0x6C);
            f32 dx = cx2 - *(f32*)(pl + 0x68);
            f32 dy = cy2 - *(f32*)(pl + 0x6C);
            f32 dz = zero - zero;
            f32 reach = (lbl_805FD034 + playerR) * lbl_805FCFB8;
            if (dz * dz + (dx * dx + dy * dy) <= reach * reach) {
                f32 ex = cx2 - px;
                f32 ey = cy2 - py;
                f32 d2 = zero * zero + (ex * ex + ey * ey);
                if (*(u8**)(arg0 + 0x3D8) == NULL || d2 < best) {
                    best = d2;
                    *(u8**)(arg0 + 0x3D8) = c;
                    *(s32*)(arg0 + 0x3DC) = 0;
                    *(s32*)(arg0 + 0x3E0) = i;
                }
            }
        }
    }
}

// 0x8003C478
// Six pairs of objects: each is tinted lbl_803475C0 when within 128 units (xy) of the
// reference object at +0x924, otherwise white; then its virtual slot 0x2C is called with 0x20.
void TomatoSlap_UpdateHighlights(u8* arg0) {
    u8* ref = *(u8**)(arg0 + 0x924);
    f32 rx = *(f32*)(ref + 0x68);
    f32 ry = *(f32*)(ref + 0x6C);
    for (s32 i = 0; i < 6; i++) {
        for (s32 k = 0; k < 2; k++) {
            u8* o = *(u8**)(arg0 + (k == 0 ? 0x22C : 0x27C) + i * 4);
            f32 dx = rx - *(f32*)(o + 0x68);
            f32 dy = ry - *(f32*)(o + 0x6C);
            if (0.0f * 0.0f + (dx * dx + dy * dy) <= 16384.0f) {
                *(f32*)(o + 0x80) = lbl_803475C0[0];
                *(f32*)(o + 0x84) = lbl_803475C0[1];
                *(f32*)(o + 0x88) = lbl_803475C0[2];
                *(f32*)(o + 0x8C) = lbl_803475C0[3];
            } else {
                *(f32*)(o + 0x80) = 255.0f;
                *(f32*)(o + 0x84) = 255.0f;
                *(f32*)(o + 0x88) = 255.0f;
                *(f32*)(o + 0x8C) = 255.0f;
            }
            o = *(u8**)(arg0 + (k == 0 ? 0x22C : 0x27C) + i * 4);
            (*(VCallFn*)(*(u8**)(o + 0x138) + 0x2C))(o, 0x20);
        }
    }
}
}

// 0x8003C7E8
extern "C" void TomatoSlap_PlayChatter3(u8* a3) {  // lint:ok Challenge_PlayChatter3 is Challenge_PlayChatter3 in the asm
    *(s32*)(a3 + 0x98C) = 0;
    Challenge_PlayChatter3();
}

extern "C" {
// 0x8003C7F4
// Fires Challenge_PlayChatter2 once when the float at +0x6C is inside (0, 0.5 * +0x78) and the half of +0x984 is below +0x3B8.
void TomatoSlap_PlayChatter2(u8* p) {
    s32 half;

    half = *(s32*)(p + 0x984) / 2;
    if (*(f32*)(p + 0x6C) > lbl_805FCFAC &&
        *(f32*)(p + 0x6C) < *(f32*)(p + 0x78) * lbl_805FCFB8 &&
        *(u8*)(p + 0x988) == 0 &&
        half < *(s32*)(p + 0x3B8)) {
        Challenge_PlayChatter2();
        *(u8*)(p + 0x988) = 1;
    }
}

// 0x8003C888
// Screen-shake decay: while the timer (+0x99C) is >= 0 it computes an amplitude from the time left
// (a damped cosine), offsets the object at +0x9AC by a random +-22 / +-16 scaled shake around the
// base position (+0x9A0/+0x9A4) and refreshes it (slot 0x2C, arg 0x18); once negative it stops.
void TomatoSlap_UpdateShake(u8* p, f32 dt) {
    if (*(s32*)(p + 0x998) == 0) return;
    f32 t = *(f32*)(p + 0x99C);
    if (t >= 0.0f) {
        f32 k = 0.6f;
        f32 root = 0.0f;
        f32 sq = 1.0f - k * k;
        if (!(sq <= 0.0f)) root = sqrtf(sq);
        f32 x = 12.566371f * (3.0f - *(f32*)(p + 0x99C));
        f32 c = cosf(1.5707964f * (0.63661975f * (root * x)));
        f32 amp = (f32)fn_8033F20C(2.0, (f64)(-k * x)) * c;
        u8* obj = *(u8**)(p + 0x9AC);
        *(f32*)(p + 0x99C) = *(f32*)(p + 0x99C) - dt;
        f32 dx = 22.0f * amp;
        f32 dy = 16.0f * amp;
        if (RandomU32() & 1) dx = dx * -1.0f;
        if (RandomU32() & 1) dy = dy * -1.0f;
        *(f32*)(obj + 0x68) = dx + *(f32*)(p + 0x9A0);
        *(f32*)(obj + 0x6C) = dy + *(f32*)(p + 0x9A4);
        obj = *(u8**)(p + 0x9AC);
        (*(SlotFn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x18);
    } else {
        *(f32*)(p + 0x99C) = 0.0f;
        *(s32*)(p + 0x998) = 0;
    }
}

// 0x8003CB1C
// Resets the UI state record and sets the visibility of its four UI elements (first on, others off).
void TomatoSlapMob_Reset(u8* p) {
    *(u8*)(p + 0x2C) = 1;
    *(f32*)(p + 0x4) = lbl_805FD070;
    *(s32*)(p + 0x1C) = 1;
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(p + 0x8)), 1U);
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(p + 0xC)), 0U);
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(p + 0x10)), 0U);
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(p + 0x14)), 0U);
    if (*(u8**)(p + 0x18) != NULL) {
        UIElement_AttachAnimPlayer(*(u8**)(p + 0x8), *(u8**)(p + 0x18), 0xA);
    }
}

// 0x8003CE20
// Looks up the four "Mob%d_%d_%d" elements of the current screen set (arg1, index, arg2) into
// +0x8..+0x14, the "Flicker" element into +0x18, and a random phase into +0x4 (scaled by +0x20).
void TomatoSlapMob_FindElements(u8* arg0, s32 arg1, s32 arg2) {
    char name[16];
    void* set = ScreenSetsCurrent(gScreenSets);
    s32 i;
    for (i = 0; i < 4; i++) {
        SysSprintf(name, lbl_803582D0, arg1, i, arg2);
        *(void**)(arg0 + 0x8 + i * 4) = ScreenSetFindElement(set, StringHash(name));
    }
    *(void**)(arg0 + 0x18) = UIAnim_FindByName(set, StringHash(gStrFlicker));
    {
        u32 m = (u32)(s32)(lbl_805FD08C * *(f32*)(arg0 + 0x20));
        *(f32*)(arg0 + 0x4) = (f32)(RandomU32() % m) / lbl_805FD08C;
    }
}
}

// 0x8003CF14
extern "C" u8* TomatoSlapMob_GetPosition(u8* a3) {
    // The block pointer at +8, moved to its +0x68 sub-block.
    return *(u8**)(a3 + 8) + 0x68;
}

extern "C" {
void  UIElement_SetVisibleFlag(u32 el, u32 on);                   // conflicts with ai_states.cpp decl (u32 hash)

extern f32 lbl_805FD074;   // 0x805FD074 (float constant, 1.0f)
}

// Reads the first word of the object pointed to by the pointer at p+off (lwz, lwz).
static inline void* FirstWordOf(u8* p, s32 off) {
    return *(void**)(*(u8**)(p + off));
}

extern "C" {
// 0x8003CBB0
// Timed UI step: advances the timer at +4 by farg0 and, when it passes the phase limit,
// toggles the visible widget pair and advances the phase at +0x1C.
void TomatoSlapMob_Update(u8* arg0, f32 farg0) {
    *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) + farg0;
    s32 phase = *(s32*)(arg0 + 0x1C);
    f32 limit;
    if (phase & 3) {
        limit = *(f32*)(arg0 + 0x20);
    } else if (phase == 4) {
        limit = *(f32*)(arg0 + 0x24);
    } else {
        limit = *(f32*)(arg0 + 0x28);
    }
    if (*(u8*)(arg0 + 0x2C) != 0) {
        f32 t = *(f32*)(arg0 + 0x4);
        f32 end = *(f32*)(arg0 + 0x30);
        if (t >= end) {
            u8* obj = *(u8**)(arg0 + 0x8);
            u8* vt = *(u8**)(obj + 0x138);
            ((s32 (*)(void*, s32))(*(void**)(vt + 0x30)))(obj, 2);
            *(u8*)(arg0 + 0x2E) = 1;
            return;
        }
        f32 frac = t / end;
        u8* obj = *(u8**)(arg0 + 0x8);
        *(f32*)(obj + 0x8C) = lbl_805FD074 - frac;
        u8* vt = *(u8**)(obj + 0x138);
        ((s32 (*)(void*, s32, f32))(*(void**)(vt + 0x2C)))(obj, 0x20, frac);
        return;
    }
    if (*(f32*)(arg0 + 0x4) > limit) {
        *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) - limit;
        switch (*(s32*)(arg0 + 0x1C)) {
        case 1:
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x8)), 0);
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0xC)), 1);
            *(s32*)(arg0 + 0x1C) = 2;
            return;
        case 2:
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0xC)), 0);
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x8)), 1);
            *(s32*)(arg0 + 0x1C) = 1;
            return;
        case 4:
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x10)), 0);
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x14)), 1);
            *(s32*)(arg0 + 0x1C) = 8;
            *(u8*)(arg0 + 0x0) = 1;
            return;
        case 8:
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x14)), 0);
            UIElement_SetVisibleFlag((u32)(FirstWordOf(arg0, 0x8)), 1);
            *(s32*)(arg0 + 0x1C) = 1;
            return;
        default:
            return;
        }
    }
}
}

// 0x8003CAE0
// 1 when the flag bits 0xC at +0x1C are set or the byte at +0x2C is nonzero, else 0.
extern "C" s32 TomatoSlapMob_IsBusy(u8* a3) {
    if ((*(u32*)(a3 + 0x1C) & 0xC) != 0) {
        return 1;
    }
    if (*(u8*)(a3 + 0x2C) != 0) {
        return 1;
    }
    return 0;
}

// 0x8003CB08
// Reads the byte at the object's start and clears it.
extern "C" u32 TomatoSlapMob_TakeThrowRequest(u8* a3) {
    u8 v = *(u8*)a3;
    *(u8*)a3 = 0;
    return v;
}

extern "C" {
extern f32 lbl_803C4E08[4];

extern f32 lbl_803C4E18[4];
}

extern "C" {
// 0x8003CA58
// Sets the vector at lbl_803C4E08 to (c0, c1, c0).
void fn_8003CA58(void) {
    lbl_803C4E08[0] = lbl_805FCFAC;
    lbl_803C4E08[1] = lbl_805FCFEC;
    lbl_803C4E08[2] = lbl_805FCFAC;
}

// 0x8003CF20
// Sets the vector at lbl_803C4E18 to (c0, c1, c0).
void fn_8003CF20(void) {
    lbl_803C4E18[0] = lbl_805FD070;
    lbl_803C4E18[1] = lbl_805FD074;
    lbl_803C4E18[2] = lbl_805FD070;
}
}
