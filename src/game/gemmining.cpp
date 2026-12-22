#include <math.h>
#include "types.h"
#include "game/node_ref.h"
#include <stdint.h>
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* MemAllocSmall(u32 size);                                    // 0x801D41CC

u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028

u8* Gem_Delete(u8* p, s32 del);
}

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C (defined in world_alloc.cpp)

extern "C" {
extern u8 gWorldState[];             // 0x803E6D00

extern u8 gMiningChallengeMiningVtable[];

extern s32 gChallengeMusicHash;

extern u8* gGemMining;

extern f32  lbl_805FCD88;       // 0x805FCD88 (float constant)

extern f32  lbl_805FCD8C;       // 0x805FCD8C (float constant)

s32     fn_8019BC80(u8* arg0, u32 arg1);                        // 0x8019BC80

extern f32 lbl_805FCD90;            // 0x805FCD90 (float constant, 0.5)

extern f32 lbl_805FCD9C;            // 0x805FCD9C (float constant)

u8*   MotionRecognizers_GetList(void);                                                // 0x801B3308

void  PtrArray_Remove(u8* p, u8* key);                                      // 0x801B3378

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                                      // 0x801F6238

u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                                      // 0x801F94EC

void  operator_delete(void* p);                                         // 0x801D426C

u8*  Challenge_Delete(u8* p, s32 del);                                 // 0x800216B8

void fn_8032F358(void* obj, void* cb);                            // 0x8032F358
}

extern "C++" {
extern void* gScreenSets;
}

extern "C" {
void* ScreenSetsCurrent(void* sets);

void* ScreenSetFindElement(void* set, u32 hash);

u32   RandomU32(void);                                              // small_801Db.cpp

extern f32 lbl_805FCD08;   // 0x805FCD08 (float constant)

extern f32 lbl_805FCD20;   // 0x805FCD20 (float constant, RNG scale)

extern f32 lbl_805FCD24;   // 0x805FCD24 (float constant, 1.0f)
}

typedef void (*VFn2)(u8* obj, s32 a);                       // vtable slot: (obj, mask)

extern "C" {
u32 StringHash(const char* s);                                  // 0x801EB704

void* UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C

extern f32 lbl_8034756C[];          // 0x8034756C (gem kind weights)

extern f32 lbl_80347554[];          // 0x80347554

extern f32 lbl_80347560[];          // 0x80347560

extern s32 lbl_80347578[];          // 0x80347578

extern s32 lbl_80347584[];          // 0x80347584

extern s32 lbl_80347590[];          // 0x80347590

extern f32 lbl_8034759C[];          // 0x8034759C

extern f32 lbl_803475A8[];          // 0x803475A8

extern f32 lbl_803475B4[];          // 0x803475B4

extern s32 gTextureCycleCounters[];          // 0x803C4DC0 (per-kind texture cycle counters)

extern f32 lbl_805FCDA4;            // 0x805FCDA4 (2.3283064e-10f, 1/2^32)

s32 UIElement_AttachAnimPlayer(u8*, void*, s32);  // result unused here

extern const char lbl_80357D38[];

extern const char lbl_80357D44[];

extern f32 lbl_805FCD5C;     // 0x805FCD5C (2.0f)
}

extern "C++" void* gEventMgr;

extern u8 gScriptCtx[];

extern "C" {
void StopRumble(s32 chan);

void CatchMinigame_UpdateBase(void* g, f32 dt);

void CatchMinigame_UpdatePointer(void* g);

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);

void Pickaxe_ClassifyHit(u8* p);

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);    // 0x80209E70

s32   Pickaxe_UpdateSwingState(u8* p);                                        // 0x80032574

void  PtrListAddUnique(u8* p, u8* q);                                 // 0x801B3310

void* MemAllocCounted(s32 n);                                        // 0x801D40E0

u8*   ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                           // 0x801F61AC

void  MultidirectionalSpikeRecognizer_SetDirections(u8* p, const u8* src, s32 count);              // 0x801F85E4

void  fn_801F8F34(u8* p, f32 v);                                 // 0x801F8F34

void  fn_801F8FA0(u8* p, f32 v);                                 // 0x801F8FA0

void  DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                                 // 0x801F94B0

u8*   AudioListeners_Reset(u8* v);                                      // 0x80209814
}

extern f32 lbl_80347548[];       // 0x80347548 (3 floats)

extern s32 gPickaxePrevSwingState;         // 0x805FAFF4

extern void* gVoiceSfxHandle;       // 0x805FBBAC (voice SFX handle)

typedef void (*ElemVFn)(u8*, s32);

extern "C" {
void  GemMiningAddProgress(s32 arg0);                                 // 0x80031F84

extern const char lbl_80357D50[];   // 0x80357D50 "gem_falling"
}

extern "C++" s32   gScreenWidth;    // 0x805F9388

extern "C++" s32   gScreenHeight;   // 0x805F938C

typedef void (*SlotFn)(void* self, s32 a);   // virtual slot taking one int argument

extern "C" void Challenge_UpdateHints(u8*, f32);

extern "C" void Challenge_StopTimer(u8*);

extern "C" void Challenge_ClearResult(void);

extern "C" {
u8* Gem_Init(u8* p);  // 0x80032EDC

void* Pickaxe_Delete(u8* arg0, s32 del);  // 0x800324DC

void Gem_Spawn(u8* arg0);  // 0x80033870

void Pickaxe_Update(u8* p, f32 dt);  // 0x800328A0

void Gem_Update(u8* p, f32 dt);  // 0x800330E0

void Pickaxe_ClampPosition(u8* arg0, u8* arg1);  // 0x80032CFC

void Gem_Shake(u8* arg0);  // 0x80032FBC
}

extern "C" u8* Gem_GetShatterElement(u8* a3);  // 0x80034048

