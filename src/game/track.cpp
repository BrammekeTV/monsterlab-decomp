#include <math.h>
#include "types.h"
#include <stdint.h>
#include "game/clip_ring.h"
#include "engine/math.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*  MemAllocDefault(u32 size);                                     // 0x801D4650

void*  MemAllocSmall(u32 size);                                       // 0x801D41CC

u32    RandomU32(void);                                               // 0x80143460

void   operator_delete(void* p);                                      // 0x801D426C

u8*    Experiment_ApplyLevelCamera(void);                                             // 0x80073454 (returns the camera/frustum block; planes at +0xC0)

s32    AttachedEffects_FindRecord(u8* p, u32 hash);                                  // 0x801EC880

extern u8  gWorldState[];       // 0x803E6D00

extern "C++" s32 gZoneResourceSize;   // 0x805FB94C
}

// "Start" / "end" node hashes.
static const u32 kHashStart = 0x682D973Fu;  // "Start"

static const u32 kHashEnd   = 0x965B713Bu;  // "end"

extern "C" {
u8*   SegmentRing_Fill(u8* p, u8* src);                                // 0x8010B5A0

}

extern u8  gExWorldTrackVtable[];          // 0x8035EE00 (vtable)

extern "C" {
typedef u8* (*VCallRetPtr)(u8* self);

typedef void (*VCallThis)(u8* self);

typedef void (*VCallThisInt)(u8* self, s32 a);

typedef f32 (*VCallRetF32)(u8* self);
}

extern f32 lbl_805FE390;

extern f32 lbl_805FE3B0;

extern f32 lbl_805FE3B4;

extern f32 lbl_805FE3D8;

// Virtual / slot calls: `(*(Fn*)(*(u8**)obj + OFF))(obj, ...)`, or the object-field form used
// where the asm loads the slot base straight from a field (no extra dereference).
typedef f32  (*VFnF32)(u8*);

extern "C" {
void  QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);              // 0x80145EE8

void  fn_8014474C(u8* src, f32* out);                                         // 0x8014474C

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);                           // 0x80145F9C
}

struct ScopedLock { u8 pad[4]; };                                   // as in props.cpp

extern "C" {
void  ScopedLockCtor(ScopedLock* l);                                // 0x801F5384

void  ScopedLockDtor(ScopedLock* l, s32 flags);
}

typedef f32  (*FnF0)(u8* self);                 // virtual returning f32 (slot +0xD0: clip length)

typedef void (*FnClipSample)(u8* out, u8* clip, f32 t);  // virtual slot +0xD8

extern "C" {
f32   sinf(f32 x);                                          // 0x8033F0A4 (MSL)

extern f32 lbl_805FE3DC;            // 0x805FE3DC (pi/2)

extern f32 lbl_805FE3E4;            // 0x805FE3E4 (-epsilon)

extern f32 lbl_805FE3E8;            // 0x805FE3E8 (+epsilon)
}

typedef void (*FnV0)(u8* self);

typedef s32  (*FnHook)(u8* self, u8* first);

typedef void (*FnUpdate)(u8* self, f32 dt);

extern "C" {
f64   fn_8033F1F4(f64 x);                                   // 0x8033F1F4 (MSL acos)

extern f32 lbl_805FE3B8;            // 0x805FE3B8 (-1.0)

extern f32 lbl_805FE3BC;            // 0x805FE3BC (0.0001)

extern f32 lbl_805FE3C0;            // 0x805FE3C0 (-0.0001)
}

typedef void (*VFn0)(u8* self);

typedef f32 (*VFnF)(u8* self);

typedef void (*VFn1)(u8* self, u8* a);

typedef void (*VFnInt)(u8* self, s32 a);

extern "C" {
void EntitySyncTransform(void* entity, int a);                                                  // 0x801B4F4C

void QuatFromMtx(Quat* out, const f32 m[12]);                                                   // 0x801456E4

void Quat_GetMatrixAxis(f32* out, u8* quat);                                                           // 0x801455E0

void fn_800C176C(f32* out, u8* obj);                                                            // 0x800C176C

void AttachedEffects_Update(u8* a, u8* b);                                                                 // 0x801EC080
}

typedef f32 (*DurFn)(u8*);

typedef void (*EvalFn)(f32*, u8*, f32);

typedef f32 (*RootDurFn)(u8*);

// Slot 0xD8 writes the quaternion through r3 (LineTrackPiece_GetRotation is void (out, obj, t)); a by-value return
// type here would make the caller read the result through eax, which the callee leaves unset.
typedef void (*QuatEvalFn)(Quat* out, u8*, f32);

typedef s32 (*Fn2)(u8*, u8*);

extern "C" {
void   BufferFree(void* p);                                               // 0x801D4980
}

extern u8 gExWorldTileSetPoolVtable[];

// Returns 1 if the point lies in front of any of the six planes (normal xyz, distance w; 0x10 bytes each).
static s32 PointOutsideAnyPlane(u8* planes, const f32* p) {
    f32 x = p[0];
    f32 y = p[1];
    f32 z = p[2];
    s32 n = 6;
    do {
        if (x * *(f32*)(planes + 0x0) + y * *(f32*)(planes + 0x4) + z * *(f32*)(planes + 0x8) > *(f32*)(planes + 0xC)) {
            return 1;
        }
        planes += 0x10;
        n--;
    } while (n != 0);
    return 0;
}

// Marks a scene object's transform dirty (four flag ORs at +0x20, as the original emits them).
static inline void XformTouch(u8* xf) {
    *(u32*)(xf + 0x20) |= 0x8000;
    *(u32*)(xf + 0x20) |= 0x10000000;
    *(u32*)(xf + 0x20) |= 0x4000;
    *(u32*)(xf + 0x20) |= 0x10000000;
}

// Sort key of an object in the list at +0xC of TrackRing_AttachSorted's owner.
static inline f32 SortKey(u8* o) {
    return *(f32*)(o + 0x264);
}

// Clip ring of an animation player: head (+0x6C), tail (+0x70), capacity (+0x74), slot array
// (+0x78), current slot (+0x7C). A slot is only valid when its index lies within head..tail
// (wrapping around the capacity).
static u8** RingSlot(u8* r, s32 idx) {
    s32 head = *(s32*)(r + 0x6C);
    s32 tail = *(s32*)(r + 0x70);
    s32 cap  = *(s32*)(r + 0x74);
    if (idx < 0 || idx >= cap) {
        return NULL;
    }
    s32 lo = idx;
    s32 hi = tail;
    if (tail < head) {
        if (idx <= tail) {
            lo = idx + cap;
        }
        hi = tail + cap;
    }
    if (head > lo || lo > hi) {
        return NULL;
    }
    return *(u8***)(r + 0x78) + idx;
}

// Points the current slot at the tail clip (when the ring is not empty) and returns that clip.
static u8* RingFirst(u8* r) {
    if (*(s32*)(r + 0x6C) >= 0 && *(s32*)(r + 0x70) >= 0) {
        u8** s = RingSlot(r, *(s32*)(r + 0x70));
        *(u8***)(r + 0x7C) = s;
        if (s != NULL) {
            return *s;
        }
    }
    return NULL;
}

// The clip at the head (+0x6C), the one added last.
static u8* RingHead(u8* r) {
    if (*(s32*)(r + 0x6C) >= 0 && *(s32*)(r + 0x70) >= 0) {
        u8** s = RingSlot(r, *(s32*)(r + 0x6C));
        *(u8***)(r + 0x7C) = s;
        if (s != NULL) {
            return *s;
        }
    }
    return NULL;
}

// Steps the current slot one clip back towards the head and returns that clip (NULL at the head).
static u8* RingNext(u8* r) {
    u8** it = *(u8***)(r + 0x7C);
    if (it == NULL) {
        return NULL;
    }
    u8** base = *(u8***)(r + 0x78);
    s32 head = *(s32*)(r + 0x6C);
    s32 cur = (s32)(it - base);
    u8** ns;
    if (cur == head) {
        ns = NULL;
    } else {
        s32 idx = cur - 1;
        if (idx < 0) {
            idx = *(s32*)(r + 0x74) - 1;
        }
        ns = RingSlot(r, idx);
    }
    *(u8***)(r + 0x7C) = ns;
    if (ns != NULL) {
        return *ns;
    }
    return NULL;
}

// Second vtable of the player object (+0xD4).
static u8* PlayerVt(u8* p) {
    return *(u8**)(p + 0xD4);
}

// True when |v| is within the small epsilon around zero.
static BOOL NearZero(f32 v) {
    return v <= lbl_805FE3BC && v >= lbl_805FE3C0;
}

// Marks the transform dirty (same four flag ors the original does after each write).
static inline void MarkXformDirty(u8* t) {
    *(u32*)(t + 0x20) |= 0x8000;
    *(u32*)(t + 0x20) |= 0x10000000;
    *(u32*)(t + 0x20) |= 0x4000;
    *(u32*)(t + 0x20) |= 0x10000000;
}

// Ring of u8* slots: +0x6C head, +0x70 tail, +0x74 capacity, +0x78 array, +0x7C current slot.
// Positions the current slot on the tail element; returns that element or NULL.
static u8* RingSeekTail(u8* ring) {
    s32 head = *(s32*)(ring + 0x6C);
    if (head < 0 || *(s32*)(ring + 0x70) < 0) return NULL;
    s32 tail = *(s32*)(ring + 0x70);
    s32 cap = *(s32*)(ring + 0x74);
    bool ok = false;
    if (tail >= 0 && tail < cap) {
        s32 probe = tail;
        s32 end = tail;
        if (tail < head) {
            probe = tail + cap;
            end = tail + cap;
        }
        ok = head <= probe && probe <= end;
    }
    u8** cur = ok ? *(u8***)(ring + 0x78) + tail : NULL;
    *(u8***)(ring + 0x7C) = cur;
    return cur != NULL ? *cur : NULL;
}

// Steps the current slot back one (wrapping); NULL at the head. Returns the new element or NULL.
static u8* RingStepBack(u8* ring) {
    u8** cur = *(u8***)(ring + 0x7C);
    if (cur == NULL) return NULL;
    u8** base = *(u8***)(ring + 0x78);
    s32 head = *(s32*)(ring + 0x6C);
    s32 idx = (s32)(cur - base);
    u8** next;
    if (idx == head) {
        next = NULL;
    } else {
        s32 p = idx - 1;
        if (p < 0) p = *(s32*)(ring + 0x74) - 1;
        bool ok = false;
        if (p >= 0) {
            s32 cap = *(s32*)(ring + 0x74);
            if (p < cap) {
                s32 probe = p;
                s32 end = *(s32*)(ring + 0x70);
                if (end < head) {
                    if (p <= end) probe = p + cap;
                    end += cap;
                }
                ok = head <= probe && probe <= end;
            }
        }
        next = ok ? base + p : NULL;
    }
    *(u8***)(ring + 0x7C) = next;
    return next != NULL ? *next : NULL;
}

