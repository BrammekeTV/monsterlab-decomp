#include "types.h"
#include "engine/math.h"
#include "game/clip_ring.h"
#include <string.h>
#include <math.h>
#include "revolution.h"
#include "game/character.h"
#include <stdint.h>
#include <stdlib.h>
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/engine.h"
#include "game/script_callbacks.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  Quat_GetMatrixAxis(f32* out, u8* quat);                    // 0x801455E0

extern u8  gScriptCtx[];          // 0x803C4298

void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);

void fn_800C82BC(void);

void fn_800C6C88(u8* p);

u8* fn_800C6CA4(u8* p, s32 del);
}

typedef void (*VFnSelf)(u8* self);                    // virtual slot taking only the sub-object

typedef void (*VFnSelfArg)(u8* self, u8* arg);        // virtual slot with one pointer argument

typedef void (*VFnGetVec)(f32* out, u8* self);        // virtual slot writing a vec3

extern "C++" s32 gZoneResourceSize;  // 0x805FB94C

extern "C" {
s32 Experiment_GetGrade(void* ray);                                     // 0x80070458 (ignores its argument)

void Stitching_Tile_Setup(u8* obj, u8* dst, s32 idx);                     // 0x800C8E54

void Stitching_TileGrid_Add(u8* list, u8* obj);                             // 0x800CDC9C (appends obj to the 9-entry list: count at +0, entries from +4)

void Stitching_Objects_Init(u8* a, u8* b);                                  // 0x800C75E8

void Stitching_TileGrid_Layout(u8* a, f32* b);                                 // 0x800CD9F0

extern u8 gWorldState[];     // 0x803E6D00

s32   AnimSetFindClip(void* set, s32 anim);                     // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);        // 0x80069350

s32   Viewport_GetWidth(void);                                        // 0x80156A80

s32   Viewport_GetHeight(void);                                        // 0x80156A88

u8*   MotionRecognizers_GetList(void);                                        // 0x801B3308

void  PtrListAddUnique(u8* p, u8* q);                                // 0x801B3310

void  MultidirectionalSpikeRecognizer_SetAxisDirections(u8* obj, s8* src, s32 n);                     // 0x801F8628

void  fn_801F8F34(u8* p, f32 v);                                // 0x801F8F34

void  fn_801F8FA0(u8* p, f32 v);                                // 0x801F8FA0

void  KPADSetPosParam(s32 a, f32 b, f32 c);                         // 0x8027D270

void   EulerToQuat(Quat* out, const Vec3* euler);                 // 0x80145B00

s32    Entity_AttachToBoneIndex(u8* a, u8* b, s32 c, f32* v, s32 d);           // 0x801B5510

s32    AttachedEffects_FindRecord(u8* p, u32 hash);                              // 0x801EC880

extern f32 lbl_805FE510;                                          // 0.0f

extern f32 lbl_805FE514;                                          // 1.0f

extern f32 lbl_805FE518;                                          // 2/pi

void*       MemAllocCounted(s32 n);                                   // 0x801D40E0

u8*         AudioListeners_Reset(u8* v);                                 // 0x80209814

s32         PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e); // 0x80209E70

extern s32  gSkitterSoundUsers;    // 0x805FB178

extern s32  gEatingSoundUsers;    // 0x805FB17C

extern s32  gSkitterSoundHandle;    // 0x805F8C38

extern s32  gEatingSoundHandle;    // 0x805F8C3C

extern void* gVoiceSfxHandle;   // 0x805FBBAC

void  Stitching_Item_Clear(u8* p);

void  fn_800C831C(u8* p);

void  Stitching_Aim_Update(u8* p, f32 v);

void  Stitching_TileGrid_Update(u8* p, u8* a, u8* b);

BOOL  ZoneIsLoaded(void* world, s32 zone);                                      // 0x8012F408

void  Stitching_Bug_UpdateMove(u8* p, f32 dt);                 // 0x800C60C0

s32   StitchingItem_AsBug(u8* p);                         // 0x800C73B4 (matches src/leaf definition; asm uses it as a pointer)

void  Stitching_Objects_UpdateRecords(u8* p);                         // 0x800C7FB0

void  Stitching_Score_DrainForBug(u8* p, f32 dt);                 // 0x800C8900

u8*   StitchingItem_AsStaple(u8* h);                                    // 0x800C73EC

void  Prop_Update(u8* p, f32 delta);                            // 0x8006AADC

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count);

void  operator_delete(void* p);

u8*   Stitching_Objects_DeletingDtor(u8* p, s32 del);

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190
}

extern "C++" void* gEventMgr;      // 0x805FB6C8

extern "C" {
void EventSendTo(void* mgr, u32 event, void* from, u32 arg, int a, int b);

void fn_800CD010(u8* p);

void ExperimentBase_Reset(u8* p);

u8* TrackPieceGroups_Delete(u8* p, s32 del);

void ExperimentBase_UpdateHints(u8* arg0, f32 dt);            // 0x800704AC

void fn_800CD014(void);                        // 0x800CD014

BOOL  Entity_Detach(void* unused, u8* obj);               // 0x801B50B0

void  Stitching_Item_InitGuide(u8* slot, u8* owner, u8* e);                      // 0x800C6D98

void  Stitching_Item_InitBug(u8* slot, u8* owner, u8* e);                      // 0x800C6CE4

void  fn_800C6E48(u8* slot, u8* owner, u8* e);                      // 0x800C6E48

void  fn_800C5FC8(u8* e);                                           // 0x800C5FC8

void  fn_800712B8(void);                                            // 0x800712B8

u8*   fn_8006FBDC(void);                                            // 0x8006FBDC
}

extern f32   lbl_803473D0[];

extern f32   lbl_803473C0[];

extern "C" {
u8*   Stitching_Objects_FindNearestTile(u8* a, f32* pos);                                 // 0x800C7C98

void  Stitching_Tile_AddItem(u8* p, u8* item);                                 // 0x800C94B0

void  Stitching_Score_ClearStaple(u8* a);                                           // 0x800C8320

u32   Stitching_Objects_ScoreStapleDistance(u8* a, u8* obj, f32* pos);                        // 0x800C8334

u8*   Stitching_Objects_FindNearestItem(u8* a, f32* pos);                                 // 0x800C7A70

s32   Stitching_Objects_ScoreStapleAim(u8* a, u8* obj, f32* p0, f32* p1);                // 0x800C8468

void  Stitching_Score_ApplyMissPenalty(u8* a);                                           // 0x800C8860

f32   Stitching_Score_GetQuality(u8* a);                                           // 0x800C88D0

f32    Stitching_Slot_DistanceSqTo(u8* obj, f32* pos);                                 // 0x800C7408

extern f32 lbl_805FE468;

void  TrackPiece_Deactivate(u8* p);                                        // 0x800C1D44

void  Stitching_Item_ReturnToPool(u8* item, u8* other);                          // 0x800C72C4

void  TrackPiece_GetEntryMatrix(void* out, void* arg);                        // 0x800C1798

void  TrackPiece_Activate(u8* p);                                       // 0x800C1B78

void  Stitching_Item_AssignTile(u8* item, u8* base);                          // 0x800C72B4

u8* StitchingItem_AsGuide(u8* p);                                       // 0x800C73D0 (returns a pointer)

u8*   Stitching_Objects_FindFreeGuide(u8* p);                                       // 0x800C7974

void  Stitching_Tile_ReaimStaple(u8* arg0, u8* arg1, u8* arg2);                // 0x800C98F8

void  Stitching_Tile_BuildPathNodes(u8* arg0, u8* arg1);                          // 0x800CA290

s32   fn_800CD4E8(u8* p);                                       // 0x800CD4E8

s32   fn_800CD744(u8* p);                                       // 0x800CD744

void  SegmentRing_Construct(u8* a3);                                      // 0x8010B4AC

void  SegmentRing_Delete(u8* obj, s32 v);                              // 0x8010B4C0

void  SegmentRing_FillTransformed(u8* arg0, u8* arg1, u8* arg2);                // 0x8010B7C8

s32   Mtx3ToAngles(f32* mat, f32* out);                          // 0x801449A4 (3x3 matrix to euler angles)

extern f32 lbl_805FE4B8;       // 0x805FE4B8 (0.0)

extern f32 lbl_805FE4BC;       // 0x805FE4BC (1.0)

u32   RandomU32(void);                                          // 0x80143460

s32   fn_80332EE0(s32 x);                                       // 0x80332EE0 (abs)

f64   floor(f64 x);                                       // 0x8033ED6C (MSL floor)

void  fn_800C176C(f32* out, u8* obj);                           // 0x800C176C

void   fn_800C6A0C(u8* a3, u8* a4);                              // 0x800C6A0C

u8*   Stitching_Objects_FindFreeBug(u8* p);                                       // 0x800C7928

s32   Stitching_ItemQueue_FindNearest(u8* arg0, f32* arg1, f32* arg2);              // 0x800CBD4C

s32   fn_800CD51C(u8* p);                                       // 0x800CD51C

s32   fn_800CD59C(u8* p);                                       // 0x800CD59C

s32   fn_800CD67C(u8* p);                                       // 0x800CD67C

s32   fn_800CD6E0(u8* p);                                       // 0x800CD6E0

extern f32 lbl_80347320[];     // 0x80347320

extern f32 lbl_80347330[];     // 0x80347330

extern f32 lbl_80347340[];     // 0x80347340

extern f32 lbl_80347350[];     // 0x80347350

extern f32 lbl_805FE4D8;       // 0x805FE4D8 (-1.0)

extern f32 lbl_805FE4E4;       // 0x805FE4E4 (2^-32)

extern f32 lbl_805FE500;       // 0x805FE500 (0.5)

extern f32 lbl_805FE504;       // 0x805FE504 (1e-10)
}

extern "C" void app_PlayMusic(u32, f32);

extern f32 lbl_805FE598;

extern "C" void TrackPieceGroups_Build(u8*, u8*, s32);

extern u8 lbl_803C6ED8[];

extern "C" {
void Stitching_Objects_Clear(u8* p);  // 0x800C7620

void Stitching_Tile_SpawnBugs(u8* arg0);  // 0x800CB2D8

void Stitching_Aim_FindReticle(u8* arg0);  // 0x800CD020
}

// Marks the object's body (+4) as moved: sets the four dirty flags at +0x20.
static inline void MarkMoved(u8* obj) {
    u8* body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x8000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x4000;
    body = *(u8**)(obj + 4);
    *(u32*)(body + 0x20) |= 0x10000000;
}

// Walks the linked list at p+0xB0 (node: +4 entry, +8 next; entry: +4 object) and sets or
// clears bit 0 of each object's flags at +0x20.
static void SetListObjBit0(u8* p, s32 on) {
    u8* node = *(u8**)(p + 0xB0);
    while (node != NULL) {
        u8* entry = *(u8**)(node + 4);
        if (entry != NULL) {
            u8* obj = *(u8**)(entry + 4);
            if (on) {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 1;
            } else {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) & ~1;
            }
        }
        node = *(u8**)(node + 8);
    }
}

extern "C" {
// Returns the entry (0x14 bytes each, state word at +0x10 in {2,3,5}) closest to pos according to
// Stitching_Slot_DistanceSqTo, or NULL when no entry is in an active state.
static u8* NearestActiveEntry(u8* entries, s32 count, f32* pos) {
    u8* best = NULL;
    f32 bestDist = 0.0f;
    u8* e = entries;
    for (s32 i = 0; i < count; i++, e += 0x14) {
        s32 st = *(s32*)(e + 0x10);
        if (st == 2 || st == 3 || st == 5) {
            f32 p[3];
            p[0] = pos[0];
            p[1] = pos[1];
            p[2] = pos[2];
            if (best == NULL) {
                best = e;
                bestDist = Stitching_Slot_DistanceSqTo(e, p);
            } else {
                f32 d = Stitching_Slot_DistanceSqTo(e, p);
                if (d < bestDist) {
                    best = e;
                    bestDist = d;
                }
            }
        }
    }
    return best;
}
}

// Squared distance from point c to point p, summed in the original order (z + (x + y)).
static inline f32 DistSq(const f32* c, const f32* p) {
    f32 dx = p[0] - c[0];
    f32 dy = p[1] - c[1];
    f32 dz = p[2] - c[2];
    return dz * dz + (dx * dx + dy * dy);
}

// Swaps two 12-byte Vec3 records.
static inline void SwapVec3(u8* a, u8* b) {
    f32 x = *(f32*)(a + 0);
    f32 y = *(f32*)(a + 4);
    f32 z = *(f32*)(a + 8);
    *(f32*)(a + 0) = *(f32*)(b + 0);
    *(f32*)(a + 4) = *(f32*)(b + 4);
    *(f32*)(a + 8) = *(f32*)(b + 8);
    *(f32*)(b + 0) = x;
    *(f32*)(b + 4) = y;
    *(f32*)(b + 8) = z;
}

extern "C" {
// Pops the head of the ring queue (tail +0x46C, head +0x470, capacity +0x474, table +0x478, last slot +0x47C).
// Returns the popped item, or NULL when the queue is empty or the head is invalid.
static u8* RingPop(u8* p) {
    s32 tail = *(s32*)(p + 0x46c);
    s32 head = *(s32*)(p + 0x470);
    s32 cap = *(s32*)(p + 0x474);
    void** slot = NULL;
    u8* item;
    if (tail < 0 || head < 0) {
        return NULL;
    }
    if (head >= 0 && head < cap) {
        s32 eff = (head < tail) ? head + cap : head;
        if (tail <= eff) {
            slot = (void**)*(void***)(p + 0x478) + head;
        }
    }
    *(void***)(p + 0x47c) = slot;
    if (slot == NULL) {
        return NULL;
    }
    item = (u8*)*slot;
    *slot = NULL;
    if (head == tail) {
        *(s32*)(p + 0x470) = -1;
        *(s32*)(p + 0x46c) = -1;
    } else {
        s32 next = head - 1;
        if (next < 0) {
            next = cap - 1;
        }
        *(s32*)(p + 0x470) = next;
    }
    return item;
}
}

extern "C" {
// 0x800C694C
// Copies the 3-float vector arg1 into the transform block of the object at +4 (the y component
// comes from +0xCC), sets four flag bits in its +0x20 word, clears +0x268 and sends event 0xBF755822.
void Stitching_Bug_Spawn(u8* arg0, u8* arg1) {
    f32 y = *(f32*)(arg0 + 0xCC);
    u8* obj = *(u8**)(arg0 + 0x4);
    *(f32*)(obj + 0x0) = *(f32*)(arg1 + 0x0);
    *(f32*)(obj + 0x4) = y;
    *(f32*)(obj + 0x8) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg1 + 0x4) = y;
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 0x8000;
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 0x10000000;
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 0x4000;
    *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 0x10000000;
    *(s32*)(arg0 + 0x268) = 0;
    EventSend(gEventMgr, arg0, NULL, 0xBF755822u, 0, 0, 0, 0);
}
}

// 0x800C6A58
void Stitching_Bug_PositionToHide(void* a3) {}

// 0x800C6A5C
void Stitching_Bug_StartBugMoving(void* a3) {
    if (a3 == 0) return;
    *(s32*)((u8*)a3 + 0x268) = 2;
}

extern "C" {
// 0x800C6A70
void Stitching_Bug_StartSkitterSound(void* a0, u32 a1) {
    (void)a0;
    s32 n = gSkitterSoundUsers + 1;
    gSkitterSoundUsers = n;
    if (n <= 0) return;
    if (gSkitterSoundHandle != -1) return;
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    gSkitterSoundHandle = PlaySound(a1, 0, 0, 0, 0, 0);
}

// 0x800C6B3C
void Stitching_Bug_StartEatingSound(void* a0, u32 a1) {
    (void)a0;
    s32 n = gEatingSoundUsers + 1;
    gEatingSoundUsers = n;
    if (n <= 0) return;
    if (gEatingSoundHandle != -1) return;
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    gEatingSoundHandle = PlaySound(a1, 0, 0, 0, 0, 0);
}

// 0x800C749C
// Runs the sub-system init, then sets up the three 0x64-entry arrays with their ctor/dtor and clears four counters.
void Stitching_Objects_Construct(u8* arg0) {
    fn_800C82BC();
    __construct_array(arg0 + 0x14, (void (*)(void))fn_800C6C88, (void (*)(void*, s32))((void (*)(void))fn_800C6CA4), 0x14, 0x64);
    __construct_array(arg0 + 0x7E4, (void (*)(void))fn_800C6C88, (void (*)(void*, s32))((void (*)(void))fn_800C6CA4), 0x14, 0x64);
    __construct_array(arg0 + 0xFB4, (void (*)(void))fn_800C6C88, (void (*)(void*, s32))((void (*)(void))fn_800C6CA4), 0x14, 0x64);
    *(s32*)(arg0 + 0x1784) = 0;
    *(s32*)(arg0 + 0x1788) = 0;
    *(s32*)(arg0 + 0x178C) = 0;
    *(s32*)(arg0 + 0x2F04) = 0;
}

// 0x800C7540
// Deleting destructor: tears down the three 100-entry arrays, then the base, frees if del > 0.
u8 * Stitching_Objects_Delete(u8 * p, s32 del) {
    if (p != NULL) {
        Stitching_Objects_Clear(p);
        __destroy_arr(p + 0xFB4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x7E4, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        __destroy_arr(p + 0x14, (void (*)(void*, s32))fn_800C6CA4, 0x14U, 0x64U);
        Stitching_Objects_DeletingDtor(p, -1);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x800C7620
// Runs Stitching_Item_Clear over each of the three entry arrays (0x14-byte entries at +0x14, +0x7E4, +0xFB4,
// counts at +0x1784, +0x1788, +0x178C), zeroing each count, then resets +0x2F04 and calls fn_800C831C.
void Stitching_Objects_Clear(u8* p) {
    s32 i;
    for (i = 0; i < *(s32*)(p + 0x1784); i++) {
        Stitching_Item_Clear(p + 0x14 + i * 0x14);
    }
    *(s32*)(p + 0x1784) = 0;
    for (i = 0; i < *(s32*)(p + 0x1788); i++) {
        Stitching_Item_Clear(p + 0x7E4 + i * 0x14);
    }
    *(s32*)(p + 0x1788) = 0;
    for (i = 0; i < *(s32*)(p + 0x178C); i++) {
        Stitching_Item_Clear(p + 0xFB4 + i * 0x14);
    }
    *(s32*)(p + 0x178C) = 0;
    *(s32*)(p + 0x2F04) = 0;
    fn_800C831C(p);
}

// 0x800C76F4
// Registers the zone's pickup objects with arg0 by their type hash (*(*(e+0x9C)+8)): three
// kinds go into the 0x14-byte-entry tables at +0x7E4 (count at +0x1788), +0x14 (+0x1784) and
// +0xFB4 (+0x178C); the last kind also latches its position (+0x268..) and scales it by 1.0.
void Stitching_Objects_Register(u8* arg0) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    for (s32 i = 0; i < *(s32*)(*(u8**)gWorldState + 4); i++) {
        for (s32 j = 0; j < *(s32*)(zone + 0x98); j++) {
            u8* e = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            u8* info = *(u8**)(e + 0x9C);
            s32 hash = info != NULL ? *(s32*)(info + 8) : 0;
            switch (hash) {
                case 0x7679BB8A:
                    Stitching_Item_InitGuide(arg0 + *(s32*)(arg0 + 0x1788) * 0x14 + 0x7E4, arg0, e);
                    *(s32*)(arg0 + 0x1788) = *(s32*)(arg0 + 0x1788) + 1;
                    break;
                case 0x7D4CAD3F:
                    *(u32*)(e + 0xF0) = 0xD9D1E8B2u;
                    fn_800C5FC8(e);
                    Stitching_Item_InitBug(arg0 + *(s32*)(arg0 + 0x1784) * 0x14 + 0x14, arg0, e);
                    *(s32*)(arg0 + 0x1784) = *(s32*)(arg0 + 0x1784) + 1;
                    break;
                case (s32)0xA2D827D5:
                    fn_800C6E48(arg0 + *(s32*)(arg0 + 0x178C) * 0x14 + 0xFB4, arg0, e);
                    *(s32*)(arg0 + 0x178C) = *(s32*)(arg0 + 0x178C) + 1;
                    *(u32*)(e + 0x15C) |= 0x400000;
                    if (*(u8*)(e + 0x264) == 0) {
                        *(f32*)(e + 0x268) = *(f32*)(e + 0x8);
                        *(f32*)(e + 0x26C) = *(f32*)(e + 0xC);
                        *(f32*)(e + 0x270) = *(f32*)(e + 0x10);
                        *(u8*)(e + 0x264) = 1;
                    }
                    *(f32*)(e + 0x8) = *(f32*)(e + 0x268) * 1.0f;
                    *(f32*)(e + 0xC) = *(f32*)(e + 0x26C) * 1.0f;
                    *(f32*)(e + 0x10) = *(f32*)(e + 0x270) * 1.0f;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x8000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x10000000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x4000;
                    *(u32*)(*(u8**)(e + 4) + 0x20) |= 0x10000000;
                    break;
            }
        }
    }
}

// 0x800C79C0
// Finds the first entry (stride 0x14) whose state at +0xFC4 is outside 2..5, sets its sub-object's four floats to lbl_805FE468, and returns it.
u8* Stitching_Objects_FindFreeStaple(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0x178C);
    for (s32 i = 0; i < count; i++) {
        if ((u32)(*(s32*)(arg0 + i * 0x14 + 0xFC4) - 2) > 3U) {
            u8* slot = arg0 + i * 0x14 + 0xFB4;
            u8* obj = StitchingItem_AsStaple(slot);
            u8* t = *(u8**)(obj + 0x90);
            *(f32*)(t + 0x38) = lbl_805FE468;
            *(f32*)(t + 0x3C) = lbl_805FE468;
            *(f32*)(t + 0x40) = lbl_805FE468;
            *(f32*)(t + 0x44) = lbl_805FE468;
            return slot;
        }
    }
    return NULL;
}

// 0x800C7B84
// Nearest active entry of the first table (0x14, count at +0x1784) to pos.
u8* Stitching_Objects_NearestBug(u8* self, f32* pos) {
    return NearestActiveEntry(self + 0x14, *(s32*)(self + 0x1784), pos);
}

// 0x800C7EEC
// Walks the 0x14-byte records (count at +0x1784); for records of kind 2, 3 or 5 it runs the
// per-record update, and a record whose +0x268 equals 3 triggers Stitching_Score_DrainForBug.
void Stitching_Objects_UpdateBugs(u8* arg0, f32 farg0) {
    Stitching_Objects_UpdateRecords(arg0);
    u8* rec = arg0;
    u8* slot = arg0 + 0x14;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x1784); i++) {
        s32 kind = *(s32*)(rec + 0x24);
        if (kind == 2 || kind == 3 || kind == 5) {
            u8* ent = (u8*)(uintptr_t)StitchingItem_AsBug(slot);
            Stitching_Bug_UpdateMove(ent, farg0);
            if (*(s32*)(ent + 0x268) == 3) {
                Stitching_Score_DrainForBug(arg0, farg0);
            }
        }
        rec += 0x14;
        slot += 0x14;
    }
}

