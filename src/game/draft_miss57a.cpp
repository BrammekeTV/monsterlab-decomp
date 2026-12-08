#include "types.h"

// Globals defined elsewhere (or only referenced here), typed as their defining file uses them.
extern "C++" u8* gSgMem;      // 0x805FB608: object; slot +4 is a function pointer called as (p, obj)

extern "C++" void* gVoiceSfxHandle;    // 0x805FBBAC: voice SFX handle

extern "C++" u8* lbl_805FAFD8;      // 0x805FAFD8: global digging/dirt-pile object pointer

extern "C++" f32 lbl_805FCBC0;      // 0x805FCBC0: float threshold (full)
extern "C++" f32 lbl_805FCBB0;      // 0x805FCBB0: float threshold (spinning)

extern "C" {

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);

void   fn_80169854(void* a, void* b); // 0x80169854
void   fn_801B1778(void* p, s32 a);  // 0x801B1778

void*  MemAllocCounted(s32 n);           // 0x801D40E0
u8*    AudioListeners_Reset(u8* v);         // 0x80209814
s32    SoundVoice_IsActive(s32 id);          // 0x8020A9A8
}

extern "C" {

// 0x801B6F34
void fn_801B6F34(u8* p) {
    if (p == NULL) {
        return;
    }
    if (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x8000u) {
        u8* t = (*(u8* (**)(void*))(*(u8**)p + 0xC))(p);
        u8* n = *(u8**)(p + 0x4);
        *(u32*)(n + 0x20) &= 0xFFFF7FFFu;
        if (t != NULL) {
            (*(void (**)(void*, void*, void*, void*))(*(u8**)t + 0x14))(t, n, p + 0x8, n + 0xC);
        }
    }
    u8* w = *(u8**)(p + 0x8C);
    if (w != NULL && (*(u32*)(*(u8**)(p + 0x4) + 0x20) & 0x4000u)) {
        fn_801B1778(w, 0);
    }
    for (u8* e = *(u8**)(p + 0xB0); e != NULL; e = *(u8**)(e + 0x8)) {
        u8* c = *(u8**)(e + 0x4);
        if (c != NULL) {
            u8* w2 = *(u8**)(c + 0x8C);
            if (w2 != NULL && (*(u32*)(*(u8**)(c + 0x4) + 0x20) & 0x4000u)) {
                fn_801B1778(w2, 0);
            }
        }
    }
}

// 0x8016A2B8
void fn_8016A2B8(u8* p) {
    u8* c = *(u8**)(p + 0xC);
    u8* t = (c != NULL) ? c - 0x1C : NULL;
    if (t != NULL) {
        fn_80169854(t, p);
    }
    *(void**)p = NULL;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x8017493C
void fn_8017493C(u8* p) {
    u8* a = *(u8**)(p + 0x18);
    if (a != NULL) {
        (*(void (**)(void*, void*))(gSgMem + 0x4))(a, gSgMem);
        *(void**)(p + 0x18) = NULL;
    }
    u8* r30 = *(u8**)(p + 0x14);
    *(s32*)(p + 0x0) = 0;
    *(s32*)(p + 0x4) = 0;
    *(s32*)(p + 0xC) = 0;
    *(s32*)(p + 0x10) = 0;
    u8* sub = *(u8**)(r30 + 0x14);
    if (sub != NULL) {
        s32 n = *(s32*)(sub + 0x10) - 1;
        *(s32*)(sub + 0x10) = n;
        if (n == 0) {
            fn_8016A2B8(sub);
        }
        *(void**)(r30 + 0x14) = NULL;
    }
    *(s32*)(r30 + 0x0) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(r30, gSgMem);
    *(void**)(p + 0x14) = NULL;
    *(s32*)(p + 0x1C) = 0;
    *(s32*)(p + 0x20) = 0;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x8002D54C
s32 IsFull(void) {
    u8* g = lbl_805FAFD8;
    if (g == NULL) {
        return 0;
    }
    u8* e = g + *(s32*)(g + 0xA8) * 0x28;
    return *(f32*)(e + 0x108) >= lbl_805FCBC0;
}

// 0x8002D588
s32 IsNewlyFull(void) {
    u8* g = lbl_805FAFD8;
    if (g == NULL) {
        return 0;
    }
    u8* e = g + *(s32*)(g + 0xA8) * 0x28;
    if (!(*(f32*)(e + 0x108) >= lbl_805FCBC0)) {
        return 0;
    }
    g = lbl_805FAFD8;
    e = g + *(s32*)(g + 0xA8) * 0x28;
    if (*(u8*)(e + 0x110) != 0) {
        return 0;
    }
    *(u8*)(e + 0x110) = 1;
    return 1;
}

// 0x8002D610
s32 IsSpinning(void) {
    u8* g = lbl_805FAFD8;
    if (g == NULL) {
        return 0;
    }
    f32 v = *(f32*)(g + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    return v > lbl_805FCBB0;
}

// 0x8002D644
s32 NeedWheelSound(void) {
    u8* g = lbl_805FAFD8;
    if (g == NULL) {
        return 0;
    }
    s32 a = (s32)*(f32*)(g + 0x74);
    s32 b = (s32)*(f32*)(g + 0x6C);
    if (a == b) {
        return 0;
    }
    f32 v = *(f32*)(g + 0xAC);
    if (v < 0.0f) {
        v = -v;
    }
    return v > lbl_805FCBB0;
}

// 0x8002DD14
void PlayHealthRecoverySound(void) {
    if (lbl_805FAFD8 == NULL) {
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) {
            v = (void*)AudioListeners_Reset((u8*)v);
        }
        gVoiceSfxHandle = v;
    }
    if (SoundVoice_IsActive(*(s32*)(lbl_805FAFD8 + 0x94)) != 0) {
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) {
            v = (void*)AudioListeners_Reset((u8*)v);
        }
        gVoiceSfxHandle = v;
    }
    s32 handle = PlaySound(0xC374641Eu, 0, 0, 0, 0, 0);
    *(s32*)(lbl_805FAFD8 + 0x94) = handle;
}

}  // extern "C"