extern "C" {
// 0x800C148C
// Resets the node state: clears two flag bytes, looks up the "Start" and "end" hashes, and
// sets the 3x4 matrix at +0x270 to identity.
void TrackPiece_Init(u8* arg0) {
    *(u8*)(arg0 + 0x26C) = 0;
    *(u8*)(arg0 + 0x26D) = 0;
    *(u32*)(arg0 + 0x264) = (u32)AttachedEffects_FindRecord(arg0 + 0x94, kHashStart);
    *(u32*)(arg0 + 0x268) = (u32)AttachedEffects_FindRecord(arg0 + 0x94, kHashEnd);
    *(u32*)(arg0 + 0x15C) |= 0x400000;
    typedef u8* (*GetFn)(u8*);
    if ((*(GetFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* o = (*(GetFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(o + 0x8) &= 0xFFFFFFFDu;
    }
    u8* node = *(u8**)(arg0 + 0x4);
    *(u32*)(node + 0x20) &= 0xFFFFFFFDu;
    *(f32*)(arg0 + 0x270) = 1.0f;
    *(f32*)(arg0 + 0x274) = 0.0f;
    *(f32*)(arg0 + 0x278) = 0.0f;
    *(f32*)(arg0 + 0x27C) = 0.0f;
    *(f32*)(arg0 + 0x280) = 1.0f;
    *(f32*)(arg0 + 0x284) = 0.0f;
    *(f32*)(arg0 + 0x288) = 0.0f;
    *(f32*)(arg0 + 0x28C) = 0.0f;
    *(f32*)(arg0 + 0x290) = 1.0f;
    *(f32*)(arg0 + 0x294) = 0.0f;
    *(f32*)(arg0 + 0x298) = 0.0f;
    *(f32*)(arg0 + 0x29C) = 0.0f;
}
}

// 0x800C15D8
extern "C" void TrackPiece_Reset(u8* a3) {
    *(s32*)(a3 + 0x268) = -1;
    *(s32*)(a3 + 0x264) = -1;
}

extern "C" {
// 0x800C15E8
// Per-frame visibility: if not yet hidden (+0x26D == 0), tests the node position and the target
// "end" position against the frustum planes; +0x26D = node inside, or already set, or end inside.
void TrackPiece_UpdateVisibility(u8* arg0) {
    if (*(u8*)(arg0 + 0x26D) == 0) {
        u8* planes = Experiment_ApplyLevelCamera() + 0xC0;
        s32 nodeOut = PointOutsideAnyPlane(planes, *(f32**)(arg0 + 0x4));
        *(u8*)(arg0 + 0x26D) = (nodeOut == 0);
        u8* ent = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x268) * 0xC8;
        s32 endOut = PointOutsideAnyPlane(planes, (f32*)(ent + 0x5C));
        u8 v = 0;
        if (*(u8*)(arg0 + 0x26D) != 0 || endOut == 0) {
            v = 1;
        }
        *(u8*)(arg0 + 0x26D) = v;
    }
}

// 0x800C180C
// Concatenates the 3x4 matrix at entry+0x38 (entry = table at +0x98 of arg1, index +0x268, stride
// 0xC8) with the matrix at arg0+0x270, writes translation + quaternion into arg0's transform,
// syncs it, then calls virtual slot +0xC8 on arg0.
s32 TrackPiece_PlaceAfter(u8* arg0, u8* arg1) {
    u8* e = *(u8**)(arg1 + 0x98) + *(s32*)(arg1 + 0x268) * 0xC8;
    f32 a0 = *(f32*)(arg0 + 0x270), a1 = *(f32*)(arg0 + 0x274), a2 = *(f32*)(arg0 + 0x278);
    f32 f11 = *(f32*)(e + 0x38);
    f32 f8 = *(f32*)(e + 0x44);
    f32 f5 = *(f32*)(e + 0x50);
    f32 f10 = *(f32*)(e + 0x3C);
    f32 f9 = *(f32*)(e + 0x40);
    f32 f7 = *(f32*)(e + 0x48);
    f32 f6 = *(f32*)(e + 0x4C);
    f32 f4 = *(f32*)(e + 0x54);
    f32 f3 = *(f32*)(e + 0x58);
    f32 f1 = *(f32*)(e + 0x5C);
    f32 f0 = *(f32*)(e + 0x60);
    f32 f2 = *(f32*)(e + 0x64);

    f32 m[12];
    m[0] = f5 * a2 + (f11 * a0 + f8 * a1);
    m[3] = f5 * *(f32*)(arg0 + 0x284) + (f11 * *(f32*)(arg0 + 0x27C) + f8 * *(f32*)(arg0 + 0x280));
    m[6] = f5 * *(f32*)(arg0 + 0x290) + (f11 * *(f32*)(arg0 + 0x288) + f8 * *(f32*)(arg0 + 0x28C));
    m[9] = f1 + (f5 * *(f32*)(arg0 + 0x29C) + (f11 * *(f32*)(arg0 + 0x294) + f8 * *(f32*)(arg0 + 0x298)));
    m[1] = f4 * a2 + (f10 * a0 + f7 * a1);
    m[4] = f4 * *(f32*)(arg0 + 0x284) + (f10 * *(f32*)(arg0 + 0x27C) + f7 * *(f32*)(arg0 + 0x280));
    m[7] = f4 * *(f32*)(arg0 + 0x290) + (f10 * *(f32*)(arg0 + 0x288) + f7 * *(f32*)(arg0 + 0x28C));
    m[10] = f0 + (f4 * *(f32*)(arg0 + 0x29C) + (f10 * *(f32*)(arg0 + 0x294) + f7 * *(f32*)(arg0 + 0x298)));
    m[2] = f3 * a2 + (f9 * a0 + f6 * a1);
    m[5] = f3 * *(f32*)(arg0 + 0x284) + (f9 * *(f32*)(arg0 + 0x27C) + f6 * *(f32*)(arg0 + 0x280));
    m[8] = f3 * *(f32*)(arg0 + 0x290) + (f9 * *(f32*)(arg0 + 0x288) + f6 * *(f32*)(arg0 + 0x28C));
    m[11] = f2 + (f3 * *(f32*)(arg0 + 0x29C) + (f9 * *(f32*)(arg0 + 0x294) + f6 * *(f32*)(arg0 + 0x298)));

    u8* xf = *(u8**)(arg0 + 0x4);
    *(f32*)(xf + 0x0) = m[9];
    *(f32*)(xf + 0x4) = m[10];
    *(f32*)(xf + 0x8) = m[11];
    MarkXformDirty(*(u8**)(arg0 + 0x4));

    Quat q;
    QuatFromMtx(&q, m);
    xf = *(u8**)(arg0 + 0x4);
    *(f32*)(xf + 0xC) = q.x;
    *(f32*)(xf + 0x10) = q.y;
    *(f32*)(xf + 0x14) = q.z;
    *(f32*)(xf + 0x18) = q.w;
    MarkXformDirty(*(u8**)(arg0 + 0x4));

    EntitySyncTransform(arg0, 0);
    AttachedEffects_Update(arg0 + 0x94, arg0);
    return (*(Fn2*)(*(u8**)arg0 + 0xC8))(arg0, arg1);
}

// 0x800C1B78
// Like TrackPiece_UpdateVisibility but first sets the visible bit (2) on the object and node, sets +0x26C = 1 and
// clears +0x26D, then runs the same frustum test.
void TrackPiece_Activate(u8* arg0) {
    typedef u8* (*GetFn)(u8*);
    if ((*(GetFn*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* o = (*(GetFn*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(o + 0x8) |= 2;
    }
    u8* node = *(u8**)(arg0 + 0x4);
    *(u32*)(node + 0x20) |= 2;
    *(u8*)(arg0 + 0x26C) = 1;
    *(u8*)(arg0 + 0x26D) = 0;
    u8* planes = Experiment_ApplyLevelCamera() + 0xC0;
    s32 nodeOut = PointOutsideAnyPlane(planes, *(f32**)(arg0 + 0x4));
    *(u8*)(arg0 + 0x26D) = (nodeOut == 0);
    u8* ent = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x268) * 0xC8;
    s32 endOut = PointOutsideAnyPlane(planes, (f32*)(ent + 0x5C));
    u8 v = 0;
    if (*(u8*)(arg0 + 0x26D) != 0 || endOut == 0) {
        v = 1;
    }
    *(u8*)(arg0 + 0x26D) = v;
}

// 0x800C1DC0
// Counts the zone objects (static + dynamic lists) whose flag 0x20000 is set and whose +0x9C->+8 hash
// is in the list arg0 (ptr +0x0, count +0x4); stores the count at +0x10, mode 1 at +0x14, and
// allocates the result array at +0xC. (The other allocator branch is dead: mode is constant 1.)
void TrackPieceGroups_CountMatches(u8* arg0) {
    s32 found = 0;
    s32 i = 0;
    u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
    s32 off64 = 0;
    s32 off4 = 0;
    while (i < total) {
        u8* obj;
        u8* rec;
        if (i < *(s32*)(res + 0x94)) {
            u8* r2 = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
            obj = *(u8**)(*(u8**)(r2 + 0x120) + off4);
            rec = *(u8**)(r2 + 0x8C) + off64;
        } else {
            u8* r2 = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
            s32 j = i - *(s32*)(r2 + 0x94);
            obj = *(u8**)(*(u8**)(r2 + 0x12C) + j * 4);
            rec = *(u8**)(r2 + 0x90) + (j << 6);
        }
        if ((*(u32*)(rec + 0x1C) & 0x20000) && obj != NULL) {
            s32 n = *(s32*)(arg0 + 0x4);
            if (n > 0) {
                s32 k = 0;
                do {
                    if (*(u32*)(*(u8**)(obj + 0x9C) + 0x8) == *(u32*)(*(u8**)arg0 + k)) {
                        found++;
                    }
                    k += 4;
                    n--;
                } while (n != 0);
            }
        }
        off64 += 0x40;
        off4 += 4;
        i++;
    }
    *(s32*)(arg0 + 0x10) = found;
    *(s32*)(arg0 + 0x14) = 1;
    *(void**)(arg0 + 0xC) = MemAllocDefault((u32)found * 4);
}

// 0x800C1F18
// Second pass of TrackPieceGroups_CountMatches: stores each matching zone object pointer into the array at +0xC.
void TrackPieceGroups_CollectMatches(u8* arg0) {
    s32 out = 0;
    s32 i = 0;
    s32 off64 = 0;
    s32 off4 = 0;
    u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 total = *(s32*)(res + 0x94) + *(s32*)(res + 0x98);
    if (total > 0) {
        s32 ctr = total;
        do {
            u8* obj;
            u8* rec;
            u8* r2 = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
            s32 n94 = *(s32*)(r2 + 0x94);
            if (i < n94) {
                obj = *(u8**)(*(u8**)(r2 + 0x120) + off4);
                rec = *(u8**)(r2 + 0x8C) + off64;
            } else {
                s32 j = i - n94;
                obj = *(u8**)(*(u8**)(r2 + 0x12C) + j * 4);
                rec = *(u8**)(r2 + 0x90) + (j << 6);
            }
            if ((*(u32*)(rec + 0x1C) & 0x20000) && obj != NULL) {
                s32 k = 0;
                s32 off = 0;
                while (k < *(s32*)(arg0 + 0x4)) {
                    if (*(u32*)(*(u8**)(obj + 0x9C) + 0x8) == *(u32*)(*(u8**)arg0 + off)) {
                        *(u8**)(*(u8**)(arg0 + 0xC) + out * 4) = obj;
                        out++;
                    }
                    off += 4;
                    k++;
                }
            }
            off64 += 0x40;
            off4 += 4;
            i++;
            ctr--;
        } while (ctr != 0);
    }
}

// 0x800C2028
// Picks a random entry of the array at +0xC (count +0x10) whose byte +0x26C is 0; NULL if none.
u8* TrackPieceGroups_PickFreeInEntry(u8* arg0) {
    s32* idx = (s32*)MemAllocSmall((u32)*(s32*)(arg0 + 0x10) * 4);
    s32 count = 0;
    for (s32 i = 0; i < *(s32*)(arg0 + 0x10); i++) {
        u8* e = *(u8**)(*(u8**)(arg0 + 0xC) + i * 4);
        if (*(u8*)(e + 0x26C) == 0) {
            idx[count] = i;
            count++;
        }
    }
    u8* result = NULL;
    if (count > 0) {
        u32 r = RandomU32() % (u32)count;
        result = *(u8**)(*(u8**)(arg0 + 0xC) + idx[r] * 4);
    }
    operator_delete(idx);
    return result;
}
}

// 0x800C20FC
extern "C" void TrackPieceGroups_Construct(u8* a3) { *(void**)(a3 + 0xC) = gExWorldTileSetPoolVtable; }

extern "C" {
// 0x800C2180
// Builds a table of arg2 entries (0x18 bytes each, at *(arg0)) from the source array arg1
// (8-byte {data, count} items): each entry gets a copy of the source words (count at +4,
// allocation mode 1 at +8, data at +0) and is then processed by TrackPieceGroups_CountMatches / TrackPieceGroups_CollectMatches.
void TrackPieceGroups_Build(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 4) = arg2;
    *(s32*)(arg0 + 8) = 1;
    *(void**)arg0 = MemAllocDefault((u32)(arg2 * 0x18));
    u8* src = arg1;
    for (s32 i = 0; i < arg2; i++, src += 8) {
        u8* e = *(u8**)arg0 + i * 0x18;
        s32 cnt = *(s32*)(src + 4);
        u8* data = *(u8**)src;
        *(s32*)(e + 4) = cnt;
        *(s32*)(e + 8) = 1;
        *(void**)e = MemAllocDefault((u32)(cnt * 4));
        for (s32 j = 0; j < cnt; j++) {
            *(s32*)(*(u8**)e + j * 4) = *(s32*)(data + j * 4);
        }
        TrackPieceGroups_CountMatches(e);
        TrackPieceGroups_CollectMatches(e);
    }
}

// 0x800C2388
// Frees and clears an array of 0x18-byte slots (two owned buffers each, freed when their kind is
// 1 or 2), then frees and clears the array itself.
void TrackPieceGroups_Free(u8* arg0) {
    s32 i;

    for (i = 0; i < *(s32*)(arg0 + 0x4); i++) {
        u8* e = *(u8**)arg0 + i * 0x18;
        void* p = *(void**)e;
        if (p != NULL) {
            s32 kind = *(s32*)(e + 0x8);
            if (kind == 2) BufferFree(p);
            else if (kind == 1) BufferFree(p);
        }
        *(s32*)(e + 0x0) = 0;
        *(s32*)(e + 0x4) = 0;
        *(s32*)(e + 0x8) = 0;
        void* q = *(void**)(e + 0xC);
        if (q != NULL) {
            s32 kind = *(s32*)(e + 0x14);
            if (kind == 2) BufferFree(q);
            else if (kind == 1) BufferFree(q);
        }
        *(void**)(e + 0xC) = NULL;
        *(s32*)(e + 0x10) = 0;
        *(s32*)(e + 0x14) = 0;
    }
    for (i = 0; i < *(s32*)(arg0 + 0x4); i++) {
        u8* e = *(u8**)arg0 + i * 0x18;
        if (e != NULL) {
            void* p = *(void**)e;
            if (p != NULL) {
                s32 kind = *(s32*)(e + 0x8);
                if (kind == 2) BufferFree(p);
                else if (kind == 1) BufferFree(p);
            }
            *(void**)e = NULL;
            *(s32*)(e + 0x4) = 0;
            *(s32*)(e + 0x8) = 0;
            void* q = *(void**)(e + 0xC);
            if (q != NULL) {
                s32 kind = *(s32*)(e + 0x14);
                if (kind == 2) BufferFree(q);
                else if (kind == 1) BufferFree(q);
            }
            *(void**)(e + 0xC) = NULL;
            *(s32*)(e + 0x10) = 0;
            *(s32*)(e + 0x14) = 0;
        }
    }
    void* data = *(void**)arg0;
    if (data != NULL) {
        s32 kind = *(s32*)(arg0 + 0x8);
        if (kind == 2) BufferFree(data);
        else if (kind == 1) BufferFree(data);
    }
    *(void**)arg0 = NULL;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
}

// 0x800C253C
// Picks a random entry from group `arg1` of the 0x18-byte group array whose flag byte at +0x26C is
// 0 (NULL when none).
u8* TrackPieceGroups_PickFree(u8** arg0, s32 arg1) {
    u8* grp = *arg0 + arg1 * 0x18;
    s32* idx = (s32*)MemAllocSmall(*(s32*)(grp + 0x10) * 4);
    s32 n = 0;

    for (s32 i = 0; i < *(s32*)(grp + 0x10); i++) {
        u8* item = *(u8**)(*(u8**)(grp + 0xC) + i * 4);
        if (*(u8*)(item + 0x26C) == 0) {
            idx[n] = i;
            n++;
        }
    }
    u8* result = NULL;
    if (n > 0) {
        result = *(u8**)(*(u8**)(grp + 0xC) + idx[RandomU32() % (u32)n] * 4);
    }
    operator_delete(idx);
    return result;
}
}

// 0x800C2618
// Address of entry a4 (18 bytes each) of the table that starts at the first word of a3.
extern "C" u32 TrackPieceGroups_GetEntry(u8* a3, s32 a4) {
    u8* table = *(u8**)a3;
    return (u32)(table + a4 * 0x18);
}

extern "C" {
// 0x800C2670
// Sets the vtable at +0xD4 and clears the 20-entry table at +0x80 (4 bytes each), then
// points +0x78 at that table and sets the count and index fields.
void TrackRing_Construct(u8* arg0) {
    *(s32*)(arg0 + 0x0) = 0;
    *(u8**)(arg0 + 0xD4) = gExWorldTrackVtable;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    u8* q = arg0 + 0x80;
    for (s32 i = 0; i < 20; i++) {
        memset(q, 0, 4);
        q += 4;
    }
    *(u8**)(arg0 + 0x78) = arg0 + 0x80;
    *(s32*)(arg0 + 0x74) = 20;
    *(s32*)(arg0 + 0x70) = -1;
    *(s32*)(arg0 + 0x6C) = -1;
    *(s32*)(arg0 + 0x68) = 0;
    *(s32*)(arg0 + 0xD0) = 8;
}

// 0x800C2760
// Init of a small ring-buffer container bound to owner arg1: clears the counters, asks the
// owner (vtable slot 0x14 of the table at +0xC) for an object, runs its slot 0xC8 with 0 and,
// if there is one, pushes it at the front of the ring (+0x6C head, +0x70 tail, +0x74 capacity,
// +0x78 slots, +0x7C last slot used).
void TrackRing_Init(u8* arg0, u8* arg1) {
    *(s32*)(arg0 + 0x8) = 0;
    *(u8**)(arg0 + 0x60) = arg1;
    *(s32*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0x4) = 0;
    u8* obj = (*(VCallRetPtr*)(*(u8**)(arg1 + 0xC) + 0x14))(arg1);
    (*(VCallThisInt*)(*(u8**)obj + 0xC8))(obj, 0);
    if (obj != NULL) {
        s32 cap = *(s32*)(arg0 + 0x74);
        s32 head = *(s32*)(arg0 + 0x6C);
        u8** slot;
        if (head == (*(s32*)(arg0 + 0x70) + 1) % cap) {
            slot = NULL;   // full
        } else {
            s32 nh = head - 1;
            if (nh < 0) nh = cap - 1;
            *(s32*)(arg0 + 0x6C) = nh;
            if (*(s32*)(arg0 + 0x70) < 0) {
                *(s32*)(arg0 + 0x70) = nh;
                *(s32*)(arg0 + 0x64) = 0;
            }
            s32 idx = *(s32*)(arg0 + 0x6C);
            s32 a = idx;
            s32 valid;
            s32 cap2 = *(s32*)(arg0 + 0x74);
            if (idx < 0 || !(idx < cap2)) {
                valid = 0;
            } else {
                s32 b = *(s32*)(arg0 + 0x70);
                if (b < idx) {
                    if (!(idx > b)) a = idx + cap2;
                    b += cap2;
                }
                valid = (idx <= a && a <= b) ? 1 : 0;
            }
            slot = valid ? (u8**)(*(u8**)(arg0 + 0x78) + idx * 4) : NULL;
        }
        *(u8***)(arg0 + 0x7C) = slot;
        if (slot != NULL) *slot = obj;
    }
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x8) = *(s32*)(arg0 + 0x8) + 1;
}

// 0x800C28C4
// Clears the same ring container: pops every slot from the tail (calling vtable slot 0xCC on
// each popped object), then calls slot 0xC0 on each of the +0x5C objects stored at +0xC and
// zeroes the +0xC..+0x5C words.
void TrackRing_Clear(u8* arg0) {
    while (*(s32*)(arg0 + 0x6C) >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        u8* item = NULL;
        s32 head = *(s32*)(arg0 + 0x6C);
        s32 tail = *(s32*)(arg0 + 0x70);
        if (!(head < 0 || tail < 0)) {
            s32 a = tail;
            s32 b = tail;
            s32 valid;
            s32 cap = *(s32*)(arg0 + 0x74);
            if (tail < 0 || !(tail < cap)) {
                valid = 0;
            } else {
                if (tail < head) {
                    a = tail + cap;
                    b = tail + cap;
                }
                valid = (head <= a && a <= b) ? 1 : 0;
            }
            u8** slot = valid ? (u8**)(*(u8**)(arg0 + 0x78) + tail * 4) : NULL;
            *(u8***)(arg0 + 0x7C) = slot;
            if (slot != NULL) {
                item = *slot;
                *(s32*)slot = 0;
                s32 t = *(s32*)(arg0 + 0x70);
                if (t == *(s32*)(arg0 + 0x6C)) {
                    *(s32*)(arg0 + 0x70) = -1;
                    *(s32*)(arg0 + 0x6C) = -1;
                } else {
                    s32 nt = t - 1;
                    if (nt < 0) nt = *(s32*)(arg0 + 0x74) - 1;
                    *(s32*)(arg0 + 0x70) = nt;
                }
            }
        }
        if (item != NULL) {
            (*(VCallThis*)(*(u8**)item + 0xCC))(item);
        }
    }
    for (s32 i = 0; i < *(s32*)(arg0 + 0x5C); i++) {
        u8* o = *(u8**)(arg0 + 0xC + i * 4);
        (*(VCallThis*)(*(u8**)o + 0xC0))(o);
    }
    for (s32 off = 0xC; off <= 0x5C; off += 4) {
        *(s32*)(arg0 + off) = 0;
    }
}

// 0x800C2C80
// Pops the next queued object from the ring buffer (head +0x6C, tail +0x70, capacity +0x74, slots
// at +0x78), makes it current, then ages the active list (count +0x5C, slots +0xC): objects whose
// timer (+0x264) drops below zero are released, and the survivors are compacted to the front.
void TrackRing_PopNext(u8* p) {
    s32 head = *(s32*)(p + 0x6C);
    s32 empty = 1;
    u8* item;
    s32 i;

    if (head >= 0 && *(s32*)(p + 0x70) >= 0) empty = 0;
    if (empty == 0) {
        s32 tail = *(s32*)(p + 0x70);
        s32 idx = tail;
        s32 valid;
        s32 cap;
        if (tail < 0 || !(tail < (cap = *(s32*)(p + 0x74)))) {
            valid = 0;
        } else {
            s32 hi = tail;
            if (tail < head) {
                if (tail <= tail) idx = tail + cap;
                hi = tail + cap;
            }
            valid = 0;
            if (!(head > idx) && !(idx > hi)) valid = 1;
        }
        u8** slot = NULL;
        if (valid != 0) slot = (u8**)(*(u8**)(p + 0x78) + tail * 4);
        *(u8***)(p + 0x7C) = slot;
        if (slot != NULL) {
            item = *slot;
            *slot = NULL;
            s32 t = *(s32*)(p + 0x70);
            if (t == *(s32*)(p + 0x6C)) {
                *(s32*)(p + 0x70) = -1;
                *(s32*)(p + 0x6C) = -1;
            } else {
                s32 n = t - 1;
                if (n < 0) n = *(s32*)(p + 0x74) - 1;
                *(s32*)(p + 0x70) = n;
            }
        } else {
            item = NULL;
        }
    } else {
        item = NULL;
    }

    if (item != NULL) {
        (*(VFn0*)(*(u8**)item + 0xCC))(item);
        *(u8**)p = item;
        (*(VFn1*)(*(u8**)(p + 0xD4) + 0x38))(p, item);
        f32 age = (*(VFnF*)(*(u8**)item + 0xD0))(item);
        s32 released = 0;
        for (i = 0; i < *(s32*)(p + 0x5C); i++) {
            u8* obj = *(u8**)(p + 0xC + i * 4);
            f32 t = *(f32*)(obj + 0x264) - age;
            *(f32*)(obj + 0x264) = t;
            if (t < lbl_805FE390) {
                obj = *(u8**)(p + 0xC + i * 4);
                (*(VFn0*)(*(u8**)obj + 0xC0))(obj);
                u8* o2 = *(u8**)(p + 0xC + i * 4);
                ScopedLock lock;
                ScopedLockCtor(&lock);
                (*(VFnInt*)(*(u8**)o2 + 0x18))(o2, 0);
                ScopedLockDtor(&lock, -1);
                released++;
            }
        }
        if (released > 0) {
            s32 count = *(s32*)(p + 0x5C);
            *(s32*)(p + 0x5C) = count - released;
            u8* dst = p;
            u8* src = p + released * 4;
            for (i = 0; i < *(s32*)(p + 0x5C); i++) {
                *(s32*)(dst + 0xC) = *(s32*)(src + 0xC);
                src += 4;
                dst += 4;
            }
        }
    }
}

// 0x800C2FF0
// Walks the ring container from the tail towards the head, subtracting each object's duration
// (vtable slot 0xD0) from the total (vtable slot 0x20 of the table at +0xD4) until the remainder
// is within +-0.0001 (return that object) or no longer positive (return the current object).
// +0x7C is kept pointing at the current slot.
u8* TrackRing_GetCurrentPiece(u8* arg0) {
    s32 head = *(s32*)(arg0 + 0x6C);
    s32 tail = *(s32*)(arg0 + 0x70);
    u8* item = NULL;
    if (head >= 0 && tail >= 0) {
        s32 a = tail, b = tail, valid;
        s32 cap = *(s32*)(arg0 + 0x74);
        if (tail < 0 || !(tail < cap)) {
            valid = 0;
        } else {
            if (tail < head) {
                a = tail + cap;
                b = tail + cap;
            }
            valid = (head <= a && a <= b) ? 1 : 0;
        }
        u8** slot = valid ? (u8**)(*(u8**)(arg0 + 0x78) + tail * 4) : NULL;
        *(u8***)(arg0 + 0x7C) = slot;
        item = slot != NULL ? *slot : NULL;
    }
    f32 remain = (*(VCallRetF32*)(*(u8**)(arg0 + 0xD4) + 0x20))(arg0);
    for (;;) {
        if (item == NULL) return item;
        if (!(remain > (*(VCallRetF32*)(*(u8**)item + 0xD0))(item))) {
            return item;
        }
        remain = remain - (*(VCallRetF32*)(*(u8**)item + 0xD0))(item);
        if (remain > -0.0001f && remain < 0.0001f) {
            return item;
        }
        u8** cur = *(u8***)(arg0 + 0x7C);
        if (cur != NULL) {
            u8* base = *(u8**)(arg0 + 0x78);
            s32 h = *(s32*)(arg0 + 0x6C);
            s32 idx = (s32)(((u8*)cur - base) / 4);
            u8** next;
            if (idx == h) {
                next = NULL;
            } else {
                s32 cap2;
                s32 ni = idx - 1;
                if (ni < 0) ni = *(s32*)(arg0 + 0x74) - 1;
                s32 av = ni;
                s32 valid2;
                if (ni < 0 || !(ni < (cap2 = *(s32*)(arg0 + 0x74)))) {
                    valid2 = 0;
                } else {
                    s32 bv = *(s32*)(arg0 + 0x70);
                    if (bv < h) {
                        if (ni <= bv) av = ni + cap2;
                        bv += cap2;
                    }
                    valid2 = (h <= av && av <= bv) ? 1 : 0;
                }
                next = valid2 ? (u8**)(base + ni * 4) : NULL;
            }
            *(u8***)(arg0 + 0x7C) = next;
            item = next != NULL ? *next : NULL;
        } else {
            item = NULL;
        }
    }
}

// 0x800C324C
// Registers object arg1 (with sort key dt at +0x264) in the owner arg0's list (count at +0x5C,
// entries from +0xC), then keeps that list sorted ascending by the key at +0x264 (an inlined
// quicksort for large lists followed by an insertion sort).
void TrackRing_AttachSorted(u8* arg0, u8* arg1, f32 dt) {
    typedef void (*VFn1)(u8*);
    typedef void (*VFn2)(u8*, s32);
    // Slot 0x24 writes the position through r3 (DistanceTrackRing_GetPosition, ExWorldWireTrack_GetPosition are void (out, obj, t)); a
    // by-value return type here would make the caller read the result through eax, which those leave unset.
    typedef void (*PosFn)(Vec3* out, u8*, f32);
    *(f32*)(arg1 + 0x264) = dt;
    *(u8*)(arg1 + 0x270) = 1;
    (*(VFn1*)(*(u8**)arg1 + 0xBC))(arg1);
    ScopedLock lock;
    ScopedLockCtor(&lock);
    (*(VFn2*)(*(u8**)arg1 + 0x14))(arg1, 1);
    ScopedLockDtor(&lock, -1);
    *(u8**)(arg1 + 0x26C) = arg0;
    Vec3 pos;
    (*(PosFn*)(*(u8**)(arg0 + 0xD4) + 0x24))(&pos, arg0, dt);
    u8* xf = *(u8**)(arg1 + 0x4);
    *(f32*)(xf + 0x0) = pos.x;
    *(f32*)(xf + 0x4) = pos.y;
    *(f32*)(xf + 0x8) = pos.z;
    XformTouch(*(u8**)(arg1 + 0x4));

    u8** arr = (u8**)(arg0 + 0xC);
    arr[*(u32*)(arg0 + 0x5C)] = arg1;
    u32 count = *(u32*)(arg0 + 0x5C) + 1;
    *(u32*)(arg0 + 0x5C) = count;

    if (count > 4) {
        struct Range { u8** hi; u8** lo; };
        Range stk[64];
        Range* sp = &stk[1];     // stk[0] is the terminating sentinel
        u8** lo = arr;
        u8** hi = arr + count - 1;
        while (&stk[0] < sp) {
            s32 n = (s32)(hi - lo);
            u8** mid = lo + ((u32)n >> 1);
            u8** pv = mid;
            // median of three: order lo, mid, hi
            u8* a = *lo;
            u8* b = *mid;
            if (SortKey(b) < SortKey(a)) {
                *mid = a;
                *lo = b;
            }
            b = *mid;
            a = *hi;
            if (SortKey(a) < SortKey(b)) {
                *mid = a;
                *hi = b;
                a = *lo;
                b = *mid;
                if (SortKey(b) < SortKey(a)) {
                    *mid = a;
                    *lo = b;
                }
            }
            u8** i = lo + 1;
            u8** j = hi - 1;
            for (;;) {
                u8* pivot = *pv;
                u8* vi = *i;
                if (SortKey(vi) < SortKey(pivot)) {
                    i++;
                    continue;
                }
                u8* vj;
                for (;;) {
                    vj = *j;
                    if (SortKey(pivot) < SortKey(vj)) {
                        j--;
                    } else {
                        break;
                    }
                }
                if (i < j) {
                    *i = vj;
                    *j = vi;
                    if (pv == i) {
                        pv = j;
                    } else if (pv == j) {
                        pv = i;
                    }
                    i++;
                    j--;
                    if (i <= j) {
                        continue;
                    }
                } else if (i == j) {
                    i++;
                    j--;
                }
                break;
            }
            s32 nLeft = (s32)(j - lo);
            s32 nRight = (s32)(hi - i);
            if (nLeft <= 4) {
                if (nRight <= 4) {
                    sp--;
                    lo = sp->lo;
                    hi = sp->hi;
                } else {
                    lo = i;
                }
            } else if (nRight <= 4) {
                hi = j;
            } else if (nLeft > nRight) {
                sp->lo = lo;
                sp->hi = j;
                sp++;
                lo = i;
            } else {
                sp->lo = i;
                sp->hi = hi;
                sp++;
                hi = j;
            }
        }
    }

    // Insertion sort; the smallest of the first five goes to the front as a sentinel.
    u8** last = arr + count - 1;
    u8** end = arr + 4;
    if (end > last) {
        end = last;
    }
    u8** minp = arr;
    for (u8** p = arr + 1; p <= end; p++) {
        if (SortKey(*p) < SortKey(*minp)) {
            minp = p;
        }
    }
    if (minp != arr) {
        u8* t = *minp;
        *minp = *arr;
        *arr = t;
    }
    for (u8** p = arr + 2; p <= last; p++) {
        u8* v = *p;
        u8** j = p - 1;
        while (SortKey(v) < SortKey(*j)) {
            j--;
        }
        u8** dst = j + 1;
        if (dst != p) {
            for (u8** q = p; q > dst; q--) {
                *q = *(q - 1);
            }
            *dst = v;
        }
    }
}

// 0x800C3884
// Per-frame update of a clip player: runs every attached clip (+0xC array, count +0x5C), marks
// the ones past the limit from vtable +0x20 as started, then lets the virtual hooks (+0x30,
// +0x2C of the +0xD4 table) consume the ring, tests the ring's first visible clip and updates
// every clip in the ring.
void TrackRing_Update(u8* arg0, f32 dt) {
    f32 limit = (*(FnF0*)(PlayerVt(arg0) + 0x20))(arg0);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x5C); i++) {
        u8* o = ((u8**)(arg0 + 0xC))[i];
        (*(FnUpdate*)(*(u8**)o + 0xC4))(o, dt);
        o = ((u8**)(arg0 + 0xC))[i];
        if (limit > *(f32*)(o + 0x264) && *(u8*)(o + 0x268) == 0) {
            (*(FnV0*)(*(u8**)o + 0xC8))(o);
            *(u8*)(((u8**)(arg0 + 0xC))[i] + 0x268) = 1;
        }
    }
    BOOL done;
    do {
        done = TRUE;
        u8* first = RingFirst(arg0);  // the hooks take it too (left in r4)
        if (first != NULL && (*(FnHook*)(PlayerVt(arg0) + 0x30))(arg0, first) != 0) {
            TrackRing_PopNext(arg0);
            done = FALSE;
        }
    } while (!done);
    do {
        done = TRUE;
        u8* newest = RingHead(arg0);  // the add hook tests the newest piece (+0x6C), not the oldest
        if (newest != NULL && (*(FnHook*)(PlayerVt(arg0) + 0x2C))(arg0, newest) != 0) {
            (*(FnV0*)(PlayerVt(arg0) + 0x18))(arg0);
            done = FALSE;
        }
    } while (!done);
    u8* e = RingFirst(arg0);
    while (e != NULL) {
        if (*(u8*)(e + 0x26D) == 0) {
            TrackPiece_UpdateVisibility(e);
            break;
        }
        e = RingNext(arg0);
    }
    e = RingFirst(arg0);
    while (e != NULL) {
        (*(FnUpdate*)(*(u8**)e + 0xC4))(e, dt);
        e = RingNext(arg0);
    }
}

// 0x800C3E84
// Walks the ring of objects at +0x78 (start +0x70, count +0x74, cursor +0x7C, window +0x6C),
// summing the value each one returns from its slot 0xD0.
f32 TrackRing_GetTotalLength(u8* arg0) {
    f32 sum = lbl_805FE390;
    s32 s = *(s32*)(arg0 + 0x6C);
    s32 st = *(s32*)(arg0 + 0x70);
    if (s < 0 || st < 0) return sum;

    s32 n = *(s32*)(arg0 + 0x74);
    u8** base = *(u8***)(arg0 + 0x78);
    u8** cur = NULL;
    if (st >= 0 && st < n) {
        s32 lo = st;
        s32 hi = st;
        if (st < s) {
            lo = st + n;
            hi = st + n;
        }
        if (s <= lo && lo <= hi) cur = base + st;
    }
    *(u8***)(arg0 + 0x7C) = cur;
    u8* e = (cur != NULL) ? *cur : NULL;
    while (e != NULL) {
        sum += (*(VFnF32*)(*(u8**)e + 0xD0))(e);
        u8** c = *(u8***)(arg0 + 0x7C);
        if (c == NULL) break;
        u8** next = NULL;
        s32 ic = (s32)(c - base);
        if (ic != s) {
            s32 j = ic - 1;
            if (j < 0) j = n - 1;
            if (j >= 0 && j < n) {
                s32 stv = *(s32*)(arg0 + 0x70);
                s32 lo = j;
                s32 hi = stv;
                if (stv < s) {
                    if (j <= stv) lo = j + n;
                    hi = stv + n;
                }
                if (s <= lo && lo <= hi) next = base + j;
            }
        }
        *(u8***)(arg0 + 0x7C) = next;
        e = (next != NULL) ? *next : NULL;
    }
    return sum;
}

// 0x800C4118
// Searches every zone's 0x4C-byte entries for the one whose id (+0x2C) matches an id in the
// object's 0xC8-byte table (+0x98); stores it at +0x2A0 and clears its low flag bit.
void PathTrackPiece_Init(u8* arg0) {
    s32 found = 0;
    s32 z = 0;

    TrackPiece_Init(arg0);
    *(u8**)(arg0 + 0x2A0) = NULL;
    while (z <= *(s32*)(*(u8**)gWorldState + 0x4)) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize;
        u8* entries = *(u8**)(zone + 0xA0);
        u8 b = 0;
        while (b < *(u8*)(*(u8**)(*(u8**)gWorldState + 0x1A4) + z * gZoneResourceSize + 0xA4)) {
            u8* entry = entries + b * 0x4C;
            for (s32 j = 0; j < *(s32*)(arg0 + 0x94); j++) {
                if (*(u32*)(entry + 0x2C) == *(u32*)(*(u8**)(arg0 + 0x98) + j * 0xC8)) {
                    *(u8**)(arg0 + 0x2A0) = entry;
                    found = 1;
                    *(u32*)(entry + 0x30) = *(u32*)(entry + 0x30) & 0xFFFFFFFEu;
                    break;
                }
            }
            if (found != 0) break;
            b++;
        }
        if (found != 0) break;
        z++;
    }
}

// 0x800C4364
// Looks up the entry for index +0x6C in the table at +0x78 (range +0x70..+0x74), stores the
// entry address at +0x7C and passes the entry's +0x2A0 value to SegmentRing_Fill (returned).
s32 PathTrackRing_Init(u8* arg0, u8* arg1) {
    TrackRing_Init(arg0, arg1);
    s32 idx = *(s32*)(arg0 + 0x6C);
    u8* cur = 0;
    if (idx >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 size = *(s32*)(arg0 + 0x74);
        bool ok = false;
        if (idx >= 0 && idx < size) {
            s32 hi = *(s32*)(arg0 + 0x70);
            if (hi < idx) hi += size;
            ok = (idx <= hi);
        }
        u8* entry = 0;
        if (ok) entry = *(u8**)(arg0 + 0x78) + idx * 4;
        *(u8**)(arg0 + 0x7C) = entry;
        if (entry != 0) cur = *(u8**)entry;
    }
    if (cur == 0) {
        // The asm reads the word at address 0x2A0 here (NULL object); the PC build passes 0.
        return (s32)(intptr_t)SegmentRing_Fill(arg0 + 0xD8, NULL); // lint:ok
    }
    return (s32)(intptr_t)SegmentRing_Fill(arg0 + 0xD8, *(u8**)(cur + 0x2A0)); // lint:ok
}

// 0x800C45C4
// Finds the closest points between the two lines of the clip entries named by +0x264 and +0x268
// (entries of 0xC8 bytes at +0x98: point +0x2C, direction +0x14). Stores the point on the first
// line at +0x2A0, the "no hit" marker -1.0 at +0x2AC and the angle between the directions
// (scaled to pi/2 per unit) at +0x2B0; stays at the defaults when the lines are parallel.
void LineTrackPiece_Init(u8* arg0) {
    TrackPiece_Init(arg0);
    s32 idxA = *(s32*)(arg0 + 0x264);
    f32 ax = lbl_805FE3B0, ay = lbl_805FE3B0, az = lbl_805FE3B0;   // line A point
    f32 dax = lbl_805FE3B0, day = lbl_805FE3B4, daz = lbl_805FE3B0; // line A direction
    if (idxA >= 0) {
        u8* ea = *(u8**)(arg0 + 0x98) + idxA * 0xC8;
        ax = *(f32*)(ea + 0x2C);
        ay = *(f32*)(ea + 0x30);
        az = *(f32*)(ea + 0x34);
        dax = *(f32*)(ea + 0x14);
        day = *(f32*)(ea + 0x18);
        daz = *(f32*)(ea + 0x1C);
    }
    u8* eb = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x268) * 0xC8;
    f32 dbx = *(f32*)(eb + 0x14);
    f32 dby = *(f32*)(eb + 0x18);
    f32 dbz = *(f32*)(eb + 0x1C);
    f32 bx = *(f32*)(eb + 0x2C);
    f32 by = *(f32*)(eb + 0x30);
    f32 bz = *(f32*)(eb + 0x34);
    // n = dA x dB
    f32 nx = (day * dbz) - (daz * dby);
    f32 ny = (daz * dbx) - (dax * dbz);
    f32 nz = (dax * dby) - (day * dbx);
    *(f32*)(arg0 + 0x2A0) = lbl_805FE3B0;
    *(f32*)(arg0 + 0x2A4) = lbl_805FE3B0;
    *(f32*)(arg0 + 0x2A8) = lbl_805FE3B0;
    *(f32*)(arg0 + 0x2AC) = lbl_805FE3B8;
    *(f32*)(arg0 + 0x2B0) = lbl_805FE3B0;
    if (NearZero(nx) && NearZero(ny) && NearZero(nz)) {
        return;   // parallel lines
    }
    // mA = dA x n, mB = dB x n
    f32 mAx = (day * nz) - (daz * ny);
    f32 mAy = (daz * nx) - (dax * nz);
    f32 mAz = (dax * ny) - (day * nx);
    f32 mBx = (dby * nz) - (dbz * ny);
    f32 mBy = (dbz * nx) - (dbx * nz);
    f32 mBz = (dbx * ny) - (dby * nx);
    f32 dx = ax - bx;
    f32 dy = ay - by;
    f32 dz = az - bz;
    f32 denX = mBx - mAx;
    f32 denY = mBy - mAy;
    f32 denZ = mBz - mAz;
    f32 t = lbl_805FE3B0;
    if (!NearZero(denX)) {
        t = dx / denX;
    } else if (!NearZero(denY)) {
        t = dy / denY;
    } else if (!NearZero(denZ)) {
        t = dz / denZ;
    }
    *(f32*)(arg0 + 0x2A0) = ax + mAx * t;
    *(f32*)(arg0 + 0x2A4) = ay + mAy * t;
    *(f32*)(arg0 + 0x2A8) = az + mAz * t;
    f32 la2 = (daz * daz) + ((dax * dax) + (day * day));
    f32 la = lbl_805FE3B0;
    if (la2 > lbl_805FE3B0) {
        la = (f32)sqrt((f64)la2);
    }
    f32 lb2 = (dbz * dbz) + ((dbx * dbx) + (dby * dby));
    f32 lb = lbl_805FE3B0;
    if (lb2 > lbl_805FE3B0) {
        lb = (f32)sqrt((f64)lb2);
    }
    f32 angle = lbl_805FE3B0;
    f32 prod = la * lb;
    if (!(prod <= lbl_805FE3B0)) {
        f32 c = ((daz * dbz) + ((dax * dbx) + (day * dby))) / prod;
        if (c < lbl_805FE3B8) {
            c = lbl_805FE3B8;
        } else if (c > lbl_805FE3B4) {
            c = lbl_805FE3B4;
        }
        angle = lbl_805FE3D8 * (f32)fn_8033F1F4((f64)c);
    }
    *(f32*)(arg0 + 0x2B0) = lbl_805FE3DC * angle;
}

// 0x800C4B70
// Returns the length of the segment from the object's 0x268 point to the 0x264 point (or to
// the origin when 0x264 is negative), scaled by 0x2B0 when the 0x2AC value is non-negative.
f32 LineTrackPiece_GetLength(u8* arg0) {
    f32 pos = *(f32*)(arg0 + 0x2AC);

    if (pos < lbl_805FE3B0) {
        f32 base[3];
        s32 k = *(s32*)(arg0 + 0x264);
        u8* t;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 total;

        base[0] = lbl_805FE3B0;
        base[1] = lbl_805FE3B0;
        base[2] = lbl_805FE3B0;
        if (k >= 0) {
            u8* e = *(u8**)(arg0 + 0x98) + k * 0xC8;
            base[0] = *(f32*)(e + 0x2C);
            base[1] = *(f32*)(e + 0x30);
            base[2] = *(f32*)(e + 0x34);
        }
        t = *(u8**)(arg0 + 0x98) + *(s32*)(arg0 + 0x268) * 0xC8;
        dx = *(f32*)(t + 0x2C) - base[0];
        dy = *(f32*)(t + 0x30) - base[1];
        dz = *(f32*)(t + 0x34) - base[2];
        total = (dz * dz) + ((dx * dx) + (dy * dy));
        if (!(total <= lbl_805FE3B0)) {
            return sqrtf(total);
        }
        return lbl_805FE3B0;
    }
    return pos * *(f32*)(arg0 + 0x2B0);
}

// 0x800C4C84
// Blends two stored points (slots at +0x264 and +0x268 of the 0xC8-byte entries at +0x98) around
// the base point at +0x2A0, weighted by dt over the clip length (optionally eased by the sine
// warp at +0x2B0), rotates the result by the quaternion at (+0x4)+0xC and adds that
// transform's translation. Result vec3 goes to arg0.
void LineTrackPiece_GetPosition(u8* arg0, u8* arg1, f32 dt) {
    f32 w1 = dt / (*(FnF0*)(*(u8**)arg1 + 0xD0))(arg1);
    f32 warp = *(f32*)(arg1 + 0x2B0);
    f32 w0 = lbl_805FE3B4 - w1;
    if (warp > lbl_805FE3B0) {
        f32 k = lbl_805FE3D8 * warp;
        f32 norm = lbl_805FE3B4 / (f32)sinf(lbl_805FE3DC * k);
        w0 = norm * (f32)sinf(lbl_805FE3DC * ((lbl_805FE3B4 - w1) * k));
        w1 = norm * (f32)sinf(lbl_805FE3DC * (w1 * k));
    }
    f32 ax = lbl_805FE3B0;
    f32 ay = lbl_805FE3B0;
    f32 az = lbl_805FE3B0;
    s32 idxA = *(s32*)(arg1 + 0x264);
    if (idxA >= 0) {
        u8* e = *(u8**)(arg1 + 0x98) + idxA * 0xC8;
        ax = *(f32*)(e + 0x2C);
        ay = *(f32*)(e + 0x30);
        az = *(f32*)(e + 0x34);
    }
    f32 cx = *(f32*)(arg1 + 0x2A0);
    f32 cy = *(f32*)(arg1 + 0x2A4);
    f32 cz = *(f32*)(arg1 + 0x2A8);
    u8* eB = *(u8**)(arg1 + 0x98) + *(s32*)(arg1 + 0x268) * 0xC8;
    f32 bx = *(f32*)(eB + 0x2C);
    f32 by = *(f32*)(eB + 0x30);
    f32 bz = *(f32*)(eB + 0x34);
    f32 dAx = ax - cx;
    f32 dAy = ay - cy;
    f32 dAz = az - cz;
    f32 dBx = bx - cx;
    f32 dBy = by - cy;
    f32 dBz = bz - cz;
    f32 vx = ((dAx * w0) + (dBx * w1)) + cx;
    f32 vy = ((dAy * w0) + (dBy * w1)) + cy;
    f32 vz = ((dAz * w0) + (dBz * w1)) + cz;
    *(f32*)(arg0 + 0x0) = vx;
    *(f32*)(arg0 + 0x4) = vy;
    *(f32*)(arg0 + 0x8) = vz;
    u8* xf = *(u8**)(arg1 + 0x4);
    f32 qx = *(f32*)(xf + 0xC);
    f32 qy = *(f32*)(xf + 0x10);
    f32 qz = *(f32*)(xf + 0x14);
    f32 qw = *(f32*)(xf + 0x18);
    f32 nqx = -qx;
    f32 nqy = -qy;
    f32 nqz = -qz;
    f32 zero = lbl_805FE3B0;
    // t = q * (v, 0)
    f32 tx = ((qy * vz) + ((qw * vx) + (qx * zero))) - (qz * vy);
    f32 tw = (((qw * zero) - (qx * vx)) - (qy * vy)) - (qz * vz);
    f32 ty = (qz * vx) + ((qy * zero) + ((qw * vy) - (qx * vz)));
    f32 tz = (qz * zero) + (((qw * vz) + (qx * vy)) - (qy * vx));
    // r = t * conj(q)
    f32 rx = ((ty * nqz) + ((tw * nqx) + (tx * qw))) - (tz * nqy);
    f32 ry = (tz * nqx) + ((ty * qw) + ((tw * nqy) - (tx * nqz)));
    f32 rz = (tz * qw) + (((tw * nqz) + (tx * nqy)) - (ty * nqx));
    *(f32*)(arg0 + 0x0) = rx + *(f32*)(xf + 0x0);
    *(f32*)(arg0 + 0x4) = ry + *(f32*)(xf + 0x4);
    *(f32*)(arg0 + 0x8) = rz + *(f32*)(xf + 0x8);
}

// 0x800C509C
// Slerps the pose quaternions at the +0x264 and +0x268 indices (scaled by farg0 / the object's
// duration), then multiplies arg0 by the conjugate of an axis-angle rotation about +Y.
void LineTrackPiece_GetRotation(f32* arg0, u8* arg1, f32 farg0) {
    f32 scale = farg0 / (*(VFnF32*)(*(u8**)arg1 + 0xD0))(arg1);
    f32 q1[4] = { lbl_805FE3B0, lbl_805FE3B0, lbl_805FE3B0, lbl_805FE3B4 };
    f32 q2[4];
    s32 i264 = *(s32*)(arg1 + 0x264);
    if (i264 >= 0) fn_8014474C(*(u8**)(arg1 + 0x98) + i264 * 0xC8 + 0x38, q1);
    s32 i268 = *(s32*)(arg1 + 0x268);
    fn_8014474C(*(u8**)(arg1 + 0x98) + i268 * 0xC8 + 0x38, q2);
    fn_80145F9C(arg0, q1, q2, scale);

    Vec3 axis = { lbl_805FE3B0, lbl_805FE3B4, lbl_805FE3B0 };
    Quat qa;
    QuatFromAxisAngle(&qa, &axis, lbl_805FE3D8 * *(f32*)(arg1 + 0x2B4));
    f32 qx = -qa.x;
    f32 qy = -qa.y;
    f32 qz = -qa.z;
    f32 qw = qa.w;

    f32 ax = arg0[0];
    f32 ay = arg0[1];
    f32 az = arg0[2];
    f32 aw = arg0[3];
    arg0[0] = ay * qz + aw * qx + ax * qw - az * qy;
    arg0[1] = az * qx + ay * qw + aw * qy - ax * qz;
    arg0[2] = az * qw + aw * qz + ax * qy - ay * qx;
    arg0[3] = aw * qw - ax * qx - ay * qy - az * qz;
}
}

