// PC platform layer: the launcher, the window that opens before the game when monsterlab.exe is started
// without options. The player checks the game disc, picks mods and settings, and presses Play; the choices go
// into monsterlab.ini and the game boots in the same process. [launcher] skip = 1 in monsterlab.ini (or
// --no-launcher) starts the game at once; --launcher shows it even then. Runs with options (the tests:
// --frames, --load-state, headless runs...) never show it. Drawn with Dear ImGui in a window of its own
// (PortGuiWindowRun, port_picker.cpp); the title and every icon are drawn here, no game art is used.
// --launcher-shot FILE [--launcher-tab game|mods|settings|tools|all] draws it headless into a PNG.
#ifdef _WIN32
#include <windows.h>
#include <d3d11.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "imgui_internal.h"
#include "port/port.h"
#include "port/port_stateslots.h"

const char* PortNandRoot(BOOL* isTestFolder);   // port_nand.cpp: the save folder

// ------------------------------------------------------------------ look
// Dark lab colours: near-black blue-green panels, chemical green for what to press, copper for warnings,
// a violet spark for the lightning in the title.
#define LCOL(r, g, b, a) ImVec4((r) / 255.0f, (g) / 255.0f, (b) / 255.0f, (a))
static const ImVec4 kBg      = LCOL(14, 18, 21, 1.0f);
static const ImVec4 kSide    = LCOL(10, 13, 15, 1.0f);
static const ImVec4 kPanel   = LCOL(21, 27, 31, 1.0f);
static const ImVec4 kPanel2  = LCOL(28, 36, 42, 1.0f);
static const ImVec4 kBorder  = LCOL(42, 53, 60, 1.0f);
static const ImVec4 kText    = LCOL(228, 236, 230, 1.0f);
static const ImVec4 kDim     = LCOL(138, 154, 147, 1.0f);
static const ImVec4 kGreen   = LCOL(142, 224, 74, 1.0f);
static const ImVec4 kGreenD  = LCOL(95, 168, 46, 1.0f);
static const ImVec4 kCopper  = LCOL(224, 160, 69, 1.0f);
static const ImVec4 kRed     = LCOL(232, 96, 74, 1.0f);
static const ImVec4 kViolet  = LCOL(160, 140, 255, 1.0f);

static ImU32 Col(const ImVec4& c, f32 a = 1.0f) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w * a)); }

static ImFont* sBold;
static ImFont* sRegular;

static void LauncherStyle(void) {
    ImGuiStyle& s = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    s.WindowPadding = ImVec2(0, 0);
    s.FramePadding = ImVec2(12, 7);
    s.ItemSpacing = ImVec2(10, 9);
    s.ItemInnerSpacing = ImVec2(8, 6);
    s.ScrollbarSize = 12;
    s.WindowRounding = 0; s.ChildRounding = 8; s.FrameRounding = 6; s.PopupRounding = 6; s.GrabRounding = 6;
    s.ScrollbarRounding = 6; s.TabRounding = 6;
    s.WindowBorderSize = 0; s.ChildBorderSize = 1; s.FrameBorderSize = 0; s.PopupBorderSize = 1;
    ImVec4* c = s.Colors;
    c[ImGuiCol_Text] = kText;
    c[ImGuiCol_TextDisabled] = kDim;
    c[ImGuiCol_WindowBg] = kBg;
    c[ImGuiCol_ChildBg] = kPanel;
    c[ImGuiCol_PopupBg] = kPanel2;
    c[ImGuiCol_Border] = kBorder;
    c[ImGuiCol_FrameBg] = LCOL(34, 44, 51, 1.0f);
    c[ImGuiCol_FrameBgHovered] = LCOL(44, 57, 66, 1.0f);
    c[ImGuiCol_FrameBgActive] = LCOL(52, 68, 78, 1.0f);
    c[ImGuiCol_Button] = LCOL(38, 49, 57, 1.0f);
    c[ImGuiCol_ButtonHovered] = LCOL(52, 68, 78, 1.0f);
    c[ImGuiCol_ButtonActive] = LCOL(64, 84, 96, 1.0f);
    c[ImGuiCol_Header] = LCOL(44, 62, 46, 1.0f);
    c[ImGuiCol_HeaderHovered] = LCOL(54, 78, 56, 1.0f);
    c[ImGuiCol_HeaderActive] = LCOL(64, 94, 62, 1.0f);
    c[ImGuiCol_CheckMark] = kGreen;
    c[ImGuiCol_SliderGrab] = kGreenD;
    c[ImGuiCol_SliderGrabActive] = kGreen;
    c[ImGuiCol_Separator] = kBorder;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = LCOL(48, 60, 68, 1.0f);
    c[ImGuiCol_ScrollbarGrabHovered] = LCOL(62, 78, 88, 1.0f);
    c[ImGuiCol_ScrollbarGrabActive] = kGreenD;
    c[ImGuiCol_Tab] = LCOL(28, 36, 42, 1.0f);
    c[ImGuiCol_TabHovered] = LCOL(54, 78, 56, 1.0f);
    c[ImGuiCol_TabSelected] = LCOL(44, 62, 46, 1.0f);
    c[ImGuiCol_TableHeaderBg] = LCOL(28, 36, 42, 1.0f);
    c[ImGuiCol_TableBorderLight] = kBorder;
    c[ImGuiCol_TableRowBgAlt] = LCOL(255, 255, 255, 0.02f);
    c[ImGuiCol_DragDropTarget] = kGreen;
    c[ImGuiCol_NavCursor] = kGreen;
}

