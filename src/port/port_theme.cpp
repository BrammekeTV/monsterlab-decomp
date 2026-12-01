// PC port: the look shared by the port's own windows (include/port/port_theme.h, docs/ui-style.md).
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <float.h>

#include "imgui.h"
#include "imgui_internal.h"
#include "port/port_theme.h"

ImU32 Col(const ImVec4& c, f32 a) { return ImGui::ColorConvertFloat4ToU32(ImVec4(c.x, c.y, c.z, c.w * a)); }

static ImFont* sBold;
static ImFont* sRegular;
static ImFont* sMono;

ImFont* ThBold(void) { return sBold ? sBold : ImGui::GetFont(); }
ImFont* ThRegular(void) { return sRegular ? sRegular : ImGui::GetFont(); }
ImFont* ThMono(void) { return sMono ? sMono : ImGui::GetFont(); }

void ThFonts(f32 size) {
    ImGuiIO& io = ImGui::GetIO();
    char dir[MAX_PATH], font[MAX_PATH + 32];
    UINT len = GetWindowsDirectoryA(dir, MAX_PATH);
    sRegular = sBold = sMono = NULL;
    if (len && len < MAX_PATH) {
        static const char* const kFiles[3] = {"segoeui.ttf", "segoeuib.ttf", "consola.ttf"};
        ImFont** const into[3] = {&sRegular, &sBold, &sMono};
        for (int i = 0; i < 3; i++) {
            snprintf(font, sizeof(font), "%s\\Fonts\\%s", dir, kFiles[i]);
            if (GetFileAttributesA(font) != INVALID_FILE_ATTRIBUTES) *into[i] = io.Fonts->AddFontFromFileTTF(font, size);
        }
    }
    if (!sRegular) sRegular = io.Fonts->AddFontDefault();
    if (!sBold) sBold = sRegular;
    if (!sMono) sMono = sRegular;
    io.FontDefault = sRegular;
}

void ThColours(void) {
    ImGui::StyleColorsDark();
    ImVec4* c = ImGui::GetStyle().Colors;
    c[ImGuiCol_Text] = kText;
    c[ImGuiCol_TextDisabled] = kDim;
    c[ImGuiCol_WindowBg] = kBg;
    c[ImGuiCol_ChildBg] = kPanel;
    c[ImGuiCol_PopupBg] = kPanel2;
    c[ImGuiCol_Border] = kBorder;
    c[ImGuiCol_FrameBg] = LCOL(34, 44, 51, 1.0f);
    c[ImGuiCol_FrameBgHovered] = LCOL(44, 57, 66, 1.0f);
    c[ImGuiCol_FrameBgActive] = LCOL(52, 68, 78, 1.0f);
    c[ImGuiCol_TitleBg] = kSide;
    c[ImGuiCol_TitleBgActive] = kPanel2;
    c[ImGuiCol_TitleBgCollapsed] = kSide;
    c[ImGuiCol_MenuBarBg] = kSide;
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
    c[ImGuiCol_SeparatorHovered] = kGreenD;
    c[ImGuiCol_SeparatorActive] = kGreen;
    c[ImGuiCol_ResizeGrip] = LCOL(48, 60, 68, 1.0f);
    c[ImGuiCol_ResizeGripHovered] = kGreenD;
    c[ImGuiCol_ResizeGripActive] = kGreen;
    c[ImGuiCol_ScrollbarBg] = ImVec4(0, 0, 0, 0);
    c[ImGuiCol_ScrollbarGrab] = LCOL(48, 60, 68, 1.0f);
    c[ImGuiCol_ScrollbarGrabHovered] = LCOL(62, 78, 88, 1.0f);
    c[ImGuiCol_ScrollbarGrabActive] = kGreenD;
    c[ImGuiCol_Tab] = LCOL(28, 36, 42, 1.0f);
    c[ImGuiCol_TabHovered] = LCOL(54, 78, 56, 1.0f);
    c[ImGuiCol_TabSelected] = LCOL(44, 62, 46, 1.0f);
    c[ImGuiCol_TabSelectedOverline] = kGreen;
    c[ImGuiCol_TabDimmed] = LCOL(28, 36, 42, 1.0f);
    c[ImGuiCol_TabDimmedSelected] = LCOL(44, 62, 46, 1.0f);
    c[ImGuiCol_TableHeaderBg] = LCOL(28, 36, 42, 1.0f);
    c[ImGuiCol_TableBorderStrong] = kBorder;
    c[ImGuiCol_TableBorderLight] = kBorder;
    c[ImGuiCol_TableRowBgAlt] = LCOL(255, 255, 255, 0.02f);
    c[ImGuiCol_TextSelectedBg] = LCOL(95, 168, 46, 0.45f);
    c[ImGuiCol_DragDropTarget] = kGreen;
    c[ImGuiCol_NavCursor] = kGreen;
    c[ImGuiCol_PlotHistogram] = kGreenD;
    c[ImGuiCol_ModalWindowDimBg] = LCOL(4, 6, 7, 0.72f);
}

