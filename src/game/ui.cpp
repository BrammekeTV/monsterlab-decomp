#include "types.h"
#include "engine/engine.h"
#include "engine/math.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "revolution.h"
#include <math.h>
#include "game/part.h"
#include "engine/rend.h"
#include "game/fp_convert.h"
#include "engine/view.h"
#include "game/character.h"
#include "game/node_ref.h"
#include <stddef.h>
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char gUIStringBlock[];          // 0x80381868 (string block)

void  UIAnimTrack_GetValue(u8* out, u8* key);                     // 0x801AA760 (leaf)

extern const char lbl_80383850[];                        // 0x80383850 (string)

extern f32 lbl_805FFBB0;                                 // 0x805FFBB0

extern f32 lbl_805FFBB4;                                 // 0x805FFBB4

typedef s32  (*NodeFn)(u8* node, u8* entry);

void  CameraSetMatrix(void* camera, const f32 mtx[3][4]);          // signature from draft

void  UIView_BeginFrame(u8* p);                                           // 0x80009840

void  View_ProjectPointRatios(f32* out, void* a, s32 b);                        // 0x8016F854 (signature guessed)

extern s32 gScreenHeight;         // 0x805F938C

extern s32 gScreenWidth;          // 0x805F9388

extern u8 gScriptCtx[];         // 0x803C4298 (+4: camera object with vtable)

extern u8 gCamera[];         // 0x8047C640

extern void* gCurrentCamera;        // 0x805FB5F8

void   GameLog(int level, int category, const char* fmt, ...);   // 0x8000B2F0

void*  ScreenSet_FindScreen(void* set, u32 hash);                         // 0x80198E68

extern u8   gLogTextBuffer[];          // 0x80412F90 (log text buffer)

void*       FontDrawText(u8* a0, s32 a1, u8* a2, u32 a3, u32 a4, u32* a5, u32 a6, s32 a7,
                        f32 f1, f32 f2, f32 f3, f32 f4, s32 a8);                // 0x801BA9C4

void fn_8018DEF4(void* sets);

void Fader_Enable(void);

void UIScreen_StopLoopingSfx(void* obj);

void* UIWidgetFindChild(void* widget, u32 hash);

s32 fn_80199094(void* obj);   // src/engine/small_8019c.cpp

s32 UIParticleEffect_ReleaseIfDone(void* obj);   // src/engine/small_8019c.cpp

extern void* gUIPadState;

s32   SirLoader_PumpRead(u8* ent, s32 flag, f32 t);                    // 0x801E6FAC

extern u8   gSirLoader[];                                          // 0x8048A8F0

int   SysSprintf(char* buf, const char* fmt, ...);

void  ZoneLog(void* loader, const char* fmt, ...);

s32   UIScreen_OnPush(void* obj);                                         // 0x80199618

void  UIActivationGrid_Reset(void* p);                                           // 0x8019A994

}

extern "C++" s32   fn_80199054(void* obj);  // 0x80199054 (C++ linkage in this repo)

extern "C" {
u8*   GetGlobalSettings(void);

void  World_InitZoneSlot(u8* world, s32 slot, s32 a);                        // 0x801384B0

s32   Zone_IndexFromId(s32 zone);                                          // 0x801D3A60
}

typedef void (*VFnVoid)(void*);

extern "C" {
void RendClear(int flags, int a, int b, f32 depth);                         // 0x801534F0

s32 UIScreen_CollectDrawList(u8* arg0, s32 arg1, u8* arg2);                        // 0x801999D4
void PortUiGroupMark(u8* obj, u8* screen);                                       // PC port (port_gx.cpp)
void PortModIgorAfterScreen(u8* set, s32 index, u8* screen);                                        // PC port: mods' I.G.O.R. buttons (port_modigor.cpp)

s32 UIElement_CompareDepth(u8** a, u8** b);                                            // 0x80199540 (sort compare)

void Fader_Disable(void);                                                     // 0x801D65B4

void fn_80336FE0(void* base, s32 n, s32 size, void* cmp);                   // 0x80336FE0 (sort)

extern const char gUIStrListReallocStreaming[];   // 0x80382010 ("UIList : reallocation attempt with streaming ...\n")
}

// Widget type hashes in a screen set's widget stack.
static const u32 kHashLoading = 0x6825C6AEu;      // "Loading"

static const u32 kHashTypeBlockable = 0x1B6732BBu;

static const u32 kHashBlockFlagChild = 0x8DC6BEC1u;

extern "C" {
u32     PadGetHeld(s32 chan);                                   // 0x801B9B98

extern f32   lbl_805FF918;              // 0x805FF918 zero constant

void* MemAllocCounted(s32 n);                                         // 0x801D40E0

u32   StringHash(const char* s);                                  // 0x801EB704

void* UIFindElement(u32 hash);                                    // 0x80195464

u8*   fn_8019BF64(u8* widget, u32 hash);                          // 0x8019BF64

s32   fn_8019BC80(u8* w, u32 a);                                  // 0x8019BC80

u8*   MotionRecognizers_GetList(void);                                          // 0x801B3308

void  PtrListAddUnique(u8* p, u8* q);                                  // 0x801B3310

void  PtrArray_Remove(u8* p, u8* key);                                // 0x801B3378

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                                  // 0x801F61AC
}

extern "C++" void* UIFindWidgetInCurrentSet(u32 hash);                      // 0x801953E4

typedef s32 (*WidgetVFn)(u8* w, s32 a);

extern "C" {
void StickRead(s32 channel, f32* x, f32* y);                       // 0x80147704

extern f32   lbl_805FF91C;                                         // 0x805FF91C (stick low dead-zone edge)

extern f32   lbl_805FF920;                                         // 0x805FF920 (stick high dead-zone edge)

BOOL     fn_801E4B2C(u8* obj, u32* handle);                  // 0x801E4B2C

extern u8   gAsyncFileQueue[];

extern u8   gZlibStreamActive[];
}

typedef s32 (*VFnII)(void*, s32);

extern "C" {
void* UIEngineAlloc(s32 size, const char* file, void* tag, s32 line);   // 0x8018D428 (alloc)

void  UIText_CacheCurrentPage(void* el);                                     // 0x8019DB40

void  UIText_BuildCharColours(void* el);                                     // 0x8019E27C

s32   UITextMeasureFormatLength(const char* text);                             // 0x8019EAA4

s32   UIText_SubstituteText(void* el);                                     // 0x8019EB94

s32   UIText_WordWrap(void* el);                         // 0x8019F5A8

extern f32  lbl_805F9408;              // 0x805F9408 (45.0f)

extern u8   lbl_805F940C;              // 0x805F940C (allocation tag)

extern void* gQuestCounterState;

extern u8*   gSaveSystem;

typedef struct ScopedLock { u8 pad[4]; } ScopedLock;

void ScopedLockCtor(ScopedLock* l);                                                 // 0x801F5384

void ScopedLockDtor(ScopedLock* l, s32 flags);                                      // 0x801F53B0

void* EventPost(s32 id, void* sender);                                              // 0x801F3918

s32 PlaySoundAt(u8* sound, s32 a, u8* pos, s32 b);                        // 0x80209ABC

s32 SpawnEffectAt(void* fxMgr, u32 effect, const f32 pos[4], u8** owner);  // 0x801C80E0

s32 WorldGetEntityZone(void* world, void* entity);                                  // 0x80132458

BOOL ZoneIsLoaded(void* world, s32 zone);                                           // 0x8012F408

void fn_80137684(u8* world, s32 slot);                                              // 0x80137684

s32 UIScreen_RemoveFocusEntry(void* sets, void* widget);                                         // 0x8018CF1C

void ParticleEffectMgr_ReleaseGroup(u8* mgr, u8* item);                                                // 0x801C83AC

BOOL NetDriver_IsServerOrOffline(void);                                                             // 0x801F5220

void fn_8020A68C(s32 zone);                                                         // 0x8020A68C

extern u8 gWorldState[];                                                            // 0x803E6D00

extern u8 gParticleEffectMgr[];                                                           // effect manager
}

extern "C++" s32 gZoneResourceSize;                                                 // 0x805FB94C

typedef void (*VoidIntFn)(u8*, s32);

typedef u8*  (*GetPtrFn)(u8*);

typedef void (*RespawnFn)(u8*, u8*, s32, s32, s32, f32);

typedef u8*  (*GetObjFn)(u8* self);

typedef void (*VSetFn)(u8* obj, s32 v);

typedef s32 (*TreeVisitFn)(void*, void*);         // widget tree callback

extern "C" {
void    NodePool_Grow(u8* pool);                                                                     // 0x801EBAB8

void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);

extern "C++" void* gEventMgr;
}

extern void* gUiRenderModule;        // 0x805FB658 (game_ui.cpp), global render object

extern "C" {
s32    UIRenderModule_BeginFrame(void* gx);                         // 0x8019600C

s32 UIRenderModule_EndFrame(void* gx);                         // 0x801960E4, result unused by caller

s32    fn_8018CD34(void* obj);                        // 0x8018CD34, draw callback

s32 UIElement_PlayUIAnimByHash(u8* arg0, u32* arg1);                       // 0x8019BD18 (routes event to widget)

void BufferFree(void* p);                            // 0x801D4980

void operator_delete(void* p);                       // 0x801D426C

extern f32 lbl_805FD0F8;                     // 0x805FD0F8 (0.0f)

extern f32 lbl_805FD100;                     // 0x805FD100 (stick low threshold)

extern f32 lbl_805FD104;                     // 0x805FD104 (stick high threshold)

s32 PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);       // 0x80209E70

u8*   AudioListeners_Reset(u8* v);                                       // 0x80209814
}

extern "C++" void* gVoiceSfxHandle;                 // voice SFX handle

extern "C" {
extern const char lbl_80382314[];  // 0x80382314 (debug string)

typedef void (*VFn8)(u8*, s32, s32, s32, s32, s32, s32, f32);

u8*   FSMState_FindTransition(u8* node, s32 id);                                    // 0x801BC1C0

u8*   FSM_FindGlobalTransition(u8* base, s32 sub, s32 id);                           // 0x801BC6F0

BOOL  FSMTransition_CheckCondition(u8* node, u8* mgr);                                   // 0x801BC41C

void FSMState_Enter(u8* a, u8* b);         // 0x801BC350

void fn_801BB478(u8* p, s32 a1);        // 0x801BB478

extern u8  lbl_8048A8A8[];           // 0x8048A8A8 (__register_global_object handle)

void       __register_global_object(void* obj, void (*dtor)(void*), void* handle);  // 0x8032EFC8

u8*        fn_801E54A4(u8* p, s32 del);  // 0x801E54A4

f32 CameraPointDepthFraction(u8* camera, f32* vec);                                                       // 0x800734B4

extern f32 lbl_805FD5F0;  // 1.0f

void fn_801894B8(u8* p);                         // small_8018.cpp

void UIFont_ByteSwap(u8* p);

s32 FileBuffer_Load(u8* handle, const char* path);

void ReadCursor_Free(u8* handle);

s32 fn_801EE504(u8* handle);                     // src/leaf

s32 ReadCursor_Read(u8* handle, u8* buf, s32 size, s32 flag);

s32 UIRfFont_LoadAlbum(u8* arg0, u8* font, const char* name);

extern s32 lbl_805F93BC;

s32     CombatHud_GetSelectedPart(void);                       // 0x8004935C
}

typedef void (*StateFn)(void*, void*);                      // UI state vtable +0x10 / +0x14: (state, machine)

typedef u8* (*StateSubFn)(void*);                           // UI state machine sub-object vtable +0x18

extern "C" {
void   EventMgrDispatchTo(void* mgr, void* obj, void* cb, void* ctx);            // 0x801B9FA4

s32 fn_801BB3D4(u8* arg0, s32 arg1, s32 arg2, s32 arg3, u8* arg4);                                                 // 0x801BB3D4 (event callback)

s32 fn_801BB434(void* mgr, s32 id, s32 a, s32 b);                                                 // 0x801BB434 (event callback)

void   HudCheckEventTriggers(u8* hud);                                              // 0x801BB8A0

void   FSMState_Update(u8* state, u8* hud);                                   // 0x801BC098

void  UIScreen_StartTransition(u8* screen);                                // 0x80199738
}

extern const char lbl_80383820[];   // 0x80383820 (debug string)

extern "C" {
s32     fn_8019555C(u8* list);                                  // 0x8019555C (leaf)

u8*      StridedArray_GetAt(u8* list, s32 index);                       // 0x8019552C (leaf)

f32     UIAnimKey_GetTime(u8* entry);                                 // 0x801AA728 (leaf)

extern u32 gInvalidRequestHandle;            // 0x805F9690 (invalid-handle sentinel)

s32    DiscRead_StepRequest(u8* e);                                       // 0x80204210

s32  TriggerDoAction(void* action, void* a1, void* a2);         // 0x801E0054

extern void* gStringTable2;                                     // 0x805FB90C
}

extern u8 lbl_80375E24[];

extern u8 lbl_80375E4C[];

extern "C" void EventSend(void*, void*, void*, u32, int, int, int, int);

extern "C" void Heap_Free(u8*, s32);

extern "C" s32 gCurrentMemPool;

extern u8 lbl_80412BF8[];

extern "C" u8 sSirHeader[];

extern s32 gResourceDb;

extern "C" u8* ScreenSetsCurrent(u8*);   // 0x8018D1E4

extern "C" {
void UILogDebugf(const char* fmt, ...);  // 0x8018D2B8

void UIDebugLog(const char* fmt, ...);  // 0x8018D370

void* ScreenSetFindElement(void* set, u32 hash);  // 0x80198F18

s32 ScreenSet_Draw(u8* set, s32 pass);  // 0x801985BC

void UIWidgetWalkTree(void* obj, void* cb, void* arg);  // 0x8019BFF8

void UIInput_StickToDirection(s32 pad, u32 held, u8* out);  // 0x80198350

void UIPlayAnim(void* w, u32 anim);  // 0x8019BE40

void HudFollowTransition(u8* arg0, u8* arg1, u8* arg2);  // 0x801BBC9C
}

// Element lookup using the log strings at gUIStringBlock +0x40 / +0x238.
static u8* FindElementA(u32 hash) {
    void* set = ScreenSetsCurrent((u8*)gScreenSets);
    if (set == NULL) {
        UIDebugLog(gUIStringBlock + 0x40);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        UILogDebugf(gUIStringBlock + 0x238, FormatHashString(hash));
        return NULL;
    }
    return el;
}

// Entry `i` of the ring buffer at p (head +0x10, tail +0x14, capacity +0x18, items +0x1C, stride
// 0x88), or NULL when the index is not inside the live range.
static u8* RingEntry(u8* p, s32 i) {
    s32 head = *(s32*)(p + 0x10);
    s32 cap = *(s32*)(p + 0x18);
    if (i < 0 || i >= cap) return NULL;
    s32 lo = i;
    s32 hi = i;
    if (i < head) {
        lo = i + cap;
        hi = i + cap;
    }
    if (head <= lo && lo <= hi) return *(u8**)(p + 0x1C) + i * 0x88;
    return NULL;
}

// Moves the tail index of the ring buffer back by one (or empties it when head == tail).
static void RingPopTail(u8* p) {
    s32 tail = *(s32*)(p + 0x14);
    if (tail == *(s32*)(p + 0x10)) {
        *(s32*)(p + 0x14) = -1;
        *(s32*)(p + 0x10) = -1;
    } else {
        s32 n = tail - 1;
        if (n < 0) n = *(s32*)(p + 0x18) - 1;
        *(s32*)(p + 0x14) = n;
    }
}

static inline s32 GS(s32 off) { return *(s32*)(GetGlobalSettings() + off); }

// True when the widget is a blocking one: type "Loading", or 0x1B6732BB whose child 0x8DC6BEC1
// has flag 2 set.
static inline s32 WidgetBlocks(u8* w) {
    if (w == NULL) return 0;
    u32 type = *(u32*)w;
    if (type == kHashLoading) return 1;
    if (type == kHashTypeBlockable) {
        u8* child = (u8*)UIWidgetFindChild(w, kHashBlockFlagChild);
        if (*(u32*)(child + 0x64) & 2) return 1;
    }
    return 0;
}

// Slot i of a list (count +0, capacity +4, element size +8, data +0x10); NULL when out of range.
static inline u8* ListSlot(u8* list, s32 i) {
    if (i < 0 || i >= *(s32*)(list + 0x4)) return NULL;
    return *(u8**)(list + 0x10) + i * *(s32*)(list + 0x8);
}

extern "C" {
// Clears the widget's tint (zero colour at +0x80) and calls its vtable slot 0x2C with 0x20.
static void ScreenSetsClearTint(u8* w) {
    fn_8019BC80(w, 0);
    *(f32*)(w + 0x80) = 0.0f;
    *(f32*)(w + 0x84) = 0.0f;
    *(f32*)(w + 0x88) = 0.0f;
    *(f32*)(w + 0x8c) = 0.0f;
    (*(WidgetVFn*)(*(u8**)(w + 0x138) + 0x2c))(w, 0x20);
}
}

// Sum of the global-settings counters at +lo .. +hi (step 4).
static inline s32 SettingsSum(u32 lo, u32 hi) {
    s32 n = 0;
    for (u32 off = lo; off <= hi; off += 4) n += *(s32*)(GetGlobalSettings() + off);
    return n;
}

// Number of zone slots (13 per-category counters at +0x34 .. +0x64).
static inline s32 SlotCount(void) { return SettingsSum(0x34, 0x64); }

// Number of zones: counters at +0x68 .. +0x98 plus zone 0.
static inline s32 ZoneCount(void) { return 1 + SettingsSum(0x68, 0x98); }

// Slot record (0x30 bytes each, list at world+0xB0), or NULL when the index is out of range.
static inline u8* SlotAt(u8* w, s32 idx) {
    if (idx >= 0 && idx < SlotCount()) return *(u8**)(w + 0xB0) + idx * 0x30;
    return NULL;
}

// Zone number stored in a slot (+0x8), -2 when the index is out of range.
static inline s32 SlotZoneOf(u8* w, s32 idx) {
    if (idx >= 0 && idx < SlotCount()) return *(s32*)(*(u8**)(w + 0xB0) + idx * 0x30 + 8);
    return -2;
}

// Zone resource block, or NULL when the zone number is out of range.
static inline u8* ZoneRes(u8* w, s32 zone) {
    if (zone >= 0 && zone < ZoneCount()) return *(u8**)(*(u8**)w + 0x1A4) + zone * gZoneResourceSize;
    return NULL;
}

// Zone resource block of the global world.
static inline u8* ZoneResG(s32 zone) {
    return *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
}

// Entity i of a zone (statics first, then dynamics); *rec = its 0x40-byte record.
static inline u8* ZoneEnt(u8* z, s32 i, u8** rec) {
    s32 statics = *(s32*)(z + 0x94);
    if (i < statics) {
        *rec = *(u8**)(z + 0x8C) + i * 0x40;
        return (*(u8***)(z + 0x120))[i];
    }
    *rec = *(u8**)(z + 0x90) + (i - statics) * 0x40;
    return (*(u8***)(z + 0x12C))[i - statics];
}

// Effect + sound at an entity's position (model block at entity +0x9C).
static inline void DespawnEffect(u8* e) {
    u8* model = *(u8**)(e + 0x9C);
    if (model == NULL) return;
    f32 p[4] = { *(f32*)(e + 0x18), *(f32*)(e + 0x1C), *(f32*)(e + 0x20), 0.0f };
    SpawnEffectAt(gParticleEffectMgr, *(u32*)(model + 0x1E4), p, NULL);
    PlaySoundAt((u8*)(*(void**)(model + 0x1F4)), 0, (u8*)(e + 0x18), 0);
}

// Clears bit 1 of the object returned by virtual slot 0xC (when there is one).
static inline void ClearBit1(u8* e) {
    if ((*(GetPtrFn*)(*(u8**)e + 0xC))(e) != NULL) {
        u8* v = (*(GetPtrFn*)(*(u8**)e + 0xC))(e);
        *(u32*)(v + 8) &= 0xFFFFFFFDu;
    }
}

extern "C" {
// Frees a counted buffer {ptr, count, kind}: kinds 1 and 2 are released with BufferFree.
static inline void SirFreeBuf(u8* ptr, s32 kind) {
    if (ptr != NULL) {
        if (kind == 2) BufferFree(ptr);
        else if (kind == 1) BufferFree(ptr);
    }
}
}

static inline f32 absf(f32 v) { return v < 0.0f ? -v : v; }

extern "C" {
// Start of the cumulative zone ranges: sum of the first n 32-bit counts at global settings +0x68.
static s32 SettingPrefix(s32 n) {
    s32 sum = 0;
    for (s32 i = 0; i < n; i++) sum += *(s32*)(GetGlobalSettings() + 0x68 + i * 4);
    return sum;
}

// True when zone id x lies in the ranges of the 7th, 8th or 9th zone counts (checked in the
// order 8th, 7th, 9th).
static BOOL InLateZoneRanges(s32 x) {
    return (SettingPrefix(7) + 1 <= x && x <= SettingPrefix(8)) ||
           (SettingPrefix(6) + 1 <= x && x <= SettingPrefix(7)) ||
           (SettingPrefix(8) + 1 <= x && x <= SettingPrefix(9));
}

// Makes sure a camera is current: with no camera, pulls the matrix from the level object (virtual
// slot 0x38), applies it to the main camera and returns the current camera global.
static u8* ResolveCamera(u8* cam) {
    if (cam == NULL) {
        f32 mtx[3][4];
        u8* obj = *(u8**)(gScriptCtx + 0x4);
        (*(void (**)(u8*, f32(*)[4]))(*(u8**)obj + 0x38))(obj, mtx);
        CameraSetMatrix(gCamera, mtx);
        UIView_BeginFrame(gScriptCtx);
        cam = (u8*)gCurrentCamera;
    }
    return cam;
}

// Bilinear blend of the camera's two view-plane rectangles (+0x120 near, +0x150 far; four corners
// of 3 floats each) at the screen position (x, y); gives the ray's near and far points.
static void ScreenRay(u8* cam, f32 x, f32 y, f32* nr, f32* fr) {
    f32 W = (f32)gScreenWidth;
    f32 H = (f32)gScreenHeight;
    f32 one = lbl_805FD5F0;
    f32 u = x / W;
    f32 v = one - (y / H);
    f32 a = (one - u) * v;
    f32 b = u * v;
    f32 w = one - v;
    f32 c = u * w;
    f32 d = (one - u) * w;
#define M(off) (*(f32*)(cam + (off)))
    nr[0] = ((M(0x12C) * b + M(0x120) * a) + M(0x138) * c) + M(0x144) * d;
    nr[1] = ((M(0x130) * b + M(0x124) * a) + M(0x13C) * c) + M(0x148) * d;
    nr[2] = ((M(0x134) * b + M(0x128) * a) + M(0x140) * c) + M(0x14C) * d;
    fr[0] = ((M(0x15C) * b + M(0x150) * a) + M(0x168) * c) + M(0x174) * d;
    fr[1] = ((M(0x160) * b + M(0x154) * a) + M(0x16C) * c) + M(0x178) * d;
    fr[2] = ((M(0x164) * b + M(0x158) * a) + M(0x170) * c) + M(0x17C) * d;
#undef M
}
}

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if that
// returned something).
static void EnsureVoiceSfxHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// Part-select feedback: select sound, then the two UI events (the second one is per part).
static void PartSelectFeedback(u32 partEvent) {
    EnsureVoiceSfxHandle();
    PlaySound(0x46712111u, 0, 0, 0, 0, 0);
    UIEvent_SendToAllScreens(0xD521D574u);
    UIEvent_SendToAllScreens(partEvent);
}

extern "C" {
// Queue slot allocation shared by AsyncFileQueue_PushType3 / AsyncFile_QueueRead: pops the previous slot of the ring
// (head +0x10, tail +0x14, capacity +0x18, slots of 0x28 bytes at the pointer +0x1C), or NULL
// when the ring is full.
static u8* QueueTakeSlot(void) {
    u8* t = gAsyncFileQueue;
    s32 head = *(s32*)(t + 0x10);
    s32 tail = *(s32*)(t + 0x14);
    s32 cap = *(s32*)(t + 0x18);
    if (head == (tail + 1) % cap) {
        return NULL;
    }
    head -= 1;
    if (head < 0) {
        head = cap - 1;
    }
    tail = *(s32*)(t + 0x14);
    *(s32*)(t + 0x10) = head;
    if (tail < 0) {
        *(s32*)(t + 0x14) = head;
        *(s32*)(t + 0x8) = 0;
    }
    s32 ok = 0;
    if (head >= 0 && head < *(s32*)(t + 0x18)) {
        cap = *(s32*)(t + 0x18);
        s32 mid = head;
        s32 end = *(s32*)(t + 0x14);
        if (end < head) {
            if (head <= end) {
                mid = head + cap;
            }
            end += cap;
        }
        if (head <= mid && mid <= end) {
            ok = 1;
        }
    }
    if (ok == 0) {
        return NULL;
    }
    return *(u8**)(t + 0x1C) + head * 0x28;
}

// Initializes a taken slot (state 1, fresh generation) and returns its handle
// (generation << 7 | slot index); with no slot returns the invalid-handle sentinel.
static u32 QueueMakeHandle(u8* slot) {
    u8* t = gAsyncFileQueue;
    u32 handle = gInvalidRequestHandle;
    if (slot != NULL) {
        *(s32*)(slot + 0x4) = 1;
        *(s32*)(slot + 0x20) = 0;
        *(s32*)(slot + 0x8) = 0;
        u32 gen = *(u32*)(t + 0x20);
        *(u32*)(slot + 0x24) = gen;
        *(u32*)(t + 0x20) = gen + 1;
        if (gen + 1 >= 0x01FFFFFFu) {
            *(u32*)(t + 0x20) = 0;
        }
        handle = (*(u32*)(slot + 0x24) << 7) | (u32)((s32)(slot - *(u8**)(t + 0x1C)) / 40);
    }
    return handle;
}

// Finds the slot of a handle in owner's table (+4), NULL when invalid or the generation differs.
static u8* QueueFindSlot(u8* owner, u32 handle) {
    if (handle + 0x10000 == 0xFFFF) {
        return NULL;
    }
    u8* slot = *(u8**)(owner + 0x4) + (handle & 0x7F) * 0x28;
    if ((handle >> 7) != *(u32*)(slot + 0x24)) {
        return NULL;
    }
    return slot;
}
}

