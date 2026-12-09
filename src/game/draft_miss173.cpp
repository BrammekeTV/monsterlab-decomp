// Mixed batch: Brain head movement callbacks, catch mini-game lane spawner, FireShot / FireWarningShot /
// FrameFxRippleAtChild script callbacks, UI anim player helpers, archive stream pump and a GX state setup.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" {

}

extern "C" {

u8*    StridedArray_GetAt(u8* list, s32 index);                               // 0x8019552C
s32   fn_8019555C(u8* list);                                          // 0x8019555C
s32   UIAnimTrack_SetValue(u8* dst, u8* src);                                  // 0x801AA730
void  UIAnimTrack_GetValue(u8* dst, u8* src);                                  // 0x801AA760
void  fn_801AA7D8(void* track, s32 loop, s32 rev, f32 pos);           // 0x801AA7D8
s32 fn_801AAF14(u8* self, f32 oldPos, f32 newPos, s32 loop, s32 rev);   // 0x801AAF14

void  fn_801E93EC(u8* list, u8* entry);                               // 0x801E93EC

extern u8* lbl_805FB8D8;            // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes)
extern f32 lbl_80600020;            // 0x80600020 (0.0f)
}

// Handle (low byte = index, high byte = generation) to its effect-pool record, or NULL.
static u8* PoolRecord(u16 h) {
    u8 idx = (u8)h;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return lbl_805FB8D8 + ((u32)idx << 7);
    return NULL;
}

// Runs the per-record callback (slot +0x6C) once with a zero time step, as the effect pool does when it
// finishes a chain: marks the record running (0x40), calls it, then marks it done (0x80).
static void RunPoolRecord(u8* cur, f32 z) {
    typedef s32 (*StepFn)(u8*, s32, f32);
    cur[0x7F] = 0x40;
    if (*(void**)(cur + 0x6C) != NULL) {
        *(f32*)(cur + 0x70) = *(f32*)(cur + 0x70) + z;
        cur[0x7E] = (u8)(*(StepFn*)(cur + 0x6C))(cur, *(s32*)(cur + 0x68), z);
    }
    cur[0x7F] = 0x80;
}