void ThApply(bool roomy) {
    ImGuiStyle& s = ImGui::GetStyle();
    ThColours();
    s.WindowPadding = roomy ? ImVec2(0, 0) : ImVec2(10, 8);
    s.FramePadding = roomy ? ImVec2(12, 7) : ImVec2(9, 5);
    s.ItemSpacing = roomy ? ImVec2(10, 9) : ImVec2(8, 6);
    s.ItemInnerSpacing = roomy ? ImVec2(8, 6) : ImVec2(6, 5);
    s.CellPadding = ImVec2(8, 4);
    s.ScrollbarSize = 12;
    s.WindowRounding = 0; s.ChildRounding = roomy ? 8.0f : 6.0f; s.FrameRounding = roomy ? 6.0f : 5.0f; s.PopupRounding = 6; s.GrabRounding = 6;
    s.ScrollbarRounding = 6; s.TabRounding = 6;
    s.WindowBorderSize = 0; s.ChildBorderSize = 1; s.FrameBorderSize = 0; s.PopupBorderSize = 1;
    s.SeparatorTextBorderSize = 1; s.SeparatorTextAlign = ImVec2(0, 0.5f); s.SeparatorTextPadding = ImVec2(0, 4);
    s.HoverDelayNormal = 0.45f; s.HoverStationaryDelay = 0.12f;
}

// ------------------------------------------------------------------ icons, drawn with lines and shapes
static ImVec2 V(ImVec2 c, f32 s, f32 x, f32 y) { return ImVec2(c.x + x * s, c.y + y * s); }   // x, y in -1..1

static void Cog(ImDrawList* dl, ImVec2 c, f32 s, ImU32 col, f32 t) {
    for (int k = 0; k < 8; k++) {
        f32 a = k * 3.14159265f / 4;
        dl->AddLine(V(c, s, cosf(a) * 0.55f, sinf(a) * 0.55f), V(c, s, cosf(a) * 0.95f, sinf(a) * 0.95f), col, t * 1.8f);
    }
    dl->AddCircle(c, s * 0.62f, col, 20, t);
    dl->AddCircle(c, s * 0.24f, col, 12, t);
}

