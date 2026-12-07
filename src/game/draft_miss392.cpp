// Drafts miss392: bracket-matching record builder (0x80174788), GX light-direction upload
// (0x80175A0C), two display-list sort routines (0x80182B64 / 0x80182FAC) and the draw-list
// executor (0x801833B8).
#include "types.h"
#include "revolution.h"

extern "C" {
u8*  AnimPose_Alloc(s32 kind, s32 count);                        // 0x8016B50C

extern f32  gViewMatrix[12];       // 0x804010D8 (3x4 matrix)

extern u8*  gSgMem;           // 0x805FB608 (allocator object, slot +0 = alloc)

extern f32  lbl_805FF6B0;           // 0x805FF6B0 (0.0)
extern f32  lbl_805FF6B4;           // 0x805FF6B4 (1.0)
extern f32  lbl_805FF6E4;           // 0x805FF6E4 (direction scale)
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

// 0x80175A0C
// Sends light direction `dir` (transformed by the 3x3 part of gViewMatrix and scaled) to the
// GX transform unit as register block `idx`, followed by three constant vectors.
void GX_LoadLightDirection(s32 idx, const f32* dir) {
    s32 base = idx * 0x10;
    f32 x = dir[0];
    f32 y = dir[1];
    f32 z = dir[2];
    const f32* m = gViewMatrix;
    f32 tx = (m[6] * z) + ((m[0] * x) + (m[3] * y));
    f32 ty = (m[7] * z) + ((m[1] * x) + (m[4] * y));
    f32 tz = (m[8] * z) + ((m[2] * x) + (m[5] * y));
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60A);
    GXWGFifo._f32 = tx * lbl_805FF6E4;
    GXWGFifo._f32 = ty * lbl_805FF6E4;
    GXWGFifo._f32 = tz * lbl_805FF6E4;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x60D);
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x604);
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 2;
    GXWGFifo._u16 = (u16)(base + 0x607);
    GXWGFifo._f32 = lbl_805FF6B4;
    GXWGFifo._f32 = lbl_805FF6B0;
    GXWGFifo._f32 = lbl_805FF6B0;
}

}  // extern "C"
