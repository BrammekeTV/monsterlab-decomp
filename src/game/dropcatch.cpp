#include <math.h>
#include <string.h>
#include "types.h"
#include "game/character.h"
#include "game/part.h"
#include "engine/math.h"
#include <stddef.h>
#include <stdint.h>
extern "C" {
#include "game/script_callbacks.h"
}

typedef void (*VFnI)(u8*, s32);

extern "C" {
void* ScreenSetFindElement(void* set, u32 hash);                // 0x80198F18

void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4

u32 StringHash(const char* s);                                  // 0x801EB704

int SysSprintf(char* buf, const char* fmt, ...);                // 0x80142EFC

void* UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C

u8* MotionRecognizers_GetList(void);                                          // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                 // 0x801B3310

extern const char lbl_80357DF8[];
}

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern "C" {

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* ShakeRecognizer_Construct(u8* p, s32 a4);                                   // 0x801F9C2C

extern u8 gScriptCtx[];            // level info block

extern u8 gTreeShakingVtable[];

extern s32 gChallengeMusicHash;

typedef void (*ObjVFn)(void* obj, s32 arg);         // virtual call taking one int argument

typedef void (*ObjVFn0)(void* obj);                 // virtual call without arguments

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                   // 0x801A8654

void* MemAllocCounted(s32 n);                                             // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                           // 0x80209814
}

extern "C++" void* gVoiceSfxHandle;    // 0x805FBBAC (voice SFX handle)

extern "C" {
void  Challenge_PlayChatter2(void);                                        // 0x80023160

extern f32 lbl_805FCDBC;                                        // 0x805FCDBC (float constant, 0.0)

extern f32 lbl_805FCDE0;                                        // 0x805FCDE0 (float constant, 0.5)

void  operator_delete(void* p);

u8*   Challenge_Delete(u8* p, s32 del);

void  PtrArray_Remove(u8* p, u8* key);

u8*   ShakeRecognizer_Delete(u8* p, s32 del);

void UIImage_SetTexture(u32 hash, BOOL tex);

ScriptValue UITextureList_GetTexture(u32 hash, s32 index);
}

typedef void (*ElemFn)(void*, s32);

typedef void (*ObjFn)(void*);

extern "C" {
// Script callbacks (declared here, not through script_callbacks.h, because Print takes a string
// pointer; see the note at its use).
void StopRumble(s32 chan);                                           // 0x801B2B94

void UIElement_SetVisibleFlag(u32 a0, u32 a1);                       // src/game/draft_miss1.cpp

void GameFlowSignal(s32 id, s32 arg1, s32 arg2);                     // 0x8000C7F4

void CatchMinigame_UpdateBase(void* g, f32 dt);                      // 0x800224C4

void DropCatch_MoveCatcher(u8* c, f32 dt);                                     // 0x80035DB8

u32  SoundVoice_IsActive(s32 handle);                                        // 0x8020A9A8

extern void* gLab;                    // 0x805FBBC8

extern f32 gDropCatchBonusTimer;              // 0x805FAFF8

extern s32 gDropCatchStepDirection;              // 0x805F8480

extern f32 gDropCatchStepTimer;              // 0x805F8484

extern s32 gDropCatchNextBeepSecond;              // 0x805F8488

extern f32 lbl_805FCE58;              // 0x805FCE58 (0.1f)

extern f32 lbl_805FCE5C;              // 0x805FCE5C (0.033333335f)
}

static const u32 kHashTimer = 0x9D841CAAu;  // "timer"

typedef void (*VFn2)(u8* obj, s32 a);                       // vtable slot: (obj, mask)

extern "C" {
u32 RandomU32(void);                                            // 0x80143460
}

extern "C" void Challenge_UpdateHints(u8*, f32);

extern "C" void Challenge_ResetHintTimer(u8*);

extern "C" {
void DropCatch_UpdateLane(u8* c, s32 team, f32 dt);  // 0x80035164

s32 DropCatch_SpawnBonusItem(u8* arg0, s32 arg1);  // 0x80035A04

s32 DropCatch_PickLaneMask(u8* arg0);  // 0x8003639C

void DropCatch_UpdateFaceImage(u8* arg0, f32 farg0);  // 0x80036618

// Calls virtual slot 0x2C of the object's controller (the object at +0x138) with the object.
static void ObjControllerCall(u8* o, s32 arg) {
    (*(VFnI*)(*(u8**)(o + 0x138) + 0x2C))(o, arg);
}

// Creates the voice SFX handle gVoiceSfxHandle once (inlined four times in the original).
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Creates the voice SFX handle on first use (MemAllocCounted, then AudioListeners_Reset if that returned non-NULL).
static void EnsureVoiceSfx(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}
}

