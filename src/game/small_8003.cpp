// Small functions in 0x8003xxxx.
#include "types.h"

extern "C" {
void  operator_delete(void* p);                                 // 0x801D426C
void  Challenge_PlayChatter0(void);                                        // 0x80022E10
void  Challenge_PlayChatter1(void);                                        // 0x80022F28
void  Challenge_PlayStartVoice(void);                                       // 0x80021ECC
void  Challenge_StartTimer(u8* p, f32 v);                                // 0x800223F0
void* CatchObject_Remove(u8* p);                                       // 0x80030368 (tail-called, returns through)
void  CatchObject_PlayAnim(u8* p, f32 f1);                               // 0x80030554
s32   CatchObject_HitTest(u8* p, const f32* v);                         // 0x800304DC

extern u8  gSewerItemVtable[];   // 0x80357A98 (vtable)
extern u8  gSewerBottleVtable[];   // 0x80357BA8 (vtable)
extern u8  gSewerMetalVtable[];   // 0x80357B70 (vtable)
extern u8  gSewerRingVtable[];   // 0x80357B38 (vtable)
extern u8  gSewerBubbleVtable[];   // 0x80357B00 (vtable)
extern u8  gSewerFishVtable[];   // 0x80357AC8 (vtable)
extern f32 lbl_805FCCA0;     // 0x805FCCA0
extern f32 lbl_805FCCA4;     // 0x805FCCA4
extern f32 lbl_805FCCD0;     // 0x805FCCD0
extern f32 lbl_805FCCD4;     // 0x805FCCD4
extern f32 lbl_805FCCF8;     // 0x805FCCF8

// 0x800300E0
// Advances the counter at +0xF84; when it reaches 3 it resets to 0 and calls Challenge_PlayChatter0.
void CatchMinigame_PlayChatter0(u8* p) {
    s32 c = *(s32*)(p + 0xf84);
    if (c >= 3) {
        Challenge_PlayChatter0();
        *(s32*)(p + 0xf84) = 0;
    } else {
        *(s32*)(p + 0xf84) = c + 1;
    }
}

// 0x8003012C
// Clears +0xF84; advances the counter at +0xF80, and when it is 1 or more calls Challenge_PlayChatter1 and resets it.
void CatchMinigame_PlayChatter1(u8* p) {
    s32 c = *(s32*)(p + 0xf80);
    *(s32*)(p + 0xf84) = 0;
    if (c >= 1) {
        Challenge_PlayChatter1();
        *(s32*)(p + 0xf80) = 0;
    } else {
        *(s32*)(p + 0xf80) = c + 1;
    }
}

// 0x80030228
// Base init: sets vtable gSewerItemVtable, clears fields, sets +0x10 = -1, and the floats at +0x18 and +0x28.
void CatchObject_Init(u8* p) {
    *(u8**)(p + 0x0)   = gSewerItemVtable;
    *(s32*)(p + 0x10)  = -1;
    *(s32*)(p + 0x24)  = 0;
    *(s32*)(p + 0x4)   = 0;
    *(u8*)(p + 0x20)   = 0;
    *(s32*)(p + 0xc)   = 0;
    *(s32*)(p + 0x8)   = 0;
    *(s32*)(p + 0x1c)  = 0;
    *(s32*)(p + 0x14)  = 0;
    *(f32*)(p + 0x18)  = lbl_805FCCA0;
    *(f32*)(p + 0x28)  = lbl_805FCCA4;
}

// 0x80030270
// Frees p when del > 0; returns p.
u8* CatchObject_Delete(u8* p, s32 del) {
    if (p && del > 0) operator_delete(p);
    return p;
}

// 0x80030604
// Base init, then sets vtable gSewerBottleVtable and type field +0x1C = 4.
u8* CatchObject4_Init(u8* p) {
    CatchObject_Init(p);
    *(s32*)(p + 0x1c) = 4;
    *(u8**)(p + 0x0)  = gSewerBottleVtable;
    return p;
}

// 0x80030648
// Deleting destructor: base dtor (CatchObject_Delete with 0), then free if del > 0.
u8* CatchObject4_Delete(u8* p, s32 del) {
    if (p) {
        CatchObject_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800306A0
// Copies the 3-float vector and forwards it to CatchObject_HitTest.
s32 CatchObject4_HitTest(u8* p, f32* v) {
    f32 tmp[3] = { v[0], v[1], v[2] };
    return CatchObject_HitTest(p, tmp);
}

// 0x80030754
// Base init, then sets vtable gSewerMetalVtable and type field +0x1C = 2.
u8* CatchObject2_Init(u8* p) {
    CatchObject_Init(p);
    *(s32*)(p + 0x1c) = 2;
    *(u8**)(p + 0x0)  = gSewerMetalVtable;
    return p;
}

// 0x80030798
// Deleting destructor: base dtor (CatchObject_Delete with 0), then free if del > 0.
u8* CatchObject2_Delete(u8* p, s32 del) {
    if (p) {
        CatchObject_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x800307F0
// Copies the 3-float vector and forwards it to CatchObject_HitTest.
s32 CatchObject2_HitTest(u8* p, f32* v) {
    f32 tmp[3] = { v[0], v[1], v[2] };
    return CatchObject_HitTest(p, tmp);
}

// 0x800308A4
// Base init, then sets vtable gSewerRingVtable and type field +0x1C = 3.
u8* CatchObject3_Init(u8* p) {
    CatchObject_Init(p);
    *(s32*)(p + 0x1c) = 3;
    *(u8**)(p + 0x0)  = gSewerRingVtable;
    return p;
}

// 0x800308E8
// Deleting destructor: base dtor (CatchObject_Delete with 0), then free if del > 0.
u8* CatchObject3_Delete(u8* p, s32 del) {
    if (p) {
        CatchObject_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x80030940
// Copies the 3-float vector and forwards it to CatchObject_HitTest.
s32 CatchObject3_HitTest(u8* p, f32* v) {
    f32 tmp[3] = { v[0], v[1], v[2] };
    return CatchObject_HitTest(p, tmp);
}

// 0x800309F4
// Base init, then sets vtable gSewerBubbleVtable, type field +0x1C = 5, and +0x38 = 0.
u8* CatchObject5_Init(u8* p) {
    CatchObject_Init(p);
    *(u8**)(p + 0x0)  = gSewerBubbleVtable;
    *(s32*)(p + 0x1c) = 5;
    *(s32*)(p + 0x38) = 0;
    return p;
}

// 0x80030A40
// Deleting destructor: base dtor (CatchObject_Delete with 0), then free if del > 0.
u8* CatchObject5_Delete(u8* p, s32 del) {
    if (p) {
        CatchObject_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x80030B6C
// Base init, then sets vtable gSewerFishVtable, +0x3C = 1, +0x40 = 0, +0x1C = 1, +0x38 = 0, and float +0x28.
u8* CatchObject1_Init(u8* p) {
    CatchObject_Init(p);
    *(s32*)(p + 0x3c) = 1;
    *(u8**)(p + 0x0)  = gSewerFishVtable;
    *(s32*)(p + 0x40) = 0;
    *(s32*)(p + 0x1c) = 1;
    *(s32*)(p + 0x38) = 0;
    *(f32*)(p + 0x28) = lbl_805FCCD0;
    return p;
}

// 0x80030BC8
// Deleting destructor: base dtor (CatchObject_Delete with 0), then free if del > 0.
u8* CatchObject1_Delete(u8* p, s32 del) {
    if (p) {
        CatchObject_Delete(p, 0);
        if (del > 0) operator_delete(p);
    }
    return p;
}

// 0x80030EF4
// State machine on +0x38: 3 becomes 4; 0 or 5 tail-calls CatchObject_Remove; otherwise returns the pointer at +0xC.
void* CatchObject1_Remove(u8* p) {
    s32 st = *(s32*)(p + 0x38);
    if (st == 3) {
        *(s32*)(p + 0x38) = 4;
    } else if (st == 0 || st == 5) {
        return CatchObject_Remove(p);
    }
    return *(void**)(p + 0xc);
}

// 0x80031004
// Resets +0x38, calls CatchObject_PlayAnim on the object, then sets three floats in the sub-object at +0x4.
void CatchObject1_PlayAnim(u8* p, f32 f1) {
    CatchObject_PlayAnim(p, f1);
    *(s32*)(p + 0x38) = 0;
    u8* q = *(u8**)(p + 0x4);
    *(f32*)(q + 0x74) = lbl_805FCCF8;
    *(f32*)(q + 0x78) = lbl_805FCCF8;
    *(f32*)(q + 0x7c) = lbl_805FCCD4;
}

// 0x8003174C
// Calls Challenge_PlayStartVoice, then Challenge_StartTimer with the signed integer at +0x98 converted to float.
void GemMining_Start(u8* p) {
    Challenge_PlayStartVoice();
    f32 v = (f32)*(s32*)(p + 0x98);
    Challenge_StartTimer(p, v);
}
}
