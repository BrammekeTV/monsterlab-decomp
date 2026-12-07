// Small functions from the miss463 batch (0x8002xxxx to 0x8020xxxx).
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" void WiiDriverHeap_Free(void* unused, s32 value);
extern "C" void fn_802041B0(u8* p);
extern "C++" u8* fn_80135380(u8* p, s32 del);
extern "C++" u8* fn_80135340(u8* p, s32 del);
extern "C++" u8* fn_80135300(u8* p, s32 del);

extern u8 gSirLoader[];                             // 0x8048A8F0

extern "C" {

void* IdPoolNext(void* pool);                    // 0x801E6EB0

void  __register_global_object(void* obj, void (*dtor)(void*), void* handle);  // 0x8032EFC8

void  __construct_array(u8* obj, void (*cb)(void), s32 a, s32 b, s32 c);  // 0x8032F1E8
void  fn_8020415C(u8* a3);                       // 0x8020415C
void  fn_8020418C(u8* a3);                       // 0x8020418C
void  CollisionShape_BuildWorldTransform(u8* a, u8* b, u8* out, f32 x, f32 y);  // 0x801ACD08

s32   NANDInit(void);                            // 0x802675BC
s32   WiiDriver_InitSockets(void);                         // 0x802078E8
s32   fn_80207DCC(void);                         // 0x80207DCC
void* WiiDriverHeap_Alloc(s32 user, s32 arg1, s32 arg2);     // 0x80207734
void  fn_802E49B8(s32 a, const char* name, s32 b, void* cb0, void* cb1, f32 timeout);  // 0x802E49B8
void  fn_802E4D98(s32 id);                       // 0x802E4D98

extern u8  gZoneLightTable[];                       // 0x803E9FC8
extern u8  lbl_803EA0B4[];                       // 0x803EA0B4 (three floats)

extern u8  lbl_804FDAA0[];                       // 0x804FDAA0
extern u8  lbl_805FBB54[];                       // 0x805FBB54 (byte flag)
extern u8  lbl_8038743C[];                       // 0x8038743C (string)
extern s32 gConnectionState;                         // 0x805FB368
extern s32 lbl_805FB380;                         // 0x805FB380
extern s32 lbl_805FBB30;                         // 0x805FBB30
extern s32 lbl_805FBB38;                         // 0x805FBB38
extern s32 lbl_805FBB40;                         // 0x805FBB40
extern void* lbl_805FBA94;                       // 0x805FBA94
extern f32 lbl_805F991C;                         // 0x805F991C
extern f32 lbl_805FBB3C;                         // 0x805FBB3C

extern f32 lbl_805FEF18;                         // 0x805FEF18 (float constant)
extern f32 lbl_805FEF40;                         // 0x805FEF40 (float constant)
extern f32 lbl_805FFAC0;                         // 0x805FFAC0 (float constant, 1/3)
extern f32 lbl_80600348;                         // 0x80600348 (float constant)
extern f32 lbl_80600354;                         // 0x80600354 (float constant)
extern f32 lbl_80600358;                         // 0x80600358 (float constant)
extern f32 lbl_8060047C;                         // 0x8060047C (float constant)
extern f32 lbl_80600480;                         // 0x80600480 (float constant)
extern f32 lbl_806003D0;                         // 0x806003D0 (float constant)
}

