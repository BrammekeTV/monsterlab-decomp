// Mixed functions: id-name record reset, quaternion axis, widget child lists, robot answer
// reveal, and assorted 0x8007xxxx - 0x8011xxxx helpers (draft_miss60).
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct ScopedLock { u8 pad[4]; };  // as in props.cpp

struct StringTable {
    const char** strings;
    u8           pad[8];
    u32          count;     // 0x0C
};

extern "C++" void*        gScreenSets;     // 0x805FB654
extern "C++" StringTable* gStringTable;    // 0x805FB910

extern "C" {

void*  MemAllocDefault(u32 size);                                      // 0x801D4650

s32    Experiment_GetGrade(void* ray);                                        // 0x80070458

void   ScopedLockCtor(ScopedLock* l);                                  // 0x801F5384
void   ScopedLockDtor(ScopedLock* l, s32 flags);                       // 0x801F53B0

void*  ScreenSetFindWidget(void* set, u32 hash);                       // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                  // 0x8018D1E4

s32    TextIdFromHash(u32 hash);                                       // 0x80120D34
void   TextureRelease(void* tex);                                      // 0x80184028
u32    RandomU32(void);
void   UIElement_PlayUIAnim(u32 element, u32 anim);
void   UIImage_SetTexture(u32 a0, BOOL a1);                            // 0x80191B68
void   UIScreen_PopScreen(u32 hash);
void   UIScreen_Push(u32 hash);

BOOL   ZoneIsLoaded(void* world, s32 zone);                            // 0x8012F408

BOOL   EntityRefreshLinks(void* entity);                               // 0x8012CDFC
void   SpawnEntity(void* a0);

f32    Stitching_Slot_DistanceSqTo(u8* obj, f32* pos);                                 // 0x800C7408
void   fn_800C719C(u8* entry);                                         // 0x800C719C

s32    PointVsTaperedCapsule(u8* self, void* a, f32* pa, f32* pb, f32* out, f32 dt, f32 fa, f32 fb);  // 0x800DE780
void   TexturePopup_UpdateCounter(u8* self);                                          // 0x800E6684
void   PartInfoPanel_Refresh(u8* self);                                          // 0x800E6CD0
s32    fn_80109A0C(s32 id);                                            // 0x80109A0C

s32    Zone_RegisterObject(u8* world, u8* obj, s32 a, s32 b);                  // 0x8012E420

BOOL   ScreenSet_HasScreen(void* set, void* w);                                // 0x80198C34

void   fn_801B4EA4(u8* obj, s32 flag);                                 // 0x801B4EA4
s32    VerletSystem_Step(u8* obj, f64 dt);                                   // 0x801D0C04

u8*    TemplateTable_Find(u8* p, u32 key);                                    // 0x801DB2E4
void*  fn_801DB194(u8* tmpl);                                          // 0x801DB194

void   SaveRemoveNotice(u8* p, u32 id);
}

extern StringTable* gStringTable2;            // 0x805FB90C
extern u8           gWorldState[];            // 0x803E6D00
extern f32          lbl_803473A0[];
extern f32          lbl_803473B0[];
extern f32          lbl_803473C0[];
extern const char   gStrNotFound[];           // "Not found"
extern const char   gStrNotFoundUpper[];           // "NOT FOUND"

extern char         gAssetNameBuffer[];           // 0x803C7130 (asset name buffer)

extern const char   gEmptyString[];           // empty string

extern u8*          lbl_805FBBE0;             // save block pointer

