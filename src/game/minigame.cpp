#include "types.h"
#include "engine/math.h"
#include <stdint.h>
#include "game/fp_convert.h"
#include "game/part.h"
#include <math.h>
#include <stddef.h>
#include "game/node_ref.h"
#include <string.h>
#include "revolution.h"
#include "engine/rend.h"
#include "game/character.h"
#include <stdarg.h>
#include <stdio.h>
#include "engine/view.h"
#include "game/script_callbacks.h"
#include "game/clip_ring.h"
#include "game/game.h"
#include "engine/engine.h"
#include <stdlib.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   AudioSetPaused(void* audio, int paused);                  // 0x801FF708 (provisional)

u32    RandomU32(void);

void   SaveRecordBestTime(u8* s, s32 i, u32 t);                  // 0x80225C1C

void*  ScreenSetFindElement(void* set, u32 hash);

void*  ScreenSetsCurrent(void* sets);

u32    StringHash(const char* s);

int    SysSprintf(char* buf, const char* fmt, ...);

void   UISetText(void* el, const char* text, s32 a);

s32    WorldGetPhase(void* world);                               // 0x800D83A8

void   fn_800D83B8(u8* a3, s32 a4);                              // 0x800D83B8

u8*    Instructions_Construct(u8* p, s32 a);                                // 0x80074CC8 (base ctor)

u8*    World_FindObjectKind15(u32 a0);                                      // 0x800E4D7C

void   NISCamera_SetPropFlag(u8* p);                                      // 0x800E4C30

void   NISCamera_ClearPropFlag(u8* p);                                      // 0x800E4C70

s32    fn_801C79A4(u8* p);                                       // 0x801C79A4

void Challenge_ReleaseSlot(u8* p, s32 slot);                         // 0x801C79E4

void*  UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C

s32 UIElement_AttachAnimPlayer(void*, void*, s32);  // 0x8019BBA4

void   operator_delete(void* p);                                 // 0x801D426C

extern u8   gAudio[];

extern u8   gGame[];

extern "C++" void* gScreenSets;

extern u8 gWorldState[];                // first word is a pointer to the world block

extern u8   gChallengeChatterVoices[];             // 0x80355940 (4 ints, reset to -1)

extern u8   gChallengeGameVtable[];             // 0x80355970

extern u8   gParticleEffectMgr[];             // 0x8047C760 (effect manager)

extern f32  lbl_805FC8E0;               // 0x805FC8E0 (float constant)

extern f32  lbl_805FC8F0;               // 0x805FC8F0

extern f32  lbl_805FC8F4;               // 0x805FC8F4

extern f32  lbl_805FC8F8;               // 0x805FC8F8

extern s32  gChallengeSecondsLeft;               // 0x805FAF90

extern s32  gChallengeCountdown;               // 0x805FAF94 (countdown)

extern u8   gChallengeCountdownFlag;               // 0x805FAF98

extern u8   gChallengeCountdownLatched;               // 0x805FAF99

extern u8   gChallengeLowTimeShown;               // 0x805FAF9A

extern u8   gChallengeTimerStopped;               // 0x805FAF9B

extern s32  lbl_805FAF9C;               // 0x805FAF9C

extern s32  gChallengeMusicHash;               // 0x805FAFA0

extern u32 gCursorElementHash;               // 0x805FAFA4

extern s32  gChallengeLastRollSecond;               // 0x805FAFA8

extern u8*  gCurrentExperiment;               // 0x805FB134 (experiment object)

extern u8*  gSaveSystem;               // 0x805FBBE0 (save block pointer)

typedef s32 (*VFn2)(void* obj, s32 a);
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);                                // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                                                   // 0x80070458

void  ScopedLockCtor(ScopedLock* l);                                                          // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);                                               // 0x801F53B0

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);                // 0x801C80E0

u8*   GameEntity_Delete(u8* p, s32 del);                                                            // 0x80062CE0 (base dtor)

void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);                                         // 0x800690D4 (base ctor)

u8*   fn_8006FBDC(void);                                                                      // 0x8006FBDC

void  fn_800712B4(void);                                                                      // 0x800712B4

void  fn_800712B8(void);                                                                      // 0x800712B8

void  fn_801C849C(u8* mgr, u8* item);                                                         // 0x801C849C

void* MemAllocCounted(s32 n);                                                                     // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                                                   // 0x80209814

extern "C++" void* gEventMgr;            // 0x805FB6C8

extern u8    gEntityBrainChunkVtable[];       // 0x8035B068 (vtable)

extern s32   lbl_80346520[];       // 0x80346520

extern s32   lbl_80346530[];       // 0x80346530

extern s32   lbl_80346540[];       // 0x80346540

extern s32   lbl_80346550[];       // 0x80346550

extern f32   lbl_80346560[];       // 0x80346560

extern f32 lbl_803464F0[];         // 0x803464F0

extern s32   lbl_80346750[];       // 0x80346750

extern s32   lbl_80346760[];       // 0x80346760

extern f32   lbl_80346770[];       // 0x80346770

extern f32   lbl_80346780[];       // 0x80346780

extern f32   lbl_80346790[];       // 0x80346790

extern void* gVoiceSfxHandle;         // 0x805FBBAC (voice SFX handle)
}

typedef u8*  (*GetSubFn)(u8*);

typedef void (*SetFlagFn)(u8*, s32);

typedef void* (*SpawnFn)(void*, u32, const f32*, void*);

static const f32 kU32ToUnit = 2.3283064e-10f;  // 1 / 2^32

typedef void (*VFn_ps)(void*, s32);

extern "C" {
void GameFlowSignal(s32 id, s32 a, s32 b);                      // 0x8000C7F4
}

struct StringTable;

extern "C++" StringTable* gStringTable;                         // 0x805FB910

extern const char gEmptyString[];                               // 0x805F8200 (empty string)

extern "C" {
f32   fn_8018BE30(u8* p, f32 t);                                     // 0x8018BE30

f32 AnimGetTime(void* anim);  // 0x8018BE78

u8*   PhysicsBody_FindShapeByKey(u8* p, u32 key);                          // 0x801B161C

void* PhysicsBodyGetBase(u8* list);                                // 0x801B18E4

void   UIWidgetPlayAnimLoop(void* w, u32 anim, s32 n);               // 0x8019BB1C

void   CatchObject_Release(void* obj, s32 a);                        // 0x80030A98

s32    fn_8019BC80(u8* arg0, u32 arg1);                              // 0x8019BC80

extern u8  gScriptCtx[];           // 0x803C4298
}

typedef void (*VFn)(void* self, f32 a);

extern "C" {
void  CatchObject_SetLane(void* obj, void* lane);                     // 0x80030348

void  BrainToss_SetActivePowerUp(u8* self, void* val);                               // 0x8008139C

extern f32 lbl_80346710[];          // 0x80346710

extern f32 lbl_80346720[];          // 0x80346720

extern f32 lbl_80346730[];          // 0x80346730

extern f32 lbl_80346740[];          // 0x80346740

extern u8  gBTPUSpreadShotVtable[];          // 0x8035B4B8 (power-up effect vtables, one per type)

extern u8  gBTPUHeatSeekerVtable[];          // 0x8035B4E8

extern u8  gBTPUFlickerVtable[];          // 0x8035B518

extern u8  gBTPUFreezeVtable[];          // 0x8035B548

extern u8  gBTPUAimSpeedVtable[];          // 0x8035B570

extern u8  gBTPURangeLockVtable[];          // 0x8035B5A0

extern u8  gBTPUMultishotVtable[];          // 0x8035B5D0

extern u8  gBTPUPointMultiplierVtable[];          // 0x8035B600

extern u8  gBTPUDropMeatVtable[];          // 0x8035B638

extern u8  gBTPURechargeVtable[];          // 0x8035B668

extern u8  lbl_8035B698[];          // 0x8035B698 (base effect vtable)
}

struct PathFollower;

extern "C" {
s32    PathGetNodeId(PathFollower* p);                               // 0x800D56F8

void   SessionDisableFor(void* session, s32 id, f32 time);           // 0x80012820
}

extern f32 gBrainChunkGravity[];

extern f32 lbl_805FD808;

typedef void (*VFnI)(u8*, s32);

extern "C" {
u8* DiggingChallenge_Init(u8* p);                                         // 0x80023884

u8* SkullPuzzle_Init(u8* p);                                         // 0x80025A28

u8* BugCatching_Init(u8* p);                                         // 0x80028038

u8* FieldRepair_Init(u8* p);                                         // 0x8002C83C

u8* GemMining_Init(u8* p);                                         // 0x800314F8

u8* DropCatch_Init(u8* p);                                         // 0x80034084

u8* ScrubChallenge_Construct(u8* p);                                         // 0x80037324

u8* ChestSmash_Construct(u8* p);                                         // 0x80038618

u8* TomatoSlap_Construct(u8* p);                                         // 0x80039CF8

void LabSetChallenge(u8* lab, s32 idx);                            // 0x802188B8
}

extern "C++" void* gLab;                                        // 0x805FBBC8


extern "C" {
void  ParticleEmitter_SetDirection(u8* obj, const f32* v);                             // 0x801CA004

void  ParticleEmitter_InitDirection(u8* obj, const f32* v);                             // 0x801CA30C

extern f32 lbl_805FD800;                  // 0x805FD800 (0.0f)

extern f32 lbl_805FD838;                  // 0x805FD838 (+epsilon)

extern f32 lbl_805FD83C;                  // 0x805FD83C (-epsilon)
}

static const u32 kHashBucket = 0x17C7F120u;  // "Bucket"

extern "C" {
u32   SoundVoice_IsActive(s32 handle);                                   // 0x8020A9A8
}

// Sound hashes of the two ambient chatter sounds (names unresolved).
static const u32 kHashChatterA = 0x06112941u;

static const u32 kHashChatterB = 0x488AF532u;

extern "C" {

void CatchObject_Init(u8* p);                                          // 0x80030228

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

u8* ShakeRecognizer_Construct(u8* p, s32 a4);                                   // 0x801F9C2C

void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);     // 0x8032F1E8

u8* CatchObject1_Init(u8* p);

u8* CatchObject1_Delete(u8* p, s32 del);

u8* CatchObject4_Init(u8* p);

u8* CatchObject4_Delete(u8* p, s32 del);

u8* CatchObject3_Init(u8* p);

u8* CatchObject3_Delete(u8* p, s32 del);

u8* CatchObject2_Init(u8* p);

u8* CatchObject2_Delete(u8* p, s32 del);

u8* CatchObject5_Init(u8* p);

u8* CatchObject5_Delete(u8* p, s32 del);

extern u8 gSewerScooperVtable[];

extern f32 lbl_805FC5E8[];

extern f32 lbl_805FC5F0[];

extern void* gCatchMinigame;

void ScreenSetsFlush(void* sets);

extern u8   gConversationStarted;                       // 0x805FB0E0 (byte flag)
}

typedef void (*VFnS32)(void* self, s32 a);             // virtual slot (self, int)

typedef void (*VFnF32)(void* self, f32 a);             // virtual slot (self, float)

static const u32 kHashQualityGauge = 0x43F7F50Au;  // "QUALITY"

extern "C" {
BOOL  PartAllowedAtRank(void* coll, s32 defIndex, s32 tier);       // 0x802191CC

void  PartComputeRequiredRank(void* lab, s32 defIndex, s32 tierIndex);

void  UISetProgress(void* obj, f32 t);

s32   UISlider_SetMinValueImpl(u8* a3, f32 f1);                                 // 0x801A403C (leaf)

s32   UISlider_SetMaxValueImpl(u8* a3, f32 f1);                                 // 0x801A4050 (leaf)

s32   UISlider_SetEaseSpeed(u8*, f32);                                       // 0x801A4078

f32   UISlider_GetShownValue(u8* a3);                                         // 0x801A4084

extern u32 lbl_803476C8[10];       // 0x803476C8 (5 element hashes per action slot, 2 slots)

extern u32 lbl_805FC838[2];        // 0x805FC838

extern u32 lbl_805FC840[2];        // 0x805FC840

extern u32 lbl_805FC860[2];        // 0x805FC860 (damage text hashes)

extern u32 lbl_805FC868[2];        // 0x805FC868 (cost text hashes)

extern u32 lbl_805FC870[2];        // 0x805FC870 (damage text hashes)

extern u32 lbl_805FC878[2];        // 0x805FC878 (cost text hashes)

void  UISetNumber(void* el, s32 n);                             // 0x8019F2A8

s32   UISetTexture(u8* el, s32 tex);                          // 0x801A11FC

u8*   InventoryIcon_Lookup(u8* rec);                                     // 0x801186FC

void* LabUI_GetPartIconTexture(void* def, s32 flag);                         // 0x8011AD88

u8*   LabGetRewardEntry(void* lab, s32 a);                            // 0x80218B8C
}

extern "C++" void* gStringTable2;          // 0x805FB90C

struct Rec4C { u32 w[19]; };   // 0x4C-byte db record, copied by value

extern "C" {
s32      InstructionsGetCurrent(void);                                              // 0x80074D48 (current minigame object, may be 0)

s32      Instructions_CanExit(u8* p);                                             // 0x80075298

void     Instructions_MarkExited(u8* p);                                             // 0x800752F4
}

extern void* gSkullPuzzle;          // 0x805FAFB8 (puzzle object: +0xB8/+0xB9 mirror flags, +0xB4 cursor)

extern s32   gAncientPuzzleChatterState;          // 0x805FAFBC

extern u8    gAncientPuzzleChatter2Allowed;          // 0x805F8310

extern f32   lbl_805FC99C;          // 0x805FC99C (0.5f)

extern "C" {
void* TextureLoadShared(const char* name);                 // 0x80109330 (texture lookup by name)

typedef s32 (*UIVFn)(u8*, s32);

f32  fn_8033F1FC(f32 a, f32 b);                            // 0x8033F1FC

void BrainChunk_SetupToss(u8* obj);                                 // 0x80081F04

extern f32 lbl_803464D8[];             // 0x803464D8

extern f32 lbl_803464E4[];             // 0x803464E4
}

static const f32 kHalfPi = 1.5707964f;

static const f32 kTwoOverPi = 0.63661975f;

extern "C" {
int   strcmp(const char* a, const char* b);

extern u8   lbl_80355D58[];         // 0x80355D58 (puzzle script name table)

// Callees (prototypes from their defining files or from the asm)
void*  CharacterFind(s32 id);                                   // 0x800E876C

void fn_8006D248(u8* obj, s32 value);        // 0x8006D248 (stores value at obj+0x268)

void ScreenSetsActivate(void* sets, u32 hash);       // 0x8018D70C

extern const char gStrPageOneOfOne[];                    // "1 / 1"

extern u8  lbl_803466B0[];          // 0x803466B0 (f32 table)

extern f32 lbl_80346640[];          // 0x80346640 (f32 table)

extern f32 lbl_80346650[];          // 0x80346650 (f32 table)

extern f32 lbl_80346660[];          // 0x80346660 (f32 table)

void  MemFreeSmall(void* p);                                    // 0x801D4340

void  TextureRelease(void* tex);                                // 0x80184028

void  PtrArray_Remove(u8* p, u8* key);                              // 0x801B3378

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

extern u8  gAncientPuzzleVtable[];       // 0x80357408 (vtable)

void  fn_8002238C(void);                                                       // 0x8002238C

void  fn_800223D4(void);                                                        // 0x800223D4

extern u8  gBrainChunkPropStates[];

extern f32 lbl_805FD8C8;

extern f32 lbl_805FD8D0;

extern f32 lbl_805FD8F0;

typedef u8* (*GetChildFn)(u8* self);

extern f32 lbl_805FCCD4;     // 0x805FCCD4

extern f32 lbl_805FCCD8;     // 0x805FCCD8

extern f32 lbl_803464C8[];   // 0x803464C8 (float table indexed by Experiment_GetGrade)

extern f32 lbl_805FCCC8;

typedef void (*FnVoidPP)(u8*, u8*);

ScriptValue SetPropState(u8* prop, u32 state, s32 a2);            // include/game/script_callbacks.h:1302

extern f32 lbl_805FCC20;                                                    // 0x805FCC20 (float constant)

extern f32 lbl_805FCC3C;                                                    // 0x805FCC3C (float constant)

extern f32 lbl_805FD8CC;   // 0x805FD8CC (float constant, default value)

extern f32 lbl_803466E0[]; // 0x803466E0 (float table indexed by Experiment_GetGrade)

void fn_80022390(void);

void fn_800223D8(void);

void SoundVoiceHandle_Release(s32 handle);

s32 RegisterDiggingScriptFuncs(void);

s32 RegisterBugCatchingScriptFuncs(void);

s32 RegisterMachineScriptFuncs(void);

s32 RegisterCatchMinigameScriptFuncs(void);

s32 ChestSmash_RegisterScriptFuncs(void);

void RegisterGemMiningScriptFuncs(void);
}

extern "C++" u8    lbl_80346700[];             // s32 table indexed by Experiment_GetGrade

extern "C++" u8    gEntityBrainTossHandVtable[];             // vtable

extern "C" {
u8* BrainTossFindTurntableLocator(void);                   // 0x80081A34

void* fn_801B50FC(u8* p);               // 0x801B50FC

extern u8 lbl_803C4D60[];           // 0x803C4D60

extern u8 lbl_803C4D70[];           // 0x803C4D70

extern f32 lbl_805FCC24;  // 0x805FCC24 (float constant)

extern f32 lbl_805FCCA0;  // 0x805FCCA0 (float constant)

extern f32 lbl_805FCCC0;  // 0x805FCCC0 (float constant)

s32  RegisterScriptFunc(const char* name, s32 type, void* fn);  // 0x801DC91C

void PuzzleRepositionCursor(void);

void PuzzleMovePiece(void);

s32  PuzzlePiecePlaced(void);

void ShowCompletePuzzle(void);

void PuzzleSetCursor(s32 unused, u32 hash);

extern u8 lbl_803C69A8[];  // 0x803C69A8 (3-float record)

extern u8 lbl_803C69B8[];  // 0x803C69B8 (3-float record)

extern u8 lbl_803C69C8[];  // 0x803C69C8 (3-float record)

extern f32 lbl_805FD848;  // 0x805FD848 (float constant)

extern f32 lbl_805FD870;  // 0x805FD870 (float constant)

extern f32 lbl_805FD87C;  // 0x805FD87C (float constant)

extern f32 lbl_805FD878;  // 0x805FD878 (float constant)
}

extern "C++" f32 lbl_805FC990;      // 0x805FC990: float 0.0f

extern s32 gScreenHeight;         // 0x805F938C

extern s32 gScreenWidth;          // 0x805F9388

typedef u8*  (*VFnPtr)(u8*);

extern "C" {
u8*    StridedArray_GetAt(u8* list, s32 index);                                                // 0x8019552C

s32   fn_8019555C(u8* list);                                                           // 0x8019555C

void  UIAnimTrack_GetValue(u8* out, u8* key);                                                   // 0x801AA760

s32   fn_80336BF8(u8* file, const char* fmt, ...);                                     // 0x80336BF8

void  fn_8033B09C(void);                                                               // 0x8033B09C

extern u8   __files[];              // 0x803B4978

extern f32 lbl_805FC928;            // 0.0f
}

typedef void (*ElemFn)(void*, s32);

typedef void (*ObjFn)(void*);

extern "C" {
s32  __cvt_fp2signed(s32 v);                                         // 0x80332ED0 (integer abs)

f32  cosf(f32 x);                                                    // 0x8033EC98 (MSL)

f32  sinf(f32 x);                                                    // 0x8033F0A4 (MSL)

extern f32 lbl_805FC9C4;              // 0x805FC9C4 (2.3283064e-10f, 1 / 2^32)

extern f32 lbl_805FC9C8;              // 0x805FC9C8 (-45.0f)

extern f32 lbl_805FC9CC;              // 0x805FC9CC (90.0f)

extern f32 lbl_805FC9D0;              // 0x805FC9D0 (65.0f)

extern f32 lbl_805FC9D4;              // 0x805FC9D4 (20.0f)

extern f32 lbl_805FC9D8;              // 0x805FC9D8 (0.08726646f)

extern f32 lbl_805FC9DC;              // 0x805FC9DC (-1.0f)

extern f32 lbl_805FC9E0;              // 0x805FC9E0 (0.017453292f)

extern f32 lbl_805FC9E4;              // 0x805FC9E4 (0.7f)

extern f32 lbl_805FC9E8;              // 0x805FC9E8 (640.0f)

extern f32 lbl_805FC9EC;              // 0x805FC9EC (480.0f)

void     fn_800222F0(void);

void     __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

u8*      CatchObject_Delete(u8* p, s32 del);                                   // 0x80030270

u8*      ShakeRecognizer_Delete(u8* p, s32 del);

extern u8  lbl_805FCA28;     // 0x805FCA28 (6-byte key string)

extern u8  lbl_805FCA29;     // 0x805FCA29

extern u8  lbl_805FCA2A;     // 0x805FCA2A

extern u8  lbl_805FCA2B;     // 0x805FCA2B

extern u8  lbl_805FCA2C;     // 0x805FCA2C

extern u8  lbl_805FCA2D;     // 0x805FCA2D

extern f32 lbl_805FCA30;     // 0x805FCA30 (0.1f)
}

static const u32 kHashChatterC = 0x0FE1E172u;   // chatter sound C (no name known)

extern f32 lbl_805FCCDC;

extern f32 lbl_805FCCE0;

extern f32 lbl_805FCCE4;

extern f32 lbl_805FCCE8;

extern "C" {
void TimedRumble(s32 chan, f32 strength, u32 a2);

void UIElement_PlayUIAnim(u32 element, u32 anim);

void CatchObject_Tick(u8* p);

s32 UIAnimPlayer_SetRate(u8* a3, f32 rate);

void  BrainToss_GetRingPoint(u8* out, u8* obj, s32 idx, f32 t);             // 0x80081004

f32   BrainToss_GetAngleTo(u8* obj, u8* p);                               // 0x80081210

f64   fn_8033F1F4(f64 x);                                        // 0x8033F1F4 (MSL acos)

extern f32  lbl_80346500[];       // 0x80346500

extern f32  lbl_80346510[];       // 0x80346510

extern f32  lbl_80346600[];       // 0x80346600

extern f32  lbl_80346610[];       // 0x80346610

void  BrainChunk_CopyTossFrom(u8* arg0, u8* arg1);                       // 0x800822A8
}

typedef u8* (*GetFn)(void* self);            // virtual slot returning an object pointer

extern u8 lbl_805FB131;

extern "C" void Challenge_ClearResult(void);

extern "C" void CatchObject_PlayAnim(u8*, f32);

extern "C" {
s32 RegisterPuzzleScriptFuncs(void);  // 0x80025CE0

u8* CatchMinigame_Init(u8* p);  // 0x8002DE9C

s32 PuzzleTimeout(void);  // 0x80025D98

s32 PuzzleSelectPiece(void);  // 0x80025DB4

const char* SkullPuzzle_PieceTextureName(u8* p, s32 idx, const char* name);  // 0x80027E50

void CatchMinigame_CountResult(u8* obj, s32 kind);  // 0x8002FE14

void CatchObject_Launch(void* obj, const f32 target[3], f32 speed);  // 0x80030414

void CatchMinigame_UpdateObjects(void* g, f32 dt);  // 0x8002FFBC

void BrainToss_ThrowChunk(u8* mgr, u8* chunk, s32 idx, f32 t);  // 0x8007EF04

void fn_80085C34(u8* arg0, s32 arg1);  // 0x80085C34

void BrainHand_GetHoldPos(f32* arg0, u8* arg1);  // 0x8008684C
}

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

// Pose setup shared by the brain chunk ctor/dtor/reset: position (0, 0, 100) and flag bits.
static inline void BrainChunkResetPose(u8* obj) {
    u8* p = *(u8**)(obj + 0x4);
    *(f32*)(p + 0x0) = 0.0f;
    *(f32*)(p + 0x4) = 0.0f;
    *(f32*)(p + 0x8) = 100.0f;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x8000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x4000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
}

extern "C" {
// Shows string table entry strIdx on the hint element, speaks the voice line and plays sfx.
static void HintShowText(u8* el, void* aux, u32 strIdx, u32 sndHash) {
    u8* strs = *(u8**)gStringTable;
    const char* text = gEmptyString;
    if (strs != NULL && *(u32*)((u8*)gStringTable + 0xC) > strIdx) text = *(const char**)(strs + strIdx * 4);
    UISetText(el, text, 0);
    UIElement_AttachAnimPlayer(el, aux, 0xA);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(sndHash, 0, 0, 0, 0, 0);
}
}

// Flags on a scene object definition: position/orientation dirty bits (0x8000, 0x4000, 0x10000000).
static inline void MarkTransformDirty(u8* def) {
    *(u32*)(def + 0x20) |= 0x8000;
    *(u32*)(def + 0x20) |= 0x10000000;
    *(u32*)(def + 0x20) |= 0x4000;
    *(u32*)(def + 0x20) |= 0x10000000;
}

extern "C" {
// Allocates and constructs a lab experiment object, installs it in gCurrentExperiment and switches
// the save system's game state to `state` (remembering the previous one).
static void LabStartExperiment(s32 size, u8* (*ctor)(u8*), s32 state) {
    u8* obj = (u8*)MemAllocCounted(size);
    if (obj != NULL) {
        obj = ctor(obj);
    }
    gCurrentExperiment = obj;
    u8* s = gSaveSystem;
    s32 old = *(s32*)(s + 0x108);
    *(s32*)(s + 0x10C) = old;
    *(s32*)(s + 0x108) = state;
    *(s32*)(s + 0x104) = -1;
    if (old == -1) {
        *(s32*)(s + 0x10C) = *(s32*)(s + 0x108);
    }
}

// Calls virtual slot 0x2C of the object's controller (the object at +0x138) with the object.
static void ObjControllerCall(u8* o, s32 arg) {
    (*(VFnI*)(*(u8**)(o + 0x138) + 0x2C))(o, arg);
}

// Shared test of Challenge_PlayChatter0 / Challenge_PlayChatter1: the experiment object (only if its tag at +0 is 0)
// must have the float at +0x6C >= 2.0 and none of the four sound handles may still be playing.
// (The original reads +0x6C even through a NULL object; NULL is treated as "not ready" here.)
static BOOL ChatterReady(void) {
    u8* obj = gCurrentExperiment;
    if (obj != NULL && *(s32*)obj != 0) obj = NULL;
    if (obj == NULL || !(*(f32*)(obj + 0x6C) >= 2.0f)) return 0;   // lbl_805FC908
    for (s32 i = 0; i < 4; i++) {
        if (SoundVoice_IsActive(*(s32*)(gChallengeChatterVoices + i * 4)) != 0) return 0;
    }
    return 1;
}
}

// Localized string for a text hash (as inlined in the HUD callbacks): "Not found" when the hash is
// unknown, otherwise the entry of the matching string table (empty string when out of range).
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return "Not found";
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        const char** arr = *(const char***)((u8*)gStringTable2 + 0x0);
        if (arr != NULL && ((u32)id & 0x7FFFFFFFu) < *(u32*)((u8*)gStringTable2 + 0xC)) {
            return arr[(u32)id & 0x7FFFFFFFu];
        }
        return "";
    }
    const char** arr = *(const char***)((u8*)gStringTable + 0x0);
    if (arr != NULL && (u32)id < *(u32*)((u8*)gStringTable + 0xC)) return arr[id];
    if (id == -1) return "NOT FOUND";
    return "";
}

extern "C" {
// Flips the x / y scale of a UI element when the puzzle mirror flags are set and refreshes it
// (virtual slot 0x2C, code 0x18).
static void MirrorScale(u8* el, bool flipX, bool flipY) {
    if (flipX) {
        *(f32*)(el + 0x74) = -1.0f * *(f32*)(el + 0x74);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18);
    }
    if (flipY) {
        *(f32*)(el + 0x78) = -1.0f * *(f32*)(el + 0x78);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18);
    }
}

// Largest root of |P + D*t - C|^2 = r2 in the xy plane (P = (px,py), D = (dx,dy)); on success
// stores the hit point P + D*t in *hx, *hy and returns 1, returns 0 if the ray misses.
static int RayCircleHit(f32 px, f32 py, f32 dx, f32 dy, f32 cx, f32 cy, f32 r2, f32* hx, f32* hy) {
    f32 a = dx * dx + dy * dy;
    f32 b = 2.0f * (dx * (px - cx) + dy * (py - cy));
    f32 c = (cy * cy + (cx * cx + (px * px + py * py))) - (r2 + 2.0f * (px * cx + py * cy));
    f32 disc = b * b - 4.0f * a * c;
    if (disc < 0.0f) {
        return 0;
    }
    f32 root = SqrtGuard(disc);
    f32 t0 = (-b + root) / (2.0f * a);
    f32 t1 = (-b - root) / (2.0f * a);
    f32 t = t0 > t1 ? t0 : t1;
    *hx = px + dx * t;
    *hy = py + dy * t;
    return 1;
}
}

// Puzzle piece alignment test: not locked, and within 40 units of its target and 0.3 rad of upright.
static inline s32 PuzzlePieceAligned(u8* piece) {
    s32 r5 = 0, r6 = 0, r7 = 0;
    if (*(u8*)(piece + 0x44) == 0 && fabsf(*(f32*)(*(u8**)piece + 0x68) - *(f32*)(piece + 0x4)) < 40.0f) r7 = 1;
    if (r7 != 0 && fabsf(*(f32*)(*(u8**)piece + 0x6c) - *(f32*)(piece + 0x8)) < 40.0f) r6 = 1;
    if (r6 != 0 && fabsf(*(f32*)(*(u8**)piece + 0x98)) < 0.3f) r5 = 1;
    return r5;
}

static u8* CallSlot0C(u8* obj) {
    return (*(VFnPtr*)(*(u8**)obj + 0xC))(obj);
}

