// Renderer functions the boot path needs before the first frame: the orthographic projection
// and the image-header set-up used for render targets.
// Original: 0x801499F8, 0x801566E8 (auto_03_801467F8_text.s, auto_03_80156AAC_text.s)
#include "types.h"
#include "revolution.h"

extern "C" {
void GX_SendFogRange(void);                 // 0x80151264: re-sends the fog registers
void Image_AllocData(u8* p, s32 a);         // 0x8015A5A4: derives sizes of an image header and allocates its data

extern f32 gRendProjection[6];             // 0x80401030: projection as GX takes it (6 values)
extern f32 gRendProjectionNear;                // 0x805F9220: projection near
extern f32 gRendProjectionFar;                // 0x805F9224: projection far
extern u8  gRendProjectionIsPerspective;                // 0x805F9230: cleared when the projection changes
extern s32 gProjectionType;                // 0x805FB4B8: projection type (1 = orthographic)
extern u8  gFogEnabled;                // 0x805FB524: fog enabled
}

// 0x801567CC
// Perspective projection from the half extents at distance 1 (x, y) and the near/far distances.
extern "C" void Rend_SetPerspectiveProjection(f32 halfX, f32 halfY, f32 n, f32 f) {
    gRendProjectionNear = n;
    gRendProjectionFar = f;
    gRendProjectionIsPerspective = 1;
    gRendProjection[0] = 1.0f / halfX;
    gRendProjection[1] = 0.0f;
    gRendProjection[2] = 1.0f / halfY;
    gRendProjection[3] = 0.0f;
    gProjectionType = 0;
    gRendProjection[4] = (2.0f * n) / (n - f);
    gRendProjection[5] = (f * n) / (n - f);

    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 6;
    GXWGFifo._u16 = 0x1020;
    for (int i = 0; i < 6; i++) GXWGFifo._f32 = gRendProjection[i];
    GXWGFifo._u32 = 0;

    if (gFogEnabled) GX_SendFogRange();
}

// 0x801499F8
// Fills in an image header: size, pixel format, bits per pixel, and for palette formats the
// palette size and its entry width, then lets Image_AllocData allocate the pixels.
extern "C" s32 Image_InitHeader(u8* target, s32 w, s32 h, s32 fmt, s32 a, s32 b, const char* name) {
    target[0xB] = 0;
    target[8] = (u8)b;
    target[9] = (u8)fmt;

    u8 bitsPerPixel;
    switch ((u32)fmt) {
    case 4: case 8: case 11: case 14: case 15:
        bitsPerPixel = 4;
        break;
    case 5: case 9: case 10: case 12: case 13: case 16: case 17:
        bitsPerPixel = 8;
        break;
    case 0: case 1: case 2: case 18: case 19: case 20: case 21: case 23:
        bitsPerPixel = 16;
        break;
    case 3: case 22: case 24:
        bitsPerPixel = 32;
        break;
    default:   // 6, 7 and anything above 24
        bitsPerPixel = 0;
        break;
    }
    target[0xA] = bitsPerPixel;
    target[0xC] = (u8)a;

    s32 paletteEntries;
    switch (fmt) {
    case 4:   paletteEntries = 0x10;  break;
    case 5:   paletteEntries = 0x100; break;
    case 11:  paletteEntries = 0x10;  break;
    case 12:  paletteEntries = 0x20;  break;
    case 13:  paletteEntries = 8;     break;
    default:  paletteEntries = 0;     break;
    }
    target[0xD] = (u8)(paletteEntries >> 3);

    u8 paletteBits = 0;
    if (((paletteEntries >> 3) & 0xFF) != 0) {
        if (a == 3)                paletteBits = 0x20;
        else if (a >= 0 && a < 9)  paletteBits = 0x10;
        else                       paletteBits = 0;
    }
    *(u16*)(target + 0) = (u16)w;
    target[0xE] = paletteBits;
    *(u16*)(target + 2) = (u16)h;

    Image_AllocData(target, (s32)(uintptr_t)name);   // lint:ok 32-bit build
    target[0xB] |= 1;
    return 0;   // the original returns nothing useful (r3 is left over from the call)
}

