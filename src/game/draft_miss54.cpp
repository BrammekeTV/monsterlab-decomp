// Miscellaneous small functions (event broadcast, entity copy, ...), draft batch miss54.
#include "types.h"
#include "game/part.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void* gEventMgr;           // 0x805FB6C8

extern "C" {

void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void SegmentPath_GetPointAt(f32* out, void* a, f32 t);   // 0x8010B200

extern u8 gScriptCtx[];               // 0x803C4298

void Entity_Prop_Construct(u8* p, s32 a, void* params, s32 b);   // 0x800690D4 (base ctor)
void fn_8007A394(u8* a);                // 0x8007A394 (writes the fields at +0, +4, +8, +0x1C, +0x20)
u8* fn_8015EC9C(u8* tbl, f32 a, f32 b);   // 0x8015EC9C (stub, returns tbl)
u8* SpikeRecognizer_Construct(u8* p, s32 a4);         // 0x801F9544
extern u8 lbl_8035AED8[];               // 0x8035AED8 (vtable)
extern u8 lbl_8040D500[];               // 0x8040D500

void* MemAllocCounted(s32 n);               // 0x801D40E0

void ReactorFastener_GetLocatorPos(f32* out, u8* obj);    // 0x80097BCC
f64 fn_8033F1F4(f64 x);                 // 0x8033F1F4

void CastleSaw_TreeInsertFixup(u8* node, u8* root);  // 0x800A2AEC
s32 fn_80336BF8(u8* file, const char* fmt, ...);  // 0x80336BF8
void fn_8033B09C(void);                 // 0x8033B09C
void operator_delete(void* p);          // 0x801D426C
extern u8 __files[];                    // 0x803B4978
extern u8 lbl_8035D4C0[];               // 0x8035D4C0 (vtable)
extern u8 lbl_8035D5C8[];               // 0x8035D5C8 (vtable)
extern u8 lbl_8035D6D0[];               // 0x8035D6D0 (vtable)
// @@DECLS
}

extern "C" {

// 0x80076BA4
// Advances a timed position blend (+0x268 elapsed / +0x264 duration, curve at +0x270) and writes
// the result into the position of the linked object (+0x4). At the end of the blend it clears
// the active byte, sends event 0x3B46FE41 and snaps the object to the start of the curve.
void Token_UpdateMove(u8* arg0, f32 dt) {
    f32 pos[3];
    f32 t = *(f32*)(arg0 + 0x268) + dt;
    f32 frac = t / *(f32*)(arg0 + 0x264);
    *(f32*)(arg0 + 0x268) = t;
    if (frac > 1.0f) frac = 1.0f;
    SegmentPath_GetPointAt(pos, *(void**)(arg0 + 0x270), frac);
    u8* o = *(u8**)(arg0 + 0x4);
    *(f32*)(o + 0x0) = pos[0];
    *(f32*)(o + 0x4) = pos[1];
    *(f32*)(o + 0x8) = pos[2];
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    if (frac >= 1.0f) {
        *(u8*)(arg0 + 0x26C) = 0;
        EventSend(gEventMgr, arg0, NULL, 0x3B46FE41u, 0, 0, 1, 0);
        SegmentPath_GetPointAt(pos, *(void**)(arg0 + 0x270), 0.0f);
        o = *(u8**)(arg0 + 0x4);
        *(f32*)(o + 0x0) = pos[0];
        *(f32*)(o + 0x4) = pos[1];
        *(f32*)(o + 0x8) = pos[2];
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x8000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x4000;
        *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) |= 0x10000000;
    }
}

// 0x8007AFC4
// Constructor: base ctor, vtable, then caches 14 float parameters from the lbl_8040D500
// table (the lookups are stubs that return the table itself).
void* WeldingGun_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(void**)arg0 = lbl_8035AED8;
    fn_8007A394(arg0 + 0x264);
    *(s32*)(arg0 + 0x29C) = 0;
    *(f32*)(arg0 + 0x298) = 0.0f;
    SpikeRecognizer_Construct(arg0 + 0x2A0, *(s32*)(gScriptCtx + 0x38));
    u8* t = fn_8015EC9C(lbl_8040D500, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x358) = *(f32*)(t + 0x60);
    *(f32*)(arg0 + 0x35C) = *(f32*)(t + 0x64);
    *(f32*)(arg0 + 0x360) = *(f32*)(t + 0x68);
    *(f32*)(arg0 + 0x364) = *(f32*)(t + 0x6C);
    t = fn_8015EC9C(lbl_8040D500, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x368) = *(f32*)(t + 0x70);
    *(f32*)(arg0 + 0x36C) = *(f32*)(t + 0x74);
    *(f32*)(arg0 + 0x370) = *(f32*)(t + 0x78);
    *(f32*)(arg0 + 0x374) = *(f32*)(t + 0x7C);
    t = fn_8015EC9C(lbl_8040D500, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x378) = *(f32*)(t + 0x80);
    *(f32*)(arg0 + 0x37C) = *(f32*)(t + 0x84);
    *(f32*)(arg0 + 0x380) = *(f32*)(t + 0x88);
    *(f32*)(arg0 + 0x384) = *(f32*)(t + 0x8C);
    t = fn_8015EC9C(lbl_8040D500, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x388) = *(f32*)(t + 0x24);
    t = fn_8015EC9C(lbl_8040D500, 0.0f, 0.0f);
    *(f32*)(arg0 + 0x38C) = *(f32*)(t + 0x1C);
    return arg0;
}

