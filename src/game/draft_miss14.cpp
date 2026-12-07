// Missing functions batch 14: catch mini-game updates, animated-prop influence blending by prop,
// camera shake and frame timing, brazier wand status, ground material lookup, misc callbacks.
#include <stddef.h>
#include <stdint.h>

#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

void*  EventPost(s32 id, void* sender);                              // 0x801F3918
BOOL   FighterStatsHasEffect(u8* stats, s32 id);                     // 0x80214050

BOOL   ZoneIsLoaded(void* world, s32 zone);                          // 0x8012F408
f32    __cvt_ull_flt(u64 v);                                         // 0x8032FA98 (u64 -> float)

void   CIAnimatedProp_PlayClip(u8* p, s32 clip);                                 // 0x800E4E80
void   CIAnimatedProp_StartInfluenceBlend(u8* p);                                           // 0x800E4F84
u64    fn_801425DC(u8* timer);                                       // 0x801425DC
f32    fn_8018BE30(void* obj, f32 a);                                // 0x8018BE30

void*  EntityHandle_Resolve(void* anim, s32 a);                               // 0x801B7198
s32    fn_801ED538(u8* a3);                                          // 0x801ED538
u8*    NodeRef_GetZoneObject(u32 a0);                                          // 0x801ED6E4
BOOL   NetDriver_IsServerOrOffline(void);                                            // 0x801F5220

u32     fn_8021EFE8(u8* a3);                                          // 0x8021EFE8

extern u8  gGame[];                  // 0x803B53A0
extern u8  gWorldState[];            // 0x803E6D00 (holds a pointer to the world block)
extern u8* gBattle;                  // 0x805FBBB8
extern "C++" s32 gZoneResourceSize;  // 0x805FB94C
extern u8  lbl_803C4298[];           // 0x803C4298
extern u8  gPlayTimeTimer[];           // 0x805FB768 (timer object)
extern u8* lbl_805FAF78;             // 0x805FAF78 (lightning manager)

extern u32 gLastDisabledHudInput;             // 0x805FB0A0 (last disabled HUD input hash)

extern u8  gFpsTimerNeedsInit;             // 0x805F9618 (timer needs init)
extern u32 gCameraFrameCountHi;             // 0x805FB838 (frame counter, high word)
extern u32 gCameraFrameCountLo;             // 0x805FB83C (frame counter, low word)
extern f32 gFramesPerSecond;             // 0x805FB840 (frames per second)
extern f32 gMinFps;             // 0x805FB844 (minimum fps over the last 30 samples)
extern u32 gFpsLastSampleTimeHi;             // 0x805FB848 (last sample time, high word)
extern u32 gFpsLastSampleTimeLo;             // 0x805FB84C (last sample time, low word)
extern s32 gFpsSampleCount;             // 0x805FB850 (sample count)
extern u8* lbl_805FBBE0;             // 0x805FBBE0 (save block pointer)
}

static const u32 kHashAll = 0xADBF3357u;      // "ALL"
static const u32 kHashActions = 0x3A0D0FF5u;  // "Actions"

typedef void (*VFn)(void* self, f32 a);
// Slot 0xA8 (fn_800DE49C) clamps the amount and stores it; f1 still holds it on return, but it is no
// result (small_float_leftover.cpp), so the call takes nothing back. It used to be an f32 function:
// with a void prototype the x87 result is never popped and stays in use after the script call.
typedef void (*VFnRet)(void* self, f32 a);

// Finds the animated prop (object type 0xF) whose handle matches `prop`, searching every loaded
// zone. Returns NULL when there is none.
static u8* FindAnimatedPropByProp(u32 prop) {
    u8* world = *(u8**)gWorldState;
    for (s32 zone = 0; zone <= *(s32*)(world + 0x4); zone++) {
        if (!ZoneIsLoaded(gWorldState, zone)) continue;
        u8* res = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        for (s32 i = 0; i < *(u8*)(res + 0xAC); i++) {
            u8* obj = *(u8**)(*(u8**)(res + 0xA8) + i * 4);
            if (*(s32*)(obj + 0x8) == 0xF) {
                s32 h = fn_801ED538(obj + 0x58);
                if (EntityHandle_Resolve(&h, 0) == (void*)(uintptr_t)prop) return obj;
            }
        }
    }
    return NULL;
}

