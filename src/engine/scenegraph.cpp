#include "types.h"
#include "revolution.h"
#include <math.h>
#include "game/part.h"
#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include "engine/rend.h"
#include <stdint.h>
#include "engine/math.h"
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8* gSgMem;          // 0x805FB608 (heap object: slot +0 = alloc, slot +4 = free)

typedef void  (*HeapFreeFn)(void*, void*);

u8*   SgLightPool_Alloc(u8* a);                                          // 0x80183FA0

extern u8* lbl_805FB5D8;      // 0x805FB5D8 (single light override, or NULL)

extern u8  gSgDrawQueue[];    // 0x80412B20 (static record)
}

extern "C++" {
extern void* gCurrentCamera;  // 0x805FB5F8 (current camera)

extern f32   lbl_805FF648;  // 0x805FF648 (0.0f)
}

extern "C" {
void  fn_80142EE8(void);               // 0x80142EE8 (auto_03_80142E94_text.cpp)

void* SgDrawQueue_MemAlloc(s32 a3);             // 0x80142EEC (auto_03_80142E94_text.cpp)

void  SgDrawQueue_MemFree(u8* a3);             // 0x80142EF0 (auto_03_80142E94_text.cpp)

void  fn_80142EF4(void);               // 0x80142EF4 (auto_03_80142E94_text.cpp)

extern s32 gCameraSetCounter;      // 0x805FB5FC (camera set counter)

void Rend_SetModelMatrix(u8* m);                                      // 0x80155724

void Rend_SetUniformScale(f32 scale);                                  // 0x801561C0

void Sg_SubmitLight(void* handle, s32 idx);                      // 0x801727EC

void GX_LoadLightDirection(s32 idx, const f32* dir);                    // 0x80175A0C

void Sg_DrawRecordedMesh(void* a, s32 b, s32 c);                      // 0x801873C0

void Rend_NextDisplayList(void);                                       // 0x8014DE68

s32  DisplayList_BytesWritten(void* p);                                    // 0x8015BA30

extern u8   gSgDrawListEnabled;           // 0x805F9339 (draw enabled)

extern u8   gSgPassTypeFuncs[];         // 0x80348F38 (per-type dispatch table)

extern u8   gRendMatrices[];         // 0x80400FF0 (GX state block)

extern u8   gSgDrawStats[];         // 0x804129E8 (draw statistics)

extern s32  sRendCurDL;           // 0x805FB4BC (current display list)

extern s32  sRendRecording;           // 0x805FB4C0 (display list open)

extern s32  sRendDLFlushedEnd;           // 0x805FB4C8 (render budget)

extern u8   gGXShadowFlags;           // 0x805FB50C (GX shadow flags byte)

extern u8   gGXShadowMask;           // 0x805FB50D (GX shadow mask byte)

extern u8*  gSgCurrentObject;           // 0x805FB610 (object being drawn)

extern f32  lbl_805FF778;           // 0x805FF778 (1.0)

extern f32  lbl_805FF77C;           // 0x805FF77C (255.0)
}

extern "C" u8 sRendDLs[];         // 0x80401108 (display-list records, 0x94 bytes each)

typedef void (*DrawFn)(void* a, void* b);

extern "C" {
extern u8  gSgDrawObjectsEnabled;                 // 0x805F9338 (draw enable flag)

void      DefaultLight_Release(void);

void      TextureCache_Release(void);

void      SgPassRecords_Destroy(void);

void      fn_80183F60(void);

void      fn_801736E8(void);

void      fn_801704F4(void);

void      fn_80184264(void);

void      fn_80173878(void);

void      fn_801731C4(void);

void      fn_80174A20(void);

void      fn_8016B894(void);

void   SgAnimData_Destroy(u8* p);                       // 0x8016A2B8

void   SgList_Remove(void* p);                     // 0x801731C8

s32    SgMaterial_Release(u8* p);                       // 0x80174C2C

void   TextureRelease(void* tex);                // 0x80184028

void   SgGeometry_Destroy(u8* p);                       // 0x801732B0

void   fn_801458B0(f32* quat, f32* a, f32* b);                    // 0x801458B0

void   fn_80146180(void* quat, const Vec3* axis, f32 angle);      // 0x80146180 (rotate quat about axis)
}

// Clamps the RGBA floats at obj + 0x48..0x54 to [0, 1] (the original clamps low, then high).
static void ClampColor(u8* obj) {
    for (s32 i = 0; i < 4; i++) {
        f32 v = *(f32*)(obj + 0x48 + i * 4);
        if (!(v > 0.0f)) v = 0.0f;
        *(f32*)(obj + 0x48 + i * 4) = v;
    }
    for (s32 i = 0; i < 4; i++) {
        f32 v = *(f32*)(obj + 0x48 + i * 4);
        if (!(v < 1.0f)) v = 1.0f;
        *(f32*)(obj + 0x48 + i * 4) = v;
    }
}

// Normalizes in[0..2] into out[0..2]; a zero-length vector gives zeros (original: frsqrte plus two
// Newton steps).
static void Normalize3(const f32* in, f32* out) {
    f32 l2 = (in[0] * in[0] + in[1] * in[1]) + in[2] * in[2];
    if (l2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 inv = 1.0f / sqrtf(l2);
        out[0] = in[0] * inv;
        out[1] = in[1] * inv;
        out[2] = in[2] * inv;
    }
}

// Writes the shadow mask to the GX pipe when the flag byte says so.
static inline void SyncMask(u8 mask) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x100e;
    GXWGFifo._u32 = ((u32)mask << 2) | 0x742;
}

// Sets (bit) in the shadow mask byte and forwards it.
static inline void MaskSet(u8 bit) {
    u8 flags = gGXShadowFlags;
    u8 m = (u8)(gGXShadowMask | bit);
    gGXShadowMask = m;
    if (flags & 1) SyncMask(m);
}

// Clears (bit) in the shadow mask byte and forwards it.
static inline void MaskClear(u8 bit) {
    u8 flags = gGXShadowFlags;
    u8 m = (u8)(gGXShadowMask & ~bit);
    gGXShadowMask = m;
    if (flags & 1) SyncMask(m);
}

// Sort order of the first routine: signed key at +8, ties by the float at +0.
static inline bool KeyLess(u8* a, u8* b) {
    s32 ka = *(s32*)(a + 8);
    s32 kb = *(s32*)(b + 8);
    if (ka == kb) return *(f32*)a < *(f32*)b;
    return ka < kb;
}

// Sort order of the second routine: float at +0, ties by record address.
static inline bool FloatLess(u8* a, u8* b) {
    f32 fa = *(f32*)a;
    f32 fb = *(f32*)b;
    if (fa == fb) return a < b;
    return fa < fb;
}

// Quicksort (median of three, explicit range stack) down to ranges of at most 5 elements,
// then a selection step for the minimum and an insertion sort. Shared body of both sorts.
template <class L>
static void SortPtrs(u8** arr, u32 count, L less) {
    u8* stk[32];
    u8** sp = stk + 2;
    u8** lo = arr;
    u8** hi = arr + count - 1;
    stk[0] = NULL;
    stk[1] = NULL;
    if (count > 4) {
        while (stk < sp) {
            u8** i;
            u8** j;
            u8** pm = lo + (hi - lo) / 2;
            u8* x = *lo;
            u8* y = *pm;
            u8* P;
            u8* E;
            u8* G;
            s32 n1;
            s32 n2;
            if (less(y, x)) {
                *pm = x;
                *lo = y;
            }
            x = *pm;
            y = *hi;
            if (less(y, x)) {
                *pm = y;
                *hi = x;
                x = *lo;
                y = *pm;
                if (less(y, x)) {
                    *pm = x;
                    *lo = y;
                }
            }
            i = lo + 1;
            j = hi - 1;
            for (;;) {
                for (;;) {
                    P = *pm;
                    E = *i;
                    if (!less(E, P)) break;
                    i++;
                }
                for (;;) {
                    G = *j;
                    if (!less(P, G)) break;
                    j--;
                }
                if (i < j) {
                    *i = G;
                    *j = E;
                    if (pm == i) {
                        pm = j;
                    } else if (pm == j) {
                        pm = i;
                    }
                    i++;
                    j--;
                    if (i <= j) continue;
                    break;
                }
                if (i == j) {
                    i++;
                    j--;
                }
                break;
            }
            n1 = (s32)(j - lo);
            if (n1 <= 4) {
                if ((s32)(hi - i) <= 4) {
                    lo = (u8**)sp[-1];
                    hi = (u8**)sp[-2];
                    sp -= 2;
                } else {
                    lo = i;
                }
            } else {
                n2 = (s32)(hi - i);
                if (n2 <= 4) {
                    hi = j;
                } else if (n1 > n2) {
                    sp[1] = (u8*)lo;
                    lo = i;
                    sp[0] = (u8*)j;
                    sp += 2;
                } else {
                    sp[1] = (u8*)i;
                    sp[0] = (u8*)hi;
                    hi = j;
                    sp += 2;
                }
            }
        }
    }
    {
        u8** last = arr + count - 1;
        u8** lim = arr + 4;
        u8** m = arr;
        u8** p;
        u8** q;
        if (lim > last) lim = last;
        for (p = arr + 1; p <= lim; p++) {
            if (less(*p, *m)) m = p;
        }
        if (m != arr) {
            u8* t = *m;
            *m = *arr;
            *arr = t;
        }
        for (q = arr + 2; q <= last; q++) {
            u8* X = *q;
            u8** r = q - 1;
            u8** ins;
            while (less(X, *r)) r--;
            ins = r + 1;
            if (ins != q) {
                u8** s = q + 1;
                for (;;) {
                    u8** d;
                    u8** w;
                    s--;
                    if (!(s >= q)) break;
                    X = *s;
                    d = s;
                    w = s;
                    for (;;) {
                        d--;
                        if (!(d >= ins)) break;
                        *w = *d;
                        w = d;
                    }
                    *w = X;
                }
            }
        }
    }
}

// Light slot update shared by both light selectors: a slot (0x20 bytes) keeps the three lowest
// attenuation values (+0x10/+0x14/+0x18) and the matching light pointers through +0x1C.
static void InsertLight(u8* slot, f32 v, u8* light) {
    if (v < *(f32*)(slot + 0x18)) {
        f32 second = *(f32*)(slot + 0x14);
        if (v < second) {
            if (v < *(f32*)(slot + 0x10)) {
                *(f32*)(slot + 0x18) = second;
                u8* list = *(u8**)(slot + 0x1C);
                *(u8**)(list + 0x8) = *(u8**)(list + 0x4);
                *(f32*)(slot + 0x14) = *(f32*)(slot + 0x10);
                list = *(u8**)(slot + 0x1C);
                *(u8**)(list + 0x4) = *(u8**)(list + 0x0);
                *(f32*)(slot + 0x10) = v;
                *(u8**)(*(u8**)(slot + 0x1C) + 0x0) = light;
            } else {
                *(f32*)(slot + 0x18) = second;
                u8* list = *(u8**)(slot + 0x1C);
                *(u8**)(list + 0x8) = *(u8**)(list + 0x4);
                *(f32*)(slot + 0x14) = v;
                *(u8**)(*(u8**)(slot + 0x1C) + 0x4) = light;
            }
        } else {
            *(f32*)(slot + 0x18) = v;
            *(u8**)(*(u8**)(slot + 0x1C) + 0x8) = light;
        }
    }
}