extern "C" {
void Pickaxe_FindTarget(u8* arg0);  // 0x80032A98

s32 Gem_RollKind(u8* arg0);  // 0x800339A8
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

// Picks the texture variant of one gem kind and initialises the gem record: x position,
// colour, size, animation and the screen element (cycling through three element hashes).
static void GemInit(u8* arg0, void* set, s32 idx, s32 cursor, const char* animName, u32 hashA, u32 hashB,
                    u32 hashC) {
    f32 lo = (f32)lbl_80347584[idx];
    f32 hi = (f32)lbl_80347590[idx];
    f32 a = lbl_80347554[idx];
    f32 b = lbl_80347560[idx];
    *(s32*)(arg0 + 0x0) = (s32)(lo + (hi - lo) * (lbl_805FCDA4 * (f32)RandomU32()));
    f32 t = lbl_805FCDA4 * (f32)RandomU32();
    *(f32*)(arg0 + 0x30) = lbl_8034759C[idx];
    *(f32*)(arg0 + 0x34) = lbl_803475A8[idx];
    *(f32*)(arg0 + 0x38) = lbl_803475B4[idx];
    *(s32*)(arg0 + 0x10) = lbl_80347578[idx];
    *(f32*)(arg0 + 0x28) = a + (b - a) * t;
    *(void**)(arg0 + 0x20) = UIAnim_FindByName(set, StringHash(animName));
    switch (gTextureCycleCounters[cursor]) {
    case 0:
        *(void**)(arg0 + 0x54) = ScreenSetFindElement(set, hashA);
        break;
    case 1:
        *(void**)(arg0 + 0x54) = ScreenSetFindElement(set, hashB);
        break;
    case 2:
        *(void**)(arg0 + 0x54) = ScreenSetFindElement(set, hashC);
        break;
    }
    gTextureCycleCounters[cursor] = (gTextureCycleCounters[cursor] + 1) % 3;
}

// Pointer-slot helpers for virtual calls that go through a sub-object stored at +0x138.
// Loads the sub-object at obj+0x138, then calls its slot at +0x2C with (obj, arg).
static void CallSub138Slot2C(u8* obj, s32 arg) {
    u8* sub = *(u8**)(obj + 0x138);
    ((void (*)(u8*, s32))(*(void**)(sub + 0x2C)))(obj, arg);
}

extern "C" {
// 0x800314F8
// Constructor of a controller object (hash 0x2FEE64A3): clears state, finds the zone object with
// name hash 0xBABF4579 and allocates an array of 0x60-byte elements (count at +0xA8).
u8* GemMining_Init(u8* p) {
    Challenge_Init(p, 3, 0x2FEE64A3);
    *(s32*)(p + 0x90) = 0;
    *(void**)(p + 4) = gMiningChallengeMiningVtable;
    *(u8*)(p + 0x94) = 0;
    *(s32*)(p + 0xAC) = 0;
    *(f32*)(p + 0xB0) = 0.0f;
    *(f32*)(p + 0xB4) = 0.0f;
    *(f32*)(p + 0xB8) = 0.0f;
    *(f32*)(p + 0xBC) = 0.0f;
    *(s32*)(p + 0xC0) = 0;
    *(u8*)(p + 0xC4) = 0;
    *(s32*)(p + 0xC8) = 0;
    *(s32*)(p + 0xCC) = 0;
    *(s32*)(p + 0xD0) = 0;
    *(f32*)(p + 0xD4) = 0.0f;
    *(f32*)(p + 0xD8) = 0.0f;
    *(s32*)(p + 0xDC) = 0;
    *(s32*)(p + 0xE0) = 0;
    *(s32*)(p + 0xE4) = 0;
    gGemMining = p;
    gChallengeMusicHash = 0x6D0FCFD5;
    *(s32*)(p + 0x98) = 0x1B;
    *(s32*)(p + 0x9C) = 0x28;
    *(s32*)(p + 0xA0) = 1;
    *(s32*)(p + 0xA4) = 1;
    *(s32*)(p + 0xA8) = 0x1B;
    FindZoneObj((u8**)(p + 0x90), 0xBABF4579u);
    s32 n = *(s32*)(p + 0xA8);
    *(void**)(p + 0xC0) = fn_8032F028(MemAllocSmall(n * 0x60 + 0x10), (void*)Gem_Init, (void*)Gem_Delete, 0x60, n);
    fn_80075264(p, 0x3D1);
    *(s32*)(p + 8) = 0x692;
    *(s32*)(p + 0xC) = 0x693;
    *(u32*)(p + 0x30) = 0x982A752Fu;
    *(u32*)(p + 0x34) = 0x01232495u;
    return p;
}

// 0x800316BC
// Deleting destructor for the sub-object: sets its vtable at +4, clears two counters, detaches
// the callbacks, then base dtor Challenge_Delete and frees if del > 0.
u8* GemMining_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        *(void**)(arg0 + 0x4) = gMiningChallengeMiningVtable;
        *(s32*)(arg0 + 0x90) = 0;
        *(s32*)(arg0 + 0xAC) = 0;
        fn_8032F358(*(u8**)(arg0 + 0xC0), (void*)Gem_Delete);
        Pickaxe_Delete(*(u8**)(arg0 + 0xCC), 1);
        Challenge_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x800317A0
extern "C" void GemMining_UpdateHints(u8* a3, f32 f1) {
    Challenge_UpdateHints(a3, f1);
}

extern "C" {
// 0x80031AA4
// Scatters entries of the table at +0xC0 (types 6/7 preferred): picks a random count and
// random start indices, then sets the timers at +0xD4/+0xD8.
void GemMining_ScatterGems(u8* arg0) {
    s32 var_r29 = 0;
    s32 count = (s32)(lbl_805FCD24 + (lbl_805FCD08 * (lbl_805FCD20 * (f32)RandomU32())));
    while (var_r29 < count) {
        s32 n = *(s32*)(arg0 + 0xA8);
        f32 f27 = (f32)(n - 1);
        u8* base = *(u8**)(arg0 + 0xC0);
        s32 var_r7 = 0;
        s32 idx = (s32)(lbl_805FCD08 + ((f27 - lbl_805FCD08) * (lbl_805FCD20 * (f32)RandomU32())));
        for (;;) {
            s32 t = *(s32*)(base + idx * 0x60 + 0x8);
            if (t == 7 || t == 6 || var_r7 >= 0x1B) break;
            var_r7 += 1;
            idx = (idx + 1) % *(s32*)(arg0 + 0xA8);
        }
        if (var_r7 < 0x1B) {
            Gem_Spawn(base + idx * 0x60);
        }
        var_r29 += 1;
    }
    *(f32*)(arg0 + 0xD4) = lbl_805FCD08;
    *(f32*)(arg0 + 0xD8) = lbl_805FCD24 + (lbl_805FCD08 * (lbl_805FCD20 * (f32)RandomU32()));
}

// 0x80031C68
// Per-frame update of the minigame object: refreshes the base/pointer state, fires the
// events for the current keyframe entries and advances the timer.
void GemMining_Update(u8* p, f32 dt) {
    s32 i;
    CatchMinigame_UpdatePointer(p);
    CatchMinigame_UpdateBase(p, dt);
    Pickaxe_Update(*(u8**)(p + 0xCC), dt);
    if (*(s32*)(*(u8**)(p + 0xCC) + 0x44) == 5) {
        EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0x3C98014Au, 0, 0, 1, 0);
    }

    for (i = 0; i < *(s32*)(p + 0xA8); i++) {
        u8* elem = *(u8**)(p + 0xC0) + i * 0x60;
        Gem_Update(elem, dt);
        s32 t = *(s32*)(elem + 0x8);
        if (t == 2) {
            *(s32*)(p + 0xE0) = 0;
            *(u8*)(p + 0xC4) = 1;
        } else if (t == 5) {
            *(s32*)(p + 0xE0) = *(s32*)(p + 0xE0) + 1;
            if (*(void**)(*(u8**)(p + 0xCC) + 0x14) == elem) {
                *(s32*)(p + 0xE4) = 0;
            }
        }
    }

    f32 timer = *(f32*)(p + 0xD4) + dt;
    *(f32*)(p + 0xD4) = timer;
    if (timer >= *(f32*)(p + 0xD8)) GemMining_ScatterGems(p);

    Pickaxe_ClassifyHit(*(u8**)(p + 0xCC));
    if (*(s32*)(p + 0xD0) >= *(s32*)(p + 0x9C)) {
        EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0xC608C842u, 0, 0, 1, 0);
    }
    if (*(f32*)(p + 0x6C) < lbl_805FCD08) {
        StopRumble(*(s32*)(gScriptCtx + 0x38));
        EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0x117741C3u, 0, 0, 1, 0);
    }

    // Three hooks stored directly in the object at +0x64, +0x60, +0x6C (called with p).
    {
        u8* q = *(u8**)(p + 0x4);
        void (*hook)(void*) = (void (*)(void*))(*(void**)(q + 0x64));
        hook(p);
        q = *(u8**)(p + 0x4);
        hook = (void (*)(void*))(*(void**)(q + 0x60));
        hook(p);
        q = *(u8**)(p + 0x4);
        hook = (void (*)(void*))(*(void**)(q + 0x6C));
        hook(p);
    }
}
}