// Ring-buffer record at the tail index of q (0x28-byte records), or NULL when the index is
// outside the buffer.
static inline u8* RingTail(u8* q) {
    s32 head = *(s32*)(q + 0x10);
    s32 idx  = *(s32*)(q + 0x14);
    s32 cap  = *(s32*)(q + 0x18);
    s32 ok = 0;
    if (idx >= 0 && idx < cap) {
        s32 v = idx, hi = idx;
        if (idx < head) { v = idx + cap; hi = idx + cap; }
        if (head <= v && v <= hi) ok = 1;
    }
    return ok ? *(u8**)(q + 0x1C) + idx * 0x28 : NULL;
}

// Pops the tail index of a ring buffer (empties it when head == tail).
static inline void RingPop(u8* q) {
    s32 tail = *(s32*)(q + 0x14);
    if (tail == *(s32*)(q + 0x10)) {
        *(s32*)(q + 0x14) = -1;
        *(s32*)(q + 0x10) = -1;
    } else {
        s32 t = tail - 1;
        if (t < 0) t = *(s32*)(q + 0x18) - 1;
        *(s32*)(q + 0x14) = t;
    }
}

// 0x8000B880
extern "C" void fn_8000B880(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x18) = a4;
}

// 0x8000B888
extern "C" u32 ScriptCtx_IsPauseRequested(u8* a3) {
    // Bit 0 of the flags word at +0x148.
    return *(u32*)(a3 + 0x148) & 1;
}

// 0x8000B894
extern "C" u32 fn_8000B894(u8* a3) {
    // Bit 1 of the flags word at +0x148.
    return (*(u32*)(a3 + 0x148) >> 1) & 1;
}

// Script object flags.
// 0x8000B8A0
extern "C" u32 ScriptIsPaused(u8* a3) { return (*(u32*)(a3 + 0x148) >> 5) & 1; }

// 0x8000B8AC
extern "C" u32 ScriptIsStopped(u8* a3) { return (*(u32*)(a3 + 0x148) >> 6) & 1; }

// 0x8000B8B8
extern "C" u32 fn_8000B8B8(u8* a3) {
    // True when bits 2..4 of the flags word at +0x148 are all clear.
    return (*(u32*)(a3 + 0x148) & 0x1C) == 0;
}

// 0x8000B8CC
extern "C" s32 fn_8000B8CC(u8* a3) {
    return *(s32*)(a3 + 0x150);
}

// 0x8000B8D4
extern "C" void fn_8000B8D4(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x148);
    if (a4 != 0) {
        flags |= 0x20;
    } else {
        flags &= ~0x20u;
    }
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B8FC
extern "C" void fn_8000B8FC(u8* a3, s32 a4) {
    u32 flags = *(u32*)(a3 + 0x148);
    if (a4 != 0) {
        flags |= 0x40;
    } else {
        flags &= ~0x40u;
    }
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B924
extern "C" void ScriptCtx_RequestPause(u8* a3, s32 a4, s32 a5) {
    u32 flags = (*(u32*)(a3 + 0x148) | 1u) & ~2u;
    u32 mask = *(u32*)(a3 + 0x14c);
    *(s32*)(a3 + 0x150) = a5;
    *(u32*)(a3 + 0x14c) = mask | (u32)a4;
    *(u32*)(a3 + 0x148) = flags;
}

// 0x8000B948
extern "C" void ScriptCtx_ClearPauseRequest(u8* a3) {
    u32 flags = *(u32*)(a3 + 0x148);
    *(s32*)(a3 + 0x150) = 0;
    flags &= ~1u;
    *(u32*)(a3 + 0x14c) = 0;
    *(u32*)(a3 + 0x148) = flags;
}

extern "C" {
// 0x8000B964
// Clears the bits of arg1 in the flags at +0x148, sets bit 1 and clears bit 0.
void ScriptCtx_RequestResume(u8* arg0, s32 arg1) {
    *(s32*)(arg0 + 0x148) = ((*(s32*)(arg0 + 0x148) & ~arg1) | 2) & ~1;
}

// 0x8004012C
// Part-select input: when a direction bit of flags is held and that part is not the one
// already selected, selects it (SetPartSelected) and plays the feedback. flags == 0 with
// part 4 not selected selects part 4.
void HudSelection_HandleInput(s32 flags) {
    if ((flags & 1) && CombatHud_GetSelectedPart() != 0) {
        if (SetPartSelected(0) != 0) PartSelectFeedback(0x91661B28u);
    } else if ((flags & 8) && CombatHud_GetSelectedPart() != 3) {
        if (SetPartSelected(3) != 0) PartSelectFeedback(0x6CBB4FDDu);
    } else if ((flags & 4) && CombatHud_GetSelectedPart() != 2) {
        if (SetPartSelected(2) != 0) PartSelectFeedback(0x23368BBCu);
    } else if ((flags & 2) && CombatHud_GetSelectedPart() != 1) {
        if (SetPartSelected(1) != 0) PartSelectFeedback(0xCB8DAE3Eu);
    } else if (flags == 0 && CombatHud_GetSelectedPart() != 4 && SetPartSelected(4) != 0) {
        PartSelectFeedback(0xD00B7E35u);
    }
}

// 0x80040550
// Reads stick channel (table value * 16 + 14) and returns a direction bitmask:
// 4 left, 8 right, 2 down, 1 up, using the dominant axis and +/-0.1 dead zones.
s32 HudSelection_ReadStickDir(void) {
    f32 x = lbl_805FD0F8;
    f32 y = lbl_805FD0F8;
    s32 result = 0;
    s32 chan = *(s32*)(gScriptCtx + 0x38);

    StickRead(chan * 16 + 14, &x, &y);
    if (absf(x) >= absf(y)) {
        if (x < lbl_805FD100) {
            result |= 4;
        } else if (x > lbl_805FD104) {
            result |= 8;
        }
    } else {
        if (y < lbl_805FD100) {
            result |= 2;
        } else if (y > lbl_805FD104) {
            result |= 1;
        }
    }
    return result;
}

// 0x80073A7C
// Converts a normalised screen position to pixels: *arg2 = width * x, *arg3 = height * y.
// With arg0 == NULL it first refreshes the camera matrix from the camera object (vtable slot 0x38).
void ScreenNormToPixels(void* arg0, s32 arg1, f32* arg2, f32* arg3) {
    f32 pos[3];                                      // View_ProjectPointRatios writes three ratios
    f32 mtx[3][4];
    if (arg0 == NULL) {
        u8* cam = *(u8**)(gScriptCtx + 4);
        typedef void (*Fn)(void* self, void* out);
        (*(Fn*)(*(u8**)cam + 0x38))(cam, mtx);
        CameraSetMatrix(gCamera, mtx);
        UIView_BeginFrame(gScriptCtx);
        arg0 = gCurrentCamera;
    }
    View_ProjectPointRatios(pos, arg0, arg1);
    *arg2 = (f32)gScreenWidth * pos[0];
    *arg3 = (f32)gScreenHeight * pos[1];
}

// 0x80073B68
// Screen point (x, y) to world: writes the near and far ray points (when the pointers are given)
// and the point at fraction t along the ray to out.
void ScreenPointToWorld(f32* out, f64 t, f32 x, f32 y, u8* cam, f32* nearOut, f32* farOut) {
    f32 nr[3];
    f32 fr[3];
    cam = ResolveCamera(cam);
    ScreenRay(cam, x, y, nr, fr);
    if (nearOut != NULL) {
        nearOut[0] = nr[0];
        nearOut[1] = nr[1];
        nearOut[2] = nr[2];
    }
    if (farOut != NULL) {
        farOut[0] = fr[0];
        farOut[1] = fr[1];
        farOut[2] = fr[2];
    }
    f32 tt = (f32)t;
    f32 dx = fr[0] - nr[0];
    f32 dy = fr[1] - nr[1];
    f32 dz = fr[2] - nr[2];
    f32 sx = dx * tt;
    f32 sy = dy * tt;
    f32 sz = dz * tt;
    out[0] = nr[0] + sx;
    out[1] = nr[1] + sy;
    out[2] = nr[2] + sz;
}

// 0x80073F58
// Like ScreenPointToWorld, but the fraction t is derived from the world point `pos` by CameraPointDepthFraction.
void ScreenPointToWorldAtPoint(f32* out, u8* cam, f32* pos, f32* nearOut, f32* farOut, f32 x, f32 y) {
    f32 nr[3];
    f32 fr[3];
    f32 vec[3];
    cam = ResolveCamera(cam);
    vec[0] = pos[0];
    vec[1] = pos[1];
    vec[2] = pos[2];
    f64 t = CameraPointDepthFraction(cam, vec);
    cam = ResolveCamera(cam);
    ScreenRay(cam, x, y, nr, fr);
    if (nearOut != NULL) {
        nearOut[0] = nr[0];
        nearOut[1] = nr[1];
        nearOut[2] = nr[2];
    }
    if (farOut != NULL) {
        farOut[0] = fr[0];
        farOut[1] = fr[1];
        farOut[2] = fr[2];
    }
    f32 tt = (f32)t;
    f32 dx = fr[0] - nr[0];
    f32 dy = fr[1] - nr[1];
    f32 dz = fr[2] - nr[2];
    f32 sx = dx * tt;
    f32 sy = dy * tt;
    f32 sz = dz * tt;
    out[0] = nr[0] + sx;
    out[1] = nr[1] + sy;
    out[2] = nr[2] + sz;
}

// 0x800E748C
// Returns 1 if the last matched level-up record (by id at +0x75C of the save records, 0x1C each,
// count at +0x8E8) has state 1 at +0x744, else 0.
u32 /*0x06*/ Popup_IsPlayingLevelUpEvent(void) {
    u8* save = gSaveSystem;
    s32 count = *(s32*)(save + 0x8E8);
    s32 found = -1;
    for (s32 i = 0; i < count; i++) {
        u32 id = *(u32*)(save + i * 0x1C + 0x75C);
        if (*(u32*)((u8*)gQuestCounterState + 0x24) == id) found = i;
    }
    if (found > -1) {
        s32 state = *(s32*)(save + found * 0x1C + 0x744);
        return state == 1;
    }
    return 0;
}

// 0x800EFFB4
// Plays a global sound group entry; creates the voice SFX handle gVoiceSfxHandle on first use.
void UIPlayGlobalGroupSound(u32 a0) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    PlaySound(a0, 0, 0, 0, 0, 0);
}
}

// Lab books and alerts.
// 0x801091B4
extern "C" void ScreenSetsLoadCsv(const char*) { gResourceDb = *(s32*)(sSirHeader + 0xDC0); }

extern "C" {
// 0x80128348
// Entity zone switch: when zone differs from the entity's current zone, calls vtable slot 0x18
// (arg 1 when the entity is locked in, else 0); in the locked case also clears bit 1 of the
// object returned by slot 0xC and resets the flags at +0x20/+0x35. Always returns 1.
s32 fn_80128348(void* entp, s32 zone, s32 arg2) {
    u8* ent = (u8*)entp;
    if (zone == arg2) return 1;
    u8* info = *(u8**)(ent + 0x4);
    if (info == NULL) return 1;
    u16 cur = *(u16*)(info + 0x32);
    if (zone == (s32)cur) return 1;
    if (cur != 0 && (*(u32*)(info + 0x20) & 3) != 0) {
        ScopedLock l1;
        ScopedLockCtor(&l1);
        (*(VSetFn*)(*(u8**)ent + 0x18))(ent, 1);
        ScopedLockDtor(&l1, -1);
        if ((*(GetObjFn*)(*(u8**)ent + 0xC))(ent) != NULL) {
            u8* o = (*(GetObjFn*)(*(u8**)ent + 0xC))(ent);
            *(u32*)(o + 0x8) &= ~2u;
        }
        u8* a = *(u8**)(ent + 0x4);
        *(u32*)(a + 0x20) &= 0xFFFDFCFCu;
        u8* b = *(u8**)(ent + 0x4);
        *(u32*)(b + 0x20) |= 0x400;
        *(u8*)(*(u8**)(ent + 0x4) + 0x35) = 0;
    } else {
        ScopedLock l2;
        ScopedLockCtor(&l2);
        (*(VSetFn*)(*(u8**)ent + 0x18))(ent, 0);
        ScopedLockDtor(&l2, -1);
    }
    return 1;
}

// 0x80133134
// True when zone id arg1 lies in the late zone ranges (arg0 is unused).
BOOL fn_80133134(u8* arg0, s32 arg1) {
    return InLateZoneRanges(arg1);
}

// 0x801333B0
// True when arg1 is in the late zone ranges and equals the id (+0x18) of one of the three
// objects at arg0 +0x14/+0x18/+0x1C (the first non-null one that matches).
BOOL fn_801333B0(u8* arg0, s32 arg1) {
    if (!InLateZoneRanges(arg1)) return 0;
    u8* p = *(u8**)(arg0 + 0x14);
    if (p != NULL && arg1 == *(s32*)(p + 0x18)) return 1;
    p = *(u8**)(arg0 + 0x18);
    if (p != NULL && arg1 == *(s32*)(p + 0x18)) return 1;
    p = *(u8**)(arg0 + 0x1C);
    if (p != NULL && arg1 == *(s32*)(p + 0x18)) return 1;
    return 0;
}

// 0x80133698
// When zone arg1 maps (Zone_IndexFromId) to the same value as one of the first five zone-count
// boundaries (+1), runs World_InitZoneSlot for the mapped id of the end of the first eight counts (+1).
void fn_80133698(u8* arg0, s32 arg1) {
    s32 z = Zone_IndexFromId(arg1);
    if (z == Zone_IndexFromId(SettingPrefix(1) + 1) || z == Zone_IndexFromId(SettingPrefix(2) + 1) ||
        z == Zone_IndexFromId(SettingPrefix(3) + 1) || z == Zone_IndexFromId(SettingPrefix(4) + 1) ||
        z == Zone_IndexFromId(SettingPrefix(5) + 1)) {
        World_InitZoneSlot(arg0, Zone_IndexFromId(SettingPrefix(8) + 1), 1);
    }
}

// 0x80133840
// If the slot index lies in the last settings range (after the first eight zone groups and up to
// the ninth), refreshes the five zone slots starting at zone group 1.
void fn_80133840(u8* world, s32 index) {
    s32 sum = GS(0x6C);
    sum = GS(0x68) + sum;
    sum = sum + GS(0x70);
    sum = sum + GS(0x74);
    sum = sum + GS(0x78);
    sum = sum + GS(0x7C);
    sum = sum + GS(0x80);
    sum = sum + GS(0x84);
    if (sum + 1 > index) return;

    s32 a = GS(0x68);
    s32 b = GS(0x88);
    s32 c = GS(0x6C);
    b = b + a;
    s32 d = GS(0x70);
    b = c + b;
    s32 e = GS(0x74);
    b = d + b;
    s32 f = GS(0x78);
    e = e + b;
    s32 g = GS(0x7C);
    f = f + e;
    s32 h = GS(0x80);
    f = g + f;
    s32 i = GS(0x84);
    if (index > i + (h + f)) return;

    World_InitZoneSlot(world, Zone_IndexFromId(GS(0x68) + 1), 1);
    s32 t = GS(0x6C);
    World_InitZoneSlot(world, Zone_IndexFromId(GS(0x68) + t + 1), 1);
    t = GS(0x6C);
    t = GS(0x68) + t;
    World_InitZoneSlot(world, Zone_IndexFromId(t + GS(0x70) + 1), 1);
    t = GS(0x6C);
    t = GS(0x68) + t;
    t = t + GS(0x70);
    World_InitZoneSlot(world, Zone_IndexFromId(t + GS(0x74) + 1), 1);
    t = GS(0x6C);
    t = GS(0x68) + t;
    t = t + GS(0x70);
    t = t + GS(0x74);
    World_InitZoneSlot(world, Zone_IndexFromId(t + GS(0x78) + 1), 1);
}

// 0x8013786C
// Finishes loading the zone of slot `idx` (slot type 6 -> 3): entities whose home zone changed
// are moved (or despawned; the player is respawned), placed effects of the zone are stopped,
// and the zone's screen-set widget is released.
void World_FinishZoneLoad(u8* self, s32 idx) {
    u8* slot = SlotAt(self, idx);
    if (slot == NULL || *(s32*)(slot + 4) != 6) return;
    s32 zone = SlotZoneOf(self, idx);
    if (!(zone >= 0 && zone < ZoneCount())) return;
    u8* z = ZoneRes(self, SlotZoneOf(self, idx));
    if (z == NULL || *(s32*)(z + 0x18) != zone) return;

    ScopedLock lockA;
    ScopedLockCtor(&lockA);
    fn_80137684(self, idx);
    *(s32*)(slot + 4) = 3;

    if (zone >= 0) {
        u8* zr = ZoneResG(zone);
        s32 count = *(s32*)(zr + 0x94) + *(s32*)(zr + 0x98);
        for (s32 i = 0; i < count; i++) {
            u8* rec;
            u8* ent = ZoneEnt(ZoneResG(zone), i, &rec);
            if (!(*(u32*)(rec + 0x20) & 1) || ent == NULL) continue;
            u8* def = *(u8**)(ent + 4);
            if (def == NULL) continue;
            if (!(*(u32*)(def + 0x20) & 3) || *(u16*)(def + 0x30) == 0 || (*(u32*)(def + 0x1C) & 0x400)) continue;

            s32 ez = WorldGetEntityZone(gWorldState, ent);
            if (ez > 0 && ez <= *(s32*)(*(u8**)gWorldState + 4) && *(void**)(ent + 0x90) != NULL) {
                if (*(u16*)(def + 0x30) == ez && ZoneIsLoaded(gWorldState, *(u16*)(def + 0x32))) continue;
                ScopedLock lockB;
                ScopedLockCtor(&lockB);
                if (ZoneIsLoaded(gWorldState, ez) && ZoneIsLoaded(gWorldState, *(u16*)(*(u8**)(ent + 4) + 0x32))) {
                    (*(VoidIntFn*)(*(u8**)ent + 0x18))(ent, 0);
                    *(u16*)(*(u8**)(ent + 4) + 0x30) = (u16)ez;
                    (*(VoidIntFn*)(*(u8**)ent + 0x14))(ent, 1);
                } else if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x20) {
                    DespawnEffect(ent);
                    (*(VoidIntFn*)(*(u8**)ent + 0x18))(ent, 1);
                    if (!(*(u32*)(*(u8**)(ent + 4) + 0x20) & 0x04000000)) {
                        s32* ev = (s32*)EventPost(0x64, ent);
                        if (ev != NULL) ev[1] = 1;
                    }
                    ClearBit1(ent);
                    u8* d = *(u8**)(ent + 4);
                    *(u32*)(d + 0x20) &= 0xFFFDF8FCu;
                    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x20000;
                    *(u8*)(*(u8**)(ent + 4) + 0x35) = 0;
                    (*(s32*)(*(u8**)(ent + 4) + 0x28))++;
                }
                ScopedLockDtor(&lockB, -1);
            } else if (ez == -1) {
                u8* player = *(u8**)(*(u8**)gWorldState + 8);
                if (ent == player) {
                    (*(RespawnFn*)(*(u8**)ent + 0x50))(ent, player, 7, 0, 0, 10.0f * *(f32*)(*(u8**)(player + 4) + 0x24));
                } else if (NetDriver_IsServerOrOffline() && (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x20)) {
                    DespawnEffect(ent);
                    ScopedLock lockC;
                    ScopedLockCtor(&lockC);
                    (*(VoidIntFn*)(*(u8**)ent + 0x18))(ent, 2);
                    ScopedLockDtor(&lockC, -1);
                    if (!(*(u32*)(*(u8**)(ent + 4) + 0x20) & 0x04000000)) {
                        s32* ev = (s32*)EventPost(0x64, ent);
                        if (ev != NULL) ev[1] = 0;
                    }
                    ClearBit1(ent);
                    u8* d = *(u8**)(ent + 4);
                    *(u32*)(d + 0x20) &= 0xFFFDF8FCu;
                    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x20000;
                    *(u8*)(*(u8**)(ent + 4) + 0x35) = 0;
                    s32 n = *(s32*)(*(u8**)(ent + 4) + 0x28);
                    if (n > 1000) {
                        *(s32*)(*(u8**)(ent + 4) + 0x28) = n + 1;
                        if (*(u32*)(*(u8**)(ent + 4) + 0x1C) & 0x10) (*(s32*)(gWorldState + 0xE4))++;
                    }
                }
            }
        }
    }

    // Stop the zone's placed effects.
    for (u32 j = 0; j < *(u32*)(z + 0x9C); j++) {
        u8* fx = (*(u8***)(z + 0x80))[j];
        if (fx != NULL && *(u8**)(fx + 0x1C) != NULL) ParticleEffectMgr_ReleaseGroup(gParticleEffectMgr, *(u8**)(fx + 0x1C));
    }
    fn_8020A68C(zone);
    if (*(u8**)(z + 0x100) != NULL) {
        UIScreen_RemoveFocusEntry(gScreenSets, *(u8**)(z + 0x100));
        *(u8**)(z + 0x100) = NULL;
    }
    ScopedLockDtor(&lockA, -1);
}
}

// The text of a name slot, or a default string when its first byte is zero.
// 0x80143310
extern "C" u8* IfTest_GetTypeName(u8* a3) {
    if ((s8)a3[4] == 0) return lbl_80375E24;
    return a3 + 4;
}

// 0x80143330
extern "C" u8* IfTest_GetName(u8* a3) {
    if ((s8)a3[0x104] == 0) return lbl_80375E4C;
    return a3 + 0x104;
}

extern "C" {
// 0x8018CD70
// Draws the screen sets for one pass. Pass 2 also runs the object's draw slot 0x1C and the
// UIWidgetWalkTree callback, then finishes with two GX pipe command pairs.
// Returns -1 when there is nothing to draw, else 0.
s32 ScreenSetsDraw(void* sets, s32 pass) {
    u8* s = (u8*)sets;
    if (gScreenSets == NULL) return -1;
    if (*(s32*)(s + 0x84) == 0) return -1;
    UIRenderModule_BeginFrame(gUiRenderModule);
    UIRenderModule_EndFrame(gUiRenderModule);
    ScreenSet_Draw(*(u8**)(s + 0x84), pass);
    if (pass == 2) {
        u8* obj = *(u8**)(s + 0x7C);
        if (obj != NULL && (*(s32*)(obj + 0x64) & 2)) {
            u8* sub = *(u8**)(obj + 0x138);
            s32 (*slot)(void*) = (s32 (*)(void*))(*(void**)(sub + 0x1C));
            slot(obj);
            obj = *(u8**)(s + 0x7C);
            if (*(s32*)(obj + 0x60) == 0) UIWidgetWalkTree(obj, (void*)fn_8018CD34, NULL);
        }
    }
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00000F;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x80000005;
    return 0;
}
}

// UI cells.
// 0x8018D1E4
extern "C" u8* ScreenSetsCurrent(u8* a3) { return *(u8**)(a3 + 0x84); }

// 0x8018D1EC
extern "C" u8* ScreenSetsFind(u8* a3, s32 a4) { return *(u8**)(a3 + a4 * 4 + 0x88); }

extern "C" {
// 0x8018D1FC
// Debug log (printf style): formats into the shared message buffer gLogTextBuffer, then logs it
// with GameLog(1, 1, "DEBUG - %s"). The original builds its va_list from the register save area.
void GameLogDebug(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsprintf((char*)gLogTextBuffer, fmt, ap);
    va_end(ap);
    GameLog(1, 1, "DEBUG - %s", (const char*)gLogTextBuffer);
}

// 0x8018D2B8
// printf-style debug log: formats into the shared buffer and logs it as "%s" (level 3, category 1).
void UILogDebugf(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsprintf((char*)gLogTextBuffer, fmt, ap);
    va_end(ap);
    GameLog(3, 1, "%s", (const char*)gLogTextBuffer);
}

// 0x8018D370
// Debug log (printf style): formats into the shared message buffer gLogTextBuffer, then logs it
// with GameLog(4, 1, "%s", buf). The original builds its va_list from the register save area.
void UIDebugLog(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vsprintf((char*)gLogTextBuffer, fmt, ap);
    va_end(ap);
    GameLog(4, 1, "%s", (const char*)gLogTextBuffer);   // lbl_805F9350
}
}

// 0x8018D4CC
extern "C" void UIFree(u8* a3) {
    if (gCurrentMemPool <= 0) {
        Heap_Free(lbl_80412BF8, (s32)a3);
        return;
    }
    BufferFree(a3);
}

extern "C" {
// 0x8018D70C
// Switches the UI cursor widget of a screen set to element `hash`: hides the old cursor, looks up
// the new one (falling back to the "Cursor" child widget), then shows it and registers the
// cursor controller object (+0x78).
void ScreenSetsActivate(u8* a, u32 hash) {
    u8* w;
    u8* cur = *(u8**)(a + 0x7c);
    if (cur != NULL) {
        w = fn_8019BF64(cur, 0x0517EA02u);
        if (w != NULL) ScreenSetsClearTint(w);
        w = fn_8019BF64(*(u8**)(a + 0x7c), 0x9C1EBBB8u);
        if (w != NULL) ScreenSetsClearTint(w);
        w = fn_8019BF64(*(u8**)(a + 0x7c), 0x382C6918u);
        if (w != NULL) (*(WidgetVFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
        if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), *(u8**)(a + 0x78));
        cur = *(u8**)(a + 0x7c);
        if (cur != NULL) {
            (*(WidgetVFn*)(*(u8**)(cur + 0x138) + 0x30))(cur, 2);
            if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), *(u8**)(a + 0x78));
        } else {
            UILogDebugf("UIEngine::ShowCursor : cursor not defined ...\n");
        }
        *(u8**)(a + 0x7c) = NULL;
    }
    *(u8*)(a + 0x80) = 0;
    cur = (u8*)UIFindElement(hash);
    *(u8**)(a + 0x7c) = cur;
    if (cur == NULL) {
        u8* g = (u8*)UIFindWidgetInCurrentSet(StringHash("Cursor"));
        if (g != NULL) {
            *(u8**)(a + 0x7c) = (u8*)UIWidgetFindChild(g, hash);
            *(u8*)(a + 0x80) = 1;
        }
    }
    u8* sets = (u8*)gScreenSets;
    if (*(u8**)(sets + 0x7c) != NULL) {
        w = fn_8019BF64(*(u8**)(sets + 0x7c), 0x0517EA02u);
        if (w != NULL) ScreenSetsClearTint(w);
        w = fn_8019BF64(*(u8**)(sets + 0x7c), 0x9C1EBBB8u);
        if (w != NULL) ScreenSetsClearTint(w);
        w = fn_8019BF64(*(u8**)(sets + 0x7c), 0x382C6918u);
        if (w != NULL) (*(WidgetVFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);
    }
    cur = *(u8**)(a + 0x7c);
    if (cur != NULL) {
        (*(WidgetVFn*)(*(u8**)(cur + 0x138) + 0x2c))(cur, 2);
        if (MotionRecognizers_GetList() != NULL) {
            if (*(u8**)(a + 0x78) == NULL) {
                u8* o = (u8*)MemAllocCounted(0xbc);
                if (o != NULL) o = ScreenspacePositionDetector_Construct(o, 0);
                *(u8**)(a + 0x78) = o;
                *(f32*)(o + 0xb0) = 1.0f;
                *(f32*)(o + 0xb4) = 1.25f;
            }
            PtrListAddUnique(MotionRecognizers_GetList(), *(u8**)(a + 0x78));
        }
    } else {
        UILogDebugf("UIEngine::ShowCursor : cursor not defined ...\n");
    }
}

