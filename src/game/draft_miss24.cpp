#include "types.h"
#include "game/part.h"
#include "game/script_callbacks.h"

struct StringTable;

extern void* gScreenSets;           // C++ linkage
extern StringTable* gStringTable;   // C++ linkage

extern "C" {

int     SysSprintf(char* buf, const char* fmt, ...);

void*   ScreenSetsCurrent(void* sets);
void*   ScreenSetFindWidget(void* set, u32 hash);

void    UIWidgetPlayAnim(void* w, u32 anim);
BOOL    ScreenSet_HasScreen(void* set, void* w);
void*   MemAllocCounted(s32 n);

void*   PartTextGetString(u8* out, s32 idx, u8* end);
u8* LabBookSetA_Init(u8* arg0);
u8* LabBookSetB_Init(u8* arg0);

void    ControlFlow_SetActive(s32 a);
void    GameFlow_RequestLevelChange(u8* p, s32 a, s32 b);                // 0x8000B7A8 (args from asm: gScriptCtx, 0x43, 0)

extern u8*        lbl_805FAF78;

extern u8*        gLabBooksSections;
extern u8         lbl_805FB24C;

extern u8*        gSaveSystem;
extern u8         gScriptCtx[];

extern const char gEmptyString[];
}

extern "C" {

// 0x8000C7C8
void GameFlowSetControlFlowActive(void) {
    ControlFlow_SetActive(1);
}

// 0x8000CE0C
void GameFlowQuitGame(void) {
    GameFlow_RequestLevelChange(gScriptCtx, 0x43, 0);
}

// 0x8001E854
// Battery status text: formats the tier of the selected part slot into the manager's text buffer.
ScriptValue GetBatteryString(void) {
    PartDef def;
    PartDef copy;
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return 0;
    u8* st = (u8*)gStringTable;
    const char* fmt = gEmptyString;
    if (*(u8**)st != NULL && *(u32*)(st + 0xC) > 0x4BFu) {
        fmt = *(const char**)(*(u8**)st + 0x12FC);
    }
    s32 idx = *(s32*)(mgr + 0xA88);
    if (idx < 5 && idx != -1) {
        u8* slot = *(u8**)(mgr + idx * 4 + 0x944);
        if (slot != NULL) {
            PartDbGetDef(&def, gGameDb, *(s32*)slot);
            copy = def;
            // r5 is left over from the part-def copy in the original; the callee ignores it for this call.
            void* ret = PartTextGetString((u8*)&copy, PartGetTier((const PartInstance*)slot), (u8*)&copy + 0x4C);
            SysSprintf((char*)(mgr + 0xAF8), fmt, ret);
            return (ScriptValue)(intptr_t)(mgr + 0xAF8);
        }
    }
    return 0;
}

// 0x8014029C
// Plays the hide animation on the progress screen widget if its state check passes, then turns
// the hit boxes on.
void HideProgressScreen(void) {
    u8* set = (u8*)ScreenSetsCurrent(gScreenSets);
    if (set != NULL) {
        u8* w = (u8*)ScreenSetFindWidget(set, 0x42AFE7BCu);
        if (w != NULL && ScreenSet_HasScreen(set, w) != 0) {
            UIWidgetPlayAnim(w, 0x39440BA2u);
            SetHitBoxes(1);
        }
    }
}

// 0x8001CE10
// Moves the monster inventory cursor by a0 and wraps it into [0, count) (count from the save block).
void IncMonsterInventoryPos(s32 a0) {
    u8* mgr = lbl_805FAF78;
    if (mgr == NULL) return;
    s32 pos = *(s32*)(mgr + 0xAD8);
    if (pos < 0) return;
    s32 count = *(s32*)(gSaveSystem + 0x10E8);
    if (count <= 0) return;
    *(s32*)(mgr + 0xAD8) = pos + a0;
    mgr = lbl_805FAF78;
    pos = *(s32*)(mgr + 0xAD8);
    if (pos >= count) {
        *(s32*)(mgr + 0xAD8) = pos % count;
    }
    while (*(s32*)(lbl_805FAF78 + 0xAD8) < 0) {
        *(s32*)(lbl_805FAF78 + 0xAD8) = *(s32*)(lbl_805FAF78 + 0xAD8) + count;
    }
}

// 0x8010FDA4
// Creates the lab book section table once (-1 counter, two sub-objects), then clears lbl_805FB24C.
void InitLabBooks(void) {
    if (gLabBooksSections == NULL) {
        u8* t = (u8*)MemAllocCounted(0xC);
        if (t != NULL) {
            *(s32*)(t + 0x0) = -1;
            *(u8**)(t + 0x4) = NULL;
            *(u8**)(t + 0x8) = NULL;
            u8* a = (u8*)MemAllocCounted(0x1C);
            if (a != NULL) {
                a = (u8*)LabBookSetA_Init(a);
            }
            *(u8**)(t + 0x4) = a;
            u8* b = (u8*)MemAllocCounted(0x20);
            if (b != NULL) {
                b = (u8*)LabBookSetB_Init(b);
            }
            *(u8**)(t + 0x8) = b;
        }
        gLabBooksSections = t;
    }
    lbl_805FB24C = 0;
}

}  // extern "C"
