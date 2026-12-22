#include "types.h"

// Globals defined elsewhere (or only referenced here), typed as their defining file uses them.
extern "C++" u8* gSgMem;      // 0x805FB608: object; slot +4 is a function pointer called as (p, obj)

extern "C++" void* gVoiceSfxHandle;    // 0x805FBBAC: voice SFX handle

extern "C++" u8* gFieldRepair;      // 0x805FAFD8: global digging/dirt-pile object pointer

extern "C" {

s32    PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);

void   SgOwner_ReleaseAnimData(void* a, void* b); // 0x80169854

void*  MemAllocCounted(s32 n);           // 0x801D40E0
u8*    AudioListeners_Reset(u8* v);         // 0x80209814
s32    SoundVoice_IsActive(s32 id);          // 0x8020A9A8
}

extern "C" {

// 0x8016A2B8
void SgAnimData_Destroy(u8* p) {
    u8* c = *(u8**)(p + 0xC);
    u8* t = (c != NULL) ? c - 0x1C : NULL;
    if (t != NULL) {
        SgOwner_ReleaseAnimData(t, p);
    }
    *(void**)p = NULL;
    (*(void (**)(void*, void*))(gSgMem + 0x4))(p, gSgMem);
}

// 0x8017493C
void SgAnimPlayer_Destroy(u8* p) {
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
            SgAnimData_Destroy(sub);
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

// 0x8002DD14
void PlayHealthRecoverySound(void) {
    if (gFieldRepair == NULL) {
        return;
    }
    if (gVoiceSfxHandle == NULL) {
        void* v = MemAllocCounted(1);
        if (v != NULL) {
            v = (void*)AudioListeners_Reset((u8*)v);
        }
        gVoiceSfxHandle = v;
    }
    if (SoundVoice_IsActive(*(s32*)(gFieldRepair + 0x94)) != 0) {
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
    *(s32*)(gFieldRepair + 0x94) = handle;
}

}  // extern "C"
