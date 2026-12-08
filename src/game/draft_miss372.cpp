// Mixed small functions: collision shape recorder (0x8013), BSP triangle query (0x8016), effect
// update (0x8016), draw list flush (0x8018), object teardown (0x8018), matrix array builder (0x8018).
#include "types.h"
#include "engine/math.h"

extern "C" {

void  fn_80052638(void);                                    // 0x80052638 (empty leaf)

void   fn_8015EC78(u8* out, u8* in);                            // 0x8015EC78 (copy vec4)
void  ColorRampFade_Update(u8* p, f32 dt);                              // 0x8015F224
void  FrameFx_UpdateEvents(u8* p);                                      // 0x80160808
void  FrameFx_StepSlot(u8* mgr, s32 a, u8* slot, u8* state, f32* dt, u32 b);  // 0x8016120C (jump table)
void  WaterFx_StepHeightField(u8* p);                                      // 0x80161464
void  fn_8016A2B8(u8* p);                                      // 0x8016A2B8
void  fn_8016C28C(u8* p, s32 v);                               // 0x8016C28C (empty leaf; leaf file declares void)
void   fn_8016C290(u8* dst, u8* src);                           // 0x8016C290 (copy vec3)
void  fn_8016D814(u8* p);                                      // 0x8016D814 (empty leaf; leaf file declares void)
s32   fn_8016CBC4(u8* ray, u8* a, u8* b);                      // 0x8016CBC4
s32   fn_8016CD60(u8* ray, u8* a, u8* b, u8* c, f32* t, u8* normal);  // 0x8016CD60
void  fn_8017493C(void* p);                                    // 0x8017493C
void  fn_8017514C(s32 a);                                      // 0x8017514C
void fn_80175C48(void);                                      // 0x80175C48
void  SgDrawQueue_SortByKey(u8* list, u32 count);                        // 0x80182B64
void  SgDrawQueue_SortByDepth(u8* list, u32 count);                        // 0x80182FAC
void  SgDrawQueue_DrawList(u8* self, u8* list, s32 count);              // 0x801833B8
void  SgDrawQueue_DrawObjects(u8* self, u8* list, s32 count);              // 0x80183BD0

void  AnimActor_InitSlots(void* p);                                    // 0x8018A5F4
void  operator_delete(void* p);                                // 0x801D426C

extern u8  lbl_8040D500[];   // 0x8040D500
extern u8  gEffectHandlePool[];   // 0x8040E260 (effect handle pool)
extern u8  gSgDrawStats[];   // 0x804129E8 (draw statistics, 4 counters)

extern u8* gSgMem;     // 0x805FB608 (heap-like object, free function at +4)

extern f32 lbl_805FF2C4;     // 0x805FF2C4 (1.0f)
extern f32 lbl_805FF2C8;     // 0x805FF2C8 (0.0f)
extern f32 lbl_805FF350;     // 0x805FF350 (fixed step, 1/30)
}

typedef s32 (*TriCallback)(u8* query, u8* userData);
typedef void (*HeapFreeFn)(void* p, void* heap);