// 0x80031F04
extern "C" void GemMining_StopTimer(u8* a3) {
    Challenge_StopTimer(a3);
}

// 0x80031F08
extern "C" void GemMining_ClearResult(void) {
    Challenge_ClearResult();
}

extern "C" {
// 0x80032208
// Constructor of the pickaxe object: stores its element and bounds (arg2/arg3 are the two corner
// points), sets up two sub-objects at +0x4C and +0x108 with an up-axis (0,-1,0), registers them,
// insets the bounds by 2, clamps the position and looks up the two hit/miss effect elements.
u8* Pickaxe_Init(u8* arg0, u8* arg1, f32* arg2, f32* arg3) {
    *(u8**)(arg0 + 0x0) = arg1;
    *(void**)(arg0 + 0xC) = NULL;
    *(void**)(arg0 + 0x10) = NULL;
    *(void**)(arg0 + 0x14) = NULL;
    *(void**)(arg0 + 0x18) = NULL;
    *(void**)(arg0 + 0x1C) = NULL;
    *(f32*)(arg0 + 0x20) = arg2[0];
    *(f32*)(arg0 + 0x24) = arg2[1];
    *(f32*)(arg0 + 0x28) = arg3[0];
    *(f32*)(arg0 + 0x2C) = arg3[1];
    *(u8*)(arg0 + 0x40) = 0;
    *(u8*)(arg0 + 0x41) = 1;
    *(s32*)(arg0 + 0x44) = 0;
    *(s32*)(arg0 + 0x48) = 1;
    s32 rumble = *(s32*)(gScriptCtx + 0x38);
    ScreenspacePositionDetector_Construct(arg0 + 0x4C, rumble);
    DirectionalSpikeRecognizer_Construct(arg0 + 0x108, *(s32*)(gScriptCtx + 0x38));
    // (the original has an empty loop over +0x58C..+0x598 here)
    *(void**)(arg0 + 0x598) = NULL;
    *(void**)(arg0 + 0x59C) = NULL;
    *(f32*)(arg0 + 0x5BC) = 0.0f;
    f32 ax = 0.0f;
    f32 ay = -1.0f;
    f32 az = 0.0f;
    f32 lenSq = az * az + (ax * ax + ay * ay);
    f32 nx, ny, nz;
    if (lenSq == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(lenSq);
        nx = ax * inv;
        ny = ay * inv;
        nz = az * inv;
    }
    *(f32*)(arg0 + 0x58C) = nx;
    *(f32*)(arg0 + 0x590) = ny;
    *(f32*)(arg0 + 0x594) = nz;
    *(s32*)(arg0 + 0x10C) = *(s32*)(gScriptCtx + 0x38);
    *(s32*)(arg0 + 0x1A0) = 1;
    MultidirectionalSpikeRecognizer_SetDirections(arg0 + 0x108, arg0 + 0x58C, 1);
    *(f32*)(arg0 + 0x19C) = 0.00001f;
    fn_801F8FA0(arg0 + 0x108, 0.0000001f);
    fn_801F8F34(arg0 + 0x108, 0.000001f);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x4C);
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x108);
    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x20) + 2.0f;
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x24) + 2.0f;
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x28) - 2.0f;
    *(f32*)(arg0 + 0x2C) = *(f32*)(arg0 + 0x2C) - 2.0f;
    Pickaxe_ClampPosition(arg0, *(u8**)arg0 + 0x68);
    u8* o = *(u8**)arg0;
    *(f32*)(o + 0x90) = lbl_80347548[0];
    *(f32*)(o + 0x94) = lbl_80347548[1];
    *(f32*)(o + 0x98) = lbl_80347548[2];
    o = *(u8**)arg0;
    *(f32*)(arg0 + 0x4) = *(f32*)(o + 0x68);
    *(f32*)(arg0 + 0x8) = *(f32*)(o + 0x6C);
    void* set = ScreenSetsCurrent(gScreenSets);
    *(void**)(arg0 + 0x598) = ScreenSetFindElement(set, 0x80F90F3Du);
    *(void**)(arg0 + 0x59C) = ScreenSetFindElement(set, 0x9F37CD7Eu);
    return arg0;
}

