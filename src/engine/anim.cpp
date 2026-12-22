#include "types.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include "game/part.h"
#include <stddef.h>
#include "engine/math.h"
#include "game/fp_convert.h"
#include "engine/rend.h"
#include "revolution.h"
#include "game/character.h"
#include "game/node_ref.h"
#include "port/port.h"
#include "engine/engine.h"
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   GameLog(int level, int category, const char* fmt, ...);   // 0x8000B2F0

const char* FormatHashString(u32 hash);                               // 0x801EB708 (hash -> name for logs)

extern u8*  gAnimSetTable;            // 0x805FB698 (anim set table: first word is the count)

int         SysSprintf(char* buf, const char* fmt, ...);

void        AnimActor_PlayClip(u8* obj, u8* entry, s32 a, s32 b, f32 c, f32 d);       // 0x8018B2CC

void BufferFree(void* p);

void  fn_8017387C(f32* out, u8* obj);                             // 0x8017387C

void  Skeleton_BuildBoneMatrices(u8* obj);                                       // 0x80173944
void  PortModPartsPose(u8* actor);                                                // PC port: a mod part's attack animation (port_mod_parts.cpp)

void  fn_8018C508(u8* p, f32 dt);                                 // 0x8018C508

extern u8  gCamera[];          // 0x8047C640 (camera)

extern u8  lbl_805FB64C;            // 0x805FB64C

extern u32 gEngineFrameCounter;            // 0x805FB854 (32-bit frame counter)

extern f32 lbl_805F9348;            // 0x805F9348

void  fn_80145F9C(f32* out, f32* a, f32* b, f32 t);            // 0x80145F9C

extern f32 lbl_805FF5A8;            // 0x805FF5A8 (time scale)
}

typedef void* (*HeapAllocFn)(s32 size, s32 align, s32 flags, s32 a4, s32 a5);

extern "C" {
void* memcpy(void* d, const void* s, size_t n);

extern u8*   gSgMem;                                         // 0x805FB608 (allocator object)

extern f32   lbl_805FF5AC;                                         // 0x805FF5AC (0.0f)

extern f32   lbl_805FF5B0;                                         // 0x805FF5B0
}

typedef void (*FreeFn)(void* p, void* heap);

extern "C" {
void SgAnimData_Destroy(u8* p);                                                                       // 0x8016A2B8

void   SgAnimPlayer_Destroy(void* p);                                                                    // 0x8017493C
}

extern f32  lbl_805FF830;                // 0x805FF830 (float constant)

extern "C" {
f32    AnimGetFrame(void* anim, f32 fps);                         // 0x8018C014

s32    TriggerDoAction(void* action, void* a1, void* a2);         // 0x801E0054

f32    fn_8018C044(u8* anim, f32 fps);                            // 0x8018C044

u32    AnimRecord_IsCurrentFrame(u8* anim);                                     // 0x8018C8CC

void AnimTrack_Sample(u8* a);  // 0x8016A788

// Releases a pooled UI slot object: drops the refcount of its resource at +0x14 (calling
// SgAnimData_Destroy when it reaches 0), clears the slot and frees it through the heap object.
static void FreeUiSlot(u8* obj) {
    u8* res = *(u8**)(obj + 0x14);
    if (res != NULL) {
        s32 rc = *(s32*)(res + 0x10) - 1;
        *(s32*)(res + 0x10) = rc;
        if (rc == 0) SgAnimData_Destroy(res);
        *(void**)(obj + 0x14) = NULL;
    }
    *(s32*)obj = 0;
    (*(FreeFn*)(gSgMem + 4))(obj, gSgMem);
}
}

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtGuard(f32 v) {
    return v <= 0.0f ? 0.0f : sqrtf(v);
}

extern "C" {
// 0x800EC7EC
// True when one of the three anim slots at +0xA0 plays the given anim and has finished
// (flag 0x10 set, flag 0x20000 clear).
s32 AnimDoneUB(void* a0, u32 a1) {
    for (s32 i = 0; i < 3; i++) {
        u8* slot = *(u8**)((u8*)a0 + 0xA0);
        if (slot != NULL && a1 == *(u32*)(slot + i * 0x24 + 4)) {
            s32 flags = *(s32*)(slot + i * 0x24 + 0x18);
            if (!(flags & 0x20000) && (flags & 0x10)) return 1;
        }
    }
    return 0;
}

// 0x801035DC
// Forwards to the object's virtual method at +0x90 (set percent complete) if there is an object.
void AnimSetPercentComplete(void* a0, f32 a1) {
    if (a0 == NULL) return;
    (*(void (**)(void*, f32))(*(u8**)a0 + 0x90))(a0, a1);
}

// 0x8016A3F8
// Resolves the entry offsets of table a0 (count at +0x10, data block at +0x14) into pointers
// stored from +0x28 on: entry i = block + *(block + *(block + 0x24) + i * 8).
void AnimTrack_ResolveKeyPointers(u8* arg0) {
    u8** out = (u8**)(arg0 + 0x28);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x10); i++) {
        u8* block = *(u8**)(arg0 + 0x14);
        s32 off = *(s32*)(block + *(s32*)(block + 0x24) + i * 8);
        *out = block + off;
        out++;
    }
}

// 0x8016A43C
// Advances each entry pointer (+0x28 on, count at +0x10) to the first key >= the current position:
// position = clamp(arg+0x24 / block+0x20 * 65535, 0, 65535). Mode (+4) 0 = 0x10-byte entries with
// the u16 key at +0x16, mode 1 = 8-byte entries with the key at +8.
void AnimTrack_SeekKeys(u8* arg0) {
    s32 mode = *(s32*)(arg0 + 0x4);
    if (mode != 0 && mode != 1) return;
    f32 ratio = *(f32*)(arg0 + 0x24) / *(f32*)(*(u8**)(arg0 + 0x14) + 0x20);
    s32 pos = (s32)lrintf(65535.0f * ratio);
    s32 limit = 0xFFFF;
    s32 clamped = pos & ~(pos >> 31);
    if (clamped <= 0xFFFF) limit = clamped;
    u32 stride = (mode == 0) ? 0x10 : 8;
    u32 keyOff = (mode == 0) ? 0x16 : 8;
    u8** slot = (u8**)(arg0 + 0x28);
    for (s32 i = 0; i < *(s32*)(arg0 + 0x10); i++) {
        while ((s32)(*(u16*)(*slot + keyOff)) < limit) *slot += stride;
        slot++;
    }
}

// 0x8016A570
// Resets (kind 0) or copies (kind 1) a block of 0x1C/0xC-byte records; other kinds do nothing.
void AnimPose_Reset(u8* arg0) {
    s32 kind = *(s32*)(arg0 + 0x4);
    if (kind == 0) {
        u8* rec = arg0 + *(s32*)(arg0 + 0x8);
        for (s32 i = 0; i < *(s32*)(arg0 + 0x10); i++) {
            *(f32*)(rec + 0x0) = lbl_805FF5AC;
            *(f32*)(rec + 0x4) = lbl_805FF5AC;
            *(f32*)(rec + 0x8) = lbl_805FF5AC;
            *(f32*)(rec + 0xC) = lbl_805FF5AC;
            *(f32*)(rec + 0x10) = lbl_805FF5AC;
            *(f32*)(rec + 0x14) = lbl_805FF5AC;
            *(f32*)(rec + 0x18) = lbl_805FF5B0;
            rec += 0x1C;
        }
    } else if (kind == 1) {
        u8* srcBase = *(u8**)(arg0 + 0x14);
        u8* src = srcBase + *(s32*)(srcBase + 0x30);
        u8* dst = arg0 + *(s32*)(arg0 + 0x8);
        for (s32 i = 0; i < *(s32*)(arg0 + 0x10); i++) {
            *(s32*)(dst + 0x0) = *(s32*)(src + 0x0);
            *(s32*)(dst + 0x4) = *(s32*)(src + 0x4);
            *(s32*)(dst + 0x8) = 0;
            src += 8;
            dst += 0xC;
        }
    }
}

// 0x8016A64C
// Advances an animation/track time (+0x24) by dt, wrapping at the track length (+0x20 of the
// track at +0x14) and flagging a wrap at +0x1C; on a backward wrap reloads the per-key pointers.
void AnimTrack_Advance(u8* p, f32 dt) {
    u8* track = *(u8**)(p + 0x14);
    if (track == NULL) return;
    if (*(s32*)(p + 0x20) != 0) return;
    f32 old = *(f32*)(p + 0x24);
    f32 t = old + dt;
    *(f32*)(p + 0x24) = t;
    if (t < 0.0f) {
        *(s32*)(p + 0x1C) = 1;
        do {
            t = *(f32*)(p + 0x24) + *(f32*)(*(u8**)(p + 0x14) + 0x20);
            *(f32*)(p + 0x24) = t;
        } while (t < 0.0f);
    } else if (t >= *(f32*)(track + 0x20)) {
        *(s32*)(p + 0x1C) = 1;
        f32 len;
        do {
            u8* tr = *(u8**)(p + 0x14);
            len = *(f32*)(tr + 0x20);
            t = *(f32*)(p + 0x24) - len;
            *(f32*)(p + 0x24) = t;
            len = *(f32*)(tr + 0x20);
        } while (t >= len);
    }
    if (*(f32*)(p + 0x24) < old) {
        u8** out = (u8**)(p + 0x28);
        s32 off = 0;
        for (s32 i = 0; i < *(s32*)(p + 0x10); i++) {
            u8* tr = *(u8**)(p + 0x14);
            s32 rel = *(s32*)(tr + *(s32*)(tr + 0x24) + off);
            off += 8;
            *out = tr + rel;
            out++;
        }
    }
    AnimTrack_SeekKeys(p);
    AnimTrack_Sample(p);
}

