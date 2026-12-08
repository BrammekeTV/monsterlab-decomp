// Drafts miss374: ground/ray collision helpers (0x8016BB04, 0x8016C2AC), the effects overlay pass
// (0x801620BC) and a view-volume test (0x8016EC2C).
#include <math.h>

#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" u8 sRendDLs[];   // 0x80401108 (display-list records, 0x94 bytes each)

extern "C" {
void FrameFx_ApplySlot(u32 kind, u8* p);                              // 0x80161398 (per-kind update thunk)
void WaterFx_RaiseMesh(u8* p);                                        // 0x80161810
void WaterFx_DrawBorder(u8* p);                                        // 0x80161BAC
void fn_8015ECA8(u8* p);                                        // 0x8015ECA8
void ColorRampFade_BuildTables(u8* p);                                        // 0x8015F4CC
void fn_80156CD8(void);                                         // 0x80156CD8 (empty)
void fn_80156F40(s32 i);                                        // 0x80156F40
void fn_80156F58(s32 i);                                        // 0x80156F58
void ColorGrade_Apply(u8* a, u8* b);                                 // 0x80166FC4
void FilmGrain_Draw(u8* a, u8* b);                                 // 0x801649B4
void fn_80163C60(u8* a, u8* b);                                 // 0x80163C60
void fn_80165EF0(u8* a, u8* b);                                 // 0x80165EF0
u8*  Rend_BuildScreenGrid(s32 a);                                        // 0x80156AC0
void Rend_ApplyPendingMode(void);                                         // 0x80150014
void Rend_LoadIdentityMatrix(void);                                         // 0x80155D70
void fn_80154974(void);                                         // 0x80154974
void Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);     // 0x801566E8: orthographic projection
void ShadowDepthTest_Disable(void);                                         // 0x801542DC
void Rend_NextDisplayList(void);                                         // 0x8014DE68
s32  DisplayList_BytesWritten(void* p);                                      // 0x8015BA30
s32  fn_8016B898(f32* origin, f32* dir, f32* boxMin, f32* boxMax);   // 0x8016B898 (ray vs box)

extern u8  lbl_8040D500[];   // 0x8040D500
extern u8  gFrameFx[];   // 0x8040E5F0
extern u8  gGXCopyFilter;     // 0x805F9212 (copy filter value)
extern s32 sRendCurDL;     // 0x805FB4BC (current display list)
extern s32 sRendDLFlushedEnd;     // 0x805FB4C8 (render budget)
extern u8  gGXShadowFlags;     // 0x805FB50C (GX shadow flags byte)
extern s32 gGXShadowWord;     // 0x805FB514 (GX shadow word)
}

static inline void Bp(u32 v) { GXWGFifo._u8 = 0x61; GXWGFifo._u32 = v; }
static inline void XfHead(u16 countMinus1, u16 reg) {
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = countMinus1;
    GXWGFifo._u16 = reg;
}

// Colour channel f * 255 converted like fctiwz and clamped to 0..255.
static inline s32 ClampChannel(f32 f) {
    s32 v = (s32)(255.0f * f);
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}