// 0x800C5450
extern "C" f32 DistanceTrackRing_GetDistance(u8* a3) {
    return *(f32*)(a3 + 0xD8);
}

extern "C" {
// 0x800C54A0
// Time left inside the clip that contains time t (from the virtual at (+0xD4)+0x20): walks the
// clip ring subtracting each clip's length (slot +0xD0) until t fits; returns the remainder (or
// the clip length when the remainder is within epsilon of zero).
f32 DistanceTrackRing_GetRemainingInPiece(u8* arg0) {
    f32 t = (*(FnF0*)(*(u8**)(arg0 + 0xD4) + 0x20))(arg0);
    u8* cur = RingFirst(arg0);
    while (t > (*(FnF0*)(*(u8**)cur + 0xD0))(cur)) {
        t -= (*(FnF0*)(*(u8**)cur + 0xD0))(cur);
        if (t > lbl_805FE3E4 && t < lbl_805FE3E8) {
            return (*(FnF0*)(*(u8**)cur + 0xD0))(cur);
        }
        cur = RingNext(arg0);
    }
    return t;
}

// 0x800C5708
// Walks the ring from the tail element backwards, subtracting each element's duration (slot +0xD0)
// from t until t fits; evaluates that element at the remaining time (slot +0xD4). If t lands within
// 0.0001 of an element boundary, hands off to fn_800C176C instead.
void DistanceTrackRing_GetPosition(f32* arg0, u8* arg1, f32 farg0) {
    f32 t = farg0;
    u8* obj = RingSeekTail(arg1);
    for (;;) {
        f32 d = (*(DurFn*)(*(u8**)obj + 0xD0))(obj);
        if (!(t > d)) {
            (*(EvalFn*)(*(u8**)obj + 0xD4))(arg0, obj, t);
            return;
        }
        t -= (*(DurFn*)(*(u8**)obj + 0xD0))(obj);
        if (t > -0.0001f && t < 0.0001f) {
            fn_800C176C(arg0, obj);
            return;
        }
        obj = RingStepBack(arg1);
    }
}

// 0x800C597C
// Same walk as DistanceTrackRing_GetRemainingInPiece over the ring of arg1 with the time dt given: once dt fits inside a
// clip, samples that clip (virtual +0xD8) at the remaining time into arg0.
void DistanceTrackRing_GetRotationAt(u8* arg0, u8* arg1, f32 dt) {
    u8* cur = RingFirst(arg1);
    while (dt > (*(FnF0*)(*(u8**)cur + 0xD0))(cur)) {
        dt -= (*(FnF0*)(*(u8**)cur + 0xD0))(cur);
        cur = RingNext(arg1);
    }
    (*(FnClipSample*)(*(u8**)cur + 0xD8))(arg0, cur, dt);
}

// 0x800C5B98
// Same ring walk as DistanceTrackRing_GetPosition starting from t = total duration (slot +0x20 of arg1's +0xD4
// object); locates the element at t, evaluates its quaternion and writes the negated Y axis of it.
void DistanceTrackRing_GetDirection(f32* arg0, u8* arg1) {
    f32 t = (*(RootDurFn*)(*(u8**)(arg1 + 0xD4) + 0x20))(arg1);
    u8* obj = RingSeekTail(arg1);
    for (;;) {
        f32 d = (*(DurFn*)(*(u8**)obj + 0xD0))(obj);
        if (!(t > d)) break;
        t -= (*(DurFn*)(*(u8**)obj + 0xD0))(obj);
        if (t > -0.0001f && t < 0.0001f) {
            t = (*(DurFn*)(*(u8**)obj + 0xD0))(obj);
            break;
        }
        obj = RingStepBack(arg1);
    }
    u8* cur = TrackRing_GetCurrentPiece(arg1);
    Quat q;
    (*(QuatEvalFn*)(*(u8**)cur + 0xD8))(&q, cur, t);
    Vec3 axis = QuatGetAxisY(&q);
    f32 unused[3];
    Quat_GetMatrixAxis(unused, (u8*)&q);
    arg0[0] = -axis.x;
    arg0[1] = -axis.y;
    arg0[2] = -axis.z;
}
}