// 0x80190AFC
// Group element only (type +0x60 == 0): calls handler slot 0x2C with id 0x1000.
void UIGroup_DisableHitTest(u32 a0) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 0) {
            UILogDebugf(gUIStringBlock + 0x378, FormatHashString(a0));
            return;
        }
        (*(void (**)(void*, s32))(*(u8**)(el + 0x138) + 0x2c))(el, 0x1000);
    }
}

// 0x80190BC8
// Group element only (type +0x60 == 0): calls handler slot 0x30 with id 0x1000.
void UIGroup_EnableHitTest(u32 a0) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 0) {
            UILogDebugf(gUIStringBlock + 0x378, FormatHashString(a0));
            return;
        }
        (*(void (**)(void*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 0x1000);
    }
}

// 0x80195570
// Remove entry arg1 from the array at arg0 (count +0, capacity +4, stride +8, base +0x10) by shifting the tail down.
void UIList_RemoveAt(u8* arg0, s32 arg1) {
    s32 count = *(s32*)(arg0 + 0x0);
    s32 stride;
    u8* dst;

    if (arg1 == count) {
        *(s32*)(arg0 + 0x0) = count - 1;
        return;
    }
    if (arg1 < 0 || arg1 >= *(s32*)(arg0 + 0x4)) {
        dst = NULL;
    } else {
        dst = *(u8**)(arg0 + 0x10) + arg1 * *(s32*)(arg0 + 0x8);
    }
    stride = *(s32*)(arg0 + 0x8);
    memcpy(dst, dst + stride, stride * (count - arg1));
    *(s32*)(arg0 + 0x0) = *(s32*)(arg0 + 0x0) - 1;
}

// 0x80195608
// Inserts a copy of elem at index idx + 1 of the list (count +0, capacity +4, element size +8,
// data +0x10), shifting later elements up. Out-of-range slots resolve to NULL. Returns 0.
s32 UIList_Realloc(u8* list, void* elem, s32 idx) {
    if (*(s32*)(list + 0x0) + 1 > *(s32*)(list + 0x4)) {
        UIDebugLog(gUIStrListReallocStreaming);
    }
    s32 n = *(s32*)(list + 0x0);
    if (idx == n - 1) {
        memcpy(ListSlot(list, n), elem, *(s32*)(list + 0x8));
        *(s32*)(list + 0x0) = *(s32*)(list + 0x0) + 1;
        return 0;
    }
    s32 size = *(s32*)(list + 0x8);
    u8* dst = ListSlot(list, n);
    idx += 1;
    while (n > idx && n > 0) {
        u8* to = ListSlot(list, n);
        dst = ListSlot(list, n - 1);
        memcpy(to, dst, size);
        n -= 1;
    }
    memcpy(dst, elem, *(s32*)(list + 0x8));
    *(s32*)(list + 0x0) = *(s32*)(list + 0x0) + 1;
    return 0;
}

// 0x80197D04
// Prints a debug string, then calls virtual slot 0x8 of arg0 with the clip-less argument set
// (0x7FFFFFFF in the r5 slot, the other arguments forwarded from the caller).
void UIFont_DrawClippedString(u8* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 farg0) {
    (void)arg2;  // r5 is overwritten with 0x7FFFFFFF before the virtual call
    UILogDebugf(lbl_80382314);
    (*(VFn8*)(*(u8**)arg0 + 0x8))(arg0, arg1, 0x7FFFFFFF, arg3, arg4, arg5, arg6, farg0);
}

// 0x80197EC4
// Loads the font "fonts\<name>.rf" into arg0+0x8 (NULL on failure). The file is read into a new
// UIFont block; the block is freed again when UIRfFont_LoadAlbum reports fewer entries than it holds.
void UIFont_Load(u8* arg0, const char* arg1) {
    char path[0x100];   // stack path buffer (size from the frame layout)
    u8 handle[0x10];    // stack file handle (size from the frame layout)
    s32 size;
    u8* font = NULL;

    SysSprintf(path, "fonts\\%s.rf", arg1);
    if (FileBuffer_Load(handle, path) != 0) {
        size = fn_801EE504(handle);
        font = (u8*)UIEngineAlloc(size, "UIFont.h", &lbl_805F93BC, 0x43);
        ReadCursor_Read(handle, font, size, 1);
        ReadCursor_Free(handle);
    }
    if (font == NULL) {
        *(u8**)(arg0 + 0x8) = NULL;
        return;
    }
    UIFont_ByteSwap(font);
    fn_801894B8(font);
    if (UIRfFont_LoadAlbum(arg0, font, arg1) < (s32)*(u8*)(font + 0x3)) {
        UIFree(font);
        *(u8**)(arg0 + 0x8) = NULL;
        return;
    }
    *(u8**)(arg0 + 0x8) = font;
}

// 0x801981FC
// Advances the timer at +0x18 by arg1 while the limit at +0x1C is positive. When the timer reaches
// the limit, or +0xC is zero, the timer and +0x14 are reset. Then polls the pad (channel 0) into the
// input block at +0xC. Returns 0.
s32 UIInput_Update(u8* arg0, f32 arg1) {
    f32 limit;
    f32 t;

    *(s32*)(arg0 + 0x10) = *(s32*)(arg0 + 0xC);
    *(s32*)(arg0 + 0x14) = *(s32*)(arg0 + 0xC);
    limit = *(f32*)(arg0 + 0x1C);
    if (limit > lbl_805FF918) {
        t = *(f32*)(arg0 + 0x18) + arg1;
        *(f32*)(arg0 + 0x18) = t;
        if (t >= limit || *(s32*)(arg0 + 0xC) == 0) {
            *(f32*)(arg0 + 0x18) = lbl_805FF918;
            *(s32*)(arg0 + 0x14) = 0;
        }
    }
    UIInput_StickToDirection(0, PadGetHeld(0), arg0 + 0xC);
    return 0;
}
}

// 0x80198290
extern "C" s32 fn_80198290(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x8) = a4;
    return 0;
}

// 0x8019829C
extern "C" s32 fn_8019829C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x1C) = f1;
    return 0;
}

extern "C" {
// 0x80198350
// Stick-to-direction flags: writes the held-buttons word to out, then, if the pad object
// (gUIPadState) has flag 2, ORs in a direction bit (0x10000/0x20000 for X, 0x8000/0x4000 for Y)
// for the dominant stick axis when it is past the dead zone.
void UIInput_StickToDirection(s32 pad, u32 held, u8* out) {
    if (out == NULL) {
        return;
    }
    *(u32*)out = held;
    if ((*(s32*)((u8*)gUIPadState + 0x4) & 2) == 0) {
        return;
    }
    f32 x;
    f32 y;
    StickRead(pad * 0x10 + 0xE, &x, &y);
    f32 ax = x < 0.0f ? -x : x;
    f32 ay = y < 0.0f ? -y : y;
    u32* flags = (u32*)out;
    if (ax >= ay) {
        if (x < lbl_805FF91C) {
            *flags |= 0x10000u;
            return;
        }
        if (x > lbl_805FF920) {
            *flags |= 0x20000u;
        }
    } else {
        if (y < lbl_805FF91C) {
            *flags |= 0x8000u;
            return;
        }
        if (y > lbl_805FF920) {
            *flags |= 0x4000u;
        }
    }
}

// 0x80198438
// Per-frame update of the UI screen stack (count at +0x60, screens at +0x40+i*4): updates the top
// screen via vslot 0x28, then every screen via vslot 0x18 + UIScreen_StartTransition from top to bottom, and
// swaps the active screen (gScreenSets +0x70 new, +0x74 previous), playing the hide anim on the old one.
s32 ScreenSet_Update(u8* p, f32 dt) {
    if (ZoneIsLoaded(gWorldState, *(s32*)(p + 0x4)) != 0) {
        s32 n = *(s32*)(p + 0x60);
        if (n >= 1) {
            u8* top = *(u8**)(p + n * 4 + 0x3c);
            (*(void (**)(u8*, f32))(*(u8**)(top + 0x138) + 0x28))(top, dt);
        }
        u8* gs = (u8*)gScreenSets;
        *(u8**)(gs + 0x70) = NULL;
        for (s32 i = *(s32*)(p + 0x60) - 1; i >= 0; i--) {
            u8* scr = *(u8**)(p + 0x40 + i * 4);
            (*(void (**)(u8*, f32))(*(u8**)(scr + 0x138) + 0x18))(scr, dt);
            UIScreen_StartTransition(*(u8**)(p + 0x40 + i * 4));
        }
        gs = (u8*)gScreenSets;
        u8* prev = *(u8**)(gs + 0x74);
        if (prev != NULL && *(s32*)(prev + 0xbc) == 0 && prev != *(u8**)(gs + 0x70)) {
            if (*(s32*)(prev + 0x60) == 4) {
                if (*(u8*)(prev + 0x16c) != 0) {
                    *(u8*)(prev + 0x16c) = 0;
                    UIPlayAnim(*(u8**)((u8*)gScreenSets + 0x74), 0xF5A9CE6Cu);
                }
            } else {
                UIPlayAnim(prev, 0xF5A9CE6Cu);
            }
        }
        gs = (u8*)gScreenSets;
        u8* cur = *(u8**)(gs + 0x70);
        if (cur != NULL && (*(u8**)(gs + 0x74) != cur || *(s32*)(cur + 0x60) == 4)) {
            (*(void (**)(u8*))(*(u8**)(cur + 0x138) + 0x3c))(cur);
        }
        gs = (u8*)gScreenSets;
        *(u8**)(gs + 0x74) = *(u8**)(gs + 0x70);
    }
    return 0;
}

// 0x801985BC
// Draws one screen set: for each widget on the stack (count +0x60, array +0x40) clears the
// depth buffer, collects the draw list (+0xC count, +0x10 array) through UIScreen_CollectDrawList, sorts it,
// and draws every non-hidden entry through its slot 0x1C (with the optional second object at
// +0x130 first), switching the BP mode between 3 and 7 by flag 0x80. Returns 0.
s32 ScreenSet_Draw(u8* set, s32 pass) {
    for (s32 w = 0; w < *(s32*)(set + 0x60); w++) {
        u8* widget = *(u8**)(set + 0x40 + w * 4);
        RendClear(4, 0, 0, 1.0f);
        *(s32*)(set + 0xC) = 0;
        UIScreen_CollectDrawList(widget, pass, set + 0x8);
        if (WidgetBlocks(*(u8**)(set + 0x40 + w * 4)) == 1) {
            Fader_Disable();
        }
        s32 mode = 3;
        if (*(s32*)(set + 0xC) != 0) {
            fn_80336FE0(*(void**)(set + 0x10), *(s32*)(set + 0xC), 4, (void*)UIElement_CompareDepth);
            for (s32 i = 0; i < *(s32*)(set + 0xC); i++) {
                u8* obj = *(u8**)(*(u8**)(set + 0x10) + i * 4);
                u32 flags = *(u32*)(obj + 0x64);
                if (!(flags & 0x40)) {
                    s32 newMode = (flags & 0x80) ? 7 : 3;
                    if (newMode != mode) {
                        GXWGFifo._u8 = 0x61;
                        mode = newMode;
                        GXWGFifo._u32 = 0xFE00000Eu;
                        GXWGFifo._u8 = 0x61;
                        GXWGFifo._u32 = (u32)(newMode * 2) | 0x40000000u;
                    }
                    PortUiGroupMark(obj, widget);   // PC port: widescreen, the widget's UI group (port_gx.cpp)
                    if (*(u8**)(obj + 0x130) != NULL) {
                        GXWGFifo._u8 = 0x61;
                        GXWGFifo._u32 = 0xFE000018u;
                        GXWGFifo._u8 = 0x61;
                        GXWGFifo._u32 = 0x41000000u;
                        u8* sub = *(u8**)(obj + 0x130);
                        (*(VFnVoid*)(*(u8**)(sub + 0x138) + 0x1C))(sub);
                        GXWGFifo._u8 = 0x61;
                        GXWGFifo._u32 = 0xFE000018u;
                        GXWGFifo._u8 = 0x61;
                        GXWGFifo._u32 = 0x41000018u;
                    }
                    (*(VFnVoid*)(*(u8**)(obj + 0x138) + 0x1C))(obj);
                }
            }
        }
        PortUiGroupMark(NULL, NULL);        // PC port: no UI group after the screen
        PortModIgorAfterScreen(set, w, widget);   // PC port: mods' buttons and screens over I.G.O.R. (port_modigor.cpp)
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0xFE00000Eu;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0x40000006u;
    }
    return 0;
}

// 0x801987BC
// Pushes a screen onto the screen set's stack (up to the count at +0x60, entries from +0x40).
// Logs the push, refuses with -1 if the screen is already on the stack, otherwise activates it
// (virtual slot 0x2C of the vtable at +0x138), registers its callback, and refreshes the set.
s32 UIScreenSet_PushScreen(u8* arg0, u8* arg1) {
    char buf[64];
    memset(buf, 0, sizeof(buf));
    SysSprintf(buf, "PushScreen, Screen: %d", *(s32*)(arg1 + 0x0));
    ZoneLog(gSirLoader, buf);
    s32 n = *(s32*)(arg0 + 0x60);
    for (s32 i = 0; i < n; i++) {
        if (*(u8**)(arg0 + 0x40 + i * 4) == arg1) {
            UILogDebugf("ScreenSet - Screen duplicate already on stack ...\n");
            return -1;
        }
    }
    typedef void (*ActivateFn)(u8* self, s32 a);
    (*(ActivateFn*)(*(u8**)(arg1 + 0x138) + 0x2C))(arg1, 1);
    UIWidgetWalkTree(arg1, (void*)fn_80199054, NULL);
    s32 cnt = *(s32*)(arg0 + 0x60);
    *(u8**)(arg0 + 0x40 + cnt * 4) = arg1;
    *(s32*)(arg0 + 0x60) = cnt + 1;
    if (*(s32*)(arg1 + 0x144) != 0) UIActivationGrid_Reset(*(void**)(arg1 + 0x144));
    UIScreen_OnPush(arg1);
    fn_80198290((u8*)gUIPadState, 2);
    fn_8019829C((u8*)gUIPadState, *(f32*)(arg1 + 0x148));
    fn_8018DEF4(gScreenSets);
    *(s32*)((u8*)gScreenSets + 0x74) = 0;
    return 0;
}

// 0x8019892C
// Pops the top widget of the screen set's stack: runs the UI-engine notification, calls
// Fader_Enable when no remaining widget is a blocking one, clears the popped widget's callbacks,
// and hands the new top widget's value at +0x148 to gUIPadState. Returns 0.
s32 ScreenSet_PopScreen(u8* set) {
    if (*(s32*)(set + 0x60) > 0) {
        fn_8018DEF4(gScreenSets);
        s32 top = *(s32*)(set + 0x60) - 1;
        *(s32*)(set + 0x60) = top;
        u8* closing = *(u8**)(set + 0x40 + top * 4);
        s32 blocking = 0;
        for (s32 i = 0; i < *(s32*)(set + 0x60); i++) {
            if (WidgetBlocks(*(u8**)(set + 0x40 + i * 4))) {
                blocking = 1;
                break;
            }
        }
        if (blocking == 0) {
            Fader_Enable();
        }
        UIWidgetWalkTree(closing, (void*)fn_80199094, NULL);
        UIWidgetWalkTree(closing, (void*)UIParticleEffect_ReleaseIfDone, NULL);
        UIScreen_StopLoopingSfx(closing);
        s32 left = *(s32*)(set + 0x60);
        if (left > 0) {
            u8* next = *(u8**)(set + 0x3C + left * 4);
            fn_80198290((u8*)gUIPadState, 2);
            fn_8019829C((u8*)gUIPadState, *(f32*)(next + 0x148));
        }
    }
    *(s32*)((u8*)gScreenSets + 0x74) = 0;
    return 0;
}

// 0x80198C78
// Closes every widget of the screen set (widget list at +0x40, count at +0x60), topmost first:
// pops it, clears its callbacks (fn_80199094 / UIParticleEffect_ReleaseIfDone / UIScreen_StopLoopingSfx) and calls Fader_Enable
// when no remaining widget is a blocking one (type "loading", or 0x1B6732BB with flag 2 on its
// child 0x8DC6BEC1). The new top widget's value at +0x148 is handed to gUIPadState. Returns 0.
s32 UIScreenSet_CloseAllWidgets(u8* set) {
    while (*(s32*)(set + 0x60) != 0) {
        if (*(s32*)(set + 0x60) > 0) {
            fn_8018DEF4(gScreenSets);
            s32 top = *(s32*)(set + 0x60) - 1;
            *(s32*)(set + 0x60) = top;
            u8* closing = *(u8**)(set + 0x40 + top * 4);
            s32 blocking = 0;
            for (s32 i = 0; i < *(s32*)(set + 0x60); i++) {
                u8* w = *(u8**)(set + 0x40 + i * 4);
                if (w != NULL) {
                    u32 type = *(u32*)w;
                    if (type == 0x6825C6AEu) {  // "loading"
                        blocking = 1;
                    } else if (type == 0x1B6732BBu) {
                        u8* child = (u8*)UIWidgetFindChild(w, 0x8DC6BEC1u);
                        if (*(u32*)(child + 0x64) & 2) blocking = 1;
                    }
                }
                if (blocking) break;
            }
            if (blocking == 0) Fader_Enable();
            UIWidgetWalkTree(closing, (void*)fn_80199094, NULL);
            UIWidgetWalkTree(closing, (void*)UIParticleEffect_ReleaseIfDone, NULL);
            UIScreen_StopLoopingSfx(closing);
            s32 left = *(s32*)(set + 0x60);
            if (left > 0) {
                u8* next = *(u8**)(set + 0x3C + left * 4);
                fn_80198290((u8*)gUIPadState, 2);
                fn_8019829C((u8*)gUIPadState, *(f32*)(next + 0x148));
            }
        }
        *(s32*)((u8*)gScreenSets + 0x74) = 0;
    }
    return 0;
}
}

// 0x80198E20
extern "C" u8* fn_80198E20(u8* a3) {
    u32 index = *(u32*)(a3 + 0x60);
    return *(u8**)(a3 + (index << 2) + 0x3C);
}

extern "C" {
// 0x80198F18
// Tail call to the screen set element lookup.
void* ScreenSetFindElement(void* set, u32 hash) {
    return ScreenSet_FindScreen(set, hash);
}

// 0x8019BE40
// Sends a play-animation event (the animation hash) to the widget.
void UIPlayAnim(void* w, u32 anim) {
    u32 ev = anim;
    UIElement_PlayUIAnimByHash((u8*)w, &ev);
}

// 0x8019BFF8
// Walks the child tree of a widget (children at +0x120, siblings at +0x124): cb(child, arg) returns
// 0 to descend into the child, -7 to skip it, anything else (-6) to stop this level.
void UIWidgetWalkTree(void* obj, void* cb, void* arg) {
    u8* c;
    s32 r;

    for (c = *(u8**)((u8*)obj + 0x120); c != NULL; c = *(u8**)(c + 0x124)) {
        r = ((TreeVisitFn)cb)(c, arg);
        if (r == 0) {
            UIWidgetWalkTree(c, cb, arg);
        } else if (r != -7) {
            break;
        }
    }
}

// 0x8019EFC8
// Sets the text of a UIText element (el + 0x170 buffer, length at +0x150, capacity at +0x168).
// Skips work when the same string is set again on an element with flag 0x10000 and a == 0.
// Allocates the buffers on first use (capacity = length + 1, max 0x1000; 0x1E for NULL text),
// chops over-long strings with a log, copies the text, then sends the layout message (vtable
// slot 0x2C or 0x30 of the object at +0x138) and refreshes the screen set. (The asm leaves 0 in
// r3 on both exits; every caller treats it as void.)
void UISetText(void* elp, const char* text, s32 a) {
    u8* el = (u8*)elp;
    *(s32*)(el + 0x1E8) = 0;
    if (*(u32*)(el + 0x64) & 0x10000) {
        *(f32*)(el + 0x14C) = 0.0f;   // lbl_805FF958
    } else {
        *(f32*)(el + 0x14C) = 1.0f + ((f32)*(s32*)(el + 0x150) / lbl_805F9408);   // lbl_805FF95C
    }
    if (a == 0 && *(const char**)(el + 0x174) == text && (*(u32*)(el + 0x64) & 0x10000)) {
        if (*(u32*)(el + 0x1EC) > 1) UIText_CacheCurrentPage(el);
        return;
    }
    char* buf = *(char**)(el + 0x170);
    *(const char**)(el + 0x174) = text;
    if (buf == NULL) {
        if (text != NULL) {
            s32 len = UITextMeasureFormatLength(text);
            *(s32*)(el + 0x150) = len;
            if (len >= 0x1000) *(s32*)(el + 0x150) = 0xFFF;
            *(s32*)(el + 0x168) = *(s32*)(el + 0x150) + 1;
            char* b = (char*)UIEngineAlloc(*(s32*)(el + 0x150) + 1, "UIText.cpp", &lbl_805F940C, 0x4E7);
            *(char**)(el + 0x170) = b;
            memset(b, 0, *(s32*)(el + 0x168));
            *(void**)(el + 0x178) = UIEngineAlloc(*(s32*)(el + 0x168) * 4, "UIText.cpp", &lbl_805F940C, 0x4E9);
        } else {
            *(s32*)(el + 0x150) = 0x1D;
            *(s32*)(el + 0x168) = 0x1E;
            char* b = (char*)UIEngineAlloc(0x1E, "UIText.cpp", &lbl_805F940C, 0x4F0);
            *(char**)(el + 0x170) = b;
            memset(b, 0, *(s32*)(el + 0x168));
            *(void**)(el + 0x178) = UIEngineAlloc(*(s32*)(el + 0x168) * 4, "UIText.cpp", &lbl_805F940C, 0x4F2);
        }
        if (*(void**)(el + 0x1E0) == NULL) {
            *(void**)(el + 0x1E0) = UIEngineAlloc(0x200, "UIText.cpp", &lbl_805F940C, 0x4F7);
        }
    } else if (text == NULL) {
        *buf = 0;
        *(s32*)(el + 0x150) = 0;
        *(s32*)(el + 0x1EC) = 1;
    } else {
        s32 len = UITextMeasureFormatLength(text);
        if (len > *(s32*)(el + 0x168) - 1) {
            UILogDebugf("UIText : set string chopped \"%s\" to %d chars due to buffer overflow ...\n", text);
            *(s32*)(el + 0x150) = *(s32*)(el + 0x168) - 1;
        } else {
            *(s32*)(el + 0x150) = len;
        }
    }
    if (text != NULL) {
        s32 cap = *(s32*)(el + 0x168);
        char* b = *(char**)(el + 0x170);
        strncpy(b, text, cap - 1);
        b[cap - 1] = 0;
        *(u8*)(el + 0x1F0) = 1;
        UIText_BuildCharColours(el);
    } else {
        **(char**)(el + 0x170) = 0;
    }
    if (UIText_SubstituteText(el) != 0) {
        (*(VFnII*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x20000);
    } else {
        (*(VFnII*)(*(u8**)(el + 0x138) + 0x30))(el, 0x20000);
    }
    *(s32*)((u8*)gScreenSets + 0x6C) = 1;
    UIText_WordWrap(el);
}

// 0x8019F2A8
// Sets a UI element's text to the decimal number n.
void UISetNumber(void* el, s32 n) {
    char buf[0x28];
    SysSprintf(buf, "%d", n);
    UISetText(el, buf, 1);
}

// 0x8019F2F4
// Shows n on the element as text, with an explicit sign ("%+d").
void UISetNegativeNumber(void* el, s32 n) {
    char buf[16];
    SysSprintf(buf, "%+d", n);
    UISetText(el, buf, 1);
}
}

// 0x801A11FC
extern "C" s32 UISetTexture(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x144) = a4;
    return 0;
}

