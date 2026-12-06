// UIElement / UIGroup / UIText script callbacks in 0x80190xxx-0x80191xxx (anim rate, hit test, text).
#include "types.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void*       ScreenSetsCurrent(void* sets);                 // 0x8018D1E4
void*       ScreenSetFindElement(void* set, u32 hash);     // 0x80198F18
void        fn_8018D2B8(const char* fmt, ...);             // 0x8018D2B8 (debug log)
void        fn_8018D370(const char* fmt, ...);             // 0x8018D370 (debug log)
const char* FormatHashString(u32 hash);                         // 0x801EB708 (hash -> name for logs)

extern "C++" void* gScreenSets;                  // 0x805FB654

extern const char lbl_80381868[];          // 0x80381868 (string block)

}

// Element lookup using the log strings at lbl_80381868 +0x40 / +0x238.
static u8* FindElementA(u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) {
        fn_8018D370(lbl_80381868 + 0x40);
        return NULL;
    }
    u8* el = (u8*)ScreenSetFindElement(set, hash);
    if (el == NULL) {
        fn_8018D2B8(lbl_80381868 + 0x238, FormatHashString(hash));
        return NULL;
    }
    return el;
}

extern "C" {

// 0x80190AFC
// Group element only (type +0x60 == 0): calls handler slot 0x2C with id 0x1000.
void UIGroup_DisableHitTest(u32 a0) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 0) {
            fn_8018D2B8(lbl_80381868 + 0x378, FormatHashString(a0));
            return;
        }
        (*(void (**)(void*, s32))(*(u8**)(el + 0x138) + 0x2c))(el, 0x1000);
    }
}

// 0x80190BC8
// Group element only (type +0x60 == 0): calls handler slot 0x30 with id 0x1000.
void UIGroup_EnableHitTest(u32 a0) {
    u8* el = FindElementA(a0);
    if (el != NULL) {
        if (*(s32*)(el + 0x60) != 0) {
            fn_8018D2B8(lbl_80381868 + 0x378, FormatHashString(a0));
            return;
        }
        (*(void (**)(void*, s32))(*(u8**)(el + 0x138) + 0x30))(el, 0x1000);
    }
}

}  // extern "C"