extern "C" {

// 0x80135224
// Sets the three floats of lbl_803EA0B4 and registers the global destructors of the objects
// in gZoneLightTable (one per 0x18-byte record, eight in all).
void ZoneLightTable_StaticInit(void) {
    u8* base = gZoneLightTable;

    *(f32*)(lbl_803EA0B4 + 0x0) = lbl_805FEF18;
    *(f32*)(lbl_803EA0B4 + 0x4) = lbl_805FEF40;
    *(f32*)(lbl_803EA0B4 + 0x8) = lbl_805FEF18;
    __register_global_object(base + 0xC,  (void (*)(void*))fn_80135380, base);
    __register_global_object(base + 0x24, (void (*)(void*))fn_80135380, base + 0x18);
    __register_global_object(base + 0x3C, (void (*)(void*))fn_80135380, base + 0x30);
    __register_global_object(base + 0x54, (void (*)(void*))fn_80135340, base + 0x48);
    __register_global_object(base + 0x6C, (void (*)(void*))fn_80135300, base + 0x60);
    __register_global_object(base + 0x84, (void (*)(void*))fn_80135300, base + 0x78);
    __register_global_object(base + 0x9C, (void (*)(void*))fn_80135300, base + 0x90);
    __register_global_object(base + 0xB4, (void (*)(void*))fn_80135300, base + 0xA8);
}

// 0x801AFBBC
// Updates the transform block at arg0: copies the current position (+0x14..+0x1C) to +0x20..+0x28,
// computes the new vector through CollisionShape_BuildWorldTransform, and scales the vector from the owner at +0x8 by
// the average of the three values at +0x8..+0x10 of the record at +0x10. When arg1 != 0 it also
// stores the new position to +0x20..+0x28.
void CollisionPrimitive_AABBox_UpdateTransform(u8* arg0, s32 arg1) {
    u8 frame[0x48];
    u8* t3;
    u8* t4;
    f32 f8, f7, f6, k, s, s2, m;

    *(f32*)(arg0 + 0x20) = *(f32*)(arg0 + 0x14);
    *(f32*)(arg0 + 0x24) = *(f32*)(arg0 + 0x18);
    *(f32*)(arg0 + 0x28) = *(f32*)(arg0 + 0x1C);
    CollisionShape_BuildWorldTransform(arg0, *(u8**)(arg0 + 0x8) + 0xC, frame + 0x18,
                *(f32*)(arg0 + 0x18), *(f32*)(arg0 + 0x14));
    f8 = *(f32*)(frame + 0x3C);
    f7 = *(f32*)(frame + 0x40);
    f6 = *(f32*)(frame + 0x44);
    t4 = *(u8**)(arg0 + 0x10);
    *(f32*)(arg0 + 0x14) = f8;
    t3 = *(u8**)(arg0 + 0x8);
    *(f32*)(arg0 + 0x18) = f7;
    *(f32*)(arg0 + 0x1C) = f6;
    k = lbl_805FFAC0;
    s = *(f32*)(t4 + 0x8) + *(f32*)(t4 + 0xC);
    s2 = *(f32*)(t4 + 0x10) + s;
    m = k * s2;
    *(f32*)(arg0 + 0x3C) = *(f32*)(t3 + 0x28) * m;
    *(f32*)(arg0 + 0x40) = *(f32*)(t3 + 0x2C) * m;
    *(f32*)(arg0 + 0x44) = *(f32*)(t3 + 0x30) * m;
    if (arg1 != 0) {
        *(f32*)(arg0 + 0x20) = f8;
        *(f32*)(arg0 + 0x24) = f7;
        *(f32*)(arg0 + 0x28) = f6;
    }
}

// 0x80204080
// Initializes the global id pool slot and the two 0x20000-byte tables in lbl_804FDAA0 (their
// element constructors are fn_8020415C, fn_8020418C and fn_802041B0).
void fn_80204080(void) {
    u8* base = lbl_804FDAA0;
    u8* r31 = base + 0x20000;

    lbl_805FBA94 = IdPoolNext(gSirLoader);
    *(s32*)(r31 + 0x0) = 0;
    *(s32*)(r31 + 0x4) = 0;
    *(s32*)(r31 + 0x8) = 0;
    *(f32*)(r31 + 0xC) = lbl_80600358;
    *(f32*)(r31 + 0x10) = lbl_80600358;
    *(s32*)(r31 + 0x14) = 0;
    *(s32*)(r31 + 0x18) = 0;
    *(f32*)(r31 + 0x1C) = lbl_80600354;
    *(u8*)(r31 + 0x20) = 0;
    *(u8*)(r31 + 0x21) = 0;
    *(f32*)(r31 + 0x24) = lbl_806003D0;
    *(f32*)(r31 + 0x28) = lbl_80600348;
    __construct_array(r31 + 0x30, (void (*)(void))fn_8020415C, 0, 0xC0, 2);
    __construct_array(base + 0x20C08, (void (*)(void))fn_8020418C, 0, 0x114, 0x60);
    __construct_array(base + 0x27388, (void (*)(void))fn_802041B0, 0, 0x58, 0x60);
}

// 0x8020844C
// One-time startup of the monlabwii module: clears the state, runs the slot 0x30 virtual of
// arg0, initializes NAND and starts the module. Returns 1 when already started or started now.
s32 WiiDriver_Startup(u8* arg0) {
    if (lbl_805FB380 != 0) {
        return 1;
    }
    lbl_805FBB40 = 0;
    *(s32*)(arg0 + 0x4) = 0;
    {
        void* vt = *(void**)arg0;
        ((void (*)(u8*, s32))(*(void**)((u8*)vt + 0x30)))(arg0, 0);
    }
    *(u8*)lbl_805FBB54 = 0;
    NANDInit();
    if (WiiDriver_InitSockets() == 0) {
        gConnectionState = 0;
        lbl_805FBB30 = 7;
        return 0;
    }
    gConnectionState = 1;
    lbl_805F991C = lbl_8060047C;
    lbl_805FBB3C = lbl_80600480;
    fn_802E49B8(1, (const char*)lbl_8038743C, lbl_805FBB38, (void*)WiiDriverHeap_Alloc, (void*)WiiDriverHeap_Free, lbl_8060047C);
    fn_802E4D98(0x802A);
    return fn_80207DCC() != 0;
}

}  // extern "C"