// ------------------------------------------------------------------ icons, drawn with lines and shapes
enum Icon {
    ICON_GAME, ICON_MODS, ICON_SETTINGS, ICON_TOOLS,
    ICON_PARTS, ICON_TEXTURES, ICON_LEVELS, ICON_GAMEPLAY, ICON_AUDIO, ICON_UI, ICON_TEXT, ICON_FIXES, ICON_TOOL, ICON_OTHER,
    ICON_CHECK, ICON_WARN, ICON_FOLDER, ICON_PLAY, ICON_GRIP, ICON_DISC, ICON_SAVE, ICON_CLOCK,
};

static ImVec2 V(ImVec2 c, f32 s, f32 x, f32 y) { return ImVec2(c.x + x * s, c.y + y * s); }   // x, y in -1..1

static void Cog(ImDrawList* dl, ImVec2 c, f32 s, ImU32 col, f32 t) {
    for (int k = 0; k < 8; k++) {
        f32 a = k * 3.14159265f / 4;
        dl->AddLine(V(c, s, cosf(a) * 0.55f, sinf(a) * 0.55f), V(c, s, cosf(a) * 0.95f, sinf(a) * 0.95f), col, t * 1.8f);
    }
    dl->AddCircle(c, s * 0.62f, col, 20, t);
    dl->AddCircle(c, s * 0.24f, col, 12, t);
}