extern "C" {

// 0x80161A28
// Per-frame update of the effect manager: steps every active slot (0x40 slots of 0xD8 bytes)
// by dt until it finishes (state 4) or the time runs out, then advances the fixed-step counter.
void EffectManager_Update(u8* arg0, f32 dt) {
    f32 rem;
    f32 zero;

    FrameFx_UpdateEvents(gEffectHandlePool);
    *(s32*)(arg0 + 0x3614) = 0;
    zero = lbl_805FF2C8;
    u8* slot = arg0;
    for (s32 i = 0; i < 0x40; i++, slot += 0xD8) {
        if (*(s32*)(slot + 0xD0) != 0) {
            rem = dt;
            while (*(s32*)(slot + 0xD0) != 4 && rem > zero) {
                FrameFx_StepSlot(arg0, *(s32*)(slot + 0xC4), slot, slot + 0xD0, &rem, *(u8*)(slot + 0xD4));
            }
            if (*(s32*)(slot + 0xD0) == 4) {
                s32 gen = *(s32*)(slot + 0xC0) + 0x40;
                *(s32*)(slot + 0xC0) = gen;
                *(s32*)(slot + 0xD0) = 0;
                *(s32*)(slot + 0xC8) = *(s32*)(arg0 + 0x3600);
                *(s32*)(arg0 + 0x3600) = gen & 0x3F;
            }
        }
    }
    if (*(s32*)(arg0 + 0x3614) != 0) {
        *(s32*)(arg0 + 0x40BC) = 0;
    }
    if (*(s32*)(arg0 + 0x40BC) == 0) {
        f32 step = lbl_805FF2C4;
        if (step >= dt) {
            step = dt;
        }
        f32 fixed = lbl_805FF350;
        *(f32*)(arg0 + 0x40C0) = *(f32*)(arg0 + 0x40C0) + step;
        while (*(f32*)(arg0 + 0x40C0) >= fixed) {
            WaterFx_StepHeightField(arg0);
        }
    } else {
        *(f32*)(arg0 + 0x40C0) = lbl_805FF2C8;
    }
    ColorRampFade_Update(lbl_8040D500, dt);
}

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
        fn_80175C48();
    }
    if (*(s32*)(arg0 + 0x1C) > 0) {
        fn_8017514C(1);
        *(s32*)(gSgDrawStats + 0x4) = *(s32*)(gSgDrawStats + 0x4) + *(s32*)(arg0 + 0x1C);
        SgDrawQueue_SortByKey(*(u8**)(arg0 + 0xC), *(s32*)(arg0 + 0x1C));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0xC), *(s32*)(arg0 + 0x1C));
        *(s32*)(arg0 + 0x1C) = 0;
        fn_80175C48();
    }
    if (*(s32*)(arg0 + 0x20) > 0) {
        fn_8017514C(2);
        *(s32*)(gSgDrawStats + 0x8) = *(s32*)(gSgDrawStats + 0x8) + *(s32*)(arg0 + 0x20);
        SgDrawQueue_SortByKey(*(u8**)(arg0 + 0x10), *(s32*)(arg0 + 0x20));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0x10), *(s32*)(arg0 + 0x20));
        *(s32*)(arg0 + 0x20) = 0;
        fn_80175C48();
    }
    if (*(s32*)(arg0 + 0x24) > 0) {
        fn_8017514C(3);
        *(s32*)(gSgDrawStats + 0xC) = *(s32*)(gSgDrawStats + 0xC) + *(s32*)(arg0 + 0x24);
        SgDrawQueue_SortByDepth(*(u8**)(arg0 + 0x14), *(s32*)(arg0 + 0x24));
        SgDrawQueue_DrawList(arg0, *(u8**)(arg0 + 0x14), *(s32*)(arg0 + 0x24));
        *(s32*)(arg0 + 0x24) = 0;
        fn_80175C48();
    }
    *(s32*)(arg0 + 0x4) = 0;
}

// Releases a counted sub-object at +0x14 of o (calls fn_8016A2B8 when its count at +0x10 reaches
// zero), clears o+0 and frees o through the heap object.
static void ReleaseHeapObject(u8* o) {
    u8* sub = *(u8**)(o + 0x14);
    if (sub != NULL) {
        s32 n = *(s32*)(sub + 0x10) - 1;
        *(s32*)(sub + 0x10) = n;
        if (n == 0) {
            fn_8016A2B8(sub);
        }
        *(u8**)(o + 0x14) = NULL;
    }
    *(s32*)(o + 0x0) = 0;
    (*(HeapFreeFn*)(gSgMem + 0x4))(o, gSgMem);
}

// 0x8018A41C
// Deleting destructor: frees the three 0x24-byte slots' payloads and heap objects, then the three
// heap objects at +0x74/+0x78/+0x7C, runs the base destructor and frees p if del > 0.
u8* fn_8018A41C(u8* arg0, s32 arg1) {
    if (arg0 != NULL) {
        u8* slot = arg0;
        for (s32 i = 0; i < 3; i++, slot += 0x24) {
            if (*(u8**)(slot + 0x8) != NULL) {
                fn_8017493C(*(u8**)(slot + 0x8));
                *(u8**)(slot + 0x8) = NULL;
                u8* o = *(u8**)(slot + 0x1C);
                ReleaseHeapObject(o);
                *(u8**)(slot + 0x1C) = NULL;
            }
        }
        u8* o = *(u8**)(arg0 + 0x74);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x74) = NULL;
        }
        o = *(u8**)(arg0 + 0x78);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x78) = NULL;
        }
        o = *(u8**)(arg0 + 0x7C);
        if (o != NULL) {
            ReleaseHeapObject(o);
            *(u8**)(arg0 + 0x7C) = NULL;
        }
        AnimActor_InitSlots(arg0);
        if (arg1 > 0) {
            operator_delete(arg0);
        }
    }
    return arg0;
}

}  // extern "C"