#include "game/character.h"
#include "revolution.h"
#include "game/part.h"
#include <stdlib.h>

extern "C" {
extern f32 lbl_805FEC70;            // 0x805FEC70 (0.0f)
}

extern "C" void TrackPiece_Reset(u8*);

extern "C" {
// Ring buffer of 0x1C-byte spline segments at owner+0xAF8: flag at +0, tail at +8, head at +0xC,
// capacity at +0x10, data pointer at +0x14.
static u8* Ring213Entry(u8* o, s32 idx) {
    s32 cap = *(s32*)(o + 0xB08);
    if (idx < 0 || !(idx < cap)) return NULL;
    s32 lo = *(s32*)(o + 0xB00);
    s32 hi = idx;
    s32 x = idx;
    if (idx < lo) {
        x = idx + cap;
        hi = idx + cap;
    }
    if (lo > x || x > hi) return NULL;
    return *(u8**)(o + 0xB0C) + idx * 0x1C;
}

// Appends a segment slot: advances the head, returns the new slot (NULL when the ring is full).
static u8* Ring213Push(u8* o) {
    s32 tail = *(s32*)(o + 0xB00);
    s32 nh = (*(s32*)(o + 0xB04) + 1) % *(s32*)(o + 0xB08);
    if (tail == nh) return NULL;
    *(s32*)(o + 0xB04) = nh;
    if (tail < 0) {
        *(s32*)(o + 0xB00) = nh;
        *(s32*)(o + 0xAF8) = 1;
    }
    return Ring213Entry(o, *(s32*)(o + 0xB04));
}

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

// Entry `idx` (0x1C bytes) of the ring buffer at self+0xAF8, or NULL when the index is not in
// the occupied span.
static u8* RingEntry(u8* self, s32 idx) {
    if (!RingIndexValid(self + 0xAF8, idx)) return NULL;
    return *(u8**)(self + 0xB0C) + idx * 0x1C;
}
}

