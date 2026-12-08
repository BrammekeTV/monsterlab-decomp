// Draft miss373: GX index-list quad draw (0x80151E38), model matrix upload (0x80155724), in-place
// texture tile deswizzle (0x8015B19C) and the effect-parameter dispatcher (0x80160BD4).
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "engine/rend.h"
#include "../engine/rend_dl_inline.h"

extern "C" {

// Effect parameter initialisers: (manager, record, parameter block, link). Only dst (r4) and src (r5) are used.
void FrameFx_Flash_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80162D4C
void fn_80162FD0(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80162FD0
void fn_80163418(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80163418
void FrameFx_WaveGrid_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80163750
void fn_80163A14(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80163A14
void fn_8016481C(u8* mgr, u8* dst, u8* src, u8* link);   // 0x8016481C
void fn_80165320(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80165320
void FrameFx_Wobble_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80165D70
void FrameFx_RadialWave_Init(u8* mgr, u8* dst);   // 0x80166034
void fn_80166314(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80166314
void FrameFx_ColorBlend_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x801664C4
void FrameFx_ColorOverride_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80166B68
void fn_80166EB0(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80166EB0
void FrameFx_HeightSplat_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80168100
void FrameFx_HueCycle_Init(u8* mgr, u8* dst);   // 0x80168350
void FrameFx_ColorTint_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x801688D4
void FrameFx_Vignette_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x80168D1C
void FrameFx_Tint_Init(u8* mgr, u8* dst, u8* src, u8* link);   // 0x801691A8

extern f32 lbl_805FF2A8;   // 0x805FF2A8 (default float of the effect parameter block)
extern f32 lbl_805FF2AC;   // 0x805FF2AC (default float of the effect parameter block)
extern f32 lbl_805FF2B0;   // 0x805FF2B0 (default float of the effect parameter block)
extern f32 lbl_805FF2B4;   // 0x805FF2B4 (default float of the effect parameter block)
extern f32 lbl_805FF2B8;   // 0x805FF2B8 (default float of the effect parameter block)
extern f32 lbl_805FF2BC;   // 0x805FF2BC (default float of the effect parameter block)
extern f32 lbl_805FF2C0;   // 0x805FF2C0 (default float of the effect parameter block)
extern f32 lbl_805FF2C4;   // 0x805FF2C4 (default float of the effect parameter block)
extern f32 lbl_805FF2C8;   // 0x805FF2C8 (default float of the effect parameter block)
extern f32 lbl_805FF2CC;   // 0x805FF2CC (default float of the effect parameter block)
extern f32 lbl_805FF2D0;   // 0x805FF2D0 (default float of the effect parameter block)
extern f32 lbl_805FF2D4;   // 0x805FF2D4 (default float of the effect parameter block)
extern f32 lbl_805FF2D8;   // 0x805FF2D8 (default float of the effect parameter block)
extern f32 lbl_805FF2DC;   // 0x805FF2DC (default float of the effect parameter block)
extern f32 lbl_805FF2E0;   // 0x805FF2E0 (default float of the effect parameter block)
extern f32 lbl_805FF2E4;   // 0x805FF2E4 (default float of the effect parameter block)
extern f32 lbl_805FF2E8;   // 0x805FF2E8 (default float of the effect parameter block)
extern f32 lbl_805FF2EC;   // 0x805FF2EC (default float of the effect parameter block)
extern f32 lbl_805FF2F0;   // 0x805FF2F0 (default float of the effect parameter block)
extern f32 lbl_805FF2F4;   // 0x805FF2F4 (default float of the effect parameter block)
extern f32 lbl_805FF2F8;   // 0x805FF2F8 (default float of the effect parameter block)
extern f32 lbl_805FF2FC;   // 0x805FF2FC (default float of the effect parameter block)
extern f32 lbl_805FF300;   // 0x805FF300 (default float of the effect parameter block)
extern f32 lbl_805FF304;   // 0x805FF304 (default float of the effect parameter block)
extern f32 lbl_805FF308;   // 0x805FF308 (default float of the effect parameter block)
extern f32 lbl_805FF30C;   // 0x805FF30C (default float of the effect parameter block)
extern f32 lbl_805FF310;   // 0x805FF310 (default float of the effect parameter block)
extern f32 lbl_805FF314;   // 0x805FF314 (default float of the effect parameter block)
extern f32 lbl_805FF318;   // 0x805FF318 (default float of the effect parameter block)
extern f32 lbl_805FF31C;   // 0x805FF31C (default float of the effect parameter block)
extern f32 lbl_805FF320;   // 0x805FF320 (default float of the effect parameter block)
extern f32 lbl_805FF324;   // 0x805FF324 (default float of the effect parameter block)
extern f32 lbl_805FF328;   // 0x805FF328 (default float of the effect parameter block)
extern f32 lbl_805FF32C;   // 0x805FF32C (default float of the effect parameter block)
extern f32 lbl_805FF330;   // 0x805FF330 (default float of the effect parameter block)
extern f32 lbl_805FF334;   // 0x805FF334 (default float of the effect parameter block)
extern f32 lbl_805FF338;   // 0x805FF338 (default float of the effect parameter block)
extern f32 lbl_805FF33C;   // 0x805FF33C (default float of the effect parameter block)
extern f32 lbl_805FF340;   // 0x805FF340 (default float of the effect parameter block)
extern f32 lbl_805FF344;   // 0x805FF344 (default float of the effect parameter block)
extern f32 lbl_805FF348;   // 0x805FF348 (default float of the effect parameter block)
extern f32 lbl_805FF34C;   // 0x805FF34C (default float of the effect parameter block)
}

// Writes the quad index list: per quad four indices, each sent three times (n, n+1, n+3, n+2), the
// base advancing by 4. Indices are bytes or halfwords depending on the vertex count.
static void WriteQuadIndices(s32 n, bool wide) {
    u32 idx = 0;
    for (s32 i = 0; i < n; i++) {
        u32 order[4] = {idx, idx + 1, idx + 3, idx + 2};
        for (s32 k = 0; k < 4; k++) {
            for (s32 t = 0; t < 3; t++) {
                if (wide) GXWGFifo._u16 = (u16)order[k];
                else GXWGFifo._u8 = (u8)order[k];
            }
        }
        idx = wide ? (u16)(idx + 4) : (u8)(idx + 4);
    }
}

extern "C" {

// 0x80151E38
// Draws `quads` quads from the vertex array (0x18 bytes per vertex, 4 vertices per quad) as an
// indexed GX draw: points the CP array registers at the (flushed) vertex data, makes room in the
// display list, then writes the 0x80 draw command with the index list. Fewer than 0x40 quads use
// byte indices, otherwise halfword indices.
void fn_80151E38(s32 quads, void* verts) {
    u8* v = (u8*)verts;
    s32 vcount = quads << 2;
    fn_80142ED0(v, vcount * 0x18);
    XfHead(0, 0x1008);
    GXWGFifo._u32 = 0x11;
    Cp(0xA0, (u32)((uintptr_t)(v + 0xC) & 0x3FFFFFFF));
    Cp(0xA2, (u32)((uintptr_t)(v + 8) & 0x3FFFFFFF));
    Cp(0xA4, (u32)((uintptr_t)v & 0x3FFFFFFF));
    Cp(0xB0, 0x18);
    Cp(0xB2, 0x18);
    Cp(0xB4, 0x18);
    if (quads < 0x40) {
        Cp(0x50, 0x4400);
        Cp(0x60, 2);
        GXWGFifo._u8 = 0x48;
        EnsureDLRoom(quads * 0xC + 0x10C0);
    } else {
        Cp(0x50, 0x6600);
        Cp(0x60, 3);
        GXWGFifo._u8 = 0x48;
        EnsureDLRoom(quads * 0x18 + 0x10C0);
    }
    GXWGFifo._u8 = 0x80;
    GXWGFifo._u16 = (u16)vcount;
    WriteQuadIndices(quads, quads >= 0x40);
}

// 0x80160BD4
// Starts effect kind `a` (0..0x14) for a record: when the caller gave no parameter block, one with
// that kind's default values is built on the stack; then the kind's initialiser copies the block
// into the record (item). Kinds 7 and 10 always use the caller's block. Returns 0 for an unknown
// kind, else 1.
s32 fn_80160BD4(u8* mgr, s32 a, u8* item, void* c, u8* link) {
    u8* params = (u8*)c;
    u8 def[0x20];
    if ((u32)a > 0x14) return 0;
    switch (a) {
    case 0:
        if (params == NULL) {
            params = def;
            *(s32*)(def + 0x0) = 1;
            *(f32*)(def + 0x4) = lbl_805FF2A8;
            *(f32*)(def + 0x8) = lbl_805FF2AC;
        }
        FrameFx_Flash_Init(mgr, item, params, link);
        break;
    case 1:
        if (params == NULL) {
            params = def;
            *(s32*)(def + 0x0) = 2;
            *(f32*)(def + 0x4) = lbl_805FF2A8;
            *(f32*)(def + 0x8) = lbl_805FF2AC;
        }
        FrameFx_Flash_Init(mgr, item, params, link);
        break;
    case 2:
        if (params == NULL) {
            params = def;
            *(s32*)(def + 0x0) = 3;
            *(f32*)(def + 0x4) = lbl_805FF2B0;
            *(f32*)(def + 0x8) = lbl_805FF2B4;
        }
        FrameFx_Flash_Init(mgr, item, params, link);
        break;
    case 3:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2B8;
            *(f32*)(def + 0x4) = lbl_805FF2BC;
            *(f32*)(def + 0x8) = lbl_805FF2C0;
        }
        fn_80166314(mgr, item, params, link);
        break;
    case 4:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(f32*)(def + 0x4) = lbl_805FF2C8;
            *(f32*)(def + 0x8) = lbl_805FF2C8;
            *(f32*)(def + 0xC) = lbl_805FF2C8;
            *(f32*)(def + 0x10) = lbl_805FF2A8;
            *(f32*)(def + 0x14) = lbl_805FF2CC;
            *(f32*)(def + 0x18) = lbl_805FF2D0;
        }
        FrameFx_ColorTint_Init(mgr, item, params, link);
        break;
    case 5:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2D4;
            *(f32*)(def + 0x4) = lbl_805FF2D4;
            *(f32*)(def + 0x8) = lbl_805FF2D4;
            *(f32*)(def + 0xC) = lbl_805FF2C4;
            *(f32*)(def + 0x10) = lbl_805FF2D8;
            *(f32*)(def + 0x14) = lbl_805FF2D8;
            *(f32*)(def + 0x18) = lbl_805FF2D8;
            *(f32*)(def + 0x1C) = lbl_805FF2C4;
        }
        FrameFx_ColorBlend_Init(mgr, item, params, link);
        break;
    case 6:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(f32*)(def + 0x4) = lbl_805FF2DC;
            *(f32*)(def + 0x8) = lbl_805FF2E0;
            *(f32*)(def + 0xC) = lbl_805FF2C4;
            *(f32*)(def + 0x10) = lbl_805FF2E4;
            *(f32*)(def + 0x14) = lbl_805FF2E8;
            *(f32*)(def + 0x18) = lbl_805FF2EC;
            *(f32*)(def + 0x1C) = lbl_805FF2C4;
        }
        FrameFx_ColorBlend_Init(mgr, item, params, link);
        break;
    case 7:
        FrameFx_HueCycle_Init(mgr, item);
        break;
    case 8:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2F0;
            *(f32*)(def + 0x4) = lbl_805FF2F4;
            *(f32*)(def + 0x8) = lbl_805FF2F8;
        }
        FrameFx_WaveGrid_Init(mgr, item, params, link);
        break;
    case 9:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2A8;
            *(f32*)(def + 0x4) = lbl_805FF2A8;
            *(f32*)(def + 0x8) = lbl_805FF2C4;
        }
        FrameFx_HeightSplat_Init(mgr, item, params, link);
        break;
    case 10:
        FrameFx_RadialWave_Init(mgr, item);
        break;
    case 11:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2FC;
            *(f32*)(def + 0x4) = lbl_805FF300;
            *(f32*)(def + 0x8) = lbl_805FF304;
            *(f32*)(def + 0xC) = lbl_805FF2C8;
            *(f32*)(def + 0x10) = lbl_805FF2A8;
            *(s32*)(def + 0x14) = 0;
        }
        fn_80162FD0(mgr, item, params, link);
        break;
    case 12:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF308;
            *(f32*)(def + 0x4) = lbl_805FF2C4;
            *(f32*)(def + 0x8) = lbl_805FF30C;
            *(f32*)(def + 0xC) = lbl_805FF310;
            *(s32*)(def + 0x10) = 2;
        }
        fn_80163418(mgr, item, params, link);
        break;
    case 13:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF308;
            *(f32*)(def + 0x4) = lbl_805FF2A8;
            *(f32*)(def + 0x8) = lbl_805FF314;
            *(f32*)(def + 0xC) = lbl_805FF304;
            *(f32*)(def + 0x10) = lbl_805FF318;
            *(s32*)(def + 0x14) = 1;
        }
        FrameFx_Tint_Init(mgr, item, params, link);
        break;
    case 14:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2F0;
            *(f32*)(def + 0x4) = lbl_805FF2C4;
            *(f32*)(def + 0x8) = lbl_805FF318;
            *(f32*)(def + 0xC) = lbl_805FF31C;
            *(f32*)(def + 0x10) = lbl_805FF320;
            *(f32*)(def + 0x14) = lbl_805FF324;
            *(s32*)(def + 0x18) = 2;
        }
        FrameFx_Vignette_Init(mgr, item, params, link);
        break;
    case 15:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C0;
            *(f32*)(def + 0x4) = lbl_805FF2C4;
            *(f32*)(def + 0x8) = lbl_805FF328;
            *(f32*)(def + 0xC) = lbl_805FF328;
            *(f32*)(def + 0x10) = lbl_805FF328;
            *(f32*)(def + 0x14) = lbl_805FF328;
        }
        fn_80166EB0(mgr, item, params, link);
        break;
    case 16:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(f32*)(def + 0x4) = lbl_805FF32C;
            *(f32*)(def + 0x8) = lbl_805FF2C4;
            *(f32*)(def + 0xC) = lbl_805FF2C4;
            *(f32*)(def + 0x10) = lbl_805FF2C4;
            *(f32*)(def + 0x14) = lbl_805FF308;
        }
        fn_8016481C(mgr, item, params, link);
        break;
    case 17:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(s32*)(def + 0x4) = 30;
            *(f32*)(def + 0x8) = lbl_805FF330;
            *(f32*)(def + 0xC) = lbl_805FF32C;
        }
        fn_80163A14(mgr, item, params, link);
        break;
    case 18:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(f32*)(def + 0x4) = lbl_805FF2C0;
            *(f32*)(def + 0x8) = lbl_805FF334;
            *(f32*)(def + 0xC) = lbl_805FF32C;
        }
        FrameFx_Wobble_Init(mgr, item, params, link);
        break;
    case 19:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF2C4;
            *(f32*)(def + 0x4) = lbl_805FF338;
            *(f32*)(def + 0x8) = lbl_805FF308;
            *(f32*)(def + 0xC) = lbl_805FF2C4;
            *(f32*)(def + 0x10) = lbl_805FF2BC;
            *(f32*)(def + 0x14) = lbl_805FF33C;
        }
        fn_80165320(mgr, item, params, link);
        break;
    case 20:
        if (params == NULL) {
            params = def;
            *(f32*)(def + 0x0) = lbl_805FF340;
            *(f32*)(def + 0x4) = lbl_805FF2C4;
            *(f32*)(def + 0x8) = lbl_805FF344;
            *(f32*)(def + 0xC) = lbl_805FF2C4;
            *(f32*)(def + 0x10) = lbl_805FF348;
            *(f32*)(def + 0x14) = lbl_805FF34C;
            *(f32*)(def + 0x18) = lbl_805FF348;
            *(f32*)(def + 0x1C) = lbl_805FF2C4;
        }
        FrameFx_ColorOverride_Init(mgr, item, params, link);
        break;
    }
    return 1;
}

}  // extern "C"
