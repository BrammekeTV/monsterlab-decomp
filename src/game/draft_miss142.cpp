// Decompiled from drafts: SpiritDrumsMidi_Construct, Welding_FindGun, BrainToss_FindZoneObjects, Brazier_Init, ReactorLeak_Init,
// AstralObstacleList_Collect, ArmWrestleMechArm_UpdateGauge, Lab_RefreshMenu, PropBlast_HitEntity, UIElement_InitBase, AnimDefFindByHandle, MultidirectionalSpikeRecognizer_SetAxisDirections.
#include <math.h>
#include <string.h>

#include "types.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70
s32    Experiment_GetGrade(void* ray);                                       // 0x80070458

void   SpiritDrumsMidi_LoadFiles(u8* self, const char* name);                       // 0x80077090

void   AnimPlayer_SetTimeFraction(u8* p, f32 t);                                     // 0x8018BEA4

void*  MemAllocCounted(s32 n);                                            // 0x801D40E0

u8*    AudioListeners_Reset(u8* v);                                          // 0x80209814
u32    SoundVoice_IsActive(s32 handle);                                       // 0x8020A9A8

u8*    MidiEventList_Init(u8* p);                                            // 0x8021F32C
u8*    MidiFile_Construct(u8* p, u8* seq);                                   // 0x8021F368
u32    XMidiSongReader_GetDivision(u8* p);                                            // 0x8021F7C0
u32    XMidiSongReader_GetTicksPerSecond(u8* p);                                            // 0x8021F7E8
s32    MidiEvent_IsNoteOn(u8* p);                                           // 0x8021FAA8
s32    fn_8021FAFC(u8* p);                                           // 0x8021FAFC
s32    fn_8021FB28(void);                                             // 0x8021FB28
u8*    XSpiritDrumSongReader_Construct(u8* p, u8* seq, s32 idx, void* cbA, void* cbB, f32 f);  // 0x8021FFA4

extern u8 gWorldState[];                 // 0x803E6D00 (first word: world block pointer)

extern f32 lbl_80347230[];
extern f32 lbl_80347240[];
extern f32 gSpiritDrumsDifficultyTable[];

extern void* gVoiceSfxHandle;               // voice SFX handle

}

typedef u8* (*ObjVFn)(u8* self);

typedef void (*HitVFn)(u8* self, u8* other, s16 a, s8 b, f32* dir, f32 force);

// Lazily creates the shared voice SFX handle.
static inline void EnsureVoiceHandle() {
    if (gVoiceSfxHandle == NULL) {
        void* h = MemAllocCounted(1);
        if (h != NULL) h = (void*)AudioListeners_Reset((u8*)h);
        gVoiceSfxHandle = h;
    }
}

