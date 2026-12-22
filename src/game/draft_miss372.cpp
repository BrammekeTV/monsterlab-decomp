// Mixed small functions: collision shape recorder (0x8013), BSP triangle query (0x8016), effect
// update (0x8016), draw list flush (0x8018), object teardown (0x8018), matrix array builder (0x8018).
#include "types.h"
#include "engine/math.h"

extern "C" {

void  fn_80052638(void);                                    // 0x80052638 (empty leaf)

void   fn_8015EC78(u8* out, u8* in);                            // 0x8015EC78 (copy vec4)

void  fn_8016C28C(u8* p, s32 v);                               // 0x8016C28C (empty leaf; leaf file declares void)
void   fn_8016C290(u8* dst, u8* src);                           // 0x8016C290 (copy vec3)
void  fn_8016D814(u8* p);                                      // 0x8016D814 (empty leaf; leaf file declares void)
s32   fn_8016CBC4(u8* ray, u8* a, u8* b);                      // 0x8016CBC4
s32   fn_8016CD60(u8* ray, u8* a, u8* b, u8* c, f32* t, u8* normal);  // 0x8016CD60

void  fn_8017514C(s32 a);                                      // 0x8017514C
void Sg_ResetPipelineState(void);                                      // 0x80175C48
void  SgDrawQueue_SortByKey(u8* list, u32 count);                        // 0x80182B64
void  SgDrawQueue_SortByDepth(u8* list, u32 count);                        // 0x80182FAC
void  SgDrawQueue_DrawList(u8* self, u8* list, s32 count);              // 0x801833B8
void  SgDrawQueue_DrawObjects(u8* self, u8* list, s32 count);              // 0x80183BD0

extern u8  gSgDrawStats[];   // 0x804129E8 (draw statistics, 4 counters)

}

typedef s32 (*TriCallback)(u8* query, u8* userData);

extern "C" {

// 0x8016CA24
// Walks a BSP-like tree (arg0: +8 node count, +0x18 vertices, +0x1C per-triangle data, +0x20 nodes)
// with the ray arg1; for every triangle hit it fills a query record and calls the callback arg2
// (query, arg3). Stops as soon as the callback returns 0.
void fn_8016CA24(u8* arg0, u8* arg1, TriCallback arg2, u8* arg3) {
    u8 query[0x40];       // sp30 (0x28 bytes on GC; padded for 8-byte pointers): ray copy, hit t, data/normal/vertex ptrs
    Vec3 normal;          // sp20
    Vec3 boxMin;          // sp14
    Vec3 boxMax;          // sp8
    s32 stack[44];        // sp58: pending node offsets

    fn_8016C28C(arg0, 0x43);
    if (*(s32*)(arg0 + 8) > 0) {
        fn_8016D814(query);
        fn_8015EC78(query, arg1);
        fn_80052638();
        s32* sp = stack;
        *(u8**)(query + 0x18) = (u8*)&normal;
        s32 off = 0;
        for (;;) {
            u8* node = *(u8**)(arg0 + 0x20) + off;
            fn_8016C290((u8*)&boxMin, node);
            fn_8016C290((u8*)&boxMax, node + 0x10);
            if (fn_8016CBC4(arg1, (u8*)&boxMin, (u8*)&boxMax) != 0) {
                u32 link = *(u32*)(node + 0xC);
                if ((link & 0x80000000u) != 0) {
                    // Leaf: list of triangles (8 bytes each) starting at +link.
                    s32 n = *(s32*)(node + 0x1C);
                    u8* tri = *(u8**)(arg0 + 0x20) + (link & 0x7FFFFFFF);
                    do {
                        u8* verts = *(u8**)(arg0 + 0x18);
                        u8* v0 = verts + *(u16*)(tri + 0) * 0xC;
                        u8* v1 = verts + *(u16*)(tri + 2) * 0xC;
                        u8* v2 = verts + *(u16*)(tri + 4) * 0xC;
                        if (fn_8016CD60(arg1, v0, v1, v2, (f32*)(query + 0x10), (u8*)&normal) != 0) {
                            *(u8**)(query + 0x14) = *(u8**)(arg0 + 0x1C) + *(u16*)(tri + 6) * 4;
                            *(u8**)(query + 0x1C) = v0;
                            *(u8**)(query + 0x20) = v1;
                            *(u8**)(query + 0x24) = v2;
                            if (arg2(query, arg3) == 0) {
                                return;
                            }
                        }
                        n--;
                        tri += 8;
                    } while (n > 0);
                    if (sp <= stack) {
                        return;
                    }
                    off = *--sp;
                } else {
                    // Inner node: remember the second child, descend into the first.
                    *sp++ = *(s32*)(node + 0x1C);
                    off = *(s32*)(node + 0xC);
                }
            } else {
                if (sp <= stack) {
                    return;
                }
                off = *--sp;
            }
        }
    }
}

// 0x80183CFC
// Flushes the four pending draw lists (counts at +0x18..+0x24, lists at +8..+0x14): updates the
// draw statistics, sorts and draws each list, then clears its count.
void SgDrawQueue_Flush(u8* arg0) {
    if (*(s32*)(arg0 + 0x18) > 0) {
        fn_8017514C(0);
        *(s32*)(gSgDrawStats + 0x0) = *(s32*)(gSgDrawStats + 0x0) + *(s32*)(arg0 + 0x18);
        SgDrawQueue_SortByKey(*(u8**)(arg0 + 0x8), *(s32*)(arg0 + 0x18));
        SgDrawQueue_DrawObjects(arg0, *(u8**)(arg0 + 0x8), *(s32*)(arg0 + 0x18));
        *(s32*)(arg0 + 0x18) = 0;
        Sg_ResetPipelineState();
    }
    if (*(s32*)(arg0 + 0x1C) > 0) {
        fn_8017514C(1);
        *(s32*)(gSgDrawStats + 0x4) = *(s32*)(gSgDrawStats + 0x4) + *(s32*)(arg0 + 0x1C);
        SgDrawQueue_SortByKey(*(u8**)(arg0 + 0xC), *(s32*)(arg0 + 0x1C));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0xC), *(s32*)(arg0 + 0x1C));
        *(s32*)(arg0 + 0x1C) = 0;
        Sg_ResetPipelineState();
    }
    if (*(s32*)(arg0 + 0x20) > 0) {
        fn_8017514C(2);
        *(s32*)(gSgDrawStats + 0x8) = *(s32*)(gSgDrawStats + 0x8) + *(s32*)(arg0 + 0x20);
        SgDrawQueue_SortByKey(*(u8**)(arg0 + 0x10), *(s32*)(arg0 + 0x20));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0x10), *(s32*)(arg0 + 0x20));
        *(s32*)(arg0 + 0x20) = 0;
        Sg_ResetPipelineState();
    }
    if (*(s32*)(arg0 + 0x24) > 0) {
        fn_8017514C(3);
        *(s32*)(gSgDrawStats + 0xC) = *(s32*)(gSgDrawStats + 0xC) + *(s32*)(arg0 + 0x24);
        SgDrawQueue_SortByDepth(*(u8**)(arg0 + 0x14), *(s32*)(arg0 + 0x24));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0x14), *(s32*)(arg0 + 0x24));
        *(s32*)(arg0 + 0x24) = 0;
        Sg_ResetPipelineState();
    }
    *(s32*)(arg0 + 0x4) = 0;
}

}  // extern "C"
