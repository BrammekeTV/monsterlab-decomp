// Decompiled functions (draft_miss243): BugCatching_UpdateTargets, ...
#include <math.h>
#include "types.h"

extern "C" {

f32  cosf(f32 x);                                           // 0x8033EC98 (MSL)

void fn_800D28B8(u8* p);                                    // 0x800D28B8
void fn_801F9164(u8* p, f32 v);                             // 0x801F9164
void fn_801F6B78(u8* p, f32* v);                            // 0x801F6B78
u8*  fn_801B3308(void);                                     // 0x801B3308
void PtrListAddUnique(u8* p, u8* q);                             // 0x801B3310

f32  sinf(f32 x);                                           // 0x8033F0A4 (MSL)

u32  StringHash(const char* s);                             // 0x801EB704
int  SysSprintf(char* buf, const char* fmt, ...);
u8*  fn_801B6E74(u8* a3);                                   // 0x801B6E74
extern u8 gWorldState[];                                    // 0x803E6D00
extern const char* lbl_805F8908;                            // 0x805F8908
extern const char* lbl_805F890C;                            // 0x805F890C
extern const char* lbl_805F8910;                            // 0x805F8910
extern const char* lbl_805F8914;                            // 0x805F8914
extern const char* lbl_805F8918;                            // 0x805F8918
extern const char* lbl_805F891C;                            // 0x805F891C
extern const char* lbl_805F8920;                            // 0x805F8920
extern const char* lbl_805F8924;                            // 0x805F8924
extern const char* lbl_805F8928;                            // 0x805F8928
extern const char* lbl_8035ABB4[3];                         // 0x8035ABB4
}

extern "C++" s32 gZoneResourceSize;                         // 0x805FB94C

