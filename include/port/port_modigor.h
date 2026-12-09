// PC port: buttons and screens of mods in I.G.O.R., the handheld menu (port_modigor.cpp, docs/modding.md
// "Adding I.G.O.R. buttons and screens"). No original code.
//
// A mod lists its buttons in mods/<mod>/igor.json. Each is a widget of I.G.O.R.'s own kind (a copy of one of its tabs)
// on the left or right border of the device, beside its glass, top to bottom in the order of "order". A click opens
// the button's screen: a screen of I.G.O.R.'s own widgets (copies of its pages' banner, title, back arrow, panel, text
// and picture) that takes the page's place; its back arrow or B brings the page back, a tab goes to that tab as always.
// A screen has a kind: "text" and "image" come with the port and are filled in from the JSON alone; other kinds are
// registered by port code (PortIgorRegisterKind).
#ifndef PORT_MODIGOR_H
#define PORT_MODIGOR_H

#include <map>
#include <string>
#include <vector>

#include "types.h"

struct PortIgorButtonDef {
    std::string mod;                         // the mod's folder name
    std::string modDir;                      // <mods>\<mod>
    std::string id;                          // a-z, 0-9, _ (unique per mod)
    std::string label;                       // the text on the button
    std::string icon;                        // a PNG under the mod's folder (optional)
    std::string side = "left";               // "left" or "right": the column on that border of the device
    f32 order = 100;                         // lower first (top) in its column
    int slot = 0;                            // set by the reader: side * 5 + place in the column
    // The screen it opens.
    std::string kind;                        // "text", "image", or a registered kind
    std::string title;                       // the screen's title (default: label)
    std::vector<std::string> lines;          // "text": its lines (a line is wrapped to the width)
    std::string image;                       // "image": a PNG under the mod's folder
    std::map<std::string, std::string> opts; // any other key of "screen" with a string, number or true/false value
    std::string Opt(const char* key, const char* def = "") const {
        auto it = opts.find(key);
        return it == opts.end() ? def : it->second;
    }
};

// What a screen gets each frame. Pointer in UI pixels (640 x 480), in the screen's own place (16:9 taken off).
struct PortIgorInput {
    f32 x, y;
    BOOL pointer;          // the pointer is on the screen's body (PortIgorPageBody)
    u32 held, pressed;     // Wii Remote buttons (PORT_W_*), held now / pressed this frame
};
#define PORT_W_LEFT  0x0001u
#define PORT_W_RIGHT 0x0002u
#define PORT_W_DOWN  0x0004u
#define PORT_W_UP    0x0008u
#define PORT_W_PLUS  0x0010u
#define PORT_W_2     0x0100u
#define PORT_W_1     0x0200u
#define PORT_W_B     0x0400u
#define PORT_W_A     0x0800u
#define PORT_W_MINUS 0x1000u

// A kind of screen made by port code. All members but `name` may be NULL. `open` fills the screen in (PortIgorPage*);
// `update` runs each frame while it is open and returns the buttons it used, which the game then does not see
// (A and the pointer stay the game's: they press the screen's widgets; B always goes back to I.G.O.R.'s page).
struct PortIgorScreenKind {
    const char* name;
    void (*open)(const PortIgorButtonDef* b);
    void (*close)(const PortIgorButtonDef* b);
    u32 (*update)(const PortIgorButtonDef* b, const PortIgorInput* in);
};
void PortIgorRegisterKind(const PortIgorScreenKind* kind);
void PortIgorRegisterMapKind(void);       // the "map" kind (port_modigor_map.cpp): registered with the port's own kinds

// The open screen's widgets. The body is the panel under the banner.
void PortIgorPageText(const char* text);                         // the body's text (lines wrapped by the game; NULL hides it)
BOOL PortIgorPagePicture(const u32* rgba, u32 w, u32 h);         // a picture filling the body, aspect kept (RGBA bytes;
                                                                 // w, h up to 512 in steps of 4; NULL hides it). Again with the
                                                                 // same size: the pixels are written into the same texture.
void PortIgorPageBody(f32* x, f32* y, f32* w, f32* h);           // the body's box (UI pixels)

// Parses one igor.json (errors name line and column). Exposed for the self-test and the mod tool.
bool PortIgorParse(const char* text, const char* mod, std::vector<PortIgorButtonDef>* out, std::string* error);
// The buttons of all enabled mods, in order (read on first use; PortIgorReload reads them again).
const std::vector<PortIgorButtonDef>& PortIgorButtons(void);
void PortIgorReload(void);

extern "C" void PortModIgorAfterScreen(u8* set, s32 index, u8* screen);   // ScreenSet_Draw (ui.cpp), after each screen
extern "C" void PortModIgorPressed(u8* el);                                // UIScreen_StartTransition (ui_screen.cpp): A on a widget
// KPADRead (port_input.cpp), once a frame: the buttons a mod's open screen took this frame (the game does not see them).
u32  PortModIgorPad(u32 held, u32 pressed);
int  PortSelfTestModIgor(void);

#endif