// 0x8016A788
// Samples a compressed key track at its current time. Mode 0 (keyframes): the time ratio
// (+0x24 / header +0x20) is scaled by lbl_805FF5A8 and clamped to 0..0xFFFF, then for each of
// the track's keys (pointer list at +0x28, count +0x10) the quantised position (3 x s16, scaled
// by the header's scale/offset floats at +hdr[0x2C]) and quaternion (4 x s16 / 32768) are
// decoded and, when the next sample is later (+0x16 > +0x6), blended with it through
// fn_80145F9C. The 0x1C-byte result (pos 3 floats + quat 4 floats) goes to the output array at
// +offset(+8). Mode 1: copies one word per key (key+4) to the output array (0xC stride, +8).
void AnimTrack_Sample(u8* a) {
    s32 mode = *(s32*)(a + 4);
    if (mode == 1) {
        u8** keys = (u8**)(a + 0x28);
        u8* out = a + *(s32*)(a + 8);
        for (s32 i = 0; i < *(s32*)(a + 0x10); i++) {
            u8* key = *keys++;
            *(s32*)(out + 8) = *(s32*)(key + 4);
            out += 0xC;
        }
        return;
    }
    if (mode < 0 || mode > 1) return;

    u8* hdr = *(u8**)(a + 0x14);
    s32 frame = 0xFFFF;
    u8** keys = (u8**)(a + 0x28);
    u8* out = a + *(s32*)(a + 8);
    s32 ft = (s32)lrintf(lbl_805FF5A8 * (*(f32*)(a + 0x24) / *(f32*)(hdr + 0x20)));
    s32 ftc = ft & ~(ft >> 31);
    if (ftc <= 0xFFFF) frame = ftc;
    f32* sc = (f32*)(hdr + *(s32*)(hdr + 0x2C));
    f32 sx = sc[0], sy = sc[1], sz = sc[2];
    f32 ox = sc[3], oy = sc[4], oz = sc[5];
    const f32 kQ = 0.00003051851f;
    for (s32 i = 0; i < *(s32*)(a + 0x10); i++) {
        u8* k = *keys++;
        f32 x = (f32) * (s16*)(k + 0x0);
        f32 y = (f32) * (s16*)(k + 0x2);
        f32 z = (f32) * (s16*)(k + 0x4);
        f32 qa[4];
        qa[0] = (f32) * (s16*)(k + 0x8) * kQ;
        qa[1] = (f32) * (s16*)(k + 0xA) * kQ;
        qa[2] = (f32) * (s16*)(k + 0xC) * kQ;
        qa[3] = (f32) * (s16*)(k + 0xE) * kQ;
        f32 pax = x * sx + ox;
        f32 pay = y * sy + oy;
        f32 paz = z * sz + oz;
        s32 dt = (s32) * (u16*)(k + 0x16) - (s32) * (u16*)(k + 0x6);
        if (dt > 0) {
            f32 x2 = (f32) * (s16*)(k + 0x10);
            f32 y2 = (f32) * (s16*)(k + 0x12);
            f32 z2 = (f32) * (s16*)(k + 0x14);
            f32 qb[4];
            qb[0] = (f32) * (s16*)(k + 0x18) * kQ;
            qb[1] = (f32) * (s16*)(k + 0x1A) * kQ;
            qb[2] = (f32) * (s16*)(k + 0x1C) * kQ;
            qb[3] = (f32) * (s16*)(k + 0x1E) * kQ;
            f32 pbx = x2 * sx + ox;
            f32 pby = y2 * sy + oy;
            f32 pbz = z2 * sz + oz;
            f32 t = (f32)(frame - (s32) * (u16*)(k + 0x6)) / (f32)dt;
            f32 inv = 1.0f - t;
            *(f32*)(out + 0x0) = pax * inv + pbx * t;
            *(f32*)(out + 0x4) = pay * inv + pby * t;
            *(f32*)(out + 0x8) = paz * inv + pbz * t;
            f32 q[4];
            fn_80145F9C(q, qa, qb, t);
            *(f32*)(out + 0xC) = q[0];
            *(f32*)(out + 0x10) = q[1];
            *(f32*)(out + 0x14) = q[2];
            *(f32*)(out + 0x18) = q[3];
        } else {
            *(f32*)(out + 0x0) = pax;
            *(f32*)(out + 0x4) = pay;
            *(f32*)(out + 0x8) = paz;
            *(f32*)(out + 0xC) = qa[0];
            *(f32*)(out + 0x10) = qa[1];
            *(f32*)(out + 0x14) = qa[2];
            *(f32*)(out + 0x18) = qa[3];
        }
        out += 0x1C;
    }
}

// Blends / copies a run of keyframe records. mode (dst+4) 0: 0x1C-byte records (position blended
// srcA*(1-t) + srcB*t, quaternion via fn_80145F9C); mode 1: 0xC-byte records copied from srcA.
// The count is limited by maxCount and by what is left in both sources; dst's used length (+0x10)
// is raised to dstStart + count.
// 0x8016ACB8
void AnimPose_Blend(u8* dst, s32 dstStart, u8* srcA, s32 aStart, u8* srcB, s32 bStart, s32 maxCount, f32 t) {
    s32 count = *(s32*)(srcA + 0x10) - aStart;
    if (maxCount < count) {
        count = maxCount;
    }
    s32 countB = *(s32*)(srcB + 0x10) - bStart;
    if (count < countB) {
        countB = count;
    }
    count = countB;
    s32 len = dstStart + count;
    if (*(s32*)(dst + 0x10) > len) {
        len = *(s32*)(dst + 0x10);
    }
    s32 mode = *(s32*)(dst + 0x4);
    *(s32*)(dst + 0x10) = len;
    if (mode == 0) {
        f32 wb = t;
        f32 wa = 1.0f - wb;
        u8* d = dst + *(s32*)(dst + 0x8) + dstStart * 0x1C;
        u8* a = srcA + *(s32*)(srcA + 0x8) + aStart * 0x1C;
        u8* b = srcB + *(s32*)(srcB + 0x8) + bStart * 0x1C;
        for (s32 i = 0; i < count; i++) {
            f32 q[4];
            *(f32*)(d + 0x0) = *(f32*)(a + 0x0) * wa + *(f32*)(b + 0x0) * wb;
            *(f32*)(d + 0x4) = *(f32*)(a + 0x4) * wa + *(f32*)(b + 0x4) * wb;
            *(f32*)(d + 0x8) = *(f32*)(a + 0x8) * wa + *(f32*)(b + 0x8) * wb;
            fn_80145F9C(q, (f32*)(a + 0xC), (f32*)(b + 0xC), t);
            a += 0x1C;
            b += 0x1C;
            *(f32*)(d + 0xC) = q[0];
            *(f32*)(d + 0x10) = q[1];
            *(f32*)(d + 0x14) = q[2];
            *(f32*)(d + 0x18) = q[3];
            d += 0x1C;
        }
    } else if (mode == 1) {
        u8* d = dst + *(s32*)(dst + 0x8) + dstStart * 0xC;
        u8* a = srcA + *(s32*)(srcA + 0x8) + aStart * 0xC;
        for (s32 i = 0; i < count; i++) {
            *(s32*)(d + 0x0) = *(s32*)(a + 0x0);
            *(s32*)(d + 0x4) = *(s32*)(a + 0x4);
            *(s32*)(d + 0x8) = *(s32*)(a + 0x8);
            a += 0xC;
            d += 0xC;
        }
    }
}

// 0x8016AFE8
// Tail-calls AnimPose_Blend (copy/blend of a pose range): dst = a, both sources start at 0, count is
// the smallest of a's count (+0xC) and the two sources' counts (+0x10).
s32 AnimPose_BlendAll(u8* a, u8* b, u8* c, f32 t) {
    s32 n = *(s32*)(a + 0xC);
    if (*(s32*)(b + 0x10) < n) n = *(s32*)(b + 0x10);
    if (*(s32*)(c + 0x10) < n) n = *(s32*)(c + 0x10);
    AnimPose_Blend(a, 0, b, 0, c, 0, n, t);
    return 0;
}

// 0x8016B024
// Copies count elements from src (starting at element srcIdx) into dst (starting at dstIdx) in a
// bone/vertex buffer; count is limited by what src holds. Raises dst's used count if needed.
// Buffer kind (+4): 0 = 0x1C-byte elements, 1 = 0xC-byte elements, other kinds copy nothing.
void AnimPose_CopyRange(u8* dst, s32 dstIdx, u8* src, s32 srcIdx, s32 maxCount) {
    s32 count = *(s32*)(src + 0x10) - srcIdx;
    if (maxCount < count) count = maxCount;
    s32 used = dstIdx + count;
    s32 oldUsed = *(s32*)(dst + 0x10);
    if (oldUsed > used) used = oldUsed;
    s32 kind = *(s32*)(dst + 0x4);
    *(s32*)(dst + 0x10) = used;
    if (kind == 1) {
        if (count <= 0) return;
        u8* d = dst + *(s32*)(dst + 0x8) + dstIdx * 0xC;
        u8* s = src + *(s32*)(src + 0x8) + srcIdx * 0xC;
        for (s32 i = 0; i < count; i++) {
            *(u32*)(d + 0x0) = *(u32*)(s + 0x0);
            *(u32*)(d + 0x4) = *(u32*)(s + 0x4);
            *(u32*)(d + 0x8) = *(u32*)(s + 0x8);
            s += 0xC;
            d += 0xC;
        }
    } else if (kind == 0) {
        if (count <= 0) return;
        u8* d = dst + *(s32*)(dst + 0x8) + dstIdx * 0x1C;
        u8* s = src + *(s32*)(src + 0x8) + srcIdx * 0x1C;
        for (s32 i = 0; i < count; i++) {
            *(f32*)(d + 0x00) = *(f32*)(s + 0x00);
            *(f32*)(d + 0x04) = *(f32*)(s + 0x04);
            *(f32*)(d + 0x08) = *(f32*)(s + 0x08);
            *(f32*)(d + 0x0C) = *(f32*)(s + 0x0C);
            *(f32*)(d + 0x10) = *(f32*)(s + 0x10);
            *(f32*)(d + 0x14) = *(f32*)(s + 0x14);
            *(f32*)(d + 0x18) = *(f32*)(s + 0x18);
            s += 0x1C;
            d += 0x1C;
        }
    }
}

