// Mixed helpers (0x8007xxxx - 0x8016xxxx): level object-table scans, MIDI/wavetable file loading,
// GX capture-layer rendering, and a few small record setups.
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {

void QuatFromAxisAngle(Quat* out, const Vec3* axis, f32 angle);         // 0x80145EE8

s32 Rend_EnableBlend(void);

void Rend_SetTex0Filter(s32 a, s32 b);                                         // 0x8014950C
void GX_ResendVertexDesc(void);                                                 // 0x80149594
void fn_8015846C(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u8 a11, u32 a12, u32 a13);                             // 0x8015846C
void Rend_EnsureDisplayListRoom(s32 extra);                                            // 0x80158BC4
void fn_80158C34(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12);                                     // 0x80158C34
void fn_80158C94(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13);                            // 0x80158C94
void fn_80158D58(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13, u32 a14, u32 a15);          // 0x80158D58
u32 fn_80158E64(s32 a3, s32 a4);                                        // 0x80158E64
void fn_80158E88(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10,
                 u32 a11, u32 a12, u32 a13);                            // 0x80158E88
void fn_80158F04(u32 a3, s32 a4, s32* tbl, s32 a6);                     // 0x80158F04
void fn_80158FBC(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8);       // 0x80158FBC
void fn_80158FF4(u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11);  // 0x80158FF4
void ScreenCapture_LoadImageSampler(u8* p, s32 a, s32 b);                                  // 0x80158228
void ScreenCapture_BuildVertexGrid(u8* a, u8* b, u8** outBuf, u8** outSize, f32 f1, f32 f2);  // 0x80158530
void fn_801584E8(u8* p, u32 idx);                                       // 0x801584E8
void fn_80158870(u8* p, s32 a4, s32 unused5, s32 unused6, s32 unused7, s32 a8, s32 a9, s32 a10);  // 0x80158870
u32 fn_80159058(void);                                                  // 0x80159058
u32 fn_80159084(s32 a3, u8* a4);                                        // 0x80159084
void GX_SendVertexDescOnce(void);                                                 // 0x801590A0
void Rend_DrawIndexed(u32 a, u32 b, s32 c, u32 d, u8* e);                      // 0x80152D84
void Rend_SetupFullscreenLayer(void);                                                 // 0x80159258
void Image_SetupTexture(u8* p, u32 a, s32 mode);                               // 0x801578D8
void Image_SetupTextureDoubleWidth(u8* p, u32 a, s32 mode);                               // 0x80157B28
void LightFogParams_Init(u8* p);                                                // 0x8015EB3C

extern s32 lbl_80348938[6];             // 0x80348938
extern u8 gTexAddressTable[];               // 0x80348950 (0x20-byte records, u32 at +0)
extern u8 lbl_80348A10[];               // 0x80348A10 (0x20-byte records, s32 at +0)
extern u32 gTexFormatTable[];                // 0x80348AD0

extern u8 gRenderTargetTables[];               // 0x80401C30
extern u8 gScreenGridPositions[];               // 0x80401C40
extern u8 gScreenGridColors[];               // 0x80403740
extern u8 lbl_8040AC50[];               // 0x8040AC50
extern u8 lbl_8040ACB0[];               // 0x8040ACB0
extern s32 gCachedTexImageAddr[8];             // 0x8040ADF0
extern s32 gCachedTlutIndex[8];             // 0x8040AE10
extern s32 gTextureLoadCounter;                // 0x805FB4B0
extern s32 lbl_805FB518;                // 0x805FB518
extern void* gDefaultLight;              // 0x805FB5DC

extern f32 lbl_805FF1BC;                // 0x805FF1BC
extern f32 lbl_805FF228;                // 0x805FF228
extern f32 lbl_805FF22C;                // 0x805FF22C
extern f32 lbl_805FF250;                // 0x805FF250
extern f32 lbl_805FF5E8;                // 0x805FF5E8 (0.0f)
extern f32 lbl_805FF604;                // 0x805FF604 (rotation angle)
}