// 0x800995AC
// Sets the target object (+0x268) and, if non-null, caches its rotation (+0x278..+0x284), the
// angle between its up vector and the world Y axis (+0x294, scaled by 2/pi) and the rotation
// axis (+0x288..+0x290, the normalized cross product). Clears the timer +0x270.
void ReactorHeart_SetTargetLeak(u8* arg0, u8* arg1) {
    *(u8**)(arg0 + 0x268) = arg1;
    if (arg1 != NULL) {
        u8* o = *(u8**)(arg0 + 0x4);
        *(f32*)(arg0 + 0x278) = *(f32*)(o + 0xC);
        *(f32*)(arg0 + 0x27C) = *(f32*)(o + 0x10);
        *(f32*)(arg0 + 0x280) = *(f32*)(o + 0x14);
        *(f32*)(arg0 + 0x284) = *(f32*)(o + 0x18);
        f32 v[3];
        ReactorFastener_GetLocatorPos(v, arg1);
        const f32 up[3] = {0.0f, 1.0f, 0.0f};
        f32 refLen2 = 0.0f * 0.0f + (0.0f * 0.0f + (1.0f * 1.0f));
        f32 dot = (0.0f * v[2]) + ((0.0f * v[0]) + (1.0f * v[1]));
        f32 refLen = 0.0f;
        if (!(refLen2 <= 0.0f)) refLen = (f32)sqrt((f64)refLen2);   // original: frsqrte, 2 Newton steps
        f32 vLen2 = v[2] * v[2] + (v[0] * v[0] + v[1] * v[1]);
        f32 vLen = 0.0f;
        if (!(vLen2 <= 0.0f)) vLen = (f32)sqrt((f64)vLen2);
        f32 denom = refLen * vLen;
        f32 angle = 0.0f;
        if (!(denom <= 0.0f)) {
            f32 c = dot / denom;
            if (!(c < -1.0f)) c = c > 1.0f ? 1.0f : c; else c = -1.0f;
            angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
        }
        *(f32*)(arg0 + 0x294) = angle;
        f32 cx = up[1] * v[2] - up[2] * v[1];
        f32 cy = up[2] * v[0] - up[0] * v[2];
        f32 cz = up[0] * v[1] - up[1] * v[0];
        f32 n2 = cz * cz + (cx * cx + cy * cy);
        f32 n[3] = {0.0f, 0.0f, 0.0f};
        if (n2 != 0.0f) {
            f32 inv = (f32)(1.0 / sqrt((f64)n2));   // original: frsqrte, 2 Newton steps
            n[0] = cx * inv;
            n[1] = cy * inv;
            n[2] = cz * inv;
        }
        *(f32*)(arg0 + 0x288) = n[0];
        *(f32*)(arg0 + 0x28C) = n[1];
        *(f32*)(arg0 + 0x290) = n[2];
    }
    *(f32*)(arg0 + 0x270) = 0.0f;
}

// 0x800A59BC
// std::map-style node insert (as CastleSaw_TreeInsertNode for another tree type): allocates a 0x14-byte
// node under `parent` (left if `left` else right), copies the 8-byte value, bumps the count,
// rebalances via CastleSaw_TreeInsertFixup and optionally records it as root.
u8* SawPathTree_InsertNode(u8* tree, u8* parent, u8 left, u8 setRoot, void* value) {
    if ((u32)(*(s32*)tree + 0x10000) == 0xFFFFu) {
        fn_80336BF8(__files + 0xA0, "tree::insert length error");
        fn_8033B09C();
    }
    u8* node = (u8*)MemAllocCounted(0x14);
    if (node == NULL) {
        fn_80336BF8(__files + 0xA0, "Memory allocation failure");
        fn_8033B09C();
    }
    u8* guard = node;
    *(s32*)(node + 0xC) = ((s32*)value)[0];
    *(s32*)(node + 0x10) = ((s32*)value)[1];
    *(s32*)(node + 0x4) = 0;
    guard = NULL;
    *(s32*)(node + 0x0) = 0;
    *(u8**)(node + 0x8) = parent;
    if (left != 0) {
        *(u8**)(parent + 0x0) = node;
    } else {
        *(u8**)(parent + 0x4) = node;
    }
    s32 count = *(s32*)tree;
    *(s32*)tree = count + 1;
    CastleSaw_TreeInsertFixup(node, *(u8**)(tree + 0x4));
    if (setRoot != 0) *(u8**)(tree + 0x8) = node;
    if (guard != NULL) operator_delete(guard);
    return node;
}

// 0x800A5DD4
// Constructor: base ctor, then twice (vtable lbl_8035D6D0, then lbl_8035D5C8): sets flags
// the 0x600000 flags set, clears bit 1 on the +0x8 flags of the vtable-slot-0xC object and the low two
// bits of the +0x4 record flags.
void* BuzzsawObstacle_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    typedef u8* (*VGet)(u8*);
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = lbl_8035D6D0;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    *(void**)arg0 = lbl_8035D5C8;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    return arg0;
}

// 0x800A6008
// Same as BuzzsawObstacle_Construct with final vtable lbl_8035D4C0.
void* BuzzsawQuicksand_Construct(u8* arg0, s32 arg1, void* arg2, s32 arg3) {
    typedef u8* (*VGet)(u8*);
    Entity_Prop_Construct(arg0, arg1, arg2, arg3);
    *(u8*)(arg0 + 0x264) = 0;
    *(void**)arg0 = lbl_8035D6D0;
    *(u8*)(arg0 + 0x265) = 0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    *(void**)arg0 = lbl_8035D4C0;
    *(u32*)(arg0 + 0x15C) |= 0x600000;
    if ((*(VGet*)(*(u8**)arg0 + 0xC))(arg0) != NULL) {
        u8* p = (*(VGet*)(*(u8**)arg0 + 0xC))(arg0);
        *(u32*)(p + 0x8) &= ~2u;
    }
    *(u32*)(*(u8**)(arg0 + 0x4) + 0x20) &= ~3u;
    return arg0;
}

}