// 0x800324DC
// Deleting destructor: releases the two sub-objects at +0x4C and +0x108 through PtrArray_Remove and
// ScreenspacePositionDetector_Delete/DirectionalSpikeRecognizer_Delete, clears the state words, and frees the object when del > 0. Returns the object.
void* Pickaxe_Delete(u8* arg0, s32 del) {
    if (arg0 != NULL) {
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x4C);
        PtrArray_Remove(MotionRecognizers_GetList(), arg0 + 0x108);
        *(s32*)(arg0 + 0x18) = 0;
        *(s32*)(arg0 + 0x0) = 0;
        *(s32*)(arg0 + 0xC) = 0;
        *(s32*)(arg0 + 0x10) = 0;
        *(s32*)(arg0 + 0x14) = 0;
        DirectionalSpikeRecognizer_Delete(arg0 + 0x108, -1);
        ScreenspacePositionDetector_Delete(arg0 + 0x4C, -1);
        if (del > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

// 0x800325D8
// Per-frame update of the pickaxe: when Pickaxe_UpdateSwingState reports state 5 it plays the "axe_updown"
// animation on first entry, spawns the hit effect at the target (or the miss effect at the cursor
// if there is no hit) with its sound and rumble, and moves the pickaxe element to the cursor.
void Pickaxe_UpdateSwing(u8* arg0, f32 dt) {
    *(f32*)(arg0 + 0x5BC) = *(f32*)(arg0 + 0x5BC) + dt;
    if (*(u8*)(arg0 + 0x41) != 0) {
        gPickaxePrevSwingState = 0;
        *(u8*)(arg0 + 0x40) = 0;
    }
    s32 st = Pickaxe_UpdateSwingState(arg0);
    *(s32*)(arg0 + 0x44) = st;
    if (st == 5) {
        *(f32*)(arg0 + 0x5BC) = 0.0f;
        if (gPickaxePrevSwingState != st) {
            *(u8*)(arg0 + 0x40) = 0;
            u32 hash = StringHash("axe_updown");
            u8* o = *(u8**)arg0;
            if (*(s32*)(o + 0x10) != 0) fn_8019BC80(o, 1);
            UIElement_AttachAnimPlayer(*(u8**)arg0, (u8*)UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), hash), 0xA);
        }
        u8* target = *(u8**)(arg0 + 0x10);
        if (target != NULL && *(s32*)(target + 0x8) == 1) {
            *(u8**)(arg0 + 0x14) = target;
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0x7336F883u, 0, 0, 0, 0, 0);
            TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.2f, 4);
            Gem_Shake(*(u8**)(arg0 + 0x10));
            u8* t = *(u8**)(arg0 + 0x10);
            u8* fx = *(u8**)(arg0 + 0x598);
            f32 x = *(f32*)(t + 0x48);
            f32 y = *(f32*)(t + 0x4C);
            f32 z = *(f32*)(t + 0x50);
            *(f32*)(fx + 0x68) = x;
            *(f32*)(fx + 0x6C) = y;
            *(f32*)(fx + 0x70) = z;
            *(f32*)(*(u8**)(arg0 + 0x598) + 0x70) = 0.01f;
            fx = *(u8**)(arg0 + 0x598);
            (*(ElemVFn*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
        }
        u8* anim = NULL;
        if (*(u8**)(arg0 + 0x10) != NULL) anim = Gem_GetShatterElement(*(u8**)(arg0 + 0x10));
        if (anim == NULL) {
            anim = (u8*)UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), 0xBB143141u);
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(0xB31D9C02u, 0, 0, 0, 0, 0);
            f32 cy = *(f32*)(arg0 + 0x8);
            f32 cx = *(f32*)(arg0 + 0x4);
            u8* fx = *(u8**)(arg0 + 0x59C);
            *(f32*)(fx + 0x68) = cx;
            *(f32*)(fx + 0x6C) = cy;
            *(f32*)(fx + 0x70) = 0.01f;
            fx = *(u8**)(arg0 + 0x59C);
            (*(ElemVFn*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
        }
        u8* pick = *(u8**)(arg0 + 0xC);
        f32 py = *(f32*)(arg0 + 0x8);
        f32 pz = *(f32*)(pick + 0x70);
        f32 px = *(f32*)(arg0 + 0x4);
        *(f32*)(pick + 0x68) = px;
        *(f32*)(pick + 0x6C) = py;
        *(f32*)(pick + 0x70) = pz;
        pick = *(u8**)(arg0 + 0xC);
        if (*(s32*)(pick + 0x10) != 0) fn_8019BC80(pick, 1);
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0xC), anim, 0xA);
        *(u8*)(arg0 + 0x41) = 1;
        *(s32*)(arg0 + 0x44) = 4;
    }
    gPickaxePrevSwingState = *(s32*)(arg0 + 0x44);
}