extern "C" {
// 0x801AA218
// UI key frame interpolation: evaluates the 4-float value between key frames `k0` and `k1` at
// time `pos` into `out` (via `buf`, or a local when null). The mode at k0+0x20 picks the curve:
// 0 linear, 1 cosine ease, 2 hold, 3 quadratic, 4 ease-out; others log an error.
void UIKeyFrame_Interpolate(u8* out, u8* k0, u8* k1, f32* buf, f32 pos) {
    f32 local[4];
    if (buf == NULL) buf = local;

    f32 t0 = *(f32*)(k0 + 0x0);
    f32 span = *(f32*)(k1 + 0x0) - t0;
    f32 t;
    if (span != 0.0f) {
        t = (pos - t0) / span;
    } else {
        t = 1.0f;
    }

    s32 mode = *(s32*)(k0 + 0x20);
    switch (mode) {
    case 0:
        for (int i = 0; i < 4; i++) {
            f32 a = *(f32*)(k0 + 0x10 + i * 4);
            f32 b = *(f32*)(k1 + 0x10 + i * 4);
            buf[i] = (b - a) * t + a;
        }
        break;
    case 1: {
        f32 w = 0.5f * (1.0f + cosf(1.5707964f * (0.011111111f * (180.0f * t))));
        f32 iw = 1.0f - w;
        for (int i = 0; i < 4; i++) {
            f32 a = *(f32*)(k0 + 0x10 + i * 4);
            f32 b = *(f32*)(k1 + 0x10 + i * 4);
            buf[i] = a * w + b * iw;
        }
        break;
    }
    case 2:
        for (int i = 0; i < 4; i++) buf[i] = *(f32*)(k0 + 0x10 + i * 4);
        break;
    case 3: {
        f32 u = t * t;
        f32 iu = 1.0f - u;
        for (int i = 0; i < 4; i++) {
            f32 a = *(f32*)(k0 + 0x10 + i * 4);
            f32 b = *(f32*)(k1 + 0x10 + i * 4);
            buf[i] = a * iu + b * u;
        }
        break;
    }
    case 4: {
        f32 u = 2.0f * t + -(t * t);
        f32 iu = 1.0f - u;
        for (int i = 0; i < 4; i++) {
            f32 a = *(f32*)(k0 + 0x10 + i * 4);
            f32 b = *(f32*)(k1 + 0x10 + i * 4);
            buf[i] = a * iu + b * u;
        }
        break;
    }
    default:
        UIDebugLog("UIKeyFrame : invalid iterp. type %d ...\n", mode);
        break;
    }
    *(f32*)(out + 0x0) = buf[0];
    *(f32*)(out + 0x4) = buf[1];
    *(f32*)(out + 0x8) = buf[2];
    *(f32*)(out + 0xC) = buf[3];
}

// 0x801AA898
// Finds the first key frame in the track's list whose value equals farg0. Returns NULL
// after logging when the list is empty; returns NULL when a key is past farg0 first.
u8* UIAnimTrack_FindKeyFrame(u8* arg0, s32 a4, f32 farg0) {
    u8* list = *(u8**)(arg0 + 0x4);
    if (list == NULL) {
        UILogDebugf(lbl_80383820, a4);
        return NULL;
    }
    s32 count = fn_8019555C(list);
    u8* entry = NULL;
    s32 i = 0;
    while (i < count) {
        entry = StridedArray_GetAt(*(u8**)(arg0 + 0x4), i);
        if (farg0 == UIAnimKey_GetTime(entry)) break;
        if (UIAnimKey_GetTime(entry) > farg0) {
            entry = NULL;
            break;
        }
        i++;
    }
    if (i < count) return entry;
    return NULL;
}

// 0x801AAC08
// UIAnimTrack apply: reads the current key value (4 floats) and writes 1..4 components
// (or an int for type 0) to the target at +0x18, optionally adding the base values at +0x20.
s32 UIAnimTrack_Evaluate(u8* p, f32 pos) {
    f32 v[4];
    if (*(u8**)(p + 0x10) != NULL) {
        UIKeyFrame_Interpolate((u8*)v, *(u8**)(p + 0xC), *(u8**)(p + 0x10), NULL, pos);
    } else {
        UIAnimTrack_GetValue((u8*)v, *(u8**)(p + 0xC));
    }
    u8* dst = *(u8**)(p + 0x18);
    switch (*(s32*)(p + 0x14)) {
    case 0:
        if (*(u8*)(p + 0x1C) != 0) {
            *(s32*)dst = *(s32*)(p + 0x20) + (s32)v[0];
        } else {
            *(s32*)dst = (s32)v[0];
        }
        break;
    case 1:
        if (*(u8*)(p + 0x1C) != 0) {
            *(f32*)dst = *(f32*)(p + 0x20) + v[0];
        } else {
            *(f32*)dst = v[0];
        }
        break;
    case 2:
        if (*(u8*)(p + 0x1C) != 0) {
            *(f32*)(dst + 0x0) = *(f32*)(p + 0x20) + v[0];
            *(f32*)(dst + 0x4) = *(f32*)(p + 0x24) + v[1];
        } else {
            *(f32*)(dst + 0x0) = v[0];
            *(f32*)(dst + 0x4) = v[1];
        }
        break;
    case 3:
        if (*(u8*)(p + 0x1C) != 0) {
            *(f32*)(dst + 0x0) = *(f32*)(p + 0x20) + v[0];
            *(f32*)(dst + 0x4) = *(f32*)(p + 0x24) + v[1];
            *(f32*)(dst + 0x8) = *(f32*)(p + 0x28) + v[2];
        } else {
            *(f32*)(dst + 0x0) = v[0];
            *(f32*)(dst + 0x4) = v[1];
            *(f32*)(dst + 0x8) = v[2];
        }
        break;
    case 4:
        if (*(u8*)(p + 0x1C) != 0) {
            *(f32*)(dst + 0x0) = *(f32*)(p + 0x20) + v[0];
            *(f32*)(dst + 0x4) = *(f32*)(p + 0x24) + v[1];
            *(f32*)(dst + 0x8) = *(f32*)(p + 0x28) + v[2];
            *(f32*)(dst + 0xC) = *(f32*)(p + 0x2C) + v[3];
        } else {
            *(f32*)(dst + 0x0) = v[0];
            *(f32*)(dst + 0x4) = v[1];
            *(f32*)(dst + 0x8) = v[2];
            *(f32*)(dst + 0xC) = v[3];
        }
        break;
    default:
        UIDebugLog(lbl_80383850);
        break;
    }
    return 0;
}

// Decodes a byte string into 16-bit characters: 0xFF starts a two-byte char whose
// second byte is the low byte, the rest are single bytes. Terminated with a 0 char.
// 0x801BA6F4
void UIText_DecodeByteString(void* font, u16* out, const u8* str) {
    u32 hi = 0;
    s32 pending = 0;

    (void)font;
    while (*str != 0) {
        u8 c = *str;
        if (pending != 0) {
            hi = ((u32)c << 8) & 0xFF00;
            pending = 0;
        } else if (c == 0xFF) {
            pending = 1;
        } else {
            *out = (u16)(hi | c);
            out++;
        }
        str++;
    }
    *out = 0;
}

// 0x801BA74C
// Measures text (u16 chars start..end, stops at 0) with the font glyph table (+8 map, +0xC glyphs of 0xC
// bytes, width at +8). Outputs width to *outW and height to *outH; with the setting on it handles
// multi-line text (widest line).
void FontMeasureText(u8* font, u16* text, s32 start, u32 end, f32* outW, f32* outH) {
    if (EngineGetGameSettings()->skipDebugOverlay != 0) {
        f32 maxW = lbl_805FFBB4;
        u16* c = text + start;
        *outW = lbl_805FFBB4;
        while ((u32)start <= end && *c != 0) {
            u16 g = (*(u16**)(font + 0x8))[*c];
            *outW = *outW + *(f32*)(*(u8**)(font + 0xC) + g * 0xC + 0x8);
            if (*c == 0xA || *c == 0xD) {
                if (*outW > maxW) maxW = *outW;
                *outW = lbl_805FFBB4;
            }
            c++;
            start++;
        }
        if (maxW > *outW) *outW = maxW;
        *outW = *outW * (*(f32*)(font + 0x18) / *(f32*)(font + 0x10));
        *outH = lbl_805FFBB0;
    } else {
        u16* c = text + start;
        *outW = lbl_805FFBB4;
        while ((u32)start <= end && *c != 0) {
            u16 g = (*(u16**)(font + 0x8))[*c];
            c++;
            start++;
            *outW = *outW + *(f32*)(*(u8**)(font + 0xC) + g * 0xC + 0x8);
        }
        *outW = *outW * *(f32*)(font + 0x18);
        *outH = *(f32*)(font + 0x10);
    }
}

// 0x801BA930
// Wrapper: forwards the string (with its length) and fixed defaults (0,0,0,1.0) to FontDrawText.
void* FontDrawString(u8* a0, u8* str, u32 a2, u32 a3, u32 a4, u32 a5) {
    u32 len = (u32)strlen((const char*)str);
    return FontDrawText(a0, 1, str, 0, len, (u32*)(uintptr_t)a2, a3, (s32)a4, 0.0f, 0.0f, 0.0f, 1.0f, (s32)a5);
}
}

// 0x801BA9BC
extern "C" s32 fn_801BA9BC(void) {
    return 0;
}

extern "C" {
// 0x801BB530
// Writes a byte index into out: 0 when the entry is empty, else the entry's index plus 1
// (taken from +0xC when that is set, else +0x4).
void fn_801BB530(u8* arg0, u8* arg1) {
    u8* obj = *(u8**)arg0;
    if (*(u8*)(obj + 0x44) == 0 || arg1 == NULL) {
        return;
    }
    s32 idx = *(s32*)(arg0 + 0x4);
    if (idx == -1) {
        *arg1 = 0;
        return;
    }
    s32 alt = *(s32*)(arg0 + 0xC);
    if (alt != -1) {
        idx = alt;
    }
    *arg1 = (u8)(idx + 1);
}

// Pops the next entry off the queue at arg0: when the queue is non-empty, sets the
// cursor to -1 and to (first byte of arg1 - 1) and restarts from the first step (1);
// otherwise restarts with 0. The callee fn_801BB478 does the actual work.
// 0x801BB57C
void QueuePopNext(u8* arg0, u8* arg1) {
    u8* sub = *(u8**)arg0;

    if (*(u8*)(sub + 0x44) == 0) {
        return;
    }
    if (arg1 != NULL) {
        *(s32*)(arg0 + 0x4) = -1;
        *(s32*)(arg0 + 0xC) = (s32)*arg1 - 1;
        fn_801BB478(arg0, 1);
    } else {
        fn_801BB478(arg0, 0);
    }
}

// 0x801BB5BC
// Per-frame step of a UI state machine (hud): counts down the timer at +0x4C, then (unless the
// pause bits are set) moves from the current state (+0x4) to the pending one (+0xC), running the
// old state's exit (vtable +0x14) and the new state's enter (+0x10), pumps the event queue and
// updates the current state. Flags are at +0x28.
void HudUpdateScreens(u8* arg0, f32 farg0) {
    if (!(*(u32*)(arg0 + 0x28) & 0x800)) {
        *(f32*)(arg0 + 0x4C) = *(f32*)(arg0 + 0x4C) - farg0;
    }
    if (*(f32*)(arg0 + 0x4C) < 0.0f) {
        *(f32*)(arg0 + 0x4C) = 0.0f;
    }
    u32 flags = *(u32*)(arg0 + 0x28);
    if (flags & 0x400) {
        return;
    }
    u32 cleared = flags & ~0x100u;
    *(u32*)(arg0 + 0x28) = cleared;
    if (!(flags & 1)) {
        if (cleared & 0x80) {
            u8* m = *(u8**)arg0;
            s32 next = *(s32*)(arg0 + 0xC);
            bool nextOk = (m != NULL) && (next > -1) && (next < *(s32*)(m + 4));
            if (nextOk) {
                s32 cur = *(s32*)(arg0 + 0x4);
                bool curOk = (m != NULL) && (cur > -1) && (cur < *(s32*)(m + 4));
                if (curOk) {
                    u8* st = *(u8**)m + cur * 0x30;
                    (*(StateFn*)(*(u8**)st + 0x14))(st, arg0);
                }
                s32 n = *(s32*)(arg0 + 0xC);
                *(s32*)(arg0 + 0x4) = n;
                *(s32*)(arg0 + 0xC) = -1;
                u8* ns = **(u8***)arg0 + n * 0x30;
                if (*(u32*)(ns + 0x1C) & 1) {
                    *(s32*)(arg0 + 0xC) = n;
                }
                u8* st = **(u8***)arg0 + *(s32*)(arg0 + 0x4) * 0x30;
                (*(StateFn*)(*(u8**)st + 0x10))(st, arg0);
                *(u32*)(arg0 + 0x28) = *(u32*)(arg0 + 0x28) | 0x30;
            } else {
                u8* sub = m + 0x34;
                u8* state = (*(StateSubFn*)(*(u8**)sub + 0x18))(sub);
                HudFollowTransition(arg0, sub, state);
            }
            *(u32*)(arg0 + 0x28) = *(u32*)(arg0 + 0x28) & ~0x80u;
        } else {
            u8* sub = *(u8**)arg0 + 0x34;
            u8* state = (*(StateSubFn*)(*(u8**)sub + 0x18))(sub);
            HudFollowTransition(arg0, sub, state);
        }
        *(u32*)(arg0 + 0x28) = *(u32*)(arg0 + 0x28) | 1;
    }
    *(u32*)(arg0 + 0x28) = (*(u32*)(arg0 + 0x28) | 2) & ~0x3Cu;
    void* queued = *(void**)(arg0 + 0x10);
    EventMgrDispatchTo(gEventMgr, queued, (void*)(queued != NULL ? (void*)fn_801BB3D4 : (void*)fn_801BB434), arg0);
    s32 count = 0;
    u32 f = *(u32*)(arg0 + 0x28);
    bool again = (f & 0x200) == 0;
    while (again && count < 0x20) {
        *(u32*)(arg0 + 0x28) = *(u32*)(arg0 + 0x28) & ~0x14u;
        HudCheckEventTriggers(arg0);
        f = *(u32*)(arg0 + 0x28);
        again = false;
        if ((f & 4) && !(f & 0x200)) {
            again = true;
        }
        count++;
    }
    if (!(f & 0x20)) {
        s32 idx = *(s32*)(arg0 + 0x4);
        u8* st = NULL;
        if (idx > -1) {
            st = **(u8***)arg0 + idx * 0x30;
        }
        FSMState_Update(st, arg0);
    }
    *(u32*)(arg0 + 0x28) = *(u32*)(arg0 + 0x28) & ~0x200u & ~0x2u;
}
}

// 0x801BBAC0
extern "C" void fn_801BBAC0(u8* a3, s32 a4, s32 a5, s32 a6) {
    void* o = *(void**)(a3 + 0x10);
    EventSend(gEventMgr, o, o, a4, a5, a6, 1, 0);
}

// Events and catch minigame.
// 0x801BBAEC
extern "C" void RequestSend(u8* a3, s32 a4, s32 a5) {
    u8* o = *(u8**)(a3 + 0x10);
    EventSendTo(gEventMgr, a4, o, 0x04D27185u, *(s32*)(o + 0xF0), a5);
}

extern "C" {
// 0x801BBB0C
// Fires the pending event stored at +0x24 (if any) to the event manager, then clears it.
void RequestComplete(void* ctx, u32 request, u32 arg) {
    u8* p = (u8*)ctx;
    s32 ev = *(s32*)(p + 0x24);
    if (ev != 0) {
        EventSendTo(gEventMgr, (u32)ev, *(void**)(p + 0x10), 0x41618D7Bu, (int)request, (int)arg);
        *(s32*)(p + 0x24) = 0;
    }
}

// 0x801BBB68
// Sends event `id` (a,b = its two arguments; for the special 0x04D27185 event the arguments are
// (a -> +0x24, b becomes the id)) to the current node of the manager's table: looks up a handler
// in the node, then among the table's entries, and if found and accepted notifies HudFollowTransition.
void HudSendEvent(void* mgr, s32 id, int a, int b) {
    u8* m = (u8*)mgr;
    if ((u32)id == 0x04D27185u) {
        *(s32*)(m + 0x24) = a;
        id = b;
        *(s32*)(m + 0x14) = 0;
        *(s32*)(m + 0x18) = 0;
    } else {
        *(s32*)(m + 0x14) = a;
        *(s32*)(m + 0x18) = b;
    }
    s32 idx = *(s32*)(m + 4);
    u8* cur = NULL;
    if (idx > -1) cur = **(u8***)m + idx * 0x30;
    u8* found = FSMState_FindTransition(cur, id);
    if (found == NULL) {
        idx = *(s32*)(m + 4);
        u8* node = NULL;
        if (idx > -1) node = **(u8***)m + idx * 0x30;
        s32 sub = 0;
        if (node != NULL) sub = *(s32*)(node + 4);
        found = FSM_FindGlobalTransition(*(u8**)m, sub, id);
    }
    if (found != NULL && FSMTransition_CheckCondition(found, m) != 0) {
        idx = *(s32*)(m + 4);
        u8* node = NULL;
        if (idx > -1) node = **(u8***)m + idx * 0x30;
        HudFollowTransition(m, node, found);
    }
}

// 0x801BBC9C
// Walks a chain of linked nodes (arg2), notifying the owner (arg1) through its vtable and
// updating the cursor (+0x4 index / +0xC last flagged index / +0x8 previous index) in arg0.
void HudFollowTransition(u8* arg0, u8* arg1, u8* arg2) {
    typedef void (*VFn)(u8*, u8*);
    typedef u8* (*VNext)(u8*);
    u8* owner = arg1;
    u8* node = arg2;
    *(s32*)(arg0 + 0x28) |= 0xC;
    if (*(s32*)(arg2 + 0x10) != 0) {
        FSMState_Enter(node, arg0);
    } else {
        s32 prev = *(s32*)(arg0 + 0x4);
        while (node != NULL) {
            FSMState_Enter(node, arg0);
            (*(VFn*)(*(u8**)owner + 0x14))(owner, arg0);
            owner = *(u8**)(node + 0x4);
            if (*(s32*)(owner + 0x8) == 1) {
                if (owner == NULL) {
                    *(s32*)(arg0 + 0x4) = -1;
                } else {
                    u8* tbl = *(u8**)arg0;
                    u8* base = tbl ? *(u8**)tbl : NULL;
                    s32 idx = (s32)((owner - base) / 0x30);
                    *(s32*)(arg0 + 0x4) = idx;
                    if (tbl != NULL && idx > -1 && idx < *(s32*)(tbl + 0x4)) {
                        if (*(u32*)(*(u8**)tbl + idx * 0x30 + 0x1C) & 1) *(s32*)(arg0 + 0xC) = idx;
                    } else {
                        *(s32*)(arg0 + 0x4) = -1;
                    }
                }
            } else {
                *(s32*)(arg0 + 0x4) = -1;
            }
            *(s32*)(arg0 + 0x8) = prev;
            (*(VFn*)(*(u8**)owner + 0x10))(owner, arg0);
            node = (*(VNext*)(*(u8**)owner + 0x18))(owner);
        }
        *(s32*)(arg0 + 0x28) |= 0x30;
    }
    if (*(s32*)(arg0 + 0x4) == -1) fn_801BB478(arg0, 0);
}

// 0x801BBE40
// Evaluates a packed trigger word (type in bits 27..30, 0 = none): type 3 looks the value up in
// the table at hud+0x54 (0x3FFFF when out of range); then runs TriggerDoAction on it.
s32 HudEvalTrigger(u32* cond, u8* hud, s32 a) {
    if (((*cond >> 27) & 0xF) == 0) return 0;
    gStringTable2 = *(void**)(*(u8**)(hud + 0x0) + 0xC);
    u32 v = *cond;
    if (((v >> 27) & 0xF) == 3) {
        u32 idx = v & 0x3FFFF;
        u32* table = *(u32**)(hud + 0x54);
        if (table != NULL && idx < table[0]) v = table[idx + 1];
        else v = 0x3FFFF;
    }
    u32 sp8 = v;
    return TriggerDoAction(&sp8, *(void**)(hud + 0x10), NULL);
}

// 0x801E4E20
// Queues a kind-3 entry (value arg1 at +0xC) in the ring at gAsyncFileQueue and returns its handle.
s32 AsyncFileQueue_PushType3(u8* arg0, s32 arg1) {
    u8* taken = QueueTakeSlot();
    u32 handle = QueueMakeHandle(taken);
    u8* slot = QueueFindSlot(arg0, handle);
    if (slot != NULL) {
        *(s32*)(slot + 0xC) = arg1;
        *(s32*)(slot + 0x0) = 3;
    }
    return (s32)handle;
}

// 0x801E4FE0
// Queues a kind-1 entry (value arg1 at +0xC, buffer arg2/size arg3/flag arg4 at +0x10/0x14/0x18)
// in the ring at gAsyncFileQueue and returns its handle.
s32 AsyncFile_QueueRead(u8* arg0, s32 arg1, u8* arg2, u32 arg3, s32 arg4) {
    u8* taken = QueueTakeSlot();
    u32 handle = QueueMakeHandle(taken);
    u8* slot = QueueFindSlot(arg0, handle);
    if (slot != NULL) {
        *(s32*)(slot + 0xC) = arg1;
        *(s32*)(slot + 0x0) = 1;
        *(u8**)(slot + 0x10) = arg2;
        *(u32*)(slot + 0x14) = arg3;
        *(s32*)(slot + 0x18) = arg4;
    }
    return (s32)handle;
}

// 0x801E5220
// Drains the finished head of a request queue: resolves the handle (slot = id & 0x7F,
// generation = id >> 7) and, while its slot is still busy (+4 != 0), pops ring-buffer entries
// that are done (DiscRead_StepRequest == 1 clears the slot and pops the global queue gAsyncFileQueue).
void AsyncFile_DrainFinished(u8* q, s32* handle) {
    u32 h = (u32)*handle;
    u8* slot;
    if (h == 0xFFFFFFFFu) {
        slot = NULL;
    } else {
        slot = *(u8**)(q + 0x4) + (h & 0x7F) * 0x28;
        if ((h >> 7) != *(u32*)(slot + 0x24)) slot = NULL;
    }
    while (slot != NULL && *(s32*)(slot + 0x4) != 0) {
        s32 head = *(s32*)(q + 0x10);
        s32 tail = *(s32*)(q + 0x14);
        if (head >= 0 && tail >= 0) {
            u8* rec = RingTail(q);
            while (rec != NULL && *(s32*)(rec + 0x20) != 0) {
                RingPop(q);
                rec = RingTail(q);
            }
            if (rec != NULL) {
                // the original also passes (1, 0.01f); DiscRead_StepRequest ignores both
                if (DiscRead_StepRequest(rec) == 1) {
                    *(s32*)(rec + 0x4) = 0;
                    RingPop(gAsyncFileQueue);
                }
            }
        }
    }
}
}

// 0x801E5478
extern "C" void fn_801E5478(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x24) = a4;
}

// 0x801E5480
extern "C" void fn_801E5480(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x28) = a4;
}

extern "C" {
// 0x801E5488
// Registers the global object at gAsyncFileQueue with its destructor fn_801E54A4 (tail call).
void AsyncFileQueue_StaticInit(void) {
    __register_global_object(gAsyncFileQueue, (void (*)(void*))fn_801E54A4, lbl_8048A8A8);
}

// 0x801E5AE0
// Shuts down a SIR loader: frees the two buffers of the record at +0x7B4 and the record itself,
// releases each loaded entry (+0x7A8, count +0x7AC) through gAsyncFileQueue, then frees the list.
void SirLoaderShutdown(u8* a0) {
    s32 sp8;
    u8* rec = *(u8**)(a0 + 0x7B4);
    if (rec != NULL) {
        SirFreeBuf(*(u8**)(rec + 0x0), *(s32*)(rec + 0x8));
        *(void**)(rec + 0x0) = NULL;
        *(s32*)(rec + 0x4) = 0;
        *(s32*)(rec + 0x8) = 0;
        SirFreeBuf(*(u8**)(rec + 0xC), *(s32*)(rec + 0x14));
        *(void**)(rec + 0xC) = NULL;
        *(s32*)(rec + 0x10) = 0;
        *(s32*)(rec + 0x14) = 0;
        operator_delete(rec);
    }
    *(void**)(a0 + 0x7B4) = NULL;
    for (s32 i = 0; i < *(s32*)(a0 + 0x7AC); i++) {
        if (*(s32*)(*(u8**)(a0 + 0x7A8) + i * 4) != 0) {
            sp8 = AsyncFileQueue_PushType3(gAsyncFileQueue, *(s32*)(*(u8**)(a0 + 0x7A8) + i * 4));  // lwzx r4: the entry just tested
            AsyncFile_DrainFinished(gAsyncFileQueue, &sp8);
        }
    }
    SirFreeBuf(*(u8**)(a0 + 0x7A8), *(s32*)(a0 + 0x7B0));
    *(void**)(a0 + 0x7A8) = NULL;
    *(s32*)(a0 + 0x7AC) = 0;
    *(s32*)(a0 + 0x7B0) = 0;
}

// 0x801E5C3C
// Pops finished entries off the id pool's ring buffer (tail first); when the first unfinished
// entry accepts the update it is cleared and one more slot is popped from the global pool.
void SirLoader_Update(u8* pool, s32 flag, f32 t) {
    s32 empty = 1;
    s32 head = *(s32*)(pool + 0x10);
    if (head >= 0 && *(s32*)(pool + 0x14) >= 0) empty = 0;
    if (empty != 0) return;
    u8* e = RingEntry(pool, *(s32*)(pool + 0x14));
    while (e != NULL && *(s32*)(e + 0x70) != 0) {
        RingPopTail(pool);
        e = RingEntry(pool, *(s32*)(pool + 0x14));
    }
    if (e != NULL && SirLoader_PumpRead(e, flag, t) == 1) {
        *(s32*)(e + 0x4) = 0;
        RingPopTail(gSirLoader);
    }
}

// 0x801E5E90
// Looks up the table entry addressed by the handle at arg1 and marks it as loaded.
s32 fn_801E5E90(u8* arg0, u32* arg1) {
    u32 h = *arg1;
    u8* e = NULL;
    u32 sp8;

    if (h != 0xFFFFFFFFu) {
        e = *(u8**)(arg0 + 0x4) + (h & 0x7F) * 0x88;
        if ((h >> 7) != *(u32*)(e + 0x74)) {
            e = NULL;
        }
    }
    if (e != NULL) {
        if (*(s32*)(e + 0x4) == 2) {
            return 0;
        }
        if (*(s32*)(e + 0x78) != 0) {
            gZlibStreamActive[0] = 0;
        }
        sp8 = *(u32*)(e + 0x50);
        fn_801E4B2C(gAsyncFileQueue, &sp8);
        *(s32*)(e + 0x70) = 1;
    }
    return 1;
}

// 0x801EBC74
// Walks the linked list hanging off +0x10 (of the object at +0x18, or the object itself),
// calling fn(node, entry) until it returns 0. Each link is a pointer stored 4 bytes before the node.
void NodePool_ForEachFree(u8* arg0, void* fn, u8* entry) {
    u8* owner = *(u8**)(arg0 + 0x18);
    if (owner == NULL) {
        owner = arg0;
    }
    u8* first = *(u8**)(owner + 0x10);
    u8* node = first != NULL ? first + 8 : NULL;
    while (node != NULL) {
        u8* nextRaw = *(u8**)(node - 4);
        u8* next = nextRaw != NULL ? nextRaw + 8 : NULL;
        if (((NodeFn)fn)(node, entry) == 0) {
            break;
        }
        node = next;
    }
}
}

// 0x801EBD1C
// Stores a4 at +0x4 and clears the word at +0x0.
extern "C" void fn_801EBD1C(u8* a3, void* a4) {
    *(void**)(a3 + 0x4) = a4;
    *(s32*)(a3 + 0x0) = 0;
}

