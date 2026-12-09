// PC port: the "map" kind of I.G.O.R. screen (docs/modding.md, "Adding I.G.O.R. buttons and screens"; the minimap mod
// in tools/mods/minimap gives it a button). No original code.
//
// A larger map of the level the player is in, drawn on the CPU into the screen's picture: the level's map graph
// (PortWorldMap: the paths, and the points the player walks between: challenges, people to talk to, exits, the landing
// point), the player as an arrow that points the way they face, the level's name, a legend and the controls. The D-pad
// moves the view, 1 and 2 zoom out and in, PLUS centres it on the player again. Drawn with GDI at twice the size and
// scaled down, so lines and text are smooth; drawn again only when something on it changed.
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "port/port_modapi.h"
#include "port/port_modigor.h"
#include "port/port_modmap.h"

#include "port/port.h"

namespace {

const int kW = 488, kH = 244;          // the picture: the body of the screen, one texel a UI pixel
const int kSS = 2;                     // drawn at twice the size, then scaled down
const int kMaxNodes = 256;
const f32 kZoomMin = 0.5f, kZoomMax = 12.0f, kZoomStep = 1.4142f;
const f32 kPanSpeed = 4.0f;            // picture pixels a frame while the D-pad is held

struct Look {
    COLORREF panel, grid, path, node, challenge, stop, exit, landing, player, outline, text, dim;
};
const Look kLook = {RGB(20, 26, 38),   RGB(34, 44, 62),   RGB(255, 250, 235), RGB(150, 178, 200),
                    RGB(90, 210, 255), RGB(255, 217, 74), RGB(124, 255, 124), RGB(255, 255, 255),
                    RGB(255, 90, 60),  RGB(30, 26, 22),   RGB(236, 226, 196), RGB(140, 150, 166)};

struct State {
    bool open = false;
    f32 zoom = 1;                      // times the zoom that fits the whole map
    f32 panX = 0, panY = 0;            // game units from the view's centre (the map's middle, or the player once centred)
    bool follow = false;               // centred on the player (PLUS)
    f32 rotate = 0;                    // degrees: the level's direction that is up
    u64 drawn = 0;                     // what the picture shows (a hash of all it depends on)
    bool showsText = false;
    // GDI
    HDC dc = NULL;
    HBITMAP bmp = NULL;
    HGDIOBJ oldBmp = NULL;
    u8* bits = NULL;                   // kW*kSS x kH*kSS, BGRX, top-down
    HFONT font = NULL, smallFont = NULL;
    std::vector<u32> out;              // kW x kH RGBA bytes
} sM;

u64 Mix(u64 h, u64 v) { return (h ^ v) * 0x100000001B3ull; }
u64 MixF(u64 h, f32 f) { u32 u; memcpy(&u, &f, 4); return Mix(h, u); }

bool Gdi(void) {
    if (sM.dc) return true;
    HDC screen = GetDC(NULL);
    sM.dc = CreateCompatibleDC(screen);
    ReleaseDC(NULL, screen);
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = kW * kSS;
    bi.bmiHeader.biHeight = -kH * kSS;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    sM.bmp = CreateDIBSection(sM.dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (!sM.dc || !sM.bmp || !bits) {
        PortLog("I.G.O.R. map: no GDI surface");
        if (sM.bmp) DeleteObject(sM.bmp);
        if (sM.dc) DeleteDC(sM.dc);
        sM.dc = NULL;
        sM.bmp = NULL;
        return false;
    }
    sM.bits = (u8*)bits;
    sM.oldBmp = SelectObject(sM.dc, sM.bmp);
    sM.font = CreateFontW(15 * kSS, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                          ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    sM.smallFont = CreateFontW(12 * kSS, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                           CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    sM.out.assign(kW * kH, 0);
    return true;
}

void GdiFree(void) {
    if (!sM.dc) return;
    SelectObject(sM.dc, sM.oldBmp);
    DeleteObject(sM.bmp);
    DeleteObject(sM.font);
    DeleteObject(sM.smallFont);
    DeleteDC(sM.dc);
    sM.dc = NULL;
    sM.bmp = NULL;
    sM.bits = NULL;
}

// Pens and brushes for one shape at a time.
void Shape(COLORREF fill, COLORREF line, f32 width, int kind, int x, int y, int r) {
    HPEN pen = CreatePen(PS_SOLID, std::max(1, (int)(width * kSS)), line);
    HBRUSH brush = CreateSolidBrush(fill);
    HGDIOBJ op = SelectObject(sM.dc, pen), ob = SelectObject(sM.dc, brush);
    if (kind == 0) Ellipse(sM.dc, x - r, y - r, x + r + 1, y + r + 1);
    else if (kind == 1) Rectangle(sM.dc, x - r, y - r, x + r + 1, y + r + 1);
    else {
        POINT p[4] = {{x, y - r - r / 3}, {x + r + r / 3, y}, {x, y + r + r / 3}, {x - r - r / 3, y}};
        Polygon(sM.dc, p, 4);
    }
    SelectObject(sM.dc, op);
    SelectObject(sM.dc, ob);
    DeleteObject(pen);
    DeleteObject(brush);
}

void Polyline(COLORREF c, f32 width, const POINT* p, int n) {
    HPEN pen = CreatePen(PS_SOLID, std::max(1, (int)(width * kSS)), c);
    HGDIOBJ op = SelectObject(sM.dc, pen);
    ::Polyline(sM.dc, p, n);
    SelectObject(sM.dc, op);
    DeleteObject(pen);
}

void Line(COLORREF c, f32 width, int x0, int y0, int x1, int y1) {
    HPEN pen = CreatePen(PS_SOLID, std::max(1, (int)(width * kSS)), c);
    HGDIOBJ op = SelectObject(sM.dc, pen);
    MoveToEx(sM.dc, x0, y0, NULL);
    LineTo(sM.dc, x1, y1);
    SelectObject(sM.dc, op);
    DeleteObject(pen);
}

void Text(HFONT f, COLORREF c, int x, int y, const char* s, UINT align = TA_LEFT) {
    SelectObject(sM.dc, f);
    SetTextColor(sM.dc, c);
    SetBkMode(sM.dc, TRANSPARENT);
    SetTextAlign(sM.dc, align | TA_TOP);
    TextOutA(sM.dc, x, y, s, (int)strlen(s));
}

int TextW(HFONT f, const char* s) {
    SelectObject(sM.dc, f);
    SIZE z = {};
    GetTextExtentPoint32A(sM.dc, s, (int)strlen(s), &z);
    return z.cx;
}

int FontH(HFONT f) {
    SelectObject(sM.dc, f);
    SIZE z = {};
    GetTextExtentPoint32A(sM.dc, "Ag", 2, &z);
    return z.cy;
}

// What kind of mark a node gets: 0 dot, else its PORT_NODE_* class.
u32 Class(u32 type) {
    if (type & PORT_NODE_CHALLENGE) return PORT_NODE_CHALLENGE;
    if (type & PORT_NODE_EXIT) return PORT_NODE_EXIT;
    if (type & PORT_NODE_LANDING) return PORT_NODE_LANDING;
    if (type & PORT_NODE_STOP) return PORT_NODE_STOP;
    return 0;
}

// A filled disc with a smooth edge (each pixel covered by how much of it the disc covers), straight into the bitmap
// (GDI draws no smooth edges). Centre and radius in bitmap pixels, the centre of pixel (0, 0) at 0, 0.
void Disc(COLORREF c, f32 x, f32 y, f32 r) {
    GdiFlush();
    const int W = kW * kSS, H = kH * kSS;
    const int x0 = std::max(0, (int)floorf(x - r - 1)), x1 = std::min(W - 1, (int)ceilf(x + r + 1));
    const int y0 = std::max(0, (int)floorf(y - r - 1)), y1 = std::min(H - 1, (int)ceilf(y + r + 1));
    const u8 src[3] = {GetBValue(c), GetGValue(c), GetRValue(c)};   // the bitmap is b g r
    for (int py = y0; py <= y1; py++)
        for (int px = x0; px <= x1; px++) {
            const f32 d = sqrtf((px - x) * (px - x) + (py - y) * (py - y));
            const f32 a = std::min(1.0f, std::max(0.0f, r + 0.5f - d));
            if (a <= 0) continue;
            u8* p = sM.bits + ((size_t)py * W + px) * 4;
            for (int k = 0; k < 3; k++) p[k] = (u8)(p[k] + (src[k] - p[k]) * a + 0.5f);
        }
}

// A quest marker: a gold badge in a white and a dark ring, with a "!".
void QuestBadge(f32 x, f32 y, f32 r) {
    Disc(RGB(60, 34, 8), x, y, r + 1.2f * kSS);
    Disc(RGB(255, 255, 255), x, y, r + 0.4f * kSS);
    Disc(RGB(255, 196, 40), x, y, r - 0.4f * kSS);
    for (int b = 0; b < 6; b++) Disc(RGB(60, 34, 8), x, y - r * 0.55f + b * r * 0.12f, r * (0.17f - b * 0.012f));
    Disc(RGB(60, 34, 8), x, y + r * 0.45f, r * 0.16f);
}

// A marked point: a disc of its colour in a white ring (a landing, white itself: a dark one).
void Mark(u32 cls, f32 x, f32 y, f32 scale) {
    const f32 r = 3.7f * kSS * scale;
    COLORREF c;
    switch (cls) {
        case PORT_NODE_CHALLENGE: c = kLook.challenge; break;
        case PORT_NODE_EXIT: c = kLook.exit; break;
        case PORT_NODE_LANDING: c = kLook.landing; break;
        case PORT_NODE_STOP: c = kLook.stop; break;
        default: return;                                           // plain points: the trail's dots show them
    }
    Disc(cls == PORT_NODE_LANDING ? kLook.outline : RGB(255, 255, 255), x, y, r + 1.6f * kSS * scale);
    Disc(c, x, y, r);
}

void Arrow(int x, int y, f32 dirRad, f32 size) {
    // A dart pointing `dirRad` (screen: 0 up, clockwise).
    const f32 s = sinf(dirRad), c = cosf(dirRad);
    auto P = [&](f32 fx, f32 fy) {          // fx right, fy forward, in units of `size`
        POINT p;
        p.x = x + (LONG)((fx * c + fy * s) * size);
        p.y = y + (LONG)((fx * s - fy * c) * size);
        return p;
    };
    POINT pts[4] = {P(0, 1.0f), P(0.62f, -0.7f), P(0, -0.32f), P(-0.62f, -0.7f)};
    HPEN pen = CreatePen(PS_SOLID, (int)(1.6f * kSS), kLook.outline);
    HBRUSH brush = CreateSolidBrush(kLook.player);
    HGDIOBJ op = SelectObject(sM.dc, pen), ob = SelectObject(sM.dc, brush);
    Polygon(sM.dc, pts, 4);
    SelectObject(sM.dc, op);
    SelectObject(sM.dc, ob);
    DeleteObject(pen);
    DeleteObject(brush);
}

void Fill(COLORREF c, int x0, int y0, int x1, int y1) {
    RECT r = {x0, y0, x1, y1};
    HBRUSH b = CreateSolidBrush(c);
    FillRect(sM.dc, &r, b);
    DeleteObject(b);
}

// The view: game units -> picture pixels (at kSS).
struct View {
    f32 cx, cy, s, sr, cr;
    void To(f32 x, f32 y, int* px, int* py) const {
        f32 fx, fy;
        ToF(x, y, &fx, &fy);
        *px = (int)lroundf(fx);
        *py = (int)lroundf(fy);
    }
    void ToF(f32 x, f32 y, f32* px, f32* py) const {   // the same, not rounded (pixel centres at whole numbers)
        const f32 dx = x - cx, dy = y - cy;
        const f32 up = dx * sr + dy * cr, right = dx * cr - dy * sr;
        *px = (kW * 0.5f + right * s) * kSS;
        *py = (kH * 0.5f - up * s) * kSS;
    }
};

const char* Pretty(const char* level, char* buf, size_t n) {
    // "village_level" -> "Village"
    std::string s = level;
    const size_t cut = s.rfind("_level");
    if (cut != std::string::npos && cut + 6 == s.size()) s.resize(cut);
    for (char& ch : s) if (ch == '_') ch = ' ';
    bool start = true;
    for (char& ch : s) { if (start && ch >= 'a' && ch <= 'z') ch -= 32; start = ch == ' '; }
    snprintf(buf, n, "%s", s.c_str());
    return buf;
}

// The terrain picture under the view, mixed over the panel by its alpha (bilinear); FALSE when there is none.
const PortMapTerrain* TerrainStyle(void) {
    const PortMapStyle* s = PortModMapStyle();
    return s && s->terrain.show && s->terrain.opacity > 0 ? &s->terrain : NULL;
}
bool Terrain(const View& v) {
    const PortMapTerrain* st = TerrainStyle();
    PortTerrain t;
    PortWorldView w;
    PortWorldGet(&w);
    if (!st || !PortTerrainGet(w.level, &t)) return false;
    GdiFlush();
    const int W = kW * kSS, H = kH * kSS;
    const f32 op = st->opacity, inv = 1.0f / (v.s * kSS);
    const f32 du = t.w / (t.hi[0] - t.lo[0]), dv = t.h / (t.hi[1] - t.lo[1]);
    const PortMapStyle* style = PortModMapStyle();
    const bool clouds = style && style->fog.show;    // as strong as the picture they go on from
    for (int y = 0; y < H; y++) {
        u8* p = sM.bits + (size_t)y * W * 4;
        const f32 up = (kH * 0.5f * kSS - y) * inv;          // pixel centres as View::To has them
        for (int x = 0; x < W; x++, p += 4) {
            const f32 right = (x - kW * 0.5f * kSS) * inv;
            const f32 wx = v.cx + up * v.sr + right * v.cr, wy = v.cy + up * v.cr - right * v.sr;
            const f32 fx = (wx - t.lo[0]) * du - 0.5f, fy = (t.hi[1] - wy) * dv - 0.5f;
            if (fx < -0.5f || fy < -0.5f || fx >= t.w - 0.5f || fy >= t.h - 0.5f) {
                // Beyond the picture nothing is modelled: the clouds go on there (in the picture they are drawn in).
                u8 c[3];
                if (clouds && PortTerrainCloud(wx, wy, c))
                    for (int j = 0; j < 3; j++) p[2 - j] = (u8)(p[2 - j] + (c[j] - p[2 - j]) * op);
                continue;
            }
            const int ix = std::min(std::max((int)floorf(fx), 0), (int)t.w - 2), iy = std::min(std::max((int)floorf(fy), 0), (int)t.h - 2);
            const f32 ax = std::min(std::max(fx - ix, 0.0f), 1.0f), ay = std::min(std::max(fy - iy, 0.0f), 1.0f);
            const u8* q[4] = {(const u8*)&t.rgba[iy * t.w + ix], (const u8*)&t.rgba[iy * t.w + ix + 1],
                              (const u8*)&t.rgba[(iy + 1) * t.w + ix], (const u8*)&t.rgba[(iy + 1) * t.w + ix + 1]};
            const f32 k[4] = {(1 - ax) * (1 - ay), ax * (1 - ay), (1 - ax) * ay, ax * ay};
            f32 c[3] = {0, 0, 0}, a = 0;
            for (int i = 0; i < 4; i++) {
                const f32 wa = k[i] * q[i][3];
                a += wa;
                for (int j = 0; j < 3; j++) c[j] += wa * q[i][j];
            }
            if (a <= 0) continue;
            const f32 m = a / 255.0f * op;
            for (int j = 0; j < 3; j++) {
                const f32 src = c[j] / a;                    // r g b into the bitmap's b g r
                u8& d = p[2 - j];
                d = (u8)(d + (src - d) * m);
            }
        }
    }
    return true;
}

void Draw(const PortWorldView& w, const PortMapNode* nodes, int n) {
    const int W = kW * kSS, H = kH * kSS;
    Fill(kLook.panel, 0, 0, W, H);

    // The map's extent, in the view's own axes, gives the zoom that fits all of it.
    const f32 rr = sM.rotate * 3.14159265f / 180.0f;
    View v;
    v.sr = sinf(rr);
    v.cr = cosf(rr);
    f32 minU = 1e30f, maxU = -1e30f, minR = 1e30f, maxR = -1e30f;
    auto Extend = [&](f32 x, f32 y) {
        const f32 up = x * v.sr + y * v.cr, right = x * v.cr - y * v.sr;
        minU = std::min(minU, up); maxU = std::max(maxU, up);
        minR = std::min(minR, right); maxR = std::max(maxR, right);
    };
    for (int i = 0; i < n; i++) Extend(nodes[i].pos[0], nodes[i].pos[1]);
    if (w.hasPlayer) Extend(w.pos[0], w.pos[1]);
    const f32 margin = 26, legend = 22;
    const f32 spanR = std::max(maxR - minR, 1.0f), spanU = std::max(maxU - minU, 1.0f);
    const f32 fit = std::min((kW - 2 * margin) / spanR, (kH - 2 * margin - legend) / spanU);
    v.s = fit * sM.zoom;
    // The centre: the map's middle (moved up a little for the legend), or the player.
    f32 mx, my;
    {
        const f32 mu = (minU + maxU) * 0.5f - legend * 0.5f / v.s, mr = (minR + maxR) * 0.5f;
        mx = mu * v.sr + mr * v.cr;
        my = mu * v.cr - mr * v.sr;
    }
    if (sM.follow && w.hasPlayer) { mx = w.pos[0]; my = w.pos[1]; }
    v.cx = mx + sM.panX;
    v.cy = my + sM.panY;

    // The level from above (the minimap's terrain picture, port_modterrain.cpp), else a grid every 10 game units (or a
    // multiple, so lines are at least 24 pixels apart).
    if (Terrain(v)) {
    } else {
    f32 step = 10;
    while (step * v.s < 24) step *= 2;
    {
        const f32 half = std::sqrt((f32)(kW * kW + kH * kH)) * 0.5f / v.s + step;
        const f32 gx0 = floorf((v.cx - half) / step) * step, gy0 = floorf((v.cy - half) / step) * step;
        for (f32 gx = gx0; gx <= v.cx + half; gx += step) {
            int x0, y0, x1, y1;
            v.To(gx, v.cy - half, &x0, &y0);
            v.To(gx, v.cy + half, &x1, &y1);
            Line(kLook.grid, 1, x0, y0, x1, y1);
        }
        for (f32 gy = gy0; gy <= v.cy + half; gy += step) {
            int x0, y0, x1, y1;
            v.To(v.cx - half, gy, &x0, &y0);
            v.To(v.cx + half, gy, &x1, &y1);
            Line(kLook.grid, 1, x0, y0, x1, y1);
        }
    }
    }

    // Paths, then points, then the player.
    const f32 markScale = std::min(1.3f, std::max(0.8f, sqrtf(sM.zoom)));
    std::vector<f32> xy, dots;
    std::vector<int> starts;
    for (int i = 0; i < n; i++)
        for (int k = 0; k < 4; k++) {
            const int j = nodes[i].next[k];
            if (j < 0 || j >= n || j < i) continue;
            // Through the points the game walks (PortWorldMapPath), else straight.
            f32 pts[16][3];
            int m = PortWorldMapPath(i, k, pts, 16);
            if (m < 2) {
                m = 2;
                for (int c = 0; c < 3; c++) { pts[0][c] = nodes[i].pos[c]; pts[1][c] = nodes[j].pos[c]; }
            }
            starts.push_back((int)(xy.size() / 2));
            for (int q = 0; q < m; q++) {
                f32 x, y;
                v.ToF(pts[q][0], pts[q][1], &x, &y);
                xy.insert(xy.end(), {x, y});
            }
        }
    starts.push_back((int)(xy.size() / 2));
    // Dotted trails: a cream dot in a dark ring every few pixels, none on top of another.
    const f32 dot = 2.2f * kSS * markScale;
    PortMapTrail(xy, starts, dot * 4.2f, &dots);
    for (size_t k = 0; k + 1 < dots.size(); k += 2) Disc(kLook.outline, dots[k], dots[k + 1], dot + 0.7f * kSS);
    for (size_t k = 0; k + 1 < dots.size(); k += 2) Disc(kLook.path, dots[k], dots[k + 1], dot);
    std::vector<POINT> marked;                                     // one mark for a point the level has twice
    for (int i = 0; i < n; i++) {
        const u32 cls = Class(nodes[i].type);
        if (!cls) continue;
        f32 x, y;
        v.ToF(nodes[i].pos[0], nodes[i].pos[1], &x, &y);
        bool twin = false;
        const int close = (int)(7 * kSS * markScale);
        for (const POINT& p : marked) twin = twin || (abs(p.x - (int)x) < close && abs(p.y - (int)y) < close);
        if (twin) continue;
        marked.push_back({(LONG)x, (LONG)y});
        Mark(cls, x, y, markScale);
    }
    // Quest markers: a gold badge with a "!" over the point where someone has something for the player.
    {
        f32 spots[32][2];
        const int q = PortMapQuestSpots(nodes, n, spots, 32);
        const f32 r = 6.0f * kSS * markScale;
        for (int k = 0; k < q; k++) {
            f32 x, y;
            v.ToF(spots[k][0], spots[k][1], &x, &y);
            QuestBadge(x, y - r * 1.25f, r);
        }
    }
    if (w.hasPlayer) {
        int x, y;
        v.To(w.pos[0], w.pos[1], &x, &y);
        Arrow(x, y, w.heading - rr, 11 * kSS * markScale);
    }

    // The level's name, top left; the zoom, top right.
    char name[64], zoom[32];
    Pretty(w.level, name, sizeof(name));
    Text(sM.font, kLook.outline, 9 * kSS + 2, 6 * kSS + 2, name);
    Text(sM.font, kLook.text, 9 * kSS, 6 * kSS, name);
    // The quest the player is on, under it.
    char quest[96], goal[256];
    if (PortWorldQuest(quest, sizeof(quest), goal, sizeof(goal))) {
        char line[400];
        snprintf(line, sizeof(line), goal[0] ? "Quest: %s  -  %s" : "Quest: %s", quest, goal);
        const int qy = 6 * kSS + FontH(sM.font) + 2 * kSS;
        Fill(RGB(14, 18, 27), 5 * kSS, qy - 2 * kSS, std::min(W - 5 * kSS, 27 * kSS + TextW(sM.smallFont, line)), qy + FontH(sM.smallFont) + 2 * kSS);
        QuestBadge(13.0f * kSS, qy + FontH(sM.smallFont) * 0.5f, 4.2f * kSS);
        Text(sM.smallFont, kLook.outline, 22 * kSS + 2, qy + 2, line);
        Text(sM.smallFont, RGB(255, 214, 110), 22 * kSS, qy, line);
    }
    snprintf(zoom, sizeof(zoom), "x%.1f%s", sM.zoom, sM.follow ? "  (on you)" : "");
    Text(sM.smallFont, kLook.dim, W - 9 * kSS, 8 * kSS, zoom, TA_RIGHT);

    // The legend along the bottom; the controls under it, right.
    Fill(RGB(14, 18, 27), 0, H - legend * kSS, W, H);
    struct Item { u32 cls; const char* name; } items[] = {
        {PORT_NODE_CHALLENGE, "Challenge"}, {PORT_NODE_STOP, "Talk / look"}, {PORT_NODE_EXIT, "Exit"},
        {PORT_NODE_LANDING, "Landing"}, {0xFFFFFFFEu, "Quest"}, {0xFFFFFFFFu, "You"}};
    int x = 12 * kSS;
    const int ym = H - (int)(legend * 0.5f * kSS);
    for (const Item& it : items) {
        if (it.cls == 0xFFFFFFFFu) Arrow(x, ym, 0, 7 * kSS);
        else if (it.cls == 0xFFFFFFFEu) QuestBadge((f32)x, (f32)ym, 4.2f * kSS);
        else Mark(it.cls, x, ym, 0.8f);
        x += 9 * kSS;
        Text(sM.smallFont, kLook.text, x, ym - 7 * kSS, it.name);
        x += TextW(sM.smallFont, it.name) + 12 * kSS;
    }
    Text(sM.smallFont, kLook.dim, W - 8 * kSS, ym - 7 * kSS, "D-pad move   1/2 zoom   + centre", TA_RIGHT);

    // Scaled down (a box filter) into RGBA bytes.
    GdiFlush();
    const int stride = W * 4;
    for (int y = 0; y < kH; y++)
        for (int xx = 0; xx < kW; xx++) {
            u32 b = 0, g = 0, r = 0;
            for (int sy = 0; sy < kSS; sy++) {
                const u8* p = sM.bits + (y * kSS + sy) * stride + xx * kSS * 4;
                for (int sx = 0; sx < kSS; sx++, p += 4) { b += p[0]; g += p[1]; r += p[2]; }
            }
            const u32 d = kSS * kSS;
            u8* o = (u8*)&sM.out[y * kW + xx];
            o[0] = (u8)(r / d);
            o[1] = (u8)(g / d);
            o[2] = (u8)(b / d);
            o[3] = 255;
        }
}

void Refresh(bool force) {
    PortWorldView w;
    memset(&w, 0, sizeof(w));
    PortWorldGet(&w);
    static PortMapNode nodes[kMaxNodes];
    const int n = w.inLevel ? PortWorldMap(nodes, kMaxNodes) : 0;
    if (n <= 0) {
        if (!sM.showsText || force) {
            PortIgorPagePicture(NULL, 0, 0);
            PortIgorPageText(w.inLevel ? "There is no map of this place." : "There is no map here: no level runs.");
            sM.showsText = true;
            sM.drawn = 0;
        }
        return;
    }
    u64 h = 0xCBF29CE484222325ull;
    h = Mix(h, (u64)n);
    for (int i = 0; i < n; i++) { h = Mix(h, (u32)nodes[i].id); h = MixF(h, nodes[i].pos[0]); h = MixF(h, nodes[i].pos[1]); }
    h = MixF(MixF(MixF(h, w.pos[0]), w.pos[1]), w.heading);
    h = MixF(MixF(MixF(h, sM.zoom), sM.panX), sM.panY);
    h = Mix(Mix(h, sM.follow), w.hasPlayer);
    for (const char* c = w.level; *c; c++) h = Mix(h, (u8)*c);
    {
        PortTerrain t;
        h = Mix(h, TerrainStyle() && PortTerrainGet(w.level, &t) ? t.serial : 0);   // the picture came (or changed)
    }
    if (!force && h == sM.drawn && !sM.showsText) return;
    if (!Gdi()) return;
    if (sM.showsText) { PortIgorPageText(NULL); sM.showsText = false; }
    Draw(w, nodes, n);
    PortIgorPagePicture(sM.out.data(), kW, kH);
    sM.drawn = h;
}

void MapOpen(const PortIgorButtonDef* b) {
    sM.open = true;
    sM.zoom = 1;
    sM.panX = sM.panY = 0;
    sM.follow = false;
    sM.rotate = (f32)atof(b->Opt("rotate", "0").c_str());
    const f32 z = (f32)atof(b->Opt("zoom", "1").c_str());
    if (z >= kZoomMin && z <= kZoomMax) sM.zoom = z;
    sM.follow = b->Opt("follow") == "1";
    sM.showsText = false;
    sM.drawn = 0;
    Refresh(true);
    PortLog("I.G.O.R. map: opened (zoom %.2f, rotate %.0f)", sM.zoom, sM.rotate);
}

void MapClose(const PortIgorButtonDef*) {
    sM.open = false;
    GdiFree();
}

u32 MapUpdate(const PortIgorButtonDef*, const PortIgorInput* in) {
    const u32 took = PORT_W_LEFT | PORT_W_RIGHT | PORT_W_UP | PORT_W_DOWN | PORT_W_1 | PORT_W_2 | PORT_W_PLUS;
    if (in->pressed & PORT_W_1) sM.zoom = std::max(kZoomMin, sM.zoom / kZoomStep);
    if (in->pressed & PORT_W_2) sM.zoom = std::min(kZoomMax, sM.zoom * kZoomStep);
    if (in->pressed & PORT_W_PLUS) { sM.follow = true; sM.panX = sM.panY = 0; }
    f32 mr = 0, mu = 0;                       // the view's move, in the picture's axes
    if (in->held & PORT_W_LEFT) mr -= 1;
    if (in->held & PORT_W_RIGHT) mr += 1;
    if (in->held & PORT_W_UP) mu += 1;
    if (in->held & PORT_W_DOWN) mu -= 1;
    if (mr || mu) {
        // A pixel's worth of game units: recomputed by Draw from the fit; use the last drawn scale's estimate.
        PortWorldView w;
        memset(&w, 0, sizeof(w));
        PortWorldGet(&w);
        static PortMapNode nodes[kMaxNodes];
        const int n = PortWorldMap(nodes, kMaxNodes);
        f32 minX = 1e30f, maxX = -1e30f, minY = 1e30f, maxY = -1e30f;
        for (int i = 0; i < n; i++) {
            minX = std::min(minX, nodes[i].pos[0]); maxX = std::max(maxX, nodes[i].pos[0]);
            minY = std::min(minY, nodes[i].pos[1]); maxY = std::max(maxY, nodes[i].pos[1]);
        }
        const f32 span = n > 0 ? std::max(std::max(maxX - minX, maxY - minY), 1.0f) : 100.0f;
        const f32 units = kPanSpeed * span / (kH * sM.zoom);
        const f32 rr = sM.rotate * 3.14159265f / 180.0f;
        sM.panX += (mr * cosf(rr) + mu * sinf(rr)) * units;
        sM.panY += (-mr * sinf(rr) + mu * cosf(rr)) * units;
    }
    Refresh(false);
    return took;
}

const PortIgorScreenKind kMap = {"map", MapOpen, MapClose, MapUpdate};

}  // namespace

void PortIgorRegisterMapKind(void) { PortIgorRegisterKind(&kMap); }