static void DrawIcon(ImDrawList* dl, int icon, ImVec2 c, f32 size, ImU32 col) {
    f32 s = size * 0.5f, t = size >= 20 ? 2.0f : 1.6f;
    switch (icon) {
    case ICON_GAME:        // a gamepad
        dl->AddRect(V(c, s, -0.95f, -0.5f), V(c, s, 0.95f, 0.55f), col, s * 0.45f, 0, t);
        dl->AddLine(V(c, s, -0.62f, 0.02f), V(c, s, -0.22f, 0.02f), col, t);
        dl->AddLine(V(c, s, -0.42f, -0.18f), V(c, s, -0.42f, 0.22f), col, t);
        dl->AddCircleFilled(V(c, s, 0.35f, -0.08f), s * 0.11f, col);
        dl->AddCircleFilled(V(c, s, 0.6f, 0.14f), s * 0.11f, col);
        break;
    case ICON_MODS: {      // a flask
        ImVec2 p[6] = {V(c, s, -0.25f, -0.9f), V(c, s, -0.25f, -0.25f), V(c, s, -0.8f, 0.85f), V(c, s, 0.8f, 0.85f), V(c, s, 0.25f, -0.25f), V(c, s, 0.25f, -0.9f)};
        dl->AddPolyline(p, 6, col, ImDrawFlags_None, t);
        dl->AddLine(V(c, s, -0.4f, -0.9f), V(c, s, 0.4f, -0.9f), col, t);
        ImVec2 l[4] = {V(c, s, -0.52f, 0.3f), V(c, s, -0.75f, 0.78f), V(c, s, 0.75f, 0.78f), V(c, s, 0.52f, 0.3f)};
        dl->AddConvexPolyFilled(l, 4, col);
        break;
    }
    case ICON_SETTINGS: Cog(dl, c, s, col, t); break;
    case ICON_TOOLS:       // a hammer
    case ICON_TOOL:
        dl->AddLine(V(c, s, -0.7f, 0.8f), V(c, s, 0.25f, -0.15f), col, t * 1.6f);
        { ImVec2 h[4] = {V(c, s, -0.1f, -0.55f), V(c, s, 0.35f, -1.0f), V(c, s, 0.95f, -0.4f), V(c, s, 0.5f, 0.05f)}; dl->AddConvexPolyFilled(h, 4, col); }
        break;
    case ICON_PARTS:       // a bolt head with a cog: monster parts
        Cog(dl, c, s, col, t);
        break;
    case ICON_TEXTURES:    // a picture: frame, hill, sun
        dl->AddRect(V(c, s, -0.9f, -0.75f), V(c, s, 0.9f, 0.75f), col, 2.0f, 0, t);
        { ImVec2 m[3] = {V(c, s, -0.7f, 0.6f), V(c, s, -0.15f, -0.15f), V(c, s, 0.35f, 0.6f)}; dl->AddTriangleFilled(m[0], m[1], m[2], col); }
        dl->AddCircleFilled(V(c, s, 0.45f, -0.3f), s * 0.18f, col);
        break;
    case ICON_LEVELS:      // a flag on a pole
        dl->AddLine(V(c, s, -0.6f, -0.9f), V(c, s, -0.6f, 0.9f), col, t);
        { ImVec2 f[3] = {V(c, s, -0.6f, -0.85f), V(c, s, 0.8f, -0.45f), V(c, s, -0.6f, -0.05f)}; dl->AddTriangleFilled(f[0], f[1], f[2], col); }
        dl->AddLine(V(c, s, -0.95f, 0.9f), V(c, s, 0.6f, 0.9f), col, t);
        break;
    case ICON_GAMEPLAY:    // a pair of scales
        dl->AddLine(V(c, s, 0, -0.9f), V(c, s, 0, 0.75f), col, t);
        dl->AddLine(V(c, s, -0.85f, -0.55f), V(c, s, 0.85f, -0.55f), col, t);
        dl->AddLine(V(c, s, -0.45f, 0.85f), V(c, s, 0.45f, 0.85f), col, t);
        dl->AddTriangle(V(c, s, -0.85f, -0.5f), V(c, s, -1.0f, 0.1f), V(c, s, -0.7f, 0.1f), col, t * 0.8f);
        dl->AddTriangle(V(c, s, 0.85f, -0.5f), V(c, s, 0.7f, 0.1f), V(c, s, 1.0f, 0.1f), col, t * 0.8f);
        break;
    case ICON_AUDIO:       // a note
        dl->AddCircleFilled(V(c, s, -0.35f, 0.55f), s * 0.3f, col);
        dl->AddLine(V(c, s, -0.07f, 0.55f), V(c, s, -0.07f, -0.85f), col, t);
        dl->AddLine(V(c, s, -0.07f, -0.85f), V(c, s, 0.6f, -0.5f), col, t * 1.4f);
        break;
    case ICON_UI:          // a window
        dl->AddRect(V(c, s, -0.9f, -0.75f), V(c, s, 0.9f, 0.75f), col, 2.0f, 0, t);
        dl->AddRectFilled(V(c, s, -0.9f, -0.75f), V(c, s, 0.9f, -0.35f), col, 2.0f);
        dl->AddRectFilled(V(c, s, -0.6f, -0.05f), V(c, s, 0.1f, 0.45f), col);
        break;
    case ICON_TEXT:        // lines of writing with a big T
        dl->AddLine(V(c, s, -0.9f, -0.8f), V(c, s, 0.1f, -0.8f), col, t * 1.3f);
        dl->AddLine(V(c, s, -0.4f, -0.8f), V(c, s, -0.4f, 0.4f), col, t * 1.3f);
        dl->AddLine(V(c, s, 0.3f, -0.2f), V(c, s, 0.95f, -0.2f), col, t);
        dl->AddLine(V(c, s, 0.3f, 0.2f), V(c, s, 0.95f, 0.2f), col, t);
        dl->AddLine(V(c, s, -0.9f, 0.8f), V(c, s, 0.95f, 0.8f), col, t);
        break;
    case ICON_FIXES:       // a plaster
        { ImVec2 q[4] = {V(c, s, -0.95f, 0.35f), V(c, s, 0.35f, -0.95f), V(c, s, 0.95f, -0.35f), V(c, s, -0.35f, 0.95f)}; dl->AddPolyline(q, 4, col, ImDrawFlags_Closed, t); }
        dl->AddLine(V(c, s, -0.22f, 0.22f), V(c, s, 0.22f, -0.22f), col, t * 1.6f);
        dl->AddLine(V(c, s, -0.22f, -0.22f), V(c, s, 0.22f, 0.22f), col, t * 1.6f);
        break;
    case ICON_OTHER:
        for (int k = -1; k <= 1; k++) dl->AddCircleFilled(V(c, s, k * 0.6f, 0), s * 0.17f, col);
        break;
    case ICON_CHECK:
        dl->AddCircleFilled(c, s, col);
        { ImVec2 k[3] = {V(c, s, -0.45f, 0.0f), V(c, s, -0.1f, 0.38f), V(c, s, 0.5f, -0.35f)}; dl->AddPolyline(k, 3, Col(kBg), ImDrawFlags_None, t * 1.2f); }
        break;
    case ICON_WARN:
        dl->AddTriangleFilled(V(c, s, 0, -0.95f), V(c, s, 1.0f, 0.85f), V(c, s, -1.0f, 0.85f), col);
        dl->AddLine(V(c, s, 0, -0.4f), V(c, s, 0, 0.3f), Col(kBg), t * 1.2f);
        dl->AddCircleFilled(V(c, s, 0, 0.58f), s * 0.1f, Col(kBg));
        break;
    case ICON_FOLDER:
        { ImVec2 f[6] = {V(c, s, -0.95f, -0.7f), V(c, s, -0.3f, -0.7f), V(c, s, -0.1f, -0.45f), V(c, s, 0.95f, -0.45f), V(c, s, 0.95f, 0.75f), V(c, s, -0.95f, 0.75f)}; dl->AddPolyline(f, 6, col, ImDrawFlags_Closed, t); }
        break;
    case ICON_PLAY:
        dl->AddTriangleFilled(V(c, s, -0.6f, -0.85f), V(c, s, 0.85f, 0), V(c, s, -0.6f, 0.85f), col);
        break;
    case ICON_GRIP:
        for (int y = -1; y <= 1; y++) for (int x = 0; x < 2; x++) dl->AddCircleFilled(V(c, s, x ? 0.3f : -0.3f, y * 0.55f), s * 0.13f, col);
        break;
    case ICON_DISC:
        dl->AddCircle(c, s * 0.95f, col, 24, t);
        dl->AddCircle(c, s * 0.28f, col, 12, t);
        dl->PathArcTo(c, s * 0.62f, -2.4f, -1.4f, 8); dl->PathStroke(col, ImDrawFlags_None, t * 0.8f);
        break;
    case ICON_SAVE:        // a memory card
        { ImVec2 m[5] = {V(c, s, -0.7f, -0.9f), V(c, s, 0.4f, -0.9f), V(c, s, 0.75f, -0.55f), V(c, s, 0.75f, 0.9f), V(c, s, -0.7f, 0.9f)}; dl->AddPolyline(m, 5, col, ImDrawFlags_Closed, t); }
        for (int k = 0; k < 3; k++) dl->AddLine(V(c, s, -0.4f + k * 0.3f, -0.6f), V(c, s, -0.4f + k * 0.3f, -0.25f), col, t);
        break;
    case ICON_CLOCK:
        dl->AddCircle(c, s * 0.9f, col, 24, t);
        dl->AddLine(c, V(c, s, 0, -0.6f), col, t);
        dl->AddLine(c, V(c, s, 0.45f, 0.2f), col, t);
        break;
    }
}

