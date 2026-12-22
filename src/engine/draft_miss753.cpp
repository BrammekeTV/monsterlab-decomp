// Renderer/engine leftovers: matrix-block reset, texel fetch, particle-record init, small accessors.
#include "types.h"

extern "C" {
extern u8  gRendMatrices[];        // 0x80400FF0 (renderer matrix block)

}

extern "C" {

// 0x80156A90
// Zeroes the first three floats of the renderer matrix block.
void fn_80156A90(void) {
    *(f32*)(gRendMatrices + 0x8) = 0.0f;
    *(f32*)(gRendMatrices + 0x4) = 0.0f;
    *(f32*)(gRendMatrices + 0x0) = 0.0f;
}

// 0x8015B82C
// Reads one texel from a GX-tiled image (u16 w @0, u16 h @2, u8 bpp @0xA, data ptr @0x18).
// Handles 32bpp (two 16-bit planes per 4x4 tile), 16bpp and 8bpp; out of range or 4bpp returns 0.
// The texels stay as the disc has them (big-endian GX data, the renderer decodes them on upload), so the
// 16-bit reads are byte-swapped on PC: a 32bpp texel comes back as 0xAARRGGBB as on the Wii. The
// Electro-Trace challenge builds its trace mask from these alpha bytes (ScrubImage_Init); read little-endian
// they were the red channel, the whole green line counted as transparent and any stroke won at once.
static inline u32 TexelBe16(const u8* p) { return ((u32)p[0] << 8) | p[1]; }
u32 Image_GetPixel(u8* img, s32 x, s32 y) {
    s32 w = *(u16*)(img + 0x0);
    s32 h = *(u16*)(img + 0x2);
    if (x < 0 || x >= w || y < 0 || y >= h) return 0;
    s32 bpp = *(u8*)(img + 0xA);
    s32 rowBytes = (w * bpp) / 8;
    if (bpp == 4) return 0;
    u8* data = *(u8**)(img + 0x18);
    if (bpp == 0x20) {
        u8* a = data + (((x / 4) + (y / 4) * (rowBytes / 16)) << 6) + (y % 4) * 8 + (x % 4) * 2;
        return (TexelBe16(a) << 16) + TexelBe16(a + 0x20);
    }
    s32 ppb = 8 / ((bpp >> 3) & 0x1F);
    s32 idx = (y / 4) * (((rowBytes / 8) * ppb) * 4) + (x / ppb) * (ppb * 4) + ((x % ppb) + (y % 4) * 8);
    if (bpp == 0x10) return TexelBe16(data + idx * 2);
    if (bpp == 8) return *(u8*)(data + idx);
    return 0;
}

}  // extern "C"