// 0x800C8118
// Prepares the path/ray state for object arg1, then steps it until Stitching_Objects_ScoreStapleDistance stops returning 1,
// flagging *arg2 if any step hit; returns Stitching_Score_GetQuality's result, or -1 if arg1 has no object.
f32 Stitching_Objects_ScoreStaple(u8* arg0, u8* arg1, u8* arg2) {
    f32 pos[3];
    f32 box[4];
    u8* obj = StitchingItem_AsStaple(arg1);
    if (obj == NULL) return -1.0f;
    u8* d = *(u8**)(obj + 4);
    pos[0] = *(f32*)(d + 0x0);
    pos[1] = *(f32*)(d + 0x4);
    pos[2] = *(f32*)(d + 0x8);
    d = *(u8**)(obj + 4);
    box[0] = *(f32*)(d + 0xc);
    box[1] = *(f32*)(d + 0x10);
    box[2] = *(f32*)(d + 0x14);
    box[3] = *(f32*)(d + 0x18);
    u8* head = Stitching_Objects_FindNearestTile(arg0, pos);
    Stitching_Tile_AddItem(head, arg1);
    Stitching_Score_ClearStaple(arg0);
    u32 r = 1;
    while (r == 1) {
        u8* t = Stitching_Objects_NearestBug(arg0, pos);
        f32 p2[3];
        p2[0] = pos[0];
        p2[1] = pos[1];
        p2[2] = pos[2];
        r = Stitching_Objects_ScoreStapleDistance(arg0, t, p2);
        if (r == 1) *(u8*)arg2 = 1;
    }
    u8* t2 = Stitching_Objects_FindNearestItem(arg0, pos);
    f32 b8[4] = { box[0], box[1], box[2], box[3] };
    f32 p18[3] = { pos[0], pos[1], pos[2] };
    if (Stitching_Objects_ScoreStapleAim(arg0, t2, p18, b8) == 0 && *(u8*)arg2 == 0) {
        Stitching_Score_ApplyMissPenalty(arg0);
    }
    return Stitching_Score_GetQuality(arg0);
}
}

// 0x800C8A5C
extern "C" f32 Stitching_Score_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

extern "C" {
// 0x800C8A74
// Recomputes the fill fraction p[1] (+0x4) from the two contributions p[2] (+0x8) and p[3] (+0xC),
// each scaled by a per-difficulty table (clamped to 0..1; -1 when both are 0), triggers
// fn_800712B8 when either has reached its limit, then accumulates p[3] + p[0] + p[2] into
// p[0] clamped to 0..100.
void Stitching_Score_Recompute(f32* p) {
    if (p[2] == 0.0f && p[3] == 0.0f) {
        p[1] = -1.0f;
    } else if (p[3] == 0.0f) {
        p[1] = p[2] / lbl_803473D0[Experiment_GetGrade(NULL)];
    } else if (p[2] == 0.0f) {
        f32 t = (0.5f * p[3]) / lbl_803473C0[Experiment_GetGrade(NULL)];
        p[1] = t;
        p[1] = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    } else {
        f32 t0 = (0.5f * p[2]) / lbl_803473D0[Experiment_GetGrade(NULL)];
        f32 t = t0 + ((0.5f * p[3]) / lbl_803473C0[Experiment_GetGrade(NULL)]);
        p[1] = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    }
    if (p[2] >= 0.75f * lbl_803473D0[Experiment_GetGrade(NULL)] || p[3] >= lbl_803473C0[Experiment_GetGrade(NULL)]) {
        fn_800712B8();
    }
    f32 sum = p[3] + (p[0] + p[2]);
    p[0] = sum < 0.0f ? 0.0f : (sum > 100.0f ? 100.0f : sum);
}

// 0x800C8EB4
// Clears the 50 words from +0x39C to +0x460.
void Stitching_Tile_Reset(u8* p) {
    for (s32 off = 0x39C; off <= 0x460; off += 4) {
        *(s32*)(p + off) = 0;
    }
}

// 0x800C8F84
// Per-frame update of the object list: for each entry (count at +0x394) finds its resource, builds
// the entry's orientation from the matrix in the table at +0x98 (stride 0xC8), writes position/quat
// and flags into the resource's transform, runs Stitching_Tile_ReaimStaple, copies the position to +0x2E0 and
// registers the resource in the first free slot of the 0x32-entry table at +0x39C. Then Stitching_Tile_BuildPathNodes / Stitching_Tile_SpawnBugs.
void Stitching_Tile_Activate(u8* arg0, u8* arg1) {
    alignas(16) u8 ctx[0xB10];
    u8 q30[0x30];
    f32 quat[4];
    f32 euler[3];
    f32 pos[3];
    u8* p28 = arg0;
    u8* p27 = arg0;

    TrackPiece_Activate(arg0);
    if (fn_800CD4E8(arg0) != 0) return;
    if (fn_800CD744(arg0) != 0) return;

    SegmentRing_Construct(ctx);
    u8* r25 = *(u8**)(arg0 + 0x2A0);
    TrackPiece_GetEntryMatrix(q30, arg1);
    SegmentRing_FillTransformed(ctx, r25, q30);

    for (s32 i = 0; i < *(s32*)(arg0 + 0x394); i++) {
        u8* res = Stitching_Objects_FindFreeGuide(*(u8**)(arg0 + 0x5AC));
        if (res != NULL) {
            u8* tr = (u8*)StitchingItem_AsGuide(res);
            if (tr != NULL) {
                s32 off = *(s32*)(p28 + 0x2A4) * 0xC8;
                u8* rec = *(u8**)(arg0 + 0x98) + off;
                f32 px = *(f32*)(rec + 0x5C);
                f32 pz = *(f32*)(rec + 0x64);
                euler[2] = lbl_805FE4B8;
                euler[1] = lbl_805FE4B8;
                euler[0] = lbl_805FE4B8;
                quat[2] = lbl_805FE4B8;
                quat[1] = lbl_805FE4B8;
                quat[0] = lbl_805FE4B8;
                quat[3] = lbl_805FE4BC;
                pos[0] = px;
                pos[2] = pz;
                pos[1] = *(f32*)(tr + 0xCC);
                Mtx3ToAngles((f32*)(*(u8**)(arg0 + 0x98) + off + 0x38), euler);
                EulerToQuat((Quat*)quat, (const Vec3*)euler);
                u8* t = *(u8**)(tr + 0x4);
                *(f32*)(t + 0x0) = pos[0];
                *(f32*)(t + 0x4) = pos[1];
                *(f32*)(t + 0x8) = pos[2];
                // the asm reloads *(tr + 4) before every flag update; the flags are or-ed in this order
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x8000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x10000000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x4000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x10000000u;
                t = *(u8**)(tr + 0x4);
                *(f32*)(t + 0xC) = quat[0];
                *(f32*)(t + 0x10) = quat[1];
                *(f32*)(t + 0x14) = quat[2];
                *(f32*)(t + 0x18) = quat[3];
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x8000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x10000000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x4000u;
                t = *(u8**)(tr + 0x4);
                *(u32*)(t + 0x20) |= 0x10000000u;

                Stitching_Tile_ReaimStaple(arg0, tr, ctx);
                t = *(u8**)(tr + 0x4);
                *(f32*)(p27 + 0x2E0) = *(f32*)(t + 0x0);
                *(f32*)(p27 + 0x2E4) = *(f32*)(t + 0x4);
                *(f32*)(p27 + 0x2E8) = *(f32*)(t + 0x8);
                // (the asm re-tests res != NULL here; always true on this path)
                for (s32 j = 0; j < 0x32; j++) {
                    if (*(s32*)(arg0 + 0x39C + j * 4) == 0) {
                        *(u8**)(arg0 + 0x39C + j * 4) = res;
                        Stitching_Item_AssignTile(res, arg0);
                        break;
                    }
                }
            }
        }
        p28 += 4;
        p27 += 0xC;
    }
    Stitching_Tile_BuildPathNodes(arg0, ctx);
    Stitching_Tile_SpawnBugs(arg0);
    SegmentRing_Delete(ctx, -1);
}

// 0x800C924C
// Clears the 50-slot table at +0x39C (calling Stitching_Item_ReturnToPool on each item still in it), then
// pops and frees every item left in the ring queue. arg1 is forwarded unchanged (leftover r4).
void Stitching_Tile_Deactivate(u8* arg0, u8* arg1) {
    void** slots = (void**)(arg0 + 0x39c);
    s32 i;
    u8* item;

    TrackPiece_Deactivate(arg0);
    for (i = 0; i < 50; ++i) {
        if (slots[i] != NULL) {
            Stitching_Item_ReturnToPool((u8*)slots[i], arg1);
            slots[i] = NULL;
        }
    }
    item = RingPop(arg0);
    while (item != NULL) {
        operator_delete(item);
        item = RingPop(arg0);
    }
}

// 0x800CABD0
// Sorts the array of Vec3s (12 bytes each) by squared distance from the point at center:
// median-of-three quicksort with an explicit range stack down to partitions of five or fewer,
// then a minimum-first insertion sort.
void Stitching_Tile_SortPointsByDistance(u8* center, u8* arr, u32 count) {
    const f32* c = (const f32*)center;
    u8* stack[2 + 2 * 32];
    u8** sp = stack + 2;
    u8* lo = arr;
    u8* hi = arr + count * 0xC - 0xC;
    u8* r30;
    u8* r29;
    u8* mid;
    u32 i;

    for (i = 0; i < 2 + 2 * 32; i++) stack[i] = NULL;

    if (count > 4) {
        while (stack < sp) {
            mid = lo + (((hi - lo) / 12) / 2) * 12;
            if (DistSq(c, (f32*)mid) < DistSq(c, (f32*)lo)) SwapVec3(lo, mid);
            if (DistSq(c, (f32*)hi) < DistSq(c, (f32*)mid)) {
                SwapVec3(mid, hi);
                if (DistSq(c, (f32*)mid) < DistSq(c, (f32*)lo)) SwapVec3(lo, mid);
            }
            r30 = lo + 0xC;
            r29 = hi - 0xC;
            for (;;) {
                while (DistSq(c, (f32*)r30) < DistSq(c, (f32*)mid)) r30 += 0xC;
                while (DistSq(c, (f32*)mid) < DistSq(c, (f32*)r29)) r29 -= 0xC;
                if (r30 < r29) {
                    SwapVec3(r30, r29);
                    if (mid == r30) {
                        mid = r29;
                    } else if (mid == r29) {
                        mid = r30;
                    }
                    r30 += 0xC;
                    r29 -= 0xC;
                } else if (r30 == r29) {
                    r30 += 0xC;
                    r29 -= 0xC;
                    break;
                }
                if (!(r30 <= r29)) break;
            }
            s32 left = (s32)((r29 - lo) / 12);
            if (left <= 4) {
                if ((s32)((hi - r30) / 12) <= 4) {
                    lo = sp[-1];
                    hi = sp[-2];
                    sp -= 2;
                } else {
                    lo = r30;
                }
            } else {
                s32 right = (s32)((hi - r30) / 12);
                if (right <= 4) {
                    hi = r29;
                } else if (left > right) {
                    sp[1] = lo;
                    lo = r30;
                    sp[0] = r29;
                    sp += 2;
                } else {
                    sp[1] = r30;
                    sp[0] = hi;
                    hi = r29;
                    sp += 2;
                }
            }
        }
    }

    // Insertion sort: put the minimum of the first five at the front, then insert each element.
    u8* last = arr + count * 0xC - 0xC;
    u8* scanEnd = arr + 0x30;
    u8* minP = arr;
    if (scanEnd > last) scanEnd = last;
    u8* scan = arr + 0xC;
    if (!(scan > scanEnd)) {
        u32 n = (u32)((scanEnd + 0xC) - scan) / 12u;
        do {
            if (DistSq(c, (f32*)scan) < DistSq(c, (f32*)minP)) minP = scan;
            scan += 0xC;
        } while (--n != 0);
    }
    if (minP != arr) SwapVec3(minP, arr);

    u8* cur = arr + 0xC;
    cur += 0xC;
    while (cur <= last) {
        u8* q = cur - 0xC;
        while (DistSq(c, (f32*)cur) < DistSq(c, (f32*)q)) q -= 0xC;
        u8* insertAt = q + 0xC;
        if (insertAt != cur) {
            u8* r = cur + 0xC;
            for (;;) {
                r -= 0xC;
                if (!(r >= cur)) break;
                f32 t0 = *(f32*)(r + 0);
                f32 t1 = *(f32*)(r + 4);
                f32 t2 = *(f32*)(r + 8);
                u8* from = r;
                u8* to = r;
                for (;;) {
                    from -= 0xC;
                    if (!(from >= insertAt)) break;
                    *(f32*)(to + 0) = *(f32*)(from + 0);
                    *(f32*)(to + 4) = *(f32*)(from + 4);
                    *(f32*)(to + 8) = *(f32*)(from + 8);
                    to = from;
                }
                *(f32*)(to + 0) = t0;
                *(f32*)(to + 4) = t1;
                *(f32*)(to + 8) = t2;
            }
        }
        cur += 0xC;
    }
}

// 0x800CB2D8
// Scatters a random number of effect objects around the object at +4 (e.g. a spray of pieces):
// builds a path of control points from the positions at +0x2E0 (Stitching_Tile_SortPointsByDistance smooths it), samples
// it into up to 50 points (stack array), then offsets each point sideways (axis chosen by the
// rounded Y euler angle, 0 or 1) by a random amount in the radius band, spawns/positions the
// resource at each one (Stitching_Bug_Spawn / Stitching_ItemQueue_FindNearest / fn_800C6A0C) and registers it in the 0x32-slot
// table at +0x39C.
void Stitching_Tile_SpawnBugs(u8* arg0) {
    u8 q[0x30];
    f32 euler[3];
    f32 endv[3];       // fn_800C176C output (the path's last point)
    f32 start[3];      // position of the object at +4
    f32 pts[0xB8 / 4];     // path control points, 3 floats each
    f32 outp[3 * 50];      // sampled points
    f32 lim[3];            // clamped reference point (sp98)
    f32 cand[3];           // candidate position (sp8c)
    f32 zero3[3];
    f32 tmp[3];
    f32 cx[3];

    TrackPiece_GetEntryMatrix(q, arg0);
    Mtx3ToAngles((f32*)q, euler);
    s32 axis = (s32)euler[1];
    s32 n = 0;

    f32 hi = (f32)*(s32*)(arg0 + 0x394) * lbl_80347320[Experiment_GetGrade(0)];
    f32 lo = (f32)*(s32*)(arg0 + 0x394) * lbl_80347330[Experiment_GetGrade(0)];
    if (hi < lo) {
        f32 t = lo;
        lo = hi;
        hi = t;
    }
    if (lo > lbl_805FE4B8) {
        n = (s32)(hi + (lo - hi) * (lbl_805FE4E4 * (f32)RandomU32()));
    }
    if (n == 0) return;

    u8* tgt = *(u8**)(arg0 + 0x4);
    start[0] = *(f32*)(tgt + 0x0);
    start[1] = *(f32*)(tgt + 0x4);
    start[2] = *(f32*)(tgt + 0x8);
    fn_800C176C(endv, arg0);
    start[1] = lbl_805FE4B8;
    endv[1] = lbl_805FE4B8;
    pts[0] = start[0];
    pts[1] = lbl_805FE4B8;
    pts[2] = start[2];
    for (s32 i = 0; i < *(s32*)(arg0 + 0x394); i++) {
        pts[3 + i * 3 + 0] = *(f32*)(arg0 + 0x2E0 + i * 0xC);
        pts[3 + i * 3 + 1] = *(f32*)(arg0 + 0x2E4 + i * 0xC);
        pts[3 + i * 3 + 2] = *(f32*)(arg0 + 0x2E8 + i * 0xC);
    }
    {
        s32 last = (*(s32*)(arg0 + 0x394) + 1) * 3;
        pts[last + 0] = endv[0];
        pts[last + 1] = endv[1];
        pts[last + 2] = endv[2];
    }
    cx[0] = start[0];
    cx[1] = start[1];
    cx[2] = start[2];
    Stitching_Tile_SortPointsByDistance((u8*)cx, (u8*)pts, (u32)(*(s32*)(arg0 + 0x394) + 2));

    // sample the path at n evenly spaced parameters
    for (s32 i = 0; i < n; i++) {
        f32 t = lbl_805FE500 + (f32)i * ((f32)(*(s32*)(arg0 + 0x394) + 1) / (f32)n);
        s32 j = (s32)t;
        f32* a = pts + j * 3;
        f32* b = pts + (j + 1) * 3;
        s32 fl = (s32)(f32)floor((f64)t);
        f32 frac = t - (f32)fl;
        outp[i * 3 + 0] = a[0] + (b[0] - a[0]) * frac;
        outp[i * 3 + 1] = a[1] + (b[1] - a[1]) * frac;
        outp[i * 3 + 2] = a[2] + (b[2] - a[2]) * frac;
    }

    lim[0] = start[0];
    lim[1] = start[1];
    lim[2] = start[2];
    if (fn_800CD59C(arg0) != 0) {
        s32 ab = fn_80332EE0(axis);
        if (ab == 0) {
            f32 x = start[0] > endv[0] ? start[0] : endv[0];
            f32 y = start[1] > endv[1] ? start[1] : endv[1];
            f32 z = start[2] > endv[2] ? start[2] : endv[2];
            lim[0] = x;
            lim[1] = y;
            lim[2] = z;
            // (the asm passes stale f1/f2 here; the callee ignores them)
            if (fn_800CD6E0(arg0) != 0) {
                lim[2] = start[2] < endv[2] ? start[2] : endv[2];
            }
        } else if (ab == 1) {
            f32 x = start[0] < endv[0] ? start[0] : endv[0];
            f32 y = start[1] < endv[1] ? start[1] : endv[1];
            f32 z = start[2] < endv[2] ? start[2] : endv[2];
            lim[0] = x;
            lim[1] = y;
            lim[2] = z;
            if (fn_800CD67C(arg0) != 0) {
                lim[2] = start[2] > endv[2] ? start[2] : endv[2];
            }
        }
    }

    f32 r0 = lbl_80347340[Experiment_GetGrade(0)];
    f32 r1 = lbl_80347350[Experiment_GetGrade(0)];
    f32 zero = lbl_805FE4B8;
    for (s32 k = 0; k < n; k++) {
        f32* p = outp + k * 3;
        cand[2] = zero;
        cand[1] = zero;
        cand[0] = zero;
        f32 sign = (RandomU32() & 1) ? lbl_805FE4BC : lbl_805FE4D8;
        s32 ab = fn_80332EE0(axis);
        if (ab == 0) {
            if (fn_800CD51C(arg0) != 0) {
                r0 = sign * r0 + p[2];
                cand[0] = p[0];
                r1 = sign * r1 + p[2];
                cand[2] = r0 + (r1 - r0) * (lbl_805FE4E4 * (f32)RandomU32());
            } else {
                f32 dx = p[0] - lim[0];
                f32 dy = p[1] - lim[1];
                f32 dz = p[2] - lim[2];
                f32 len2 = dz * dz + (dx * dx + dy * dy);
                f32 len = zero;
                if (len2 > zero) len = sqrtf(len2);
                r0 = r0 + len;
                r1 = r1 + len;
                if (len == zero) len = lbl_805FE504;
                f32 nx = fabsf(dx / len);
                f32 nz = fabsf(dz / len);
                f32 u = r0 * nx;
                f32 w = u + (r1 * nx - u) * (lbl_805FE4E4 * (f32)RandomU32());
                f32 u2 = r0 * nz;
                f32 w2 = u2 + (r1 * nz - u2) * (lbl_805FE4E4 * (f32)RandomU32());
                if (fn_800CD6E0(arg0) != 0) {
                    cand[0] = lim[0] - w;
                    cand[2] = w2 + lim[2];
                } else if (fn_800CD67C(arg0) != 0) {
                    cand[0] = lim[0] - w;
                    cand[2] = lim[2] - w2;
                }
            }
        } else if (ab == 1) {
            if (fn_800CD51C(arg0) != 0) {
                r0 = sign * r0 + p[0];
                r1 = sign * r1 + p[0];
                cand[2] = p[2];
                cand[0] = r0 + (r1 - r0) * (lbl_805FE4E4 * (f32)RandomU32());
            } else {
                f32 dx = p[0] - lim[0];
                f32 dy = p[1] - lim[1];
                f32 dz = p[2] - lim[2];
                f32 len2 = dz * dz + (dx * dx + dy * dy);
                f32 len = zero;
                if (len2 > zero) len = sqrtf(len2);
                r0 = r0 + len;
                r1 = r1 + len;
                if (len == zero) len = lbl_805FE504;
                f32 nx = fabsf(dx / len);
                f32 nz = fabsf(dz / len);
                f32 u = r0 * nx;
                f32 w = u + (r1 * nx - u) * (lbl_805FE4E4 * (f32)RandomU32());
                f32 u2 = r0 * nz;
                f32 w2 = u2 + (r1 * nz - u2) * (lbl_805FE4E4 * (f32)RandomU32());
                if (fn_800CD6E0(arg0) != 0) {
                    cand[0] = w + lim[0];
                    cand[2] = w2 + lim[2];
                } else if (fn_800CD67C(arg0) != 0) {
                    cand[0] = w + lim[0];
                    cand[2] = lim[2] - w2;
                }
            }
        }

        u8* res = Stitching_Objects_FindFreeBug(*(u8**)(arg0 + 0x5AC));
        if (res != NULL) {
            u8* obj = (u8*)(uintptr_t)StitchingItem_AsBug(res);
            if (obj != NULL) {
                tmp[0] = cand[0];
                tmp[1] = cand[1];
                tmp[2] = cand[2];
                zero3[2] = zero;
                zero3[1] = zero;
                zero3[0] = zero;
                Stitching_Bug_Spawn(obj, (u8*)tmp);
                if (Stitching_ItemQueue_FindNearest(arg0, cand, zero3) != 0) {
                    f32 v[3];
                    v[0] = zero3[0];
                    v[1] = zero3[1];
                    v[2] = zero3[2];
                    fn_800C6A0C(obj, (u8*)v);
                }
                for (s32 j = 0; j < 0x32; j++) {
                    if (*(s32*)(arg0 + 0x39C + j * 4) == 0) {
                        *(u8**)(arg0 + 0x39C + j * 4) = res;
                        Stitching_Item_AssignTile(res, arg0);
                        break;
                    }
                }
            }
        }
    }
}

// 0x800CC29C
// Clears the counters at +0x264..+0x26C, sets -1 at +0x270 and +0x274, then walks the list
// at +0xB0 and sets the flag bit 0x1 on each item's object (as ArmWrestleMechArm_Reset does).
void Stitching_Reticle_Reset(u8* arg0) {
    *(s32*)(arg0 + 0x264) = 0;
    u8* node = *(u8**)(arg0 + 0xB0);
    *(s32*)(arg0 + 0x268) = 0;
    *(s32*)(arg0 + 0x26C) = 0;
    *(s32*)(arg0 + 0x270) = -1;
    *(s32*)(arg0 + 0x274) = -1;
    while (node != NULL) {
        u8* item = *(u8**)(node + 0x4);
        u8* next = *(u8**)(node + 0x8);
        if (item != NULL) {
            Entity_Detach(arg0, item);
            u8* sub = *(u8**)(item + 0x4);
            *(u32*)(sub + 0x20) |= 0x1u;
        }
        node = next;
    }
}

// 0x800CC32C
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void Stitching_Reticle_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800CC3E8
// If a target id is set (+0x268): measures it with Stitching_Objects_ScoreStaple(id +0x264, target, &flag), stores
// the distance (+0x278) and a "far/blocked" byte (+0x27C = 0 only when dist >= 0.75 and flag 0),
// then looks the target object up, reparents it (Entity_Detach), raises its flag bit 0, copies
// its +0xCC float into its y position and clears the target id.
void Stitching_Reticle_FireStapleImpl(u8* arg0) {
    fn_8006FBDC();
    if (*(s32*)(arg0 + 0x268) != 0) {
        u8 flag = 0;
        f64 d = Stitching_Objects_ScoreStaple((u8*)(intptr_t)*(s32*)(arg0 + 0x264), (u8*)(intptr_t)*(s32*)(arg0 + 0x268), &flag);
        f32 df = (f32)d;
        *(f32*)(arg0 + 0x278) = (f32)d;
        if (df >= 0.75f && flag == 0) {
            *(u8*)(arg0 + 0x27C) = 0;
        } else {
            *(u8*)(arg0 + 0x27C) = 1;
        }
        u8* obj = StitchingItem_AsStaple((u8*)(intptr_t)*(s32*)(arg0 + 0x268));
        if (obj != NULL) {
            Entity_Detach(arg0, obj);
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x1;
            u8* p = *(u8**)(obj + 4);
            f32 y = *(f32*)(obj + 0xCC);
            f32 x = *(f32*)(p + 0x0);
            f32 z = *(f32*)(p + 0x8);
            *(f32*)(p + 0x0) = x;
            *(f32*)(p + 0x4) = y;
            *(f32*)(p + 0x8) = z;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(obj + 4) + 0x20) |= 0x10000000;
        }
        *(s32*)(arg0 + 0x268) = 0;
    }
}
}