// 0x800328A0
// Per-frame update: projects the world position (+0xDC..+0xE4) to screen space and, if it moved
// 5 or more pixels from the cached screen position (+4/+8), pushes it to Pickaxe_ClampPosition; then runs
// the two sub-updates and sends slot 0x2C (arg 0x1A) to the object at +0.
void Pickaxe_Update(u8* p, f32 dt) {
    f32 sp68[3];
    f32 halfH = 0.5f * (f32)gScreenHeight;
    f32 halfW = 0.5f * (f32)gScreenWidth;
    f32 a = *(f32*)(p + 0xFC) * *(f32*)(p + 0xDC);
    f32 b = *(f32*)(p + 0x100) * *(f32*)(p + 0xE0);
    f32 sx = halfW + halfW * a;
    f32 sy = halfH + halfH * b;
    f32 dist = fabsf(sx - *(f32*)(p + 0x4)) + fabsf(sy - *(f32*)(p + 0x8));
    if (!(dist < 5.0f)) {
        sp68[0] = sx;
        sp68[1] = sy;
        sp68[2] = *(f32*)(*(u8**)p + 0x70);
        Pickaxe_ClampPosition(p, (u8*)sp68);
    }
    Pickaxe_FindTarget(p);
    Pickaxe_UpdateSwing(p, dt);
    u8* obj = *(u8**)p;
    (*(SlotFn*)(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A);
}

// 0x80032A98
// Picks, among the entries (0x60 bytes each, count at +0x1C, array at +0x18), the one whose
// ground distance to the cursor (+4/+8) is smallest and stores it at +0x10; clears +0x10 again
// if that distance is not within 50 * (entry +0x24 / +0x28).
void Pickaxe_FindTarget(u8* arg0) {
    *(void**)(arg0 + 0x10) = NULL;
    u8* e = *(u8**)(arg0 + 0x18);
    f32 x = *(f32*)(arg0 + 0x4);
    f32 z = *(f32*)(arg0 + 0x8);
    f32 dx = *(f32*)(e + 0x48) - x;
    f32 dz = *(f32*)(e + 0x4C) - z;
    f32 dy = *(f32*)(e + 0x50) - *(f32*)(e + 0x50);
    f32 lenSq = dy * dy + (dx * dx + dz * dz);
    f32 best;
    if (lenSq <= 0.0f) {
        best = 0.0f;
    } else {
        best = lenSq * (1.0f / sqrtf(lenSq));
    }
    *(u8**)(arg0 + 0x10) = e;
    s32 i = 1;
    s32 off = 0x60;
    while (i < *(s32*)(arg0 + 0x1C)) {
        u8* c = *(u8**)(arg0 + 0x18) + off;
        f32 cx = *(f32*)(arg0 + 0x4);
        f32 cz = *(f32*)(arg0 + 0x8);
        f32 ex = *(f32*)(c + 0x48) - cx;
        f32 ez = *(f32*)(c + 0x4C) - cz;
        f32 ey = *(f32*)(c + 0x50) - *(f32*)(c + 0x50);
        f32 lsq = ey * ey + (ex * ex + ez * ez);
        f32 len;
        if (lsq <= 0.0f) {
            len = 0.0f;
        } else {
            len = lsq * (1.0f / sqrtf(lsq));
        }
        if (best > len) {
            // the original recomputes the same distance here
            best = len;
            *(u8**)(arg0 + 0x10) = c;
        }
        off += 0x60;
        i += 1;
    }
    u8* sel = *(u8**)(arg0 + 0x10);
    f32 ratio = 0.0f;
    f32 den = *(f32*)(sel + 0x28);
    if (den != 0.0f) ratio = *(f32*)(sel + 0x24) / den;
    f32 limit = 5.0f * 10.0f * ratio;
    if (!(best <= limit)) *(void**)(arg0 + 0x10) = NULL;
}

// 0x80032CFC
// Clamps the float rectangle stored in arg0 against the values in arg1, derives the
// 4 bounds (+/-2 margin) and writes the position of the owner object at +0x68/+0x6C.
void Pickaxe_ClampPosition(u8* arg0, u8* arg1) {
    u8* obj = *(u8**)(arg0 + 0x0);
    f32 sp8 = *(f32*)(obj + 0x68) - *(f32*)(arg0 + 0x4);
    f32 f3 = *(f32*)(arg1 + 0x0);
    f32 f4 = *(f32*)(arg0 + 0x20);
    *(f32*)(arg0 + 0x4) = f3;
    f32 spC = *(f32*)(obj + 0x6C) - *(f32*)(arg0 + 0x8);
    *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x4);
    if (f3 >= f4) {
        f4 = f3;
    }
    *(f32*)(arg0 + 0x4) = f4;
    f32 f1 = *(f32*)(arg0 + 0x28);
    if (!(f4 > f1)) {
        f1 = f4;
    }
    *(f32*)(arg0 + 0x4) = f1;
    f32 f2 = *(f32*)(arg0 + 0x24);
    f32 h = *(f32*)(arg0 + 0x8);
    if (h >= f2) {
        f2 = h;
    }
    *(f32*)(arg0 + 0x8) = f2;
    f32 g1 = *(f32*)(arg0 + 0x2C);
    if (!(f2 > g1)) {
        g1 = f2;
    }
    *(f32*)(arg0 + 0x8) = g1;
    f32 c = lbl_805FCD5C;
    f32 x = *(f32*)(arg0 + 0x4);
    *(f32*)(arg0 + 0x30) = x - c;
    *(f32*)(arg0 + 0x34) = g1 - c;
    *(f32*)(arg0 + 0x38) = c + x;
    *(f32*)(arg0 + 0x3C) = c + g1;
    if (*(u8*)(arg0 + 0x40) != 0) {
        *(f32*)(obj + 0x68) = x + sp8;
        *(f32*)(obj + 0x6C) = g1 + spC;
    } else {
        *(f32*)(obj + 0x68) = x;
        *(f32*)(obj + 0x6C) = g1;
    }
    CallSub138Slot2C(obj, 0x1A);
}
}

// 0x80032EB0
extern "C" void Pickaxe_SetGems(u8* a3, s32 a4, s32 a5) {
    *(s32*)(a3 + 0x18) = a5;
    *(s32*)(a3 + 0x1C) = a4;
}

extern "C" {
// 0x80032EDC
u8* Gem_Init(u8* p) {
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0x8) = 7;
    *(s32*)(p + 0xC) = 3;
    *(s32*)(p + 0x10) = 1;
    *(s32*)(p + 0x14) = 0;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1C) = 0;
    *(s32*)(p + 0x20) = 0;
    *(f32*)(p + 0x24) = lbl_805FCD88;
    *(f32*)(p + 0x28) = lbl_805FCD88;
    *(f32*)(p + 0x30) = lbl_805FCD88;
    *(f32*)(p + 0x34) = lbl_805FCD88;
    *(f32*)(p + 0x38) = lbl_805FCD88;
    *(s32*)(p + 0x54) = 0;
    *(s32*)(p + 0x58) = 0;
    *(u8*)(p + 0x5C) = 0;
    *(u8*)(p + 0x5D) = 0;
    *(f32*)(p + 0x3C) = lbl_805FCD88;
    *(f32*)(p + 0x40) = lbl_805FCD88;
    *(f32*)(p + 0x44) = lbl_805FCD88;
    *(f32*)(p + 0x48) = lbl_805FCD88;
    *(f32*)(p + 0x4C) = lbl_805FCD88;
    *(f32*)(p + 0x50) = lbl_805FCD88;
    *(f32*)(p + 0x2C) = lbl_805FCD8C;
    return p;
}