// 0x8016B478
// Copies the header fields of arg1 into arg0, clamps the element count to arg0's capacity,
// then copies the two data blocks.
void AnimPose_Copy(u8* arg0, u8* arg1) {
    s32 count = *(s32*)(arg1 + 0x10);
    s32 cap = *(s32*)(arg0 + 0xC);
    if (cap < count) {
        count = cap;
    }
    *(s32*)(arg0 + 0x10) = count;
    *(void**)(arg0 + 0x14) = *(void**)(arg1 + 0x14);
    *(void**)(arg0 + 0x1C) = *(void**)(arg1 + 0x1C);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg1 + 0x24);
    memcpy(arg0 + 0x28, arg1 + 0x28, count * 4);
    memcpy(arg0 + *(s32*)(arg0 + 0x8), arg1 + *(s32*)(arg1 + 0x8),
           *(s32*)(arg0 + 0x18) * count);
}

// 0x8016B50C
// Allocates a 0x50-byte record plus kind-dependent header space and count*elemSize data
// from the allocator object (slot 0 is alloc(size, 0x10, 2, 0, 0)).
// kind 0 uses 0x1C-byte elements, kind 1 uses 0xC, others 0.
u8* AnimPose_Alloc(s32 kind, s32 count) {
    s32 elemSize = 0;
    if (kind == 0) {
        elemSize = 0x1C;
    } else if (kind == 1) {
        elemSize = 0xC;
    }
    s32 dataSize = (count * 4 + 0x37) & ~0xF;
    HeapAllocFn alloc = *(HeapAllocFn*)gSgMem;
    u8* rec = (u8*)alloc(dataSize + elemSize * count, 0x10, 2, 0, 0);
    *(s32*)(rec + 0x0) = 0x50;
    *(s32*)(rec + 0x4) = kind;
    *(s32*)(rec + 0x8) = dataSize;
    *(s32*)(rec + 0xC) = count;
    *(s32*)(rec + 0x10) = 0;
    *(s32*)(rec + 0x14) = 0;
    *(s32*)(rec + 0x18) = elemSize;
    *(s32*)(rec + 0x1C) = 0;
    *(s32*)(rec + 0x20) = 0;
    *(f32*)(rec + 0x24) = lbl_805FF5AC;
    return rec;
}

// 0x8018A5F4
// Initialises the record: three 0x24-byte sub-records at +4/+0x28/+0x4C (ids -1, scales 0.075,
// 1.0, flag 0x20000) followed by the remaining state fields.
void AnimActor_InitSlots(void* arg) {
    u8* p = (u8*)arg;
    *(s32*)(p + 0x4) = -1;
    *(s32*)(p + 0x8) = 0;
    *(f32*)(p + 0xC) = 0.0f;
    *(f32*)(p + 0x10) = 0.075f;
    *(f32*)(p + 0x14) = 0.075f;
    *(s32*)(p + 0x18) = 0;
    *(s32*)(p + 0x1C) = 0;
    *(f32*)(p + 0x20) = 1.0f;
    *(s32*)(p + 0x24) = -1;
    *(s32*)(p + 0x24) = -1;
    *(u32*)(p + 0x18) |= 0x20000;
    *(s32*)(p + 0x28) = -1;
    *(s32*)(p + 0x2C) = 0;
    *(f32*)(p + 0x30) = 0.0f;
    *(f32*)(p + 0x34) = 0.075f;
    *(f32*)(p + 0x38) = 0.075f;
    *(s32*)(p + 0x3C) = 0;
    *(s32*)(p + 0x40) = 0;
    *(f32*)(p + 0x44) = 1.0f;
    *(s32*)(p + 0x48) = -1;
    *(s32*)(p + 0x48) = -1;
    *(u32*)(p + 0x3C) |= 0x20000;
    *(s32*)(p + 0x4C) = -1;
    *(s32*)(p + 0x50) = 0;
    *(f32*)(p + 0x54) = 0.0f;
    *(f32*)(p + 0x58) = 0.075f;
    *(f32*)(p + 0x5C) = 0.075f;
    *(s32*)(p + 0x60) = 0;
    *(s32*)(p + 0x64) = 0;
    *(f32*)(p + 0x68) = 1.0f;
    *(s32*)(p + 0x6C) = -1;
    *(s32*)(p + 0x6C) = -1;
    *(u32*)(p + 0x60) |= 0x20000;
    *(s32*)(p + 0xEC) = 0;
    *(s32*)(p + 0x70) = 0;
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x74) = 0;
    *(s32*)(p + 0x78) = 0;
    *(s32*)(p + 0x7C) = 0;
    *(f32*)(p + 0x9C) = 0.0f;
    *(f32*)(p + 0x94) = 0.0f;
    *(f32*)(p + 0x98) = 0.0f;
    *(s32*)(p + 0xF0) = 0;
    *(s32*)(p + 0xA0) = 0;
    *(s32*)(p + 0xA4) = 0;
    *(f32*)(p + 0xB0) = 1.0f;
    *(f32*)(p + 0xB4) = 1.0f;
    *(f32*)(p + 0xB8) = 0.0f;
    *(f32*)(p + 0xC0) = 0.0f;
    *(f32*)(p + 0xC4) = 0.0f;
    *(f32*)(p + 0xC8) = 0.0f;
    *(f32*)(p + 0xCC) = 0.0f;
    *(f32*)(p + 0xD0) = 0.0f;
    *(f32*)(p + 0xD4) = 0.0f;
    *(s32*)(p + 0xD8) = 0;
    *(f32*)(p + 0xDC) = 0.0f;
    *(f32*)(p + 0xE0) = 0.0f;
    *(f32*)(p + 0xE4) = 0.0f;
    *(f32*)(p + 0xE8) = 1.0f;
    *(f32*)(p + 0xA8) = 0.075f;
    *(f32*)(p + 0xAC) = 0.075f;
    *(u8*)(p + 0x8C) = 0;
    *(s32*)(p + 0xBC) = 0;
}

// 0x8018A78C
// Destructor: frees the three 0x24-byte slots (each with an owned object at +0x1C) and the
// three extra slot objects at +0x74/+0x78/+0x7C, then runs the base destructor part.
void AnimActor_Destroy(u8* arg0) {
    u8* e = arg0;
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(e + 0x8) != 0) {
            SgAnimPlayer_Destroy(*(void**)(e + 0x8));
            *(void**)(e + 0x8) = NULL;
            FreeUiSlot(*(u8**)(e + 0x1C));
            *(void**)(e + 0x1C) = NULL;
        }
        e += 0x24;
    }
    for (s32 off = 0x74; off <= 0x7C; off += 4) {
        u8* slot = *(u8**)(arg0 + off);
        if (slot != NULL) {
            FreeUiSlot(slot);
            *(void**)(arg0 + off) = NULL;
        }
    }
    AnimActor_InitSlots(arg0);
}

