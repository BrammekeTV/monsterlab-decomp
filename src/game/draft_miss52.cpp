// Misc functions from the m2c draft batch "miss52": projectile/spell-effect helpers, fighter
// bookkeeping and HUD priority lists in 0x8001xxxx-0x8012xxxx plus two engine helpers.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8*   GetGlobalSettings(void);                                          // 0x801D2BF8

void* World_FindEntityType16(void);                                                // 0x800E60BC

void  Entity_UnregisterOnDespawn(u8* p, s32 mode);   // 0x80062F58
void  fn_801C4B90(u8* obj, f32* a, f32* b, s32 c, s32 d, u32 e);        // 0x801C4B90
void  EffectTable_FreeTrail(u8* tbl, u8* obj);                                    // 0x801C3E7C
void   EffectTable_FreeBeam(u8* tbl, void* handle);                                 // 0x801C3E88
void  fn_801C5CC0(u8* obj, f32* a, f32* b);                             // 0x801C5CC0
void  SoundVoiceHandle_Release(s32 h);

void  fn_801E839C(u8* p);                                               // 0x801E839C
void  fn_801DB398(u8* a, u32 hash, u8* b);                     // 0x801DB398
s32   World_RecordZoneResource(u8* world, u8* obj, s32 a);                           // 0x8012E7B0
void  LightRemoveFromWorld(u8* h);                                               // 0x800634D0
void  LightDestroy(u8* h);                                               // 0x80063520

extern u8   gWorldState[];          // 0x803E6D00

extern u8   gScriptCtx[];         // 0x803C4298 (+4: camera object with vtable)
extern u8   lbl_803C5240[];         // 0x803C5240
extern u8   gEffectTable[];         // 0x8047C7AC

extern "C++" s32  lbl_805FB090;           // 0x805FB090 (call counter, small_8004b.cpp)
extern "C++" void* lbl_805FB094;          // 0x805FB094 (cached pointer, small_8004b.cpp)
extern "C++" u8   lbl_805FB098;           // 0x805FB098
extern "C" u8   sCombatHudLocked[];         // 0x805FB099
extern "C" u8   sCombatHudActionReady[];         // 0x805FB09C (per action ready flags)
extern u32  gLastDisabledHudInput;           // 0x805FB0A0
extern s32  lbl_805FB0A4;           // 0x805FB0A4
extern u8   lbl_805FB0A8[];         // 0x805FB0A8
extern u8   lbl_805FB0A9[];         // 0x805FB0A9
extern u8   lbl_805FB0AA[];         // 0x805FB0AA
extern s32  lbl_805FB0B0[];         // 0x805FB0B0
extern s32  lbl_805FB0B8;           // 0x805FB0B8
extern u8   sCombatHudDefectShown;           // 0x805FB0BC
extern u8   sCombatHudEnhancementShown;           // 0x805FB0BD
extern u8 gSelectionHudVisible;         // 0x805FB0BE
extern u8   lbl_805FB0BF;           // 0x805FB0BF
extern u8   lbl_805FB0C0;           // 0x805FB0C0
extern s32  lbl_805F8658;           // 0x805F8658
extern u8   sCombatHudEnabled;           // 0x805F865C
extern u8 lbl_805F865D;         // 0x805F865D

extern u8*  gBattleScene;           // 0x805FB014 (battle camera object)

extern u8*  gEventTargetList;           // 0x805FB2E8

extern "C++" struct StringTable* gStringTable;           // 0x805FB910
}

extern "C++" s32   gZoneResourceSize;   // 0x805FB94C

extern "C++" s32   gSelectedPart;       // 0x805F8650
extern "C++" s32   gHighlightedAction;  // 0x805F8654

