// Decompiled from drafts: SawPath_SortEntries, SawBlade_CheckObstacles, GrowJuice_Construct, ArmWrestle_Construct, ArmWrestleMechArm_UpdateMotion,
// MysticBrew_Construct, Stitching_Objects_ScoreStapleAim, Stitching_Construct, ZoneMemory_ContainsAddress, IngredientsBook_Init, InventoryIcon_Lookup, IngredientsBook_RenderList_Generate.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
typedef void (*VoidVFn)(void* self);

typedef s32 (*QueryVFn)(void* self, f32* a, void* b, f32* c, s32 d, s32* e, s32 f);

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);  // 0x80209E70

s32    Experiment_GetGrade(void* ray);                        // 0x80070458 (actually returns the global at 0x805FB124)

s32    Buzzsaw_CheckMissedGate(u8* obj, f32* pos);                // 0x800A4320
u8*    Buzzsaw_GetPieceProp(u8* p, s32 group, s32 idx);         // 0x800A43A8 (returns the entry pointer)

u8*    TrackRing_GetCurrentPiece(u8* p);                             // 0x800C2FF0

void*  MemAllocCounted(s32 n);                             // 0x801D40E0

u8*    AudioListeners_Reset(u8* v);                           // 0x80209814
void   SoundVoiceHandle_Release(s32 handle);                        // 0x8020A398

extern f32 lbl_80346AC8[];           // 0x80346AC8
extern f32 lbl_80346AD8[];           // 0x80346AD8
extern f32 lbl_80346AF8[];           // 0x80346AF8
extern f32 lbl_80346B08[];           // 0x80346B08

extern void* gVoiceSfxHandle;           // 0x805FBBAC (voice SFX handle)

// Creates the voice SFX handle gVoiceSfxHandle once (MemAllocCounted, then AudioListeners_Reset if non-null).
static inline void EnsureVoiceHandle(void) {
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
}

// 0x800A71F0
// Per-frame "grab" check: finds the first active entry (groups 0..2 of the object at +0x2A4 of
// TrackRing_GetCurrentPiece(arg1)) whose collision query hits arg0, then releases it and applies the penalty
// (group 0/1: adjust the float meters at +0x264/+0x26C, group 2: bump counter +0x360).
// Plays the loop sound at +0x298 when the active flag at +0x274 turns on, stops it when it turns off.
void SawBlade_CheckObstacles(u8* arg0, u8* arg1) {
    u8* hit = NULL;
    s32 group = -1;
    u8* obj = *(u8**)(TrackRing_GetCurrentPiece(arg1) + 0x2A4);
    if (obj != NULL) {
        u8* cur = obj;
        s32 g = 0;
        do {
            s32 count = *(s32*)(cur + 0x264);
            s32 j;
            for (j = 0; j < count; j++) {
                u8* e = Buzzsaw_GetPieceProp(obj, g, j);
                if (*(u8*)(e + 0x265) == 0) continue;
                u8* a = *(u8**)(e + 0x8C);
                u8* ia = (*(s32*)(a + 0x10) == 0) ? NULL : **(u8***)(a + 0xC);
                void* argA = (*(s32*)(ia + 0x28) == 0) ? NULL : **(void***)(ia + 0x24);
                u8* b = *(u8**)(arg0 + 0x8C);
                u8* ib = (*(s32*)(b + 0x10) == 0) ? NULL : **(u8***)(b + 0xC);
                u8* ob = (*(s32*)(ib + 0x28) == 0) ? NULL : **(u8***)(ib + 0x24);
                f32 r0[7] = {0}, r1[7] = {0}, r2[6] = {0};
                s32 out;
                (void)r2;
                if ((*(QueryVFn*)(*(u8**)ob + 0x14))(ob, r0, argA, r1, 0, &out, 0) != 0) {
                    hit = e;
                    group = g;
                    break;
                }
            }
            if (hit != NULL) break;
            g++;
            cur += 4;
        } while (g < 3);
        Buzzsaw_CheckMissedGate(obj, *(f32**)(arg0 + 0x4));
    }
    u8 active = 0;
    if (hit != NULL) {
        switch (group) {
        case 0: {
            (*(VoidVFn*)(*(u8**)hit + 0xC4))(hit);
            f32* hp = *(f32**)(hit + 0x4);
            f32* ap = *(f32**)(arg0 + 0x4);
            f32 dy = ap[1] - hp[1];
            if (dy > 0.0f) dy = dy - 1.8f; else dy = dy + 1.8f;
            f32 ady = (f32)fabs(dy);
            *(f32*)(arg0 + 0x26C) = *(f32*)(arg0 + 0x26C) + dy;
            f32 pen = ady / 1.8f;
            pen = pen * lbl_80346B08[Experiment_GetGrade(NULL)];
            *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) - pen;
            if (*(f32*)(arg0 + 0x264) < lbl_80346AC8[Experiment_GetGrade(NULL)]) {
                *(f32*)(arg0 + 0x264) = lbl_80346AC8[Experiment_GetGrade(NULL)];
            }
            break;
        }
        case 1:
            active = 1;
            if (*(u8*)(hit + 0x266) != 0) {
                *(f32*)(arg0 + 0x264) = *(f32*)(arg0 + 0x264) - lbl_80346AF8[Experiment_GetGrade(NULL)];
                if (*(f32*)(arg0 + 0x264) < lbl_80346AD8[Experiment_GetGrade(NULL)]) {
                    *(f32*)(arg0 + 0x264) = lbl_80346AD8[Experiment_GetGrade(NULL)];
                }
            }
            (*(VoidVFn*)(*(u8**)hit + 0xC4))(hit);
            break;
        case 2:
            (*(VoidVFn*)(*(u8**)hit + 0xC4))(hit);
            *(s32*)(obj + 0x360) = *(s32*)(obj + 0x360) + 1;
            break;
        }
    }
    if (*(u8*)(arg0 + 0x274) != active) {
        if (active != 0) {
            EnsureVoiceHandle();
            *(s32*)(arg0 + 0x298) = PlaySound(0xD3D4DE81u, 0, 0, 0, 0, 0);
        } else {
            SoundVoiceHandle_Release(*(s32*)(arg0 + 0x298));
        }
    }
    *(u8*)(arg0 + 0x274) = active;
}

}  // extern "C"
