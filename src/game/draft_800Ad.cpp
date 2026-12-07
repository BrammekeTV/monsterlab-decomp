// Functions in 0x800A34xx-0x800A42xx (saw-blade prop family: init, anim states, spawn-slot setup).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

typedef u8*  (*VFnRetPtr)(u8* self);            // virtual slot returning a pointer

static const u32 kHashCastleSaw = 0x5AADD230u;       // "castle_saw"

extern "C" {
s32   AnimSetFindClip(void* set, s32 anim);                                   // 0x801AC2FC

void  PropPlayAnim(void* prop, int a, int b, BOOL once);                      // 0x80069350

void  fn_8006FA44(u8* a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);            // 0x8006FA44

void  fn_800C2174(u8* a3, void* a4, s32 a5);                                  // 0x800C2174
void  PathTrackPiece_Init(u8* p);                                                     // 0x800C4118

extern u8   lbl_803C6BF0[];   // 0x803C6BF0 (block passed to fn_8006FA44)
extern u8   lbl_803C6C08[];   // 0x803C6C08 (three 8-byte pairs)
extern f32  lbl_803C6C2C[];   // 0x803C6C2C (3-float table)
extern u8   lbl_805F8B08[];   // 0x805F8B08 (symbol address used as value)
extern u8   lbl_805F8B0C[];   // 0x805F8B0C
extern u8   lbl_805F8B10[];   // 0x805F8B10

extern f32  lbl_805FDE40;     // 0x805FDE40
extern f32  lbl_805FDE50;     // 0x805FDE50

// 0x800A3418
// Sets the 3-float table to {a, b, a}, registers the saw hashes, and fills three pointer pairs.
void fn_800A3418(void) {
    f32 a = lbl_805FDE40;
    lbl_803C6C2C[0] = a;
    lbl_803C6C2C[1] = lbl_805FDE50;
    lbl_803C6C2C[2] = a;
    fn_8006FA44(lbl_803C6BF0, 0x27A7F2C6, 3, (s32)kHashCastleSaw, (s32)0x85AB5092u, (s32)0x8D4B9D04u);
    fn_800C2174(lbl_803C6C08, lbl_805F8B08, 1);
    fn_800C2174(lbl_803C6C08 + 0x8, lbl_805F8B0C, 1);
    fn_800C2174(lbl_803C6C08 + 0x10, lbl_805F8B10, 1);
}

// 0x800A3638
// Equal-range lookup in a tree: out[0] = first node with key, out[1] = first node past it (or end).
void CastleSaw_TreeEqualRange(u8** out, u8* tree, u32* key) {
    u8* node = *(u8**)(tree + 4);
    u8* upper = tree + 4;
    u32 k = 0;
    while (node != NULL) {
        u32 nk = *(u32*)(node + 0xC);
        k = *key;
        if (k < nk) {
            upper = node;
            node = *(u8**)(node + 0x0);
        } else if (nk < k) {
            node = *(u8**)(node + 0x4);
        } else {
            u8* left = *(u8**)(node + 0x0);
            u8* right = *(u8**)(node + 0x4);
            while (left != NULL) {
                if (*(u32*)(left + 0xC) >= k) {
                    node = left;
                    left = *(u8**)(left + 0x0);
                } else {
                    left = *(u8**)(left + 0x4);
                }
            }
            while (right != NULL) {
                if (k < *(u32*)(right + 0xC)) {
                    upper = right;
                    right = *(u8**)(right + 0x0);
                } else {
                    right = *(u8**)(right + 0x4);
                }
            }
            out[0] = node;
            out[1] = upper;
            return;
        }
    }
    out[0] = upper;
    out[1] = upper;
}

// 0x800A3790
// Base state init, then plays the clip from the anim set and flags the component.
void SawTrack_Init(u8* arg0) {
    PathTrackPiece_Init(arg0);
    u8* link = *(u8**)(arg0 + 0x9C);
    if (link != NULL) {
        u8* set = *(u8**)(link + 0x48);
        if (set != NULL) {
            PropPlayAnim(arg0, AnimSetFindClip(set, (s32)0xECFDEE97u), 0, 1);
            u8* r = (*(VFnRetPtr*)(*(u8**)arg0 + 0x10))(arg0);
            *(s32*)(*(u8**)(*(u8**)r + 0x14) + 0x20) = 1;
        }
    }
}

}  // extern "C"