// 0x800C4220
extern "C" void PathTrackPiece_Reset(u8* a3) {
    TrackPiece_Reset(a3);
}

// 0x8010B4AC
extern "C" void SegmentRing_Construct(u8* a3) {
    f32 t0 = lbl_805FEC70;
    *(s32*)(a3 + 0x4) = 0;
    *(f32*)(a3 + 0x0) = t0;
}

extern "C" {
// 0x8010B50C
// Looks up entry arg1->idx in the ring at +0xB0C (start/end window at +0xB00/+0xB04, count at +0xB08)
// and writes its position (3 floats at +0xC..+0x14) to out. Entry is NULL when out of range.
void SegmentRing_GetPosition(u8* out, u8* arg1) {
    s32 idx = *(s32*)(arg1 + 0x4);
    s32 pos = idx;
    s32 n = 0;
    s32 ok = 0;
    s32 lo;
    s32 hi;
    u8* p = NULL;

    if (idx >= 0) {
        n = *(s32*)(arg1 + 0xB08);
        if (idx < n) {
            hi = *(s32*)(arg1 + 0xB04);
            lo = *(s32*)(arg1 + 0xB00);
            if (hi < lo) {
                if (idx <= hi) {
                    pos = idx + n;
                }
                hi += n;
            }
            ok = (lo <= pos && pos <= hi) ? 1 : 0;
        }
    }
    if (ok != 0) {
        p = *(u8**)(arg1 + 0xB0C) + idx * 0x1C;
    }
    *(f32*)(out + 0x0) = *(f32*)(p + 0xC);
    *(f32*)(out + 0x4) = *(f32*)(p + 0x10);
    *(f32*)(out + 0x8) = *(f32*)(p + 0x14);
}

// 0x8010B5A0
// Fills the 100-entry ring of 0x1C-byte segment records at arg0+8 from the segment list in arg1:
// each entry gets the start point, the start-to-end delta and its length. Returns arg0.
// (The original square root is a frsqrte + two Newton steps; sqrtf matches to float precision.)
u8* SegmentRing_Fill(u8* arg0, u8* arg1) {
    s32 n = *(s32*)(arg1 + 0x24) - 1;
    s32 off = 0;
    *(s32*)(arg0 + 0xB08) = 100;
    *(u8**)(arg0 + 0xB0C) = arg0 + 8;
    *(s32*)(arg0 + 0xB04) = -1;
    *(s32*)(arg0 + 0xB00) = -1;
    *(s32*)(arg0 + 0xAFC) = 0;
    if (n > 0) {
        do {
            // Ring push (inlined): advance the tail unless the ring is full.
            u8* slot;
            s32 head = *(s32*)(arg0 + 0xB00);
            s32 cap = *(s32*)(arg0 + 0xB08);
            s32 next = (*(s32*)(arg0 + 0xB04) + 1) % cap;
            if (head == next) {
                slot = NULL;
            } else {
                *(s32*)(arg0 + 0xB04) = next;
                if (head < 0) {
                    *(s32*)(arg0 + 0xB00) = next;
                    *(s32*)(arg0 + 0xAF8) = 1;
                }
                s32 idx = *(s32*)(arg0 + 0xB04);
                s32 ok = 0;
                if (idx >= 0 && idx < *(s32*)(arg0 + 0xB08)) {
                    s32 h = *(s32*)(arg0 + 0xB00);
                    s32 lo = idx;
                    s32 hi = idx;
                    if (idx < h) {
                        lo = idx + *(s32*)(arg0 + 0xB08);
                        hi = idx + *(s32*)(arg0 + 0xB08);
                    }
                    if (!(h > lo) && !(lo > hi)) ok = 1;
                }
                if (ok) {
                    slot = *(u8**)(arg0 + 0xB0C) + idx * 0x1C;
                } else {
                    slot = NULL;
                }
            }
            u8* seg = *(u8**)arg1 + off;
            f32 px = *(f32*)(seg + 0xC);
            f32 py = *(f32*)(seg + 0x10);
            f32 pz = *(f32*)(seg + 0x14);
            *(f32*)(slot + 0x0) = px;
            *(f32*)(slot + 0x4) = py;
            *(f32*)(slot + 0x8) = pz;
            f32 dx = *(f32*)(seg + 0x34) - *(f32*)(seg + 0xC);
            f32 dy = *(f32*)(seg + 0x38) - *(f32*)(seg + 0x10);
            f32 dz = *(f32*)(seg + 0x3C) - *(f32*)(seg + 0x14);
            *(f32*)(slot + 0xC) = dx;
            *(f32*)(slot + 0x10) = dy;
            *(f32*)(slot + 0x14) = dz;
            f32 len2 = dz * dz + (dx * dx + dy * dy);
            f32 len;
            if (len2 <= lbl_805FEC70) {
                len = lbl_805FEC70;
            } else {
                len = (f32)sqrt((f64)len2);
            }
            off += 0x28;
            *(f32*)(slot + 0x18) = len;
            n -= 1;
        } while (n != 0);
    }
    *(s32*)(arg0 + 0x4) = 0;
    *(f32*)(arg0 + 0x0) = lbl_805FEC70;
    return arg0;
}

// 0x8010B7C8
// Fills a ring buffer of 0x1C-byte trail segments (at +8, capacity +0xB08) from the source
// segment list: start point, direction transformed by the 3x3 at arg2, and length.
void SegmentRing_FillTransformed(u8* arg0, u8* arg1, u8* arg2) {
    s32 count = *(s32*)(arg1 + 0x24) - 1;
    *(u8**)(arg0 + 0xB0C) = arg0 + 8;
    *(s32*)(arg0 + 0xB08) = 0x64;
    *(s32*)(arg0 + 0xB04) = -1;
    *(s32*)(arg0 + 0xB00) = -1;
    *(s32*)(arg0 + 0xAFC) = 0;
    if (count > 0) {
        s32 off = 0;
        s32 i;
        for (i = 0; i < count; i++) {
            u8* e;
            s32 tail = *(s32*)(arg0 + 0xB00);
            s32 cap = *(s32*)(arg0 + 0xB08);
            s32 next = (*(s32*)(arg0 + 0xB04) + 1) % cap;
            if (tail == next) {
                e = NULL;   // ring full
            } else {
                *(s32*)(arg0 + 0xB04) = next;
                if (tail < 0) {
                    *(s32*)(arg0 + 0xB00) = next;
                    *(s32*)(arg0 + 0xAF8) = 1;
                }
                s32 head = *(s32*)(arg0 + 0xB04);
                s32 valid = 0;
                if (head >= 0 && head < *(s32*)(arg0 + 0xB08)) {
                    s32 t = *(s32*)(arg0 + 0xB00);
                    s32 lo = head;
                    s32 hi = head;
                    if (head < t) {
                        lo = head + *(s32*)(arg0 + 0xB08);
                        hi = head + *(s32*)(arg0 + 0xB08);
                    }
                    if (t <= lo && lo <= hi) valid = 1;
                }
                e = valid ? *(u8**)(arg0 + 0xB0C) + head * 0x1C : NULL;
            }
            u8* src = *(u8**)arg1 + off;
            f32 px = *(f32*)(src + 0xC);
            f32 py = *(f32*)(src + 0x10);
            f32 pz = *(f32*)(src + 0x14);
            *(f32*)(e + 0x0) = px + *(f32*)(arg2 + 0x24);
            *(f32*)(e + 0x4) = py + *(f32*)(arg2 + 0x28);
            *(f32*)(e + 0x8) = pz + *(f32*)(arg2 + 0x2C);
            f32 dx = *(f32*)(src + 0x34) - *(f32*)(src + 0xC);
            f32 dy = *(f32*)(src + 0x38) - *(f32*)(src + 0x10);
            f32 dz = *(f32*)(src + 0x3C) - *(f32*)(src + 0x14);
            f32 rx = (*(f32*)(arg2 + 0x18) * dz) + ((*(f32*)(arg2 + 0x0) * dx) + (*(f32*)(arg2 + 0xC) * dy));
            *(f32*)(e + 0xC) = rx;
            f32 ry = (*(f32*)(arg2 + 0x1C) * dz) + ((*(f32*)(arg2 + 0x4) * dx) + (*(f32*)(arg2 + 0x10) * dy));
            f32 len2 = (dz * dz) + ((dx * dx) + (dy * dy));
            *(f32*)(e + 0x10) = ry;
            f32 rz = (*(f32*)(arg2 + 0x20) * dz) + ((*(f32*)(arg2 + 0x8) * dx) + (*(f32*)(arg2 + 0x14) * dy));
            *(f32*)(e + 0x14) = rz;
            f32 len = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
            off += 0x28;
            *(f32*)(e + 0x18) = len;
        }
    }
    *(s32*)(arg0 + 0x4) = 0;
    *(f32*)(arg0 + 0x0) = 0.0f;
}
}