// 0x800CC51C
void Stitching_Reticle_FireStaple(void* a3) {
    if (a3 == 0) return;
    Stitching_Reticle_FireStapleImpl((u8*)a3);
}

extern "C" {
// 0x800CC52C
// Stitching reticle: once the shot is ready, looks up the weapon slot's transformed origin and
// tries to fire; on success clears bit 0 of the flags in the object returned by StitchingItem_AsStaple.
void Stitching_Reticle_ReadyToFire(void* a0) {
    u8* r = (u8*)a0;
    if (r != NULL && *(s32*)(r + 0x268) == 0 && *(s32*)(r + 0x26C) != 0) {
        u8* v = Stitching_Objects_FindFreeStaple((u8*)*(u8**)(r + 0x264));
        *(u8**)(r + 0x268) = v;
        if (v != 0) {
            u8* obj = StitchingItem_AsStaple(v);
            if (obj != NULL) {
                const f32 k = lbl_805FE510;
                u8* m = *(u8**)(r + 0x98) + *(s32*)(r + 0x270) * 0xC8;
                // transform of the (k, k, k) point by the 3x4 matrix at m + 8
                f32 pos[3];
                pos[0] = *(f32*)(m + 0x2C) + (*(f32*)(m + 0x20) * k + (*(f32*)(m + 0x8) * k + *(f32*)(m + 0x14) * k));
                pos[1] = *(f32*)(m + 0x30) + (*(f32*)(m + 0x24) * k + (*(f32*)(m + 0xC) * k + *(f32*)(m + 0x18) * k));
                pos[2] = *(f32*)(m + 0x34) + (*(f32*)(m + 0x28) * k + (*(f32*)(m + 0x10) * k + *(f32*)(m + 0x1C) * k));
                if (Entity_AttachToBoneIndex(r, obj, *(s32*)(m + 0x4), pos, 1) != 0) {
                    *(s32*)(*(u8**)(obj + 0x4) + 0x20) &= ~1;
                }
            }
        }
    }
}
}

// 0x800CC6F8
s32 Stitching_Reticle_LastStaplePatchedFlesh(void* a3) {
    if (a3 == 0) return 0;
    if (*((u8*)a3 + 0x27C) == 0) return 0;
    return 1;
}

extern "C" {
// 0x800CC854
// Sets up the object at its saved start position (captured on first call at +0x268..), plays the
// 0x73CDBFAC clip if the prop has an anim set, configures the sub-object at +0x334 and records the
// half-screen centre at +0x7B8/+0x7BC. Returns the raw result of Viewport_GetWidth.
s32 Stitching_Aim_Init(u8* obj, u8* arg1) {
    *(u8**)(obj + 0x7C4) = arg1;
    if (*(u8*)(obj + 0x264) == 0) {
        *(f32*)(obj + 0x268) = *(f32*)(obj + 0x8);
        *(f32*)(obj + 0x26C) = *(f32*)(obj + 0xC);
        *(f32*)(obj + 0x270) = *(f32*)(obj + 0x10);
        *(u8*)(obj + 0x264) = 1;
    }
    f32 x = *(f32*)(obj + 0x268) * 1.0f;
    f32 y = *(f32*)(obj + 0x26C) * 1.0f;
    f32 z = *(f32*)(obj + 0x270) * 1.0f;
    *(f32*)(obj + 0x8) = x;
    *(f32*)(obj + 0xC) = y;
    *(f32*)(obj + 0x10) = z;
    MarkMoved(obj);
    Stitching_Aim_FindReticle(obj);
    u8* set = *(u8**)(obj + 0x9C);
    if (set != NULL) {
        u8* anims = *(u8**)(set + 0x48);
        if (anims != NULL) {
            PropPlayAnim(obj, AnimSetFindClip(anims, 0x73CDBFAC), 0, 1);
            u8* r = (*(u8*(**)(u8*))(*(u8**)obj + 0x10))(obj);
            *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 1;
        }
    }
    fn_801F8F34(obj + 0x334, 0.3f);
    fn_801F8FA0(obj + 0x334, 0.4f);
    s8 mask[3];
    mask[0] = 0;
    mask[1] = -1;
    mask[2] = 0;
    MultidirectionalSpikeRecognizer_SetAxisDirections(obj + 0x334, mask, 1);
    *(s32*)(obj + 0x3CC) = 1;
    PtrListAddUnique(MotionRecognizers_GetList(), obj + 0x278);
    PtrListAddUnique(MotionRecognizers_GetList(), obj + 0x334);
    KPADSetPosParam(0, 0.0f, 1.0f);
    s32 w = Viewport_GetHeight();
    f32 cx = (f32)(w / 2);
    s32 h = Viewport_GetWidth();
    f32 cy = (f32)(h / 2);
    *(f32*)(obj + 0x7BC) = cx;
    *(f32*)(obj + 0x7C0) = 0.0f;
    *(s32*)(obj + 0x7C8) = 0;
    *(f32*)(obj + 0x7B8) = cy;
    *(f32*)(obj + 0x7D0) = 0.0f;
    return h;
}
}

// 0x800CD018
extern "C" void Stitching_Aim_SetAngle(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x7D0) = f1;
}

extern "C" {
// 0x800CD020
// Finds the zone object with id 0xF8772B70 (stapling_reticleA), makes it the active one at
// arg0+0x274, tags it, rebuilds its transform, looks up its two node hashes and links it back.
void Stitching_Aim_FindReticle(u8* arg0) {
    f32 zero = lbl_805FE510;
    f32 one = lbl_805FE514;
    f32 k = lbl_805FE518;
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + (gZoneResourceSize * 2 - gZoneResourceSize);
    s32 i = 0;
    while (i < *(s32*)(*(u8**)gWorldState + 0x4)) {
        s32 j = 0;
        s32 off = 0;
        while (j < *(s32*)(zone + 0x98)) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + off);
            u8* info = *(u8**)(obj + 0x9C);
            s32 id = info != NULL ? *(s32*)(info + 0x8) : 0;
            if (id == (s32)0xF8772B70u) {  // "stapling_reticleA"
                *(u8**)(arg0 + 0x274) = obj;
                *(u32*)(obj + 0xF0) = 0xD9D1E8B2u;
                *(u32*)(obj + 0xF4) = 0x757B006Fu;
                u8* o = *(u8**)(arg0 + 0x274);
                *(u32*)(o + 0x15C) |= 0x400000;
                u8* o2 = *(u8**)(arg0 + 0x274);
                u8* xf = *(u8**)(o2 + 0x4);
                *(f32*)(xf + 0x0) = *(f32*)(o2 + 0xC8);
                *(f32*)(xf + 0x4) = *(f32*)(o2 + 0xCC);
                *(f32*)(xf + 0x8) = *(f32*)(o2 + 0xD0);
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(o2 + 0x4) + 0x20) |= 0x10000000;
                f32 q[4];
                f32 e[3];
                q[0] = zero;
                q[1] = zero;
                q[2] = zero;
                q[3] = one;
                u8* o3 = *(u8**)(arg0 + 0x274);
                e[0] = *(f32*)(o3 + 0xD4) * k;
                e[1] = *(f32*)(o3 + 0xD8) * k;
                e[2] = *(f32*)(o3 + 0xDC) * k;
                EulerToQuat((Quat*)q, (const Vec3*)e);
                u8* o4 = *(u8**)(arg0 + 0x274);
                u8* xf2 = *(u8**)(o4 + 0x4);
                *(f32*)(xf2 + 0xC) = q[0];
                *(f32*)(xf2 + 0x10) = q[1];
                *(f32*)(xf2 + 0x14) = q[2];
                *(f32*)(xf2 + 0x18) = q[3];
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x8000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x10000000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x4000;
                *(u32*)(*(u8**)(o4 + 0x4) + 0x20) |= 0x10000000;
            }
            j++;
            off += 4;
        }
        i++;
    }
    u8* obj = *(u8**)(arg0 + 0x274);
    *(u32*)(obj + 0x264) = *(u32*)(arg0 + 0x7C4);
    *(s32*)(obj + 0x270) = -1;
    *(s32*)(obj + 0x274) = -1;
    *(u32*)(obj + 0x270) = (u32)AttachedEffects_FindRecord(obj + 0x94, 0x5B6F7FB7u);
    *(u32*)(obj + 0x274) = (u32)AttachedEffects_FindRecord(obj + 0x94, 0x985CF4A4u);
    if (*(u8*)(obj + 0x27D) == 0) {
        *(f32*)(obj + 0x280) = *(f32*)(obj + 0x8);
        *(f32*)(obj + 0x284) = *(f32*)(obj + 0xC);
        *(f32*)(obj + 0x288) = *(f32*)(obj + 0x10);
        *(u8*)(obj + 0x27D) = 1;
    }
    f32 s = lbl_805FE514;
    f32 sx = *(f32*)(obj + 0x280) * s;
    f32 sy = *(f32*)(obj + 0x284) * s;
    f32 sz = *(f32*)(obj + 0x288) * s;
    *(f32*)(obj + 0x8) = sx;
    *(f32*)(obj + 0xC) = sy;
    *(f32*)(obj + 0x10) = sz;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(obj + 0x4) + 0x20) |= 0x10000000;
    u8* active = *(u8**)(arg0 + 0x274);
    if (arg0 != NULL) {
        *(u8**)(active + 0x26C) = arg0;
        f32 z = lbl_805FE510;
        u8* node = *(u8**)(active + 0x98) + *(s32*)(active + 0x274) * 0xC8;
        f32 v[3];
        v[0] = *(f32*)(node + 0x2C) + (*(f32*)(node + 0x20) * z + (*(f32*)(node + 0x8) * z + *(f32*)(node + 0x14) * z));
        v[1] = *(f32*)(node + 0x30) + (*(f32*)(node + 0x24) * z + (*(f32*)(node + 0xC) * z + *(f32*)(node + 0x18) * z));
        v[2] = *(f32*)(node + 0x34) + (*(f32*)(node + 0x28) * z + (*(f32*)(node + 0x10) * z + *(f32*)(node + 0x1C) * z));
        if (Entity_AttachToBoneIndex(active, arg0, *(s32*)(node + 0x4), v, 1) != 0) {
            *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= 0xFFFFFFFEu;
        }
    }
}
}

// 0x800CD490
extern "C" void Stitching_TileGroups_Build(u8* a3, s32 a4) {
    *(s32*)(a3 + 0x14) = a4;
    *(s32*)(a3 + 0x18) = 0;
    *(s32*)(a3 + 0x1C) = 1;
    TrackPieceGroups_Build(a3, lbl_803C6ED8, 5);
}

extern "C" {
// 0x800CE38C
// Deleting destructor: TrackPieceGroups_Delete on arg0, frees arg0 when arg1 > 0.
u8* Stitching_TileGroups_Delete(u8* arg0, s32 arg1) {
    if (arg0 != 0) {
        TrackPieceGroups_Delete(arg0, 0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}
}

// 0x800CF22C
extern "C" void Stitching_StartMusic(void) {
    app_PlayMusic(0x95F4DBAB, lbl_805FE598);
}

extern "C" {
// 0x800CF23C
// Runs ExperimentBase_Reset on arg0, sends event 0x757B006F to the event manager, then fn_800CD010 on arg0 +0xA4.
void Stitching_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    EventSendTo(gEventMgr, 0x757B006Fu, 0, 0xCA90298Eu, 0, 0);
    fn_800CD010(*(u8**)(arg0 + 0xA4));
}

// 0x800CF294
// Calls ExperimentBase_UpdateHints with dt, then fn_800CD014. The +0xA4 word is loaded into r3 in the
// asm, but fn_800CD014 is a bare blr and ignores its argument, so it is not passed.
void Stitching_UpdateHints(u8* arg0, f32 farg0) {
    ExperimentBase_UpdateHints(arg0, farg0);
    fn_800CD014();
}
}

// 0x800CF714
extern "C" f32 Stitching_GetMeter(u8* a3) {
    return Stitching_Score_GetMeter(a3 + 0xF4);
}

extern "C" {
// 0x800CF71C
// Scans the loaded zones for the first resource entry whose type word is 0x12; returns it or NULL.
void* Stitching_FindCamera(void) {
    u8* result = NULL;
    s32 i = 0;

    while (i <= *(s32*)(*(u8**)gWorldState + 0x4) && result == NULL) {
        if (ZoneIsLoaded(gWorldState, i) != 0) {
            u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + i * gZoneResourceSize;
            s32 j = 0;
            s32 k = 0;
            while (j < (s32)*(u8*)(zone + 0xAC) && result == NULL) {
                u8* e = *(u8**)(*(u8**)(zone + 0xA8) + k);
                if (*(s32*)(e + 0x8) == 0x12) result = e;
                j += 1;
                k += 4;
            }
        }
        i += 1;
    }
    return result;
}

// 0x800CF7E8
// Sets up the prop's sub-objects: seeds the rng-driven value at +0x2FFC, then for each zone
// object of the known script hashes registers it with Stitching_Tile_Setup (kind 0..0x16) or stores it at
// +0xA4 / +0xA8, and finally aims the camera object at +0x30F4 and refreshes dependent values.
void Stitching_SetupZone(u8* p) {
    f32 vec[3];
    Stitching_TileGroups_Build(p + 0x2FFC, Experiment_GetGrade(p));
    u8* world = *(u8**)gWorldState;
    u8* zone = *(u8**)(world + 0x1A4) + gZoneResourceSize;
    for (s32 n = 0; n < *(s32*)(*(u8**)gWorldState + 4); n++) {
        for (s32 j = 0; j < *(s32*)(zone + 0x98); j++) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + j * 4);
            if (*(u8**)(obj + 0x9C) == NULL) continue;
            u8* o = *(u8**)(obj + 0x9C);
            u32 tag = (o != NULL) ? *(u32*)(o + 8) : 0;
            switch (tag) {
            case 0x59B9FFDBu: Stitching_Tile_Setup(obj, p + 0xF4, 0); break;
            case 0xBB2F4E0Bu: Stitching_Tile_Setup(obj, p + 0xF4, 1); break;
            case 0x90021DC8u: Stitching_Tile_Setup(obj, p + 0xF4, 2); break;
            case 0x89192C89u: Stitching_Tile_Setup(obj, p + 0xF4, 3); break;
            case 0xC658BA4Eu: Stitching_Tile_Setup(obj, p + 0xF4, 4); break;
            case 0xDF438B0Fu: Stitching_Tile_Setup(obj, p + 0xF4, 5); break;
            case 0xED75E98Du: Stitching_Tile_Setup(obj, p + 0xF4, 7); break;
            case 0x73F6C403u: Stitching_Tile_Setup(obj, p + 0xF4, 9); break;
            case 0xA3F6157Du: Stitching_Tile_Setup(obj, p + 0xF4, 0xA); break;
            case 0x91C077FFu: Stitching_Tile_Setup(obj, p + 0xF4, 0xC); break;
            case 0x88DB46BEu: Stitching_Tile_Setup(obj, p + 0xF4, 0xD); break;
            case 0xDE81E138u: Stitching_Tile_Setup(obj, p + 0xF4, 0xF); break;
            case 0xF5ACB2FBu: Stitching_Tile_Setup(obj, p + 0xF4, 0x10); break;
            case 0xECB783BAu: Stitching_Tile_Setup(obj, p + 0xF4, 0x11); break;
            case 0x6B2F9F75u: Stitching_Tile_Setup(obj, p + 0xF4, 0x12); break;
            case 0x7234AE34u: Stitching_Tile_Setup(obj, p + 0xF4, 0x13); break;
            case 0xA1B0AB24u: Stitching_Tile_Setup(obj, p + 0xF4, 0x14); break;
            case 0xB8AB9A65u: Stitching_Tile_Setup(obj, p + 0xF4, 0x15); break;
            case 0x9386C9A6u: Stitching_Tile_Setup(obj, p + 0xF4, 0x16); break;
            case 0x3A8BE3CBu: Stitching_Tile_Setup(obj, p + 0xF4, 0); break;
            case 0x9B50E644u:
                *(u8**)(p + 0xA4) = obj;
                *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
                break;
            case 0x7E1D3A03u:
                *(u32*)(obj + 0x15C) = *(u32*)(obj + 0x15C) | 0x400000u;
                Stitching_TileGrid_Add(p + 0xA8, obj);
                break;
            default:
                break;
            }
        }
    }
    (*(VFnSelfArg*)(*(u8**)(p + 0x30F4) + 0xC))(p + 0x3020, p + 0x2FFC);
    Stitching_Objects_Init(p + 0xF4, p + 0x3020);
    ClipRingPoint(vec, p + 0x3020);
    Stitching_TileGrid_Layout(p + 0xA8, vec);
    Stitching_Aim_Init(*(u8**)(p + 0xA4), p + 0xF4);
}

