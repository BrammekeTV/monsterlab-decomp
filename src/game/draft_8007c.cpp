// Experiment HUD widgets and small helpers in 0x8007xxxx.
#include "types.h"

extern "C" {
#include "game/script_callbacks.h"

void* ScreenSetFindWidget(void* set, u32 hash);                     // 0x80198E34
void* ScreenSetsCurrent(void* sets);                                // 0x8018D1E4

void* UIWidgetFindChild(void* widget, u32 hash);

void* Lab_GetHudConfig(void);                                            // 0x800701A4 (jump table; per-lab-state HUD config or NULL)

extern "C++" void* gScreenSets;         // 0x805FB654

extern u8 gWorldState[];          // 0x803E6D00 (+0xC frame delta)

extern u8 lbl_80345FCC[];         // 0x80345FCC (3 floats: bar colour)
extern u8 lbl_80345FD8[];         // 0x80345FD8
extern u8 lbl_80345FE4[];         // 0x80345FE4
extern u8 lbl_80345FF0[];         // 0x80345FF0

extern f32 lbl_805FD5DC;          // 0x805FD5DC
extern f32 lbl_805FD5FC;          // 0x805FD5FC
extern f32 lbl_805FD600;          // 0x805FD600 (bar width scale)
extern f32 lbl_805FD604;          // 0x805FD604
extern f32 lbl_805FD608;          // 0x805FD608
extern f32 lbl_805FD60C;          // 0x805FD60C
extern f32 lbl_805FD610;          // 0x805FD610
extern f32 lbl_805FD614;          // 0x805FD614

typedef void (*WFn)(void* self, s32 a);

// Looks up the HUD screen widget with the given name hash if the current lab state's HUD
// config has `flag` set; NULL otherwise.
static u8* HudScreen(u32 flag, u32 hash) {
    void* set = ScreenSetsCurrent(gScreenSets);
    if (set == NULL) return NULL;
    u8* cfg = (u8*)Lab_GetHudConfig();
    if (cfg == NULL) return NULL;
    if (*(u32*)(cfg + 0x10) & flag) return (u8*)ScreenSetFindWidget(set, hash);
    return NULL;
}

// Widget vtable (pointer at +0x138): slot +0x2C show, +0x30 hide, both (widget, mode).
static inline void WidgetShow(u8* w, s32 a) { (*(WFn*)(*(u8**)(w + 0x138) + 0x2C))(w, a); }

// 0x80070FD8
// Updates the three bar widgets from the value at +0x84: the first is placed directly, the
// other two ease toward it (rise / fall per frame delta); the second is recoloured in four steps.
void fn_80070FD8(u8* arg0) {
    u8* screen = HudScreen(0x1, 0x634B9C91);
    if (screen == NULL) return;

    u8* w = (u8*)UIWidgetFindChild(screen, 0x1183227A);
    if (w != NULL) {
        *(f32*)(w + 0x68) = lbl_805FD5FC + lbl_805FD600 * *(f32*)(arg0 + 0x84);
        WidgetShow(w, 0x18);
    }

    w = (u8*)UIWidgetFindChild(screen, 0xE8903BD7);
    if (w != NULL) {
        f32 target = *(f32*)(arg0 + 0x84);
        f32 cur = *(f32*)(arg0 + 0x7C);
        if (target > cur) {
            *(f32*)(arg0 + 0x7C) = cur + lbl_805FD604 * *(f32*)(gWorldState + 0xC);
        } else {
            *(f32*)(arg0 + 0x7C) = target;
        }
        *(f32*)(w + 0x74) = lbl_805FD600 * *(f32*)(arg0 + 0x7C);
        f32 v = *(f32*)(arg0 + 0x84);
        const f32* col;
        if (v < lbl_805FD608) {
            col = (const f32*)lbl_80345FCC;
        } else if (v < lbl_805FD5DC) {
            col = (const f32*)lbl_80345FD8;
        } else if (v < lbl_805FD610) {
            col = (const f32*)lbl_80345FE4;
        } else {
            col = (const f32*)lbl_80345FF0;
        }
        *(f32*)(w + 0x80) = col[0];
        *(f32*)(w + 0x84) = col[1];
        *(f32*)(w + 0x88) = col[2];
        *(f32*)(w + 0x8C) = lbl_805FD60C;
        WidgetShow(w, 0x38);
    }

    w = (u8*)UIWidgetFindChild(screen, 0xCB5F5088);
    if (w != NULL) {
        f32 target = *(f32*)(arg0 + 0x84);
        f32 cur = *(f32*)(arg0 + 0x80);
        if (target < cur) {
            f32 n = cur + lbl_805FD614 * *(f32*)(gWorldState + 0xC);
            *(f32*)(arg0 + 0x80) = n;
            if (n < target) *(f32*)(arg0 + 0x80) = target;
        } else {
            *(f32*)(arg0 + 0x80) = target;
        }
        *(f32*)(w + 0x74) = lbl_805FD600 * *(f32*)(arg0 + 0x80);
        WidgetShow(w, 0x38);
    }
}

}  // extern "C"
