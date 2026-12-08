// Mixed small functions: monster limb damage, texture lookup, name entry, event manager timers,
// rocket spawn, UI slot cleanup (0x8004DE74 - 0x801ED314).
#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C++" void*        gScreenSets;     // 0x805FB654

extern "C" {

void*  ScreenSetFindWidget(void* set, u32 hash);                                                // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                                                           // 0x8018D1E4

BOOL   fn_8013E464(void);                                                                       // 0x8013E464

BOOL   ScreenSet_HasScreen(void* set, void* w);                                                         // 0x80198C34

extern s32         lbl_805FB038;             // 0x805FB038 (number of combat part zones)

// 0x80142358
// True when the HUD has the widget 0x28DCC9E9 but the other widget (0x1B6732BB) does not report
// a state, no combat part zones remain and fn_8013E464 is false.
BOOL fn_80142358(void) {
    BOOL result = FALSE;
    BOOL a = FALSE;
    BOOL b = FALSE;
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        void* wa = ScreenSetFindWidget(set, 0x1B6732BBu);
        void* wb = ScreenSetFindWidget(set, 0x28DCC9E9u);
        if (wa != NULL) a = ScreenSet_HasScreen(set, wa);
        if (wb != NULL) b = TRUE;
    }
    if (lbl_805FB038 <= 0 && !a && b && !fn_8013E464()) result = TRUE;
    return result;
}

}  // extern "C"
