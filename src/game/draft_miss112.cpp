// Misc decompiled functions: effect-pool entry unlink, part-slot init, lightning tower, matchup/inspect UI, level preload, ...
#include <math.h>
#include <stdint.h>

#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;

extern "C++" {

BOOL  SaveFileExists(const char* dir, const char* file);              // 0x80011960

}

extern "C" {

void  PartSetDef(PartInstance* p, s32 def);                            // 0x8021D43C
void  PartSetDefect(u8* p, s32 d);                                     
void  PartSetEnhancement(u8* p, s32 e);
void  PartSetHealth(PartInstance* p, s32 hp);
void  PartSetQuality(PartInstance* p, s32 q);
void  PartSetTier(PartInstance* p, u8 tier);
s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);         // 0x80209E70

void* ScreenSetFindWidget(void* set, u32 hash);
void* ScreenSetsCurrent(void* sets);                                   // 0x8018D1E4

s32   SpecPower(const u8* spec);                                       // 0x8021B25C

void  UIPlayAnim(void* el, u32 anim);                                  // 0x8019BE40

void  UISetText(void* el, const char* text, s32 a);
void* UIWidgetFindChild(void* widget, u32 hash);                       // 0x80199AEC

void* MemAllocCounted(s32 n);                                              // 0x801D40E0

void* AudioListeners_Reset(void* v);                                            // 0x80209814

void* memset(void* p, int c, unsigned long n);

extern "C++" void* gScreenSets;    // 0x805FB654
extern "C++" StringTable* gStringTable;   // 0x805FB910

extern const char gEmptyString[];  // 0x805F8200 (empty string)

extern u8*  lbl_805FB8D8;          // 0x805FB8D8 (effect pool: 0xFF entries of 0x80 bytes, free list at +0x7F80, count at +0x837C)
extern void* gVoiceSfxHandle;         // 0x805FBBAC

extern f32  lbl_80600020;          // 0x80600020 (0.0f)

}

static const u32 kHashDeactivate = 0xF5A9CE6Cu;   // "deactivate"
static const u32 kHashConnecting = 0x42AFE7BCu;   // "connecting"
static const u32 kHashAttention = 0x4CE15F62u;    // "attention"
static const u32 kHashAlertSound = 0xB74304F3u;   // "ui_general_action_alert"

// Returns the effect-pool record for a handle (low byte = index, high byte = generation), or NULL.
static u8* PoolRecord(u16 h) {
    u8 idx = (u8)h;
    if (idx < 0xFF && ((h >> 8) & 0xFF) != 0) return lbl_805FB8D8 + ((u32)idx << 7);
    return NULL;
}

