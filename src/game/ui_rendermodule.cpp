#include <string.h>
#include "types.h"
#include "revolution.h"
#include <math.h>
#include "engine/math.h"
#include "engine/rend.h"
#include "game/character.h"
#include <stdint.h>
#include "game/part.h"
#include <stdarg.h>
#include <stdio.h>
#include "game/node_ref.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void Rend_NextDisplayList(void);                                                     // 0x8014DE68

void Fog_Disable(void);                                                     // 0x801514F0

void ShadowDepthTest_Enable(void);                                                     // 0x80154294

void ShadowDepthWrite_Enable(void);                                                     // 0x80154318

s32 DisplayList_BytesWritten(void* p);                                                   // 0x8015BA30
}

extern "C++" s32 gViewportIndex;    // 0x805FB4BC

extern "C++" s32 gFrameBudget;      // 0x805FB4C8

extern "C" u8 sRendDLs[];         // 0x80401108 (display-list records, 0x94 bytes each)

extern u8 gGXShadowFlags;             // 0x805FB50C (GX shadow flags byte)

extern "C" {
void  Rend_ReserveDLBytes(s32 n);                                             // 0x8014E3EC

void   Rend_DrawVertexArray(s32 a, s32 b, u8* quad);                            // 0x80151644

void  Rend_SetModelMatrix(u8* m);                                             // 0x80155724

extern u8  gTexAddressTable[];          // 0x80348950 (0x20-byte records, u32 at +0)

extern u8  lbl_80348A10[];          // 0x80348A10 (0x20-byte records, s32 at +0)

extern u32 gTexFormatTable[];            // 0x80348AD0

extern s32 gCachedTexImageAddr[8];         // 0x8040ADF0

extern s32 gCachedTlutIndex[8];         // 0x8040AE10

extern s32 gTextureLoadCounter;            // 0x805FB4B0

extern s32 sRendDLCapacity;            // 0x805FB4C4 (display-list capacity)

extern s32 sRendDLBytesLeft;            // 0x805FB4CC

extern u8* sRendDLCursor;            // 0x805FB4D0 (display-list write cursor)
}

extern "C++" s32 gViewportCount;    // 0x805FB4C0

extern "C" {
void   Rend_LoadIdentityMatrix(void);

void   fn_80154974(void);

void   Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);

void   Camera_SetAspect(f32 a, f32 b);                               // 0x801D66C4

extern s32  gScreenWidth;

extern s32  gScreenHeight;

extern s32  sRendCurDL;

extern s32  sRendDLFlushedEnd;

extern u8   lbl_805FB65C;

extern "C" u8*  gMainView;

extern f32  lbl_805F9390;

extern f32  lbl_805F9394;
}

typedef u8*  (*FnSpawn)(u8* self, const char* str, s32 a, s32 b, u32 len, s32 c, s32 d, f32 scale);

extern "C" {
void  UIRender_SetMatrix(void* unused, f32* src);                  // 0x801D679C

extern u32 gViewMatrixMode;            // 0x805F9614 (view matrix mode)

extern f32 lbl_805FF8C0;            // 0x805FF8C0 (1.0)

extern f32 lbl_805FF8C4;            // 0x805FF8C4 (0.0)
}

// 0x80197FE0: defined elsewhere with C++ linkage.
extern "C++" f32 UIRfFont_GetSize(void* obj);

extern const char gUIStrInvalidBlendMode[];       // 0x80382048 ("UIRenderModule : attempt to set blend mode (%d) invalid ...")

extern "C" {
void   UILogDebugf(const char* fmt, ...);                        // 0x8018D2B8 (debug log)
}