extern "C" {
// 0x80169604
// Shuts down the game subsystems in order.
void SgShutdown(void) {
    DefaultLight_Release();
    fn_80183F60();
    fn_801736E8();
    SgPassRecords_Destroy();
    TextureCache_Release();
    fn_801704F4();
    fn_80184264();
    fn_80173878();
    fn_801731C4();
    fn_80174A20();
    fn_8016B894();
}

// 0x8016992C
// Releases every resource still linked to this object through its four intrusive lists
// (+0x28, +0x10, +0x4, +0x1C). A node is released only when its owner link (+8) points back
// at the object; each list head is re-read after every step.
void SgOwner_ReleaseAll(u8* arg0) {
    u8* node;
    u8* owner;
    u8* base;
    s32 cnt;

    while ((node = *(u8**)(arg0 + 0x28)) != NULL) {
        base = node - 4;
        owner = *(u8**)(node + 8);
        owner = owner != NULL ? owner - 0x28 : NULL;
        if (owner == arg0) {
            SgList_Remove(base + 4);
            cnt = *(s32*)(base + 0x10) - 1;
            *(s32*)(base + 0x10) = cnt;
            if (cnt <= 0 && cnt == 0) SgGeometry_Destroy(base);
        }
    }
    while ((node = *(u8**)(arg0 + 0x10)) != NULL) {
        base = node - 0x10;
        owner = *(u8**)(node + 8);
        owner = owner != NULL ? owner - 0x10 : NULL;
        if (owner == arg0) {
            SgList_Remove(base + 0x10);
            SgMaterial_Release(base);
        }
    }
    while ((node = *(u8**)(arg0 + 0x4)) != NULL) {
        base = node - 0x28;
        owner = *(u8**)(node + 8);
        owner = owner != NULL ? owner - 4 : NULL;
        if (owner == arg0) {
            SgList_Remove(base + 0x28);
            cnt = *(s32*)(base + 0x24) - 1;
            *(s32*)(base + 0x24) = cnt;
            if (cnt <= 0 && cnt == 0) TextureRelease(base);
        }
    }
    while ((node = *(u8**)(arg0 + 0x1C)) != NULL) {
        base = node - 4;
        owner = *(u8**)(node + 8);
        owner = owner != NULL ? owner - 0x1C : NULL;
        if (owner == arg0) {
            SgList_Remove(base + 4);
            cnt = *(s32*)(base + 0x10) - 1;
            *(s32*)(base + 0x10) = cnt;
            if (cnt <= 0 && cnt == 0) SgAnimData_Destroy(base);
        }
    }
}

// 0x801704F8
// Rebuilds the object's per-bone matrices once per camera set: out[i] = (a[i] . b[i]) . (camera
// . object matrix), with the 3x3 part scaled by *scale. Returns the output array (obj + 0x38).
u8* SgModel_RebuildBoneMatrices(u8* obj, f32* scale) {
    u8* out = *(u8**)(obj + 0x38);
    if (gCameraSetCounter == *(s32*)(obj + 0xB4)) return out;
    *(s32*)(obj + 0xB4) = gCameraSetCounter;

    const f32* m = *(const f32**)(obj + 0x4);          // object matrix (3x3 + translation)
    const f32* g = (const f32*)((u8*)gCurrentCamera + 0x90);  // camera matrix

    // T = camera * object matrix.
    f32 T[12];
    T[0] = g[6] * m[2] + (g[0] * m[0] + g[3] * m[1]);
    T[1] = g[7] * m[2] + (g[1] * m[0] + g[4] * m[1]);
    T[2] = g[8] * m[2] + (g[2] * m[0] + g[5] * m[1]);
    T[3] = g[6] * m[5] + (g[0] * m[3] + g[3] * m[4]);
    T[4] = g[7] * m[5] + (g[1] * m[3] + g[4] * m[4]);
    T[5] = g[8] * m[5] + (g[2] * m[3] + g[5] * m[4]);
    T[6] = g[6] * m[8] + (g[0] * m[6] + g[3] * m[7]);
    T[7] = g[7] * m[8] + (g[1] * m[6] + g[4] * m[7]);
    T[8] = g[8] * m[8] + (g[2] * m[6] + g[5] * m[7]);
    T[9] = g[9] + (g[6] * m[11] + (g[0] * m[9] + g[3] * m[10]));
    T[10] = g[10] + (g[7] * m[11] + (g[1] * m[9] + g[4] * m[10]));
    T[11] = g[11] + (g[8] * m[11] + (g[2] * m[9] + g[5] * m[10]));

    u8* skel = *(u8**)(obj + 0xB0);
    const f32* a = *(const f32**)(skel + 0x0);
    const f32* b = *(const f32**)(skel + 0x4);
    f32* o = (f32*)out;
    for (s32 i = 0; i < *(s32*)(*(u8**)(obj + 0xB0) + 0x8); i++) {
        // M = b * a (bone-local chain).
        f32 M[12];
        M[0] = b[6] * a[2] + (b[0] * a[0] + b[3] * a[1]);
        M[1] = b[7] * a[2] + (b[1] * a[0] + b[4] * a[1]);
        M[2] = b[8] * a[2] + (b[2] * a[0] + b[5] * a[1]);
        M[3] = b[6] * a[5] + (b[0] * a[3] + b[3] * a[4]);
        M[4] = b[7] * a[5] + (b[1] * a[3] + b[4] * a[4]);
        M[5] = b[8] * a[5] + (b[2] * a[3] + b[5] * a[4]);
        M[6] = b[6] * a[8] + (b[0] * a[6] + b[3] * a[7]);
        M[7] = b[7] * a[8] + (b[1] * a[6] + b[4] * a[7]);
        M[8] = b[8] * a[8] + (b[2] * a[6] + b[5] * a[7]);
        M[9] = b[9] + (b[6] * a[11] + (b[0] * a[9] + b[3] * a[10]));
        M[10] = b[10] + (b[7] * a[11] + (b[1] * a[9] + b[4] * a[10]));
        M[11] = b[11] + (b[8] * a[11] + (b[2] * a[9] + b[5] * a[10]));

        // out = T * M, rotation part scaled, translation left unscaled.
        f32 sc = *scale;
        o[0] = (T[6] * M[2] + (T[0] * M[0] + T[3] * M[1])) * sc;
        o[1] = (T[6] * M[5] + (T[0] * M[3] + T[3] * M[4])) * sc;
        o[2] = (T[6] * M[8] + (T[0] * M[6] + T[3] * M[7])) * sc;
        o[3] = T[9] + (T[6] * M[11] + (T[0] * M[9] + T[3] * M[10]));
        o[4] = (T[7] * M[2] + (T[1] * M[0] + T[4] * M[1])) * sc;
        o[5] = (T[7] * M[5] + (T[1] * M[3] + T[4] * M[4])) * sc;
        o[6] = (T[7] * M[8] + (T[1] * M[6] + T[4] * M[7])) * sc;
        o[7] = T[10] + (T[7] * M[11] + (T[1] * M[9] + T[4] * M[10]));
        o[8] = (T[8] * M[2] + (T[2] * M[0] + T[5] * M[1])) * sc;
        o[9] = (T[8] * M[5] + (T[2] * M[3] + T[5] * M[4])) * sc;
        o[10] = (T[8] * M[8] + (T[2] * M[6] + T[5] * M[7])) * sc;
        o[11] = T[11] + (T[8] * M[11] + (T[2] * M[9] + T[5] * M[10]));
        a += 12;
        b += 12;
        o += 12;
    }
    return out;
}

// 0x80171ABC
// p+0x4 = local transform (3x3 rows at 0x0..0x20, translation at 0x24), p+0x10 = parent.
// Writes position at +0x14, scaled radius at +0x20 and a second position at +0x24.
void SgNode_UpdateWorldTransform(u8* p) {
    u32 flags = *(u32*)(p + 0xC) | 8;
    u8* par = *(u8**)(p + 0x10);
    *(u32*)(p + 0xC) = flags;
    if (par == NULL) {
        f32 z = lbl_805FF648;
        *(f32*)(p + 0x14) = z;
        *(f32*)(p + 0x18) = z;
        *(f32*)(p + 0x1C) = z;
        *(f32*)(p + 0x20) = z;
        *(f32*)(p + 0x24) = z;
        *(f32*)(p + 0x28) = z;
        *(f32*)(p + 0x2C) = z;
        return;
    }
    u8* xf = *(u8**)(p + 0x4);
    if (xf == NULL) {
        *(f32*)(p + 0x14) = *(f32*)(par + 0x20);
        *(f32*)(p + 0x18) = *(f32*)(par + 0x24);
        *(f32*)(p + 0x1C) = *(f32*)(par + 0x28);
        *(f32*)(p + 0x20) = *(f32*)(par + 0x2C);
        *(f32*)(p + 0x24) = *(f32*)(par + 0x48);
        *(f32*)(p + 0x28) = *(f32*)(par + 0x4C);
        *(f32*)(p + 0x2C) = *(f32*)(par + 0x50);
        return;
    }

    f32 m[9];
    if (flags & 3) {
        f32 r0a = *(f32*)(xf + 0x0), r0b = *(f32*)(xf + 0x4), r0c = *(f32*)(xf + 0x8);
        f32 r1a = *(f32*)(xf + 0xC), r1b = *(f32*)(xf + 0x10), r1c = *(f32*)(xf + 0x14);
        f32 r2a = *(f32*)(xf + 0x18), r2b = *(f32*)(xf + 0x1C), r2c = *(f32*)(xf + 0x20);
        // Camera basis: flag bit 0 selects the set at +0x30, otherwise the set at +0x60.
        u8* cam = (u8*)gCurrentCamera;
        s32 o = (flags & 1) ? 0x30 : 0x60;
        f32 x0 = *(f32*)(cam + o + 0x00), y0 = *(f32*)(cam + o + 0x04), z0 = *(f32*)(cam + o + 0x08);
        f32 x1 = *(f32*)(cam + o + 0x0C), y1 = *(f32*)(cam + o + 0x10), z1 = *(f32*)(cam + o + 0x14);
        f32 x2 = *(f32*)(cam + o + 0x18), y2 = *(f32*)(cam + o + 0x1C), z2 = *(f32*)(cam + o + 0x20);
        m[0] = x2 * r0c + (x0 * r0a + x1 * r0b);
        m[1] = y2 * r0c + (y0 * r0a + y1 * r0b);
        m[2] = z2 * r0c + (z0 * r0a + z1 * r0b);
        m[3] = x2 * r1c + (x0 * r1a + x1 * r1b);
        m[4] = y2 * r1c + (y0 * r1a + y1 * r1b);
        m[5] = z2 * r1c + (z0 * r1a + z1 * r1b);
        m[6] = x2 * r2c + (x0 * r2a + x1 * r2b);
        m[7] = y2 * r2c + (y0 * r2a + y1 * r2b);
        m[8] = z2 * r2c + (z0 * r2a + z1 * r2b);

        f32 t0 = *(f32*)(xf + 0x24), t1 = *(f32*)(xf + 0x28), t2 = *(f32*)(xf + 0x2C);
        f32 a = *(f32*)(par + 0x20), b = *(f32*)(par + 0x24), c = *(f32*)(par + 0x28);
        f32 px = t0 + (m[6] * c + (m[0] * a + m[3] * b));
        f32 py = t1 + (m[7] * c + (m[1] * a + m[4] * b));
        f32 pz = t2 + (m[8] * c + (m[2] * a + m[5] * b));

        f32 n = (m[2] * m[2]) + ((m[0] * m[0]) + (m[1] * m[1]));
        f32 n1 = (m[5] * m[5]) + ((m[3] * m[3]) + (m[4] * m[4]));
        if (!(n > n1)) n = n1;
        f32 n2 = (m[8] * m[8]) + ((m[6] * m[6]) + (m[7] * m[7]));
        if (!(n > n2)) n = n2;
        f32 root = (n <= lbl_805FF648) ? lbl_805FF648 : sqrtf(n);

        *(f32*)(p + 0x14) = px;
        f32 rad = *(f32*)(par + 0x2C) * *(f32*)(p + 0x8) * root;
        *(f32*)(p + 0x18) = py;
        *(f32*)(p + 0x1C) = pz;
        *(f32*)(p + 0x20) = rad;

        f32 a2 = *(f32*)(par + 0x48), b2 = *(f32*)(par + 0x4C), c2 = *(f32*)(par + 0x50);
        *(f32*)(p + 0x24) = t0 + (m[6] * c2 + (m[0] * a2 + m[3] * b2));
        *(f32*)(p + 0x28) = t1 + (m[7] * c2 + (m[1] * a2 + m[4] * b2));
        *(f32*)(p + 0x2C) = t2 + (m[8] * c2 + (m[2] * a2 + m[5] * b2));
        return;
    }

    // No camera flags: transform the parent vectors by the local matrix directly.
    f32 a = *(f32*)(par + 0x20), b = *(f32*)(par + 0x24), c = *(f32*)(par + 0x28);
    f32 px = *(f32*)(xf + 0x24) + (*(f32*)(xf + 0x18) * c + (*(f32*)(xf + 0x0) * a + *(f32*)(xf + 0xC) * b));
    f32 py = *(f32*)(xf + 0x28) + (*(f32*)(xf + 0x1C) * c + (*(f32*)(xf + 0x4) * a + *(f32*)(xf + 0x10) * b));
    f32 pz = *(f32*)(xf + 0x2C) + (*(f32*)(xf + 0x20) * c + (*(f32*)(xf + 0x8) * a + *(f32*)(xf + 0x14) * b));

    f32 r0 = *(f32*)(xf + 0x0), r1 = *(f32*)(xf + 0x4), r2 = *(f32*)(xf + 0x8);
    f32 r3 = *(f32*)(xf + 0xC), r4 = *(f32*)(xf + 0x10), r5 = *(f32*)(xf + 0x14);
    f32 n = (r2 * r2) + ((r0 * r0) + (r1 * r1));
    f32 n1 = (r5 * r5) + ((r3 * r3) + (r4 * r4));
    if (!(n > n1)) n = n1;
    f32 s0 = *(f32*)(xf + 0x18), s1 = *(f32*)(xf + 0x1C), s2 = *(f32*)(xf + 0x20);
    f32 n2 = (s2 * s2) + ((s0 * s0) + (s1 * s1));
    if (!(n > n2)) n = n2;
    f32 root = (n <= lbl_805FF648) ? lbl_805FF648 : sqrtf(n);

    *(f32*)(p + 0x14) = px;
    f32 rad = *(f32*)(par + 0x2C) * *(f32*)(p + 0x8) * root;
    *(f32*)(p + 0x18) = py;
    *(f32*)(p + 0x1C) = pz;
    *(f32*)(p + 0x20) = rad;

    f32 a2 = *(f32*)(par + 0x48), b2 = *(f32*)(par + 0x4C), c2 = *(f32*)(par + 0x50);
    *(f32*)(p + 0x24) = *(f32*)(xf + 0x24) + (*(f32*)(xf + 0x18) * c2 + (*(f32*)(xf + 0x0) * a2 + *(f32*)(xf + 0xC) * b2));
    *(f32*)(p + 0x28) = *(f32*)(xf + 0x28) + (*(f32*)(xf + 0x1C) * c2 + (*(f32*)(xf + 0x4) * a2 + *(f32*)(xf + 0x10) * b2));
    *(f32*)(p + 0x2C) = *(f32*)(xf + 0x2C) + (*(f32*)(xf + 0x20) * c2 + (*(f32*)(xf + 0x8) * a2 + *(f32*)(xf + 0x14) * b2));
}

// 0x80174AC4
// Initialises a 0x68-byte transform record: identity-like float block, zeroed floats, then
// the Y axis of a freshly built orientation quaternion at +0x68.
void SgTransform_Init(u8* p) {
    Vec3  fwd, up, ax, out;
    Quat  q;

    *(f32*)(p + 0x00) = 0.0f; *(f32*)(p + 0x04) = 0.0f; *(f32*)(p + 0x08) = 0.0f; *(f32*)(p + 0x0c) = 0.0f;
    *(f32*)(p + 0x10) = 1.0f; *(f32*)(p + 0x14) = 1.0f; *(f32*)(p + 0x18) = 1.0f; *(f32*)(p + 0x1c) = 1.0f;
    for (s32 off = 0x20; off <= 0x60; off += 4) *(f32*)(p + off) = 0.0f;
    *(s32*)(p + 0x64) = 0;

    fwd.x = 0.0f; fwd.y = 1.0f; fwd.z = 0.0f;       // stack 0x2C
    up.x  = 0.0f; up.y  = 0.0f; up.z  = 1.0f;       // stack 0x38
    fn_801458B0((f32*)&q, (f32*)&up, (f32*)&fwd);

    ax.x = 1.0f; ax.y = 0.0f; ax.z = 0.0f;
    fn_80146180(&q, &ax, 0.0f);
    ax.x = 0.0f; ax.y = 1.0f; ax.z = 0.0f;
    fn_80146180(&q, &ax, 0.0f);

    out = QuatGetAxisY(&q);
    *(f32*)(p + 0x68) = out.x;
    *(f32*)(p + 0x6c) = out.y;
    *(f32*)(p + 0x70) = out.z;
}

// 0x801767AC
// Tail call: heap free slot (+4) of gSgMem, called as (p, heap).
void SgMem_Free(void* p) {
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x80178FB0
// Tail-calls the heap object's free slot (+4) with (p, heap).
void SgMem_Free2(void* p) {
    (*(HeapFreeFn*)(gSgMem + 4))(p, gSgMem);
}

// 0x8017D844
// Same free thunk as SgMem_Free2.
void SgMem_Free3(void* p) {
    (*(HeapFreeFn*)(gSgMem + 4))(p, gSgMem);
}

// 0x80182ABC
// Resets the record at obj: the active flag at +0x30 is set, the memory pools are allocated
// (+0x0, +0x2C, +0x28 and four slots at +0x8), and the matching counters are cleared.
void SgDrawQueue_Init(u8* obj) {
    *(s32*)(obj + 0x30) = 1;
    fn_80142EE8();
    *(void**)(obj + 0x0) = SgDrawQueue_MemAlloc(0x90000);
    *(s32*)(obj + 0x4) = 0;
    *(void**)(obj + 0x2C) = SgDrawQueue_MemAlloc(0x1C00);
    *(s32*)(obj + 0x38) = 0;
    *(void**)(obj + 0x28) = SgDrawQueue_MemAlloc(0xC000);
    *(s32*)(obj + 0x34) = 0;
    for (s32 i = 0; i < 4; i++) {
        *(void**)(obj + 0x8 + i * 4) = SgDrawQueue_MemAlloc(0x8000);
        *(s32*)(obj + 0x18 + i * 4) = 0;
    }
}

// 0x80182B64
// Sorts an array of record pointers by the s32 key at +8, ties broken by the f32 at +0.
void SgDrawQueue_SortByKey(u8** arr, u32 count) {
    SortPtrs(arr, count, KeyLess);
}

// 0x80182FAC
// Sorts an array of record pointers by the f32 at +0, ties broken by address.
void SgDrawQueue_SortByDepth(u8** arr, u32 count) {
    SortPtrs(arr, count, FloatLess);
}

// 0x801833B8
// Executes a list of draw entries: for each one binds the matrix (+0x10 / +0x18), the three
// texture slots of the record at +0x1C, the light vector at +0x20 (uploaded with its colour),
// then runs the type's pre-draw and post-draw hooks around Sg_DrawRecordedMesh.
void SgDrawQueue_DrawList(u8* ctx, u8** list, s32 count) {
    s32 i;
    if (gSgDrawListEnabled == 0) return;
    *(u8**)(ctx + 0x3C) = NULL;
    *(u8**)(ctx + 0x40) = NULL;
    *(u8**)(ctx + 0x44) = NULL;
    MaskClear(1);
    MaskClear(2);
    MaskClear(4);
    MaskClear(8);
    *(void**)(ctx + 0x48) = NULL;
    *(void**)(ctx + 0x4C) = NULL;
    *(void**)(ctx + 0x50) = NULL;
    for (i = 0; i < count; i++) {
        u8* e = list[i];
        u8* rec;
        u8* vec;
        u8* inst;
        u8* tbl;
        u8* mdl;
        u8 savedByte;
        u8* m;
        if (*(u8**)(e + 4) == NULL) {
            (*(void (**)(void*))(e + 8))(*(void**)(e + 0xC));
            continue;
        }
        m = *(u8**)(e + 0x10);
        if (m != NULL) {
            if (*(u8**)(ctx + 0x3C) != m) {
                *(u8**)(ctx + 0x3C) = m;
                Rend_SetModelMatrix(m);
            }
        } else {
            *(u8**)(ctx + 0x3C) = NULL;
            Rend_SetUniformScale(*(f32*)(e + 0x18));
        }
        rec = *(u8**)(e + 0x1C);
        if (*(u8**)(ctx + 0x40) != rec) {
            void* h;
            *(u8**)(ctx + 0x40) = rec;
            h = *(void**)(rec + 0);
            if (h != *(void**)(ctx + 0x48)) {
                if (h != NULL) {
                    Sg_SubmitLight(h, 0);
                    if (*(void**)(ctx + 0x48) == NULL) MaskSet(1);
                } else if (*(void**)(ctx + 0x48) != NULL) {
                    MaskClear(1);
                }
                *(void**)(ctx + 0x48) = h;
            }
            h = *(void**)(rec + 4);
            if (h != *(void**)(ctx + 0x4C)) {
                if (h != NULL) {
                    Sg_SubmitLight(h, 1);
                    if (*(void**)(ctx + 0x4C) == NULL) MaskSet(2);
                } else if (*(void**)(ctx + 0x4C) != NULL) {
                    MaskClear(2);
                }
                *(void**)(ctx + 0x4C) = h;
            }
            h = *(void**)(rec + 8);
            if (h != *(void**)(ctx + 0x50)) {
                if (h != NULL) {
                    Sg_SubmitLight(h, 2);
                    if (*(void**)(ctx + 0x50) == NULL) MaskSet(4);
                } else if (*(void**)(ctx + 0x50) != NULL) {
                    MaskClear(4);
                }
                *(void**)(ctx + 0x50) = h;
            }
        }
        vec = *(u8**)(e + 0x20);
        if (*(u8**)(ctx + 0x44) != vec) {
            *(u8**)(ctx + 0x44) = vec;
            if (vec != NULL) {
                s32 c0;
                s32 c1;
                s32 c2;
                s32 c3;
                GX_LoadLightDirection(3, (const f32*)vec);
                c0 = (s32)(lbl_805FF77C * *(f32*)(vec + 0xC));
                c1 = (s32)(lbl_805FF77C * *(f32*)(vec + 0x10));
                c2 = (s32)(lbl_805FF77C * *(f32*)(vec + 0x14));
                c3 = (s32)(lbl_805FF77C * *(f32*)(vec + 0x18));
                if (c0 < 0) c0 = 0; else if (c0 > 0xFF) c0 = 0xFF;
                if (c1 < 0) c1 = 0; else if (c1 > 0xFF) c1 = 0xFF;
                if (c2 < 0) c2 = 0; else if (c2 > 0xFF) c2 = 0xFF;
                if (c3 < 0) c3 = 0; else if (c3 > 0xFF) c3 = 0xFF;
                GXWGFifo._u8 = 0x10;
                GXWGFifo._u16 = 0;
                GXWGFifo._u16 = 0x633;
                GXWGFifo._u32 = (u32)(c3 | (c2 << 8) | (c0 << 24) | (c1 << 16));
                MaskSet(8);
                *(s32*)(gSgDrawStats + 0x3C) += 1;
            } else {
                MaskClear(8);
            }
        }
        mdl = *(u8**)(e + 0xC);
        *(f32*)(gRendMatrices + 0) = *(f32*)(mdl + 0x24);
        *(f32*)(gRendMatrices + 4) = *(f32*)(mdl + 0x28);
        *(f32*)(gRendMatrices + 8) = *(f32*)(mdl + 0x2C);
        mdl = *(u8**)(e + 0xC);
        inst = *(u8**)(e + 8);
        savedByte = *(u8*)(inst + 0xD);
        if (*(f32*)(mdl + 0x58) != lbl_805FF778 || (*(s32*)(*(u8**)(e + 4) + 0xC) & 1)) {
            *(u8*)(inst + 0xD) = 3;
        }
        inst = *(u8**)(e + 8);
        gSgCurrentObject = inst;
        *(s32*)(gSgDrawStats + 0x34) += 1;
        tbl = gSgPassTypeFuncs + *(u8*)(inst + 0xC) * 4;
        (*(DrawFn*)(tbl + 0x48))(*(void**)(inst + 8), *(u8**)(e + 0xC) + 0x3C);
        gSgCurrentObject = inst;
        Sg_DrawRecordedMesh(*(void**)(e + 4), *(s32*)(e + 0x14), *(s32*)(*(u8**)(e + 0xC) + 0xC) & 0x80);
        inst = *(u8**)(e + 8);
        gSgCurrentObject = NULL;
        tbl = gSgPassTypeFuncs + *(u8*)(inst + 0xC) * 4;
        (*(DrawFn*)(tbl + 0x54))(*(void**)(inst + 8), *(u8**)(e + 0xC) + 0x3C);
        *(u8*)(*(u8**)(e + 8) + 0xD) = savedByte;
    }
    if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
    }
}

// 0x80183BD0
// Submits `count` scene objects (pointer array): runs the callback or sets up the model/scale
// and draws via Sg_DrawRecordedMesh, then flushes the display list if the budget is exceeded.
void SgDrawQueue_DrawObjects(u8* arg0, u8** objs, s32 count) {
    if (gSgDrawObjectsEnabled != 0) {
        *(u8**)(arg0 + 0x3C) = NULL;
        s32 i = 0;
        for (; i < count; i++) {
            u8* o = objs[i];
            if (*(void**)(o + 0x4) == NULL) {
                (*(void (**)(void*))(o + 0x8))(*(void**)(o + 0xC));
            } else {
                u8* m = *(u8**)(o + 0x10);
                if (m != NULL) {
                    if (*(u8**)(arg0 + 0x3C) != m) {
                        *(u8**)(arg0 + 0x3C) = m;
                        Rend_SetModelMatrix(m);
                    }
                } else {
                    *(u8**)(arg0 + 0x3C) = NULL;
                    Rend_SetUniformScale(*(f32*)(o + 0x18));
                }
                u8* t = *(u8**)(o + 0xC);
                *(f32*)(gRendMatrices + 0x0) = *(f32*)(t + 0x24);
                *(f32*)(gRendMatrices + 0x4) = *(f32*)(t + 0x28);
                *(f32*)(gRendMatrices + 0x8) = *(f32*)(t + 0x2C);
                Sg_DrawRecordedMesh(*(void**)(o + 0x4), *(s32*)(o + 0x14), *(s32*)(*(u8**)(o + 0xC) + 0xC) & 0x80);
            }
        }
        if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x10C0 > sRendDLFlushedEnd) {
            Rend_NextDisplayList();
        }
    }
}