// The title: a flask with a spark over it, the name in heavy letters with a faint glow, "PC PORT" under it.
static void DrawLogo(ImDrawList* dl, ImVec2 at, f32 w, f32 time) {
    ImVec2 c(at.x + 34, at.y + 40);
    f32 s = 26;
    // glow behind the flask
    for (int k = 4; k >= 1; k--) dl->AddCircleFilled(V(c, s, 0, 0.35f), s * (0.6f + k * 0.22f), Col(kGreen, 0.035f));
    ImVec2 body[6] = {V(c, s, -0.28f, -0.95f), V(c, s, -0.28f, -0.25f), V(c, s, -0.95f, 0.95f), V(c, s, 0.95f, 0.95f), V(c, s, 0.28f, -0.25f), V(c, s, 0.28f, -0.95f)};
    f32 slosh = sinf(time * 2.2f) * 0.06f;
    ImVec2 liquid[4] = {V(c, s, -0.6f, 0.3f + slosh), V(c, s, -0.88f, 0.88f), V(c, s, 0.88f, 0.88f), V(c, s, 0.6f, 0.3f - slosh)};
    dl->AddConvexPolyFilled(liquid, 4, Col(kGreen, 0.9f));
    for (int k = 0; k < 3; k++) {                          // bubbles rising
        f32 ph = fmodf(time * 0.6f + k * 0.33f, 1.0f);
        dl->AddCircle(V(c, s, -0.2f + k * 0.2f, 0.7f - ph * 1.4f), s * (0.07f + 0.04f * k), Col(kGreen, 1.0f - ph), 10, 1.5f);
    }
    dl->AddPolyline(body, 6, Col(kText), ImDrawFlags_None, 2.5f);
    dl->AddLine(V(c, s, -0.45f, -0.95f), V(c, s, 0.45f, -0.95f), Col(kText), 2.5f);
    // the spark
    ImVec2 bolt[6] = {V(c, s, 0.75f, -1.55f), V(c, s, 0.35f, -0.95f), V(c, s, 0.75f, -0.95f), V(c, s, 0.3f, -0.3f), V(c, s, 1.05f, -1.1f), V(c, s, 0.65f, -1.1f)};
    f32 flicker = 0.75f + 0.25f * sinf(time * 13.0f) * sinf(time * 5.3f);
    dl->AddPolyline(bolt, 6, Col(kViolet, 0.25f * flicker), ImDrawFlags_Closed, 7.0f);
    dl->AddConvexPolyFilled(bolt, 3, Col(kViolet, flicker));
    dl->AddConvexPolyFilled(bolt + 2, 3, Col(kViolet, flicker));
    dl->AddTriangleFilled(bolt[0], bolt[2], bolt[5], Col(kViolet, flicker));
    dl->AddTriangleFilled(bolt[2], bolt[4], bolt[5], Col(kViolet, flicker));
    // the name
    ImVec2 t(at.x + 76, at.y + 8);
    for (int k = 0; k < 8; k++) {
        f32 a = k * 3.14159265f / 4;
        dl->AddText(sBold, 30, ImVec2(t.x + cosf(a) * 2.0f, t.y + sinf(a) * 2.0f), Col(kGreen, 0.10f), "MONSTER");
    }
    dl->AddText(sBold, 30, t, Col(kText), "MONSTER");
    dl->AddText(sBold, 30, ImVec2(t.x, t.y + 28), Col(kGreen), "LAB");
    f32 lab = sBold->CalcTextSizeA(30, FLT_MAX, 0, "LAB").x;
    dl->AddText(sRegular, 13, ImVec2(t.x + lab + 10, t.y + 42), Col(kDim), "P C   P O R T");
    (void)w;
}

// ------------------------------------------------------------------ the launcher's state
enum { TAB_GAME, TAB_MODS, TAB_SETTINGS, TAB_TOOLS, TAB_COUNT };
static const char* const kTabNames[TAB_COUNT] = {"game", "mods", "settings", "tools"};
static const char* const kTabTitles[TAB_COUNT] = {"Play", "Mods", "Settings", "Tools"};
static const int kTabIcons[TAB_COUNT] = {ICON_GAME, ICON_MODS, ICON_SETTINGS, ICON_TOOLS};

struct Slot {
    BOOL there;
    PortStateSlotFile file;
    ID3D11ShaderResourceView* thumb;
};