extern "C" {

extern "C" {
s32 TextureLoadQueue_Poll(void* slot);  // 0x80109600
}

// 0x801455E0
// Writes three components of a rotation-matrix row/column from quaternion q (x,y,z,w) to out.
void Quat_GetMatrixAxis(f32* out, u8* q) {
    f32 x = *(f32*)(q + 0x0);
    f32 y = *(f32*)(q + 0x4);
    f32 z = *(f32*)(q + 0x8);
    f32 w = *(f32*)(q + 0xC);
    f32 x2 = 2.0f * x;
    f32 y2 = 2.0f * y;
    f32 z2 = 2.0f * z;
    out[1] = z2 * y - x2 * w;
    out[0] = z2 * x + y2 * w;
    out[2] = 1.0f - (x2 * x + y2 * y);
}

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

// 0x800C7A70
// Nearest active entry of the second table (0x7E4, count at +0x1788) to pos.
u8* Stitching_Objects_FindNearestItem(u8* self, f32* pos) {
    return NearestActiveEntry(self + 0x7E4, *(s32*)(self + 0x1788), pos);
}

// Ring-buffer slot check used by fn_800C7C98: is `idx` inside the occupied span [S+8, S+0xC]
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

// 0x800C7C98
// Walks the ring buffer of object pointers in the block at +0x2F04 (+0x64) from its newest slot
// backwards to the oldest, and returns the object whose position (obj->+4) is nearest to pos.
u8* fn_800C7C98(u8* self, f32* pos) {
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

// 0x800C8334
// If the squared distance from entry `target` to `pos` is within the limit table value
// (lbl_803473A0[Experiment_GetGrade()]), adds the matching bonus from lbl_803473C0 (scaled by
// lbl_803473B0 when the distance is almost zero) to the float at +0xC, calls fn_800C719C on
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
        fn_800C719C(target);
        return 1;
    }
    return 0;
}

// 0x800D8D00
// Builds the segment table (0x1C bytes each) for a set of paths: total segment count (sum of
// point count - 1) at +0xC, table at +8, total length at +0x20. Each segment holds the start
// position (first segment from the point's +0xC, later ones start at previous start + delta),
// the delta vector to the next point (+0xC..+0x14) and its length at +0x18.
void PathCamera_BuildSegments(u8* self, u8** paths, u32 count) {
    *(s32*)(self + 0xC) = 0;
    for (u32 i = 0; i < count; i++) {
        *(s32*)(self + 0xC) = *(s32*)(self + 0xC) + *(s32*)(paths[i] + 0x24) - 1;
    }
    *(void**)(self + 8) = MemAllocDefault(*(s32*)(self + 0xC) * 0x1C);
    s32 seg = 0;
    *(f32*)(self + 0x20) = 0.0f;
    for (u32 i = 0; i < count; i++) {
        s32 npts = *(s32*)(paths[i] + 0x24) - 1;
        for (s32 k = 0; k < npts; k++, seg++) {
            u8* pts = *(u8**)paths[i] + k * 0x28;
            u8* out = *(u8**)(self + 8) + seg * 0x1C;
            if (seg == 0) {
                *(f32*)(out + 0x0) = *(f32*)(pts + 0xC);
                *(f32*)(out + 0x4) = *(f32*)(pts + 0x10);
                *(f32*)(out + 0x8) = *(f32*)(pts + 0x14);
            } else {
                *(f32*)(out + 0x0) = *(f32*)(out - 0x1C) + *(f32*)(out - 0x10);
                *(f32*)(out + 0x4) = *(f32*)(out - 0x18) + *(f32*)(out - 0xC);
                *(f32*)(out + 0x8) = *(f32*)(out - 0x14) + *(f32*)(out - 0x8);
            }
            f32 dx = *(f32*)(pts + 0x34) - *(f32*)(pts + 0xC);
            f32 dy = *(f32*)(pts + 0x38) - *(f32*)(pts + 0x10);
            f32 dz = *(f32*)(pts + 0x3C) - *(f32*)(pts + 0x14);
            *(f32*)(out + 0xC) = dx;
            *(f32*)(out + 0x10) = dy;
            f32 len2 = dz * dz + (dx * dx + dy * dy);
            *(f32*)(out + 0x14) = dz;
            f32 len = 0.0f;
            if (!(len2 <= 0.0f)) len = sqrtf(len2);  // original: frsqrte with two Newton steps
            *(f32*)(out + 0x18) = len;
            *(f32*)(self + 0x20) = *(f32*)(self + 0x20) + *(f32*)(out + 0x18);
        }
    }
}

// 0x800DE678
// Tests every segment (a byte pair of node indices at +0xC, count at +8, nodes of 0x14 bytes at
// +4) with PointVsTaperedCapsule and keeps the hit with the smallest distance (float at +4 of the 5-float
// result block `best`, preset to 9999). Returns 1 if any segment hit.
s32 SphereGraph_TestSegments(u8* self, void* arg1, f32* best, f32 dt) {
    f32 hit[5];
    s32 found = 0;
    best[1] = 9999.0f;
    for (s32 i = 0; i < *(s32*)(self + 0x8); i++) {
        u8* nodes = *(u8**)(self + 0x4);
        u8* idx = *(u8**)(self + 0xC) + i * 2;
        u8* nodeA = nodes + idx[0] * 0x14;
        u8* nodeB = nodes + idx[1] * 0x14;
        if (PointVsTaperedCapsule(self, arg1, (f32*)(nodeA + 4), (f32*)(nodeB + 4), hit, dt,
                        *(f32*)(nodeA + 0x10), *(f32*)(nodeB + 0x10)) != 0 &&
            hit[1] < best[1]) {
            found = 1;
            best[0] = hit[0];
            best[1] = hit[1];
            best[2] = hit[2];
            best[3] = hit[3];
            best[4] = hit[4];
        }
    }
    return found;
}

