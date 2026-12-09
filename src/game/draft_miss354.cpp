// Drafts miss354: network/movie setup (0x801F2EE4), audio stream refill and voice start
// (0x80201BD4, 0x80203ABC), a textured quad draw (0x802044C0), audio-mixer buffer setup
// (0x80205454), listener pan/volume helpers (0x802095B0, 0x8020B1E0) and the battle AI action
// pick (0x8020E04C).
#include <math.h>
#include "game/fp_convert.h"
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {

void* EntityHandle_Resolve(void* anim, s32 a);                           // 0x801B7198

void  SoundVoice_SetVolumeRamp(u8* obj, f32 a, f32 b, f32 c, f32 d);         // 0x80200494 (args in f1..f4, none in r4)

void  fn_80208D00(u8* obj, void* a, void* b);                   // 0x80208D00

void  PSMTXIdentity(f32* mtx);                                    // 0x80248050
void  PSMTXScale(f32* mtx, f32 x, f32 y, f32 z);               // 0x80248420
void  C_MTXOrtho(f32* mtx, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);  // 0x8024849C
void  GXSetVtxDesc(s32 a, s32 b);                                // 0x8024A3A4
void  GXClearVtxDesc(void);                                        // 0x8024A7E4
void  GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);           // 0x8024A818
void  GXSetTexCoordGen2(s32 coord, s32 func, s32 src, s32 mtx, s32 normalize, s32 postMtx);  // 0x8024AC4C
void  GXSetNumTexGens(s32 a);                                       // 0x8024AE74
void  GXBegin(s32 a, s32 b, s32 c);                         // 0x8024B974
void  GXSetCullMode(s32 a);                                       // 0x8024BB64
void  GXSetChanAmbColor(s32 chan, u8* color);                         // 0x8024C140
void  GXSetNumChans(s32 a);                                       // 0x8024C2F0
void  GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);  // 0x8024C314

void  GXInitTexObjCI(u8* obj, void* image, s32 w, s32 h, s32 fmt, s32 wrapS, s32 wrapT, s32 mip, s32 extra);  // 0x8024C5C4

void  GXInitTexObjFilter(u8* obj, s32 a, s32 b);                       // 0x8024C72C
void  GXLoadTexObj(u8* obj, s32 id);                             // 0x8024C91C
void  GXInitTlutObj(u8* obj, void* lut, s32 fmt, s32 n);          // 0x8024C970
void  fn_8024C998(u8* obj, s32 id);                             // 0x8024C998
void  GXSetTevOp(s32 a, s32 b);                                // 0x8024D508
void  GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);                  // 0x8024DA08
void  GXSetNumTevStages(s32 a);                                       // 0x8024DB64
void  GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);                  // 0x8024DED8
void  GXSetZMode(s32 a, s32 b, s32 c);                         // 0x8024DF80
void  GXSetProjection(f32* mtx, s32 a);                             // 0x8024E1D0
void  GXLoadPosMtxImm(f32* mtx, s32 a);                             // 0x8024E280
void  GXSetCurrentMtx(s32 a);                                       // 0x8024E328
void  fn_8024E348(f32* mtx, s32 id, s32 type);                  // 0x8024E348

extern f32  gCameraAngleOverride;           // 0x805F9968 (camera angle override, 90.0 = unset)

extern u8   lbl_805FBA9C;           // 0x805FBA9C

extern u8   lbl_80600418;           // 0x80600418 (quad colour, red)
extern u8   lbl_80600419;           // 0x80600419 (quad colour, green)
extern u8   lbl_8060041A;           // 0x8060041A (quad colour, blue)
extern u8   lbl_8060041B;           // 0x8060041B (quad colour, alpha)