// 0x80032FBC
// Advances the sequence counter at +4. While the mode at +8 is 1, re-triggers the gem shake
// animation on the object at +0x18: the first step uses clip A, later steps clip B.
void Gem_Shake(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0x4) + 1;
    *(s32*)(arg0 + 0x4) = count;
    if (*(s32*)(arg0 + 0x8) == 1) {
        const char* clip = (count < 2) ? lbl_80357D38 : lbl_80357D44;
        u32 hash = StringHash(clip);
        u8* obj = *(u8**)(arg0 + 0x18);
        if (*(s32*)(obj + 0x10) != 0) fn_8019BC80(obj, 1);
        void* set = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), hash);
        obj = *(u8**)(arg0 + 0x18);
        (*(void (**)(void*, s32))(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A);
        UIElement_AttachAnimPlayer(*(u8**)(arg0 + 0x18), set, 0xA);
    }
}

// 0x800330E0
// State machine of the "gem falling" effect (state at +8, 0..7); dt is the frame time.
//  0: arm the flag at +0x5D, go to 1.
//  1: tick the timer (+0x24 / +0x28), place and scale the gem object (+0x18) along the path,
//     swap the effect object at +0x14, and when the counter (+4) reaches the limit (+0) play
//     the sound and go to 2 (past the timer: go to 5 first).
//  2: start the "gem_falling" animation on the gem object, go to 7.
//  3: go to 7.   4: nothing.
//  5: copy the gem transform to the object at +0x1C and +0x54, play a sound, go to 6.
//  6: count down +0x2C, then park the object at +0x1C off screen and go to 7.
//  7: once the gem fell below 398 or is gone, hide it, add +0x10 to the progress and go to 3.
void Gem_Update(u8* p, f32 dt) {
    u32 state = *(u32*)(p + 0x8);
    if (state > 7) return;
    switch (state) {
    case 0:
        *(u8*)(p + 0x5D) = 1;
        *(s32*)(p + 0x8) = 1;
        return;
    case 1: {
        f32 t = *(f32*)(p + 0x24) + dt;
        f32 dur = *(f32*)(p + 0x28);
        *(f32*)(p + 0x24) = t;
        if (t > dur) {
            *(s32*)(p + 0x8) = 5;
        } else {
            f32 s = 0.5f + *(f32*)(p + 0x30) * (t / dur);
            f32 vx = *(f32*)(p + 0x3C) * s;
            f32 vy = *(f32*)(p + 0x40) * s;
            f32 vz = *(f32*)(p + 0x44) * s;
            u8* g = *(u8**)(p + 0x18);
            if (g != NULL) {
                *(f32*)(g + 0x68) = *(f32*)(p + 0x48);
                *(f32*)(g + 0x6C) = *(f32*)(p + 0x4C);
                *(f32*)(g + 0x70) = *(f32*)(p + 0x50);
                g = *(u8**)(p + 0x18);
                *(f32*)(g + 0x74) = vx;
                *(f32*)(g + 0x78) = vy;
                *(f32*)(g + 0x7C) = vz;
                g = *(u8**)(p + 0x18);
                (*(SlotFn*)(*(u8**)(g + 0x138) + 0x2C))(g, 0x38);
                g = *(u8**)(p + 0x18);
                f32 zero = 0.0f;
                f32 rx = *(f32*)(g + 0x90) + zero;
                f32 ry = *(f32*)(g + 0x94) + zero;
                f32 rz = *(f32*)(g + 0x98) + 0.017453292f * *(f32*)(p + 0x38);
                *(f32*)(g + 0x90) = rx;
                *(f32*)(g + 0x94) = ry;
                *(f32*)(g + 0x98) = rz;
                if (*(u8*)(p + 0x5D) != 0) {
                    g = *(u8**)(p + 0x18);
                    u8* q = *(u8**)(p + 0x58);
                    *(f32*)(q + 0x68) = *(f32*)(g + 0x68);
                    *(f32*)(q + 0x6C) = *(f32*)(g + 0x6C);
                    *(f32*)(q + 0x70) = *(f32*)(g + 0x70);
                    q = *(u8**)(p + 0x58);
                    *(f32*)(q + 0x70) = 0.01f;
                    q = *(u8**)(p + 0x58);
                    (*(SlotFn*)(*(u8**)(q + 0x138) + 0x2C))(q, 0x1A);
                    *(u8*)(p + 0x5D) = 0;
                }
            }
            u8* old = *(u8**)(p + 0x14);
            u8* cur = *(u8**)(p + 0x18);
            if (old != NULL) (*(SlotFn*)(*(u8**)(old + 0x138) + 0x30))(old, 2);
            *(u8**)(p + 0x14) = cur;
            if (cur != NULL) (*(SlotFn*)(*(u8**)(cur + 0x138) + 0x2C))(cur, 2);
        }
        if (*(s32*)(p + 0x4) < *(s32*)(p + 0x0)) return;
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x961CE754u, 0, 0, 0, 0, 0);
        u8* fx = *(u8**)(p + 0x14);
        *(s32*)(p + 0x8) = 2;
        if (fx != NULL) (*(SlotFn*)(*(u8**)(fx + 0x138) + 0x30))(fx, 2);
        *(u8**)(p + 0x14) = NULL;
        return;
    }
    case 2: {
        *(u8*)(p + 0x5C) = 1;
        u32 hash = StringHash(lbl_80357D50);
        u8* g = *(u8**)(p + 0x18);
        if (*(s32*)(g + 0x10) != 0) fn_8019BC80(g, 1);
        void* anim = UIAnim_FindByName(ScreenSetsCurrent(gScreenSets), hash);
        g = *(u8**)(p + 0x18);
        (*(SlotFn*)(*(u8**)(g + 0x138) + 0x2C))(g, 0x1A);
        UIElement_AttachAnimPlayer(*(u8**)(p + 0x18), (u8*)anim, 10);
        *(s32*)(p + 0x8) = 7;
        return;
    }
    case 3:
        *(s32*)(p + 0x8) = 7;
        return;
    case 4:
        return;
    case 5: {
        u8* q = *(u8**)(p + 0x1C);
        if (q != NULL) {
            u8* g = *(u8**)(p + 0x18);
            f32 one = 1.0f;
            f32 w = *(f32*)(g + 0x8C);
            *(f32*)(q + 0x80) = one;
            *(f32*)(q + 0x84) = one;
            *(f32*)(q + 0x88) = one;
            *(f32*)(q + 0x8C) = w;
            g = *(u8**)(p + 0x18);
            q = *(u8**)(p + 0x1C);
            *(f32*)(q + 0x68) = *(f32*)(g + 0x68);
            *(f32*)(q + 0x6C) = *(f32*)(g + 0x6C);
            *(f32*)(q + 0x70) = *(f32*)(g + 0x70);
            g = *(u8**)(p + 0x18);
            q = *(u8**)(p + 0x1C);
            *(f32*)(q + 0x74) = *(f32*)(g + 0x74);
            *(f32*)(q + 0x78) = *(f32*)(g + 0x78);
            *(f32*)(q + 0x7C) = *(f32*)(g + 0x7C);
            q = *(u8**)(p + 0x1C);
            (*(SlotFn*)(*(u8**)(q + 0x138) + 0x2C))(q, 0x1A);
            g = *(u8**)(p + 0x18);
            u8* r = *(u8**)(p + 0x54);
            *(f32*)(r + 0x68) = *(f32*)(g + 0x68);
            *(f32*)(r + 0x6C) = *(f32*)(g + 0x6C);
            *(f32*)(r + 0x70) = *(f32*)(g + 0x70);
            r = *(u8**)(p + 0x54);
            *(f32*)(r + 0x70) = 0.01f;
            r = *(u8**)(p + 0x54);
            (*(SlotFn*)(*(u8**)(r + 0x138) + 0x2C))(r, 0x1A);
            q = *(u8**)(p + 0x1C);
            if (*(s32*)(q + 0x10) != 0) fn_8019BC80(q, 1);
        }
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        PlaySound(0x22102C0Eu, 0, 0, 0, 0, 0);
        *(s32*)(p + 0x8) = 6;
        return;
    }
    case 6: {
        u8* fx = *(u8**)(p + 0x14);
        if (fx != NULL) (*(SlotFn*)(*(u8**)(fx + 0x138) + 0x30))(fx, 2);
        *(u8**)(p + 0x14) = NULL;
        f32 t = *(f32*)(p + 0x2C);
        if (t <= 0.0f) {
            u8* q = *(u8**)(p + 0x1C);
            *(f32*)(q + 0x68) = -1000.0f;
            *(f32*)(q + 0x6C) = -1000.0f;
            *(f32*)(q + 0x70) = 0.0f;
            q = *(u8**)(p + 0x1C);
            (*(SlotFn*)(*(u8**)(q + 0x138) + 0x2C))(q, 0x1A);
            *(s32*)(p + 0x8) = 7;
            *(f32*)(p + 0x2C) = 1.0f;
        } else {
            *(f32*)(p + 0x2C) = t - dt;
        }
        return;
    }
    case 7: {
        u8* fx = *(u8**)(p + 0x14);
        if (fx != NULL) (*(SlotFn*)(*(u8**)(fx + 0x138) + 0x30))(fx, 2);
        *(u8**)(p + 0x14) = NULL;
        if (*(u8*)(p + 0x5C) == 0) return;
        u8* g = *(u8**)(p + 0x18);
        if (!(*(f32*)(g + 0x6C) > 398.0f) && *(s32*)(g + 0x10) != 0) return;
        (*(SlotFn*)(*(u8**)(g + 0x138) + 0x30))(g, 0x1A);
        *(u8*)(p + 0x5C) = 0;
        GemMiningAddProgress(*(s32*)(p + 0x10));
        *(s32*)(p + 0x8) = 3;
        fn_8019BC80(*(u8**)(p + 0x18), 1);
        return;
    }
    }
}