static inline u8 ClampByte(f32 v) {
    s32 i = (s32)v;
    if (i < 0) return 0;
    if (i > 0xFF) return 0xFF;
    return (u8)i;
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// One XF/CP load (opcode 0x10, two halfwords, one data word).
static void GxXfWrite(u16 count, u16 addr, u32 value) {
    GXWGFifo._u8  = 0x10;
    GXWGFifo._u16 = count;
    GXWGFifo._u16 = addr;
    GXWGFifo._u32 = value;
}

extern "C" {
// 0x8019578C
// Spawns a named string/effect through the factory object at (obj+8)->+8. When a 3x4 matrix is
// given it is first made current (mode 0: copied straight through UIRender_SetMatrix; mode 1: the 3x3
// part is divided by the object's scale byte and loaded with Rend_SetModelMatrix). While spawning the
// view-matrix mode (gViewMatrixMode) is forced to 1. With e == 0 it calls the factory's vtable
// slot 0x8 with scale 1.0, otherwise slot 0xC with e and the length of the matrix' first row
// as the scale. Returns the spawned record, or NULL for an empty name.
u8* UIRenderModule_DrawString(void* obj, const char* str, const f32* mat, s32 a, s32 b, u32 len, s32 c, s32 d, s32 e) {
    f32 scale = lbl_805FF8C0;
    if (str == NULL || strlen(str) == 0) {
        return NULL;
    }
    u8* fac = *(u8**)(*(u8**)((u8*)obj + 0x8) + 0x8);
    if (mat != NULL) {
        s32 mode = *(s32*)(fac + 0x4);
        if (mode == 0) {
            UIRender_SetMatrix(*(void**)((u8*)obj + 0x4), (f32*)mat);
        } else if (mode == 1) {
            f32 m[12];
            for (s32 i = 0; i < 12; i++) {
                m[i] = mat[i];
            }
            f32 inv = lbl_805FF8C0 / UIRfFont_GetSize(fac);
            for (s32 i = 0; i < 9; i++) {
                m[i] = m[i] * inv;
            }
            Rend_SetModelMatrix((u8*)m);
            // (the original then measures the first row of m; the result is unused)
            scale = lbl_805FF8C0;
        }
    }
    u32 savedMode = gViewMatrixMode;
    gViewMatrixMode = 1;
    u8* ret;
    if (e == 0) {
        ret = (*(FnSpawn*)(*(u8**)fac + 0x8))(fac, str, a, b, len, c, d, scale);
    } else {
        if (mat != NULL) {
            f32 l2 = (mat[2] * mat[2]) + ((mat[0] * mat[0]) + (mat[1] * mat[1]));
            scale = lbl_805FF8C4;
            if (l2 > lbl_805FF8C4) {
                scale = (f32)sqrt((f64)l2);
            }
        }
        ret = (*(FnSpawn*)(*(u8**)fac + 0xC))(fac, str, e, b, len, c, d, scale);
    }
    gViewMatrixMode = savedMode;
    return ret;
}

// 0x80195A58
// Draws one textured quad record: reserves 0x60 bytes in the display list, copies the quad into it, and
// (when `rec` is given) programs the GX copy/texture BP registers for it; without `rec` it only resets
// the GX shadow flag. `m` is the matrix handed to Rend_SetModelMatrix. The unused first argument is the GX context.
void UIRenderModule_DrawQuad(void* gx, void* rec_, u8* m, u8* quad) {
    u8* rec = (u8*)rec_;
    (void)gx;
    if (sRendDLBytesLeft < 0x60) {
        Rend_ReserveDLBytes(0x60);
    }
    s32 cap = sRendDLCapacity;
    s32 left = sRendDLBytesLeft;
    u8* base = sRendDLCursor;
    sRendDLCapacity = cap + 0x60;
    u8* dst = base + cap;
    sRendDLBytesLeft = left - 0x60;
    memcpy(dst, quad, 0x60);
    if (rec != NULL) {
        if (gViewportCount != 0 && DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x10C0 > gFrameBudget) {
            Rend_NextDisplayList();
        }
        if (!(gGXShadowFlags & 2)) {
            u8 flags = gGXShadowFlags | 2;
            gGXShadowFlags = flags;
            if (flags & 1) {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0, 0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0x400);
                GxXfWrite(0, 0x1010, 0x441);
                GxBpWrite(0x283C0000);
                GxBpWrite(0xC008F2A4);
                GxBpWrite(0xC108E6F0);
                GxBpWrite(0xC208F80F);
                GxBpWrite(0xC308F070);
            } else {
                GxBpWrite(0xFE00000F);
                GxBpWrite(1);
                GxXfWrite(0, 0x103F, 1);
                GxBpWrite(0xFE003C00);
                GxBpWrite(0);
                GxXfWrite(0, 0x100E, 0x442);
                GxXfWrite(0, 0x1010, 0x442);
                GxBpWrite(0x28380040);
                GxBpWrite(0xC008F8AF);
                GxBpWrite(0xC108F2F0);
            }
        }
        GxBpWrite(0xFE000060);
        GxBpWrite(((u32)*(u8*)(rec + 0x16) << 5) | 0x80000000u);
        if ((u32)gCachedTexImageAddr[0] != *(u32*)(rec + 0x1C) || gCachedTlutIndex[0] != 0) {
            u32 cfg = (*(u32*)gTexFormatTable);
            gTextureLoadCounter = gTextureLoadCounter + 1;
            gCachedTexImageAddr[0] = (s32)*(u32*)(rec + 0x1C);
            gCachedTlutIndex[0] = 0;
            u8 idx = *(u8*)(rec + 0x17);
            GxBpWrite((((u32)*(u8*)(rec + 0x13) - 1) & 0xF) << 12 | 0x84000000u);
            s32 second = *(s32*)(lbl_80348A10 + idx * 0x20);
            GxBpWrite(((u32)*(u16*)(rec + 0x8) - 1) |
                      ((((u32)*(u16*)(rec + 0xA) - 1) << 10) | (((u32)*(u8*)(rec + 0x14) << 20) | 0x88000000u)));
            GxBpWrite((*(u32*)(gTexAddressTable + idx * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
            if (second >= 0) {
                GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
            } else {
                GxBpWrite(0x90000000u);
            }
            GxBpWrite(((*(u32*)(rec + 0x1C) >> 5) & 0xFFFFFF) | 0x94000000u);
            if (*(u8*)(rec + 0x11) != 0) {
                u32 f = (cfg >> 9) & 0x3FF;
                GxBpWrite(((f | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(rec + 0x15) << 10) & 0x3FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
                GxBpWrite(((*(u32*)(rec + 0x20) >> 5) & 0xFFFFFF) | 0x64000000u);
                GxBpWrite(((f | 0x65000000u) & ~0x1FC00u) |
                          ((((s32)*(u8*)(rec + 0x11) >> 1) << 10) & 0x1FC00u));
                GxBpWrite(0xFEFFFF00u);
                GxBpWrite(0x0F000000u);
            }
        }
        GxBpWrite(((u32)*(u16*)(rec + 0x8) - 1) | 0x30000000u);
        GxBpWrite(((u32)*(u16*)(rec + 0xA) - 1) | 0x31000000u);
    } else if (gGXShadowFlags & 2) {
        u8 old = gGXShadowFlags;
        gGXShadowFlags = old & ~2;
        if (old & 1) {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x1010, 0x441);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008F2A4);
            GxBpWrite(0xC108E6F0);
        } else {
            GxBpWrite(0xFE00000F);
            GxBpWrite(0);
            GxXfWrite(0, 0x103F, 0);
            GxBpWrite(0xFE003C00);
            GxBpWrite(0);
            GxXfWrite(0, 0x100E, 0x442);
            GxXfWrite(0, 0x1010, 0x442);
            GxBpWrite(0x28380000);
            GxBpWrite(0xC008FFFA);
            GxBpWrite(0xC108FFD0);
        }
    }
    Rend_SetModelMatrix(m);
    Rend_DrawVertexArray(0x98, 4, dst);
}

// 0x8019600C
// Makes sure the current display-list record has room, then sets up the frame's viewport and
// ortho projection from the screen size.
s32 UIRenderModule_BeginFrame(void* gx) {
    if ((s32)(DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94) + 0x13E8) > sRendDLFlushedEnd) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + sRendCurDL * 0x94);
    }
    Camera_SetAspect(lbl_805F9390, lbl_805F9394);
    *(s32*)(gMainView + 0x188) = lbl_805FB65C;
    Rend_LoadIdentityMatrix();
    fn_80154974();
    Rend_SetOrthoProjection(0.0f, (f32)gScreenWidth, (f32)gScreenHeight, 0.0f, -lbl_805F9390, -lbl_805F9394);
    return 0;
}

// 0x801960E4
// Ends a GX pass: flushes the pending z/alpha-compare BP state when flag bit 0 is set, clears
// the framebuffer to white (1.0 per channel, clamped to bytes), then resets the pipeline state.
// Returns 0.
s32 UIRenderModule_EndFrame(void* gx) {
    f32 col[4];
    col[0] = 1.0f;
    col[1] = 1.0f;
    col[2] = 1.0f;
    col[3] = 1.0f;
    if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x1107 > gFrameBudget) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94);
    }
    u8 flags = gGXShadowFlags;
    if (flags & 1) {
        gGXShadowFlags = flags & 0xFE;
        if (flags & 2) {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 1;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380040u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008F8AFu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108F2F0u;
        } else {
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC008FFFAu;
            GXWGFifo._u8 = 0x61;
            GXWGFifo._u32 = 0xC108FFD0u;
        }
    }
    u32 r = ClampByte(255.0f * col[0]);
    u32 g = ClampByte(255.0f * col[1]);
    u32 b = ClampByte(255.0f * col[2]);
    u32 a = ClampByte(255.0f * col[3]);
    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 0;
    GXWGFifo._u16 = 0x100C;
    GXWGFifo._u32 = a | (b << 8) | (r << 24) | (g << 16);
    Fog_Disable();
    gGXShadowFlags &= 0xF7;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00C000u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0;
    ShadowDepthTest_Enable();
    ShadowDepthWrite_Enable();
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x410004A0u;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0xFE00000Fu;
    GXWGFifo._u8 = 0x61;
    GXWGFifo._u32 = 0x80000000u;
    return 0;
}

