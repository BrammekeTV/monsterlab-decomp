// Drafts miss392: bracket-matching record builder (0x80174788), GX light-direction upload
// (0x80175A0C), two display-list sort routines (0x80182B64 / 0x80182FAC) and the draw-list
// executor (0x801833B8).
#include "types.h"
#include "revolution.h"

extern "C" {
u8*  AnimPose_Alloc(s32 kind, s32 count);                        // 0x8016B50C

extern u8*  gSgMem;           // 0x805FB608 (allocator object, slot +0 = alloc)

extern f32  lbl_805FF770;           // 0x805FF770 (direction scale)
extern f32  lbl_805FF774;           // 0x805FF774 (0.0)

}

extern "C" {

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

}  // extern "C"