// 0x800336DC
// Sets up the two HUD element pairs from arg1/arg2 and re-sends their positions.
void Gem_SetElements(u8* arg0, u8* arg1, u8* arg2) {
    *(u8**)(arg0 + 0x18) = arg1;
    *(s32*)(arg0 + 0x14) = 0;
    *(u8**)(arg0 + 0x1C) = arg2;
    *(void**)(arg0 + 0x58) = ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), 0x0A23635FU);
    if (arg1 != NULL) {
        *(s32*)(arg0 + 0x8) = 0;
        *(f32*)(arg0 + 0x3C) = *(f32*)(arg1 + 0x74);
        *(f32*)(arg0 + 0x40) = *(f32*)(arg1 + 0x78);
        *(f32*)(arg0 + 0x44) = *(f32*)(arg1 + 0x7C);
        *(f32*)(arg0 + 0x48) = *(f32*)(arg1 + 0x68);
        *(f32*)(arg0 + 0x4C) = *(f32*)(arg1 + 0x6C);
        *(f32*)(arg0 + 0x50) = *(f32*)(arg1 + 0x70);
        *(f32*)(arg2 + 0x68) = *(f32*)(arg1 + 0x68);
        *(f32*)(arg2 + 0x6C) = *(f32*)(arg1 + 0x6C);
        *(f32*)(arg2 + 0x70) = *(f32*)(arg1 + 0x70);
        (*(void (**)(void*, s32))(*(u8**)(arg1 + 0x138) + 0x30))(arg1, 2);
        (*(void (**)(void*, s32))(*(u8**)(arg2 + 0x138) + 0x30))(arg2, 2);
        *(f32*)(arg1 + 0x68) = lbl_805FCD9C;
        *(f32*)(arg1 + 0x6C) = lbl_805FCD9C;
        *(f32*)(arg1 + 0x70) = lbl_805FCD88;
        (*(void (**)(void*, s32))(*(u8**)(arg1 + 0x138) + 0x2C))(arg1, 0x38);
        if (arg2 != NULL) {
            *(f32*)(arg2 + 0x68) = lbl_805FCD9C;
            *(f32*)(arg2 + 0x6C) = lbl_805FCD9C;
            *(f32*)(arg2 + 0x70) = lbl_805FCD88;
            (*(void (**)(void*, s32))(*(u8**)(arg2 + 0x138) + 0x2C))(arg2, 0x38);
        }
        (*(void (**)(void*, s32))(*(u8**)(arg1 + 0x138) + 0x2C))(arg1, 0x38);
        (*(void (**)(void*, s32))(*(u8**)(arg2 + 0x138) + 0x2C))(arg2, 0x38);
    }
}