// 0x8019645C
// UIRenderModule blend mode setter: checks the display-list budget, then writes the BP
// register selecting blend mode 0..7; other modes log an error. Returns 0.
s32 UIRenderModule_SetBlendMode(u8* self, u32 mode) {
    if (DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94) + 0x10CA > gFrameBudget) {
        Rend_NextDisplayList();
        DisplayList_BytesWritten(sRendDLs + gViewportIndex * 0x94);
    }
    u32 val;
    switch (mode) {
    case 0: val = 0x41000100u; break;
    case 1: val = 0x410004A0u; break;
    case 2: val = 0x41000420u; break;
    case 3: val = 0x41000920u; break;
    case 4: val = 0x41000360u; break;
    case 5: val = 0x410002A0u; break;
    case 6: val = 0x41000420u; break;
    case 7: val = 0x41000920u; break;
    default:
        UILogDebugf(gUIStrInvalidBlendMode, mode);
        return 0;
    }
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = 0xFE000FE0u;
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = val;
    return 0;
}
}

// 0x80196668
extern "C" s32 UIRenderModule_ResetMatrixStack(u8* a3) {
    *(u32*)(a3 + 0x40) = 0;
    return 0;
}

extern "C" {
// 0x80196678
// Pushes one 3x4 matrix onto the matrix stack at arg0 (count at +0x40, 0x60 bytes per entry:
// local copy at +0x44, accumulated world matrix at +0x74). The world matrix is the previous
// entry's world matrix times the new local one (the first entry is just a copy).
// Always returns 0; f1 is passed through by callers but unused.
s32 UIRenderModule_PushMatrix(void* gx, void* mat, f32 t) {
    u8* list = (u8*)gx;
    f32* b = (f32*)mat;
    s32 n = *(s32*)(list + 0x40);
    f32* local = (f32*)(list + n * 0x60 + 0x44);
    for (s32 i = 0; i < 12; i++) local[i] = b[i];
    n = *(s32*)(list + 0x40);
    if (n > 0) {
        f32* p = (f32*)(list + (n - 1) * 0x60 + 0x74);
        f32* d = (f32*)(list + n * 0x60 + 0x74);
        for (s32 j = 0; j < 4; j++) {
            f32 bx = b[j * 3 + 0];
            f32 by = b[j * 3 + 1];
            f32 bz = b[j * 3 + 2];
            for (s32 r = 0; r < 3; r++) {
                f32 v = p[6 + r] * bz + (p[r] * bx + p[3 + r] * by);
                if (j == 3) v = p[9 + r] + v;
                d[j * 3 + r] = v;
            }
        }
    } else {
        f32* d = (f32*)(list + n * 0x60 + 0x74);
        for (s32 i = 0; i < 12; i++) d[i] = b[i];
    }
    *(s32*)(list + 0x40) = *(s32*)(list + 0x40) + 1;
    return 0;
}
}

