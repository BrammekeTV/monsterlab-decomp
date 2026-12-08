// Misc functions: sound slot allocation, save banner, rumble pause, part slot checks, vector helpers.
#include "types.h"
#include "game/part.h"
#include "system/sys.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
s32   AnimRecord_IsInFrameWindow(u8* rec, s32 key);                              // 0x801ABD84

s32   fn_801B82A8(u8* p, u8* a4);                                 // 0x801B82A8
u8*   SgModel_Alloc(s32 flag);                                      // 0x801724D4
u8*   SgSkeleton_Clone(u8* src);                                       // 0x80174524
void SgTransform_Init(u8* p);                                  // 0x80174AC4

}
extern "C++" u8* gSgMem;      // 0x805FB608: heap-like object; +0 alloc fn

typedef u8* (*AllocFn)(s32 size, s32 a, s32 b, s32 c, s32 d, u8* e);

extern "C" {

// 0x801ABF0C
// Finds, in a table of 0x1C-byte records (array at +0x10, count at +0x14), the first record with key
// `hash` for which AnimRecord_IsInFrameWindow(rec, key) is nonzero; returns it or NULL.
u8* AnimSet_FindActiveRecordByHash(u8* table, u32 hash, s32 key) {
    s32 count = *(s32*)(table + 0x14);
    u8* rec = NULL;
    for (s32 i = 0; i < count; i++) {
        u8* base = *(u8**)(table + 0x10);
        if (hash == *(u32*)(base + i * 0x1C)) {
            rec = base + i * 0x1C;
            break;
        }
    }
    while (rec != NULL) {
        if (AnimRecord_IsInFrameWindow(rec, key) != 0) return rec;
        u8* base = *(u8**)(table + 0x10);
        s32 n = *(s32*)(table + 0x14);
        s32 j = (s32)((rec - base) / 0x1C) + 1;
        rec = NULL;
        for (; j < n; j++) {
            if (hash == *(u32*)(base + j * 0x1C)) {
                rec = base + j * 0x1C;
                break;
            }
        }
    }
    return NULL;
}

// 0x801B8184
// Callback keyed on the type byte at +0x7F: 0x20 -> fn_801B82A8; 0x10/0x08 -> +0x2C (for 0x10, 3 when the
// extent from +0x00 to +0x0C is tiny on all axes; the extent is stored at +0x18); 0x40 -> 3; else 0.
s32 fn_801B8184(u8* p, u8* a4) {
    switch (*(u8*)(p + 0x7F)) {
    case 0x20:
        return fn_801B82A8(p, a4);
    case 0x10:
    case 0x8:
        if (*(u8*)(p + 0x7F) == 0x10) {
            f32 dx = *(f32*)(p + 0xC) - *(f32*)(p + 0x0);
            f32 dy = *(f32*)(p + 0x10) - *(f32*)(p + 0x4);
            f32 dz = *(f32*)(p + 0x14) - *(f32*)(p + 0x8);
            *(f32*)(p + 0x18) = dx;
            *(f32*)(p + 0x1C) = dy;
            *(f32*)(p + 0x20) = dz;
            if (dx <= 0.0001f && dx >= -0.0001f && dy <= 0.0001f && dy >= -0.0001f &&
                dz <= 0.0001f && dz >= -0.0001f)
                return 3;
            return *(s32*)(p + 0x2C);
        }
        return *(s32*)(p + 0x2C);
    case 0x40:
        return 3;
    }
    return 0;
}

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

// 0x801F6B78
// Normalizes v; if it is (nearly) perpendicular to the axis at +0x90, stores it at +0xA8 and stores the
// cross product (axis x v) at +0xB4.
void fn_801F6B78(u8* p, f32* v) {
    f32 x = v[0], y = v[1], z = v[2];
    f32 sq = (z * z) + ((x * x) + (y * y));
    f32 nx, ny, nz;
    if (sq == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 r = 1.0f / sqrtf(sq);
        nx = x * r;
        ny = y * r;
        nz = z * r;
    }
    f32 ax = *(f32*)(p + 0x90), ay = *(f32*)(p + 0x94), az = *(f32*)(p + 0x98);
    f32 dot = (az * nz) + ((ax * nx) + (ay * ny));
    if (dot > -0.0001f && dot < 0.0001f) {
        *(f32*)(p + 0xA8) = nx;
        *(f32*)(p + 0xAC) = ny;
        *(f32*)(p + 0xB0) = nz;
        *(f32*)(p + 0xB4) = ny * az - nz * ay;
        *(f32*)(p + 0xB8) = nz * ax - nx * az;
        *(f32*)(p + 0xBC) = nx * ay - ny * ax;
    }
}

}  // extern "C"