void DrawIcon(ImDrawList* dl, int icon, ImVec2 c, f32 size, ImU32 col) {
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
    case ICON_HOME:        // a house: the start page
        { ImVec2 r[3] = {V(c, s, -0.95f, -0.05f), V(c, s, 0, -0.9f), V(c, s, 0.95f, -0.05f)}; dl->AddPolyline(r, 3, col, ImDrawFlags_None, t); }
        { ImVec2 w[4] = {V(c, s, -0.65f, -0.2f), V(c, s, -0.65f, 0.85f), V(c, s, 0.65f, 0.85f), V(c, s, 0.65f, -0.2f)}; dl->AddPolyline(w, 4, col, ImDrawFlags_None, t); }
        dl->AddRectFilled(V(c, s, -0.18f, 0.3f), V(c, s, 0.18f, 0.85f), col);
        break;
    case ICON_FILE:        // a sheet with a folded corner
        { ImVec2 f[5] = {V(c, s, -0.65f, -0.9f), V(c, s, 0.25f, -0.9f), V(c, s, 0.65f, -0.5f), V(c, s, 0.65f, 0.9f), V(c, s, -0.65f, 0.9f)}; dl->AddPolyline(f, 5, col, ImDrawFlags_Closed, t); }
        dl->AddLine(V(c, s, -0.3f, 0.0f), V(c, s, 0.3f, 0.0f), col, t * 0.8f);
        dl->AddLine(V(c, s, -0.3f, 0.4f), V(c, s, 0.3f, 0.4f), col, t * 0.8f);
        break;
    case ICON_TABLE:       // rows and columns
        dl->AddRect(V(c, s, -0.9f, -0.75f), V(c, s, 0.9f, 0.75f), col, 2.0f, 0, t);
        dl->AddRectFilled(V(c, s, -0.9f, -0.75f), V(c, s, 0.9f, -0.3f), col, 2.0f);
        dl->AddLine(V(c, s, -0.9f, 0.22f), V(c, s, 0.9f, 0.22f), col, t * 0.8f);
        dl->AddLine(V(c, s, -0.25f, -0.3f), V(c, s, -0.25f, 0.75f), col, t * 0.8f);
        break;
    case ICON_CUBE: {      // a box seen from a corner: a model
        ImVec2 h[6] = {V(c, s, 0, -0.95f), V(c, s, 0.85f, -0.48f), V(c, s, 0.85f, 0.48f), V(c, s, 0, 0.95f), V(c, s, -0.85f, 0.48f), V(c, s, -0.85f, -0.48f)};
        dl->AddPolyline(h, 6, col, ImDrawFlags_Closed, t);
        dl->AddLine(h[5], c, col, t); dl->AddLine(h[1], c, col, t); dl->AddLine(c, h[3], col, t);
        break;
    }
    case ICON_BOLT: {      // the spark: hot reload, testing in the running game
        ImVec2 b[6] = {V(c, s, 0.25f, -0.95f), V(c, s, -0.6f, 0.12f), V(c, s, -0.05f, 0.12f), V(c, s, -0.3f, 0.95f), V(c, s, 0.6f, -0.2f), V(c, s, 0.05f, -0.2f)};
        dl->AddTriangleFilled(b[0], b[1], b[5], col); dl->AddTriangleFilled(b[1], b[2], b[5], col);
        dl->AddTriangleFilled(b[2], b[3], b[4], col); dl->AddTriangleFilled(b[2], b[4], b[5], col);
        break;
    }
    case ICON_PLUS:
        dl->AddLine(V(c, s, -0.7f, 0), V(c, s, 0.7f, 0), col, t * 1.4f);
        dl->AddLine(V(c, s, 0, -0.7f), V(c, s, 0, 0.7f), col, t * 1.4f);
        break;
    case ICON_BOX:         // a parcel: packaging a mod
        dl->AddRect(V(c, s, -0.85f, -0.35f), V(c, s, 0.85f, 0.85f), col, 2.0f, 0, t);
        dl->AddRect(V(c, s, -0.95f, -0.8f), V(c, s, 0.95f, -0.35f), col, 2.0f, 0, t);
        dl->AddLine(V(c, s, -0.25f, 0.1f), V(c, s, 0.25f, 0.1f), col, t);
        break;
    case ICON_HELP:
        dl->AddCircle(c, s * 0.92f, col, 24, t);
        dl->PathArcTo(V(c, s, 0, -0.22f), s * 0.3f, -3.3f, 0.9f, 10); dl->PathLineTo(V(c, s, 0, 0.2f)); dl->PathStroke(col, ImDrawFlags_None, t);
        dl->AddCircleFilled(V(c, s, 0, 0.52f), s * 0.1f, col);
        break;
    case ICON_LIGHT:       // a bulb with rays
        dl->AddCircle(V(c, s, 0, -0.1f), s * 0.42f, col, 16, t);
        dl->AddLine(V(c, s, -0.2f, 0.55f), V(c, s, 0.2f, 0.55f), col, t);
        for (int k = 0; k < 5; k++) { f32 a = 3.14159265f * (1.0f + k / 4.0f); dl->AddLine(V(c, s, cosf(a) * 0.68f, -0.1f + sinf(a) * 0.68f), V(c, s, cosf(a) * 0.98f, -0.1f + sinf(a) * 0.98f), col, t * 0.8f); }
        break;
    case ICON_PIN:         // a map pin: a place in a level
        dl->AddCircle(V(c, s, 0, -0.3f), s * 0.52f, col, 16, t);
        dl->AddLine(V(c, s, -0.42f, 0.05f), V(c, s, 0, 0.95f), col, t); dl->AddLine(V(c, s, 0.42f, 0.05f), V(c, s, 0, 0.95f), col, t);
        dl->AddCircleFilled(V(c, s, 0, -0.3f), s * 0.16f, col);
        break;
    case ICON_SEARCH:
        dl->AddCircle(V(c, s, -0.15f, -0.15f), s * 0.6f, col, 16, t);
        dl->AddLine(V(c, s, 0.3f, 0.3f), V(c, s, 0.9f, 0.9f), col, t * 1.4f);
        break;
    case ICON_UNDO:
        dl->PathArcTo(V(c, s, 0.05f, 0.1f), s * 0.62f, -2.6f, 1.6f, 14); dl->PathStroke(col, ImDrawFlags_None, t);
        dl->AddTriangleFilled(V(c, s, -0.9f, -0.5f), V(c, s, -0.25f, -0.55f), V(c, s, -0.6f, 0.05f), col);
        break;
    case ICON_CLOCK:
        dl->AddCircle(c, s * 0.9f, col, 24, t);
        dl->AddLine(c, V(c, s, 0, -0.6f), col, t);
        dl->AddLine(c, V(c, s, 0.45f, 0.2f), col, t);
        break;
    }
}