// 0x801566E8
// Orthographic projection: stores it and sends it to GX (XF registers 0x1020-0x1026).
extern "C" void Rend_SetOrthoProjection(f32 l, f32 r, f32 b, f32 t, f32 n, f32 f) {
    f32 farZ = f * 1.0000153f;
    gRendProjectionIsPerspective = 0;
    gRendProjectionNear = n;
    gRendProjectionFar = farZ;
    gProjectionType = 1;
    gRendProjection[0] = 2.0f / (r - l);
    gRendProjection[2] = 2.0f / (t - b);
    gRendProjection[1] = -(r + l) / (r - l);
    gRendProjection[3] = -(t + b) / (t - b);
    gRendProjection[4] = 1.0f / (n - farZ);
    gRendProjection[5] = farZ / (n - farZ);

    GXWGFifo._u8 = 0x10;
    GXWGFifo._u16 = 6;
    GXWGFifo._u16 = 0x1020;
    for (int i = 0; i < 6; i++) GXWGFifo._f32 = gRendProjection[i];
    GXWGFifo._u32 = 1;

    if (gFogEnabled) GX_SendFogRange();
}

extern "C" {
void Image_ComputeSize(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH);  // 0x8014ACCC
s32  Rend_GetScratchBufferSize(void);                 // 0x80142EE0: size of the renderer's scratch buffer
void* Rend_GetScratchBuffer(void);                // 0x80142ED4: the renderer's scratch buffer
}
#include <string.h>
#include "engine/engine.h"
#include "engine/rend.h"

// 0x8015AB70
// Rearranges one mip level of an image from rows into the tiles GX textures are stored in,
// in place (through a scratch buffer of one row of tiles): 4x4 pixels for 32- and 16-bit
// formats, 8x4 for 8-bit, 8x8 for 4-bit. A 32-bit tile holds its 16 first halves, then its 16
// second halves. Nothing is done for format 8.
extern "C" void Image_RowsToTiles(u8* image, s32 level) {
    if (image[9] == 8) {
        return;
    }
    s32 w = *(u16*)(image + 4);
    s32 h = *(u16*)(image + 6);
    u8* data = *(u8**)(image + 0x18);
    s32 size, stride, outW, outH;
    for (;;) {
        Image_ComputeSize(4, image[9], w, h, &size, &stride, &outW, &outH);
        if (--level < 0) {
            break;
        }
        w >>= 1;
        h >>= 1;
        data += size;
    }

    s32 bpp = image[0xA];
    s32 rowsPerTile = (bpp == 4) ? 8 : 4;
    s32 unit;                           // bytes of one tile row
    if (bpp == 0x20) {
        unit = 0x10;
    } else if (bpp == 0x10 || bpp == 8) {
        unit = 8;
    } else if (bpp == 4) {
        unit = 4;
    } else {
        return;
    }

    s32 chunk = stride * rowsPerTile;   // one row of tiles
    u8* tmp;
    if (chunk > Rend_GetScratchBufferSize()) {
        tmp = (u8*)gRendMem->allocTemp((u32)chunk);
    } else {
        tmp = (u8*)Rend_GetScratchBuffer();
    }

    s32 tilesAcross = stride / unit;    // stride >> 4, >> 3, >> 2
    for (s32 ty = outH / rowsPerTile; ty > 0; ty--) {
        u8* out = tmp;
        for (s32 tx = 0; tx < tilesAcross; tx++) {
            for (s32 r = 0; r < rowsPerTile; r++) {
                const u8* src = data + r * stride + tx * unit;
                if (bpp == 0x20) {
                    const u16* s = (const u16*)src;
                    u16* d = (u16*)(out + r * 8);
                    for (s32 k = 0; k < 4; k++) {
                        d[k] = s[k * 2];
                        d[k + 0x10] = s[k * 2 + 1];
                    }
                } else {
                    memcpy(out + r * unit, src, (u32)unit);
                }
            }
            out += (bpp == 0x20) ? 0x40 : unit * rowsPerTile;
        }
        memcpy(data, tmp, (u32)chunk);
        data += chunk;
    }

    if (chunk > Rend_GetScratchBufferSize()) {
        gRendMem->freeAny(tmp);
    }
}