// 0x8018A948
// Per-frame update of an animated actor: advances its animation(s), blends the secondary
// clips, steps the attached sub-records, tracks position velocity (+0xC0/+0xCC) and rebases
// the node positions against the root node.
void AnimActor_Update(u8* a, f32 dt) {
    static const u32 kHashHead = 0x91661B28u;  // "head"
    f32 pos[4];
    u8* obj = *(u8**)a;
    f32 ratio;
    if (obj != NULL) {
        u8* m = *(u8**)(obj + 0x14);
        u8* an = *(u8**)(m + 0x14);
        if (an != NULL) {
            f32 len = *(f32*)(an + 0x20);
            if (len <= 0.0f) ratio = 1.0f;
            else ratio = *(f32*)(m + 0x24) / len;
        } else {
            ratio = 0.0f;
        }
    } else {
        ratio = 0.0f;
    }
    *(f32*)(a + 0xb8) = ratio;
    if (dt != 0.0f) {
        *(u32*)(a + 0xf0) &= ~0x10u;
        *(u32*)(a + 0xbc) = gEngineFrameCounter;
    }
    obj = *(u8**)a;
    if (obj == NULL) {
        *(f32*)(a + 0xc0) = 0.0f;
        *(f32*)(a + 0xc4) = 0.0f;
        *(f32*)(a + 0xc8) = 0.0f;
        return;
    }
    if (*(s32*)(*(u8**)(obj + 0x14) + 0x14) == 0) {
        *(f32*)(a + 0xc0) = 0.0f;
        *(f32*)(a + 0xc4) = 0.0f;
        *(f32*)(a + 0xc8) = 0.0f;
        return;
    }
    if (!(*(u32*)(a + 0xf0) & 0x400)) {
        f32 t = dt * *(f32*)(a + 0xb0);
        if (t > 0.0f) {
            u8* p = *(u8**)(a + 0x78);
            if (p != NULL && *(s32*)(p + 0x14) != 0) AnimTrack_Advance(p, t);
            AnimTrack_Advance(*(u8**)(*(u8**)a + 0x14), dt * *(f32*)(a + 0xb0));
            obj = *(u8**)a;
            if (*(s32*)(*(u8**)(obj + 0x14) + 0x1c) != 0) {
                *(s32*)(a + 0xd8) = 1;
                u32 fl = *(u32*)(a + 0xf0) | 0x10;
                *(u32*)(a + 0xf0) = fl;
                if (fl & 8) {
                    *(u32*)(a + 0xf0) = fl | 0x400;
                    u8* c = *(u8**)(obj + 0x14);
                    f32 old = *(f32*)(c + 0x24);
                    f32 tm = *(f32*)(*(u8**)(c + 0x14) + 0x20);
                    while (tm < 0.0f) tm += *(f32*)(*(u8**)(c + 0x14) + 0x20);
                    u8* an2 = *(u8**)(c + 0x14);
                    while (tm > *(f32*)(an2 + 0x20)) tm -= *(f32*)(an2 + 0x20);
                    *(f32*)(c + 0x24) = tm;
                    *(s32*)(c + 0x1c) = 0;
                    if (tm < old) AnimTrack_ResolveKeyPointers(c);
                    AnimTrack_SeekKeys(c);
                    AnimTrack_Sample(c);
                }
                *(s32*)(*(u8**)(*(u8**)a + 0x14) + 0x1c) = 0;
            }
        }
    }
    f32 w = *(f32*)(a + 0x94);
    if (w > 0.0f) {
        u8* m = *(u8**)(*(u8**)a + 0x14);
        AnimPose_BlendAll(m, *(u8**)(a + 0x78), m, 1.0f - w);
    }
    fn_8017387C(pos, *(u8**)a);
    w = *(f32*)(a + 0x9c);
    if (w > 0.0f) {
        u8* m = *(u8**)(*(u8**)a + 0x14);
        AnimPose_BlendAll(m, *(u8**)(a + 0x74), m, 1.0f - w / *(f32*)(a + 0xac));
        *(f32*)(a + 0x9c) = *(f32*)(a + 0x9c) - dt;
    }
    if (*(u8*)(a + 0x8c) != 0) {
        AnimTrack_Advance(*(u8**)(a + 0x7c), *(f32*)(a + 0x88) * dt);
        if (*(s32*)(*(u8**)(a + 0x7c) + 0x1c) != 0) *(u8*)(a + 0x8c) = 0;
        if (*(u8*)(a + 0x8c) != 0) {
            u8* c = *(u8**)(a + 0x7c);
            f32 left = *(f32*)(*(u8**)(c + 0x14) + 0x20) - *(f32*)(c + 0x24);
            f32 k;
            *(f32*)(a + 0x90) = left;
            k = (left - 0.25f) / -0.25f;
            if (k < 0.0f) {
                k = 0.0f;
            } else if (k > 1.0f) {
                k = 1.0f;
            }
            s32 first = *(s32*)(a + 0x80);
            s32 last = *(s32*)(a + 0x84);
            u8* m = *(u8**)(*(u8**)a + 0x14);
            AnimPose_Blend(m, first, *(u8**)(a + 0x7c), first, m, first, last - first + 1, k);
        }
    }
    PortModPartsPose(a);   // PC port: a mod part's attack animation moves its limb
    Skeleton_BuildBoneMatrices(*(u8**)a);
    {
        u8* q = a + 4;
        for (s32 i = 0; i < 3 && *(s32*)(q + i * 0x24) != -1; i++) {
            fn_8018C508(q + i * 0x24, dt);
        }
    }
    if (*(s32*)(a + 0xd8) != 0 && !(*(u32*)(a + 0xf0) & 0x400)) {
        *(s32*)(a + 0xd8) = *(s32*)(a + 0xd8) - 1;
        *(f32*)(a + 0xc0) = *(f32*)(a + 0xcc);
        *(f32*)(a + 0xc4) = *(f32*)(a + 0xd0);
        *(f32*)(a + 0xc8) = *(f32*)(a + 0xd4);
    } else {
        f32 v[3];
        if (dt * *(f32*)(a + 0xb0) > 0.0f) {
            v[0] = pos[0] - *(f32*)(a + 0xdc);
            v[1] = pos[1] - *(f32*)(a + 0xe0);
            v[2] = pos[2] - *(f32*)(a + 0xe4);
        } else {
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
        }
        f32 sc = *(f32*)(a + 0xe8);
        f32 x = v[0] * sc;
        f32 y = v[1] * sc;
        f32 z = v[2] * sc;
        *(f32*)(a + 0xc0) = x;
        *(f32*)(a + 0xc4) = y;
        *(f32*)(a + 0xc8) = z;
        *(f32*)(a + 0xcc) = x;
        *(f32*)(a + 0xd0) = y;
        *(f32*)(a + 0xd4) = z;
    }
    *(f32*)(a + 0xdc) = pos[0];
    *(f32*)(a + 0xe0) = pos[1];
    *(f32*)(a + 0xe4) = pos[2];
    u8* m = *(u8**)(*(u8**)a + 0x14);
    u8* root = *(u8**)(*(u8**)a + 0x4);
    s32 n = *(s32*)(m + 0x10);
    u8 flag = lbl_805FB64C;
    for (s32 i = n - 1; i >= 0; i--) {
        u8* node = *(u8**)(*(u8**)a + 0x4) + i * 0x30;
        *(f32*)(node + 0x24) = *(f32*)(node + 0x24) - *(f32*)(root + 0x24);
        *(f32*)(node + 0x28) = *(f32*)(node + 0x28) - *(f32*)(root + 0x28);
        *(f32*)(node + 0x2c) = *(f32*)(node + 0x2c) - *(f32*)(root + 0x2c);
        if (flag != 0) {
            u32 id = *(u32*)(*(u8**)(*(u8**)a + 0xc) + i * 8);
            if (id == kHashHead || id == 0xBC547CD3u || id == 0x9E216B17u) {
                for (s32 o = 0; o <= 0x20; o += 4) {
                    *(f32*)(node + o) = *(f32*)(node + o) * lbl_805F9348;
                }
            }
        }
    }
    *(s32*)(gCamera + 0x88) = *(s32*)(gCamera + 0x88) + n;
}

// Scans the 0x48-byte records of the effect list for the position along the track (time 0 to the
// end in steps of 1/30) where the average distance of two marker points (indices obj+0xA0 and
// obj+0xA4) from the targets a and b is smallest, advancing/evaluating the animation track each
// step. Returns that time and sets the done flag at +0xD8.
// 0x8018AF28
f32 AnimActor_AlignPhase(u8* obj, f32* a, f32* b) {
    f32 bestT = 0.0f;
    f32 bestD = 99999.99f;
    f32 t = 0.0f;
    u8* root = *(u8**)obj;
    f32 endT = *(f32*)(*(u8**)(*(u8**)(root + 0x14) + 0x14) + 0x20);
    while (t < endT) {
        u8* track = *(u8**)(root + 0x14);
        f32 v = t;
        f32 old = *(f32*)(track + 0x24);
        if (!(t >= 0.0f)) {
            u8* clip = *(u8**)(track + 0x14);
            while (v < 0.0f) {
                v += *(f32*)(clip + 0x20);
            }
        }
        u8* clip = *(u8**)(track + 0x14);
        while (v > *(f32*)(clip + 0x20)) {
            v -= *(f32*)(clip + 0x20);
        }
        *(f32*)(track + 0x24) = v;
        *(s32*)(track + 0x1C) = 0;
        if (v < old) {
            AnimTrack_ResolveKeyPointers(track);
        }
        AnimTrack_SeekKeys(track);
        AnimTrack_Sample(track);
        Skeleton_BuildBoneMatrices(*(u8**)obj);
        root = *(u8**)obj;
        u8* base = *(u8**)(root + 0x4);
        u8* pa = base + *(s32*)(obj + 0xA0) * 0x30;
        u8* pb = base + *(s32*)(obj + 0xA4) * 0x30;
        f32 d1x = (*(f32*)(pa + 0x24) - *(f32*)(base + 0x24)) - a[0];
        f32 d1y = (*(f32*)(pa + 0x28) - *(f32*)(base + 0x28)) - a[1];
        f32 d1z = (*(f32*)(pa + 0x2C) - *(f32*)(base + 0x2C)) - a[2];
        f32 d2x = (*(f32*)(pb + 0x24) - *(f32*)(base + 0x24)) - b[0];
        f32 d2y = (*(f32*)(pb + 0x28) - *(f32*)(base + 0x28)) - b[1];
        f32 d2z = (*(f32*)(pb + 0x2C) - *(f32*)(base + 0x2C)) - b[2];
        f32 len1 = SqrtGuard(d1z * d1z + (d1x * d1x + d1y * d1y));
        f32 len2 = SqrtGuard(d2z * d2z + (d2x * d2x + d2y * d2y));
        f32 avg = 0.5f * (len1 + len2);
        if (avg < bestD) {
            bestT = t;
            bestD = avg;
        }
        t += 0.033333335f;
    }
    *(s32*)(obj + 0xD8) = 1;
    return bestT;
}

// 0x8018BE78
// Current time of the anim held in the first slot, or 0 when there is none.
f32 AnimGetTime(void* anim) {
    u8* a = *(u8**)anim;
    if (a != NULL) {
        u8* data = *(u8**)(a + 0x14);
        if (*(s32*)(data + 0x14) != 0) return *(f32*)(data + 0x24);
    }
    return 0.0f;
}

// 0x8018BEA4
// Advances an animation clock: scales the time by the anim length (wrapped into 0..length), stores
// it at +0x24 of the playback state and runs the three update steps (the first only on wrap).
void AnimPlayer_SetTimeFraction(u8* arg0, f32 farg0) {
    u8* obj = *(u8**)arg0;
    if (obj == NULL) {
        return;
    }
    u8* st = *(u8**)(obj + 0x14);
    u8* anim = *(u8**)(st + 0x14);
    if (anim == NULL) {
        return;
    }
    f32 t = *(f32*)(anim + 0x20) * farg0;
    f32 prev = *(f32*)(st + 0x24);
    while (t < lbl_805FF830) {
        t += *(f32*)(*(u8**)(st + 0x14) + 0x20);
    }
    u8* a = *(u8**)(st + 0x14);
    while (t > *(f32*)(a + 0x20)) {
        t -= *(f32*)(a + 0x20);
    }
    *(f32*)(st + 0x24) = t;
    *(s32*)(st + 0x1C) = 0;
    if (t < prev) {
        AnimTrack_ResolveKeyPointers(st);
    }
    AnimTrack_SeekKeys(st);
    AnimTrack_Sample(st);
}

