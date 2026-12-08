// Segment-vs-triangle sweep, voice fade setup, texture buffer sizing, and a 2D GX state setup.
#include "types.h"
#include "game/fp_convert.h"
#include <math.h>

extern "C" {
void   DCFlushRange(void* addr, u32 size);

u8     SCGetAspectRatio(void);                                     // 0x8026A9D8: 1 = 16:9
void   fn_802050B0(void* tmp, s32 n, s32 size);                    // 0x802050B0
void   fn_80205134(u8* buf, void* tmp, s32 size, s32 a, s32 b);    // 0x80205134
void   PSMTXIdentity(f32* mtx);                                      // 0x80248050
void   C_MTXOrtho(f32* mtx, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);  // 0x8024849C
void   GXSetVtxDesc(s32 a, s32 b);                                  // 0x8024A3A4
void   GXClearVtxDesc(void);                                          // 0x8024A7E4
void   GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);            // 0x8024A818
void   GXSetNumTexGens(s32 a);                                         // 0x8024AE74
void   GXSetCullMode(s32 a);                                         // 0x8024BB64
void   GXSetNumChans(s32 a);                                         // 0x8024C2F0
void   GXInitTexObj(u8* obj, void* image, s32 w, s32 h, s32 fmt, s32 wrapS, s32 wrapT, s32 mip);  // 0x8024C3B8
void   GXInitTexObjLOD(u8* obj, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f, f32 g, f32 h);  // 0x8024C60C
void   GXSetTevOp(s32 a, s32 b);                                  // 0x8024D508
void   GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);                    // 0x8024DA08
void   GXSetNumTevStages(s32 a);                                         // 0x8024DB64
void   GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);                    // 0x8024DED8
void   GXSetZMode(s32 a, s32 b, s32 c);                           // 0x8024DF80
void   GXSetProjection(f32* mtx, s32 a);                               // 0x8024E1D0
void   GXLoadPosMtxImm(f32* mtx, s32 a);                               // 0x8024E280
void   GXSetCurrentMtx(s32 a);                                         // 0x8024E328

}

// Smallest power of two above v (v is not a power of two here): 1 << (32 - cntlzw(v)).
static u32 NextPow2(u32 v) {
    u32 bits = 0;
    while (v) {
        v >>= 1;
        bits++;
    }
    return 1u << bits;
}

extern "C" {

// 0x80205208
// Builds a 4-row texture in buf from n bits: width = n/8 rounded to 4 and then up to a power of
// two. Returns the flushed byte count (width * 8 rounded to 0x80).
s32 fn_80205208(u8* buf, u8* texObj, s32* outWidth, s32* outHeight, s32 n) {
    u8 tmp[0x800];
    u32 width = (((u32)n >> 3) + 3) & 0xFFFFFFFCu;
    if (width & (width - 1)) {
        width = NextPow2(width);
    }
    *outWidth = (s32)width;
    *outHeight = 4;
    u32 bytes = ((width * 8) + 0x7F) & 0xFFFFFF80u;
    fn_802050B0(tmp, n, (s32)width);
    fn_80205134(buf, tmp, (s32)width, 4, 2);
    DCFlushRange(buf, bytes);
    GXInitTexObj(texObj, buf, (s32)(u16)width, 4, 3, 1, 1, 0);
    GXInitTexObjLOD(texObj, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    return (s32)bytes;
}

// 0x80205310
// Computes plane sizes/offsets (all rounded to 0x80) of a video frame descriptor: luma and two
// chroma planes, and the total size of the two power-of-two row buffers.
void fn_80205310(u8* p, s32* arg1, s32* arg2, s32* arg3, s32* arg4, s32* arg5, u32* arg6, s32* arg7) {
    u32 a = (*(s32*)(p + 0x18) != 0) ? *(u32*)(p + 0x4) : 0;
    u32 b = (*(s32*)(p + 0x3C) != 0) ? *(u32*)(p + 0x4) : 0;
    u32 c = (*(s32*)(p + 0x24) != 0) ? *(u32*)(p + 0xC) : 0;
    s32 height = *(s32*)(p + 0x8);
    u32 w0 = (((u32)*(s32*)(p + 0x4) >> 3) + 3) & 0xFFFFFFFCu;
    s32 stride = *(s32*)(p + 0x10);
    u32 planeA = ((a * height) + 0x7F) & 0xFFFFFF80u;
    u32 planeC = ((c * stride) + 0x7F) & 0xFFFFFF80u;
    u32 planeB = ((b * height) + 0x7F) & 0xFFFFFF80u;
    if (w0 & (w0 - 1)) {
        w0 = NextPow2(w0);
    }
    u32 w1 = (((u32)*(s32*)(p + 0xC) >> 3) + 3) & 0xFFFFFFFCu;
    if (w1 & (w1 - 1)) {
        w1 = NextPow2(w1);
    }
    u32 ab = planeA + planeB;
    *arg5 = (s32)((((w0 * 8) + 0x7F) & 0xFFFFFF80u) + (((w1 * 8) + 0x7F) & 0xFFFFFF80u));
    *arg3 = (s32)planeA;
    *arg1 = (s32)ab;
    *arg2 = (s32)(planeC + ab);
    *arg4 = (s32)(ab + planeC * 2);
    *arg6 = a | b;
    *arg7 = (s32)c;
}

// 0x8020574C
// Sets up GX for 2D drawing: one texgen/channel, replace TEV, no culling, identity modelview,
// and a 640x480 orthographic projection (same for 4:3 and 16:9).
void fn_8020574C(void) {
    f32 mv[12];
    f32 proj[16];

    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetZMode(1, 3, 1);
    GXSetCurrentMtx(3);
    PSMTXIdentity(mv);
    GXLoadPosMtxImm(mv, 3);
    GXSetCullMode(0);
    if (SCGetAspectRatio() == 1) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 500.0f);
    } else {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 500.0f);
    }
    GXSetProjection(proj, 1);
}

}  // extern "C"
