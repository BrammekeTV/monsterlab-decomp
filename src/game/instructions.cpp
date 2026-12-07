#include "types.h"
#include "game/part.h"
#include "engine/math.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern u8* gSaveSystem;                     // 0x805FBBE0

typedef void (*VoidSelfIntFn)(u8* self, s32 a);

extern "C++" void* gScreenSets;

extern "C" {
void* ScreenSetFindElement(void* set, u32 hash);

void* ScreenSetsCurrent(void* sets);

int SysSprintf(char* buf, const char* fmt, ...);

void UISetText(void* el, const char* text, s32 a);

extern const char lbl_805F88D8[];
}

// Vtable slot call on a UI element: (obj, s32).
typedef void (*VFnI)(void*, s32);

extern "C" {
void   UIPlayAnim(void* el, u32 anim);                // 0x8019BE40

u32    SaveCheckProgressFlag(u8* s, u32 flag);        // 0x80225C90

extern void* lbl_805FBBE0;                            // save block pointer (value, loaded by the asm)
}

extern u8* gCurrentExperiment;

extern "C" {
s32 Instructions_GetProgressFlagId(u8* unused);  // 0x8007532C
}

// 0x80074D48
extern "C" s32 InstructionsGetCurrent(void) {
    return *(s32*)&gCurrentExperiment;
}