// 0x80183E88
// Frees the four slots at +0x8 and the pools at +0x28, +0x2C and +0x0, clears them and
// the active flag at +0x30.
void SgDrawQueue_Free(u8* obj) {
    for (s32 i = 0; i < 4; i++) {
        SgDrawQueue_MemFree(*(u8**)(obj + 0x8 + i * 4));
        *(void**)(obj + 0x8 + i * 4) = NULL;
    }
    SgDrawQueue_MemFree(*(u8**)(obj + 0x28));
    *(void**)(obj + 0x28) = NULL;
    SgDrawQueue_MemFree(*(u8**)(obj + 0x2C));
    *(void**)(obj + 0x2C) = NULL;
    SgDrawQueue_MemFree(*(u8**)(obj + 0x0));
    *(void**)(obj + 0x0) = NULL;
    fn_80142EF4();
    *(s32*)(obj + 0x30) = 0;
}

// 0x80184268
// Tail-calls the free function at +4 of the heap object (gSgMem) with the record and the object.
void SgMem_Free4(void* p) {
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x80184604
// Accumulates the lights of the scene list (type 3 = ambient add, 4 = ambient multiply, 0 =
// directional) into arg0: direction record at +0x58, clamped colour at +0x48.
void SgLights_Accumulate(u8* arg0) {
    f32 dirSum[3] = {0.0f, 0.0f, 0.0f};
    f32 colSum[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    f32 add[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 mul[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    s32 count = 0;
    u8* single = lbl_805FB5D8;
    u8* link = *(u8**)(arg0 + 0x10);

    for (;;) {
        u8* node;
        if (single == NULL) {
            if (link == NULL) break;
            node = link - 4;
        } else {
            node = single;
        }
        s16 type = *(s16*)(node + 0x10);
        switch (type) {
        case 3:
            add[0] += *(f32*)(node + 0x44);
            add[1] += *(f32*)(node + 0x48);
            add[2] += *(f32*)(node + 0x4C);
            add[3] += *(f32*)(node + 0x50);
            break;
        case 4:
            mul[0] *= *(f32*)(node + 0x44);
            mul[1] *= *(f32*)(node + 0x48);
            mul[2] *= *(f32*)(node + 0x4C);
            mul[3] *= *(f32*)(node + 0x50);
            break;
        case 0:
            count++;
            dirSum[0] += *(f32*)(node + 0x38);
            dirSum[1] += *(f32*)(node + 0x3C);
            dirSum[2] += *(f32*)(node + 0x40);
            colSum[0] += *(f32*)(node + 0x44);
            colSum[1] += *(f32*)(node + 0x48);
            colSum[2] += *(f32*)(node + 0x4C);
            colSum[3] += *(f32*)(node + 0x50);
            break;
        }
        if (single != NULL) break;
        link = *(u8**)link;
    }

    if (count > 0) {
        *(u8**)(arg0 + 0x58) = SgLightPool_Alloc(gSgDrawQueue);
        f32 dir[3];
        Normalize3(dirSum, dir);
        u8* rec = *(u8**)(arg0 + 0x58);
        *(f32*)(rec + 0x0) = dir[0];
        *(f32*)(rec + 0x4) = dir[1];
        *(f32*)(rec + 0x8) = dir[2];
        f32 inv = 1.0f / (f32)count;
        rec = *(u8**)(arg0 + 0x58);
        *(f32*)(rec + 0xC) = colSum[0] * inv;
        *(f32*)(rec + 0x10) = colSum[1] * inv;
        *(f32*)(rec + 0x14) = colSum[2] * inv;
        *(f32*)(rec + 0x18) = colSum[3] * inv;
    } else {
        *(u8**)(arg0 + 0x58) = NULL;
    }

    *(f32*)(arg0 + 0x48) = add[0] * mul[0];
    *(f32*)(arg0 + 0x4C) = add[1] * mul[1];
    *(f32*)(arg0 + 0x50) = add[2] * mul[2];
    *(f32*)(arg0 + 0x54) = add[3] * mul[3];
    ClampColor(arg0);
}

// 0x80184AB0
// Sets the light colour (RGBA from arg1, clamped to [0, 1]) and the direction record pointer.
void SgLight_SetColor(u8* arg0, u8* arg1, u8* arg2, f32 farg0) {
    *(f32*)(arg0 + 0x48) = *(f32*)(arg1 + 0x0);
    *(f32*)(arg0 + 0x4C) = *(f32*)(arg1 + 0x4);
    *(f32*)(arg0 + 0x50) = *(f32*)(arg1 + 0x8);
    *(f32*)(arg0 + 0x54) = *(f32*)(arg1 + 0xC);
    ClampColor(arg0);
    *(u8**)(arg0 + 0x58) = arg2;
}

// 0x80185200
// Point-light selection: for `n` slots starting at `first`, computes the attenuation of light
// `light` (position +0x20, coefficients +0x2C: const/linear/quadratic) at the slot position
// and inserts it into the slot's three-best list. Flags (s16 at +0x12): bit0/bit1 mask the
// slot kind, bit3 forces zero attenuation.
void SgLights_SelectPoint(u8* arg0, u8* light, s32 first, s32 n) {
    f32 cx = *(f32*)(light + 0x20);
    f32 cy = *(f32*)(light + 0x24);
    f32 cz = *(f32*)(light + 0x28);
    f32 ka = *(f32*)(light + 0x2C);
    f32 kb = *(f32*)(light + 0x30);
    f32 kc = *(f32*)(light + 0x34);
    s16 flags = *(s16*)(light + 0x12);
    if (ka == 0.0f && kb == 0.0f && kc == 0.0f) {
        return;
    }
    u8* slot = *(u8**)(arg0 + 0x60) + (first << 5);
    s32 i = 0;
    for (; i < n; i++, slot += 0x20) {
        s32 mask = (*(s32*)(slot + 0xC) != 0) ? (flags & 1) : (flags & 2);
        if (mask != 0) {
            continue;
        }
        f32 dx = *(f32*)(slot + 0x0) - cx;
        f32 dy = *(f32*)(slot + 0x4) - cy;
        f32 dz = *(f32*)(slot + 0x8) - cz;
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 d;
        if (len2 <= 0.0f) {
            d = 0.0f;
        } else {
            d = sqrtf(len2);   // original: frsqrte with two Newton steps
        }
        f32 v = 0.0f;
        if ((flags & 8) == 0) {
            v = ka + d * kb + kc * (d * d);
        }
        InsertLight(slot, v, light);
    }
}

// 0x8018542C
// Spot-light selection: like SgLights_SelectPoint but with a cone test. The cone axis is the negated
// direction at +0x38, the half-angle is (pi/2 * +0x14); a slot is tested through its bounding
// sphere (x, y, z, radius at arg0[+0x64] + 0x10 * index) against the cone, and lit slots use the
// attenuation at the slot position.
void SgLights_SelectSpot(u8* arg0, u8* light, s32 first, s32 n) {
    f32 cx = *(f32*)(light + 0x20);
    f32 cy = *(f32*)(light + 0x24);
    f32 cz = *(f32*)(light + 0x28);
    f32 ka = *(f32*)(light + 0x2C);
    f32 kb = *(f32*)(light + 0x30);
    f32 kc = *(f32*)(light + 0x34);
    s16 flags = *(s16*)(light + 0x12);
    if (ka == 0.0f && kb == 0.0f && kc == 0.0f) {
        return;
    }
    f32 ang = 1.5707964f * *(f32*)(light + 0x14);
    f32 cosA = cosf(ang);
    f32 sinA = sinf(ang);
    f32 cos2 = cosA * cosA;
    f32 invSin = 1.0f / sinA;
    f32 sin2 = sinA * sinA;
    f32 d0 = -*(f32*)(light + 0x38);
    f32 d1 = -*(f32*)(light + 0x3C);
    f32 d2 = -*(f32*)(light + 0x40);
    u8* slot = *(u8**)(arg0 + 0x60) + (first << 5);
    u8* sph = *(u8**)(arg0 + 0x64) + (first << 4);
    s32 i = 0;
    for (; i < n; i++, slot += 0x20, sph += 0x10) {
        s32 mask = (*(s32*)(slot + 0xC) != 0) ? (flags & 1) : (flags & 2);
        if (mask != 0) {
            continue;
        }
        f32 r = *(f32*)(sph + 0xC);
        f32 t = r * invSin;
        f32 ox = *(f32*)(sph + 0x0) - cx;
        f32 oy = *(f32*)(sph + 0x4) - cy;
        f32 oz = *(f32*)(sph + 0x8) - cz;
        f32 vx = ox + d0 * t;
        f32 vy = oy + d1 * t;
        f32 vz = oz + d2 * t;
        f32 dot = vz * d2 + (vx * d0 + vy * d1);
        f32 len2 = vz * vz + (vx * vx + vy * vy);
        bool lit;
        if (dot > 0.0f && dot * dot >= len2 * cos2) {
            f32 dot2 = oz * d2 + (ox * d0 + oy * d1);
            f32 olen2 = oz * oz + (ox * ox + oy * oy);
            if (dot2 < 0.0f && dot2 * dot2 >= olen2 * sin2) {
                lit = olen2 <= r * r;
            } else {
                lit = true;
            }
        } else {
            lit = false;
        }
        if (!lit) {
            continue;
        }
        f32 dx = *(f32*)(slot + 0x0) - cx;
        f32 dy = *(f32*)(slot + 0x4) - cy;
        f32 dz = *(f32*)(slot + 0x8) - cz;
        f32 slen2 = dz * dz + (dx * dx + dy * dy);
        f32 d;
        if (slen2 <= 0.0f) {
            d = 0.0f;
        } else {
            d = sqrtf(slen2);   // original: frsqrte with two Newton steps
        }
        f32 v = ka + d * kb + kc * (d * d);
        InsertLight(slot, v, light);
    }
}

// 0x80185988
// Walks the record list at +0x10 in chunks of at most 0x80 units up to the total at +0x68,
// dispatching each chunk to SgLights_SelectPoint (kind 1) or SgLights_SelectSpot (kind 2). A non-null
// lbl_805FB5D8 is handled as the first record and ends the walk for that chunk.
void SgLights_SelectForRecords(u8* arg0) {
    s32 pos = 0;
    while (pos < *(s32*)(arg0 + 0x68)) {
        s32 n = *(s32*)(arg0 + 0x68) - pos;
        if (n > 0x80) {
            n = 0x80;
        }
        u8* node = *(u8**)(arg0 + 0x10);
        for (;;) {
            u8* cur = lbl_805FB5D8;
            if (cur == NULL) {
                if (node == NULL) {
                    break;
                }
                cur = node - 4;
            }
            s16 kind = *(s16*)(cur + 0x10);
            if (kind == 1) {
                SgLights_SelectPoint(arg0, cur, pos, n);
            } else if (kind == 2) {
                SgLights_SelectSpot(arg0, cur, pos, n);
            }
            if (lbl_805FB5D8 != NULL) {
                break;
            }
            node = *(u8**)node;
        }
        pos += n;
    }
}
}

extern "C" {
s32   fn_80173400(void* a, s32 b);                                          // 0x80173400

void  fn_8017514C(s32 a);                                                   // 0x8017514C

void Sg_ResetPipelineState(void);                                                   // 0x80175C48

extern u8   lbl_804785B8[];         // 0x804785B8 (0x30-byte matrices)

extern f32  lbl_8047B5B8[];         // 0x8047B5B8 (4-float records)

extern u8   lbl_805F95D0;           // 0x805F95D0
}

typedef void (*DispatchFn)(void* obj, f32* buf, u8* table);

extern "C" {
f64    fn_8033F20C(f64 x, f64 y);                                // 0x8033F20C (pow)

extern f32 gViewMatrix[12];       // 0x804010D8 (3x4 view matrix)

u8*    RenderObjectWorld_FromLightList(u8* a);                                                // 0x801842C8

void   RenderObjectWorld_RemoveLight(u8* a, u8* b);                                         // 0x80184590

extern f32  lbl_80376BD8[];          // 0x80376BD8 (vec3)
}

typedef void* (*HeapAllocFn)(u32 size, u32 align, s32 tag, const char* name, u32 extra);

static inline s32 Clamp255(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

extern "C" {
// 0x801727EC
// Submits one light/sprite record to the GX XF registers (light index idx): position transformed
// by the view matrix, direction (type != 1: attenuation from the record), colour and the extra
// vector, then bumps the light counter in the draw statistics.
void Sg_SubmitLight(void* handle, s32 idx) {
    u8* p = (u8*)handle;
    s32 base = idx << 4;
    const f32* m = gViewMatrix;

    if (*(s16*)(p + 0x10) == 1) {
        f32 x = *(f32*)(p + 0x20);
        f32 y = *(f32*)(p + 0x24);
        f32 z = *(f32*)(p + 0x28);
        f32 px = m[9]  + ((m[6] * z) + ((m[0] * x) + (m[3] * y)));
        f32 py = m[10] + ((m[7] * z) + ((m[1] * x) + (m[4] * y)));
        f32 pz = m[11] + ((m[8] * z) + ((m[2] * x) + (m[5] * y)));
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x60A);
        GXWGFifo._f32 = px;
        GXWGFifo._f32 = py;
        GXWGFifo._f32 = pz;
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x60D);
        GXWGFifo._f32 = 0.0f;
        GXWGFifo._f32 = 0.0f;
        GXWGFifo._f32 = 1.0f;
        f32 c0 = *(f32*)(p + 0x44);
        f32 c1 = *(f32*)(p + 0x48);
        f32 c2 = *(f32*)(p + 0x4C);
        f32 c3 = *(f32*)(p + 0x50);
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x604);
        GXWGFifo._f32 = 1.0f;
        GXWGFifo._f32 = 0.0f;
        GXWGFifo._f32 = 0.0f;
        s32 r0 = Clamp255((s32)(255.0f * c0));
        s32 r1 = Clamp255((s32)(255.0f * c1));
        s32 r2 = Clamp255((s32)(255.0f * c2));
        s32 r3 = Clamp255((s32)(255.0f * c3));
        f32 e0 = *(f32*)(p + 0x54);
        f32 e1 = *(f32*)(p + 0x58);
        f32 e2 = *(f32*)(p + 0x5C);
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 0;
        GXWGFifo._u16 = (u16)(base + 0x603);
        GXWGFifo._u32 = (u32)(r3 | (r2 << 8) | ((r0 << 24) | (r1 << 16)));
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x607);
        GXWGFifo._f32 = e0;
        GXWGFifo._f32 = e1;
        GXWGFifo._f32 = e2;
    } else {
        f32 x = *(f32*)(p + 0x20);
        f32 y = *(f32*)(p + 0x24);
        f32 z = *(f32*)(p + 0x28);
        f32 d0 = *(f32*)(p + 0x38);
        f32 d1 = *(f32*)(p + 0x3C);
        f32 d2 = *(f32*)(p + 0x40);
        f32 px = m[9]  + ((m[6] * z) + ((m[0] * x) + (m[3] * y)));
        f32 py = m[10] + ((m[7] * z) + ((m[1] * x) + (m[4] * y)));
        f32 pz = m[11] + ((m[8] * z) + ((m[2] * x) + (m[5] * y)));
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x60A);
        GXWGFifo._f32 = px;
        GXWGFifo._f32 = py;
        GXWGFifo._f32 = pz;
        f32 spread = *(f32*)(p + 0x1C);
        f32 nx = -d0;
        f32 ny = -d1;
        f32 nz = -d2;
        // direction rotated by the view matrix (no translation)
        f32 dx = (m[6] * nz) + ((m[0] * nx) + (m[3] * ny));
        f32 dy = (m[7] * nz) + ((m[1] * nx) + (m[4] * ny));
        f32 dz = (m[8] * nz) + ((m[2] * nx) + (m[5] * ny));
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x60D);
        GXWGFifo._f32 = dx;
        GXWGFifo._f32 = dy;
        GXWGFifo._f32 = dz;
        f32 a0, a1, a2;
        if (spread < 2.0f) {
            a1 = 4.0f;
            a2 = 0.0f;
            a0 = -4.0f * ((5.0f * *(f32*)(p + 0x18)) / 6.0f);
        } else {
            f32 s = 1.0f;
            if (!(spread < 1.0f)) {
                s = 10.0f;
                if (!(spread > 10.0f)) s = spread;
            }
            a1 = 0.0f;
            a2 = 4.0f;
            a0 = -4.0f * (f32)fn_8033F20C(0.0625, (f64)(1.0f / s));
        }
        f32 c0 = *(f32*)(p + 0x44);
        f32 c1 = *(f32*)(p + 0x48);
        f32 c2 = *(f32*)(p + 0x4C);
        f32 c3 = *(f32*)(p + 0x50);
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x604);
        GXWGFifo._f32 = a0;
        GXWGFifo._f32 = a1;
        GXWGFifo._f32 = a2;
        s32 r0 = Clamp255((s32)(255.0f * c0));
        s32 r1 = Clamp255((s32)(255.0f * c1));
        s32 r2 = Clamp255((s32)(255.0f * c2));
        s32 r3 = Clamp255((s32)(255.0f * c3));
        f32 e0 = *(f32*)(p + 0x54);
        f32 e1 = *(f32*)(p + 0x58);
        f32 e2 = *(f32*)(p + 0x5C);
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 0;
        GXWGFifo._u16 = (u16)(base + 0x603);
        GXWGFifo._u32 = (u32)(r3 | (r2 << 8) | ((r0 << 24) | (r1 << 16)));
        GXWGFifo._u8  = 0x10;
        GXWGFifo._u16 = 2;
        GXWGFifo._u16 = (u16)(base + 0x607);
        GXWGFifo._f32 = e0;
        GXWGFifo._f32 = e1;
        GXWGFifo._f32 = e2;
    }
    *(s32*)(gSgDrawStats + 0x3C) += 1;
}