// 0x8018BF60
// Wraps the animation time at +0x24 of the player held by *arg0 into [0, length), resets the
// frame counter, and runs the update steps (the first one only if the time moved backwards).
void AnimPlayer_WrapTime(u8** arg0, f32 farg0) {
    u8* p = *arg0;
    u8* r31;
    u8* q;
    f32 var;
    f32 old;

    if (p == NULL) {
        return;
    }
    r31 = *(u8**)(p + 0x14);
    if (*(u8**)(r31 + 0x14) == NULL) {
        return;
    }
    old = *(f32*)(r31 + 0x24);
    var = farg0;
    q = *(u8**)(r31 + 0x14);
    while (var < lbl_805FF830) {
        var += *(f32*)(q + 0x20);
    }
    while (var > *(f32*)(q + 0x20)) {
        var -= *(f32*)(q + 0x20);
    }
    *(f32*)(r31 + 0x24) = var;
    *(s32*)(r31 + 0x1C) = 0;
    if (var < old) {
        AnimTrack_ResolveKeyPointers(r31);
    }
    AnimTrack_SeekKeys(r31);
    AnimTrack_Sample(r31);
}

// 0x8018C07C
// Length of the animation: the f32 at +0x20 of the clip two links down, or the default constant.
f32 AnimGetLength(void* anim) {
    u8* a = *(u8**)anim;
    if (a != NULL) {
        u8* clip = *(u8**)(*(u8**)(a + 0x14) + 0x14);
        if (clip != NULL) return *(f32*)(clip + 0x20);
    }
    return 0.0f;
}

// 0x8018C3D0
// Restarts the animation referenced by *(p) +0x14: sets its time to 0 (wrapped into the clip
// length at clip +0x20), clears +0x1C and runs the three follow-up updates (the first one only
// when the new time went backwards).
void AnimPlayerRestart(void* p) {
    u8* anim = *(u8**)(*(u8**)p + 0x14);
    if (anim != NULL) {
        f32 t = 0.0f;
        f32 oldT = *(f32*)(anim + 0x24);
        // The original first wraps up with `while (t < t)` (never runs), then down into the clip length.
        u8* clip = *(u8**)(anim + 0x14);
        while (t > *(f32*)(clip + 0x20)) {
            t -= *(f32*)(clip + 0x20);
        }
        *(f32*)(anim + 0x24) = t;
        *(s32*)(anim + 0x1C) = 0;
        if ((f32)t < oldT) {
            AnimTrack_ResolveKeyPointers(anim);
        }
        AnimTrack_SeekKeys(anim);
        AnimTrack_Sample(anim);
    }
}

// 0x8018C48C
// Finds the first of up to 3 0x24-byte entries whose +4 word equals key (stops at an
// entry whose +4 is -1); returns a pointer to that +4 word or NULL.
u8* AnimActor_FindSlotByKey(u8* base, u32 key) {
    u8* e = base;
    for (s32 i = 0; i < 3; i++, e += 0x24) {
        u32 id = *(u32*)(e + 0x4);
        if (id == 0xFFFFFFFFu) break;
        if (id == key) return base + i * 0x24 + 4;
    }
    return NULL;
}

// 0x801ABD58
// Frees the anim set table and clears its pointer.
void AnimSetTable_Free(void) {
    BufferFree(gAnimSetTable);
    gAnimSetTable = NULL;
}

// 0x801ABD84
// Tests whether the anim's current frame lies inside the record's [+8, +0xC) frame window
// (handling a degenerate/zero-length window and wrapped looping anims); gated by an optional trigger.
s32 AnimRecord_IsInFrameWindow(u8* rec, u8* anim) {
    if (anim == NULL) return 0;
    if (((*(u32*)(rec + 4) >> 27) & 0xf) != 0) {
        if (TriggerDoAction(rec + 4, NULL, NULL) == 0) return 0;
    }
    if (AnimRecord_IsCurrentFrame(anim) == 0) return 0;
    f32 cur = AnimGetFrame(anim, 1.0f);
    f32 span = *(f32*)(rec + 0xc) - *(f32*)(rec + 0x8);
    if (span > -0.0001f && span < 0.0001f) {
        f32 end = fn_8018C044(anim, 1.0f);
        u32 fl = *(u32*)(anim + 0xf0);
        u32 loop = fl & 0x10;
        if (loop != 0 && cur < end) {
            f32 s = *(f32*)(rec + 0x8);
            if (s < cur || s > end) return 1;
        }
        if (loop != 0 && (fl & 8) != 0) {
            if (cur <= *(f32*)(rec + 0x8)) return 1;
        }
        f32 s = *(f32*)(rec + 0x8);
        if (s >= end && s < cur) return 1;
        return 0;
    }
    if (cur >= *(f32*)(rec + 0x8) && cur < *(f32*)(rec + 0xc)) return 1;
    return 0;
}
}

// 0x801AC164
extern "C" u8* AnimSetGetClip(u8* a3, s32 a4) {
    if (a4 < 0) return 0;
    return *(u8**)(a3 + 0xC) + a4 * 0x44;
}

extern "C" {
// 0x801AC2FC
// Finds the index of the anim_def entry (0x44 bytes each at +0xC) whose handle (+0x2C) equals
// the key. The entry count is the sum of the u16 counts at +4 over the anim sets. Returns -1 and
// logs when not found.
s32 AnimSetFindClip(u8* set, u32 key) {
    s32 total = 0;
    s32 n = *(s32*)gAnimSetTable;
    if (n > 0) {
        u16* counts = *(u16**)(set + 0x4);
        for (s32 i = 0; i < n; i++) total += counts[i];
    }
    s32 idx = 0;
    u32 off = 0;
    for (s32 left = total; left > 0; left--) {
        if (key == *(u32*)(*(u8**)(set + 0xC) + off + 0x2C)) return idx;
        off += 0x44;
        idx++;
    }
    GameLog(4, 0, "Could not locate index of anim_def entry with handle %s\n", FormatHashString(key));
    return -1;
}

// Finds the table slot for key arg1 in the two-entry id table at +0x34 (ids at +0x18, u16)
// and returns the entry at index +0x38 of that slot's array, if in range.
// 0x801AC460
void* AnimSet_GetSubAnim(u8* arg0, s32 arg1) {
    u8* table = *(u8**)(arg0 + 0x34);
    s32 key = arg1;
    void* slot = NULL;
    s32 i;
    u8* p;
    for (i = 0, p = table; i < 2; i++, p += 2) {
        if (key == (s32)*(u16*)(p + 0x18)) {
            slot = *(void**)(table + i * 4 + 0x10);
            break;
        }
    }
    if (slot == NULL) {
        key = 0;
    }
    s32 idx = *(s32*)(arg0 + 0x38);
    void* entries = NULL;
    for (i = 0, p = table; i < 2; i++, p += 2) {
        if (key == (s32)*(u16*)(p + 0x18)) {
            entries = *(void**)(table + i * 4 + 0x10);
            break;
        }
    }
    if (entries != NULL && idx < *(s32*)(table + 0x1C) && idx >= 0) {
        return *(void**)((u8*)entries + idx * 4);
    }
    return NULL;
}

// 0x801AC51C
// Looks up the anim entry for the sub-animation index at +0x38 (table chosen by the target's type key);
// binds it to the target object, or logs "Anim not found". Returns 1 on success.
s32 AnimSet_BindSubAnim(u8* p, u8* obj, u8* target) {
    char buf[0x80];

    if (obj == NULL) return 0;
    if (target == NULL) return 0;
    u8* t = *(u8**)(p + 0x34);
    u16 key = *(u16*)(*(u8**)(target + 0x4) + 0x32);
    u8* tbl = NULL;
    for (s32 i = 0; i < 2; i++) {
        if ((s32)key == (s32)*(u16*)(t + 0x18 + i * 2)) {
            tbl = *(u8**)(t + 0x10 + i * 4);
            break;
        }
    }
    if (tbl == NULL) key = 0;
    s32 idx = *(s32*)(p + 0x38);
    u8* tbl2 = NULL;
    for (s32 i = 0; i < 2; i++) {
        if ((s32)key == (s32)*(u16*)(t + 0x18 + i * 2)) {
            tbl2 = *(u8**)(t + 0x10 + i * 4);
            break;
        }
    }
    u8* entry;
    if (tbl2 != NULL && idx < *(s32*)(t + 0x1c) && idx >= 0) {
        entry = *(u8**)(tbl2 + idx * 4);
    } else {
        entry = NULL;
    }
    if (entry != NULL) {
        AnimActor_PlayClip(obj, entry, *(s32*)(p + 0xc), *(s32*)(p + 0x2c), *(f32*)(p + 0x1c), *(f32*)(p + 0x20));
        *(f32*)(obj + 0xb0) = *(f32*)(p + 0x0);
        *(f32*)(obj + 0xb4) = *(f32*)(p + 0x0);
        *(f32*)(obj + 0xe8) = *(f32*)(p + 0x8);
        *(u32*)(obj + 0xf0) = *(u32*)(obj + 0xf0) | *(u32*)(p + 0xc);
        *(u8**)(target + 0x84) = p;
        return 1;
    }
    SysSprintf(buf, "Anim not found: %s\n", FormatHashString(*(u32*)(p + 0x30)));
    return 0;
}
}

extern "C" {
// 0x801AC184
// Finds the anim_def entry with the given handle: sums the u16 counts at +0x4 (one per group,
// group count read through gAnimSetTable), then scans that many 0x44-byte entries at +0xC.
u8* AnimDefFindByHandle(u8* defs, s32 handle) {
    if (handle == 0) return NULL;
    s32 total = 0;
    s32 groups = *(*(s32**)&gAnimSetTable);
    for (s32 i = 0; i < groups; i++) total += ((u16*)*(u8**)(defs + 0x4))[i];
    for (s32 i = 0; i < total; i++) {
        u8* entry = *(u8**)(defs + 0xC) + i * 0x44;
        if ((u32)handle == *(u32*)(entry + 0x2C)) return entry;
    }
    GameLog(4, 0, "Could not locate anim_def entry with handle %s\n", FormatHashString((u32)handle));
    return NULL;
}
}