// Lazily creates the voice SFX handle (gVoiceSfxHandle) the first time a sound is played.
static inline void EnsureVoiceHandle() {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

extern "C" {
// 0x80034084
// Constructor of a UI controller object (hash 0x8FA001CA): sets the layout constants (screen
// positions/sizes as floats) and clears state.
u8* DropCatch_Init(u8* p) {
    Challenge_Init(p, 7, 0x8FA001CA);
    *(void**)(p + 4) = gTreeShakingVtable;
    ShakeRecognizer_Construct(p + 0x90, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x160) = 0;
    *(f32*)(p + 0x164) = 256.0f;
    *(u8*)(p + 0x168) = 0;
    *(f32*)(p + 0x16C) = 0.0f;
    *(f32*)(p + 0x170) = 10.0f;
    *(f32*)(p + 0x174) = 0.125f;
    *(f32*)(p + 0x178) = 240.0f;
    *(s32*)(p + 0x17C) = 2;
    *(f32*)(p + 0x180) = 0.0f;
    *(f32*)(p + 0x184) = 0.125f;
    *(f32*)(p + 0x188) = 4.0f;
    *(s32*)(p + 0x250) = 0;
    *(s32*)(p + 0x254) = 0;
    *(s32*)(p + 0x360) = 0;
    *(s32*)(p + 0x364) = 0;
    *(s32*)(p + 0x420) = 0;
    *(s32*)(p + 0x424) = 0;
    *(s32*)(p + 0x4E0) = 0;
    *(s32*)(p + 0x4E4) = 0;
    *(f32*)(p + 0x588) = 114.0f;
    *(f32*)(p + 0x58C) = 325.0f;
    *(f32*)(p + 0x590) = 15.0f;
    *(f32*)(p + 0x594) = 7.5f;
    *(f32*)(p + 0x598) = 0.0f;
    *(s32*)(p + 0x59C) = 0;
    *(u8*)(p + 0x5AC) = 0;
    *(f32*)(p + 0x5B0) = 0.5f;
    *(f32*)(p + 0x5B4) = 0.0f;
    *(f32*)(p + 0x5B8) = 45.0f;
    *(f32*)(p + 0x5BC) = 110.0f;
    *(f32*)(p + 0x5C0) = 20.0f;
    *(f32*)(p + 0x5C4) = 6.0f;
    *(f32*)(p + 0x5C8) = 410.0f;
    *(f32*)(p + 0x5CC) = 317.0f;
    *(f32*)(p + 0x5D0) = 344.0f;
    *(f32*)(p + 0x5D4) = 40.0f;
    *(f32*)(p + 0x5D8) = 54.0f;
    *(f32*)(p + 0x5DC) = 50.0f;
    *(f32*)(p + 0x5E0) = 128.0f;
    *(f32*)(p + 0x5E4) = 73.0f;
    *(f32*)(p + 0x5E8) = 1.0f;
    *(f32*)(p + 0x5EC) = 49.0f;
    *(f32*)(p + 0x5F0) = 47.5f;
    *(s32*)(p + 0x5F4) = 0xF;
    *(f32*)(p + 0x5F8) = 0.0f;
    *(f32*)(p + 0x5FC) = 0.0f;
    *(f32*)(p + 0x600) = 0.0f;
    *(s32*)(p + 0x604) = 0;
    *(s32*)(p + 0x608) = 0;
    *(s32*)(p + 0x60C) = 0;
    *(s32*)(p + 0x610) = 0;
    *(s32*)(p + 0x614) = 0;
    *(s32*)(p + 0x618) = 0;
    *(f32*)(p + 0x61C) = 0.0f;
    *(s32*)(p + 0x620) = 1;
    *(s32*)(p + 0x624) = 0;
    *(f32*)(p + 0x62C) = -1.0f;
    *(s32*)(p + 0x630) = -1;
    *(u8*)(p + 0x634) = 0;
    *(s32*)(p + 0x638) = 0;
    *(s32*)(p + 0x63C) = 0;
    *(f32*)(p + 0x640) = 0.0f;
    *(u8*)(p + 0x644) = 0;
    gChallengeMusicHash = 0x92AE284A;
    fn_80075264(p, 0x3DC);
    *(s32*)(p + 8) = 0x1088;
    *(s32*)(p + 0xC) = 0x1089;
    *(u32*)(p + 0x30) = 0xCE0AC702u;
    *(u32*)(p + 0x34) = 0x570396B8u;
    memset(p + 0x258, 0, 0x28);
    memset(p + 0x280, 0, 0x28);
    return p;
}
}

// 0x8003438C
extern "C" void DropCatch_ResetHintTimer(u8* a3) {
    Challenge_ResetHintTimer(a3);
}

// 0x80034390
extern "C" void DropCatch_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

extern "C" {
// 0x8003451C
// Sets up the Gem-catch minigame screen: clears state, writes the tuning constants, looks up
// the gem/basket/background UI elements by name hash and stores them in the record.
void DropCatch_Setup(u8* p) {
    char buf[0x20];
    memset(p + 0x1CC, 0, 0x78);
    memset(p + 0x2DC, 0, 0x78);
    memset(p + 0x39C, 0, 0x78);
    memset(p + 0x45C, 0, 0x78);
    memset(p + 0x5A0, 0, 0xC);
    memset(p + 0x18C, 0, 0xC);
    memset(p + 0x244, 0, 1);
    memset(p + 0x354, 0, 1);
    memset(p + 0x414, 0, 1);
    memset(p + 0x4D4, 0, 1);
    *(f32*)(p + 0x170) = 10.0f;
    *(f32*)(p + 0x174) = 0.125f;
    *(f32*)(p + 0x184) = 0.125f;
    *(f32*)(p + 0x188) = 150.0f;
    *(f32*)(p + 0x594) = 300.0f;
    *(f32*)(p + 0x590) = 600.0f;
    *(f32*)(p + 0x5B0) = 1.0f;
    *(f32*)(p + 0x5B8) = 2000.0f;
    *(f32*)(p + 0x5C0) = 0.5235988f;
    *(f32*)(p + 0x5C4) = 8.0f;
    *(f32*)(p + 0x5BC) = 1.3962634f;
    *(f32*)(p + 0x18C) = 75.0f;
    *(f32*)(p + 0x190) = -75.0f;
    *(f32*)(p + 0x194) = 0.0f;
    *(f32*)(p + 0x178) = 120.0f;
    *(f32*)(p + 0x5CC) = 300.0f;
    *(f32*)(p + 0x5D0) = 344.0f;
    *(f32*)(p + 0x5C8) = 410.0f;
    *(f32*)(p + 0x5D4) = 40.0f;
    *(f32*)(p + 0x5D8) = 54.0f;
    *(f32*)(p + 0x5DC) = 50.0f;
    *(f32*)(p + 0x5E0) = 128.0f;
    *(f32*)(p + 0x5E4) = 73.0f;
    *(f32*)(p + 0x5E8) = 96.0f;
    *(s32*)(p + 0x5F4) = 9;
    *(f32*)(p + 0x144) = 1.0f;
    *(s32*)(p + 0x128) = 0;
    if (*(u8*)(p + 0x644) == 0) {
        PtrListAddUnique(MotionRecognizers_GetList(), p + 0x90);
        *(u8*)(p + 0x644) = 1;
    }
    *(u8*)(p + 0x168) = 0;
    void* set = ScreenSetsCurrent(gScreenSets);
    for (s32 i = 0; i < 10; i++) {
        SysSprintf(buf, "Gem_%d", i);
        *(void**)(p + 0x198 + i * 4) = ScreenSetFindElement(set, StringHash(buf));
        *(u8*)(p + 0x1C0 + i) = 0;
        SysSprintf(buf, lbl_80357DF8, i);
        *(void**)(p + 0x2A8 + i * 4) = ScreenSetFindElement(set, StringHash(buf));
        *(u8*)(p + 0x2D0 + i) = 0;
        SysSprintf(buf, lbl_80357DF8 + 0x10, i);
        *(void**)(p + 0x368 + i * 4) = ScreenSetFindElement(set, StringHash(buf));
        *(u8*)(p + 0x390 + i) = 0;
        SysSprintf(buf, lbl_80357DF8 + 0x1C, i);
        *(void**)(p + 0x428 + i * 4) = ScreenSetFindElement(set, StringHash(buf));
        *(u8*)(p + 0x450 + i) = 0;
    }
    for (s32 i = 0; i < 0x28; i++) {
        SysSprintf(buf, lbl_80357DF8 + 0x28, i);
        *(void**)(p + 0x4E8 + i * 4) = ScreenSetFindElement(set, StringHash(buf));
    }
    *(void**)(p + 0x59C) = ScreenSetFindElement(set, StringHash("Basket"));
    *(void**)(p + 0x604) = ScreenSetFindElement(set, StringHash(lbl_80357DF8 + 0x34));
    *(void**)(p + 0x608) = ScreenSetFindElement(set, StringHash(lbl_80357DF8 + 0x44));
    *(void**)(p + 0x628) = UIAnim_FindByName(set, StringHash(lbl_80357DF8 + 0x54));
    *(void**)(p + 0x160) = ScreenSetFindElement(set, StringHash(lbl_80357DF8 + 0x60));
    f32 zero = 0.0f;
    s32 a = 0, b = 0;
    if (*(f32*)(p + 0x5F8) == zero && *(f32*)(p + 0x5FC) == zero) {
        a = 1;
    }
    if (a != 0 && *(f32*)(p + 0x600) == zero) {
        b = 1;
    }
    if (b != 0) {
        u8* bk = *(u8**)(p + 0x160);
        *(f32*)(p + 0x5F8) = *(f32*)(bk + 0x68);
        *(f32*)(p + 0x5FC) = *(f32*)(bk + 0x6C);
        *(f32*)(p + 0x600) = *(f32*)(bk + 0x70);
        *(f32*)(p + 0x164) = *(f32*)(bk + 0x74);
    }
    *(f32*)(*(u8**)(p + 0x160) + 0x74) = 0.0f;
    *(f32*)(*(u8**)(p + 0x160) + 0x68) = 700.0f;
    ObjControllerCall(*(u8**)(p + 0x160), 0x18);
    memset(p + 0x14C, 0, 5);
    *(void**)(p + 0x14C) = ScreenSetFindElement(set, 0x40E7BCB4u);
    *(void**)(p + 0x150) = ScreenSetFindElement(set, 0x8D1E0C17u);
    *(void**)(p + 0x154) = ScreenSetFindElement(set, 0x3F2ED7A1u);
    *(void**)(p + 0x158) = ScreenSetFindElement(set, 0x4FE9409Au);
    *(void**)(p + 0x15C) = ScreenSetFindElement(set, 0x00FB4B78u);
    *(s32*)(p + 0x17C) = 2;
    ScreenSetsCurrent(gScreenSets);
    for (s32 i = 0; i < 5; i++) {
        u8* e = *(u8**)(p + 0x14C + i * 4);
        if (i == 2) {
            (*(VFnI*)(*(u8**)(e + 0x138) + 0x2C))(e, 2);
        } else {
            (*(VFnI*)(*(u8**)(e + 0x138) + 0x30))(e, 2);
        }
    }
}

// 0x80034B04
// Deleting destructor: sets the vtable, detaches the flagged sub-object, tears down the sub-object at +0x90 and the base.
u8 * DropCatch_Delete(u8 * p, s32 del) {
    if (p != NULL) {
        *(void**)(p + 0x4) = gTreeShakingVtable;
        if (*(u8*)(p + 0x644) != 0) {
            PtrArray_Remove(MotionRecognizers_GetList(), p + 0x90);
            *(u8*)(p + 0x644) = 0;
        }
        ShakeRecognizer_Delete(p + 0x90, -1);
        Challenge_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80034B98
// Per-frame update of the tomato-throw minigame: timers, the loop sound, the 5-state sprite
// selector (+0x17C, ping-pongs 0..4 while active), power meter (+0x16C), the four lanes
// (DropCatch_UpdateLane with team bits 1/2/4/8), the progress bar (+0x160), the "out of time" sound, and the
// end-of-game checks that signal GameFlow.
void DropCatch_Update(u8* arg0, f32 farg0) {
    DropCatch_UpdateFaceImage(arg0, farg0);

    s32 wrapped = 0;
    f32 t = *(f32*)(arg0 + 0x180) + farg0;
    f32 period = *(f32*)(arg0 + 0x184);
    *(f32*)(arg0 + 0x180) = t;
    if (t >= period) {
        wrapped = 1;
        *(f32*)(arg0 + 0x180) = t - period;
    }
    if (*(s32*)(arg0 + 0x630) > -1) {
        *(f32*)(arg0 + 0x62C) = *(f32*)(arg0 + 0x62C) - farg0;
    }

    s32 active = (*(s32*)(arg0 + 0x624) == 0);
    if (active) {
        if (*(u8*)(arg0 + 0x120) != 0) {
            f32 v = *(f32*)(arg0 + 0x124);
            if (v > lbl_805FCDBC) *(f32*)(arg0 + 0x98) = v;
        }
        active = *(u8*)(arg0 + 0x120);
    }
    if (active != 0) {
        EnsureVoiceSfx();
        if (SoundVoice_IsActive(*(s32*)(arg0 + 0x630)) == 0) {
            *(f32*)(arg0 + 0x62C) = lbl_805FCDE0;
            EnsureVoiceSfx();
            *(s32*)(arg0 + 0x630) = PlaySound(0x4229832Du, 0, 0, 0, 0, 0);
        }
    }

    if (*(s32*)(arg0 + 0x17C) == 2) {
        *(u8*)(arg0 + 0x168) = 0;
    } else {
        *(u8*)(arg0 + 0x168) = 1;
    }
    if (active != 0 || *(u8*)(arg0 + 0x168) != 0) {
        if (gDropCatchStepTimer <= lbl_805FCDBC) {
            s32 st = *(s32*)(arg0 + 0x17C);
            gDropCatchStepTimer = lbl_805FCE58;
            if (st <= 0) {
                gDropCatchStepDirection = 1;
            } else if (st == 4) {
                gDropCatchStepDirection = -1;
            }
            *(s32*)(arg0 + 0x17C) = *(s32*)(arg0 + 0x17C) + gDropCatchStepDirection;
        } else {
            gDropCatchStepTimer = gDropCatchStepTimer - farg0;
        }
    } else {
        *(u8*)(arg0 + 0x168) = 0;
        if (wrapped == 0) *(s32*)(arg0 + 0x17C) = 2;
    }

    s32 sel = *(s32*)(arg0 + 0x17C);
    ScreenSetsCurrent(gScreenSets);
    for (s32 i = 0; i < 5; i++) {
        u8* el = *(u8**)(arg0 + 0x14C + i * 4);
        if (i == sel) {
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
        } else {
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        }
    }
    DropCatch_MoveCatcher(arg0, farg0);

    if (*(u8*)(arg0 + 0x168) != 0) {
        f32 cur = *(f32*)(arg0 + 0x16C);
        f32 maxv = *(f32*)(arg0 + 0x170);
        if (cur < maxv) {
            *(f32*)(arg0 + 0x16C) = cur + *(f32*)(arg0 + 0x174);
        } else {
            *(f32*)(arg0 + 0x16C) = maxv;
        }
        gDropCatchBonusTimer = gDropCatchBonusTimer + farg0;
        while (gDropCatchBonusTimer > lbl_805FCDBC) {
            s32 n = (s32)*(f32*)(arg0 + 0x16C);
            gDropCatchBonusTimer = gDropCatchBonusTimer - lbl_805FCE5C;
            DropCatch_SpawnBonusItem(arg0, n);
        }
    } else {
        f32 cur = *(f32*)(arg0 + 0x16C);
        if (cur > lbl_805FCDBC) {
            *(f32*)(arg0 + 0x16C) = cur - *(f32*)(arg0 + 0x174);
        } else {
            *(f32*)(arg0 + 0x16C) = lbl_805FCDBC;
        }
    }

    DropCatch_UpdateLane(arg0, 1, farg0);
    DropCatch_UpdateLane(arg0, 2, farg0);
    DropCatch_UpdateLane(arg0, 4, farg0);
    DropCatch_UpdateLane(arg0, 8, farg0);

    if (*(s32*)(arg0 + 0x624) == 0) {
        s32 sum = *(s32*)(arg0 + 0x424) + *(s32*)(arg0 + 0x254) + *(s32*)(arg0 + 0x364);
        f32 full = *(f32*)(arg0 + 0x164);
        f32 w = (full * (f32)sum) / (f32)*(s32*)(arg0 + 0x5F4);
        if (w > full) w = full;
        f32 px = *(f32*)(arg0 + 0x5F8);
        f32 py = *(f32*)(arg0 + 0x5FC);
        f32 pz = *(f32*)(arg0 + 0x600);
        u8* bar = *(u8**)(arg0 + 0x160);
        *(f32*)(bar + 0x68) = px;
        *(f32*)(bar + 0x6C) = py;
        *(f32*)(bar + 0x70) = pz;
        *(f32*)(*(u8**)(arg0 + 0x160) + 0x74) = w;
        bar = *(u8**)(arg0 + 0x160);
        (*(ElemFn*)(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);
        CatchMinigame_UpdateBase(arg0, farg0);
        if (*(f32*)(arg0 + 0x6C) <= (f32)gDropCatchNextBeepSecond) {
            EnsureVoiceSfx();
            PlaySound(0xDD51E007u, 0, 0, 0, 0, 0);
            gDropCatchNextBeepSecond = gDropCatchNextBeepSecond - 1;
            if (gDropCatchNextBeepSecond < 0) gDropCatchNextBeepSecond = 4;
        }
    }

    s32 result = 0;
    if (*(s32*)(arg0 + 0x624) == 0 && DropCatch_PickLaneMask(arg0) != 0) result = 1;
    // The asm has a switch on result (1 -> 2, 2 -> 1, 4 -> 0, otherwise 2), but result is only 0 or 1
    // here, so only "result != 0 -> 2" is reachable.
    if (result != 0) {
        *(s32*)((u8*)gLab + 0x60) = 2;
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        UIElement_SetVisibleFlag(kHashTimer, 0);
        UIElement_SetVisibleFlag(0x0CAF9C6Fu, 0);
        GameFlowSignal((s32)0xC608C842u, 0, 0);
    }

    if (*(f32*)(arg0 + 0x6C) <= lbl_805FCDBC) {
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        GameFlowSignal(0x117741C3, 0, 0);
    }
    (*(ObjFn*)(*(u8**)(arg0 + 0x4) + 0x6C))(arg0);
}

// 0x80035164
// Per-frame update of the falling items of one team (1, 2, 4 or 8; anything else is treated as 8).
// Each active item accelerates down, drops to the floor line, then either gets caught (near the
// catcher at +0x59C) or lands and is lost; the catch/miss sounds, rumble and UI images follow.
void DropCatch_UpdateLane(u8* c, s32 team, f32 dt) {
    f32 reach;       // per-team catch radius
    u8** slots;      // item UI objects
    s32* count;      // items still falling
    s32* missed;     // items lost
    u8* active;      // per-item active flag
    f32* vel;        // per-item velocity (3 floats each)
    u8* landed;      // per-item "reached the floor line" flag
    s32 base;        // index of the first shadow slot of this team

    switch (team) {
    case 1:
        reach = *(f32*)(c + 0x5D4);
        slots = (u8**)(c + 0x198);
        count = (s32*)(c + 0x250);
        missed = (s32*)(c + 0x254);
        active = c + 0x1C0;
        vel = (f32*)(c + 0x1CC);
        landed = c + 0x244;
        base = 0;
        break;
    case 2:
        reach = *(f32*)(c + 0x5D8);
        slots = (u8**)(c + 0x2A8);
        count = (s32*)(c + 0x360);
        missed = (s32*)(c + 0x364);
        active = c + 0x2D0;
        vel = (f32*)(c + 0x2DC);
        landed = c + 0x354;
        base = 10;
        break;
    case 4:
        reach = *(f32*)(c + 0x5DC);
        slots = (u8**)(c + 0x368);
        count = (s32*)(c + 0x420);
        missed = (s32*)(c + 0x424);
        active = c + 0x390;
        vel = (f32*)(c + 0x39C);
        landed = c + 0x414;
        base = 20;
        break;
    default:
        reach = *(f32*)(c + 0x5E0);
        slots = (u8**)(c + 0x428);
        count = (s32*)(c + 0x4E0);
        missed = (s32*)(c + 0x4E4);
        active = c + 0x450;
        vel = (f32*)(c + 0x45C);
        landed = c + 0x4D4;
        base = 30;
        break;
    }

    u8* catcher = *(u8**)(c + 0x59C);
    f32 savedY = *(f32*)(catcher + 0x6C);
    f32 gravity = *(f32*)(c + 0x188) * dt;
    *(f32*)(catcher + 0x6C) = 25.0f + savedY;
    f32 radius = *(f32*)(c + 0x5E4);

    if (*count > 0) {
        for (s32 i = 0; i < 10; i++) {
            if (active[i] == 0) continue;

            u8* item = slots[i];
            f32* pos = (f32*)(item + 0x68);
            u8** shadowSlot = (u8**)(c + 0x4E8) + base + i;
            f32* v = vel + i * 3;

            // Shadow follows the item's x and the floor y, scaled by the item's height.
            *(f32*)(*shadowSlot + 0x68) = pos[0];
            *(f32*)(*shadowSlot + 0x6C) = *(f32*)(c + 0x5C8);
            *(f32*)(*shadowSlot + 0x8C) = 0.9f;
            u8* shadow = *shadowSlot;
            f32 sc = (2.0f - (0.5f + 0.5f * ((120.0f + *(f32*)(item + 0x6C)) /
                                             (120.0f + *(f32*)(c + 0x5C8))))) *
                     *(f32*)(item + 0x74);
            *(f32*)(shadow + 0x74) = sc;
            *(f32*)(shadow + 0x78) = sc;
            *(f32*)(shadow + 0x7C) = 1.0f;

            f32 dx = *(f32*)(catcher + 0x68) - pos[0];
            f32 dy = *(f32*)(catcher + 0x6C) - pos[1];
            f32 dz = *(f32*)(catcher + 0x70) - pos[2];
            f32 d2 = dz * dz + (dx * dx + dy * dy);
            f32 dist = 0.0f;
            if (!(d2 <= 0.0f)) dist = sqrtf(d2);

            // Integrate: velocity gets the gravity step, position moves by dt * velocity.
            f32 vx = v[0] + 0.0f;
            f32 vy = v[1] + gravity;
            f32 vz = v[2] + 0.0f;
            v[0] = vx;
            v[1] = vy;
            v[2] = vz;
            pos[0] = pos[0] + dt * vx;
            pos[1] = pos[1] + dt * vy;
            pos[2] = pos[2] + dt * vz;

            if (pos[1] >= 512.0f) {
                // Fell off the bottom: retire the item.
                *(f32*)(*shadowSlot + 0x68) = -200.0f;
                active[i] = 0;
                landed[i] = 0;
                *count -= 1;
            } else if (pos[1] >= *(f32*)(c + 0x5C8) - 0.5f * reach && landed[i] == 0) {
                // Reached the floor line: bounce it out with the stored hop velocity.
                landed[i] = 1;
                v[0] = *(f32*)(c + 0x18C);
                v[1] = *(f32*)(c + 0x190);
                v[2] = *(f32*)(c + 0x194);
                pos[2] = *(f32*)(c + 0x5F0);
                EnsureVoiceSfxHandle();
                PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                u8* tex = NULL;
                switch (team) {
                case 1: tex = (u8*)UITextureList_GetTexture(0xACCED4C1u, 1); break;
                case 2: tex = (u8*)UITextureList_GetTexture(0xD2D850FCu, 1); break;
                case 4: tex = (u8*)UITextureList_GetTexture(0x3095961Fu, 1); break;
                case 8: tex = (u8*)UITextureList_GetTexture(0x2EFDE767u, 1); break;
                }
                if (slots[i] != NULL) {
                    UIImage_SetTexture((u32)(uintptr_t) * (void**)slots[i], (BOOL)(intptr_t)tex);  // lint:ok header takes u32
                    (*(ObjVFn*)(*(u8**)(slots[i] + 0x138) + 0x2C))(slots[i], 0x1A);
                    *(f32*)(c + i * 4 + 0x258) = 0.5f;
                    *(s32*)(c + i * 4 + 0x280) = team;
                }
            } else if (dist < 0.5f * (reach + radius) && landed[i] == 0) {
                // Close enough to the catcher.
                if (team == 8 && *(u8*)(c + 0x5AC) == 0) {
                    *(u8*)(c + 0x5AC) = 1;
                    *(f32*)(c + 0x5B4) = 0.0f;
                    (*(ObjVFn0*)(*(u8**)(c + 4) + 0x64))(c);
                    v[0] = *(f32*)(c + 0x18C);
                    v[1] = *(f32*)(c + 0x190);
                    v[2] = *(f32*)(c + 0x194);
                    if (*(f32*)(c + 0x598) <= 0.25f) v[0] = -*(f32*)(c + 0x18C);
                    landed[i] = 1;
                    EnsureVoiceSfxHandle();
                    PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                    TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.2f, 4);
                    u8* cp = *(u8**)(c + 0x59C);
                    u8* fx = *(u8**)(c + 0x604);
                    f32 px = *(f32*)(cp + 0x68);
                    f32 py = *(f32*)(cp + 0x6C);
                    f32 pz = *(f32*)(fx + 0x70);
                    UIParticleEffect_SetVisible(fx, 1);
                    fx = *(u8**)(c + 0x604);
                    *(f32*)(fx + 0x68) = px;
                    *(f32*)(fx + 0x6C) = py;
                    *(f32*)(fx + 0x70) = pz;
                    fx = *(u8**)(c + 0x604);
                    (*(ObjVFn*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
                } else if (*(u8*)(c + 0x5AC) == 0) {
                    // Caught by the catcher: item is consumed.
                    active[i] = 0;
                    *count -= 1;
                    s32 n = *missed;
                    *missed = n + 1;
                    (*(ObjVFn*)(*(u8**)(c + 4) + 0x60))(c, n);
                    pos[1] = 480.0f;
                    TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.2f, 4);
                    *(f32*)(*shadowSlot + 0x68) = -200.0f;
                    EnsureVoiceSfxHandle();
                    PlaySound(0x5842E875u, 0, 0, 0, 0, 0);
                    ScriptValue t = UITextureList_GetTexture(0x6C375453u, 1);
                    UIImage_SetTexture((u32)(uintptr_t) * (void**)(*(u8**)(c + 0x59C)),  // lint:ok header takes u32
                                       (BOOL)t);
                    u8* cp = *(u8**)(c + 0x59C);
                    (*(ObjVFn*)(*(u8**)(cp + 0x138) + 0x2C))(cp, 0x1A);
                    *(f32*)(c + 0x640) = 0.5f;
                } else {
                    v[0] = *(f32*)(c + 0x18C);
                    v[1] = *(f32*)(c + 0x190);
                    v[2] = *(f32*)(c + 0x194);
                    if (*(f32*)(c + 0x598) <= 0.0f) v[0] = -*(f32*)(c + 0x18C);
                    landed[i] = 1;
                    pos[2] = *(f32*)(c + 0x5F0);
                    EnsureVoiceSfxHandle();
                    PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                }
            }

            UIElement_SetPos((u32)(uintptr_t) * (void**)slots[i], pos);  // lint:ok header takes u32
            (*(ObjVFn*)(*(u8**)(*shadowSlot + 0x138) + 0x2C))(*shadowSlot, 0x28);
        }
    }
    *(f32*)(catcher + 0x6C) = savedY;
}

// 0x80035A04
// With a chance of n percent spawns a falling bonus item of one of four kinds (weighted by the free
// slots left in each kind's table), places it at a random x above the screen and registers it.
// Returns 1 if an item was spawned.
s32 DropCatch_SpawnBonusItem(u8* arg0, s32 arg1) {
    f32 scale = *(f32*)(arg0 + 0x5EC);
    u32 rnd = RandomU32();
    if (rnd % 100 >= (u32)arg1) return 0;

    u32 xPos = rnd % 0x172 + 0x8C;
    s32 range = (s32)*(f32*)(arg0 + 0x178);
    s32 yPos = -0x20 - (s32)(RandomU32() % (u32)range);
    s32 s1 = 10 - *(s32*)(arg0 + 0x250);
    s32 s2 = (s1 + 10) - *(s32*)(arg0 + 0x360);
    s32 s3 = (s2 + 10) - *(s32*)(arg0 + 0x420);
    s32 total = (s3 + 10) - *(s32*)(arg0 + 0x4E0);
    if (total <= 0) return 0;

    s32 pick = (s32)(rnd % (u32)total);
    s32 kind;
    ScriptValue tex;
    if (pick < s1) {
        kind = 1;
        tex = UITextureList_GetTexture(0xACCED4C1u, 0);
    } else if (pick < s2) {
        kind = 2;
        tex = UITextureList_GetTexture(0xD2D850FCu, 0);
    } else if (pick < s3) {
        kind = 4;
        tex = UITextureList_GetTexture(0x3095961Fu, 0);
    } else if (pick < total) {
        kind = 8;
        tex = UITextureList_GetTexture(0x2EFDE767u, 0);
    } else {
        return 0;
    }

    EnsureVoiceHandle();
    PlaySound(0xB30C11C0u, 0, 0, 0, 0, 0);
    EnsureVoiceHandle();
    PlaySound(0xCA63AAC7u, 0, 0, 0, 0, 0);

    u8* slots;   // element pointers (stride 4)
    u8* count;   // number of live items of this kind
    u8* used;    // per-slot in-use flags
    u8* vel;     // per-slot vec3 (stride 0xC)
    u8* state;   // per-slot state bytes
    switch (kind) {
    case 1:
        slots = arg0 + 0x198;
        count = arg0 + 0x250;
        used = arg0 + 0x1C0;
        vel = arg0 + 0x1CC;
        state = arg0 + 0x244;
        break;
    case 2:
        slots = arg0 + 0x2A8;
        count = arg0 + 0x360;
        used = arg0 + 0x2D0;
        vel = arg0 + 0x2DC;
        state = arg0 + 0x354;
        break;
    case 4:
        slots = arg0 + 0x368;
        count = arg0 + 0x420;
        used = arg0 + 0x390;
        vel = arg0 + 0x39C;
        state = arg0 + 0x414;
        break;
    default:
        slots = arg0 + 0x428;
        count = arg0 + 0x4E0;
        used = arg0 + 0x450;
        vel = arg0 + 0x45C;
        scale = *(f32*)(arg0 + 0x5F0) - lbl_805FCDE0;
        state = arg0 + 0x4D4;
        break;
    }
    if (*(s32*)count >= 10) return 0;

    for (s32 i = 0; i < 10; i++) {
        if (used[i] != 0) continue;
        u8* el = *(u8**)(slots + i * 4);
        UIImage_SetTexture((u32)(uintptr_t) * (void**)el, (BOOL)tex);  // lint:ok header takes u32
        el = *(u8**)(slots + i * 4);
        (*(VFn2*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x1A);
        el = *(u8**)(slots + i * 4);
        *(f32*)(el + 0x70) = scale;
        *(f32*)(vel + i * 0xC) = lbl_805FCDBC;
        *(f32*)(vel + i * 0xC + 4) = lbl_805FCDBC;
        *(f32*)(vel + i * 0xC + 8) = lbl_805FCDBC;
        el = *(u8**)(slots + i * 4);
        *(f32*)(el + 0x68) = (f32)(s32)xPos;
        *(f32*)(el + 0x6C) = (f32)yPos;
        el = *(u8**)(slots + i * 4);
        UIElement_SetPos((u32)(uintptr_t) * (void**)el, (f32*)(el + 0x68));  // lint:ok header takes u32
        *(s32*)count = *(s32*)count + 1;
        used[i] = 1;
        state[i] = 0;
        return 1;
    }
    return 0;
}

// 0x8003639C
// Picks a bit mask (1, 2 or 4 for a single side, else the combined mask) from three
// counters at +0x254, +0x424 and +0x364, using RandomU32 when more than one side is set.
s32 DropCatch_PickLaneMask(u8* arg0) {
    s32 r30 = 1;
    s32 r7 = *(s32*)(arg0 + 0x254);
    s32 r5 = *(s32*)(arg0 + 0x424);
    s32 r6 = *(s32*)(arg0 + 0x364);
    if (r6 + (r5 + r7) < *(s32*)(arg0 + 0x5F4)) {
        return 0;
    }
    if (r7 < r5) {
        r7 = r5;
        r30 = 4;
    } else if (r7 == r5) {
        r30 |= 4;
    }
    if (r7 < r6) {
        r30 = 2;
    } else if (r7 == r6) {
        r30 |= 2;
    }
    s32 m = r30 & 7;
    s32 cnt = (r30 & 1) + ((r30 >> 1) & 1) + ((r30 >> 2) & 1);
    if (cnt > 1) {
        s32 pick = (s32)(RandomU32() % (u32)cnt) + 1;
        s32 b0 = m & 1;
        s32 b1 = (m >> 1) & 1;
        s32 b2 = (m >> 2) & 1;
        if (b0 == pick) {
            return 1;
        }
        if (b0 + b1 == pick) {
            return 2;
        }
        if (b0 + b1 + b2 == pick) {
            return 4;
        }
    }
    return r30;
}

// 0x80036574
// Calls Challenge_PlayChatter2 once when the float at +0x6C is in (0, 0.5 * [+0x78]), the sum of the words at
// +0x424, +0x364 and +0x254 is below half of [+0x5F4] (signed compare), and the flag at +0x634 is clear.
void DropCatch_PlayChatter2(u8* p) {
    u32 cap = *(u32*)(p + 0x5F4);
    s32 half = ((s32)((cap >> 31) + cap)) >> 1;
    s32 sum = *(s32*)(p + 0x424) + (*(s32*)(p + 0x364) + *(s32*)(p + 0x254));
    f32 v = *(f32*)(p + 0x6C);
    if (v > lbl_805FCDBC && v < *(f32*)(p + 0x78) * lbl_805FCDE0 && *(u8*)(p + 0x634) == 0 && sum < half) {
        Challenge_PlayChatter2();
        *(u8*)(p + 0x634) = 1;
    }
}

// 0x80036618
// Ticks the timers at +0x640 and +0x258 and swaps textures for the state at +0x280.
void DropCatch_UpdateFaceImage(u8* arg0, f32 farg0) {
    if (*(f32*)(arg0 + 0x640) > lbl_805FCDBC) {
        *(f32*)(arg0 + 0x640) = *(f32*)(arg0 + 0x640) - farg0;
    } else {
        ScriptValue tex = UITextureList_GetTexture(0x6C375453U, 0);
        u8* img = *(u8**)(arg0 + 0x59C);
        UIImage_SetTexture(*(u32*)img, tex);
        u8* o = *(u8**)(arg0 + 0x59C);
        (*(void (**)(void*, s32))(*(u8**)(o + 0x138) + 0x2C))(o, 0x1A);
    }
    for (s32 i = 0; i < 10; i++) {
        u8* p = arg0 + i * 4;
        if (*(f32*)(p + 0x258) > lbl_805FCDBC) {
            *(f32*)(p + 0x258) = *(f32*)(p + 0x258) - farg0;
        } else {
            s32 k = *(s32*)(p + 0x280);
            if (k != 0) {
                u8* sub = NULL;
                u32 hash = 0;
                if (k == 1) {
                    sub = *(u8**)(p + 0x198);
                    hash = 0xACCED4C1U;
                } else if (k == 2) {
                    sub = *(u8**)(p + 0x2A8);
                    hash = 0xD2D850FCU;
                } else if (k == 4) {
                    sub = *(u8**)(p + 0x368);
                    hash = 0x3095961FU;
                } else if (k == 8) {
                    sub = *(u8**)(p + 0x428);
                    hash = 0x2EFDE767U;
                }
                if (sub != NULL) {
                    UIImage_SetTexture(*(u32*)sub, UITextureList_GetTexture(hash, 0));
                    (*(void (**)(void*, s32))(*(u8**)(sub + 0x138) + 0x2C))(sub, 0x1A);
                    *(s32*)(p + 0x280) = 0;
                }
            }
        }
    }
}
}

extern "C" {
void    GameLog(int level, int category, const char* fmt, ...);             // 0x8000B2F0

extern const char lbl_805F9648[];
}

extern "C" {
// 0x801DB498
// Logs a0 as a string at level 1, category 3. Does nothing if a0 is NULL.
void Print(u32 a0) {
    if (a0 == 0) return;
    GameLog(1, 3, lbl_805F9648, (const char*)(uintptr_t)a0);
}
}

extern "C" {
extern f32 lbl_805FCE14;

extern f32 lbl_803C4DD8[4];
}

extern "C" {
// 0x800367AC
// Sets the vector at lbl_803C4DD8 to (c0, c1, c0).
void fn_800367AC(void) {
    lbl_803C4DD8[0] = lbl_805FCDBC;
    lbl_803C4DD8[1] = lbl_805FCE14;
    lbl_803C4DD8[2] = lbl_805FCDBC;
}
}
