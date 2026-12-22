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
void FilmDustEffect(u8* a, u8* b);                                 // 0x80163C60
void fn_80165EF0(u8* a, u8* b);                                 // 0x80165EF0
u8*  Rend_BuildScreenGrid(s32 a);                                        // 0x80156AC0
void Rend_ApplyPendingMode(void);                                         // 0x80150014
void Rend_LoadIdentityMatrix(void);                                         // 0x80155D70
void fn_80154974(void);                                         // 0x80154974
void Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f);     // 0x801566E8: orthographic projection
void ShadowDepthTest_Disable(void);                                         // 0x801542DC
void Rend_NextDisplayList(void);                                         // 0x8014DE68
s32  DisplayList_BytesWritten(void* p);                                      // 0x8015BA30

extern u8  gLightFogSettings[];   // 0x8040D500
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
    fn_8015ECA8(gLightFogSettings);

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
    ColorRampFade_BuildTables(gLightFogSettings);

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
            case 0x11: FilmDustEffect(gFrameFx, rec); break;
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

extern "C" {

}  // extern "C"

// ---- View-volume test (View_TestSphere) ----

extern "C" {

}  // extern "C"
