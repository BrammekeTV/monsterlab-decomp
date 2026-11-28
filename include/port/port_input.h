// PC input bindings (port_input.cpp): how keyboard, mouse and XInput gamepads map onto the Wii
// Remote + Nunchuk the game reads through KPADRead. One table, so a settings screen can edit it.
#ifndef PORT_INPUT_H
#define PORT_INPUT_H

#include "types.h"

enum PortInputAction {
    PORT_IN_BUTTON,         // sets wiiBits (WPAD button bits) while held
    PORT_IN_STICK_UP,       // pushes the Nunchuk stick
    PORT_IN_STICK_DOWN,
    PORT_IN_STICK_LEFT,
    PORT_IN_STICK_RIGHT,
    PORT_IN_SWING,          // swings the Wii Remote in circles while held (accelerometer)
    PORT_IN_NSWING,         // swings the Nunchuk in circles while held (its own accelerometer)
    // Gestures for the motion challenges: strokes of 15 samples each way, repeating while held.
    PORT_IN_RSTROKE,        // strokes the Wii Remote left and right (Buried Treasure's scoop)
    PORT_IN_NTHRUST,        // thrusts the Nunchuk (Buried Treasure's skulls and rocks)
    PORT_IN_RSHAKE,         // shakes the Wii Remote up and down
};

typedef struct PortBinding {
    const char* name;       // also the name --press uses
    int  action;            // PortInputAction
    u32  wiiBits;
    int  key[2];            // Windows virtual-key codes, 0 = none
    int  mouse;             // 1 = left button, 2 = right button, 3 = middle, 0 = none
    u32  pad;               // XINPUT_GAMEPAD_* bits, plus 0x10000 left / 0x20000 right trigger
} PortBinding;

extern PortBinding gPortBindings[];
extern const int   gPortBindingCount;

// --press BUTTON@FRAME[-FRAME]: hold a binding's input during those frames (tests, headless runs).
u32  PortInputPadBits(void);                    // gamepad buttons held now (PortBinding.pad bits; 0 without a pad)
BOOL PortInputAddPress(const char* spec);
BOOL PortInputAddAccel(const char* spec);      // --accel R|N:X,Y@FROM-TO[/PERIOD[xLEN]] (port_input.cpp)
BOOL PortInputAddPointer(const char* spec);     // --pointer X,Y@FRAME (output pixels)
BOOL PortInputAddPointerPath(const char* file); // --pointer-path FILE (lines "FRAME X Y" in 1920x1080 pixels, straight lines between them)
void PortInputAddConsolePointer(f32 px, f32 py, s32 frame);   // the same in console pointer values (--bench)

#endif
