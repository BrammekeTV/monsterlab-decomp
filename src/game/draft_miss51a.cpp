// Small functions from the 0x800D-0x8005xxxx and 0x801Bxxxx-0x8020xxxx ranges (world/zone
// lookup, pad-driven list stepping, entity flag resets, part/action name lookup, UI part state).
#include "types.h"
#include "game/part.h"

// Globals (C++ linkage, defined in their owning files).
extern u8 gWorldState[];          // 0x803E6D00 (first word is a pointer to the world block)
extern "C++" s32 gZoneResourceSize;  // 0x805FB94C
extern "C++" void* gScreenSets;   // 0x805FB654
extern u8 gGame[];                // 0x803B53A0
extern u32 lbl_805FAEB8;          // pad channel
extern u8 lbl_805FB0E4;           // flag
extern "C++" u8 lbl_805FB098;           // part selection lock flag
extern "C" u8 sCombatHudLocked;
extern u8 gSaveSystem[];         // save block pointer (holds a pointer)
extern u8 gParticleEffectMgr[];         // effect manager
extern "C" s32 gCurrentMemPool;          // word, compared with -1
extern f32 lbl_805FD240;          // float constant
extern f32 lbl_805FFBC0;          // float constant (zeroed value for +0x4C)
extern void* gStoredFighterA;        // stored pointer (result of CharacterBuildFighter)
extern void* gStoredFighterB;        // stored pointer (result of CharacterBuildFighter)
extern u8 lbl_80359038[];         // vtable / data block

extern u8 gCombatHudSelection[];         // UI state block
extern s32 gPartSlotState[];      // 10 part slots

// Helper: when the status word at p+statusOff is 1 or 2, set the byte flag at p+flagOff to 1.
static void SetFlagIfStatusOne(u8* p, u32 statusOff, u32 flagOff) {
    if ((u32)(*(s32*)(p + statusOff) - 1) <= 1u) {
        *(u8*)(p + flagOff) = 1;
    }
}

extern "C" {
// Callees (addresses from config/RM7P4F/symbols.txt).
void   fn_8001AFB4(u8* p, s32 del);                  // 0x8001AFB4
BOOL  ZoneIsLoaded(void* world, s32 zone);          // 0x8012F408
void* CharacterFind(s32 id);                        // 0x800E876C
s32   WorldGetPhase(void* world);                   // 0x800D83A8
u32   PadGetButtons(s32 chan);
void  UIEvent_SendToAllScreens(u32 a0);             // src/game/draft_miss4.cpp
BOOL  SetPartSelected(s32 slot);                    // src/game/combat_hud.cpp
void* ScreenSetsCurrent(void* sets);                // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);     // 0x80198E34

void  fn_801B3C20(u8* a, u8* b);                    // 0x801B3C20
void  NodePool_FreeItem(void* list, void* item);          // 0x801EBA20
void  fn_801C83AC(u8* mgr, u8* item);               // 0x801C83AC
void  fn_801C849C(u8* mgr, u8* item);               // 0x801C849C
s32   Settings_ItemIndexInGroup(s32 arg0);                        // 0x801D329C
void  CharacterSetMonster(u8* c, u8* monster);              // 0x8004D760
void* CharacterBuildFighter(void* c, s32 a, s32 b);           // 0x8004DAF8
u8*   Entity_Enemy_Construct(u8* p, s32 a, void* b, s32 c);                           // 0x8005CC30

void  XIBaseEntity_Construct(u8* a3);                          // 0x8020EA34

}