extern "C" {
// 0x801EBD2C
// Pops the head node of the free list at n + 0x10 (n = arg0 +0x4), links it in front of *arg0
// and returns its payload (node + 8), or NULL.
void* NodeList_AllocFromFreeList(void* node) {
    u8* arg0 = (u8*)node;
    u8* n = *(u8**)(arg0 + 0x4);
    if (*(void**)(n + 0x10) == NULL) {
        if (*(u8*)(n + 0x20) == 0) return NULL;
        NodePool_Grow(n);
    }
    // the fields are read again after each store, as the original does
    if (*(u8**)arg0 != NULL) {
        u8* x = *(u8**)arg0;
        *(void**)x = *(void**)(*(u8**)(arg0 + 0x4) + 0x10);
    }
    n = *(u8**)(arg0 + 0x4);
    u8* x = *(u8**)arg0;
    u8* nx = *(u8**)(n + 0x10);
    u8* old = *(u8**)(nx + 0x4);
    *(void**)(nx + 0x4) = x;
    n = *(u8**)(arg0 + 0x4);
    *(void**)arg0 = *(void**)(n + 0x10);
    *(void**)(n + 0x10) = old;
    void* head = *(void**)(*(u8**)(arg0 + 0x4) + 0x10);
    if (head != NULL) {
        *(void**)head = NULL;
    }
    u8* first = *(u8**)arg0;
    return first != NULL ? first + 8 : NULL;
}

// Unlinks a node (arg1 - 8) from the list in arg0 and re-links it at the tail.
// 0x801EBDF0
void ListMoveNodeToTail(u8* arg0, u8* arg1) {
    u8* node = arg1 - 8;
    u8* prev = *(u8**)(node + 0);
    u8* next;
    u8* head;
    u8* x;

    if (prev != NULL) {
        *(u8**)(prev + 4) = *(u8**)(node + 4);
    }
    next = *(u8**)(node + 4);
    if (next != NULL) {
        *(u8**)(next + 0) = *(u8**)(node + 0);
    }
    head = *(u8**)(arg0 + 0);
    if (node == head) {
        u8* newHead = *(u8**)(head + 4);
        *(u8**)(arg0 + 0) = newHead;
        if (newHead != NULL) {
            *(u8**)(newHead + 0) = NULL;
        }
    }
    x = *(u8**)(arg0 + 4);
    *(u8**)(node + 4) = *(u8**)(x + 0x10);
    *(u8**)(node + 0) = NULL;
    if (*(u8**)(x + 0x10) != NULL) {
        *(u8**)(*(u8**)(x + 0x10) + 0) = node;
    }
    *(u8**)(x + 0x10) = node;
}

// 0x801EBE74
// Binary search over the table at *(p+0): count at +4, 8-byte entries of (u32 key, s32 value).
// Returns the value stored for key, or def when the key is not in the table.
s32 SortedPairs_Find(u8* p, u32 key, s32 def) {
    s32 count = *(s32*)(p + 0x4);
    if (count != 0) {
        u8* entries = *(u8**)p;
        s32 lo = 0;
        s32 hi = count - 1;
        s32 idx = -1;
        for (;;) {
            s32 mid = (lo + hi) / 2;
            u32 k = *(u32*)(entries + mid * 8);
            if (key == k) {
                idx = mid;
                break;
            }
            if (key < k) {
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
            if (lo > hi) break;
        }
        if (idx >= 0) {
            return *(s32*)(entries + idx * 8 + 4);
        }
    }
    return def;
}
}

extern s32        gGXShadowWord;      // 0x805FB514 (GX shadow word)

extern u8         gGXShadowFlags;      // 0x805FB50C (GX shadow flags byte)

extern u8         gAlphaTestRef;      // 0x805FB50E (GX shadow byte)

extern u8         gAlphaTestFunc;      // 0x805F9211 (GX value byte)

extern u8         gGXCopyFilter;      // 0x805F9212 (GX filter value)

extern "C" {
void* fn_80330D80(s32 size);                                                // 0x80330D80

void Rend_ReserveDLBytes(s32 n);                                                  // 0x8014E3EC

extern s32  sRendDLCapacity;           // 0x805FB4C4

extern s32  sRendDLBytesLeft;           // 0x805FB4CC

extern u8*  sRendDLCursor;           // 0x805FB4D0

void   NodePool_FreeItem(void* list, void* item);                                    // 0x801EBA20

void ScreenText_MeasureString(const char* text, s32* w, s32* h);              // 0x80188EDC

void ScreenText_Printf(const char* fmt, ...);                          // 0x80188F00

extern u8  gScreenSize[];      // 0x80412BE0 (screen size: s32 w, s32 h)

extern s32 gScreenTextX;        // 0x805FB628

extern s32 gScreenTextY;        // 0x805FB62C

extern s32 gScreenTextColor;        // 0x805FB630

void Rend_DrawIndexedQuads(s32 quads, void* verts);                          // 0x80151E38

extern u8  gTexAddressTable[];      // 0x80348950 (0x20-byte records, u32 at +0)

extern u8  lbl_80348A10[];      // 0x80348A10 (0x20-byte records, s32 at +0)

extern u32 gTexFormatTable[];        // 0x80348AD0

extern s32 gCachedTexImageAddr[8];     // 0x8040ADF0

extern s32 gCachedTlutIndex[8];     // 0x8040AE10

extern s32 gTextureLoadCounter;        // 0x805FB4B0

typedef void (*GlyphDrawFn)(u8* info, s32 word, f32 x0, f32 x1, f32 y0, f32 y1, f32 u0, f32 u1,
                            f32 v0, f32 v1);

void* UIScreenSet_FindSoundList(void* set, u32 hash);                 // 0x80198FCC

s32   UISoundList_FindSound(void* obj, u32 hash);                 // 0x8019ADFC

u32   UISoundList_GetSoundByIndex(void* obj, s32 index);                // 0x8019AD84

void  UIScreen_PlayLoopingSoundFX(void* el, void* obj);                 // 0x80199B68
}

extern "C++" u8 gScreenspacePositionDetectorVtable[];     // 0x803860E8: vtable-like object address

extern "C" {
u8*    PositionDetector_Construct(u8* p, s32 a);    // 0x801B35C8

void* NodePool_AllocItem(void* p);                                         // 0x801EB94C

extern f32 lbl_805FED90;          // 0x805FED90

extern f32 lbl_805FED94;          // 0x805FED94

extern f32 lbl_805FED98;          // 0x805FED98
}

struct View;

typedef void (*VFnP)(void*, void*);

extern "C" {
void   Fog_EnableOnce(void);                                  // 0x801514D4

void   ShadowDepthTest_Enable(void);                                        // 0x80154294

void   ShadowDepthWrite_Enable(void);                                        // 0x80154318

void*  UIAnim_FindByName(void* set, u32 hash);                         // 0x80198F1C

s32 UIElement_AttachAnimPlayer(u8* arg0, u8* arg1, s32 arg2);             // 0x8019BBA4

void   Camera_RestoreSavedAspect(void);                                        // 0x801D6780

extern const char lbl_80382AB4[];     // 0x80382AB4 (log string)

extern u32  gViewMatrixMode;             // 0x805F9614

extern "C" View* gMainView;         // 0x805FB75C

u8*   WiiInputHistory_Get(s32 idx);                               // 0x801483BC

f32   WiiInputHistory_GetRoll(u8* arg0, s32 arg1);                    // 0x801F6610

void   Palette_ConvertTables(void);                        // 0x80157324

void   Image_DrawQuad(u8* dst, u8* src, s32 w, s32 h);   // 0x80157D6C

void   ScreenCapture_SetupGX(void);                        // 0x801588D8

void   Rend_SetupFullscreenLayer(void);                        // 0x80159258

u8*    LightFog_GetCurrentParams(u8* a3);                      // 0x8015ECA0

extern u8   gDownsampleTargets[];              // 0x8040AD70 (blur/downsample target records)

extern u8   lbl_8040ADD0[];              // 0x8040ADD0

extern u8   gLightFogSettings[];              // 0x8040D500 (record passed to LightFog_GetCurrentParams)

void  fn_8015DE58(void* video, f32* a, f32* b, f32* c, f32* d);                       // 0x8015DE58
}

extern "C" u8  sRendDLs[];         // 0x80401108 (display-list records, 0x94 bytes each)

extern "C++" s32 gViewportIndex;     // 0x805FB4BC

extern "C++" s32 gFrameBudget;       // 0x805FB4C8

extern "C" {
void Rend_NextDisplayList(void);                     // 0x8014DE68

s32  DisplayList_BytesWritten(void* p);                  // 0x8015BA30

void Fog_Disable(void);                     // 0x801514F0

void fn_80154290(void);                    // 0x80154290

void ShadowDepthTest_Disable(void);                     // 0x801542DC

void fn_80154974(void);                     // 0x80154974

void Rend_LoadIdentityMatrix(void);                     // 0x80155D70

void Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);  // 0x801566E8

extern f32 lbl_805FF7E4;   // 0x805FF7E4 (float constant)

extern f32 lbl_805FF7F0;   // 0x805FF7F0 (float constant, -1.0)

extern f32 lbl_805FF7F4;   // 0x805FF7F4 (float constant, 1.0)

extern f32 lbl_805FF7F8;   // 0x805FF7F8 (float constant, 0.0)

extern f32 lbl_805FF7FC;   // 0x805FF7FC (float constant, 255.0)
}

extern u8 lbl_803589B8[];

extern u8 gInOverwriteScreen;
extern u8 gPartInfoRankAllowed;
extern u8 lbl_805FB41C;
extern u8 lbl_805FB41D;
extern u8 lbl_805FB238;
extern u8 gFaderInitialized;

extern "C" {
void ScreenText_DrawEntry(u8* p);  // 0x80121B08
}

static inline void Swap16At(u8* p) {
    u16 v = *(u16*)p;
    *(u16*)p = (u16)((v << 8) | (v >> 8));
}

static inline void Bp(u32 v) { GXWGFifo._u8 = 0x61; GXWGFifo._u32 = v; }

static inline void XfHead(u16 countMinus1, u16 reg) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = countMinus1;
    GXWGFifo._u16 = reg;
}

static inline u32 Bswap32(u32 v) {
    return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24);
}

extern "C" {
// Closes the vertices batched so far (`count` vertices at `base`) and hands them to the GX.
static inline void FlushQuads(s32 count, u8* base) {
    s32 size = ((count * 0x18) + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < size) {
        Rend_ReserveDLBytes(size);
    }
    sRendDLBytesLeft -= size;
    sRendDLCapacity += size;
    Rend_DrawIndexedQuads(count >> 2, base);
}
}

// Clamp x between the two bounds a and b; if a >= b the roles are swapped (as in the asm).
static inline f32 ClampSwap(f32 x, f32 a, f32 b) {
    if (a < b) {
        if (x < a) return a;
        if (x > b) return b;
        return x;
    }
    if (x < b) return b;
    if (x > a) return a;
    return x;
}

extern "C" {
static inline s32 ClampByte(s32 v) {
    if (v < 0) return 0;
    return v > 0xFF ? 0xFF : v;
}
}

extern "C" {
// 0x80009840
// One-time (per frame) UI view setup: marks the view, sets the script camera matrix, clears the
// GX shadow flag bit 3 inside the BP register writes.
void UIView_BeginFrame(u8* arg0) {
    if (gViewMatrixMode != 1) {
        gViewMatrixMode = 1;
        Camera_RestoreSavedAspect();
        *(s32*)((u8*)gMainView + 0x188) = 1;
        Fog_EnableOnce();
        f32 m[3][4];
        u8* cam = *(u8**)(gScriptCtx + 4);
        (*(VFnP*)(*(u8**)cam + 0x38))(cam, m);
        CameraSetMatrix(gCamera, m);
        ShadowDepthTest_Enable();
        ShadowDepthWrite_Enable();
        gGXShadowFlags |= 8;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = 0xFE00C000u;
        GXWGFifo._u8  = 0x61;
        GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
    }
}
}

// Object initialisers: the first word (or +0xC, +0x10) gets a table address.
// 0x800445E4
extern "C" void HudPowerMeter_Construct(u8* a3) { *(void**)a3 = lbl_803589B8; }

extern "C" {
// 0x80121508
// Queues a text string for 3D drawing: appends it (max 64 chars) to the active text buffer
// (the one at +0x10 or, when bit 1 of the flags at gScriptCtx+0x3C is set, the one at +0x418)
// and fills a list node with the screen position (from pixel x/y), two floats and three ints.
void ScreenText_Queue(char* text, s32 x, s32 y, s32 a, s32 b, s32 c, f32 d, f32 e) {
    u8* g = sSirHeader;
    if (*(void**)(g + 0x10) == NULL) return;
    if (*(u8*)(g + 0x820) == 0) return;

    void* list;
    s32 offOff;    // offset of the buffer fill count
    s32 baseOff;   // offset of the buffer data
    if ((*(u32*)(gScriptCtx + 0x3C) >> 1) & 1) {
        list = *(void**)(g + 0x418);
        offOff = 0x81C;
        baseOff = 0x41C;
    } else {
        list = *(void**)(g + 0x10);
        offOff = 0x414;
        baseOff = 0x14;
    }

    u32 len = (u32)strlen(text);
    if (len + *(u32*)(g + offOff) + 1 > 0x400u) return;

    u8* node = (u8*)NodePool_AllocItem(list);
    if (node == NULL) return;

    *(u8**)node = g + *(s32*)(g + offOff) + baseOff;
    // Copy up to 64 chars, stopping after the terminator (the original unrolled this 4x16).
    for (s32 n = 0; n < 0x40; n++) {
        s32 off = *(s32*)(g + offOff);
        g[baseOff + off] = (u8)text[n];
        *(s32*)(g + offOff) = off + 1;
        if (text[n] == 0) break;
    }

    *(f32*)(node + 0x4) = lbl_805FED90 + lbl_805FED94 * (f32)x;
    *(f32*)(node + 0x8) = lbl_805FED98 - lbl_805FED94 * (f32)y;
    *(f32*)(node + 0xC) = d;
    *(f32*)(node + 0x10) = e;
    *(s32*)(node + 0x14) = a;
    *(s32*)(node + 0x18) = b;
    *(s32*)(node + 0x1C) = c;
}

// 0x8012189C
// Tears down both effect lists: runs the per-node cleanup and unlinks each node.
void ScreenText_Flush(void) {
    u8* node;
    u8* next;
    u8* first;

    first = *(u8**)(*(u8**)(sSirHeader + 0x10) + 0x14);
    node = (first != NULL) ? first + 8 : NULL;
    while (node != NULL) {
        u8* link = *(u8**)(node - 4);
        next = (link != NULL) ? link + 8 : NULL;
        ScreenText_DrawEntry(node);
        if (!((*(u32*)(gScriptCtx + 0x3C) >> 1) & 1)) {
            NodePool_FreeItem(*(void**)(sSirHeader + 0x10), node);
        }
        node = next;
    }
    if (!((*(u32*)(gScriptCtx + 0x3C) >> 1) & 1)) {
        *(s32*)(sSirHeader + 0x414) = 0;
    }
    first = *(u8**)(*(u8**)(sSirHeader + 0x418) + 0x14);
    node = (first != NULL) ? first + 8 : NULL;
    while (node != NULL) {
        u8* link = *(u8**)(node - 4);
        next = (link != NULL) ? link + 8 : NULL;
        ScreenText_DrawEntry(node);
        NodePool_FreeItem(*(void**)(sSirHeader + 0x418), node);
        node = next;
    }
    *(s32*)(sSirHeader + 0x81C) = 0;
}

// 0x80121B08
// Prints the text at p+0 on screen at a position relative to the screen centre (p+4/p+8 scaled by
// 1.6 * half the screen width), aligned by p+0x18 (1 = centre, 2 = right), colour/param p+0x14.
void ScreenText_DrawEntry(u8* p) {
    s32 h;
    s32 w;
    f32 half = (f32)*(s32*)(gScreenSize + 0x0) * 0.5f;
    f32 scale = 1.6f * half;
    f32 x = half + (*(f32*)(p + 0x4) * scale);
    f32 y = ((f32)*(s32*)(gScreenSize + 0x4) * 0.5f) + (*(f32*)(p + 0x8) * -scale);
    ScreenText_MeasureString(*(const char**)(p + 0x0), &w, &h);
    switch (*(s32*)(p + 0x18)) {
    case 1:
        x -= (f32)((w + (s32)((u32)w >> 31)) >> 1);
        break;
    case 2:
        x -= (f32)w;
        break;
    }
    gScreenTextX = (s32)x;
    gScreenTextY = (s32)y;
    gScreenTextColor = *(s32*)(p + 0x14);
    ScreenText_Printf("%s", *(const char**)(p + 0x0));
}
}

// 0x801409F0
void ScreenIsOpen(void) {
    lbl_805FB41C = 1;
}