// 0x800CFCFC
// Updates the sub-objects at +0xA4, +0xF4 and +0xA8 from the float arguments; reads two
// result words through the function table at +0x30F4 for the +0x3020 object.
void Stitching_UpdateObjects(u8* p, f32 a, f32 b) {
    f32 sp14[3];   // both are Vec3 outputs (0xC bytes each in the asm)
    f32 sp8[3];

    Stitching_Aim_SetAngle(*(u8**)(p + 0xA4), b);
    (*(void (**)(u8*, f32))(*(u8**)(p + 0x30F4) + 0x14))(p + 0x3020, a);
    ClipRingPoint(sp14, p + 0x3020);
    (*(void (**)(u8*, u8*))(*(u8**)(p + 0x30F4) + 0x28))((u8*)sp8, p + 0x3020);
    Stitching_TileGrid_Update(p + 0xA8, (u8*)sp14, (u8*)sp8);
    Stitching_Objects_UpdateBugs(p + 0xF4, a);
    Stitching_Aim_Update(*(u8**)(p + 0xA4), a);
}

// 0x800D01D8
// Writes the position (+0x58) and the Y axis of the orientation (+0x64) to the out vectors, and
// stores the transformed result into the global at gScriptCtx+4 (flag at +0xFC, vector at +0xF0).
s32 Stitching_Camera_Update(u8* arg0, f32* arg1, f32* arg2) {
    Vec3 axis;
    f32 sp8[3];

    arg1[0] = *(f32*)(arg0 + 0x58);
    arg1[1] = *(f32*)(arg0 + 0x5C);
    arg1[2] = *(f32*)(arg0 + 0x60);
    axis = QuatGetAxisY((const Quat*)(arg0 + 0x64));
    arg2[0] = axis.x;
    arg2[1] = axis.y;
    arg2[2] = axis.z;
    u8* g = *(u8**)(gScriptCtx + 4);
    *(u8*)(g + 0xFC) = 1;
    Quat_GetMatrixAxis(sp8, arg0 + 0x64);
    g = *(u8**)(gScriptCtx + 4);
    *(f32*)(g + 0xF0) = sp8[0];
    *(f32*)(g + 0xF4) = sp8[1];
    *(f32*)(g + 0xF8) = sp8[2];
    return 1;
}
}

extern "C" {
void   CameraSetFov(void* camera, f32 fov);            // 0x801D8ACC

u8*    ExperimentBase_Construct(u8* self, s32 type);                // 0x8006FA74 (base ctor, returns self)

void World_ClearEntryFlag0(void);                             // 0x8006FC04

void   fn_80075264(u8* p, s32 v);                      // 0x80075264

extern "C++" u8* PathTrackRing_Construct(u8* p);                             // 0x800C42B8

void   Stitching_Item_OnStapled(u8* entry);                         // 0x800C719C

void   Stitching_Objects_Construct(u8* p);                             // 0x800C749C

u8*    Stitching_TileGroups_Construct(u8* p);                             // 0x800CD43C

void   Stitching_SetupZone(u8* p);                             // 0x800CF7E8

f64    fn_8033E8EC(f64 x);                             // 0x8033E8EC

f64    tan(f64 x);                             // 0x8033F17C

f64    fn_8033F1F4(f64 x);                             // 0x8033F1F4

extern s32 lbl_803472A0[];           // 0x803472A0

extern f32 lbl_803472B0[];           // 0x803472B0

extern f32 lbl_803472C0[];           // 0x803472C0

extern f32 lbl_803472D0[];           // 0x803472D0

extern f32 lbl_803472E0[];           // 0x803472E0

extern f32 lbl_80347380[];           // 0x80347380

extern f32 lbl_80347390[];           // 0x80347390

extern f32 lbl_803473B0[];           // 0x803473B0

extern u8 gStitchingVtable[];            // 0x8035F7B8 (vtable)

extern u8 gCamera[];            // 0x8047C640 (camera)

u8*  GameEntity_Delete(u8* p, s32 del);                  // 0x80062CE0 (base dtor)

extern f32 lbl_805FE540;    // 0x805FE540, float reset value

void  Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)

u8* ScreenspacePositionDetector_Construct(u8* arg0, s32 arg1);                        // 0x801F61AC

void  DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                        // 0x801F94B0
}

extern u8  gStitchingStaplerVtable[];          // 0x8035F378 (vtable)

extern u8  gStitchingBackgroundVtable[];          // 0x8035F678 (vtable)

extern "C" {
u8*   PathTrackPiece_Construct(u8* p, s32 a, void* params, s32 b);               // 0x800C407C (base ctor)

void* memset(void* p, int c, size_t n);
}

extern u8    gEntityStitchingTileVtable[];        // 0x8035F258 (vtable)

extern f32          lbl_803473A0[];

extern "C" {
u8* TrackPieceGroups_PickFree(u8** obj, s32 kind);                         // 0x800C253C

void Stitching_Score_ApplyLostGuidePenalty(u8* p);                                     // 0x800C8984

void Stitching_Score_ApplyEscapedBugPenalty(u8* p);                                     // 0x800C89F0

void Stitching_TileGrid_WrapToPosX(u8* obj);     // 0x800CDEA0

void Stitching_TileGrid_WrapToNegX(u8* obj);     // 0x800CDFE0

void Stitching_TileGrid_WrapToPosZ(u8* obj);     // 0x800CE124

void Stitching_TileGrid_WrapToNegZ(u8* obj);     // 0x800CE258

u8*   Experiment_ApplyLevelCamera(void);                                            // 0x80073454 (camera block; frustum planes at +0xC0)

void  ScreenNormToPixels(void* camData, const f32* pos3, f32* outX, f32* outY);  // 0x80073A7C (world pos -> screen pixels)

extern f32 lbl_805FE448;  // 0x805FE448 (-1.0)

extern f32 lbl_805FE44C;  // 0x805FE44C (0.2)

extern f32 lbl_805FE450;  // 0x805FE450 (1.2)

extern f32 lbl_803472F0[];          // 0x803472F0

extern f32 lbl_80347300[];          // 0x80347300

extern f32 lbl_80347310[];          // 0x80347310

extern f32 lbl_805FE558;            // 0x805FE558 (0.0f)

extern f32 lbl_805FE574;            // 0x805FE574 (2^-32 scale for RandomU32)

extern f32 lbl_805FE578;            // 0x805FE578

extern f32 lbl_805FE57C;            // 0x805FE57C (-1.0f)

extern f32 lbl_805FE580;            // 0x805FE580 (500.0f)

extern f32 lbl_805FE5AC;            // 0x805FE5AC (200.0f)
}

extern "C" void PathTrackPiece_Init(u8*);

extern "C" {
u8* Stitching_PathRing_GetPoint(u8* arg0, s32 arg1);  // 0x8010C608

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static f32 SqrtOrZero(f32 v) {
    return (v <= 0.0f) ? 0.0f : sqrtf(v);
}

// Clamps v to [lo, hi].
static f32 ClampF(f32 v, f32 lo, f32 hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
}

extern "C" {
// 0x800C6F18
// Visibility state machine for an entity. State 2: if its position is inside all six frustum
// planes, go to state 3. States 3/4: project the position to the screen and, when it falls
// outside the screen rectangle (with a 20% margin), go to state 5.
void Stitching_Item_UpdateVisibility(u8* arg0) {
    u8* target = *(u8**)(arg0 + 0x4);
    if (target == NULL) return;
    u8* other = *(u8**)(arg0 + 0x8);
    if (other != NULL && *(u8*)(other + 0x26D) == 0) return;

    s32 state = *(s32*)(arg0 + 0x10);
    if (state == 2) {
        const f32* pos = *(f32**)(target + 0x4);
        f32 p[3];
        p[0] = pos[0];
        p[1] = pos[1];
        p[2] = pos[2];
        const f32* plane = (const f32*)(Experiment_ApplyLevelCamera() + 0xC0);
        for (s32 i = 6; i != 0; i--, plane += 4) {
            f32 dist = p[2] * plane[2] + (p[0] * plane[0] + p[1] * plane[1]);
            if (dist > plane[3]) return;
        }
        *(s32*)(arg0 + 0x10) = 3;
        return;
    }
    if ((u32)(state - 3) <= 1u) {
        f32 sx = lbl_805FE448;
        f32 sy = lbl_805FE448;
        const f32* pos = *(f32**)(*(u8**)(arg0 + 0x4) + 0x4);
        f32 p[3];
        p[0] = pos[0];
        p[1] = pos[1];
        p[2] = pos[2];
        ScreenNormToPixels(NULL, p, &sx, &sy);
        if ((f32)(s32)sx < -(lbl_805FE44C * (f32)Viewport_GetWidth()) ||
            (f32)(s32)sy < -(lbl_805FE44C * (f32)Viewport_GetHeight()) ||
            (f32)(s32)sx > lbl_805FE450 * (f32)Viewport_GetWidth() ||
            (f32)(s32)sy > lbl_805FE450 * (f32)Viewport_GetHeight()) {
            *(s32*)(arg0 + 0x10) = 5;
        }
    }
}

// 0x800C7A70
// Nearest active entry of the second table (0x7E4, count at +0x1788) to pos.
u8* Stitching_Objects_FindNearestItem(u8* self, f32* pos) {
    return NearestActiveEntry(self + 0x7E4, *(s32*)(self + 0x1788), pos);
}

// 0x800C7FB0
// Walks three record tables (0x14-byte stride); for types 2..5 it refreshes the item and,
// for type 5, forwards the item to the callbacks Stitching_Score_ApplyEscapedBugPenalty / Stitching_Score_ApplyLostGuidePenalty.
void Stitching_Objects_UpdateRecords(u8* p) {
    s32 i;
    for (i = 0; i < *(s32*)(p + 0x1784); i++) {
        u8* rec = p + 0x14 * i;
        u8* item = p + 0x14 + 0x14 * i;
        s32 type = *(s32*)(rec + 0x24);
        if ((u32)(type - 2) <= 3U) {
            s32 flagged = (type == 2 || type == 3 || type == 5) ? 1 : 0;
            Stitching_Item_UpdateVisibility(item); // returns nothing; r4 is leftover below
            if (*(s32*)(rec + 0x24) == 5) {
                Stitching_Item_ReturnToPool(item, 0 /* leftover r4 */);
                if (flagged) {
                    Stitching_Score_ApplyEscapedBugPenalty(p);
                }
            }
        }
    }
    for (i = 0; i < *(s32*)(p + 0x1788); i++) {
        u8* rec = p + 0x14 * i;
        u8* item = p + 0x7E4 + 0x14 * i;
        s32 type = *(s32*)(rec + 0x7F4);
        if ((u32)(type - 2) <= 3U) {
            Stitching_Item_UpdateVisibility(item); // returns nothing; r4 is leftover below
            if (*(s32*)(rec + 0x7F4) == 5) {
                Stitching_Item_ReturnToPool(item, 0 /* leftover r4 */);
                Stitching_Score_ApplyLostGuidePenalty(p);
            }
        }
    }
    for (i = 0; i < *(s32*)(p + 0x178C); i++) {
        u8* rec = p + 0x14 * i;
        u8* item = p + 0xFB4 + 0x14 * i;
        s32 type = *(s32*)(rec + 0xFC4);
        if ((u32)(type - 2) <= 3U) {
            Stitching_Item_UpdateVisibility(item); // returns nothing; r4 is leftover below
            if (*(s32*)(rec + 0xFC4) == 5) {
                Stitching_Item_ReturnToPool(item, 0 /* leftover r4 */);
            }
        }
    }
}

// 0x800C8334
// If the squared distance from entry `target` to `pos` is within the limit table value
// (lbl_803473A0[Experiment_GetGrade()]), adds the matching bonus from lbl_803473C0 (scaled by
// lbl_803473B0 when the distance is almost zero) to the float at +0xC, calls Stitching_Item_OnStapled on
// the entry and returns 1; otherwise 0.
u32 Stitching_Objects_ScoreStapleDistance(u8* self, u8* target, f32* pos) {
    if (target == NULL) return 0;
    f32 p[3];
    p[0] = pos[0];
    p[1] = pos[1];
    p[2] = pos[2];
    f32 dist = Stitching_Slot_DistanceSqTo(target, p);
    if (dist <= lbl_803473A0[Experiment_GetGrade(NULL)]) {
        if (dist > -0.0001f && dist < 0.0001f) {
            f32 scale = lbl_803473B0[Experiment_GetGrade(NULL)];
            *(f32*)(self + 0xC) = *(f32*)(self + 0xC) + lbl_803473C0[Experiment_GetGrade(NULL)] * scale;
        } else {
            *(f32*)(self + 0xC) = *(f32*)(self + 0xC) + lbl_803473C0[Experiment_GetGrade(NULL)];
        }
        Stitching_Item_OnStapled(target);
        return 1;
    }
    return 0;
}

// 0x800C8468
// Scores a target 'arg1' against a query position (arg2) and facing quaternion (arg3): distance
// falloff and angle falloff are combined (average) and added to the float at +8 of arg0 scaled by
// difficulty tables. Returns 0 if the target is missing or either falloff is <= 0.
s32 Stitching_Objects_ScoreStapleAim(u8* arg0, u8* arg1, f32* arg2, f32* arg3) {
    f32 pos[3];
    f32 q[4];
    f32 va[3];
    f32 vb[3];
    f32 distScore, angScore, angle, cosv, denom, dot;
    u8* obj;
    u8* qsrc;
    if (arg1 == NULL) return 0;
    obj = (u8*)StitchingItem_AsGuide(arg1);
    if (obj == NULL) return 0;
    pos[0] = arg2[0];
    pos[1] = arg2[1];
    pos[2] = arg2[2];
    distScore = 1.0f - Stitching_Slot_DistanceSqTo(arg1, pos) / ClampF(lbl_80347390[Experiment_GetGrade(NULL)], 0.0f, 100.0f);
    if (distScore <= 0.0f) return 0;
    qsrc = *(u8**)(obj + 0x4);
    q[0] = *(f32*)(qsrc + 0xC);
    q[1] = *(f32*)(qsrc + 0x10);
    q[2] = *(f32*)(qsrc + 0x14);
    q[3] = *(f32*)(qsrc + 0x18);
    Quat_GetMatrixAxis(vb, (u8*)q);
    Quat_GetMatrixAxis(va, (u8*)arg3);
    denom = SqrtOrZero(va[2] * va[2] + (va[0] * va[0] + va[1] * va[1])) *
            SqrtOrZero(vb[2] * vb[2] + (vb[0] * vb[0] + vb[1] * vb[1]));
    angle = 0.0f;
    if (!(denom <= 0.0f)) {
        dot = va[2] * vb[2] + (va[0] * vb[0] + va[1] * vb[1]);
        cosv = ClampF(dot / denom, -1.0f, 1.0f);
        cosv = ClampF(cosv, -1.0f, 1.0f);
        angle = 0.63661975f * (f32)fn_8033F1F4((f64)cosv);
    }
    angle = (f32)fabs(angle);
    if (angle > 1.0f) angle = 2.0f - angle;
    angScore = 1.0f - angle / ClampF(0.011111111f * lbl_80347380[Experiment_GetGrade(NULL)], 0.0f, 1.0f);
    if (angScore <= 0.0f) return 0;
    Stitching_Item_OnStapled(arg1);
    angScore = (angScore + distScore) * 0.5f;
    if (angScore - 1.0f > -0.0001f && angScore - 1.0f < 0.0001f) {
        f32 a = lbl_803473B0[Experiment_GetGrade(NULL)];
        *(f32*)(arg0 + 0x8) = *(f32*)(arg0 + 0x8) + lbl_803473D0[Experiment_GetGrade(NULL)] * a;
    } else {
        *(f32*)(arg0 + 0x8) = *(f32*)(arg0 + 0x8) + angScore * lbl_803473D0[Experiment_GetGrade(NULL)];
    }
    return 1;
}

// 0x800C8C8C
// Constructor: base ctor, then sets the vtable (gEntityStitchingTileVtable), clears two fields and sets up the
// 0x4B-slot ring container at +0x468 (head/tail -1, capacity 0x4B, slots at +0x480) plus 50
// zeroed words at +0x39C.
void* Stitching_Tile_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    PathTrackPiece_Construct(arg0, arg1, arg2, arg3);
    *(s32*)(arg0 + 0x394) = 0;
    *(void**)arg0 = gEntityStitchingTileVtable;
    *(s32*)(arg0 + 0x398) = 0;
    u8* slot = arg0 + 0x480;
    for (s32 i = 0; i < 0x4B; i++, slot += 4) {
        memset(slot, 0, 4);
    }
    *(u8**)(arg0 + 0x478) = arg0 + 0x480;
    *(s32*)(arg0 + 0x474) = 0x4B;
    *(s32*)(arg0 + 0x470) = -1;
    *(s32*)(arg0 + 0x46C) = -1;
    *(s32*)(arg0 + 0x468) = 0;
    for (s32 off = 0x39C; off <= 0x460; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
    return arg0;
}
}

// 0x800C8E50
extern "C" void Stitching_Tile_Init(u8* a3) {
    PathTrackPiece_Init(a3);
}

extern "C" {
// 0x800C965C
// Walks the ring-buffer path of arg2 (start +0xB00, end +0xB04, capacity +0xB08) and returns the
// first segment start point whose flattened length is longer than the distance from arg1 to it;
// if none matches, the last point visited (NULL for fewer than two points). Y of the path is ignored.
u8* Stitching_PathRing_FindSegmentStart(u8* arg0, f32* arg1, u8* arg2) {
    s32 start = *(s32*)(arg2 + 0xB00);
    s32 end = *(s32*)(arg2 + 0xB04);
    s32 count;
    s32 i;
    u8* result;
    f32 zero;
    f32 yd2;

    if (start < 0 || end < 0) {
        count = 0;
    } else {
        s32 e = *(s32*)(arg2 + 0xB04);
        if (e < start) {
            e += *(s32*)(arg2 + 0xB08);
        }
        count = (e - start) + 1;
    }
    result = NULL;
    zero = lbl_805FE4B8;
    yd2 = (zero - zero) * (zero - zero);
    for (i = 0; i < count - 1; i++) {
        u8* p0 = Stitching_PathRing_GetPoint(arg2, i);
        f32 x0, z0, dx, dz, d2, segLen, ex, ey, ez, e2, dist;
        result = Stitching_PathRing_GetPoint(arg2, i + 1);
        x0 = *(f32*)(p0 + 0x0);
        z0 = *(f32*)(p0 + 0x8);
        dx = *(f32*)(result + 0x0) - x0;
        dz = *(f32*)(result + 0x8) - z0;
        d2 = dz * dz + (dx * dx + yd2);
        if (d2 <= zero) {
            segLen = zero;
        } else {
            segLen = sqrtf(d2);
        }
        ex = arg1[0] - x0;
        ey = arg1[1] - zero;
        ez = arg1[2] - z0;
        e2 = ez * ez + (ex * ex + ey * ey);
        if (e2 <= zero) {
            dist = zero;
        } else {
            dist = sqrtf(e2);
        }
        if (dist < segLen) {
            return p0;
        }
    }
    return result;
}

// 0x800C9CF0
// Sorts an array of pointers by the f32 key at +0x0 of what they point to (quicksort with an
// explicit stack, median-of-three pivot; ranges of 5 or fewer are left for the insertion pass).
void Stitching_SortPointsByKey0(u8** arg0, u32 arg1) {
    u8** stk[34];
    s32 sp = 0;
    u8** lo;
    u8** hi;
    u8** last = arg0 + arg1 - 1;
    if (arg1 > 4) {
        lo = arg0;
        hi = last;
        for (;;) {
            u8** mid = lo + (s32)((hi - lo) / 2);
            u8* a = *lo;
            u8* b = *mid;
            if (*(f32*)b < *(f32*)a) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (*(f32*)a < *(f32*)b) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (*(f32*)b < *(f32*)a) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* piv = *mid;
                u8* x = *i;
                while (*(f32*)x < *(f32*)piv) {
                    i++;
                    piv = *mid;
                    x = *i;
                }
                u8* y = *j;
                while (*(f32*)piv < *(f32*)y) {
                    j--;
                    y = *j;
                }
                if (i < j) {
                    *i = y;
                    *j = x;
                    if (mid == i) mid = j;
                    else if (mid == j) mid = i;
                    i++;
                    j--;
                    if (!(i <= j)) break;
                } else {
                    if (i == j) {
                        i++;
                        j--;
                    }
                    break;
                }
            }
            s32 nl = (s32)(j - lo);
            s32 nr = (s32)(hi - i);
            if (nl <= 4) {
                if (nr <= 4) {
                    if (sp == 0) break;
                    lo = stk[sp - 1];
                    hi = stk[sp - 2];
                    sp -= 2;
                } else {
                    lo = i;
                }
            } else if (nr <= 4) {
                hi = j;
            } else if (nl > nr) {
                stk[sp + 1] = lo;
                lo = i;
                stk[sp] = j;
                sp += 2;
            } else {
                stk[sp + 1] = i;
                stk[sp] = hi;
                hi = j;
                sp += 2;
            }
        }
    }
    // Pull the smallest of the first five to the front, then insertion sort the rest.
    u8** lim = arg0 + 4;
    if (lim > last) lim = last;
    u8** minp = arg0;
    for (u8** p = arg0 + 1; p <= lim; p++) {
        if (*(f32*)*p < *(f32*)*minp) minp = p;
    }
    if (minp != arg0) {
        u8* t = *minp;
        *minp = *arg0;
        *arg0 = t;
    }
    for (u8** cur = arg0 + 2; cur <= last; cur++) {
        u8* v = *cur;
        u8** pos = cur - 1;
        while (*(f32*)v < *(f32*)*pos) pos--;
        pos++;
        if (pos != cur) {
            for (u8** q = cur; q > pos; q--) *q = *(q - 1);
            *pos = v;
        }
    }
}

// 0x800C9FC0
// Same sort as Stitching_SortPointsByKey0 but keyed on the f32 at +0x8 of each pointed-to record.
void Stitching_SortPointsByKey8(u8** arg0, u32 arg1) {
    u8** stk[34];
    s32 sp = 0;
    u8** lo;
    u8** hi;
    u8** last = arg0 + arg1 - 1;
    if (arg1 > 4) {
        lo = arg0;
        hi = last;
        for (;;) {
            u8** mid = lo + (s32)((hi - lo) / 2);
            u8* a = *lo;
            u8* b = *mid;
            if (*(f32*)(b + 8) < *(f32*)(a + 8)) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (*(f32*)(a + 8) < *(f32*)(b + 8)) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (*(f32*)(b + 8) < *(f32*)(a + 8)) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* piv = *mid;
                u8* x = *i;
                while (*(f32*)(x + 8) < *(f32*)(piv + 8)) {
                    i++;
                    piv = *mid;
                    x = *i;
                }
                u8* y = *j;
                while (*(f32*)(piv + 8) < *(f32*)(y + 8)) {
                    j--;
                    y = *j;
                }
                if (i < j) {
                    *i = y;
                    *j = x;
                    if (mid == i) mid = j;
                    else if (mid == j) mid = i;
                    i++;
                    j--;
                    if (!(i <= j)) break;
                } else {
                    if (i == j) {
                        i++;
                        j--;
                    }
                    break;
                }
            }
            s32 nl = (s32)(j - lo);
            s32 nr = (s32)(hi - i);
            if (nl <= 4) {
                if (nr <= 4) {
                    if (sp == 0) break;
                    lo = stk[sp - 1];
                    hi = stk[sp - 2];
                    sp -= 2;
                } else {
                    lo = i;
                }
            } else if (nr <= 4) {
                hi = j;
            } else if (nl > nr) {
                stk[sp + 1] = lo;
                lo = i;
                stk[sp] = j;
                sp += 2;
            } else {
                stk[sp + 1] = i;
                stk[sp] = hi;
                hi = j;
                sp += 2;
            }
        }
    }
    u8** lim = arg0 + 4;
    if (lim > last) lim = last;
    u8** minp = arg0;
    for (u8** p = arg0 + 1; p <= lim; p++) {
        if (*(f32*)(*p + 8) < *(f32*)(*minp + 8)) minp = p;
    }
    if (minp != arg0) {
        u8* t = *minp;
        *minp = *arg0;
        *arg0 = t;
    }
    for (u8** cur = arg0 + 2; cur <= last; cur++) {
        u8* v = *cur;
        u8** pos = cur - 1;
        while (*(f32*)(v + 8) < *(f32*)(*pos + 8)) pos--;
        pos++;
        if (pos != cur) {
            for (u8** q = cur; q > pos; q--) *q = *(q - 1);
            *pos = v;
        }
    }
}

