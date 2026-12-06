// Decompiled functions (draft_miss243): BugCatching_UpdateTargets, ...
#include <math.h>
#include "types.h"

extern "C" {
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190
u32  RandomU32(void);                                       // 0x80143460
f32  cosf(f32 x);                                           // 0x8033EC98 (MSL)
f32  sqrtf(f32 x);
void fn_800D28B8(u8* p);                                    // 0x800D28B8
void fn_801F9164(u8* p, f32 v);                             // 0x801F9164
void fn_801F6B78(u8* p, f32* v);                            // 0x801F6B78
u8*  fn_801B3308(void);                                     // 0x801B3308
void PtrListAddUnique(u8* p, u8* q);                             // 0x801B3310

f32  sinf(f32 x);                                           // 0x8033F0A4 (MSL)
f64  fn_8033F20C(f64 x, f64 y);                             // 0x8033F20C (pow)
f32  fn_8033F200(f32 a, f32 b);                             // 0x8033F200
s32  BugCatchHand_Grab(u8* p);                                    // 0x8002BC20
void BugCatchHand_ShowSmashDust(u8* p);                                    // 0x8002BDD4
void BugCatchTarget_MoveElements(u8* e, f32 x, f32 y);                      // 0x8002A028
void BugCatchTarget_SetShadowZ(u8* e, f32 v);                             // 0x8002A158
void BugCatchTarget_UpdateState(u8* e, u8* a, u8* b, u8* c, u8* d, f32 dt);  // 0x8002A31C
void BugCatchTarget_ShowGoo(u8* e);                                    // 0x8002A8D8
void BugCatchTarget_ShowSplat(u8* e);                                    // 0x8002A9E0
void BugCatchTarget_SetCaught(u8* a, u8* b);                             // 0x8002AA64
s32  BugCatchTarget_Overlaps(u8* a, u8* b);                             // 0x8002AA8C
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
extern "C++" void* gEventMgr;                               // 0x805FB6C8
extern "C++" s32 gZoneResourceSize;                         // 0x805FB94C

extern "C" {

typedef void (*VCallS32)(u8*, s32);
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

// 0x80028A84
// Per-frame update of the two-sided element manager: advances the scroll offsets, steps the
// 0x128-stride and 0x12C-stride element lists, tracks the progress meter and fires the
// completion/failure events.
void BugCatching_UpdateTargets(u8* p, f32 dt) {
    f32 sp18 = 0.0f;
    f32 sp1C = 0.0f;
    s32 i;

    if (*(u8*)(p + 0xAC) == 0) {
        u8* r4 = *(u8**)(p + 0xA0);
        if (r4 && *(s32*)(p + 0x120) == 0) BugCatchHand_Grab(r4);
    }
    f32 step = dt * *(f32*)(p + 0xD0);
    *(f32*)(p + 0xB8) = *(f32*)(p + 0xB8) + step;
    *(f32*)(p + 0xBC) = *(f32*)(p + 0xBC) + step;

    if (*(f32*)(p + 0x100) >= 0.0f) {
        f32 c = 0.6f;
        f32 f3 = 1.0f - c * c;
        f32 root = 0.0f;
        if (f3 > 0.0f) root = sqrtf(f3);
        f32 t = 12.566371f * (3.0f - *(f32*)(p + 0x100));
        f32 co = cosf(1.5707964f * (0.63661975f * (root * t)));
        f32 pw = (f32)fn_8033F20C(2.0, (f64)(-c * t));
        f32 amp = pw * co;
        u8* obj = *(u8**)(p + 0x104);
        *(f32*)(p + 0x100) = *(f32*)(p + 0x100) - dt;
        sp18 = 22.0f * amp;
        sp1C = 16.0f * amp;
        if (RandomU32() & 1) sp18 = sp18 * -1.0f;
        if (RandomU32() & 1) sp1C = sp1C * -1.0f;
        *(f32*)(obj + 0x68) = sp18 + *(f32*)(p + 0x108);
        *(f32*)(obj + 0x6C) = sp1C + *(f32*)(p + 0x10C);
        u8* o2 = *(u8**)(p + 0x104);
        (*(VCallS32*)(*(u8**)(o2 + 0x138) + 0x2C))(o2, 0x18);
    }

    // first list (stride 0x128)
    for (i = 0; i < *(s32*)(p + 0xC0); i++) {
        u8* shared = *(u8**)(p + 0xA0);
        u8* e = *(u8**)(p + 0xA4) + i * 0x128;
        BugCatchTarget_UpdateState(e, p + 0xB8, shared + 0x40, shared + 0x30, shared + 0x38, dt);
        e = *(u8**)(p + 0xA4) + i * 0x128;
        s32 type = *(s32*)(e + 0x18);
        if (type == 5) {
            s32 cnt = *(s32*)(p + 0xB4) + 1;
            s32 mx = *(s32*)(p + 0xCC);
            *(s32*)(p + 0xB4) = cnt;
            if (cnt < mx) mx = cnt;
            s32 a = *(s32*)(p + 0xEC);
            s32 b = *(s32*)(p + 0xF0);
            *(s32*)(p + 0xB4) = mx;
            a = a + 1;
            *(s32*)(p + 0xEC) = a;
            e = *(u8**)(p + 0xA4) + i * 0x128;
            BugCatchTarget_SetShadowZ(e, 49.0f - (f32)(a + b) / 10.0f);
            BugCatchTarget_ShowGoo(*(u8**)(p + 0xA4) + i * 0x128);
            BugCatchTarget_ShowSplat(*(u8**)(p + 0xA4) + i * 0x128);
        } else if ((u32)(type - 6) <= 1u) {
            if (*(f32*)(p + 0x100) >= 0.0f) {
                f32 x = *(f32*)(e + 0x2C);
                f32 y = *(f32*)(e + 0x30);
                BugCatchTarget_MoveElements(e, x + sp18, y + sp1C);
            }
        }
    }

    // second list (stride 0x12C)
    for (i = 0; i < *(s32*)(p + 0xC4); i++) {
        u8* shared = *(u8**)(p + 0xA0);
        u8* e = *(u8**)(p + 0xA8) + i * 0x12C;
        BugCatchTarget_UpdateState(e, p + 0xBC, shared + 0x40, shared + 0x30, shared + 0x38, dt);
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if (*(s32*)(e + 0x18) == 5) {
            BugCatchTarget_SetCaught(e, NULL);
            s32 b = *(s32*)(p + 0xF0) + 1;
            s32 a = *(s32*)(p + 0xEC);
            *(s32*)(p + 0xF0) = b;
            e = *(u8**)(p + 0xA8) + i * 0x12C;
            BugCatchTarget_SetShadowZ(e, 49.0f - (f32)(a + b) / 10.0f);
            BugCatchTarget_ShowGoo(*(u8**)(p + 0xA8) + i * 0x12C);
            BugCatchTarget_ShowSplat(*(u8**)(p + 0xA8) + i * 0x12C);
        }
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if (*(s32*)(e + 0x18) == 7) {
            s32 j;
            for (j = 0; j < *(s32*)(p + 0xC0); j++) {
                u8* ej = *(u8**)(p + 0xA4) + j * 0x128;
                u32 tj = (u32)(*(s32*)(ej + 0x18) - 5);
                if (tj <= 1u) {
                    if (BugCatchTarget_Overlaps(ej, e)) {
                        BugCatchTarget_SetCaught(*(u8**)(p + 0xA4) + j * 0x128, e);
                        s32 n = *(s32*)(p + 0xB4) - 1;
                        *(s32*)(p + 0xB4) = n > 0 ? n : 0;
                    }
                }
            }
        }
        e = *(u8**)(p + 0xA8) + i * 0x12C;
        if ((u32)(*(s32*)(e + 0x18) - 6) <= 1u) {
            if (*(f32*)(p + 0x100) >= 0.0f) {
                f32 x = *(f32*)(e + 0x2C);
                f32 y = *(f32*)(e + 0x30);
                BugCatchTarget_MoveElements(e, x + sp18, y + sp1C);
            }
        }
    }

    f32 timer = *(f32*)(p + 0x6C);
    if (timer < 0.0f) {
        EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0x117741C3u, 0, 0, 1, 0);
    } else if (*(s32*)(p + 0xB4) >= *(s32*)(p + 0xCC)) {
        if (*(u8*)(p + 0xAC) == 0) {
            *(f32*)(p + 0xB0) = 0.0f;
            *(u8*)(p + 0xAC) = 1;
            for (i = 0; i < *(s32*)(p + 0xC4); i++) {
                u8* e = *(u8**)(p + 0xA8) + i * 0x12C;
                if (*(s32*)(e + 0x18) == 7) {
                    f32 cur = *(f32*)(p + 0xB0);
                    f32 v = *(f32*)(e + 0x10);
                    if (!(v > cur)) v = cur;
                    *(f32*)(p + 0xB0) = v;
                }
            }
        } else {
            f32 left = *(f32*)(p + 0xB0);
            if (left <= 0.0f) {
                EventSend(gEventMgr, *(void**)(p + 0x90), NULL, 0xC608C842u, 0, 0, 1, 0);
            } else {
                *(f32*)(p + 0xB0) = left - dt;
            }
        }
    }

    s32 prog = *(s32*)(p + 0xB4);
    s32 total = *(s32*)(p + 0xCC);
    if (prog < 0) prog = 0;
    f32 limit = *(f32*)(p + 0x9C);
    *(s32*)(p + 0xB4) = prog;
    f32 frac = (limit * (f32)prog) / (f32)total;
    if (frac >= limit) frac = limit;
    u8* bar = *(u8**)(p + 0x98);
    *(f32*)(bar + 0x74) = frac;
    bar = *(u8**)(p + 0x98);
    (*(VCallS32*)(*(u8**)(bar + 0x138) + 0x2C))(bar, 0x1A);

    *(f32*)(p + 0xB8) = fn_8033F200(*(f32*)(p + 0xB8), 1.0f);
    *(f32*)(p + 0xBC) = fn_8033F200(*(f32*)(p + 0xBC), 1.0f);
    u8* shared = *(u8**)(p + 0xA0);
    if (*(s32*)(shared + 0x4C) == 4 && *(s32*)(p + 0xEC) == *(s32*)(p + 0x114) &&
        *(s32*)(p + 0xF0) == *(s32*)(p + 0x118)) {
        BugCatchHand_ShowSmashDust(shared);
    }
    typedef void (*VF)(u8*);
    (*(VF*)(*(u8**)(p + 0x4) + 0x6C))(p);
}


// 0x800784EC
// Looks up the zone records and objects named by the two name-pairs (and the 3 x 100 numbered
// "slot" names) and stores the pointers plus the object-to-record offset vectors.
void fn_800784EC(u8* p) {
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