// Blend step shared by the by-id and by-prop variants: reads the blend position from the prop's
// animation (virtual slot 0x10, then fn_8018BE30); at 1.0 the blend ends, otherwise the two
// influences are set to 2*t and 2*(1-t).
static void UpdateInfluenceBlend(u8* p) {
    if (*(u8**)(p + 0x78) == NULL) return;
    s32 h = fn_801ED538(p + 0x58);
    u8* anim = (u8*)EntityHandle_Resolve(&h, 0);
    void* obj = (*(void* (**)(void*))(*(u8**)anim + 0x10))(anim);
    f32 t = fn_8018BE30(obj, 0.0f);
    if (t == 1.0f) {
        *(u8*)(*(u8**)(p + 0x78) + 0x54) = 0;
        *(u8**)(p + 0x78) = NULL;
        *(f32*)(p + 0x44) = 1.0f;
        return;
    }
    *(f32*)(p + 0x44) = 2.0f * t;
    *(f32*)(*(u8**)(p + 0x78) + 0x44) = 2.0f * (1.0f - t);
}

// Shared by CameraShake and CameraShakeSynced.
static void CameraShakeImpl(u8* src, f32 a1, f32 a2, f32 a3) {
    if (!NetDriver_IsServerOrOffline()) return;
    u8* pos = *(u8**)(src + 0x4);
    u8* cam = *(u8**)(*(u8**)(gGame + 0xD614) + 0x4);
    f32 dx = *(f32*)(pos + 0x0) - *(f32*)(cam + 0x0);
    f32 dy = *(f32*)(pos + 0x4) - *(f32*)(cam + 0x4);
    f32 dz = *(f32*)(pos + 0x8) - *(f32*)(cam + 0x8);
    if (!(dz * dz + (dx * dx + dy * dy) < 400.0f)) return;
    if (*(u32*)(cam + 0x20) & 0x04000000) {
        u8* ev = (u8*)EventPost(0x25, src);
        if (ev != NULL) {
            *(f32*)(ev + 0x4) = a1;
            *(f32*)(ev + 0x8) = a2;
            *(f32*)(ev + 0xC) = a3;
        }
    } else {
        u8* target = *(u8**)(lbl_803C4298 + 0x4);
        (*(VFn*)(*(u8**)target + 0xA0))(target, a1);
        (*(VFnRet*)(*(u8**)target + 0xA8))(target, a2);
        (*(VFn*)(*(u8**)target + 0xA4))(target, a3);
    }
}