extern "C" {
void  AnimTrack_ResolveKeyPointers(u8* p);                                      // 0x8016A3F8

void  AnimTrack_SeekKeys(u8* p);                                      // 0x8016A43C

void  AnimPose_Reset(u8* p);                                      // 0x8016A570

void  AnimPose_Copy(u8* player, u8* track);                      // 0x8016B478

u8*   AnimPose_Alloc(s32 a, s32 b);                             // 0x8016B50C

void  AnimActor_Update(u8* obj, f32 t);                             // 0x8018A948

f32   AnimActor_AlignPhase(u8* obj, f32* a, f32* b);                    // 0x8018AF28

void AnimPose_CopyRange(u8* track, s32 zero, u8* table, s32 idx, s32 id); // 0x8016B024

u8*  fn_80174788(u8* res, s32 idx);                                // 0x80174788

extern u8* lbl_805FB648;        // 0x805FB648 (pointer to a flag byte)

// Binds track `src` to player `dst`: takes a reference on src, drops the old track (freeing it
// at zero), clamps the length to dst's limit (+0xC), rewinds and re-evaluates the pose.
static void AnimPlayerBind(u8* dst, u8* src) {
    *(s32*)(src + 0x10) = *(s32*)(src + 0x10) + 1;
    u8* old = *(u8**)(dst + 0x14);
    if (old != NULL) {
        s32 c = *(s32*)(old + 0x10) - 1;
        *(s32*)(old + 0x10) = c;
        if (c == 0) SgAnimData_Destroy(old);
    }
    *(u8**)(dst + 0x14) = src;
    s32 n = *(s32*)(src + 0x18);
    if (*(s32*)(dst + 0xC) < n) n = *(s32*)(dst + 0xC);
    *(s32*)(dst + 0x10) = n;
    *(f32*)(dst + 0x24) = 0.0f;
    *(s32*)(dst + 0x1C) = 0;
    AnimPose_Reset(dst);
    AnimTrack_ResolveKeyPointers(dst);
    AnimTrack_Sample(dst);
}

// Attaches `anim` to `track` (reference-counted), clamps the track length and restarts it.
static inline void BindTrack(u8* track, u8* anim) {
    *(s32*)(anim + 0x10) += 1;
    u8* old = *(u8**)(track + 0x14);
    if (old != NULL) {
        s32 refs = *(s32*)(old + 0x10) - 1;
        *(s32*)(old + 0x10) = refs;
        if (refs == 0) {
            SgAnimData_Destroy(old);
        }
    }
    *(u8**)(track + 0x14) = anim;
    s32 len = *(s32*)(anim + 0x18);
    s32 cap = *(s32*)(track + 0xC);
    if (cap < len) {
        len = cap;
    }
    *(s32*)(track + 0x10) = len;
    *(f32*)(track + 0x24) = 0.0f;
    *(s32*)(track + 0x1C) = 0;
    AnimPose_Reset(track);
    AnimTrack_ResolveKeyPointers(track);
    AnimTrack_Sample(track);
}

// Index of `key` in the 8-byte entries of the table at res+0xC (count at res+8), or -1.
static inline s32 FindKey(u8* res, s32 key) {
    s32 count = *(s32*)(res + 0x8);
    u8* table = *(u8**)(res + 0xC);
    for (s32 i = 0; i < count; i++) {
        if (key == *(s32*)(table + i * 8)) {
            return i;
        }
    }
    return -1;
}
}

extern "C" {
// 0x8018B2CC
// Starts animation `clip` on the animated object `obj` (flags a, extra word b stored at +0xEC,
// blend speed d stored at +0xA8; c is the blend time added to the previous speed). Creates the
// two track players (+0x74/+0x78) on first use. With a current track (state +0x14 of +0x14)
// it either crossfades from it (flag bit 0x10000 clear and the time differs) or restarts it;
// flag bit 0 additionally aligns the new clip's phase to the pose pair at +0xA0/+0xA4 via
// AnimActor_AlignPhase. Clears flag 0x10 at the end.
void AnimActor_PlayClip(u8* obj, u8* clip, s32 a, s32 b, f32 c, f32 d) {
    if (clip == NULL) return;
    u8* state = *(u8**)obj;
    if (state == NULL) return;
    f32 oldSpeed = *(f32*)(obj + 0xA8);
    *(s32*)(obj + 0xEC) = b;
    *(f32*)(obj + 0xDC) = 0.0f;
    *(f32*)(obj + 0xE0) = 0.0f;
    *(f32*)(obj + 0xE4) = 0.0f;
    *(f32*)(obj + 0xC0) = 0.0f;
    *(f32*)(obj + 0xC4) = 0.0f;
    *(f32*)(obj + 0xC8) = 0.0f;
    *(f32*)(obj + 0xCC) = 0.0f;
    *(f32*)(obj + 0xD0) = 0.0f;
    *(f32*)(obj + 0xD4) = 0.0f;
    *(s32*)(obj + 0xF0) = a;
    *(f32*)(obj + 0xA8) = d;
    u8* cur = *(u8**)(*(u8**)(state + 0x14) + 0x14);
    if (*(u8**)(obj + 0x74) == NULL) {
        *(u8**)(obj + 0x74) = AnimPose_Alloc((s32)NULL, *(s32*)(state + 8));
        *(u8**)(obj + 0x78) = AnimPose_Alloc((s32)NULL, *(s32*)(*(u8**)obj + 8));
    }
    u8* pl = *(u8**)(obj + 0x74);
    if (pl == NULL || *(u8**)(obj + 0x78) == NULL) return;

    if (cur != NULL) {
        if (*(u32*)(obj + 0xF0) & 0x10000) {
            *(f32*)(obj + 0xAC) = 0.0f;
        } else {
            f32 diff = *(f32*)(obj + 0x9C) - *(f32*)(obj + 0xAC);
            s32 near = 0;
            if (diff > -0.0001f && diff < 0.0001f) near = 1;
            s32 reset = 1;
            if (near != 0) {
                f32 v = *(f32*)(obj + 0x9C);
                s32 tiny = 0;
                if (v > -0.0001f && v < 0.0001f) tiny = 1;
                reset = tiny;
            }
            if (reset) {
                AnimPlayerBind(pl, cur);
                AnimPose_Copy(*(u8**)(obj + 0x74), *(u8**)(*(u8**)obj + 0x14));
            }
            *(f32*)(obj + 0xAC) = c + oldSpeed;
        }
        *(f32*)(obj + 0x9C) = *(f32*)(obj + 0xAC);
        if (*(u32*)(obj + 0xF0) & 1) {
            f32 pa[3];
            f32 pb[3];
            u8* ea = *(u8**)(*(u8**)obj + 4) + *(s32*)(obj + 0xA0) * 0x30;
            pa[0] = *(f32*)(ea + 0x24);
            pa[1] = *(f32*)(ea + 0x28);
            pa[2] = *(f32*)(ea + 0x2C);
            u8* eb = *(u8**)(*(u8**)obj + 4) + *(s32*)(obj + 0xA4) * 0x30;
            pb[0] = *(f32*)(eb + 0x24);
            pb[1] = *(f32*)(eb + 0x28);
            pb[2] = *(f32*)(eb + 0x2C);
            u8* tp = *(u8**)(*(u8**)obj + 0x14);
            AnimPlayerBind(tp, clip);
            f32 ph = AnimActor_AlignPhase(obj, pa, pb);
            tp = *(u8**)(*(u8**)obj + 0x14);
            f32 oldT = *(f32*)(tp + 0x24);
            if (ph < 0.0f) {
                u8* trk = *(u8**)(tp + 0x14);
                while (ph < 0.0f) ph += *(f32*)(trk + 0x20);
            }
            u8* trk2 = *(u8**)(tp + 0x14);
            while (ph > *(f32*)(trk2 + 0x20)) ph -= *(f32*)(trk2 + 0x20);
            *(f32*)(tp + 0x24) = ph;
            *(s32*)(tp + 0x1C) = 0;
            if (ph < oldT) AnimTrack_ResolveKeyPointers(tp);
            AnimTrack_SeekKeys(tp);
            AnimTrack_Sample(tp);
            AnimActor_Update(obj, 0.0f);
        } else {
            AnimPlayerBind(*(u8**)(*(u8**)obj + 0x14), clip);
        }
    } else {
        AnimPlayerBind(*(u8**)(*(u8**)obj + 0x14), clip);
    }
    *(u32*)(obj + 0xF0) &= 0xFFFFFFEFu;
}

// 0x8018B78C
// Starts animation `anim` on the slot of `obj` that is playing resource `key` (three slots of
// 0x24 bytes at obj+4; slot +0 = key, +4 = resource, +8 = player, +0xC/+0x10 = time/speed,
// +0x14 = flags, +0x18 = track, +0x20 = user value), claiming a free slot if none is. Returns the
// slot (at obj+4+i*0x24) or NULL.
void* AnimActor_PlaySlotClip(u8* obj, u8* anim, s32 flags, f32 farg0, f32 farg1, s32 key, s32 userVal) {
    u8* res = NULL;       // r30: resource of the slot
    u8* slot = NULL;      // r29: slot (slot+0 = key)
    u8* clip = NULL;      // r28
    s32 i = 0;
    u8* p = obj;
    while (i < 3) {
        u32 k = *(u32*)(p + 0x4);
        if (k == 0xFFFFFFFFu) {
            break;
        }
        if ((u32)key == k) {
            u8* e = obj + (i * 0x24);
            res = *(u8**)(e + 0x8);
            slot = e + 4;
            break;
        }
        p += 0x24;
        i += 1;
    }
    if (res == NULL) {
        if (i >= 3) {
            return NULL;
        }
        u8* r = NULL;
        u8* holder = *(u8**)obj;
        if (FindKey(holder, key) != -1) {
            r = fn_80174788(holder, FindKey(holder, key));
        }
        res = r;
        u8* e = obj + (i * 0x24);
        *(u8**)(e + 0x8) = r;
        if (r == NULL) {
            return NULL;
        }
        *(s32*)(e + 0x4) = key;
        slot = e + 4;
    } else {
        clip = *(u8**)(*(u8**)(res + 0x14) + 0x14);
    }
    if (slot == NULL) {
        return slot;
    }
    u32 oldFlags = *(u32*)(slot + 0x14);
    *(u32*)(slot + 0x14) = (u32)flags & 0xFFFDFFFFu;
    *(f32*)(slot + 0x10) = farg0;
    *(f32*)(slot + 0xC) = farg1;
    s32 notShared = (oldFlags & 0x20000) == 0;
    *(s32*)(*(u8**)(res + 0x14) + 0x1C) = 0;
    if (*(u8**)(slot + 0x18) == NULL) {
        *(u8**)(slot + 0x18) = AnimPose_Alloc((s32)NULL, *(s32*)(res + 0x8));
    }
    u8* track = *(u8**)(slot + 0x18);
    if (track != NULL &&
        *(s32*)(*(u8**)(res + 0x14) + 0x10) > *(s32*)(track + 0x10)) {
        u8* old = *(u8**)(track + 0x14);
        if (old != NULL) {
            s32 refs = *(s32*)(old + 0x10) - 1;
            *(s32*)(old + 0x10) = refs;
            if (refs == 0) {
                SgAnimData_Destroy(old);
            }
            *(u8**)(track + 0x14) = NULL;
        }
        *(s32*)track = 0;
        (*(void (**)(void*, void*))(gSgMem + 0x4))(track, gSgMem);
        *(u8**)(slot + 0x18) = AnimPose_Alloc((s32)NULL, *(s32*)(res + 0x8));
    }
    if (*(s32*)(obj + 0x74) == 0) {
        return NULL;
    }
    if (*(s32*)(obj + 0x78) == 0) {
        return NULL;
    }
    if (clip != NULL && notShared) {
        u8* t = *(u8**)(slot + 0x18);
        BindTrack(t, clip);
        AnimPose_Copy(*(u8**)(slot + 0x18), *(u8**)(res + 0x14));
        if (flags & 0x10000) {
            *(f32*)(slot + 0x8) = 0.0f;
        } else {
            *(f32*)(slot + 0x8) = farg0;
        }
        if (flags & 1) {
            f32 a[3];
            f32 b[3];
            u8* bones = *(u8**)(res + 0x4);
            u8* b0 = bones + (*(s32*)(obj + 0xA0) * 0x30);
            a[0] = *(f32*)(b0 + 0x24);
            a[1] = *(f32*)(b0 + 0x28);
            a[2] = *(f32*)(b0 + 0x2C);
            u8* b1 = *(u8**)(res + 0x4) + (*(s32*)(obj + 0xA4) * 0x30);
            b[0] = *(f32*)(b1 + 0x24);
            b[1] = *(f32*)(b1 + 0x28);
            b[2] = *(f32*)(b1 + 0x2C);
            BindTrack(*(u8**)(res + 0x14), anim);
            f32 t1 = AnimActor_AlignPhase(obj, a, b);
            u8* tr = *(u8**)(res + 0x14);
            f32 prev = *(f32*)(tr + 0x24);
            if (t1 < 0.0f) {
                u8* seq = *(u8**)(tr + 0x14);
                while (t1 < 0.0f) {
                    t1 += *(f32*)(seq + 0x20);
                }
            }
            u8* seq2 = *(u8**)(tr + 0x14);
            while (t1 > *(f32*)(seq2 + 0x20)) {
                t1 -= *(f32*)(seq2 + 0x20);
            }
            *(f32*)(tr + 0x24) = t1;
            *(s32*)(tr + 0x1C) = 0;
            if (t1 < prev) {
                AnimTrack_ResolveKeyPointers(tr);
            }
            AnimTrack_SeekKeys(tr);
            AnimTrack_Sample(tr);
            AnimActor_Update(obj, 0.0f);
        } else {
            BindTrack(*(u8**)(res + 0x14), anim);
        }
    } else if (*lbl_805FB648 != 0) {
        u8* holder = *(u8**)obj;
        s32 idx = FindKey(holder, key);
        AnimPose_CopyRange(*(u8**)(slot + 0x18), 0, *(u8**)(holder + 0x14), idx, *(s32*)(res + 0x8));
        BindTrack(*(u8**)(res + 0x14), anim);
        *(f32*)(slot + 0x8) = farg0;
        *(f32*)(slot + 0x10) = farg0;
        *(f32*)(slot + 0xC) = farg1;
    } else {
        BindTrack(*(u8**)(res + 0x14), anim);
    }
    *(u32*)(slot + 0x14) &= 0xFFFFFFEFu;
    *(s32*)(slot + 0x20) = userVal;
    return slot;
}
}