// 0x8010BB54
extern "C" void SegmentRing_Clear(u8* a3) {
    *(s32*)(a3 + 0xB04) = -1;
    *(s32*)(a3 + 0xB00) = -1;
}

extern "C" {
// 0x8010BB64
// Appends one segment per point pair of arg1 to the ring buffer in arg0: start position is the
// newest ring segment's position advanced by its direction scaled len/len, delta is the point
// delta rotated by the 3x3 matrix arg2 (columns summed), then its length at +0x18.
void SegmentRing_Append(u8* arg0, u8* arg1, u8* arg2) {
    s32 off = 0;
    s32 n = *(s32*)(arg1 + 0x24) - 1;
    if (n <= 0) return;
    do {
        u8* cur = Ring213Entry(arg0, *(s32*)(arg0 + 0xB04));
        u8* out = Ring213Push(arg0);
        f32 len = *(f32*)(cur + 0x18);
        f32 s = len / len;
        *(f32*)(out + 0x0) = *(f32*)(cur + 0x0) + *(f32*)(cur + 0xC) * s;
        *(f32*)(out + 0x4) = *(f32*)(cur + 0x4) + *(f32*)(cur + 0x10) * s;
        *(f32*)(out + 0x8) = *(f32*)(cur + 0x8) + *(f32*)(cur + 0x14) * s;
        u8* p = *(u8**)arg1 + off;
        f32 dx = *(f32*)(p + 0x34) - *(f32*)(p + 0xC);
        f32 dy = *(f32*)(p + 0x38) - *(f32*)(p + 0x10);
        f32 dz = *(f32*)(p + 0x3C) - *(f32*)(p + 0x14);
        *(f32*)(out + 0xC) = *(f32*)(arg2 + 0x18) * dz + (*(f32*)(arg2 + 0x0) * dx + *(f32*)(arg2 + 0xC) * dy);
        *(f32*)(out + 0x10) = *(f32*)(arg2 + 0x1C) * dz + (*(f32*)(arg2 + 0x4) * dx + *(f32*)(arg2 + 0x10) * dy);
        *(f32*)(out + 0x14) = *(f32*)(arg2 + 0x20) * dz + (*(f32*)(arg2 + 0x8) * dx + *(f32*)(arg2 + 0x14) * dy);
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        *(f32*)(out + 0x18) = (len2 <= 0.0f) ? 0.0f : sqrtf(len2);
        off += 0x28;
    } while (--n != 0);
}

// 0x8010BFB8
// Advances a timeline by dt over a ring of keyed segments (duration float at +0x18 of each
// 0x1C-byte entry): the elapsed time at +0 accumulates; when it passes the current segment's
// duration the cursor at +4 moves on (wrapping at 100) and the remainder carries into the next
// segment. Stops at the last (newest) segment, clamping the time to its duration.
void SegmentRing_AdvanceTime(u8* self, f32 dt) {
    while (dt > 0.0f) {
        u8* cur = RingEntry(self, *(s32*)(self + 4));
        f32 t = *(f32*)self + dt;
        *(f32*)self = t;
        if (t < *(f32*)(cur + 0x18)) {
            dt = 0.0f;
        } else {
            u8* last = RingEntry(self, *(s32*)(self + 0xB04));
            u8* now = RingEntry(self, *(s32*)(self + 4));
            if (last == now) {
                dt = 0.0f;
                *(f32*)self = *(f32*)(cur + 0x18);
            } else {
                s32 next = *(s32*)(self + 4) + 1;
                dt = *(f32*)self - *(f32*)(cur + 0x18);
                *(f32*)self = 0.0f;
                *(s32*)(self + 4) = next;
                if (next >= 0x64) *(s32*)(self + 4) = 0;
            }
        }
    }
}
}