extern "C" {

// 0x80044CDC
// Resets the combat part-selection HUD state (lbl_803C5240 block and the 0x805FB0xx flags) and,
// if the battle camera object has a view record (+0x4D4), copies its two pose triples/quads.
void* CombatHudState_Init(void* arg) {
    u8* b = lbl_803C5240;
    lbl_805FB090 = 0;
    lbl_805FB094 = NULL;
    gSelectedPart = -1;
    lbl_805FB098 = 0;
    *(u8*)(b + 0x60) = 0;
    *(s32*)(b + 0x64) = 4;
    *(s32*)(b + 0x5c) = 0x4e;
    sCombatHudLocked[0] = 0;
    *(f32*)(b + 0x68) = 0.0f;
    *(f32*)(b + 0x6c) = 0.0f;
    *(f32*)(b + 0x70) = 0.0f;
    *(f32*)(b + 0x74) = 0.0f;
    *(f32*)(b + 0x78) = 0.0f;
    *(f32*)(b + 0x7c) = 0.0f;
    *(f32*)(b + 0x80) = 0.0f;
    *(f32*)(b + 0x84) = 0.0f;
    *(f32*)(b + 0x88) = 0.0f;
    *(f32*)(b + 0x8c) = 1.0f;
    *(f32*)(b + 0x90) = 0.0f;
    *(f32*)(b + 0x94) = 0.0f;
    *(f32*)(b + 0x98) = 0.0f;
    *(f32*)(b + 0x9c) = 1.0f;
    gHighlightedAction = -1;
    gLastDisabledHudInput = 0;
    lbl_805FB0A4 = 0;
    lbl_805FB0A8[0] = 0;
    lbl_805FB0A9[0] = 0;
    lbl_805FB0AA[0] = 0;
    lbl_805F8658 = -1;
    lbl_805FB0B8 = 0;
    sCombatHudDefectShown = 0;
    sCombatHudEnhancementShown = 0;
    sCombatHudEnabled = 1;
    ((u8*)&gSelectionHudVisible)[0] = 0;
    ((u8*)&lbl_805F865D)[0] = 1;
    lbl_805FB0BF = 0;
    lbl_805FB0C0 = 0;
    sCombatHudActionReady[0] = 1;
    sCombatHudActionReady[1] = 1;
    lbl_805FB0B0[0] = 1;
    for (s32 i = 0; i < 10; i++) *(s32*)(b + 0xa0 + i * 4) = -1;
    lbl_805FB0B0[1] = 1;
    *(s32*)(b + 0xc8) = 0;
    *(s32*)(b + 0xcc) = 0;
    *(s32*)(b + 0xd0) = 0;
    *(s32*)(b + 0xd4) = 0;
    for (s32 i = 0; i < 10; i++) *(s32*)(b + 0x28 + i * 4) = -1;
    u8* cam = *(u8**)(gBattleScene + 0x4d4);
    if (cam != NULL) {
        u8* v = *(u8**)(cam + 4);
        *(f32*)(b + 0x68) = *(f32*)(v + 0x0);
        *(f32*)(b + 0x6c) = *(f32*)(v + 0x4);
        *(f32*)(b + 0x70) = *(f32*)(v + 0x8);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x74) = *(f32*)(v + 0x0);
        *(f32*)(b + 0x78) = *(f32*)(v + 0x4);
        *(f32*)(b + 0x7c) = *(f32*)(v + 0x8);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x80) = *(f32*)(v + 0xc);
        *(f32*)(b + 0x84) = *(f32*)(v + 0x10);
        *(f32*)(b + 0x88) = *(f32*)(v + 0x14);
        *(f32*)(b + 0x8c) = *(f32*)(v + 0x18);
        v = *(u8**)(cam + 4);
        *(f32*)(b + 0x90) = *(f32*)(v + 0xc);
        *(f32*)(b + 0x94) = *(f32*)(v + 0x10);
        *(f32*)(b + 0x98) = *(f32*)(v + 0x14);
        *(f32*)(b + 0x9c) = *(f32*)(v + 0x18);
    }
    return arg;
}

// sum of the 13 global-settings counters at +0x34..+0x64 (all s32)
static s32 SettingsFighterTotal(void) {
    s32 a = *(s32*)(GetGlobalSettings() + 0x4c);
    s32 b = *(s32*)(GetGlobalSettings() + 0x34);
    s32 c = *(s32*)(GetGlobalSettings() + 0x50);
    b += a;
    a = *(s32*)(GetGlobalSettings() + 0x54);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x58);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x5c);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x60);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x64);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x38);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x3c);
    b = c + b;
    c = *(s32*)(GetGlobalSettings() + 0x40);
    b = a + b;
    a = *(s32*)(GetGlobalSettings() + 0x44);
    b = c + b;
    s32 d = *(s32*)(GetGlobalSettings() + 0x48);
    return d + (a + b);
}

