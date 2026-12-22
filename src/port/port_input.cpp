// PC input: keyboard, mouse and XInput gamepads presented to the game as a Wii Remote with a
// Nunchuk on channel 0, behind KPADRead / WPADProbe. No original code.
//
// The game reads only the buttons held (KPADStatus +0x00), the accelerometers, the pointer
// (+0x20, valid flag +0x5E), the horizon, the extension type and error, and the Nunchuk's stick
// (+0x60) in Pad_PollRemotes, which turns them into its own per-channel register block.
//
// All bindings live in gPortBindings (include/port/port_input.h) so a settings screen can edit
// them. The keyboard and mouse count only while the port's window has the focus; headless runs
// get input from --press (scripted presses, for tests): --press A@2400 or --press A@2400-2410
// (button name from the table, frame numbers as counted by PortFrameDone).
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <xinput.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/port.h"
#include "port/port_gx.h"
#include "port/port_input.h"
#include "port/port_modigor.h"
#include "port/port_overlay.h"

// WPAD button bits as KPADStatus.hold carries them.
enum {
    W_LEFT = 0x0001, W_RIGHT = 0x0002, W_DOWN = 0x0004, W_UP = 0x0008, W_PLUS = 0x0010,
    W_2 = 0x0100, W_1 = 0x0200, W_B = 0x0400, W_A = 0x0800, W_MINUS = 0x1000,
    W_Z = 0x2000, W_C = 0x4000, W_HOME = 0x8000,
};

// Extra "pad" inputs beyond the XInput button bits: the analog triggers, and the right stick pushed past half way.
#define PAD_LT 0x10000u
#define PAD_RT 0x20000u
#define PAD_RS_LEFT  0x40000u
#define PAD_RS_RIGHT 0x80000u
#define PAD_RS_UP    0x100000u
#define PAD_RS_DOWN  0x200000u

PortBinding gPortBindings[] = {
    // name     action             key 1        key 2        mouse  XInput                              label
    {"A",       PORT_IN_BUTTON, W_A,     'E',          VK_SPACE,  1, XINPUT_GAMEPAD_A,              "A: confirm, interact"},
    {"A2",      PORT_IN_BUTTON, W_A,     VK_RETURN,    0,         0, 0,                             "A: more keys"},
    {"B",       PORT_IN_BUTTON, W_B,     'Q',          VK_BACK,   2, XINPUT_GAMEPAD_B,              "B: back, cancel"},
    // X and Y carry the motion of the pad by default (MOUSE_MOTION, RSHAKE), so 1 and 2 are keyboard only.
    {"1",       PORT_IN_BUTTON, W_1,     '1',          0,         0, 0,                             "1"},
    {"2",       PORT_IN_BUTTON, W_2,     '2',          0,         0, 0,                             "2"},
    {"PLUS",    PORT_IN_BUTTON, W_PLUS,  VK_TAB,       VK_OEM_PLUS,  0, XINPUT_GAMEPAD_START,       "+ (menu)"},
    {"MINUS",   PORT_IN_BUTTON, W_MINUS, 'M',          VK_OEM_MINUS, 0, XINPUT_GAMEPAD_BACK,        "-"},
    {"HOME",    PORT_IN_BUTTON, W_HOME,  VK_HOME,      0,         0, 0,                             "HOME"},
    {"UP",      PORT_IN_BUTTON, W_UP,    VK_UP,        0,         0, XINPUT_GAMEPAD_DPAD_UP,        "D-pad up"},
    {"DOWN",    PORT_IN_BUTTON, W_DOWN,  VK_DOWN,      0,         0, XINPUT_GAMEPAD_DPAD_DOWN,      "D-pad down"},
    {"LEFT",    PORT_IN_BUTTON, W_LEFT,  VK_LEFT,      0,         0, XINPUT_GAMEPAD_DPAD_LEFT,      "D-pad left"},
    {"RIGHT",   PORT_IN_BUTTON, W_RIGHT, VK_RIGHT,     0,         0, XINPUT_GAMEPAD_DPAD_RIGHT,     "D-pad right"},
    {"Z",       PORT_IN_BUTTON, W_Z,     VK_LSHIFT,    0,         0, XINPUT_GAMEPAD_RIGHT_SHOULDER, "Z (Nunchuk)"},
    {"C",       PORT_IN_BUTTON, W_C,     VK_LCONTROL,  0,         0, XINPUT_GAMEPAD_LEFT_SHOULDER,  "C (Nunchuk)"},
    // The Nunchuk stick (the XInput left stick is read as an analog stick besides these).
    {"STICK_UP",    PORT_IN_STICK_UP,    0, 'W', 0, 0, 0,                             "Move up"},
    {"STICK_DOWN",  PORT_IN_STICK_DOWN,  0, 'S', 0, 0, 0,                             "Move down"},
    {"STICK_LEFT",  PORT_IN_STICK_LEFT,  0, 'A', 0, 0, 0,                             "Move left"},
    {"STICK_RIGHT", PORT_IN_STICK_RIGHT, 0, 'D', 0, 0, 0,                             "Move right"},
    // Motion: held, the remote's accelerometer reads as a steady swing in circles (the wheel of Field Repair).
    {"SWING",       PORT_IN_SWING,       0, 'R', 0, 0, XINPUT_GAMEPAD_RIGHT_THUMB,    "Swing remote in circles"},
    // The same for the Nunchuk (the shovel of Buried Treasure reads the Nunchuk's accelerometer).
    {"NSWING",      PORT_IN_NSWING,      0, 'F', 0, 0, XINPUT_GAMEPAD_LEFT_THUMB,     "Shake Nunchuk"},
    // The motion challenges' strokes (GestureSample). The pad's triggers: the shoulders stay Z and C.
    {"RSTROKE",     PORT_IN_RSTROKE,     0, 'G', 0, 0, PAD_RT,                        "Stroke remote sideways (scoop)"},
    {"NTHRUST",     PORT_IN_NTHRUST,     0, 'V', 0, 0, PAD_LT,                        "Thrust Nunchuk"},
    {"RSHAKE",      PORT_IN_RSHAKE,      0, 'T', 0, 0, XINPUT_GAMEPAD_Y,              "Shake remote"},
    // Mouse-driven motion (MouseMotionStep). On the pad the right stick is the mouse: X held, the stick moves the motion.
    {"MOUSE_MOTION",  PORT_IN_MOUSE_MOTION,  0, 'C',       0, 3, XINPUT_GAMEPAD_X,    "Mouse motion (hold, move)"},
    {"MOUSE_NUNCHUK", PORT_IN_MOUSE_NUNCHUK, 0, VK_LSHIFT, 0, 0, 0,                   "... with the Nunchuk (also hold)"},
    // The remote held sideways and tilted like a wheel: the third accelerometer axis (the Hyper-Chopper).
    // On the pad the right stick twists it (pushed sideways); the pointer then does not move sideways.
    {"TILT_LEFT",   PORT_IN_TILT_LEFT,   0, 'J', 0, 0, PAD_RS_LEFT,                   "Tilt / twist remote left"},
    {"TILT_RIGHT",  PORT_IN_TILT_RIGHT,  0, 'L', 0, 0, PAD_RS_RIGHT,                  "Tilt / twist remote right"},
    // The Stitch-O-Matic: the mouse (or the right stick) aims the staple gun, these twist the staple and fire it. Q and E
    // are B and A elsewhere; the shoulders and triggers Z, C and the strokes. The left button and the pad's A stay A too.
    {"TWIST_LEFT",  PORT_IN_TWIST_LEFT,  0, 'Q', 0, 4, XINPUT_GAMEPAD_LEFT_SHOULDER | PAD_LT,  "Twist the staple left (wheel: a step)",  PORT_PROFILE_STITCH},
    {"TWIST_RIGHT", PORT_IN_TWIST_RIGHT, 0, 'E', 0, 5, XINPUT_GAMEPAD_RIGHT_SHOULDER | PAD_RT, "Twist the staple right (wheel: a step)", PORT_PROFILE_STITCH},
    {"FIRE",        PORT_IN_FIRE,        0, 0,   0, 1, XINPUT_GAMEPAD_A,                       "Fire a staple (one Nunchuk shake)",       PORT_PROFILE_STITCH},
};
const int gPortBindingCount = sizeof(gPortBindings) / sizeof(gPortBindings[0]);

