#include <math.h>
#include "types.h"
#include "engine/math.h"
#include <stdint.h>
#include <string.h>
#include "revolution.h"
#include "engine/rend.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void NodePool_FreeItem(void* list, void* item);

extern u8* gUIAnimPlayerPoolA;           // 0x805FB68C (UI pool A)

extern u8* gUIAnimPlayerPoolB;           // 0x805FB690 (UI pool B)

extern u8* gUIAnimPlayerPoolC;           // 0x805FB694 (UI pool C)

void  UIDebugLog(const char* fmt, ...);                              // 0x8018D370 (debug log)

s32   fn_801AB748(u8* p, f32 v);                                      // 0x801AB748

f32   fn_801AB7F0(u8* a);                                             // 0x801AB7F0

f32   fn_801AB818(u8* a);                                             // 0x801AB818

void* NodePool_AllocItem(void* p);                                           // 0x801EB94C

extern const char lbl_803838A0[];   // 0x803838A0 (string)

extern const char lbl_803838D0[];   // 0x803838D0 (string)

s32   fn_801AAEE4(u8* a3, u8* a4);                      // 0x801AAEE4

s32 UIAnimTrack_CopyFrom(u8* dst, u8* src);                    // 0x801AA79C

u8* UIAnimTrack_FindKeyFrame(u8* arg0, s32 a4, f32 farg0);                                     // 0x801AA898

s32    UIAnimTrack_SetValue(u8* dst, u8* src);                          // 0x801AA730
}

extern f32 lbl_805FFA98;  // 0x805FFA98 (float constant passed to UIAnimTrack_FindKeyFrame)

extern "C" {
s32 UIAnimTrack_Bind(u8* arg0, u8* arg1, s32 arg2);              // 0x801AA85C

s32   fn_801AB3CC(u8* arg, u8* owner, s32 flag);              // 0x801AB3CC

void UIAnimPlayer_Free(void* h);  // 0x801ABC50
}

extern "C" {
// 0x801AB4C4
// Copies the header fields of src into dst, then re-links the five child slots and the tail slot.
s32 UIAnimPlayer_CopyFrom(u8* dst, u8* src) {
    s32 i;
    *(s32*)(dst + 0x1C) = *(s32*)(src + 0x1C);
    *(f32*)(dst + 0x24) = *(f32*)(src + 0x24);
    *(f32*)(dst + 0x20) = *(f32*)(src + 0x20);
    *(f32*)(dst + 0x28) = *(f32*)(src + 0x28);
    *(s32*)(dst + 0x2C) = *(s32*)(src + 0x2C);
    for (i = 0; i < 5; i++) {
        u8* s = *(u8**)(src + 0x4 + i * 4);
        if (s != NULL) UIAnimTrack_CopyFrom(*(u8**)(dst + 0x4 + i * 4), s);
    }
    if (*(u8**)(src + 0x18) != NULL) fn_801AAEE4(*(u8**)(dst + 0x18), *(u8**)(src + 0x18));
    return 0;
}
}

// 0x801AB7F8
// Stores f1 at +0x24; returns 0.
extern "C" s32 UIAnimPlayer_SetTime(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x24) = f1;
    return 0;
}

// 0x801AB804
// Returns the float at +0x24.
extern "C" f32 UIAnimPlayer_GetTime(u8* a3) {
    return *(f32*)(a3 + 0x24);
}

// 0x801AB80C
// Stores f1 at +0x28; returns 0.
extern "C" s32 UIAnimPlayer_SetRate(u8* a3, f32 f1) {
    *(f32*)(a3 + 0x28) = f1;
    return 0;
}