extern "C" {
f32 TrackRing_GetTotalLength(u8* a);                                    // 0x800C3E84

extern f32 lbl_805FE3E0;

u8*     fn_8006FBDC(void);

u8*     TrackPieceGroups_PickFree(u8** obj, s32 kind);

extern f32 lbl_805FDE40;

s32   TrackRing_ShouldDropPiece(u8* p, u8* v);                                // 0x800C2AB0 (signature guessed from call)

u8*   TrackRing_GetCurrentPiece(u8* p);                                       // 0x800C2FF0

u32 TrackPieceGroups_GetEntry(u8* a3, s32 a4);                            // 0x800C2618

u8* TrackPieceGroups_PickFreeInEntry(u8* p);                                     // 0x800C2028 (defined in draft_800Cd.cpp)
}

extern "C" void SegmentRing_AdvanceTime(u8*, f32);

extern "C" void SegmentRing_GetPosition(u8*, u8*);

extern "C" {
// 0x8009B780
// Looks up the entry at index 1 via TrackPieceGroups_GetEntry and passes it to TrackPieceGroups_PickFreeInEntry.
void fn_8009B780(u8* p) {
    TrackPieceGroups_PickFreeInEntry((u8*)(uintptr_t)TrackPieceGroups_GetEntry(p, 1));
}

// 0x8009F66C
// Picks the next state for the record: state 0 when the target flag is set or the timer is positive, else 2.
void BuzzsawTileSetPool_PickNext(u8* arg0) {
    if (fn_8006FBDC() == NULL) {
        s32 k = *(s32*)(arg0 + 0x14);
        *(s32*)(arg0 + 0x14) = k + 1;
        TrackPieceGroups_PickFree((u8**)arg0, 0);
        return;
    }
    if (*(f32*)(fn_8006FBDC() + 0xCD0) > lbl_805FDE40) {
        s32 k2 = *(s32*)(arg0 + 0x14);
        *(s32*)(arg0 + 0x14) = k2 + 1;
        TrackPieceGroups_PickFree((u8**)arg0, 0);
        return;
    }
    TrackPieceGroups_PickFree((u8**)arg0, 2);
}

// 0x8009F894
// Returns 0 if the value at arg0 already equals arg1, otherwise stores arg1 via TrackRing_ShouldDropPiece.
s32 BuzzsawTrack_ShouldDropPiece(u8* arg0, u8* arg1) {
    if (TrackRing_GetCurrentPiece(arg0) == arg1) {
        return 0;
    }
    return TrackRing_ShouldDropPiece(arg0, arg1);
}
}

