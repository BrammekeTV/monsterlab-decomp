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
    // Mouse-driven motion: held, the mouse's movement is read as motion instead of moving the pointer.
    PORT_IN_MOUSE_MOTION,   // sideways: RSTROKE, up and down: RSHAKE, circles: SWING
    PORT_IN_MOUSE_NUNCHUK,  // held as well: any movement thrusts the Nunchuk
    PORT_IN_TILT_LEFT,      // tilts the remote held sideways like a wheel (the Hyper-Chopper's steering)
    PORT_IN_TILT_RIGHT,
    // Minigame rows (PortBinding.profile): they count only while that minigame is being played, and there they take
    // their keys and pad buttons from the other rows.
    PORT_IN_TWIST_LEFT,     // turns the remote about its long axis (the Stitch-O-Matic's staple); the wheel: a step a notch
    PORT_IN_TWIST_RIGHT,
    PORT_IN_FIRE,           // one whole Nunchuk shake per press (the Stitch-O-Matic's staple gun); does not take its inputs
};

// Control profiles: a minigame with controls of its own (PortBinding.profile).
enum PortControlProfile {
    PORT_PROFILE_ALL,       // the usual rows: everywhere
    PORT_PROFILE_STITCH,    // the Stitch-O-Matic
};

typedef struct PortBinding {
    const char* name;       // also the name --press uses
    int  action;            // PortInputAction
    u32  wiiBits;
    int  key[2];            // Windows virtual-key codes, 0 = none
    int  mouse;             // 1 = left button, 2 = right button, 3 = middle, 4 = wheel up, 5 = wheel down (a notch at a time), 0 = none
    u32  pad;               // XINPUT_GAMEPAD_* bits, plus 0x10000 left / 0x20000 right trigger, 0x40000 / 0x80000 / 0x100000 / 0x200000
                            // right stick left / right / up / down (pushed past half way)
    const char* label;      // what the settings screen calls it
    int  profile;           // PortControlProfile: where the row counts
} PortBinding;

extern PortBinding gPortBindings[];
extern const int   gPortBindingCount;

void PortInputResetBindings(void);              // the built-in defaults again
// A saved binding that is an earlier build's default, so that the new default should stand.
BOOL PortInputIsOldDefault(const char* name, int key0, int key1, int mouse, u32 pad);

// --press BUTTON@FRAME[-FRAME]: hold a binding's input during those frames (tests, headless runs).
u32  PortInputPadBits(void);                    // gamepad buttons held now (PortBinding.pad bits; 0 without a pad)
BOOL PortInputAddPress(const char* spec);
BOOL PortInputAddAccel(const char* spec);      // --accel R|N:X,Y@FROM-TO[/PERIOD[xLEN]] (port_input.cpp)
BOOL PortInputAddPointer(const char* spec);     // --pointer X,Y@FRAME (output pixels)
BOOL PortInputAddPointerPath(const char* file); // --pointer-path FILE (lines "FRAME X Y" in 1920x1080 pixels, straight lines between them)
BOOL PortInputAddDriver(const char* spec);     // "driver FROM-TO" in an --input-file: the battle driver plays the player's side then
BOOL PortInputDriverActive(s32 frame);
s32  PortInputDriverPolicy(s32 frame);               // the driver policy (1 or 2) in force at that frame, 0 when none
void PortInputDriverStick(f32 x, f32 y);
BOOL PortInputAddFile(const char* file);        // --input-file FILE (lines "press SPEC", "pointer SPEC"...)
void PortInputAddConsolePointer(f32 px, f32 py, s32 frame);   // the same in console pointer values (--bench)
// --press also takes CLICK (the left mouse button held), RCLICK, MCLICK, WHEEL_UP and WHEEL_DOWN (a notch at FROM, or at
// each PERIOD): they reach the game through the rows bound to them, as the mouse would.
int  PortControlProfileNow(void);               // the PortControlProfile of what is being played now
const char* PortControlProfileName(int profile);

#endif