extern "C" {

extern "C" {

}

// 0x800D8114
void fn_800D8114(u8* arg0) {
    u8* temp = *(u8**)(arg0 + 0x44);
    if (temp != NULL) {
        fn_8001AFB4(temp, 0);
        temp = *(u8**)(arg0 + 0x44);
        if (*(s32*)(temp + 0x434) != 0) {
            *(s32*)(temp + 0x434) = 0;
        }
    }
}

// 0x800E60BC
// Scans the loaded zones for the first zone entity whose type field is 0x10 and returns it (NULL if none).
void* World_FindEntityType16(void) {
    u8* found = NULL;
    s32 zone = 0;
    while (zone <= *(s32*)(*(u8**)gWorldState + 0x4) && found == NULL) {
        if (ZoneIsLoaded(gWorldState, zone) != 0) {
            u8* world = *(u8**)gWorldState;
            u8* rec = *(u8**)(world + 0x1A4) + zone * gZoneResourceSize;
            s32 i = 0;
            while (i < (s32)*(u8*)(rec + 0xAC) && found == NULL) {
                u8* entry = *(u8**)(*(u8**)(rec + 0xA8) + i * 4);
                if (*(s32*)(entry + 0x8) == 0x10) {
                    found = entry;
                }
                i += 1;
            }
        }
        zone += 1;
    }
    return found;
}

// 0x80162A70
// Eight 0x6C0-byte records: where a status word is 1 or 2, sets the matching byte flag to 1.
void fn_80162A70(u8* arg0) {
    u8* p = arg0;
    for (s32 i = 0; i < 8; i++) {
        SetFlagIfStatusOne(p, 0xD0, 0xD4);
        SetFlagIfStatusOne(p, 0x1A8, 0x1AC);
        SetFlagIfStatusOne(p, 0x280, 0x284);
        SetFlagIfStatusOne(p, 0x358, 0x35C);
        SetFlagIfStatusOne(p, 0x430, 0x434);
        SetFlagIfStatusOne(p, 0x508, 0x50C);
        SetFlagIfStatusOne(p, 0x5E0, 0x5E4);
        SetFlagIfStatusOne(p, 0x6B8, 0x6BC);
        p += 0x6C0;
    }
}

// 0x801B420C
// Pad-driven stepping through the linked list at +0x4: while button 0x200 is held, advances the current node.
void fn_801B420C(u8* arg0) {
    u32 buttons = PadGetButtons(lbl_805FAEB8);
    u8* cur = *(u8**)(arg0 + 0x4);
    if (cur != NULL) {
        fn_801B3C20(*(u8**)cur, arg0);
        if ((buttons & 0x200) != 0) {
            cur = *(u8**)(arg0 + 0x4);
            if (cur != NULL) {
                u8* next = *(u8**)(cur - 0x4);
                u8* var = (next != NULL) ? next + 0x8 : NULL;
                NodePool_FreeItem(*(void**)(arg0 + 0x8), cur);
                *(u8**)(arg0 + 0x4) = var;
                if (var == NULL) {
                    *(u8*)arg0 = 0;
                }
            } else {
                *(u8*)arg0 = 0;
            }
        }
    }
}

// 0x801BB478
// Resets the record's state; when arg1 is set and the +0xC index is valid, keeps the 0x80 state bit.
void fn_801BB478(u8* arg0, s32 arg1) {
    s32 flags = *(s32*)(arg0 + 0x28) & ~0x81;
    *(s32*)(arg0 + 0x28) = flags;
    if (arg1 != 0 && *(s32*)(arg0 + 0xC) > -1) {
        *(s32*)(arg0 + 0x28) = flags | 0x80;
    } else {
        *(s32*)(arg0 + 0x4) = -1;
        *(s32*)(arg0 + 0xC) = -1;
    }
    f32 sp14 = *(f32*)(arg0 + 0x3C);
    f32 sp8 = *(f32*)(arg0 + 0x40);
    f32 spC = *(f32*)(arg0 + 0x44);
    f32 sp10 = *(f32*)(arg0 + 0x48);
    *(s32*)(arg0 + 0x8) = -1;
    *(s32*)(arg0 + 0x28) = *(s32*)(arg0 + 0x28) & 0x80;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x20) = 0;
    *(f32*)(arg0 + 0x4C) = lbl_805FFBC0;
    *(f32*)(arg0 + 0x2C) = sp14;
    *(f32*)(arg0 + 0x30) = sp8;
    *(f32*)(arg0 + 0x34) = spC;
    *(f32*)(arg0 + 0x38) = sp10;
}

// 0x801D3A60
// Returns the count from Settings_ItemIndexInGroup minus one.
s32 fn_801D3A60(s32 arg0) {
    return Settings_ItemIndexInGroup(arg0) - 1;
}

// 0x801ECD1C
// Entry arg1 (0xC8-byte records) gets its item at +0x88 released via the effect manager (arg2 != 0 selects
// fn_801C83AC, else fn_801C849C) and its slots cleared; if no item is held, clears the +0x68 flag.
void fn_801ECD1C(u8* arg0, s32 arg1, s32 arg2) {
    if (arg1 >= 0 && arg1 < *(s32*)arg0) {
        s32 off = arg1 * 0xC8;
        u8* rec = *(u8**)(arg0 + 0x4) + off;
        u8* item = *(u8**)(rec + 0x88);
        if (item != NULL) {
            if (arg2 != 0) {
                fn_801C83AC(gParticleEffectMgr, item);
            } else {
                fn_801C849C(gParticleEffectMgr, item);
            }
            rec = *(u8**)(arg0 + 0x4) + off;
            *(void**)(rec + 0x88) = NULL;
            *(s32*)(rec + 0x68) = 0;
            *(s32*)(rec + 0xA8) = 0;
            return;
        }
        if (*(s32*)(rec + 0x68) != 0) {
            *(s32*)(rec + 0x68) = 0;
            *(s32*)(*(u8**)(arg0 + 0x4) + off + 0xA8) = 0;
        }
    }
}

