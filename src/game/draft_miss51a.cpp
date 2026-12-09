// Small functions from the 0x800D-0x8005xxxx and 0x801Bxxxx-0x8020xxxx ranges (world/zone
// lookup, pad-driven list stepping, entity flag resets, part/action name lookup, UI part state).
#include "types.h"
#include "game/part.h"

extern "C++" void* gScreenSets;   // 0x805FB654
extern u8 gGame[];                // 0x803B53A0
extern u32 lbl_805FAEB8;          // pad channel
extern u8 lbl_805FB0E4;           // flag

extern u8* gSaveSystem;         // save block pointer (holds a pointer)

extern f32 lbl_805FFBC0;          // float constant (zeroed value for +0x4C)

extern "C" {
// Callees (addresses from config/RM7P4F/symbols.txt).
void   fn_8001AFB4(u8* p, s32 del);                  // 0x8001AFB4

s32   WorldGetPhase(void* world);                   // 0x800D83A8
u32   PadGetButtons(s32 chan);

void* ScreenSetsCurrent(void* sets);                // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);     // 0x80198E34

void  ListMenu_HandleInput(u8* a, u8* b);                    // 0x801B3C20
void  NodePool_FreeItem(void* list, void* item);          // 0x801EBA20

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

// 0x801B420C
// Pad-driven stepping through the linked list at +0x4: while button 0x200 is held, advances the current node.
void fn_801B420C(u8* arg0) {
    u32 buttons = PadGetButtons(lbl_805FAEB8);
    u8* cur = *(u8**)(arg0 + 0x4);
    if (cur != NULL) {
        ListMenu_HandleInput(*(u8**)cur, arg0);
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

// 0x80050F88
// True when the screen set has the widget 0xBEF77BAE, the save block's +0xA1C field is zero, the
// lbl_805FB0E4 flag is set and the world phase is not 4.
BOOL fn_80050F88(void) {
    BOOL result = FALSE;
    if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL &&
        *(s32*)(*(u8**)((u8*)&gSaveSystem) + 0xA1C) == 0 &&
        lbl_805FB0E4 != 0 &&
        WorldGetPhase(gGame + 0xD5F0) != 4) {
        result = TRUE;
    }
    return result;
}

}  // extern "C"