// 0x80172E84
// Light/plane helper: dot = n . (obj +0x44 vec3) with n = lbl_80376BD8. When |dot| <= 0.0001 the
// vec3 at +0x2C is zeroed, otherwise it is set to (obj +0x54 vec3) / dot.
void SgLight_Refresh(u8* arg0) {
    f32 x = *(f32*)(arg0 + 0x44);
    f32 y = *(f32*)(arg0 + 0x48);
    f32 z = *(f32*)(arg0 + 0x4C);
    f32 px = x * lbl_80376BD8[0];
    f32 py = y * lbl_80376BD8[1];
    f32 pz = z * lbl_80376BD8[2];
    f32 dot = pz + (px + py);
    if (dot <= 0.0001f && dot >= -0.0001f) {
        *(f32*)(arg0 + 0x2C) = 0.0f;
        *(f32*)(arg0 + 0x30) = 0.0f;
        *(f32*)(arg0 + 0x34) = 0.0f;
        return;
    }
    f32 inv = 1.0f / dot;
    f32 a = *(f32*)(arg0 + 0x54) * inv;
    f32 b = *(f32*)(arg0 + 0x58) * inv;
    f32 c = *(f32*)(arg0 + 0x5C) * inv;
    *(f32*)(arg0 + 0x2C) = a;
    *(f32*)(arg0 + 0x30) = b;
    *(f32*)(arg0 + 0x34) = c;
}