extern "C" {
// 0x801AB820
// For each of the 5 slot objects at +4..+0x14: copies bit 3 of the flags at +0x1C into the slot
// object's byte +0x1C and runs UIAnimTrack_Bind on the matching sub-record of arg1 (+0x68, +0x74, +0x80
// (count 4), +0x90, +0x9C). If +0x18 is set, calls fn_801AB3CC(*(+0x18), arg1, 0). Returns 0.
s32 UIAnimPlayer_BindTracks(u8* arg0, u8* arg1) {
    for (s32 i = 0; i < 5; i++) {
        u8* slot = *(u8**)(arg0 + 4 + i * 4);
        if (slot != NULL) {
            *(u8*)(slot + 0x1C) = (u8)((*(u32*)(arg0 + 0x1C) >> 3) & 1);
            switch (i) {
            case 0: UIAnimTrack_Bind(slot, arg1 + 0x68, 3); break;
            case 1: UIAnimTrack_Bind(slot, arg1 + 0x74, 3); break;
            case 2: UIAnimTrack_Bind(slot, arg1 + 0x80, 4); break;
            case 3: UIAnimTrack_Bind(slot, arg1 + 0x90, 3); break;
            case 4: UIAnimTrack_Bind(slot, arg1 + 0x9C, 3); break;
            default: UIDebugLog("UIAnim : how did you get here ...\n"); break;
            }
        }
    }
    u8* p = *(u8**)(arg0 + 0x18);
    if (p != NULL) {
        fn_801AB3CC(p, arg1, 0);
    }
    return 0;
}

// 0x801AB950
// Five UI animation slots: for each slot with a non-zero word, look up the matching
// animation track (offsets 0x68/0x74/0x80/0x90/0x9C of arg1) and feed it to UIAnimTrack_SetValue.
void UIAnimPlayer_SeekTracks(u8* arg0, u8* arg1) {
    for (s32 i = 0; i < 5; i++) {
        if (*(s32*)(arg0 + i * 4 + 4) != 0) {
            u8* temp = UIAnimTrack_FindKeyFrame(*(u8**)(arg0 + i * 4 + 4), 0, lbl_805FFA98);
            u8* dst;
            switch (i) {
            case 0:
                dst = arg1 + 0x68;
                break;
            case 1:
                dst = arg1 + 0x74;
                break;
            case 2:
                dst = arg1 + 0x80;
                break;
            case 3:
                dst = arg1 + 0x90;
                break;
            case 4:
                dst = arg1 + 0x9C;
                break;
            default:
                UIDebugLog("UIAnim : how did you get here ...\n");
                dst = NULL;
                break;
            }
            if (temp != NULL) {
                UIAnimTrack_SetValue(temp, dst);
            }
        }
    }
}

// 0x801ABAF4
// Creates a UI anim player as a copy of the description: allocates the player from pool A, a track from
// pool B for each used slot (five at +0x4) and one from pool C for the optional listener (+0x18),
// releasing the player again if a pool is exhausted. Starts it at the end when its length is
// non-negative, otherwise at the description's start time.
void* UIAnimPlayer_Alloc(void* anim) {
    u8* src = (u8*)anim;
    u8* dst = (u8*)NodePool_AllocItem(gUIAnimPlayerPoolA);
    if (dst == NULL) {
        UIDebugLog(lbl_803838A0);
        return NULL;
    }
    for (s32 i = 0; i < 5; i++) {
        if (*(s32*)(src + 4 + i * 4) != 0) {
            u8* track = (u8*)NodePool_AllocItem(gUIAnimPlayerPoolB);
            if (track == NULL) {
                UIDebugLog(lbl_803838D0);
                UIAnimPlayer_Free(dst);
                return NULL;
            }
            *(u8**)(dst + 4 + i * 4) = track;
        } else {
            *(u8**)(dst + 4 + i * 4) = NULL;
        }
    }
    if (*(s32*)(src + 0x18) != 0) {
        u8* listener = (u8*)NodePool_AllocItem(gUIAnimPlayerPoolC);
        if (listener == NULL) {
            UIDebugLog(lbl_803838D0);
            UIAnimPlayer_Free(dst);
            return NULL;
        }
        *(u8**)(dst + 0x18) = listener;
    } else {
        *(u8**)(dst + 0x18) = NULL;
    }
    UIAnimPlayer_CopyFrom(dst, src);
    if (fn_801AB818(src) >= 0.0f) {
        fn_801AB748(dst, 0.0f);
    } else {
        fn_801AB748(dst, fn_801AB7F0(src));
    }
    return dst;
}

// 0x801ABC50
// Returns the element's five child slots (+0x4..+0x18) and its own slot to the UI pools.
void UIAnimPlayer_Free(void* h) {
    u8* arg0 = (u8*)h;
    u8* cur = arg0;

    for (s32 i = 0; i < 5; i++) {
        u8* item = *(u8**)(cur + 0x4);
        if (item != NULL) {
            NodePool_FreeItem(gUIAnimPlayerPoolB, item);
        }
        cur += 4;
        *(void**)cur = NULL;
    }
    {
        u8* item = *(u8**)(arg0 + 0x18);
        if (item != NULL) {
            NodePool_FreeItem(gUIAnimPlayerPoolC, item);
        }
    }
    *(void**)(arg0 + 0x18) = NULL;
    NodePool_FreeItem(gUIAnimPlayerPoolA, arg0);
}
}

