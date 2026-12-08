// Skinned-matrix palette builders and GX sprite-batch drawing, plus the animation-track
// start routine (0x80185F1C..0x8018B78C).
#include "types.h"
#include "revolution.h"
#include <math.h>

extern "C" {

void fn_8016A2B8(u8* p);                                           // 0x8016A2B8
void AnimTrack_ResolveKeyPointers(u8* p);                                           // 0x8016A3F8
void AnimTrack_SeekKeys(u8* p);                                           // 0x8016A43C
void AnimPose_Reset(u8* p);                                           // 0x8016A570
void AnimTrack_Sample(u8* p);                                           // 0x8016A788
void AnimPose_CopyRange(u8* track, s32 zero, u8* table, s32 idx, s32 id); // 0x8016B024
void AnimPose_Copy(u8* player, u8* track);                           // 0x8016B478
u8*  AnimPose_Alloc(s32 a, s32 b);                                  // 0x8016B50C
u8*  fn_80174788(u8* res, s32 idx);                                // 0x80174788

void AnimActor_Update(u8* obj, f32 t);                                  // 0x8018A948
f32  AnimActor_AlignPhase(u8* obj, f32* a, f32* b);                         // 0x8018AF28

extern u8* gSgMem;        // 0x805FB608 (heap object: slot +4 = free, called as (p, heap))
extern u8* lbl_805FB648;        // 0x805FB648 (pointer to a flag byte)
}

extern "C" {

// Attaches `anim` to `track` (reference-counted), clamps the track length and restarts it.
static inline void BindTrack(u8* track, u8* anim) {
    *(s32*)(anim + 0x10) += 1;
    u8* old = *(u8**)(track + 0x14);
    if (old != NULL) {
        s32 refs = *(s32*)(old + 0x10) - 1;
        *(s32*)(old + 0x10) = refs;
        if (refs == 0) {
            fn_8016A2B8(old);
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
                fn_8016A2B8(old);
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

}  // extern "C"