// 0x800CAAE0
// Ring buffer push: when the ring is not full (head != (tail + 1) % cap), moves the head back one
// slot, stores arg1 in that slot and returns 1; returns 0 when full or arg1 is 0.
s32 Stitching_PathRing_PushFront(u8* arg0, s32 arg1) {
    if (arg1 == 0) return 0;
    s32 cap = *(s32*)(arg0 + 0x10);
    s32 head = *(s32*)(arg0 + 0x8);
    s32* slot;
    if (head == (*(s32*)(arg0 + 0xC) + 1) % cap) {
        slot = NULL;
    } else {
        s32 nh = head - 1;
        if (nh < 0) nh = cap - 1;
        *(s32*)(arg0 + 0x8) = nh;
        if (*(s32*)(arg0 + 0xC) < 0) {
            *(s32*)(arg0 + 0xC) = nh;
            *(s32*)(arg0 + 0x0) = 0;
        }
        s32 r7 = *(s32*)(arg0 + 0x8);
        s32 r5 = r7;
        s32 ok = 0;
        if (r7 >= 0 && r7 < *(s32*)(arg0 + 0x10)) {
            s32 c = *(s32*)(arg0 + 0xC);
            if (c < r7) {
                if (r7 <= c) r5 = r7 + cap;
                c += cap;
            }
            ok = (r7 <= r5 && r5 <= c) ? 1 : 0;
        }
        slot = ok ? (s32*)(*(u8**)(arg0 + 0x14)) + r7 : NULL;
    }
    *(void**)(arg0 + 0x18) = slot;
    if (slot != NULL) {
        *slot = arg1;
        return 1;
    }
    return 0;
}

// 0x800CBFC8
// Maps a logical index (0..count-1 over the 0x8..0x10 ring) to a pointer into the 0x14 array.
u8* Stitching_ItemQueue_GetEntry(u8* arg0, s32 arg1) {
    s32 start = *(s32*)(arg0 + 0x8);
    s32 end = *(s32*)(arg0 + 0xC);
    s32 size = *(s32*)(arg0 + 0x10);
    s32 count;
    s32 mapped;
    s32 flag;

    if (start < 0 || end < 0) {
        return NULL;
    }
    if (arg1 < 0) {
        return NULL;
    }
    {
        s32 e = end;
        if (e < start) {
            e += size;
        }
        count = (e - start) + 1;
    }
    if (arg1 >= count) {
        return NULL;
    }

    flag = *(s32*)(arg0 + 0x0);
    if (flag == 1) {
        if (*(s32*)(arg0 + 0x4) == 0) {
            mapped = arg1 + start;
            if (mapped >= size) {
                mapped -= size;
            }
        } else {
            mapped = end - arg1;
            if (mapped < 0) {
                mapped += size;
            }
        }
    } else {
        if (*(s32*)(arg0 + 0x4) == 0) {
            mapped = end - arg1;
            if (mapped < 0) {
                mapped += size;
            }
        } else {
            mapped = arg1 + start;
            if (mapped >= size) {
                mapped -= size;
            }
        }
    }
    return *(u8**)(arg0 + 0x14) + mapped * 4;
}

// 0x800CC71C
// Ctor: base ctor, then vtable, flag byte 0 at +0x264, zeroed floats, and the sub-objects
// set up from the level info block (gScriptCtx + 0x38) by ScreenspacePositionDetector_Construct and DirectionalSpikeRecognizer_Construct.
void* Stitching_Aim_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gStitchingStaplerVtable;
    *(u8*)(p + 0x264) = 0;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    *(f32*)(p + 0x270) = 0.0f;
    ScreenspacePositionDetector_Construct(p + 0x278, *(s32*)(gScriptCtx + 0x38));
    DirectionalSpikeRecognizer_Construct(p + 0x334, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x7C8) = 0;
    *(f32*)(p + 0x7B8) = 0.0f;
    *(f32*)(p + 0x7BC) = 0.0f;
    *(f32*)(p + 0x7C0) = 0.0f;
    *(f32*)(p + 0x7CC) = 0.0f;
    *(f32*)(p + 0x7D0) = 0.0f;
    return arg0;
}

// 0x800CD7D8
// Picks a kind (1, 2 or 3) from a random roll and the object's current state at +0x20.
u8* StitchingTileSetPool_PickKind(u8* arg0, u8* arg1, s32 arg2) {
    s32 state = *(s32*)(arg0 + 0x20);
    u32 r;
    if (state == 3) {
        if ((RandomU32() & 0xF) < 0xEU) {
            return TrackPieceGroups_PickFree((u8**)arg0, 1);
        }
        *(s32*)(arg0 + 0x20) = 2;
        return TrackPieceGroups_PickFree((u8**)arg0, 2);
    }
    if (state == 2) {
        if ((RandomU32() & 0xF) < 0xEU) {
            return TrackPieceGroups_PickFree((u8**)arg0, 1);
        }
        *(s32*)(arg0 + 0x20) = 3;
        return TrackPieceGroups_PickFree((u8**)arg0, 3);
    }
    r = RandomU32() % 18U;
    if (r < 0xEU) {
        return TrackPieceGroups_PickFree((u8**)arg0, 1);
    }
    if (r < 0x10U) {
        *(s32*)(arg0 + 0x20) = 2;
        return TrackPieceGroups_PickFree((u8**)arg0, 2);
    }
    *(s32*)(arg0 + 0x20) = 3;
    return TrackPieceGroups_PickFree((u8**)arg0, 3);
}

// 0x800CD8EC
// Ctor: base ctor, then vtable and three zeroed floats at +0x264..+0x26C.
void* StitchingBackground_Construct(void* arg0, s32 arg1, void* arg2, s32 arg3) {
    u8* p = (u8*)arg0;
    Entity_Prop_Construct(p, arg1, arg2, arg3);
    *(u8**)(p + 0x0) = gStitchingBackgroundVtable;
    *(f32*)(p + 0x264) = 0.0f;
    *(f32*)(p + 0x268) = 0.0f;
    *(f32*)(p + 0x26C) = 0.0f;
    return arg0;
}

// 0x800CD944
// Deleting destructor: base dtor on the object, then free if del > 0.
u8* StitchingBackground_Delete(u8* p, s32 del) {
    if (p != NULL) {
        GameEntity_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}
}

// 0x800CD9A4
extern "C" void Stitching_TileGrid_Init(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
}

extern "C" {
// 0x800CD9B0
// Deletes arg0 when it is non-null and the delete flag arg1 is positive; returns arg0.
u8* Stitching_TileGrid_Delete(u8* arg0, s32 arg1) {
    if (arg0 != NULL && arg1 > 0) {
        operator_delete(arg0);
    }
    return arg0;
}

// 0x800CDC44
// Walks the count-prefixed pointer list at arg0: resets each object's floats at +0x264..+0x26C
// and clears its list slot, then sets the count to 0.
void Stitching_TileGrid_Clear(s32* arg0) {
    s32 i;

    for (i = 0; i < *arg0; i++) {
        u8* slot = (u8*)arg0 + 4 + i * 4;
        u8* obj = *(u8**)slot;

        *(f32*)(obj + 0x264) = lbl_805FE540;
        *(f32*)(obj + 0x268) = lbl_805FE540;
        *(f32*)(obj + 0x26C) = lbl_805FE540;
        *(s32*)slot = 0;
    }
    *arg0 = 0;
}

// 0x800CDCC4
void Stitching_TileGrid_Update(u8* arg0, u8* arg1, u8* arg2) {
    f32 maxXNeg = lbl_805FE540;
    f32 maxXPos = lbl_805FE540;
    f32 maxZPos = lbl_805FE540;
    f32 maxZNeg = lbl_805FE540;
    s32 face;

    for (face = 0; face < 3; face++) {
        u8* vtx = arg0 + face * 4;
        s32 v;
        for (v = 0; v < 3; v++, vtx += 0xC) {
            u8* p = *(u8**)(*(u8**)(vtx + 0x28) + 0x4);
            f32 dx = *(f32*)(p + 0x0) - *(f32*)(arg1 + 0x0);
            f32 dy = *(f32*)(p + 0x4) - *(f32*)(arg1 + 0x4);
            f32 dz = *(f32*)(p + 0x8) - *(f32*)(arg1 + 0x8);
            f32 dot = (dz * *(f32*)(arg2 + 0x8)) + ((dx * *(f32*)(arg2 + 0x0)) + (dy * *(f32*)(arg2 + 0x4)));
            f32 ax = (f32)fabs(dx);
            f32 az = (f32)fabs(dz);
            if (dot > lbl_805FE540) {
                if (!(maxXPos > ax)) maxXPos = ax;
                if (!(maxZPos > az)) maxZPos = az;
            } else {
                if (!(maxXNeg > ax)) maxXNeg = ax;
                if (!(maxZNeg > az)) maxZNeg = az;
            }
        }
    }
    if (maxXNeg > maxXPos) {
        if (*(f32*)(arg2 + 0x0) > lbl_805FE540) {
            Stitching_TileGrid_WrapToPosX(arg0);
        } else {
            Stitching_TileGrid_WrapToNegX(arg0);
        }
    }
    if (maxZNeg > maxZPos) {
        if (*(f32*)(arg2 + 0x8) > lbl_805FE540) {
            Stitching_TileGrid_WrapToPosZ(arg0);
            return;
        }
        Stitching_TileGrid_WrapToNegZ(arg0);
    }
}

// 0x800CE480
// Constructor: base init (type 9), vtable gStitchingVtable, sub-objects at +0xA8/+0xF4/+0x2FFC/+0x3020,
// sets the camera FOV from atan(10 * tan(0.4636) / 70), then (difficulty permitting) picks a random
// drift speed (+0x94, random sign) and a random timer (+0x98); otherwise +0x98 = 500.
u8* Stitching_Construct(u8* arg0) {
    f32 lo, hi;
    ExperimentBase_Construct(arg0, 9);
    *(void**)(arg0 + 0x4) = gStitchingVtable;
    *(u8*)(arg0 + 0x90) = 0;
    *(f32*)(arg0 + 0x94) = 0.0f;
    *(f32*)(arg0 + 0x98) = 0.0f;
    *(f32*)(arg0 + 0x9C) = 0.0f;
    *(f32*)(arg0 + 0xA0) = 0.0f;
    Stitching_TileGrid_Init(arg0 + 0xA8);
    Stitching_Objects_Construct(arg0 + 0xF4);
    Stitching_TileGroups_Construct(arg0 + 0x2FFC);
    PathTrackRing_Construct(arg0 + 0x3020);
    CameraSetFov(gCamera,
                 2.0f * (1.5707964f * (0.63661975f * (f32)fn_8033E8EC((f64)((10.0f * (f32)tan(0.46364763f)) / 70.0f)))));
    World_ClearEntryFlag0();
    Stitching_SetupZone(arg0);
    *(f32*)(arg0 + 0xA0) = 0.0f;
    *(f32*)(arg0 + 0x9C) = 0.0f;
    if (lbl_803472A0[Experiment_GetGrade(NULL)] != 0) {
        *(u8*)(arg0 + 0x90) = 1;
        hi = lbl_803472C0[Experiment_GetGrade(NULL)];
        lo = lbl_803472B0[Experiment_GetGrade(NULL)];
        *(f32*)(arg0 + 0x94) = 0.011111111f * (lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32()));
        if (RandomU32() & 1) {
            *(f32*)(arg0 + 0x94) = *(f32*)(arg0 + 0x94) * -1.0f;
        }
        hi = lbl_803472E0[Experiment_GetGrade(NULL)];
        lo = lbl_803472D0[Experiment_GetGrade(NULL)];
        *(f32*)(arg0 + 0x98) = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
    } else {
        *(u8*)(arg0 + 0x90) = 0;
        *(f32*)(arg0 + 0x98) = 500.0f;
    }
    fn_80075264(arg0, 0x37C);
    *(s32*)(arg0 + 0x8) = 0x1018;
    *(s32*)(arg0 + 0xC) = 0x1019;
    *(u32*)(arg0 + 0x30) = 0x75CDBF77u;
    *(u32*)(arg0 + 0x34) = 0xECC4EECDu;
    return arg0;
}
}

// 0x800CF2C8
extern "C" void Stitching_OnIntroExit(void) {
    EventSendTo(gEventMgr, 0x757B006F, (void*)0, 0xF15918A6, 0, 0);
}

// 0x800CF2EC
extern "C" void Stitching_BeginSuccess(u8* a3) { *(f32*)(a3 + 0x8C) = lbl_805FE558; }

// The same code at a second address.
// 0x800CF500
extern "C" void Stitching_BeginFailure(u8* a3) { *(f32*)(a3 + 0x8C) = lbl_805FE558; }

extern "C" {
// 0x800CFDCC
// Flicker timer: arg0+0 active flag, +4 speed, +8 duration, +0xC elapsed, +0x10 accumulated value.
// While active the value ramps with a fade in/out envelope (scaled by the Experiment_GetGrade-indexed
// table); when the duration is reached it goes idle with a random pause. While idle it waits out
// the pause, then (if the table allows) restarts with a random signed speed and duration.
void Stitching_Flicker_Update(u8* arg0, f32 farg0) {
    f32 dur = *(f32*)(arg0 + 0x8);
    f32 t = *(f32*)(arg0 + 0xC) + farg0;
    *(f32*)(arg0 + 0xC) = t;
    if (t > dur) {
        *(f32*)(arg0 + 0xC) = dur;
    }
    if (*(u8*)(arg0 + 0x0) != 0) {
        f32 speed = *(f32*)(arg0 + 0x4);
        f32 total;
        f32 elapsed;
        f32 edge;
        s32 idx = Experiment_GetGrade(NULL);
        total = *(f32*)(arg0 + 0x8);
        elapsed = *(f32*)(arg0 + 0xC);
        edge = (total * lbl_80347310[idx]) / lbl_805FE5AC;
        if (elapsed < edge) {
            speed = *(f32*)(arg0 + 0x4) * (elapsed / edge);
        } else if (elapsed > (total - edge)) {
            speed = *(f32*)(arg0 + 0x4) * ((total - elapsed) / edge);
        }
        *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) + farg0 * speed;
        if (*(f32*)(arg0 + 0xC) >= *(f32*)(arg0 + 0x8)) {
            f32 hi;
            f32 lo;
            *(u8*)(arg0 + 0x0) = 0;
            *(f32*)(arg0 + 0xC) = lbl_805FE558;
            *(f32*)(arg0 + 0x4) = lbl_805FE558;
            hi = lbl_80347300[Experiment_GetGrade(NULL)];
            lo = lbl_803472F0[Experiment_GetGrade(NULL)];
            *(f32*)(arg0 + 0x8) = lo + (hi - lo) * (lbl_805FE574 * (f32)RandomU32());
        }
    } else {
        if (*(f32*)(arg0 + 0xC) >= *(f32*)(arg0 + 0x8)) {
            *(f32*)(arg0 + 0xC) = lbl_805FE558;
            if (lbl_803472A0[Experiment_GetGrade(NULL)] != 0) {
                f32 hi;
                f32 lo;
                *(u8*)(arg0 + 0x0) = 1;
                hi = lbl_803472C0[Experiment_GetGrade(NULL)];
                lo = lbl_803472B0[Experiment_GetGrade(NULL)];
                *(f32*)(arg0 + 0x4) = lbl_805FE578 * (lo + (hi - lo) * (lbl_805FE574 * (f32)RandomU32()));
                if (RandomU32() & 1) {
                    *(f32*)(arg0 + 0x4) = *(f32*)(arg0 + 0x4) * lbl_805FE57C;
                }
                hi = lbl_803472E0[Experiment_GetGrade(NULL)];
                lo = lbl_803472D0[Experiment_GetGrade(NULL)];
                *(f32*)(arg0 + 0x8) = lo + (hi - lo) * (lbl_805FE574 * (f32)RandomU32());
                return;
            }
            *(u8*)(arg0 + 0x0) = 0;
            *(f32*)(arg0 + 0x8) = lbl_805FE580;
        }
    }
}

// 0x8010C608
// Path point by ring index: maps arg1 (0 .. count-1) to a 0x1C-byte entry of the ring at arg0+0xAF8.
// Returns NULL when the index is out of range or the ring is not valid.
u8* Stitching_PathRing_GetPoint(u8* arg0, s32 arg1) {
    u8* temp = arg0 + 0xAF8;
    s32 mode = *(s32*)(temp + 0x0);
    s32 start = *(s32*)(temp + 0x8);
    s32 end = *(s32*)(temp + 0xC);
    s32 len = *(s32*)(temp + 0x10);
    s32 wrap = *(s32*)(temp + 0x4);

    if (start < 0 || end < 0) {
        return NULL;
    }
    if (arg1 < 0) {
        return NULL;
    }
    {
        s32 span = end;
        if (span < start) {
            span += len;
        }
        if (arg1 >= (span - start) + 1) {
            return NULL;
        }
    }
    s32 idx;
    if (mode == 1) {
        if (wrap == 0) {
            idx = arg1 + start;
            if (idx >= len) {
                idx -= len;
            }
        } else {
            idx = end - arg1;
            if (idx < 0) {
                idx += len;
            }
        }
    } else if (wrap == 0) {
        idx = end - arg1;
        if (idx < 0) {
            idx += len;
        }
    } else {
        idx = arg1 + start;
        if (idx >= len) {
            idx -= len;
        }
    }
    return *(u8**)(temp + 0x14) + idx * 0x1C;
}
}

// 0x800C73B4
extern "C" s32 StitchingItem_AsBug(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 2) {
        return *(s32*)(a3 + 0x4);
    }
    return 0;
}

extern "C" {
u8*   Stitching_ItemQueue_GetEntry(u8* p, s32 idx);                               // 0x800CBFC8 (ring slot lookup, NULL if none)

// Returns the item stored in ring slot idx of the queue at p+0x464, or NULL.
static u8* RingItem(u8* p, s32 idx) {
    u8** slot = (u8**)Stitching_ItemQueue_GetEntry(p + 0x464, idx);
    return slot ? *slot : NULL;
}
}

// 0x800C73EC
extern "C" u8* StitchingItem_AsStaple(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 3) {
        return *(u8**)(a3 + 0x4);
    }
    return 0;
}