extern "C" {
// 0x80074DFC
// Per-frame update of the progress counter screen: steps the current slot index (capped at 9,
// backing off past an empty slot), refreshes the "n/m" label and the text element, and plays the
// show/hide anim on the next-button element depending on whether a further step is available.
void Instructions_UpdatePage(u8* p) {
    void* set;
    u8* el;
    s32 id;
    s32 cur;
    s32 j;
    s32 var;
    char buf[16];

    set = ScreenSetsCurrent(gScreenSets);
    if (set) {
        id = *(s32*)(p + *(s32*)(p + 0x5C) * 4 + 0x30);
        if (id != 0) {
            el = (u8*)ScreenSetFindElement(set, (u32)id);
            if (el) {
                (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
            }
        }
    }

    cur = *(s32*)(p + 0x5C) + 1;
    *(s32*)(p + 0x5C) = cur;
    if (cur >= 10) {
        *(s32*)(p + 0x5C) = 9;
    }
    id = *(s32*)(p + 0x5C);
    if (*(u32*)(p + id * 4 + 0x8) == 0x10B2u) {
        *(s32*)(p + 0x5C) = id - 1;
    }

    set = ScreenSetsCurrent(gScreenSets);
    if (set) {
        el = (u8*)ScreenSetFindElement(set, 0x0281E9F9u);
        if (el) {
            id = *(s32*)(p + *(s32*)(p + 0x5C) * 4 + 0x8);
            if ((u32)id != 0x10B2u) {
                UIText_SetString_TextID(*(u32*)el, (u32)id);
            }
        }
    }

    set = ScreenSetsCurrent(gScreenSets);
    if (set) {
        el = (u8*)ScreenSetFindElement(set, 0x121100C6u);
        if (el) {
            *(s32*)(p + 0x60) = *(s32*)(p + 0x5C);
            for (;;) {
                j = *(s32*)(p + 0x60);
                if (j >= 10 || *(u32*)(p + j * 4 + 0x8) == 0x10B2u) {
                    break;
                }
                *(s32*)(p + 0x60) = j + 1;
            }
            cur = *(s32*)(p + 0x5C);
            SysSprintf(buf, lbl_805F88D8, cur + 1, j);
            UISetText(el, buf, 1);
        }
    }

    set = ScreenSetsCurrent(gScreenSets);
    if (set) {
        id = *(s32*)(p + *(s32*)(p + 0x5C) * 4 + 0x30);
        if (id != 0) {
            el = (u8*)ScreenSetFindElement(set, (u32)id);
            if (el) {
                (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
            }
        }
    }

    if (*(s32*)(p + 0x5C) == *(s32*)(p + 0x60) - 1) {
        *(s32*)(p + 0x64) = 1;
    }

    set = ScreenSetsCurrent(gScreenSets);
    if (set) {
        el = (u8*)ScreenSetFindElement(set, 0x24EFD141u);
        if (el) {
            if (*(s32*)(p + 0x64) != 0) {
                var = 1;
            } else {
                id = Instructions_GetProgressFlagId(p);
                if (id != -1 && SaveCheckProgressFlag((u8*)lbl_805FBBE0, (u32)id) != 0) {
                    var = 1;
                } else {
                    var = 0;
                }
            }
            if (var) {
                if (!(*(u32*)(el + 0x64) & 0x200u)) {
                    (*(VFnI*)(*(u8**)(el + 0x138) + 0x2C))(el, 0x200);
                    UIPlayAnim(el, 0xA8A7883Eu);
                }
            } else if (*(u32*)(el + 0x64) & 0x200u) {
                (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 0x200);
                UIPlayAnim(el, 0xCBC1BD99u);
            }
        }
    }
}

// 0x800750C0
// Screen update: refreshes the counter text element and the two screen-set elements whose
// hashes live in the per-slot tables at arg0+0x30 and arg0+8.
void Instructions_RefreshPage(u8* arg0) {
    void* cur = ScreenSetsCurrent(gScreenSets);
    if (cur != NULL) {
        s32 idx = *(s32*)(arg0 + 0x5C);
        u32 hash = *(u32*)(arg0 + 0x30 + idx * 4);
        if (hash != 0) {
            u8* el = (u8*)ScreenSetFindElement(cur, hash);
            if (el != NULL) {
                u8* sub = *(u8**)(el + 0x138);
                (*(VoidSelfIntFn*)(sub + 0x30))(el, 2);
            }
        }
    }

    s32 idx = *(s32*)(arg0 + 0x5C) - 1;
    if (idx < 0) idx = 0;
    *(s32*)(arg0 + 0x5C) = idx;

    cur = ScreenSetsCurrent(gScreenSets);
    if (cur != NULL) {
        u8* el = (u8*)ScreenSetFindElement(cur, 0x0281E9F9u);
        if (el != NULL) {
            s32 k = *(s32*)(arg0 + 0x5C);
            u32 v = *(u32*)(arg0 + 8 + k * 4);
            if (v != 0x10B2u) UIText_SetString_TextID(*(u32*)el, v);
        }
    }

    cur = ScreenSetsCurrent(gScreenSets);
    if (cur != NULL) {
        u8* el = (u8*)ScreenSetFindElement(cur, 0x121100C6u);
        if (el != NULL) {
            *(s32*)(arg0 + 0x60) = *(s32*)(arg0 + 0x5C);
            for (;;) {
                s32 k = *(s32*)(arg0 + 0x60);
                if (k >= 10) break;
                if (*(u32*)(arg0 + 8 + k * 4) == 0x10B2u) break;
                *(s32*)(arg0 + 0x60) = k + 1;
            }
            char buf[32];
            // "page/pages": the count is the second argument (r6, left there by the loop above)
            SysSprintf(buf, lbl_805F88D8, *(s32*)(arg0 + 0x5C) + 1, *(s32*)(arg0 + 0x60));
            UISetText(el, buf, 1);
        }
    }

    cur = ScreenSetsCurrent(gScreenSets);
    if (cur != NULL) {
        s32 k = *(s32*)(arg0 + 0x5C);
        u32 h = *(u32*)(arg0 + 0x30 + k * 4);
        if (h != 0) {
            u8* el = (u8*)ScreenSetFindElement(cur, h);
            if (el != NULL) {
                u8* sub = *(u8**)(el + 0x138);
                (*(VoidSelfIntFn*)(sub + 0x2C))(el, 2);
            }
        }
    }
}
}

// 0x8007526C
extern "C" u32 Instructions_IsFirstPage(u8* a3) {
    return *(u32*)(a3 + 0x5C) == 0;
}

// 0x8007527C
extern "C" u32 Instructions_IsLastPage(u8* a3) {
    s32 last = *(s32*)(a3 + 0x60) - 1;
    return last == *(s32*)(a3 + 0x5C);
}

extern "C" {
// 0x8007532C
// Maps the current save-system mode (+0x108 of the save block) to a progress flag id; -1 if none.
s32 Instructions_GetProgressFlagId(u8* unused) {
    s32 mode = *(s32*)(gSaveSystem + 0x108);
    switch (mode) {
    case 13: return 0x2f;
    case 14: return 0x25;
    case 15: return 0x27;
    case 16: return 0x2b;
    case 17: return 0x2c;
    case 18: return 0x2d;
    case 19: return 0x1e;
    case 20: return 0x1d;
    case 21: return 0x1a;
    case 22: return 0x20;
    case 23: return 0x1c;
    case 24: return 0x1f;
    case 26: return 0x23;
    case 27: return 0x1b;
    case 28: return 0x21;
    case 37: return 0x26;
    case 38: return 0x29;
    case 39: return 0x28;
    case 40: return 0x2a;
    case 41: return 0x2e;
    case 42: return 0x24;
    case 43: return 0x22;
    default: return -1;
    }
}
}