// 0x80172F70
// Allocates a named 0x64+len object, type 0x4C, with identity-ish transform fields (0/1
// floats), and a normalised direction at +0x2C..+0x34 (zeroed when the dot product is ~0).
// The stack stores to a local matrix/vector in the original are dead and omitted.
void* SgLight_Create(s32 a, const void* name) {
    u8* obj = (u8*)(*(HeapAllocFn*)gSgMem)(strlen((const char*)name) + 0x64, 0x10, 0xD, 0, 0);
    *(s32*)(obj + 0x0) = 0x4C;
    strcpy((char*)(obj + 0x60), (const char*)name);
    *(s16*)(obj + 0x10) = (s16)a;
    *(s16*)(obj + 0x12) = 0;
    *(f32*)(obj + 0x54) = 1.0f;
    *(f32*)(obj + 0x58) = 0.0f;
    *(f32*)(obj + 0x5C) = 0.0f;
    *(f32*)(obj + 0x44) = 0.0f;
    *(f32*)(obj + 0x48) = 0.0f;
    *(f32*)(obj + 0x4C) = 0.0f;
    *(f32*)(obj + 0x50) = 0.0f;
    *(f32*)(obj + 0x20) = 0.0f;
    *(f32*)(obj + 0x24) = 0.0f;
    *(f32*)(obj + 0x28) = 0.0f;
    *(f32*)(obj + 0x38) = 0.0f;
    *(f32*)(obj + 0x3C) = 0.0f;
    *(f32*)(obj + 0x40) = 1.0f;
    *(f32*)(obj + 0x14) = 1.0f;
    *(f32*)(obj + 0x18) = 0.0f;
    *(f32*)(obj + 0x1C) = 0.0f;
    *(s32*)(obj + 0x4) = 0;
    *(s32*)(obj + 0x8) = 0;
    *(s32*)(obj + 0xC) = 0;
    f32 zero = 0.0f;
    f32 dot = zero * lbl_80376BD8[2] + (zero * lbl_80376BD8[0] + zero * lbl_80376BD8[1]);
    if (dot <= 0.0001f && dot >= -0.0001f) {
        *(f32*)(obj + 0x2C) = 0.0f;
        *(f32*)(obj + 0x30) = 0.0f;
        *(f32*)(obj + 0x34) = 0.0f;
    } else {
        f32 inv = 1.0f / dot;
        f32 x = *(f32*)(obj + 0x54) * inv;
        f32 y = *(f32*)(obj + 0x58) * inv;
        f32 z = *(f32*)(obj + 0x5C) * inv;
        *(f32*)(obj + 0x2C) = x;
        *(f32*)(obj + 0x30) = y;
        *(f32*)(obj + 0x34) = z;
    }
    return obj;
}

// 0x80173164
// Releases an object: runs RenderObjectWorld_RemoveLight on the owner found by RenderObjectWorld_FromLightList(+0xC) (if any), clears
// the first word and calls the callback at +4 of the global object gSgMem with (p, global).
void SgLight_Destroy(void* p) {
    u8* arg0 = (u8*)p;
    u8* owner = RenderObjectWorld_FromLightList(*(u8**)(arg0 + 0xC));
    if (owner != NULL) {
        RenderObjectWorld_RemoveLight(owner, arg0);
    }
    *(s32*)arg0 = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(arg0, gSgMem);
}