extern "C" {
// Applies one rotation step to the element at +0x18C of a wobble slot: the z rotation (+0x98)
// changes by +/-0.0872665 (5 degrees) depending on the sign of the slot's step at +0x198; x/y get +0.
static void WobbleStep(u8* p) {
    s32 step = *(s32*)(p + 0x198);
    f32 d = lbl_805FC9D8;
    if (step < 0) {
        d = d * lbl_805FC9DC;
    } else if (step == 0) {
        d = lbl_805FC990;
    }
    u8* el = *(u8**)(p + 0x18C);
    f32 x = *(f32*)(el + 0x90) + lbl_805FC990;
    f32 z = *(f32*)(el + 0x98);
    f32 y = *(f32*)(el + 0x94) + lbl_805FC990;
    f32 r = z + d;
    *(f32*)(el + 0x90) = x;
    *(f32*)(el + 0x94) = y;
    *(f32*)(el + 0x98) = r;
    el = *(u8**)(p + 0x18C);
    (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
}
}

// Pointer-slot helpers for virtual calls that go through a sub-object stored at +0x138.
// Loads the sub-object at obj+0x138, then calls its slot at +0x2C with (obj, arg).
static void CallSub138Slot2C(u8* obj, s32 arg) {
    u8* sub = *(u8**)(obj + 0x138);
    ((void (*)(u8*, s32))(*(void**)(sub + 0x2C)))(obj, arg);
}

extern "C" {
// Marks a prop active: state byte +0x268 = 1 (plus the inlined "wake" flags the first time), then
// sets bits 0x8000/0x10000000/0x4000/0x10000000 in the flags word at +0x20 of its sub-object (+4).
static void ActivateProp(u8* o) {
    u8* p;
    if (*(u8*)(o + 0x268) != 1) {
        *(u8*)(o + 0x268) = 1;
        if ((*(GetSubFn*)(*(u8**)o + 0xC))(o) != NULL) {
            u8* q = (*(GetSubFn*)(*(u8**)o + 0xC))(o);
            *(u32*)(q + 0x8) |= 2;
        }
        p = *(u8**)(o + 0x4);
        *(u32*)(p + 0x20) |= 2;
        *(s32*)(o + 0x2B4) = 0;
    }
}

// Sets the position (x, y, z) of the prop's sub-object (+4) and the four flag bits in +0x20.
static void PlaceProp(u8* o, f32 x, f32 y, f32 z) {
    u8* p = *(u8**)(o + 0x4);
    *(f32*)(p + 0x0) = x;
    *(f32*)(p + 0x4) = y;
    *(f32*)(p + 0x8) = z;
    p = *(u8**)(o + 0x4);
    *(u32*)(p + 0x20) |= 0x8000;
    p = *(u8**)(o + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
    p = *(u8**)(o + 0x4);
    *(u32*)(p + 0x20) |= 0x4000;
    p = *(u8**)(o + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
}
}

// The script passes object addresses as integers (Win32 build: pointers are 32-bit).
static inline u8* Obj(u32 a) { return (u8*)(uintptr_t)a; }

extern "C" {
// 0x8001A6B0
// Sets up the part-result "quality" screen: name, quality gauge and percentage, defect or
// enhancement icon, the two action panels (attack limb highlights), part type icon, rank warning.
void minigame_gameflow_control_result_animate_quality_enter(void) {
    char buf[16];
    u32 limbs[10];
    u32 attackIcon[2];
    u32 defendIcon[2];

    u8* part = gLab != NULL ? *(u8**)((u8*)gLab + 0x3C) : NULL;
    if (gLab != NULL && part != NULL) {
        PartQuery_SetPart();
    }
    UIText_SetString_TextID(0xB7CE8A9Du, PartQuery_GetName());
    UIText_SetString_Int(0x4B75FCD1u, 0);
    s32 quality = PartQuery_GetQuality();
    SysSprintf(buf, "%d%%", quality);
    UIText_SetString(0xA03393A2u, (BOOL)(intptr_t)buf);  // lint:ok header takes BOOL
    u8* gauge = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), kHashQualityGauge);
    UISlider_SetMinValueImpl(gauge, 0.0f);
    UISlider_SetMaxValueImpl(gauge, 100.0f);
    (*(VFnS32*)(*(u8**)(gauge + 0x138) + 0x30))(gauge, 0x80000);
    UISetProgress(gauge, (f32)quality);
    (*(VFnF32*)(*(u8**)(gauge + 0x138) + 0x18))(gauge, 0.0f);
    UISlider_SetEaseSpeed(gauge, 0.33333334f);
    if (PartQuery_GetDefectName() != 0) {
        UIText_SetString_TextID(0xA83D90D0u, PartQuery_GetDefectName());
        UIImage_SetTexture(0xA98E73C6u, (BOOL)(intptr_t)PartQuery_GetDefectTexture());
        UIElement_SetVisibleFlag(0x938AC70Du, 1u);
        UIElement_SetVisibleFlag(0xCDC803FBu, 0u);
    } else if (PartQuery_GetEnhancementName() != 0) {
        UIText_SetString_TextID(0xA83D90D0u, PartQuery_GetEnhancementName());
        UIImage_SetTexture(0xA98E73C6u, (BOOL)(intptr_t)PartQuery_GetEnhancementTexture());
        UIElement_SetVisibleFlag(0xCDC803FBu, 1u);
        UIElement_SetVisibleFlag(0x938AC70Du, 0u);
    } else {
        UIElement_SetVisibleFlag(0xA83D90D0u, 0u);
        UIElement_SetVisibleFlag(0xA98E73C6u, 0u);
        UIElement_SetVisibleFlag(0xB204BD0Fu, 0u);
        UIElement_SetVisibleFlag(0xCDC803FBu, 0u);
        UIElement_SetVisibleFlag(0x938AC70Du, 0u);
    }
    UIText_SetString_TextID(0x1285C538u, PartQuery_GetActionName(0u));
    UIText_SetString_Int(0x5C9C9652u, 0);
    UIText_SetString_Int(0xC595C7E8u, 0);
    UIText_SetString_TextID(0x8B8C9482u, PartQuery_GetActionName(1u));
    UIText_SetString_Int(0xB292F77Eu, 0);
    UIText_SetString_Int(0x2CF662DDu, 0);
    for (s32 i = 0; i < 10; i++) limbs[i] = lbl_803476C8[i];
    attackIcon[0] = lbl_805FC838[0];
    attackIcon[1] = lbl_805FC838[1];
    defendIcon[0] = lbl_805FC840[0];
    defendIcon[1] = lbl_805FC840[1];
    for (s32 a = 0; a < 2; a++) {
        if (PartQuery_IsActionAttack(a) != 0) {
            for (s32 l = 0; l < 5; l++) {
                if (PartQuery_AttackTargetsLimb(a, l) != 0) {
                    UIElement_PlayUIAnim(limbs[a * 5 + l], 0xE12D1897u);
                } else {
                    UIElement_PlayUIAnim(limbs[a * 5 + l], 0xB4E9B641u);
                }
            }
            UIElement_SetVisibleFlag(attackIcon[a], 1u);
            UIElement_SetVisibleFlag(defendIcon[a], 0u);
        } else {
            for (s32 l = 0; l < 5; l++) {
                UIElement_PlayUIAnim(limbs[a * 5 + l], 0xB4E9B641u);
            }
            UIElement_SetVisibleFlag(attackIcon[a], 0u);
            UIElement_SetVisibleFlag(defendIcon[a], 1u);
        }
    }
    if (PartQuery_PartIsMech() != 0) {
        UIElement_SetVisibleFlag(0xF25835CBu, 1u);
        UIElement_SetVisibleFlag(0x2D8AF405u, 0u);
        UIElement_SetVisibleFlag(0x92825F01u, 0u);
        UIElement_PlayUIAnim(0x522D4954u, 0x0FA0645Fu);
    } else if (PartQuery_PartIsBio() != 0) {
        UIElement_SetVisibleFlag(0x2D8AF405u, 1u);
        UIElement_SetVisibleFlag(0xF25835CBu, 0u);
        UIElement_SetVisibleFlag(0x92825F01u, 0u);
        UIElement_PlayUIAnim(0x522D4954u, 0x01A85F3Du);
    } else if (PartQuery_PartIsAlchemy() != 0) {
        UIElement_SetVisibleFlag(0x92825F01u, 1u);
        UIElement_SetVisibleFlag(0xF25835CBu, 0u);
        UIElement_SetVisibleFlag(0x2D8AF405u, 0u);
        UIElement_PlayUIAnim(0x522D4954u, 0xC197D336u);
    } else {
        UIElement_SetVisibleFlag(0x92825F01u, 0u);
        UIElement_SetVisibleFlag(0xF25835CBu, 0u);
        UIElement_SetVisibleFlag(0x2D8AF405u, 0u);
    }
    UIText_SetString_Int(0x252A1B41u, *(s32*)((u8*)gLab + 0x78));
    UIElement_SetDoHitTest(0x77758B5Fu, 0u);
    UIElement_SetDoHitTest(0x275D8DCAu, 0u);
    UIElement_SetDoHitTest(0x185208B1u, 0u);
    UIElement_SetDoHitTest(0x6D1292E3u, 0u);
    UIElement_SetDoHitTest(0x820A9463u, 0u);
    UIElement_SetDoHitTest(0x3F7E2AA9u, 0u);
    UIElement_SetDoHitTest(0x195A4D9Eu, 0u);
    UIElement_SetDoHitTest(0x3119B8A8u, 0u);
    UIElement_SetVisibleFlag(0xF9FBD51Bu, 1u);
    UIElement_SetVisibleFlag(0x47598FEEu, 1u);
    UIElement_SetVisibleFlag(0x0718ECD0u, 1u);
    if (PartQuery_GetTexture() != NULL) {
        UIImage_SetTexture(0x4EAF4810u, (BOOL)(intptr_t)PartQuery_GetTexture());
    } else {
        UIElement_SetVisibleFlag(0x4EAF4810u, 0u);
    }
    if (part != NULL) {
        PartComputeRequiredRank(gLab, *(s32*)part, *(u8*)(part + 0x11) - 1);
    }
    if (part != NULL && PartAllowedAtRank(gLab, *(s32*)part, *(u8*)(part + 0x11) - 1) != 0) {
        UIElement_SetVisibleFlag(0xB62E1096u, 0u);
    } else {
        UIElement_SetVisibleFlag(0xB62E1096u, 1u);
    }
}

// 0x8001AD5C
// Animates the quality gauge: the displayed health / action damage / cost numbers are scaled by
// (1 - gaugeValue / quality%).
void minigame_gameflow_control_result_animate_quality_update(void) {
    u32 dmgHash[2];
    u32 costHash[2];

    s32 quality = PartQuery_GetQuality();
    u8* gauge = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), kHashQualityGauge);
    (*(VFnS32*)(*(u8**)(gauge + 0x138) + 0x2C))(gauge, 0x80000);
    UISetProgress(gauge, 0.0f);
    f32 k = 1.0f - (UISlider_GetShownValue(gauge) / ((f32)quality / 100.0f));
    UIText_SetString_Int(0x4B75FCD1u, (s32)(k * (f32)PartQuery_GetHealth()));
    dmgHash[0] = lbl_805FC870[0];
    dmgHash[1] = lbl_805FC870[1];
    costHash[0] = lbl_805FC878[0];
    costHash[1] = lbl_805FC878[1];
    for (s32 i = 0; i < 2; i++) {
        UIText_SetString_Int(dmgHash[i], (s32)(k * (f32)PartQuery_GetActionDamage(i)));
        UIText_SetString_Int(costHash[i], (s32)(k * (f32)PartQuery_GetActionCost((u32)i)));
    }
}

// 0x8001AF04
// Final state of the quality screen: shows the full health, damage and cost numbers.
void minigame_gameflow_control_result_animate_quality_exit(void) {
    UIText_SetString_Int(0x4B75FCD1u, PartQuery_GetHealth());
    for (s32 i = 0; i < 2; i++) {
        UIText_SetString_Int(lbl_805FC860[i], PartQuery_GetActionDamage(i));
        UIText_SetString_Int(lbl_805FC868[i], PartQuery_GetActionCost((u32)i));
    }
}

// 0x80021594
// Experiment timer constructor: base ctor, clear fields and globals, init effect manager link.
u8* Challenge_Init(u8* p, s32 a1, s32 a2) {
    Instructions_Construct(p, 0);
    *(s32*)(p + 0x7C) = a1;
    *(u8**)(p + 0x4) = gChallengeGameVtable;
    *(s32*)(p + 0x68) = 0;
    f32 c = lbl_805FC8E0;
    *(f32*)(p + 0x6C) = c;
    *(f32*)(p + 0x70) = c;
    *(u8*)(p + 0x80) = 0;
    *(u8*)(p + 0x81) = 0;
    *(u8*)(p + 0x82) = 0;
    *(s32*)(p + 0x84) = 0;
    gChallengeSecondsLeft = 0;
    gChallengeCountdown = 0;
    gChallengeCountdownFlag = 0;
    gChallengeCountdownLatched = 0;
    gChallengeLowTimeShown = 0;
    lbl_805FAF9C = a2;
    gChallengeMusicHash = 0;
    (*(s32*)&gCursorElementHash) = 0;
    // asm passes the leftover r3 (address of gChallengeGameVtable) as the id; not representable on x64
    u8* prop = World_FindObjectKind15(0);
    if (prop != 0) {
        NISCamera_SetPropFlag(prop);
    }
    *(s32*)(p + 0x8C) = *(s32*)(gParticleEffectMgr + 0x24);
    *(s32*)(p + 0x88) = fn_801C79A4(gParticleEffectMgr);
    *(s32*)(gChallengeChatterVoices + 0x0) = -1;
    *(s32*)(gChallengeChatterVoices + 0x4) = -1;
    *(s32*)(gChallengeChatterVoices + 0x8) = -1;
    *(s32*)(gChallengeChatterVoices + 0xC) = -1;
    return p;
}

// 0x800216B8
// Experiment timer deleting destructor: restores the effect manager state, frees if del > 0.
u8* Challenge_Delete(u8* p, s32 del) {
    if (p != 0) {
        *(s32*)(p + 0x68) = 0;
        *(u8**)(p + 0x4) = gChallengeGameVtable;
        Challenge_ReleaseSlot(gParticleEffectMgr, *(s32*)(p + 0x88));
        *(s32*)(gParticleEffectMgr + 0x24) = *(s32*)(p + 0x8C);
        // asm passes the leftover r3 (address of gParticleEffectMgr) as the id; not representable on x64
        u8* prop = World_FindObjectKind15(0);
        if (prop != 0) {
            NISCamera_ClearPropFlag(prop);
        }
        if (del > 0) operator_delete(p);
    }
    return p;
}
}

// Return the pointer cell when it is null or its first word is 0.
// 0x80021750
extern "C" u8* fn_80021750(void) {
    u8* p = gCurrentExperiment;
    if (p == 0) return p;
    if (*(s32*)p == 0) return p;
    return 0;
}

extern "C" {
// 0x80021770
s32 RegisterChallengeScriptFuncs(void) {
    RegisterDiggingScriptFuncs();
    RegisterPuzzleScriptFuncs();
    RegisterBugCatchingScriptFuncs();
    RegisterGemMiningScriptFuncs();
    ChestSmash_RegisterScriptFuncs();
    RegisterMachineScriptFuncs();
    return RegisterCatchMinigameScriptFuncs();
}
}

// 0x800217A8
extern "C" s32 fn_800217A8(u8* a3) {
    return *(s32*)(a3 + 0x7C);
}

extern "C" {
// 0x800217B0
// Starts the lab experiment selected by the screen hash (only in world phase 4): pauses the
// audio, builds the experiment object and tells the lab which index (0-9, -1 = none) started.
void ChallengeStart(u32 hash) {
    s32 idx = -1;
    if (WorldGetPhase(gGame + 0xD5F0) == 4) {
        AudioSetPaused(gAudio, 1);
        switch ((s32)hash) {
        case 0x6DBCBC22:
            idx = 0;
            LabStartExperiment(0xB14, DiggingChallenge_Init, 0x13);
            break;
        case 0x7B794FF5:
            idx = 2;
            LabStartExperiment(0x230, SkullPuzzle_Init, 0x15);
            break;
        case (s32)0xA29FFAEA:
            idx = 1;
            LabStartExperiment(0x124, BugCatching_Init, 0x14);
            break;
        case 0x6D0FCFD5:
            idx = 3;
            LabStartExperiment(0xE8, GemMining_Init, 0x16);
            break;
        case (s32)0x92AE284A:
            idx = 7;
            LabStartExperiment(0x648, DropCatch_Init, 0x1A);
            break;
        case (s32)0xDA5AD4E1:
            idx = 4;
            LabStartExperiment(0x6E8, ChestSmash_Construct, 0x17);
            break;
        case 0x68BAEC35:
            idx = 5;
            LabStartExperiment(0x9C8, TomatoSlap_Construct, 0x1B);
            break;
        case 0x49D29DC3:
            idx = 8;
            LabStartExperiment(0x3D8, FieldRepair_Init, 0x18);
            *(s32*)(gSaveSystem + 0xA1C) = 0;
            break;
        case 0x48012811:
            idx = 6;
            LabStartExperiment(0xF88, CatchMinigame_Init, 0x1C);
            break;
        case 0x6E59E316:
            idx = 9;
            LabStartExperiment(0xA78, ScrubChallenge_Construct, 0x2B);
            break;
        }
    }
    LabSetChallenge((u8*)gLab, idx);
}

// 0x80021BE4
// Ends the experiment: unpauses audio, destroys the experiment object, and in phase 4 swaps
// the two save-block slots at +0x108/+0x10C.
void ChallengeEnd(void) {
    if (gCurrentExperiment != 0) {
        AudioSetPaused(gAudio, 0);
        if (gCurrentExperiment != 0) {
            u8* obj = gCurrentExperiment;
            (*(VFn2*)(*(u8**)(obj + 0x4) + 0x8))(obj, 1);
        }
        gCurrentExperiment = 0;
        if (WorldGetPhase(gGame + 0xD5F0) == 4) {
            fn_800D83B8(gGame + 0xD5F0, *(s32*)((*(u8**)gWorldState) + 0x1E0));
            u8* sb = gSaveSystem;
            s32 a = *(s32*)(sb + 0x108);
            s32 b = *(s32*)(sb + 0x10C);
            *(s32*)(sb + 0x10C) = a;
            *(s32*)(sb + 0x108) = b;
            *(s32*)(sb + 0x104) = -1;
            if (a == -1) {
                *(s32*)(sb + 0x10C) = *(s32*)(sb + 0x108);
            }
        }
    }
}

// 0x80021CAC
// Per-tick countdown: decrement when above farg0; at <= 5 pulses the timer group once.
void ChallengeTickCountdown(f32 farg0) {
    s32 t = gChallengeCountdown;
    if ((f32)t > farg0) {
        t -= 1;
        gChallengeCountdown = t;
        if (t < 5 && t >= 0) {
            gChallengeCountdownFlag = 1;
        }
    }
    if (t <= 5 && gChallengeLowTimeShown == 0) {
        gChallengeLowTimeShown = 1;
        void* set = ScreenSetsCurrent(gScreenSets);
        void* grp = 0;
        void* anim = 0;
        if (set != 0) {
            grp = ScreenSetFindElement(set, StringHash("timer_group"));
            anim = UIAnim_FindByName(set, StringHash("timer_pulse_anim"));
        }
        if (grp != 0 && anim != 0) {
            UIElement_AttachAnimPlayer((u8*)grp, (u8*)anim, 10);
        }
    }
}

// 0x80021E30
// Returns 1 with ~67% chance when the countdown just hit 5 (or the flag is set), else 0.
s32 ChallengeRollTimePressure(void) {
    s32 t = gChallengeCountdown;
    if ((t == 5 && gChallengeLastRollSecond != 5) || gChallengeCountdownLatched != 0) {
        gChallengeLastRollSecond = t;
        gChallengeCountdownLatched = 0;
        f32 v = lbl_805FC8E0 + lbl_805FC8F4 * (lbl_805FC8F0 * (f32)RandomU32());
        return v < lbl_805FC8F8;
    }
    gChallengeLastRollSecond = t;
    return 0;
}

// 0x80021F2C
// Same hint sequencer for the dig challenge (timer at +0x70, hint element looked up directly).
void Challenge_UpdateHints(u8* arg0, f32 dt) {
    f32 t = *(f32*)(arg0 + 0x70);
    f32 tn = t + dt;
    void* set = ScreenSetsCurrent(gScreenSets);
    u8* el = NULL;
    void* aux = NULL;
    if (set != NULL) {
        el = (u8*)ScreenSetFindElement(set, 0xD07D25AEu);
        aux = UIAnim_FindByName(set, 0x89F1B913u);
    }
    f32 cur = *(f32*)(arg0 + 0x70);
    if (0.0f == cur) {
        if (el != NULL) {
            (*(VFn_ps*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            HintShowText(el, aux, 0x583, 0xB3BFC7C1u);
        }
    } else if (cur <= 1.0f && tn >= 1.0f) {
        if (el != NULL) HintShowText(el, aux, 0x582, 0xB3BFC7C1u);
    } else if (*(f32*)(arg0 + 0x70) <= 2.0f && tn >= 2.0f) {
        if (el != NULL) HintShowText(el, aux, 0x581, 0xB3BFC7C1u);
    } else if (*(f32*)(arg0 + 0x70) <= 3.0f && tn >= 3.0f) {
        if (el != NULL) HintShowText(el, aux, 0x584, 0x8EF2260Cu);
    } else if (*(f32*)(arg0 + 0x70) <= 4.0f && tn >= 4.0f) {
        if (el != NULL) (*(VFn_ps*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
        GameFlowSignal(0xF15918A6u, 0, 0);
    }
    *(f32*)(arg0 + 0x70) = tn;
}

// 0x800222F4
// Stops the timer: stores the elapsed time and records the best time for the experiment.
void Challenge_StopTimer(u8* p) {
    gChallengeTimerStopped = 1;
    u8* obj = gCurrentExperiment;
    gChallengeSecondsLeft = (s32)*(f32*)(p + 0x6C);
    if (obj != 0 && *(s32*)obj != 0) {
        obj = 0;
    }
    // __cvt_fp2unsigned clamps: a negative time is 0 (nothing recorded), where a plain cast would wrap on x86.
    f32 elapsed = *(f32*)(p + 0x78) - *(f32*)(p + 0x6C);
    u32 t = !(elapsed > 0.0f) ? 0u : elapsed >= 4294967296.0f ? 0xFFFFFFFFu : (u32)elapsed;
    if (t != 0) {
        SaveRecordBestTime(gSaveSystem, *(s32*)(obj + 0x7C), t);
    }
    *(f32*)(p + 0x6C) = lbl_805FC8E0;
}
}

// 0x800223DC
extern "C" void Challenge_ResetHintTimer(u8* a3) {
    f32 t0 = lbl_805FC8E0;
    *(f32*)(a3 + 0x70) = t0;
}

extern "C" {
// 0x800223F0
// Starts the timer at farg0: caches it, binds the "timer" UI element and shows the value.
void Challenge_StartTimer(u8* p, f32 farg0) {
    char buf[32];
    *(f32*)(p + 0x78) = farg0;
    *(f32*)(p + 0x6C) = farg0;
    *(u8*)(p + 0x82) = 0;
    void* set = ScreenSetsCurrent(gScreenSets);
    void* el = ScreenSetFindElement(set, 0x9D841CAAu);  // "timer"
    *(void**)(p + 0x68) = el;
    SysSprintf(buf, "%d", (s32)*(f32*)(p + 0x6C));
    UISetText(*(void**)(p + 0x68), buf, 1);
    u8* e = *(u8**)(p + 0x68);
    (*(VFn2*)(*(u8**)(e + 0x138) + 0x2C))(e, 2);
    u8* e2 = (u8*)ScreenSetFindElement(set, 0x0CAF9C6Fu);
    if (e2 != 0) {
        (*(VFn2*)(*(u8**)(e2 + 0x138) + 0x2C))(e2, 2);
    }
}

// 0x800224C4
// Counts the base timer (+0x6C) down by dt (previous value kept at +0x74) while it is not negative:
// refreshes the shown whole-second text, and below 6.0 starts the final countdown (+0x82).
void CatchMinigame_UpdateBase(void* g, f32 dt) {
    u8* a = (u8*)g;
    f32 prev = *(f32*)(a + 0x6C);
    f32 cur = prev - dt;
    *(f32*)(a + 0x74) = prev;
    *(f32*)(a + 0x6C) = cur;
    if (cur >= 0.0f) {
        if (*(u8**)(a + 0x68) != NULL) {
            s32 shownBefore = (s32)prev;
            s32 shownNow = (s32)cur;
            if (shownBefore != shownNow) {
                char buf[32];
                SysSprintf(buf, "%d", shownNow);
                UISetText(*(void**)(a + 0x68), buf, 1);
            }
        }
        if (*(u8*)(a + 0x82) == 0) {
            f32 t = *(f32*)(a + 0x6C);
            if (t < 6.0f) {
                *(u8*)(a + 0x82) = 1;
                s32 secs = (s32)t;
                gChallengeCountdown = secs;
                if (secs >= 5) gChallengeCountdownLatched = 1;
            }
        }
        if (*(u8*)(a + 0x82) != 0) ChallengeTickCountdown(*(f32*)(a + 0x6C));
    }
}
}

// 0x80022608
extern "C" s32 Challenge_GetSecondsLeft(void) {
    return gChallengeSecondsLeft;
}

extern "C" {
// 0x800226F0
// Refreshes the experiment/lab info screen: money, the name and amount of the selected item (an
// item record, or a part when no item is selected) and its icon texture.
void ChallengeRefreshRewardScreen(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    u8* exp = gCurrentExperiment;
    if (exp != NULL && *(s32*)exp != 0) exp = NULL;
    Rec4C rec = *(Rec4C*)(*(u8**)(gGameDb->data + 0x80E0) + *(s32*)(exp + 0x7C) * 0x4C);
    if (set == NULL) return;
    u8* elMoney = (u8*)ScreenSetFindElement(set, 0xD74249AFu);
    u8* elTitle = (u8*)ScreenSetFindElement(set, 0x7D652CB9u);
    u8* elCount = (u8*)ScreenSetFindElement(set, 0x52D7C1EFu);
    if (elMoney != NULL) UISetNumber(elMoney, *(s32*)((u8*)gLab + 0x78));
    if (elTitle != NULL) UISetText(elTitle, TextFromHash(rec.w[1]), 1);
    u8* elName = (u8*)ScreenSetFindElement(set, 0xA25EA537u);
    u8* elIcon = (u8*)ScreenSetFindElement(set, 0x99E9F2EAu);
    if (*(s32*)((u8*)gLab + 0x8) != 0) {
        u8* sel = LabGetRewardEntry(gLab, 0);
        u8 amount = *(u8*)(sel + 0x8);
        if (elName != NULL) {
            const char* text;
            switch (*(s32*)sel) {
            case 0: {
                u8* e = *(u8**)(gGameDb->data + 0x4F00) + *(s32*)(sel + 0x4) * 0x10;
                text = TextFromHash(*(u32*)(e + 0x4));
                break;
            }
            case 1: {
                u8* e = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(sel + 0x4) * 0x18;
                text = TextFromHash(*(u32*)(e + 0x4));
                break;
            }
            default:
                text = NULL;
                break;
            }
            if (text != NULL) UISetText(elName, text, 1);
            if (elCount != NULL) UISetNumber(elCount, amount);
        }
        if (elIcon != NULL) {
            u8* tex = InventoryIcon_Lookup(sel);
            *(u8**)(exp + 0x84) = tex;
            if (tex != NULL) UISetTexture(elIcon, (s32)tex);
        }
    } else {
        s32 idx = *(s32*)((u8*)gLab + 0x58);
        if (idx != -1) {
            u8* e = *(u8**)(gGameDb->data + 0x6C18) + idx * 0x24;
            PartDef tmp;
            PartDbGetDef(&tmp, gGameDb, *(s32*)(e + 0x20));
            PartDef def = tmp;
            if (elName != NULL) UISetText(elName, TextFromHash(def.tierName[0]), 1);
            if (elIcon != NULL) {
                void* tex = LabUI_GetPartIconTexture(&def, 0);
                *(void**)(exp + 0x84) = tex;
                if (tex != NULL) UISetTexture(elIcon, (s32)tex);
            }
        }
    }
}

// 0x80022E10
// Occasionally (67% chance per call) starts ambient chatter sound A into handle slot 0.
void Challenge_PlayChatter0(void) {
    if (ChatterReady()) {
        u32 r = RandomU32();
        if ((f32)(s32)(r % 100 + 1) < 67.0f) {   // lbl_805FC918
            *(s32*)(gChallengeChatterVoices + 0x0) = PlaySound(kHashChatterA, 0, 0, 0, 0, 0);
        }
    }
}

// 0x80022F28
// Same as Challenge_PlayChatter0 with chatter sound B into handle slot 1.
void Challenge_PlayChatter1(void) {
    if (ChatterReady()) {
        u32 r = RandomU32();
        if ((f32)(s32)(r % 100 + 1) < 67.0f) {   // lbl_805FC918
            *(s32*)(gChallengeChatterVoices + 0x4) = PlaySound(kHashChatterB, 0, 0, 0, 0, 0);
        }
    }
}

// 0x80023044
// Occasional ambient sound for the experiment object: when it is active (gCurrentExperiment with tag 0)
// and its value at +0x6C is at least 2.0 and none of the four handles at gChallengeChatterVoices is
// still playing, there is a 67 percent chance to start a sound into handle slot 3.
void Challenge_PlayChatter3(void) {
    u8* obj = gCurrentExperiment;
    if (obj != NULL && *(s32*)obj != 0) obj = NULL;
    f32 v = obj != NULL ? *(f32*)(obj + 0x6C) : 0.0f;
    s32 idle;
    if (v < 2.0f) {
        idle = 0;
    } else {
        idle = 1;
        for (s32 k = 0; k < 4; k++) {
            if (SoundVoice_IsActive(*(s32*)(gChallengeChatterVoices + k * 4)) != 0) {
                idle = 0;
                break;
            }
        }
    }
    if (idle) {
        u32 r = RandomU32();
        if ((f32)(s32)(r % 100 + 1) < 67.0f) {
            *(s32*)(gChallengeChatterVoices + 0xC) = PlaySound(0xFF3FB78Eu, 0, 0, 0, 0, 0);
        }
    }
}

// 0x80023160
// Ambient chatter: when the experiment object's float at +0x6C is >= 2.0 and none of the four
// chatter sounds is still playing, starts chatter sound C into handle slot 2 with 67% chance.
// (The original reads +0x6C even through a NULL object.)
void Challenge_PlayChatter2(void) {
    BOOL ready;
    u8* obj = gCurrentExperiment;
    if (obj != NULL && *(s32*)obj != 0) obj = NULL;
    if (*(f32*)(obj + 0x6C) < 2.0f) {
        ready = FALSE;
    } else {
        ready = TRUE;
        for (s32 i = 0; i < 4; i++) {
            if (SoundVoice_IsActive(*(s32*)(gChallengeChatterVoices + i * 4)) != 0) {
                ready = FALSE;
                break;
            }
        }
    }
    if (ready) {
        u32 r = RandomU32();
        if ((f32)(s32)(r % 100 + 1) < 67.0f) {   // lbl_805FC918
            *(s32*)(gChallengeChatterVoices + 0x8) = PlaySound(kHashChatterC, 0, 0, 0, 0, 0);
        }
    }
}

// 0x800250EC
// Rebuilds the float vector at +0xAF4 (data, +0xAF8 size, +0xAFC capacity) when the "dirt_fling_anim"
// list changed size: for each list entry, stores the distance of its point from the first
// entry's point (std::vector<float>::push_back, including the grow path).
void DiggingChallenge_BuildDirtDistances(u8* arg0) {
    void* sets = gScreenSets;
    u32 hash = StringHash("dirt_fling_anim");
    u8* list = *(u8**)(*(u8**)((u8*)UIAnim_FindByName(ScreenSetsCurrent(sets), hash) + 4) + 4);
    s32 count = fn_8019555C(list);
    if (count == *(s32*)(arg0 + 0xAF8)) return;
    *(s32*)(arg0 + 0xAF8) = 0;
    f32 first[4];
    f32 cur[4];
    first[0] = lbl_805FC928;
    first[1] = lbl_805FC928;
    first[2] = lbl_805FC928;
    first[3] = lbl_805FC928;
    for (s32 i = 0; i < count; i++) {
        u8* key = StridedArray_GetAt(list, i);
        if (i == 0) {
            UIAnimTrack_GetValue((u8*)first, key);
        }
        UIAnimTrack_GetValue((u8*)cur, key);
        f32 dx = cur[0] - first[0];
        f32 dy = cur[1] - first[1];
        f32 dz = cur[2] - first[2];
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = (len2 <= lbl_805FC928) ? lbl_805FC928 : sqrtf(len2);
        u32 size = *(u32*)(arg0 + 0xAF8);
        u32 cap = *(u32*)(arg0 + 0xAFC);
        if (size < cap) {
            *(s32*)(arg0 + 0xAF8) = (s32)(size + 1);
            *(f32*)(*(u8**)(arg0 + 0xAF4) + size * 4) = len;
            continue;
        }
        // grow path: new capacity about 1.6x / 1.5x the old one, with the MSL checks
        if (0x3FFFFFFFu - cap < 1u) {
            fn_80336BF8(__files + 0xA0, "vector length error");
            fn_8033B09C();
        }
        u32 need = (*(u32*)(arg0 + 0xAF8) + 1) - *(u32*)(arg0 + 0xAFC);
        u32 oldcap = *(u32*)(arg0 + 0xAFC);
        if (need > 0x3FFFFFFFu - oldcap) {
            fn_80336BF8(__files + 0xA0, "vector length error");
            fn_8033B09C();
        }
        u32 newcap;
        if (oldcap < 0x15555555u) {
            u32 g = (((oldcap + 1) * 4) - (oldcap + 1)) / 5;
            newcap = oldcap + (g < need ? need : g);
        } else if (oldcap < 0x2AAAAAAAu) {
            u32 g = (oldcap + 1) >> 1;
            newcap = oldcap + (g < need ? need : g);
        } else {
            newcap = 0x3FFFFFFFu;
        }
        if (newcap > 0x3FFFFFFFu) {
            fn_80336BF8(__files + 0xA0, "vector length error");
            fn_8033B09C();
        }
        u8* nd = (u8*)MemAllocCounted((s32)(newcap * 4));
        if (nd == NULL) {
            fn_80336BF8(__files + 0xA0, "Memory allocation failure");
            fn_8033B09C();
        }
        u32 sz = *(u32*)(arg0 + 0xAF8);
        *(f32*)(nd + sz * 4) = len;
        u8* old = *(u8**)(arg0 + 0xAF4);
        memcpy(nd, old, sz * 4);
        memset(old, 0, sz * 4);
        *(u32*)(arg0 + 0xAF8) = 0;
        *(u32*)(arg0 + 0xAFC) = newcap;
        *(u8**)(arg0 + 0xAF4) = nd;
        *(u32*)(arg0 + 0xAF8) = sz + 1;
        if (old != NULL) operator_delete(old);
    }
}

// 0x80025C04
// Teardown: stores the vtable at +0x4, detaches the 15 texture slots at +0x1F4 (releasing each
// when its refcount reaches 0), frees the buffer at +0xB0, runs the sub-object teardown and
// deletes the object when del > 0. Returns the object.
u8* SkullPuzzle_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)(arg0 + 0x4) = gAncientPuzzleVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0xCC);
        gSkullPuzzle = 0;
        for (s32 i = 0; i < 0xF; i++) {
            u8* tex = *(u8**)(arg0 + 0x1F4 + i * 4);
            if (tex != 0) {
                s32 rc = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = rc;
                if (rc == 0) TextureRelease(tex);
                *(u8**)(arg0 + 0x1F4 + i * 4) = 0;
            }
        }
        u8* buf = *(u8**)(arg0 + 0xB0);
        if (buf != 0) MemFreeSmall(buf - 0x10);
        ScreenspacePositionDetector_Delete(arg0 + 0xCC, -1);
        Challenge_Delete(arg0, 0);
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x80025CE0
s32 RegisterPuzzleScriptFuncs(void) {
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x1588), 0x1D, (void*)PuzzleTimeout);
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x1598), 0x1D, (void*)PuzzleSelectPiece);
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x15AC), 0x4E, (void*)PuzzleRepositionCursor);
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x15C8), 0x4E, (void*)PuzzleMovePiece);
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x15D8), 0x1D, (void*)PuzzlePiecePlaced);
    RegisterScriptFunc((const char*)(lbl_80355D58 + 0x15EC), 0x4E, (void*)ShowCompletePuzzle);
    return RegisterScriptFunc((const char*)(lbl_80355D58 + 0x1600), 0x51, (void*)PuzzleSetCursor);
}

// 0x80025D98
s32 PuzzleTimeout(void) {
    return *(f32*)((u8*)gSkullPuzzle + 0x6C) < lbl_805FC990;
}

// 0x80025DB4
// Picks the unplaced piece whose slot is near the cursor; returns whether a piece is held.
s32 PuzzleSelectPiece(void) {
    u8* g = (u8*)gSkullPuzzle;
    f32 hw = 0.5f * (f32)gScreenWidth;
    f32 hh = 0.5f * (f32)gScreenHeight;
    f32 kx = *(f32*)(g + 0x17c) * *(f32*)(g + 0x15c);
    f32 ky = *(f32*)(g + 0x180) * *(f32*)(g + 0x160);
    f32 cx = hw + hw * kx;
    f32 cy = hh + hh * ky;
    for (s32 i = 0; i < 8; i++) {
        u8* piece = *(u8**)((u8*)gSkullPuzzle + 0xb0) + i * 0x48;
        f32 dx = -10.0f + (*(f32*)(piece + 0x1c) - cx);
        f32 dy = -10.0f + (*(f32*)(piece + 0x20) - cy);
        if (2500.0f >= dx * dx + dy * dy) {
            if (PuzzlePieceAligned(piece) == 0) {
                u8* p = (u8*)gSkullPuzzle;
                *(s32*)(p + 0x98) = i;
                p = (u8*)gSkullPuzzle;
                *(f32*)(p + 0x9c) = 0.0f;
                *(f32*)(p + 0xa0) = 0.0f;
                *(f32*)(p + 0xa4) = 0.0f;
                p = (u8*)gSkullPuzzle;
                *(f32*)(p + 0xa8) = *(f32*)(p + 0x168) - *(f32*)(*(u8**)(*(u8**)(p + 0xb0) + i * 0x48) + 0x98);
                p = (u8*)gSkullPuzzle;
                u8* sel = *(u8**)(p + 0xb0) + *(s32*)(p + 0x98) * 0x48;
                f32 f2 = *(f32*)(sel + 0x10);
                f32 f1 = *(f32*)(sel + 0x14);
                f32 f0 = *(f32*)(sel + 0x18);
                u8* obj = *(u8**)sel;
                *(f32*)(obj + 0x74) = f2;
                *(f32*)(obj + 0x78) = f1;
                *(f32*)(obj + 0x7c) = f0;
            }
        }
    }
    return *(s32*)((u8*)gSkullPuzzle + 0x98) >= 0;
}