// The flask of the title: liquid that sloshes, bubbles rising, the spark over it. s: half its height.
void DrawFlask(ImDrawList* dl, ImVec2 c, f32 s, f32 time) {
    for (int k = 4; k >= 1; k--) dl->AddCircleFilled(V(c, s, 0, 0.35f), s * (0.6f + k * 0.22f), Col(kGreen, 0.035f));
    ImVec2 body[6] = {V(c, s, -0.28f, -0.95f), V(c, s, -0.28f, -0.25f), V(c, s, -0.95f, 0.95f), V(c, s, 0.95f, 0.95f), V(c, s, 0.28f, -0.25f), V(c, s, 0.28f, -0.95f)};
    f32 slosh = sinf(time * 2.2f) * 0.06f;
    ImVec2 liquid[4] = {V(c, s, -0.6f, 0.3f + slosh), V(c, s, -0.88f, 0.88f), V(c, s, 0.88f, 0.88f), V(c, s, 0.6f, 0.3f - slosh)};
    dl->AddConvexPolyFilled(liquid, 4, Col(kGreen, 0.9f));
    for (int k = 0; k < 3; k++) {                          // bubbles rising
        f32 ph = fmodf(time * 0.6f + k * 0.33f, 1.0f);
        dl->AddCircle(V(c, s, -0.2f + k * 0.2f, 0.7f - ph * 1.4f), s * (0.07f + 0.04f * k), Col(kGreen, 1.0f - ph), 10, 1.5f);
    }
    f32 line = s >= 20 ? 2.5f : 1.8f;
    dl->AddPolyline(body, 6, Col(kText), ImDrawFlags_None, line);
    dl->AddLine(V(c, s, -0.45f, -0.95f), V(c, s, 0.45f, -0.95f), Col(kText), line);
    ImVec2 bolt[6] = {V(c, s, 0.75f, -1.55f), V(c, s, 0.35f, -0.95f), V(c, s, 0.75f, -0.95f), V(c, s, 0.3f, -0.3f), V(c, s, 1.05f, -1.1f), V(c, s, 0.65f, -1.1f)};
    f32 flicker = 0.75f + 0.25f * sinf(time * 13.0f) * sinf(time * 5.3f);
    dl->AddPolyline(bolt, 6, Col(kViolet, 0.25f * flicker), ImDrawFlags_Closed, s * 0.27f);
    dl->AddConvexPolyFilled(bolt, 3, Col(kViolet, flicker));
    dl->AddConvexPolyFilled(bolt + 2, 3, Col(kViolet, flicker));
    dl->AddTriangleFilled(bolt[0], bolt[2], bolt[5], Col(kViolet, flicker));
    dl->AddTriangleFilled(bolt[2], bolt[4], bolt[5], Col(kViolet, flicker));
}

