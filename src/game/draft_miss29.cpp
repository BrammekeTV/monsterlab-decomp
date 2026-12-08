// Monster Lab: menu name entry, matchup UI, score table, monster name copy, mystic brew hide
// helpers, music play and multiplayer cleanup. Small functions verified against the asm.
#include "types.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void* gScreenSets;  // 0x805FB654

extern "C" {

void* ScreenSetFindWidget(void* set, u32 hash);                // 0x80198E34
void* ScreenSetsCurrent(void* sets);                           // 0x8018D1E4

void* UIWidgetFindChild(void* widget, u32 hash);               // 0x80199AEC
void UIWidgetPlayAnim(void* w, u32 anim);                      // 0x80199B38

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

// 0x800320F8
// Returns 1 when the value (field 0xD0 / field 0x9C of the record at lbl_805FAFE8) halved is non-zero.
s32 MonsterFeelSuccess(void) {
    u8* m = lbl_805FAFE8;
    s32 q = *(s32*)(m + 0xD0) / *(s32*)(m + 0x9C);
    s32 h = q / 2;
    return h != 0;
}

}  // extern "C"
