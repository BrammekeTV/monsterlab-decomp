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

void* UIWidgetFindChild(void* widget, u32 hash);               // 0x80199AEC
void UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38
void* WorldFindLocator(void* world, u32 hash);                 // 0x8012AA50

// Globals.
extern u8 gWorldState[];                 // 0x803E6D00

extern u8* lbl_805FAFE8;                 // 0x805FAFE8 (monster record pointer)
extern u8 sMatchupConnecting;                  // 0x805FB3B2

extern f32 sMatchupConnectTime;                 // 0x805FB3D8

extern f32 lbl_805FEFB4;                 // 0x805FEFB4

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

}  // extern "C"