extern "C" {
}

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern ScriptFunc gScriptFuncs[];                       // 0x80484230

extern "C" {
s32    AnimPose_BlendAll(u8* a, u8* b, u8* c, f32 t);                           // 0x8016AFE8 (tail-calls AnimPose_Blend)
}

typedef void (*ScriptCbV)(void*);

// out = L * P for 4x3 row-vector matrices (3 rotation rows then translation). Operands are
// loaded first, so out may alias L or P.
static void Mat43Mul(f32* out, const f32* L, const f32* P) {
    f32 l[12], p[12];
    for (int i = 0; i < 12; i++) { l[i] = L[i]; p[i] = P[i]; }
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            out[r * 3 + c] = p[6 + c] * l[r * 3 + 2] + (p[c] * l[r * 3] + p[3 + c] * l[r * 3 + 1]);
        }
    }
    for (int c = 0; c < 3; c++) {
        out[9 + c] = p[9 + c] + (p[6 + c] * l[11] + (p[c] * l[9] + p[3 + c] * l[10]));
    }
}

// Local matrix of a bone: rotation from the quaternion at n+0xC, translation from n+0x0.
static void BoneLocalMatrix(f32* L, const f32* n) {
    f32 q0 = n[3], q1 = n[4], q2 = n[5], q3 = n[6];
    f32 a = 2.0f * q0, b = 2.0f * q1, c = 2.0f * q2;
    f32 b11 = b * q1, c22 = c * q2, c3 = c * q3, b0 = b * q0, b3 = b * q3;
    f32 c0 = c * q0, a00 = a * q0, a3 = a * q3, c1 = c * q1;
    L[0] = 1.0f - (b11 + c22);
    L[1] = b0 + c3;
    L[2] = c0 - b3;
    L[3] = b0 - c3;
    L[4] = 1.0f - (a00 + c22);
    L[5] = c1 + a3;
    L[6] = c0 + b3;
    L[7] = c1 - a3;
    L[8] = 1.0f - (a00 + b11);
    L[9] = n[0];
    L[10] = n[1];
    L[11] = n[2];
}

