// Missing functions batch 424: draw-list sprite/light submit (Sg_SubmitLight) and the per-frame
// GX state refresh with zone resource preload (fn_80009BE0).
#include "types.h"
#include "revolution.h"
#include "engine/math.h"

extern "C" {
void   Ribbon_Render(u8* res);                                     // 0x8010AA0C
void   Rend_SetModelMatrix(u8* m);                                       // 0x80155724
void   fn_801C849C(u8* mgr, u8* item);                           // 0x801C849C
u8*    Camera_GetViewMatrix(void);                                        // 0x801D5850
void   UIRender_SetMatrix(void* unused, f32* src);                      // 0x801D679C

BOOL   ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

extern u8  gScriptCtx[];         // 0x803C4298
extern u8  gCamera[];         // 0x8047C640
extern u8  gParticleEffectMgr[];         // 0x8047C760 (effect manager)
extern u8  gGXShadowFlags;           // 0x805FB50C (GX shadow flags byte)
extern u8  gGame[];                // 0x803B53A0
extern u8  gWorldState[];          // 0x803E6D00
}
extern "C++" s32 gZoneResourceSize;   // 0x805FB94C

extern "C" {

// 0x80009BE0
// Per-frame refresh: resets the camera matrix, queues the GX line/fog state when the shadow flag
// asks for it, preloads every loaded zone's resources, then releases the held effect.
// The original is an inlined helper called with idx = -1, so its other branches (effect
// spawn/update, plus a GX block that the entry jump skips) are statically dead and omitted.
void fn_80009BE0(void) {
    f32 mtx[12] = { 1.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 1.0f,  0.0f, 0.0f, 0.0f };
    UIRender_SetMatrix(gCamera, mtx);
    Vec3 axis = QuatGetAxisY((const Quat*)(*(u8**)(*(u8**)(gScriptCtx + 0x4) + 0x4) + 0xC));
    (void)axis;
    Rend_SetModelMatrix(Camera_GetViewMatrix());

    u8 flags = gGXShadowFlags;
    if (flags & 2) {
        gGXShadowFlags = flags & ~2;
        if (flags & 1) {
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x441;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC008F2A4u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC108E6F0u;
        } else {
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE00000Fu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x103F;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xFE003C00u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x100E;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8  = 0x10;
            GXWGFifo._u16 = 0;
            GXWGFifo._u16 = 0x1010;
            GXWGFifo._u32 = 0x442;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0x28380000u;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC008FFFAu;
            GXWGFifo._u8  = 0x61;
            GXWGFifo._u32 = 0xC108FFD0u;
        }
    }

    // Preload resources of every loaded zone.
    for (s32 zone = 0; zone <= *(s32*)(*(u8**)gWorldState + 0x4); zone++) {
        if (ZoneIsLoaded(gWorldState, zone)) {
            u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
            s32 off = 0;
            for (s32 i = 0; i < (s32)*(u8*)(res + 0xA4); i++) {
                Ribbon_Render(*(u8**)(res + 0xA0) + off);
                off += 0x4C;
            }
        }
    }

    u8* held = *(u8**)(gGame + 0x138);
    if (held != NULL) fn_801C849C(gParticleEffectMgr, held);
}

}