// 0x801731C8
// Unlinks node from its intrusive list (prev at +0, next at +4, owner list head at +8) and clears it.
void SgList_Remove(void* p) {
    u8* a = (u8*)p;
    u8** prev = (u8**)(a + 0x0);   // the fields are read again after each store, as the original does
    u8** next = (u8**)(a + 0x4);
    u8** list = (u8**)(a + 0x8);
    u8* pc = *list;
    if (pc == NULL) return;
    if (*next != NULL) {
        *(u8**)*next = *prev;
    } else {
        *(u8**)pc = *prev;
    }
    if (*prev != NULL) {
        u8* n = *next;
        *(u8**)(*prev + 0x4) = n;
    } else {
        u8* n = *next;
        *(u8**)(*list + 0x4) = n;
    }
    u8* owner = *list;
    *(s32*)(owner + 0x8) = *(s32*)(owner + 0x8) - 1;
    *prev = NULL;
    *next = NULL;
    *list = NULL;
}

// 0x8017323C
// Appends node to the list at arg0 (head at +0, tail at +4, count at +8) unless node already has an owner (+8).
void SgList_Append(u8* list, u8* node) {
    if (*(void**)(node + 0x8) != NULL) {
        return;
    }
    *(u8**)(node + 0x8) = list;
    u8* tail = *(u8**)(list + 0x4);
    *(s32*)(list + 0x8) = *(s32*)(list + 0x8) + 1;
    if (tail != NULL) {
        *(u8**)tail = node;
        *(u8**)(node + 0x4) = *(u8**)(list + 0x4);   // read again, as the original does
        *(u8**)(list + 0x4) = node;
        return;
    }
    *(u8**)list = node;
    *(u8**)(list + 0x4) = node;
}

// 0x801CAA10
// Draws the debug records of the objects in arg0 in three passes: for each pass with something to
// draw, every object whose pass byte (+0xD) matches runs its dispatch hooks around a draw of each
// of the arg1 positions.
void Sg_DrawDebugRecords(u8* arg0, s32 arg1, u8* arg2) {
    f32 sp[29];
    if (lbl_805F95D0 == 0) return;
    for (s32 i = 0; i < 29; i++) ((s32*)sp)[i] = ((s32*)arg2)[i];
    s32 count = *(s32*)(arg0 + 0x6C);
    for (s32 pass = 1; pass <= 3; pass++) {
        if (fn_80173400(arg0, pass) == 0) continue;
        s32 pass2 = pass;
        if (pass == 1) pass2 = 3;
        fn_8017514C(pass2);
        u8* node = arg0;
        for (s32 j = 0; j < count; j++, node += 8) {
            u8* obj = *(u8**)(node + 0x70);
            if (pass != *(u8*)(obj + 0xD)) continue;
            f32* rec = lbl_8047B5B8;
            u8* mtx = lbl_804785B8;
            for (s32 k = 0; k < arg1; k++, rec += 4, mtx += 0x30) {
                f32 a = rec[0], b = rec[1], c = rec[2], d = rec[3];
                s32 counter = *(s32*)(gSgDrawStats + 0x34);
                sp[0] = a; sp[1] = b; sp[2] = c; sp[3] = d;
                sp[4] = a; sp[5] = b; sp[6] = c; sp[7] = d;
                gSgCurrentObject = obj;
                *(s32*)(gSgDrawStats + 0x34) = counter + 1;
                u8* e = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
                (*(DispatchFn*)(e + 0x48))(*(void**)(obj + 0x8), sp, e);
                gSgCurrentObject = obj;
                void* drawObj = *(void**)(node + 0x74);
                Rend_SetModelMatrix(mtx);
                Sg_DrawRecordedMesh(drawObj, 0, 1);
                gSgCurrentObject = NULL;
                e = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
                (*(DispatchFn*)(e + 0x54))(*(void**)(obj + 0x8), sp, e);
            }
        }
        Sg_ResetPipelineState();
    }
}
}

#include "engine/engine.h"
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo

extern "C" {
void SgNode_UpdateWorldTransform(u8* p);                                          // 0x80171ABC

void* SgDrawArrayPool_Alloc(u8* p);                                         // 0x80183F64

extern u8  lbl_805F9210;       // 0x805F9210

extern u8  lbl_805F9340;       // 0x805F9340

extern u8  lbl_805F9341;       // 0x805F9341

u8*   SgModel_Alloc(s32 flag);                                      // 0x801724D4

void SgTransform_Init(u8* p);                                  // 0x80174AC4
}

typedef u8* (*AllocFn)(s32 size, s32 a, s32 b, s32 c, s32 d, u8* e);

extern "C" {
u8*    AnimPose_Alloc(s32 a, s32 b);                              // 0x8016B50C

u8* SgSkeleton_Clone(u8* src);  // 0x80174524
}

extern "C" {
// 0x801725C8
// Copy constructor: allocates via SgModel_Alloc, clones the child at +0xB0 (and its 0x30-byte-per-entry buffer
// through the heap object), shares the refcounted object at +0x10, and resets the animation fields.
u8* SgModel_Clone(u8* src) {
    s32 f4 = *(s32*)(src + 0x4);
    u8* o = SgModel_Alloc(f4 != 0);
    u8* child = *(u8**)(src + 0xB0);
    if (child != NULL) {
        u8* c = SgSkeleton_Clone(child);
        *(u8**)(o + 0xB0) = c;
        *(s32*)(c + 0x10) = *(s32*)(o + 0x4);
        u8* c2 = *(u8**)(o + 0xB0);
        *(u8**)(o + 0x38) = (*(AllocFn*)gSgMem)(*(s32*)(c2 + 0x8) * 0x30, 0x10, 9, 0, 0, c2);
    } else {
        *(s32*)(o + 0xB0) = 0;
        *(s32*)(o + 0x38) = 0;
    }
    *(s32*)(o + 0xB4) = -1;
    u8* shared = *(u8**)(src + 0x10);
    *(u8**)(o + 0x10) = shared;
    if (shared != NULL) *(s32*)(shared + 0x10) = *(s32*)(shared + 0x10) + 1;
    *(s32*)(o + 0x30) = 0;
    *(s32*)(o + 0x34) = 0;
    *(s32*)(o + 0xB8) = 0;
    *(s32*)(o + 0xBC) = 0;
    *(s32*)(o + 0xC0) = 0;
    *(u32*)(o + 0xC) = *(u32*)(src + 0xC) & 0xFFFFFFF3u;
    *(f32*)(o + 0x8) = 1.0f;
    SgTransform_Init(o + 0x3C);
    for (s32 off = 0x14; off <= 0x2C; off += 4) *(f32*)(o + off) = 0.0f;
    return o;
}

// 0x80174524
// Copy constructor of a 0x24-byte skeleton record: allocates the matrix block, copies the
// first matrix array from src, resets the second to identity, copies the (word pair) table.
u8* SgSkeleton_Clone(u8* src) {
    typedef void* (*AllocFn)(s32, s32, s32, s32, s32);
    typedef void* (*AllocFn6)(s32, s32, s32, s32, s32, void*);
    u8* n = (u8*)(*(AllocFn*)gSgMem)(0x24, 0x10, 0x10, 0, 0);
    *(s32*)(n + 0x20) = 0x52;
    s32 count = *(s32*)(src + 0x8);
    *(s32*)(n + 0x8) = count;
    u8* buf = (u8*)(*(AllocFn6*)gSgMem)(count * 0x68, 0x10, 0x11, 0, 0, gSgMem);
    *(u8**)(n + 0x18) = buf;
    *(u8**)(n + 0x0) = buf;
    *(u8**)(n + 0x4) = buf + *(s32*)(n + 0x8) * 0x30;
    *(u8**)(n + 0xC) = *(u8**)(n + 0x4) + *(s32*)(n + 0x8) * 0x30;
    for (s32 i = 0, off = 0; i < *(s32*)(n + 0x8); i++, off += 0x30) {
        u8* s = *(u8**)(src + 0x0) + off;
        u8* d = *(u8**)(n + 0x0) + off;
        for (s32 k = 0; k < 0x30; k += 4) *(f32*)(d + k) = *(f32*)(s + k);
    }
    *(u8**)(n + 0x14) = AnimPose_Alloc((s32)NULL, *(s32*)(n + 0x8));
    for (s32 i = 0, off = 0; i < *(s32*)(n + 0x8); i++, off += 0x30) {
        u8* d = *(u8**)(n + 0x4) + off;
        // 3x4 identity matrix (the original also fills two dead stack matrices)
        *(f32*)(d + 0x00) = 1.0f;
        *(f32*)(d + 0x04) = 0.0f;
        *(f32*)(d + 0x08) = 0.0f;
        *(f32*)(d + 0x0C) = 0.0f;
        *(f32*)(d + 0x10) = 1.0f;
        *(f32*)(d + 0x14) = 0.0f;
        *(f32*)(d + 0x18) = 0.0f;
        *(f32*)(d + 0x1C) = 0.0f;
        *(f32*)(d + 0x20) = 1.0f;
        *(f32*)(d + 0x24) = 0.0f;
        *(f32*)(d + 0x28) = 0.0f;
        *(f32*)(d + 0x2C) = 0.0f;
    }
    for (s32 i = 0, off = 0; i < *(s32*)(n + 0x8); i++, off += 8) {
        u8* s = *(u8**)(src + 0xC) + off;
        u8* d = *(u8**)(n + 0xC) + off;
        *(s32*)(d + 0x0) = *(s32*)(s + 0x0);
        *(s32*)(d + 0x4) = *(s32*)(s + 0x4);
    }
    *(s32*)(n + 0x10) = 0;
    *(s32*)(n + 0x1C) = 0;
    return n;
}

// 0x80184C18
// Builds the three per-frame draw arrays from the object list at +4 (count at +0xC): each entry is
// tested as a sphere against the camera's two groups of three planes (0 = outside, 1 = inside,
// 2/3 = straddling one/both groups) and the visible ones are appended to the arrays at +0x5C,
// +0x60 and +0x64; +0x68 gets the number of records written.
void SgScene_BuildDrawArrays(u8* arg0, s32 arg1) {
    u8* cam;
    f32 size;
    u8* rec;      // 0x20-byte records at +0x5C
    u8* rec2;     // 0x20-byte records at +0x60
    u8* rec3;     // 0x10-byte records at +0x64

    u8* mem = (u8*)(*(EngineMemCallbacks**)&gSgMem)->allocTemp((u32)(*(s32*)(arg0 + 0xC) * 0x50));
    *(u8**)(arg0 + 0x5C) = mem;
    rec = mem;
    s32 bytes = *(s32*)(arg0 + 0xC) << 5;
    u8* node = *(u8**)(arg0 + 0x4);
    rec2 = mem + bytes;
    rec3 = rec2 + bytes;
    *(u8**)(arg0 + 0x60) = rec2;
    *(u8**)(arg0 + 0x64) = rec3;
    cam = (u8*)gCurrentCamera;
    if (arg1 != 0) {
        size = 48.0f;
    } else {
        size = 16.0f;
    }
    while (node != NULL) {
        u8* e = node - 0xB8;
        u32 flags = *(u32*)(node - 0xAC);
        u32 keep = flags & ~0x80u;
        if ((flags & 0xC) != 0xC || (flags & 3) != 0) {
            SgNode_UpdateWorldTransform(e);
        }
        f32 x = *(f32*)(e + 0x14);
        f32 y = *(f32*)(e + 0x18);
        f32 z = *(f32*)(e + 0x1C);
        f32 radius = *(f32*)(e + 0x20);
        if (lbl_805F9210 == 0) {
            radius = 10000.0f * radius;
        }
        // Group 1: planes at camera +0xE0, +0xF0, +0x100 (a, b, c, d each).
        f32 d1 = ((x * *(f32*)(cam + 0xE0) + y * *(f32*)(cam + 0xE4)) + z * *(f32*)(cam + 0xE8)) -
                 *(f32*)(cam + 0xEC);
        f32 d2 = ((x * *(f32*)(cam + 0xF0) + y * *(f32*)(cam + 0xF4)) + z * *(f32*)(cam + 0xF8)) -
                 *(f32*)(cam + 0xFC);
        f32 d3 = ((x * *(f32*)(cam + 0x100) + y * *(f32*)(cam + 0x104)) + z * *(f32*)(cam + 0x108)) -
                 *(f32*)(cam + 0x10C);
        f32 m = d1 > d2 ? d1 : d2;
        m = m > d3 ? m : d3;
        s32 vis;
        if (m > radius) {
            vis = 0;
        } else {
            vis = 0;
            if (m > -radius) vis = 1;
            // Group 2: planes at camera +0xC0, +0xD0, +0x110.
            f32 e1 = ((x * *(f32*)(cam + 0xC0) + y * *(f32*)(cam + 0xC4)) + z * *(f32*)(cam + 0xC8)) -
                     *(f32*)(cam + 0xCC);
            f32 e2 = ((x * *(f32*)(cam + 0xD0) + y * *(f32*)(cam + 0xD4)) + z * *(f32*)(cam + 0xD8)) -
                     *(f32*)(cam + 0xDC);
            f32 e3 = ((x * *(f32*)(cam + 0x110) + y * *(f32*)(cam + 0x114)) + z * *(f32*)(cam + 0x118)) -
                     *(f32*)(cam + 0x11C);
            f32 m2 = e1 > e2 ? e1 : e2;
            m2 = m2 > e3 ? m2 : e3;
            if (m2 > radius) {
                vis = 0;
            } else {
                if (m2 > -radius) vis += 1;
                vis += 1;
            }
        }
        if (vis != 0) {
            if (vis > 1) {
                keep |= 0x80;
                *(u32*)(e + 0xC) = keep;
            }
            if ((lbl_805F9341 != 0 && vis > 1) || (lbl_805F9340 != 0 && vis == 1)) {
                *(f32*)(e + 0x3C) = *(f32*)(arg0 + 0x48);
                *(f32*)(e + 0x40) = *(f32*)(arg0 + 0x4C);
                *(f32*)(e + 0x44) = *(f32*)(arg0 + 0x50);
                *(f32*)(e + 0x48) = *(f32*)(arg0 + 0x54);
                typedef s32 (*EntryCb)(u8*, s32);
                EntryCb cb = *(EntryCb*)(e + 0x30);
                s32 ok = 1;
                if (cb != NULL) {
                    ok = cb(e, *(s32*)(e + 0x34));
                }
                if (ok != 0) {
                    u32* slot = (u32*)SgDrawArrayPool_Alloc(gSgDrawQueue);
                    if (slot != NULL) {
                        slot[0] = 0;
                        slot[1] = 0;
                        slot[2] = 0;
                        *(u8**)(rec + 0x10) = e;
                        f32 ex = *(f32*)(e + 0x14);
                        f32 ey = *(f32*)(e + 0x18);
                        f32 ez = *(f32*)(e + 0x1C);
                        f32 er = *(f32*)(e + 0x20);
                        *(f32*)(rec + 0x0) = ex;
                        *(f32*)(rec + 0x4) = ey;
                        *(f32*)(rec + 0x8) = ez;
                        *(f32*)(rec + 0xC) = er;
                        f32 px = *(f32*)(cam + 0xD0);
                        f32 py = *(f32*)(cam + 0xD4);
                        f32 pz = *(f32*)(cam + 0xD8);
                        *(f32*)(rec + 0x14) =
                            (*(f32*)(cam + 0xDC) - ((ez * pz) + ((ex * px) + (ey * py)))) + er;
                        *(u32**)(rec + 0x18) = slot;
                        *(f32*)(rec2 + 0x0) = *(f32*)(e + 0x24);
                        *(f32*)(rec2 + 0x4) = *(f32*)(e + 0x28);
                        *(f32*)(rec2 + 0x8) = *(f32*)(e + 0x2C);
                        *(u32*)(rec2 + 0xC) = keep & 4;
                        *(f32*)(rec2 + 0x10) = size;
                        *(f32*)(rec2 + 0x14) = size;
                        *(f32*)(rec2 + 0x18) = size;
                        *(u32**)(rec2 + 0x1C) = slot;
                        rec2 += 0x20;
                        *(f32*)(rec3 + 0x0) = *(f32*)(rec + 0x0);
                        *(f32*)(rec3 + 0x4) = *(f32*)(rec + 0x4);
                        *(f32*)(rec3 + 0x8) = *(f32*)(rec + 0x8);
                        f32 w = *(f32*)(rec + 0xC);
                        rec += 0x20;
                        *(f32*)(rec3 + 0xC) = w;
                        rec3 += 0x10;
                    }
                }
            }
        } else {
            *(u32*)(e + 0xC) = keep;
        }
        node = *(u8**)node;
    }
    *(s32*)(arg0 + 0x68) = (s32)((rec - *(u8**)(arg0 + 0x5C)) / 32);
}
}