extern "C" {

// 0x801620BC
// Effects overlay pass on the effect manager: clears the four state words at +0x3604, updates the
// 0x40 effect records (stride 0xD8, state at +0xD0, kind at +0xC4), sets up an orthographic 1x1 view
// and a few GX registers, then draws the kind 0x10..0x12 records. Raw GX writes are kept exactly.
void fn_801620BC(u8* mgr) {
    s32 hadFlag = *(s32*)(mgr + 0x3604);
    *(s32*)(mgr + 0x3608) = 0;
    *(s32*)(mgr + 0x3604) = 0;
    *(s32*)(mgr + 0x360C) = 0;
    *(s32*)(mgr + 0x3610) = 0;
    fn_8015ECA8(lbl_8040D500);

    u8* rec = mgr;
    for (s32 i = 0; i < 0x40; i++, rec += 0xD8) {
        s32 state = *(s32*)(rec + 0xD0);
        if (state != 0 && state != 4) {
            FrameFx_ApplySlot(*(u32*)(rec + 0xC4), rec);
        }
    }
    if (*(s32*)(mgr + 0x40BC) == 0) {
        WaterFx_RaiseMesh(mgr);
    }
    if (hadFlag != 0 && *(s32*)(mgr + 0x3604) == 0) {
        Rend_BuildScreenGrid(1);
        fn_80156CD8();
    }
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(mgr + 0x3608 + i * 4) != 0) {
            fn_80156F40(i);
        } else {
            fn_80156F58(i);
        }
    }
    ColorRampFade_BuildTables(lbl_8040D500);

    rec = mgr;
    for (s32 i = 0; i < 0x40; i++, rec += 0xD8) {
        s32 state = *(s32*)(rec + 0xD0);
        if (state != 0 && state != 4) {
            if (*(s32*)(rec + 0xC4) == 0xF) {
                ColorGrade_Apply(gFrameFx, rec);
            }
        }
    }
    Rend_ApplyPendingMode();
    Rend_LoadIdentityMatrix();
    fn_80154974();
    Rend_SetOrthoProjection(-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, 100.0f);

    // XF matrix registers 0x500..: 12 words (3x4 with 1.0 on the diagonal), then BP state writes.
    XfHead(0xB, 0x500);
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
    Bp(0xFE000090);
    Bp(0x80000090);
    Bp(0xFE00000F);
    Bp(0x80000005);

    u8 flags = gGXShadowFlags;
    if (flags & 4) {
        gGXShadowFlags = (u8)(flags & ~4);
        s32 w = gGXShadowWord | 0x40;
        gGXShadowWord = w;
        Bp((u32)w | 0x43000000);
        Bp(0xF33F0000);
    }
    ShadowDepthTest_Disable();

    flags = gGXShadowFlags;
    if (flags & 2) {
        gGXShadowFlags = (u8)(flags & ~2);
        if (flags & 1) {
            Bp(0xFE00000F);
            Bp(0);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 0;
            Bp(0xFE003C00);
            Bp(0);
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x441;
            Bp(0x28380000);
            Bp(0xC008F2A4);
            Bp(0xC108E6F0);
        } else {
            Bp(0xFE00000F);
            Bp(0);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 0;
            Bp(0xFE003C00);
            Bp(0);
            XfHead(0, 0x100E);
            GXWGFifo._u32 = 0x442;
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x442;
            Bp(0x28380000);
            Bp(0xC008FFFA);
            Bp(0xC108FFD0);
        }
    }

    f32 col[4];
    col[0] = 1.0f;
    col[1] = 1.0f;
    col[2] = 1.0f;
    col[3] = 1.0f;
    if (DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x1107 > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }

    flags = gGXShadowFlags;
    if (flags & 1) {
        gGXShadowFlags = (u8)(flags & 0xFE);
        if (flags & 2) {
            Bp(0xFE00000F);
            Bp(1);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 1;
            Bp(0xFE003C00);
            Bp(0);
            XfHead(0, 0x100E);
            GXWGFifo._u32 = 0x442;
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x442;
            Bp(0x28380040);
            Bp(0xC008F8AF);
            Bp(0xC108F2F0);
        } else {
            Bp(0xFE00000F);
            Bp(0);
            XfHead(0, 0x103F);
            GXWGFifo._u32 = 0;
            Bp(0xFE003C00);
            Bp(0);
            XfHead(0, 0x100E);
            GXWGFifo._u32 = 0x442;
            XfHead(0, 0x1010);
            GXWGFifo._u32 = 0x442;
            Bp(0x28380000);
            Bp(0xC008FFFA);
            Bp(0xC108FFD0);
        }
    }

    s32 cr = ClampChannel(col[0]);
    s32 cg = ClampChannel(col[1]);
    s32 cb = ClampChannel(col[2]);
    s32 ca = ClampChannel(col[3]);
    // XF register 0x100C: the four clamped channels packed r,g,b,a.
    XfHead(0, 0x100C);
    GXWGFifo._u32 = (u32)(ca | (cb << 8) | ((cr << 24) | (cg << 16)));
    Bp(0xFE000FE0);
    Bp(0x410004A0);
    Bp(0xFE000001);
    Bp(0x41000001);
    gGXShadowFlags = (u8)(gGXShadowFlags | 8);
    Bp(0xFE00C000);
    Bp((u32)gGXCopyFilter << 14);

    rec = mgr;
    for (s32 i = 0; i < 0x40; i++, rec += 0xD8) {
        s32 state = *(s32*)(rec + 0xD0);
        if (state != 0 && state != 4) {
            switch (*(s32*)(rec + 0xC4)) {
            case 0x10: FilmGrain_Draw(gFrameFx, rec); break;
            case 0x11: fn_80163C60(gFrameFx, rec); break;
            case 0x12: fn_80165EF0(gFrameFx, rec); break;
            default: break;
            }
        }
    }
    if (*(s32*)(mgr + 0x3604) != 0) {
        WaterFx_DrawBorder(mgr);
    }
}

}  // extern "C"