struct Launcher {
    int  tab;
    BOOL play, quit;
    char path[MAX_PATH];
    char why[320];
    int  verdict;                // PORT_DISC_*, -1: nothing chosen
    int  slot;                   // savestate to start from, 0: none
    Slot slots[PORT_STATE_SLOTS];
    BOOL slotsRead;
    char saveWhen[64];           // newest file in the save folder, "" when there is none
    char saveDir[MAX_PATH];
    f32  time;
    BOOL headless;
};

static void CheckDisc(Launcher* L) {
    if (!L->path[0]) { L->verdict = -1; L->why[0] = 0; return; }
    L->verdict = PortGameCheck(L->path, L->why, sizeof(L->why));
}

static void Choose(Launcher* L, BOOL folder) {
    char path[MAX_PATH];
    HWND wnd = PortGuiWindowHandle();
    if (!(folder ? PortPickFolder(wnd, path, sizeof(path)) : PortPickFile(wnd, path, sizeof(path)))) return;
    snprintf(L->path, sizeof(L->path), "%s", path);
    CheckDisc(L);
}

// The newest file under the save folder (the game's own save and its banner): when the player last saved.
static void NewestFile(const char* dir, FILETIME* best, int depth) {
    char pattern[MAX_PATH + 8];
    if ((u32)snprintf(pattern, sizeof(pattern), "%s\\*", dir) >= sizeof(pattern)) return;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (depth < 3 && _stricmp(fd.cFileName, "tmp")) {
                char sub[MAX_PATH];
                if ((u32)snprintf(sub, sizeof(sub), "%s\\%s", dir, fd.cFileName) < sizeof(sub)) NewestFile(sub, best, depth + 1);
            }
            continue;
        }
        if (!_stricmp(fd.cFileName, "save.modparts")) continue;
        if (CompareFileTime(&fd.ftLastWriteTime, best) > 0) *best = fd.ftLastWriteTime;
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

static void ReadSave(Launcher* L) {
    BOOL test;
    snprintf(L->saveDir, sizeof(L->saveDir), "%s", PortNandRoot(&test));
    FILETIME best = {};
    NewestFile(L->saveDir, &best, 0);
    L->saveWhen[0] = 0;
    if (!best.dwLowDateTime && !best.dwHighDateTime) return;
    FILETIME local;
    SYSTEMTIME st;
    FileTimeToLocalFileTime(&best, &local);
    FileTimeToSystemTime(&local, &st);
    static const char* const kMonths[12] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    snprintf(L->saveWhen, sizeof(L->saveWhen), "%d %s %d, %02d:%02d", st.wDay, kMonths[(st.wMonth + 11) % 12], st.wYear, st.wHour, st.wMinute);
}

static void ReadSlots(Launcher* L) {
    ID3D11Device* dev = PortGuiWindowDevice();
    static u8 rgba[PORT_THUMB_W * PORT_THUMB_H * 4];
    for (int i = 0; i < PORT_STATE_SLOTS; i++) {
        Slot* s = &L->slots[i];
        if (s->thumb) { s->thumb->Release(); s->thumb = NULL; }
        s->there = PortStateSlotInfo(i + 1, &s->file);
        if (!s->there || !dev || !PortStateSlotThumb(i + 1, rgba)) continue;
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = PORT_THUMB_W; td.Height = PORT_THUMB_H; td.MipLevels = 1; td.ArraySize = 1;
        td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; td.SampleDesc.Count = 1; td.BindFlags = D3D11_BIND_SHADER_RESOURCE; td.Usage = D3D11_USAGE_IMMUTABLE;
        D3D11_SUBRESOURCE_DATA init = {rgba, PORT_THUMB_W * 4, 0};
        ID3D11Texture2D* tex = NULL;
        if (SUCCEEDED(dev->CreateTexture2D(&td, &init, &tex))) { dev->CreateShaderResourceView(tex, NULL, &s->thumb); tex->Release(); }
    }
    if (L->slot && (!L->slots[L->slot - 1].there || L->slots[L->slot - 1].file.problem)) L->slot = 0;
    L->slotsRead = TRUE;
}

// ------------------------------------------------------------------ building blocks
// A panel with a title line and an icon; ends with EndCard.
static BOOL BeginCard(const char* id, const char* title, int icon, ImU32 iconCol) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18, 14));
    BOOL open = ImGui::BeginChild(id, ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    if (title) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();
        DrawIcon(dl, icon, ImVec2(p.x + 10, p.y + 11), 18, iconCol);
        ImGui::SetCursorScreenPos(ImVec2(p.x + 30, p.y));
        ImGui::PushFont(sBold, 17);
        ImGui::TextUnformatted(title);
        ImGui::PopFont();
        ImGui::Spacing();
    }
    return open;
}
static void EndCard(void) { ImGui::EndChild(); ImGui::Spacing(); ImGui::Spacing(); }

static void Wrapped(const ImVec4& col, const char* text) {
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

// A button in the accent colour (dark letters on green).
static BOOL GreenButton(const char* label, ImVec2 size = ImVec2(0, 0)) {
    ImGui::PushStyleColor(ImGuiCol_Button, kGreenD);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kGreen);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, LCOL(178, 240, 120, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, kBg);
    BOOL r = ImGui::Button(label, size);
    ImGui::PopStyleColor(4);
    return r;
}