// 0x800A23EC
extern "C" u8* fn_800A23EC(u8* a3) {
    return TrackPieceGroups_PickFree((u8**)a3, 2);
}

// 0x800A23F4
extern "C" u8* BuzzsawTileSetPool_PickFirst(u8* a3) {
    return TrackPieceGroups_PickFree((u8**)a3, 1);
}

// The next three hand the embedded object at +0xD8 on.
// 0x800C4480
extern "C" void PathTrackRing_Advance(u8* a3, f32 f1) { SegmentRing_AdvanceTime(a3 + 0xD8, f1); }

// 0x800C4498
extern "C" void ExWorldWireTrack_GetDirection(u8* a3, u8* a4) { SegmentRing_GetPosition(a3, a4 + 0xD8); }

extern "C" {
// 0x800C53B0
void DistanceTrackRing_Advance(u8* arg0, f32 farg0) {
    f32 m;
    f32 c;
    f32 t;
    f32 r;

    m = TrackRing_GetTotalLength(arg0);
    c = lbl_805FE3E0;
    t = *(f32*)(arg0 + 0xD8) + farg0;
    if (m > c) {
        if (t < c) {
            r = c;
        } else if (t > m) {
            r = m;
        } else {
            r = t;
        }
    } else {
        if (t < m) {
            r = m;
        } else if (t > c) {
            r = c;
        } else {
            r = t;
        }
    }
    *(f32*)(arg0 + 0xD8) = r;
}
}

// 0x800CD778
extern "C" u8* Stitching_TileGroups_PickFirst(u8* a3) {
    return TrackPieceGroups_PickFree((u8**)a3, 0);
}

// 0x800CD780
extern "C" u8* fn_800CD780(u8* a3) {
    return TrackPieceGroups_PickFree((u8**)a3, 4);
}

extern "C" {
extern s32 lbl_803C6E48;

extern s32 lbl_803C6E58;

extern f32 lbl_805FE3EC;
}

extern "C" {
// 0x800C5294
void fn_800C5294(void) {
    *(f32*)((u8*)&lbl_803C6E48 + 0x0) = lbl_805FE3B0;
    *(f32*)((u8*)&lbl_803C6E48 + 0x4) = lbl_805FE3B4;
    *(f32*)((u8*)&lbl_803C6E48 + 0x8) = lbl_805FE3B0;
}

// 0x800C5E70
void fn_800C5E70(void) {
    *(f32*)((u8*)&lbl_803C6E58 + 0x0) = lbl_805FE3E0;
    *(f32*)((u8*)&lbl_803C6E58 + 0x4) = lbl_805FE3EC;
    *(f32*)((u8*)&lbl_803C6E58 + 0x8) = lbl_805FE3E0;
}
}