// 0x800E6468
// Per-frame update of the on-screen texture/photo widget 0x353388F2: pops it when nothing is
// queued (count at lbl_805FBBE0+0x8E8 <= 0 and +0x11 clear, releasing the held texture), else
// pushes it, advances the timer at +0x14, plays the 0x9C543022 transition animation or calls
// PartInfoPanel_Refresh once the timer passes 1.0 and swaps in a freshly loaded texture from TextureLoadQueue_Poll.
void TexturePopup_Update(u8* self, f32 dt) {
    TexturePopup_UpdateCounter(self);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* widget = ScreenSetFindWidget(set, 0x353388F2u);
    s32 queued = *(s32*)(lbl_805FBBE0 + 0x8E8);
    if (queued <= 0 && *(u8*)(self + 0x11) == 0) {
        if (widget != NULL && ScreenSet_HasScreen(set, widget) != 0 && UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            u8* tex = *(u8**)self;
            if (tex != NULL) {
                s32 rc = *(s32*)(tex + 0x24) - 1;
                *(s32*)(tex + 0x24) = rc;
                if (rc == 0) TextureRelease(tex);
                *(u8**)self = NULL;
            }
            UIScreen_PopScreen(0x353388F2u);
        }
    } else if (widget != NULL && queued > 0) {
        BOOL shown = ScreenSet_HasScreen(set, widget);
        if (shown == 0) {
            UIScreen_Push(0x353388F2u);
            shown = ScreenSet_HasScreen(set, widget);
        }
        if (shown != 0 && UIElement_IsUIAnimPlaying(0x24542991u) == 0) {
            f32 t = *(f32*)(self + 0x14) + dt;
            *(f32*)(self + 0x14) = t;
            if (t > 1.0f) {
                if (*(u8*)(self + 0x11) != 0) {
                    UIElement_PlayUIAnim(0x24542991u, 0x9C543022u);
                    *(u8*)(self + 0x11) = 0;
                    *(f32*)(self + 0x14) = 0.0f;
                    SaveRemoveNotice(lbl_805FBBE0, *(u32*)(self + 0x24));
                } else {
                    PartInfoPanel_Refresh(self);
                }
            }
            if (*(u8**)(self + 4) != NULL && fn_80109A0C(*(s32*)(self + 4)) == 0 && *(u8*)(self + 0x11) != 0) {
                *(f32*)(self + 0x14) = 0.0f;
                if (TextureLoadQueue_Poll(self + 4) != 0) {
                    u8* tex = *(u8**)(self + 4);
                    *(u8**)self = tex;
                    *(u8**)(self + 4) = NULL;
                    UIImage_SetTexture(0x5881687Au, (BOOL)(intptr_t)tex);
                    UIElement_PlayUIAnim(0x24542991u, 0x5C877396u);
                }
            }
        }
    }
}