// The title: the flask, the name in heavy letters with a faint glow, `sub` in spaced small capitals beside LAB.
void DrawLogo(ImDrawList* dl, ImVec2 at, f32 time, const char* sub) {
    DrawFlask(dl, ImVec2(at.x + 34, at.y + 40), 26, time);
    ImFont* bold = ThBold();
    ImVec2 t(at.x + 76, at.y + 8);
    for (int k = 0; k < 8; k++) {
        f32 a = k * 3.14159265f / 4;
        dl->AddText(bold, 30, ImVec2(t.x + cosf(a) * 2.0f, t.y + sinf(a) * 2.0f), Col(kGreen, 0.10f), "MONSTER");
    }
    dl->AddText(bold, 30, t, Col(kText), "MONSTER");
    dl->AddText(bold, 30, ImVec2(t.x, t.y + 28), Col(kGreen), "LAB");
    f32 lab = bold->CalcTextSizeA(30, FLT_MAX, 0, "LAB").x;
    if (sub) dl->AddText(ThRegular(), 13, ImVec2(t.x + lab + 10, t.y + 42), Col(kDim), sub);
}

void ThBackdrop(ImDrawList* dl, ImVec2 lo, ImVec2 hi) {
    const f32 h = hi.y - lo.y, fade = h * 0.55f;
    dl->AddRectFilledMultiColor(lo, hi, Col(LCOL(17, 23, 26, 1)), Col(LCOL(17, 23, 26, 1)), Col(kBg), Col(kBg));
    for (f32 x = lo.x + 32; x < hi.x; x += 32) dl->AddLine(ImVec2(x, lo.y), ImVec2(x, lo.y + fade), Col(kText, 0.018f));
    for (f32 y = 32; y < fade; y += 32) dl->AddLine(ImVec2(lo.x, lo.y + y), ImVec2(hi.x, lo.y + y), Col(kText, 0.018f * (1.0f - y / fade)));
}

// ------------------------------------------------------------------ building blocks
BOOL BeginCard(const char* id, const char* title, int icon, ImU32 iconCol) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18, 14));
    BOOL open = ImGui::BeginChild(id, ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    if (title) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();
        DrawIcon(dl, icon, ImVec2(p.x + 10, p.y + 11), 18, iconCol);
        ImGui::SetCursorScreenPos(ImVec2(p.x + 30, p.y));
        ImGui::PushFont(ThBold(), 17);
        ImGui::TextUnformatted(title);
        ImGui::PopFont();
        ImGui::Spacing();
    }
    return open;
}
void EndCard(void) { ImGui::EndChild(); ImGui::Spacing(); ImGui::Spacing(); }

void Wrapped(const ImVec4& col, const char* text) {
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

BOOL GreenButton(const char* label, ImVec2 size) {
    ImGui::PushStyleColor(ImGuiCol_Button, kGreenD);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, kGreen);
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, LCOL(178, 240, 120, 1.0f));
    ImGui::PushStyleColor(ImGuiCol_Text, kBg);
    BOOL r = ImGui::Button(label, size);
    ImGui::PopStyleColor(4);
    return r;
}