// ------------------------------------------------------------------ Play tab
static void TabGame(Launcher* L) {
    ImDrawList* dl;
    if (BeginCard("disc", "Game disc", ICON_DISC, Col(kGreen))) {
        dl = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();
        BOOL ok = L->verdict == PORT_DISC_OK;
        if (L->verdict >= 0) {
            DrawIcon(dl, ok ? ICON_CHECK : ICON_WARN, ImVec2(p.x + 11, p.y + 11), 20, Col(ok ? kGreen : kCopper));
            ImGui::SetCursorScreenPos(ImVec2(p.x + 32, p.y));
            ImGui::BeginGroup();
            ImGui::TextColored(ok ? kText : kCopper, "%s", ok ? L->why : "This disc cannot be used");
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("%s", L->path);
            if (!ok) ImGui::TextColored(kCopper, "%s", L->why);
            ImGui::PopTextWrapPos();
            ImGui::EndGroup();
        } else {
            Wrapped(kText, "To play, this port needs your own copy of Monster Lab for Wii (the European release, RM7P4F). "
                           "Choose your disc image (.iso, .wbfs or .rvz), or the folder of a disc you extracted. Nothing is copied or changed.");
        }
        ImGui::Spacing();
        if (ImGui::Button(L->verdict >= 0 ? "Change disc image..." : "Choose disc image...")) Choose(L, FALSE);
        ImGui::SameLine();
        if (ImGui::Button("Use an extracted folder...")) Choose(L, TRUE);
        if (L->verdict >= 0) { ImGui::SameLine(); if (ImGui::Button("Check again")) CheckDisc(L); }
    }
    EndCard();

    if (BeginCard("save", "Your save", ICON_SAVE, Col(kGreen))) {
        if (L->saveWhen[0]) {
            ImGui::Text("Last saved %s.", L->saveWhen);
            Wrapped(kDim, "Choose Continue in the game's own menu to carry on with it.");
        } else {
            Wrapped(kDim, "No save yet: the game starts a new adventure. It saves to the save folder next to the game.");
        }
        ImGui::PushTextWrapPos(0.0f);
        ImGui::TextDisabled("%s", L->saveDir);
        ImGui::PopTextWrapPos();
    }
    EndCard();

    if (BeginCard("states", "Start from a savestate", ICON_CLOCK, Col(kViolet))) {
        if (!L->slotsRead) ReadSlots(L);
        int filled = 0;
        for (int i = 0; i < PORT_STATE_SLOTS; i++) filled += L->slots[i].there;
        if (!filled) {
            Wrapped(kDim, "No savestates yet. In the game, F5 saves the current slot and F8 loads it (F6 / F7 pick the slot).");
        } else {
            Wrapped(kDim, "Pick a slot to start right where it was saved, or a normal start. A state only loads into the build that saved it.");
            ImGui::Spacing();
            const f32 tw = 160, th = 90, pad = 8;
            f32 avail = ImGui::GetContentRegionAvail().x;
            int perRow = (int)((avail + pad) / (tw + pad + 4));
            if (perRow < 1) perRow = 1;
            int col = 0;
            auto Tile = [&](int slot) {
                if (col) ImGui::SameLine(0, pad);
                ImGui::PushID(slot);
                ImVec2 p = ImGui::GetCursorScreenPos();
                BOOL sel = L->slot == slot;
                const Slot* s = slot ? &L->slots[slot - 1] : NULL;
                BOOL bad = s && s->file.problem;
                ImGui::BeginDisabled(bad);
                if (ImGui::InvisibleButton("tile", ImVec2(tw + 4, th + 30))) L->slot = slot;
                ImGui::EndDisabled();
                if (bad && ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) ImGui::SetTooltip("%s", s->file.problem);
                BOOL hov = ImGui::IsItemHovered();
                dl = ImGui::GetWindowDrawList();
                dl->AddRectFilled(p, ImVec2(p.x + tw + 4, p.y + th + 30), Col(sel ? LCOL(44, 62, 46, 1) : hov ? kPanel2 : LCOL(18, 23, 27, 1)), 6);
                dl->AddRect(p, ImVec2(p.x + tw + 4, p.y + th + 30), Col(sel ? kGreen : kBorder), 6, 0, sel ? 2.0f : 1.0f);
                ImVec2 ip(p.x + 2, p.y + 2);
                if (s && s->thumb) dl->AddImageRounded((ImTextureID)(intptr_t)s->thumb, ip, ImVec2(ip.x + tw, ip.y + th), ImVec2(0, 0), ImVec2(1, 1), Col(kText, bad ? 0.35f : 1.0f), 5, ImDrawFlags_RoundCornersTop);
                else {
                    dl->AddRectFilled(ip, ImVec2(ip.x + tw, ip.y + th), Col(LCOL(12, 16, 18, 1)), 5, ImDrawFlags_RoundCornersTop);
                    DrawIcon(dl, slot ? ICON_CLOCK : ICON_PLAY, ImVec2(ip.x + tw / 2, ip.y + th / 2), 28, Col(slot ? kDim : kGreen));
                }
                char label[48];
                if (slot) snprintf(label, sizeof(label), "Slot %d  %s", slot, s->file.when);
                else snprintf(label, sizeof(label), "Normal start");
                dl->PushClipRect(p, ImVec2(p.x + tw + 2, p.y + th + 30), true);
                dl->AddText(ImVec2(p.x + 8, p.y + th + 6), Col(bad ? kDim : sel ? kGreen : kText), label);
                dl->PopClipRect();
                ImGui::PopID();
                col = (col + 1) % perRow;
            };
            Tile(0);
            for (int i = 0; i < PORT_STATE_SLOTS; i++) if (L->slots[i].there) Tile(i + 1);
        }
        if (ImGui::SmallButton("Look again")) ReadSlots(L);
    }
    EndCard();

    if (BeginCard("startup", "Starting the game", ICON_PLAY, Col(kDim))) {
        bool skip = gPortSettings.skipLauncher != 0;
        if (ImGui::Checkbox("Skip this launcher next time", &skip)) gPortSettings.skipLauncher = skip;
        Wrapped(kDim, "The game then starts at once. To see the launcher again, start monsterlab.exe --launcher, or set skip = 0 under [launcher] in monsterlab.ini. "
                      "In the game, F1 opens the settings.");
    }
    EndCard();
}

