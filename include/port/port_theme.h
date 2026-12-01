// PC port: the one look of the port's own windows (docs/ui-style.md): the launcher, the first-run disc screen, the
// mod tool and the settings screen. Dark lab colours, chemical green for what to press, copper for warnings, a
// violet spark; Segoe UI, Consolas for bytes; every icon drawn with lines and shapes (no game art, no icon font).
#ifndef PORT_THEME_H
#define PORT_THEME_H

#include "imgui.h"
#include "types.h"

#define LCOL(r, g, b, a) ImVec4((r) / 255.0f, (g) / 255.0f, (b) / 255.0f, (a))
static const ImVec4 kBg      = LCOL(14, 18, 21, 1.0f);      // the window
static const ImVec4 kSide    = LCOL(10, 13, 15, 1.0f);      // side bar, top bar, status bar
static const ImVec4 kPanel   = LCOL(21, 27, 31, 1.0f);      // cards and panes
static const ImVec4 kPanel2  = LCOL(28, 36, 42, 1.0f);      // hovered, popups
static const ImVec4 kBorder  = LCOL(42, 53, 60, 1.0f);
static const ImVec4 kText    = LCOL(228, 236, 230, 1.0f);
static const ImVec4 kDim     = LCOL(138, 154, 147, 1.0f);
static const ImVec4 kGreen   = LCOL(142, 224, 74, 1.0f);    // the accent: what to press, what is on
static const ImVec4 kGreenD  = LCOL(95, 168, 46, 1.0f);
static const ImVec4 kCopper  = LCOL(224, 160, 69, 1.0f);    // warnings, changed values
static const ImVec4 kRed     = LCOL(232, 96, 74, 1.0f);     // errors
static const ImVec4 kViolet  = LCOL(160, 140, 255, 1.0f);   // the spark: hot reload, savestates
static const ImVec4 kBlue    = LCOL(110, 170, 250, 1.0f);   // levels, links

enum ThIconId {
    ICON_GAME, ICON_MODS, ICON_SETTINGS, ICON_TOOLS,
    ICON_PARTS, ICON_TEXTURES, ICON_LEVELS, ICON_GAMEPLAY, ICON_AUDIO, ICON_UI, ICON_TEXT, ICON_FIXES, ICON_TOOL, ICON_OTHER,
    ICON_CHECK, ICON_WARN, ICON_FOLDER, ICON_PLAY, ICON_GRIP, ICON_DISC, ICON_SAVE, ICON_CLOCK,
    ICON_HOME, ICON_FILE, ICON_TABLE, ICON_CUBE, ICON_BOLT, ICON_PLUS, ICON_BOX, ICON_HELP, ICON_LIGHT, ICON_PIN, ICON_SEARCH, ICON_UNDO,
};

ImU32   Col(const ImVec4& c, f32 a = 1.0f);
// Fonts: Segoe UI and its bold, Consolas for bytes (the built-in font when Windows has none). Call once per context.
void    ThFonts(f32 size);
ImFont* ThBold(void);
ImFont* ThRegular(void);
ImFont* ThMono(void);
// Colours and shapes. roomy: the launcher's big padding; else the mod tool's tighter one.
void    ThColours(void);
void    ThApply(bool roomy);
void    DrawIcon(ImDrawList* dl, int icon, ImVec2 centre, f32 size, ImU32 col);
// The title: the flask with its spark, MONSTER LAB and `sub` ("P C   P O R T") beside it.
void    DrawLogo(ImDrawList* dl, ImVec2 at, f32 time, const char* sub);
void    DrawFlask(ImDrawList* dl, ImVec2 centre, f32 s, f32 time);
// The backdrop of a page: squared lab paper fading out downwards.
void    ThBackdrop(ImDrawList* dl, ImVec2 lo, ImVec2 hi);
// A panel with an icon and a title line; ends with EndCard.
BOOL    BeginCard(const char* id, const char* title, int icon, ImU32 iconCol);
void    EndCard(void);
void    Wrapped(const ImVec4& col, const char* text);
// A button in the accent colour (dark letters on green).
BOOL    GreenButton(const char* label, ImVec2 size = ImVec2(0, 0));
// A button with an icon in front of its label; `tip` is its tooltip (may be NULL).
BOOL    IconButton(const char* id, int icon, const char* label, const char* tip = NULL, ImU32 iconCol = 0);
// A tooltip for the item before it, wrapped, after a short rest of the mouse; `keys` (may be NULL) is the shortcut shown under it.
void    Tip(const char* text, const char* keys = NULL);
// Help where a list or a view is still empty: a big dim icon, a title and a few lines, centred in what is left of the window.
void    EmptyState(int icon, const char* title, const char* text);
// A small rounded label; returns its width.
f32     Pill(ImDrawList* dl, ImVec2 p, const char* text, const ImVec4& c);
// A key cap ("Ctrl+S") in a line of text.
void    KeyCap(const char* keys);
// A section heading inside a pane: small capitals in the dim colour with a rule.
void    Heading(const char* text);

#endif