static PortBinding sDefaults[sizeof(gPortBindings) / sizeof(gPortBindings[0])];
static const struct DefaultsCopy { DefaultsCopy() { memcpy(sDefaults, gPortBindings, sizeof(sDefaults)); } } sDefaultsCopy;
void PortInputResetBindings(void) { memcpy(gPortBindings, sDefaults, sizeof(sDefaults)); }

// The rows whose defaults changed when the controls got PC keys. An ini saved before holds every row, so without
// this the old defaults would stay for good; a row the player changed does not match and is kept.
BOOL PortInputIsOldDefault(const char* name, int key0, int key1, int mouse, u32 pad) {
    static const struct { const char* name; int key0, key1, mouse; u32 pad; } kOld[] = {
        {"A", VK_RETURN, VK_SPACE, 1, XINPUT_GAMEPAD_A},
        {"B", VK_BACK, 'X', 2, XINPUT_GAMEPAD_B},
        {"PLUS", VK_OEM_PLUS, VK_ADD, 0, XINPUT_GAMEPAD_START},
        {"MINUS", VK_OEM_MINUS, VK_SUBTRACT, 0, XINPUT_GAMEPAD_BACK},
        {"Z", VK_LSHIFT, 'E', 0, XINPUT_GAMEPAD_RIGHT_SHOULDER | PAD_RT},
        {"Z", VK_LSHIFT, 'E', 0, XINPUT_GAMEPAD_RIGHT_SHOULDER},
        {"C", VK_LCONTROL, 'Q', 0, XINPUT_GAMEPAD_LEFT_SHOULDER | PAD_LT},
        {"C", VK_LCONTROL, 'Q', 0, XINPUT_GAMEPAD_LEFT_SHOULDER},
        {"RSTROKE", 'G', 0, 3, PAD_RT},
        // version 2 (before the pad had motion): 1 and 2 on X and Y, and the rows that had no pad
        {"1", '1', 0, 0, XINPUT_GAMEPAD_X},
        {"2", '2', 0, 0, XINPUT_GAMEPAD_Y},
        {"MOUSE_MOTION", 'C', 0, 3, 0},
        {"RSHAKE", 'T', 0, 0, 0},
        {"TILT_LEFT", 'J', 0, 0, 0},
        {"TILT_RIGHT", 'L', 0, 0, 0},
    };
    for (const auto& o : kOld)
        if (!_stricmp(o.name, name) && o.key0 == key0 && o.key1 == key1 && o.mouse == mouse && o.pad == pad) return TRUE;
    return FALSE;
}

HWND PortGfxWindow(void);
s32  PortFrameCount(void);

// ------------------------------------------------------------------ scripted presses (--press)
struct ScriptedPress { u32 bits; s32 from, to, period; f32 sx, sy; BOOL swing, nswing; u32 gestures; f32 tilt; u32 mouse; s32 wheel; s32 row; };
static ScriptedPress sPress[2048];         // the playthrough passes several hundred
static int sPressCount;

static const PortBinding* FindBinding(const char* name, size_t len) {
    for (int i = 0; i < gPortBindingCount; i++)
        if (strlen(gPortBindings[i].name) == len && !_strnicmp(gPortBindings[i].name, name, len)) return &gPortBindings[i];
    return NULL;
}

BOOL PortInputAddPress(const char* spec) {
    const char* at = strchr(spec, '@');
    if (!at || sPressCount >= (int)(sizeof(sPress) / sizeof(sPress[0]))) return FALSE;
    // The mouse's own inputs: whatever row they are bound to gets them.
    static const struct { const char* name; u32 mouse; s32 wheel; } kMouse[] = {
        {"CLICK", 1u << 1, 0}, {"RCLICK", 1u << 2, 0}, {"MCLICK", 1u << 3, 0}, {"WHEEL_UP", 0, 1}, {"WHEEL_DOWN", 0, -1},
    };
    s32 mouseRow = -1;
    for (s32 i = 0; i < (s32)(sizeof(kMouse) / sizeof(kMouse[0])); i++)
        if (strlen(kMouse[i].name) == (size_t)(at - spec) && !_strnicmp(kMouse[i].name, spec, (size_t)(at - spec))) mouseRow = i;
    const PortBinding* b = mouseRow < 0 ? FindBinding(spec, (size_t)(at - spec)) : NULL;
    if (!b && mouseRow < 0) return FALSE;
    ScriptedPress& p = sPress[sPressCount];
    memset(&p, 0, sizeof(p));
    char* end;
    p.from = strtol(at + 1, &end, 10);
    p.to = (*end == '-') ? strtol(end + 1, &end, 10) : p.from + 5;     // a press lasts 6 frames by default
    if (*end == '/') p.period = strtol(end + 1, NULL, 10);             // FROM-TO/N: a 6-frame press every N frames
    if (mouseRow >= 0) {
        p.mouse = kMouse[mouseRow].mouse;
        p.wheel = kMouse[mouseRow].wheel;                              // a notch at FROM (and at each PERIOD)
        sPressCount++;
        return TRUE;
    }
    switch (b->action) {
    case PORT_IN_BUTTON:      p.bits = b->wiiBits; break;
    case PORT_IN_STICK_UP:    p.sy = 1.0f; break;
    case PORT_IN_STICK_DOWN:  p.sy = -1.0f; break;
    case PORT_IN_STICK_LEFT:  p.sx = -1.0f; break;
    case PORT_IN_STICK_RIGHT: p.sx = 1.0f; break;
    case PORT_IN_SWING:       p.swing = TRUE; break;
    case PORT_IN_NSWING:      p.nswing = TRUE; break;
    case PORT_IN_TILT_LEFT:   p.tilt = 0.5f; break;
    case PORT_IN_TILT_RIGHT:  p.tilt = -0.5f; break;
    case PORT_IN_RSTROKE: case PORT_IN_NTHRUST: case PORT_IN_RSHAKE: p.gestures = 1u << (b->action - PORT_IN_RSTROKE); break;
    default:                  p.row = (s32)(b - gPortBindings) + 1; break;   // held as the row itself (a minigame row)
    }
    sPressCount++;
    return TRUE;
}

// --accel R|N:X,Y[,Z]@FROM-TO[/PERIOD[xLEN]]: during those frames the remote's (R) or the Nunchuk's (N) accelerometer
// reads X,Y g (gravity is 0,-1; Z, the remote's long axis, 0 unless given); with /PERIOD only the first LEN frames (default 6) of every PERIOD. A later entry wins. For
// headless tests of the motion challenges, whose recognizers want particular strokes.
struct ScriptedAccelEntry { s32 dev, from, to, period, len; f32 x, y, z; };
static ScriptedAccelEntry sAccel[512];
static int sAccelCount;

BOOL PortInputAddAccel(const char* spec) {
    if (sAccelCount >= (int)(sizeof(sAccel) / sizeof(sAccel[0]))) return FALSE;
    ScriptedAccelEntry a;
    memset(&a, 0, sizeof(a));
    if (spec[0] == 'R' || spec[0] == 'r') a.dev = 0;
    else if (spec[0] == 'N' || spec[0] == 'n') a.dev = 1;
    else return FALSE;
    if (spec[1] != ':') return FALSE;
    char* e;
    a.x = (f32)strtod(spec + 2, &e);
    if (*e != ',') return FALSE;
    a.y = (f32)strtod(e + 1, &e);
    if (*e == ',') a.z = (f32)strtod(e + 1, &e);
    if (*e != '@') return FALSE;
    a.from = strtol(e + 1, &e, 10);
    a.to = (*e == '-') ? strtol(e + 1, &e, 10) : a.from;
    a.len = 6;
    if (*e == '/') {
        a.period = strtol(e + 1, &e, 10);
        if (*e == 'x') a.len = strtol(e + 1, &e, 10);
    }
    if (*e || a.to < a.from || a.period < 0) return FALSE;
    sAccel[sAccelCount++] = a;
    return TRUE;
}

static void ScriptedAccel(s32 dev, s32 frame, f32* x, f32* y, f32* z) {
    for (int i = 0; i < sAccelCount; i++) {
        const ScriptedAccelEntry& a = sAccel[i];
        if (a.dev != dev || frame < a.from || frame > a.to) continue;
        if (a.period > 0 && (frame - a.from) % a.period >= a.len) continue;
        *x = a.x; *y = a.y;
        if (z) *z = a.z;
    }
}