extern "C" {

// 0x8001DE30
// True when all five slots of the lightning manager hold a valid entry and the current selection
// of the second list is not an effect that blocks charging (fn_8021EFE8).
s32 CanChargeMonster(void) {
    u8* mgr = lbl_805FAF78;
    s32 allValid;
    if (mgr != NULL && *(s32*)mgr != 0) {
        u8* save = lbl_805FBBE0;
        u8* q = mgr + 8;
        allValid = 1;
        for (s32 n = 5; n > 0; n--, q += 0x1A4) {
            s32 x = -1;
            if (*(s32*)(q + 0x198) > 0) {
                s32 idx = *(s32*)(q + 0x190);
                if (idx >= 0) {
                    s32 v = *(s32*)(q + idx * 4);
                    if (v >= 0) x = **(s32**)(save + v * 4 + 0xA58);
                }
            }
            if (x == -1) {
                allValid = 0;
                break;
            }
        }
    } else {
        allValid = 0;
    }
    if (allValid == 0) return 0;

    s32 blocked = 0;
    if (mgr != NULL && *(s32*)mgr != 0) {
        s32 cnt = *(s32*)(mgr + 0x830);
        u8* list = mgr + 0x698;
        s32 v = -1;
        if (cnt > 0 && *(s32*)(list + 0x190) < cnt) v = *(s32*)(list + *(s32*)(list + 0x190) * 4);
        if (v >= 0) {
            if (fn_8021EFE8(*(u8**)(lbl_805FBBE0 + v * 4 + 0xA58)) != 0) blocked = 1;
        }
    }
    if (blocked == 1) return 0;
    return 1;
}

// 0x80048AB8
// Whether an action of kind a2 and cost a0 can be afforded with a1 points. Kind 5 needs the second
// fighter's flag at +0x19 and single player; kind 3 is refused while effect 0xE is active.
// Some HUD input modes then restrict the kinds further.
s32 CanAffordAction(s32 a0, s32 a1, s32 a2) {
    if (a0 > a1) return 0;
    if (a2 == 5) {
        if (*(u8*)(*(u8**)(gBattle + 0xA04) + 0x19) == 0 || IsMultiPlayer() != 0) return 0;
    }
    if (FighterStatsHasEffect(*(u8**)(gBattle + 0xA00) + 0x20, 0xE) != 0 && a2 == 3) return 0;
    switch (gLastDisabledHudInput) {
    case kHashActions:
    case kHashAll:
        return 1;
    case 0x24E68B02u:  // hash of an unknown name
        return a2 == 0;
    case 0x7B3219A5u:  // hash of an unknown name
        return (u32)(a2 - 2) <= 1;
    case 0xAD4C5703u:  // hash of an unknown name
        return 1;
    default:
        return 1;
    }
}

// 0x8007472C
// Maps an experiment type (0..11) to its castle access id; -1 when out of range.
u32 /*0x4F*/ CastleAccessFromExperimentType(u32 /*0x4D*/ a0) {
    switch (a0) {
    case 0:  return 0xB;
    case 1:  return 0x9;
    case 2:  return 0x7;
    case 3:  return 0x6;
    case 4:  return 0x8;
    case 5:  return 0xF;
    case 6:  return 0x11;
    case 7:  return 0x10;
    case 8:  return 0xC;
    case 9:  return 0xD;
    case 10: return 0xE;
    case 11: return 0xA;
    default: return (u32)-1;
    }
}

// 0x800E5154
// Enables clip a1 on the animated prop whose handle is a0 (searched through the loaded zones).
void CIAnimatedPropEnableByProp(u32 /*0x31*/ a0, u32 /*0x2B*/ a1) {
    u8* p = FindAnimatedPropByProp(a0);
    CIAnimatedProp_PlayClip(p, (s32)a1);
}

// 0x800E5238
// Starts the influence blend on the animated prop with entity id a0.
void CIAnimatedPropStartInfluenceBlend(u32 /*0x17*/ a0) {
    CIAnimatedProp_StartInfluenceBlend(NodeRef_GetZoneObject(a0));
}

// 0x800E525C
// Starts the influence blend on the animated prop whose handle is a0.
void CIAnimatedPropStartInfluenceBlendByProp(u32 /*0x31*/ a0) {
    CIAnimatedProp_StartInfluenceBlend(FindAnimatedPropByProp(a0));
}

// 0x800E5338
// Per-frame influence blend update of the animated prop with entity id a0.
void CIAnimatedPropUpdateInfluenceBlend(u32 /*0x17*/ a0) {
    UpdateInfluenceBlend(NodeRef_GetZoneObject(a0));
}

// 0x800E53E0
// Per-frame influence blend update of the animated prop whose handle is a0.
void CIAnimatedPropUpdateInfluenceBlendByProp(u32 /*0x31*/ a0) {
    UpdateInfluenceBlend(FindAnimatedPropByProp(a0));
}

// 0x800E6188
// Flags the panner (+0xA4) to return to zero.
void CIPannerReturnToZero(u32 /*0x17*/ a0) {
    *(u8*)(NodeRef_GetZoneObject(a0) + 0xA4) = 1;
}

// 0x800E7884
// Shakes the camera when the source is within 20 units of the camera target: through an event
// (0x25) carrying the three amounts when the target has flag 0x04000000, otherwise directly
// through the camera object's virtual slots 0xA0, 0xA8 and 0xA4.
void CameraShake(void* a0, f32 a1, f32 a2, f32 a3) {
    CameraShakeImpl((u8*)a0, a1, a2, a3);
}

// 0x800E79DC
// Identical to CameraShake in the original code.
void CameraShakeSynced(void* a0, f32 a1, f32 a2, f32 a3) {
    CameraShakeImpl((u8*)a0, a1, a2, a3);
}

// 0x801D8C04
// Frame-rate sampler: once more than 100000 timer ticks passed since the last sample, computes
// fps = 1000000 * frames / elapsed (elapsed clamped to 0x7FFFFFFF), keeps the minimum over 30
// samples in gMinFps, and restarts the frame counter.
void CameraUpdate(void* camera) {
    (void)camera;  // the original ignores its argument
    if (gFpsTimerNeedsInit != 0) {
        u64 t = fn_801425DC(gPlayTimeTimer);
        gFpsLastSampleTimeLo = (u32)t;
        gFpsLastSampleTimeHi = (u32)(t >> 32);
        gFpsTimerNeedsInit = 0;
    }
    u64 now = fn_801425DC(gPlayTimeTimer);
    u64 last = ((u64)gFpsLastSampleTimeHi << 32) | gFpsLastSampleTimeLo;
    if (last + 100000 < now) {
        u64 delta = now - last;
        if (delta > 0x7FFFFFFF) delta = 0x7FFFFFFF;
        f32 fps = (1000000.0f * (f32)(s32)gCameraFrameCountLo) / __cvt_ull_flt(delta);
        gFramesPerSecond = fps;
        if (gFpsSampleCount < 0x1E) {
            f32 m = gMinFps;
            if (m >= fps) m = fps;
            gMinFps = m;
            gFpsSampleCount += 1;
        } else {
            gMinFps = fps;
            gFpsSampleCount = 0;
        }
        gFpsLastSampleTimeLo = (u32)now;
        gCameraFrameCountLo = 0;
        gCameraFrameCountHi = 0;
        gFpsLastSampleTimeHi = (u32)(now >> 32);
    }
}

}  // extern "C"
