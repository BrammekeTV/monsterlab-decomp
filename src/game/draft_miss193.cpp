// Batch miss193: brain-chunk toss/collision helpers, enemy slot shuffle and misc 0x8006xxxx-0x8008xxxx functions.
#include <math.h>
#include <string.h>
#include "types.h"
#include "engine/math.h"

extern "C" {

s32   Experiment_GetGrade(void* ray);                                        // 0x80070458
u32   StringHash(const char* s);                                      // 0x801EB704
struct Locator;
void*    WorldFindLocator(u8* world, u32 hash);                     // 0x8012AA50

void  FloatStoreClamped(u8* p, f32 v);                                      // 0x80070FAC
void  fn_8006FB68(u8* p, f32 v);                                      // 0x8006FB68

void  BrainChunk_Park(u8* obj, u8* owner);                                // 0x80081CB0 (second arg is stored at +0x2C0, a pointer slot)

u8*   MotionRecognizers_GetList(void);                                              // 0x801B3308
void  PtrListAddUnique(u8* p, u8* q);                                      // 0x801B3310
void* fn_801B50FC(u8* p);                                             // 0x801B50FC

void* MemAllocCounted(s32 n);                                             // 0x801D40E0
u8*   AudioListeners_Reset(u8* v);                                           // 0x80209814
void  AudioPlaySoundByHash(void* handle, u32 hash, s32 a);                     // 0x8020B1C8
f64   fn_8033F1F4(f64 x);                                             // 0x8033F1F4 (acos)

extern u8 gWorldState[];                  // 0x803E6D00

extern s32 lbl_803467AC[];                // 0x803467AC
extern s32 lbl_803467B8[];                // 0x803467B8
extern f32 lbl_803467A0[];                // 0x803467A0
extern f32 lbl_803467C4[];                // 0x803467C4

extern u8 lbl_80347D78[];                 // 0x80347D78 (locator name template)
extern f32 lbl_80346570[];                // 0x80346570
extern f32 lbl_80346590[];                // 0x80346590
extern s32 lbl_803465D0[];                // 0x803465D0
extern f32 lbl_803465B0[];                // 0x803465B0
extern f32 lbl_80346620[];                // 0x80346620
extern f32 lbl_80346630[];                // 0x80346630

extern void* gVoiceSfxHandle;                // 0x805FBBAC (voice SFX handle)

}

extern "C++" s32 gZoneResourceSize;       // 0x805FB94C

typedef void (*SetFlagFn)(u8* self, s32 v);

typedef void* (*AttachFn)(u8* self, u8* owner);

// sqrt that returns 0 for non-positive input (the original guards frsqrte the same way).
static inline f32 SqrtPos(f32 x) { return x <= 0.0f ? 0.0f : sqrtf(x); }

// Finds the first entry of the world list (count +0x24, base +0x28, 0x20 bytes each) whose first
// word equals hash; NULL if none.
static inline u8* FindWorldEntry(u32 hash) {
    u8* list = *(u8**)gWorldState;
    u32 count = *(u32*)(list + 0x24);
    u8* base = *(u8**)(list + 0x28);
    s32 idx = -1;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(base + i * 0x20) == hash) {
            idx = (s32)i;
            break;
        }
    }
    if (idx >= 0 && idx < *(s32*)(list + 0x24)) return base + idx * 0x20;
    return NULL;
}

// Angle (scaled by 2/pi) between v and w, in the XY plane; 0 if either is zero length.
static inline f32 AngleScaled(f32 vx, f32 vy, f32 wx, f32 wy) {
    f32 vz = 0.0f;
    f32 wz = 0.0f;
    f32 dot = (vz * wz) + ((vx * wx) + (vy * wy));
    f32 lenV = SqrtPos((vz * vz) + ((vx * vx) + (vy * vy)));
    f32 lenW = SqrtPos((wz * wz) + ((wx * wx) + (wy * wy)));
    f32 den = lenV * lenW;
    f32 angle = 0.0f;
    if (!(den <= 0.0f)) {
        f32 c = dot / den;
        if (c < -1.0f) c = -1.0f;
        else if (c > 1.0f) c = 1.0f;
        angle = 0.63661975f * (f32)fn_8033F1F4((f64)c);
    }
    return angle;
}