#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)
#include "game/fp_convert.h"

extern "C" {
void SgDrawQueue_Init(u8* p);

void SgDrawQueue_Flush(u8* p);

void SgDrawQueue_Free(u8* p);

void SgScene_BuildDrawArrays(u8* p, s32 b);

void SgLights_SelectForRecords(u8* p);

void Sg_QueueModel(s32 a, s32 b, s32 c, f32 scale);

void fn_8015428C(s32 a);                                          // 0x8015428C

void ShadowDepthWrite_Enable(void);                                           // 0x80154318

extern s32 lbl_805F9330;       // 0x805F9330

extern u8  gAlphaTestFunc;       // 0x805F9211

extern u8  gGXCopyFilter;       // 0x805F9212

extern u8  gAlphaTestRef;       // 0x805FB50E

extern u32 gGXShadowWord;       // 0x805FB514

void   SgLight_Destroy(void* p);                                                    // 0x80173164

void   ScreenText_Shutdown(void);                                                       // 0x80188E14

extern void* gDefaultLight;
}

extern "C" void* fn_80330D80(s32);

extern "C" void fn_80330E20(void*);

extern "C" void fn_8017A614(void);  // 0x8017A614

extern "C" void fn_80182AB8(void);  // 0x80182AB8

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// One XF-style write: opcode byte, two halfwords, one word.
static void GxXfWrite(u8 op, u16 a, u16 b, u32 value) {
    GXWGFifo._u8  = op;
    GXWGFifo._u16 = a;
    GXWGFifo._u16 = b;
    GXWGFifo._u32 = value;
}

// 0x80142EE8
extern "C" void fn_80142EE8(void) {}

// 0x80142EEC
extern "C" void* SgDrawQueue_MemAlloc(s32 a3) {
    return fn_80330D80(a3);
}

// 0x80142EF0
extern "C" void SgDrawQueue_MemFree(u8* a3) {
    fn_80330E20(a3);
}

// 0x80142EF4
extern "C" void fn_80142EF4(void) {}

extern "C" {
// 0x801697E0
// If arg1 is owned by arg0 (owner = arg1+0x18 - 0x10), release its sub-object at +0x10 and clear it via SgMaterial_Release.
void SgOwner_ReleaseMaterial(u8* arg0, u8* arg1) {
    u8* owner = NULL;
    if (*(u8**)(arg1 + 0x18) != NULL) {
        owner = *(u8**)(arg1 + 0x18) - 0x10;
    }
    if (owner == arg0) {
        SgList_Remove(arg1 + 0x10);
        SgMaterial_Release(arg1);
    }
}

// 0x80169854
// If the owner of arg1 (its +0xC pointer minus 0x1C) is arg0, releases arg1's header block and
// drops its refcount at +0x10, calling SgAnimData_Destroy when it reaches zero.
void SgOwner_ReleaseAnimData(void* arg0, void* arg1) {
    u8* p = (u8*)arg1;
    u8* data = *(u8**)(p + 0xC);
    u8* owner = data ? data - 0x1C : NULL;
    if (owner == arg0) {
        SgList_Remove(p + 0x4);
        s32 rc = *(s32*)(p + 0x10) - 1;
        *(s32*)(p + 0x10) = rc;
        if (rc == 0) {
            SgAnimData_Destroy(p);
        }
    }
}

// 0x801698C0
// If arg1 is owned by arg0 (owner = arg1+0xC - 0x28), drop one reference on arg1 and free it at zero.
void SgOwner_ReleaseGeometry(u8* arg0, u8* arg1) {
    u8* owner = NULL;
    s32 cnt;
    if (*(u8**)(arg1 + 0xC) != NULL) {
        owner = *(u8**)(arg1 + 0xC) - 0x28;
    }
    if (owner == arg0) {
        SgList_Remove(arg1 + 0x4);
        cnt = *(s32*)(arg1 + 0x10) - 1;
        *(s32*)(arg1 + 0x10) = cnt;
        if (cnt == 0) {
            SgGeometry_Destroy(arg1);
        }
    }
}

// 0x80169AA8
// Releases every entry of the four resource lists (+0x28, +0x10, +0x4, +0x1C) that is owned by
// arg0: unlinks it and drops its refcount, freeing it when the count reaches zero.
void SgOwner_ReleaseUnreferenced(u8* arg0) {
    u8* node = *(u8**)(arg0 + 0x28);
    while (node != NULL) {
        u8* item = node - 0x4;
        node = *(u8**)node;
        if (*(s32*)(item + 0x10) == 1) {
            u8* o = *(u8**)(item + 0xC);
            u8* owner = (o != NULL) ? o - 0x28 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x4);
                s32 rc = *(s32*)(item + 0x10) - 1;
                *(s32*)(item + 0x10) = rc;
                if (rc == 0) {
                    SgGeometry_Destroy(item);
                }
            }
        }
    }
    node = *(u8**)(arg0 + 0x10);
    while (node != NULL) {
        u8* item = node - 0x10;
        node = *(u8**)node;
        if (*(s32*)(item + 0x4) == 1) {
            u8* o = *(u8**)(item + 0x18);
            u8* owner = (o != NULL) ? o - 0x10 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x10);
                SgMaterial_Release(item);
            }
        }
    }
    node = *(u8**)(arg0 + 0x4);
    while (node != NULL) {
        u8* item = node - 0x28;
        node = *(u8**)node;
        if (*(s32*)(item + 0x24) == 1) {
            u8* o = *(u8**)(item + 0x30);
            u8* owner = (o != NULL) ? o - 0x4 : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x28);
                s32 rc = *(s32*)(item + 0x24) - 1;
                *(s32*)(item + 0x24) = rc;
                if (rc == 0) {
                    TextureRelease(item);
                }
            }
        }
    }
    node = *(u8**)(arg0 + 0x1C);
    while (node != NULL) {
        u8* item = node - 0x4;
        node = *(u8**)node;
        if (*(s32*)(item + 0x10) == 1) {
            u8* o = *(u8**)(item + 0xC);
            u8* owner = (o != NULL) ? o - 0x1C : NULL;
            if (owner == arg0) {
                SgList_Remove(item + 0x4);
                s32 rc = *(s32*)(item + 0x10) - 1;
                *(s32*)(item + 0x10) = rc;
                if (rc == 0) {
                    SgAnimData_Destroy(item);
                }
            }
        }
    }
}
}

// 0x8016B894
extern "C" void fn_8016B894(void) {}

extern "C" {
// 0x8016E2CC
// Releases the object at gDefaultLight, clears the pointer and runs ScreenText_Shutdown.
void DefaultLight_Release(void) {
    SgLight_Destroy(gDefaultLight);
    gDefaultLight = NULL;
    ScreenText_Shutdown();
}
}

// 0x801704F4
extern "C" void fn_801704F4(void) {}

// 0x801731C4
extern "C" void fn_801731C4(void) {}

// 0x801736E8
extern "C" void fn_801736E8(void) {}

// 0x80173878
extern "C" void fn_80173878(void) {}

// 0x80174A20
extern "C" void fn_80174A20(void) {}

// 0x80175C10
extern "C" void fn_80175C10(u8* a3, f32 f1, f32 f2, f32 f3, f32 f4) {
    *(f32*)(a3 + 0x0) = f1;
    *(f32*)(a3 + 0x4) = f2;
    *(f32*)(a3 + 0x8) = f3;
    *(f32*)(a3 + 0xC) = f4;
}

