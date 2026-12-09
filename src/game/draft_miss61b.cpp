// Fixed m2c drafts from build/drafts/draft_miss61.cpp (batch 61b), verified against the asm.
// Text-table lookups, save/tier helpers, a table-slot compactor and small world/event helpers.
#include "types.h"
#include "game/part.h"

extern "C++" u8 gGame[];                        // 0x803B53A0

extern "C++" u8 lbl_805FB210;                   // flag byte

extern "C++" void* gTextureCache;                // handle passed to fn_80169AA8 / TextureDescribe
extern "C++" u8 gParticleEffectMgr[];
extern "C++" u8 gEffectEntryList[];
extern "C++" u8 gEffectTable[];
extern "C++" u8 gCamera[];

extern const char gStrNotFoundUpper[];               // "NOT FOUND"
extern const char lbl_80375950[];               // SysSprintf format string

extern "C" {

int  SysSprintf(char* buf, const char* fmt, ...);

void fn_801F5528(void);

void ParticleEffectMgr_DetachAll(u8* p);
void Audio_ResetVoiceRecords(void);
void fn_801C3924(void* a0);
void fn_801BDA0C(void* a0);
void fn_801D8D7C(void);
void fn_80169AA8(void* a0);
void TextureDescribe(void* a0, s32 a1);
void World_Teardown(void* world);

}

extern "C" {

// 0x80122A10
// Registers a 32-bit handle in the active list at gGame+0x1C4 (count at +0x1C0, max 0xFF) and
// writes its slot index to p+0x40 (0xFF when the list is full).
void Game_RegisterHandle(u8* p, u32 handle) {
    u8* g = gGame;
    u8 count = g[0x1C0];
    for (u8 i = 0; i < count; i++) {
        if (*(u32*)(g + 0x1C4 + i * 4) == handle) {
            p[0x40] = i;
            return;
        }
    }
    for (u8 i = 0; i < count; i++) {
        if (*(u32*)(g + 0x1C4 + i * 4) == 0) {
            *(u32*)(g + 0x1C4 + i * 4) = handle;
            p[0x40] = i;
            return;
        }
    }
    if (count < 0xFF) {
        *(u32*)(g + 0x1C4 + count * 4) = handle;
        g[0x1C0] = (u8)(count + 1);
        p[0x40] = count;
        return;
    }
    char msg[256];
    SysSprintf(msg, lbl_80375950, 0xFF);
    p[0x40] = 0xFF;
}

// 0x80129438
// Tears down the world-side objects when byte +5 is set, then clears the flags at +4 and +5.
void fn_80129438(u8* p) {
    lbl_805FB210 = 0;
    World_Teardown(p);
    if (p[5] != 0) {
        ParticleEffectMgr_DetachAll(gParticleEffectMgr);
        Audio_ResetVoiceRecords();
        fn_801C3924(gEffectTable);
        fn_801BDA0C(gEffectEntryList);
    }
    fn_801D8D7C();
    fn_80169AA8(gTextureCache);
    TextureDescribe(gTextureCache, 1);
    p[4] = 0;
    p[5] = 0;
}

// 0x8012AAA4
void fn_8012AAA4(u8* world) {
    fn_801F5528();
    *(s32*)(world + 0x10C) = 1;
}

}  // extern "C"
