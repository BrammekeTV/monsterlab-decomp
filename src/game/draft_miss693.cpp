#include "types.h"

// Chain-update helper shared by fn_800CDEA0 / fn_800CDFE0 / fn_800CE124 / fn_800CE258:
// writes the new position into the object's transform (+0x4) and sets the four flag bits.
static void chain_apply_pos(u8* p, f32 x, f32 y, f32 z) {
    u8* sub = *(u8**)(p + 0x4);
    *(f32*)(sub + 0x0) = x;
    *(f32*)(sub + 0x4) = y;
    *(f32*)(sub + 0x8) = z;
    *(s32*)(sub + 0x20) |= 0x8000;
    *(s32*)(sub + 0x20) |= 0x10000000;
    *(s32*)(sub + 0x20) |= 0x4000;
    *(s32*)(sub + 0x20) |= 0x10000000;
}

extern "C" {

extern f32 lbl_805FE540;                    // float constant (accumulator seed)

}

extern "C" {

// 0x800CDEA0
// For each of 3 slots: walks the 3-entry chain (+0x34 sources), then the last entry
// attaches the root at +0x264 and writes the accumulated position to the root's transform.
void fn_800CDEA0(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 4;
        u8* root = *(u8**)(base + 0x28);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 0; j < 3; j++) {
            u8* slot = base + j * 0xC;
            if (j != 2) {
                u8* src = *(u8**)(slot + 0x34);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax + *(f32*)(root + 0x264);
                ay = ay + lbl_805FE540;
                az = az + lbl_805FE540;
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CDFE0
// Mirror of fn_800CDEA0: walks the chain backwards (+0x1C sources, root at +0x40) and subtracts.
void fn_800CDFE0(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 4;
        u8* root = *(u8**)(base + 0x40);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 2; j >= 0; j--) {
            u8* slot = base + j * 0xC;
            if (j != 0) {
                u8* src = *(u8**)(slot + 0x1C);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax - *(f32*)(root + 0x264);
                ay = ay - lbl_805FE540;
                az = az - lbl_805FE540;
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CE124
// Same chain walk as fn_800CDEA0 with the root taken from +0x28 and the Z term from +0x26C.
void fn_800CE124(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 0xC;
        u8* root = *(u8**)(base + 0x28);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 0; j < 3; j++) {
            u8* slot = base + j * 4;
            if (j != 2) {
                u8* src = *(u8**)(slot + 0x2C);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax + lbl_805FE540;
                ay = ay + lbl_805FE540;
                az = az + *(f32*)(root + 0x26C);
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

// 0x800CE258
// Reverse-order chain walk (sources at +0x24, root at +0x30) subtracting the Z term from +0x26C.
void fn_800CE258(u8* arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        u8* base = arg0 + i * 0xC;
        u8* root = *(u8**)(base + 0x30);
        f32 ax = lbl_805FE540;
        f32 ay = lbl_805FE540;
        f32 az = lbl_805FE540;
        s32 j;
        for (j = 2; j >= 0; j--) {
            u8* slot = base + j * 4;
            if (j != 0) {
                u8* src = *(u8**)(slot + 0x24);
                u8* sub;
                *(u8**)(slot + 0x28) = src;
                sub = *(u8**)(src + 0x4);
                ax = *(f32*)(sub + 0x0);
                ay = *(f32*)(sub + 0x4);
                az = *(f32*)(sub + 0x8);
            } else {
                *(u8**)(slot + 0x28) = root;
                ax = ax - lbl_805FE540;
                ay = ay - lbl_805FE540;
                az = az - *(f32*)(root + 0x26C);
                chain_apply_pos(root, ax, ay, az);
            }
        }
    }
}

}  // extern "C"
