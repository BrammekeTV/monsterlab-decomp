// Small functions batch (miss682): verified against asm.
#include "types.h"
#include <math.h>

extern "C" {

u32  RandomU32(void);                      // 0x80143460

u8*  fn_800ABD80(u8* arg0);                // 0x800ABD80
s32  GrowJuice_FindHitPoint(u8* p, u8* q, f32* out);  // 0x800AAAF8
s32  fn_801C3624(u8* arg0, u8* arg1, u8* arg2, f32* arg3, u8* arg4);  // 0x801C3624
void* CollisionPrimitive_Delete(u8* arg0, s32 arg1);     // 0x801ACCA0

s32  fn_800C2628(s32 a, s32 b);            // 0x800C2628 (a = word at obj+0x60, b = node value)

void GrowJuice_PickRandomPose(u8* p, f32* a, f32 dt);  // 0x800AC390

extern f32 lbl_805FDF18;
extern f32 lbl_805FDF1C;
extern f32 lbl_805FDF28;

extern f32 lbl_805FE390;

extern u8 lbl_80383A88[];

}

extern "C" {

// 0x800AA68C
// Writes a 3-float output vector: either the interpolated point from fn_801C3624 or a stored default.
void fn_800AA68C(u8* arg0, u8* arg1, u8* arg2) {
    u8 blk[0x40];  // stack frame at sp+0x18: name pointer, count, floats, scratch at +0x3C
    f32 sp8;
    f32 spC;
    f32 sp10;
    f32 sp14;

    *(f32*)(arg0 + 0x8) = lbl_805FDF18;
    *(f32*)(arg0 + 0x4) = lbl_805FDF18;
    *(f32*)(arg0 + 0x0) = lbl_805FDF18;
    *(void**)(blk + 0x0) = lbl_80383A88;
    *(s32*)(blk + 0x4) = 0;
    *(f32*)(blk + 0x3C) = *(f32*)(fn_800ABD80(*(u8**)(arg1 + 0xB8)) + 0x3C);
    *(f32*)(blk + 0x14) = *(f32*)(arg1 + 0x6C4);
    *(f32*)(blk + 0x18) = *(f32*)(arg1 + 0x6C8);
    *(f32*)(blk + 0x1C) = *(f32*)(arg1 + 0x6CC);
    *(f32*)(blk + 0x20) = *(f32*)(arg1 + 0x6B8);
    *(f32*)(blk + 0x24) = *(f32*)(arg1 + 0x6BC);
    *(f32*)(blk + 0x28) = *(f32*)(arg1 + 0x6C0);

    if (GrowJuice_FindHitPoint(arg1, blk, (f32*)arg0) != 0) {
        sp8 = lbl_805FDF18;
        spC = lbl_805FDF18;
        sp10 = lbl_805FDF18;
        sp14 = lbl_805FDF18;
        fn_801C3624(arg0, arg1 + 0x6B8, arg1 + 0x6C4, &sp8, (u8*)&spC);
        *(f32*)(arg0 + 0x0) = spC;
        *(f32*)(arg0 + 0x4) = sp10;
        *(f32*)(arg0 + 0x8) = sp14;
    } else {
        *(f32*)(arg0 + 0x0) = *(f32*)(arg1 + 0x6AC);
        *(f32*)(arg0 + 0x4) = *(f32*)(arg1 + 0x6B0);
        *(f32*)(arg0 + 0x8) = *(f32*)(arg1 + 0x6B4);
    }
    CollisionPrimitive_Delete(blk, 0);
}

// 0x800AA7A8
// Picks one of the 7 entries whose two linked sub-objects are both inactive (random choice) and
// blends its position with a fraction of the 0x6A0 timer, then calls GrowJuice_PickRandomPose on it.
void GrowJuice_PickFreeSpawnEntry(u8* arg0) {
    s32 count = 0;
    s32 i;
    u32 target;

    for (i = 0; i < 7; i++) {
        u8* e = arg0 + i * 4;
        if (*(s32*)(*(u8**)(e + 0x118) + 0x264) == 0 && *(s32*)(*(u8**)(e + 0xE0) + 0x264) == 0) {
            count += 1;
        }
    }
    if (count > 0) {
        target = RandomU32() % (u32)count;
        for (i = 0; i < 7; i++) {
            u8* e = arg0 + i * 4;
            if (*(s32*)(*(u8**)(e + 0x118) + 0x264) == 0 && *(s32*)(*(u8**)(e + 0xE0) + 0x264) == 0) {
                if (target == 0) {
                    f32 frac = *(f32*)(arg0 + 0x6A0) / lbl_805FDF28;
                    u8* src = *(u8**)(*(u8**)(e + 0x118) + 0x4);
                    f32 pos[3];
                    pos[0] = *(f32*)(src + 0x0);
                    pos[1] = *(f32*)(src + 0x4);
                    pos[2] = *(f32*)(src + 0x8);
                    // r6 is not set before the call: passed as 0.
                    GrowJuice_PickRandomPose(*(u8**)(e + 0xE0), pos, lbl_805FDF1C - frac); /* asm also sets r5/r6/f2: unused by the callee */
                    return;
                }
                target -= 1;
            }
        }
    }
}

// 0x800C2EE4
// Looks up the element at index 0x6C in the 0x78 array (range 0x70..0x70+0x74) and, if valid,
// passes its value through fn_800C2628; returns the byte at obj+0x26D after a virtual call.
u8 fn_800C2EE4(u8* arg0, u8* arg1) {
    typedef void (*FnF32)(u8*, f32);
    s32 v = 0;
    s32 idx = *(s32*)(arg0 + 0x6C);

    if (idx >= 0 && *(s32*)(arg0 + 0x70) >= 0) {
        s32 size = *(s32*)(arg0 + 0x74);
        s32 start = *(s32*)(arg0 + 0x70);
        s32 inRange = 0;
        u8* node = NULL;

        if (idx < size) {
            if (start < idx) {
                start += size;
            }
            inRange = (idx <= start);
        }
        if (inRange) {
            node = *(u8**)(arg0 + 0x78) + idx * 4;
        }
        *(u8**)(arg0 + 0x7C) = node;
        if (node != NULL) {
            v = *(s32*)node;
        }
    }
    if (fn_800C2628(*(s32*)(arg0 + 0x60), v) != 0) {
        return 0;
    }
    (*(FnF32*)(*(u8**)arg1 + 0xC4))(arg1, lbl_805FE390);
    return *(u8*)(arg1 + 0x26D);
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

}  // extern "C"