extern "C" {
// 0x80175C48
// Resets the GX pipeline to the full-screen default state: identity position matrix, texture and
// line-draw flags, then sets the colour register to opaque white (clamped 0..255 per channel).
void Sg_ResetPipelineState(void) {
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x11DA > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    lbl_805F9330 = -1;
    GxBpWrite(0xFE00000E);
    GxBpWrite(0x40000006);
    GXWGFifo._u8  = 0x10;
    GXWGFifo._u16 = 0xB;
    GXWGFifo._u16 = 0x500;
    GXWGFifo._u32 = 0x3F800000;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0x3F800000;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0;
    GXWGFifo._u32 = 0x3F800000;
    GXWGFifo._u32 = 0;
    GxBpWrite(0xFE000090);
    GxBpWrite(0x80000090);
    GxBpWrite(0xFE00000F);
    GxBpWrite(0x80000005);
    if (!(gGXShadowFlags & 4)) {
        gGXShadowFlags |= 4;
        u32 r = gGXShadowWord & 0xFFFFFFBFu;
        gGXShadowWord = r;
        GxBpWrite(r | 0x43000000u);
        GxBpWrite((u32)gAlphaTestRef | 0xF3380000u | ((u32)gAlphaTestFunc << 16));
    }
    GxBpWrite(0xFE000001);
    GxBpWrite(0x41000001);
    gGXShadowFlags |= 8;
    GxBpWrite(0xFE00C000);
    GxBpWrite((u32)gGXCopyFilter << 14);
    if (gGXShadowFlags & 2) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & 0xFD;
        if (old & 1) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x1010, 0x441);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008F2A4);
            GxBpWrite(0xC108E6F0);
        } else {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x100E, 0x442);
            GxXfWrite(0x10, 0, 0x1010, 0x442);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008FFFA);
            GxBpWrite(0xC108FFD0);
        }
    }
    gAlphaTestFunc = 6;
    gAlphaTestRef = 8;
    if (gGXShadowFlags & 4) {
        GxBpWrite(0xF33E0008);
    }
    GxBpWrite(0xFE000FE0);
    GxBpWrite(0x410004A0);
    ShadowDepthWrite_Enable();
    gGXCopyFilter = 2;
    if (gGXShadowFlags & 8) {
        GxBpWrite(0xFE00C000);
        GxBpWrite(0x8000);
    }
    fn_8015428C(1);
    GxBpWrite(0xFE000018);
    GxBpWrite(0x41000018);
    f32 color[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x1107 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    if (gGXShadowFlags & 1) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & 0xFE;
        if (old & 2) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(1);
            GxXfWrite(0x10, 0, 0x103F, 1);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x100E, 0x442);
            GxXfWrite(0x10, 0, 0x1010, 0x442);
            GxBpWrite(0x28380040);
            GxBpWrite(0xC008F8AF);
            GxBpWrite(0xC108F2F0);
        } else {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0x10, 0, 0x100E, 0x442);
            GxXfWrite(0x10, 0, 0x1010, 0x442);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008FFFA);
            GxBpWrite(0xC108FFD0);
        }
    }
    s32 c[4];
    for (s32 i = 0; i < 4; i++) {
        s32 v = (s32)(255.0f * color[i]);
        c[i] = v < 0 ? 0 : (v > 0xFF ? 0xFF : v);
    }
    GxXfWrite(0x10, 0, 0x100C,
              (u32)c[3] | ((u32)c[2] << 8) | (((u32)c[0] << 24) | ((u32)c[1] << 16)));
}

// 0x8017630C
// Runs the two teardown helpers for the 0x8017Axxx / 0x80182Axx subsystem.
void SgPassRecords_Destroy(void) {
    fn_8017A614();
    fn_80182AB8();
}
}

// 0x8017A614
extern "C" void fn_8017A614(void) {}

// 0x80182AB8
extern "C" void fn_80182AB8(void) {}

// 0x80183F60
extern "C" void fn_80183F60(void) {}

// Hands out the next 28-byte entry of a pool of 4096, or null when it is full.
// 0x80183FA0
extern "C" u8* SgLightPool_Alloc(u8* a3) {
    s32 n = *(s32*)(a3 + 0x38);
    if (n >= 4096) return 0;
    *(s32*)(a3 + 0x38) = n + 1;
    return *(u8**)(a3 + 0x2C) + n * 28;
}

// 0x80184264
extern "C" void fn_80184264(void) {}

extern "C" {
// 0x80185A64
// Tears down a record: releases each of its 0x20-byte entries, calls the global object's
// hook with the record's pointer, and clears the record slots.
void Sg_DrawWorldList(u8* arg0, s32 arg1) {
    s32 temp_r31;
    s32 i;
    u8* item;

    temp_r31 = *(s32*)(gSgDrawQueue + 0x30);
    if (temp_r31 == 0) {
        SgDrawQueue_Init(gSgDrawQueue);
    }
    SgScene_BuildDrawArrays(arg0, arg1);
    SgLights_SelectForRecords(arg0);
    item = *(u8**)(arg0 + 0x5C);
    for (i = 0; i < *(s32*)(arg0 + 0x68); i++) {
        Sg_QueueModel(*(s32*)(item + 0x10), *(s32*)(item + 0x18), *(s32*)(arg0 + 0x58), *(f32*)(item + 0x14));
        item += 0x20;
    }
    (*(void (**)(void*, void*))(gSgMem + 0x10))(*(u8**)(arg0 + 0x5C), gSgMem);
    *(s32*)(arg0 + 0x5C) = 0;
    *(s32*)(arg0 + 0x60) = 0;
    *(s32*)(arg0 + 0x64) = 0;
    if (temp_r31 == 0) {
        SgDrawQueue_Flush(gSgDrawQueue);
        SgDrawQueue_Free(gSgDrawQueue);
    }
}
}

// fn_8015490C is defined in src/game/small_8015.cpp with C++ linkage.
extern "C++" void fn_8015490C(u8* p);                                     // 0x8015490C

extern "C" {
void Vec3Copy(Vec3* out, const Vec3* v);                                  // 0x80052640

void fn_800359F4(u8* a3, f32 f1, f32 f2, f32 f3);                         // 0x800359F4

void fn_800526D0(u8* out);                                                // 0x800526D0

void Mtx34Copy(u8* dst, const u8* src);                                 // 0x8005535C

void fn_800554DC(u8* out, const u8* a, const u8* b);                      // 0x800554DC

u32  fn_8014EACC(void* a3, s32 a4, s32 a5, s32 a6);                       // 0x8014EACC

extern u8   lbl_804010A8[];         // 0x804010A8 (base matrix)

extern s32  lbl_805FB598;           // 0x805FB598

void     fn_80170C28(void* a, void* b, s32 c);                                         // 0x80170C28

extern s32       gViewportIndex;     // 0x805FB4BC

extern s32       gFrameBudget;       // 0x805FB4C8
}

// Builds a Vec3 through the vector constructor and copies it to dst.
static inline void SetVec3(u8* dst, f32 x, f32 y, f32 z) {
    Vec3 t;
    fn_800359F4((u8*)&t, x, y, z);
    Vec3Copy((Vec3*)dst, &t);
}

extern "C" {
// 0x80154398
// Builds the six cube-face view matrices (and four scaled variants) and uploads each one with
// fn_8014EACC / fn_8015490C.
void fn_80154398(void) {
    u8 mFaceA[0x30];   // sp368
    u8 mFaceB[0x30];   // sp338
    u8 mProj0[0x30];   // sp308
    u8 mOut[0x30];     // sp2D8
    u8 mFaceC[0x30];   // sp2A8
    u8 mProj1[0x30];   // sp278
    u8 mT0[0x30];      // sp248
    u8 mT1[0x30];      // sp218
    u8 mT2[0x30];      // sp1E8
    u8 mT3[0x30];      // sp1B8
    u8 mT4[0x30];      // sp188

    fn_800526D0(mFaceA);
    fn_800526D0(mFaceB);
    fn_800526D0(mProj0);
    fn_800526D0(mOut);
    SetVec3(mFaceB + 0x00, -1.0f, 0.0f, 0.0f);
    SetVec3(mFaceB + 0x0C, 0.0f, 0.0f, -1.0f);
    SetVec3(mFaceB + 0x18, 0.0f, 1.0f, 0.0f);
    SetVec3(mFaceB + 0x24, 0.0f, 0.0f, 1.0f);
    SetVec3(mFaceA + 0x00, 1.0f, 0.0f, 0.0f);
    SetVec3(mFaceA + 0x0C, 0.0f, 0.0f, 1.0f);
    SetVec3(mFaceA + 0x18, 0.0f, 1.0f, 0.0f);
    SetVec3(mFaceA + 0x24, 0.0f, 0.0f, 1.0f);
    SetVec3(mProj0 + 0x00, 0.45f, 0.0f, 0.0f);
    SetVec3(mProj0 + 0x0C, 0.0f, -0.45f, 0.0f);
    SetVec3(mProj0 + 0x18, 0.5f, 0.5f, 1.0f);
    SetVec3(mProj0 + 0x24, 0.0f, 0.0f, 0.0f);
    fn_800554DC(mT1, lbl_804010A8, mFaceA);
    fn_800554DC(mT0, mT1, mProj0);
    Mtx34Copy(mOut, mT0);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xCC, 0xC);
    fn_8015490C(mOut);
    fn_800554DC(mT3, lbl_804010A8, mFaceB);
    fn_800554DC(mT2, mT3, mProj0);
    Mtx34Copy(mOut, mT2);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xD8, 0xC);
    fn_8015490C(mOut);
    fn_800526D0(mFaceC);
    fn_800526D0(mProj1);
    SetVec3(mProj1 + 0x00, 0.5f, 0.0f, 0.0f);
    SetVec3(mProj1 + 0x0C, 0.0f, -0.5f, 0.0f);
    SetVec3(mProj1 + 0x18, 0.5f, 0.5f, 1.0f);
    SetVec3(mProj1 + 0x24, 0.0f, 0.0f, 0.0f);
    SetVec3(mFaceC + 0x00, 1.0f, 0.0f, 0.0f);
    SetVec3(mFaceC + 0x0C, 0.0f, 1.0f, 0.0f);
    SetVec3(mFaceC + 0x18, 0.0f, 0.0f, 0.0f);
    SetVec3(mFaceC + 0x24, 0.0f, 0.0f, 1.0f);
    fn_800554DC(mT4, mFaceC, mProj1);
    Mtx34Copy(mOut, mT4);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xE4, 0xC);
    fn_8015490C(mOut);
    SetVec3(mOut + 0x00, 0.125f, 0.0f, 0.0f);
    SetVec3(mOut + 0x0C, 0.0f, 0.125f, 0.0f);
    SetVec3(mOut + 0x18, 0.0f, 0.0f, 0.0f);
    SetVec3(mOut + 0x24, 0.0f, 0.0f, 1.0f);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xA8, 0xC);
    fn_8015490C(mOut);
    SetVec3(mOut + 0x00, 0.25f, 0.0f, 0.0f);
    SetVec3(mOut + 0x0C, 0.0f, 0.25f, 0.0f);
    SetVec3(mOut + 0x18, 0.0f, 0.0f, 0.0f);
    SetVec3(mOut + 0x24, 0.0f, 0.0f, 1.0f);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xB4, 0xC);
    fn_8015490C(mOut);
    SetVec3(mOut + 0x00, 0.5f, 0.0f, 0.0f);
    SetVec3(mOut + 0x0C, 0.0f, 0.5f, 0.0f);
    SetVec3(mOut + 0x18, 0.0f, 0.0f, 0.0f);
    SetVec3(mOut + 0x24, 0.0f, 0.0f, 1.0f);
    fn_8014EACC(&lbl_805FB598, 0x500, 0xC0, 0xC);
    fn_8015490C(mOut);
}

// 0x801719DC
// Calls the hook at +0x30 (or treats it as passed when none), then for slots 1..3 that report busy at +0x10
// runs the three per-slot helpers; finally signals Rend_NextDisplayList when the render budget is exceeded.
void fn_801719DC(u8* arg0) {
    s32 ok;
    void* hook = *(void**)(arg0 + 0x30);
    if (hook != NULL) {
        ok = ((s32 (*)(u8*, s32))hook)(arg0, *(s32*)(arg0 + 0x34));
    } else {
        ok = 1;
    }
    if (ok != 0 && *(void**)(arg0 + 0x10) != NULL) {
        for (s32 slot = 1; slot <= 3; slot++) {
            if (fn_80173400(*(void**)(arg0 + 0x10), slot) != 0) {
                fn_8017514C(slot);
                fn_80170C28(arg0, *(void**)(arg0 + 0x10), slot);
                Sg_ResetPipelineState();
            }
        }
        if (sRendRecording != 0 && DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x10C0 > gFrameBudget) {
            Rend_NextDisplayList();
        }
    }
}
}