// 0x8003E000
// Looks up two fixed characters, binds each to its arg with CharacterSetMonster and stores the results in gStoredFighterA/20.
void Battle_StoreFighters(u8* arg0, u8* arg1, u8* arg2) {
    u8* c1 = (u8*)CharacterFind((s32)0x9C2CDBD4u);
    u8* c2 = (u8*)CharacterFind((s32)0xE9A6975Bu);
    CharacterSetMonster(c1, arg1);
    gStoredFighterA = CharacterBuildFighter(c1, 0, 0);
    CharacterSetMonster(c2, arg2);
    gStoredFighterB = CharacterBuildFighter(c2, 0, 1);
}

// 0x80046F5C
// Resets the part-selection UI state: sends the UI reset event, clears the lock flags and all 10 part slots, selects slot 4.
void CombatHud_ResetSelection(void) {
    UIEvent_SendToAllScreens(0xD00B7E35u);
    lbl_805FB098 = 0;
    *(s32*)(gCombatHudSelection + 0x0) = 0x4E;
    *(u8*)(gCombatHudSelection + 0x4) = 0;
    *(s32*)(gCombatHudSelection + 0x8) = 4;
    sCombatHudLocked = 0;
    for (s32 i = 0; i < 10; i++) {
        gPartSlotState[i] = -1;
    }
    SetPartSelected(4);
}

// 0x8004B604
// Initialises the entity block: vtable, sub-object at +0xC48, zeroed fields and, for a valid +0x4 link, flags it.
void Entity_CompositeCharacter_Construct(u8* arg0, s32 type, u8* rec, s32 reset) {
    Entity_Enemy_Construct(arg0, type, rec, reset);
    XIBaseEntity_Construct(arg0 + 0xC48);
    u8* temp6 = *(u8**)(arg0 + 0x4);
    *(u8**)(arg0 + 0x0) = (u8*)lbl_80359038;
    *(u8**)(arg0 + 0xC48) = (u8*)lbl_80359038 + 0xDC;
    *(s32*)(arg0 + 0xC4C) = 0;
    *(u8*)(arg0 + 0xC82) = 1;
    *(u8*)(arg0 + 0xC83) = 1;
    *(u8*)(arg0 + 0xC85) = 0;
    *(u8*)(arg0 + 0xC86) = 0;
    if (temp6 != NULL) {
        *(s32*)(temp6 + 0x1C) = *(s32*)(temp6 + 0x1C) | 0x2000;
        *(u8*)(temp6 + 0x34) = 0xD;
    }
    if (gCurrentMemPool != -1) {
        *(s32*)(arg0 + 0xC50) = 0;
        *(s32*)(arg0 + 0xC6C) = 0;
        *(s32*)(arg0 + 0xC54) = 0;
        *(s32*)(arg0 + 0xC70) = 0;
        *(s32*)(arg0 + 0xC58) = 0;
        *(s32*)(arg0 + 0xC74) = 0;
        *(s32*)(arg0 + 0xC5C) = 0;
        *(s32*)(arg0 + 0xC78) = 0;
        *(s32*)(arg0 + 0xC60) = 0;
        *(s32*)(arg0 + 0xC7C) = 0;
        *(s32*)(arg0 + 0xC64) = 0;
        *(s32*)(arg0 + 0xC68) = 0;
        *(u8*)(arg0 + 0xC84) = 0;
        *(u8*)(arg0 + 0xC80) = 0;
        *(u8*)(arg0 + 0xC81) = 0;
        *(f32*)(arg0 + 0xC88) = lbl_805FD240;
        *(u8*)(arg0 + 0xC87) = 0;
    }
}

// 0x80050F88
// True when the screen set has the widget 0xBEF77BAE, the save block's +0xA1C field is zero, the
// lbl_805FB0E4 flag is set and the world phase is not 4.
BOOL fn_80050F88(void) {
    BOOL result = FALSE;
    if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL &&
        *(s32*)(*(u8**)gSaveSystem + 0xA1C) == 0 &&
        lbl_805FB0E4 != 0 &&
        WorldGetPhase(gGame + 0xD5F0) != 4) {
        result = TRUE;
    }
    return result;
}

}  // extern "C"