// ---- Ray (segment) vs triangle-tree query shared by fn_8016BB04 / fn_8016C2AC ----
//
// shape: +0x08 node count, +0x18 vertex array (12-byte vec3), +0x1C u32 triangle-info table,
// +0x20 node array. A node holds its box (min xyz at +0, max xyz at +0x10), a word at +0xC (top bit
// set: leaf, the low 31 bits are the byte offset of the triangle list in the node array; clear:
// inner, +0xC is the offset of the first child) and a word at +0x1C (leaf: triangle count; inner:
// offset of the second child, pushed on a stack). Triangles are 8 bytes: three u16 vertex indices
// and a u16 index into the info table. The query callback gets the hit record (segment start/end,
// t at +0x18, info pointer at +0x1C, normal pointer at +0x20, vertex pointers at +0x24..+0x2C)
// and the caller's query record; returning 0 stops the search.
typedef s32 (*SegQueryCb)(u8* hit, u8* query);

// Slab test of the segment (origin + t*dir, t in 0..1) against a node box; dir components all
// non-zero (inv = 1/dir).
static s32 SegHitsBox(const f32* o, const f32* inv, const u8* node) {
    f32 b0x = (*(f32*)(node + 0x0) - o[0]) * inv[0];
    f32 b1x = (*(f32*)(node + 0x10) - o[0]) * inv[0];
    f32 b0y = (*(f32*)(node + 0x4) - o[1]) * inv[1];
    f32 b1y = (*(f32*)(node + 0x14) - o[1]) * inv[1];
    f32 b0z = (*(f32*)(node + 0x8) - o[2]) * inv[2];
    f32 b1z = (*(f32*)(node + 0x18) - o[2]) * inv[2];
    f32 minx = (b0x >= b1x) ? b1x : b0x;
    f32 miny = (b0y >= b1y) ? b1y : b0y;
    f32 minz = (b0z >= b1z) ? b1z : b0z;
    f32 maxx = (b0x <= b1x) ? b1x : b0x;
    f32 maxy = (b0y <= b1y) ? b1y : b0y;
    f32 maxz = (b0z <= b1z) ? b1z : b0z;
    if (minx <= 1.0f && miny <= 1.0f && minz <= 1.0f) {
        if (maxx >= 0.0f && maxy >= 0.0f && maxz >= 0.0f) return 1;
    }
    return 0;
}

// Normalises (x, y, z) into out; the zero vector stays zero. (The original uses frsqrte plus two
// Newton steps.)
static void NormalizeInto(f32* out, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    if (len2 == 0.0f) {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
    } else {
        f32 r = (f32)(1.0 / sqrt((f64)len2));
        out[0] = x * r;
        out[1] = y * r;
        out[2] = z * r;
    }
}

// Fills the hit record for triangle tri (t = hit parameter, n = unit normal) and calls the query
// callback. Returns the callback result.
static s32 ReportHit(u8* shape, const u8* tri, f32* seg, f32 t, f32* n, SegQueryCb cb, u8* query) {
    u8 hit[0x40];
    f32* h = (f32*)hit;
    h[0] = seg[0];
    h[1] = seg[1];
    h[2] = seg[2];
    h[3] = seg[3];
    h[4] = seg[4];
    h[5] = seg[5];
    h[6] = t;
    u8* verts = *(u8**)(shape + 0x18);
    u8* info = *(u8**)(shape + 0x1C);
    // The original stores 32-bit pointers at these offsets; they overlap on x64.
    *(u8**)(hit + 0x1C) = info + *(u16*)(tri + 6) * 4;
    *(f32**)(hit + 0x20) = n;
    *(u8**)(hit + 0x24) = verts + *(u16*)(tri + 0) * 0xC;
    *(u8**)(hit + 0x28) = verts + *(u16*)(tri + 2) * 0xC;
    *(u8**)(hit + 0x2C) = verts + *(u16*)(tri + 4) * 0xC;
    return cb(hit, query);
}