extern "C" {
// 0x80158530
// Builds a 32 x 18 grid of vertices in the vertex scratch buffer (*outVerts, 0x3600 bytes, two
// vertices of 0x18 bytes per step: u, v, color, x, y, z) from the position table `pos` (0x18 bytes
// per vertex pair) and the color table `col` (byte-reversed 4-byte colors), with texture
// coordinates scaled by (sx, sy), plus the matching u16 index buffer (*outIdx, 0x80 bytes).
void ScreenCapture_BuildVertexGrid(u8* pos, u8* col, u8** outVerts, u8** outIdx, f32 sx, f32 sy) {
    if (sRendDLBytesLeft < 0x3600) Rend_ReserveDLBytes(0x3600);
    s32 base = sRendDLCapacity;
    sRendDLCapacity = base + 0x3600;
    u8* v = sRendDLCursor + base;
    sRendDLBytesLeft -= 0x3600;
    *outVerts = v;
    for (s32 row = 0; row < 0x12; row++) {
        const u8* ps = pos;
        const u8* cs = col;
        s32 c = 0;
        f32 ty = ((f32)row / 17.0f) * sy;
        for (s32 n = 0; n < 0x10; n++) {
            s32 c0 = c;
            s32 c1 = c + 1;
            c = c1 + 1;
            *(f32*)(v + 0x00) = ((f32)c0 / 31.0f) * sx;
            *(f32*)(v + 0x04) = ty;
            *(f32*)(v + 0x0C) = *(const f32*)(ps + 0x00);
            *(f32*)(v + 0x10) = *(const f32*)(ps + 0x04);
            *(f32*)(v + 0x14) = -*(const f32*)(ps + 0x08);
            v[0x08] = cs[3];
            v[0x09] = cs[2];
            v[0x0A] = cs[1];
            v[0x0B] = cs[0];
            *(f32*)(v + 0x18) = ((f32)c1 / 31.0f) * sx;
            *(f32*)(v + 0x1C) = ty;
            *(f32*)(v + 0x24) = *(const f32*)(ps + 0x0C);
            *(f32*)(v + 0x28) = *(const f32*)(ps + 0x10);
            *(f32*)(v + 0x2C) = -*(const f32*)(ps + 0x14);
            v[0x20] = cs[7];
            v[0x21] = cs[6];
            v[0x22] = cs[5];
            v[0x23] = cs[4];
            ps += 0x18;
            cs += 8;
            v += 0x30;
        }
        col += 0x80;
        pos += 0x180;
    }
    if (sRendDLBytesLeft < 0x80) Rend_ReserveDLBytes(0x80);
    s32 base2 = sRendDLCapacity;
    sRendDLCapacity = base2 + 0x80;
    sRendDLBytesLeft -= 0x80;
    *outIdx = sRendDLCursor + base2;
    for (s32 j = 0; j < 0x20; j++) {
        *(u16*)(*outIdx + j * 4) = (u16)j;
        *(u16*)(*outIdx + j * 4 + 2) = (u16)(j + 0x20);
    }
}

// 0x8015A02C
// Builds the downsample chain (1/4, 1/8, then 0x30x0x24) when the overlay record is enabled,
// emitting the 0x43 mode word before each pass and the 0x48/0x47 BP writes at the end.
void ScreenCapture_BuildDownsampleChain(void) {
    Rend_SetupFullscreenLayer();
    Palette_ConvertTables();
    if (*LightFog_GetCurrentParams(gLightFogSettings) != 0) {
        s32 w = VideoGetWidth(&gVideo);
        s32 h = VideoGetHeight(&gVideo);
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gGXShadowWord | 0x43000000;
        Image_DrawQuad(gDownsampleTargets + 0x20, gDownsampleTargets, w >> 2, h >> 2);
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gGXShadowWord | 0x43000000;
        Image_DrawQuad(gDownsampleTargets + 0x40, gDownsampleTargets + 0x20, w >> 3, h >> 3);
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gGXShadowWord | 0x43000000;
        Image_DrawQuad(lbl_8040ADD0, gDownsampleTargets + 0x40, 0x30, 0x24);
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gGXShadowWord | 0x43000000;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0x48000100;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = 0x47000100;
        ScreenCapture_SetupGX();
    }
}

// 0x80187B68
// Pool init: count = n + 1, an entry pool of size nodes (0x14 bytes each) chained as a free list
// (head at +0xC), a zeroed table of count * 0xC bytes at +4, and the last node's link cleared.
void UIAtlasPool_Init(u8* p, s32 n, s32 size) {
    *(s32*)(p + 0x0) = n + 1;
    *(void**)(p + 0x8) = fn_80330D80(size * 0x14);
    void* tbl = fn_80330D80(*(s32*)(p + 0x0) * 0xC);
    *(void**)(p + 0x4) = tbl;
    memset(tbl, 0, *(s32*)(p + 0x0) * 0xC);
    *(void**)(p + 0xC) = *(void**)(p + 0x8);
    for (s32 i = 0; i < size - 1; i++) {
        u8* node = *(u8**)(p + 0x8) + i * 0x14;
        *(u8**)node = node + 0x14;
    }
    *(void**)(*(u8**)(p + 0x8) + (size - 1) * 0x14) = NULL;
    *(s32*)(p + 0x10) = 0;
    *(s16*)(p + 0x16) = -1;
    *(s16*)(p + 0x14) = -1;
    *(s16*)(p + 0x1A) = 0;
    *(s16*)(p + 0x18) = 0;
}

// 0x80187E90
// Draws the glyph/sprite list of entry `idx` of the atlas set in `arg0` (entry stride 0xC:
// +0 = texture info, +4 = first node of a list of s16 {x,y,w,h,u,v} rects). `arg1` holds the
// scale (+8/+0xC) and origin (+0x10/+0x14). With a callback each rect is handed to it with
// screen and texture coordinates; without one the texture state is set up and the rects are
// batched as quads (0x18-byte vertices) into the display list.
void UIAtlas_DrawEntry(void* arg0, void* arg1, void* arg2, s32 idx) {
    u8* obj = (u8*)arg0;
    u8* params = (u8*)arg1;
    GlyphDrawFn cb = (GlyphDrawFn)arg2;
    s32 ent = idx * 0xC;
    u8* info = *(u8**)(*(u8**)(obj + 0x4) + ent);
    f32 sx = *(f32*)(params + 0x8);
    f32 sy = *(f32*)(params + 0xC);
    f32 ox = *(f32*)(params + 0x10);
    f32 oy = *(f32*)(params + 0x14);
    f32 invW = 1.0f / (f32)*(u16*)(info + 0x0);
    f32 invH = 1.0f / (f32)*(u16*)(info + 0x2);
    u8* node;
    if (cb != NULL) {
        for (node = *(u8**)(*(u8**)(obj + 0x4) + ent + 0x4); node != NULL; node = *(u8**)node) {
            s16 x = *(s16*)(node + 0xC);
            s16 y = *(s16*)(node + 0xE);
            s16 w = *(s16*)(node + 0x8);
            s16 h = *(s16*)(node + 0xA);
            s16 u = *(s16*)(node + 0x10);
            s16 v = *(s16*)(node + 0x12);
            cb(info, *(s32*)(node + 0x4),
               ox + ((f32)x * sx), ox + ((f32)(x + w) * sx),
               oy + ((f32)y * sy), oy + ((f32)(y + h) * sy),
               0.0f + ((f32)u * invW), invW + ((f32)((u + w) - 1) * invW),
               0.0f + ((f32)v * invH), invH + ((f32)((v + h) - 1) * invH));
        }
        return;
    }
    Bp(0xFE000060);
    Bp(((u32)*(u8*)(info + 0x12) << 5) | 0x80000000u);
    if ((u32)gCachedTexImageAddr[0] != *(u32*)(info + 0x18) || gCachedTlutIndex[0] != 0) {
        gTextureLoadCounter += 1;
        gCachedTexImageAddr[0] = *(s32*)(info + 0x18);
        u32 cfg = (*(u32*)gTexFormatTable);
        gCachedTlutIndex[0] = 0;
        u32 recIdx = (u32)*(u8*)(info + 0x13) << 5;
        u32 texAddr = *(u32*)(gTexAddressTable + recIdx);
        s32 lutAddr = *(s32*)(lbl_80348A10 + recIdx);
        Bp((((u32)*(u8*)(info + 0xF) - 1) << 12 & 0xF000u) | 0x84000000u);
        Bp((((u32)*(u16*)(info + 0x4) - 1) |
            (((u32)*(u16*)(info + 0x6) - 1) << 10) |
            ((u32)*(u8*)(info + 0x10) << 20) | 0x88000000u));
        Bp((texAddr >> 5) | 0x8C0D8000u);
        if (lutAddr >= 0) {
            Bp(((u32)lutAddr >> 5) | 0x900D8000u);
        } else {
            Bp(0x90000000);
        }
        Bp(((*(u32*)(info + 0x18) >> 5) & 0xFFFFFFu) | 0x94000000u);
        if (*(u8*)(info + 0xD) != 0) {
            u32 cfgBits = (cfg >> 9) & 0x3FFu;
            Bp(((cfgBits | 0x98000000u) & ~0x3FC00u) |
               (((u32)*(u8*)(info + 0x11) << 10) & 0x3FC00u));
            Bp(0xFEFFFF00);
            Bp(0x0F000000);
            Bp(((*(u32*)(info + 0x1C) >> 5) & 0xFFFFFFu) | 0x64000000u);
            Bp(((cfgBits | 0x65000000u) & ~0x1FC00u) |
               ((((s32)*(u8*)(info + 0xD) >> 1) << 10) & 0x1FC00));
            Bp(0xFEFFFF00);
            Bp(0x0F000000);
        }
    }
    Bp((u32)(*(u16*)(info + 0x4) - 1) | 0x30000000u);
    Bp((u32)(*(u16*)(info + 0x6) - 1) | 0x31000000u);
    if (!(gGXShadowFlags & 2)) {
        gGXShadowFlags |= 2;
        if (gGXShadowFlags & 1) {
            Bp(0xFE00000F);
            Bp(1);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 1;
            Bp(0xFE003C00);
            Bp(0x400);
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x441;
            Bp(0x283C0000);
            Bp(0xC008F2A4);
            Bp(0xC108E6F0);
            Bp(0xC208F80F);
            Bp(0xC308F070);
        } else {
            Bp(0xFE00000F);
            Bp(1);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 1;
            Bp(0xFE003C00);
            Bp(0);
            XfHead(0, 0x100E);
            GXWGFifo._u32 = 0x442;
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x442;
            Bp(0x28380040);
            Bp(0xC008F8AF);
            Bp(0xC108F2F0);
        }
    }
    if (sRendDLBytesLeft < 0xC00) {
        Rend_ReserveDLBytes(0xC00);
    }
    s32 nverts = 0;
    node = *(u8**)(*(u8**)(obj + 0x4) + ent + 0x4);
    u8* base = sRendDLCursor + sRendDLCapacity;
    for (; node != NULL; node = *(u8**)node) {
        s16 x = *(s16*)(node + 0xC);
        s16 y = *(s16*)(node + 0xE);
        s16 w = *(s16*)(node + 0x8);
        s16 h = *(s16*)(node + 0xA);
        s16 u = *(s16*)(node + 0x10);
        s16 v = *(s16*)(node + 0x12);
        u32 color = Bswap32(*(u32*)(node + 0x4));
        f32 x0 = ox + ((f32)x * sx);
        f32 y0 = oy + ((f32)y * sy);
        f32 u0 = 0.0f + ((f32)u * invW);
        f32 v0 = 0.0f + ((f32)v * invH);
        f32 x1 = ox + ((f32)(x + w) * sx);
        f32 y1 = oy + ((f32)(y + h) * sy);
        f32 u1 = invW + ((f32)((u + w) - 1) * invW);
        f32 v1 = invH + ((f32)((v + h) - 1) * invH);
        u8* q = base + (nverts * 0x18);
        // Vertex layout: {f32 u, v; u32 color; f32 x, y, z}.
        *(f32*)(q + 0x00) = u0;
        *(f32*)(q + 0x04) = v0;
        *(u32*)(q + 0x08) = color;
        *(f32*)(q + 0x0C) = x0;
        *(f32*)(q + 0x10) = y0;
        *(f32*)(q + 0x14) = 0.0f;
        *(f32*)(q + 0x18) = u1;
        *(f32*)(q + 0x1C) = v0;
        *(u32*)(q + 0x20) = color;
        *(f32*)(q + 0x24) = x1;
        *(f32*)(q + 0x28) = y0;
        *(f32*)(q + 0x2C) = 0.0f;
        *(f32*)(q + 0x30) = u0;
        *(f32*)(q + 0x34) = v1;
        *(u32*)(q + 0x38) = color;
        *(f32*)(q + 0x3C) = x0;
        *(f32*)(q + 0x40) = y1;
        *(f32*)(q + 0x44) = 0.0f;
        *(f32*)(q + 0x48) = u1;
        *(f32*)(q + 0x4C) = v1;
        *(u32*)(q + 0x50) = color;
        *(f32*)(q + 0x54) = x1;
        *(f32*)(q + 0x58) = y1;
        *(f32*)(q + 0x5C) = 0.0f;
        nverts += 4;
        if (nverts >= 0x80) {
            FlushQuads(nverts, base);
            if (sRendDLBytesLeft < 0xC00) {
                Rend_ReserveDLBytes(0xC00);
            }
            nverts = 0;
            base = sRendDLCursor + sRendDLCapacity;
        }
    }
    if (nverts > 0) {
        FlushQuads(nverts, base);
    }
}

// 0x80188768
// Draws the rectangles of one UI layer list as quads (4 vertices of 0x18 bytes) into the display list,
// scaled/offset by the rect at arg1+8 and flushed in batches of 32 quads. Does nothing if arg2 is set.
void UILayer_DrawRects(u8* arg0, u8* arg1, u8* arg2, s32 arg3) {
    if (arg2 != NULL) return;
    f32 scaleX = *(f32*)(arg1 + 0x8);
    f32 scaleY = *(f32*)(arg1 + 0xC);
    f32 offX = *(f32*)(arg1 + 0x10);
    f32 offY = *(f32*)(arg1 + 0x14);
    u8 flags = gGXShadowFlags;
    if (flags & 2) {
        gGXShadowFlags = flags & ~2;
        if (flags & 1) {
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE00000F;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE003C00;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x441;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x28380000;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC008F2A4;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC108E6F0;
        } else {
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE00000F;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE003C00;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x28380000;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC008FFFA;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC108FFD0;
        }
    }
    if (sRendDLBytesLeft < 0xC00) Rend_ReserveDLBytes(0xC00);
    s32 n = 0;
    u8* rect = *(u8**)(*(u8**)(arg0 + 0x4) + arg3 * 0xC + 0x4);
    u8* verts = sRendDLCursor + sRendDLCapacity;
    f32 zero = lbl_805FF7E4;
    while (rect != NULL) {
        s16 x = *(s16*)(rect + 0xC);
        s16 y = *(s16*)(rect + 0xE);
        s16 w = *(s16*)(rect + 0x8);
        s16 h = *(s16*)(rect + 0xA);
        u32 col = Bswap32(*(u32*)(rect + 0x4));
        f32 x0 = offX + (f32)x * scaleX;
        f32 y0 = offY + (f32)y * scaleY;
        f32 x1 = offX + (f32)(x + w) * scaleX;
        f32 y1 = offY + (f32)(y + h) * scaleY;
        u8* q = verts + n * 0x18;
        *(f32*)(q + 0x00) = zero; *(f32*)(q + 0x04) = zero; *(u32*)(q + 0x08) = col;
        *(f32*)(q + 0x0C) = x0;   *(f32*)(q + 0x10) = y0;   *(f32*)(q + 0x14) = zero;
        *(f32*)(q + 0x18) = zero; *(f32*)(q + 0x1C) = zero; *(u32*)(q + 0x20) = col;
        *(f32*)(q + 0x24) = x1;   *(f32*)(q + 0x28) = y0;   *(f32*)(q + 0x2C) = zero;
        *(f32*)(q + 0x30) = zero; *(f32*)(q + 0x34) = zero; *(u32*)(q + 0x38) = col;
        *(f32*)(q + 0x3C) = x0;   *(f32*)(q + 0x40) = y1;   *(f32*)(q + 0x44) = zero;
        *(f32*)(q + 0x48) = zero; *(f32*)(q + 0x4C) = zero; *(u32*)(q + 0x50) = col;
        *(f32*)(q + 0x54) = x1;   *(f32*)(q + 0x58) = y1;   *(f32*)(q + 0x5C) = zero;
        n += 4;
        if (n >= 0x80) {
            s32 size = (n * 0x18 + 0x1F) & ~0x1F;
            if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
            sRendDLBytesLeft -= size;
            sRendDLCapacity += size;
            Rend_DrawIndexedQuads(n >> 2, verts);
            if (sRendDLBytesLeft < 0xC00) Rend_ReserveDLBytes(0xC00);
            n = 0;
            verts = sRendDLCursor + sRendDLCapacity;
        }
        rect = *(u8**)rect;
    }
    if (n > 0) {
        s32 size = (n * 0x18 + 0x1F) & ~0x1F;
        if (sRendDLBytesLeft < size) Rend_ReserveDLBytes(size);
        sRendDLBytesLeft -= size;
        sRendDLCapacity += size;
        Rend_DrawIndexedQuads(n >> 2, verts);
    }
}

// 0x80188FC0
// Finishes the 2D overlay pass: resets the GX state for a full-screen ortho view, sets the TEV/fog
// colour to opaque white, clears the dirty GX flags and ends with the fixed identity matrix block.
void UIOverlay_EndPass(void) {
    ShadowDepthTest_Disable();
    fn_80154974();
    Rend_LoadIdentityMatrix();
    Rend_SetOrthoProjection(lbl_805FF7F0, lbl_805FF7F4, lbl_805FF7F0, lbl_805FF7F4, lbl_805FF7F8, lbl_805FF7F0);
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE000090;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x80000000;
    f32 col[4];
    col[0] = col[1] = col[2] = col[3] = lbl_805FF7F4;
    if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x1107 > gFrameBudget) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94);
    }
    u8 flags = gGXShadowFlags;
    if (flags & 1) {
        gGXShadowFlags = flags & 0xFE;
        if (flags & 2) {
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE00000F;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE003C00;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x28380040;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC008F8AF;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC108F2F0;
        } else {
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE00000F;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x103F; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE003C00;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100E; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x1010; GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x28380000;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC008FFFA;
            GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xC108FFD0;
        }
    }
    s32 c0 = ClampByte((s32)(lbl_805FF7FC * col[0]));
    s32 c1 = ClampByte((s32)(lbl_805FF7FC * col[1]));
    s32 c2 = ClampByte((s32)(lbl_805FF7FC * col[2]));
    s32 c3 = ClampByte((s32)(lbl_805FF7FC * col[3]));
    GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0; GXWGFifo._u16 = 0x100C;
    GXWGFifo._u32 = (u32)(c3 | (c2 << 8) | (c0 << 24) | (c1 << 16));
    flags = gGXShadowFlags;
    if (flags & 4) {
        s32 v = gGXShadowWord | 0x40;
        gGXShadowFlags = flags & ~4;
        gGXShadowWord = v;
        GXWGFifo._u8 = 0x61; GXWGFifo._u32 = (u32)v | 0x43000000u;
        GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xF33F0000;
    }
    Fog_Disable();
    gGXShadowFlags &= ~8;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE00C000;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE000001;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x41000001;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0xFE000FE0;
    GXWGFifo._u8 = 0x61; GXWGFifo._u32 = 0x410004A0;
    GXWGFifo._u8 = 0x10; GXWGFifo._u16 = 0xB; GXWGFifo._u16 = 0x500;
    GXWGFifo._u32 = 0x3F800000; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0x3F800000; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0; GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0x3F800000; GXWGFifo._u32 = 0;
    fn_80154290();
}

// 0x80189410
// GX write-gather setup: fixed command sequence, then one-time register init guarded by flags bit 4, then filter register.
void UIOverlay_BeginGX(void) {
    u32 val;

    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000090u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x80000090u;
    if ((gGXShadowFlags & 4) == 0) {
        gGXShadowFlags |= 4;
        val = (u32)gGXShadowWord & 0xFFFFFFBFu;
        gGXShadowWord = (s32)val;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = val | 0x43000000u;
        GXWGFifo._u8 = 0x61;
        GXWGFifo._u32 = (u32)gAlphaTestRef | 0xF3380000u | ((u32)gAlphaTestFunc << 16);
    }
    gGXShadowFlags |= 8;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = (u32)gGXCopyFilter << 14;
}

// 0x801894F4
// Byte-swaps the 16-bit fields of a font blob in place: header counts at +8/+0xA, the 8 x 8
// halfword table at +0xC, then the glyph records (4 halfwords each) and the kerning records
// (3 halfwords each) that follow the page pointer table.
void UIFont_ByteSwap(u8* font) {
    Swap16At(font + 0x8);
    Swap16At(font + 0xA);
    u8* t = font;
    for (s32 i = 0; i < 8; i++) {
        for (s32 k = 0; k < 8; k++) Swap16At(t + 0xC + k * 2);
        t += 0x10;
    }
    u8* g = font + 0x8C + font[3] * 4;
    s32 i = 0;
    while (i < (s32)*(u16*)(font + 0x8) + 1) {
        i++;
        Swap16At(g + 0x0);
        Swap16At(g + 0x2);
        Swap16At(g + 0x4);
        Swap16At(g + 0x6);
        g += 0x10;
    }
    u8* k = font + 0x8C + font[3] * 4 + (u32)*(u16*)(font + 0x8) * 0x10;
    s32 j = 0;
    while (j < (s32)*(u16*)(font + 0xA) + 1) {
        j++;
        Swap16At(k + 0x0);
        Swap16At(k + 0x2);
        Swap16At(k + 0x4);
        k += 0x6;
    }
}

// 0x8018A1FC
// Computes the UI viewport transform (pixel rect and normalized scale/offset) from the video size.
void UI_ComputeViewport(void* arg0) {
    u8* p = (u8*)arg0;
    f32 sp14 = -1.0f;
    f32 sp10 = 1.0f;
    f32 spC = 1.0f;
    f32 sp8 = -1.0f;
    fn_8015DE58(&gVideo, &sp14, &sp10, &spC, &sp8);
    s32 w = VideoGetWidth(&gVideo) >> 1;
    s32 h = VideoGetHeight(&gVideo) >> 1;
    *(f32*)(p + 0x8) = 1.0f / (f32)w;
    *(f32*)(p + 0xC) = -1.0f / (f32)h;
    s32 r4 = (s32)(sp10 * (f32)h);
    s32 r5 = -(s32)(-sp14 * (f32)w);
    *(f32*)(p + 0x10) = (f32)r5 / (f32)w;
    *(s32*)(p + 0x0) = (s32)(spC * (f32)w) - r5;
    *(s32*)(p + 0x4) = r4 - -(s32)(-sp8 * (f32)h);
    *(f32*)(p + 0x14) = (f32)r4 / (f32)h;
}

// 0x80194F14
// Looks up the sound list entry, then hands it to UIScreen_PlayLoopingSoundFX on the top element of the
// current screen set (logging when there is no set, no element, or the top slot is empty).
void UITopScreen_PlayLoopingSfx(u32 a0, u32 a1) {
    void* set = ScreenSetsCurrent((u8*)gScreenSets);
    void* list = UIScreenSet_FindSoundList(set, a0);
    if (list == NULL) {
        UIDebugLog(gUIStringBlock + 0x674, a0);
        return;
    }
    s32 idx = UISoundList_FindSound(list, a1);
    if (idx == -1) {
        UIDebugLog(gUIStringBlock + 0x6d8, FormatHashString(a1));
        return;
    }
    u32 sound = UISoundList_GetSoundByIndex(list, idx);
    if (sound == 0) {
        UIDebugLog(gUIStringBlock + 0x708, idx);
        return;
    }
    u8* cur = (u8*)ScreenSetsCurrent((u8*)gScreenSets);
    u8* top;
    if (cur == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        top = NULL;
    } else {
        s32 n = *(s32*)(cur + 0x60);
        if (n <= 0) {
            UILogDebugf(gUIStringBlock + 0x14c);
            top = NULL;
        } else {
            top = *(u8**)(cur + 0x3c + n * 4);
            if (top == NULL) UIDebugLog(gUIStringBlock + 0x170);
        }
    }
    if (top != NULL) UIScreen_PlayLoopingSoundFX(top, (void*)(intptr_t)sound);
}

// 0x80195064
void UITopScreen_StopLoopingSfx(void) {
    u8* sets;
    s32 idx;
    u8* screen;

    sets = (u8*)ScreenSetsCurrent((u8*)gScreenSets);
    if (sets == NULL) {
        UILogDebugf(gUIStringBlock + 0x40);
        screen = NULL;
    } else {
        idx = *(s32*)(sets + 0x60);
        if (idx <= 0) {
            UILogDebugf(gUIStringBlock + 0x14C);
            screen = NULL;
        } else {
            screen = *(u8**)(sets + idx * 4 + 0x3C);
            if (screen == NULL) {
                UIDebugLog(gUIStringBlock + 0x170);
            }
        }
    }
    if (screen != NULL) {
        UIScreen_StopLoopingSfx(screen);
    }
}

// 0x80198E68
// Finds a widget by hash in the current screen set's list (+0x40, count +0x60), else checks the set's root widget at +0x7C.
void* ScreenSet_FindScreen(void* set, u32 hash) {
    u8* sets = (u8*)ScreenSetsCurrent((u8*)gScreenSets);
    u8* found = NULL;
    s32 count = *(s32*)(sets + 0x60);
    for (s32 i = 0; i < count; i++) {
        found = (u8*)UIWidgetFindChild(*(void**)(sets + 0x40 + i * 4), hash);
        if (found != NULL) {
            break;
        }
    }
    if (found == NULL) {
        u8* w = *(u8**)((u8*)gScreenSets + 0x7C);
        if (w != NULL) {
            if (hash != *(u32*)w) {
                w = fn_8019BF64(w, hash);
            }
            found = w;
        }
    }
    return found;
}

// 0x8019BB1C
// Starts the looping animation with hash arg1 (looked up in the current screen set) on widget arg0.
void UIWidgetPlayAnimLoop(void* arg0, u32 arg1, s32 arg2) {
    void* anim = UIAnim_FindByName(ScreenSetsCurrent((u8*)gScreenSets), arg1);
    if (anim == NULL) {
        UIDebugLog(lbl_80382AB4, arg1);
    }
    UIElement_AttachAnimPlayer((u8*)arg0, (u8*)anim, (s32)(s8)arg2);
}

// 0x801F61AC
u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1) {
    PositionDetector_Construct(arg0, arg1);
    *(void**)arg0 = gScreenspacePositionDetectorVtable;
    *(f32*)(arg0 + 0x90) = 0.0f;
    *(f32*)(arg0 + 0x94) = 0.0f;
    *(f32*)(arg0 + 0x98) = 0.0f;
    *(f32*)(arg0 + 0x9C) = 0.0f;
    *(f32*)(arg0 + 0xA0) = 0.0f;
    *(f32*)(arg0 + 0xA4) = 0.0f;
    *(f32*)(arg0 + 0xA8) = 0.0f;
    *(f32*)(arg0 + 0xAC) = 0.0f;
    *(f32*)(arg0 + 0xB0) = 1.0f;
    *(f32*)(arg0 + 0xB4) = 1.0f;
    *(u8*)(arg0 + 0xB8) = 0;
    return arg0;
}

// 0x801F6290
// Camera-path follower: if the current path point (entry stride 0x84, flag byte at +0x5E) is
// active, stores its XY (clamped to +-1/scale when +0xB8 is set) with Z = 0 at +0x90..+0x98 and
// the path value at +0x9C. If the next point is also active, does the same for it and stores the
// differences at +0xA0..+0xA8 and the value delta at +0xAC.
// (The asm also converts gScreenWidth/gScreenHeight to float via the 0x4330 idiom, but never
// reads the result.)
void ScreenspacePositionDetector_Update(u8* arg0) {
    u8* T = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
    s32 count = *(s32*)(T + 0xC);
    s32 cur = *(s32*)(T + 0x10);
    u8* arr = *(u8**)(T + 0x4);
    if (*(s8*)(arr + (cur % count) * 0x84 + 0x5E) > 0) {
        s32 hasNext = *(s8*)(arr + ((cur + 1) % count) * 0x84 + 0x5E) > 0;

        T = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
        count = *(s32*)(T + 0xC);
        cur = *(s32*)(T + 0x10);
        u8* e = *(u8**)(T + 0x4) + (cur % count) * 0x84;
        f32 px = *(f32*)(e + 0x20);
        f32 py = *(f32*)(e + 0x24);
        f32 pz = 0.0f;
        if (*(u8*)(arg0 + 0xB8) != 0) {
            f32 hx = 1.0f / *(f32*)(arg0 + 0xB0);
            f32 hy = 1.0f / *(f32*)(arg0 + 0xB4);
            px = ClampSwap(px, -hx, hx);
            py = ClampSwap(py, -hy, hy);
        }
        *(f32*)(arg0 + 0x90) = px;
        *(f32*)(arg0 + 0x94) = py;
        *(f32*)(arg0 + 0x98) = pz;
        *(f32*)(arg0 + 0x9C) = WiiInputHistory_GetRoll(arg0, 0);

        if (hasNext) {
            T = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
            count = *(s32*)(T + 0xC);
            s32 nxt = *(s32*)(T + 0x10) + 1;
            u8* e2 = *(u8**)(T + 0x4) + (nxt % count) * 0x84;
            f32 nx = *(f32*)(e2 + 0x20);
            f32 ny = *(f32*)(e2 + 0x24);
            f32 nz = 0.0f;
            if (*(u8*)(arg0 + 0xB8) != 0) {
                f32 hx = 1.0f / *(f32*)(arg0 + 0xB0);
                f32 hy = 1.0f / *(f32*)(arg0 + 0xB4);
                nx = ClampSwap(nx, -hx, hx);
                ny = ClampSwap(ny, -hy, hy);
            }
            f32 dx = *(f32*)(arg0 + 0x90) - nx;
            f32 dy = *(f32*)(arg0 + 0x94) - ny;
            f32 dz = *(f32*)(arg0 + 0x98) - nz;
            *(f32*)(arg0 + 0xA0) = dx;
            *(f32*)(arg0 + 0xA4) = dy;
            *(f32*)(arg0 + 0xA8) = dz;
            *(f32*)(arg0 + 0xAC) = *(f32*)(arg0 + 0x9C) - WiiInputHistory_GetRoll(arg0, 1);
        }
    }
}
}

extern u8  gScreenTextAtlas[];   // 0x80412BC0 (static table)

extern "C" {
void Font_QueueTextQuads(u8* table, const char* text, s32 len, s32 a, s32 b, s32 c); // 0x80187798
}

extern "C" {
// 0x80188F00
// printf-style debug text: formats into a 0x100-byte buffer with vsprintf and hands the text and
// its length plus three state words to Font_QueueTextQuads.
void ScreenText_Printf(const char* fmt, ...) {
    char buf[0x100];
    va_list va;
    va_start(va, fmt);
    s32 n = vsprintf(buf, fmt, va);
    va_end(va);
    Font_QueueTextQuads(gScreenTextAtlas, buf, n, gScreenTextX, gScreenTextY, gScreenTextColor);
}
}

// 0x801AA728
// Returns the float at +0x0.
extern "C" f32 UIAnimKey_GetTime(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x801AA730
// Copies the four floats of a4 (+0x0 to +0xC) to a3 at +0x10 to +0x1C, clears the word at +0x24 of a3; returns 0.
extern "C" s32 UIAnimTrack_SetValue(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x10) = *(f32*)(a4 + 0x0);
    *(f32*)(a3 + 0x14) = *(f32*)(a4 + 0x4);
    *(f32*)(a3 + 0x18) = *(f32*)(a4 + 0x8);
    *(f32*)(a3 + 0x1C) = *(f32*)(a4 + 0xC);
    *(s32*)(a3 + 0x24) = 0;
    return 0;
}

// 0x801AA760
// Copies the four floats of a4 at +0x10 to +0x1C into a3 at +0x0 to +0xC.
extern "C" void UIAnimTrack_GetValue(u8* a3, u8* a4) {
    *(f32*)(a3 + 0x0) = *(f32*)(a4 + 0x10);
    *(f32*)(a3 + 0x4) = *(f32*)(a4 + 0x14);
    *(f32*)(a3 + 0x8) = *(f32*)(a4 + 0x18);
    *(f32*)(a3 + 0xC) = *(f32*)(a4 + 0x1C);
}

extern u8 gVideoModeSelect[];

// 0x80121898
extern "C" void DebugPing(void*, void*) {}

// 0x801219F0
extern "C" void fn_801219F0(void*, f32, f32) {}

// 0x80188ED4
extern "C" void fn_80188ED4(s32 a3) {
    *(s32*)gVideoModeSelect = a3;
}

// 0x801BBE38
extern "C" void fn_801BBE38(void) {}

// 0x801BBE3C
extern "C" void fn_801BBE3C(void) {}

