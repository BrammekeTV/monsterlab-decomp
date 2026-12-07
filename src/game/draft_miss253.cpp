// Decompiled from m2c drafts, verified against asm: 0x8005CC30, 0x8005D3C4.
#include "types.h"
#include <math.h>

extern "C" {
#include "game/script_callbacks.h"
}

extern u8 gGame[];                  // 0x803B53A0

extern "C" {

u8*   GetGestureDetector(void* player, int idx);     // 0x8004CED8
void  WorldSendEvent(void* world, u32 event, s32 from, s32 arg, BOOL queue);   // 0x800D87EC
void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);           // 0x801F916C
BOOL  PadButtonPressedEdge(s32 button);                       // 0x80147554

static const u32 kHashWiimoteUp    = 0x8D6D65B1u;   // "Wiimote_up"
static const u32 kHashWiimoteDown  = 0x1A9EE60Fu;   // "Wiimote_down"
static const u32 kHashWiimoteLeft  = 0x7C06915Cu;   // "Wiimote_left"
static const u32 kHashWiimoteRight = 0xAE16C01Fu;   // "Wiimote_right"
static const u32 kHashRight        = 0x439EB7A4u;   // "right"
static const u32 kHashDown         = 0x2A6A7D8Fu;   // "Down"
static const u32 kHashLeft         = 0x4CF20ADCu;   // "left"
static const u32 kHashButtonA      = 0x8FA00AE4u;   // "buttona"

// True when the gesture direction v equals the normalized direction (x, y, z).
static bool DirMatches(const f32* v, f32 x, f32 y, f32 z) {
    f32 len2 = z * z + (x * x + y * y);
    f32 nx, ny, nz;
    if (len2 == 0.0f) {
        nx = ny = nz = 0.0f;
    } else {
        f32 s = (f32)(1.0 / sqrt((double)len2));
        nx = x * s;
        ny = y * s;
        nz = z * s;
    }
    return v[0] == nx && v[1] == ny && v[2] == nz;
}

// 0x800F6E68
// Wii remote tutorial prompt check: reads the swipe direction (gesture detector 0) or any D-pad
// press, highlights the arrow/button element matching the requested input hash (a0), and returns 1
// if that input was performed. When any input happened, hides all prompt elements and plays the
// success / failure animation (failure also sends a world event).
u32 /*0x06*/ CheckWiiInput(u32 a0) {
    u32 result = 0;
    s32 anyInput = 0;
    void* mgr = *(void**)(gGame + 0xd614);
    f32 dir[3] = {0.0f, 0.0f, 0.0f};

    if (GetGestureDetector(mgr, 0) != NULL) {
        u8* g = GetGestureDetector(mgr, 0);
        if (*(u8*)(g + 0x90) != 0) {
            f32 f = *(f32*)(g + 0x94);
            if (f > 0.0f) *(f32*)(g + 0x8) = f;
        }
        if (*(u8*)(g + 0x90) != 0) {
            f32 tmp[3];
            MultidirectionalSpikeRecognizer_PickDirection(tmp, GetGestureDetector(mgr, 0), 0);
            anyInput = 1;
            dir[0] = tmp[0];
            dir[1] = tmp[1];
            dir[2] = tmp[2];
        } else {
            goto buttons;
        }
    } else {
buttons:
        if (PadButtonPressedEdge(4) || PadButtonPressedEdge(6) || PadButtonPressedEdge(5) || PadButtonPressedEdge(7)) anyInput = 1;
    }

    switch (a0) {
    case 0xED7EEA1Au:   // up
        UIElement_SetColor_Floats(kHashWiimoteUp, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 0.0f, 1.0f, 0.0f)) result = 1;
        break;
    case kHashRight:
        UIElement_SetColor_Floats(kHashWiimoteRight, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, -1.0f, 0.0f, 0.0f)) result = 1;
        break;
    case kHashDown:
        UIElement_SetColor_Floats(kHashWiimoteDown, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 0.0f, -1.0f, 0.0f)) result = 1;
        break;
    case kHashLeft:
        UIElement_SetColor_Floats(kHashWiimoteLeft, 1.0f, 1.0f, 1.0f, 1.0f);
        if (DirMatches(dir, 1.0f, 0.0f, 0.0f)) result = 1;
        break;
    case kHashButtonA:
        UIElement_SetColor_Floats(0xA070273Fu, 1.0f, 1.0f, 1.0f, 1.0f);
        if (WasButtonPressed(1)) result = 1;
        break;
    case 0x16A95B5Eu:
        UIElement_SetColor_Floats(0x39797685u, 1.0f, 1.0f, 1.0f, 1.0f);
        if (WasButtonPressed(2)) result = 1;
        break;
    }

    if (anyInput) {
        UIElement_SetColor_Floats(kHashWiimoteUp, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteDown, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteLeft, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(kHashWiimoteRight, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(0xA070273Fu, 1.0f, 1.0f, 1.0f, 0.0f);
        UIElement_SetColor_Floats(0x39797685u, 1.0f, 1.0f, 1.0f, 0.0f);
        if (result) {
            UIElement_PlayUIAnim(0x3EF26639u, 0x35231DF0u);
        } else {
            UIElement_PlayUIAnim(0x3EF26639u, 0x476CDEB7u);
            WorldSendEvent(gGame + 0xd5f0, 0xADCA036Fu, 0, 0, 0);
        }
    }
    return result;
}

}
