// Fixed m2c drafts from build/drafts/draft_miss61.cpp (batch 61b), verified against the asm.
// Text-table lookups, save/tier helpers, a table-slot compactor and small world/event helpers.
#include "types.h"
#include "game/part.h"

extern "C++" u8 gGame[];                        // 0x803B53A0

extern "C++" void* gEventMgr;                   // 0x805FB6C8
extern "C++" f32 gDebrisVolumeUnit;             // 0x805FB2DC
extern "C++" u8* gEventTargetList;                  // world/event block pointer

extern "C++" u8 lbl_805FB210;                   // flag byte
extern "C++" s32 lbl_805FB2D8;                  // counter
extern "C++" void* gTextureCache;                // handle passed to fn_80169AA8 / TextureDescribe
extern "C++" u8 gParticleEffectMgr[];
extern "C++" u8 gEffectEntryList[];
extern "C++" u8 gEffectTable[];
extern "C++" u8 gCamera[];
extern "C++" f32 lbl_805FEE40;
extern "C++" f32 lbl_805FEE60;
extern "C++" f32 lbl_805FEE64;
extern "C++" f32 lbl_805FEE68;
extern "C++" f32 lbl_805FEE6C;

extern const char gStrNotFoundUpper[];               // "NOT FOUND"
extern const char lbl_80375950[];               // SysSprintf format string

extern "C" {

int  SysSprintf(char* buf, const char* fmt, ...);
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d); // 0x801BA190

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

// 0x80124824
// Adds a volume contribution to gDebrisVolumeUnit depending on the entry type at +0xC
// (0, 4 or 7), then bumps the counter at lbl_805FB2D8. Always returns 1.
s32 Debris_AddVolume(u8* p) {
    s32 type = *(s32*)(p + 0xC);
    if (type == 4) {
        f32 t = *(f32*)(p + 0x3C) * *(f32*)(p + 0x40);
        t = *(f32*)(p + 0x44) * t;
        gDebrisVolumeUnit = gDebrisVolumeUnit + t;
    } else if (type == 7) {
        f32 t = *(f32*)(p + 0x6C) * *(f32*)(p + 0x70);
        t = *(f32*)(p + 0x74) * t;
        gDebrisVolumeUnit = gDebrisVolumeUnit + t;
    } else if (type == 0) {
        f32 f2 = *(f32*)(p + 0x3C);
        bool inRange = (f2 > lbl_805FEE60) && (f2 < lbl_805FEE64);
        if (inRange || !(f2 >= lbl_805FEE40)) f2 = lbl_805FEE68;
        f32 t = lbl_805FEE6C * f2;
        t = t * f2;
        t = f2 * t;
        gDebrisVolumeUnit = gDebrisVolumeUnit + t;
    }
    lbl_805FB2D8 = lbl_805FB2D8 + 1;
    return 1;
}

// Queues event 0x7E57AD29 for the entry at world+count*4 (count at +0x104, max 0x40), then sets the
// count to 0x40.
static void SendQueuedEvent(u8* world) {
    s32 count = *(s32*)(world + 0x104);
    if (count >= 0x40) return;
    void* target = (void*)(uintptr_t)*(u32*)(world + count * 4);
    EventSend(gEventMgr, target, NULL, 0x7E57AD29u, 0, 0, 1, 1);
    *(s32*)(world + 0x104) = 0x40;
}

// 0x8012660C
void WiiSelector_SetPaused(s32 v) {
    u8* world = gEventTargetList;
    *(s32*)(world + 0x14C) = v;
    if (v == 0) return;
    SendQueuedEvent(world);
}

// 0x80126684
void WiiSelector_SetActive(s32 v) {
    u8* world = gEventTargetList;
    *(s32*)(world + 0x148) = v;
    if (v != 0) {
        *(s32*)(world + 0x14C) = 0;
        return;
    }
    SendQueuedEvent(world);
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
