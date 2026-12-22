// Missing functions batch 346: lightning/rope node builder, particle-source helpers, effect lists.
#include "types.h"
#include <string.h>

#include "engine/math.h"

extern "C" {

void* ObjAlloc(u32 size);                                          // 0x801D4414
void  BufferFree(void* p);                                         // 0x801D4980
void  NodePool_FreeBlocks(void* p);                                        // 0x801EB748
void* FixedPool_Init(u8* pool, s32 elemSize, s32 align, u8* buf, u32 size);  // 0x801EB858
void  fn_801EBD1C(u8* node, void* owner);                          // 0x801EBD1C

}

extern "C" {

// 0x801C76FC
// Builds three object pools (0xAC-byte, 0x80-byte and 0x34-byte elements, each over a caller
// buffer) plus a lookup block sized from the second pool; sets the state at +0x20 to 4.
void ParticleEffectMgr_CreatePools(u8* arg0, void* buf0, u32 size0, void* buf1, u32 size1, void* buf2, u32 size2) {
    void* p = ObjAlloc(0x2C);
    *(void**)(arg0 + 0x14) = p;
    if (p != NULL) FixedPool_Init((u8*)p, 0xAC, 0x10, (u8*)buf0, size0);

    p = ObjAlloc(0x2C);
    *(void**)(arg0 + 0x18) = p;
    if (p != NULL) FixedPool_Init((u8*)p, 0x80, 0x10, (u8*)buf1, size1);

    u8* blk = (u8*)ObjAlloc(0x10);
    *(u8**)(arg0 + 0x10) = blk;
    if (blk != NULL) {
        u8* poolA = *(u8**)(arg0 + 0x14);
        *(s32*)(blk + 0x0) = *(s32*)*(u8**)(arg0 + 0x18);
        *(void**)(blk + 0xC) = ObjAlloc((u32)(*(s32*)(blk + 0x0) * 4));
        *(void**)(blk + 0x8) = ObjAlloc((u32)(*(s32*)(blk + 0x0) * 4));
        *(s32*)(blk + 0x4) = 0;
        for (s32 i = 0; i < *(s32*)(blk + 0x0); i++) {
            *(s32*)(*(u8**)(blk + 0x8) + i * 4) = 0;
            void* item = ObjAlloc(8);
            *(void**)(*(u8**)(blk + 0xC) + i * 4) = item;
            if (*(void**)(*(u8**)(blk + 0xC) + i * 4) != NULL) fn_801EBD1C(*(u8**)(*(u8**)(blk + 0xC) + i * 4), poolA);
        }
    }

    p = ObjAlloc(0x2C);
    *(void**)(arg0 + 0xC) = p;
    if (p != NULL) FixedPool_Init((u8*)p, 0x34, 0x10, (u8*)buf2, size2);
    *(s32*)(arg0 + 0x20) = 4;
}

// 0x801C7874
// Destructor for the structure built above: releases the three pools and the lookup block.
void ParticleEffectMgr_FreePools(u8* arg0) {
    if (*(u8**)(arg0 + 0xC) != NULL) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0xC));
        BufferFree(*(u8**)(arg0 + 0xC));
        *(u8**)(arg0 + 0xC) = NULL;
    }
    u8* blk = *(u8**)(arg0 + 0x10);
    if (blk != NULL) {
        if (*(u8**)(blk + 0x8) != NULL) {
            BufferFree(*(u8**)(blk + 0x8));
            *(u8**)(blk + 0x8) = NULL;
        }
        if (*(u8**)(blk + 0xC) != NULL) {
            for (s32 i = 0; i < *(s32*)(blk + 0x0); i++) {
                void* item = *(void**)(*(u8**)(blk + 0xC) + i * 4);
                if (item != NULL) BufferFree(item);
            }
            BufferFree(*(u8**)(blk + 0xC));
            *(u8**)(blk + 0xC) = NULL;
        }
        BufferFree(*(u8**)(arg0 + 0x10));
        *(u8**)(arg0 + 0x10) = NULL;
    }
    if (*(u8**)(arg0 + 0x14) != NULL) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0x14));
        BufferFree(*(u8**)(arg0 + 0x14));
        *(u8**)(arg0 + 0x14) = NULL;
    }
    if (*(u8**)(arg0 + 0x18) != NULL) {
        NodePool_FreeBlocks(*(u8**)(arg0 + 0x18));
        BufferFree(*(u8**)(arg0 + 0x18));
        *(u8**)(arg0 + 0x18) = NULL;
    }
    *(s32*)(arg0 + 0x1C) = 0;
}

}  // extern "C"
