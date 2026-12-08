// Small functions in 0x800C924C-0x800CBD4C: queue drain and nearest-item search over the
// ring buffers at +0x39C (50-slot table) and +0x464..+0x47C.
#include "types.h"

extern "C" {

u8*   Stitching_ItemQueue_GetEntry(u8* p, s32 idx);                               // 0x800CBFC8 (ring slot lookup, NULL if none)
}

extern "C" {
extern f32 lbl_805FE4B8;  // 0x805FE4B8 (float constant, "no item" distance and position)

// Returns the item stored in ring slot idx of the queue at p+0x464, or NULL.
static u8* RingItem(u8* p, s32 idx) {
    u8** slot = (u8**)Stitching_ItemQueue_GetEntry(p + 0x464, idx);
    return slot ? *slot : NULL;
}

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

}  // extern "C"