// 0x8004CEE8
// For every slot 0..total (total = sum of the settings counters), finds the zone assigned to it
// (slot == total -> zone 0; else the +0xB0 table entry when its kind is 6) and calls virtual
// +0x18 on each of that zone's entities flagged 0x2000 with a non-zero low-2-bit mask.
void fn_8004CEE8(void* arg) {
    for (s32 i = 0; i < SettingsFighterTotal() + 1; i++) {
        s32 zone = -1;
        if (i == SettingsFighterTotal()) {
            zone = 0;
        } else {
            u8* e = *(u8**)(gWorldState + 0xb0) + i * 0x30;
            if (*(s32*)(e + 4) == 6) zone = *(s32*)(e + 8);
        }
        if (zone < 0) continue;
        u8* zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize;
        s32 n = *(s32*)(zr + 0x94) + *(s32*)(zr + 0x98);
        for (s32 k = 0; k < n; k++) {
            zr = *(u8**)(*(u8**)gWorldState + 0x1a4) + zone * gZoneResourceSize;
            s32 split = *(s32*)(zr + 0x94);
            u8* ent;
            u8* rec;
            if (k < split) {
                ent = *(u8**)(*(u8**)(zr + 0x120) + k * 4);
                rec = *(u8**)(zr + 0x8c) + k * 0x40;
            } else {
                s32 m = k - split;
                ent = *(u8**)(*(u8**)(zr + 0x12c) + m * 4);
                rec = *(u8**)(zr + 0x90) + m * 0x40;
            }
            if ((*(u32*)(rec + 0x1c) & 0x2000) && (*(u32*)(rec + 0x20) & 3) && ent != NULL)
                (*(void (**)(u8*, void*))(*(u8**)ent + 0x18))(ent, arg);
        }
    }
}