// 0x800267FC
// Per-frame update of the four wobbling elements (slots of 0x14 bytes from +0x190): a slot with
// no timer picks a new random angle step and duration; while steps remain it rotates the element
// by 5 degrees per step; afterwards it drifts the element on a circle (0.7 radius), clamped to the
// 640x480 screen. Then runs the base update and the object's virtual update (slot 0x6C).
void SkullPuzzle_Update(u8* arg0, f32 farg0) {
    u8* p = arg0;
    for (s32 i = 0; i < 4; i++, p += 0x14) {
        if (*(s32*)(p + 0x190) == 0) {
            s32 n = (s32)(lbl_805FC9C8 + lbl_805FC9CC * (lbl_805FC9C4 * (f32)RandomU32()));
            s32 step = (n / 5) * 5;
            s32 count = __cvt_fp2signed(step) / 5;
            s32 c = 1;
            if (count > 1) c = count;
            *(s32*)(p + 0x19C) = c;
            *(s32*)(p + 0x198) = step;
            *(s32*)(p + 0x190) = (s32)(lbl_805FC9D0 + lbl_805FC9D4 * (lbl_805FC9C4 * (f32)RandomU32()));
            *(s32*)(p + 0x194) = *(s32*)(p + 0x194) + step;
            WobbleStep(p);
            *(s32*)(p + 0x19C) = *(s32*)(p + 0x19C) - 1;
        } else if (*(s32*)(p + 0x19C) > 0) {
            WobbleStep(p);
            *(s32*)(p + 0x19C) = *(s32*)(p + 0x19C) - 1;
        } else {
            f32 ang = lbl_805FC9E0 * (f32)*(s32*)(p + 0x194);
            f32 dy = lbl_805FC9E4 * sinf(ang);
            f32 dx = lbl_805FC9E4 * cosf(ang);
            u8* el = *(u8**)(p + 0x18C);
            f32 x = *(f32*)(el + 0x68) + dx;
            f32 y = *(f32*)(el + 0x6C) + dy;
            f32 z = *(f32*)(el + 0x70) + lbl_805FC990;
            if (x > lbl_805FC9E8) {
                x = lbl_805FC9E8;
            } else if (x < lbl_805FC990) {
                x = lbl_805FC990;
            }
            if (y > lbl_805FC9EC) {
                y = lbl_805FC9EC;
            } else if (y < lbl_805FC990) {
                y = lbl_805FC990;
            }
            *(f32*)(el + 0x68) = x;
            *(f32*)(el + 0x6C) = y;
            *(f32*)(el + 0x70) = z;
            el = *(u8**)(p + 0x18C);
            (*(ElemFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
            *(s32*)(p + 0x190) = *(s32*)(p + 0x190) - 1;
        }
    }
    CatchMinigame_UpdateBase(arg0, farg0);
    (*(ObjFn*)(*(u8**)(arg0 + 0x4) + 0x6C))(arg0);
}

// 0x80026C88
// Skull puzzle setup: picks a random puzzle (1-6) and a mirror flag, finds the UI elements for the
// picture, background, 8 shuffled piece slots (7 real pieces + 1 decoy from another puzzle), the
// cursor and 5 grass elements, loads their textures, and mirrors them when the flip flags are set.
void SkullPuzzle_Setup(u8* p) {
    char name[6] = {'p', 'a', 'r', 't', '0', 0};
    char buf[0x80];
    u8* set;

    *(u8*)(p + 0xb8) = (u8)((RandomU32() & 1) ^ 1);
    *(s32*)(p + 0xbc) = (s32)(RandomU32() % 6) + 1;
    set = (u8*)ScreenSetsCurrent(gScreenSets);
    for (int k = 0; k < 8; k++) *(void**)(*(u8**)(p + 0xb0) + k * 0x48) = NULL;

    SysSprintf(buf, "Skull_%d_complete", *(s32*)(p + 0xbc));
    *(void**)(p + 0xc0) = ScreenSetFindElement(set, StringHash(buf));
    if (*(u8**)(p + 0xc0)) {
        void* tex = TextureLoadShared(SkullPuzzle_PieceTextureName(p, *(s32*)(p + 0xbc), buf));
        if (tex) {
            *(void**)(p + 0x1f4) = tex;
            UISetTexture(*(u8**)(p + 0xc0), (s32)tex);
        }
    }
    SysSprintf(buf, "Skull_%d_background", *(s32*)(p + 0xbc));
    *(void**)(p + 0xc4) = ScreenSetFindElement(set, StringHash(buf));
    if (*(u8**)(p + 0xc4)) {
        void* tex = TextureLoadShared(SkullPuzzle_PieceTextureName(p, *(s32*)(p + 0xbc), buf));
        if (tex) {
            *(void**)(p + 0x1f8) = tex;
            UISetTexture(*(u8**)(p + 0xc4), (s32)tex);
        }
    }
    if (*(u8*)((u8*)gSkullPuzzle + 0xb8)) {
        u8* el = *(u8**)(p + 0xc0);
        *(f32*)(el + 0x74) = -1.0f * *(f32*)(el + 0x74);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18);
        el = *(u8**)(p + 0xc4);
        *(f32*)(el + 0x74) = -1.0f * *(f32*)(el + 0x74);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18);
    }
    if (*(u8*)((u8*)gSkullPuzzle + 0xb9)) {
        u8* el = *(u8**)(p + 0xc0);
        *(f32*)(el + 0x78) = -1.0f * *(f32*)(el + 0x78);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x18);
        el = *(u8**)(p + 0xc4);
        *(f32*)(el + 0x78) = -1.0f * *(f32*)(el + 0x78);
        (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 0x1a);
    }
    UIElement_SetVisibleFlag(**(u32**)(p + 0xc4), TRUE);
    SysSprintf(buf, "test_particle");
    *(void**)(p + 0xc8) = ScreenSetFindElement(set, StringHash(buf));

    // Place the 8 piece slots in random free positions: 7 real pieces, then 1 decoy.
    for (int i = 0; i < 8; i++) {
        s32 slot = -1;
        while (slot < 0) {
            slot = (s32)(RandomU32() & 7);
            if (*(s32*)(*(u8**)(p + 0xb0) + slot * 0x48) != 0) slot = -1;
        }
        s32 off = slot * 0x48;
        if (i < 7) {
            name[4] = (char)(i + 0x31);
            SysSprintf(buf, "Skull_%d_%s", *(s32*)(p + 0xbc), name);
            *(void**)(*(u8**)(p + 0xb0) + off) = ScreenSetFindElement(set, StringHash(buf));
            if (*(void**)(*(u8**)(p + 0xb0) + off)) {
                void* tex = TextureLoadShared(SkullPuzzle_PieceTextureName(p, *(s32*)(p + 0xbc), buf));
                if (tex) {
                    *(void**)(p + i * 4 + 0x1fc) = tex;
                    UISetTexture(*(u8**)(*(u8**)(p + 0xb0) + off), (s32)tex);
                }
            }
            *(u8*)(*(u8**)(p + 0xb0) + off + 0x44) = 0;
        } else {
            s32 other;
            do {
                other = (s32)(RandomU32() % 5) + 1;
            } while (other == *(s32*)(p + 0xbc));
            name[4] = (char)(RandomU32() % 7 + 0x31);
            SysSprintf(buf, "Skull_%d_%s", other, name);
            *(void**)(*(u8**)(p + 0xb0) + off) = ScreenSetFindElement(set, StringHash(buf));
            if (*(void**)(*(u8**)(p + 0xb0) + off)) {
                void* tex = TextureLoadShared(SkullPuzzle_PieceTextureName(p, other, buf));
                if (tex) {
                    *(void**)(p + 0x22c) = tex;
                    UISetTexture(*(u8**)(*(u8**)(p + 0xb0) + off), (s32)tex);
                }
            }
            *(u8*)(*(u8**)(p + 0xb0) + off + 0x44) = 1;
        }
        u8* ent = *(u8**)(p + 0xb0) + off;
        u8* el = *(u8**)ent;
        *(f32*)(ent + 0x4) = *(f32*)(el + 0x68);
        *(f32*)(ent + 0x8) = *(f32*)(el + 0x6c);
        *(f32*)(ent + 0xc) = *(f32*)(el + 0x70);
        if (*(u8*)((u8*)gSkullPuzzle + 0xb8)) {
            el = *(u8**)(*(u8**)(p + 0xb0) + off);
            *(f32*)(el + 0x74) = -1.0f * *(f32*)(el + 0x74);
            // mirror the stored x position about the picture element's x
            u8* pic = *(u8**)(p + 0xc0);
            ent = *(u8**)(p + 0xb0) + off;
            f32 dx = *(f32*)(pic + 0x68) - *(f32*)(ent + 0x4);
            *(f32*)(ent + 0x4) = *(f32*)(pic + 0x68) + dx;
        }
        if (*(u8*)((u8*)gSkullPuzzle + 0xb9)) {
            el = *(u8**)(*(u8**)(p + 0xb0) + off);
            *(f32*)(el + 0x78) = -1.0f * *(f32*)(el + 0x78);
            u8* pic = *(u8**)(p + 0xc0);
            ent = *(u8**)(p + 0xb0) + off;
            f32 dy = *(f32*)(pic + 0x6c) - *(f32*)(ent + 0x8);
            *(f32*)(ent + 0x8) = *(f32*)(pic + 0x6c) + dy;
        }
    }

    *(void**)(p + 0x188) = ScreenSetFindElement(set, StringHash("InvisibleCursor"));
    gAncientPuzzleChatter2Allowed = 1;
    gAncientPuzzleChatterState = 0;
    u32 fingerHash = StringHash("finger1");
    f32* oldPos = NULL;
    if (*(u8**)((u8*)gSkullPuzzle + 0xb4)) {
        u8* f = *(u8**)((u8*)gSkullPuzzle + 0xb4);
        (*(UIVFn*)(*(u8**)(f + 0x138) + 0x30))(f, 2);
        oldPos = (f32*)(*(u8**)((u8*)gSkullPuzzle + 0xb4) + 0x68);
    }
    (*(s32*)&gCursorElementHash) = (s32)fingerHash;
    *(void**)((u8*)gSkullPuzzle + 0xb4) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), fingerHash);
    if (oldPos) {
        f32 x = oldPos[0], y = oldPos[1], z = oldPos[2];
        u8* f = *(u8**)((u8*)gSkullPuzzle + 0xb4);
        *(f32*)(f + 0x68) = x;
        *(f32*)(f + 0x6c) = y;
        *(f32*)(f + 0x70) = z;
    }
    *(f32*)(*(u8**)((u8*)gSkullPuzzle + 0xb4) + 0x70) = lbl_805FC99C;
    {
        u8* f = *(u8**)((u8*)gSkullPuzzle + 0xb4);
        (*(UIVFn*)(*(u8**)(f + 0x138) + 0x2c))(f, 0x18);
    }

    if (set) {
        for (int k = 1; k < 6; k++) {
            u8* slotp = p + 4 + (k - 1) * 4;
            char gbuf[0x80];
            SysSprintf(gbuf, "Skull_%d_Grass%d", *(s32*)(p + 0xbc), k);
            *(void**)(slotp + 0x1d8) = ScreenSetFindElement(set, StringHash(gbuf));
            if (*(void**)(slotp + 0x1d8)) {
                void* tex = TextureLoadShared(SkullPuzzle_PieceTextureName(p, *(s32*)(p + 0xbc), gbuf));
                if (tex) {
                    *(void**)(slotp + 0x214) = tex;
                    UISetTexture(*(u8**)(slotp + 0x1d8), (s32)tex);
                }
            }
            u8* el = *(u8**)(slotp + 0x1d8);
            if (el && (*(u32*)(el + 0x64) & 1)) {
                (*(UIVFn*)(*(u8**)(el + 0x138) + 0x2c))(el, 2);
                MirrorScale(el, *(u8*)((u8*)gSkullPuzzle + 0xb8) != 0, *(u8*)((u8*)gSkullPuzzle + 0xb9) != 0);
            }
        }
    }
}

// 0x80027434
// Lays out the 8 pickup/target records (stride 0x48 at +0xB0): grid position and
// size per record with a random initial angle, pushes the values into the linked object, then
// repositions 4 random free records' objects to their targets.
void SkullPuzzle_LayoutPieces(u8* p) {
    s32 off = 0;
    f32 step = (520.0f - 120.0f) / (f32)5;
    for (s32 i = 0; i < 8; i++) {
        u8* rec = *(u8**)(p + 0xB0) + off;
        u8* obj = *(u8**)(rec + 0x0);
        s32 row = i % 4;
        f32 x = 0.0f;
        if (i < 4) {
            x += 105.0f;
            if (row == 3) x += 45.0f;
        } else {
            x += 545.0f;
            if (row == 3) x -= 45.0f;
        }
        *(f32*)(rec + 0x1C) = x;
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x20) = 120.0f + step * (f32)row;
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x24) = 5.0f + *(f32*)(obj + 0x70);
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x28) = 50.0f;
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x2C) = step;
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x30) = 0.0f;
        *(f32*)(*(u8**)(p + 0xB0) + off + 0x34) =
            0.017453292f * (82.0f * (-1.0f + (2.0f * (2.3283064e-10f * (f32)RandomU32()))));
        rec = *(u8**)(p + 0xB0) + off;
        obj = *(u8**)rec;
        *(f32*)(rec + 0x10) = *(f32*)(obj + 0x74);
        *(f32*)(rec + 0x14) = *(f32*)(obj + 0x78);
        *(f32*)(rec + 0x18) = *(f32*)(obj + 0x7C);
        rec = *(u8**)(p + 0xB0) + off;
        f32 hx = *(f32*)(rec + 0x10) * 0.5f;
        f32 hy = *(f32*)(rec + 0x14) * 0.5f;
        f32 hz = *(f32*)(rec + 0x18) * 0.5f;
        *(f32*)(rec + 0x38) = hx;
        *(f32*)(rec + 0x3C) = hy;
        *(f32*)(rec + 0x40) = hz;
        rec = *(u8**)(p + 0xB0) + off;
        obj = *(u8**)rec;
        *(f32*)(obj + 0x74) = *(f32*)(rec + 0x38);
        *(f32*)(obj + 0x78) = *(f32*)(rec + 0x3C);
        *(f32*)(obj + 0x7C) = *(f32*)(rec + 0x40);
        rec = *(u8**)(p + 0xB0) + off;
        *(f32*)(*(u8**)rec + 0x68) = *(f32*)(rec + 0x1C);
        *(f32*)(*(u8**)rec + 0x6C) = *(f32*)(rec + 0x20);
        *(f32*)(*(u8**)rec + 0x70) = *(f32*)(rec + 0x24);
        *(f32*)(*(u8**)rec + 0x98) = *(f32*)(rec + 0x34);
        ObjControllerCall(*(u8**)rec, 0x18);
        ObjControllerCall(*(u8**)(*(u8**)(p + 0xB0) + off), 0x18);
        ObjControllerCall(*(u8**)(*(u8**)(p + 0xB0) + off), 2);
        off += 0x48;
    }
    RandomU32();
    for (s32 n = 0; n < 4; n++) {
        u8* rec = NULL;
        while (rec == NULL) {
            s32 a = 0, b = 0, c = 0;
            rec = *(u8**)(p + 0xB0) + (RandomU32() & 7) * 0x48;
            u8* obj = *(u8**)rec;
            if (*(u8*)(rec + 0x44) == 0 && fabsf(*(f32*)(obj + 0x68) - *(f32*)(rec + 0x4)) < 40.0f) {
                c = 1;
            }
            if (c != 0 && fabsf(*(f32*)(*(u8**)rec + 0x6C) - *(f32*)(rec + 0x8)) < 40.0f) {
                b = 1;
            }
            if (b != 0 && fabsf(*(f32*)(*(u8**)rec + 0x98)) < 0.3f) {
                a = 1;
            }
            if (a != 0 || *(u8*)(rec + 0x44) != 0) {
                rec = NULL;
            }
        }
        *(f32*)(*(u8**)rec + 0x68) = *(f32*)(rec + 0x4);
        *(f32*)(*(u8**)rec + 0x6C) = *(f32*)(rec + 0x8);
        *(f32*)(*(u8**)rec + 0x70) = *(f32*)(rec + 0xC);
        *(f32*)(*(u8**)rec + 0x98) = 0.0f;
        ObjControllerCall(*(u8**)rec, 0x18);
        f32 vx = *(f32*)(rec + 0x10);
        f32 vy = *(f32*)(rec + 0x14);
        f32 vz = *(f32*)(rec + 0x18);
        *(f32*)(*(u8**)rec + 0x74) = vx;
        *(f32*)(*(u8**)rec + 0x78) = vy;
        *(f32*)(*(u8**)rec + 0x7C) = vz;
    }
}
}

// 0x80027954
extern "C" void SkullPuzzle_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

extern "C" {
// 0x80027A68
// Resets the 8 slots at +0xB0 (virtual call with 2), then looks up the 4 named screen
// elements and resets the 4 entries of 0x14 bytes each.
void SkullPuzzle_ResetPieces(u8* arg0) {
    s32 n;
    s32 off;
    fn_800222F0();
    for (n = 0, off = 0; n < 8; n++, off += 0x48) {
        u8* e = *(u8**)(*(u8**)(arg0 + 0xB0) + off);
        if (e != NULL) {
            CallSub138Slot2C(e, 2);
        }
    }
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    u8 key[6];
    key[0] = lbl_805FCA28;
    key[1] = lbl_805FCA29;
    key[2] = lbl_805FCA2A;
    key[3] = lbl_805FCA2B;
    key[4] = lbl_805FCA2C;
    key[5] = lbl_805FCA2D;
    for (s32 i = 0; i < 4; i++) {
        u8* base = arg0 + i * 0x14;
        key[4] = (u8)(i + 0x30);
        u8* el = (u8*)ScreenSetFindElement(set, StringHash((const char*)key));
        if (el != NULL) {
            *(u8**)(base + 0x18C) = el;
            *(f32*)(el + 0x158) = lbl_805FC990;
            *(f32*)(el + 0x154) = lbl_805FCA30;
            CallSub138Slot2C(el, 2);
        }
        *(s32*)(base + 0x190) = 0;
        *(s32*)(base + 0x194) = -0x5A;
    }
}
}

// 0x80027C6C
extern "C" void SkullPuzzle_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80027CD8
extern "C" void fn_80027CD8(void) {
    fn_80022390();
}

// 0x80027D38
extern "C" void AncientPuzzle_PlayChatter0(void) {
    s32 n = gAncientPuzzleChatterState;
    gAncientPuzzleChatter2Allowed = 0;
    if (n > 0) {
        Challenge_PlayChatter0();
        return;
    }
    gAncientPuzzleChatterState = 1;
}

extern "C" {
// 0x80027E50
// Looks up the texture name for puzzle piece `name` (script element name, at +8) of skull puzzle
// `idx`: row of 14 name pointers per puzzle, column picked by the piece name.
const char* SkullPuzzle_PieceTextureName(u8* p, s32 idx, const char* name) {
    const char* n = name + 8;
    s32 col;
    if (strcmp(n, (const char*)(lbl_80355D58 + 0x1698)) == 0)       col = 0;    // "complete"
    else if (strcmp(n, (const char*)(lbl_80355D58 + 0x16A4)) == 0)  col = 1;    // "background"
    else if (strcmp(n, "part1") == 0)  col = 2;
    else if (strcmp(n, "part2") == 0)  col = 3;
    else if (strcmp(n, "part3") == 0)  col = 4;
    else if (strcmp(n, "part4") == 0)  col = 5;
    else if (strcmp(n, "part5") == 0)  col = 6;
    else if (strcmp(n, "part6") == 0)  col = 7;
    else if (strcmp(n, "part7") == 0)  col = 8;
    else if (strcmp(n, "Grass1") == 0) col = 9;
    else if (strcmp(n, "Grass2") == 0) col = 0xA;
    else if (strcmp(n, "Grass3") == 0) col = 0xB;
    else col = (strcmp(n, "Grass4") == 0) ? 0xC : 0xD;
    return *(const char**)(lbl_80355D58 + 0x1400 + idx * 0x38 + col * 4);
}

// 0x8002DE9C
// Constructor of a controller object (hash 0xEC8941AD): sets up sub-objects and five 10-element
// arrays, replaces the global instance, and rolls two random timing values (0xF58 / 0xF5C).
u8* CatchMinigame_Init(u8* p) {
    Challenge_Init(p, 6, 0xEC8941AD);
    *(void**)(p + 4) = gSewerScooperVtable;
    CatchObject_Init(p + 0x90);
    CatchObject_Init(p + 0xC8);
    ScreenspacePositionDetector_Construct(p + 0x100, *(s32*)(gScriptCtx + 0x38));
    ShakeRecognizer_Construct(p + 0x1BC, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x278) = 0;
    *(s32*)(p + 0x27C) = 0;
    *(s32*)(p + 0x294) = 0;
    *(s32*)(p + 0x298) = 0;
    *(s32*)(p + 0x29C) = 0;
    *(s32*)(p + 0x2A0) = 0;
    *(s32*)(p + 0x2A4) = 0;
    *(s32*)(p + 0x2A8) = 0;
    __construct_array(p + 0x2B4, (void (*)(void))((void*)CatchObject1_Init), (void (*)(void*, s32))((void*)CatchObject1_Delete), 0x44, 0xA);
    __construct_array(p + 0x55C, (void (*)(void))((void*)CatchObject4_Init), (void (*)(void*, s32))((void*)CatchObject4_Delete), 0x38, 0xA);
    __construct_array(p + 0x78C, (void (*)(void))((void*)CatchObject3_Init), (void (*)(void*, s32))((void*)CatchObject3_Delete), 0x38, 0xA);
    __construct_array(p + 0x9BC, (void (*)(void))((void*)CatchObject2_Init), (void (*)(void*, s32))((void*)CatchObject2_Delete), 0x38, 0xA);
    __construct_array(p + 0xBEC, (void (*)(void))((void*)CatchObject5_Init), (void (*)(void*, s32))((void*)CatchObject5_Delete), 0x3C, 0xA);
    *(s32*)(p + 0xF0C) = 0;
    *(f32*)(p + 0xF3C) = 0.0f;
    *(f32*)(p + 0xF40) = 0.0f;
    *(f32*)(p + 0xF44) = 0.0f;
    *(f32*)(p + 0xF48) = 0.0f;
    *(f32*)(p + 0xF4C) = 0.0f;
    *(f32*)(p + 0xF50) = 0.0f;
    *(f32*)(p + 0xF54) = 0.0f;
    *(s32*)(p + 0xF60) = 0;
    *(s32*)(p + 0xF64) = 0;
    *(s32*)(p + 0xF68) = 0;
    *(s32*)(p + 0xF6C) = 0;
    *(u8*)(p + 0xF74) = 1;
    *(u8*)(p + 0xF7C) = 0;
    *(s32*)(p + 0xF80) = 0;
    *(s32*)(p + 0xF84) = 0;
    if (gCatchMinigame != NULL) {
        void* o = gCatchMinigame;
        (*(void (**)(void*, s32))(*(u8**)((u8*)o + 4) + 8))(o, 1);
    }
    gCatchMinigame = p;
    gChallengeMusicHash = 0x48012811;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x100);
    *(s32*)(p + 0x254) = 1;
    *(f32*)(p + 0x270) = 1.0f;
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x1BC);
    f32 hiA = lbl_805FC5E8[1];
    *(f32*)(p + 0xF58) = lbl_805FC5E8[0] + (hiA - lbl_805FC5E8[0]) * (2.3283064e-10f * (f32)RandomU32());
    f32 hiB = lbl_805FC5F0[1];
    u32 r2 = RandomU32();
    *(f32*)(p + 0xF58) = *(f32*)(p + 0xF58) / 2.5f;
    *(s32*)(p + 0xF70) = 0x18;
    *(f32*)(p + 0xF5C) = (lbl_805FC5F0[0] + (hiB - lbl_805FC5F0[0]) * (2.3283064e-10f * (f32)r2)) * 0.25f;
    memset(p + 0xE6C, 0, 4);
    memset(p + 0xEBC, 0, 4);
    memset(p + 0xE94, 0, 4);
    memset(p + 0xE44, 0, 4);
    memset(p + 0xEE4, 0, 4);
    memset(p + 0x284, 0, 8);
    memset(p + 0x28C, 0, 8);
    memset(p + 0x284, 0, 8);
    memset(p + 0x28C, 0, 8);
    *(f32*)(p + 0x2AC) = 400.0f;
    *(f32*)(p + 0x2B0) = 599.9998f;
    *(s32*)(p + 0xF78) = 0;
    *(f32*)(p + 0xF38) = 0.5f;
    memset(p + 0xF10, 0, 0x28);
    fn_80075264(p, 0x3D6);
    *(s32*)(p + 8) = 0x1010;
    *(s32*)(p + 0xC) = 0x1011;
    *(u32*)(p + 0x30) = 0xBFF1B613u;
    *(u32*)(p + 0x34) = 0x26F8E7A9u;
    return p;
}

// 0x8002E230
// Deleting destructor for the big object: resets the tables, destroys the 5 arrays,
// then frees the object when del > 0.
u8* CatchMinigame_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gSewerScooperVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x100);
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x1BC);
        s32 h = *(s32*)(arg0 + 0xF78);
        if (h > 0) {
            SoundVoiceHandle_Release(h);
        }
        gCatchMinigame = NULL;
        __destroy_arr(arg0 + 0xBEC, (void (*)(void*, s32))CatchObject5_Delete, 0x3C, 0xA);
        __destroy_arr(arg0 + 0x9BC, (void (*)(void*, s32))CatchObject2_Delete, 0x38, 0xA);
        __destroy_arr(arg0 + 0x78C, (void (*)(void*, s32))CatchObject3_Delete, 0x38, 0xA);
        __destroy_arr(arg0 + 0x55C, (void (*)(void*, s32))CatchObject4_Delete, 0x38, 0xA);
        __destroy_arr(arg0 + 0x2B4, (void (*)(void*, s32))CatchObject1_Delete, 0x44, 0xA);
        ShakeRecognizer_Delete(arg0 + 0x1BC, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0x100, -1);
        CatchObject_Delete(arg0 + 0xC8, -1);
        CatchObject_Delete(arg0 + 0x90, -1);
        Challenge_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x8002EF4C
// Updates every object of a lane (list at lane+0xC, next at +0xC): objects that fell below 2.0
// are released; while the grabber is open (+0x2A4 == 1) and no object was hit yet, the first
// object overlapping the grabber position is caught (kind 1 closes the grabber and picks it up,
// other kinds bump it with a rumble) and its slot in the object table (+0xEE4) is freed.
void CatchMinigame_UpdateLane(void* g, void* lane, BOOL active, f32 dt) {
    u8* a = (u8*)g;
    typedef s32 (*HitFn)(void* self, f32* pos);
    typedef void (*VoidFn)(void* self);
    typedef void (*ShowFn)(void* self, s32 mode);
    s32 hit = 0;
    u8* node = *(u8**)((u8*)lane + 0xC);
    while (node != NULL) {
        u8* next = *(u8**)(node + 0xC);
        (*(VFn*)(*(u8**)node + 0x10))(node, dt);
        if (*(f32*)(*(u8**)(node + 0x4) + 0x68) < 2.0f) {
            (*(VoidFn*)(*(u8**)node + 0x14))(node);
        } else if (*(s32*)(a + 0x2A4) == 1 && active != 0 && hit == 0 && *(s32*)(node + 0x1C) != 5) {
            u8* grab = *(u8**)(a + 0x27C);
            f32 pos[3];
            pos[0] = *(f32*)(grab + 0x68);
            pos[1] = *(f32*)(grab + 0x6C);
            pos[2] = *(f32*)(grab + 0x70);
            hit = (*(HitFn*)(*(u8**)node + 0xC))(node, pos);
            if (hit != 0) {
                if (*(s32*)(node + 0x1C) == 1) {
                    *(s32*)(a + 0x2A4) = 2;
                    (*(VoidFn*)(*(u8**)(a + 0x4) + 0x64))(a);
                    *(u8**)(a + 0xF0C) = node;
                    if (*(s32*)(*(u8**)(a + 0x27C) + 0x10) == 0) {
                        // grabber state is 2 here, so the "closed grabber" texture is chosen
                        UIImage_SetTexture((u32)(uintptr_t) * (void**)(*(u8**)(a + 0x27C)),  // lint:ok header takes u32
                                           (BOOL)UITextureList_GetTexture(0x7AD719E2u, 3));
                    }
                    u8* effect = *(u8**)(a + 0x2A0);
                    if (effect != NULL) {
                        *(f32*)(effect + 0x68) = *(f32*)(*(u8**)(a + 0x27C) + 0x68);
                        *(f32*)(*(u8**)(a + 0x2A0) + 0x6C) = *(f32*)(*(u8**)(a + 0x27C) + 0x6C);
                        u8* e2 = *(u8**)(a + 0x2A0);
                        (*(ShowFn*)(*(u8**)(e2 + 0x138) + 0x2C))(e2, 0x1A);
                    }
                } else {
                    u8* gr = *(u8**)(a + 0x27C);
                    if (*(s32*)(gr + 0x10) != 0) fn_8019BC80(gr, 0);
                    *(s32*)(a + 0x2A8) = 0;
                    UIWidgetPlayAnimLoop(*(void**)(a + 0x27C), 0xA8D5FBDFu, 10);
                    CatchMinigame_CountResult(a, *(s32*)(node + 0x1C));
                    TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.1f, 4);
                }
                (*(VoidFn*)(*(u8**)node + 0x14))(node);
                s32 slot = *(s32*)(node + 0x10);
                if (slot > -1 && slot < 10) {
                    u8* obj = *(u8**)(a + slot * 4 + 0xEE4);
                    if (obj != NULL) {
                        (*(VoidFn*)(*(u8**)obj + 0x14))(obj);
                        CatchObject_Release(obj, 0);
                    }
                    *(s32*)(node + 0x10) = -1;
                }
            }
        }
        node = next;
    }
}

// 0x8002F208
// Catch mini-game: spawns a new batch of falling objects for `lane` (left lane when lane == g+0x90).
// Rolls a random type (weights depend on the lane), takes the first free object of that type's array
// and throws it, together with the first free pool object, towards the lane; the pool object's index
// is stored in the first one (+0x10, -1 if none) and that pool object is then released.
void CatchMinigame_SpawnInLane(void* g_, void* lane, f32 delay) {
    u8* g = (u8*)g_;
    (void)delay;
    f32 hi = 40.0f;
    s32 left = lane == (void*)(g + 0x90);
    f32 hiLimit = 20.0f + 40.0f;
    if (left == 0) {
        hiLimit += 10.0f;
        hi = 40.0f - 10.0f;
    }
    u8** objs = NULL;
    u8* counters = g + left * 0x14;
    u8* state = counters + 0xF10;
    while (objs == NULL) {
        f32 roll = 0.0f + (100.0f * (2.3283064e-10f * (f32)RandomU32()));
        if (roll > hiLimit) break;
        if (roll > hi) {
            s32 n = *(s32*)(counters + 0xF14);
            if (n < 3) {
                objs = (u8**)(g + 0xE44);
                memset(state, 0, 0x14);
                *(s32*)(counters + 0xF14) = n + 1;
            }
        } else {
            switch (RandomU32() % 3) {
            case 0: {
                s32 n = *(s32*)(counters + 0xF18);
                if (n < 3) {
                    objs = (u8**)(g + 0xE6C);
                    memset(state, 0, 0x14);
                    *(s32*)(counters + 0xF18) = n + 1;
                }
                break;
            }
            case 1: {
                s32 n = *(s32*)(counters + 0xF1C);
                if (n < 3) {
                    objs = (u8**)(g + 0xE94);
                    memset(state, 0, 0x14);
                    *(s32*)(counters + 0xF1C) = n + 1;
                }
                break;
            }
            case 2: {
                s32 n = *(s32*)(counters + 0xF20);
                if (n < 3) {
                    objs = (u8**)(g + 0xEBC);
                    memset(state, 0, 0x14);
                    *(s32*)(counters + 0xF20) = n + 1;
                }
                break;
            }
            }
        }
    }
    if (objs == NULL) return;

    f32 poolX = 64.0f + 650.0f;
    if (objs == (u8**)(g + 0xE44)) {
        poolX += *(f32*)(*(u8**)(*(u8**)(g + 0xE44) + 4) + 0x74) * 0.5f;
    }
    f32 y = left != 0 ? 140.0f : 336.0f;
    f32 speed = left != 0 ? 2.5f : 4.0f;
    s32 k = 0;
    s32 poolIdx;
    {
        f32 target[3] = { 650.0f, y, 0.0f };
        for (s32 c = 0; c < 10; c++) {
            u8* o = objs[k];
            if (*(u8*)(o + 0x20) == 0 && *(s32*)(o + 4) != 0) {
                CatchObject_SetLane(objs[k], lane);
                f32 t[3] = { target[0], target[1], target[2] };
                CatchObject_Launch(objs[k], t, speed);
                break;
            }
            k++;
        }
    }
    poolIdx = 0;
    {
        f32 target[3] = { poolX, y, 0.0f };
        for (s32 c = 0; c < 10; c++) {
            u8* o = *(u8**)(g + 0xEE4 + poolIdx * 4);
            if (*(u8*)(o + 0x20) == 0 && *(s32*)(o + 4) != 0) {
                u8* pg = g + poolIdx * 4;
                CatchObject_SetLane(*(u8**)(pg + 0xEE4), lane);
                f32 t[3] = { target[0], target[1], target[2] };
                CatchObject_Launch(*(u8**)(pg + 0xEE4), t, speed);
                break;
            }
            poolIdx++;
        }
    }
    if (poolIdx > 9) poolIdx = -1;
    *(s32*)(objs[k] + 0x10) = poolIdx;
    if (poolIdx > -1 && poolIdx < 10) {
        u8* o = *(u8**)(g + poolIdx * 4 + 0xEE4);
        if (o != NULL) CatchObject_Release(o, 1);
    }
}

// 0x8002F6DC
void CatchMinigame_UpdateHints(u8* arg0, f32 farg0) {
    Challenge_UpdateHints(arg0, farg0);
    CatchMinigame_UpdateObjects(arg0, farg0);
}

