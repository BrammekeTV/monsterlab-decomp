// Assorted mid-sized functions: UI hash tree, move task init, list helpers, effect pool, UI text, ...
#include "types.h"

extern "C" {

u32 fn_80184278(u8* p);                                     // 0x80184278 (returns a size, see report)

void  fn_801C5444(u8* node, f32 dt);                          // 0x801C5444

void  fn_801C9B60(u8* p, f32 dt);                             // 0x801C9B60
void  ParticleEmitter_UpdateParticles(u8* node, u8* mgr, f32 dt);                           // 0x801CD790

void  NodePool_FreeItem(void* list, void* item);                    // 0x801EBA20
u32   strlen(const char* s);

extern s32 lbl_805FB750;                                      // 0x805FB750

extern f32 lbl_805FFE18;                                      // 0x805FFE18

// 0x801CE7FC
// Per-frame update when the manager's +0x1C record has byte +0x20 == 0: walks the list at +0x18,
// updates nodes of the current group (+0x24) every frame or, for flagged nodes, once every 4 frames
// (at 4x dt), then runs fn_801C9B60 and advances the global phase counter 0..3.
void fn_801CE7FC(u8* p, f32 dt) {
    if (*(u8*)(*(u8**)(p + 0x1c) + 0x20) != 0) return;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x4) = 0;
    u8* link = *(u8**)(*(u8**)(p + 0x18) + 0x14);
    u8* node = link ? link + 8 : NULL;
    f32 four = lbl_805FFE18;
    while (node != NULL) {
        u8* l = *(u8**)(node - 4);
        u8* next = l ? l + 8 : NULL;
        if (*(s32*)(p + 0x24) == *(s32*)(node + 0x7c)) {
            if (!((*(u32*)(node + 0x0) >> 5) & 1)) {
                ParticleEmitter_UpdateParticles(node, p, dt);
            } else if (lbl_805FB750 == *(s32*)(p + 0x4) % 4) {
                ParticleEmitter_UpdateParticles(node, p, four * dt);
            }
        }
        node = next;
        *(s32*)(p + 0x4) = *(s32*)(p + 0x4) + 1;
    }
    fn_801C9B60(p, dt);
    lbl_805FB750 = lbl_805FB750 + 1;
    if (lbl_805FB750 == 4) lbl_805FB750 = 0;
}

// 0x80173568
// Serialized size of the record: name length + 0x78 + 4 per entry, plus the first word of each
// entry's block at +0x74+i*8 (count at +0x6C), the word at *(+0x64) and the size of the block at +0x68.
s32 fn_80173568(u8* p) {
    s32 n = *(s32*)(p + 0x6c);
    s32 size = (s32)strlen(*(const char**)(p + 0x5c)) + ((n - 1) * 4 + 0x78) + 1;
    for (s32 i = 0; i < n; i++) {
        size += **(s32**)(p + 0x74 + i * 8);
    }
    s32* extra = *(s32**)(p + 0x64);
    if (extra != NULL) size += *extra;
    u8* blk = *(u8**)(p + 0x68);
    if (blk != NULL) size += (s32)fn_80184278(blk);
    return size;
}

// 0x801C3C2C
// Per-frame update of all groups (count +0x18, 0x80-byte records at +0x1C): resets the counter at +0x24,
// then for each group either counts its entries (when +0x4C != 0) or updates every node of the list at
// +0x78 with fn_801C5444, retiring flagged nodes (clears bits 0/1/6/7 and removes via NodePool_FreeItem).
void fn_801C3C2C(u8* p, f32 dt) {
    *(s32*)(p + 0x24) = 0;
    u8* grp = *(u8**)(p + 0x1c);
    for (s32 i = 0; i < *(s32*)(p + 0x18); i++, grp += 0x80) {
        if (*(s32*)(grp + 0x4c) != 0) {
            u8* link = *(u8**)(*(u8**)(grp + 0x7c) + 0x14);
            u8* node = link ? link + 8 : NULL;
            while (node != NULL) {
                u8* l = *(u8**)(node - 4);
                node = l ? l + 8 : NULL;
                *(s32*)(p + 0x24) = *(s32*)(p + 0x24) + 1;
            }
        } else {
            u8* link = *(u8**)(*(u8**)(grp + 0x78) + 0x14);
            u8* node = link ? link + 8 : NULL;
            while (node != NULL) {
                u8* l = *(u8**)(node - 4);
                u8* next = l ? l + 8 : NULL;
                fn_801C5444(node, dt);
                if (*(u32*)(node + 0x8) < 2) {
                    s32 flags = *(s32*)(node + 0x4);
                    if (flags & 2) {
                        *(s32*)(node + 0x4) = flags & ~1 & 0xFFFFFF3F & ~2;
                        if (flags & 8) NodePool_FreeItem(*(u8**)(grp + 0x78), node);
                    }
                }
                s32 f2 = *(s32*)(node + 0x4);
                if ((f2 & 8) && !(f2 & 2)) {
                    node = next;
                    if (node == NULL) break;
                }
                l = *(u8**)(node - 4);
                node = l ? l + 8 : NULL;
                *(s32*)(p + 0x24) = *(s32*)(p + 0x24) + 1;
            }
        }
    }
}

}  // extern "C"