// 0x80033870
// Per-frame update: clears +0x4/+0x8 and sets +0x24; if the object at +0x18 exists, sets its
// fields, calls vfunc 0x2C of its sub-object, then copies the scaled extents to +0x74..+0x7C.
void Gem_Spawn(u8* arg0) {
    *(s32*)(arg0 + 0x8) = 0;
    *(f32*)(arg0 + 0x24) = lbl_805FCD88;
    *(s32*)(arg0 + 0x4) = 0;
    u8* obj = *(u8**)(arg0 + 0x18);
    if (obj == NULL) {
        return;
    }
    *(f32*)(obj + 0x68) = lbl_805FCD9C;
    *(f32*)(obj + 0x6C) = lbl_805FCD9C;
    *(f32*)(obj + 0x70) = lbl_805FCD88;
    // Call through the function pointer at +0x2C of the object stored at obj+0x138 (f1 is left live).
    ((void (*)(u8*, s32))(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 0x38);
    obj = *(u8**)(arg0 + 0x18);
    if (*(s32*)(obj + 0x10) != 0) {
        fn_8019BC80(obj, 1);
    }
    s32 w = Gem_RollKind(arg0);
    *(s32*)(arg0 + 0xC) = w;
    f32 c = lbl_805FCD90;
    f32 fx = *(f32*)(arg0 + 0x3C) * c;
    f32 fy = *(f32*)(arg0 + 0x40) * c;
    f32 fz = *(f32*)(arg0 + 0x44) * c;
    u8* o = *(u8**)(arg0 + 0x18);
    *(f32*)(o + 0x74) = fx;
    *(f32*)(o + 0x78) = fy;
    *(f32*)(o + 0x7C) = fz;
}

// 0x800339A8
// Spawns a gem: rolls its kind from the weights table (0, 1 or 2), initialises the record for that
// kind and sets the gem / shatter textures on the two attached images. Returns the kind.
s32 Gem_RollKind(u8* arg0) {
    s32 kind;
    f32 roll = lbl_805FCD88 + lbl_805FCD8C * (lbl_805FCDA4 * (f32)RandomU32());
    if (roll < lbl_8034756C[2]) {
        kind = 0;
    } else if (roll < lbl_8034756C[2] + lbl_8034756C[1]) {
        kind = 1;
    } else {
        kind = 2;
    }
    void* set = ScreenSetsCurrent(gScreenSets);
    switch (kind) {
    case 0:
        GemInit(arg0, set, 2, 0, "MiningSpray_BlueAnimation", 0xC8E2F6DAu, 0xBFE5C64Cu, 0x26EC97F6u);
        break;
    case 1:
        GemInit(arg0, set, 1, 1, "MiningSpray_RedAnimation", 0x94531DEEu, 0xE3542D78u, 0x7A5D7CC2u);
        break;
    case 2:
        GemInit(arg0, set, 0, 2, "MiningSpray_GreenAnimation", 0x1342433Au, 0x644573ACu, 0xFD4C2216u);
        break;
    }
    if (*(u8**)(arg0 + 0x18) != NULL && *(u8**)(arg0 + 0x1C) != NULL) {
        u8* o = *(u8**)(arg0 + 0x18);
        UIImage_SetTexture((u32)(uintptr_t) * (void**)o,  // lint:ok header takes u32
                           (BOOL)UITextureList_GetTexture(StringHash("GemTextureList"), kind));
        o = *(u8**)(arg0 + 0x18);
        (*(VFn2*)(*(u8**)(o + 0x138) + 0x30))(o, 2);
        o = *(u8**)(arg0 + 0x1C);
        UIImage_SetTexture((u32)(uintptr_t) * (void**)o,  // lint:ok header takes u32
                           (BOOL)UITextureList_GetTexture(StringHash("ShatterTextureList"), kind));
        o = *(u8**)(arg0 + 0x1C);
        (*(VFn2*)(*(u8**)(o + 0x138) + 0x30))(o, 2);
    }
    return kind;
}
}

// 0x80034048
// The pointer at +0x20 when the word at +0x8 is 1, else null.
extern "C" u8* Gem_GetShatterElement(u8* a3) {
    u8* r = 0;
    if (*(s32*)(a3 + 0x8) == 1) {
        r = *(u8**)(a3 + 0x20);
    }
    return r;
}

extern "C" {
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
// 0x80031F84
// Adds delta to the global progress counter (+0xD0), recomputes the clamped fraction (+0xB0 scaled
// by progress over +0x9C) into the object at +0xAC, pushes its position (+0xB4..+0xBC) there,
// calls its show slot, bumps the event counter and plays the chime.
void GemMiningAddProgress(s32 arg0) {
    u8* g = *(u8**)((u8*)&gGemMining);
    *(s32*)(g + 0xD0) += arg0;
    f32 b0 = *(f32*)(g + 0xB0);
    f32 frac = (b0 * (f32)*(s32*)(g + 0xD0)) / (f32)*(s32*)(g + 0x9C);
    if (!(frac < b0)) frac = b0;
    *(f32*)(*(u8**)(g + 0xAC) + 0x74) = frac;
    f32 x = *(f32*)(g + 0xB4);
    f32 y = *(f32*)(g + 0xB8);
    f32 z = *(f32*)(g + 0xBC);
    u8* obj = *(u8**)(g + 0xAC);
    *(f32*)(obj + 0x68) = x;
    *(f32*)(obj + 0x6C) = y;
    *(f32*)(obj + 0x70) = z;
    obj = *(u8**)(g + 0xAC);
    (*(void (**)(void*, s32, f32, f32))(*(u8**)(obj + 0x138) + 0x2C))(obj, 0x1A, y, x);
    *(s32*)(g + 0xE4) += 1;
    EnsureVoiceSfxHandle();
    PlaySound(0x11550A70u, 0, 0, 0, 0, 0);
}
}

extern "C" {
extern u8 lbl_803C4DA0[];           // 0x803C4DA0

// Float vectors (bss).
extern f32 lbl_803C4DCC[3];
}

extern "C" {
// 0x800321E8
void fn_800321E8(void) {
    u8* g = lbl_803C4DA0;
    *(f32*)(g + 0x0) = lbl_805FCD08;
    *(f32*)(g + 0x4) = lbl_805FCD24;
    *(f32*)(g + 0x8) = lbl_805FCD08;
}

// 0x80034064
// Sets the vector at lbl_803C4DCC to (c0, c1, c0).
void fn_80034064(void) {
    lbl_803C4DCC[0] = lbl_805FCD88;
    lbl_803C4DCC[1] = lbl_805FCD8C;
    lbl_803C4DCC[2] = lbl_805FCD88;
}
}