// ------------------------------------------------------------------ the frame
static void TabBody(Launcher* L, int tab) {
    switch (tab) {
    case TAB_GAME: TabGame(L); break;
    default: break;
    }
}

static BOOL LauncherFrame(void* ctx, f32 w, f32 h) {
    Launcher* L = (Launcher*)ctx;
    L->time += ImGui::GetIO().DeltaTime;
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(w, h));
    ImGui::Begin("launcher", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                                   ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoScrollbar);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const f32 side = 264;
    // The content's backdrop: a faint grid, like squared lab paper, fading out to the bottom.
    dl->AddRectFilledMultiColor(ImVec2(side, 0), ImVec2(w, h), Col(LCOL(17, 23, 26, 1)), Col(LCOL(17, 23, 26, 1)), Col(kBg), Col(kBg));
    for (f32 x = side + 32; x < w; x += 32) dl->AddLine(ImVec2(x, 0), ImVec2(x, h * 0.55f), Col(kText, 0.018f));
    for (f32 y = 32; y < h * 0.55f; y += 32) dl->AddLine(ImVec2(side, y), ImVec2(w, y), Col(kText, 0.018f * (1.0f - y / (h * 0.55f))));

    // ---- the side bar: title, the pages, Play
    dl->AddRectFilled(ImVec2(0, 0), ImVec2(side, h), Col(kSide));
    dl->AddLine(ImVec2(side - 1, 0), ImVec2(side - 1, h), Col(kBorder));
    DrawLogo(dl, ImVec2(22, 26), side - 44, L->time);
    f32 y = 128;
    for (int t = 0; t < TAB_COUNT; t++) {
        ImGui::SetCursorScreenPos(ImVec2(12, y));
        ImGui::PushID(t);
        if (ImGui::InvisibleButton("tab", ImVec2(side - 24, 44))) L->tab = t;
        BOOL hov = ImGui::IsItemHovered(), sel = L->tab == t;
        ImGui::PopID();
        if (sel || hov) dl->AddRectFilled(ImVec2(12, y), ImVec2(side - 12, y + 44), Col(sel ? LCOL(30, 42, 34, 1) : kPanel), 8);
        if (sel) dl->AddRectFilled(ImVec2(12, y + 10), ImVec2(16, y + 34), Col(kGreen), 2);
        DrawIcon(dl, kTabIcons[t], ImVec2(42, y + 22), 20, Col(sel ? kGreen : kDim));
        dl->AddText(sBold, 17, ImVec2(64, y + 12), Col(sel ? kText : kDim), kTabTitles[t]);
        y += 50;
    }
    // Play: big, green, always there.
    BOOL ready = L->verdict == PORT_DISC_OK;
    f32 by = h - 132;
    ImGui::SetCursorScreenPos(ImVec2(20, by));
    ImGui::BeginDisabled(!ready);
    ImGui::PushFont(sBold, 22);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10);
    if (GreenButton("##play", ImVec2(side - 40, 58))) L->play = TRUE;
    BOOL playHov = ImGui::IsItemHovered();
    ImGui::PopStyleVar();
    ImGui::PopFont();
    ImGui::EndDisabled();
    {
        f32 glow = ready ? (playHov ? 0.30f : 0.12f + 0.06f * sinf(L->time * 2.0f)) : 0.0f;
        for (int k = 1; k <= 3; k++) dl->AddRect(ImVec2(20 - k * 2, by - k * 2), ImVec2(side - 20 + k * 2, by + 58 + k * 2), Col(kGreen, glow / k), 12 + k * 2, 0, 2.0f);
        const char* label = L->slot ? "PLAY FROM STATE" : "PLAY";
        f32 lw = sBold->CalcTextSizeA(22, FLT_MAX, 0, label).x;
        f32 cx = 20 + (side - 40) * 0.5f, total = lw + 30;
        ImU32 fg = ready ? Col(kBg) : Col(kDim);
        DrawIcon(dl, ICON_PLAY, ImVec2(cx - total * 0.5f + 9, by + 29), 18, fg);
        dl->AddText(sBold, 22, ImVec2(cx - total * 0.5f + 30, by + 16), fg, label);
    }
    ImGui::SetCursorScreenPos(ImVec2(20, by + 70));
    ImGui::PushTextWrapPos(side - 20);
    if (!ready) ImGui::TextColored(kCopper, "Choose your game disc first.");
    else if (L->slot) ImGui::TextDisabled("Starts from savestate slot %d.", L->slot);
    else ImGui::TextDisabled("Choices are saved when you play.");
    ImGui::PopTextWrapPos();
    ImGui::SetCursorScreenPos(ImVec2(20, h - 38));
    if (ImGui::SmallButton("Quit")) L->quit = TRUE;
    ImGui::SameLine();
    ImGui::TextDisabled("  F1 in the game: settings");

    // ---- the page
    const f32 pad = 36;
    ImGui::SetCursorScreenPos(ImVec2(side + pad, 26));
    ImGui::PushFont(sBold, 28);
    ImGui::TextUnformatted(kTabTitles[L->tab]);
    ImGui::PopFont();
    ImGui::SetCursorScreenPos(ImVec2(side + pad, 72));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::BeginChild("page", ImVec2(w - side - pad * 1.5f, h - 72 - 18), ImGuiChildFlags_None);
    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor();
    ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.45f);
    TabBody(L, L->tab);
    ImGui::PopItemWidth();
    ImGui::EndChild();
    ImGui::End();
    return !L->play && !L->quit;
}