// 0x8002F720
// Per-frame update of the catch mini-game: objects, both lanes, then copies two floats
// from the source record at +0xF0C into the object at +0x294 and runs its slot 0x2C.
void CatchMinigame_UpdateCatcher(u8* p, f32 dt) {
    fn_8002238C();
    CatchMinigame_UpdateObjects(p, dt);
    CatchMinigame_UpdateLane(p, p + 0x90, *(u8*)(p + 0xF74), dt);
    CatchMinigame_UpdateLane(p, p + 0xC8, *(u8*)(p + 0xF74) == 0, dt);

    u8* a = *(u8**)(p + 0x294);
    if (a != NULL) {
        u8* b = *(u8**)(p + 0xF0C);
        if (b != NULL) {
            u8* src = *(u8**)(b + 0x4);
            *(f32*)(a + 0x68) = *(f32*)(src + 0x68);
            *(f32*)(a + 0x6C) = *(f32*)(src + 0x6C);
            (*(void (**)(u8*, s32))(*(u8**)(a + 0x138) + 0x2C))(a, 0x1A);
        }
    }
}

// 0x8002F7EC
void SewerScooper_UpdateFailure(u8* arg0, f32 farg0) {
    u8* obj;
    u8* a;
    u8* src;

    fn_800223D4();
    CatchMinigame_UpdateObjects(arg0, farg0);
    CatchMinigame_UpdateLane(arg0, arg0 + 0x90, (BOOL) * (u8*)(arg0 + 0xF74), farg0);
    CatchMinigame_UpdateLane(arg0, arg0 + 0xC8, *(u8*)(arg0 + 0xF74) == 0, farg0);
    obj = *(u8**)(arg0 + 0x294);
    if (obj != NULL) {
        a = *(u8**)(arg0 + 0xF0C);
        if (a != NULL) {
            src = *(u8**)(a + 0x4);
            *(f32*)(obj + 0x68) = *(f32*)(src + 0x68);
            *(f32*)(obj + 0x6C) = *(f32*)(src + 0x6C);
            // Virtual-style call: fn = *(*(obj + 0x138) + 0x2C), args (obj, 0x1A, src).
            ((void (*)(u8*, s32, u8*))(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x1A, src);
        }
    }
}
}

// 0x8002FA64
extern "C" void fn_8002FA64(void) {
    fn_800222F0();
}

// 0x8002FCCC
extern "C" void CatchMinigame_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x8002FCD0
extern "C" void CatchMinigame_ClearResult(void) {
    Challenge_ClearResult();
}

extern "C" {
// 0x8002FCD4
// Releases the handle at +0xF78 (if set), then runs the shared cleanup fn_80022390.
void CatchMinigame_StopSound(u8* arg0) {
    s32 handle = *(s32*)(arg0 + 0xF78);
    if (handle > 0) {
        SoundVoiceHandle_Release(handle);
    }
    fn_80022390();
}

// 0x8002FD18
// Releases the handle at +0xF78 (if set), then runs the shared cleanup fn_800223D8.
void CatchMinigame_StopSoundQuit(u8* arg0) {
    s32 handle = *(s32*)(arg0 + 0xF78);
    if (handle > 0) {
        SoundVoiceHandle_Release(handle);
    }
    fn_800223D8();
}

// 0x8002FE14
// Counts a result (kind 2/3/4: counters +0xF64/+0xF68/+0xF6C, total +0xF60), plays its sound
// and calls virtual slot 0x60, then updates the progress bar element (+0x280) and the
// remaining-count text (+0x278): bar value = min(total / 10 * max, max) where max is at +0xF48.
void CatchMinigame_CountResult(u8* obj, s32 kind) {
    typedef void (*Fn)(u8*);
    switch (kind) {
    case 2:
        *(s32*)(obj + 0xF64) = *(s32*)(obj + 0xF64) + 1;
        *(s32*)(obj + 0xF60) = *(s32*)(obj + 0xF60) + 1;
        PlaySound(0x37C87E25u, 0, 0, 0, 0, 0);
        (*(Fn*)(*(u8**)(obj + 0x4) + 0x60))(obj);
        break;
    case 3:
        *(s32*)(obj + 0xF68) = *(s32*)(obj + 0xF68) + 1;
        *(s32*)(obj + 0xF60) = *(s32*)(obj + 0xF60) + 1;
        PlaySound(0x7D7672C9u, 0, 0, 0, 0, 0);
        (*(Fn*)(*(u8**)(obj + 0x4) + 0x60))(obj);
        break;
    case 4:
        *(s32*)(obj + 0xF6C) = *(s32*)(obj + 0xF6C) + 1;
        *(s32*)(obj + 0xF60) = *(s32*)(obj + 0xF60) + 1;
        PlaySound(0x9FC3AA91u, 0, 0, 0, 0, 0);
        (*(Fn*)(*(u8**)(obj + 0x4) + 0x60))(obj);
        break;
    default:
        break;
    }
    f32 max = *(f32*)(obj + 0xF48);
    f32 val = max * ((f32)*(s32*)(obj + 0xF60) / 10.0f);
    if (!(val < max)) val = max;
    u8* bar = *(u8**)(obj + 0x280);
    *(f32*)(bar + 0x74) = val;
    typedef void (*BarFn)(u8*, s32);
    (*(BarFn*)(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);
    UIText_SetString_Int(**(u32**)(obj + 0x278), 10 - *(s32*)(obj + 0xF60));
}

// 0x8002FFBC
// Scrolls the two background strips left (speeds at +0x2AC/+0x2B0) and moves them on the widgets;
// when a strip has scrolled a full 640 width off-screen it wraps by 640 and swaps its list entries.
void CatchMinigame_UpdateObjects(void* g, f32 dt) {
    u8* a = (u8*)g;
    typedef void (*ShowFn)(void* self, s32 mode);
    for (s32 i = 0; i < 2; i++) {
        u8* w1 = *(u8**)(a + i * 4 + 0x284);
        *(f32*)(w1 + 0x68) = *(f32*)(w1 + 0x68) - dt * *(f32*)(a + 0x2AC);
        w1 = *(u8**)(a + i * 4 + 0x284);
        (*(ShowFn*)(*(u8**)(w1 + 0x138) + 0x2C))(w1, 0x18);
        u8* w2 = *(u8**)(a + i * 4 + 0x28C);
        *(f32*)(w2 + 0x68) = *(f32*)(w2 + 0x68) - dt * *(f32*)(a + 0x2B0);
        w2 = *(u8**)(a + i * 4 + 0x28C);
        (*(ShowFn*)(*(u8**)(w2 + 0x138) + 0x2C))(w2, 0x18);
    }
    u8* s1 = *(u8**)(a + 0x284);
    f32 x1 = 640.0f + *(f32*)(s1 + 0x68);
    if (!(x1 >= 0.0f)) {
        *(f32*)(s1 + 0x68) = 640.0f + x1;
        *(u8**)(a + 0x284) = *(u8**)(a + 0x288);
        *(u8**)(a + 0x288) = s1;
    }
    u8* s2 = *(u8**)(a + 0x28C);
    f32 x2 = 640.0f + *(f32*)(s2 + 0x68);
    if (!(x2 >= 0.0f)) {
        *(f32*)(s2 + 0x68) = 640.0f + x2;
        *(u8**)(a + 0x28C) = *(u8**)(a + 0x290);
        *(u8**)(a + 0x290) = s2;
    }
}

// 0x80030184
// Sets the flag at +0xF7C and calls Challenge_PlayChatter2 once, when the value at +0x6C is inside
// (0, +0x78 * k) and the bits of (+0xF60 ^ 5) give a negative test.
void CatchMinigame_PlayChatter2(u8* p) {
    f32 pos = *(f32*)(p + 0x6C);
    s32 x = *(s32*)(p + 0xF60) ^ 5;
    s32 bits = (x >> 1) - (x & 5);
    if (pos > lbl_805FCC20 && pos < *(f32*)(p + 0x78) * lbl_805FCC3C &&
        *(u8*)(p + 0xF7C) == 0 && bits < 0) {
        Challenge_PlayChatter2();
        *(u8*)(p + 0xF7C) = 1;
    }
}

// 0x80030208
void fn_80030208(void) {
    u8* g = lbl_803C4D60;
    *(f32*)(g + 0x0) = lbl_805FCC20;
    *(f32*)(g + 0x4) = lbl_805FCC24;
    *(f32*)(g + 0x8) = lbl_805FCC20;
}

// 0x800302B0
// Initializes a record from the source object at arg1: copies the vector at +0x68..+0x70 to +0x2C..+0x34,
// clears the state words, and sets the timer at +0x18 to a random value in 8..12.
void CatchObject_Setup(u8* arg0, u8* arg1) {
    *(u8**)(arg0 + 0x4) = arg1;
    *(s32*)(arg0 + 0x24) = 0;
    *(u8*)(arg0 + 0x20) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg1 + 0x68);
    *(f32*)(arg0 + 0x30) = *(f32*)(arg1 + 0x6C);
    *(f32*)(arg0 + 0x34) = *(f32*)(arg1 + 0x70);
    *(s32*)(arg0 + 0x14) = 0;
    *(f32*)(arg0 + 0x18) = (f32)((RandomU32() % 5) + 8);
}

// 0x80030368
// Unlinks the UI list entry from its doubly linked list (next at +8, prev at +0xC), then resets
// its element (+4): anim 0, y at 690.0, vtable slot 0x2C(0x18), hidden. Returns the old prev.
u8* CatchObject_Remove(u8* arg0) {
    u8* prev = *(u8**)(arg0 + 0xC);
    if (prev != NULL) *(void**)(prev + 0x8) = *(void**)(arg0 + 0x8);
    u8* next = *(u8**)(arg0 + 0x8);
    if (next != NULL) *(void**)(next + 0xC) = *(void**)(arg0 + 0xC);
    *(void**)(arg0 + 0x8) = NULL;
    *(void**)(arg0 + 0xC) = NULL;
    *(u8*)(arg0 + 0x20) = 0;
    fn_8019BC80(*(u8**)(arg0 + 0x4), 0);
    *(f32*)(*(u8**)(arg0 + 0x4) + 0x68) = 690.0f;
    u8* el = *(u8**)(arg0 + 0x4);
    (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x18);
    UIElement_SetVisibleFlag(**(u32**)(arg0 + 0x4), 0);
    return prev;
}

// 0x80030414
// Puts a catch object on the lane start (x, y from target, z = 10.0), shows it, picks a random
// variant (0..2) at +0x24, activates it (+0x20), plays widget mode 0x1A and calls virtual slot 0x1C
// with the speed.
void CatchObject_Launch(void* obj, const f32 target[3], f32 speed) {
    u8* o = (u8*)obj;
    typedef void (*ShowFn)(void* self, s32 mode);
    typedef void (*LaunchFn)(void* self, f32 speed);
    u8* widget = *(u8**)(o + 0x4);
    *(f32*)(widget + 0x68) = target[0];
    *(f32*)(widget + 0x6C) = target[1];
    *(f32*)(widget + 0x70) = 10.0f;
    fn_8019BC80(*(u8**)(o + 0x4), 0);
    u32 r = RandomU32();
    *(u8*)(o + 0x20) = 1;
    *(s32*)(o + 0x24) = (s32)(r % 3);
    widget = *(u8**)(o + 0x4);
    (*(ShowFn*)(*(u8**)(widget + 0x138) + 0x2C))(widget, 0x1A);
    (*(LaunchFn*)(*(u8**)o + 0x1C))(o, speed);
}

// 0x800305E4
void fn_800305E4(void) {
    u8* g = lbl_803C4D70;
    *(f32*)(g + 0x0) = lbl_805FCCA0;
    *(f32*)(g + 0x4) = lbl_805FCCC0;
    *(f32*)(g + 0x8) = lbl_805FCCA0;
}
}

// 0x800306DC
extern "C" void CatchObject4_Tick(u8* a3) {
    CatchObject_Tick(a3);
}

// 0x8003074C
extern "C" void CatchObject4_PlayAnim(u8* a3, f32 f1) {
    CatchObject_PlayAnim(a3, f1);
}

// 0x80030750
extern "C" u8* CatchObject4_Remove(u8* a3) {
    return CatchObject_Remove(a3);
}

// 0x8003082C
extern "C" void CatchObject2_Tick(u8* a3) {
    CatchObject_Tick(a3);
}

// 0x8003089C
extern "C" void CatchObject2_PlayAnim(u8* a3, f32 f1) {
    CatchObject_PlayAnim(a3, f1);
}

// 0x800308A0
extern "C" u8* CatchObject2_Remove(u8* a3) {
    return CatchObject_Remove(a3);
}

// 0x8003097C
extern "C" void CatchObject3_Tick(u8* a3) {
    CatchObject_Tick(a3);
}

// 0x800309EC
extern "C" void CatchObject3_PlayAnim(u8* a3, f32 f1) {
    CatchObject_PlayAnim(a3, f1);
}

// 0x800309F0
extern "C" u8* CatchObject3_Remove(u8* a3) {
    return CatchObject_Remove(a3);
}

// 0x80030AA0
extern "C" s32 fn_80030AA0(void) {
    return 0;
}

// 0x80030AA8
extern "C" void CatchObject5_Tick(u8* a3) {
    CatchObject_Tick(a3);
}

extern "C" {
// 0x80030AAC
void CatchObject5_NextFrame(u8* arg0) {
    s32 idx;
    u8* obj;
    ScriptValue tex;

    idx = *(s32*)(arg0 + 0x24) + 1;
    *(s32*)(arg0 + 0x24) = idx;
    if (idx >= 7) {
        if (*(s32*)(arg0 + 0x38) != 0) {
            *(s32*)(arg0 + 0x24) = 0;
        } else {
            obj = *(u8**)(arg0 + 0x4);
            *(f32*)(obj + 0x70) = lbl_805FCCC8;
            (*(FnVoidPP*)(*(u8**)arg0 + 0x14))(arg0, obj);
            return;
        }
    }
    tex = UITextureList_GetTexture(0x77A5B362U, *(s32*)(arg0 + 0x24));
    if (tex != 0) {
        obj = *(u8**)(arg0 + 0x4);
        UIImage_SetTexture(*(u32*)obj, (BOOL)tex);
    }
}
}

// 0x80030B68
extern "C" u8* CatchObject5_Remove(u8* a3) {
    return CatchObject_Remove(a3);
}

extern "C" {
// 0x80030C20
// Trigger check for the point at arg1 against the link transform at +0x4: latches the flag at +0x38 and returns 1 when the
// x offset is above lbl_805FCCD4 (flag at +0x20 set) and below lbl_805FCCD8. Returns 0 if already latched.
s32 CatchObject1_HitTest(u8* arg0, u8* arg1) {
    s32 hit = 0;
    s32 inside = 0;

    if (*(s32*)(arg0 + 0x38) != 0) {
        return 0;
    }
    u8* t = *(u8**)(arg0 + 0x4);
    f32 dx = *(f32*)(arg1 + 0x0) - *(f32*)(t + 0x68);

    if (*(u8*)(arg0 + 0x20) != 0 && dx > lbl_805FCCD4) {
        inside = 1;
    }
    if (inside != 0 && dx < lbl_805FCCD8) {
        hit = 1;
    }
    if (hit != 0) {
        *(s32*)(arg0 + 0x38) = 1;
    }
    return hit;
}

// 0x80030CC8
// Per-state tick for the rumble/sound/UI-anim sequence; state 0 is idle.
void CatchObject1_Tick(u8* p) {
    CatchObject_Tick(p);
    s32 st = *(s32*)(p + 0x38);
    if (st == 0) return;

    if (st == 3) {
        if (*(s32*)(p + 0x3C) != 0) {
            TimedRumble(*(s32*)(gScriptCtx + 0x38), lbl_805FCCDC, 4);
        }
        if (*(s32*)(p + 0x40) > 0 && SoundVoice_IsActive(*(s32*)(p + 0x40)) != 0) return;
        *(s32*)(p + 0x40) = PlaySound(0xBE77A95Eu, 0, 0, 0, 0, 0);
        return;
    }
    if (st == 1) {
        *(s32*)(p + 0x38) = 2;
        u8* q = *(u8**)(p + 0x4);
        *(f32*)(q + 0x70) = lbl_805FCCE0;
        (*(void (**)(void*, s32))(*(u8**)(q + 0x138) + 0x2C))(q, 0x18);
        UIElement_PlayUIAnim(*(u32*)q, 0xD3601402u);
        PlaySound(0x741322E8u, 0, 0, 0, 0, 0);
        return;
    }
    if (st == 2) {
        u8* q = *(u8**)(p + 0x4);
        if (*(s32*)(q + 0x10) == 0) {
            *(s32*)(p + 0x38) = 3;
            *(f32*)(p + 0x18) = lbl_805FCCE4;
            *(s32*)(p + 0x40) = PlaySound(0xBE77A95Eu, 0, 0, 0, 0, 0);
        }
        return;
    }
    if (st == 4) {
        *(s32*)(p + 0x38) = 5;
        u32 r = RandomU32();
        *(f32*)(p + 0x18) = (f32)(r % 5u + 8u);
        void* sets = ScreenSetsCurrent(gScreenSets);
        u8* e = (u8*)UIAnim_FindByName(sets, 0x1FC61193u);
        if (e != NULL) {
            UIAnimPlayer_SetRate(e, lbl_805FCCE8);
            UIElement_AttachAnimPlayer(*(u8**)(p + 0x4), e, 10);
        }
        if (*(s32*)(p + 0x40) > 0) SoundVoiceHandle_Release(*(s32*)(p + 0x40));
        return;
    }
    if (st == 5) {
        u8* q = *(u8**)(p + 0x4);
        if (*(s32*)(q + 0x10) == 0) {
            (*(void (**)(void*))(*(u8**)p + 0x14))(p);
        }
    }
}

// 0x80030F28
// Advances the 4-frame cycle counter at +0x24 and swaps the image at +0x4 to the texture for
// the new frame. The texture list depends on the kind at +0x38.
void CatchObject1_NextFrame(u8* p) {
    u32 v = *(u32*)(p + 0x24) + 1u;
    u32 hi = v >> 31;
    u32 t = (v << 30) - hi;
    u32 frame = ((t << 2) | (t >> 30)) + hi;
    ScriptValue tex = 0;
    s32 kind;

    *(u32*)(p + 0x24) = frame;
    kind = *(s32*)(p + 0x38);
    if (kind == 0) {
        tex = UITextureList_GetTexture(0x4A95BAA7u, (s32)frame);
    } else if (kind == 2) {
        tex = UITextureList_GetTexture(0x33C872C9u, 0);
    } else if (kind == 3) {
        tex = UITextureList_GetTexture(0x20800DC8u, (s32)frame);
    } else if (kind == 5) {
        tex = UITextureList_GetTexture(0x20800DC8u, 1);
    }
    if (tex != 0) {
        UIImage_SetTexture(*(u32*)(*(u8**)(p + 0x4)), (BOOL)tex);
    }
}
}

// 0x80074D74
extern "C" void fn_80074D74(void) {
    *(u8*)((u8*)&lbl_805FB131) = 0;
}

extern "C" {
// 0x8007EEB8
// Throws a brain chunk: forwards to BrainToss_ThrowChunk with the brain lab object and the index stored in it.
void BrainTossThrowBrainChunk(u32 /*0x56*/ a0, f32 a1) {
    u8* lab = fn_8006FBDC();
    BrainToss_ThrowChunk(lab, (u8*)(uintptr_t)a0, *(s32*)(*(u8**)(lab + 0x1F4) + 0x268), a1);
}

// 0x8007EF04
// Brain lab: picks the landing point for a tossed chunk and starts the toss. The aim direction
// comes from the lab's facing plus `t`; the landing spot is where that ray leaves the circle
// around the lab centre (radius from the tables times the lab scale), then it is pulled onto the
// "Bucket" shape, or the other catch shapes, when the throw would land within their reach.
// Finishes by calling BrainChunk_SetupToss (toss setup) and clearing the lab's pending chunk index.
void BrainToss_ThrowChunk(u8* mgr, u8* chunk, s32 idx, f32 t) {
    f32 flightTime = lbl_803464D8[idx - 1];
    *(f32*)(chunk + 0x274) = 0.0f;
    *(f32*)(chunk + 0x278) = flightTime;
    f32 radius = lbl_803464E4[idx - 1] * *(f32*)(mgr + 0xB4);

    // Start position (the chunk's current position) is also the ray origin.
    u8* pos = *(u8**)(chunk + 0x4);
    f32 px = *(f32*)(pos + 0x0);
    f32 py = *(f32*)(pos + 0x4);
    f32 pz = *(f32*)(pos + 0x8);
    *(f32*)(chunk + 0x280) = px;
    *(f32*)(chunk + 0x284) = py;
    *(f32*)(chunk + 0x288) = pz;

    // Ray direction: lab facing (negated Y axis of its rotation) turned by t quarter-turns.
    u8* labObj = *(u8**)(*(u8**)(mgr + 0x1F4) + 0x4);
    Vec3 axis = QuatGetAxisY((const Quat*)(labObj + 0xC));
    f32 ang = fn_8033F1FC(-axis.x, -axis.y);
    f32 q = kTwoOverPi * ang + kTwoOverPi * t;
    f32 dx = sinf(kHalfPi * q);
    f32 dy = cosf(kHalfPi * q);

    // Landing spot on the circle around the lab centre. If the ray misses, the original reads
    // uninitialized stack here; start from zero.
    u8* center = *(u8**)(*(u8**)(mgr + 0x8C) + 0x5C);
    f32 cx = *(f32*)(center + 0x8);
    f32 cy = *(f32*)(center + 0xC);
    f32 hx = 0.0f;
    f32 hy = 0.0f;
    f32 hz;
    RayCircleHit(px, py, dx, dy, cx, cy, radius * radius, &hx, &hy);
    hz = 0.0f;

    // The "Bucket" shape in the lab's shape list (NULL list if empty), and the chunk's own shape.
    u8* shapes = *(u8**)(*(u8**)(mgr + 0x29C) + 0x8C);
    u8* list = (*(s32*)(shapes + 0x10) == 0) ? NULL : **(u8***)(shapes + 0xC);
    u8* bucket = PhysicsBody_FindShapeByKey(list, kHashBucket);
    u8* own = (u8*)PhysicsBodyGetBase(*(u8**)(chunk + 0x8C));
    u8* ctl = *(u8**)(mgr + 0x29C);
    s32 caught = 0;

    if (*(u8*)(ctl + 0x270) != 0 && *(s32*)(chunk + 0x264) == 1) {
        // Bucket is active and the chunk is in the aiming state: caught if the landing spot is
        // within the combined radii and there is time left.
        f32 ddx = *(f32*)(bucket + 0x14) - hx;
        f32 ddy = *(f32*)(bucket + 0x18) - hy;
        f32 dist = SqrtGuard(ddx * ddx + ddy * ddy);
        if (dist < *(f32*)(bucket + 0x3C) + *(f32*)(own + 0x3C)
            && flightTime < *(f32*)(ctl + 0x26C) - *(f32*)(ctl + 0x268)) {
            caught = 1;
            hz = *(f32*)(bucket + 0x1C);
        }
    } else if (*(u8*)(ctl + 0x284) != 0 && flightTime < *(f32*)(ctl + 0x26C) - *(f32*)(ctl + 0x268)) {
        // Secondary catch: ray against a 0.5-radius circle around the bucket; if it hits, shrink the
        // landing circle by the distance from the lab object (ctl+4) to the bucket and aim again.
        f32 bx = *(f32*)(bucket + 0x14);
        f32 by = *(f32*)(bucket + 0x18);
        f32 ux, uy;
        if (RayCircleHit(px, py, dx, dy, bx, by, 0.25f, &ux, &uy)) {
            u8* o = *(u8**)(ctl + 0x4);
            f32 ex = *(f32*)(o + 0x0) - bx;
            f32 ey = *(f32*)(o + 0x4) - by;
            f32 ez = *(f32*)(o + 0x8) - 0.0f;
            f32 r = SqrtGuard(ez * ez + (ex * ex + ey * ey));
            f32 r2 = radius - r;
            f32 h2x = 0.0f;   // uninitialized in the original when the ray misses
            f32 h2y = 0.0f;
            RayCircleHit(px, py, dx, dy, cx, cy, r2 * r2, &h2x, &h2y);
            f32 fx = *(f32*)(bucket + 0x14) - h2x;
            f32 fy = *(f32*)(bucket + 0x18) - h2y;
            f32 dist = SqrtGuard(fx * fx + fy * fy);
            if (dist < *(f32*)(bucket + 0x3C) + *(f32*)(own + 0x3C)) {
                caught = 1;
                hx = h2x;
                hy = h2y;
                hz = *(f32*)(bucket + 0x1C);
            }
        }
    } else if (*(s32*)(chunk + 0x264) != 1) {
        hz = *(f32*)(bucket + 0x1C);
    }

    // Second catch object (mgr+0x2A0): only when the bucket did not catch it.
    u8* ctl2 = *(u8**)(mgr + 0x2A0);
    if (*(u8*)(ctl2 + 0x270) != 0 && caught == 0) {
        u8* o = (u8*)PhysicsBodyGetBase(*(u8**)(ctl2 + 0x8C));
        f32 ddx = *(f32*)(o + 0x14) - hx;
        f32 ddy = *(f32*)(o + 0x18) - hy;
        f32 dist = SqrtGuard(ddx * ddx + ddy * ddy);
        if (dist < *(f32*)(o + 0x3C) + *(f32*)(own + 0x3C)) {
            hz = *(f32*)(o + 0x1C);
        }
    }

    *(f32*)(chunk + 0x28C) = hx;
    *(f32*)(chunk + 0x290) = hy;
    *(f32*)(chunk + 0x294) = hz;
    BrainChunk_SetupToss(chunk);
    *(s32*)(*(u8**)(mgr + 0x1F4) + 0x268) = -1;
}

// 0x8007F900
// Picks a free prop slot (byte +0x268 == 0, the last one wins) among the +0x298 entries at
// +0x1F8, else the entry with a matching key (0xB487463E) and the smallest +0x270 timer, and
// starts it in state arg1 (state table gBrainChunkPropStates). Returns the slot or NULL.
u8* BrainToss_ActivateFreeChunk(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0x298);
    u8* best = NULL;
    for (s32 i = 0; i < count; i++) {
        u8* e = *(u8**)(arg0 + 0x1F8 + i * 4);
        if (*(u8*)(e + 0x268) == 0) best = e;
    }
    if (best == NULL) {
        f32 minT = 1e10f;
        for (s32 i = 0; i < count; i++) {
            u8* e = *(u8**)(arg0 + 0x1F8 + i * 4);
            u8* cursor = **(u8***)(e + 0xA4);
            s32 idx = *(s32*)(cursor + 0x4);
            u8* entry = idx > -1 ? **(u8***)cursor + idx * 0x30 : NULL;
            u32 key = entry ? *(u32*)(entry + 0x4) : 0;
            if (key == 0xB487463Eu) {
                f32 t = *(f32*)(e + 0x270);
                if (t < minT) {
                    best = e;
                    minT = t;
                }
            }
        }
    }
    if (best != NULL) {
        *(s32*)(best + 0x26C) = 1;
        *(s32*)(best + 0x264) = arg1;
        SetPropState(best, *(u32*)(gBrainChunkPropStates + arg1 * 4), 0);
        *(u32*)(best + 0x15C) |= 0x400000;
    }
    return best;
}

// 0x8007FD98
void Mtx43_Translate(u8* arg0, u8* arg1) {
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x24) + *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x28) + *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x2C) + *(f32*)(arg1 + 0x8);
}

// 0x8007FDCC
// Copies a 12-float block (0x30 bytes) from arg1 to arg0.
void Mtx43_Copy(u8* arg0, u8* arg1) {
    *(f32*)(arg0 + 0x0) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x4) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0xC) = *(f32*)(arg1 + 0xC);
    *(f32*)(arg0 + 0x10) = *(f32*)(arg1 + 0x10);
    *(f32*)(arg0 + 0x14) = *(f32*)(arg1 + 0x14);
    *(f32*)(arg0 + 0x18) = *(f32*)(arg1 + 0x18);
    *(f32*)(arg0 + 0x1C) = *(f32*)(arg1 + 0x1C);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x20);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg1 + 0x24);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg1 + 0x28);
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg1 + 0x2C);
}

// 0x800809C8
// Picks a brain chunk from the brain toss manager (random roll against the +0xBC threshold),
// activates it above the player's position (+5 up) and sends it event 0x274858A5.
u32 /*0x06*/ BrainTossReloadBrainChunk(void) {
    u8* mgr = fn_8006FBDC();
    f32 roll = kU32ToUnit * (f32)RandomU32();
    u8* obj = BrainToss_ActivateFreeChunk(mgr, roll < *(f32*)(mgr + 0xBC));
    if (obj == NULL) return 0;
    if (*(u8*)(obj + 0x268) != 1) {
        *(u8*)(obj + 0x268) = 1;
        if ((*(GetSubFn*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* sub = (*(GetSubFn*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(sub + 0x8) |= 2;
        }
        u8* node = *(u8**)(obj + 0x4);
        *(u32*)(node + 0x20) |= 2;
        *(s32*)(obj + 0x2B4) = 0;
    }
    u8* target = *(u8**)(*(u8**)(mgr + 0x1F4) + 0x4);
    f32 x = *(f32*)(target + 0x0) + 0.0f;
    f32 y = *(f32*)(target + 0x4) + 0.0f;
    f32 z = *(f32*)(target + 0x8) + 5.0f;
    *(f32*)(obj + 0x274) = 0.0f;
    u8* p = *(u8**)(obj + 0x4);
    *(f32*)(p + 0x0) = x;
    *(f32*)(p + 0x4) = y;
    *(f32*)(p + 0x8) = z;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x8000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x4000;
    p = *(u8**)(obj + 0x4);
    *(u32*)(p + 0x20) |= 0x10000000;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(SetFlagFn*)(*(u8**)obj + 0x14))(obj, 1);
    ScopedLockDtor(&lock, -1);
    EventSend(gEventMgr, obj, NULL, 0x274858A5u, 0, 0, 1, 0);
    return 1;
}

// 0x80080C5C
// Returns the active chunk (type 1, flag +0x268 set, model hash 0xB4C6463E) closest to the
// position stored in the object at +0x29C, or NULL. Chunks are listed at +0x1F8, count at +0x298.
u8* BrainToss_FindNearestMeatChunk(u8* self) {
    u8* best = NULL;
    s32 count = *(s32*)(self + 0x298);
    u8* ref = *(u8**)(*(u8**)(self + 0x29C) + 0x4);
    f32 rx = *(f32*)(ref + 0x0);
    f32 ry = *(f32*)(ref + 0x4);
    f32 rz = *(f32*)(ref + 0x8);
    f32 bestDist = 100000.0f;
    for (s32 i = 0; i < count; i++) {
        u8* chunk = *(u8**)(self + 0x1F8 + i * 4);
        s32 type = *(s32*)(chunk + 0x264);
        u8* a = *(u8**)(*(u8**)(chunk + 0xA4) + 0x0);
        if (type != 1 || *(u8*)(chunk + 0x268) == 0) continue;
        s32 idx = *(s32*)(a + 0x4);
        u8* ent = NULL;
        if (idx > -1) ent = *(u8**)(*(u8**)(a + 0x0) + 0x0) + idx * 0x30;
        u32 hash = ent != NULL ? *(u32*)(ent + 0x4) : 0;
        if (hash != 0xB4C6463Eu) continue;
        u8* pos = *(u8**)(chunk + 0x4);
        f32 dx = *(f32*)(pos + 0x0) - rx;
        f32 dy = *(f32*)(pos + 0x4) - ry;
        f32 dz = *(f32*)(pos + 0x8) - rz;
        f32 dist = SqrtGuard(dz * dz + (dx * dx + dy * dy));
        if (dist < bestDist) {
            bestDist = dist;
            best = chunk;
        }
    }
    return best;
}

// 0x80080DC0
// Adds a score-like delta to the meter at +0x328 (clamped 0..100): bumps the per-slot counter,
// rolls four table lookups, picks one by the chunk's slot (+0x2B8) and multiplies by +0x26C.
void BrainToss_AddScore(u8* self, u8* chunk) {
    u8* counters = *(s32*)(chunk + 0x264) == 1 ? self + 0x340 : self + 0x330;
    s32 slot = *(s32*)(chunk + 0x2B8);
    s32* counter = (s32*)(counters + slot * 4);
    *counter += 1;
    s32 v0 = lbl_80346520[Experiment_GetGrade(NULL)];
    s32 v1 = lbl_80346530[Experiment_GetGrade(NULL)];
    s32 v2 = lbl_80346540[Experiment_GetGrade(NULL)];
    s32 v3 = lbl_80346550[Experiment_GetGrade(NULL)];
    s32 amount = 0;
    s32 isBrainBody;
    u8* held = *(u8**)(chunk + 0x2B4);
    if (held == NULL) {
        isBrainBody = 0;
    } else {
        u8* sub = *(u8**)(held + 0x9C);
        u32 hash = sub != NULL ? *(u32*)(sub + 0x8) : 0;
        isBrainBody = hash == 0xB2E0CC76u;  // "brain_bodyA"
    }
    switch (*(s32*)(chunk + 0x2B8)) {
    case 1:
        if (isBrainBody) {
            if (*(s32*)(chunk + 0x264) == 1) {
                amount = v3;
            } else {
                fn_80085C34(*(u8**)(self + 0x2A0), 1);
                amount = v2;
            }
        }
        break;
    case 2:
        if (*(s32*)(chunk + 0x264) != 1) amount = v0;
        break;
    case 3:
        if (isBrainBody && *(s32*)(chunk + 0x264) != 1) amount = v1;
        break;
    default:
        break;
    }
    amount *= *(s32*)(chunk + 0x26C);
    f32 meter = *(f32*)(self + 0x328) + (f32)amount * lbl_80346560[Experiment_GetGrade(NULL)];
    f32 out = 0.0f;
    if (meter >= 0.0f) {
        out = 100.0f;
        if (meter <= 100.0f) out = meter;
    }
    *(f32*)(self + 0x328) = out;
    if (amount > 0) {
        fn_800712B8();
    } else if (amount < 0) {
        fn_800712B4();
    }
}
}

// 0x80080FC0
extern "C" f32 BrainToss_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0x328);
}

// 0x80080FC8
extern "C" f32 BrainToss_GetScore(u8* a3) {
    return *(f32*)(a3 + 0x328);
}