BOOL IconButton(const char* id, int icon, const char* label, const char* tip, ImU32 iconCol) {
    const ImGuiStyle& st = ImGui::GetStyle();
    const f32 fs = ImGui::GetFontSize(), is = fs * 0.9f;
    const ImVec2 ts = label && label[0] ? ImGui::CalcTextSize(label, NULL, true) : ImVec2(0, 0);
    const ImVec2 size(st.FramePadding.x * 2 + is + (ts.x ? ts.x + st.ItemInnerSpacing.x : 0), fs + st.FramePadding.y * 2);
    ImGui::PushID(id);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    BOOL r = ImGui::Button("##b", size);
    const bool off = (ImGui::GetItemFlags() & ImGuiItemFlags_Disabled) != 0;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const f32 a = off ? 0.45f : 1.0f;
    ImVec4 ic = iconCol ? ImGui::ColorConvertU32ToFloat4(iconCol) : kText;
    DrawIcon(dl, icon, ImVec2(p.x + st.FramePadding.x + is * 0.5f, p.y + size.y * 0.5f), is, Col(ic, a));
    if (ts.x) dl->AddText(ImVec2(p.x + st.FramePadding.x + is + st.ItemInnerSpacing.x, p.y + st.FramePadding.y), Col(kText, a), label, ImGui::FindRenderedTextEnd(label));
    ImGui::PopID();
    if (tip) Tip(tip);
    return r;
}

void Tip(const char* text, const char* keys) {
    if (!ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled)) return;
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(12, 9));
    if (ImGui::BeginTooltip()) {
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 24.0f);
        ImGui::TextUnformatted(text);
        ImGui::PopTextWrapPos();
        if (keys) KeyCap(keys);
        ImGui::EndTooltip();
    }
    ImGui::PopStyleVar();
}

void EmptyState(int icon, const char* title, const char* text) {
    const ImVec2 avail = ImGui::GetContentRegionAvail(), at = ImGui::GetCursorScreenPos();
    const f32 w = avail.x < 520 ? avail.x : 520.0f;
    const f32 th = ImGui::CalcTextSize(text, NULL, false, w).y, total = 64 + 16 + 26 + 8 + th;
    f32 y = at.y + (avail.y > total ? (avail.y - total) * 0.4f : 0);
    const f32 cx = at.x + avail.x * 0.5f;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddCircleFilled(ImVec2(cx, y + 32), 40, Col(kGreen, 0.05f));
    DrawIcon(dl, icon, ImVec2(cx, y + 32), 44, Col(kGreen, 0.75f));
    y += 64 + 16;
    const f32 tw = ThBold()->CalcTextSizeA(20, FLT_MAX, 0, title).x;
    dl->AddText(ThBold(), 20, ImVec2(cx - tw * 0.5f, y), Col(kText), title);
    y += 26 + 8;
    ImGui::SetCursorScreenPos(ImVec2(cx - w * 0.5f, y));
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + w);
    ImGui::TextUnformatted(text);
    ImGui::PopTextWrapPos();
    ImGui::PopStyleColor();
}

f32 Pill(ImDrawList* dl, ImVec2 p, const char* text, const ImVec4& c) {
    ImVec2 sz = ImGui::CalcTextSize(text);
    f32 fs = ImGui::GetFontSize() * 0.82f;
    sz.x *= 0.82f;
    dl->AddRectFilled(p, ImVec2(p.x + sz.x + 14, p.y + fs + 6), Col(c, 0.14f), (fs + 6) * 0.5f);
    dl->AddText(ThRegular(), fs, ImVec2(p.x + 7, p.y + 3), Col(c), text);
    return sz.x + 14;
}

void KeyCap(const char* keys) {
    const f32 fs = ImGui::GetFontSize() * 0.82f;
    const ImVec2 sz = ThRegular()->CalcTextSizeA(fs, FLT_MAX, 0, keys), p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const f32 top = p.y + (ImGui::GetTextLineHeight() - fs - 4) * 0.5f;
    dl->AddRectFilled(ImVec2(p.x, top), ImVec2(p.x + sz.x + 12, top + fs + 5), Col(kPanel2), 4);
    dl->AddRect(ImVec2(p.x, top), ImVec2(p.x + sz.x + 12, top + fs + 5), Col(kBorder), 4);
    dl->AddText(ThRegular(), fs, ImVec2(p.x + 6, top + 2), Col(kDim), keys);
    ImGui::Dummy(ImVec2(sz.x + 12, ImGui::GetTextLineHeight()));
}

void Heading(const char* text) {
    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_Text, kGreen);
    ImGui::PushFont(ThBold(), 0.0f);
    ImGui::SeparatorText(text);
    ImGui::PopFont();
    ImGui::PopStyleColor();
}
#endif