extern "C" {
// 0x800CBD4C
// Finds the unflagged item (flag byte at +0x8) in the ring queue closest to the point arg1,
// writes its position (+0xC..+0x14) to arg2 and returns 1. Returns 0 if the queue is empty.
// With no unflagged item, arg2 receives the default constant and the result is still 1.
s32 Stitching_ItemQueue_FindNearest(u8* arg0, f32* arg1, f32* arg2) {
    s32 head = *(s32*)(arg0 + 0x470);
    s32 tail = *(s32*)(arg0 + 0x46c);
    s32 count = 0;
    s32 first = -1;
    f32 bestDist = lbl_805FE4B8;
    f32 bestPos[3];
    s32 i;

    if (tail >= 0 && head >= 0) {
        s32 eff = head;
        if (head < tail) {
            eff += *(s32*)(arg0 + 0x474);
        }
        count = eff - tail + 1;
    }
    if (count <= 0) {
        return 0;
    }

    bestPos[0] = lbl_805FE4B8;
    bestPos[1] = lbl_805FE4B8;
    bestPos[2] = lbl_805FE4B8;

    for (i = 0; i < count; ++i) {
        u8* item = RingItem(arg0, i);
        f32 dx;
        f32 dy;
        f32 dz;
        f32 d;
        if (*(u8*)(item + 0x8) != 0) {
            continue;
        }
        dx = arg1[0] - *(f32*)(item + 0xc);
        dy = arg1[1] - *(f32*)(item + 0x10);
        dz = arg1[2] - *(f32*)(item + 0x14);
        d = (dz * dz) + ((dx * dx) + (dy * dy));
        if (first == -1) {
            first = i;
            bestPos[0] = *(f32*)(item + 0xc);
            bestPos[1] = *(f32*)(item + 0x10);
            bestPos[2] = *(f32*)(item + 0x14);
            bestDist = d;
        } else if (d < bestDist) {
            first = i;
            bestDist = d;
            bestPos[0] = *(f32*)(item + 0xc);
            bestPos[1] = *(f32*)(item + 0x10);
            bestPos[2] = *(f32*)(item + 0x14);
        }
    }

    arg2[0] = bestPos[0];
    arg2[1] = bestPos[1];
    arg2[2] = bestPos[2];
    return 1;
}
}

extern "C" {
int   SysSprintf(char* buf, const char* fmt, ...);

u32   StringHash(const char* s);                                    // 0x801EB704

void  fn_80146180(void* quat, const Vec3* axis, f32 angle);         // 0x80146180 (rotate quat about axis)

void* Stitching_FindCamera(void);                                            // 0x800CF71C

void  Stitching_Camera_Reset(u8* p);                                           // 0x800D0174 (resets the pos/quat at p+0x58)

void  Stitching_Flicker_Update(u8* p, f32 x);                                    // 0x800CFDCC

extern f32 lbl_80347290[];        // 0x80347290

extern f32 lbl_805FE594;          // 0x805FE594
}

typedef void (*VFnObjInt)(u8* obj, s32 a);

typedef void (*VFnObjFloat)(u8* obj, f32 x);

typedef void (*VFnObjVec)(u8* obj, f32* a);

typedef void (*VFnObjVec2)(u8* obj, f32* a, f32* b);

typedef u8* (*VFnObjRetPtr)(u8*);

extern "C" {
void   EntitySyncTransform(void* entity, int a);                  // 0x801B4F4C

f32    CameraPointDepthFraction(u8* camera, f32* vec);                         // 0x800734B4

void   ScreenPointToWorld(f32* out, f64 t, f32 x, f32 y, u8* cam, f32* nearOut, f32* farOut);  // 0x80073B68

BOOL   PadButtonPressedEdge(s32 button);                                   // 0x80147554

void   AnimPlayer_SetTimeFraction(u8* p, f32 t);                                 // 0x8018BEA4

void   AttachedEffects_Update(u8* a, u8* b);                                 // 0x801EC080

extern f32 lbl_805FE520;            // 0x805FE520

extern f32 lbl_805FE538;            // 0x805FE538
}

extern "C++" s32   gScreenWidth;    // 0x805F9388

extern "C++" s32   gScreenHeight;   // 0x805F938C

typedef void (*VFn0)(u8* self);

typedef void (*VFn1)(u8* self, u8* a);

typedef void (*VFnF1)(u8* self, f32 a);

typedef void (*VFn2)(u8* self, u8* a, u8* b);

extern "C" {
void* MemAllocSmall(u32 size);                                                              // 0x801D41CC

void MemFreeSmall(void* p);                                                                 // 0x801D4340

void ScalarSet(f32* out, f32 v);                                                            // 0x80053250

void Vec3AddTo(Vec3* v, const Vec3* d);                                                     // 0x800544FC

void Vec3Copy(Vec3* out, const Vec3* v);                                                    // 0x80052640

f32 Vec3GetY(const Vec3* v);

void Vec3ScaleBy(Vec3* v, const f32* s);                                                    // 0x80054A3C

void Vec3SetY(Vec3* v, f32 y);

void fn_80052638(void);                                                                  // 0x80052638

u8* fn_800C9244(u8* p);                                                                     // 0x800C9244

s32 Stitching_PathRing_Count(u8* p);                                                                     // 0x800C98A8

void Stitching_SortPointsByKey0(u8** arr, u32 n);                                                          // 0x800C9CF0

f32 fn_800C9FB8(u8* v);                                                                     // 0x800C9FB8

void Stitching_SortPointsByKey8(u8** arr, u32 n);                                                          // 0x800C9FC0

void fn_800CA8F0(u8* p);                                                                    // 0x800CA8F0

void fn_800CA900(u8* a, u8* b);                                                              // 0x800CA900

void fn_800CA91C(u8* p, f32 v);                                                             // 0x800CA91C

void fn_800CA924(u8* p, f32 v);                                                             // 0x800CA924

void fn_800CA92C(u8* p, f32 v);                                                             // 0x800CA92C

s32 fn_800CA934(s32 v);                                                                     // 0x800CA934 (abs)

void StitchingVec_Add(u8* out, u8* a, u8* b);                                                    // 0x800CA938

void fn_800CA98C(u8* a, u8* b);                                                              // 0x800CA98C

void StitchingVec_Div(u8* out, u8* v, u8* div);                                                  // 0x800CA9B0

f32 StitchingVec_Length(u8* v);                                                                     // 0x800CAA00

void StitchingVec_Sub(u8* out, u8* a, u8* b);                                                    // 0x800CAA70

void fn_800CAAC4(u8* p);                                                                    // 0x800CAAC4

s32 Stitching_PathRing_PushFront(u8* ring, s32 item);                                                        // 0x800CAAE0

void Stitching_Aim_Shutdown(u8* p);                                                                    // 0x800CCA88

void Stitching_TileGrid_Clear(s32* p);                                                                   // 0x800CDC44

u8* fn_800D01C0(void);                                                                      // 0x800D01C0

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);                  // 0x8032F028

f32 fn_800CA288(u8* v);                                                                     // 0x800CA288

extern f32 lbl_805FE4F0;    // 0x805FE4F0

extern f32 lbl_805FE4F4;    // 0x805FE4F4

extern f32 lbl_805FE4F8;    // 0x805FE4F8

extern f32 lbl_805FE4FC;    // 0x805FE4FC
}

static const u32 kHashStaplingGunA = 0x9B50E644u;  // "stapling_gunA"

// Virtual-call signatures used by the slot calls below (vtable slot at +OFF).
typedef void (*Fn_Pfv)(void* a, const void* b, f32 f);   // (obj+0x3020, table, float)

typedef void (*Fn_OPP)(u8* self, void* a, void* b);      // slot 0x2C: (self, a, b)

typedef void (*Fn_OP)(u8* self, void* a);                // slot 0x1C: (self, a)

typedef void (*Fn_Of)(u8* self, f32 f);                  // slot 0x98: (self, f)

extern "C" {
void GameFlowSignal(s32 id, s32 a, s32 b);

extern f32 lbl_805FE5A8;

void FloatStoreClamped(u8* p, f32 v);                               // 0x80070FAC

f32  TrackRing_GetTotalLength(u8* a);                                      // 0x800C3E84

f32  Stitching_Score_GetMeterRatio(u8* a);                                      // 0x800C8A64

void Stitching_UpdateObjects(u8* p, f32 a, f32 b);               // 0x800CFCFC

extern f32 lbl_805FE5A4;        // 0x805FE5A4 (0.2)
}

// Allocates a 0x18-byte path node, initialises it, copies the point into +0xC and queues it on
// the ring buffer at ctx+0x464.
static void QueuePathNode(u8* ctx, u8* rec) {
    u8* node = (u8*)MemAllocCounted(0x18);
    if (node != NULL) fn_800CAAC4(node);  // constructor; returns node
    Vec3Copy((Vec3*)(node + 0xC), (Vec3*)rec);
    Stitching_PathRing_PushFront(ctx + 0x464, (s32)node);
}

extern "C" {
// 0x800C954C
// Collects the guide ids of the staple tile: for each difficulty letter ('e','m','h','x' from
// the data bytes lbl_805FE4C0..3) up to Experiment_GetGrade(), looks up
// "staple_tile_%02d_%c_guide_%02d" for guide 1..*(+0x94) in the table at +0x94 and stores every
// found index at +0x2A4 (count in +0x394).
void Stitching_Tile_CollectGuides(u8* arg0) {
    if (fn_800CD4E8(arg0) != 0) return;
    if (fn_800CD744(arg0) != 0) return;
    static const char kLetters[4] = {'e', 'm', 'h', 'x'};
    char buf[0x40];
    *(s32*)(arg0 + 0x394) = 0;
    for (s32 i = 0; i < Experiment_GetGrade(NULL) + 1; i++) {
        for (s32 j = 1; j <= *(s32*)(arg0 + 0x94); j++) {
            SysSprintf(buf, "staple_tile_%02d_%c_guide_%02d", *(s32*)(arg0 + 0x398), (s8)kLetters[i], j);
            s32 idx = AttachedEffects_FindRecord(arg0 + 0x94, StringHash(buf));
            if (idx > -1) {
                *(s32*)(arg0 + 0x2A4 + *(s32*)(arg0 + 0x394) * 4) = idx;
                *(s32*)(arg0 + 0x394) = *(s32*)(arg0 + 0x394) + 1;
            }
        }
    }
}

// 0x800CA290
// Builds the smoothed path node list for the character: collects the points around the path
// position (arg1) plus the character's own points (+0x2E0), orders them with the two sorters, then
// walks the result, cutting every segment whose length/offset limits fail, and queues a node for
// every kind-2 point and its kind-3 neighbours (+-2) on the ring buffer at +0x464.
void Stitching_Tile_BuildPathNodes(u8* arg0, u8* arg1) {
    Vec3 euler;
    f32 mat[12];
    f32 scaleSp;
    f32 divSp;
    u8 delta[0x14];
    u8 halved[0x14];
    u8 seg[0x14];
    f32 minLen = lbl_805FE4F0;

    fn_80052638();
    TrackPiece_GetEntryMatrix(mat, arg0);
    Mtx3ToAngles(mat, &euler.x);
    s32 nExtra = *(s32*)(arg0 + 0x394);
    s32 yaw = (s32)Vec3GetY(&euler);
    s32 nBase = *(s32*)(fn_800C9244(arg0) + 0x24);
    s32 total = nBase + nExtra * 6 + 0xA;
    s32 pathCount = Stitching_PathRing_Count(arg1);
    s32 lastIdx = 0;

    if (nExtra == 0) return;

    Vec3* tmp = (Vec3*)fn_8032F028(MemAllocSmall(nBase * 0xC + 0x10), NULL, NULL, 0xC, nBase);
    s32 baseM1 = nBase - 1;
    u8* dst = (u8*)tmp;
    s32 k = 0;
    s32 src = pathCount - baseM1;
    for (; k < baseM1; k++) {
        lastIdx = src;
        Vec3Copy((Vec3*)dst, (Vec3*)Stitching_PathRing_GetPoint(arg1, src));
        src++;
        dst += 0xC;
    }
    Vec3* tail = (Vec3*)((u8*)tmp + k * 0xC);
    Vec3Copy(tail, (Vec3*)(Stitching_PathRing_GetPoint(arg1, lastIdx) + 0xC));
    Vec3SetY(tail, lbl_805FE4B8);
    ScalarSet(&scaleSp, *(f32*)(Stitching_PathRing_GetPoint(arg1, lastIdx) + 0x18));
    Vec3ScaleBy(tail, &scaleSp);
    Vec3AddTo(tail, (Vec3*)Stitching_PathRing_GetPoint(arg1, lastIdx));
    Vec3SetY(tail, lbl_805FE4B8);

    s32 kept = 0;
    u8** arr = (u8**)MemAllocSmall(total * sizeof(u8*));
    s32 limit = nBase + nExtra;
    s32 baseOff = 0;
    s32 extraOff = 0;
    for (s32 n = 0; n < total; n++) {
        u8* rec = (u8*)MemAllocCounted(0x14);
        if (rec != NULL) fn_800CA8F0(rec);  // constructor; returns rec
        arr[n] = rec;
        if (n < limit) {
            if (n < nBase) {
                fn_800CA900(arr[n], (u8*)tmp + baseOff);
                baseOff += 0xC;
                kept++;
                *(s32*)(arr[n] + 0xC) = 1;
            } else {
                fn_800CA900(arr[n], arg0 + extraOff + 0x2E0);
                extraOff += 0xC;
                kept++;
                *(s32*)(arr[n] + 0xC) = 2;
            }
        } else {
            fn_800CA91C(arr[n], lbl_805FE4F4);
            fn_800CA924(arr[n], lbl_805FE4F4);
        }
        fn_800CA92C(arr[n], lbl_805FE4B8);
    }
    if (tmp != NULL) MemFreeSmall((u8*)tmp - 0x10);

    if (fn_800CA934(yaw) == 0) {
        Stitching_SortPointsByKey0(arr, kept);
        if (fn_800CD59C(arg0) != 0) Stitching_SortPointsByKey8(arr, kept >> 1);
    } else if (fn_800CA934(yaw) == 1) {
        Stitching_SortPointsByKey8(arr, kept);
        if (fn_800CD59C(arg0) != 0) Stitching_SortPointsByKey0(arr, kept >> 1);
    }

    f32 maxLen = lbl_805FE4FC;
    s32 pass = 0;
    while (kept < total) {
        u8** from = arr;
        u8** to = arr + kept;
        s32 moved = 0;
        s32 tries = 0;
        while (moved < kept - 1) {
            if (kept + moved >= total) break;
            if (tries >= total) break;
            if (pass <= 0 || *(s32*)(from[0] + 0xC) == 3 || *(s32*)(from[1] + 0xC) == 3) {
                StitchingVec_Add(delta, from[0], from[1]);
                ScalarSet(&divSp, lbl_805FE4F8);
                StitchingVec_Div(halved, delta, (u8*)&divSp);
                fn_800CA98C(delta, halved);
                StitchingVec_Sub(seg, from[0], delta);
                if (!(StitchingVec_Length(seg) < minLen) && !(fn_800C9FB8(delta) > maxLen) &&
                    !(fn_800CA288(delta) > maxLen)) {
                    fn_800CA98C(to[0], delta);
                    from++;
                    to++;
                    moved++;
                }
            }
            tries++;
        }
        kept += moved;
        pass++;
        if (fn_800CA934(yaw) == 0) {
            Stitching_SortPointsByKey0(arr, kept);
            if (fn_800CD59C(arg0) != 0) Stitching_SortPointsByKey8(arr, kept >> 1);
        } else {
            Stitching_SortPointsByKey8(arr, kept);
            if (fn_800CD59C(arg0) != 0) Stitching_SortPointsByKey0(arr, kept >> 1);
        }
        if (moved == 0) break;
    }

    for (s32 n = 0; n < total; n++) {
        if (*(s32*)(arr[n] + 0xC) == 2) {
            if (n - 2 >= 0 && *(s32*)(arr[n - 2] + 0xC) == 3) {
                *(s32*)(arr[n - 2] + 0xC) = 4;
                QueuePathNode(arg0, arr[n - 2]);
            }
            if (n - 1 >= 0 && *(s32*)(arr[n - 1] + 0xC) == 3) {
                *(s32*)(arr[n - 1] + 0xC) = 4;
                QueuePathNode(arg0, arr[n - 1]);
            }
            *(s32*)(arr[n] + 0xC) = 4;
            QueuePathNode(arg0, arr[n]);
            if (n + 1 < total && *(s32*)(arr[n + 1] + 0xC) == 3) {
                *(s32*)(arr[n + 1] + 0xC) = 4;
                QueuePathNode(arg0, arr[n + 1]);
            }
            if (n + 2 < total && *(s32*)(arr[n + 2] + 0xC) == 3) {
                *(s32*)(arr[n + 2] + 0xC) = 4;
                QueuePathNode(arg0, arr[n + 2]);
            }
        }
    }
    for (s32 n = 0; n < total; n++) operator_delete(arr[n]);
    operator_delete(arr);
}

// 0x800CCAF4
// Aim camera update: projects the target to the screen, clamps the cursor to the screen range,
// converts it back to a world point and moves the entity at +0x274 there, then re-orients it and
// its linked entity (+0x268) from the Euler angles with the aim angle (+0x7D0), and finally calls
// virtual slot 0x10 and passes its result to AnimPlayer_SetTimeFraction with the cursor Y fraction.
void Stitching_Aim_Update(u8* arg0, f32 farg0) {
    f32 world[3];
    f32 vec[3];
    f32 w;
    f32 h;
    f32 x;
    f32 y;
    f32 zero;
    f32 extra;
    f32 aim;
    f32 sx;
    f32 sy;
    f32 frac;
    u8* ent;
    u8* xf;
    u8* link;
    Vec3 euler;
    Vec3 axis;
    Quat q;

    if (*(s32*)(arg0 + 0x7C8) == 0) {
        u8* v3;
        *(u8**)(arg0 + 0x7C8) = Experiment_ApplyLevelCamera();
        v3 = *(u8**)(*(u8**)(arg0 + 0x274) + 0x4);
        vec[0] = *(f32*)(v3 + 0x0);
        vec[1] = *(f32*)(v3 + 0x4);
        vec[2] = *(f32*)(v3 + 0x8);
        *(f32*)(arg0 + 0x7CC) = (f32)CameraPointDepthFraction(*(u8**)(arg0 + 0x7C8), vec);
    }
    zero = lbl_805FE510;
    {
        f32 sw = lbl_805FE520 * (f32)gScreenWidth;
        f32 sh = lbl_805FE520 * (f32)gScreenHeight;
        f32 c308 = *(f32*)(arg0 + 0x308);
        f32 c30C = *(f32*)(arg0 + 0x30C);
        extra = lbl_805FE538 * (lbl_805FE518 * *(f32*)(arg0 + 0x314));
        sx = sw + sw * (*(f32*)(arg0 + 0x328) * c308);
        sy = sh + sh * (*(f32*)(arg0 + 0x32C) * c30C);
    }
    *(f32*)(arg0 + 0x7B8) = sx;
    *(f32*)(arg0 + 0x7BC) = sy;
    *(f32*)(arg0 + 0x7C0) = zero;

    // clamp cursor X to [0, width] (or [width, 0] when the width is not positive)
    x = *(f32*)(arg0 + 0x7B8);
    w = (f32)Viewport_GetWidth();
    if (zero < w) {
        if (x >= zero) {
            y = (x > w) ? w : x;
        } else {
            y = zero;
        }
    } else {
        if (x >= w) {
            y = (x > zero) ? zero : x;
        } else {
            y = w;
        }
    }
    *(f32*)(arg0 + 0x7B8) = y;

    // clamp cursor Y likewise
    x = *(f32*)(arg0 + 0x7BC);
    h = (f32)Viewport_GetHeight();
    if (zero < h) {
        if (x >= zero) {
            y = (x > h) ? h : x;
        } else {
            y = zero;
        }
    } else {
        if (x >= h) {
            y = (x > zero) ? zero : x;
        } else {
            y = h;
        }
    }
    *(f32*)(arg0 + 0x7BC) = y;

    ScreenPointToWorld(world, (f64)*(f32*)(arg0 + 0x7CC), *(f32*)(arg0 + 0x7B8), y,
                *(u8**)(arg0 + 0x7C8), NULL, NULL);

    if (*(u8*)(arg0 + 0x3C4) != 0) {
        f32 v = *(f32*)(arg0 + 0x3C8);
        if (v > zero) {
            *(f32*)(arg0 + 0x33C) = v;
        }
    }
    if (*(u8*)(arg0 + 0x3C4) != 0) {
        u8* tgt = *(u8**)(arg0 + 0x274);
        if (*(s32*)(tgt + 0x268) != 0) {
            EventSend(gEventMgr, tgt, NULL, 0x617478B3u, 0, 0, 0, 0);
        }
    } else {
        PadButtonPressedEdge(*(s32*)(gScriptCtx + 0x38) * 16 + 0x109B);
    }

    // move the entity's transform to the world point
    ent = *(u8**)(arg0 + 0x274);
    xf = *(u8**)(ent + 0x4);
    *(f32*)(xf + 0x0) = world[0];
    *(f32*)(xf + 0x4) = world[1];
    *(f32*)(xf + 0x8) = world[2];
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;

    ent = *(u8**)(arg0 + 0x274);
    aim = *(f32*)(arg0 + 0x7D0);
    euler.x = *(f32*)(ent + 0xD4) * lbl_805FE518;
    euler.y = *(f32*)(ent + 0xD8) * lbl_805FE518;
    euler.z = *(f32*)(ent + 0xDC) * lbl_805FE518;
    EulerToQuat(&q, &euler);
    axis.x = zero;
    axis.y = lbl_805FE514;
    axis.z = zero;
    fn_80146180(&q, &axis, aim);
    xf = *(u8**)(ent + 0x4);
    *(f32*)(xf + 0xC) = q.x;
    *(f32*)(xf + 0x10) = q.y;
    *(f32*)(xf + 0x14) = q.z;
    *(f32*)(xf + 0x18) = q.w;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(ent + 0x4) + 0x20) |= 0x10000000;

    if (*(u8**)(ent + 0x268) != NULL) {
        link = StitchingItem_AsStaple(*(u8**)(ent + 0x268));
        if (link != NULL) {
            euler.x = *(f32*)(link + 0xD4) * lbl_805FE518;
            euler.y = *(f32*)(link + 0xD8) * lbl_805FE518;
            euler.z = *(f32*)(link + 0xDC) * lbl_805FE518;
            EulerToQuat(&q, &euler);
            axis.x = zero;
            axis.y = lbl_805FE514;
            axis.z = zero;
            fn_80146180(&q, &axis, aim + extra);
            xf = *(u8**)(link + 0x4);
            *(f32*)(xf + 0xC) = q.x;
            *(f32*)(xf + 0x10) = q.y;
            *(f32*)(xf + 0x14) = q.z;
            *(f32*)(xf + 0x18) = q.w;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x8000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x10000000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x4000;
            *(u32*)(*(u8**)(link + 0x4) + 0x20) |= 0x10000000;
        }
    }
    EntitySyncTransform(ent, 0);
    AttachedEffects_Update(ent + 0x94, ent);
    frac = *(f32*)(arg0 + 0x7BC);
    frac = frac / (f32)Viewport_GetHeight();
    AnimPlayer_SetTimeFraction((*(VFnObjRetPtr*)(*(u8**)arg0 + 0x10))(arg0), frac);
}