extern "C" {
// 0x80081404
// Counts down the timer at +0x388; when it expires re-rolls which of the 6 slots (mask byte at
// +0x384) are lit, resets the timer, then spawns an effect and sound for lit slots and frees the
// effect handle (+0x36C) of unlit ones.
void BrainToss_UpdateGasSpouts(u8* obj, f32 dt) {
    f32 timer = *(f32*)(obj + 0x388) - dt;
    *(f32*)(obj + 0x388) = timer;
    if (timer >= 0.0f) return;
    f32 f31 = lbl_80346780[Experiment_GetGrade(NULL)];
    f32 f30 = lbl_80346770[Experiment_GetGrade(NULL)];
    f32 f29 = lbl_80346790[Experiment_GetGrade(NULL)];
    s32 minCount = lbl_80346750[Experiment_GetGrade(NULL)];
    s32 maxCount = lbl_80346760[Experiment_GetGrade(NULL)];
    s32 mask = 0;
    if (*(u8*)(obj + 0x384) == 0) {
        s32 count = 0;
        s32 want = minCount + (s32)(RandomU32() % (u32)((maxCount - minCount) + 1));
        while (count < want) {
            s32 r = (s32)(RandomU32() % 6u);
            if (!((mask >> r) & 1)) {
                count++;
                mask = (u8)(mask | (1 << r));
            }
        }
        *(f32*)(obj + 0x388) = f30;
    } else {
        f32 neg = -f29;
        *(f32*)(obj + 0x388) = f31 + (neg + (f29 - neg) * (kU32ToUnit * (f32)RandomU32()));
    }
    *(u8*)(obj + 0x384) = (u8)mask;
    for (s32 i = 0; i < 6; i++) {
        if ((*(u8*)(obj + 0x384) >> i) & 1) {
            u8* node = *(u8**)(obj + 0x354 + i * 4);
            f32 pos[4];
            pos[0] = *(f32*)(node + 0x8);
            pos[1] = *(f32*)(node + 0xC);
            pos[2] = *(f32*)(node + 0x10);
            pos[3] = 0.0f;
            ((SpawnFn)SpawnEffectAt)(gParticleEffectMgr, 0xFDB35BFEu, pos, obj + 0x36C + i * 4);  // 4th arg: handle slot
            if (gVoiceSfxHandle == NULL) {
                void* h = MemAllocCounted(1);
                if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
                gVoiceSfxHandle = h;
            }
            PlaySound(0x6158D3FDu, 0, 0, 0, 0, 1);
        } else {
            u8* fx = *(u8**)(obj + 0x36C + i * 4);
            if (fx != NULL) {
                fn_801C849C(gParticleEffectMgr, fx);
                *(u8**)(obj + 0x36C + i * 4) = NULL;
            }
        }
    }
}

// 0x80081AF4
// Brain chunk constructor: base ctor, then zero the state block (+0x264..+0x2AC), default speed
// from lbl_803464F0 at +0x2B0, vtable gEntityBrainChunkVtable.
u8* BrainChunk_Construct(u8* obj, s32 a, void* params, s32 b) {
    Entity_Prop_Construct(obj, a, params, b);
    f32 zero = 0.0f;
    *(s32*)(obj + 0x264) = 0;
    *(u8**)(obj + 0x0) = gEntityBrainChunkVtable;
    *(u8*)(obj + 0x268) = 0;
    *(s32*)(obj + 0x26C) = 1;
    *(f32*)(obj + 0x270) = zero;
    *(f32*)(obj + 0x274) = zero;
    *(f32*)(obj + 0x278) = zero;
    *(f32*)(obj + 0x27C) = zero;
    *(f32*)(obj + 0x280) = zero;
    *(f32*)(obj + 0x284) = zero;
    *(f32*)(obj + 0x288) = zero;
    *(f32*)(obj + 0x28C) = zero;
    *(f32*)(obj + 0x290) = zero;
    *(f32*)(obj + 0x294) = zero;
    *(f32*)(obj + 0x298) = zero;
    *(f32*)(obj + 0x29C) = zero;
    *(f32*)(obj + 0x2A0) = zero;
    *(f32*)(obj + 0x2A4) = zero;
    *(f32*)(obj + 0x2A8) = zero;
    *(f32*)(obj + 0x2AC) = zero;
    *(f32*)(obj + 0x2B0) = (*(f32*)lbl_803464F0);
    *(s32*)(obj + 0x2B4) = 0;
    *(s32*)(obj + 0x2B8) = 0;
    *(s32*)(obj + 0x2C0) = 0;
    return obj;
}

// 0x80081BD0
// Brain chunk deleting destructor: reset vtable and pose, run the base dtor, free if del > 0.
u8* BrainChunk_Delete(u8* obj, s32 del) {
    if (obj != NULL) {
        *(u8**)(obj + 0x0) = gEntityBrainChunkVtable;
        *(s32*)(obj + 0x2C0) = 0;
        BrainChunkResetPose(obj);
        *(f32*)(obj + 0x274) = 0.0f;
        *(u8*)(obj + 0x268) = 0;
        GameEntity_Delete(obj, 0);
        if (del > 0) operator_delete(obj);
    }
    return obj;
}

// 0x80081CB0
// Parks the chunk: stores a at +0x2C0, resets the pose, sets flag 0x400000 at +0x15C, calls
// virtual slot 0x18 (arg 1) under a lock, and if the chunk was active clears its active state.
void BrainChunk_Park(u8* obj, s32 a) {
    *(s32*)(obj + 0x2C0) = a;
    BrainChunkResetPose(obj);
    u32 flags = *(u32*)(obj + 0x15C);
    *(f32*)(obj + 0x274) = 0.0f;
    *(u32*)(obj + 0x15C) = flags | 0x400000;
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(SetFlagFn*)(*(u8**)obj + 0x18))(obj, 1);
    ScopedLockDtor(&lock, -1);
    if (*(u8*)(obj + 0x268) != 0) {
        *(u8*)(obj + 0x268) = 0;
        if ((*(GetSubFn*)(*(u8**)obj + 0xC))(obj) != NULL) {
            u8* sub = (*(GetSubFn*)(*(u8**)obj + 0xC))(obj);
            *(u32*)(sub + 0x8) &= ~2u;
        }
        u8* node = *(u8**)(obj + 0x4);
        *(u32*)(node + 0x20) &= ~2u;
        *(s32*)(obj + 0x2B4) = 0;
    }
}
}

// 0x80082114
extern "C" void fn_80082114(u8* a3) {
    *(f32*)(a3 + 0x274) = lbl_805FD800;
}

extern "C" {
// 0x80082120
// Sets up a toss to the end point p: stores it at +0x28C, derives the launch velocity (+0x298..)
// from start (+0x280) over duration +0x278 under gravity, and solves for the flight time at +0x27C.
void BrainChunk_SetupTossTo(u8* obj, f32* p) {
    f32 half = 0.5f;
    f32 zero = lbl_805FD800;
    f32 speed = *(f32*)(obj + 0x2B0);
    f32 dur = *(f32*)(obj + 0x278);
    f32 invDur = 1.0f / dur;
    f32 ex = p[0];
    f32 ey = p[1];
    f32 ez = p[2];
    *(f32*)(obj + 0x28C) = ex;
    *(f32*)(obj + 0x290) = ey;
    *(f32*)(obj + 0x294) = ez;
    f32 k = dur * ((half * speed) * dur);
    f32 sx0 = *(f32*)(obj + 0x280);
    f32 sy1 = *(f32*)(obj + 0x284);
    f32 sz0 = *(f32*)(obj + 0x288);
    f32 gx = gBrainChunkGravity[0] * k;
    f32 gy = gBrainChunkGravity[1] * k;
    f32 gz = gBrainChunkGravity[2] * k;
    f32 vx = (ex - (gx + sx0)) * invDur;
    f32 vy = (ey - (gy + sy1)) * invDur;
    f32 vz = (ez - (gz + sz0)) * invDur;
    *(f32*)(obj + 0x298) = vx;
    *(f32*)(obj + 0x29C) = vy;
    *(f32*)(obj + 0x2A0) = vz;
    f32 z0 = sz0 - zero;
    f32 a = *(f32*)(obj + 0x2B0) * (half * gBrainChunkGravity[2]);
    f32 disc = (vz * vz) - ((4.0f * a) * z0);
    f32 root = zero;
    if (!(disc <= zero)) root = sqrtf(disc);
    f32 nb = -vz;
    f32 den = 2.0f * a;
    f32 t1 = (nb + root) / den;
    f32 t2 = (nb - root) / den;
    if (t1 <= t2) t1 = t2;
    *(f32*)(obj + 0x27C) = t1;
}
}

// 0x8008236C
extern "C" void fn_8008236C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x274) += f1;
}

// 0x8008237C
u32 BrainChunkIsInUse(u32 a3) {
    return (u32)*(u8*)(Obj(a3) + 0x268);
}

extern "C" {
// 0x80082384
// Marks the brain chunk in use / not in use: sets or clears flag 2 on its collider and scene
// object, and resets the state timer at +0x2B4.
void BrainChunkSetInUse(u32 /*0x56*/ a0, u32 /*0x06*/ a1) {
    u8* chunk = (u8*)(uintptr_t)a0;
    u8 on = a1 != 0;
    if (*(u8*)(chunk + 0x268) != on) {
        *(u8*)(chunk + 0x268) = on;
        typedef u8* (*GetColliderFn)(u8*);
        if (on == 0) {
            if ((*(GetColliderFn*)(*(u8**)chunk + 0xC))(chunk) != NULL) {
                u8* collider = (*(GetColliderFn*)(*(u8**)chunk + 0xC))(chunk);
                *(u32*)(collider + 8) &= ~2u;
            }
            *(u32*)(*(u8**)(chunk + 4) + 0x20) &= ~2u;
        } else {
            if ((*(GetColliderFn*)(*(u8**)chunk + 0xC))(chunk) != NULL) {
                u8* collider = (*(GetColliderFn*)(*(u8**)chunk + 0xC))(chunk);
                *(u32*)(collider + 8) |= 2u;
            }
            *(u32*)(*(u8**)(chunk + 4) + 0x20) |= 2u;
        }
        *(s32*)(chunk + 0x2B4) = 0;
    }
}
}

// 0x8008294C
extern "C" s32 fn_8008294C(u8* a3) {
    return *(s32*)(a3 + 0x29C);
}

extern "C" {
// 0x80082954
// Evaluates a cubic-style point at parameter t from the object's coefficient block (+0x280..+0x2B0)
// and the three-float table gBrainChunkGravity, writing the xyz result to out.
void BrainChunk_EvalArc(f32* out, u8* obj, f32 t) {
    f32 s = lbl_805FD808 * *(f32*)(obj + 0x2B0) * t * t;
    out[0] = gBrainChunkGravity[0] * s + *(f32*)(obj + 0x298) * t + *(f32*)(obj + 0x280);
    out[1] = gBrainChunkGravity[1] * s + *(f32*)(obj + 0x29C) * t + *(f32*)(obj + 0x284);
    out[2] = gBrainChunkGravity[2] * s + *(f32*)(obj + 0x2A0) * t + *(f32*)(obj + 0x288);
}
}

// 0x80082A04
extern "C" f32 fn_80082A04(u8* a3) {
    return *(f32*)(a3 + 0x390);
}

// 0x80082A0C
extern "C" u32 fn_80082A0C(u8* a3, s32 a4) {
    return *(s32*)(a3 + 0x264) == a4;
}

// 0x80082A20
extern "C" void fn_80082A20(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x80082A2C
extern "C" void fn_80082A2C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

// 0x80082A38
extern "C" void fn_80082A38(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x80082A44
extern "C" void fn_80082A44(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = f1;
}

// 0x80082A50
extern "C" void fn_80082A50(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = v3;
}

// 0x80082B88
extern "C" s32 fn_80082B88(u8* a3) {
    return *(s32*)(a3 + 0x2A0);
}

// 0x80082BE0
extern "C" void Vec4FromVec3ZeroW(u8* dst, u8* src) {
    f32 v0 = *(f32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 w = lbl_805FD800;
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(f32*)(dst + 0xC) = w;
}

extern "C" {
// 0x80082C04
// Sets the vector v (+ a 0 w) on every child at +0x14.. (count at +0xC): if v is within epsilon of
// zero the children get the fixed pair (0,0,1)/(0,0,1), otherwise v itself.
void ParticleEffect_InitDirection(u8* self, f32* v) {
    f32 vec[4];
    f32 zero = lbl_805FD800;
    f32 x = v[0], y = v[1], z = v[2];
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
    vec[3] = zero;
    s32 small = 0;
    if (x <= lbl_805FD838 && x >= lbl_805FD83C && y <= lbl_805FD838 && y >= lbl_805FD83C &&
        z <= lbl_805FD838 && z >= lbl_805FD83C && zero <= lbl_805FD838 && zero >= lbl_805FD83C) {
        small = 1;
    }
    if (small != 0) {
        f32 one = 1.0f;
        u8* p = self;
        for (s32 i = 0; i < *(s32*)(self + 0xC); i++) {
            if (*(u8**)(p + 0x14) != NULL) {
                f32 axis[7];
                axis[0] = zero;
                axis[1] = zero;
                axis[2] = one;
                axis[3] = zero;
                axis[5] = zero;
                axis[4] = zero;
                axis[6] = one;
                ParticleEmitter_InitDirection(*(u8**)(p + 0x14), axis);
            }
            p += 4;
        }
    } else {
        u8* p = self;
        for (s32 i = 0; i < *(s32*)(self + 0xC); i++) {
            u8* child = *(u8**)(p + 0x14);
            if (child != NULL) ParticleEmitter_InitDirection(child, vec);
            p += 4;
        }
    }
}

// 0x80082D88
// Same as ParticleEffect_InitDirection but applies the vector with ParticleEmitter_SetDirection.
void ParticleEffect_SetDirection(u8* self, f32* v) {
    f32 vec[4];
    f32 zero = lbl_805FD800;
    f32 x = v[0], y = v[1], z = v[2];
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
    vec[3] = zero;
    s32 small = 0;
    if (x <= lbl_805FD838 && x >= lbl_805FD83C && y <= lbl_805FD838 && y >= lbl_805FD83C &&
        z <= lbl_805FD838 && z >= lbl_805FD83C && zero <= lbl_805FD838 && zero >= lbl_805FD83C) {
        small = 1;
    }
    if (small != 0) {
        f32 one = 1.0f;
        u8* p = self;
        for (s32 i = 0; i < *(s32*)(self + 0xC); i++) {
            if (*(u8**)(p + 0x14) != NULL) {
                f32 axis[7];
                axis[0] = zero;
                axis[1] = zero;
                axis[2] = one;
                axis[3] = zero;
                axis[5] = zero;
                axis[4] = zero;
                axis[6] = one;
                ParticleEmitter_SetDirection(*(u8**)(p + 0x14), axis);
            }
            p += 4;
        }
    } else {
        u8* p = self;
        for (s32 i = 0; i < *(s32*)(self + 0xC); i++) {
            u8* child = *(u8**)(p + 0x14);
            if (child != NULL) ParticleEmitter_SetDirection(child, vec);
            p += 4;
        }
    }
}
}

// 0x80082F0C
extern "C" void fn_80082F0C(u8* a3, f32 f1) {
    f32 t0 = lbl_805FD800;
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = t0;
    *(f32*)(a3 + 0x8) = t0;
}

// 0x80082F20
extern "C" void View_80082F20(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x80082F3C
extern "C" u8* fn_80082F3C(u8* a3) {
    return a3 + 0x1BC;
}

// 0x80082F44
extern "C" void fn_80082F44(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    f32 v3 = *(f32*)(src + 0xC);
    *(f32*)(dst + 0x30) = v0;
    *(f32*)(dst + 0x34) = v1;
    *(f32*)(dst + 0x38) = v2;
    *(f32*)(dst + 0x3C) = v3;
}

extern "C" {
// 0x80082F9C
// Collision of the chunk against other's bucket entry: inside the inner radius (+0x3C) it latches
// the contact (+0x2B4/+0x2B8 = 1); inside inner+outer radius it latches mode 3, records which side
// the hit came from (+0x2BC) and reflects the velocity (+0x298..) about the contact normal.
s32 BrainChunk_CollideWithHead(u8* self, u8* other) {
    u8* r5 = *(u8**)(other + 0x8C);
    u8* first = NULL;
    if (*(s32*)(r5 + 0x10) != 0) first = *(u8**)(*(u8**)(r5 + 0xC));
    u8* a = PhysicsBody_FindShapeByKey(first, kHashBucket);
    u8* b = (u8*)PhysicsBodyGetBase(*(u8**)(self + 0x8C));
    f32 dx = *(f32*)(a + 0x14) - *(f32*)(b + 0x14);
    f32 dy = *(f32*)(a + 0x18) - *(f32*)(b + 0x18);
    f32 dz = *(f32*)(a + 0x1C) - *(f32*)(b + 0x1C);
    f32 dist = lbl_805FD800;
    f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (!(d2 <= dist)) dist = sqrtf(d2);
    f32 inner = *(f32*)(a + 0x3C);
    if (dist < inner) {
        *(u8**)(self + 0x2B4) = other;
        *(s32*)(self + 0x2B8) = 1;
        u8* owner = *(u8**)(self + 0x2C0);
        *(u8**)(*(u8**)(owner + 0x29C) + 0x280) = self;
        *(f32*)(self + 0x274) = lbl_805FD800;
        return 1;
    }
    if (dist < inner + *(f32*)(b + 0x3C)) {
        *(u8**)(self + 0x2B4) = other;
        *(s32*)(self + 0x2B8) = 3;
        u8* owner = *(u8**)(self + 0x2C0);
        *(u8**)(*(u8**)(owner + 0x29C) + 0x280) = self;
        *(u8*)(self + 0x2BC) = *(f32*)(a + 0x14) < *(f32*)(b + 0x14);
        *(f32*)(self + 0x274) = lbl_805FD800;
        Vec3 n = Vec3Normalized(Vec3{ dx, dy, dz });
        f32 t = *(f32*)(self + 0x2B0) * *(f32*)(self + 0x274);
        f32 gx = gBrainChunkGravity[0] * t;
        f32 gy = gBrainChunkGravity[1] * t;
        f32 gz = gBrainChunkGravity[2] * t;
        f32 px = *(f32*)(self + 0x298) + gx;
        f32 py = *(f32*)(self + 0x29C) + gy;
        f32 pz = *(f32*)(self + 0x2A0) + gz;
        f32 dot = (n.z * pz) + ((n.x * px) + (n.y * py));
        f32 qx = (-n.x * dot) * 2.0f;
        f32 qy = (-n.y * dot) * 2.0f;
        f32 qz = (-n.z * dot) * 2.0f;
        *(f32*)(self + 0x298) = px + qx;
        *(f32*)(self + 0x29C) = py + qy;
        *(f32*)(self + 0x2A0) = pz + qz;
        u8* node = *(u8**)(self + 0x4);
        *(f32*)(self + 0x280) = *(f32*)(node + 0x0);
        *(f32*)(self + 0x284) = *(f32*)(node + 0x4);
        *(f32*)(self + 0x288) = *(f32*)(node + 0x8);
        return 1;
    }
    return 0;
}

// 0x80083314
// Contact test against other (if its +0x270 flag is set): if the distance between the two bucket
// entries is below the sum of their radii (+0x3C), latches the contact on both objects.
s32 BrainChunk_CollideWithChunk(u8* self, u8* other) {
    if (*(u8*)(other + 0x270) == 0) return 0;
    u8* a = (u8*)PhysicsBodyGetBase(*(u8**)(self + 0x8C));
    u8* b = (u8*)PhysicsBodyGetBase(*(u8**)(other + 0x8C));
    f32 dx = *(f32*)(b + 0x14) - *(f32*)(a + 0x14);
    f32 dy = *(f32*)(b + 0x18) - *(f32*)(a + 0x18);
    f32 dz = *(f32*)(b + 0x1C) - *(f32*)(a + 0x1C);
    f32 dist = lbl_805FD800;
    f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    if (!(d2 <= dist)) dist = sqrtf(d2);
    if (dist < *(f32*)(b + 0x3C) + *(f32*)(a + 0x3C)) {
        *(u8**)(self + 0x2B4) = other;
        *(s32*)(self + 0x2B8) = 1;
        *(u8**)(other + 0x280) = self;
        *(f32*)(self + 0x274) = lbl_805FD800;
        return 1;
    }
    return 0;
}

// 0x80083478
// Load state update: follows the anim on the owner at +0x2C0 (position from the owner's anim, a
// small offset while the anim is still before the timer at +0x274, which resets otherwise) and copies
// the owner's orientation into the chunk's scene object.
void BrainChunkUpdateLoad(u32 /*0x56*/ a0) {
    u8* chunk = (u8*)(uintptr_t)a0;
    u8* owner = *(u8**)(chunk + 0x2C0);
    u8* animObj = *(u8**)(owner + 0x1F4);
    u8* anim = (*(u8* (**)(u8*, u8*))(*(u8**)animObj + 0x10))(animObj, owner);
    f32 time = AnimGetTime(anim);
    fn_8018BE30(anim, 0.0f);
    f32 pos[3];
    BrainHand_GetHoldPos(pos, *(u8**)(*(u8**)(chunk + 0x2C0) + 0x1F4));
    if (*(f32*)(chunk + 0x274) < time) {
        pos[2] += 5.0f * (1.0f - fn_8018BE30(anim, 0.0f));
    } else {
        *(f32*)(chunk + 0x274) = 0.0f;
    }
    u8* def = *(u8**)(chunk + 4);
    *(f32*)(def + 0x0) = pos[0];
    *(f32*)(def + 0x4) = pos[1];
    *(f32*)(def + 0x8) = pos[2];
    MarkTransformDirty(*(u8**)(chunk + 4));
    u8* rot = *(u8**)(*(u8**)(*(u8**)(chunk + 0x2C0) + 0x1F4) + 4);
    def = *(u8**)(chunk + 4);
    *(f32*)(def + 0xC) = *(f32*)(rot + 0xC);
    *(f32*)(def + 0x10) = *(f32*)(rot + 0x10);
    *(f32*)(def + 0x14) = *(f32*)(rot + 0x14);
    *(f32*)(def + 0x18) = *(f32*)(rot + 0x18);
    MarkTransformDirty(*(u8**)(chunk + 4));
}
}

// 0x80083660
u32 BrainChunkGetChunkType(u32 a3) {
    return (u32)*(s32*)(Obj(a3) + 0x264);
}

// 0x80083770
extern "C" void BrainTarget_Init(u8* a3, s32 a4) {
    s32 flags = *(s32*)(a3 + 0x15C);
    f32 v = lbl_805FD848;
    *(s32*)(a3 + 0x264) = a4;
    *(s32*)(a3 + 0x15C) = flags | 0x400000;
    *(f32*)(a3 + 0x268) = v;
}

// 0x8008378C
extern "C" void BrainTarget_Reset(u8* a3) {
    f32 t0 = lbl_805FD848;
    *(f32*)(a3 + 0x268) = t0;
}

extern "C" {
// 0x80083798
// Tail-calls virtual +0xC4 (pick a wait time) on the brain target.
void BrainTargetGenerateWaitTime(u32 /*0x57*/ a0) {
    u8* self = (u8*)(uintptr_t)a0;
    (*(void (**)(u8*))(*(u8**)self + 0xC4))(self);
}

// 0x800837FC
// Tail-calls virtual +0xC8 (pick a destination) on the brain target.
void BrainTargetGenerateDestination(u32 /*0x57*/ a0) {
    u8* self = (u8*)(uintptr_t)a0;
    (*(void (**)(u8*))(*(u8**)self + 0xC8))(self);
}

// 0x80083930
// Classifies the distance (in the XZ plane) from the reference object (BrainTossFindTurntableLocator) to the
// point arg1, scaled by the range at +0xB4 of the +0x264 object: 0 if within 0.05 of
// lbl_803464E4[0], 2 if within 0.05 of lbl_803464E4[2], else 1.
s32 BrainTarget_ClassifyRing(u8* arg0, f32* arg1) {
    u8* ref = BrainTossFindTurntableLocator();
    f32 dx = arg1[0] - *(f32*)(ref + 0x8);
    f32 dz = arg1[1] - *(f32*)(ref + 0xC);
    f32 sq = 0.0f * 0.0f + (dx * dx + dz * dz);
    f32 len = 0.0f;
    if (!(sq <= 0.0f)) len = (f32)sqrt((f64)sq);   // original: frsqrte with two Newton steps
    f32 r = len / *(f32*)(*(u8**)(arg0 + 0x264) + 0xB4);
    if (fabsf(lbl_803464E4[0] - r) < 0.05) return 0;
    if (fabsf(lbl_803464E4[2] - r) < 0.05) return 2;
    return 1;
}

// 0x80083A4C
void fn_80083A4C(void) {
    *(f32*)(lbl_803C69A8 + 0x0) = lbl_805FD848;
    *(f32*)(lbl_803C69A8 + 0x4) = lbl_805FD870;
    *(f32*)(lbl_803C69A8 + 0x8) = lbl_805FD848;
}

// 0x80083BD4
// Per-frame update: clears the byte at +0x284, copies the float at +0x288 into the child returned by virtual slot +0x10,
// then divides the float at +0x24 of the record found via PhysicsBody_FindShapeByKey by the table entry picked by Experiment_GetGrade.
void BrainHead_Reset(u8* arg0) {
    BrainTarget_Reset(arg0);
    *(u8*)(arg0 + 0x284) = 0;

    u8* child = (*(GetChildFn*)(*(u8**)arg0 + 0x10))(arg0);
    if (child != NULL) {
        *(f32*)(child + 0xB0) = *(f32*)(arg0 + 0x288);
    }

    u8* w = *(u8**)(arg0 + 0x8C);
    u8* base;
    if (*(s32*)(w + 0x10) == 0) {
        base = NULL;
    } else {
        base = *(u8**)(*(u8**)(w + 0xC));
    }

    u8* rec = PhysicsBody_FindShapeByKey(base, 0x17C7F120u);
    s32 idx = Experiment_GetGrade(rec);
    u8* body = *(u8**)(rec + 0x8);
    *(f32*)(body + 0x24) = *(f32*)(body + 0x24) / lbl_803464C8[idx];
}

// 0x80083D68
// Rolls the aim target for a throw: picks slot 0/1/2 from a random number, solves the angle
// (law of cosines, range from the +0x264 object) for the nearest and farthest edge of the slot,
// picks a random angle between them with a random sign, clamps it to the angle limits and stores
// the resulting aim vector at +0x274 and whether it hit the current slot at +0x28C.
void BrainHead_GenerateDestination(u8* arg0) {
    f32 aim[3];
    f32 r0 = lbl_80346600[Experiment_GetGrade(arg0)];
    f32 r1 = lbl_80346610[Experiment_GetGrade(NULL)];
    s32 cur = BrainTarget_ClassifyRing(arg0, *(f32**)(arg0 + 0x4));
    u8* pad = *(u8**)(arg0 + 0x264);
    f32 range = *(f32*)(pad + 0xB4);
    f32 r1sq = r1 * r1;
    f32 r0sq = r0 * r0;
    f32 d = lbl_803464E4[cur] * range;
    f32 dsq = d * d;
    f32 base = BrainToss_GetAngleTo(pad, *(u8**)(arg0 + 0x4));
    u32 rv = RandomU32();
    f32 roll = kU32ToUnit * (f32)rv;
    roll = roll - lbl_80346500[Experiment_GetGrade(NULL)];
    s32 slot = 0;
    if (roll > 0.0f) slot = 1;
    roll = roll - lbl_80346510[Experiment_GetGrade(NULL)];
    if (roll > 0.0f) slot = 2;
    f32 e = lbl_803464E4[slot] * *(f32*)(*(u8**)(arg0 + 0x264) + 0xB4);
    f32 esq = e * e;
    f32 den = (-2.0f * d) * e;
    f32 c0 = (r0sq - (dsq + esq)) / den;
    f32 cl;
    if (c0 < -1.0f) cl = -1.0f;
    else if (c0 > 1.0f) cl = 1.0f;
    else cl = c0;
    f32 c1 = (r1sq - (dsq + esq)) / den;
    f32 a0 = kHalfPi * (kTwoOverPi * (f32)fn_8033F1F4((f64)cl));
    if (c1 < -1.0f) cl = -1.0f;
    else if (c1 > 1.0f) cl = 1.0f;
    else cl = c1;
    f32 a1 = kHalfPi * (kTwoOverPi * (f32)fn_8033F1F4((f64)cl));
    f32 ang = a0 + (a1 - a0) * (kU32ToUnit * (f32)RandomU32());
    f32 sgn;
    if (RandomU32() & 1) sgn = -1.0f;
    else sgn = 1.0f;
    f32 delta = ang * sgn;
    u8* obj = *(u8**)(arg0 + 0x264);
    f32 res = base + delta;
    if (res > *(f32*)(obj + 0xB0) || res < -*(f32*)(obj + 0xAC)) {
        res = base + -delta;
    }
    f32 hi = *(f32*)(obj + 0xB0);
    f32 lo = -*(f32*)(obj + 0xAC);
    f32 clampedRes;
    if (lo < hi) {
        if (res < lo) clampedRes = lo;
        else if (res > hi) clampedRes = hi;
        else clampedRes = res;
    } else {
        if (res < hi) clampedRes = hi;
        else if (res > lo) clampedRes = lo;
        else clampedRes = res;
    }
    f32 scaled = clampedRes * 0.9f;
    if (slot == 0) scaled *= 0.8f;
    BrainToss_GetRingPoint((u8*)aim, obj, slot, scaled);
    *(f32*)(arg0 + 0x274) = aim[0];
    *(f32*)(arg0 + 0x278) = aim[1];
    *(f32*)(arg0 + 0x27C) = aim[2];
    *(u8*)(arg0 + 0x28C) = (u8)(cur == slot);
}

// 0x80084C18
// Blend value at +0x26C: a table lookup when the byte at +0x285 is set, otherwise the smaller of
// the table value and (lbl_80346640 - lbl_80346650 * int field) chosen by Experiment_GetGrade indices.
void BrainHead_GenerateWaitTime(u8* arg0) {
    f32 v;
    if (arg0[0x285] != 0) {
        v = ((f32*)lbl_803466B0)[Experiment_GetGrade(arg0)];
    } else {
        s32 i0 = Experiment_GetGrade(arg0);
        f32 f30 = lbl_80346640[i0];
        s32 i1 = Experiment_GetGrade((void*)(intptr_t)i0);
        f32 f31 = lbl_80346650[i1];
        s32 i2 = Experiment_GetGrade((void*)(intptr_t)i1);
        v = lbl_80346660[i2];
        f32 t = f30 - f31 * (f32)*(s32*)(*(u8**)(arg0 + 0x264) + 0x334);
        if (t <= v) {
            v = t;
        }
    }
    *(f32*)(arg0 + 0x26C) = v;
}

// 0x80084D18
// Sets the "freebie is next" flag byte; returns the object.
u32 /*0x06*/ BrainHeadSetFreebieIsNext(u32 /*0x58*/ a0, u32 /*0x06*/ a1) {
    *(u8*)((u8*)(uintptr_t)a0 + 0x285) = (a1 != 0);
    return a0;
}

// 0x80084DA8
// Plays one of three idle animations at random through virtual +0x88.
void BrainHeadPlayIdleAnim(u32 /*0x58*/ a0) {
    u8* self = (u8*)(uintptr_t)a0;
    u32 r = RandomU32() % 3;
    u32 anim;
    switch (r) {
    case 0: anim = 0xEAB158A1u; break;  // "idle"
    case 1: anim = 0x6681BC3Bu; break;
    case 2: anim = 0x11868CADu; break;
    default: return;
    }
    (*(void (**)(u8*, u32))(*(u8**)self + 0x88))(self, anim);
}

// 0x80084E74
void fn_80084E74(void) {
    *(f32*)(lbl_803C69B8 + 0x0) = lbl_805FD87C;
    *(f32*)(lbl_803C69B8 + 0x4) = lbl_805FD878;
    *(f32*)(lbl_803C69B8 + 0x8) = lbl_805FD87C;
}

// 0x80084F14
// Decreases the timer at +0xC by farg0; if the linked prop's state is not already 3, sets it to 3,
// applies the prop state from the table, flags bit 0x400000 and copies the value at +0x10.
void BrainPowerUpEffectState3_Update(u8* arg0, f32 farg0) {
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0xC) - farg0;
    u8* obj = *(u8**)(arg0 + 0x4);
    u8* temp_r31 = *(u8**)(*(u8**)(obj + 0x1F4) + 0x264);
    if ((temp_r31 != NULL) && (*(s32*)(temp_r31 + 0x264) != 3)) {
        *(s32*)(temp_r31 + 0x264) = 3;
        SetPropState(temp_r31, *(u32*)(gBrainChunkPropStates + 0xC), 0);
        *(s32*)(temp_r31 + 0x15C) = *(s32*)(temp_r31 + 0x15C) | 0x400000;
        *(s32*)(temp_r31 + 0x26C) = *(s32*)(arg0 + 0x10);
    }
}

// 0x80085078
// Prop-state update: when the stored value is negative, swap in the new value and mark the prop;
// otherwise push the target into the prop state when it changed.
void BTPU_DropMeat_Update(u8* arg0) {
    f32 v = *(f32*)(arg0 + 0x10);
    if (v < lbl_805FD8C8) {
        u8* r4 = *(u8**)(arg0 + 0x4);
        f32 old = *(f32*)(r4 + 0xBC);
        *(f32*)(arg0 + 0x10) = old;
        *(f32*)(r4 + 0xBC) = lbl_805FD8F0;
        return;
    }
    u8* r4b = *(u8**)(arg0 + 0x4);
    u8* prop = *(u8**)(*(u8**)(r4b + 0x1F4) + 0x264);
    if (prop != NULL && v != *(f32*)(r4b + 0xBC)) {
        if (*(s32*)(prop + 0x264) != 1) {
            *(s32*)(prop + 0x264) = 1;
            SetPropState(prop, *(u32*)(gBrainChunkPropStates + 4), 0);
            *(s32*)(prop + 0x15C) = *(s32*)(prop + 0x15C) | 0x400000;
        }
        *(f32*)(*(u8**)(arg0 + 0x4) + 0xBC) = *(f32*)(arg0 + 0x10);
        *(f32*)(arg0 + 0xC) = lbl_805FD8D0;
    }
}

// 0x8008517C
// Timed spawner: lazily takes the target (+0x18) from the owner's (+4) record (+0x1F4 -> +0x264);
// when that record has no pending target and the timer (+0x20) runs out, counts a spawn (+0x14),
// activates the spawned object (flag +0x268, +8 bits 2) with the target and sends event
// 0x49C2D2C1; re-arms the timer (+0x1C) while count < limit (+0x10), else sets +0xC to -1.
// The countdown at +0xC always advances by dt.
void BrainPowerUpEffectSpawner_Update(u8* p, f32 dt) {
    if (*(u8**)(p + 0x18) == NULL) {
        *(u8**)(p + 0x18) = *(u8**)(*(u8**)(*(u8**)(p + 0x4) + 0x1F4) + 0x264);
    }
    u8* target = *(u8**)(p + 0x18);
    if (target == NULL) return;
    u8* owner = *(u8**)(p + 0x4);
    if (*(u8**)(*(u8**)(owner + 0x1F4) + 0x264) == NULL) {
        f32 t = *(f32*)(p + 0x20) - dt;
        *(f32*)(p + 0x20) = t;
        if (t <= 0.0f) {
            *(s32*)(p + 0x14) = *(s32*)(p + 0x14) + 1;
            u8* o = BrainToss_ActivateFreeChunk(owner, *(s32*)(target + 0x264));
            if (*(u8*)(o + 0x268) != 1) {
                *(u8*)(o + 0x268) = 1;
                if ((*(GetFn*)(*(u8**)o + 0xC))(o) != NULL) {
                    u8* r = (*(GetFn*)(*(u8**)o + 0xC))(o);
                    *(u32*)(r + 0x8) |= 2;
                }
                u8* q = *(u8**)(o + 0x4);
                *(u32*)(q + 0x20) |= 2;
                *(s32*)(o + 0x2B4) = 0;
            }
            BrainChunk_CopyTossFrom(o, *(u8**)(p + 0x18));
            EventSend(gEventMgr, o, NULL, 0x49C2D2C1u, 0, 0, 1, 0);
            if (*(s32*)(p + 0x14) < *(s32*)(p + 0x10)) {
                *(f32*)(p + 0x20) = *(f32*)(p + 0x1C);
            } else {
                *(f32*)(p + 0xC) = -1.0f;
            }
        }
    }
    *(f32*)(p + 0xC) = *(f32*)(p + 0xC) - dt;
}
}

// 0x80085398
// Takes f1 off the value at +0xC and sets the flag at +0xC0 of the object at +0x4.
extern "C" void BTPU_RangeLock_Update(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = *(f32*)(a3 + 0xC) - f1;
    u8* sub = *(u8**)(a3 + 0x4);
    *(u8*)(sub + 0xC0) = 1;
}

// 0x80085414
extern "C" void BTPU_AimSpeed_Update(u8* a3, f32 f1) {
    *(f32*)(a3 + 0xC) = *(f32*)(a3 + 0xC) - f1;
}

extern "C" {
// 0x800854D4
void BTPU_Flicker_Update(u8* arg0, f32 farg0) {
    f32 t = *(f32*)(arg0 + 0xC) - farg0;
    u8* ctl = *(u8**)(*(u8**)(arg0 + 0x4) + 0x29C);
    *(f32*)(arg0 + 0xC) = t;
    if (t < lbl_805FD8C8) {
        if (CallSlot0C(ctl) != NULL) {
            u8* r = CallSlot0C(ctl);
            *(s32*)(r + 0x8) |= 2;
        }
        u8* sub = *(u8**)(ctl + 0x4);
        *(s32*)(sub + 0x20) |= 2;
        return;
    }
    f32 t2 = *(f32*)(arg0 + 0x10) - farg0;
    *(f32*)(arg0 + 0x10) = t2;
    if (t2 < lbl_805FD8C8) {
        // Experiment_GetGrade ignores its argument; chained calls pass NULL.
        s32 i = Experiment_GetGrade(arg0);
        s32 j = Experiment_GetGrade(NULL);
        f32 f30 = lbl_80346730[i];
        f32 f31 = lbl_80346740[j];
        f32 f1 = -f31;
        f32 rnd = 2.3283064e-10f * (f32)RandomU32();
        *(f32*)(arg0 + 0x10) = f30 + (f1 + ((f31 - f1) * rnd));
        u8* sub = *(u8**)(ctl + 0x4);
        if (*(s32*)(sub + 0x20) & 2) {
            if (CallSlot0C(ctl) != NULL) {
                u8* r = CallSlot0C(ctl);
                *(s32*)(r + 0x8) &= ~2;
            }
            sub = *(u8**)(ctl + 0x4);
            *(s32*)(sub + 0x20) &= ~2;
        } else {
            if (CallSlot0C(ctl) != NULL) {
                u8* r = CallSlot0C(ctl);
                *(s32*)(r + 0x8) |= 2;
            }
            sub = *(u8**)(ctl + 0x4);
            *(s32*)(sub + 0x20) |= 2;
        }
    }
}

// 0x800857A8
// Hand-off: remembers the current slot (+0x14) and, when the held prop (+0x10) has been dropped
// (no object at +0x264 of the experiment), activates two fresh props at its position and sends
// them off in opposite directions (+/- pi/8), then resets the timer at +0xC.
void BrainPowerUpEffectSplit_Update(u8* arg0) {
    f32 pos[3];
    u8* exp = *(u8**)(*(u8**)(arg0 + 0x4) + 0x1F4);
    s32 state = *(s32*)(exp + 0x268);
    u8* held = *(u8**)(exp + 0x264);
    if (state > 0) *(s32*)(arg0 + 0x14) = state;
    u8* prev = *(u8**)(arg0 + 0x10);
    if (prev != NULL && held == NULL) {
        pos[0] = *(f32*)(prev + 0x280);
        pos[1] = *(f32*)(prev + 0x284);
        pos[2] = *(f32*)(prev + 0x288);
        u8* o = BrainToss_ActivateFreeChunk(*(u8**)(arg0 + 0x4), *(s32*)(prev + 0x264));
        PlaceProp(o, pos[0], pos[1], pos[2]);
        ActivateProp(o);
        BrainToss_ThrowChunk(*(u8**)(arg0 + 0x4), o, *(s32*)(arg0 + 0x14), 0.3926991f);
        EventSend(gEventMgr, o, NULL, 0x49C2D2C1u, 0, 0, 1, 0);
        o = BrainToss_ActivateFreeChunk(*(u8**)(arg0 + 0x4), *(s32*)(*(u8**)(arg0 + 0x10) + 0x264));
        PlaceProp(o, pos[0], pos[1], pos[2]);
        ActivateProp(o);
        BrainToss_ThrowChunk(*(u8**)(arg0 + 0x4), o, *(s32*)(arg0 + 0x14), -0.3926991f);
        EventSend(gEventMgr, o, NULL, 0x49C2D2C1u, 0, 0, 1, 0);
        *(f32*)(arg0 + 0xC) = -1.0f;
    }
    *(u8**)(arg0 + 0x10) = held;
}

// 0x80085C34
void fn_80085C34(u8* arg0, s32 arg1) {
    s32 t = *(s32*)(arg0 + 0x288) - arg1;
    *(s32*)(arg0 + 0x288) = t;
    if (t > 0) {
        return;
    }
    if (*(u8*)(arg0 + 0x270) == 0) {
        *(f32*)(arg0 + 0x268) = *(f32*)(arg0 + 0x26C);
    }
    *(s32*)(arg0 + 0x288) = *(s32*)(lbl_80346700 + Experiment_GetGrade(arg0) * 4);
}

// 0x80085C98
// Chooses the object's range value at +0x26C: a table value picked by three Experiment_GetGrade passes
// when the flag at +0x270 is set, otherwise the default constant.
void BrainPowerUp_GenerateWaitTime(u8* arg0) {
    s32 idx = Experiment_GetGrade(arg0);
    // Each pass feeds the previous result back in as the pointer argument.
    idx = Experiment_GetGrade((void*)(uintptr_t)idx);
    idx = Experiment_GetGrade((void*)(uintptr_t)idx);
    f32 temp_f0 = lbl_803466E0[idx];
    if (*(u8*)(arg0 + 0x270) != 0) {
        *(f32*)(arg0 + 0x26C) = temp_f0;
        return;
    }
    *(f32*)(arg0 + 0x26C) = lbl_805FD8CC;
}

// 0x800861A0
// Script callback BrainPowerUpEnact: builds the effect node for the power-up type at +0x284 (type 10
// picks 1 or 2 at random; 0..9 each have their own node class and parameters from the difficulty
// tables), hands it to the owner (+0x264) through BrainToss_SetActivePowerUp, and advances the type to the next of 3.
void BrainPowerUpEnact(u32 /*0x59*/ a0) {
    u8* self = (u8*)(uintptr_t)a0;
    s32 type = *(s32*)(self + 0x284);
    u8* owner = *(u8**)(self + 0x264);
    if (type == 10) type = (s32)(RandomU32() & 1) + 1;
    u8* node = NULL;
    if ((u32)type <= 9) {
        switch (type) {
        case 0:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(s32*)(node + 8) = -1;
                *(u8**)node = gBTPUDropMeatVtable;
                *(f32*)(node + 0x10) = -1.0f;
                *(s32*)(node + 8) = 0;
                *(f32*)(node + 0xC) = 100000.0f;
            }
            break;
        case 1:
            node = (u8*)MemAllocCounted(0x10);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(f32*)(node + 0xC) = 0.0f;
                *(u8**)(node + 4) = owner;
                *(u8**)node = gBTPUHeatSeekerVtable;
                *(s32*)(node + 8) = 1;
                *(f32*)(node + 0xC) = lbl_80346720[Experiment_GetGrade(NULL)];
            }
            break;
        case 2:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(f32*)(node + 0xC) = 0.0f;
                *(u8**)(node + 4) = owner;
                *(u8**)node = gBTPUPointMultiplierVtable;
                *(s32*)(node + 0x10) = 2;
                *(s32*)(node + 8) = 2;
                *(f32*)(node + 0xC) = lbl_80346710[Experiment_GetGrade(NULL)];
            }
            break;
        case 3:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(u8**)node = gBTPURechargeVtable;
                *(s32*)(node + 0x10) = 2;
                *(s32*)(node + 8) = 3;
                *(f32*)(node + 0xC) = 100000.0f;
            }
            break;
        case 4:
            node = (u8*)MemAllocCounted(0x24);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(s32*)(node + 8) = -1;
                *(u8**)node = gBTPUMultishotVtable;
                *(s32*)(node + 0x10) = 3;
                *(s32*)(node + 0x14) = 0;
                *(s32*)(node + 0x18) = 0;
                *(f32*)(node + 0x1C) = 0.1f;
                *(s32*)(node + 8) = 4;
                *(f32*)(node + 0xC) = 100000.0f;
                *(f32*)(node + 0x20) = 0.1f;
            }
            break;
        case 5:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(u8**)node = gBTPURangeLockVtable;
                *(u8*)(node + 0x10) = 0;
                *(s32*)(node + 8) = 5;
                *(f32*)(node + 0xC) = 3.0f;
                *(u8*)(node + 0x10) = *(u8*)(owner + 0xC0);
            }
            break;
        case 6:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(s32*)(node + 8) = -1;
                *(u8**)node = gBTPUAimSpeedVtable;
                *(f32*)(node + 0x10) = 1.5f;
                *(s32*)(node + 8) = 6;
                *(f32*)(node + 0xC) = 3.0f;
                *(f32*)(owner + 0xC4) = 1.5f * *(f32*)(owner + 0xC4);
            }
            break;
        case 7:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(s32*)(node + 8) = -1;
                *(u8**)node = gBTPUFreezeVtable;
                *(f32*)(node + 0x10) = 3.0f;
                *(s32*)(node + 8) = 7;
                *(f32*)(node + 0xC) = 100000.0f;
            }
            break;
        case 8:
            node = (u8*)MemAllocCounted(0x14);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)(node + 4) = owner;
                *(u8**)node = gBTPUFlickerVtable;
                *(f32*)(node + 0x10) = 0.0f;
                *(s32*)(node + 8) = 8;
                *(f32*)(node + 0xC) = 15.0f;
                f32 lo = lbl_80346730[Experiment_GetGrade(NULL)];
                f32 hi = lbl_80346740[Experiment_GetGrade(NULL)];
                *(f32*)(node + 0x10) = lo + ((-hi) + ((hi - (-hi)) * (2.3283064e-10f * (f32)RandomU32())));
            }
            break;
        case 9:
            node = (u8*)MemAllocCounted(0x18);
            if (node != NULL) {
                *(u8**)node = lbl_8035B698;
                *(u8**)node = gBTPUSpreadShotVtable;
                *(s32*)(node + 8) = 1;
                *(f32*)(node + 0xC) = 100000.0f;
                *(u8**)(node + 4) = owner;
                *(s32*)(node + 0x10) = 0;
                *(s32*)(node + 0x10) = *(s32*)(*(u8**)(owner + 0x1F4) + 0x264);
                *(s32*)(node + 0x14) = *(s32*)(*(u8**)(owner + 0x1F4) + 0x268);
            }
            break;
        }
    }
    BrainToss_SetActivePowerUp(*(u8**)(self + 0x264), node);
    *(s32*)(self + 0x284) = (*(s32*)(self + 0x284) + 1) % 3;
}