extern "C" {

// 0x8016BB04
// Segment a->b against the triangle tree (back-face culled, barycentric tolerance 0): walks the box
// tree depth first; every triangle the segment crosses (front side only, det > 1e-8) is reported
// to cb(hit, q). Stops when cb returns 0.
void fn_8016BB04(u8* shape, f32* a, f32* b, void* cbp, u8* q) {
    SegQueryCb cb = (SegQueryCb)cbp;
    if (*(s32*)(shape + 0x8) <= 0) return;

    f32 o[3] = { a[0], a[1], a[2] };
    f32 d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    f32 seg[6] = { a[0], a[1], a[2], b[0], b[1], b[2] };
    f32 inv[3];
    s32 hasDir = 0;
    if (d[0] != 0.0f && d[1] != 0.0f && d[2] != 0.0f) hasDir = 1;
    if (hasDir) {
        inv[0] = 1.0f / d[0];
        inv[1] = 1.0f / d[1];
        inv[2] = 1.0f / d[2];
    } else {
        inv[0] = 0.0f;
        inv[1] = 0.0f;
        inv[2] = 0.0f;
    }

    s32 stack[64];
    s32* top = stack;
    s32 off = 0;
    for (;;) {
        u8* nodes = *(u8**)(shape + 0x20);
        u8* node = nodes + off;
        f32 nmin[3] = { *(f32*)(node + 0x0), *(f32*)(node + 0x4), *(f32*)(node + 0x8) };
        f32 nmax[3] = { *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
        s32 hit;
        if (!hasDir) {
            hit = fn_8016B898(o, d, nmin, nmax);
        } else {
            hit = SegHitsBox(o, inv, node);
        }
        if (hit != 0) {
            u32 w = *(u32*)(node + 0xC);
            if (!(w & 0x80000000u)) {
                *top++ = *(s32*)(node + 0x1C);
                off = (s32)w;
                continue;
            }
            s32 count = *(s32*)(node + 0x1C);
            u8* tri = nodes + (w & 0x7FFFFFFF);
            do {
                u8* verts = *(u8**)(shape + 0x18);
                f32* p0 = (f32*)(verts + *(u16*)(tri + 0) * 0xC);
                f32* p1 = (f32*)(verts + *(u16*)(tri + 4) * 0xC);
                f32* p2 = (f32*)(verts + *(u16*)(tri + 2) * 0xC);
                // e1 = p1 - p0, e2 = p2 - p0, qv = d x e1, det = e2 . qv
                f32 e1x = p1[0] - p0[0], e1y = p1[1] - p0[1], e1z = p1[2] - p0[2];
                f32 e2x = p2[0] - p0[0], e2y = p2[1] - p0[1], e2z = p2[2] - p0[2];
                f32 qx = d[1] * e1z - d[2] * e1y;
                f32 qy = d[2] * e1x - d[0] * e1z;
                f32 qz = d[0] * e1y - d[1] * e1x;
                f32 det = e2z * qz + (e2x * qx + e2y * qy);
                if (det > 1e-8f) {
                    f32 tol = det * 1e-5f;
                    f32 sx = o[0] - p0[0], sy = o[1] - p0[1], sz = o[2] - p0[2];
                    f32 u = sz * qz + (sx * qx + sy * qy);
                    if (u >= -tol && u <= det + tol) {
                        f32 rx = sy * e2z - sz * e2y;
                        f32 ry = sz * e2x - sx * e2z;
                        f32 rz = sx * e2y - sy * e2x;
                        f32 v = d[2] * rz + (d[0] * rx + d[1] * ry);
                        if (v >= -tol && u + v <= det + tol) {
                            f32 t = (e1z * rz + (e1x * rx + e1y * ry)) * (1.0f / det);
                            if (t >= 0.0f && t <= 1.0f) {
                                f32 nx = e2y * e1z - e2z * e1y;
                                f32 ny = e2z * e1x - e2x * e1z;
                                f32 nz = e2x * e1y - e2y * e1x;
                                f32 n[3];
                                NormalizeInto(n, nx, ny, nz);
                                if (ReportHit(shape, tri, seg, t, n, cb, q) == 0) return;
                            }
                        }
                    }
                }
                tri += 8;
            } while (--count > 0);
        }
        if (top <= stack) return;
        off = *--top;
    }
}

// 0x8016C2AC
// Same query as fn_8016BB04 but two-sided: uses 1/det so back faces are reported too (det only has
// to be non-zero) and a barycentric tolerance of 1e-5.
void fn_8016C2AC(u8* shape, f32* a, f32* b, void* cbp, u8* q) {
    SegQueryCb cb = (SegQueryCb)cbp;
    if (*(s32*)(shape + 0x8) <= 0) return;

    f32 o[3] = { a[0], a[1], a[2] };
    f32 d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    f32 seg[6] = { a[0], a[1], a[2], b[0], b[1], b[2] };
    f32 inv[3];
    s32 hasDir = 0;
    if (d[0] != 0.0f && d[1] != 0.0f && d[2] != 0.0f) hasDir = 1;
    if (hasDir) {
        inv[0] = 1.0f / d[0];
        inv[1] = 1.0f / d[1];
        inv[2] = 1.0f / d[2];
    } else {
        inv[0] = 0.0f;
        inv[1] = 0.0f;
        inv[2] = 0.0f;
    }

    s32 stack[64];
    s32* top = stack;
    s32 off = 0;
    for (;;) {
        u8* nodes = *(u8**)(shape + 0x20);
        u8* node = nodes + off;
        f32 nmin[3] = { *(f32*)(node + 0x0), *(f32*)(node + 0x4), *(f32*)(node + 0x8) };
        f32 nmax[3] = { *(f32*)(node + 0x10), *(f32*)(node + 0x14), *(f32*)(node + 0x18) };
        s32 hit;
        if (!hasDir) {
            hit = fn_8016B898(o, d, nmin, nmax);
        } else {
            hit = SegHitsBox(o, inv, node);
        }
        if (hit != 0) {
            u32 w = *(u32*)(node + 0xC);
            if (!(w & 0x80000000u)) {
                *top++ = *(s32*)(node + 0x1C);
                off = (s32)w;
                continue;
            }
            s32 count = *(s32*)(node + 0x1C);
            u8* tri = nodes + (w & 0x7FFFFFFF);
            do {
                u8* verts = *(u8**)(shape + 0x18);
                f32* p0 = (f32*)(verts + *(u16*)(tri + 0) * 0xC);
                f32* p1 = (f32*)(verts + *(u16*)(tri + 4) * 0xC);
                f32* p2 = (f32*)(verts + *(u16*)(tri + 2) * 0xC);
                f32 e1x = p1[0] - p0[0], e1y = p1[1] - p0[1], e1z = p1[2] - p0[2];
                f32 e2x = p2[0] - p0[0], e2y = p2[1] - p0[1], e2z = p2[2] - p0[2];
                f32 qx = d[1] * e1z - d[2] * e1y;
                f32 qy = d[2] * e1x - d[0] * e1z;
                f32 qz = d[0] * e1y - d[1] * e1x;
                f32 det = e2z * qz + (e2x * qx + e2y * qy);
                f32 invDet;
                if (det == 0.0f) {
                    invDet = 0.0f;
                } else {
                    invDet = 1.0f / det;
                }
                if (invDet != 0.0f) {
                    f32 sx = o[0] - p0[0], sy = o[1] - p0[1], sz = o[2] - p0[2];
                    f32 u = (sz * qz + (sx * qx + sy * qy)) * invDet;
                    if (u >= -0.00001f && u <= 1.00001f) {
                        f32 rx = sy * e2z - sz * e2y;
                        f32 ry = sz * e2x - sx * e2z;
                        f32 rz = sx * e2y - sy * e2x;
                        f32 v = (d[2] * rz + (d[0] * rx + d[1] * ry)) * invDet;
                        if (v >= -0.00001f && u + v <= 1.00001f) {
                            f32 t = (e1z * rz + (e1x * rx + e1y * ry)) * invDet;
                            if (t >= 0.0f && t <= 1.0f) {
                                f32 nx = e2y * e1z - e2z * e1y;
                                f32 ny = e2z * e1x - e2x * e1z;
                                f32 nz = e2x * e1y - e2y * e1x;
                                f32 n[3];
                                NormalizeInto(n, nx, ny, nz);
                                if (ReportHit(shape, tri, seg, t, n, cb, q) == 0) return;
                            }
                        }
                    }
                }
                tri += 8;
            } while (--count > 0);
        }
        if (top <= stack) return;
        off = *--top;
    }
}

}  // extern "C"

// ---- View-volume test (View_TestSphere) ----

extern "C" {

}  // extern "C"