// 0x800CD9F0
// Lays out a 3x3 grid of child objects (obj+4..) around the position at pos: spacing comes from
// the first child's +0x264/+0x26C, which are filled for every child from the distance to its
// 0xC8026704 marker (x2).
void Stitching_TileGrid_Layout(u8* obj, f32* pos) {
    s32 i;
    for (i = 0; i < 9; i++) {
        u8* c = *(u8**)(obj + 4 + i * 4);
        *(f32*)(c + 0x264) = 0.0f;
        *(f32*)(c + 0x268) = 0.0f;
        *(f32*)(c + 0x26C) = 0.0f;
        s32 idx = AttachedEffects_FindRecord(c + 0x94, 0xC8026704u);
        if (idx > -1) {
            u8* base = *(u8**)(c + 4);
            u8* rec = *(u8**)(c + 0x98) + idx * 0xC8;
            f32 dx = *(f32*)(rec + 0x5C) - *(f32*)(base + 0x0);
            f32 dz = *(f32*)(rec + 0x64) - *(f32*)(base + 0x8);
            *(f32*)(c + 0x264) = dx * 2.0f;
            *(f32*)(c + 0x26C) = dz * 2.0f;
            *(f32*)(c + 0x268) = 0.0f;
        }
    }
    u8* first = *(u8**)(obj + 4);
    f32 stepX = *(f32*)(first + 0x264);
    f32 stepZ = *(f32*)(first + 0x26C);
    s32 row;
    for (row = 0; row < 3; row++) {
        s32 col;
        for (col = 0; col < 3; col++) {
            u8* c = *(u8**)(obj + 4 + (row + col * 3) * 4);
            u8* p = *(u8**)(c + 4);
            *(f32*)(p + 0x0) = pos[0] + (f32)(row - 1) * stepX;
            *(f32*)(p + 0x4) = pos[1] + 0.0f;
            *(f32*)(p + 0x8) = pos[2] + (f32)(col - 1) * stepZ;
            MarkMoved(c);
            *(u8**)(obj + 0x28 + row * 0xC + col * 4) = c;
        }
    }
}

// 0x800CE7E8
// Resets the throw state: sends the two script events, clears the clutter state, picks the random
// spin (+0x94) and launch (+0x98) values from the per-scene tables, positions the camera target and
// stores the resulting position and orientation in the entry returned by Stitching_FindCamera.
void Stitching_ResetGame(u8* p) {
    f32 pos[3];
    f32 off[3];
    f32 quat[4];
    f32 axis[3];

    EventSendTo(gEventMgr, kHashStaplingGunA, NULL, 0x9B51AA64u, 0, 0);
    Stitching_TileGrid_Clear((s32*)(p + 0xA8));
    Stitching_Aim_Shutdown(*(u8**)(p + 0xA4));
    (*(VFn0*)(*(u8**)(p + 0x30F4) + 0x10))(p + 0x3020);
    (*(VFn0*)(*(u8**)(p + 0x3008) + 0x10))(p + 0x2FFC);
    Stitching_Objects_Clear(p + 0xF4);
    Stitching_FindCamera();
    fn_800D01C0();
    EventSendTo(gEventMgr, 0xD9D1E8B2u, NULL, 0x9B51AA64u, 0, 0);
    World_ClearEntryFlag0();
    Stitching_SetupZone(p);
    *(f32*)(p + 0xA0) = lbl_805FE558;
    *(f32*)(p + 0x9C) = lbl_805FE558;
    // Experiment_GetGrade ignores its argument (returns a global scene index).
    if (lbl_803472A0[Experiment_GetGrade(NULL)] != 0) {
        *(u8*)(p + 0x90) = 1;
        f32 hi = lbl_803472C0[Experiment_GetGrade(NULL)];
        f32 lo = lbl_803472B0[Experiment_GetGrade(NULL)];
        *(f32*)(p + 0x94) = lbl_805FE578 * (lo + (hi - lo) * (lbl_805FE574 * (f32)RandomU32()));
        if (RandomU32() & 1) *(f32*)(p + 0x94) = *(f32*)(p + 0x94) * lbl_805FE57C;
        f32 hi2 = lbl_803472E0[Experiment_GetGrade(NULL)];
        f32 lo2 = lbl_803472D0[Experiment_GetGrade(NULL)];
        *(f32*)(p + 0x98) = lo2 + (hi2 - lo2) * (lbl_805FE574 * (f32)RandomU32());
    } else {
        *(u8*)(p + 0x90) = 0;
        *(f32*)(p + 0x98) = lbl_805FE580;
    }
    (*(VFnF1*)(*(u8**)(p + 0x30F4) + 0x1C))(p + 0x3020, lbl_805FE558 * lbl_80347290[Experiment_GetGrade(NULL)]);
    pos[0] = lbl_805FE558;
    pos[1] = lbl_805FE594;
    pos[2] = lbl_805FE558;
    ClipRingPoint(off, p + 0x3020);
    pos[0] = pos[0] + off[0];
    pos[1] = pos[1] + off[1];
    pos[2] = pos[2] + off[2];
    u8* camObj = *(u8**)(gScriptCtx + 4);
    (*(VFn2*)(*(u8**)camObj + 0x2C))(camObj, (u8*)pos, (u8*)off);
    camObj = *(u8**)(gScriptCtx + 4);
    (*(VFn1*)(*(u8**)camObj + 0x1C))(camObj, (u8*)pos);
    u8* other = *(u8**)(gScriptCtx + 8);
    (*(VFnF1*)(*(u8**)other + 0x98))(other, lbl_805FE558);
    Stitching_Flicker_Update(p + 0x90, lbl_805FE558);
    u8* entry = (u8*)Stitching_FindCamera();
    quat[2] = lbl_805FE558;
    quat[1] = lbl_805FE558;
    quat[0] = lbl_805FE558;
    quat[3] = lbl_805FE598;
    axis[2] = lbl_805FE558;
    axis[0] = lbl_805FE558;
    axis[1] = lbl_805FE598;
    fn_80146180(quat, (const Vec3*)axis, *(f32*)(p + 0xA0));
    *(f32*)(entry + 0x58) = pos[0];
    *(f32*)(entry + 0x5C) = pos[1];
    *(f32*)(entry + 0x60) = pos[2];
    *(f32*)(entry + 0x64) = quat[0];
    *(f32*)(entry + 0x68) = quat[1];
    *(f32*)(entry + 0x6C) = quat[2];
    *(f32*)(entry + 0x70) = quat[3];
}

// 0x800CEB8C
// Sets up the camera/helper object for a level: resets the entry found by Stitching_FindCamera, rolls the
// random orbit parameters (+0x90 flag, +0x94 spin speed, +0x98 distance), positions the camera
// from the helper at arg0+0x3020 and stores the resulting position/orientation back.
void Stitching_SetupCamera(u8* arg0) {
    u8* cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnObjInt*)(*(u8**)cam + 0x50))(cam, 0);
    (*(VFnObjInt*)(*(u8**)cam + 0xC))(cam, 6);

    u8* entry = (u8*)Stitching_FindCamera();
    Stitching_Camera_Reset(entry);

    f32 zero = lbl_805FE558;
    f32 one = lbl_805FE598;
    Quat q;
    q.x = zero;
    q.y = zero;
    q.z = zero;
    q.w = one;
    Vec3 axis;
    axis.x = zero;
    axis.y = one;
    axis.z = zero;
    fn_80146180(&q, &axis, zero);
    *(f32*)(entry + 0x58) = zero;
    *(f32*)(entry + 0x5C) = zero;
    *(f32*)(entry + 0x60) = zero;
    *(f32*)(entry + 0x64) = q.x;
    *(f32*)(entry + 0x68) = q.y;
    *(f32*)(entry + 0x6C) = q.z;
    *(f32*)(entry + 0x70) = q.w;

    *(f32*)(arg0 + 0xA0) = lbl_805FE558;
    *(f32*)(arg0 + 0x9C) = lbl_805FE558;

    // Experiment_GetGrade gets leftover register contents as its argument; pass 0.
    if (lbl_803472A0[Experiment_GetGrade(NULL)] != 0) {
        *(u8*)(arg0 + 0x90) = 1;
        f32 a = lbl_803472C0[Experiment_GetGrade(NULL)];
        f32 b = lbl_803472B0[Experiment_GetGrade(NULL)];
        f32 r = lbl_805FE574 * (f32)RandomU32();
        *(f32*)(arg0 + 0x94) = lbl_805FE578 * (b + (a - b) * r);
        if (RandomU32() & 1) {
            *(f32*)(arg0 + 0x94) = *(f32*)(arg0 + 0x94) * lbl_805FE57C;
        }
        f32 c = lbl_803472E0[Experiment_GetGrade(NULL)];
        f32 d = lbl_803472D0[Experiment_GetGrade(NULL)];
        f32 r2 = lbl_805FE574 * (f32)RandomU32();
        *(f32*)(arg0 + 0x98) = d + (c - d) * r2;
    } else {
        *(u8*)(arg0 + 0x90) = 0;
        *(f32*)(arg0 + 0x98) = lbl_805FE580;
    }

    u8* helper = arg0 + 0x3020;
    u8* helperVt = *(u8**)(arg0 + 0x30F4);   // vtable of the embedded helper object
    f32 scale = lbl_805FE558 * lbl_80347290[Experiment_GetGrade(NULL)];
    (*(VFnObjFloat*)(helperVt + 0x1C))(helper, scale);

    f32 look[3];
    look[0] = lbl_805FE558;
    look[1] = lbl_805FE594;
    look[2] = lbl_805FE558;
    f32 off[3];
    ClipRingPoint(off, helper);
    look[0] = look[0] + off[0];
    look[1] = look[1] + off[1];
    look[2] = look[2] + off[2];

    cam = *(u8**)(gScriptCtx + 0x4);
    (*(VFnObjVec2*)(*(u8**)cam + 0x2C))(cam, look, off);
    (*(VFnObjVec*)(*(u8**)cam + 0x1C))(cam, look);
    u8* cam2 = *(u8**)(gScriptCtx + 0x8);
    (*(VFnObjFloat*)(*(u8**)cam2 + 0x98))(cam2, lbl_805FE558);

    Stitching_Flicker_Update(arg0 + 0x90, lbl_805FE558);

    u8* entry2 = (u8*)Stitching_FindCamera();
    Quat q2;
    q2.x = lbl_805FE558;
    q2.y = lbl_805FE558;
    q2.z = lbl_805FE558;
    q2.w = lbl_805FE598;
    Vec3 axis2;
    axis2.x = lbl_805FE558;
    axis2.y = lbl_805FE598;
    axis2.z = lbl_805FE558;
    fn_80146180(&q2, &axis2, *(f32*)(arg0 + 0xA0));
    *(f32*)(entry2 + 0x58) = look[0];
    *(f32*)(entry2 + 0x5C) = look[1];
    *(f32*)(entry2 + 0x60) = look[2];
    *(f32*)(entry2 + 0x64) = q2.x;
    *(f32*)(entry2 + 0x68) = q2.y;
    *(f32*)(entry2 + 0x6C) = q2.z;
    *(f32*)(entry2 + 0x70) = q2.w;
    cam2 = *(u8**)(gScriptCtx + 0x8);
    (*(VFnObjFloat*)(*(u8**)cam2 + 0x98))(cam2, lbl_805FE558);
}

// 0x800CEF88
// Per-frame update of the camera orbit state: positions the follow target from the camera
// object's vtable, records the pose in the camera record, and fires the game-flow signals when
// the view has settled or the timer ran out.
void Stitching_UpdateGame(u8* arg0, f32 farg0) {
    f32 a[3];       // sp8
    f32 b[3];       // sp14
    f32 quat[4];    // sp20
    f32 axis[3];    // sp30

    u8* vt = *(u8**)(arg0 + 0x30F4);
    (*(void (**)(u8*, f32))(vt + 0x1C))(arg0 + 0x3020, farg0 * lbl_80347290[Experiment_GetGrade(0)]);
    a[0] = 0.0f;
    a[1] = -70.0f;
    a[2] = 0.0f;
    ClipRingPoint(b, arg0 + 0x3020);
    f32 ax = a[0] + b[0];
    f32 ay = a[1] + b[1];
    f32 az = a[2] + b[2];
    a[0] = ax;
    a[1] = ay;
    a[2] = az;
    u8* g = gScriptCtx;
    u8* o4 = *(u8**)(g + 0x4);
    (*(void (**)(u8*, f32*, f32*))(*(u8**)o4 + 0x2C))(o4, a, b);
    (*(void (**)(u8*, f32*))(*(u8**)o4 + 0x1C))(o4, a);
    u8* o8 = *(u8**)(g + 0x8);
    (*(void (**)(u8*, f32))(*(u8**)o8 + 0x98))(o8, 0.0f);
    Stitching_Flicker_Update(arg0 + 0x90, farg0);
    u8* rec = (u8*)Stitching_FindCamera();
    quat[0] = 0.0f;
    quat[1] = 0.0f;
    quat[2] = 0.0f;
    quat[3] = 1.0f;
    axis[0] = 0.0f;
    axis[1] = 1.0f;
    axis[2] = 0.0f;
    fn_80146180(quat, (const Vec3*)axis, *(f32*)(arg0 + 0xA0));
    *(f32*)(rec + 0x58) = a[0];
    *(f32*)(rec + 0x5C) = a[1];
    *(f32*)(rec + 0x60) = a[2];
    *(f32*)(rec + 0x64) = quat[0];
    *(f32*)(rec + 0x68) = quat[1];
    *(f32*)(rec + 0x6C) = quat[2];
    *(f32*)(rec + 0x70) = quat[3];
    f32 angle = *(f32*)(arg0 + 0xA0);
    // Note: the asm passes the leftover r3 (return of fn_80146180) to Experiment_GetGrade, which ignores it.
    Stitching_UpdateObjects(arg0, farg0, angle);
    f32 t = Stitching_Score_GetMeterRatio(arg0 + 0xF4);
    FloatStoreClamped(arg0, t);
    f32 h = TrackRing_GetTotalLength(arg0 + 0x3020);
    f32 d = (*(f32 (**)(u8*))(*(u8**)(arg0 + 0x30F4) + 0x20))(arg0 + 0x3020) - h;
    bool settled = false;
    if (d > -0.0001f && d < 0.0001f) settled = true;
    if (settled) GameFlowSignal((s32)0xC608C842, 0, 0);  // won
    if (Stitching_Score_GetMeterRatio(arg0 + 0xF4) <= 0.0f) GameFlowSignal(0x117741C3, 0, 0);  // out of time
}

// 0x800CF2F8
// Per-frame step of a camera-attached effect: pushes the scale/offset through the vtable of the
// block at +0x3020, moves the level objects (gScriptCtx +4/+8), sets the effect record's position
// (+0x58) and rotation (+0x64), advances the timer at +0x8C and signals the game flow after 0.2 s.
void Stitching_UpdateSuccess(u8* arg0, f32 dt) {
    typedef void (*VFnF)(void* self, f32 v);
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
    ClipRingPoint(off, (u8*)blk);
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

// 0x800CF50C
// Updates the scene node's transform from a ray-selected offset and posts a flow signal when the
// accumulated value at +0x8C drops below 0.5.
void Stitching_UpdateFailure(u8* arg0, f32 farg0) {
    f32 v[3];     // sp8
    f32 d[3];     // sp14
    f32 q[4];     // sp20
    f32 ax[3];    // sp30
    u8* obj;
    u8* obj2;
    u8* st;

    s32 idx = Experiment_GetGrade(arg0);
    u8* vt = *(u8**)(arg0 + 0x30F4);
    (*(Fn_Pfv*)(vt + 0x1C))(arg0 + 0x3020, lbl_80347290, farg0 * lbl_80347290[idx]);
    v[0] = lbl_805FE558;
    v[1] = lbl_805FE594;
    v[2] = lbl_805FE558;
    ClipRingPoint(d, arg0 + 0x3020);
    v[0] = v[0] + d[0];
    v[1] = v[1] + d[1];
    v[2] = v[2] + d[2];

    obj = *(u8**)(gScriptCtx + 0x4);
    (*(Fn_OPP*)(*(u8**)obj + 0x2C))(obj, v, d);
    (*(Fn_OP*)(*(u8**)obj + 0x1C))(obj, v);
    obj2 = *(u8**)(gScriptCtx + 0x8);
    (*(Fn_Of*)(*(u8**)obj2 + 0x98))(obj2, lbl_805FE558);

    Stitching_Flicker_Update(arg0 + 0x90, farg0);
    st = (u8*)Stitching_FindCamera(); /* r3 (arg0) is unused by the callee */

    q[0] = lbl_805FE558;
    q[1] = lbl_805FE558;
    q[2] = lbl_805FE558;
    q[3] = lbl_805FE598;
    ax[0] = lbl_805FE558;
    ax[1] = lbl_805FE598;
    ax[2] = lbl_805FE558;
    fn_80146180(q, (const Vec3*)ax, *(f32*)(arg0 + 0xA0));

    *(f32*)(st + 0x58) = v[0];
    *(f32*)(st + 0x5C) = v[1];
    *(f32*)(st + 0x60) = v[2];
    *(f32*)(st + 0x64) = q[0];
    *(f32*)(st + 0x68) = q[1];
    *(f32*)(st + 0x6C) = q[2];
    *(f32*)(st + 0x70) = q[3];

    f32 acc = *(f32*)(arg0 + 0x8C) + farg0;
    *(f32*)(arg0 + 0x8C) = acc;
    if (acc < lbl_805FE5A8) {
        GameFlowSignal((s32)0x88C6E941u, 0, 0);
    }
}
}

extern "C" {
extern u32 lbl_805F8C78[];       // 0x805F8C78 (two tags: [0] at 805F8C78, [1] at 805F8C7C)

extern u32 lbl_805F8C80[];       // 0x805F8C80 (two tags: [0] at 805F8C80, [1] at 805F8C84)
}

extern "C++" f32    lbl_803473F0[];      // 0x803473F0 (f32 table indexed by Experiment_GetGrade)

extern "C++" f32    lbl_805FE47C;        // 0x805FE47C (lower clamp)

extern "C++" f32    lbl_805FE488;        // 0x805FE488 (upper clamp)

extern "C" {
extern u8 lbl_80347440[];

u8* StitchingTileSetPool_PickKind(u8* p, u8* q, s32 limit);                   // 0x800CD7D8

void  Stitching_Tile_RemoveItem(u8* p, u8* item);                     // 0x800C9500

extern u8 lbl_805F8C88[];                                  // word compared by fn_800CD744

extern f32 lbl_80347370[];                                 // float table

extern f32 lbl_80347360[];                                 // float table

extern f32 lbl_805FE400;

extern f32 lbl_805FE404;

extern f64 lbl_805FE408;

extern f32 lbl_805FE440;

extern f32 lbl_805FE444;

// Ring-buffer slot check used by Stitching_Objects_FindNearestTile: is `idx` inside the occupied span [S+8, S+0xC]
// (wrapping at the capacity S+0x10)?
static BOOL RingIndexValid(u8* s, s32 idx) {
    s32 cap = *(s32*)(s + 0x10);
    if (idx < 0 || !(idx < cap)) return FALSE;
    s32 lo = *(s32*)(s + 0x8);
    s32 hi = *(s32*)(s + 0xC);
    s32 x = idx;
    if (hi < lo) {
        if (idx <= hi) x = idx + cap;
        hi += cap;
    }
    return lo <= x && x <= hi;
}
}

// Chain-update helper shared by Stitching_TileGrid_WrapToPosX / Stitching_TileGrid_WrapToNegX / Stitching_TileGrid_WrapToPosZ / Stitching_TileGrid_WrapToNegZ:
// writes the new position into the object's transform (+0x4) and sets the four flag bits.
static void chain_apply_pos(u8* p, f32 x, f32 y, f32 z) {
    u8* sub = *(u8**)(p + 0x4);
    *(f32*)(sub + 0x0) = x;
    *(f32*)(sub + 0x4) = y;
    *(f32*)(sub + 0x8) = z;
    *(s32*)(sub + 0x20) |= 0x8000;
    *(s32*)(sub + 0x20) |= 0x10000000;
    *(s32*)(sub + 0x20) |= 0x4000;
    *(s32*)(sub + 0x20) |= 0x10000000;
}