// Writes one BP register command (opcode 0x61) through the write-gather pipe.
static inline void GxBp(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// Reads the u16 at p + off.
static inline s32 U16(const u8* p, s32 off) { return *(const u16*)(p + off); }

extern "C" {
// 0x80158228
// Programs image sampler `idx` (0..7) from the image header p: size, format, address and, for
// images with a second plane (byte +0xD), the extra address / tmem registers. `arg` selects the
// table column (0..3); the programming is skipped when the sampler already holds the same image.
void ScreenCapture_LoadImageSampler(u8* p, s32 idx, s32 arg) {
    GxBp(0xFE000060);
    GxBp(((u32)(idx + 0x80) << 24) | (((u32)*(u8*)(p + 0x12) << 5) & 0x1FE0));
    s32 k = (idx & 3) | (idx >> 3);
    if ((u32)gCachedTexImageAddr[k] != *(u32*)(p + 0x18) || arg != gCachedTlutIndex[k]) {
        gCachedTlutIndex[k] = arg;
        gTextureLoadCounter += 1;
        gCachedTexImageAddr[k] = *(s32*)(p + 0x18);
        GxBp((((u32)*(u8*)(p + 0xF) - 1) & 0xF) << 12 | ((u32)(idx + 0x84) << 24));
        GxBp(((u32)(idx + 0x88) << 24) | ((u32)*(u8*)(p + 0x10) << 20) |
             (((u32)U16(p, 6) - 1) << 10) | ((u32)U16(p, 4) - 1));
        s32 off = arg * 4 + ((s32)*(u8*)(p + 0x13) << 5);
        u32 tbl = *(u32*)(gTexAddressTable + off);
        s32 tbl2 = *(s32*)(lbl_80348A10 + off);
        u32 mask = gTexFormatTable[arg];
        GxBp(((u32)(idx + 0x8C) << 24) | 0xD8000 | (tbl >> 5));
        if (tbl2 >= 0) {
            GxBp(((u32)tbl2 >> 5) | 0xD8000 | ((u32)(idx + 0x90) << 24));
        } else {
            GxBp((u32)(idx + 0x90) << 24);
        }
        u32 planes = *(u8*)(p + 0xD);
        GxBp(((u32)(idx + 0x94) << 24) | ((*(u32*)(p + 0x18) >> 5) & 0xFFFFFF));
        if (planes != 0) {
            GxBp(((u32)(idx + 0x98) << 24) | ((u32)*(u8*)(p + 0x11) << 10) | ((mask >> 9) & 0x3FF));
            GxBp(0xFEFFFF00);
            GxBp(0x0F000000);
            GxBp(((*(u32*)(p + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000);
            GxBp(((mask >> 9) & 0x3FF) | 0x65000000 | ((((s32)planes >> 1) << 10) & 0x1FC00));
            GxBp(0xFEFFFF00);
            GxBp(0x0F000000);
        }
    }
}
}

extern "C" {
s32 Rend_EnableBlend(void);

void Rend_SetTex0Filter(s32 a, s32 b);                                         // 0x8014950C

void GX_ResendVertexDesc(void);                                                 // 0x80149594

void GxBp_SetTexMode0(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u8 a11, u32 a12, u32 a13);                             // 0x8015846C

void Rend_EnsureDisplayListRoom(s32 extra);                                            // 0x80158BC4

void GxBp_SetTevOrder(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12);                                     // 0x80158C34

void GxBp_SetTevColorEnv(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13);                            // 0x80158C94

void GxBp_SetTevAlphaEnv(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13, u32 a14, u32 a15);          // 0x80158D58

u32 GxBp_SetNumIndStages(s32 a3, s32 a4);                                        // 0x80158E64

void GxBp_SetTevIndirect(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13);                            // 0x80158E88

void GxBp_SetIndTexMtx(u32 a3, s32 a4, s32* tbl, s32 a6);                     // 0x80158F04

void GxBp_SetIndTexCoordScale(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8);       // 0x80158FBC

void GxBp_SetIndTexOrder(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11);  // 0x80158FF4

void ScreenCapture_LoadImageSampler(u8* p, s32 a, s32 b);                                  // 0x80158228

void ScreenCapture_BuildVertexGrid(u8* a, u8* b, u8** outBuf, u8** outSize, f32 f1, f32 f2);  // 0x80158530

void GxBp_SetTexCoordSize(u8* p, u32 idx);                                       // 0x801584E8

void ScreenCapture_DrawVertexGrid(u8* p, s32 a4, s32 unused5, s32 unused6, s32 unused7, s32 a8, s32 a9, s32 a10);  // 0x80158870

u32 GxBp_SetBlendAdditive(void);                                                  // 0x80159058

u32 GxBp_SetTevDirect(s32 a3, u8* a4);                                        // 0x80159084

void GX_SendVertexDescOnce(void);                                                 // 0x801590A0

void Rend_DrawIndexed(u32 a, u32 b, s32 c, u32 d, u8* e);                      // 0x80152D84

void Image_SetupTexture(u8* p, u32 a, s32 mode);                               // 0x801578D8

void Image_SetupTextureDoubleWidth(u8* p, u32 a, s32 mode);                               // 0x80157B28

extern s32 lbl_80348938[6];             // 0x80348938

extern u8 gRenderTargetTables[];               // 0x80401C30

extern u8 gScreenGridPositions[];               // 0x80401C40

extern u8 gScreenGridColors[];               // 0x80403740

extern u8 lbl_8040AC50[];               // 0x8040AC50

extern u8 lbl_8040ACB0[];               // 0x8040ACB0

extern s32 gRendFrameCount;                // 0x805FB518

extern f32 lbl_805FF1BC;                // 0x805FF1BC

void  FontMeasureText(u8* a3, u16* text, s32 a5, u32 a6, f32* a7, f32* a8); // 0x801BA74C

extern u16        gDecodedTextBuffer[];   // 0x80413C40 (decoded text buffer)

void Vec3SetX(Vec3* v, f32 x);                           // 0x80058230

void Vec3SetY(Vec3* v, f32 y);                           // 0x80058238

void Vec3SetZero(Vec3* out);                             // 0x800531A8

void fn_800446BC(void* cam, s32 v);                      // 0x800446BC

void fn_80121434(u8* v, f32 a, f32 b);                   // 0x80121434 (vertex u/v)

void fn_8012145C(u8* v, f32 x, f32 y, f32 z);            // 0x8012145C (vertex position)

void Rend_SetModelMatrix(u8* m);                                 // 0x80155724

void UIText_DecodeByteString(void* font, u16* out, const u8* str);   // 0x801BA6F4 (decode string into 16-bit chars)

u16  FontGlyphIndex(u8* font, u16 ch);                      // 0x801BA6E4 (glyph index of a char)

s32  fn_801BA9BC(void);                                  // 0x801BA9BC (stub, returns 0; the original is called with a char)

u8*  TempBufferReserve(s32 size);                              // 0x801BB2F8 (temp vertex buffer)

void fn_801BB338(u8* v, u32 color);                      // 0x801BB338

void TempBufferCommit(s32 size);                              // 0x801BB374 (commit the temp buffer)

u8*  Camera_GetViewMatrix(void);                                  // 0x801D5850

extern u8  gPutVertResultReady;     // 0x805FB6D8 (result record initialised flag)
}

typedef void (*UIVisFn)(void*, s32);                             // element vtable (+0x138): 0x2C show, 0x30 hide

typedef void (*UIColorFn)(void*, s32, f32, f32, f32, f32);       // element vtable (+0x138) +0x2C with a mode and floats

extern const char gUIStrCursorNotDefined[];        // 0x80381318 (log: cursor not defined)

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// Shared body of ScreenCapture_RenderLayers / ScreenCapture_RenderLayersMode: for each of the three capture layers that is enabled,
// programs the GX copy/texture registers and draws its 17 tile blocks.
static void RenderCaptureLayers(void) {
    Rend_SetupFullscreenLayer();
    u32 cfg = (*(u32*)gTexFormatTable);
    s32* enabled = (s32*)(gRenderTargetTables + 0x2410);
    u8* tblB = gRenderTargetTables + 0x7520;
    u8* tblA = gRenderTargetTables + 0x2420;
    u8* rec = gRenderTargetTables + 0x10000 - 0x6EC0;
    for (s32 i = 0; i < 3; i++) {
        if (*enabled != 0) {
            GxBpWrite(0xFE000FE0);
            GxBpWrite(0x410004A0);
            GxBpWrite(0xFE000001);
            GxBpWrite(0x41000001);
            GxBpWrite(0xFE000060);
            GxBpWrite(((u32)*(u8*)(rec + 0x12) << 5) | 0x80000000u);
            if ((u32)gCachedTexImageAddr[0] != *(u32*)(rec + 0x18) || gCachedTlutIndex[0] != 0) {
                u32 src = *(u32*)(rec + 0x18);
                u8 idx = *(u8*)(rec + 0x13);
                gTextureLoadCounter = gTextureLoadCounter + 1;
                gCachedTexImageAddr[0] = (s32)src;
                s32 second = *(s32*)(lbl_80348A10 + idx * 0x20);
                gCachedTlutIndex[0] = 0;
                GxBpWrite((((u32)*(u8*)(rec + 0xF) - 1) & 0xF) << 12 | 0x84000000u);
                GxBpWrite(((u32)*(u16*)(rec + 0x4) - 1) | (((u32)*(u16*)(rec + 0x6) - 1) << 10) |
                          ((u32)*(u8*)(rec + 0x10) << 20) | 0x88000000u);
                GxBpWrite((*(u32*)(gTexAddressTable + idx * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
                if (second >= 0) {
                    GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
                } else {
                    GxBpWrite(0x90000000u);
                }
                GxBpWrite(((*(u32*)(rec + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
                if (*(u8*)(rec + 0xD) != 0) {
                    u32 f = (cfg >> 9) & 0x3FF;
                    GxBpWrite(((f | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(rec + 0x11) << 10) & 0x3FC00u));
                    GxBpWrite(0xFEFFFF00u);
                    GxBpWrite(0x0F000000u);
                    GxBpWrite(((*(u32*)(rec + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
                    GxBpWrite(((f | 0x65000000u) & ~0x1FC00u) |
                              ((((s32)*(u8*)(rec + 0xD) >> 1) << 10) & 0x1FC00u));
                    GxBpWrite(0xFEFFFF00u);
                    GxBpWrite(0x0F000000u);
                }
            }
            GxBpWrite(((u32)*(u16*)(rec + 0x4) - 1) | 0x30000000u);
            GxBpWrite(((u32)*(u16*)(rec + 0x6) - 1) | 0x31000000u);
            u8* buf;
            s32 bufSize;
            ScreenCapture_BuildVertexGrid(tblA, tblB, &buf, (u8**)(&bufSize),
                        (f32)*(u16*)(rec + 0x0) / (f32)*(u16*)(rec + 0x4),
                        (f32)*(u16*)(rec + 0x2) / (f32)*(u16*)(rec + 0x6));
            for (s32 k = 0; k < 0x11; k++) {
                Rend_DrawIndexed(0x98, 0x40, bufSize, 0x40, buf + k * 0x300);
            }
            GxBpWrite(0xFE000001);
            GxBpWrite(0x41000000);
        }
        rec += 0x20;
        tblB += 0x900;
        tblA += 0x1B00;
        enabled += 1;
    }
}

extern "C" {
// Horizontal alignment: 1 = centre, 2 = right, otherwise left.
static f32 AlignX(s32 mode, f32 x, f32 w) {
    if (mode == 1) return x - 0.5f * w;
    if (mode == 2) return x - w;
    return x;
}

// Index of the last char of the line starting at `start` (a '\n' ends it, one char before it).
static u32 LineEnd(const u16* base, u32 start, u32 end) {
    u32 last = end;
    u32 found = 0;
    const u16* p = base + start;
    for (u32 i = start; i < end && found == 0; i++, p++) {
        if (*p == 0xA && i > start) {
            found = 1;
            last = i - 1;
        }
    }
    return last;
}

// One quad corner: texture coordinates, colour, position.
static void PutVert(u8* v, f32 u, f32 w, u32 color, f32 x, f32 y, f32 z) {
    fn_80121434(v, u, w);
    fn_801BB338(v, color);
    fn_8012145C(v, x, y, z);
}
}

extern "C" {
// 0x801588D8
// Sets up the GX state for the screen-capture pass (BP register writes), copies the capture regions
// for both buffers, and finishes with the display-list flush calls.
void ScreenCapture_SetupGX(void) {
    u8* buf;
    s32 bufSize;
    s32 tbl[6];

    Rend_EnsureDisplayListRoom(0x7800);
    Rend_SetTex0Filter(0, 0);
    // The original passes &lbl_805FB598 as r3 to the fn_80158xxx BP helpers; they ignore it.
    GxBp_SetTexMode0(0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    GxBp_SetTevOrder(0, 0, 0, 1, 1, 0, 0, 0, 0, 7);
    GxBp_SetTevColorEnv(0, 0, 0xF, 8, 0xA, 0xF, 0, 0, 0, 1, 0);
    GxBp_SetTevAlphaEnv(0, 0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    GxBp_SetNumIndStages(0, 1);
    GxBp_SetTevIndirect(0, 0, 0, 0, 0, 1, 6, 6, 0, 0, 0);
    for (s32 i = 0; i < 6; i++) tbl[i] = lbl_80348938[i];
    GxBp_SetIndTexMtx(0, 0, tbl, 1);
    GxBp_SetIndTexCoordScale(0, 0, 0, 0, 0, 0);
    GxBp_SetIndTexOrder(0, 0, 0, 0, 0, 0, 0, 0, 0);
    ScreenCapture_BuildVertexGrid(gScreenGridPositions, gScreenGridColors, &buf, (u8**)(&bufSize), lbl_805FF1BC, lbl_805FF1BC);
    s32 flip = gRendFrameCount & 1;
    ScreenCapture_LoadImageSampler(lbl_8040AC50, 0, 0);
    GxBp_SetTexCoordSize(lbl_8040AC50, 0);
    u8* alt = lbl_8040ACB0 + flip * 0x60;
    ScreenCapture_LoadImageSampler(alt, 1, 1);
    ScreenCapture_DrawVertexGrid(buf, bufSize, 0, 0, 0, 0, 0, 0);
    Rend_EnableBlend();
    GxBp_SetBlendAdditive();
    ScreenCapture_LoadImageSampler(lbl_8040AC50 + 0x20, 0, 0);
    GxBp_SetTexCoordSize(lbl_8040AC50 + 0x20, 0);
    ScreenCapture_LoadImageSampler(alt + 0x20, 1, 1);
    ScreenCapture_DrawVertexGrid(buf, bufSize, 0, 0, 0, 0, 0, 0);
    ScreenCapture_LoadImageSampler(lbl_8040AC50 + 0x40, 0, 0);
    GxBp_SetTexCoordSize(lbl_8040AC50 + 0x40, 0);
    ScreenCapture_LoadImageSampler(alt + 0x40, 1, 1);
    ScreenCapture_DrawVertexGrid(buf, bufSize, 0, 0, 0, 0, 0, 0);
    GxBp_SetNumIndStages(0, 0);
    GxBp_SetTevDirect(0, 0);
    GX_ResendVertexDesc();
    GX_SendVertexDescOnce();
}

// 0x801598AC
// Renders the three capture layers, then finishes the three header blocks and the blur block with mode 0.
void ScreenCapture_RenderLayers(void) {
    RenderCaptureLayers();
    Image_SetupTexture(gRenderTargetTables + 0x10000 - 0x6FE0, 0x30008, 0);
    u8* hdr = gRenderTargetTables + 0x10000 - 0x6FE0;
    Image_SetupTexture(hdr + 0x20, 0x30018, 0);
    Image_SetupTexture(hdr + 0x40, 0x30028, 0);
    Image_SetupTextureDoubleWidth(gRenderTargetTables + 0x10000 - 0x6EC0, 0x10060, 0);
}

// 0x80159C60
// Same as ScreenCapture_RenderLayers but the finishing blocks use mode 1 when flag != 0, else 2.
void ScreenCapture_RenderLayersMode(s32 flag) {
    RenderCaptureLayers();
    s32 mode = flag != 0 ? 1 : 2;
    Image_SetupTexture(gRenderTargetTables + 0x10000 - 0x6FE0, 0x30008, mode);
    u8* hdr = gRenderTargetTables + 0x10000 - 0x6FE0;
    Image_SetupTexture(hdr + 0x20, 0x30018, mode);
    Image_SetupTexture(hdr + 0x40, 0x30028, mode);
    Image_SetupTextureDoubleWidth(gRenderTargetTables + 0x10000 - 0x6EC0, 0x10060, mode);
}

// 0x8018DCA4
// Removes the UI cursor: when a cursor screen is set (+0x7C) its three widgets are reset (two get a
// zero tint, the third is hidden), the cursor key (+0x78) is removed from the list and the cursor
// screen is hidden and cleared. Logs when the cursor screen is gone.
void ScreenSetsFlush(void* sets) {
    u8* s = (u8*)sets;
    if (*(u8**)(s + 0x7C) == NULL) return;

    u8* w = fn_8019BF64(*(u8**)(s + 0x7C), 0x0517EA02);
    if (w != NULL) {
        fn_8019BC80(w, 0);
        *(f32*)(w + 0x80) = 0.0f;
        *(f32*)(w + 0x84) = 0.0f;
        *(f32*)(w + 0x88) = 0.0f;
        *(f32*)(w + 0x8C) = 0.0f;
        (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
    }
    w = fn_8019BF64(*(u8**)(s + 0x7C), 0x9C1EBBB8);
    if (w != NULL) {
        fn_8019BC80(w, 0);
        *(f32*)(w + 0x80) = 0.0f;
        *(f32*)(w + 0x84) = 0.0f;
        *(f32*)(w + 0x88) = 0.0f;
        *(f32*)(w + 0x8C) = 0.0f;
        (*(UIColorFn*)(*(u8**)(w + 0x138) + 0x2C))(w, 0x20, 0.0f, 0.0f, 0.0f, 0.003921569f);
    }
    w = fn_8019BF64(*(u8**)(s + 0x7C), 0x382C6918);
    if (w != NULL) (*(UIVisFn*)(*(u8**)(w + 0x138) + 0x30))(w, 2);

    if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), (u8*)(*(u32*)(s + 0x78)));
    u8* cursor = *(u8**)(s + 0x7C);
    if (cursor != NULL) {
        (*(UIVisFn*)(*(u8**)(cursor + 0x138) + 0x30))(cursor, 2);
        if (MotionRecognizers_GetList() != NULL) PtrArray_Remove(MotionRecognizers_GetList(), (u8*)(*(u32*)(s + 0x78)));
    } else {
        UILogDebugf(gUIStrCursorNotDefined);   // "UIEngine::ShowCursor : cursor not defined ..."
    }
    *(u8**)(s + 0x7C) = NULL;
}

// 0x801BA8C8
// Decodes a 0-terminated byte string into 16-bit chars in gDecodedTextBuffer (0xFF escapes: the next
// byte becomes the high byte of the following chars), then forwards to FontMeasureText.
void FontMeasureByteString(void* a3, const u8* str, s32 a5, s32 a6, f32* a7, f32* a8) {
    u16* out = gDecodedTextBuffer;
    u32 hi = 0;
    s32 escape = 0;
    while (*str != 0) {
        u32 c = *str;
        if (escape != 0) {
            hi = c << 8;
            escape = 0;
        } else if (c == 0xFF) {
            escape = 1;
        } else {
            *out++ = (u16)(hi | c);
        }
        str++;
    }
    *out = 0;
    FontMeasureText((u8*)a3, gDecodedTextBuffer, a5, a6, a7, a8);
}

// 0x801BA9C4
// Lays out chars [first, last] of a string as textured quads and draws them. Returns the bounds
// record (four Vec3: top-left, top-right, bottom-left, bottom-right). hAlign/vAlign: 0 start,
// 1 centre, 2 end. Two modes depending on the first byte of the game settings: line-by-line
// layout with newlines (settings != 0) or a single scaled run (settings == 0).
void* FontDrawText(u8* font, s32 flag, u8* str, u32 first, u32 last, u32* colors, u32 colorCount,
                  s32 hAlign, f32 x0, f32 y0, f32 z0, f32 scale, s32 vAlign) {
    u8* rec = (u8*)gDecodedTextBuffer + 0x800;
    f32 y = y0;

    if ((s8)gPutVertResultReady == 0) {
        Vec3SetZero((Vec3*)rec);
        Vec3SetZero((Vec3*)(rec + 0xC));
        Vec3SetZero((Vec3*)(rec + 0x18));
        Vec3SetZero((Vec3*)(rec + 0x24));
        gPutVertResultReady = 1;
    }

    if (EngineGetGameSettings()->skipDebugOverlay != 0) {
        if (str == NULL) return rec;

        u16* text = (u16*)((u8*)gDecodedTextBuffer + 0x830);
        u32 idx = first;
        u32 colorsUsed = 1;
        f32 w0, h0, wTotal, hTotal;

        UIText_DecodeByteString(font, text, str);
        f32 maxX = 0.0f;
        f32 minX = 0.0f;
        u32 lineLast = LineEnd(text, idx, last);
        FontMeasureText((u8*)font, text, idx, lineLast, &w0, &h0);
        FontMeasureText((u8*)font, text, idx, last, &wTotal, &hTotal);

        f32 x = AlignX(hAlign, x0, w0);
        if (vAlign == 1) y -= 0.5f * hTotal;
        else if (vAlign == 2) y -= hTotal;

        Vec3SetX((Vec3*)rec, x);
        Vec3SetY((Vec3*)rec, y);
        Vec3SetY((Vec3*)(rec + 0xC), y);
        Vec3SetX((Vec3*)(rec + 0x18), x);
        if (maxX > x) minX = x;

        f32 vScale = *(f32*)(font + 0x10) / *(f32*)(font + 0x14);
        u8* quads = TempBufferReserve((s32)(((last - first) + 1) * 4 * 0x18));
        u8* out = quads;
        u16* p = text + idx;
        s32 verts = 0;

        while (idx <= last && *p != 0) {
            u16 ch = *p;
            u32 color = *colors;
            if (colorsUsed < colorCount) {
                colorsUsed++;
                colors++;
            }
            if (ch == 0xA) {
                if (!(maxX >= x)) maxX = x;
                idx++;
                lineLast = LineEnd(text, idx, last);
                FontMeasureText((u8*)font, text, idx, lineLast, &w0, &h0);
                x = AlignX(hAlign, x0, w0);
                if (minX > x) minX = x;
                y += 1.0f;
                p++;
                str++;
            } else {
                u16 glyph = FontGlyphIndex(font, ch);
                u32 off = (u32)glyph * 0xC;
                u8* tbl = *(u8**)(font + 0xC);
                f32 adv = (*(f32*)(font + 0x18) * *(f32*)(tbl + off + 8)) / *(f32*)(font + 0x10);
                if (glyph < *(u32*)(font + 0x1C) && *p != 1) {
                    if (fn_801BA9BC() != 0) color = (color & 0xFF000000u) | 0x00FF0000u | 0xFFFFu;
                    tbl = *(u8**)(font + 0xC);
                    f32 u0 = *(f32*)(tbl + off);
                    f32 u1 = u0 + *(f32*)(tbl + off + 8);
                    f32 v0 = *(f32*)(tbl + off + 4);
                    PutVert(out, u0, v0, color, x, y, z0);
                    PutVert(out + 0x18, u1, v0, color, x + adv, y, z0);
                    PutVert(out + 0x30, u0, vScale + v0, color, x, 1.0f + y, z0);
                    PutVert(out + 0x48, u1, vScale + v0, color, x + adv, 1.0f + y, z0);
                    x += adv;
                    verts += 4;
                    out += 0x60;
                }
                p++;
                str++;
                idx++;
            }
        }

        if (!(maxX >= x)) maxX = x;
        if (idx > last || *p == 0) {
            Vec3SetX((Vec3*)rec, minX);
            Vec3SetX((Vec3*)(rec + 0x18), minX);
            Vec3SetX((Vec3*)(rec + 0x24), maxX);
            Vec3SetY((Vec3*)(rec + 0x24), 1.0f + y);
            Vec3SetY((Vec3*)(rec + 0x18), 1.0f + y);
            Vec3SetX((Vec3*)(rec + 0xC), maxX);
        }

        s32 nQuads = verts >> 2;
        if (nQuads > 0) {
            TempBufferCommit(verts * 0x18);
            fn_800446BC(gCamera, *(s32*)(font + 0x4));
            if (flag != 0) Rend_SetModelMatrix(Camera_GetViewMatrix());
            Rend_DrawIndexedQuads(nQuads, quads);
        }
        return rec;
    }

    // Single scaled run, no line breaks handling beyond restarting the x position.
    if (str == NULL) return rec;

    u16* text = (u16*)((u8*)gDecodedTextBuffer + 0x1030);
    u32 idx = first;
    u32 colorsUsed = 1;
    u16* p = text + idx;
    f32 w, h;

    UIText_DecodeByteString(font, text, str);
    FontMeasureText((u8*)font, text, idx, last, &w, &h);
    w = w * scale;
    h = h * scale;

    f32 x = AlignX(hAlign, x0, w);
    if (vAlign == 1) y -= h * 0.5f;
    else if (vAlign == 2) y -= h;

    f32 scaledH = *(f32*)(font + 0x10) * scale;
    f32 vScale = *(f32*)(font + 0x10) / *(f32*)(font + 0x14);
    u8* quads = TempBufferReserve((s32)(((last - first) + 1) * 4 * 0x18));
    u8* out = quads;
    s32 verts = 0;

    while (idx <= last && *p != 0) {
        u16 ch = *p;
        u32 color = *colors;
        if (colorsUsed < colorCount) {
            colorsUsed++;
            colors++;
        }
        if (ch == 0xA) {
            x = AlignX(hAlign, x0, w);
            p++;
            idx++;
            y -= h;
        } else {
            u16 glyph = FontGlyphIndex(font, ch);
            u32 off = (u32)glyph * 0xC;
            u8* tbl = *(u8**)(font + 0xC);
            f32 adv = scale * (*(f32*)(font + 0x18) * *(f32*)(tbl + off + 8));
            if (glyph < *(u32*)(font + 0x1C)) {
                if (glyph > 0xC2) color = (color & 0xFF000000u) | 0x00C40000u | 0xC6C3u;
                f32 u0 = *(f32*)(tbl + off);
                f32 u1 = u0 + *(f32*)(tbl + off + 8);
                f32 v0 = *(f32*)(tbl + off + 4);
                PutVert(out, u0, vScale + v0, color, x, y, z0);
                PutVert(out + 0x18, u1, vScale + v0, color, x + adv, y, z0);
                PutVert(out + 0x30, u0, v0, color, x, y + scaledH, z0);
                PutVert(out + 0x48, u1, v0, color, x + adv, y + scaledH, z0);
                x += adv;
                verts += 4;
                out += 0x60;
            }
            p++;
            idx++;
        }
    }

    s32 nQuads = verts >> 2;
    if (nQuads > 0) {
        TempBufferCommit(verts * 0x18);
        fn_800446BC(gCamera, *(s32*)(font + 0x4));
        if (flag != 0) Rend_SetModelMatrix(Camera_GetViewMatrix());
        Rend_DrawIndexedQuads(nQuads, quads);
    }
    return rec;
}
}

extern "C" {
s32 UIScreenSet_CloseAllWidgets(u8* set);                                  // 0x80198C78

void    HudSendEvent(void* mgr, s32 id, s32 a, s32 b);           // 0x801BBB68

s32   AsyncFile_QueueRead(u8* obj, s32 a, u8* buf, u32 size, s32 b);          // 0x801E4FE0

BOOL  AsyncFile_IsRequestDone(u8* obj, u32* handle);                              // 0x801E51AC

s32   Zlib_InflateOnce(u8* p);                                             // 0x801E6EB8

s32   Zlib_InflateStep(u8* p);                                             // 0x801E6F08

s32   fn_801E6F78(u8* p);                                             // 0x801E6F78

s32   OSIsThreadTerminated(OSThread* t);                                       // 0x8023C168

void  OSSleepTicks(s32 hi, u32 lo);                                    // 0x8023D3C8

extern u8  gSirLoaderThreadBlock[];          // 0x8048A8E0 (thread block: thread at +0x4A0, stack at +0x7C8, buffer at +0x27E0)
}

extern u8 gAudio[];          // audio manager

extern "C" {
void Audio_ReleaseZoneSounds(u8* audio, s32 zone);                      // 0x801FF590
}

extern f32 lbl_805FFBC0;          // float constant (zeroed value for +0x4C)

extern "C" {
f32   fn_8033F1FC(f32 y, f32 x);                                         // 0x8033F1FC (MSL atan2)

extern f32 lbl_80600110;

extern f32 lbl_80600114;

extern f32 lbl_80600118;

extern f32 lbl_8060011C;

extern f32 lbl_80600120;

extern f32 lbl_80600124;

extern f32 lbl_80600128;

extern f32 lbl_8060012C;
}

extern u8  gDiscReadPending[];              // 0x805FBB10 (flag, see DiscRead_Callback)

extern u8  gDiscReadFailed[];              // 0x805FBB11

extern "C" {
s32    DVDGetDriveStatus(void);                                  // 0x8025394C

s32    DVDReadAsync(u8* fileInfo, void* addr, s32 len, s32 offset, void* cb, s32 prio);

s32    DVDOpen(char* path, u8* p);                           // 0x8024F1E8

void   DVDClose(u8* p);                                       // 0x8024F494

extern s32 lbl_805F954C;            // 0x805F954C (menu text colour)

extern s32 gScreenTextCharWidth;            // 0x805FB640

extern s32 gScreenTextCharHeight;            // 0x805FB644
}

extern u8 lbl_805FB6E0[];

extern u8 gFaderDisabled;

extern u8 gCombatHudSuppressed[];

extern u8 gCombatHudShowPending[];

// Resolves a packed action word: type 3 indexes the context's table (ctx+0x54), others pass through.
static u32 ResolveActionWord(u32 word, u8* ctx) {
    if (((word >> 27) & 0xF) != 3) {
        return word;
    }
    u32* table = *(u32**)(ctx + 0x54);
    u32 idx = word & 0x3FFFF;
    if (table != NULL && idx < table[0]) {
        return table[idx + 1];
    }
    return 0x3FFFF;
}

// Points gStringTable2 at the context's first sub-object, then fires the resolved action.
static s32 FireActionWord(u32 word, u8* ctx) {
    gStringTable2 = *(void**)(*(u8**)ctx + 0xC);
    u32 action = ResolveActionWord(word, ctx);
    return TriggerDoAction(&action, *(void**)(ctx + 0x10), NULL);
}

// Is slot a valid zone-slot index (0 .. total of the 13 global-settings counters)?
static BOOL SlotInRange(s32 slot) {
    BOOL ok = FALSE;
    if (slot >= 0) {
        s32 a = *(s32*)(GetGlobalSettings() + 0x4C);
        s32 b = *(s32*)(GetGlobalSettings() + 0x34);
        s32 c = *(s32*)(GetGlobalSettings() + 0x50);
        s32 d = *(s32*)(GetGlobalSettings() + 0x54);
        s32 e = *(s32*)(GetGlobalSettings() + 0x58);
        s32 f = *(s32*)(GetGlobalSettings() + 0x5C);
        s32 g = *(s32*)(GetGlobalSettings() + 0x60);
        s32 h = *(s32*)(GetGlobalSettings() + 0x64);
        s32 i = *(s32*)(GetGlobalSettings() + 0x38);
        s32 j = *(s32*)(GetGlobalSettings() + 0x3C);
        s32 k = *(s32*)(GetGlobalSettings() + 0x40);
        s32 l = *(s32*)(GetGlobalSettings() + 0x44);
        s32 m = *(s32*)(GetGlobalSettings() + 0x48);
        if (slot < m + (l + (k + (j + (i + (h + (g + (f + (e + (d + (c + (b + a))))))))))))
            ok = TRUE;
    }
    return ok;
}

// 0x80048A8C
void ReleaseHUD(void) {
    u8 t = gCombatHudShowPending[0];
    gCombatHudSuppressed[0] = 0;
    if (t == 0) return;
    gCombatHudShowPending[0] = 0;
    ShowSelectionHUD();
}

extern "C" {
// 0x8006D774
// Walks five 8-byte slots at +0x1D4. Each pending entry is cleared, its owner/self action
// bits (+0xA4 of the owner at +0x9C, and +0x74) are checked and TriggerDoAction runs,
// then the entity gets event 0xA29C69BA.
void fn_8006D774(u8* p) {
    for (u32 i = 0; i < 5; i++) {
        u8* entry = *(u8**)(p + 0x1D4 + i * 8);
        if (entry == NULL) continue;
        *(void**)(p + 0x1D4 + i * 8) = NULL;
        u8* owner = *(u8**)(p + 0x9C);
        if (owner != NULL && ((*(u32*)(owner + 0xA4) >> 27) & 0xF) != 0) {
            TriggerDoAction(owner + 0xA4, entry, p);
        }
        if (((*(u32*)(p + 0x74) >> 27) & 0xF) != 0) {
            TriggerDoAction(p + 0x74, entry, p);
        }
        EventSend(gEventMgr, p, p, 0xA29C69BAu, 0, 0, 1, 0);
    }
}

// 0x80137684
// For the zone assigned to the given slot, walks all its objects (first the table at
// +0x8C/+0x120, then the extra table at +0x90/+0x12C) and calls fn_8006D774 for those whose
// record has flags 0x100 (+0x1C) and bit 0 (+0x20) set, with an owner (+4) that also has 0x100.
void fn_80137684(u8* world, s32 slot) {
    s32 zone = SlotInRange(slot) ? *(s32*)(*(u8**)(world + 0xB0) + slot * 0x30 + 0x8) : -2;
    if (zone > 0) {
        s32 off4 = 0;
        s32 off64 = 0;
        u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
        for (s32 n = 0; n < total; n++) {
            res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 first = *(s32*)(res + 0x94);
            u8* ent;
            u8* rec;
            if (n < first) {
                ent = *(u8**)(*(u8**)(res + 0x120) + off4);
                rec = *(u8**)(res + 0x8C) + off64;
            } else {
                s32 m = n - first;
                ent = *(u8**)(*(u8**)(res + 0x12C) + m * 4);
                rec = *(u8**)(res + 0x90) + (m << 6);
            }
            if ((*(u32*)(rec + 0x1C) & 0x100) != 0 && (*(u32*)(rec + 0x20) & 1) != 0 && ent != NULL) {
                u8* owner = *(u8**)(ent + 0x4);
                if (owner != NULL && (*(u32*)(owner + 0x1C) & 0x100) != 0) {
                    fn_8006D774(ent);
                }
            }
            off64 += 0x40;
            off4 += 4;
        }
    }
}

// 0x80158D58
// Sends one packed BP register word built from twelve fields (a3 is unused). The bit layout
// depends on bit 1 of a9.
void GxBp_SetTevAlphaEnv(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13, u32 a14, u32 a15) {
    (void)a3;
    u32 v;
    if (a9 & 2) {
        v = a14 | ((a15 * 4) | ((a8 * 0x10) | (a7 << 7))) |
            ((a6 << 10) | ((a5 << 13) | (((a12 << 19) & ~0x40000u) | ((a9 << 18) & 0x40000) | 0x30000))) |
            (((a9 << 18) & 0xFFF00000u) | (a13 << 22) | (((a4 * 2) + 0xC1) << 24));
    } else {
        v = a14 | ((a15 * 4) | ((a8 * 0x10) | ((a7 << 7) | (a6 << 10)))) |
            ((a5 << 13) | ((a10 << 16) | ((a9 << 18) | (a12 << 19))) |
             ((a11 << 20) | (a13 << 22) | (((a4 * 2) + 0xC1) << 24)));
    }
    GxBp(v);
}

// 0x8018D648
// Release the pointer at slot arg1 (4-byte stride from +0x88 of arg0) through UIScreenSet_CloseAllWidgets, then clear it.
void ScreenSets_CloseSet(u8* arg0, s32 arg1) {
    u8* slot = arg0 + arg1 * 4;
    if (*(void**)(slot + 0x88) != NULL) {
        UIScreenSet_CloseAllWidgets(*(u8**)(slot + 0x88));
    }
    *(void**)(slot + 0x88) = NULL;
}
}

// 0x8018DEE0
extern "C" u32 fn_8018DEE0(u8* a3) {
    return *(u32*)(a3 + 0x7C) != 0;
}

// 0x8019552C
// Returns the address of entry [index] (stride at +0x8) of the table at +0x10, where index is a4; 0 when the
// index is negative or not below the count at +0x4.
extern "C" u8* StridedArray_GetAt(u8* a3, s32 a4) {
    if (a4 >= 0 && a4 < *(s32*)(a3 + 0x4)) {
        return (*(u8**)(a3 + 0x10) + a4 * *(s32*)(a3 + 0x8));
    }
    return 0;
}

// 0x8019555C
extern "C" s32 fn_8019555C(u8* a3) {
    return *(s32*)(a3 + 0x0);
}

extern "C" {
// 0x801B3940
// Debug menu list: writes two GX BP register words, then prints the title (object text at +0) and the
// visible window of list entries (scroll offset s16 +0x6A, count s16 +0x68, selected node +0x64).
// The selected line is marked with ">>" and drawn in white.
void fn_801B3940(void* menu) {
    u8* obj = (u8*)menu;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0x410004A0u;

    // find the last node of the list (nodes link through the base pointer stored at node-4 / node-8)
    u8* head = *(u8**)(*(u8**)(obj + 0x60) + 0x14);
    u8* node = (head != NULL) ? head + 8 : NULL;
    u8* last = node;
    while (node != NULL) {
        u8* nb = *(u8**)(node - 4);
        last = node;
        node = (nb != NULL) ? nb + 8 : NULL;
    }

    f32 y = (f32)(gScreenTextCharHeight * 4);
    gScreenTextColor = 0xFFBFBFBF;
    gScreenTextY = (s32)y;
    gScreenTextX = (s32)(f32)(gScreenTextCharWidth * 8);
    ScreenText_Printf("%s", (const char*)obj);
    y = y + (f32)gScreenTextCharHeight;

    // walk back by the scroll offset
    s16 skipped = 0;
    u8* cur = last;
    s32 scroll = *(s16*)(obj + 0x6A);
    while (skipped < scroll && cur != NULL) {
        u8* pb = *(u8**)(cur - 8);
        last = cur;
        skipped++;
        cur = (pb != NULL) ? pb + 8 : NULL;
    }

    s16 shown = 0;
    while (last != NULL && shown < *(s16*)(obj + 0x68)) {
        s32 colour = lbl_805F954C;
        if (last == *(u8**)(obj + 0x64)) {
            colour = -1;
            gScreenTextColor = -1;
            gScreenTextY = (s32)y;
            f32 h = (f32)gScreenTextCharWidth;
            gScreenTextX = (s32)((f32)(gScreenTextCharWidth * 8) - 2.5f * h);
            ScreenText_Printf("%s", ">>");
        }
        gScreenTextColor = colour;
        gScreenTextY = (s32)y;
        gScreenTextX = (s32)(f32)(gScreenTextCharWidth * 8);
        ScreenText_Printf("%s", (const char*)(last + 0x60));
        shown++;
        u8* pb = *(u8**)(last - 8);
        y = y + (f32)gScreenTextCharHeight;
        last = (pb != NULL) ? pb + 8 : NULL;
    }
}

// Glyph index of a character: table at font+8, indexed by the 16-bit char code times 2.
// 0x801BA6E4
u16 FontGlyphIndex(u8* font, u16 ch) {
    u8* table = *(u8**)(font + 0x8);
    return *(u16*)(table + (((u32)ch << 1) & 0x1FFFE));
}

// Reserves a 32-byte aligned block of the temp buffer (growing it if needed) and returns it.
// 0x801BB2F8
u8* TempBufferReserve(s32 size) {
    s32 n = (size + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < n) {
        Rend_ReserveDLBytes(n);
    }
    return sRendDLCursor + sRendDLCapacity;
}

// Commits a block reserved with TempBufferReserve: it is taken off the free area.
// 0x801BB374
void TempBufferCommit(s32 size) {
    s32 n = (size + 0x1F) & ~0x1F;
    if (sRendDLBytesLeft < n) {
        Rend_ReserveDLBytes(n);
    }
    sRendDLBytesLeft -= n;
    sRendDLCapacity += n;
}
}

// 0x801BB3CC
extern "C" void fn_801BB3CC(s32 a3) {
    *(s32*)lbl_805FB6E0 = a3;
}

extern "C" {
// 0x801BB3D4
// When the object at +0x4 of arg0 has none of the flags 0x20500 set, and arg4 has bit 1 set at
// +0x28, forwards arg4 with the caller's arguments to HudSendEvent. Returns 0 when flagged,
// otherwise 1.
s32 fn_801BB3D4(u8* arg0, s32 arg1, s32 arg2, s32 arg3, u8* arg4) {
    u8* obj;

    if (arg0 != NULL) {
        obj = *(u8**)(arg0 + 0x4);
        if (*(s32*)(obj + 0x20) & 0x20500) {
            return 0;
        }
        if (*(s32*)(arg4 + 0x28) & 2) {
            HudSendEvent(arg4, arg1, arg2, arg3);
        }
    }
    return 1;
}

// 0x801BB434
// Event callback: if obj has flag 2 at +0x28 it forwards to HudSendEvent. Returns 1 for a
// NULL object or after forwarding, 0 otherwise.
s32 fn_801BB434(void* mgr, s32 id, s32 a, s32 b) {
    if (mgr == NULL) {
        return 1;
    }
    if ((*(s32*)((u8*)mgr + 0x28) & 2) != 0) {
        HudSendEvent(mgr, id, a, b);
        return 1;
    }
    return 0;
}

// 0x801BB478
// Resets the record's state; when arg1 is set and the +0xC index is valid, keeps the 0x80 state bit.
void fn_801BB478(u8* arg0, s32 arg1) {
    s32 flags = *(s32*)(arg0 + 0x28) & ~0x81;
    *(s32*)(arg0 + 0x28) = flags;
    if (arg1 != 0 && *(s32*)(arg0 + 0xC) > -1) {
        *(s32*)(arg0 + 0x28) = flags | 0x80;
    } else {
        *(s32*)(arg0 + 0x4) = -1;
        *(s32*)(arg0 + 0xC) = -1;
    }
    f32 sp14 = *(f32*)(arg0 + 0x3C);
    f32 sp8 = *(f32*)(arg0 + 0x40);
    f32 spC = *(f32*)(arg0 + 0x44);
    f32 sp10 = *(f32*)(arg0 + 0x48);
    *(s32*)(arg0 + 0x8) = -1;
    *(s32*)(arg0 + 0x28) = *(s32*)(arg0 + 0x28) & 0x80;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x4C) = lbl_805FFBC0;
    *(f32*)(arg0 + 0x2C) = sp14;
    *(f32*)(arg0 + 0x30) = sp8;
    *(f32*)(arg0 + 0x34) = spC;
    *(f32*)(arg0 + 0x38) = sp10;
}
}

// 0x801BBEDC
extern "C" s32 fn_801BBEDC(void) {
    return 0;
}

extern "C" {
// 0x801BBEE4
// Free the block if it exists and the delete flag asks for it; returns the pointer.
u8* FSMNode_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0 && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x801BC41C
// Returns 1 when the action word at +8 has no type; otherwise fires it and returns the
// result of TriggerDoAction.
BOOL FSMTransition_CheckCondition(u8* arg0, u8* arg1) {
    u32 word = *(u32*)(arg0 + 0x8);
    if (((word >> 27) & 0xF) == 0) {
        return 1;
    }
    return FireActionWord(word, arg1);
}
}

// 0x801D65B4
extern "C" void Fader_Disable(void) {
    gFaderDisabled = 1;
}

// 1 when the second signed word is not negative (and the first is).
// 0x801E4B00
extern "C" u32 fn_801E4B00(u8* a3) {
    if (*(s32*)(a3 + 16) < 0) return 0;
    return *(s32*)(a3 + 20) >= 0;
}

extern "C" {
// 0x801E6FAC
// Pumps one streamed archive read. Types 1 and 2 run a worker thread (copy / inflate); otherwise
// the request is fed through the handle table: when the handle (+0x50) is ready for the first time
// the buffer is set up and a streamed-inflate thread started, when the thread finishes the next chunk
// is queued. With `wait` set the call blocks (sleeping 100 ms steps) until the worker is done.
// Returns 1 when the request is complete, 0 while it is still running.
s32 SirLoader_PumpRead(u8* p, s32 wait, f32 t) {
    (void)t;
    u8* blk = gSirLoaderThreadBlock;
    if (*(s32*)(p + 4) == 0) return 1;
    s32 mode = *(s32*)p;
    if (mode == 2 || mode == 1) {
        if (*(s32*)p == 1 && *(void**)(p + 0x84) == NULL) {
            OSThread* th = (OSThread*)(blk + 0x10 + 0x490);
            *(OSThread**)(p + 0x84) = th;
            OSCreateThread(th, (OSThreadFunc)fn_801E6F78, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(th);
        }
        if (*(s32*)p == 2 && *(void**)(p + 0x84) == NULL) {
            OSThread* th = (OSThread*)(blk + 0x10 + 0x490);
            *(OSThread**)(p + 0x84) = th;
            OSCreateThread(th, (OSThreadFunc)Zlib_InflateOnce, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(th);
        }
        OSThread* th = *(OSThread**)(p + 0x84);
        if (th != NULL) {
            if (wait != 0) {
                while (OSIsThreadTerminated(th) == 0) {
                    u64 ticks = (u64)(OSGetBusClock() / 4 / 1000) * 100;
                    OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
                }
            }
            if (OSIsThreadTerminated(*(OSThread**)(p + 0x84)) != 0) {
                *(void**)(p + 0x84) = NULL;
                return 1;
            }
            return 0;
        }
    }
    if (*(s32*)(p + 0x44) == 0) {
        u32 h = *(u32*)(p + 0x50);
        if (AsyncFile_IsRequestDone(gAsyncFileQueue, &h) != 0 && *(s32*)p == 0) return 1;
        return 0;
    }
    OSThread* th = *(OSThread**)(p + 0x84);
    if (th == NULL) {
        if (*(void**)(p + 0x78) == NULL && *(s32*)(p + 0x14) == 0) {
            u32 limit = *(u32*)(p + 0x60);
            u32 off = *(u32*)(p + 0x7C);
            u32 len = off < limit ? off : limit;
            u8* buf = blk + 0x27E0;
            buf[off] = 0xA5;
            buf[off + 1] = 0xA6;
            buf[off + 2] = 0xA7;
            buf[off + 3] = 0xA8;
            gZlibStreamActive[0] = 1;
            buf[off + 4] = 0xA9;
            *(u8**)(p + 0x78) = buf;
            *(s32*)(p + 0x50) = AsyncFile_QueueRead(gAsyncFileQueue, *(s32*)(p + 0x54), buf, (len + 0x1F) & 0xFFFFFFE0u,
                                             *(s32*)(p + 0x68));
        }
        u32 h = *(u32*)(p + 0x50);
        if (AsyncFile_IsRequestDone(gAsyncFileQueue, &h) != 0) {
            u32 n = *(u32*)(p + 0x7C);
            u32 rem = *(u32*)(p + 0x60) - *(u32*)(p + 0x14);
            *(u8**)(p + 0xC) = *(u8**)(p + 0x78);
            if (!(n < rem)) n = rem;
            OSThread* nt = (OSThread*)(blk + 0x10 + 0x490);
            *(u32*)(p + 0x10) = n;
            *(s32*)(p + 0x1C) = *(s32*)(p + 0x64) - *(s32*)(p + 0x20);
            *(OSThread**)(p + 0x84) = nt;
            OSCreateThread(nt, (OSThreadFunc)Zlib_InflateStep, p, blk + 0x7C8 + 0x2000, 0x2000, 0x1F, 1);
            OSResumeThread(nt);
        }
        return 0;
    }
    if (wait != 0) {
        while (OSIsThreadTerminated(th) == 0) {
            u64 ticks = (u64)(OSGetBusClock() / 4 / 1000) * 100;
            OSSleepTicks((s32)(ticks >> 32), (u32)ticks);
        }
    }
    if (OSIsThreadTerminated(*(OSThread**)(p + 0x84)) != 0) {
        *(void**)(p + 0x84) = NULL;
        if (*(void**)(p + 0x78) == NULL) return 1;
        u32 n = *(u32*)(p + 0x7C);
        u32 rem = *(u32*)(p + 0x60) - *(u32*)(p + 0x14);
        if (!(n < rem)) n = rem;
        *(s32*)(p + 0x50) = AsyncFile_QueueRead(gAsyncFileQueue, *(s32*)(p + 0x54), *(u8**)(p + 0x78), (n + 0x1F) & 0xFFFFFFE0u,
                                         *(s32*)(p + 0x68) + (s32)(*(u32*)(p + 0x14) >> 11));
    }
    return 0;
}

// 0x801F6610
f32 WiiInputHistory_GetRoll(u8* arg0, s32 arg1) {
    u8* T = WiiInputHistory_Get(*(s32*)(arg0 + 0x4));
    s32 n = *(s32*)(T + 0xC);
    s32 s = *(s32*)(T + 0x10) + arg1;
    u8* arr = *(u8**)(T + 0x4);

    u8* e0 = arr + (s % n) * 0x84;
    f32 ang1 = fn_8033F1FC(*(f32*)(e0 + 0x38), *(f32*)(e0 + 0x34));
    f32 first = lbl_80600114 + lbl_80600114 * (lbl_80600110 * ang1);

    u8* e1 = arr + ((s + 1) % n) * 0x84;
    u8* e2 = arr + (s % n) * 0x84;
    u8* e3 = arr + ((s + 2) % n) * 0x84;
    u8* e4 = arr + ((s + 3) % n) * 0x84;
    u8* e5 = arr + ((s + 4) % n) * 0x84;

    f32 xa = lbl_80600118 * *(f32*)(e2 + 0xC) + lbl_8060011C * *(f32*)(e1 + 0xC);
    f32 ya = lbl_80600118 * *(f32*)(e2 + 0x10) + lbl_8060011C * *(f32*)(e1 + 0x10);
    f32 xb = lbl_80600120 * *(f32*)(e3 + 0xC) + xa;
    f32 yb = lbl_80600120 * *(f32*)(e3 + 0x10) + ya;
    f32 xc = lbl_8060011C * *(f32*)(e4 + 0xC) + xb;
    f32 yc = lbl_8060011C * *(f32*)(e4 + 0x10) + yb;
    f32 xd = lbl_80600118 * *(f32*)(e5 + 0xC) + xc;
    f32 yd = lbl_80600118 * *(f32*)(e5 + 0x10) + yc;
    f32 ang2 = fn_8033F1FC(yd, xd);

    f32 alt = lbl_80600114 * (-(lbl_80600110 * ang2));
    f32 f31 = first;
    if ((s8)*(s8*)(e0 + 0x5E) != 2) {
        f31 = alt;
    }
    f31 = f31 - lbl_80600114;
    while (f31 > lbl_80600128) {
        f31 = f31 - lbl_80600124;
    }
    while (f31 < lbl_8060012C) {
        f31 = f31 + lbl_80600124;
    }
    return f31;
}
}

// 0x802041F4
extern "C" void DiscRead_Callback(s32 a3) {
    if (a3 != -1) {
        gDiscReadPending[0] = 0;
        return;
    }
    gDiscReadFailed[0] = 1;
    gDiscReadPending[0] = 0;
}

extern "C" {
// 0x80204210
// Steps one disc read request e (state at +0, sub-state at +4): state 0 opens the file
// (DVDOpen), state 1 starts the async read and then polls the drive status (calling the
// queue's error callbacks at gAsyncFileQueue+0x24 / +0x28), state 3 closes the file. Returns 1 when
// the request is finished, 0 while pending; a request pending for more than 0x14 steps is
// aborted through the callback at gAsyncFileQueue+0x24.
// Callers pass extra (s32, f32) arguments that are ignored.
s32 DiscRead_StepRequest(u8* e) {
    typedef void (*CbName)(u8*, s32);
    typedef void (*CbFile)(u8*, u8*);
    u8* rec = *(u8**)(e + 0xC);
    switch (*(s32*)(e + 0x0)) {
    case 0:
        if (*(s32*)(e + 0x4) == 1) {
            if (DVDOpen((char*)(rec + 1), rec + 0x128) != 0) return 1;
            *(s32*)(e + 0x8) += 1;
            return 0;
        }
        break;
    case 1:
        if (*(s32*)(e + 0x4) == 1) {
            gDiscReadFailed[0] = 0;
            gDiscReadPending[0] = 1;
            if (DVDReadAsync(rec + 0x128, *(void**)(e + 0x10), *(s32*)(e + 0x14),
                             *(s32*)(e + 0x18) << 11, (void*)DiscRead_Callback, 2) != 0) {
                *(s32*)(e + 0x4) = 2;
            } else {
                (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
            }
        } else if (*(s32*)(e + 0x4) == 2) {
            if (gDiscReadPending[0] != 0) {
                u32 idx = (u32)(DVDGetDriveStatus() + 1);
                if (idx <= 12) {
                    if (idx == 0) {
                        // status -1 (fatal error)
                        (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
                    } else if (idx == 5 || idx == 7 || idx == 12) {
                        // status 4 (no disc), 6 (wrong disc), 11 (retry)
                        (*(CbFile*)(gAsyncFileQueue + 0x28))(rec + 1, rec + 0x128);
                    }
                }
            }
            if (gDiscReadPending[0] == 0) return 1;
        }
        break;
    case 3:
        if (*(s32*)(e + 0x4) == 1) {
            DVDClose(rec + 0x128);
            return 1;
        }
        break;
    default:
        break;
    }
    if (*(s32*)(e + 0x8) > 0x14) {
        (*(CbName*)(gAsyncFileQueue + 0x24))(rec + 1, 0);
        return 1;
    }
    return 0;
}

// 0x8020A68C
void fn_8020A68C(s32 zone) {
    Audio_ReleaseZoneSounds(gAudio, zone);
}
}

extern "C++" {
extern void* gVictoryShotHiddenUI[];
}

extern "C" {
void Fader_Start(u8 a, f32 b);

void FaderSetTargetColour(f32 a0, f32 a1, f32 a2);

u8*        fn_801E73E4(u8* p, s32 del);  // 0x801E73E4
}

extern u8   gVictoryShotCopied;

extern u8  gVictoryShotFrameWaited;

// Test-and-set of a once flag: 1 when it was already set, 0 the first time.
// 0x80042B0C
extern "C" s32 VictoryShot_WaitOneFrame(void) {
    if (gVictoryShotFrameWaited != 0) return 1;
    gVictoryShotFrameWaited = 1;
    return 0;
}

extern "C" {
// 0x80042B30
void VictoryShot_FlashAndRestoreUI(void) {
    s32 i;
    u8* obj;

    FaderSetTargetColour(1.0f, 1.0f, 1.0f);
    Fader_Start(1, 0.08f);
    PlaySound(0x4AE3C760u, 0, 0, 0, 0, 0);
    for (i = 0; i < 0x96; i++) {
        obj = (u8*)gVictoryShotHiddenUI[i];
        if (obj != NULL) {
            ((void (*)(void*, s32))(*(void**)(*(u8**)(obj + 0x138) + 0x2C)))(obj, 2);
            gVictoryShotHiddenUI[i] = NULL;
        }
    }
}
}

// 0x80042BE8
extern "C" s32 VictoryShot_OnCopied(void) {
    gVictoryShotCopied = 1;
    return 1;
}

extern "C" {
// 0x801E73C8
// Registers the global object gSirLoader with its destructor fn_801E73E4 (tail call).
void IdPool_StaticInit(void) {
    __register_global_object(gSirLoader, (void (*)(void*))fn_801E73E4, gSirLoaderThreadBlock);
}
}
