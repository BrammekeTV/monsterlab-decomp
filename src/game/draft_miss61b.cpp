// Fixed m2c drafts from build/drafts/draft_miss61.cpp (batch 61b), verified against the asm.
// Text-table lookups, save/tier helpers, a table-slot compactor and small world/event helpers.
#include "types.h"
#include "game/part.h"

extern "C++" u8 lbl_805FB210;                   // flag byte

extern "C++" void* gTextureCache;                // handle passed to SgOwner_ReleaseUnreferenced / TextureDescribe
extern "C++" u8 gParticleEffectMgr[];
extern "C++" u8 gEffectEntryList[];
extern "C++" u8 gEffectTable[];
extern "C++" u8 gCamera[];

extern const char gStrNotFoundUpper[];               // "NOT FOUND"

extern "C" {

void Net_HoldDispatch(void);

void ParticleEffectMgr_DetachAll(u8* p);
void Audio_ResetVoiceRecords(void);
void DrainNodeLists(void* a0);
void fn_801BDA0C(void* a0);
void fn_801D8D7C(void);
void SgOwner_ReleaseUnreferenced(void* a0);
void TextureDescribe(void* a0, s32 a1);
void World_Teardown(void* world);

}

extern "C" {

// 0x80129438
// Tears down the world-side objects when byte +5 is set, then clears the flags at +4 and +5.
void fn_80129438(u8* p) {
    lbl_805FB210 = 0;
    World_Teardown(p);
    if (p[5] != 0) {
        ParticleEffectMgr_DetachAll(gParticleEffectMgr);
        Audio_ResetVoiceRecords();
        DrainNodeLists(gEffectTable);
        fn_801BDA0C(gEffectEntryList);
    }
    fn_801D8D7C();
    SgOwner_ReleaseUnreferenced(gTextureCache);
    TextureDescribe(gTextureCache, 1);
    p[4] = 0;
    p[5] = 0;
}

// 0x8012AAA4
void fn_8012AAA4(u8* world) {
    Net_HoldDispatch();
    *(s32*)(world + 0x10C) = 1;
}

}  // extern "C"