extern "C" {
// 0x800C5FC8
void fn_800C5FC8(u8* arg0) {
    s32 idx1;
    s32 idx2;
    s32 idx3;
    u32 rnd;
    f32 hi;
    f32 lo;
    f32 s;
    f32 t;
    f32 v;
    f32 tab;
    union {
        u64 u;
        f64 d;
    } cvt;

    *(u32*)(arg0 + 0x15C) = *(u32*)(arg0 + 0x15C) | 0x600000;
    idx1 = Experiment_GetGrade(arg0);
    hi = lbl_80347370[idx1];
    idx2 = Experiment_GetGrade((void*)(uintptr_t)idx1);
    lo = lbl_80347360[idx2];
    rnd = RandomU32();
    cvt.u = 0x4330000000000000ULL | (u64)rnd;
    t = (f32)(cvt.d - lbl_805FE408);
    s = lbl_805FE404 * t;
    *(f32*)(arg0 + 0x264) = lo + (hi - lo) * s;

    idx3 = Experiment_GetGrade((void*)(uintptr_t)rnd);
    tab = lbl_80347290[idx3];
    v = *(f32*)(arg0 + 0x264);
    if (!(v > tab)) {
        v = tab;
    }
    *(f32*)(arg0 + 0x264) = v;
    *(f32*)(arg0 + 0x26C) = lbl_805FE400;
    *(f32*)(arg0 + 0x270) = lbl_805FE400;
    *(f32*)(arg0 + 0x274) = lbl_805FE400;
}
}

// 0x800C69DC
extern "C" void Stitching_Bug_Deactivate(u8* a3) {
    *(u32*)(a3 + 616) = -1;
    EventSend(gEventMgr, a3, (void*)0, 0x2244D1AE, 0, 0, 0, 0);
}

// 0x800C6A0C
extern "C" void fn_800C6A0C(u8* a3, u8* a4) {
    f32 x = *(f32*)a4;
    f32 z = *(f32*)(a4 + 0x8);
    f32 y = *(f32*)(a3 + 0xCC);
    *(f32*)(a3 + 0x26C) = x;
    *(f32*)(a3 + 0x274) = z;
    *(f32*)(a3 + 0x270) = y;
}

// 0x800C6A28
extern "C" void Stitching_Bug_OnStapled(u8* a3) {
    *(u32*)(a3 + 616) = 4;
    EventSend(gEventMgr, a3, (void*)0, 0xFC4C54FE, 0, 0, 0, 0);
}

extern "C" {
// 0x800C6C88
void fn_800C6C88(u8* obj) {
    *(s32*)(obj + 0x0) = 0;
    *(s32*)(obj + 0x4) = 0;
    *(s32*)(obj + 0x8) = 0;
    *(s32*)(obj + 0xC) = 0;
    *(s32*)(obj + 0x10) = 0;
}

// 0x800C6CE4
void Stitching_Item_InitBug(u8* arg0, u8* arg1, u8* arg2) {
    u8* t;

    *(u8**)(arg0 + 0x0) = arg1;
    *(u8**)(arg0 + 0x4) = arg2;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 2;
    *(s32*)(arg0 + 0x10) = 1;

    t = *(u8**)(arg2 + 0x4);
    *(f32*)(t + 0x0) = *(f32*)(arg2 + 0xC8) + lbl_805FE440;
    *(f32*)(t + 0x4) = *(f32*)(arg2 + 0xCC) + lbl_805FE444;
    *(f32*)(t + 0x8) = *(f32*)(arg2 + 0xD0) + lbl_805FE440;

    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x8000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x4000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
}

// 0x800C6D98
void Stitching_Item_InitGuide(u8* arg0, u8* arg1, u8* arg2) {
    u8* t;

    *(u8**)(arg0 + 0x0) = arg1;
    *(u8**)(arg0 + 0x4) = arg2;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 1;
    *(s32*)(arg0 + 0x10) = 1;

    t = *(u8**)(arg2 + 0x4);
    *(f32*)(t + 0x0) = *(f32*)(arg2 + 0xC8) + lbl_805FE440;
    *(f32*)(t + 0x4) = *(f32*)(arg2 + 0xCC) + lbl_805FE444;
    *(f32*)(t + 0x8) = *(f32*)(arg2 + 0xD0) + lbl_805FE440;

    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x8000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x4000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
}

// 0x800C6E48
void fn_800C6E48(u8* arg0, u8* arg1, u8* arg2) {
    u8* t;

    *(u8**)(arg0 + 0x0) = arg1;
    *(u8**)(arg0 + 0x4) = arg2;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 3;
    *(s32*)(arg0 + 0x10) = 1;

    t = *(u8**)(arg2 + 0x4);
    *(f32*)(t + 0x0) = *(f32*)(arg2 + 0xC8) + lbl_805FE440;
    *(f32*)(t + 0x4) = *(f32*)(arg2 + 0xCC) + lbl_805FE444;
    *(f32*)(t + 0x8) = *(f32*)(arg2 + 0xD0) + lbl_805FE440;

    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x8000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x4000;
    *(u32*)(t + 0x20) = *(u32*)(t + 0x20) | 0x10000000;
}
}

// 0x800C6EFC
extern "C" void Stitching_Item_Clear(u8* a3) {
    *(u32*)(a3 + 0x0) = 0;
    *(u32*)(a3 + 0x4) = 0;
    *(u32*)(a3 + 0x8) = 0;
    *(u32*)(a3 + 0xC) = 0;
    *(u32*)(a3 + 0x10) = 0;
}

extern "C" {
// 0x800C719C
// Mode 2: set state 4 and call Stitching_Bug_OnStapled on the sub-object. Mode 1: if the item at +0x8 is
// set, hand it over (as Stitching_Item_ReturnToPool does, with the sub-object placed 100 below its anchor).
void Stitching_Item_OnStapled(u8* arg0) {
    s32 mode = *(s32*)(arg0 + 0xC);
    if (mode == 2) {
        *(s32*)(arg0 + 0x10) = 4;
        Stitching_Bug_OnStapled(*(u8**)(arg0 + 0x4));
    } else if (mode == 1) {
        u8* item = *(u8**)(arg0 + 0x8);
        if (item != NULL) {
            *(u8**)(arg0 + 0x8) = NULL;
            Stitching_Tile_RemoveItem(item, arg0);
            *(s32*)(arg0 + 0x10) = 1;
            u8* sub = *(u8**)(arg0 + 0x4);
            f32 x = *(f32*)(sub + 0xC8) + 0.0f;
            f32 y = *(f32*)(sub + 0xCC) + -100.0f;
            f32 z = *(f32*)(sub + 0xD0) + 0.0f;
            u8* inner = *(u8**)(sub + 0x4);
            *(f32*)(inner + 0x0) = x;
            *(f32*)(inner + 0x4) = y;
            *(f32*)(inner + 0x8) = z;
            inner = *(u8**)(sub + 0x4);
            *(u32*)(inner + 0x20) |= 0x1000C000u;
            if (*(s32*)(arg0 + 0xC) == 2) {
                Stitching_Bug_Deactivate(*(u8**)(arg0 + 0x4));
            }
        }
    }
}

// 0x800C72C4
// If the item at +0x8 is set, clears it, passes it with this object to Stitching_Tile_RemoveItem, sets
// the flag at +0x10, places the sub-object at (sub+0xC8, sub+0xCC - 100, sub+0xD0) and sets
// its flag bits (0x1000C000). Then calls Stitching_Bug_Deactivate if the mode at +0xC is 2.
void Stitching_Item_ReturnToPool(u8* arg0, u8* arg1) {  // arg1 is passed by callers but unused by the asm
    u8* item = *(u8**)(arg0 + 0x8);
    if (item != NULL) {
        *(u8**)(arg0 + 0x8) = NULL;
        Stitching_Tile_RemoveItem(item, arg0);
        *(s32*)(arg0 + 0x10) = 1;
        u8* sub = *(u8**)(arg0 + 0x4);
        f32 x = *(f32*)(sub + 0xC8) + 0.0f;
        f32 y = *(f32*)(sub + 0xCC) + -100.0f;
        f32 z = *(f32*)(sub + 0xD0) + 0.0f;
        u8* inner = *(u8**)(sub + 0x4);
        *(f32*)(inner + 0x0) = x;
        *(f32*)(inner + 0x4) = y;
        *(f32*)(inner + 0x8) = z;
        inner = *(u8**)(sub + 0x4);
        *(u32*)(inner + 0x20) |= 0x1000C000u;
        if (*(s32*)(arg0 + 0xC) == 2) {
            Stitching_Bug_Deactivate(*(u8**)(arg0 + 0x4));
        }
    }
}
}

// 0x800C73D0
extern "C" u8* StitchingItem_AsGuide(u8* a3) {
    if (*(s32*)(a3 + 0xC) == 1) {
        return *(u8**)(a3 + 0x4);
    }
    return 0;
}

extern "C" {
// 0x800C7C98
// Walks the ring buffer of object pointers in the block at +0x2F04 (+0x64) from its newest slot
// backwards to the oldest, and returns the object whose position (obj->+4) is nearest to pos.
u8* Stitching_Objects_FindNearestTile(u8* self, f32* pos) {
    u8* best = NULL;
    f32 bestDist = 0.0f;
    u8* s = *(u8**)(self + 0x2F04) + 0x64;
    if (s == NULL) return best;
    u8* item = NULL;
    if (*(s32*)(s + 0x8) >= 0 && *(s32*)(s + 0xC) >= 0) {
        s32 idx = *(s32*)(s + 0xC);
        u8** slot = RingIndexValid(s, idx) ? *(u8***)(s + 0x14) + idx : NULL;
        *(u8***)(s + 0x18) = slot;
        item = slot != NULL ? *slot : NULL;
    }
    while (item != NULL) {
        u8* p = *(u8**)(item + 4);
        f32 dx = pos[0] - *(f32*)(p + 0);
        f32 dy = pos[1] - *(f32*)(p + 4);
        f32 dz = pos[2] - *(f32*)(p + 8);
        f32 d = dz * dz + (dx * dx + dy * dy);
        if (best == NULL) {
            best = item;
            bestDist = d;
        } else if (d < bestDist) {
            best = item;
            bestDist = d;
        }
        u8** cur = *(u8***)(s + 0x18);
        if (cur == NULL) {
            item = NULL;
        } else {
            u8** base = *(u8***)(s + 0x14);
            s32 pos2 = (s32)(cur - base);
            u8** slot;
            if (pos2 == *(s32*)(s + 0x8)) {
                slot = NULL;
            } else {
                s32 prev = pos2 - 1;
                if (prev < 0) prev = *(s32*)(s + 0x10) - 1;
                slot = RingIndexValid(s, prev) ? base + prev : NULL;
            }
            *(u8***)(s + 0x18) = slot;
            item = slot != NULL ? *slot : NULL;
        }
    }
    return best;
}

// 0x800C82BC
void fn_800C82BC(void) {
}
}

// 0x800C8320
extern "C" void Stitching_Score_ClearStaple(u8* a3) {
    f32 v = lbl_805FE47C;
    *(f32*)(a3 + 0xC) = v;
    *(f32*)(a3 + 0x8) = v;
    *(f32*)(a3 + 0x4) = v;
}

extern "C" {
// 0x800C8900
// Adds delta times the table entry for Experiment_GetGrade(p) to the float at +0 and clamps the result
// to [lbl_805FE47C, lbl_805FE488].
void Stitching_Score_DrainForBug(u8* p, f32 delta) {
    f32 v = *(f32*)p + delta * lbl_803473F0[Experiment_GetGrade(p)];
    f32 out;
    if (v < lbl_805FE47C) {
        out = lbl_805FE47C;
    } else if (v > lbl_805FE488) {
        out = lbl_805FE488;
    } else {
        out = v;
    }
    *(f32*)p = out;
}
}

// 0x800C8A64
extern "C" f32 Stitching_Score_GetMeterRatio(u8* a3) {
    return *(f32*)a3 / lbl_805FE488;
}

// 0x800C9244
extern "C" u8* fn_800C9244(u8* a3) {
    return *(u8**)(a3 + 0x2A0);
}

// 0x800C9FB8
extern "C" f32 fn_800C9FB8(u8* a3) {
    return *(f32*)(a3 + 0x0);
}

// 0x800CA288
extern "C" f32 fn_800CA288(u8* a3) {
    return *(f32*)(a3 + 0x8);
}

// 0x800CA8F0
extern "C" void fn_800CA8F0(u8* a3) {
    *(u32*)(a3 + 0xC) = 0;
    *(u8*)(a3 + 0x10) = 0;
}

// 0x800CA900
extern "C" void fn_800CA900(u8* dst, u8* src) {
    f32 v0 = *(f32*)(src + 0x0);
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    *(f32*)(dst + 0x0) = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
}

// 0x800CA91C
extern "C" void fn_800CA91C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x0) = f1;
}

// 0x800CA924
extern "C" void fn_800CA924(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x8) = f1;
}

// 0x800CA92C
extern "C" void fn_800CA92C(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x4) = f1;
}

extern "C" {
// 0x800CA934
// Tail call to abs().
s32 fn_800CA934(s32 x) {
    return fn_80332EE0(x);
}
}

// 0x800CA98C
extern "C" void fn_800CA98C(u8* dst, u8* src) {
    f32 v0 = *(f32*)src;
    f32 v1 = *(f32*)(src + 0x4);
    f32 v2 = *(f32*)(src + 0x8);
    u32 w = *(u32*)(src + 0xC);
    *(f32*)dst = v0;
    *(f32*)(dst + 0x4) = v1;
    *(f32*)(dst + 0x8) = v2;
    *(u32*)(dst + 0xC) = w;
}

// 0x800CD014
extern "C" void fn_800CD014(void) {}

extern "C" {
// 0x800CD59C
// Returns 1 when the tag at +0x9C -> +8 equals one of the four tag words lbl_805F8C78[0..1] or
// lbl_805F8C80[0..1], else 0. A missing sub-object reads as tag 0.
s32 fn_800CD59C(u8* arg0) {
    u8* sub = *(u8**)(arg0 + 0x9C);
    u32 tag = 0;
    if (sub != 0) tag = *(u32*)(sub + 0x8);
    if (tag == lbl_805F8C78[0] || tag == lbl_805F8C78[1] ||
        tag == lbl_805F8C80[0] || tag == lbl_805F8C80[1]) {
        return 1;
    }
    return 0;
}

// 0x800CD6E0
// Returns 1 when the object's record at +0x9C has the tag of either of the two global tags, else 0.
s32 fn_800CD6E0(u8* arg0) {
    u8* rec = *(u8**)(arg0 + 0x9C);
    u32 tag = (rec != NULL) ? *(u32*)(rec + 0x8) : 0U;
    if (lbl_805F8C78[0] == tag) {
        return 1;
    }
    if (lbl_805F8C78[1] == tag) {
        return 1;
    }
    return 0;
}

// 0x800CD744
s32 fn_800CD744(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x9C);
    u32 v = 0;

    if (temp != NULL) {
        v = *(u32*)(temp + 0x8);
    }
    return (*(u32*)lbl_805F8C88 == v) ? 1 : 0;
}

// 0x800CD788
// Dispatch: if the table entry for p's index is above q's count, forwards to StitchingTileSetPool_PickKind; otherwise
// calls slot 0x18 of the object at p+0xc. UNCERTAIN: return type and slot signature are guessed.
s32 Stitching_TileGroups_PickNext(u8* p, u8* q) {
    s32 idx = *(s32*)(p + 0x14);
    s32 limit = *(s32*)(q + 0x8) - 1;
    if (limit < *(s32*)(lbl_80347440 + idx * 4)) return (s32)(intptr_t)StitchingTileSetPool_PickKind(p, q, limit); // lint:ok (returns a pointer in the original)
    return ((s32(*)(u8*, u8*, s32))(*(void**)(*(u8**)(p + 0xc) + 0x18)))(p, q, limit);
}

// 0x800CDEA0
// For each of 3 slots: walks the 3-entry chain (+0x34 sources), then the last entry
// attaches the root at +0x264 and writes the accumulated position to the root's transform.
void Stitching_TileGrid_WrapToPosX(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 4;
        u8* root = *(u8**)(base + 0x28);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 0; j < 3; j++) {
            u8* slot = base + j * 0xC;
            if (j != 2) {
                u8* src = *(u8**)(slot + 0x34);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax + *(f32*)(root + 0x264);
                ay = ay + lbl_805FE540;
                az = az + lbl_805FE540;
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CDFE0
// Mirror of Stitching_TileGrid_WrapToPosX: walks the chain backwards (+0x1C sources, root at +0x40) and subtracts.
void Stitching_TileGrid_WrapToNegX(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 4;
        u8* root = *(u8**)(base + 0x40);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 2; j >= 0; j--) {
            u8* slot = base + j * 0xC;
            if (j != 0) {
                u8* src = *(u8**)(slot + 0x1C);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax - *(f32*)(root + 0x264);
                ay = ay - lbl_805FE540;
                az = az - lbl_805FE540;
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CE124
// Same chain walk as Stitching_TileGrid_WrapToPosX with the root taken from +0x28 and the Z term from +0x26C.
void Stitching_TileGrid_WrapToPosZ(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 0xC;
        u8* root = *(u8**)(base + 0x28);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 0; j < 3; j++) {
            u8* slot = base + j * 4;
            if (j != 2) {
                u8* src = *(u8**)(slot + 0x2C);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax + lbl_805FE540;
                ay = ay + lbl_805FE540;
                az = az + *(f32*)(root + 0x26C);
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CE258
// Reverse-order chain walk (sources at +0x24, root at +0x30) subtracting the Z term from +0x26C.
void Stitching_TileGrid_WrapToNegZ(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 0xC;
        u8* root = *(u8**)(base + 0x30);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 2; j >= 0; j--) {
            u8* slot = base + j * 4;
            if (j != 0) {
                u8* src = *(u8**)(slot + 0x24);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax - lbl_805FE540;
                ay = ay - lbl_805FE540;
                az = az - *(f32*)(root + 0x26C);
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}
}

// Clears a byte of the second object in the table at gScriptCtx and returns that object.
// 0x800D01C0
extern "C" u8* fn_800D01C0(void) {
    u8* o = *(u8**)(gScriptCtx + 4);
    o[0xFC] = 0;
    return o;
}

extern "C" {
extern s32 lbl_803C6E78;

extern s32 lbl_803C6E98;

extern f32 lbl_805FE424;

extern f32 lbl_805FE46C;

extern f32 lbl_803C6EB8[];  // 0x803C6EB8 (3-float vector)

extern f32 lbl_803C6EC8[];  // 0x803C6EC8 (3-float vector)
}

extern "C" {
// 0x800C6C68
void fn_800C6C68(void) {
    *(f32*)((u8*)&lbl_803C6E78 + 0x0) = lbl_805FE400;
    *(f32*)((u8*)&lbl_803C6E78 + 0x4) = lbl_805FE424;
    *(f32*)((u8*)&lbl_803C6E78 + 0x8) = lbl_805FE400;
}

// 0x800C829C
void fn_800C829C(void) {
    *(f32*)((u8*)&lbl_803C6E98 + 0x0) = lbl_805FE46C;
    *(f32*)((u8*)&lbl_803C6E98 + 0x4) = lbl_805FE468;
    *(f32*)((u8*)&lbl_803C6E98 + 0x8) = lbl_805FE46C;
}

// 0x800CC0E8
// Resets the default vector lbl_803C6EB8.
void fn_800CC0E8(void) {
    lbl_803C6EB8[0] = lbl_805FE4B8;
    lbl_803C6EB8[1] = lbl_805FE4BC;
    lbl_803C6EB8[2] = lbl_805FE4B8;
}

// 0x800CD41C
// Resets the default vector lbl_803C6EC8.
void fn_800CD41C(void) {
    lbl_803C6EC8[0] = lbl_805FE510;
    lbl_803C6EC8[1] = lbl_805FE514;
    lbl_803C6EC8[2] = lbl_805FE510;
}

// 0x801CA004
// Builds an orientation from the direction vector v (normalised; the up vector (0,0,1), or (0,1,0) when
// v is parallel to it): right = dir x up, up' = right x dir. Then stores the offset (right, dir, up')
// applied to the descriptor's vector at descriptor(+0x5C)+0x1BC into obj+0x30..0x3C (w = 0).
void ParticleEmitter_SetDirection(u8* obj, const f32* v) {
    f32 vx = v[0], vy = v[1], vz = v[2];
    f32 n2 = vz * vz + (vx * vx + vy * vy);
    f32 ux = 0.0f, uy = 0.0f, uz = 1.0f;
    f32 nx, ny, nz;
    if (n2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(n2);
        nx = vx * inv;
        ny = vy * inv;
        nz = vz * inv;
    }
    f32 d = (uz * nz) + ((ux * nx) + (uy * ny));
    f32 t = fabsf(d) - 1.0f;
    if (t > -0.0001f && t < 0.0001f) {
        ux = 0.0f;
        uy = 1.0f;
        uz = 0.0f;
    }
    u8* desc = *(u8**)(obj + 0x5C);
    f32 p1 = *(f32*)(desc + 0x1C0);
    f32 p0 = *(f32*)(desc + 0x1BC);
    f32 p2 = *(f32*)(desc + 0x1C4);
    f32 a1 = ny * uz - nz * uy;     // right
    f32 a2 = nz * ux - nx * uz;
    f32 a3 = nx * uy - ny * ux;
    f32 u1 = a2 * nz - a3 * ny;     // corrected up
    f32 u2 = a3 * nx - a1 * nz;
    f32 u3 = a1 * ny - a2 * nx;
    f32 o0 = 0.0f + (u1 * p2 + (a1 * p0 + nx * p1));
    f32 o1 = 0.0f + (u2 * p2 + (a2 * p0 + ny * p1));
    f32 o2 = 0.0f + (u3 * p2 + (a3 * p0 + nz * p1));
    *(f32*)(obj + 0x30) = o0;
    *(f32*)(obj + 0x34) = o1;
    *(f32*)(obj + 0x38) = o2;
    *(f32*)(obj + 0x3C) = 0.0f;
}
}