static void LauncherSetup(void*) {
    ImGuiIO& io = ImGui::GetIO();
    char dir[MAX_PATH], font[MAX_PATH + 32];
    UINT len = GetWindowsDirectoryA(dir, MAX_PATH);
    sRegular = sBold = NULL;
    if (len && len < MAX_PATH) {
        snprintf(font, sizeof(font), "%s\\Fonts\\segoeui.ttf", dir);
        if (GetFileAttributesA(font) != INVALID_FILE_ATTRIBUTES) sRegular = io.Fonts->AddFontFromFileTTF(font, 17.0f);
        snprintf(font, sizeof(font), "%s\\Fonts\\segoeuib.ttf", dir);
        if (GetFileAttributesA(font) != INVALID_FILE_ATTRIBUTES) sBold = io.Fonts->AddFontFromFileTTF(font, 17.0f);
    }
    if (!sRegular) sRegular = io.Fonts->AddFontDefault();
    if (!sBold) sBold = sRegular;
    io.FontDefault = sRegular;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    LauncherStyle();
}

static void LauncherTeardown(void* ctx) {
    Launcher* L = (Launcher*)ctx;
    for (int i = 0; i < PORT_STATE_SLOTS; i++) if (L->slots[i].thumb) { L->slots[i].thumb->Release(); L->slots[i].thumb = NULL; }
    L->slotsRead = FALSE;
}

static BOOL RunOnce(Launcher* L, const char* shot) {
    PortGuiWindow win = {};
    win.title = "Monster Lab - PC port launcher";
    win.cls = "MonsterLabLauncher";
    win.w = 1180; win.h = 760;
    win.resizable = TRUE;
    win.clear[0] = kBg.x; win.clear[1] = kBg.y; win.clear[2] = kBg.z; win.clear[3] = 1.0f;
    win.setup = LauncherSetup; win.frame = LauncherFrame; win.teardown = LauncherTeardown; win.ctx = L;
    win.shot = shot; win.shotFrame = 4;
    if (!PortGuiWindowRun(&win)) return FALSE;
    if (win.closed) L->quit = TRUE;
    return TRUE;
}

BOOL PortLauncherRun(PortLaunch* out, const char* shot, const char* tab) {
    static Launcher L;                       // big (thumbnails); one launcher per run
    memset(&L, 0, sizeof(L));
    L.verdict = -1;
    if (out && out->path[0]) snprintf(L.path, sizeof(L.path), "%s", out->path);
    else if (gPortSettings.gamePath[0]) snprintf(L.path, sizeof(L.path), "%s", gPortSettings.gamePath);
    CheckDisc(&L);
    ReadSave(&L);
    if (shot) {                              // headless pictures for the tests and the docs
        L.headless = TRUE;
        BOOL all = tab && !_stricmp(tab, "all");
        for (int t = 0; t < TAB_COUNT; t++) {
            if (!all && !(tab ? !_stricmp(tab, kTabNames[t]) : t == 0)) continue;
            char path[MAX_PATH + 32];
            if (all) {
                const char* dot = strrchr(shot, '.');
                int stem = dot ? (int)(dot - shot) : (int)strlen(shot);
                snprintf(path, sizeof(path), "%.*s_%s%s", stem, shot, kTabNames[t], dot ? dot : ".png");
            } else snprintf(path, sizeof(path), "%s", shot);
            L.tab = t;
            if (!RunOnce(&L, path)) { fprintf(stderr, "[launcher] no Direct3D device for %s\n", path); return FALSE; }
            fprintf(stderr, "[launcher] %s tab drawn into %s\n", kTabNames[t], path);
        }
        return FALSE;
    }
    if (!RunOnce(&L, NULL) || !L.play || L.verdict != PORT_DISC_OK) return FALSE;
    snprintf(gPortSettings.gamePath, sizeof(gPortSettings.gamePath), "%s", L.path);
    if (!PortSettingsSave(PortSettingsPath(), &gPortSettings)) fprintf(stderr, "[port] cannot write %s\n", PortSettingsPath());
    if (out) {
        snprintf(out->path, sizeof(out->path), "%s", L.path);
        out->stateSlot = L.slot;
    }
    return TRUE;
}
#endif