// One BP register write (opcode 0x61 then the 32-bit word) through the write-gather pipe.
static void GxBpWrite(u32 value) {
    GXWGFifo._u8  = 0x61;
    GXWGFifo._u32 = value;
}

// Shared body of ScreenCapture_RenderLayers / ScreenCapture_RenderLayersMode: for each of the three capture layers that is enabled,
// programs the GX copy/texture registers and draws its 17 tile blocks.
static void RenderCaptureLayers(void) {
    Rend_SetupFullscreenLayer();
    u32 cfg = (*(u32*)gTexFormatTable);
    s32* enabled = (s32*)(gRenderTargetTables + 0x2410);
    u8* tblB = gRenderTargetTables + 0x7520;
    u8* tblA = gRenderTargetTables + 0x2420;
    u8* rec = gRenderTargetTables + 0x10000 - 0x6EC0;
    for (s32 i = 0; i < 3; i++) {
        if (*enabled != 0) {
            GxBpWrite(0xFE000FE0);
            GxBpWrite(0x410004A0);
            GxBpWrite(0xFE000001);
            GxBpWrite(0x41000001);
            GxBpWrite(0xFE000060);
            GxBpWrite(((u32)*(u8*)(rec + 0x12) << 5) | 0x80000000u);
            if ((u32)gCachedTexImageAddr[0] != *(u32*)(rec + 0x18) || gCachedTlutIndex[0] != 0) {
                u32 src = *(u32*)(rec + 0x18);
                u8 idx = *(u8*)(rec + 0x13);
                gTextureLoadCounter = gTextureLoadCounter + 1;
                gCachedTexImageAddr[0] = (s32)src;
                s32 second = *(s32*)(lbl_80348A10 + idx * 0x20);
                gCachedTlutIndex[0] = 0;
                GxBpWrite((((u32)*(u8*)(rec + 0xF) - 1) & 0xF) << 12 | 0x84000000u);
                GxBpWrite(((u32)*(u16*)(rec + 0x4) - 1) | (((u32)*(u16*)(rec + 0x6) - 1) << 10) |
                          ((u32)*(u8*)(rec + 0x10) << 20) | 0x88000000u);
                GxBpWrite((*(u32*)(gTexAddressTable + idx * 0x20) >> 5) | 0x8C0D0000u | 0x8000u);
                if (second >= 0) {
                    GxBpWrite(((u32)second >> 5) | 0x900D0000u | 0x8000u);
                } else {
                    GxBpWrite(0x90000000u);
                }
                GxBpWrite(((*(u32*)(rec + 0x18) >> 5) & 0xFFFFFF) | 0x94000000u);
                if (*(u8*)(rec + 0xD) != 0) {
                    u32 f = (cfg >> 9) & 0x3FF;
                    GxBpWrite(((f | 0x98000000u) & ~0x3FC00u) | (((u32)*(u8*)(rec + 0x11) << 10) & 0x3FC00u));
                    GxBpWrite(0xFEFFFF00u);
                    GxBpWrite(0x0F000000u);
                    GxBpWrite(((*(u32*)(rec + 0x1C) >> 5) & 0xFFFFFF) | 0x64000000u);
                    GxBpWrite(((f | 0x65000000u) & ~0x1FC00u) |
                              ((((s32)*(u8*)(rec + 0xD) >> 1) << 10) & 0x1FC00u));
                    GxBpWrite(0xFEFFFF00u);
                    GxBpWrite(0x0F000000u);
                }
            }
            GxBpWrite(((u32)*(u16*)(rec + 0x4) - 1) | 0x30000000u);
            GxBpWrite(((u32)*(u16*)(rec + 0x6) - 1) | 0x31000000u);
            u8* buf;
            s32 bufSize;
            ScreenCapture_BuildVertexGrid(tblA, tblB, &buf, (u8**)(&bufSize),
                        (f32)*(u16*)(rec + 0x0) / (f32)*(u16*)(rec + 0x4),
                        (f32)*(u16*)(rec + 0x2) / (f32)*(u16*)(rec + 0x6));
            for (s32 k = 0; k < 0x11; k++) {
                Rend_DrawIndexed(0x98, 0x40, bufSize, 0x40, buf + k * 0x300);
            }
            GxBpWrite(0xFE000001);
            GxBpWrite(0x41000000);
        }
        rec += 0x20;
        tblB += 0x900;
        tblA += 0x1B00;
        enabled += 1;
    }
}