// 0x80086650
// Returns 1 when the power-up's distance (in the xy plane) to the head's "legs" node is below the sum of
// the two radii (+0x3C of each).
u32 /*0x06*/ BrainPowerUpIsTouchingHead(u32 /*0x59*/ a0) {
    u8* self = (u8*)(uintptr_t)a0;
    u8* mine = (u8*)PhysicsBodyGetBase(*(u8**)(self + 0x8C));
    u8* head = *(u8**)(self + 0x264);
    u8* list = *(u8**)(*(u8**)(head + 0x29C) + 0x8C);
    u8* first = (*(s32*)(list + 0x10) == 0) ? NULL : **(u8***)(list + 0xC);
    u8* legs = PhysicsBody_FindShapeByKey(first, 0xCB8DAE3Eu);  // "legs"
    f32 dx = *(f32*)(legs + 0x14) - *(f32*)(mine + 0x14);
    f32 dy = *(f32*)(legs + 0x18) - *(f32*)(mine + 0x18);
    f32 dz = 0.0f;
    f32 dist = SqrtGuard(dz * dz + (dx * dx + dy * dy));
    return dist < *(f32*)(mine + 0x3C) + *(f32*)(legs + 0x3C);
}

// 0x80086760
void fn_80086760(void) {
    *(f32*)(lbl_803C69C8 + 0x0) = lbl_805FD8C8;
    *(f32*)(lbl_803C69C8 + 0x4) = lbl_805FD8F0;
    *(f32*)(lbl_803C69C8 + 0x8) = lbl_805FD8C8;
}

// 0x80086780
void* BrainHand_Construct(void* obj, s32 a, void* params, s32 b) {
    u8* p = (u8*)obj;
    Entity_Prop_Construct(p, a, params, b);
    *(void**)p = gEntityBrainTossHandVtable;
    *(s32*)(p + 0x264) = 0;
    *(s32*)(p + 0x268) = -1;
    return obj;
}

// 0x800867CC
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* BrainHand_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}
}

// 0x8008682C
s32 BrainHandGetTossStrength(u32 a3) {
    return *(s32*)(Obj(a3) + 0x268);
}

// 0x80086844
u32 BrainHandGetHeldChunk(u32 a3) {
    return (u32)*(s32*)(Obj(a3) + 0x264);
}

extern "C" {
// 0x8008684C
// Looks up the record with key 0x1DC9D499 in the table of arg1's vtable slot 0x10 result,
// takes its vector (+0x24..+0x2C) and transforms it by arg1's 3x4 matrix (fn_801B50FC),
// storing the result in arg0.
void BrainHand_GetHoldPos(f32* arg0, u8* arg1) {
    typedef u8** (*VGet)(u8*);
    u8* tbl = *(*(VGet*)(*(u8**)arg1 + 0x10))(arg1);
    s32 count = *(s32*)(tbl + 0x8);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(*(u8**)(tbl + 0xC) + i * 8) == 0x1DC9D499u) {
            idx = i;
            break;
        }
    }
    u8* e = *(u8**)(tbl + 0x4) + idx * 0x30;
    arg0[0] = *(f32*)(e + 0x24);
    arg0[1] = *(f32*)(e + 0x28);
    arg0[2] = *(f32*)(e + 0x2C);
    f32* m = (f32*)fn_801B50FC(arg1);
    f32 x = arg0[0], y = arg0[1], z = arg0[2];
    f32 ox = m[0x24 / 4] + ((m[0x18 / 4] * z) + ((m[0x0 / 4] * x) + (m[0xC / 4] * y)));
    f32 oy = m[0x28 / 4] + ((m[0x1C / 4] * z) + ((m[0x4 / 4] * x) + (m[0x10 / 4] * y)));
    f32 oz = m[0x2C / 4] + ((m[0x20 / 4] * z) + ((m[0x8 / 4] * x) + (m[0x14 / 4] * y)));
    arg0[0] = ox;
    arg0[1] = oy;
    arg0[2] = oz;
}

// 0x800EF9E4
// Opens the instruction screen: title/body text ids a0/a1, page-style element chosen by a2
// (0 and unknown -> 0xBA036DE3, 1 -> 0x0C9524AC, 2 -> 0xFD805850); a3 != 0 sends event 0x4F9213C1
// to every live character that qualifies.
void ShowInstructionScreen(u32 a0, u32 a1, BOOL a2, u32 a3) {
    if (gConversationStarted == 0) ScreenSetsActivate(gScreenSets, 0x7A1060A7u);
    UIScreen_Push(0x0C4FC83Bu);
    UIText_SetString_TextID(0xA0139595u, a0);
    UIText_SetString_TextID(0x0281E9F9u, a1);
    UIText_SetString(0x121100C6u, (BOOL)(intptr_t)gStrPageOneOfOne);  // "1 / 1"
    switch (a2) {
    case 0: UIElement_SetVisibleFlag(0xBA036DE3u, 1); break;
    case 1: UIElement_SetVisibleFlag(0x0C9524ACu, 1); break;
    case 2: UIElement_SetVisibleFlag(0xFD805850u, 1); break;
    default: UIElement_SetVisibleFlag(0xBA036DE3u, 1); break;
    }
    if (a3 != 0) {
        u8** tbl = (u8**)(gGame + 0x140);
        for (s32 i = 0; i < 0x20; i++) {
            u8* c = tbl[i];
            if (c != NULL && (*(s32 (**)(void*))(*(u8**)c + 0x4C))(c) == 0) {
                c = tbl[i];
                if ((*(s32*)(*(u8**)(c + 0x4) + 0x1C) & 0x10) && *(u8*)(c + 0x895) == 0)
                    EventSend(gEventMgr, c, NULL, 0x4F9213C1u, 0, 0, 0, 0);
            }
        }
    }
}

// 0x800EFB88
// Hides the instruction screen: flushes the screen sets unless gConversationStarted is set, hides three
// UI elements, pops the screen, and unpauses the exploration characters when a0 is nonzero.
void HideInstructionScreen(u32 a0) {
    if (gConversationStarted == 0) {
        ScreenSetsFlush(gScreenSets);
    }
    UIElement_SetVisibleFlag(0xBA036DE3u, 0u);
    UIElement_SetVisibleFlag(0x0C9524ACu, 0u);
    UIElement_SetVisibleFlag(0xFD805850u, 0u);
    UIScreen_PopScreen(0x0C4FC83Bu);
    if (a0 != 0) {
        UnPauseAllExplorationCharacters();
    }
}

// 0x800EFC0C
// Script callback: when the current challenge object has flag 0x2000 and the minigame state is not
// 8, disables its path node's session for 65 seconds. Always finishes with ChallengeEnd.
void DeinitChallenge(void) {
    u8* obj = *(u8**)(gGame + 0xD614);
    if (obj != NULL && (*(s32*)(*(u8**)(obj + 0x4) + 0x1C) & 0x2000)) {
        // The challenge object comes back in r3 and goes straight into the state getter.
        if (fn_800217A8(fn_80021750()) != 8) {
            u8* path = *(u8**)(obj + 0xA00);
            if (path != NULL) {
                SessionDisableFor(gGame + 0x5C8, PathGetNodeId((PathFollower*)path), 65.0f);
            }
        }
    }
    ChallengeEnd();
}

// 0x800EFDBC
// Asks the current minigame whether it can exit; without a minigame the answer is yes.
s32 InstructionsCanExit(void) {
    u8* obj;

    if (InstructionsGetCurrent() != 0) {
        obj = (u8*)(intptr_t)InstructionsGetCurrent();
        return Instructions_CanExit(obj);
    }
    return 1;
}

// 0x800EFDF4
// Tells the current minigame it has been exited.
void InstructionsExitted(void) {
    u8* obj;

    if (InstructionsGetCurrent() != 0) {
        obj = (u8*)(intptr_t)InstructionsGetCurrent();
        Instructions_MarkExited(obj);
    }
}

// 0x800F9100
// Selects the challenge projector kind (stored at +0x1AC) from a name hash; 9 if unknown.
void SetupChallengeProjector(void* a0, u32 a1, u32 a2) {
    u8* p = (u8*)a0;
    if (p != NULL && (*(s32*)(*(u8**)(p + 0x4) + 0x1C) & 0x10000)) {
        fn_8006D248(p, (s32)a2);
        switch (a1) {
        case 0xA41D84B9u: *(s32*)(p + 0x1AC) = 0; break;
        case 0xC4CE4FC3u: *(s32*)(p + 0x1AC) = 1; break;
        case 0x711A757Du: *(s32*)(p + 0x1AC) = 2; break;
        case 0x0144CE0Du: *(s32*)(p + 0x1AC) = 3; break;
        case 0x1EF3AA63u: *(s32*)(p + 0x1AC) = 4; break;
        case 0x01C00E16u: *(s32*)(p + 0x1AC) = 5; break;
        case 0x4B9FE6EBu: *(s32*)(p + 0x1AC) = 6; break;
        case 0xBAC3287Fu: *(s32*)(p + 0x1AC) = 7; break;
        case 0x5D664B82u: *(s32*)(p + 0x1AC) = 8; break;
        default:          *(s32*)(p + 0x1AC) = 9; break;
        }
    }
}

// 0x800F927C
// Sets up the challenge projector on the character with id 0x1A01DC01 for the NIS.
void SetChallengeProjectorsForNIS(void) {
    SetupChallengeProjector(CharacterFind(0x1A01DC01), 0U, 0U);
}
}

extern f32 lbl_805FD770;

extern "C" {
void StopExperimentSound(void* obj, u32 id);                // (see src/leaf/auto_03_80099AD8_text.cpp)
}

typedef void (*VoidSelfFn)(u8* self);

typedef void (*VoidSelfIntFn)(u8* self, s32 a);

extern "C" {
void BrainToss_Init(u8* self);

void BrainTossResetEntityPose(u8* self);

void Sound_ClearReverb(void* handle, s32 a);
}

extern u8 gBrainTossExperimentVtable[];

extern "C" {
void ExperimentBase_Delete(u8* p, s32 a);

s32 PtrListContains(u8* mgr, u8* key);

u8* ThrowRecognizer_Delete(u8* p, s32 del);

void  AimMinigame_Update(u8* g);                                 // 0x8007FE30

void  FloatStoreClamped(u8* p, f32 v);                                 // 0x80070FAC

void  ExperimentHudSetCountdown(u8* p, s32 a, s32 b);                          // 0x800712BC

void  BrainToss_UpdateGasSpouts(u8* obj, f32 dt);                              // 0x80081404

void  fn_8008236C(u8* p, f32 dt);                                // 0x8008236C

void  fn_801B6F34(u8* p);                                        // 0x801B6F34

void  BrainToss_UpdateChunkSpawner(u8* arg0, f32 dt);                             // 0x80081674

void  BrainToss_UpdateTurntable(u8* arg0, f32 dt);                             // 0x8007EB58

extern f32  lbl_80346580[];       // 0x80346580

extern f32  lbl_80346590[];       // 0x80346590

extern f32  lbl_803465A0[];       // 0x803465A0

extern s32  lbl_803465C0[];       // 0x803465C0

extern s32  lbl_803465E0[];       // 0x803465E0

extern f32  lbl_803465F0[];       // 0x803465F0
}

typedef void (*TickFn)(u8*, f32);

typedef void (*DeleteFn)(u8*, s32);

typedef f32  (*ScoreFn)(u8*);

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" void app_PlayMusic(u32, f32);

extern f32 lbl_805FD788;

extern u8 lbl_805FD790[];

extern s32 gZoneResourceSize;

extern "C" void UIEngine_LoadUIScreenSet(s32, u32);

extern "C" void fn_800223EC(void);

extern "C" void UIElement_PlayUIAnimAtRate(u32, u32, f32);

extern f32 lbl_805FCCCC;

extern "C" void StartRumble(s32, u32);

extern "C" {
void BrainToss_BroadcastEvent(u8* arg0, u32 arg1);  // 0x8007E354
}

// Calls virtual slot +0x14(obj, 1) under a scoped lock.
static void LockedVCall14(u8* obj) {
    ScopedLock l;
    ScopedLockCtor(&l);
    (*(void (**)(u8*, s32))(*(u8**)obj + 0x14))(obj, 1);
    ScopedLockDtor(&l, -1);
}

extern "C" {
// Handle of the voice SFX; created on first use (shared by BrainToss_ResetGame).
static void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}
}

// 0x80021DAC
extern "C" s32 ChallengeTakeCountdownFlag(void) {
    if (gChallengeCountdownFlag == 0) return 0;
    gChallengeCountdownFlag = 0;
    return 1;
}

// 0x80022D10
extern "C" void ChallengeLoadUI(void) { UIEngine_LoadUIScreenSet(2, lbl_805FAF9C); }

// 0x80022D1C
extern "C" void ChallengePlayMusic(void) {
    if (gChallengeMusicHash == 0) return;
    app_PlayMusic(gChallengeMusicHash, lbl_805FC8F4);
}

// 0x8002FCB4
extern "C" void CatchMinigame_SendFinished(u8* a3) {
    u8* o = *(u8**)(a3 + 0xF0C);
    if (o != 0) *(s32*)(o + 0x3C) = 0;
    fn_800223EC();
}

// 0x80030554
extern "C" void CatchObject_PlayAnim(u8* a3, f32 f1) {
    UIElement_PlayUIAnimAtRate(**(u32**)(a3 + 4), 0x4FD5A6A5u, f1);
}

// 0x80030B48
extern "C" void CatchObject5_PlayAnim(u8* a3, f32 f1) {  // lint:ok CatchObject_PlayAnim is CatchObject_PlayAnim in the asm
    f32 v = *(f32*)(a3 + 0x34);
    *(s32*)(a3 + 0x24) = 0;
    *(f32*)(*(u8**)(a3 + 4) + 0x70) = v;
    *(f32*)(a3 + 0x18) = lbl_805FCCCC;
    CatchObject_PlayAnim(a3, f1);
}

extern "C" {
// 0x8007D620
// Teardown of the effect/animation object: clears the sub-object links, spawns or removes the
// per-slot effects, then frees the object when del > 0. Returns p.
u8* BrainToss_Delete(u8* p, s32 del) {
    s32 i;
    if (p == NULL) return p;
    *(void**)(p + 0x4) = gBrainTossExperimentVtable;
    if (PtrListContains(MotionRecognizers_GetList(), p + 0xC8)) {
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0xC8);
    }
    if (*(void**)(p + 0x2A8) != NULL) {
        u8* o = *(u8**)(p + 0x2A8);
        (*(void (**)(void*, s32))(*(u8**)o + 0x8))(o, 1);
    }
    *(void**)(p + 0x2A8) = NULL;
    {
        u8* o = *(u8**)(p + 0x29C);
        (*(void (**)(void*))(*(u8**)o + 0xC0))(o);
        o = *(u8**)(p + 0x2A0);
        (*(void (**)(void*))(*(u8**)o + 0xC0))(o);
    }
    for (i = 0; i < *(s32*)(p + 0x298); i++) {
        BrainTossResetEntityPose(*(u8**)(p + 0x1F8 + i * 4));
    }

    *(f32*)(p + 0x324) = lbl_805FD770;
    *(u8*)(p + 0x384) = 0;
    for (i = 0; i < 6; i++) {
        u8** slot = (u8**)(p + 0x36C + i * 4);
        if ((*(u8*)(p + 0x384) >> i) & 1) {
            u8* obj = *(u8**)(p + 0x354 + i * 4);
            f32 pos[4];
            pos[0] = *(f32*)(obj + 0x8);
            pos[1] = *(f32*)(obj + 0xC);
            pos[2] = *(f32*)(obj + 0x10);
            pos[3] = lbl_805FD770;
            SpawnEffectAt(gParticleEffectMgr, 0xFDB35BFEu, pos, slot);
            EnsureVoiceHandle();
            PlaySound(0x6158D3FDu, 0, 0, 0, 0, 1);
        } else if (*slot != NULL) {
            fn_801C849C(gParticleEffectMgr, *slot);
            *slot = NULL;
        }
    }

    PtrArray_Remove(MotionRecognizers_GetList(), p + 0xC8);
    EnsureVoiceHandle();
    Sound_ClearReverb(gVoiceSfxHandle, 0);
    ThrowRecognizer_Delete(p + 0xC8, -1);
    ExperimentBase_Delete(p, 0);
    if (del > 0) operator_delete(p);
    return p;
}
}

// 0x8007DD0C
// Returns the address of record [index] (0x20 bytes each) of the table at +0x28, where index is a4; 0 when the
// index is negative or not below the count at +0x24.
extern "C" u8* fn_8007DD0C(u8* a3, s32 a4) {
    if (a4 >= 0 && a4 < *(s32*)(a3 + 0x24)) {
        return (*(u8**)(a3 + 0x28) + a4 * 0x20);
    }
    return 0;
}

extern "C" {
// 0x8007DD38
// Searches the table at +0x28 (count at +0x24, 0x20-byte entries) for the u32 key arg1.
// Returns the entry index, or -1 when not found.
s32 fn_8007DD38(u8* arg0, u32 arg1) {
    u32 count = *(u32*)(arg0 + 0x24);
    u8* table = *(u8**)(arg0 + 0x28);
    u32 i;

    for (i = 0; i < count; i++) {
        if (arg1 == *(u32*)(table + i * 0x20)) {
            return (s32)i;
        }
    }
    return -1;
}

// 0x8007DD7C
// Length of a 3-component vector; returns the constant lbl_805FD770 for non-positive squared length.
f32 Vec3LengthSafe(f32* v) {
    f32 sum = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    if (sum <= lbl_805FD770) return lbl_805FD770;
    return sqrtf(sum);
}
}

// 0x8007E0B8
extern "C" u8* fn_8007E0B8(u8* a3, s32 a4) { return *(u8**)a3 + a4 * gZoneResourceSize; }

// 0x8007E0CC
extern "C" void BrainToss_StartMusic(void) {
    app_PlayMusic(0xA4308887, lbl_805FD788);
}

// 0x8007E340
extern "C" void BrainToss_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

// The next three start the same routine with a constant hash.
// 0x8007E348
extern "C" void BrainToss_OnGameplayEnter(u8* a3) { BrainToss_BroadcastEvent(a3, 0x437B3D65u); }

extern "C" {
// 0x8007E354
// Broadcasts event arg1 to the sub-objects of arg0: the objects at +0x1F4, +0x29C and +0x2A0
// and the +0x298 entries at +0x1F8. Each is first poked through vtable slot 0x14 under a lock;
// the +0x2A0 object also has bit 1 cleared (on itself and its +0x4 record) if it was not set.
void BrainToss_BroadcastEvent(u8* arg0, u32 arg1) {
    typedef u8* (*VGet)(u8*);
    u8* o = *(u8**)(arg0 + 0x1F4);
    if (o != NULL) {
        LockedVCall14(o);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x1F4), NULL, arg1, 0, 0, 1, 0);
    }
    o = *(u8**)(arg0 + 0x29C);
    if (o != NULL) {
        LockedVCall14(o);
        EventSend(gEventMgr, *(u8**)(arg0 + 0x29C), NULL, arg1, 0, 0, 1, 0);
    }
    o = *(u8**)(arg0 + 0x2A0);
    if (o != NULL) {
        u32 bit1 = (*(u32*)(*(u8**)(o + 0x4) + 0x20) >> 1) & 1;
        LockedVCall14(o);
        if (bit1 == 0) {
            u8* p = *(u8**)(arg0 + 0x2A0);
            if ((*(VGet*)(*(u8**)p + 0xC))(p) != NULL) {
                u8* q = (*(VGet*)(*(u8**)p + 0xC))(p);
                *(u32*)(q + 0x8) &= ~2u;
            }
            *(u32*)(*(u8**)(p + 0x4) + 0x20) &= ~2u;
        }
        EventSend(gEventMgr, *(u8**)(arg0 + 0x2A0), NULL, arg1, 0, 0, 1, 0);
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x298); i++) {
        o = *(u8**)(arg0 + 0x1F8 + i * 4);
        if (o != NULL) {
            LockedVCall14(o);
            EventSend(gEventMgr, *(u8**)(arg0 + 0x1F8 + i * 4), NULL, arg1, 0, 0, 1, 0);
        }
    }
}