// ------------------------------------------------------------------ gestures
// A gesture is a stroke of GESTURE_HALF samples one way and the same back: long and strong enough for the spike
// recognizers (MultidirectionalSpikeRecognizer_Recognize) at the port's one record a frame. The values are the strokes tools/playthrough.py wins
// Buried Treasure with. A stroke once begun is finished, so a short tap is one whole stroke; held, it repeats.
enum { GESTURE_COUNT = 3, GESTURE_HALF = 15 };
static const struct { s32 dev; f32 x1, y1, x2, y2; } kGestures[GESTURE_COUNT] = {
    {0, -2.5f, -1.0f, 2.5f, -1.0f},     // RSTROKE: the remote left, then right
    {1,  0.0f, -3.5f, 0.0f,  2.5f},     // NTHRUST: the Nunchuk past gravity, then back
    {0,  0.0f, -3.5f, 0.0f,  2.5f},     // RSHAKE: the same with the remote
};

// One sample of gesture g: *phase is how far into its stroke it is (0 = at rest). Writes x, y of its device.
static BOOL GestureSample(int g, BOOL held, s32* phase, f32* x, f32* y) {
    if (!held && !*phase) return FALSE;
    BOOL first = *phase < GESTURE_HALF;
    *x = first ? kGestures[g].x1 : kGestures[g].x2;
    *y = first ? kGestures[g].y1 : kGestures[g].y2;
    *phase = (*phase + 1) % (2 * GESTURE_HALF);
    return TRUE;
}

// ------------------------------------------------------------------ mouse-driven motion
// While MOUSE_MOTION is held the mouse's movement picks one of the shapes above (so the recognizers get strokes of the
// right strength and length whatever the hand does): mostly sideways = RSTROKE, mostly up and down = RSHAKE, going
// round = SWING the same way round, and with MOUSE_NUNCHUK any movement = NTHRUST.
struct MouseMotion {
    f32 vx, vy;             // smoothed movement, in window heights a sample
    f32 across, along;      // smoothed |x| and |y|
    f32 angle, turn;        // the direction last seen, and how far it has gone round lately
    s32 left;               // samples the motion lasts after the mouse last moved
};
#define MOUSE_MOVE   0.006f     // about 6 pixels a frame in a 1080-line window
#define MOUSE_HOLD   12         // bridges the standstill where a drag turns back
#define MOUSE_CIRCLE 3.2f       // radians gone round before it counts as a circle

// One sample: the mouse moved dx, dy (window heights, y down). Returns gesture bits (1 << g); *swing = -1 / +1 for a
// circle.
static u32 MouseMotionStep(MouseMotion* m, f32 dx, f32 dy, BOOL nunchuk, s32* swing) {
    *swing = 0;
    m->vx = 0.6f * m->vx + 0.4f * dx;
    m->vy = 0.6f * m->vy + 0.4f * dy;
    m->across = 0.9f * m->across + 0.1f * fabsf(dx);
    m->along = 0.9f * m->along + 0.1f * fabsf(dy);
    m->turn *= 0.98f;
    if (sqrtf(m->vx * m->vx + m->vy * m->vy) > MOUSE_MOVE) {
        f32 angle = atan2f(m->vy, m->vx);
        if (m->left > 0) {
            f32 d = angle - m->angle;
            if (d > 3.14159265f) d -= 6.2831853f;
            if (d < -3.14159265f) d += 6.2831853f;
            if (fabsf(d) < 1.6f) m->turn += d;
            else m->turn = 0.0f;                    // turned back: a stroke, not a circle
        }
        m->angle = angle;
        m->left = MOUSE_HOLD;
    } else if (m->left > 0 && !--m->left) {
        m->turn = 0.0f;
    }
    if (!m->left) return 0;
    if (nunchuk) return 1u << 1;
    if (fabsf(m->turn) > MOUSE_CIRCLE) { *swing = m->turn > 0.0f ? 1 : -1; return 0; }
    return m->across >= m->along ? 1u << 0 : 1u << 2;
}

// --pointer X,Y@FRAME: from that frame on the pointer is at output pixel X,Y (mapped exactly as the mouse;
// a later entry moves it), for headless tests.
struct ScriptedPointer { s32 from; f32 wx, wy; BOOL console; };    // console: wx, wy are the console pointer itself
static ScriptedPointer sPointer[512];
static int sPointerCount;

BOOL PortInputAddPointer(const char* spec) {
    const char* at = strchr(spec, '@');
    if (!at || sPointerCount >= (int)(sizeof(sPointer) / sizeof(sPointer[0]))) return FALSE;
    char* e1; char* e2;
    f32 x = (f32)strtod(spec, &e1);
    if (*e1 != ',') return FALSE;
    f32 y = (f32)strtod(e1 + 1, &e2);
    if (e2 != at) return FALSE;
    ScriptedPointer& p = sPointer[sPointerCount++];
    p.from = atoi(at + 1);
    p.wx = x; p.wy = y;      // output pixels; divided by the output size when sampled (--res may follow)
    p.console = FALSE;
    return TRUE;
}

// A scripted pointer given as the console's own pointer values (-1..1, as PortGfxPointer makes them): it hits the
// same widget at any window size and aspect (--bench).
void PortInputAddConsolePointer(f32 px, f32 py, s32 frame) {
    if (sPointerCount >= 32) return;
    ScriptedPointer& p = sPointer[sPointerCount++];
    p.from = frame; p.wx = px; p.wy = py; p.console = TRUE;
}

// --pointer-path FILE: a moving pointer for headless tests (the Weld-O-Tron's seam). Each line is "FRAME X Y", X and Y
// in pixels of a 1920x1080 picture; between two lines of one file the pointer moves in a straight line, and from a
// file's first frame to its last it replaces the --pointer entries. Lines starting with # are skipped.
struct PathKey { s32 frame; f32 x, y; s32 file; };
static PathKey* sPath;
static int sPathCount, sPathCap, sPathFiles;

BOOL PortInputAddPointerPath(const char* file) {
    FILE* f = fopen(file, "r");
    if (!f) return FALSE;
    char line[128];
    int added = 0;
    while (fgets(line, sizeof line, f)) {
        int frame; float x, y;
        if (line[0] == '#' || sscanf(line, "%d %f %f", &frame, &x, &y) != 3) continue;
        if (sPathCount == sPathCap) {
            int cap = sPathCap ? sPathCap * 2 : 1024;
            PathKey* grown = (PathKey*)realloc(sPath, cap * sizeof(PathKey));
            if (!grown) break;
            sPath = grown; sPathCap = cap;
        }
        if (added && frame <= sPath[sPathCount - 1].frame) continue;      // frames must rise within a file
        PathKey k = { frame, x, y, sPathFiles };
        sPath[sPathCount++] = k; added++;
    }
    fclose(f);
    sPathFiles++;
    return added > 0;
}

// --input-file FILE: scripted input from a file, for runs whose list is too long for Windows' command line. Each line is
// one option without its dashes and its value: "press SPEC", "accel SPEC", "pointer SPEC" or "pointer-path FILE" (the rest
// of the line is the file name). Lines starting with # and empty lines are skipped. A line that is refused is printed the
// way the option itself would be.
// --input-file "driver FROM-TO": the battle driver (port_runtime.cpp) plays the player's side of any battle in those frames.
static s32 sDriverFrom[32], sDriverTo[32], sDriverVer[32], sDriverCount;
BOOL PortInputAddDriver(const char* spec) {
    char* end;
    if (sDriverCount >= 32) return FALSE;
    sDriverFrom[sDriverCount] = strtol(spec, &end, 10);
    if (*end != '-') return FALSE;
    sDriverTo[sDriverCount] = strtol(end + 1, &end, 10);
    sDriverVer[sDriverCount++] = (*end == ':') ? strtol(end + 1, NULL, 10) : 1;   // FROM-TO[:POLICY]
    return TRUE;
}
static f32 sDriverSx, sDriverSy;
// The stitching driver's remote (port_runtime.cpp): the pointer in KPAD units, the twist in radians, the Nunchuk swing.
static BOOL sStitchOn, sStitchSwing;
static f32  sStitchX, sStitchY, sStitchRoll;
void PortInputDriverStitch(BOOL on, f32 x, f32 y, f32 roll, BOOL swing) {
    sStitchOn = on; sStitchX = x; sStitchY = y; sStitchRoll = roll; sStitchSwing = swing;
}
void PortInputDriverStick(f32 x, f32 y) { sDriverSx = x; sDriverSy = y; }   // the stick the driver holds (while its window lasts)
s32 PortInputDriverPolicy(s32 frame) {
    for (s32 i = 0; i < sDriverCount; i++) if (frame >= sDriverFrom[i] && frame <= sDriverTo[i]) return sDriverVer[i];
    return 0;
}
BOOL PortInputDriverActive(s32 frame) {
    for (s32 i = 0; i < sDriverCount; i++) if (frame >= sDriverFrom[i] && frame <= sDriverTo[i]) return TRUE;
    return FALSE;
}

