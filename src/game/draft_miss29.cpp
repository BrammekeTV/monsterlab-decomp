// Monster Lab: menu name entry, matchup UI, score table, monster name copy, mystic brew hide
// helpers, music play and multiplayer cleanup. Small functions verified against the asm.
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void* gScreenSets;  // 0x805FB654

extern "C" {

// Prototypes of callees (defined elsewhere).
void* CharacterFind(s32 id);                                   // 0x800E876C

void PartCopy(const PartInstance* src, PartInstance* dst);     // 0x8021EE9C
void* ScreenSetFindWidget(void* set, u32 hash);                // 0x80198E34
void* ScreenSetsCurrent(void* sets);                           // 0x8018D1E4
u32 StringHash(const char* s);                                 // 0x801EB704

void* UIWidgetFindChild(void* widget, u32 hash);               // 0x80199AEC
void UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38
void* WorldFindLocator(void* world, u32 hash);                 // 0x8012AA50
BOOL ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

void fn_8010A374(void);                                        // 0x8010A374

s32 fn_801E9678(void* list, void* handle);                     // 0x801E9678
void* TaskList_FindByKey(void* p, u32 hash, s32 size);                // 0x801E9D18

void fn_802209D0(void (*cb)(void));                            // 0x802209D0
void fn_80220A1C(s32 a);                                       // 0x80220A1C
void OSUnlockMutex(u8* p);                                       // 0x8023A68C
void DWC_ClearError(void);                                        // 0x802E4970

// Globals.
extern u8 gWorldState[];                 // 0x803E6D00

extern u8 gScoreTriggers[];                // 0x803C5DB0 (score trigger table, 0x8C bytes per entry, count at +0xAF0)
extern u8 gConnectionLock[];                // 0x80556AB0
extern u8 gNetLock[];                // 0x80556AC8

extern u8 gNameSpaceChar;                  // 0x805F8280 (character appended by NameAddSpace)

extern u8* lbl_805FAF78;                 // 0x805FAF78 (monster / name record pointer)
extern u8* lbl_805FAFE8;                 // 0x805FAFE8 (monster record pointer)
extern u8 sMatchupConnecting;                  // 0x805FB3B2

extern f32 sMatchupConnectTime;                 // 0x805FB3D8

extern void* lbl_805FB964;               // 0x805FB964 (movie player)
extern s32 gConnectionNesting;                 // 0x805FBB48
extern s32 lbl_805FBB6C;                 // 0x805FBB6C

extern f32 lbl_805FEFB4;                 // 0x805FEFB4

// Appends one character to the name buffer (max 15 letters; past that it overwrites the last slot).
static void NameAppendChar(u8 c) {
    u8* name = lbl_805FAF78;
    if (name == NULL) return;
    s32 count = *(s32*)(name + 0xBF8);
    if (count == 0 && c == 0x20) return;
    if (c == 0) return;
    if (count < 0xF) {
        *(u8*)(name + 0xAE8 + count) = c;
        count += 1;
        *(s32*)(name + 0xBF8) = count;
        *(u8*)(name + 0xAE8 + count) = 0;
    } else {
        *(u8*)(name + 0xAE7 + count) = c;
    }
}

// 0x8013DC54
// Switches the matchup status widget animation (arg 1 = fighting, otherwise idle) when the state changes.
void MatchupShowStatus(u32 arg0) {
    if (sMatchupConnecting == arg0) return;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return;
    void* w = ScreenSetFindWidget(set, 0x9631294Eu);
    if (w == NULL || UIWidgetFindChild(w, 0x4DD41D3Du) == NULL || UIWidgetFindChild(w, 0xDE4906B0u) == NULL) return;
    if (arg0 == 1) {
        UIWidgetPlayAnim(w, 0xBFD893EFu);
        sMatchupConnectTime = lbl_805FEFB4;
    } else {
        UIWidgetPlayAnim(w, 0x77C91068u);
    }
    sMatchupConnecting = (u8)arg0;
}

// 0x801F28C8
// Stops the bouncing alpha on an overlay mesh: looks up the mesh entry by its name in the zone list.
void MeshStopBouncingOverlayAlpha(void* a0, void* a1) {
    if (a1 == NULL) return;
    u8 zone = *(u8*)((u8*)a0 + 0x1);
    if (ZoneIsLoaded(gWorldState, (s32)zone) == 0) return;
    u8* world = *(u8**)gWorldState;
    u8* list = *(u8**)(world + 0x1C8) + zone * 0xC;
    u8* rec = *(u8**)((u8*)a1 + 0x10);
    const char* name = (rec != NULL) ? *(const char**)(rec + 0x5C) : NULL;
    if (name == NULL) return;
    u8* entry = (u8*)TaskList_FindByKey(list, StringHash(name), 0xF8);
    if (entry == NULL) return;
    u16 handle = *(u16*)(entry + 0x7C);
    fn_801E9678(list, &handle);
}

// 0x80075590
// Adds a delta to a score entry (found by id in the trigger table), clamps it to [min, max]
// and stores it. The sub-entry loop in the asm has empty bodies, so it has no effect.
// Note: a missing id returns early here; the asm would dereference NULL.
void ModifyScore(u32 a0, f32 a1) {
    u8* entry = NULL;
    u32 count = *(u32*)(gScoreTriggers + 0xAF0);
    for (u32 i = 0; i < count; i++) {
        u8* e = gScoreTriggers + i * 0x8C;
        if (a0 == *(u32*)(e + 0x4)) {
            entry = e;
            break;
        }
    }
    if (entry == NULL) return;
    f32 v = *(f32*)(entry + 0x0) + a1;
    f32 lo = *(f32*)(entry + 0xC);
    if (v < lo) v = lo;
    f32 hi = *(f32*)(entry + 0x8);
    if (v > hi) v = hi;
    *(f32*)(entry + 0x0) = v;
}

// 0x8020EBB8
// Copies a monster's name and its five parts from src into dst (part slots at dst+4).
void MonsterCopyName(u8* dst, u8* src) {
    *(u16*)(dst + 0x20) = *(u16*)(src + 0x20);
    u32 i = 0;
    for (; i < *(u16*)(dst + 0x20); i++) {
        *(u16*)(dst + 0x22 + i * 2) = *(u16*)(src + 0x22 + i * 2);
    }
    *(u16*)(dst + 0x22 + i * 2) = 0;
    *(s32*)(dst + 0x18) = *(s32*)(src + 0x18);
    *(s32*)(dst + 0x1C) = *(s32*)(src + 0x1C);
    *(u8*)(dst + 0x48) = *(u8*)(src + 0x48);
    *(u8*)(dst + 0x49) = *(u8*)(src + 0x49);
    *(u8*)(dst + 0x4A) = *(u8*)(src + 0x4A);
    *(s32*)(dst + 0x44) = *(s32*)(src + 0x44);
    for (u32 p = 0; p < 5; p++) {
        PartInstance* sp = (PartInstance*)(src + 0x4C + p * 0x30);
        PartInstance* dp = (PartInstance*)(dst + 0x4C + p * 0x30);
        PartCopy(sp, dp);
        ((void**)(dst + 4))[p] = (*(s32*)dp != -1) ? (void*)dp : NULL;
    }
}

// 0x800320F8
// Returns 1 when the value (field 0xD0 / field 0x9C of the record at lbl_805FAFE8) halved is non-zero.
s32 MonsterFeelSuccess(void) {
    u8* m = lbl_805FAFE8;
    s32 q = *(s32*)(m + 0xD0) / *(s32*)(m + 0x9C);
    s32 h = q / 2;
    return h != 0;
}

// 0x800F8290
// Moves an entity to a locator's position and sets its flag word bits.
void MoveEntityToLocator(u32 a0, u32 a1) {
    u8* ent = (u8*)CharacterFind((s32)a0);
    u8* loc = (u8*)WorldFindLocator(gWorldState, a1);
    if (ent == NULL || loc == NULL) return;
    u8* obj = *(u8**)(ent + 0x4);
    *(f32*)(obj + 0x0) = *(f32*)(loc + 0x8);
    *(f32*)(obj + 0x4) = *(f32*)(loc + 0xC);
    *(f32*)(obj + 0x8) = *(f32*)(loc + 0x10);
    *(u32*)(obj + 0x20) |= 0x8000;
    *(u32*)(obj + 0x20) |= 0x10000000;
    *(u32*)(obj + 0x20) |= 0x4000;
    *(u32*)(obj + 0x20) |= 0x10000000;
}

// 0x8013BD7C
// Tears down multiplayer state: resets the sub-systems and signals the game flow.
void MultiplayerCleanup(void) {
    fn_8010A374();
    fn_802209D0(NULL);
    fn_80220A1C(0);
    MatchupCleanup();
    if (lbl_805FB964 != NULL && *(u8*)((u8*)lbl_805FB964 + 0xB0) == 0) {
        DWC_ClearError();
    }
    lbl_805FBB6C = 0;
    OSUnlockMutex(gConnectionLock);
    gConnectionNesting -= 1;
    OSUnlockMutex(gNetLock);
    GameFlowSignal((s32)0xCF1260FE, 0, 0);
}

// 0x8001D2D0
// Adds the character at a0 to the name entry (NameAppendChar rules).
void NameAddLetter(const char* a0) {
    if (lbl_805FAF78 == NULL) return;  // the character is only read once the name entry exists
    NameAppendChar(*(u8*)a0);
}

// 0x8001D344
// Adds the space character stored at gNameSpaceChar to the name entry.
void NameAddSpace(void) {
    NameAppendChar(gNameSpaceChar);
}

// 0x8001D3BC
// Deletes the last character of the name entry.
void NameDelLetter(void) {
    u8* name = lbl_805FAF78;
    if (name == NULL) return;
    s32 count = *(s32*)(name + 0xBF8);
    if (count > 0) {
        count -= 1;
        *(s32*)(name + 0xBF8) = count;
        *(u8*)(name + 0xAE8 + count) = 0;
    }
}

}  // extern "C"