extern "C" {
// 0x8017387C
// Loads a 3-float vector from arg1's data block (offset at +8); if arg1 has a transform
// matrix (+0x1C), writes the transformed vector (3x3 rows plus translation) instead.
void fn_8017387C(f32* out, u8* arg1) {
    u8* src = *(u8**)(arg1 + 0x14);
    u8* xf = *(u8**)(arg1 + 0x1C);
    s32 off = *(s32*)(src + 0x8);
    f32 x = *(f32*)(src + off);
    f32 y = *(f32*)(src + off + 0x4);
    f32 z = *(f32*)(src + off + 0x8);
    out[0] = x;
    out[1] = y;
    out[2] = z;
    if (xf != NULL) {
        f32 nx = *(f32*)(xf + 0x24) + ((*(f32*)(xf + 0x0) * x + *(f32*)(xf + 0xC) * y) + *(f32*)(xf + 0x18) * z);
        f32 ny = *(f32*)(xf + 0x28) + ((*(f32*)(xf + 0x4) * x + *(f32*)(xf + 0x10) * y) + *(f32*)(xf + 0x1C) * z);
        f32 nz = *(f32*)(xf + 0x2C) + ((*(f32*)(xf + 0x8) * x + *(f32*)(xf + 0x14) * y) + *(f32*)(xf + 0x20) * z);
        out[0] = nx;
        out[1] = ny;
        out[2] = nz;
    }
}

// 0x80173944
// Walks the bone table: builds each bone's matrix as (local rotation/translation) * (parent
// matrix) into arg0+4, with push/pop of the parent per the bone's op (1 push, 2 pop, 3 set).
void Skeleton_BuildBoneMatrices(u8* arg0) {
    f32 root[12];
    f32* stack[65];
    f32** stk;
    f32* parent;
    s32 n;
    if (*(u8**)(arg0 + 0x1C) != NULL) {
        const f32* s = *(f32**)(arg0 + 0x1C);
        for (int i = 0; i < 12; i++) root[i] = s[i];
    } else {
        for (int i = 0; i < 12; i++) root[i] = 0.0f;
        root[0] = root[4] = root[8] = 1.0f;
    }
    parent = root;
    stack[0] = parent;
    stk = stack + 1;
    n = *(s32*)(arg0 + 0x8);
    for (s32 i = 0; i < n; i++) {
        u8* anim = *(u8**)(arg0 + 0x14);
        u8* node = anim + *(s32*)(anim + 0x8) + i * *(s32*)(anim + 0x18);
        f32 L[12];
        f32* out = (f32*)(*(u8**)(arg0 + 0x4) + i * 0x30);
        BoneLocalMatrix(L, (const f32*)node);
        Mat43Mul(out, L, parent);
        switch (*(s32*)(*(u8**)(arg0 + 0xC) + i * 8 + 4)) {
        case 1:
            *stk++ = parent;
            parent = out;
            break;
        case 2:
            parent = *--stk;
            break;
        case 3:
            parent = out;
            break;
        default:
            break;
        }
    }
}

// 0x80174788
// Scans nested begin/end records (type 1 pushes, 2 pops, 3 sets the current parent) of a script
// block, then builds a 0x24-byte descriptor over the records that form the first balanced run.
u8* fn_80174788(u8* arg0, s32 arg1) {
    s32 stack[32];
    s32* sp = stack;
    u8* rec = *(u8**)(arg0 + 0xC);
    s32 parent = -1;
    s32 idx = 0;
    s32 cnt;
    s32 depth;
    s32 total;
    u8* out;
    u8* scan;
    s32 ctr = arg1;
    if (arg1 > 0) {
        do {
            switch (*(s32*)(rec + 4)) {
            case 1:
                *sp = parent;
                parent = idx;
                sp++;
                break;
            case 2:
                sp--;
                parent = *sp;
                break;
            case 3:
                parent = idx;
                break;
            default:
                break;
            }
            rec += 8;
            idx++;
            ctr--;
        } while (ctr != 0);
    }
    cnt = 0;
    depth = 0;
    scan = *(u8**)(arg0 + 0xC) + arg1 * 8;
    while (depth >= 0) {
        s32 t = *(s32*)(scan + 4);
        if (t & 1) {
            if (cnt != 0 && !(t & 2)) depth++;
        } else if (t & 2) {
            depth--;
        }
        scan += 8;
        cnt++;
    }
    total = cnt;
    out = (*(u8*(**)(u32, u32, u32, u32, u32))gSgMem)(0x24, 0x10, 0x10, 0, 0);
    *(s32*)(out + 0x20) = 0x52;
    *(s32*)(out + 0x8) = total;
    *(u8**)(out + 0x18) = (*(u8*(**)(u32, u32, u32, u32, u32))gSgMem)(total * 0x60, 0x10, 0x11, 0, 0);
    *(u8**)(out + 0x0) = *(u8**)(arg0 + 0x0) + arg1 * 0x30;
    *(u8**)(out + 0x4) = *(u8**)(arg0 + 0x4) + arg1 * 0x30;
    *(u8**)(out + 0xC) = *(u8**)(arg0 + 0xC) + arg1 * 8;
    *(u8**)(out + 0x14) = AnimPose_Alloc(0, total);
    *(s32*)(out + 0x10) = 0;
    *(u8**)(out + 0x1C) = (parent >= 0) ? *(u8**)(arg0 + 0x4) + parent * 0x30 : NULL;
    return out;
}

// 0x80174DF4
// Builds the emitter's 3x4 UV transform in params from five keyframe floats of the emitter's
// data (angle in degrees, then four scale/offset values); the first argument is unused.
void ParticleEmitterUpdate(u8* system, void* emitter, void* params, f32 dt) {
    u8* e = (u8*)emitter;
    u8* out = (u8*)params;
    AnimTrack_Advance(e, dt);
    u8* base = e + *(s32*)(e + 0x8);
    s32 stride = *(s32*)(e + 0x18);
    f32 v0 = *(f32*)(base + 0x8);
    f32 angle = 1.5707964f * (0.011111111f * v0);
    f32 v1 = *(f32*)(base + stride + 0x8);
    f32 v2 = *(f32*)(base + stride * 2 + 0x8);
    f32 v3 = *(f32*)(base + stride * 3 + 0x8);
    f32 v4 = *(f32*)(base + stride * 4 + 0x8);
    f32 c = cosf(angle);
    f32 s = sinf(angle);
    f32 nc = -c;
    f32 ns = -s;
    f32 m00 = c * v1;
    f32 m03 = s * v2;
    f32 hs = 0.5f * s;
    f32 m01 = ns * v1;
    f32 m10 = c * v2;
    f32 t = ((0.5f * nc) + (c * v3)) + (ns * v2);
    f32 m21 = 0.5f + (hs + ((ns * v4) + t));
    f32 u = (hs + (ns * v3)) + (nc * v2);
    f32 m22 = 0.5f + ((0.5f * c) + ((nc * v4) + u));
    *(f32*)(out + 0x0) = m00;
    *(f32*)(out + 0x8) = 0.0f;
    *(f32*)(out + 0xC) = m03;
    *(f32*)(out + 0x14) = 0.0f;
    *(f32*)(out + 0x18) = 0.0f;
    *(f32*)(out + 0x1C) = 0.0f;
    *(f32*)(out + 0x20) = 1.0f;
    *(f32*)(out + 0x2C) = 0.0f;
    *(f32*)(out + 0x4) = m01;
    *(f32*)(out + 0x10) = m10;
    *(f32*)(out + 0x24) = m21;
    *(f32*)(out + 0x28) = m22;
}

// 0x8018C508
// Per-frame update of a fading sound/effect object: advances its animation (owner +4), restarts
// it when the object enters its fade phase (+8 = remaining fade time, +0xC fade-out time,
// +0x10 fade-in time) and blends the owner's animation weights with a cosine curve.
// Flag bits at +0x14: 0x10 started, 0x400 anim restarted, 0x20000 finished, 0x40000 fading out.
void fn_8018C508(u8* o, f32 dt) {
    u32 flags = *(u32*)(o + 0x14);
    if (flags & 0x20000) return;
    if (dt != 0.0f) *(u32*)(o + 0x14) = flags & ~0x10u;
    if (!(*(u32*)(o + 0x14) & 0x400)) {
        u8* anim = *(u8**)(*(u8**)(o + 0x4) + 0x14);
        if (anim != NULL) {
            f32 step = dt * *(f32*)(o + 0x1c);
            if (step > 0.0f) {
                AnimTrack_Advance(anim, step);
                anim = *(u8**)(*(u8**)(o + 0x4) + 0x14);
                if (*(s32*)(anim + 0x1c) != 0) {
                    s32 idx = *(s32*)(o + 0x20);
                    if (idx != -1) {
                        ((ScriptCbV)gScriptFuncs[idx].fn)(anim);
                        if (*(u8**)(o + 0x4) == NULL) return;
                    }
                    u32 fl = *(u32*)(o + 0x14) | 0x10;
                    *(u32*)(o + 0x14) = fl;
                    if (fl & 0x8) {
                        if (!(fl & 0x80000)) {
                            f32 fade = *(f32*)(o + 0xc);
                            *(s32*)(o + 0x20) = -1;
                            if (fade > -0.0001f && fade < 0.0001f) {
                                u8* owner = *(u8**)(o + 0x4);
                                if (owner != NULL) *(s32*)(*(u8**)(owner + 0x14) + 0x1c) = 0;
                                *(s32*)(o + 0x20) = -1;
                                *(u32*)(o + 0x14) |= 0x20000;
                            } else {
                                *(u32*)(o + 0x14) |= 0x40000;
                                *(f32*)(o + 0x8) = *(f32*)(o + 0xc);
                            }
                        }
                        *(u32*)(o + 0x14) |= 0x400;
                        u8* a = *(u8**)(*(u8**)(o + 0x4) + 0x14);
                        f32 prev = *(f32*)(a + 0x24);
                        f32 t = *(f32*)(*(u8**)(a + 0x14) + 0x20);
                        if (t < 0.0f) {
                            u8* q = *(u8**)(a + 0x14);
                            while (t < 0.0f) t += *(f32*)(q + 0x20);
                        }
                        u8* q = *(u8**)(a + 0x14);
                        while (t > *(f32*)(q + 0x20)) t -= *(f32*)(q + 0x20);
                        *(f32*)(a + 0x24) = t;
                        *(s32*)(a + 0x1c) = 0;
                        if (t < prev) AnimTrack_ResolveKeyPointers(a);
                        AnimTrack_SeekKeys(a);
                        AnimTrack_Sample(a);
                    }
                    *(u32*)(o + 0x14) |= 0x10;
                    *(s32*)(*(u8**)(*(u8**)(o + 0x4) + 0x14) + 0x1c) = 0;
                }
            }
        }
    }
    if (*(f32*)(o + 0x8) > 0.0f) {
        f32 w;
        if (*(u32*)(o + 0x14) & 0x40000) {
            f32 d = *(f32*)(o + 0xc);
            if (d > -0.0001f && d < 0.0001f) {
                w = 0.0f;
            } else {
                f32 s = *(f32*)(o + 0x8) / d;
                f32 e = 0.5f * (1.0f + (f32)cosf(1.5707964f * (2.0f * s)));
                w = 1.0f * (1.0f - e) + 0.0f * e;
            }
        } else {
            f32 d = *(f32*)(o + 0x10);
            if (d > -0.0001f && d < 0.0001f) {
                w = 1.0f;
            } else {
                f32 s = *(f32*)(o + 0x8) / d;
                f32 e = 0.5f * (1.0f + (f32)cosf(1.5707964f * (2.0f * s)));
                w = 0.0f * (1.0f - e) + 1.0f * e;
            }
        }
        u8* a = *(u8**)(*(u8**)(o + 0x4) + 0x14);
        AnimPose_BlendAll(a, *(u8**)(o + 0x18), a, w);
        *(f32*)(o + 0x8) = *(f32*)(o + 0x8) - dt;
    } else if (*(u32*)(o + 0x14) & 0x40000) {
        u8* a = *(u8**)(*(u8**)(o + 0x4) + 0x14);
        AnimPose_BlendAll(a, *(u8**)(o + 0x18), a, 0.0f);
        *(u32*)(o + 0x14) &= ~0x40000u;
        u8* owner = *(u8**)(o + 0x4);
        if (owner != NULL) *(s32*)(*(u8**)(owner + 0x14) + 0x1c) = 0;
        *(s32*)(o + 0x20) = -1;
        *(u32*)(o + 0x14) |= 0x20000;
    }
    Skeleton_BuildBoneMatrices(*(u8**)(o + 0x4));
}
}

// 1 when the object's id at +0xBC is the current one.
// 0x8018C8CC
extern "C" u32 AnimRecord_IsCurrentFrame(u8* a3) { return gEngineFrameCounter == *(u32*)(a3 + 0xBC); }

// 0x8018A3E4
extern "C" void fn_8018A3E4(s32 a3) {
    *(s32*)&lbl_805FB648 = a3;
}
