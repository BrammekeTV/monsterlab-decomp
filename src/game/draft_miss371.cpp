#include "types.h"

extern "C" {

void* fn_801EEB20(u8* heap, u32 size); // 0x801EEB20 (heap_alloc.cpp)
s32   HeapInit(u8* arg0, u8* arg1, u32 arg2);  // 0x801EF8DC (engine.cpp)

extern u8   sMemPoolObj[]; // 0x805FB7A8 (heap selector record, +4 is the flag)
extern s32  lbl_805FB7E4;   // 0x805FB7E4 (running byte total)
extern u8   gMainHeap[]; // 0x8047CAC0 (main heap object, second heap at +0x394)
}

extern "C" {

// 0x8016F740
// Returns 1 when *a >= *b (fcmpo, then cror eq,gt,eq), 0 otherwise.
s32 ScalarGreaterEqual(f32* a, f32* b) {
    return (s32)(*a >= *b);
}

// 0x802050B0
// Writes a 4-row block of packed byte pairs (row and column index, biased by 0x80) into dst,
// row pitch in units of stride, w >> 3 entries per row.
void fn_802050B0(u8* dst, s32 w, s32 stride) {
    u32 count = (u32)w >> 3;
    s32 r10 = 0;
    s32 r11 = 0;
    for (s32 row = 0; row < 4; row++) {
        for (s32 k = 0; k < (s32)count; k++) {
            s32 a = r10 - k;
            s32 b = r11 - row;
            u8* p = dst + ((k + row * stride) * 2);
            r11 += 1;
            p[0] = (u8)(a + 0x80);
            p[1] = (u8)(b + 0x80);
            if (r11 == 4) {
                r11 = 0;
                r10 += 1;
            }
        }
    }
}

// 0x80205134
// Copies 8-byte columns of 4 rows at a time: each group of 4 source rows (stride arg2*arg4
// apart) is written as 32 bytes of 8 words into dst, advancing dst by 0x20 per column.
void fn_80205134(u8* dst, u8* src, s32 arg2, s32 arg3, s32 arg4) {
    u32 stride = (u32)arg2 * (u32)arg4;
    u32 colsPerRow = stride >> 3;
    u32 groups = (u32)arg3 >> 2;
    u32 dstOff = 0;
    u32 srcRow = 0;
    for (u32 g = 0; g < groups; g++) {
        u32 base = srcRow * stride;
        for (u32 j = 0; j < colsPerRow; j++) {
            u8* p = src + base + j * 8;
            u8* q = dst + dstOff;
            *(u32*)(q + 0x0) = *(u32*)(p + 0x0);
            *(u32*)(q + 0x4) = *(u32*)(p + 0x4);
            *(u32*)(q + 0x8) = *(u32*)(p + stride);
            *(u32*)(q + 0xC) = *(u32*)(p + stride + 0x4);
            *(u32*)(q + 0x10) = *(u32*)(p + stride * 2);
            *(u32*)(q + 0x14) = *(u32*)(p + stride * 2 + 0x4);
            *(u32*)(q + 0x18) = *(u32*)(p + stride * 3);
            *(u32*)(q + 0x1C) = *(u32*)(p + stride * 3 + 0x4);
            dstOff += 0x20;
        }
        srcRow += 4;
    }
}

// 0x801D54B0
// Adds size to lbl_805FB7E4, takes a block of that size from the main heap (or the second
// heap at +0x394 when sMemPoolObj+4 is set), zeroes obj+0x390 and initialises obj on the
// block with HeapInit. Returns 1 on success, 0 when no heap could supply the block.
s32 fn_801D54B0(u8* obj, s32 size) {
    s32 pick = 0;
    u8* block;
    lbl_805FB7E4 += size;
    if (*(s32*)(sMemPoolObj + 4) == 0) {
        pick = 1;
        block = (u8*)fn_801EEB20(gMainHeap, (u32)size);
    } else {
        block = (u8*)fn_801EEB20(gMainHeap + 0x394, (u32)size);
    }
    if (block == NULL) {
        block = (u8*)fn_801EEB20(gMainHeap + pick * 0x394, (u32)size);
        if (block == NULL) {
            return 0;
        }
    }
    *(s32*)(obj + 0x390) = 0;
    HeapInit(obj, block, (u32)size);
    return 1;
}

}  // extern "C"