// 0x802044C0
// Draws a textured, vertex-coloured quad in screen space: x0/x1/y0/y1 are the corners,
// u0/u1/v0/v1 the texture coordinates, color is packed with the red byte lowest.
void fn_802044C0(u8* tex, u32 color, f32 x0, f32 x1, f32 y0, f32 y1, f32 u0, f32 u1, f32 v0, f32 v1) {
    f32 view[12];
    f32 proj[16];
    f32 scale[12];
    u8 tlut[0x10];
    u8 texObj[0x20];
    u8 ambient[4];

    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxAttrFmt(4, 0xD, 1, 4, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    ambient[0] = lbl_80600418;
    ambient[1] = lbl_80600419;
    ambient[2] = lbl_8060041A;
    ambient[3] = lbl_8060041B;
    GXSetChanAmbColor(0, ambient);
    GXSetChanCtrl(0, 1, 0, 1, 1, 2, 1);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(0);
    GXSetCurrentMtx(3);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 3);
    C_MTXOrtho(proj, 1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 500.0f);
    GXSetProjection(proj, 1);
    GXInitTlutObj(tlut, *(void**)(tex + 0x1C), *(u8*)(tex + 0x11), 0x10);
    fn_8024C998(tlut, 0);
    GXInitTexObjCI(texObj, *(void**)(tex + 0x18), *(u16*)(tex + 0x0), *(u16*)(tex + 0x2), *(u8*)(tex + 0x10), 0, 0, 0, 0);
    GXLoadTexObj(texObj, 0);
    GXInitTexObjFilter(texObj, 0, 0);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    fn_8024E348(scale, 0x1E, 1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetBlendMode(1, 4, 5, 0);
    GXBegin(0x80, 4, 4);
    u8 c0 = (u8)color;
    u8 c1 = (u8)(color >> 8);
    u8 c2 = (u8)(color >> 16);
    GXWGFifo._f32 = x0;
    GXWGFifo._f32 = y0;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u0;
    GXWGFifo._f32 = v0;
    GXWGFifo._f32 = x1;
    GXWGFifo._f32 = y0;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u1;
    GXWGFifo._f32 = v0;
    GXWGFifo._f32 = x1;
    GXWGFifo._f32 = y1;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u1;
    GXWGFifo._f32 = v1;
    GXWGFifo._f32 = x0;
    GXWGFifo._f32 = y1;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u0;
    GXWGFifo._f32 = v1;
}

// 0x802095B0
// Computes the camera-relative orientation for a listener slot of type 1/4..7 (sets the two
// output scales and calls SoundVoice_SetVolumeRamp with the angle) or fetches a position for type 3.
// Returns 1 if an argument or lookup is missing, else 0.
s32 fn_802095B0(u8* arg0, void* arg1, void* arg2, void* arg3) {
    f32* outA = (f32*)arg1;
    f32* outB = (f32*)arg2;
    s32 sp8;

    if (arg0 == NULL || arg1 == NULL || arg2 == NULL || arg3 == NULL) {
        return 1;
    }
    s32 type = *(s32*)(arg0 + 0x10);
    if (type == 1 || (u32)(type - 4) <= 3U) {
        f32 angle = 0.0f;
        if (gCameraAngleOverride != 90.0f) {
            angle = gCameraAngleOverride;
        } else {
            switch (lbl_805FBA9C) {
            case 1:
                angle = 45.0f;
                break;
            case 2:
                angle = 60.0f;
                break;
            }
        }
        switch (type) {
        case 1:
            *outA = 0.5f;
            *outB = 0.5f;
            break;
        case 4:
        case 6:
            SoundVoice_SetVolumeRamp(arg0, 0.017453292f * -angle, 0.0f, 1.0f, 0.0f);
            *outA = 1.0f;
            *outB = 0.0f;
            break;
        case 5:
        case 7:
            if (lbl_805FBA9C == 0) {
                SoundVoice_SetVolumeRamp(arg0, 0.017453292f * angle, 0.0f, 10000.0f, 0.0f);
            } else {
                SoundVoice_SetVolumeRamp(arg0, 0.017453292f * angle, 0.0f, 1.0f, 0.0f);
            }
            *outA = 0.0f;
            *outB = 1.0f;
            break;
        }
    } else {
        if (type == 3) {
            sp8 = *(s32*)(arg0 + 0x44);
            u8* anim = (u8*)EntityHandle_Resolve(&sp8, 0);
            if (anim == NULL) return 1;
            f32* pos = *(f32**)(anim + 0x4);
            if (pos == NULL) return 1;
            *(f32*)(arg0 + 0x18) = pos[0];
            *(f32*)(arg0 + 0x1C) = pos[1];
            *(f32*)(arg0 + 0x20) = pos[2];
        }
        if ((u32)(*(s32*)(arg0 + 0x10) - 2) <= 1U) {
            fn_80208D00(arg0, arg1, arg2);
        }
    }
    return 0;
}

}  // extern "C"