// 0x8007E57C
// Per-frame update: counts the timer down, advances the meter, signals win/lose, ticks the
// sub-objects and the slot spawner, then the aim minigame.
void BrainToss_UpdateGame(u8* arg0, f32 dt) {
    *(f32*)(arg0 + 0x324) = *(f32*)(arg0 + 0x324) - dt;
    f32 rate = dt * lbl_80346590[Experiment_GetGrade(arg0)];
    f32 meter = *(f32*)(arg0 + 0x32C) + rate;
    *(f32*)(arg0 + 0x32C) = meter;
    if (meter > 5.0f) {
        fn_800712B4();
        *(f32*)(arg0 + 0x32C) = 0.0f;
    }
    f32 v = *(f32*)(arg0 + 0x328) - rate;
    f32 clamped;
    if (v < 0.0f) clamped = 0.0f;
    else if (v > 100.0f) clamped = 100.0f;
    else clamped = v;
    *(f32*)(arg0 + 0x328) = clamped;
    f32 score = (*(ScoreFn*)(*(u8**)(arg0 + 0x4) + 0x64))(arg0);
    FloatStoreClamped(arg0, score / 100.0f);
    if (score <= lbl_803465A0[Experiment_GetGrade(NULL)]) {
        GameFlowSignal(0x117741C3, 0, 0);
        return;
    }
    if (*(f32*)(arg0 + 0x324) <= 0.0f) {
        if (score >= lbl_80346580[Experiment_GetGrade(NULL)]) {
            GameFlowSignal((s32)0xC608C842u, 0, 0);
            return;
        }
        GameFlowSignal(0x117741C3, 0, 0);
        return;
    }
    u8* o = *(u8**)(arg0 + 0x2A8);
    if (o != NULL) {
        (*(TickFn*)(*(u8**)o + 0xC))(o, dt);
        o = *(u8**)(arg0 + 0x2A8);
        if (*(f32*)(o + 0xC) < 0.0f) {
            if (o != NULL) (*(DeleteFn*)(*(u8**)o + 0x8))(o, 1);
            *(void**)(arg0 + 0x2A8) = NULL;
        }
    }
    BrainToss_UpdateGasSpouts(arg0, dt);
    BrainToss_UpdateChunkSpawner(arg0, dt);
    f32 t = *(f32*)(arg0 + 0x324);
    ExperimentHudSetCountdown(arg0, (s32)t, t <= 10.0f);
    BrainToss_UpdateTurntable(arg0, dt);
    fn_801B6F34(*(u8**)(arg0 + 0x29C));
    u8* slot = arg0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x298); i++) {
        fn_8008236C(*(u8**)(slot + 0x1F8), dt);
        slot += 4;
    }
    s32 limit = lbl_803465E0[Experiment_GetGrade(NULL)];
    f32 interval = lbl_803465F0[Experiment_GetGrade(NULL)];
    if (*(s32*)(arg0 + 0x2AC) < limit) {
        f32 acc = *(f32*)(arg0 + 0x350) + dt;
        *(f32*)(arg0 + 0x350) = acc;
        if (acc > interval) {
            s32 next = *(s32*)(arg0 + 0x2AC) + 1;
            s32 cap = lbl_803465C0[Experiment_GetGrade(NULL)];
            if (next < cap) cap = next;
            *(s32*)(arg0 + 0x2AC) = cap;
            *(f32*)(arg0 + 0x350) = 0.0f;
        }
    }
    AimMinigame_Update(arg0);
}

// 0x8007E880
// Clears the two experiment fields in the sub-object at +0x1f4; if the sound flag at +0x394 was set,
// clears it and stops the experiment sound.
void BrainToss_OnGameplayExit(u8* p) {
    u8* sub = *(u8**)(p + 0x1f4);
    *(s32*)(sub + 0x264) = 0;
    *(s32*)(sub + 0x268) = -1;
    if (*(u8*)(p + 0x394) == 0) return;
    *(u8*)(p + 0x394) = 0;
    StopExperimentSound(*(void**)(p + 0x1f4), 0x8BF23844u);
}

// 0x8007E8B8
// Stops rumble on the channel stored in the global block gScriptCtx (+0x38) if it is rumbling.
void BrainToss_StopRumble(void) {
    if (IsRumbling(*(s32*)(gScriptCtx + 0x38)) != 0) {
        StopRumble(*(s32*)(gScriptCtx + 0x38));
    }
}
}

// Wrappers.
// 0x8007E8FC
extern "C" void BrainToss_ResumeRumble(u8* a3) {
    if (a3[0x320] == 0) return;
    StartRumble(*(s32*)(gScriptCtx + 0x38), 0);
}

// 0x8007E920
extern "C" void BrainToss_BeginSuccess(u8* a3) { BrainToss_BroadcastEvent(a3, 0xC608C842u); }

// The same code at two addresses: scale the aim value at +0xA8, then update the aim minigame.
// 0x8007E92C
extern "C" void BrainToss_UpdateSuccess(u8* a3) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a3 + 0xA8) * *(f32*)lbl_805FD790;
    AimMinigame_Update(a3);
}

// 0x8007E944
extern "C" void BrainToss_BeginFailure(u8* a3) { BrainToss_BroadcastEvent(a3, 0x117741C3u); }

// 0x8007E950
extern "C" void BrainToss_UpdateFailure(u8* a3) {
    *(f32*)(a3 + 0xA8) = *(f32*)(a3 + 0xA8) * *(f32*)lbl_805FD790;
    AimMinigame_Update(a3);
}

extern "C" {
// 0x8007E968
// Tears down the per-frame effect/sound state: clears the two sub-objects, spawns or
// releases the effects for the six slots by the bit mask at +0x384, then resets the timers.
void BrainToss_ResetGame(u8* arg0) {
    BrainToss_BroadcastEvent(arg0, 0x6CCBDF09u);

    u8* o = *(u8**)(arg0 + 0x2A8);
    if (o != NULL) (*(VoidSelfIntFn*)(*(u8**)o + 8))(o, 1);
    *(u8**)(arg0 + 0x2A8) = NULL;

    u8* o29C = *(u8**)(arg0 + 0x29C);
    (*(VoidSelfFn*)(*(u8**)o29C + 0xC0))(o29C);
    u8* o2A0 = *(u8**)(arg0 + 0x2A0);
    (*(VoidSelfFn*)(*(u8**)o2A0 + 0xC0))(o2A0);

    s32 count = *(s32*)(arg0 + 0x298);
    for (s32 k = 0; k < count; k++) {
        BrainTossResetEntityPose(*(u8**)(arg0 + 4 * k + 0x1F8));
    }

    f32 f31 = lbl_805FD770;
    *(u8*)(arg0 + 0x384) = 0;
    *(f32*)(arg0 + 0x324) = f31;

    for (s32 i = 0; i < 6; i++) {
        u8 mask = *(u8*)(arg0 + 0x384);
        if ((mask >> i) & 1) {
            u8* rec = *(u8**)(arg0 + 4 * i + 0x354);
            f32 pos[4] = {*(f32*)(rec + 0x8), *(f32*)(rec + 0xC), *(f32*)(rec + 0x10), f31};
            SpawnEffectAt(gParticleEffectMgr, 0xFDB35BFEu, pos, (u8**)(arg0 + 0x36C + 4 * i));
            EnsureVoiceHandle();
            PlaySound(0x6158D3FDu, 0, 0, 0, 0, 1);
        } else {
            u8* item = *(u8**)(arg0 + 0x36C + 4 * i);
            if (item != NULL) {
                fn_801C849C(gParticleEffectMgr, item);
                *(u8**)(arg0 + 0x36C + 4 * i) = NULL;
            }
        }
    }

    PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0xC8);
    EnsureVoiceHandle();
    Sound_ClearReverb(gVoiceSfxHandle, 0);
    BrainToss_Init(arg0);
}
}

extern "C" {
u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  BrainToss_FindZoneObjects(u8* self, f32 a);                                   // 0x8007DDEC

u8* ThrowRecognizer_Construct(u8* p, s32 a4);                             // 0x801F7800

void  EffectItem_Detach(u8* item, u8* mgr);                         // 0x801C7E9C
}

extern "C" u8* BrainToss_FindNearestMeatChunk(u8*);

// 0x800223E8
extern "C" void CatchMinigame_UpdatePointer(void*) {}

// Constant returns and empty callbacks.
// 0x80022D08
s32 ChallengeCheckDebugCheat(void) { return 0; }

extern "C" {
// 0x8007D4DC
// Constructor for an experiment object (vtable gBrainTossExperimentVtable): base setup, a controller-bound
// sub-object at +0xC8, zeroed state fields (some are bytes) and two follow-up init calls.
u8* BrainToss_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 3);
    *(s32*)(arg0 + 0x8C) = 0;
    *(void**)(arg0 + 0x4) = (void*)gBrainTossExperimentVtable;
    *(f32*)(arg0 + 0xA8) = 0.0f;
    *(f32*)(arg0 + 0xB4) = 0.0f;
    *(f32*)(arg0 + 0xB8) = 0.0f;
    *(f32*)(arg0 + 0xBC) = 0.0f;
    *(u8*)(arg0 + 0xC0) = 0;
    ThrowRecognizer_Construct(arg0 + 0xC8, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(arg0 + 0x1F4) = 0;
    *(s32*)(arg0 + 0x298) = 0;
    *(s32*)(arg0 + 0x29C) = 0;
    *(s32*)(arg0 + 0x2A0) = 0;
    *(s32*)(arg0 + 0x2A8) = 0;
    *(s32*)(arg0 + 0x2AC) = 0;
    *(s32*)(arg0 + 0x31C) = 0;
    *(u8*)(arg0 + 0x320) = 0;
    *(f32*)(arg0 + 0x324) = 0.0f;
    *(f32*)(arg0 + 0x328) = 0.0f;
    *(u8*)(arg0 + 0x384) = 0;
    *(f32*)(arg0 + 0x388) = -1.0f;
    *(f32*)(arg0 + 0x38C) = 0.0f;
    *(u8*)(arg0 + 0x394) = 0;
    *(s32*)(arg0 + 0x398) = 0;
    *(s32*)(arg0 + 0x39C) = 0;
    *(s32*)(arg0 + 0x3A0) = 0;
    *(s32*)(arg0 + 0x3A4) = 0;
    *(s32*)(arg0 + 0x3A8) = 0;
    *(s32*)(arg0 + 0x3AC) = 0;
    *(f32*)(arg0 + 0x9C) = 0.0f;
    *(f32*)(arg0 + 0xA0) = 0.0f;
    *(f32*)(arg0 + 0xA4) = 0.0f;
    *(f32*)(arg0 + 0x90) = 0.0f;
    *(f32*)(arg0 + 0x94) = 0.0f;
    *(f32*)(arg0 + 0x98) = 0.0f;
    *(f32*)(arg0 + 0xB0) = 0.0f;
    *(f32*)(arg0 + 0xAC) = 0.0f;
    BrainToss_FindZoneObjects(arg0, 0.0f);
    BrainToss_Init(arg0);
    fn_80075264(arg0, 0x37B);
    *(s32*)(arg0 + 0x8) = 0x298;
    *(s32*)(arg0 + 0xC) = 0x299;
    *(u32*)(arg0 + 0x30) = 0xDB15586Cu;  // "E_instr_IQ_injector_1"
    *(u32*)(arg0 + 0x34) = 0x421C09D6u;
    return arg0;
}
}

// 0x800819FC
u32 BrainTossRumbleOnMiss(void) { return 0; }

// Brain minigame objects.
// 0x8008246C
s32 BrainChunkGetHitType(u32 a3) { return *(s32*)(a3 + 0x2B8); }

// 0x80083458
void BrainChunkUpdateSplat(u32 a3) {}

// 0x8008363C
u32 BrainChunkBounceWasLeft(u32 a3) { return *(u8*)(a3 + 0x2BC); }

// 0x80083644
u32 BrainChunkSplatOnWall(u32 a3) { return *(u8*)(a3 + 0x2BD); }

// 0x8008364C
u32 BrainChunkIsOfType(u32 a3, u32 a4) { return *(u32*)(a3 + 0x264) == a4; }

// 0x800837C4
u32 BrainTargetWaitTimedOut(u32 a3) {
    f32 t = *(f32*)(a3 + 0x268);
    f32 limit = *(f32*)(a3 + 0x26C);
    if (!(t >= limit)) return 0;
    *(f32*)(a3 + 0x268) = lbl_805FD848;
    return 1;
}

// 0x800837F4
void BrainTargetSetStateTime(u32 a3, f32 f1) { *(f32*)(a3 + 0x268) = f1; }

// 0x8008380C
void BrainTargetSetWaiting(u32 a3, u32 a4) { *(u8*)(a3 + 0x270) = a4 != 0; }

// 0x80083820
u32 BrainTargetGetReceivedChunk(u32 a3) { return *(u32*)(a3 + 0x280); }

// 0x80083828
void BrainTargetSetReceivedChunk(void* a3, void* a4) { *(void**)((u8*)a3 + 0x280) = a4; }

// 0x80084638
u32 BrainHeadGetTrackedChunk(u32 a3) {
    u8* t = *(u8**)((u8*)(uintptr_t)a3 + 0x264);
    if (t == 0) return 0;
    return (u32)(uintptr_t)BrainToss_FindNearestMeatChunk(t);  // lint:ok the script ABI hands the pointer back as a u32 (32-bit)
}

// 0x80084D04
void BrainHeadSetEating(u32 a3, u32 a4) { *(u8*)(a3 + 0x284) = a4 != 0; }

// 0x80084D2C
u32 BrainHeadFreebieIsNext(u32 a3) { return *(u8*)(a3 + 0x285); }

// 0x80084D34
u32 BrainHeadMovingSideways(u32 a3) { return *(u8*)(a3 + 0x28C); }

// 0x80084E6C
u32 BrainHeadIsEating(u32 a3) { return *(u8*)(a3 + 0x284); }

// 0x80086170
void BrainPowerUpSetActive(u32 a3, u32 a4) {
    u32 on = a4 != 0;
    if (on == *(u8*)(a3 + 0x270)) {
        *(f32*)(a3 + 0x268) = lbl_805FD8C8;
        return;
    }
    *(f32*)(a3 + 0x268) = *(f32*)(a3 + 0x26C);
}

// 0x80086758
s32 BrainPowerUpGetNextPowerUpType(u32 a3) { return *(s32*)(a3 + 0x284); }

// 0x80086834
void BrainHandSetHeldChunk(void* a3, void* a4) {
    *(void**)((u8*)a3 + 0x264) = a4;
    *(s32*)((u8*)a3 + 0x268) = -1;
}

extern "C" {
// 0x801C79E4
// Releases the items of slot `slot` from the owner's list, clears the slot at +0x28+slot*4 and, if it
// was the current slot (+0x24), picks the nearest used slot (searching down first, then up), else slot 0.
void Challenge_ReleaseSlot(u8* p, s32 slot) {
    u8* list = *(u8**)(p + 0x18);
    if (list != NULL) {
        u8* link = *(u8**)(list + 0x14);
        u8* node = link ? link + 8 : NULL;
        while (node != NULL) {
            u8* l = *(u8**)(node - 4);
            u8* next = l ? l + 8 : NULL;
            if (slot == *(s32*)(node + 0x7c)) EffectItem_Detach(node, p);
            node = next;
        }
    }
    *(s32*)(p + 0x28 + slot * 4) = -1;
    s32 cur = *(s32*)(p + 0x24);
    if (cur == slot) {
        for (s32 i = cur - 1; i >= 0; i--) {
            if (*(s32*)(p + 0x28 + i * 4) != -1) {
                *(s32*)(p + 0x24) = i;
                return;
            }
        }
        for (s32 i = cur + 1; i < 2; i++) {
            if (*(s32*)(p + 0x28 + i * 4) != -1) {
                *(s32*)(p + 0x24) = i;
                return;
            }
        }
        *(s32*)(p + 0x24) = 0;
        *(s32*)(p + 0x28) = 1;
    }
}
}

// 0x8001A240
extern "C" void fn_8001A240(void) {}

// 0x8001A2FC
extern "C" void fn_8001A2FC(void) {}

// 0x8001A3E4
extern "C" void fn_8001A3E4(void) {}

// 0x800222F0
extern "C" void fn_800222F0(void) {}

// 0x8002238C
extern "C" void fn_8002238C(void) {}

// 0x80022390
extern "C" void fn_80022390(void) {}

// 0x800223D4
extern "C" void fn_800223D4(void) {}

// 0x800223D8
extern "C" void fn_800223D8(void) {}

// 0x800223EC
extern "C" void fn_800223EC(void) {}

// 0x80022DDC
void SetQuitPauseGame(void) {
    u8* t = gCurrentExperiment;
    if (t == 0) return;
    if (*(s32*)t != 0) return;
    *(u8*)(t + 0x81) = 1;
}

// 0x80022E0C
extern "C" void fn_80022E0C(void) {}

// 0x80030568
extern "C" void fn_80030568(void) {}

// 0x8007E344
extern "C" void fn_8007E344(void) {}

// 0x8007E940
extern "C" void fn_8007E940(void) {}

// 0x8007E964
extern "C" void fn_8007E964(void) {}

extern "C" {
void  BrainChunk_UpdateFlight(u8* chunk, s32 a, f32 dt);                         // 0x80082474
}

static const u32 kHashBrainHand    = 0xEA744A2Eu;  // "brain_handA"

static const u32 kHashBrainChunks  = 0x1C88E0ABu;  // "brain_chunksA"

static const u32 kHashBrainBody    = 0xB2E0CC76u;  // "brain_bodyA"

static const u32 kHashBrainPowerup = 0xE50FB3E0u;  // "brain_powerupA"

static const u32 kHashBrainPointer = 0xA0787F34u;  // "brain_pointerA"

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);      // 0x80145EE8

extern f32 lbl_80346670[];          // 0x80346670

extern f32 lbl_80346680[];          // 0x80346680

extern s32 lbl_80346690[];          // 0x80346690

extern f32 lbl_803466C0[];          // 0x803466C0

extern f32 lbl_803466D0[];          // 0x803466D0
}

// Locator hash of the head's walk-path locator (name not resolved by tools/hashes.py).
static const u32 kLocatorHeadPath = 0xAAE1A370u;

extern "C" {
void* MemAllocSmall(u32 size);                                    // 0x801D41CC


u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028

// element constructors / destructors passed to the array helpers
void fn_800259D8(u8* p);

void      LabShowBattleResult(void* lab, const void* result);

void      SaveRewardChallenge(u8* s, u32 challenge);

void      fn_80219004(void* p, s32 v);

s32       fn_800D59D4(u8* a3);

s32       Challenge_GetSecondsLeft(void);

void      ChallengeRefreshRewardScreen(void);

void ExperimentBase_Reset(u8* p);                                          // 0x80070460

void  StickRead(s32 channel, f32* x, f32* y);                    // 0x80147704

u32   ExperimentSound_IsPlaying(void* owner, u32 id);                          // 0x80070D88

u8*   BrainToss_ActivateFreeChunk(u8* mgr, s32 type);                            // 0x8007F900

void  BrainChunk_SetupTossTo(u8* obj, f32* v);                              // 0x80082120

s32   BrainTarget_ClassifyRing(u8* self, f32* pos);                           // 0x80083930

void  BrainTargetGetMouthPos(f32* out, u8* ctx);                            // 0x80084D3C

extern f32  lbl_803465B0[];       // 0x803465B0
}

// Finds the first entry of the gWorldState list (count +0x24, base +0x28, 0x20 bytes each) whose
// first word is 0xAAE1A370; NULL if none.
static inline u8* FindTurntableLocator(void) {
    u8* list = *(u8**)gWorldState;
    s32 count = *(s32*)(list + 0x24);
    u8* base = *(u8**)(list + 0x28);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (*(u32*)(base + i * 0x20) == 0xAAE1A370u) {
            idx = i;
            break;
        }
    }
    if (idx >= 0 && idx < *(s32*)(list + 0x24)) return base + idx * 0x20;
    return NULL;
}

// Zone resource block for zone index idx (world block +0x1A4 array, stride gZoneResourceSize).
static inline u8* ZoneRes(s32 idx) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + idx * gZoneResourceSize;
}

// Object and its record (stride 0x40) for combined index i of a zone: first the static list
// (+0x94 entries), then the dynamic one (+0x98 entries).
static inline void ZoneObjAt(u8* res, s32 i, u8** obj, u8** rec) {
    s32 first = *(s32*)(res + 0x94);
    if (i < first) {
        *obj = ((u8**)*(u8**)(res + 0x120))[i];
        *rec = *(u8**)(res + 0x8C) + i * 0x40;
    } else {
        s32 j = i - first;
        *obj = ((u8**)*(u8**)(res + 0x12C))[j];
        *rec = *(u8**)(res + 0x90) + j * 0x40;
    }
}

// Finds the world locator with the given hash (records of 0x20 bytes at +0x28), or NULL.
static u8* FindLocator(u32 hash) {
    u8* data = *(u8**)gWorldState;
    u32 n = *(u32*)(data + 0x24);
    s32 found = -1;
    for (u32 i = 0; i < n; i++) {
        if (*(u32*)(*(u8**)(data + 0x28) + i * 0x20) == hash) {
            found = (s32)i;
            break;
        }
    }
    if (found >= 0 && found < *(s32*)(data + 0x24)) return *(u8**)(data + 0x28) + found * 0x20;
    return NULL;
}

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtPos(f32 x) {
    return x > 0.0f ? sqrtf(x) : 0.0f;  // original: frsqrte with two Newton steps
}

static inline f32 Clamp1(f32 v) {
    if (v < -1.0f) return -1.0f;
    if (v > 1.0f) return 1.0f;
    return v;
}

static inline void MarkMoved(u8* def) {
    *(u32*)(def + 0x20) |= 0x8000;
    *(u32*)(def + 0x20) |= 0x10000000;
    *(u32*)(def + 0x20) |= 0x4000;
    *(u32*)(def + 0x20) |= 0x10000000;
}

// Turn angle (in half turns, 2 +/- acos of the heading) the head faces when moving from `pos` along the
// path locator's vertical axis; `pos` is the new position, `loc` the locator record.
static f32 HeadFacingAngle(const f32* pos, const u8* loc) {
    f32 ax = pos[0] - *(const f32*)(loc + 0x8);
    f32 ay = pos[1] - *(const f32*)(loc + 0xC);
    f32 az = 0.0f;
    f32 bx = 0.0f, by = 1.0f, bz = 0.0f;   // reference direction: +Y
    f32 dot = (bz * az) + ((bx * ax) + (by * ay));
    f32 lenB = SqrtPos((bz * bz) + ((bx * bx) + (by * by)));
    f32 lenA = SqrtPos((az * az) + ((ax * ax) + (ay * ay)));
    f32 prod = lenB * lenA;
    f32 angle = 0.0f;
    if (!(prod <= 0.0f)) {
        f32 c = dot / prod;
        c = Clamp1(Clamp1(c));
        angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
    }
    if (pos[0] < 0.0f) return 2.0f + angle;
    return 2.0f - angle;
}

// Writes the new position and facing quaternion into the object's transform and flags it as moved.
static void ApplyHeadTransform(u8* obj, const f32* pos, f32 turn) {
    Vec3 axis = { 0.0f, 0.0f, 1.0f };
    Quat q;
    QuatFromAxisAngle(&q, &axis, turn);
    u8* def = *(u8**)(obj + 4);
    *(f32*)(def + 0x0) = pos[0];
    *(f32*)(def + 0x4) = pos[1];
    *(f32*)(def + 0x8) = pos[2];
    MarkMoved(*(u8**)(obj + 4));
    def = *(u8**)(obj + 4);
    *(Quat*)(def + 0xC) = q;
    MarkMoved(*(u8**)(obj + 4));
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
// 0x80022610
// Records the final challenge score: shows the battle result, then, if the challenge flag is set
// in the world and the save has a reward slot, stores the challenge id and runs the reward hook.
void SetFinalChallengeScore(void) {
    // The 0x14-byte battle result: +0 won, +4 and +0xC zero, +0x10 the score (never negative).
    u8 result[0x14] = {0};
    result[0] = gChallengeTimerStopped;
    if (gCurrentExperiment != NULL) {
        s32 score = Challenge_GetSecondsLeft();                       // stw r3, 0x18(r1): result +0x10
        *(s32*)(result + 0x10) = score < 0 ? 0 : score;  // bge, else stw r31 (0)
    }
    LabShowBattleResult(gLab, result);
    if (result[0] != 0 && *(s32*)(*(u8**)gWorldState + 0x1E0) == 2) {
        s32 flag = *(s32*)(*(u8**)(gGame + 0xD614) + 0xA00);
        if (flag != 0) {
            s32 mode = *(s32*)((u8*)gLab + 0x4C);
            if (mode != 1 && mode != 5) {
                // fn_800D59D4 receives the leftover r3 (the flag value loaded above).
                fn_80219004(gLab, fn_800D59D4((u8*)(intptr_t)flag));
            }
            SaveRewardChallenge(gSaveSystem, (u32)*(s32*)((u8*)gLab + 0x4C));
            ChallengeRefreshRewardScreen();
        }
    }
}

// 0x80025A28
// Constructor of the skull-puzzle controller (UI_MSA_SkullPuzzle): clears state, replaces the
// global instance (deleting the old one), finds the "ancient_puzzleA" zone object.
u8* SkullPuzzle_Init(u8* p) {
    Challenge_Init(p, 2, 0x0F2194DF);
    *(void**)(p + 4) = gAncientPuzzleVtable;
    *(u8*)(p + 0x90) = 0;
    *(s32*)(p + 0x94) = 0;
    *(s32*)(p + 0x98) = -1;
    *(s32*)(p + 0xB0) = 0;
    *(s32*)(p + 0xB4) = 0;
    *(u8*)(p + 0xB8) = 0;
    *(u8*)(p + 0xB9) = 0;
    *(s32*)(p + 0xBC) = 1;
    *(s32*)(p + 0xC0) = 0;
    *(s32*)(p + 0xC4) = 0;
    *(s32*)(p + 0xC8) = 0;
    ScreenspacePositionDetector_Construct(p + 0xCC, *(s32*)(gScriptCtx + 0x38));
    if (gSkullPuzzle != NULL) {
        void* o = gSkullPuzzle;
        (*(void (**)(void*, s32))(*(u8**)((u8*)o + 4) + 8))(o, 1);
    }
    gSkullPuzzle = p;
    gChallengeMusicHash = 0x7B794FF5;
    FindZoneObj((u8**)(p + 0x94), 0x5B78F414u);  // "ancient_puzzleA"
    *(void**)(p + 0xB0) = fn_8032F028(MemAllocSmall(0x250), (void*)fn_800259D8, NULL, 0x48, 8);
    memset(p + 0x18C, 0, 0x50);
    fn_80075264(p, 0x3C1);
    *(s32*)(p + 8) = 0x14F;
    *(s32*)(p + 0xC) = 0x150;
    *(u32*)(p + 0x30) = 0x9DCDDE25u;
    *(u32*)(p + 0x34) = 0x04C48F9Fu;
    memset(p + 0x1DC, 0, 0x18);
    memset(p + 0x1F4, 0, 0x3C);
    return p;
}

// 0x8002671C
void PuzzleSetCursor(s32 unused, u32 hash) {
    // The first argument is overwritten before it is read in the original, so it is unused.
    u8* saved = NULL;
    u8* cur = *(u8**)((u8*)gSkullPuzzle + 0xB4);
    if (cur != NULL) {
        (*(void (**)(void*, s32))(*(u8**)(cur + 0x138) + 0x30))(cur, 2);
        saved = *(u8**)((u8*)gSkullPuzzle + 0xB4) + 0x68;
    }
    gCursorElementHash = hash;
    void* el = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), hash);
    *(void**)((u8*)gSkullPuzzle + 0xB4) = el;
    if (saved != NULL) {
        u8* dst = *(u8**)((u8*)gSkullPuzzle + 0xB4);
        *(f32*)(dst + 0x68) = *(f32*)(saved + 0x0);
        *(f32*)(dst + 0x6C) = *(f32*)(saved + 0x4);
        *(f32*)(dst + 0x70) = *(f32*)(saved + 0x8);
    }
    u8* nw = *(u8**)((u8*)gSkullPuzzle + 0xB4);
    *(f32*)(nw + 0x70) = lbl_805FC99C;
    (*(void (**)(void*, s32))(*(u8**)(nw + 0x138) + 0x2C))(nw, 0x18);
}
}

// 0x80074D68
void minigame_gameflow_control_pause_transition(void) { lbl_805FB131 = 1; }

extern "C" {
// 0x8007DDEC
// Scans the second zone's flagged objects and stores the brain parts (hand, chunks, body,
// powerup, pointer) into the slots at +0x1F4..+0x2A4, then finds the record at +0x31C.
// The asm never reads its second (float) argument.
void BrainToss_FindZoneObjects(u8* self, f32 unused) {
    *(void**)(self + 0x2A4) = NULL;
    u8* res = ZoneRes(1);
    s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* obj;
        u8* rec;
        ZoneObjAt(ZoneRes(1), i, &obj, &rec);
        if ((*(u32*)(rec + 0x1C) & 0x40) && obj != NULL) {
            u8* info = *(u8**)(obj + 0x9C);
            u32 type = (info != NULL) ? *(u32*)(info + 0x8) : 0;
            switch (type) {
            case kHashBrainHand: {
                *(u8**)(self + 0x1F4) = obj;
                *(u32*)(obj + 0x15C) |= 0x400000;
                u8* o = *(u8**)(self + 0x1F4);
                *(f32*)(o + 0x8) = 0.8f;
                *(f32*)(o + 0xC) = 0.8f;
                *(f32*)(o + 0x10) = 0.8f;
                *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(o + 0x4) + 0x20) |= 0x10000000;
                break;
            }
            case kHashBrainChunks: {
                s32 n = *(s32*)(self + 0x298);
                ((u8**)(self + 0x1F8))[n] = obj;
                *(s32*)(self + 0x298) = *(s32*)(self + 0x298) + 1;
                break;
            }
            case kHashBrainBody:
                *(u8**)(self + 0x29C) = obj;
                *(f32*)(obj + 0x8) = 1.2f;
                *(f32*)(obj + 0xC) = 1.2f;
                *(f32*)(obj + 0x10) = 1.2f;
                *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
                break;
            case kHashBrainPowerup:
                *(u8**)(self + 0x2A0) = obj;
                break;
            case kHashBrainPointer:
                *(u8**)(self + 0x2A4) = obj;
                break;
            }
        }
    }
    for (s32 z = 0; z <= *(s32*)(*(u8**)gWorldState + 0x4); z++) {
        u8* zr = ZoneRes(z);
        for (s32 j = 0; j < (s32)*(u8*)(zr + 0xA4); j++) {
            u8* rec = *(u8**)(zr + 0xA0) + j * 0x4C;
            if (*(u32*)(rec + 0x2C) == 0x31E1E0B1u) *(u8**)(self + 0x31C) = rec;
        }
    }
}

// 0x8007E0DC
// Aim-minigame setup: places the target entity (arg0+0x29C) at a world-state record xy
// position offset by the (cos/sin-blended) aim vector times a scale, flags it dirty, then runs
// AimMinigame_Update.
void BrainToss_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    BrainToss_BroadcastEvent(arg0, 0xCA90298Eu);
    f32 f324 = *(f32*)(arg0 + 0x324);
    ExperimentHudSetCountdown(arg0, (s32)f324, f324 <= 10.0f);
    f32 scale = lbl_803464E4[1] * *(f32*)(arg0 + 0xB4);
    f32 c = cosf(0.0f);
    f32 ax = *(f32*)(arg0 + 0x9C);
    f32 ay = *(f32*)(arg0 + 0xA0);
    f32 s = sinf(0.0f);
    f32 bx = *(f32*)(arg0 + 0x90);
    f32 by = *(f32*)(arg0 + 0x94);
    f32 vx = bx * s + ax * c;
    f32 vy = by * s + ay * c;

    // find the world-state record with hash 0xAAE1A370
    u8* ws = *(u8**)gWorldState;
    u32 count = *(u32*)(ws + 0x24);
    s32 idx = -1;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(*(u8**)(ws + 0x28) + i * 0x20) == 0xAAE1A370u) {
            idx = (s32)i;
            break;
        }
    }
    u8* rec;
    if (idx >= 0 && idx < *(s32*)(ws + 0x24)) rec = *(u8**)(ws + 0x28) + idx * 0x20;
    else rec = 0;

    u8* tgt = *(u8**)(arg0 + 0x29C);
    u8* ent = *(u8**)(tgt + 0x4);
    *(f32*)(ent + 0x0) = *(f32*)(rec + 0x8) - vx * scale;
    *(f32*)(ent + 0x4) = *(f32*)(rec + 0xC) - vy * scale;
    *(f32*)(ent + 0x8) = 0.0f;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(tgt + 0x4) + 0x20) |= 0x10000000;
    AimMinigame_Update(arg0);
}

// 0x8007EB58
// Reads the stick (squared, keeping sign), eases the value at +0xB8 toward it by at most 1 per
// call, plays/stops the turning sounds, turns the angle at +0xA8 within its limits and hands the
// selected slot index over to the experiment object (+0x1F4). The second argument is unused.
void BrainToss_UpdateTurntable(u8* arg0, f32 /*unused dt*/) {
    f32 sy = 0.0f;
    f32 sx = 0.0f;
    StickRead(*(s32*)(gScriptCtx + 0x38) * 16 + 0xE, &sx, &sy);
    f32 sign = 0.0f;
    if (sx != 0.0f) {
        if (sx < 0.0f) sign = -1.0f;
        else sign = 1.0f;
    }
    f32 target = sx * (sx * sign);
    sx = target;
    f32 cur = *(f32*)(arg0 + 0xB8);
    if (cur < target) {
        f32 n = 1.0f + cur;
        f32 r;
        if (n < cur) r = cur;
        else if (n > target) r = target;
        else r = n;
        *(f32*)(arg0 + 0xB8) = r;
    } else if (cur > target) {
        f32 n = cur - 1.0f;
        f32 r;
        if (n < target) {
            r = target;
        } else {
            if (n > cur) n = cur;
            r = n;
        }
        *(f32*)(arg0 + 0xB8) = r;
    }
    if (0.0f != *(f32*)(arg0 + 0xB8)) {
        void* owner = *(void**)(arg0 + 0x1F4);
        if (0.0f == cur) {
            PlayExperimentSound(owner, 0x867F5E9Fu, 1);
        } else if (ExperimentSound_IsPlaying(owner, 0x867F5E9Fu) == 0 && *(u8*)(arg0 + 0x394) == 0) {
            PlayExperimentSound(owner, 0x8BF23844u, 1);
            *(u8*)(arg0 + 0x394) = 1;
        }
        f32 lo = -*(f32*)(arg0 + 0xB0);
        f32 hi = 0.35f + *(f32*)(arg0 + 0xAC);
        f32 ang = *(f32*)(arg0 + 0xA8) + 0.017453292f * (-*(f32*)(arg0 + 0xB8) * *(f32*)(arg0 + 0xC4));
        f32 r;
        if (lo < hi) {
            if (ang < lo) r = lo;
            else if (ang > hi) r = hi;
            else r = ang;
        } else {
            if (ang < hi) r = hi;
            else if (ang > lo) r = lo;
            else r = ang;
        }
        *(f32*)(arg0 + 0xA8) = r;
    } else if (0.0f != cur) {
        *(u8*)(arg0 + 0x394) = 0;
        StopExperimentSound(*(void**)(arg0 + 0x1F4), 0x8BF23844u);
        PlayExperimentSound(*(void**)(arg0 + 0x1F4), 0x97FDFC6Fu, 1);
    }
    u8 held = *(u8*)(arg0 + 0x1C0);
    if (held != 0 && *(u8*)(arg0 + 0x1EC) == 0) {
        u8* exp = *(u8**)(arg0 + 0x1F4);
        if (*(void**)(exp + 0x264) != NULL) *(s32*)(exp + 0x268) = 0;
    }
    if (*(u8*)(arg0 + 0x158) != 0) {
        f32 f = *(f32*)(arg0 + 0x15C);
        if (f > 0.0f) *(f32*)(arg0 + 0xD0) = f;
    }
    if (*(u8*)(arg0 + 0x158) != 0) {
        if (*(void**)(*(u8**)(arg0 + 0x1F4) + 0x264) != NULL) {
            s32 idx;
            if (*(u8*)(arg0 + 0xC0) != 0) {
                u8* sub = *(u8**)(arg0 + 0x29C);
                idx = BrainTarget_ClassifyRing(sub, *(f32**)(sub + 0x4));
            } else {
                idx = *(s32*)(arg0 + 0x170);
            }
            u8* exp = *(u8**)(arg0 + 0x1F4);
            s32 state = idx + 1;
            *(s32*)(exp + 0x268) = state;
            u8* other = *(u8**)(exp + 0x264);
            if (other != NULL && state > 0) {
                *(f32*)(other + 0x2B0) = lbl_803464F0[idx];
            }
        }
    } else if (*(u8*)(arg0 + 0x1EC) != 0 && held == 0) {
        *(s32*)(*(u8**)(arg0 + 0x1F4) + 0x268) = -1;
    }
    *(u8*)(arg0 + 0x1EC) = held;
}