extern "C" {

// 0x801AB56C
// Advances a UI animation player by dt: moves the playhead (+0x24) by speed (+0x28), wraps it when the
// loop flag (+0x1C bit 0) is set or clamps it at the ends and reports the end. Pushes the new time to
// each of the five track slots (+0x4..+0x14); on a loop wrap restarts the tracks, and notifies the
// listener (+0x18) when the time changed. Returns 1 when a non-looping animation reached its end.
s32 fn_801AB56C(void* h, f32 dt) {
    u8* obj = (u8*)h;
    s32 wrapped = 0;
    s32 ended = 0;
    u32 flags = *(u32*)(obj + 0x1C);
    if (flags & 2) return 0;
    f32 speed = *(f32*)(obj + 0x28);
    s32 rev = speed < 0.0f;
    f32 oldPos = *(f32*)(obj + 0x24);
    s32 loop = flags & 1;
    f32 pos = oldPos + dt * speed;
    *(f32*)(obj + 0x24) = pos;
    if (pos < 0.0f || pos > *(f32*)(obj + 0x20)) {
        if (loop == 0) {
            ended = 1;
            if (rev == 0) {
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x20);
            } else {
                *(f32*)(obj + 0x24) = 0.0f;
            }
        } else {
            if (rev == 0) {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) - *(f32*)(obj + 0x20);
            } else {
                wrapped = 1;
                *(f32*)(obj + 0x24) = *(f32*)(obj + 0x24) + *(f32*)(obj + 0x20);
            }
            if (*(u32*)(obj + 0x1C) & 4) {
                for (s32 i = 0; i < 5; i++) {
                    u8* slot = *(u8**)(obj + 4 + i * 4);
                    if (slot != NULL) {
                        u8* list = *(u8**)(slot + 4);
                        u8* last = StridedArray_GetAt(list, fn_8019555C(list) - 1);
                        u8* first = StridedArray_GetAt(*(u8**)(slot + 4), 0);
                        f32 v[4];
                        UIAnimTrack_GetValue((u8*)v, last);
                        UIAnimTrack_SetValue(first, (u8*)v);
                    }
                }
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(obj + 4 + i * 4);
        if (slot != NULL) {
            if (wrapped != 0) {
                *(s32*)(slot + 0xC) = 0;
                *(s32*)(slot + 0x10) = 0;
            }
            fn_801AA7D8(slot, loop, rev, *(f32*)(obj + 0x24));
        }
    }
    if (oldPos != *(f32*)(obj + 0x24) && *(s32*)(obj + 0x18) != 0) {
        fn_801AAF14(*(u8**)(obj + 0x18), oldPos, *(f32*)(obj + 0x24), loop, rev);
    }
    return ended;
}

// 0x801E7E28
// Releases an effect-pool list (head handle +0, tail +2, count +4, flags +6, owner word +8): when its
// first record belongs to it, runs the pending records to completion and unlinks the finished ones,
// then clears the list fields.
void fn_801E7E28(void* p) {
    u8* obj = (u8*)p;
    if (lbl_805FB8D8 != NULL) {
        u8* head = PoolRecord(*(u16*)obj);
        if (head != NULL && *(u8**)(head + 0x74) == obj && *(u16*)(obj + 4) != 0) {
            f32 z = lbl_80600020;
            for (u8* cur = PoolRecord(*(u16*)obj); cur != NULL; cur = PoolRecord(*(u16*)(cur + 0x78))) {
                if (cur[0x7F] != 0x80) RunPoolRecord(cur, z);
            }
            u16 fl = *(u16*)(obj + 6) | 2;
            *(u16*)(obj + 6) = fl;
            if (!(fl & 1) && (fl & 2)) {
                z = lbl_80600020;
                u8* cur = PoolRecord(*(u16*)obj);
                while (cur != NULL) {
                    u8* next = PoolRecord(*(u16*)(cur + 0x78));
                    u8 st = cur[0x7F];
                    if (st == 0x40 && st != 0x80) RunPoolRecord(cur, z);
                    if (st == 0x80) fn_801E93EC(obj, cur);
                    cur = next;
                }
                *(u16*)(obj + 6) = (u16)(*(u16*)(obj + 6) & 0xFFFD);
            }
        }
        // Look up this list's own handle among the 0xFF pool records.
        u8* pool = lbl_805FB8D8;
        u16 mine = 0xFFFF;
        for (s32 i = 0; i < 0xFF; i++) {
            u8* r = pool + i * 0x80;
            if (r[0x7F] != 0 && (u8)*(u16*)(r + 0x7C) == i && *(u8**)(r + 0x74) == obj) {
                mine = *(u16*)(pool + (i << 7) + 0x7C);
                break;
            }
        }
        // Walks the chain from the owner's head toward its own record (the walk has no side effects).
        u8* rec = PoolRecord(mine);
        if (rec != NULL && rec[0x7F] != 0) {
            u16* owner = *(u16**)(rec + 0x74);
            if (owner != NULL) {
                u8* self = PoolRecord(*(u16*)(rec + 0x7C));
                u8* cur = NULL;
                if (self != NULL) cur = PoolRecord(*owner);
                if (self != NULL) {
                    while (cur != NULL && cur != self) {
                        u16 hh = *(u16*)(cur + 0x78);
                        u8 ii = (u8)hh;
                        s32 ok = 0;
                        if (ii < 0xFF && ((hh >> 8) & 0xFF) != 0 && *(u16*)(pool + ((u32)ii << 7) + 0x7C) == hh) ok = 1;
                        cur = ok ? pool + ((hh << 7) & 0x7F80) : NULL;
                    }
                }
            }
        }
    }
    *(u16*)(obj + 6) = 0;
    *(u16*)(obj + 4) = 0;
    *(u16*)(obj + 0) = 0xFFFF;
    *(u16*)(obj + 2) = 0xFFFF;
    *(s32*)(obj + 8) = 0;
}

}  // extern "C"

extern "C" {

}  // extern "C"