extern "C" {

// 0x801E93EC
// Unlinks an effect-pool entry from the doubly linked list (head at +0, tail at +2, count at +4;
// entry links at +0x78/+0x7A, own handle at +0x7C), clears the pool record and returns its index
// to the free list.
void fn_801E93EC(u8* list, u8* entry) {
    if (*(u16*)(list + 6) & 1) return;
    u16 h = *(u16*)(entry + 0x7C);
    u16 head = *(u16*)(list + 0);
    if (h == head) {
        if (head == *(u16*)(list + 2)) {
            *(u16*)(list + 2) = 0xFFFF;
            *(u16*)(list + 0) = 0xFFFF;
        } else {
            u8* next = PoolRecord(*(u16*)(entry + 0x78));
            *(u16*)(next + 0x7A) = 0xFFFF;
            *(u16*)(list + 0) = *(u16*)(next + 0x7C);
        }
    } else if (h == *(u16*)(list + 2)) {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        *(u16*)(prev + 0x78) = 0xFFFF;
        *(u16*)(list + 2) = *(u16*)(prev + 0x7C);
    } else {
        u8* prev = PoolRecord(*(u16*)(entry + 0x7A));
        u8* next = PoolRecord(*(u16*)(entry + 0x78));
        *(u16*)(prev + 0x78) = *(u16*)(next + 0x7C);
        *(u16*)(next + 0x7A) = *(u16*)(prev + 0x7C);
    }
    u8* pool = lbl_805FB8D8;
    s32 valid = 0;
    if ((u8)h < 0xFF && ((h >> 8) & 0xFF) != 0 && *(u16*)(pool + ((u32)(u8)h << 7) + 0x7C) == h) valid = 1;
    if (valid) {
        u32 off = ((u32)h << 7) & 0x7F80;
        memset(pool + off, 0, 0x64);
        u8* rec = pool + off;
        *(s32*)(rec + 0x64) = 0;
        *(s32*)(rec + 0x68) = 0;
        *(s32*)(rec + 0x6C) = 0;
        *(f32*)(rec + 0x70) = lbl_80600020;
        *(u16*)(rec + 0x78) = 0xFFFF;
        *(u16*)(rec + 0x7A) = 0xFFFF;
        *(u16*)(rec + 0x7C) = 0xFFFF;
        *(s32*)(rec + 0x74) = 0;
        *(u8*)(rec + 0x7E) = 0;
        *(u8*)(rec + 0x7F) = 0;
        if (*(s32*)(pool + 0x837C) + 1 != 0xFF) {
            s32 n = *(s32*)(pool + 0x837C) + 1;
            *(s32*)(pool + 0x837C) = n;
            *(s32*)(pool + 0x7F80 + n * 4) = (u8)h;
        }
    }
    *(u16*)(list + 4) = (u16)(*(u16*)(list + 4) - 1);
}

// 0x8020EDF0
// Initializes the five part slots of an opponent record from a spec: calls virtual +0xC first,
// fills each slot's inline PartInstance (def, quality, tier, defect, enhancement), sets every
// part to full health, then copies the id, the two flags and the spec power.
void Opponent_InitPartSlots(u8* dst, u8* src) {
    struct SlotSrc { u8 def, quality, tier, defect, enh; };
    static const SlotSrc kSlots[5] = {
        {0x14, 0x35, 0x3F, 0x20, 0x44},
        {0x2C, 0x42, 0x41, 0x24, 0x43},
        {0x30, 0x38, 0x37, 0x10, 0x39},
        {0x1C, 0x34, 0x36, 0x18, 0x40},
        {0x0C, 0x3D, 0x3C, 0x28, 0x3E},
    };
    typedef void (*Fn)(u8*);
    (*(Fn*)(*(u8**)dst + 0xC))(dst);
    for (s32 i = 0; i < 5; i++) {
        const SlotSrc& s = kSlots[i];
        if (*(s32*)(src + s.def) != -1) {
            u8* inst = dst + 0x4C + i * 0x30;
            *(u8**)(dst + 4 + i * 4) = inst;
            PartSetDef((PartInstance*)inst, *(s32*)(src + s.def));
            PartSetQuality(*(PartInstance**)(dst + 4 + i * 4), *(s8*)(src + s.quality));
            PartSetTier(*(PartInstance**)(dst + 4 + i * 4), *(u8*)(src + s.tier));
            PartSetDefect(*(u8**)(dst + 4 + i * 4), *(s32*)(src + s.defect));
            if (*(u8*)(src + s.enh) != 0) {
                PartDef def;
                PartDbGetDef(&def, gGameDb, *(s32*)(src + s.def));
                PartSetEnhancement(*(u8**)(dst + 4 + i * 4), def.unk20);
            }
        }
    }
    for (s32 i = 0; i < 5; i++) {
        PartInstance* p = *(PartInstance**)(dst + 4 + i * 4);
        if (p != NULL && p->defIndex != -1) {
            PartSetHealth(*(PartInstance**)(dst + 4 + i * 4), PartGetMaxHealth(p));
        }
    }
    *(s32*)(dst + 0x44) = *(s32*)(src + 0x8);
    *(u8*)(dst + 0x48) = (*(u8*)(src + 0x3A) == 0);
    *(u8*)(dst + 0x49) = (*(u8*)(src + 0x3B) == 0);
    *(s32*)(dst + 0x18) = SpecPower(src);
}

// 0x800743E0
// Script callback GetExperimentTypeFromStation: maps the station's model hash (object +0x9C ->
// +8) to the experiment type 0..11, or -1 when unknown.
u32 /*0x4D*/ GetExperimentTypeFromStation(u32 /*0x32*/ a0) {
    struct StationType { u32 hash; s32 type; };
    static const StationType kTypes[] = {
        {0x92871260u, 0}, {0x0B8E43DAu, 0}, {0x7C89734Cu, 0},            // 0x92871260 "brain_machineA"
        {0xDB05B1CCu, 1}, {0x350BD0E0u, 1}, {0x420CE076u, 1},            // 0xDB05B1CC "saw_machine_01A", 0x420CE076 "saw_machine_01B"
        {0xA3600262u, 2}, {0xD46732F4u, 2}, {0x4D6E634Eu, 2},            // 0x4D6E634E "reactor_machineA"
        {0x9B6A2315u, 3}, {0x026372AFu, 3}, {0x75644239u, 3},            // 0x9B6A2315 "robotic_evolutionA", 0x026372AF "robotic_evolutionB"
        {0xBD1461D1u, 4}, {0xCA135147u, 4}, {0x531A00FDu, 4},            // 0x531A00FD "fusion_weldingA"
        {0x9413299Eu, 5}, {0x0D1A7824u, 5}, {0x7A1D48B2u, 5},            // 0x9413299E "spirit_machineA", 0x0D1A7824 "spirit_machineB"
        {0x9709A54Au, 6}, {0xE00E95DCu, 6}, {0x7907C466u, 6},            // 0x7907C466 "astral_machineA"
        {0xBE109380u, 7}, {0xC917A316u, 7}, {0x2719C23Au, 7},            // 0x2719C23A "castle_brazier_machineA"
        {0x82BCADE3u, 8}, {0x1BB5FC59u, 8}, {0x6CB2CCCFu, 8},            // 0x82BCADE3 "staple_machineA", 0x1BB5FC59 "staple_machineB"
        {0xABDD70FCu, 9}, {0xDCDA406Au, 9}, {0x45D311D0u, 9},            // 0x45D311D0 "arm_wrestle_machineA"
        {0x011B533Au, 10}, {0xEF153216u, 10}, {0x761C63ACu, 10},         // 0xEF153216 "mystic_brew_machineA", 0x761C63AC "mystic_brew_machineB"
        {0xB0ED5F96u, 11}, {0xC7EA6F00u, 11}, {0x29E40E2Cu, 11},         // 0xB0ED5F96 "grow_juice_machineB", 0x29E40E2C "grow_juice_machineA"
    };
    u8* station = (u8*)(uintptr_t)a0;
    u32 hash = 0;
    u8* info = *(u8**)(station + 0x9C);
    if (info != NULL) hash = *(u32*)(info + 8);
    for (u32 i = 0; i < sizeof(kTypes) / sizeof(kTypes[0]); i++) {
        if (kTypes[i].hash == hash) return (u32)kTypes[i].type;
    }
    return (u32)-1;
}

// 0x8013FE90
// Script callback InitProgressScreen: plays the deactivate anim on the screen-set element at +0x74,
// pushes the "connecting" screen and, for the known progress ids, sets its text from the string
// table and sends a state message to the widget, then switches hit boxes off and plays the alert sound.
void InitProgressScreen(u32 a0) {
    typedef void (*Fn)(u8*, s32);
    u8* anim = *(u8**)((u8*)gScreenSets + 0x74);
    if (anim != NULL) UIPlayAnim(anim, kHashDeactivate);
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    u8* widget = (u8*)ScreenSetFindWidget(set, kHashConnecting);
    if (widget == NULL) return;
    UIScreen_Push(kHashConnecting);
    u8* text = (u8*)UIWidgetFindChild(widget, kHashAttention);
    u8* ctl = (u8*)UIWidgetFindChild(widget, 0xAF6D8A6Du);
    if (text == NULL || ctl == NULL) return;
    u32 strIdx;
    s32 vslot;
    switch (a0) {
        case 0xE6E5D82Fu: strIdx = 0x579; vslot = 0x2C; break;
        case 0x880B96BDu: strIdx = 0x560; vslot = 0x30; break;
        case 0x97580311u: strIdx = 0x58B; vslot = 0x30; break;
        case 0xD259F014u: strIdx = 0x57A; vslot = 0x2C; break;
        case 0x19C5DBC6u: strIdx = 0x597; vslot = 0x30; break;
        case 0x1DB3F980u: strIdx = 0x68B; vslot = 0x30; break;
        default: return;
    }
    {
        u8* t = (u8*)gStringTable;
        const char** arr = *(const char***)t;
        const char* str = gEmptyString;
        if (arr != NULL && *(u32*)(t + 0xC) > strIdx) str = arr[strIdx];
        UISetText(text, str, 1);
    }
    (*(Fn*)(*(u8**)(ctl + 0x138) + vslot))(ctl, 2);
    SetHitBoxes(0);
    if (gVoiceSfxHandle == NULL) {
        void* p = MemAllocCounted(1);
        if (p != NULL) p = AudioListeners_Reset(p);
        gVoiceSfxHandle = p;
    }
    PlaySound(kHashAlertSound, 0, 0, 0, 0, 0);
}

}  // extern "C"