extern "C" {

typedef u8* (*VCallPtr)(u8*);

// Finds the 0x4C-byte record whose hash (at +0x2C) matches; the record table is at zone+0xA0,
// its count (byte) at zone+0xA4.
static u8* FindZoneRecord(u8* zone, u32 hash) {
    u8* recs = *(u8**)(zone + 0xA0);
    s32 n = *(u8*)(zone + 0xA4);
    s32 i;
    for (i = 0; i < n; i++) {
        if (hash == *(u32*)(recs + i * 0x4C + 0x2C)) return recs + i * 0x4C;
    }
    return NULL;
}

// Clears bit 1 of the flag word (+0x20) of the object's secondary data after clearing bit 1 of the
// word at +8 of the object returned by its virtual slot 0xC (when non-null).
static void ClearObjFlag2(u8* o) {
    if ((*(VCallPtr*)(*(u8**)o + 0xC))(o)) {
        u8* r = (*(VCallPtr*)(*(u8**)o + 0xC))(o);
        *(u32*)(r + 0x8) = *(u32*)(r + 0x8) & ~2u;
    }
    u8* d = *(u8**)(o + 0x4);
    *(u32*)(d + 0x20) = *(u32*)(d + 0x20) & ~2u;
}

// Computes the vector from the record's position (+0xC..) to the object's position (obj[1]+0..).
static void ZoneDelta(f32* out, u8* rec, u8* pos) {
    f32 ox = *(f32*)(rec + 0xC);
    f32 oy = *(f32*)(rec + 0x10);
    f32 oz = *(f32*)(rec + 0x14);
    out[0] = *(f32*)(pos + 0x0) - ox;
    out[1] = *(f32*)(pos + 0x4) - oy;
    out[2] = *(f32*)(pos + 0x8) - oz;
}

// 0x800784EC
// Looks up the zone records and objects named by the two name-pairs (and the 3 x 100 numbered
// "slot" names) and stores the pointers plus the object-to-record offset vectors.
void Welding_FindZoneObjects(u8* p) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    u8* rec;
    s32 i, j, k;
    u32 hA = StringHash(lbl_805F8918);
    u32 hB = StringHash(lbl_805F891C);
    u32 hKey = StringHash(lbl_805F8914);

    rec = FindZoneRecord(zone, hKey);
    if (rec) *(u8**)(p + 0x10CC) = rec;
    for (i = 0; i < *(s32*)(zone + 0x98); i++) {
        u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        u32 h = *(u32*)(obj + 0x2C);
        fn_801B6E74(obj);
        if (hB == h) *(u8**)(p + 0x10C8) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        if (hA == h) *(u8**)(p + 0x10C4) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
    }
    {
        u8* r = *(u8**)(p + 0x10CC);
        u8* o8 = *(u8**)(p + 0x10C8);
        ZoneDelta((f32*)(p + 0x10DC), *(u8**)r, *(u8**)(o8 + 4));
        u8* o4 = *(u8**)(p + 0x10C4);
        if (o4) ZoneDelta((f32*)(p + 0x10D0), *(u8**)r, *(u8**)(o4 + 4));
    }

    hA = StringHash(lbl_805F8924);
    hB = StringHash(lbl_805F8928);
    hKey = StringHash(lbl_805F8920);
    rec = FindZoneRecord(zone, hKey);
    if (rec) *(u8**)(p + 0x10F0) = rec;
    for (i = 0; i < *(s32*)(zone + 0x98); i++) {
        u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
        u32 h = *(u32*)(obj + 0x2C);
        if (hB == h) *(u8**)(p + 0x10EC) = obj;
        if (hA == h) *(u8**)(p + 0x10E8) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
    }
    {
        u8* r = *(u8**)(p + 0x10F0);
        u8* o8 = *(u8**)(p + 0x10EC);
        ZoneDelta((f32*)(p + 0x1100), *(u8**)r, *(u8**)(o8 + 4));
        u8* o4 = *(u8**)(p + 0x10E8);
        if (o4) ZoneDelta((f32*)(p + 0x10F4), *(u8**)r, *(u8**)(o4 + 4));
    }

    // three groups of up to 100 numbered slots
    for (k = 0; k < 3; k++) {
        u8* a = p + k * 0x50;          // pointer arrays (+0x764 / +0x854 / +0x944 / +0xFD4)
        u8* cntp = p + k * 4 + 0x1110; // slot counter
        u8* vecA = p + 0xD04 + k * 0xF0;
        u8* vecB = p + 0xA34 + k * 0xF0;
        *(s32*)cntp = 0;
        for (j = 0; j < 100; j++) {
            char bufA[64];
            char bufB[64];
            char bufC[64];
            s32 q1 = j / 10;
            s32 q2 = j % 10;
            SysSprintf(bufA, lbl_805F8908, q1, q2, lbl_8035ABB4[k]);
            SysSprintf(bufB, lbl_805F8910, q1, q2, lbl_8035ABB4[k]);
            SysSprintf(bufC, lbl_805F890C, q1, q2, lbl_8035ABB4[k]);
            u32 hC = StringHash(bufC);
            u32 hB2 = StringHash(bufB);
            u32 hKey2 = StringHash(bufA);
            s32 c = *(s32*)cntp;
            *(u8**)(a + c * 4 + 0x854) = NULL;
            c = *(s32*)cntp;
            *(u8**)(a + c * 4 + 0x764) = NULL;
            *(u8**)(a + c * 4 + 0x944) = NULL;
            rec = FindZoneRecord(zone, hKey2);
            if (rec) *(u8**)(a + *(s32*)cntp * 4 + 0x944) = rec;
            for (i = 0; i < *(s32*)(zone + 0x98); i++) {
                u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                u32 h = *(u32*)(obj + 0x2C);
                fn_801B6E74(obj);
                if (hB2 == h) {
                    *(u8**)(a + *(s32*)cntp * 4 + 0x854) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                    ClearObjFlag2(*(u8**)(a + *(s32*)cntp * 4 + 0x854));
                }
                if (hC == h) {
                    *(u8**)(a + *(s32*)cntp * 4 + 0x764) = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
                    ClearObjFlag2(*(u8**)(a + *(s32*)cntp * 4 + 0x764));
                }
            }
            c = *(s32*)cntp;
            if (*(u8**)(a + c * 4 + 0x944) && *(u8**)(a + c * 4 + 0x854) && *(u8**)(a + c * 4 + 0x764)) {
                *(s32*)(a + c * 4 + 0xFD4) = j;
                c = *(s32*)cntp;
                ZoneDelta((f32*)(vecA + c * 0xC), **(u8***)(a + c * 4 + 0x944),
                          *(u8**)(*(u8**)(a + c * 4 + 0x854) + 4));
                c = *(s32*)cntp;
                u8* o = *(u8**)(a + c * 4 + 0x764);
                if (o) {
                    ZoneDelta((f32*)(vecB + c * 0xC), **(u8***)(a + c * 4 + 0x944), *(u8**)(o + 4));
                }
                *(s32*)cntp = *(s32*)cntp + 1;
            }
        }
    }
}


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
// qualifies, falls back to fn_800D28B8.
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
    fn_800D28B8(p);
}

typedef void (*VCallVec)(u8*, f32*);

// 0x800D0DC0
// Resets the member records (flags to 1/0), steps the current-direction index
// [+0x184], finds a new orthogonal slot for the +0x180 index, broadcasts the current direction to
// the members at +0x1464/+0x150C/+0x2860/+0x2908 and re-registers all 23 members in the list.
void fn_800D0DC0(u8* p) {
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