extern "C" {

// 0x80076D38
// Constructor: zeroes the first five floats, builds the sequence player pair (+0x14..+0x20)
// from the sequence data loaded by SpiritDrumsMidi_LoadFiles and derives the tempo scale at +0x4/+0xC.
u8* SpiritDrumsMidi_Construct(u8* self, const char* name) {
    *(f32*)(self + 0x0) = 0.0f;
    *(f32*)(self + 0x4) = 0.0f;
    *(f32*)(self + 0x8) = 0.0f;
    *(f32*)(self + 0xC) = 0.0f;
    *(f32*)(self + 0x10) = 0.0f;
    MidiEventList_Init(self + 0x24);
    *(s32*)(self + 0x1228) = 0;
    *(s32*)(self + 0x122C) = 0;
    *(s32*)(self + 0x1230) = 0;
    *(void**)(self + 0x1234) = NULL;
    *(void**)(self + 0x1238) = NULL;
    *(u8*)(self + 0x123C) = 0;
    *(s32*)(self + 0x12E0) = 0;
    *(s32*)(self + 0x12E4) = -1;
    *(s32*)(self + 0x12E8) = -1;
    SpiritDrumsMidi_LoadFiles(self, name);
    u8* seq = (u8*)MemAllocCounted(0xC);
    if (seq != NULL) seq = MidiFile_Construct(seq, *(u8**)(self + 0x1234));
    *(u8**)(self + 0x1238) = seq;
    f32 f31 = gSpiritDrumsDifficultyTable[Experiment_GetGrade(NULL)];
    f32 f30 = f31 + lbl_80347230[Experiment_GetGrade(NULL)];
    f32 f29 = f31 + lbl_80347240[Experiment_GetGrade(NULL)];
    u8* p = (u8*)MemAllocCounted(0x5074);
    if (p != NULL) p = XSpiritDrumSongReader_Construct(p, *(u8**)(self + 0x1238), Experiment_GetGrade(NULL), (void*)fn_8021FAFC, (void*)fn_8021FAFC, f31);
    *(u8**)(self + 0x14) = p;
    p = (u8*)MemAllocCounted(0x5074);
    if (p != NULL) p = XSpiritDrumSongReader_Construct(p, *(u8**)(self + 0x1238), Experiment_GetGrade(NULL), (void*)fn_8021FB28, (void*)MidiEvent_IsNoteOn, 0.0f);
    *(u8**)(self + 0x18) = p;
    p = (u8*)MemAllocCounted(0x5074);
    if (p != NULL) p = XSpiritDrumSongReader_Construct(p, *(u8**)(self + 0x1238), Experiment_GetGrade(NULL), (void*)fn_8021FB28, (void*)MidiEvent_IsNoteOn, f30);
    *(u8**)(self + 0x1C) = p;
    p = (u8*)MemAllocCounted(0x5074);
    if (p != NULL) p = XSpiritDrumSongReader_Construct(p, *(u8**)(self + 0x1238), Experiment_GetGrade(NULL), (void*)fn_8021FB28, (void*)MidiEvent_IsNoteOn, f29);
    *(u8**)(self + 0x20) = p;
    f32 rate = (f32)XMidiSongReader_GetTicksPerSecond(*(u8**)(self + 0x14));
    *(f32*)(self + 0x4) = rate;
    *(f32*)(self + 0xC) = rate;
    *(f32*)(self + 0xC) = *(f32*)(self + 0xC) * (1.0f / (f32)XMidiSongReader_GetDivision(*(u8**)(self + 0x14)));
    memset(self + 0x1028, 0xFF, 0x200);
    return self;
}

// 0x800B8830
// Eases the gauge value at +0x2B4 towards the target at +0x2B0 (or follows the input v scaled
// by +0x2A4 and +0x2E4), clamps it to 0..1, pushes it to the UI element and plays the loop
// SFX while the value is changing.
void ArmWrestleMechArm_UpdateGauge(u8* self, f32 v) {
    f32 prev = *(f32*)(self + 0x2B4);
    *(f32*)(self + 0x2B8) = prev;
    if (fabsf(v) < 0.02f) {
        if (fabsf(*(f32*)(self + 0x2C8)) < 5.0f) {
            f32 target = *(f32*)(self + 0x2B0);
            if (target > prev) {
                *(f32*)(self + 0x2B4) = prev + 0.02f;
            } else if (target < prev) {
                *(f32*)(self + 0x2B4) = prev - 0.02f;
            }
            target = *(f32*)(self + 0x2B0);
            if (fabsf(target - *(f32*)(self + 0x2B4)) <= 0.02f) *(f32*)(self + 0x2B4) = target;
        }
    } else {
        f32 step = 0.0f;
        f32 scale = *(f32*)(self + 0x2A4);
        if (scale > 0.0f) step = v / scale;
        if (fabsf(step) > 0.01f) step *= 0.01f / fabsf(step);
        *(f32*)(self + 0x2B4) = *(f32*)(self + 0x2B4) + (f32)*(s32*)(self + 0x2E4) * step;
    }
    f32 val = *(f32*)(self + 0x2B4);
    if (val < 0.0f) val = 0.0f;
    else if (val > 1.0f) val = 1.0f;
    *(f32*)(self + 0x2B4) = val;
    u8* elem = (*(ObjVFn*)(*(u8**)self + 0x10))(self);
    AnimPlayer_SetTimeFraction(elem, *(f32*)(self + 0x2B4));
    f32 delta = *(f32*)(self + 0x2B8) - *(f32*)(self + 0x2B4);
    bool still = (delta > -0.0001f && delta < 0.0001f);
    if (!still) {
        EnsureVoiceHandle();
        if (SoundVoice_IsActive(*(s32*)(self + 0x2BC)) == 0) {
            EnsureVoiceHandle();
            *(s32*)(self + 0x2BC) = PlaySound(0xA939364Fu, 0, 0, 0, 0, 1);
        }
    }
}

// 0x801223C0
// Radial hit callback: for a hit info record (+0x0 other object, +0x4 hit data with position,
// radius +0xC, strength +0x10/+0x14, values +0x18/+0x1A) builds a push vector falling off with
// distance and calls the target's virtual +0x50 handler. Always returns 1.
s32 PropBlast_HitEntity(u8* self, s32 unused, u8** info) {
    if (self != info[0] && (*(s32(**)(u8*))(*(u8**)self + 0x4C))(self) == 0) {
        u8* pos = *(u8**)(self + 0x4);
        if ((*(u32*)(pos + 0x20) >> 1) & 1) {
            u8* other = info[0];
            u8* hit = *(u8**)((u8*)info + 0x4);
            Vec3 d;
            d.x = *(f32*)(pos + 0x0) - *(f32*)(hit + 0x0);
            d.y = *(f32*)(pos + 0x4) - *(f32*)(hit + 0x4);
            d.z = *(f32*)(pos + 0x8) - *(f32*)(hit + 0x8);
            f32 dist2 = d.z * d.z + (d.x * d.x + d.y * d.y);
            f32 radius = *(f32*)(hit + 0xC);
            f32 falloff = 1.0f - dist2 / (radius * radius);
            f32 force = *(f32*)(hit + 0x10) * falloff;
            s32 n = (s32)(0.25f + (f32)*(s16*)(hit + 0x1A) * falloff);
            Vec3 dir = Vec3Normalized(d);
            f32 s = *(f32*)(hit + 0x14) * falloff;
            f32 vec[3];
            vec[0] = dir.x * s;
            vec[1] = dir.y * s;
            vec[2] = dir.z * s;
            if (vec[2] < 1.0f) {
                vec[2] = 0.0f;
            } else if (vec[2] < 3.0f) {
                vec[2] = 3.0f;
            }
            if (self == *(u8**)(*(u8**)gWorldState + 0x8) && ((*(u32*)(*(u8**)(other + 0x4) + 0x1C) >> 6) & 1)) {
                force *= 0.33f;
            }
            (*(HitVFn*)(*(u8**)self + 0x50))(self, other, *(s16*)(hit + 0x18), (s8)n, vec, force);
        }
    }
    return 1;
}

}  // extern "C"
