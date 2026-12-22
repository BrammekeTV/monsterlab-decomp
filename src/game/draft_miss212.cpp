// Misc functions across 0x800Axxxx-0x801Fxxxx: selection list setup, battle HUD owners, menu
// registration, boss prop constructor/camera helpers, std::map copy, object slot setup, path follower.
#include "game/clip_ring.h"
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {

void ArmWrestleLightBase_AttachLight(u8* obj, s32 idx, s32 val);                     // 0x800B8E8C
void ArmWrestleLightBase_SetActiveLight(u8* obj, s32 v);                                // 0x800B9548
s32 ArmWrestleLightBase_GetKind(u8* obj);                                        // 0x800B964C
void ArmWrestleLightBase_PlaceAtAngle(u8* obj, f32 v);                                // 0x800B9654
void ArmWrestleLightBase_SetEnabled(u8* obj, s32 v);                                // 0x800B991C
void ArmWrestleLightBase_SetTurnSpeed(u8* obj, f32 v);                                // 0x800B9994
void ArmWrestleLightBase_SetLit(u8* obj, s32 a, s32 b);                         // 0x800B999C
u8* ArmWrestleArm_InitLightSlot(u8* base, u8* slot, s32 idx);                    // 0x800B6328

s32 Experiment_GetGrade(void* ray);                                     // 0x80070458 (ignores its argument)

extern f32 lbl_80346108[];   // 0x80346108
extern f32 lbl_803460E8[];   // 0x803460E8
extern f32 lbl_803460F8[];   // 0x803460F8
extern s32 lbl_80346118[];   // 0x80346118
extern s32 lbl_80346128[];   // 0x80346128
extern s32 lbl_80346138[];   // 0x80346138
extern f32 lbl_80346158[];   // 0x80346158
extern f32 lbl_80346178[];   // 0x80346178
extern f32 lbl_80346198[];   // 0x80346198
}

// Tracked difficulty-style index (0..3) from Experiment_GetGrade, clamped.
static inline s32 ClampedRayScene(void) {
    s32 v = Experiment_GetGrade(NULL);
    if (v < 0) return 0;
    if (v > 3) return 3;
    return v;
}

extern "C" {

// 0x800B33CC
// Assigns the five slot objects at +0xA8 (stride 0x14) to difficulty-limited kinds 0/1/2 (counts
// capped by per-level tables), sets each object's mode and pose from its kind, forces at least one
// kind-1 object if none was chosen, then clears the per-slot state and the counters at +0x160.
void ArmWrestle_AssignSlotKinds(u8* p) {
    s32 c0 = 0;
    s32 c1 = 0;
    s32 c2 = 0;
    s32 lastFree = -1;
    for (s32 i = 0; i < 5; i++) {
        u8* slot = p + 0xA8 + i * 0x14;
        u8* obj = *(u8**)slot;
        if (obj == NULL) continue;
        ArmWrestleLightBase_AttachLight(obj, 0, *(s32*)(p + 0x10C + i * 0xC));
        ArmWrestleLightBase_AttachLight(*(u8**)slot, 1, *(s32*)(p + 0x110 + i * 0xC));
        ArmWrestleLightBase_AttachLight(*(u8**)slot, 2, *(s32*)(p + 0x114 + i * 0xC));
        s32 kind = -1;
        if (c0 < lbl_80346118[ClampedRayScene()] && lbl_80346158[ClampedRayScene()] > 0.0f &&
            lbl_803460E8[ClampedRayScene()] > 0.0f) {
            kind = 0;
            c0++;
        } else if (c1 < lbl_80346128[ClampedRayScene()] && lbl_80346178[ClampedRayScene()] > 0.0f &&
                   lbl_803460F8[ClampedRayScene()] > 0.0f) {
            kind = 1;
            c1++;
        } else if (c2 < lbl_80346138[ClampedRayScene()] && lbl_80346198[ClampedRayScene()] > 0.0f &&
                   lbl_80346108[ClampedRayScene()] > 0.0f) {
            kind = 2;
            c2++;
        } else {
            lastFree = i;
        }
        ArmWrestleLightBase_SetActiveLight(*(u8**)slot, kind);
        switch (ArmWrestleLightBase_GetKind(*(u8**)slot)) {
        case 0:
            ArmWrestleLightBase_PlaceAtAngle(*(u8**)slot, 0.0f);
            ArmWrestleLightBase_SetTurnSpeed(*(u8**)slot, 1.0f);
            break;
        case 1:
            ArmWrestleLightBase_PlaceAtAngle(*(u8**)slot, 0.6f);
            ArmWrestleLightBase_SetTurnSpeed(*(u8**)slot, 1.0f);
            ArmWrestleLightBase_SetLit(*(u8**)slot, 0, 1);
            break;
        case 2:
            ArmWrestleLightBase_PlaceAtAngle(*(u8**)slot, -0.6f);
            ArmWrestleLightBase_SetTurnSpeed(*(u8**)slot, 1.0f);
            ArmWrestleLightBase_SetLit(*(u8**)slot, 0, 1);
            break;
        default:
            ArmWrestleLightBase_SetEnabled(*(u8**)slot, 0);
            ArmWrestleLightBase_SetLit(*(u8**)slot, 0, 1);
            break;
        }
        if (c1 == 0 && lastFree >= 0) {
            u8* other = *(u8**)(p + 0xA8 + lastFree * 0x14);
            ArmWrestleLightBase_SetActiveLight(other, 1);
            ArmWrestleLightBase_SetEnabled(other, 0);
            ArmWrestleLightBase_SetLit(other, 0, 1);
            ArmWrestleLightBase_SetTurnSpeed(other, 1.0f);
            c1++;
        }
        *(f32*)(slot + 0xC) = 0.0f;
        *(f32*)(slot + 0x8) = 0.0f;
        *(s32*)(slot + 0x4) = 0;
        *(f32*)(slot + 0x10) = 0.0f;
        ArmWrestleArm_InitLightSlot(*(u8**)(p + 0x94), slot, i);
    }
    for (s32 off = 0x160; off <= 0x1D4; off += 4) *(s32*)(p + off) = 0;
    *(f32*)(p + 0xA18) = 0.0f;
    *(f32*)(p + 0xA1C) = 0.0f;
    *(f32*)(p + 0xA20) = 0.0f;
}

}  // extern "C"