// 0x80068B50
// Tears down a spawned object's attachments: removes its two possible effect handles (+0x234 /
// +0x238, with the box centred on its position +/- the offset at +0x188), sound, hooks, zone
// registrations; if `notify` is set also calls World_RecordZoneResource for the world.
void fn_80068B50(u8* p, s32 notify) {
    if (*(u8**)(p + 0x234) != NULL) {
        u8* pos = *(u8**)(p + 4);
        f32 hi[3], lo[3];
        hi[0] = *(f32*)(pos + 0) + *(f32*)(p + 0x188);
        hi[1] = *(f32*)(pos + 4) + *(f32*)(p + 0x18c);
        hi[2] = *(f32*)(pos + 8) + *(f32*)(p + 0x190);
        pos = *(u8**)(p + 4);
        lo[0] = *(f32*)(pos + 0) - *(f32*)(p + 0x188);
        lo[1] = *(f32*)(pos + 4) - *(f32*)(p + 0x18c);
        lo[2] = *(f32*)(pos + 8) - *(f32*)(p + 0x190);
        u8* h = *(u8**)(p + 0x234);
        fn_801C4B90(h, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)h + 4)));
        h = *(u8**)(p + 0x234);
        fn_801C4B90(h, hi, lo, 0, 0, (u32)(*(u8**)(*(u8**)h + 4)));
        EffectTable_FreeTrail(gEffectTable, *(u8**)(p + 0x234));
        *(u8**)(p + 0x234) = NULL;
    } else if (*(u8**)(p + 0x238) != NULL) {
        u8* pos = *(u8**)(p + 4);
        f32 hi[3], lo[3];
        hi[0] = *(f32*)(pos + 0) + *(f32*)(p + 0x188);
        hi[1] = *(f32*)(pos + 4) + *(f32*)(p + 0x18c);
        hi[2] = *(f32*)(pos + 8) + *(f32*)(p + 0x190);
        pos = *(u8**)(p + 4);
        lo[0] = *(f32*)(pos + 0) - *(f32*)(p + 0x188);
        lo[1] = *(f32*)(pos + 4) - *(f32*)(p + 0x18c);
        lo[2] = *(f32*)(pos + 8) - *(f32*)(p + 0x190);
        fn_801C5CC0(*(u8**)(p + 0x238), hi, lo);
        EffectTable_FreeBeam(gEffectTable, *(u8**)(p + 0x238));
        *(u8**)(p + 0x238) = NULL;
    }
    if (*(s32*)(p + 0x250) != -1) {
        SoundVoiceHandle_Release(*(s32*)(p + 0x250));
        *(s32*)(p + 0x250) = -1;
    }
    Entity_UnregisterOnDespawn(p, 0);
    fn_801E839C(p + 0xfc);
    u8* q = *(u8**)(p + 0x228);
    if (q != NULL) {
        u32 key = *(u32*)(q + 0x104);
        if (key != 0) {
            u8* w = *(u8**)(p + 0x254);
            if (w != NULL) {
                // r6 (4th arg) was not set before this call in the original: caller leftover
                fn_801DB398(*(u8**)(*(u8**)gWorldState + 0x1a4) + 0xe4, key, w);
                *(u8**)(p + 0x254) = NULL;
            }
            *(s32*)(p + 0x90) = 0;
        }
    }
    u32 flags = *(u32*)(p + 0xb8);
    if ((flags & 1) && !(flags & 2)) {
        fn_801DB398(*(u8**)(*(u8**)gWorldState + 0x1a4) + 0xe4, 0xBE8520ABu, p);
        *(u32*)(p + 0xb8) |= 2;
        if (notify != 0) World_RecordZoneResource(gWorldState, p, 0);
    }
    u8* hook = *(u8**)(p + 0x25c);
    if (hook != NULL) {
        LightRemoveFromWorld(hook);
        LightDestroy(*(u8**)(p + 0x25c));
        *(u8**)(p + 0x25c) = NULL;
    }
    *(s32*)(p + 0x23c) = 0;
    *(s32*)(p + 0x248) = 0;
}

// 0x8012649C
// Camera/pose helper: takes the two vectors of the current slot (gEventTargetList +0x118/+0x11C entries,
// +8..+0x10), lets the entity from World_FindEntityType16 offset the second by its virtual +0xC vector, then
// hands the pair to the gScriptCtx object (virtual +0x2C, +0xC(6), +0x30(1.5)) and sets flag +0x10C.
void fn_8012649C(void) {
    u8* g = gEventTargetList;
    f32 a[3], b[3];
    u8* e0 = *(u8**)(g + *(s32*)(g + 0x110) * 8 + 0x118);
    a[0] = *(f32*)(e0 + 0x8);
    a[1] = *(f32*)(e0 + 0xc);
    a[2] = *(f32*)(e0 + 0x10);
    u8* e1 = *(u8**)(g + *(s32*)(g + 0x110) * 8 + 0x11c);
    b[0] = *(f32*)(e1 + 0x8);
    b[1] = *(f32*)(e1 + 0xc);
    b[2] = *(f32*)(e1 + 0x10);
    u8* o = (u8*)World_FindEntityType16();
    if (o != NULL) {
        u8 saved = *(u8*)(o + 0x54);
        f32 off[3];
        *(u8*)(o + 0x54) = 1;
        (*(void (**)(u8*, f32*, f32*, f32))(*(u8**)o + 0xc))(o, a, off, 0.0f);
        b[0] = a[0] + off[0];
        b[1] = a[1] + off[1];
        b[2] = a[2] + off[2];
        *(u8*)(o + 0x54) = saved;
    }
    u8* q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, f32*, f32*))(*(u8**)q + 0x2c))(q, a, b);
    q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, s32))(*(u8**)q + 0xc))(q, 6);
    q = *(u8**)(gScriptCtx + 4);
    (*(void (**)(u8*, f32))(*(u8**)q + 0x30))(q, 1.5f);
    *(u8*)(gEventTargetList + 0x10c) = 1;
}

}  // extern "C"