// 0x8010A76C
// Random jitter of the entries (0x28 bytes each, count at +0x24) while flag 2 of +0x30 is set:
// counts down the timer at +0x44 (dt clamped to 0..1/30 s); when it expires picks a random
// entry with a zero state byte (+0x24, up to 5 tries) and a new timer of 3..10 s. The picked
// entry's vector at +0x18 is offset by random amounts in [20, 100] * scale (+0x3C) for the
// duration of VerletSystem_Step and then restored. Sets +0x48 to 1.
void fn_8010A76C(u8* self, f32 dt) {
    if ((*(s32*)(self + 0x30) & 2) == 0) return;
    f32 d = 0.0f;
    if (!(dt < 0.0f)) {
        d = 0.0333333f;
        if (dt <= d) d = dt;
    }
    s32 pick = -1;
    f32 saved[3];
    saved[0] = 0.0f;
    saved[1] = 0.0f;
    saved[2] = 0.0f;
    f32 timer = *(f32*)(self + 0x44) - d;
    *(f32*)(self + 0x44) = timer;
    if (timer <= 0.0f) {
        s32 tries = 5;
        s32 i;
        do {
            tries--;
            i = rand() % *(s32*)(self + 0x24);
        } while (*(u8*)(*(u8**)self + i * 0x28 + 0x24) != 0 && tries > 0);
        if (tries > 0) pick = i;
        *(f32*)(self + 0x44) = 3.0f + 7.0f * (2.3283064e-10f * (f32)RandomU32());
    }
    if (pick >= 0) {
        f32 scale = *(f32*)(self + 0x3C);
        f32 hi = 100.0f * scale;
        f32 lo = 20.0f * scale;
        u8* e = *(u8**)self + pick * 0x28;
        saved[0] = *(f32*)(e + 0x18);
        saved[1] = *(f32*)(e + 0x1C);
        saved[2] = *(f32*)(e + 0x20);
        f32 ox = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        f32 oy = lo + (hi - lo) * (2.3283064e-10f * (f32)RandomU32());
        e = *(u8**)self + pick * 0x28;
        f32 r3 = (f32)RandomU32();
        *(f32*)(e + 0x18) = *(f32*)(e + 0x18) + ox;
        *(f32*)(e + 0x1C) = *(f32*)(e + 0x1C) + oy;
        f32 oz = lo + (hi - lo) * (2.3283064e-10f * r3);
        *(f32*)(e + 0x20) = *(f32*)(e + 0x20) + oz;
    }
    VerletSystem_Step(self, d);
    if (pick >= 0) {
        u8* e = *(u8**)self + pick * 0x28;
        *(f32*)(e + 0x18) = saved[0];
        *(f32*)(e + 0x1C) = saved[1];
        *(f32*)(e + 0x20) = saved[2];
    }
    *(u8*)(self + 0x48) = 1;
}