BOOL PortInputAddFile(const char* file) {
    FILE* f = fopen(file, "r");
    if (!f) return FALSE;
    char line[1024];
    while (fgets(line, sizeof line, f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!line[0] || line[0] == '#') continue;
        char* v = strchr(line, ' ');
        if (v) *v++ = 0;
        BOOL ok = FALSE;
        if (v && !strcmp(line, "press")) ok = PortInputAddPress(v);
        else if (v && !strcmp(line, "accel")) ok = PortInputAddAccel(v);
        else if (v && !strcmp(line, "driver")) ok = PortInputAddDriver(v);
        else if (v && !strcmp(line, "pointer")) ok = PortInputAddPointer(v);
        else if (v && !strcmp(line, "pointer-path")) ok = PortInputAddPointerPath(v);
        if (!ok) fprintf(stderr, "[port] --%s %s: refused (from --input-file)\n", line, v ? v : "");
    }
    fclose(f);
    return TRUE;
}

// The path's pointer at this frame, as a place in the 1920x1080 picture (0..1 each way).
static BOOL PathPointer(s32 frame, f32* wx, f32* wy) {
    for (int i = 0; i < sPathCount; i++) {
        const PathKey& a = sPath[i];
        BOOL last = i + 1 == sPathCount || sPath[i + 1].file != a.file;
        if (frame < a.frame || (!last && frame >= sPath[i + 1].frame) || (last && frame != a.frame)) continue;
        f32 t = last ? 0.0f : (f32)(frame - a.frame) / (f32)(sPath[i + 1].frame - a.frame);
        *wx = (a.x + (last ? 0.0f : (sPath[i + 1].x - a.x) * t)) / 1920.0f;
        *wy = (a.y + (last ? 0.0f : (sPath[i + 1].y - a.y) * t)) / 1080.0f;
        return TRUE;
    }
    return FALSE;
}

// ------------------------------------------------------------------ XInput (loaded on demand)
typedef DWORD (WINAPI* XInputGetStateFn)(DWORD, XINPUT_STATE*);
static XInputGetStateFn sXInputGetState;
static BOOL sXInputTried;
// The self-test feeds a pad state through the same path as a real pad (no window there, so ReadPad is the only way in).
static XINPUT_STATE sTestPad;
static BOOL sTestPadOn;

static BOOL ReadPad(XINPUT_STATE* st) {
    if (sTestPadOn) { *st = sTestPad; return TRUE; }
    if (!sXInputTried) {
        sXInputTried = TRUE;
        HMODULE m = LoadLibraryA("xinput1_4.dll");
        if (!m) m = LoadLibraryA("xinput9_1_0.dll");
        if (m) sXInputGetState = (XInputGetStateFn)GetProcAddress(m, "XInputGetState");
    }
    if (!sXInputGetState) return FALSE;
    // XInputGetState on an empty slot is slow (it looks for the device each time), so the slot of the pad in use is read every
    // frame and the empty slots are searched again at most once a second.
    static DWORD sSlot = 4, sNextScan;
    if (sSlot < 4) {
        memset(st, 0, sizeof(*st));
        if (sXInputGetState(sSlot, st) == ERROR_SUCCESS) return TRUE;
        sSlot = 4;
        sNextScan = 0;
    }
    DWORD now = GetTickCount();
    if (sNextScan && (LONG)(now - sNextScan) < 0) return FALSE;
    for (DWORD i = 0; i < 4; i++) {
        memset(st, 0, sizeof(*st));
        if (sXInputGetState(i, st) == ERROR_SUCCESS) { sSlot = i; return TRUE; }   // the first pad connected
    }
    sNextScan = now + 1000;
    if (!sNextScan) sNextScan = 1;
    return FALSE;
}

static f32 Axis(SHORT v, SHORT dead) {
    if (v > -dead && v < dead) return 0.0f;
    f32 f = (v < 0) ? (v + dead) / (32768.0f - dead) : (v - dead) / (32767.0f - dead);
    return f < -1.0f ? -1.0f : f > 1.0f ? 1.0f : f;
}

