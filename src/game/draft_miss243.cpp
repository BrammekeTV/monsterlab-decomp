// Decompiled functions (draft_miss243): BugCatching_UpdateTargets, ...
#include <math.h>
#include "types.h"

extern "C" {

f32  cosf(f32 x);                                           // 0x8033EC98 (MSL)

void GestureTest_PickOrthogonalDir(u8* p);                                    // 0x800D28B8
void fn_801F9164(u8* p, f32 v);                             // 0x801F9164
void fn_801F6B78(u8* p, f32* v);                            // 0x801F6B78
u8*  fn_801B3308(void);                                     // 0x801B3308
void PtrListAddUnique(u8* p, u8* q);                             // 0x801B3310

f32  sinf(f32 x);                                           // 0x8033F0A4 (MSL)

}

extern "C" {

// Affine concatenation of two 4x3 row-major matrices (3 rotation rows + a translation row):
// out = a * b.
static void ConcatMtx43(f32* out, const f32* a, const f32* b) {
    s32 r, c;
    for (r = 0; r < 4; r++) {
        for (c = 0; c < 3; c++) {
            f32 v = a[r * 3 + 0] * b[0 * 3 + c] + a[r * 3 + 1] * b[1 * 3 + c] +
                    a[r * 3 + 2] * b[2 * 3 + c];
            if (r == 3) v = v + b[9 + c];
            out[r * 3 + c] = v;
        }
    }
}

// 0x80143CA8
// Builds the rotation matrix Rx * Ry * Rz from three locator rotation values (each is a
// multiple of a quarter turn: angle = pi/2 * value).
void MtxFromLocatorRotation(f32 out[12], const void* rot) {
    const f32* r = (const f32*)rot;
    f32 mx[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 my[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 mz[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    f32 tmp[12];

    f32 a = 1.5707964f * r[0];
    f32 c = cosf(a);
    f32 sn = sinf(a);
    mx[4] = c;
    mx[5] = sn;
    mx[7] = -sn;
    mx[8] = c;

    a = 1.5707964f * r[1];
    c = cosf(a);
    sn = sinf(a);
    my[0] = c;
    my[6] = sn;
    my[2] = -sn;
    my[8] = c;

    a = 1.5707964f * r[2];
    c = cosf(a);
    sn = sinf(a);
    mz[0] = c;
    mz[4] = c;
    mz[1] = sn;
    mz[3] = -sn;

    ConcatMtx43(tmp, my, mz);
    ConcatMtx43(out, mx, tmp);
}


// Slot ring (6 vectors of 12 bytes at +0x188): true when the vector in slot [+0x180] is
// near-orthogonal (dot within +-0.0001) to the vector in slot [+0x184].
static bool RingSlotsOrtho(u8* p) {
    u8* a = p + *(s32*)(p + 0x180) * 0xC;
    u8* b = p + *(s32*)(p + 0x184) * 0xC;
    f32 d = (*(f32*)(b + 0x188) * *(f32*)(a + 0x188)) + (*(f32*)(b + 0x18C) * *(f32*)(a + 0x18C));
    d = (*(f32*)(b + 0x190) * *(f32*)(a + 0x190)) + d;
    return d > -0.0001f && d < 0.0001f;
}

// Advances the slot index [+0x180] (wrapping at 6) up to three times until the slots are
// near-orthogonal, then feeds that slot's vector to the members at +0x150C and +0x2908; when none
// qualifies, falls back to GestureTest_PickOrthogonalDir.
static void RingAdvanceAndFeed(u8* p) {
    s32 n;
    for (n = 0; n < 3; n++) {
        s32 i = *(s32*)(p + 0x180) + 1;
        *(s32*)(p + 0x180) = i;
        if (i >= 6) *(s32*)(p + 0x180) = 0;
        if (RingSlotsOrtho(p)) {
            u8* slot = p + *(s32*)(p + 0x180) * 0xC;
            f32 v[3];
            v[0] = *(f32*)(slot + 0x188);
            v[1] = *(f32*)(slot + 0x18C);
            v[2] = *(f32*)(slot + 0x190);
            fn_801F6B78(p + 0x150C, v);
            fn_801F6B78(p + 0x2908, v);
            return;
        }
    }
    GestureTest_PickOrthogonalDir(p);
}

typedef void (*VCallVec)(u8*, f32*);

// 0x800D0DC0
// Resets the member records (flags to 1/0), steps the current-direction index
// [+0x184], finds a new orthogonal slot for the +0x180 index, broadcasts the current direction to
// the members at +0x1464/+0x150C/+0x2860/+0x2908 and re-registers all 23 members in the list.
void GestureTest_Init(u8* p) {
    f32 v[3];
    u8* cur;

    *(s32*)(p + 0x268) = 1;
    *(s32*)(p + 0x368) = 1;
    *(s32*)(p + 0x41C) = 1;
    *(s32*)(p + 0x4DC) = 1;
    *(s32*)(p + 0x960) = 1;
    *(s32*)(p + 0xDE4) = 1;
    *(s32*)(p + 0x1268) = 1;
    *(s32*)(p + 0x138C) = 1;
    *(s32*)(p + 0x1440) = 1;
    *(s32*)(p + 0x1500) = 1;
    *(s32*)(p + 0x15A8) = 1;
    *(s32*)(p + 0x1664) = 0;
    *(s32*)(p + 0x1764) = 0;
    *(s32*)(p + 0x1818) = 0;
    *(s32*)(p + 0x18D8) = 0;
    *(s32*)(p + 0x1D5C) = 0;
    fn_801F9164(p + 0x1CC4, 0.25f);
    s32 idx = *(s32*)(p + 0x184) + 1;
    *(s32*)(p + 0x21E0) = 0;
    *(s32*)(p + 0x2664) = 0;
    *(s32*)(p + 0x2788) = 0;
    *(s32*)(p + 0x283C) = 0;
    *(s32*)(p + 0x28FC) = 0;
    *(s32*)(p + 0x29A4) = 0;
    *(s32*)(p + 0x184) = idx;
    if (idx >= 6) *(s32*)(p + 0x184) = 0;

    if (!RingSlotsOrtho(p)) RingAdvanceAndFeed(p);

    cur = p + *(s32*)(p + 0x184) * 0xC;
    v[0] = *(f32*)(cur + 0x188);
    v[1] = *(f32*)(cur + 0x18C);
    v[2] = *(f32*)(cur + 0x190);
    (*(VCallVec*)(*(u8**)(p + 0x1464) + 0x10))(p + 0x1464, v);
    (*(VCallVec*)(*(u8**)(p + 0x150C) + 0x10))(p + 0x150C, v);
    (*(VCallVec*)(*(u8**)(p + 0x2860) + 0x10))(p + 0x2860, v);
    (*(VCallVec*)(*(u8**)(p + 0x2908) + 0x10))(p + 0x2908, v);

    RingAdvanceAndFeed(p);

    PtrListAddUnique(fn_801B3308(), p + 0x1D0);
    PtrListAddUnique(fn_801B3308(), p + 0x2D0);
    PtrListAddUnique(fn_801B3308(), p + 0x384);
    PtrListAddUnique(fn_801B3308(), p + 0x444);
    PtrListAddUnique(fn_801B3308(), p + 0x8C8);
    PtrListAddUnique(fn_801B3308(), p + 0xD4C);
    PtrListAddUnique(fn_801B3308(), p + 0x11D0);
    PtrListAddUnique(fn_801B3308(), p + 0x12F4);
    PtrListAddUnique(fn_801B3308(), p + 0x13A8);
    PtrListAddUnique(fn_801B3308(), p + 0x1464);
    PtrListAddUnique(fn_801B3308(), p + 0x150C);
    PtrListAddUnique(fn_801B3308(), p + 0x15CC);
    PtrListAddUnique(fn_801B3308(), p + 0x16CC);
    PtrListAddUnique(fn_801B3308(), p + 0x1780);
    PtrListAddUnique(fn_801B3308(), p + 0x1840);
    PtrListAddUnique(fn_801B3308(), p + 0x1CC4);
    PtrListAddUnique(fn_801B3308(), p + 0x2148);
    PtrListAddUnique(fn_801B3308(), p + 0x25CC);
    PtrListAddUnique(fn_801B3308(), p + 0x26F0);
    PtrListAddUnique(fn_801B3308(), p + 0x27A4);
    PtrListAddUnique(fn_801B3308(), p + 0x2860);
    PtrListAddUnique(fn_801B3308(), p + 0x2908);
    PtrListAddUnique(fn_801B3308(), p + 0x29C8);
}


}  // extern "C"