// Entry `idx` (0x1C bytes) of the ring buffer at self+0xAF8, or NULL when the index is not in
// the occupied span.
static u8* RingEntry(u8* self, s32 idx) {
    if (!RingIndexValid(self + 0xAF8, idx)) return NULL;
    return *(u8**)(self + 0xB0C) + idx * 0x1C;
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

// 0x8010C194
// Elapsed time of the timeline: sums the durations of the ring entries from the oldest up to
// (not including) the cursor entry, plus the time within the current entry at +0.
f32 PathRing_GetElapsed(u8* self) {
    f32 sum = 0.0f;
    u8* e = RingEntry(self, *(s32*)(self + 0xB00));
    s32 cursor = *(s32*)(self + 4);
    while (e != RingEntry(self, cursor)) {
        u8* data = *(u8**)(self + 0xB0C);
        sum += *(f32*)(e + 0x18);
        s32 idx = (s32)((e - data) / 0x1C);
        if (idx == *(s32*)(self + 0xB04)) {
            e = NULL;
        } else {
            s32 next = (idx + 1) % *(s32*)(self + 0xB08);
            e = RingIndexValid(self + 0xAF8, next) ? data + next * 0x1C : NULL;
        }
    }
    return sum + *(f32*)self;
}

// Entry following `e` in the ring buffer at self+0xAF8, or NULL after the newest entry.
static u8* RingNext(u8* self, u8* e) {
    u8* data = *(u8**)(self + 0xB0C);
    s32 idx = (s32)((e - data) / 0x1C);
    if (idx == *(s32*)(self + 0xB04)) return NULL;
    s32 next = (idx + 1) % *(s32*)(self + 0xB08);
    return RingIndexValid(self + 0xAF8, next) ? data + next * 0x1C : NULL;
}

// 0x8010C354
// Samples the timeline at time t: skips whole segments (duration at +0x18) from the oldest, then
// writes position + delta * (t / duration) of the segment reached to out (3 floats; segment
// start at +0, delta at +0xC). When t runs exactly past the last segment, the last one is used
// at ratio 1.
void PathRing_SampleAt(f32* out, u8* self, f32 t) {
    u8* e = RingEntry(self, *(s32*)(self + 0xB00));
    while (e != NULL && *(f32*)(e + 0x18) < t) {
        t -= *(f32*)(e + 0x18);
        e = RingNext(self, e);
    }
    if (t > -0.0001f && t < 0.0001f && e == NULL) {
        u8* last = RingEntry(self, *(s32*)(self + 0xB04));
        f32 x = *(f32*)(last + 0);
        f32 y = *(f32*)(last + 4);
        f32 z = *(f32*)(last + 8);
        out[0] = x;
        out[1] = y;
        out[2] = z;
        f32 dur = *(f32*)(last + 0x18);
        f32 r = dur / *(f32*)(last + 0x18);
        out[0] = x + *(f32*)(last + 0xC) * r;
        out[1] = y + *(f32*)(last + 0x10) * r;
        out[2] = z + *(f32*)(last + 0x14) * r;
        return;
    }
    f32 x = *(f32*)(e + 0);
    f32 y = *(f32*)(e + 4);
    f32 z = *(f32*)(e + 8);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    f32 r = t / *(f32*)(e + 0x18);
    out[0] = x + *(f32*)(e + 0xC) * r;
    out[1] = y + *(f32*)(e + 0x10) * r;
    out[2] = z + *(f32*)(e + 0x14) * r;
}

// 0x8010C90C
// Spawns an entity from the template with id `key` at pos: takes a free entity slot, registers
// it with the world, copies the template's 0x3E-byte state block (template +0x20) into the
// entity's state (entity +4), places it at pos (also stored at +0x18 and +0xC8) with unit
// scale at +8, sets the placement flags and zone id, and runs SpawnEntity. Returns the entity
// or NULL when no template/slot/registration is available. `flag` sets state bit 0x04000000
// before registering.
void* SpawnPooledEntityFromTemplate(u32 key, f32* pos, s32 flag) {
    ScopedLock lock;
    ScopedLockCtor(&lock);
    f32 px = pos[0];
    f32 py = pos[1];
    f32 pz = pos[2];
    u8* tmpl = TemplateTable_Find(*(u8**)(*(u8**)gWorldState + 0x1A4) + 0xE4, key);
    if (tmpl == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8** slot = (u8**)fn_801DB194(tmpl);
    if (slot == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8* ent = *slot;
    if (ent == NULL) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    if (flag != 0) *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x04000000u;
    *(u8***)(ent + 0xBC) = slot;
    if (Zone_RegisterObject(gWorldState, ent, *(u8*)(*(u8**)(ent + 4) + 0x34), 0) == 0) {
        ScopedLockDtor(&lock, -1);
        return NULL;
    }
    u8* src = *(u8**)(tmpl + 0x20);
    u8* dst = *(u8**)(ent + 4);
    for (s32 o = 0; o < 0x30; o += 4) *(u32*)(dst + o) = *(u32*)(src + o);
    *(u16*)(dst + 0x30) = *(u16*)(src + 0x30);
    *(u16*)(dst + 0x32) = *(u16*)(src + 0x32);
    for (s32 o = 0x34; o < 0x3E; o++) *(u8*)(dst + o) = *(u8*)(src + o);
    *(f32*)(ent + 0xC8) = px;
    *(f32*)(ent + 0xCC) = py;
    *(f32*)(ent + 0xD0) = pz;
    *(f32*)(ent + 0x18) = px;
    *(f32*)(ent + 0x1C) = py;
    *(f32*)(ent + 0x20) = pz;
    *(f32*)(ent + 0x8) = 1.0f;
    *(f32*)(ent + 0xC) = 1.0f;
    *(f32*)(ent + 0x10) = 1.0f;
    u8* st = *(u8**)(ent + 4);
    *(f32*)(st + 0x0) = px;
    *(f32*)(st + 0x4) = py;
    *(f32*)(st + 0x8) = pz;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x8000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x10000000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x4000u;
    *(u32*)(*(u8**)(ent + 4) + 0x20) |= 0x10000000u;
    u8* zone = *(u8**)(gWorldState + 0xE0);
    if (zone != NULL && ZoneIsLoaded(gWorldState, *(s32*)(zone + 0x18)) != 0) {
        *(u16*)(*(u8**)(ent + 4) + 0x30) = (u16) * (s32*)(zone + 0x18);
    }
    *(u16*)(*(u8**)(ent + 4) + 0x32) = 0;
    fn_801B4EA4(ent, 0);
    EntityRefreshLinks(ent);
    SpawnEntity(ent);
    ScopedLockDtor(&lock, -1);
    return ent;
}

// String for a text hash (or the "Not found" marker strings): the high bit of the id selects the
// second string table.
static const char* TextFromHash(u32 hash) {
    s32 id = TextIdFromHash(hash);
    if (id == -1) return gStrNotFound;
    if ((id & 0x80000000) && gStringTable2 != NULL) {
        if (gStringTable2->strings != NULL && ((u32)id & 0x7FFFFFFFu) < gStringTable2->count) {
            return gStringTable2->strings[(u32)id & 0x7FFFFFFFu];
        }
        return gEmptyString;
    }
    if (gStringTable->strings != NULL && (u32)id < gStringTable->count) {
        return gStringTable->strings[id];
    }
    if (id == -1) return gStrNotFoundUpper;
    return gEmptyString;
}

// String 0x43F of the main string table, or empty.
static const char* TextOther(void) {
    if (gStringTable->strings != NULL && gStringTable->count > 0x43F) {
        return gStringTable->strings[0x43F];
    }
    return gEmptyString;
}

// 0x8011D038
// Name text of the current selection (+0x12F4, 0..2) from the table at data+0x14D0 (8-byte
// rows, hash at +4); larger values return string 0x43F of the main table.
const char* fn_8011D038(u8* self) {
    s32 sel = *(s32*)(self + 0x12F4);
    if (sel < 3) {
        u8* row = *(u8**)(gGameDb->data + 0x14D0) + sel * 8;
        return TextFromHash(*(u32*)(row + 4));
    }
    return TextOther();
}

// 0x8011CE04
// Steps the 4-way selection at +0x12F4 by `delta`, wrapping into 0..3 (the original unrolls
// "add 4 until non-negative"), stores it also at +4 (as 1 when it is 3, else value + 2).
void BadgesBook_StepType(u8* self, s32 delta) {
    s32 x = *(s32*)(self + 0x12F4) + delta;
    if (x < 0) x &= 3;
    else if (x >= 4) x %= 4;
    *(s32*)(self + 0x12F4) = x;
    *(s32*)(self + 4) = x;
    if (x == 3) {
        *(s32*)(self + 4) = 1;
        return;
    }
    *(s32*)(self + 4) = x + 2;
}

// 0x800FA608
// Builds the asset name for a splash/logo screen in the static buffer gAssetNameBuffer and returns
// it: the strap screens (hashes 0x4771D601 / 0xDE7887BB) get "strapA_640x480_" / "strapB_640x480_"
// plus the language suffix chosen by `lang` (English / French / German / Italian / Spanish (US or
// EU by flag) / Dutch / jp; 6 and 7 add nothing); the logo hashes append "legal_sony",
// "logo_backbone", "logo_eidos", "legal" or "middleware_legal".
char* SplashScreen_BuildAssetName(u32 hash, u32 lang, s32 flag) {
    memset(gAssetNameBuffer, 0, 0xFF);
    if (hash == 0x4771D601u || hash == 0xDE7887BBu) {
        strcat(gAssetNameBuffer, hash == 0x4771D601u ? "strapA_640x480_" : "strapB_640x480_");
        if (lang <= 8) {
            switch (lang) {
            case 0: strcat(gAssetNameBuffer, flag != 0 ? "English_US" : "English"); break;
            case 1: strcat(gAssetNameBuffer, "French"); break;
            case 2: strcat(gAssetNameBuffer, "German"); break;
            case 3: strcat(gAssetNameBuffer, "Italian"); break;
            case 4: strcat(gAssetNameBuffer, flag != 0 ? "Spanish_US" : "Spanish_EU"); break;
            case 5: strcat(gAssetNameBuffer, "Dutch"); break;
            case 8: strcat(gAssetNameBuffer, "jp"); break;
            default: break;
            }
        }
    }
    switch ((s32)hash) {
    case (s32)0xFF773E76: strcat(gAssetNameBuffer, "legal_sony"); break;       // "SOny"
    case 0x689EF871: strcat(gAssetNameBuffer, "logo_backbone"); break;          // "Backbone"
    case 0x423D410B: strcat(gAssetNameBuffer, "logo_eidos"); break;             // "Eidos"
    case (s32)0xD4DFE3CE: strcat(gAssetNameBuffer, "legal"); break;             // "Nintendo"
    case (s32)0xA65C8B4C: strcat(gAssetNameBuffer, "middleware_legal"); break;
    default: break;
    }
    return gAssetNameBuffer;
}

}  // extern "C"