// The pad's state as PortBinding.pad bits: the buttons, the triggers past their threshold, and the right stick
// pushed past half way in each direction.
static u32 PadBitsOf(const XINPUT_GAMEPAD& g) {
    u32 bits = g.wButtons;
    if (g.bLeftTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) bits |= PAD_LT;
    if (g.bRightTrigger > XINPUT_GAMEPAD_TRIGGER_THRESHOLD) bits |= PAD_RT;
    f32 rx = Axis(g.sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    f32 ry = Axis(g.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    if (rx > 0.5f) bits |= PAD_RS_RIGHT;
    if (rx < -0.5f) bits |= PAD_RS_LEFT;
    if (ry > 0.5f) bits |= PAD_RS_UP;
    if (ry < -0.5f) bits |= PAD_RS_DOWN;
    return bits;
}

// The buttons of the first connected pad held now, as PortBinding.pad bits (the settings screen's capture).
u32 PortInputPadBits(void) {
    XINPUT_STATE st;
    if (!ReadPad(&st)) return 0;
    return PadBitsOf(st.Gamepad);
}

// ------------------------------------------------------------------ the remote's state
extern "C" BOOL PortUiNavigate(int dx, int dy, f32* px, f32* py);
struct RemoteState { u32 hold; f32 sx, sy; f32 px, py; BOOL pointerValid; BOOL swing, nswing; u32 gestures; s32 swingDir; f32 tilt;
                     f32 twist; s32 twistSteps; BOOL fire; };   // the minigame rows: held twist (+1 left), wheel steps, fire held
PORT_SAVED_BEGIN                     // what the game was last told about the controller goes into a savestate
static f32  sPadPx, sPadPy;          // the pointer moved by the right stick
static BOOL sPadPointer;
static s32  sScriptFrom;             // the frame of the --pointer entry last applied
static u32  sNavLastHold, sLastHold;
static f32  sSwingAngle, sLastX, sLastY = -1.0f;
static f32  sNSwingAngle, sNLastX, sNLastY = -1.0f;   // the Nunchuk's
static s32  sGesturePhase[GESTURE_COUNT];
static f32  sRoll;                    // the remote twisted about its long axis, radians (the horizon)
static f32  sTwistTo;                 // in a profile that twists (the Stitch-O-Matic): where sRoll is turning to
static s32  sFireLeft;                // frames left of the Nunchuk shake a FIRE press started
static BOOL sFireWas;
PORT_SAVED_END

#define PAD_NO_KEYS 0x80000000u     // the window has not the focus: only the pad counts

// The keys and mouse buttons, read once per Sample (each GetAsyncKeyState is a call into the system; bindings share keys).
static u32  sKeyRead;                 // Sample's count, so a key read in an earlier Sample is read again
static u32  sKeySeen[256];            // sKeyRead when that key was read
static BOOL sKeyDown[256];
// A key or button already held when the window gets (or loses) the focus, or a mouse button pressed with the cursor
// outside the client area (the click that activates the window, the title bar, a border), is not the game's: it is
// ignored until it is let go.
static BOOL sKeyBlocked[256];
static BOOL sKeyWas[256];             // the key as last read, for a mouse button's press
static BOOL sHadFocus;

static BOOL CursorInClient() {
    HWND wnd = PortGfxWindow();
    POINT pt; RECT rc;
    if (!wnd || !GetCursorPos(&pt) || WindowFromPoint(pt) != wnd) return FALSE;
    return ScreenToClient(wnd, &pt) && GetClientRect(wnd, &rc) && pt.x >= 0 && pt.y >= 0 && pt.x < rc.right && pt.y < rc.bottom;
}

static void FocusChanged(BOOL focus) {
    if (focus == sHadFocus) return;
    sHadFocus = focus;
    for (int vk = 1; vk < 256; vk++) {
        sKeyBlocked[vk] = (GetAsyncKeyState(vk) & 0x8000) != 0;
        sKeyWas[vk] = sKeyBlocked[vk];
    }
}

static BOOL KeyDown(int vk) {
    vk &= 0xFF;
    if (sKeySeen[vk] != sKeyRead) {
        sKeySeen[vk] = sKeyRead;
        BOOL raw = (GetAsyncKeyState(vk) & 0x8000) != 0;
        if (!raw) sKeyBlocked[vk] = FALSE;
        else if (!sKeyWas[vk] && (vk == VK_LBUTTON || vk == VK_RBUTTON || vk == VK_MBUTTON) && !CursorInClient())
            sKeyBlocked[vk] = TRUE;
        sKeyWas[vk] = raw;
        sKeyDown[vk] = raw && !sKeyBlocked[vk];
    }
    return sKeyDown[vk];
}

static u32 sScriptMouse;              // --press CLICK / RCLICK / MCLICK held in this Sample (bit 1 << PortBinding.mouse)

static BOOL BindingHeld(const PortBinding& b, u32 padBits) {
    if (b.pad && (padBits & b.pad)) return TRUE;
    if (b.mouse >= 1 && b.mouse <= 3 && (sScriptMouse & (1u << b.mouse))) return TRUE;
    if (padBits & PAD_NO_KEYS) return FALSE;
    for (int k = 0; k < 2; k++)
        if (b.key[k] && KeyDown(b.key[k])) return TRUE;
    static const int kButton[4] = {0, VK_LBUTTON, VK_RBUTTON, VK_MBUTTON};
    return b.mouse >= 1 && b.mouse <= 3 && KeyDown(kButton[b.mouse]);
}

// A usual row whose key, mouse button or pad button a row of the profile in play takes (all but FIRE take theirs):
// the row without them.
static PortBinding WithoutTaken(const PortBinding& b, int profile) {
    PortBinding r = b;
    if (profile == PORT_PROFILE_ALL || b.profile != PORT_PROFILE_ALL) return r;
    for (int i = 0; i < gPortBindingCount; i++) {
        const PortBinding& m = gPortBindings[i];
        if (m.profile != profile || m.action == PORT_IN_FIRE) continue;
        for (int k = 0; k < 2; k++)
            for (int j = 0; j < 2; j++)
                if (r.key[k] && r.key[k] == m.key[j]) r.key[k] = 0;
        if (r.mouse && r.mouse == m.mouse) r.mouse = 0;
        r.pad &= ~m.pad;
    }
    // The right stick aims in a profile: it does not twist as a tilt row would have it.
    if (b.action == PORT_IN_TILT_LEFT || b.action == PORT_IN_TILT_RIGHT) r.pad &= ~(PAD_RS_LEFT | PAD_RS_RIGHT | PAD_RS_UP | PAD_RS_DOWN);
    return r;
}

int PortStitchProfileActive(void);           // port_stitch.cpp
int PortControlProfileNow(void) { return PortStitchProfileActive() ? PORT_PROFILE_STITCH : PORT_PROFILE_ALL; }
const char* PortControlProfileName(int profile) { return profile == PORT_PROFILE_STITCH ? "Stitch-O-Matic" : ""; }

static BOOL SharesKey(const PortBinding& a, const PortBinding& b) {
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 2; j++)
            if (a.key[i] && a.key[i] == b.key[j]) return TRUE;
    return FALSE;
}

static void Sample(RemoteState* r) {
    memset(r, 0, sizeof(*r));
    if (++sKeyRead == 0) { memset(sKeySeen, 0, sizeof(sKeySeen)); sKeyRead = 1; }
    s32 frame = PortFrameCount();
    const int profile = PortControlProfileNow();
    u64 rowHeld = 0;                                         // rows a --press holds as themselves
    f32 wheel = 0.0f;                                        // wheel notches this Sample (up > 0)
    sScriptMouse = 0;
    for (int i = 0; i < sPressCount; i++) {
        if (frame < sPress[i].from || frame > sPress[i].to) continue;
        if (sPress[i].wheel && (sPress[i].period > 0 ? (frame - sPress[i].from) % sPress[i].period == 0 : frame == sPress[i].from))
            wheel += (f32)sPress[i].wheel;
        if (sPress[i].period > 0 && (frame - sPress[i].from) % sPress[i].period >= 6) continue;
        sScriptMouse |= sPress[i].mouse;
        if (sPress[i].row > 0 && sPress[i].row <= 64) rowHeld |= 1ull << (sPress[i].row - 1);
        r->hold |= sPress[i].bits;
        if (sPress[i].sx) r->sx = sPress[i].sx;
        if (sPress[i].sy) r->sy = sPress[i].sy;
        if (sPress[i].swing) r->swing = TRUE;
        if (sPress[i].nswing) r->nswing = TRUE;
        r->gestures |= sPress[i].gestures;
        r->tilt += sPress[i].tilt;
    }
    if (PortInputDriverActive(frame) && (sDriverSx != 0.0f || sDriverSy != 0.0f)) { r->sx = sDriverSx; r->sy = sDriverSy; }

    {
        s32 best = -1;
        for (int i = 0; i < sPointerCount; i++)
            if (frame >= sPointer[i].from && (best < 0 || sPointer[i].from >= sPointer[best].from)) best = i;
        if (best >= 0) {
            if (sPointer[best].from != sScriptFrom) { sScriptFrom = sPointer[best].from; sPadPointer = FALSE; }   // like a mouse move: it leads again
            if (sPointer[best].console) { r->px = sPointer[best].wx; r->py = sPointer[best].wy; }
            else PortGfxPointer(sPointer[best].wx / (gPortSettings.width > 0 ? gPortSettings.width : 1920), sPointer[best].wy / (gPortSettings.height > 0 ? gPortSettings.height : 1080), &r->px, &r->py);
            r->pointerValid = TRUE;
        }
        f32 wx, wy;
        if (PathPointer(frame, &wx, &wy)) {
            PortGfxPointer(wx, wy, &r->px, &r->py);
            r->pointerValid = TRUE;
        }
        if (sStitchOn && PortInputDriverActive(frame)) {
            r->px = sStitchX; r->py = sStitchY;
            r->pointerValid = TRUE;
            if (sStitchSwing) r->nswing = TRUE;
        }
    }

    HWND wnd = PortGfxWindow();
    BOOL focus = wnd && GetForegroundWindow() == wnd && !gPortGuiOpen;   // the settings screen has the keyboard and mouse
    FocusChanged(focus);
    XINPUT_STATE pad;
    BOOL havePad = (wnd || sTestPadOn) && ReadPad(&pad);     // headless runs stay deterministic
    if (focus) wheel += PortGfxTakeWheel();                  // (the settings screen takes it while it is open)
    u32 padBits = havePad ? PadBitsOf(pad.Gamepad) : 0;
    f32 rx = 0.0f, ry = 0.0f;                                // the right stick, -1..1 (y up)
    if (havePad) {
        rx = Axis(pad.Gamepad.sThumbRX, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
        ry = Axis(pad.Gamepad.sThumbRY, XINPUT_GAMEPAD_RIGHT_THUMB_DEADZONE);
    }
    // Mouse motion: while its modifier is held the cursor is read as movement from the window's middle and then put
    // back where it was, so the game's pointer stays put. On the pad the right stick is the movement instead.
    static MouseMotion motion;
    static BOOL moving;
    static POINT anchor, centre;
    int motionRow = -1, nunchukRow = -1;
    for (int i = 0; i < gPortBindingCount; i++) {
        if (gPortBindings[i].action == PORT_IN_MOUSE_MOTION) motionRow = i;
        if (gPortBindings[i].action == PORT_IN_MOUSE_NUNCHUK) nunchukRow = i;
    }
    BOOL padMotion = motionRow >= 0 && gPortBindings[motionRow].pad && (padBits & gPortBindings[motionRow].pad);
    BOOL mouseMotion = padMotion || (focus && motionRow >= 0 && BindingHeld(gPortBindings[motionRow], padBits));
    BOOL mouseNunchuk = mouseMotion && nunchukRow >= 0 && BindingHeld(gPortBindings[nunchukRow], focus ? padBits : padBits | PAD_NO_KEYS);
    // The right stick pushed sideways by a tilt binding twists the remote: the pointer keeps its sideways place then.
    BOOL stickTilt = FALSE;
    for (int i = 0; i < gPortBindingCount; i++) {
        const PortBinding& b = gPortBindings[i];
        const PortBinding t = WithoutTaken(b, profile);
        if ((t.action == PORT_IN_TILT_LEFT || t.action == PORT_IN_TILT_RIGHT) && (t.pad & (PAD_RS_LEFT | PAD_RS_RIGHT)) && (padBits & t.pad))
            stickTilt = TRUE;
    }
    if (padMotion) {
        f32 k = 0.02f;                                        // a full push of the stick, in window heights a frame
        r->gestures |= MouseMotionStep(&motion, rx * k, -ry * k, mouseNunchuk, &r->swingDir);
        if (r->swingDir) r->swing = TRUE;
    } else if (mouseMotion) {
        RECT rc; POINT pt;
        if (GetClientRect(wnd, &rc) && rc.right > 0 && rc.bottom > 0 && GetCursorPos(&pt)) {
            f32 dx = 0.0f, dy = 0.0f;
            if (!moving) {
                anchor = pt;
                centre.x = rc.right / 2; centre.y = rc.bottom / 2;
                ClientToScreen(wnd, &centre);
                memset(&motion, 0, sizeof(motion));
                moving = TRUE;
            } else {
                dx = (f32)(pt.x - centre.x) / rc.bottom;
                dy = (f32)(pt.y - centre.y) / rc.bottom;
            }
            SetCursorPos(centre.x, centre.y);
            r->gestures |= MouseMotionStep(&motion, dx, dy, mouseNunchuk, &r->swingDir);
            if (r->swingDir) r->swing = TRUE;
        }
    } else if (moving) {
        moving = FALSE;
        if (focus) SetCursorPos(anchor.x, anchor.y);
    }

    f32 kx = 0.0f, ky = 0.0f;
    for (int i = 0; i < gPortBindingCount; i++) {
        if (gPortBindings[i].profile != PORT_PROFILE_ALL && gPortBindings[i].profile != profile) continue;
        const PortBinding b = WithoutTaken(gPortBindings[i], profile);
        if (b.action == PORT_IN_TWIST_LEFT || b.action == PORT_IN_TWIST_RIGHT) {   // the wheel: a step a notch
            s32 dir = b.action == PORT_IN_TWIST_LEFT ? 1 : -1;
            if (b.mouse == 4 && wheel > 0.0f) r->twistSteps += dir * (s32)(wheel + 0.5f);
            if (b.mouse == 5 && wheel < 0.0f) r->twistSteps += dir * (s32)(-wheel + 0.5f);
        }
        if (!(i < 64 && (rowHeld >> i) & 1) && !BindingHeld(b, focus ? padBits : padBits | PAD_NO_KEYS)) continue;
        // Shift picks the Nunchuk during mouse motion: it is not also Z then.
        if (mouseNunchuk && b.action == PORT_IN_BUTTON && SharesKey(b, gPortBindings[nunchukRow])) continue;
        switch (b.action) {
        case PORT_IN_BUTTON:      r->hold |= b.wiiBits; break;
        case PORT_IN_STICK_UP:    ky += 1.0f; break;
        case PORT_IN_STICK_DOWN:  ky -= 1.0f; break;
        case PORT_IN_STICK_LEFT:  kx -= 1.0f; break;
        case PORT_IN_STICK_RIGHT: kx += 1.0f; break;
        case PORT_IN_SWING:       r->swing = TRUE; break;
        case PORT_IN_NSWING:      r->nswing = TRUE; break;
        case PORT_IN_TILT_LEFT:   r->tilt += 0.5f; break;
        case PORT_IN_TILT_RIGHT:  r->tilt -= 0.5f; break;
        case PORT_IN_RSTROKE: case PORT_IN_NTHRUST: case PORT_IN_RSHAKE: r->gestures |= 1u << (b.action - PORT_IN_RSTROKE); break;
        case PORT_IN_TWIST_LEFT:  r->twist += 1.0f; break;
        case PORT_IN_TWIST_RIGHT: r->twist -= 1.0f; break;
        case PORT_IN_FIRE:        r->fire = TRUE; break;
        }
    }
    if (kx || ky) {
        f32 len = sqrtf(kx * kx + ky * ky);
        r->sx = kx / len; r->sy = ky / len;
    }
    if (havePad) {
        f32 ax = Axis(pad.Gamepad.sThumbLX, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
        f32 ay = Axis(pad.Gamepad.sThumbLY, XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE);
        if (ax || ay) { r->sx = ax; r->sy = ay; }
        // The right stick moves the pointer (KPAD's y grows downwards), but not while it is the motion or twists the remote.
        f32 px = stickTilt ? 0.0f : rx, py = ry;
        if (padMotion) px = py = 0.0f;
        if (px || py) {
            sPadPointer = TRUE;
            sPadPx += px * 0.03f; sPadPy -= py * 0.03f;
            sPadPx = sPadPx < -1.0f ? -1.0f : sPadPx > 1.0f ? 1.0f : sPadPx;
            sPadPy = sPadPy < -1.0f ? -1.0f : sPadPy > 1.0f ? 1.0f : sPadPy;
        }
    }

    // The d-pad / arrow keys step the pointer from item to item on screens without a selection grid.
    {
        u32 edge = r->hold & ~sNavLastHold;
        sNavLastHold = r->hold;
        int dx = (edge & W_RIGHT) ? 1 : (edge & W_LEFT) ? -1 : 0, dy = (edge & W_DOWN) ? 1 : (edge & W_UP) ? -1 : 0;
        f32 nx, ny;
        if ((dx || dy) && PortUiNavigate(dx, dy, &nx, &ny)) {
            sPadPx = nx; sPadPy = ny; sPadPointer = TRUE;
        }
    }

    // The mouse in the window's client area is the IR pointer: -1..1 across, -1 at the top.
    if (focus) {
        POINT pt; RECT rc;
        BOOL have = moving ? (pt = anchor, TRUE) : GetCursorPos(&pt);
        if (have && ScreenToClient(wnd, &pt) && GetClientRect(wnd, &rc) && rc.right > 0 && rc.bottom > 0 &&
            pt.x >= 0 && pt.y >= 0 && pt.x < rc.right && pt.y < rc.bottom) {
            static POINT last = {-1, -1};
            if (pt.x != last.x || pt.y != last.y) sPadPointer = FALSE;  // the mouse moved: it leads again
            last = pt;
            if (!sPadPointer) {
                PortGfxPointer((f32)pt.x / rc.right, (f32)pt.y / rc.bottom, &r->px, &r->py);
                r->pointerValid = TRUE;
            }
        }
    }
    if (sPadPointer) { r->px = sPadPx; r->py = sPadPy; r->pointerValid = TRUE; }
}

extern "C" {

// KPADRead(channel, samples, capacity): the remote's samples since the last call, newest first;
// returns how many (one per call here). A sample is the SDK's KPADStatus (0x84 bytes): hold /
// trigger / release at +0x00/+0x04/+0x08, the accelerometer at +0x0C (y = -1 is the remote lying
// flat) and its length at +0x18, the pointer at +0x20, the horizon at +0x34, dist at +0x48,
// acc_vertical at +0x54, the extension type at +0x5C (1 = Nunchuk), the error at +0x5D (0 = fine,
// -1 = no controller), the pointer-valid flag at +0x5E, then the Nunchuk's stick (+0x60) and
// accelerometer (+0x68) with its length (+0x74). Channels 1 to 3 have nothing connected.
s32 KPADRead(s32 chan, u8* buf, s32 count) {
    if (!buf || count < 1) return 0;
    memset(buf, 0, 0x84);
    if (chan != 0) { buf[0x5C] = 253; buf[0x5D] = 0xFF; return 0; }
    RemoteState r;
    Sample(&r);
    const int profile = PortControlProfileNow();
    // FIRE: a press makes one whole Nunchuk shake, down and up (NSWING's 30-sample stroke), however short the click.
    if (r.fire && !sFireWas && sFireLeft == 0) { sFireLeft = 32; sNSwingAngle = 0.0f; }
    sFireWas = r.fire;
    if (sFireLeft > 0) { r.nswing = TRUE; sFireLeft--; }
    // The gestures' samples for this record, per device (0 remote, 1 Nunchuk); they replace SWING / NSWING.
    f32 gx[2], gy[2];
    BOOL gesture[2] = {FALSE, FALSE};
    for (int g = 0; g < GESTURE_COUNT; g++) {
        s32 dev = kGestures[g].dev;
        if (GestureSample(g, (r.gestures >> g) & 1, &sGesturePhase[g], &gx[dev], &gy[dev])) gesture[dev] = TRUE;
    }
    *(u32*)(buf + 0x00) = r.hold;
    *(u32*)(buf + 0x04) = r.hold & ~sLastHold;
    *(u32*)(buf + 0x08) = sLastHold & ~r.hold;
    // A mod's screen in I.G.O.R. takes the buttons it uses (port_modigor.cpp): the game does not see them.
    const u32 modTook = PortModIgorPad(r.hold, r.hold & ~sLastHold);
    sLastHold = r.hold;
    for (int i = 0; i < 3; i++) *(u32*)(buf + i * 4) &= ~modTook;
    *(f32*)(buf + 0x10) = -1.0f;        // acc.y: gravity
    *(f32*)(buf + 0x18) = 1.0f;         // its length
    // SWING held: the acceleration goes round in the remote's x-y plane, three turns a second at 60
    // samples, 2 g around gravity. The game's swing detectors (CyclicRotationRecognizer_Recognize, SpikeRecognizer_Recognize) follow the
    // accelerometer from sample to sample across the axis planes; +0x1C is how far it moved.
    {
        f32 ax = 0.0f, ay = -1.0f;
        if (r.swing) {
            sSwingAngle += r.swingDir < 0 ? -0.314159265f : 0.314159265f;
            if (sSwingAngle > 6.2831853f) sSwingAngle -= 6.2831853f;
            if (sSwingAngle < 0.0f) sSwingAngle += 6.2831853f;
            ax = 2.0f * cosf(sSwingAngle);
            ay = -1.0f + 2.0f * sinf(sSwingAngle);
        }
        if (gesture[0]) { ax = gx[0]; ay = gy[0]; }
        f32 az = r.tilt;
        ScriptedAccel(0, PortFrameCount(), &ax, &ay, &az);
        *(f32*)(buf + 0x14) = az;
        *(f32*)(buf + 0x0C) = ax;
        *(f32*)(buf + 0x10) = ay;
        *(f32*)(buf + 0x18) = sqrtf(ax * ax + ay * ay);
        *(f32*)(buf + 0x1C) = sqrtf((ax - sLastX) * (ax - sLastX) + (ay - sLastY) * (ay - sLastY));
        sLastX = ax; sLastY = ay;
    }
    if (r.pointerValid) {
        *(f32*)(buf + 0x20) = r.px;
        *(f32*)(buf + 0x24) = r.py;
        *(f32*)(buf + 0x48) = 1.0f;     // dist: a metre from the sensor bar
        buf[0x5E] = 2;                  // dpd_valid_fg: both points seen
    }
    // Twisting the remote (Ancient Puzzle turns the held piece by it, WiiInputHistory_GetRoll: atan2 of the horizon):
    // TILT_LEFT / TILT_RIGHT turn the horizon while A or B is held, and it is level again once both are let go.
    // The Stitch-O-Matic's staple turns three times as far as the remote (port_stitch.cpp) and is the same turned half round,
    // so there the twist stays where it is put: TWIST and TILT held turn it, a wheel notch steps it 7.5 degrees of
    // staple (2.5 of the remote) and the remote follows smoothly; it wraps at a third of a turn either way.
    if (profile == PORT_PROFILE_STITCH) {
        const f32 rate = 0.025f, step = 0.0436332f, third = 1.0471976f;
        f32 held = r.twist + (r.tilt > 0.0f ? 1.0f : r.tilt < 0.0f ? -1.0f : 0.0f);
        held = held > 1.0f ? 1.0f : held < -1.0f ? -1.0f : held;
        sTwistTo += held * rate + (f32)r.twistSteps * step;
        f32 d = sTwistTo - sRoll;
        d = d > 0.035f ? 0.035f : d < -0.035f ? -0.035f : d;
        sRoll += d;
        if (sRoll > third) { sRoll -= third; sTwistTo -= third; }
        if (sRoll < -third) { sRoll += third; sTwistTo += third; }
    } else {
        if (!(r.hold & (W_A | W_B))) sRoll = 0.0f;
        else if (r.tilt > 0.0f) sRoll += 0.025f;
        else if (r.tilt < 0.0f) sRoll -= 0.025f;
        if (sRoll > 3.1415927f) sRoll -= 6.2831853f;
        if (sRoll < -3.1415927f) sRoll += 6.2831853f;
        sTwistTo = sRoll;
    }
    if (sStitchOn && PortInputDriverActive(PortFrameCount())) sTwistTo = sRoll = sStitchRoll;
    *(f32*)(buf + 0x34) = cosf(sRoll);  // horizon: level at (1, 0)
    *(f32*)(buf + 0x38) = sinf(sRoll);
    *(f32*)(buf + 0x54) = 1.0f;         // acc_vertical.x
    buf[0x5C] = 1;                      // Nunchuk attached
    *(f32*)(buf + 0x60) = r.sx;
    *(f32*)(buf + 0x64) = r.sy;
    // The Nunchuk's accelerometer (+0x68), its length (+0x74) and how far it moved (+0x78): at rest gravity only;
    // NSWING held circles it like SWING does the remote's.
    {
        f32 ax = 0.0f, ay = -1.0f;
        if (r.nswing) {
            // a shake up and down: a quarter second each way at 2.5 g past gravity (the spike recognizers add up
            // how far each sample goes past 0.2 g; Buried Treasure's shovel needs more than 30 in one stroke)
            sNSwingAngle += 1.0f;
            if (sNSwingAngle >= 30.0f) sNSwingAngle -= 30.0f;
            ay = sNSwingAngle < 15.0f ? -3.5f : 1.5f;
        }
        if (gesture[1]) { ax = gx[1]; ay = gy[1]; }
        ScriptedAccel(1, PortFrameCount(), &ax, &ay, NULL);
        *(f32*)(buf + 0x68) = ax;
        *(f32*)(buf + 0x6C) = ay;
        *(f32*)(buf + 0x74) = sqrtf(ax * ax + ay * ay);
        *(f32*)(buf + 0x78) = sqrtf((ax - sNLastX) * (ax - sNLastX) + (ay - sNLastY) * (ay - sNLastY));
        sNLastX = ax; sNLastY = ay;
    }
    return 1;
}

// WPADProbe(channel, device type): 0 and type 1 = a remote with a Nunchuk; -1 and type 253 = no
// controller on this channel.
s32 WPADProbe(s32 chan, u32* type) {
    if (chan != 0) { if (type) *type = 253; return -1; }
    if (type) *type = 1;
    return 0;
}

// WPADGetInfo(channel, WPADInfo*): 0 and the remote's state, -1 without a controller. WPADInfo is 0x18 bytes:
// BOOL dpd, speaker, attach, lowBat, nearempty, then u8 battery, led, protocol, firmware. The game reads lowBat
// (+0xC) to show its low-battery warning, so the struct must always be written: left as it was, the warning
// came and went with whatever the caller's stack held.
s32 fn_80272B64(s32 chan, u8* info) {
    if (chan != 0) return -1;
    memset(info, 0, 0x18);
    *(s32*)(info + 0x8) = 1;     // attach: the Nunchuk
    info[0x14] = 4;              // battery: full
    return 0;
}

}  // extern "C"

// The self-test's pad: buttons, the left stick's x, the right stick's x and y, and the two triggers.
static void SetTestPad(WORD buttons, SHORT lx, SHORT rx, SHORT ry, BYTE lt, BYTE rt) {
    memset(&sTestPad, 0, sizeof(sTestPad));
    sTestPad.Gamepad.wButtons = buttons;
    sTestPad.Gamepad.sThumbLX = lx;
    sTestPad.Gamepad.sThumbRX = rx;
    sTestPad.Gamepad.sThumbRY = ry;
    sTestPad.Gamepad.bLeftTrigger = lt;
    sTestPad.Gamepad.bRightTrigger = rt;
}

int PortSelfTestInput(void) {
    int fails = 0;
    if (!FindBinding("A", 1) || FindBinding("Q", 1)) fails++;
    int saved = sPressCount;
    if (!PortInputAddPress("a@0-1000000") || PortInputAddPress("nope@3")) fails++;
    u8 buf[0x84];
    if (KPADRead(0, buf, 1) != 1 || !(*(u32*)buf & W_A) || buf[0x5C] != 1) fails++;
    if (KPADRead(1, buf, 1) != 0 || buf[0x5D] != 0xFF) fails++;
    sPressCount = saved;
    // The mouse's own --press names, and the Stitch-O-Matic's rows; CLICK reaches A through the A row's left button.
    if (!PortInputAddPress("CLICK@0-1000000") || !PortInputAddPress("wheel_up@3") || !PortInputAddPress("WHEEL_DOWN@3-9/2") ||
        !PortInputAddPress("TWIST_LEFT@3") || !PortInputAddPress("FIRE@3") || PortInputAddPress("WHEEL@3")) fails++;
    if (KPADRead(0, buf, 1) != 1 || !(*(u32*)buf & W_A)) fails++;
    sPressCount = saved;

    // Held, RSTROKE and NTHRUST give sample for sample the strokes the playthrough's `dig` stage wins with.
    int savedAccel = sAccelCount;
    sAccelCount = 0;
    PortInputAddAccel("R:-2.5,-1@0-199/30x15");   PortInputAddAccel("R:2.5,-1@15-199/30x15");
    PortInputAddAccel("N:0,-3.5@200-399/30x15");  PortInputAddAccel("N:0,2.5@215-399/30x15");
    for (int g = 0; g < 2; g++) {
        s32 phase = 0, from = g * 200;
        for (s32 f = 0; f < 200; f++) {
            f32 x = 0.0f, y = -1.0f, wx = 0.0f, wy = -1.0f;
            GestureSample(g, f < 180, &phase, &x, &y);
            if (f < 180) ScriptedAccel(kGestures[g].dev, from + f, &wx, &wy, NULL); // 180 on: released, at rest
            if (x != wx || y != wy) { fails++; break; }
        }
    }
    sAccelCount = savedAccel;
    // A tap is a whole stroke.
    {
        s32 phase = 0, n = 0;
        f32 x, y;
        while (n < 100 && GestureSample(0, n == 0, &phase, &x, &y)) n++;
        if (n != 2 * GESTURE_HALF) fails++;
    }
    // The bindings reach their own device's accelerometer through KPADRead (+0x0C remote, +0x68 Nunchuk).
    static const char* const kPress[GESTURE_COUNT] = {"rstroke@0-1000000", "nthrust@0-1000000", "rshake@0-1000000"};
    s32 phases[GESTURE_COUNT];
    memcpy(phases, sGesturePhase, sizeof(phases));
    for (int g = 0; g < GESTURE_COUNT && !sAccelCount; g++) {
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        if (!PortInputAddPress(kPress[g])) { fails++; continue; }
        const f32* acc = (const f32*)(buf + (kGestures[g].dev ? 0x68 : 0x0C));
        if (KPADRead(0, buf, 1) != 1 || acc[0] != kGestures[g].x1 || acc[1] != kGestures[g].y1) fails++;
        sPressCount = saved;
    }
    memcpy(sGesturePhase, phases, sizeof(phases));
    // Mouse motion: a sideways drag back and forth is RSTROKE, up and down RSHAKE, a circle SWING, and with the
    // Nunchuk modifier NTHRUST; a still mouse is nothing, and the motion ends soon after the mouse stops.
    {
        for (int shape = 0; shape < 4; shape++) {
            MouseMotion m = {};
            s32 swing = 0;
            u32 bits = 0;
            for (int f = 0; f < 120; f++) {
                f32 v = (f / 15) & 1 ? -0.02f : 0.02f, a = f * 0.2094395f;
                f32 dx = shape == 0 || shape == 3 ? v : shape == 2 ? 0.03f * cosf(a) : 0.0f;
                f32 dy = shape == 1 ? v : shape == 2 ? 0.03f * sinf(a) : 0.0f;
                bits = MouseMotionStep(&m, dx, dy, shape == 3, &swing);
                static const u32 kWant[4] = {1u << 0, 1u << 2, 0, 1u << 1};
                if (f >= 90 && (bits != kWant[shape] || swing != (shape == 2 ? 1 : 0))) { fails++; break; }
            }
            for (int f = 0; f < 40; f++) bits = MouseMotionStep(&m, 0.0f, 0.0f, shape == 3, &swing);
            if (bits || swing) fails++;
        }
    }
    // Gamepad, through the same path as a real pad: the default bindings give the remote's and the Nunchuk's values.
    {
        s32 savedPhases[GESTURE_COUNT];
        memcpy(savedPhases, sGesturePhase, sizeof(savedPhases));
        static const f32 kTiltRight = -0.5f;
        const f32 eps = 1e-5f;
        u8 pb[0x84];
        sTestPadOn = TRUE;
        // Right stick sideways: the remote twists (Z of the accelerometer, +0x14: -0.5 right, +0.5 left).
        SetTestPad(0, 0, 32767, 0, 0, 0);
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x14) - kTiltRight) > eps) fails++;
        SetTestPad(0, 0, -32768, 0, 0, 0);
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x14) + kTiltRight) > eps) fails++;
        // Held with A, the twist turns the horizon (+0x38 sin): right gives a negative roll.
        SetTestPad(XINPUT_GAMEPAD_A, 0, 32767, 0, 0, 0);
        if (KPADRead(0, pb, 1) != 1 || !(*(u32*)pb & W_A) || !(*(f32*)(pb + 0x38) < 0.0f)) fails++;
        // Y: RSHAKE, the remote's first sample of its shake (x 0, y -3.5).
        SetTestPad(XINPUT_GAMEPAD_Y, 0, 0, 0, 0, 0);
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x0C)) > eps || fabsf(*(f32*)(pb + 0x10) + 3.5f) > eps) fails++;
        // Left stick click: NSWING (the Nunchuk's shake, y -3.5 or 1.5) and the left stick itself on the Nunchuk (+0x60).
        SetTestPad(XINPUT_GAMEPAD_LEFT_THUMB, 32767, 0, 0, 0, 0);
        if (KPADRead(0, pb, 1) != 1 || *(f32*)(pb + 0x60) != 1.0f || fabsf(*(f32*)(pb + 0x68)) > eps ||
            !(fabsf(*(f32*)(pb + 0x6C) + 3.5f) < eps || fabsf(*(f32*)(pb + 0x6C) - 1.5f) < eps)) fails++;
        // Left trigger: NTHRUST, the Nunchuk's first sample of its thrust (x 0, y -3.5).
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        SetTestPad(0, 0, 0, 0, 255, 0);
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x68)) > eps || fabsf(*(f32*)(pb + 0x6C) + 3.5f) > eps) fails++;
        // Right trigger: RSTROKE, the remote's first sample of its stroke (x -2.5, y -1).
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        SetTestPad(0, 0, 0, 0, 0, 255);
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x0C) + 2.5f) > eps || fabsf(*(f32*)(pb + 0x10) + 1.0f) > eps) fails++;
        // X held and the right stick pushed left: the stick is the mouse, so the motion is a sideways stroke (RSTROKE)
        // and the pointer stays put.
        memset(sGesturePhase, 0, sizeof(sGesturePhase));
        SetTestPad(XINPUT_GAMEPAD_X, 0, -32768, 0, 0, 0);
        if (KPADRead(0, pb, 1) != 1 || fabsf(*(f32*)(pb + 0x0C) + 2.5f) > eps || fabsf(*(f32*)(pb + 0x10) + 1.0f) > eps) fails++;
        SetTestPad(0, 0, 0, 0, 0, 0);
        KPADRead(0, pb, 1);
        sTestPadOn = FALSE;
        memcpy(sGesturePhase, savedPhases, sizeof(savedPhases));
    }
    if (fails) PortLog("self-test FAILED: input (%d)", fails);
    return fails;
}

#endif