// 0x80196B10
// Counts the value at +0x40 down by one.
extern "C" s32 UIRenderModule_PopMatrix(u8* a3) {
    s32 count = *(s32*)(a3 + 0x40);
    *(s32*)(a3 + 0x40) = count - 1;
    return 0;
}

// 0x80196B24
// Returns the address of the last of the records at +0x74 (0x60 bytes each) when the count at +0x40 is
// positive, else NULL.
extern "C" u8* UIRenderModule_TopMatrix(u8* a3) {
    s32 count = *(s32*)(a3 + 0x40);
    if (count > 0) {
        return (a3 + (count - 1) * 0x60 + 0x74);
    }
    return 0;
}

extern "C" {
// 0x80196B4C
// Pushes a 4-float value (v) onto a stack of 32-byte entries at obj +0x408 (count at +0x404): the
// value is stored at entry +0x0; the running product (previous entry's +0x10 vec4 times v, or v
// itself for the first entry) at entry +0x10; then the count is incremented. Returns 0.
s32 UIRenderModule_PushColor(u8* arg0, const f32* arg1) {
    u8* e = arg0 + (*(s32*)(arg0 + 0x404) << 5);
    *(f32*)(e + 0x408) = arg1[0];
    *(f32*)(e + 0x40C) = arg1[1];
    *(f32*)(e + 0x410) = arg1[2];
    *(f32*)(e + 0x414) = arg1[3];
    s32 n = *(s32*)(arg0 + 0x404);
    if (n > 0) {
        e = arg0 + (n << 5);
        *(f32*)(e + 0x408) = arg1[0];
        *(f32*)(e + 0x40C) = arg1[1];
        *(f32*)(e + 0x410) = arg1[2];
        *(f32*)(e + 0x414) = arg1[3];
        s32 cur = *(s32*)(arg0 + 0x404);
        u8* prev = arg0 + ((cur - 1) << 5);
        u8* dst = arg0 + (cur << 5);
        f32 m0 = *(f32*)(prev + 0x418) * arg1[0];
        f32 m1 = *(f32*)(prev + 0x41C) * arg1[1];
        f32 m2 = *(f32*)(prev + 0x420) * arg1[2];
        *(f32*)(dst + 0x418) = m0;
        f32 m3 = *(f32*)(prev + 0x424) * arg1[3];
        *(f32*)(dst + 0x41C) = m1;
        *(f32*)(dst + 0x420) = m2;
        *(f32*)(dst + 0x424) = m3;
    } else {
        e = arg0 + (n << 5);
        *(f32*)(e + 0x408) = arg1[0];
        *(f32*)(e + 0x40C) = arg1[1];
        *(f32*)(e + 0x410) = arg1[2];
        *(f32*)(e + 0x414) = arg1[3];
        e = arg0 + (*(s32*)(arg0 + 0x404) << 5);
        *(f32*)(e + 0x418) = arg1[0];
        *(f32*)(e + 0x41C) = arg1[1];
        *(f32*)(e + 0x420) = arg1[2];
        *(f32*)(e + 0x424) = arg1[3];
    }
    *(s32*)(arg0 + 0x404) = *(s32*)(arg0 + 0x404) + 1;
    return 0;
}
}

// 0x80196C88
// Counts the value at +0x404 down by one.
extern "C" s32 UIRenderModule_PopColor(u8* a3) {
    s32 count = *(s32*)(a3 + 0x404);
    *(s32*)(a3 + 0x404) = count - 1;
    return 0;
}

// 0x80196C9C
// Returns the address of the last of the records at +0x418 (0x20 bytes each) when the count at +0x404 is
// 1 to 10, else NULL.
extern "C" u8* UIRenderModule_TopColor(u8* a3) {
    s32 count = *(s32*)(a3 + 0x404);
    if (count > 0 && count <= 0xA) {
        return (a3 + (count - 1) * 0x20 + 0x418);
    }
    return 0;
}