extern "C" {

// 0x800612B8
// True if the target (locked point at +0xB88 or +0xB94, or the object at +0xA14) lies within
// farg0 degrees of the facing direction.
s32 AiCharacterWithinAngleOfNav(u8* obj, f32 farg0) {
    u32 flags = *(u32*)(obj + 0xA08);
    u8* pos = *(u8**)(obj + 0x4);
    bool partA = false;
    if (flags & 8) {
        u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + *(u16*)(pos + 0x30) * gZoneResourceSize;
        partA = !(*(u8*)(zone + 0xC0) != 0 && (flags & 7) == 0);
    }
    if (partA) {
        f32 vx, vy;
        if (flags & 8) {
            vx = *(f32*)(obj + 0xB88) - *(f32*)(pos + 0x0);
            vy = *(f32*)(obj + 0xB8C) - *(f32*)(pos + 0x4);
        } else {
            u8* t = *(u8**)(obj + 0xA14);
            if (t == NULL) return 0;
            u8* tp = *(u8**)(t + 0x4);
            vx = *(f32*)(tp + 0x0) - *(f32*)(pos + 0x0);
            vy = *(f32*)(tp + 0x4) - *(f32*)(pos + 0x4);
        }
        u8* m = (u8*)fn_801B50FC(obj);
        f32 angle = AngleScaled(vx, vy, *(f32*)(m + 0xC), *(f32*)(m + 0x10));
        return angle < (0.017453292f * farg0);
    }
    if (flags & 0x10) {
        f32 vx = *(f32*)(obj + 0xB94) - *(f32*)(pos + 0x0);
        f32 vy = *(f32*)(obj + 0xB98) - *(f32*)(pos + 0x4);
        u8* m = (u8*)fn_801B50FC(obj);
        f32 angle = AngleScaled(vx, vy, *(f32*)(m + 0xC), *(f32*)(m + 0x10));
        return angle < (0.017453292f * farg0);
    }
    return 0;
}

// 0x8007D860
// Initializes the chunk: copies three parameter triples, sets up the voice SFX handle, difficulty
// scaled values, looks up the six "locator N" entries and the distance between the two world markers,
// then parks each owned chunk via BrainChunk_Park.
void BrainToss_Init(u8* self) {
    *(s32*)(self + 0x190) = lbl_803467B8[0];
    *(f32*)(self + 0x19C) = lbl_803467A0[0];
    *(s32*)(self + 0x1A8) = lbl_803467AC[0];
    *(f32*)(self + 0x1B4) = lbl_803467C4[0];
    *(s32*)(self + 0x190) = lbl_803467B8[1];
    *(f32*)(self + 0x19C) = lbl_803467A0[1];
    *(s32*)(self + 0x1A8) = lbl_803467AC[1];
    *(f32*)(self + 0x1B4) = lbl_803467C4[1];
    *(s32*)(self + 0x190) = lbl_803467B8[2];
    *(f32*)(self + 0x19C) = lbl_803467A0[2];
    *(s32*)(self + 0x1A8) = lbl_803467AC[2];
    *(f32*)(self + 0x1B4) = lbl_803467C4[2];
    *(f32*)(self + 0x180) = 0.2f;
    *(f32*)(self + 0x184) = 0.4f;
    *(f32*)(self + 0x188) = 0.25f;
    *(f32*)(self + 0x18C) = 0.05f;
    *(f32*)(self + 0x174) = 0.2f;
    *(f32*)(self + 0x178) = 1.0f;
    *(u8*)(self + 0x17C) = 0;
    PtrListAddUnique(MotionRecognizers_GetList(), self + 0xC8);
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
        gVoiceSfxHandle = v;
    }
    AudioPlaySoundByHash(gVoiceSfxHandle, 0xA5237C5Fu, 0);
    u8* o1 = *(u8**)(self + 0x29C);
    (*(AttachFn*)(*(u8**)o1 + 0xBC))(o1, self);
    u8* o2 = *(u8**)(self + 0x2A0);
    (*(AttachFn*)(*(u8**)o2 + 0xBC))(o2, self);
    *(f32*)(self + 0x324) = lbl_80346620[Experiment_GetGrade(NULL)];
    *(s32*)(self + 0x2AC) = lbl_803465D0[Experiment_GetGrade(NULL)];
    f32 v0 = lbl_80346630[Experiment_GetGrade(NULL)];
    *(u8*)(self + 0xC0) = 0;
    *(f32*)(self + 0xC4) = 1.0f;
    *(f32*)(self + 0xBC) = v0;
    f32 meter = lbl_80346570[Experiment_GetGrade(NULL)];
    *(f32*)(self + 0x32C) = 0.0f;
    *(f32*)(self + 0x328) = meter;
    *(s32*)(self + 0x330) = 0;
    *(s32*)(self + 0x340) = 0;
    *(s32*)(self + 0x334) = 0;
    *(s32*)(self + 0x344) = 0;
    *(s32*)(self + 0x338) = 0;
    *(s32*)(self + 0x348) = 0;
    *(s32*)(self + 0x33C) = 0;
    *(s32*)(self + 0x34C) = 0;
    fn_8006FB68(self, 35.0f);
    *(f32*)(self + 0xA8) = 0.0f;
    FloatStoreClamped(self, 0.5f);
    *(f32*)(self + 0x350) = 0.0f;
    char name[11];
    memcpy(name, lbl_80347D78, 11);
    for (s32 i = 0; i < 6; i++) {
        name[9] = (char)(0x31 + i);
        *(void**)(self + 0x354 + i * 4) = (Locator*)WorldFindLocator((u8*)gWorldState, StringHash(name));
    }
    *(s32*)(self + 0x36C) = 0;
    *(s32*)(self + 0x370) = 0;
    *(s32*)(self + 0x374) = 0;
    *(s32*)(self + 0x378) = 0;
    *(s32*)(self + 0x37C) = 0;
    *(s32*)(self + 0x380) = 0;
    *(f32*)(self + 0x388) = 5.0f;
    u8* m1 = FindWorldEntry(0xAAE1A370u);
    u8* m2 = FindWorldEntry(0x4E2DA8F0u);
    f32 dx = *(f32*)(m2 + 0x8) - *(f32*)(m1 + 0x8);
    f32 dy = *(f32*)(m2 + 0xC) - *(f32*)(m1 + 0xC);
    f32 dz = 0.0f;
    *(f32*)(self + 0x390) = SqrtPos((dz * dz) + ((dx * dx) + (dy * dy)));
    for (s32 i = 0; i < *(s32*)(self + 0x298); i++) {
        BrainChunk_Park(*(u8**)(self + 0x1F8 + i * 4), self);
    }
    f32 d = lbl_80346590[Experiment_GetGrade(NULL)];
    *(f32*)(self + 0x38C) = lbl_803465B0[Experiment_GetGrade(NULL)] / d;
}

}  // extern "C"