// 0x80081004
// Computes a target position at the turntable locator, offset backwards along a direction that is
// blended between the vectors at +0x9C (cos) and +0x90 (sin) of obj by the angle t, scaled by
// table[idx] * obj[+0xB4]. Writes (x, y, 0) to out.
void BrainToss_GetRingPoint(u8* out, u8* obj, s32 idx, f32 t) {
    *(f32*)(out + 0x8) = 0.0f;
    f32 dist = lbl_803464E4[idx] * *(f32*)(obj + 0xB4);
    *(f32*)(out + 0x4) = 0.0f;
    *(f32*)(out + 0x0) = 0.0f;
    f32 c = cosf(kHalfPi * (kTwoOverPi * t));
    f32 cx = *(f32*)(obj + 0x9C) * c;
    f32 cy = *(f32*)(obj + 0xA0) * c;
    f32 cz = *(f32*)(obj + 0xA4) * c;
    f32 s = sinf(kHalfPi * (kTwoOverPi * t));
    f32 dx = *(f32*)(obj + 0x90) * s + cx;
    f32 dy = *(f32*)(obj + 0x94) * s + cy;
    f32 dz = *(f32*)(obj + 0x98) * s + cz;
    u8* loc = FindTurntableLocator();
    f32 px = dx * dist;
    f32 py = dy * dist;
    f32 pz = dz * dist;
    f32 ox = *(f32*)(loc + 0x8) - px;
    f32 oy = *(f32*)(loc + 0xC) - py;
    f32 oz = *(f32*)(loc + 0x10) - pz;
    *(f32*)(out + 0x8) = oz;
    *(f32*)(out + 0x0) = ox;
    *(f32*)(out + 0x4) = oy;
    *(f32*)(out + 0x8) = 0.0f;
}

// 0x80081210
// Angle (scaled by 2/pi * pi/2) of the vector from p to the turntable locator, measured with the
// two axes at +0x90 and +0x9C of obj.
f32 BrainToss_GetAngleTo(u8* obj, u8* p) {
    u8* loc = FindTurntableLocator();
    f32 dx = *(f32*)(loc + 0x8) - *(f32*)(p + 0x0);
    f32 ax = *(f32*)(obj + 0x90);
    f32 ay = *(f32*)(obj + 0x94);
    f32 dy = *(f32*)(loc + 0xC) - *(f32*)(p + 0x4);
    f32 bx = *(f32*)(obj + 0x9C);
    f32 by = *(f32*)(obj + 0xA0);
    f32 az = *(f32*)(obj + 0x98);
    f32 bz = *(f32*)(obj + 0xA4);
    f32 dz = *(f32*)(loc + 0x10) - *(f32*)(p + 0x8);
    f32 ang = fn_8033F1FC(dz * az + (dx * ax + dy * ay), dz * bz + (dx * bx + dy * by));
    return kHalfPi * (kTwoOverPi * ang);
}

// 0x80081674
// When the spawn timer (+0x38C) runs out, re-arms it and launches a prop: activates it at the
// spawn point, sends it the launch event and gives it a random kick direction (unit vector in
// the XY plane, scaled by 10).
void BrainToss_UpdateChunkSpawner(u8* arg0, f32 dt) {
    f32 pos[3];
    f32 rnd[3];
    f32 dir[3];
    f32 kick[3];
    ScopedLock lock;

    f32 t = *(f32*)(arg0 + 0x38C) - dt;
    *(f32*)(arg0 + 0x38C) = t;
    if (!(t <= 0.0f)) return;
    f32 div = lbl_80346590[Experiment_GetGrade(arg0)];
    *(f32*)(arg0 + 0x38C) = lbl_803465B0[Experiment_GetGrade(NULL)] / div;
    u8* o = BrainToss_ActivateFreeChunk(arg0, 0);
    if (o == NULL) return;
    ActivateProp(o);
    BrainTargetGetMouthPos(pos, *(u8**)(arg0 + 0x29C));
    PlaceProp(o, pos[0], pos[1], pos[2]);
    *(f32*)(o + 0x280) = pos[0];
    *(f32*)(o + 0x284) = pos[1];
    *(f32*)(o + 0x288) = pos[2];
    *(f32*)(o + 0x274) = 0.0f;
    *(f32*)(o + 0x278) = 0.6f;
    *(f32*)(o + 0x2B0) = lbl_803464F0[0];
    ScopedLockCtor(&lock);
    (*(SetFlagFn*)(*(u8**)o + 0x14))(o, 1);
    ScopedLockDtor(&lock, -1);
    *(s32*)(o + 0x2B8) = 0;
    EventSend(gEventMgr, o, NULL, 0x6A19C907u, 0, 0, 1, 0);
    f32 ry = -1.0f + 2.0f * (kU32ToUnit * (f32)RandomU32());
    f32 rx = -1.0f + 2.0f * (kU32ToUnit * (f32)RandomU32());
    rnd[1] = ry;
    rnd[2] = 0.0f;
    rnd[0] = rx;
    f32 lenSq = 0.0f * 0.0f + (rx * rx + ry * ry);
    if (lenSq == 0.0f) {
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(lenSq);
        dir[0] = rx * inv;
        dir[1] = ry * inv;
        dir[2] = 0.0f * inv;
    }
    f32 kx = dir[0] * 10.0f;
    f32 ky = dir[1] * 10.0f;
    dir[0] = kx;
    dir[1] = ky;
    dir[2] *= 10.0f;
    kick[0] = pos[0] + kx;
    kick[1] = pos[1] + ky;
    kick[2] = 0.0f;
    BrainChunk_SetupTossTo(o, kick);
}

// 0x80081F04
// Sets up a toss: precomputes the launch velocity (+0x298..) from start (+0x280) to end (+0x28C)
// over time +0x278 under gravity, solves the quadratic for the flight time stored at +0x27C.
void BrainChunk_SetupToss(u8* obj) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(SetFlagFn*)(*(u8**)obj + 0x14))(obj, 1);
    ScopedLockDtor(&lock, -1);
    f32 half = 0.5f;
    f32 zero = 0.0f;
    f32 speed = *(f32*)(obj + 0x2B0);
    f32 dur = *(f32*)(obj + 0x278);
    f32 half_speed = half * speed;
    *(f32*)(obj + 0x274) = zero;
    *(f32*)(obj + 0x270) = *(f32*)(gWorldState + 0x8);
    *(s32*)(obj + 0x2B8) = 0;
    f32 invDur = 1.0f / dur;
    f32 sy0 = *(f32*)(obj + 0x288);
    half_speed = half_speed * dur;
    f32 k = dur * half_speed;
    f32 sx0 = *(f32*)(obj + 0x280);
    f32 sy1 = *(f32*)(obj + 0x284);
    f32 gx = gBrainChunkGravity[0] * k;
    f32 gy = gBrainChunkGravity[1] * k;
    f32 gz = gBrainChunkGravity[2] * k;
    f32 z0 = sy0 - zero;
    f32 ex = *(f32*)(obj + 0x28C);
    f32 ey = *(f32*)(obj + 0x290);
    f32 ez = *(f32*)(obj + 0x294);
    f32 py = gy + sy1;
    f32 px = gx + sx0;
    f32 s2 = *(f32*)(obj + 0x2B0);
    f32 pz = gz + sy0;
    f32 ddx = ex - px;
    f32 ddy = ey - py;
    f32 vx = ddx * invDur;
    f32 ddz = ez - pz;
    f32 vy = ddy * invDur;
    f32 vz = ddz * invDur;
    *(f32*)(obj + 0x298) = vx;
    *(f32*)(obj + 0x29C) = vy;
    *(f32*)(obj + 0x2A0) = vz;
    f32 a = s2 * (half * gBrainChunkGravity[2]);
    f32 disc = vz * vz - 4.0f * a * z0;
    f32 root = SqrtGuard(disc);
    f32 nb = -vz;
    f32 den = 2.0f * a;
    f32 t1 = (nb + root) / den;
    f32 t2 = (nb - root) / den;
    if (t1 <= t2) t1 = t2;
    *(f32*)(obj + 0x27C) = t1;
    *(f32*)(obj + 0x2A4) = zero;
    *(f32*)(obj + 0x2A8) = zero;
    *(f32*)(obj + 0x2AC) = 20.0f;
}

// 0x800822A8
// Resets arg0's timers (+0x274, +0x2B8), sets +0x270 from the world global, and copies
// the fifteen floats at +0x278..+0x2B0 from arg1.
void BrainChunk_CopyTossFrom(u8* arg0, u8* arg1) {
    s32 off;

    *(f32*)(arg0 + 0x274) = lbl_805FD800;
    *(f32*)(arg0 + 0x270) = *(f32*)(gWorldState + 0x8);
    *(s32*)(arg0 + 0x2B8) = 0;
    for (off = 0x278; off <= 0x2B0; off += 4) {
        *(f32*)(arg0 + off) = *(f32*)(arg1 + off);
    }
}
}

// 0x80083444
void BrainChunkUpdateThrow(u32 a3) {  // lint:ok the callee is BrainChunk_UpdateFlight in the asm
    BrainChunk_UpdateFlight((u8*)(uintptr_t)a3, 0, *(f32*)(gWorldState + 0xC));
}

extern "C" {
// 0x8008345C
// Bounce state update: clears the timer at +0x2B8 and runs the shared brain chunk update with dt.
void BrainChunkUpdateBounce(u32 /*0x56*/ a0) {
    u8* chunk = (u8*)(uintptr_t)a0;
    *(s32*)(chunk + 0x2B8) = 0;
    BrainChunk_UpdateFlight(chunk, 1, *(f32*)(gWorldState + 0xC));
}
}

// Brain minigame.
// 0x800837A8
void BrainTargetWait(u32 a3) { *(f32*)(a3 + 0x268) = *(f32*)(a3 + 0x268) + *(f32*)(gWorldState + 12); }

extern "C" {
// 0x80083C80
void BrainHead_GoToTrapDoorImpl(u8* arg0) {
    u8* world = *(u8**)gWorldState;
    s32 total = *(s32*)(*(u8**)(world + 0x1A4) + gZoneResourceSize + 0x94)
              + *(s32*)(*(u8**)(world + 0x1A4) + gZoneResourceSize + 0x98);
    for (s32 i = 0; i < total; i++) {
        u8* zone = *(u8**)(world + 0x1A4) + gZoneResourceSize;
        s32 countA = *(s32*)(zone + 0x94);
        u8* item;
        u8* ent;
        if (i < countA) {
            item = (*(u8***)(zone + 0x120))[i];
            ent = *(u8**)(zone + 0x8C) + i * 0x40;
        } else {
            item = (*(u8***)(zone + 0x12C))[i - countA];
            ent = *(u8**)(zone + 0x90) + (i - countA) * 0x40;
        }
        if ((*(u32*)(ent + 0x1C) & 0x40) && item != NULL) {
            u8* p9c = *(u8**)(item + 0x9C);
            u32 id = (p9c != NULL) ? *(u32*)(p9c + 0x8) : 0u;
            if ((u32)(id + 0x03CB0000u) == 0x0000E14Cu) {
                u8* pos = *(u8**)(item + 0x4);
                *(f32*)(arg0 + 0x274) = *(f32*)(pos + 0x0);
                *(f32*)(arg0 + 0x278) = *(f32*)(pos + 0x4);
                *(f32*)(arg0 + 0x27C) = 0.0f;
                return;
            }
        }
    }
}

// 0x800840C4
// Script callback BrainHeadMove: steps the head toward its target (+0x274) at a speed that scales with the
// head's damage (difficulty tables lbl_80346670/80/90), faces it away from the path locator and updates
// the attached object's (virtual slot +0x10) scale field from the speed.
void BrainHeadMove(u32 /*0x58*/ a0) {
    u8* obj = (u8*)(uintptr_t)a0;
    u8* def = *(u8**)(obj + 4);
    f32 dx = *(f32*)(obj + 0x274) - *(f32*)(def + 0x0);
    f32 dy = *(f32*)(obj + 0x278) - *(f32*)(def + 0x4);
    f32 dz = *(f32*)(obj + 0x27C) - *(f32*)(def + 0x8);
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 len = SqrtPos((dz * dz) + ((dx * dx) + (dy * dy)));
    f32 dir[3];
    dir[0] = dx / len;
    dir[1] = dy / len;
    dir[2] = dz / len;
    f32 slow = lbl_80346670[Experiment_GetGrade(NULL)];
    f32 speed = lbl_80346680[Experiment_GetGrade(NULL)];
    s32 hp = *(s32*)(*(u8**)(obj + 0x264) + 0x334);
    s32 cnt = lbl_80346690[Experiment_GetGrade(NULL)];
    s32 n = cnt;
    if (hp < cnt) n = hp;
    if (cnt > 0) {
        speed = slow + ((f32)n * ((speed - slow) / (f32)cnt));
    }
    f32 stepLen = speed * dt;
    if (!(stepLen < len)) stepLen = len;
    f32 mv[3];
    mv[0] = dir[0] * stepLen;
    mv[1] = dir[1] * stepLen;
    mv[2] = dir[2] * stepLen;
    def = *(u8**)(obj + 4);
    f32 pos[3];
    pos[0] = *(f32*)(def + 0x0) + mv[0];
    pos[1] = *(f32*)(def + 0x4) + mv[1];
    pos[2] = *(f32*)(def + 0x8) + mv[2];
    u8* loc = FindLocator(kLocatorHeadPath);
    f32 turn = HeadFacingAngle(pos, loc);
    ApplyHeadTransform(obj, pos, turn);
    f32 base = lbl_80346670[0];
    typedef u8* (*VFn)(u8*);
    u8* attached = (*(VFn*)(*(u8**)obj + 0x10))(obj);
    if (attached != NULL) {
        *(f32*)(attached + 0xB0) = *(f32*)(obj + 0x288) * (speed / base);
    }
}

// 0x80084768
// Script callback BrainHeadCrazyWalk: moves the head along a sine-shaped offset (amplitude from the
// difficulty table, period lbl_803466D0) for one frame step, turns it to face away from the path
// locator and returns 1 while the walk is running; at the end of the period resets the phase and returns 0.
u32 /*0x06*/ BrainHeadCrazyWalk(u32 /*0x58*/ a0) {
    u8* obj = (u8*)(uintptr_t)a0;
    f32 dt = *(f32*)(gWorldState + 0xC);
    f32 period = lbl_803466D0[Experiment_GetGrade(NULL)];
    f32 amp[3];
    amp[0] = 0.0f;
    amp[1] = 0.0f;
    amp[2] = 0.0f;
    amp[0] = lbl_803466C0[Experiment_GetGrade(NULL)];
    f32 s1 = (f32)sinf(1.5707964f * (0.63661975f * (6.2831855f * (*(f32*)(obj + 0x268) / period))));
    f32 phase = *(f32*)(obj + 0x268) + dt;
    f32 d1[3];
    d1[0] = amp[0] * s1;
    d1[1] = amp[1] * s1;
    d1[2] = amp[2] * s1;
    *(f32*)(obj + 0x268) = phase;
    f32 s2 = (f32)sinf(1.5707964f * (0.63661975f * (6.2831855f * (phase / period))));
    f32 d2[3];
    d2[0] = amp[0] * s2;
    d2[1] = amp[1] * s2;
    d2[2] = amp[2] * s2;
    f32 step[3];
    step[0] = d2[0] - d1[0];
    step[1] = d2[1] - d1[1];
    step[2] = d2[2] - d1[2];
    u8* def = *(u8**)(obj + 4);
    f32 pos[3];
    pos[0] = *(f32*)(def + 0x0) + step[0];
    pos[1] = *(f32*)(def + 0x4) + step[1];
    pos[2] = *(f32*)(def + 0x8) + step[2];
    u8* loc = FindLocator(kLocatorHeadPath);
    f32 turn = HeadFacingAngle(pos, loc);
    ApplyHeadTransform(obj, pos, turn);
    if (*(f32*)(obj + 0x268) >= period) {
        *(f32*)(obj + 0x268) = 0.0f;
        return 0;
    }
    return 1;
}
}

extern "C" {
void UIElement_AttachToParent(void* a, void* b);                        // 0x8019CAD4

void UIElement_SetVisibleFlag(u32 hash, u32 on);

extern u8 lbl_80357368[];                                  // string

extern f32 lbl_805FC9C0;
}

typedef void (*FnObjS32)(void* self, s32 a);

extern "C" {
void   Challenge_PlayStartVoice(void);                                        // 0x80021ECC

void   Challenge_StartTimer(u8* p, f32 v);                                // 0x800223F0

extern f32  lbl_805FCC88;

extern const char lbl_80357964[];   // format

extern const char lbl_80357978[];   // format
}

extern "C" void ChangeVacuumAnim(void);

extern u8 lbl_80357950[];

extern "C" {
// 0x80026658
void ShowCompletePuzzle(void) {
    u8* obj = (u8*)gSkullPuzzle;
    u8* arr;
    u8* elem;
    s32 i;
    u32 off;

    UIElement_AttachToParent(*(void**)(obj + 0xC8), *(void**)(obj + 0xC0));
    *(f32*)(*(u8**)(obj + 0xC8) + 0x70) = lbl_805FC9C0;
    off = 0;
    for (i = 0; i < 8; i++) {
        arr = *(u8**)((u8*)gSkullPuzzle + 0xB0);
        elem = *(u8**)(arr + off);
        UIElement_SetVisibleFlag(*(u32*)elem, 0);
        off += 0x48;
    }
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(obj + 0xC0)), 1);
    UIElement_SetVisibleFlag(*(u32*)(*(u8**)(obj + 0xC8)), 1);
    UIWidgetPlayAnimLoop(*(void**)(obj + 0xC8), StringHash((const char*)lbl_80357368), 0xA);
}
}

// Script-table registrations.
// 0x8002E370
extern "C" s32 RegisterCatchMinigameScriptFuncs(void) {
    return RegisterScriptFunc((const char*)((char*)lbl_80357950), 0x8F, (void*)&ChangeVacuumAnim);
}

extern "C" {
// 0x8002F8B8
// Starts the sewer intro: plays the stream sound, caches the TopSewerStream elements and,
// on first use, hides the UI bar and snapshots the position into +0xF4C..+0xF54.
void CatchMinigame_Start(u8* arg0) {
    Challenge_PlayStartVoice();
    *(s32*)(arg0 + 0xF78) = PlaySound(0x4DF67A7D, 0, 0, 0, 1, 0);
    void* sets = ScreenSetsCurrent(gScreenSets);
    if (*(s32*)(arg0 + 0x284) == 0 || *(s32*)(arg0 + 0x28C) == 0) {
        for (s32 i = 0; i < 2; i++) {
            char buf[0x20];
            SysSprintf(buf, lbl_80357964, i);
            *(void**)(arg0 + 0x284 + i * 4) = ScreenSetFindElement(sets, StringHash(buf));
            SysSprintf(buf, lbl_80357978, i);
            *(void**)(arg0 + 0x28C + i * 4) = ScreenSetFindElement(sets, StringHash(buf));
        }
    }
    Challenge_StartTimer(arg0, lbl_805FCC88);
    UIElement_SetVisibleFlag(0x0CAF9C6F, TRUE);
    *(void**)(arg0 + 0x280) = ScreenSetFindElement(sets, 0x65F41631);
    s32 fresh = 0;
    if (*(f32*)(arg0 + 0xF4C) == lbl_805FCC20 && *(f32*)(arg0 + 0xF50) == lbl_805FCC20 &&
        *(f32*)(arg0 + 0xF54) == lbl_805FCC20) {
        fresh = 1;
    }
    if (fresh) {
        u8* el = *(u8**)(arg0 + 0x280);
        *(f32*)(arg0 + 0xF4C) = *(f32*)(el + 0x68);
        *(f32*)(arg0 + 0xF50) = *(f32*)(el + 0x6C);
        *(f32*)(arg0 + 0xF54) = *(f32*)(el + 0x70);
        *(f32*)(arg0 + 0xF48) = *(f32*)(el + 0x74);
        *(f32*)(el + 0x74) = lbl_805FCC20;
        u8* obj = *(u8**)(arg0 + 0x280);
        ((FnObjS32)(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x18);
    }
}
}

extern "C" {
void    CameraSetFov(void* camera, f32 fov);                            // 0x801D8ACC

f64     fn_8033E8EC(f64 x);

extern u8  gCamera[];      // 0x8047C640 (camera)

extern f32 lbl_805FD5E0;        // 0x805FD5E0

extern f32 lbl_805FD5E4;        // 0x805FD5E4

extern f32 lbl_805FD5E8;        // 0x805FD5E8

extern f32 lbl_805FD5EC;        // 0x805FD5EC

void Challenge_PlayChatter2(void);                                   // 0x80023160

extern u8 lbl_803C4CC8[];           // 0x803C4CC8

extern u8 lbl_803C4D54[];           // 0x803C4D54

extern f32 lbl_805FC93C;  // 0x805FC93C (float constant)

extern f32 lbl_805FCBB0;  // 0x805FCBB0 (float constant)

extern f32 lbl_805FCBC0;  // 0x805FCBC0 (float constant)

void ResetCounter(void);
}

extern u8  lbl_80357504[];       // script name "CheckBugSound"

extern u8  lbl_80357514[];       // script name "ResetCounter"

extern "C" {
u32   MachineIsOn(void);

void  FieldRepairParticleOn(void);

void  FieldRepairParticleUpdate(void);

void  FieldRepairParticleOff(void);

void  PlayHealthRecoverySound(void);
}

extern "C++" u8* gFieldRepair;      // 0x805FAFD8: global digging/dirt-pile object pointer

extern void* gBugCatching;        // 0x805FAFC0 (bug-catching object)

extern "C" void Challenge_PlayChatter0(void);                    // 0x80022E10

extern "C" void Challenge_PlayChatter1(void);                    // 0x80022F28

extern u8* gDiggingChallenge;

extern "C" {
s32 CheckBugSound(void);  // 0x800291C8

s32 IsFull(void);  // 0x8002D54C

s32 IsNewlyFull(void);  // 0x8002D588

s32 IsSpinning(void);  // 0x8002D610

s32 NeedWheelSound(void);  // 0x8002D644
}

extern "C" void HighlightSelected(void);  // 0x8002D6D4

extern "C" {
s32 StoppedSpinning(void);  // 0x8002DDC0
}

// The next two start a chatter line when a count of the challenge object is even and above 1.
// 0x800258C0
extern "C" void GraveDigging_PlayChatter0(void) {
    s32 n = *(s32*)(gDiggingChallenge + 0xC4);
    if (n % 2 != 0) return;
    if (n <= 1) return;
    Challenge_PlayChatter0();
}  // lint:ok Challenge_PlayChatter0 is Challenge_PlayChatter0 in the asm

// 0x800258EC
extern "C" void GraveDigging_PlayChatter1(void) {
    s32 n = *(s32*)(gDiggingChallenge + 0xAF0);
    if (n % 2 != 0) return;
    if (n <= 1) return;
    Challenge_PlayChatter1();
}  // lint:ok Challenge_PlayChatter1 is Challenge_PlayChatter1 in the asm

extern "C" {
// 0x80025918
void GraveDigging_PlayChatter2(u8* arg0) {
    s32 mode;

    mode = (s32)*(f32*)(arg0 + 0x6C);
    if ((mode == 0xF && *(s32*)(arg0 + 0xE8) > 2 && *(u8*)(arg0 + 0xB10) == 0) ||
        (mode == 0x7 && *(s32*)(arg0 + 0xE8) > 1 && *(u8*)(arg0 + 0xB11) == 0)) {
        if (*(u8*)(arg0 + 0xB10) == 0) {
            *(u8*)(arg0 + 0xB10) = 1;
        } else {
            *(u8*)(arg0 + 0xB11) = 1;
        }
        Challenge_PlayChatter2();
    }
}

// 0x800259B8
void fn_800259B8(void) {
    u8* g = lbl_803C4CC8;
    *(f32*)(g + 0x0) = lbl_805FC928;
    *(f32*)(g + 0x4) = lbl_805FC93C;
    *(f32*)(g + 0x8) = lbl_805FC928;
}
}

// 0x8002896C
extern "C" void fn_8002896C(void) {
    fn_800222F0();
}

// 0x80029160
extern "C" void fn_80029160(void) {
    fn_800223EC();
}

// 0x80029168
extern "C" void fn_80029168(void) {
    fn_8002238C();
}

// 0x8002916C
extern "C" void fn_8002916C(void) {
    fn_80022390();
}

// 0x80029174
extern "C" void fn_80029174(void) {
    fn_800223D4();
}

// 0x80029178
extern "C" void fn_80029178(void) {
    fn_800223D8();
}

extern "C" {
// 0x8002917C
s32 RegisterBugCatchingScriptFuncs(void) {
    RegisterScriptFunc((const char*)lbl_80357504, 0x1D, (void*)CheckBugSound);
    return RegisterScriptFunc((const char*)lbl_80357514, 0x4E, (void*)ResetCounter);
}

// 0x800291C8
// Bug-catching sound/state step: tracks the deltas of two counters, plays a sound for a catch and
// returns a state code (0..3 from the first delta, 4 on a third consecutive tick, 5/6 on catches).
s32 CheckBugSound(void) {
    u8* g = (u8*)gBugCatching;
    *(u8*)(g + 0xfd) = 1;
    g = (u8*)gBugCatching;
    s32 c0 = *(s32*)(g + 0xec);
    s32 prev0 = *(s32*)(g + 0x114);
    s32 prev1 = *(s32*)(g + 0x118);
    s32 c1 = *(s32*)(g + 0xf0);
    s32 d0 = c0 - prev0;
    *(s32*)(g + 0x114) = c0;
    s32 d1 = c1 - prev1;
    g = (u8*)gBugCatching;
    *(s32*)(g + 0x118) = *(s32*)(g + 0xf0);
    if (d0 > 0 && d1 == 0) {
        g = (u8*)gBugCatching;
        *(s32*)(g + 0xf4) = *(s32*)(g + 0xf4) + 1;
        g = (u8*)gBugCatching;
        if (*(s32*)(g + 0xf4) > 2) {
            *(s32*)(g + 0xf4) = 0;
            return 4;
        }
    } else {
        *(s32*)((u8*)gBugCatching + 0xf4) = 0;
    }
    if (d1 == 1) {
        PlaySound(0xC1705E2Du, 0, 0, 0, 0, 0);
    } else if (d1 > 1) {
        PlaySound(0xC93756EAu, 0, 0, 0, 0, 0);
    }
    if (d1 <= 0) {
        if (d0 == 3) return 2;
        if (d0 > 3) return 3;
        if (d0 == 0) return 0;
        if (d0 > 0) return 1;
        return 3;
    }
    return (d1 == 1) ? 5 : 6;
}

// 0x8002D400
// Registers the script callbacks of this minigame (type 0x1D = query, 0x4E = action).
s32 RegisterMachineScriptFuncs(void) {
    RegisterScriptFunc("MachineIsOn", 0x1d, (void*)MachineIsOn);
    RegisterScriptFunc("IsFull", 0x1d, (void*)IsFull);
    RegisterScriptFunc("IsNewlyFull", 0x1d, (void*)IsNewlyFull);
    RegisterScriptFunc("IsSpinning", 0x1d, (void*)IsSpinning);
    RegisterScriptFunc("NeedWheelSound", 0x1d, (void*)NeedWheelSound);
    RegisterScriptFunc("StoppedSpinning", 0x1d, (void*)StoppedSpinning);
    RegisterScriptFunc("HighlightSelected", 0x4e, (void*)HighlightSelected);
    RegisterScriptFunc("FieldRepairParticleOn", 0x4e, (void*)FieldRepairParticleOn);
    RegisterScriptFunc("FieldRepairParticleUpdate", 0x4e, (void*)FieldRepairParticleUpdate);
    RegisterScriptFunc("FieldRepairParticleOff", 0x4e, (void*)FieldRepairParticleOff);
    return RegisterScriptFunc("PlayHealthRecoverySound", 0x4e, (void*)PlayHealthRecoverySound);
}

// 0x8002D54C
s32 IsFull(void) {
    u8* g = gFieldRepair;
    if (g == NULL) {
        return 0;
    }
    u8* e = g + *(s32*)(g + 0xA8) * 0x28;
    return *(f32*)(e + 0x108) >= lbl_805FCBC0;
}

// 0x8002D588
s32 IsNewlyFull(void) {
    u8* g = gFieldRepair;
    if (g == NULL) {
        return 0;
    }
    u8* e = g + *(s32*)(g + 0xA8) * 0x28;
    if (!(*(f32*)(e + 0x108) >= lbl_805FCBC0)) {
        return 0;
    }
    g = gFieldRepair;
    e = g + *(s32*)(g + 0xA8) * 0x28;
    if (*(u8*)(e + 0x110) != 0) {
        return 0;
    }
    *(u8*)(e + 0x110) = 1;
    return 1;
}

// 0x8002D610
s32 IsSpinning(void) {
    u8* g = gFieldRepair;
    if (g == NULL) {
        return 0;
    }
    f32 v = *(f32*)(g + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    return v > lbl_805FCBB0;
}

// 0x8002D644
s32 NeedWheelSound(void) {
    u8* g = gFieldRepair;
    if (g == NULL) {
        return 0;
    }
    s32 a = (s32)*(f32*)(g + 0x74);
    s32 b = (s32)*(f32*)(g + 0x6C);
    if (a == b) {
        return 0;
    }
    f32 v = *(f32*)(g + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    return v > lbl_805FCBB0;
}
}

// 0x8002D6D4
extern "C" void HighlightSelected(void) {}

extern "C" {
// 0x8002DDC0
s32 StoppedSpinning(void) {
    u8* obj = gFieldRepair;
    f32 v;

    if (obj == NULL) {
        return 0;
    }
    v = *(f32*)(obj + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    if (v > lbl_805FCBB0) {
        *(s32*)(obj + 0x90) = 1;
        return 0;
    }
    if (*(s32*)(obj + 0x90) != 0) {
        *(s32*)(obj + 0x90) = 0;
        return 1;
    }
    *(s32*)(obj + 0x90) = 0;
    return 0;
}

// 0x8002DE7C
void fn_8002DE7C(void) {
    u8* g = lbl_803C4D54;
    *(f32*)(g + 0x0) = lbl_805FCBB0;
    *(f32*)(g + 0x4) = lbl_805FCBC0;
    *(f32*)(g + 0x8) = lbl_805FCBB0;
}
}

// 0x800317A4
extern "C" void fn_800317A4(void) {
    fn_800222F0();
}

// 0x80031F0C
extern "C" void fn_80031F0C(void) {
    fn_80022390();
}

// 0x80031F10
extern "C" void fn_80031F10(void) {
    fn_800223D8();
}

// 0x80031F14
extern "C" void fn_80031F14(void) {
    fn_8002238C();
}

// 0x80031F18
extern "C" void fn_80031F18(void) {
    fn_800223D4();
}

// 0x80034388
extern "C" void fn_80034388(void) {
    fn_80022390();
}

// 0x800344B0
extern "C" void fn_800344B0(void) {
    fn_800223D8();
}

// 0x8003A09C
extern "C" void fn_8003A09C(void) {
    fn_80022390();
}

// 0x8003A268
extern "C" void fn_8003A268(void) {
    fn_800223D4();
}

// 0x8003A26C
extern "C" void fn_8003A26C(void) {
    fn_8002238C();
}

// 0x8003A270
extern "C" void fn_8003A270(void) {
    fn_800222F0();
}

// 0x8003A274
extern "C" void fn_8003A274(void) {
    fn_800223D8();
}

// 0x8006D248
extern "C" void fn_8006D248(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x268) = a4;
}

extern "C" {
// Sets the camera FOV from a vertical distance-style value.
// 0x8006FB68
void fn_8006FB68(u8* p, f32 v) {
    f32 r = (f32)fn_8033E8EC((f64)(lbl_805FD5E0 / v));
    CameraSetFov(gCamera, lbl_805FD5E8 * (lbl_805FD5EC * (lbl_805FD5E4 * r)));
}

// 0x801C79A4
// Records how many of the two slots at +0x28/+0x2C are in use (0..2), flags that slot, and stores the count at +0x24.
s32 fn_801C79A4(u8* p) {
    s32 n = 0;
    if (*(s32*)(p + 0x28) != -1) {
        n = 1;
        if (*(s32*)(p + 0x2C) != -1) n = 2;
    }
    *(s32*)(p + n * 4 + 0x28) = 1;
    *(s32*)(p + 0x24) = n;
    return n;
}
}

extern "C" {
extern u8 lbl_803C4CA8[];           // 0x803C4CA8

extern u8 lbl_803C4D80[];           // 0x803C4D80
}

// 0x8002327C
extern "C" void fn_8002327C(void) {}

// 0x80023280
extern "C" void fn_80023280(void) {}

extern "C" {
// 0x80023284
void fn_80023284(void) {
    u8* g = lbl_803C4CA8;
    *(f32*)(g + 0x0) = lbl_805FC8E0;
    *(f32*)(g + 0x4) = lbl_805FC8F4;
    *(f32*)(g + 0x8) = lbl_805FC8E0;
}

// 0x8003105C
void fn_8003105C(void) {
    u8* g = lbl_803C4D80;
    *(f32*)(g + 0x0) = lbl_805FCCD4;
    *(f32*)(g + 0x4) = lbl_805FCCE4;
    *(f32*)(g + 0x8) = lbl_805FCCD4;
}
}