extern "C" {
void* MemAllocDefault(u32 size);

u8* NodePool_Construct(void* p, s32 a4, s32 a5, s32 a6, s32 a7);
}

extern "C" {
// 0x801ABA2C
// Lazily creates the three UI element pools.
void UIAnimPlayer_CreatePools(void) {
    if (gUIAnimPlayerPoolA == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolA = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x38, 0x10, 0x40, 0);
        }
    }
    if (gUIAnimPlayerPoolB == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolB = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x30, 0x10, 0x140, 0);
        }
    }
    if (gUIAnimPlayerPoolC == NULL) {
        u8* p = (u8*)MemAllocDefault(0x2C);
        gUIAnimPlayerPoolC = p;
        if (p != NULL) {
            NodePool_Construct(p, 0x14, 0x10, 0x40, 0);
        }
    }
}
}

#include "game/part.h"

extern "C" {
// 0x801AA79C
// Copies the record at src into dst (fields +0x4, +0x8..+0x14), clears +0x0 (byte) and +0x18.
s32 UIAnimTrack_CopyFrom(u8* dst, u8* src) {
    *(s32*)(dst + 0x8) = *(s32*)(src + 0x8);
    *(s32*)(dst + 0xC) = *(s32*)(src + 0xC);
    *(s32*)(dst + 0x10) = *(s32*)(src + 0x10);
    *(s32*)(dst + 0x14) = *(s32*)(src + 0x14);
    *(s32*)(dst + 0x18) = 0;
    *(u8*)(dst + 0x0) = 0;
    *(s32*)(dst + 0x4) = *(s32*)(src + 0x4);
    return 0;
}

// 0x801AA85C
// Stores the track's value and source pointer; when the flag byte at +0x1C is set, copies
// four floats from the source into +0x20..+0x2C.
s32 UIAnimTrack_Bind(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x14) = arg2;
    *(void**)(arg0 + 0x18) = arg1;
    if (*(u8*)(arg0 + 0x1C) != 0) {
        *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x0);
        *(f32*)(arg0 + 0x24) = *(f32*)(arg1 + 0x4);
        *(f32*)(arg0 + 0x28) = *(f32*)(arg1 + 0x8);
        *(f32*)(arg0 + 0x2C) = *(f32*)(arg1 + 0xC);
    }
    return 0;
}
}

// 0x801AAEE4
// Copies the words at +0x4, +0x8, +0xC and +0x10 of a4 into a3, clears the byte at +0x0 of a3; returns 0.
extern "C" s32 fn_801AAEE4(u8* a3, u8* a4) {
    *(s32*)(a3 + 0x8) = *(s32*)(a4 + 0x8);
    *(s32*)(a3 + 0xC) = *(s32*)(a4 + 0xC);
    *(s32*)(a3 + 0x10) = *(s32*)(a4 + 0x10);
    *(u8*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = *(s32*)(a4 + 0x4);
    return 0;
}

// 0x801AB818
// Returns the float at +0x28.
extern "C" f32 fn_801AB818(u8* a3) {
    return *(f32*)(a3 + 0x28);
}