extern "C" {

// 0x801588D8
// Sets up the GX state for the screen-capture pass (BP register writes), copies the capture regions
// for both buffers, and finishes with the display-list flush calls.
void ScreenCapture_SetupGX(void) {
    u8* buf;
    s32 bufSize;
    s32 tbl[6];

    Rend_EnsureDisplayListRoom(0x7800);
    Rend_SetTex0Filter(0, 0);
    // The original passes &lbl_805FB598 as r3 to the fn_80158xxx BP helpers; they ignore it.
    fn_8015846C(0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    fn_80158C34(0, 0, 0, 1, 1, 0, 0, 0, 0, 7);
    fn_80158C94(0, 0, 0xF, 8, 0xA, 0xF, 0, 0, 0, 1, 0);
    fn_80158D58(0, 0, 7, 7, 7, 5, 0, 0, 0, 1, 0, 0, 0);
    fn_80158E64(0, 1);
    fn_80158E88(0, 0, 0, 0, 0, 1, 6, 6, 0, 0, 0);
    for (s32 i = 0; i < 6; i++) tbl[i] = lbl_80348938[i];
    fn_80158F04(0, 0, tbl, 1);
    fn_80158FBC(0, 0, 0, 0, 0, 0);
    fn_80158FF4(0, 0, 0, 0, 0, 0, 0, 0, 0);
    ScreenCapture_BuildVertexGrid(gScreenGridPositions, gScreenGridColors, &buf, (u8**)(&bufSize), lbl_805FF1BC, lbl_805FF1BC);
    s32 flip = lbl_805FB518 & 1;
    ScreenCapture_LoadImageSampler(lbl_8040AC50, 0, 0);
    fn_801584E8(lbl_8040AC50, 0);
    u8* alt = lbl_8040ACB0 + flip * 0x60;
    ScreenCapture_LoadImageSampler(alt, 1, 1);
    fn_80158870(buf, bufSize, 0, 0, 0, 0, 0, 0);
    Rend_EnableBlend();
    fn_80159058();
    ScreenCapture_LoadImageSampler(lbl_8040AC50 + 0x20, 0, 0);
    fn_801584E8(lbl_8040AC50 + 0x20, 0);
    ScreenCapture_LoadImageSampler(alt + 0x20, 1, 1);
    fn_80158870(buf, bufSize, 0, 0, 0, 0, 0, 0);
    ScreenCapture_LoadImageSampler(lbl_8040AC50 + 0x40, 0, 0);
    fn_801584E8(lbl_8040AC50 + 0x40, 0);
    ScreenCapture_LoadImageSampler(alt + 0x40, 1, 1);
    fn_80158870(buf, bufSize, 0, 0, 0, 0, 0, 0);
    fn_80158E64(0, 0);
    fn_80159084(0, 0);
    GX_ResendVertexDesc();
    GX_SendVertexDescOnce();
}

// 0x801598AC
// Renders the three capture layers, then finishes the three header blocks and the blur block with mode 0.
void ScreenCapture_RenderLayers(void) {
    RenderCaptureLayers();
    Image_SetupTexture(gRenderTargetTables + 0x10000 - 0x6FE0, 0x30008, 0);
    u8* hdr = gRenderTargetTables + 0x10000 - 0x6FE0;
    Image_SetupTexture(hdr + 0x20, 0x30018, 0);
    Image_SetupTexture(hdr + 0x40, 0x30028, 0);
    Image_SetupTextureDoubleWidth(gRenderTargetTables + 0x10000 - 0x6EC0, 0x10060, 0);
}

// 0x80159C60
// Same as ScreenCapture_RenderLayers but the finishing blocks use mode 1 when flag != 0, else 2.
void ScreenCapture_RenderLayersMode(s32 flag) {
    RenderCaptureLayers();
    s32 mode = flag != 0 ? 1 : 2;
    Image_SetupTexture(gRenderTargetTables + 0x10000 - 0x6FE0, 0x30008, mode);
    u8* hdr = gRenderTargetTables + 0x10000 - 0x6FE0;
    Image_SetupTexture(hdr + 0x20, 0x30018, mode);
    Image_SetupTexture(hdr + 0x40, 0x30028, mode);
    Image_SetupTextureDoubleWidth(gRenderTargetTables + 0x10000 - 0x6EC0, 0x10060, mode);
}

// 0x801601DC
// Initialises a camera/light record: copies the 10 floats at +0x78 to +0x118, the bytes at +0/+1 and 29
// floats at +4..+0x74 to +0xA0/+0xA1/+0xA4.., and sets the default state fields.
void fn_801601DC(u8* p) {
    LightFogParams_Init(p);
    for (s32 i = 0; i < 10; i++) {
        *(f32*)(p + 0x118 + i * 4) = *(f32*)(p + 0x78 + i * 4);
    }
    *(u8*)(p + 0xA0) = *(u8*)(p + 0x0);
    *(u8*)(p + 0xA1) = *(u8*)(p + 0x1);
    for (s32 i = 0; i < 29; i++) {
        *(f32*)(p + 0xA4 + i * 4) = *(f32*)(p + 0x4 + i * 4);
    }
    *(f32*)(p + 0x14C) = lbl_805FF228;
    *(f32*)(p + 0x150) = lbl_805FF228;
    *(s32*)(p + 0x140) = 1;
    *(f32*)(p + 0x154) = lbl_805FF250;
    *(s32*)(p + 0x144) = 0;
    *(f32*)(p + 0x158) = lbl_805FF22C;
}

// 0x8016DDAC
// Rotates the vector at +0x18 by the quaternion built from the axis at +0/+4/+8 (angle lbl_805FF604) and
// writes the result into the X/Y/Z fields at +0x38/+0x3C/+0x40 of the object at gDefaultLight.
void fn_8016DDAC(u8* p) {
    Vec3 axis;
    Quat q;
    f32 vx = *(f32*)(p + 0x18);
    f32 vy = *(f32*)(p + 0x1C);
    f32 vz = *(f32*)(p + 0x20);
    axis.x = *(f32*)(p + 0x0);
    axis.y = *(f32*)(p + 0x4);
    axis.z = *(f32*)(p + 0x8);
    QuatFromAxisAngle(&q, &axis, lbl_805FF604);
    f32 z0 = lbl_805FF5E8;
    f32 nx = -q.x;
    f32 nz = -q.z;
    f32 ny = -q.y;
    // t = q * (0, v)
    f32 tx = ((q.y * vz) + ((q.w * vx) + (q.x * z0))) - (q.z * vy);
    f32 tw = (((q.w * z0) - (q.x * vx)) - (q.y * vy)) - (q.z * vz);
    f32 ty = (q.z * vx) + ((q.y * z0) + ((q.w * vy) - (q.x * vz)));
    f32 tz = (q.z * z0) + (((q.w * vz) + (q.x * vy)) - (q.y * vx));
    // r = t * conj(q)
    f32 rx = ((ty * nz) + ((tw * nx) + (tx * q.w))) - (tz * ny);
    f32 ry = (tz * nx) + ((ty * q.w) + ((tw * ny) - (tx * nz)));
    f32 rz = (tz * q.w) + (((tw * nz) + (tx * ny)) - (ty * nx));
    *(f32*)((u8*)gDefaultLight + 0x38) = rx;
    *(f32*)((u8*)gDefaultLight + 0x3C) = ry;
    *(f32*)((u8*)gDefaultLight + 0x40) = rz;
}

}  // extern "C"
