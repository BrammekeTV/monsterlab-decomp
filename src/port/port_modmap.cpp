// PC port: the minimap a mod switches on with minimap.json (include/port/port_modmap.h, docs/modding.md, "A minimap").
//
// Drawn as an overlay (PortGxAddOverlay) at each copy of a finished frame to the display, in the game's 640 x 480
// screen with registers of its own (PortDraw2D), as one UI group: in 16:9 the HUD's edge snapping keeps it in its
// corner of the wide picture. What it shows comes from the level's own data (PortWorldMap): the map graph the player
// walks along with the D-pad, its special points (challenges, stops, exits, the landing point) and the player as an
// arrow (PortWorldGet). Only while the player walks the map (PortWorldView::exploring): not in battles, challenges,
// conversations, menus, the castle (no map graph) or loading. Nothing of the game is changed.
#ifdef _WIN32
#include <algorithm>
#include <chrono>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/port.h"
#include "port/port_gx.h"
#include "port/port_json.h"
#include "port/port_modapi.h"
#include "port/port_modmap.h"
#include "port/port_mods.h"

namespace {

PortMapStyle sStyle;
bool sHave, sRead, sAdded;

// ------------------------------------------------------------------ minimap.json
bool Real(Reader& r, f32* out) {
    r.Space();
    char* end = NULL;
    const double v = strtod(r.p, &end);
    if (end == r.p || !(v > -1e7 && v < 1e7)) { r.Fail("a number expected"); return false; }
    r.p = end;
    *out = (f32)v;
    return true;
}
bool Bool(Reader& r, bool* out) {
    r.Space();
    if (!strncmp(r.p, "true", 4)) { r.p += 4; *out = true; return true; }
    if (!strncmp(r.p, "false", 5)) { r.p += 5; *out = false; return true; }
    r.Fail("true or false expected");
    return false;
}
template <class F> bool Object(Reader& r, F field) {
    if (!r.Expect('{')) return false;
    if (r.Eat('}')) return true;
    do {
        std::string k;
        if (!r.Str(&k) || !r.Expect(':')) return false;
        field(k);
    } while (r.err.empty() && r.Eat(','));
    return r.err.empty() && r.Expect('}');
}
bool Colour(Reader& r, u8* out) {
    std::string v;
    if (!r.Str(&v)) return false;
    const bool ok = v.size() >= 7 && v[0] == '#' && (v.size() == 7 || v.size() == 9) &&
                    strspn(v.c_str() + 1, "0123456789abcdefABCDEF") == v.size() - 1;
    if (!ok) { r.Fail("a colour \"#RRGGBB\" or \"#RRGGBBAA\" expected"); return false; }
    const u32 x = (u32)strtoul(v.c_str() + 1, NULL, 16);
    if (v.size() == 7) { out[0] = (u8)(x >> 16); out[1] = (u8)(x >> 8); out[2] = (u8)x; out[3] = 255; }
    else { out[0] = (u8)(x >> 24); out[1] = (u8)(x >> 16); out[2] = (u8)(x >> 8); out[3] = (u8)x; }
    return true;
}
// A number in [lo, hi].
bool Range(Reader& r, f32* out, f32 lo, f32 hi, const char* what) {
    if (!Real(r, out)) return false;
    if (*out < lo || *out > hi) { r.Fail(what); return false; }
    return true;
}
void Unknown(Reader& r, const std::string& k) {
    const std::string m = "unknown key \"" + k + "\"";
    r.Fail(m.c_str());
}

}  // namespace

bool PortMapParse(const char* text, const char* mod, PortMapStyle* out, std::string* error) {
    PortMapStyle s;
    s.mod = mod;
    Reader r{text, text, ""};
    bool sawFormat = false;
    Object(r, [&](const std::string& k) {
        if (k == "format") {
            f32 v; if (!Real(r, &v)) return;
            if (v != 1) { r.Fail("\"format\": 1 is the only format"); return; }
            sawFormat = true;
        } else if (k == "corner") {
            std::string v; if (!r.Str(&v)) return;
            int c = 0;
            for (int i = PORT_MINIMAP_TOP_LEFT; i < PORT_MINIMAP_CORNER_COUNT; i++) if (v == kPortMinimapCornerNames[i]) c = i;
            if (!c) { r.Fail("\"corner\": top-left, top-right, bottom-left or bottom-right"); return; }
            s.corner = c;
        } else if (k == "size") Range(r, &s.size, 64, 200, "\"size\": 64 to 200 pixels of the 640 x 480 screen");
        else if (k == "margin") Range(r, &s.margin, 0, 60, "\"margin\": 0 to 60");
        else if (k == "view") {
            std::string v; if (!r.Str(&v)) return;
            if (v != "follow" && v != "fit") { r.Fail("\"view\": \"follow\" or \"fit\""); return; }
            s.fit = v == "fit";
        } else if (k == "range") Range(r, &s.range, 2, 500, "\"range\": 2 to 500 game units");
        else if (k == "rotate") Range(r, &s.rotate, -360, 360, "\"rotate\": -360 to 360 degrees");
        else if (k == "turn") Bool(r, &s.turn);
        else if (k == "opacity") Range(r, &s.opacity, 0, 1, "\"opacity\": 0 to 1");
        else if (k == "path_width") Range(r, &s.pathWidth, 0.5f, 8, "\"path_width\": 0.5 to 8");
        else if (k == "node_size") Range(r, &s.nodeSize, 0, 12, "\"node_size\": 0 to 12");
        else if (k == "player_size") Range(r, &s.playerSize, 2, 24, "\"player_size\": 2 to 24");
        else if (k == "border_width") Range(r, &s.borderWidth, 0, 8, "\"border_width\": 0 to 8");
        else if (k == "colors") {
            Object(r, [&](const std::string& c) {
                u8* dst = c == "panel" ? s.panel : c == "border" ? s.border : c == "path" ? s.path : c == "node" ? s.node :
                          c == "challenge" ? s.challenge : c == "stop" ? s.stop : c == "exit" ? s.exit : c == "landing" ? s.landing :
                          c == "player" ? s.player : c == "outline" ? s.outline : NULL;
                if (!dst) { Unknown(r, c); return; }
                Colour(r, dst);
            });
        } else if (k == "terrain") {
            PortMapTerrain& t = s.terrain;
            Object(r, [&](const std::string& tk) {
                if (tk == "show") Bool(r, &t.show);
                else if (tk == "zoom") Range(r, &t.zoom, 0.5f, 16, "\"zoom\": 0.5 to 16 pixels per game unit");
                else if (tk == "size") Range(r, &t.size, 64, 1024, "\"size\": 64 to 1024 pixels");
                else if (tk == "margin") Range(r, &t.margin, 0, 500, "\"margin\": 0 to 500 game units");
                else if (tk == "ceiling") Range(r, &t.ceiling, 0, 1000, "\"ceiling\": 0 to 1000 game units");
                else if (tk == "opacity") Range(r, &t.opacity, 0, 1, "\"opacity\": 0 to 1");
                else if (tk == "brightness") Range(r, &t.brightness, 0.25f, 3, "\"brightness\": 0.25 to 3");
                else Unknown(r, tk);
            });
        } else if (k == "fog") {
            PortMapFog& f = s.fog;
            Object(r, [&](const std::string& fk) {
                if (fk == "show") Bool(r, &f.show);
                else if (fk == "clear") Range(r, &f.clear, 0, 100, "\"clear\": 0 to 100 game units");
                else if (fk == "full") Range(r, &f.full, 0, 200, "\"full\": 0 to 200 game units");
                else if (fk == "opacity") Range(r, &f.opacity, 0, 1, "\"opacity\": 0 to 1");
                else if (fk == "drift") Range(r, &f.drift, 0, 10, "\"drift\": 0 to 10");
                else if (fk == "color") Colour(r, f.color);
                else Unknown(r, fk);
            });
            if (r.err.empty() && s.fog.full <= s.fog.clear) r.Fail("\"fog\": \"full\" must be more than \"clear\"");
        } else if (k == "levels") {
            Object(r, [&](const std::string& name) {
                PortMapLevel l;
                l.level = name;
                Object(r, [&](const std::string& lk) {
                    if (lk == "hide") Bool(r, &l.hide);
                    else if (lk == "range") Range(r, &l.range, 2, 500, "\"range\": 2 to 500 game units");
                    else if (lk == "rotate") Range(r, &l.rotate, -360, 360, "\"rotate\": -360 to 360 degrees");
                    else Unknown(r, lk);
                });
                if (r.err.empty()) s.levels.push_back(l);
            });
        } else if (k == "name" || k == "comment") {
            std::string v; r.Str(&v);
        } else Unknown(r, k);
    });
    r.Space();
    if (r.err.empty() && *r.p) r.Fail("text after the end of the object");
    if (r.err.empty() && !sawFormat) r.Fail("\"format\": 1 is missing");
    if (!r.err.empty()) { *error = r.err; return false; }
    *out = s;
    return true;
}

namespace {

void Read(void) {
    sRead = true;
    sHave = false;
    if (gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {                       // a later mod's wins
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string path = std::string(PortModsDir()) + "\\" + m->name + "\\minimap.json";
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) continue;
        std::string text, error;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (1u << 20)) text.append(buf, n);
        fclose(f);
        PortMapStyle s;
        if (!PortMapParse(text.c_str(), m->name, &s, &error)) {
            PortLog("mods: %s: %s: %s; the file is ignored", m->name, path.c_str(), error.c_str());
            continue;
        }
        sStyle = s;
        sHave = true;
        PortLog("mods: %s: a minimap (%s, %.0f pixels, %s)", m->name, kPortMinimapCornerNames[s.corner], s.size, s.fit ? "fit" : "follow");
    }
}

// ------------------------------------------------------------------ drawing
std::vector<PortVert2D> sTris;
f32 sOpacity;          // fades in and out over a few frames
f32 sBox[4];           // the inside of the square: x0, y0, x1, y1 (screen)

void Tri(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy, const u8* c) {
    u8 rgba[4] = {c[0], c[1], c[2], (u8)(c[3] * sOpacity)};
    PortVert2D v[3] = {{ax, ay, {0}}, {bx, by, {0}}, {cx, cy, {0}}};
    for (auto& x : v) memcpy(x.rgba, rgba, 4);
    sTris.insert(sTris.end(), v, v + 3);
}
void Rect(f32 x0, f32 y0, f32 x1, f32 y1, const u8* c) {
    Tri(x0, y0, x1, y0, x1, y1, c);
    Tri(x0, y0, x1, y1, x0, y1, c);
}
// A line `w` wide, its ends cut to the square (Liang-Barsky).
void Line(f32 ax, f32 ay, f32 bx, f32 by, f32 w, const u8* c) {
    f32 t0 = 0, t1 = 1;
    const f32 dx = bx - ax, dy = by - ay;
    const f32 p[4] = {-dx, dx, -dy, dy}, q[4] = {ax - sBox[0], sBox[2] - ax, ay - sBox[1], sBox[3] - ay};
    for (int i = 0; i < 4; i++) {
        if (p[i] == 0) { if (q[i] < 0) return; continue; }
        const f32 t = q[i] / p[i];
        if (p[i] < 0) { if (t > t1) return; if (t > t0) t0 = t; }
        else { if (t < t0) return; if (t < t1) t1 = t; }
    }
    const f32 x0 = ax + t0 * dx, y0 = ay + t0 * dy, x1 = ax + t1 * dx, y1 = ay + t1 * dy;
    const f32 len = sqrtf(dx * dx + dy * dy);
    if (len < 1e-4f) return;
    const f32 nx = -dy / len * w * 0.5f, ny = dx / len * w * 0.5f;
    Tri(x0 + nx, y0 + ny, x1 + nx, y1 + ny, x1 - nx, y1 - ny, c);
    Tri(x0 + nx, y0 + ny, x1 - nx, y1 - ny, x0 - nx, y0 - ny, c);
}
bool Inside(f32 x, f32 y, f32 r) { return x - r >= sBox[0] && x + r <= sBox[2] && y - r >= sBox[1] && y + r <= sBox[3]; }
void Diamond(f32 x, f32 y, f32 r, const u8* c) {
    if (!Inside(x, y, r)) return;
    Tri(x, y - r, x + r, y, x, y + r, c);
    Tri(x, y - r, x, y + r, x - r, y, c);
}
void Square(f32 x, f32 y, f32 r, const u8* c) { if (Inside(x, y, r)) Rect(x - r, y - r, x + r, y + r, c); }

const PortMapLevel* LevelOf(const char* level) {
    for (size_t i = sStyle.levels.size(); i-- > 0;) if (sStyle.levels[i].level == level) return &sStyle.levels[i];
    return NULL;
}

PortMapNode sNodes[1024];

void Log(const PortWorldView& v, int nodes) {
    static int on = -1;
    if (on < 0) on = getenv("PORT_MINIMAP_LOG") != NULL;
    if (!on) return;
    static char last[96];
    static f32 px, py;
    char now[96];
    snprintf(now, sizeof(now), "%s %s %s", v.exploring ? "shown" : "hidden", v.why, v.level);
    if (strcmp(now, last)) { snprintf(last, sizeof(last), "%s", now); PortLog("minimap: frame %d: %s", PortFrameCount(), now); }
    // The way the player walks against the heading the rotation gives (they agree while walking).
    const f32 dx = v.pos[0] - px, dy = v.pos[1] - py;
    if (v.hasPlayer && dx * dx + dy * dy > 0.0004f && dx * dx + dy * dy < 4.0f && PortFrameCount() % 10 == 0)
        PortLog("minimap: frame %d: at %.2f %.2f %.2f node %d (%d nodes), heading %.0f, walking %.0f", PortFrameCount(), v.pos[0], v.pos[1], v.pos[2],
                v.node, nodes, v.heading * 57.29578f, atan2f(dx, dy) * 57.29578f);
    px = v.pos[0]; py = v.pos[1];
}

void Draw(const PortGx* g, void*) {
    if (!sHave) return;
    PortWorldView v;
    PortWorldGet(&v);                                              // also when hidden: it follows the level changes
    const PortMapLevel* lv = v.exploring ? LevelOf(v.level) : NULL;
    const bool show = v.exploring && !(lv && lv->hide) && !gPortSettings.noMinimap;
    int n = show ? PortWorldMap(sNodes, 1024) : 0;
    Log(v, n);
    sOpacity += show && n > 0 ? 0.125f : -0.125f;                 // eight frames in and out
    if (sOpacity <= 0) { sOpacity = 0; return; }
    if (sOpacity > 1) sOpacity = 1;
    if (!show || n <= 0) return;
    const PortMapStyle& s = sStyle;
    const f32 op = sOpacity;
    sOpacity *= s.opacity;

    static const f32 kSizes[PORT_MINIMAP_SIZE_COUNT] = {0, 90, 120, 160};
    const f32 size = gPortSettings.minimapSize > 0 && gPortSettings.minimapSize < PORT_MINIMAP_SIZE_COUNT ? kSizes[gPortSettings.minimapSize] : s.size;
    const int corner = gPortSettings.minimapCorner > 0 && gPortSettings.minimapCorner < PORT_MINIMAP_CORNER_COUNT ? gPortSettings.minimapCorner : s.corner;
    const bool right = corner == PORT_MINIMAP_TOP_RIGHT || corner == PORT_MINIMAP_BOTTOM_RIGHT;
    const bool bottom = corner == PORT_MINIMAP_BOTTOM_LEFT || corner == PORT_MINIMAP_BOTTOM_RIGHT;
    const f32 x0 = right ? 640.0f - s.margin - size : s.margin, y0 = bottom ? 480.0f - s.margin - size : s.margin;
    const f32 bw = s.borderWidth;
    sTris.clear();
    Rect(x0, y0, x0 + size, y0 + size, s.panel);
    if (bw > 0) {                                                  // the frame: four strips around the panel (it may be see-through)
        Rect(x0 - bw, y0 - bw, x0 + size + bw, y0, s.border);
        Rect(x0 - bw, y0 + size, x0 + size + bw, y0 + size + bw, s.border);
        Rect(x0 - bw, y0, x0, y0 + size, s.border);
        Rect(x0 + size, y0, x0 + size + bw, y0 + size, s.border);
    }
    sBox[0] = x0 + 1; sBox[1] = y0 + 1; sBox[2] = x0 + size - 1; sBox[3] = y0 + size - 1;
    const size_t panelTris = sTris.size();

    // The view: the middle (the player, or the middle of the map), the scale and which way is up.
    f32 cx = v.pos[0], cy = v.pos[1], range = lv && lv->range > 0 ? lv->range : s.range;
    if (s.fit) {
        f32 lo[2] = {sNodes[0].pos[0], sNodes[0].pos[1]}, hi[2] = {lo[0], lo[1]};
        for (int i = 1; i < n; i++)
            for (int k = 0; k < 2; k++) { lo[k] = fminf(lo[k], sNodes[i].pos[k]); hi[k] = fmaxf(hi[k], sNodes[i].pos[k]); }
        cx = (lo[0] + hi[0]) * 0.5f; cy = (lo[1] + hi[1]) * 0.5f;
        range = fmaxf(fmaxf(hi[0] - lo[0], hi[1] - lo[1]) * 0.5f * 1.42f + 1.0f, 2.0f);   // any turn of the map fits
    }
    const f32 up = s.turn ? v.heading : (lv && lv->rotate > -999 ? lv->rotate : s.rotate) * 0.01745329f;
    const f32 su = sinf(up), cu = cosf(up);
    const f32 scale = (size * 0.5f - 4.0f) / range, mx = x0 + size * 0.5f, my = y0 + size * 0.5f;
    auto toScreen = [&](f32 wx, f32 wy, f32* sx, f32* sy) {
        const f32 dx = wx - cx, dy = wy - cy;
        *sx = mx + (dx * cu - dy * su) * scale;                    // across: the level's direction right of `up`
        *sy = my - (dx * su + dy * cu) * scale;                    // along `up`, screen y is down
    };
    static f32 sx[1024], sy[1024];
    for (int i = 0; i < n; i++) toScreen(sNodes[i].pos[0], sNodes[i].pos[1], &sx[i], &sy[i]);
    for (int i = 0; i < n; i++)                                    // each path once, through the points the game walks
        for (int e = 0; e < 4; e++) {
            const int j = sNodes[i].next[e];
            if (j <= i) continue;
            f32 pts[16][3];
            const int m = PortWorldMapPath(i, e, pts, 16);
            if (m < 2) { Line(sx[i], sy[i], sx[j], sy[j], s.pathWidth, s.path); continue; }
            f32 ax = sx[i], ay = sy[i];
            for (int k = 1; k < m; k++) {
                f32 bx, by;
                if (k == m - 1) { bx = sx[j]; by = sy[j]; } else toScreen(pts[k][0], pts[k][1], &bx, &by);
                Line(ax, ay, bx, by, s.pathWidth, s.path);
                if (k < m - 1) Square(bx, by, s.pathWidth * 0.5f, s.path);   // a joint without a notch
                ax = bx; ay = by;
            }
        }
    for (int i = 0; i < n; i++) {
        const u32 t = sNodes[i].type;
        const f32 r = s.nodeSize;
        if (r <= 0) break;
        if (t == PORT_NODE_CHALLENGE) Diamond(sx[i], sy[i], r * 1.6f, s.challenge);
        else if (t == PORT_NODE_STOP) Square(sx[i], sy[i], r * 1.1f, s.stop);
        else if (t == PORT_NODE_EXIT) Diamond(sx[i], sy[i], r * 1.6f, s.exit);
        else if (t == PORT_NODE_LANDING) Square(sx[i], sy[i], r * 1.1f, s.landing);
        else Square(sx[i], sy[i], r * 0.5f, s.node);
    }
    // The player: an arrow the way they face, with an outline.
    f32 px, py;
    toScreen(v.pos[0], v.pos[1], &px, &py);
    const f32 a = v.heading - up, fx = sinf(a), fy = -cosf(a);     // screen direction of the heading
    const f32 L = s.playerSize;
    for (int pass = 0; pass < 2; pass++) {
        const f32 k = pass ? L : L + 1.5f;
        const f32 tipx = px + fx * k, tipy = py + fy * k;
        const f32 bx = px - fx * k * 0.6f, by = py - fy * k * 0.6f;
        const f32 wx = -fy * k * 0.62f, wy = fx * k * 0.62f;
        if (!Inside(px, py, 0)) break;
        const u8* c = pass ? s.player : s.outline;
        Tri(tipx, tipy, bx + wx, by + wy, px - fx * k * 0.25f, py - fy * k * 0.25f, c);
        Tri(tipx, tipy, px - fx * k * 0.25f, py - fy * k * 0.25f, bx - wx, by - wy, c);
    }
    sOpacity = op;
    // Panel and frame; the level from above over the panel (its corners as world points: any turn of the map); the rest.
    static PortDraw2D d, di, dt;
    PortDraw2DBegin(&d, g, PortDraw2DGroup(1));
    PortDraw2DTris(&d, sTris.data(), (u32)panelTris);
    PortTerrain t;
    if (s.terrain.show && s.terrain.opacity > 0 && PortTerrainGet(v.level, &t)) {
        const f32 a = sOpacity * s.opacity * s.terrain.opacity;
        const f32 qx[4] = {sBox[0], sBox[2], sBox[2], sBox[0]}, qy[4] = {sBox[1], sBox[1], sBox[3], sBox[3]};
        PortVert2DUV q[4];
        for (int i = 0; i < 4; i++) {
            const f32 A = (qx[i] - mx) / scale, B = (my - qy[i]) / scale;
            const f32 wx = cx + A * cu + B * su, wy = cy - A * su + B * cu;
            q[i].x = qx[i]; q[i].y = qy[i];
            q[i].u = (wx - t.lo[0]) / (t.hi[0] - t.lo[0]);
            q[i].v = (t.hi[1] - wy) / (t.hi[1] - t.lo[1]);
            q[i].rgba[0] = q[i].rgba[1] = q[i].rgba[2] = 255;
            q[i].rgba[3] = (u8)(a * 255.0f + 0.5f);
        }
        const PortVert2DUV tri[6] = {q[0], q[1], q[2], q[0], q[2], q[3]};
        PortDraw2DImageBegin(&di, g, PortDraw2DGroup(1), t.texAddr, t.w, t.h);
        PortDraw2DImageTris(&di, tri, 6);
    }
    // The fog of war over the picture: a grid over the square, each corner's fog at its world point (as the picture's
    // corners above), in the fog's colour; it drifts with the frame count, under the paths and marks.
    if (s.fog.show && s.fog.opacity > 0) {
        static PortDraw2D df;
        static std::vector<PortVert2D> fog;
        const int G = 24;
        static PortVert2D grid[(G + 1) * (G + 1)];
        const f32 time = PortFrameCount() / 60.0f, a = sOpacity * s.opacity * s.fog.opacity * s.fog.color[3];
        bool any = false;
        for (int j = 0; j <= G; j++)
            for (int i = 0; i <= G; i++) {
                PortVert2D& q = grid[j * (G + 1) + i];
                q.x = sBox[0] + (sBox[2] - sBox[0]) * i / G;
                q.y = sBox[1] + (sBox[3] - sBox[1]) * j / G;
                const f32 A = (q.x - mx) / scale, B = (my - q.y) / scale;
                const f32 f = PortModMapFog(cx + A * cu + B * su, cy - A * su + B * cu, time);
                memcpy(q.rgba, s.fog.color, 3);
                q.rgba[3] = (u8)(f * a + 0.5f);
                any = any || q.rgba[3];
            }
        fog.clear();
        for (int j = 0; j < G && any; j++)
            for (int i = 0; i < G; i++) {
                const PortVert2D& p00 = grid[j * (G + 1) + i];
                const PortVert2D& p10 = grid[j * (G + 1) + i + 1];
                const PortVert2D& p01 = grid[(j + 1) * (G + 1) + i];
                const PortVert2D& p11 = grid[(j + 1) * (G + 1) + i + 1];
                if (!(p00.rgba[3] | p10.rgba[3] | p01.rgba[3] | p11.rgba[3])) continue;   // clear: nothing to draw
                fog.push_back(p00); fog.push_back(p10); fog.push_back(p11);
                fog.push_back(p00); fog.push_back(p11); fog.push_back(p01);
            }
        if (!fog.empty()) {
            PortDraw2DBegin(&df, g, PortDraw2DGroup(1));
            PortDraw2DTris(&df, fog.data(), (u32)fog.size());
        }
    }
    if (sTris.size() > panelTris) {
        PortDraw2DBegin(&dt, g, PortDraw2DGroup(1));
        PortDraw2DTris(&dt, sTris.data() + panelTris, (u32)(sTris.size() - panelTris));
    }
}

// Does the picture fit the paths? Every node and every point of a path stands on the ground, so the picture's top
// surface there should be at that point's height. Logged once per picture (test_mod.py checks it): the median height
// difference and how many points are within half a unit, for the nodes and for the paths' points between them.
void CheckTerrain(const char* level, const PortMapNode* nodes, int n) {
    static u32 checked;
    PortTerrain t;
    if (!PortTerrainGet(level, &t) || t.serial == checked) return;
    checked = t.serial;
    std::vector<f32> d[2];
    int miss = 0;
    auto at = [&](int kind, const f32* p) {
        f32 z;
        if (PortTerrainHeight(p[0], p[1], &z)) d[kind].push_back(fabsf(z - p[2])); else miss++;
    };
    for (int i = 0; i < n; i++) {
        at(0, nodes[i].pos);
        for (int e = 0; e < 4; e++) {
            f32 pts[16][3];
            const int m = nodes[i].next[e] > i ? PortWorldMapPath(i, e, pts, 16) : 0;
            for (int k = 1; k + 1 < m; k++) at(1, pts[k]);
        }
    }
    f32 med[2];
    int near[2];
    for (int k = 0; k < 2; k++) {
        std::sort(d[k].begin(), d[k].end());
        med[k] = d[k].empty() ? -1.0f : d[k][d[k].size() / 2];
        near[k] = (int)(std::lower_bound(d[k].begin(), d[k].end(), 0.5f) - d[k].begin());
    }
    PortLog("minimap: terrain fits %s: nodes %d of %zu within 0.5 (median %.2f), path points %d of %zu (median %.2f), %d off the picture",
            level, near[0], d[0].size(), med[0], near[1], d[1].size(), med[1], miss);
}

// ------------------------------------------------------------------ fog of war
// A field over the terrain picture's area, made once per picture: per cell, how far it is to the nearest path (the
// points the game walks through, PortWorldMapPath, and lone nodes), and how much of it the level models (the
// picture's coverage). PortModMapFog makes fog of both, with drifting clouds at its edge.
struct FogField {
    u32 serial = 0;
    int w = 0, h = 0;
    f32 lo[2] = {0, 0}, cell = 1;
    std::vector<f32> dist, cover;
} sFog;

f32 Smooth(f32 a, f32 b, f32 x);
void FogSegment(const f32* a, const f32* b) {
    const f32 dx = b[0] - a[0], dy = b[1] - a[1], len2 = dx * dx + dy * dy;
    // The cells the segment's box touches, a cell around: their exact distance (the sweeps below spread it).
    const int x0 = (int)floorf((fminf(a[0], b[0]) - sFog.lo[0]) / sFog.cell) - 1, x1 = (int)floorf((fmaxf(a[0], b[0]) - sFog.lo[0]) / sFog.cell) + 1;
    const int y0 = (int)floorf((fminf(a[1], b[1]) - sFog.lo[1]) / sFog.cell) - 1, y1 = (int)floorf((fmaxf(a[1], b[1]) - sFog.lo[1]) / sFog.cell) + 1;
    for (int y = std::max(y0, 0); y <= std::min(y1, sFog.h - 1); y++)
        for (int x = std::max(x0, 0); x <= std::min(x1, sFog.w - 1); x++) {
            const f32 px = sFog.lo[0] + (x + 0.5f) * sFog.cell, py = sFog.lo[1] + (y + 0.5f) * sFog.cell;
            f32 t = len2 > 0 ? ((px - a[0]) * dx + (py - a[1]) * dy) / len2 : 0;
            t = t < 0 ? 0 : t > 1 ? 1 : t;
            const f32 ex = a[0] + dx * t - px, ey = a[1] + dy * t - py, d = sqrtf(ex * ex + ey * ey);
            if (d > 1.5f * sFog.cell) continue;                      // only near the line: the sweeps give the rest
            f32& o = sFog.dist[(size_t)y * sFog.w + x];
            if (d < o) o = d;
        }
}

void BuildFog(const char* level, const PortMapNode* nodes, int n) {
    PortTerrain t;
    if (!PortTerrainGet(level, &t) || t.serial == sFog.serial) return;
    sFog.serial = t.serial;
    const auto t0 = std::chrono::steady_clock::now();
    const f32 spanX = t.hi[0] - t.lo[0], spanY = t.hi[1] - t.lo[1];
    sFog.cell = std::max(std::max(spanX, spanY) / 192.0f, 0.25f);
    sFog.w = std::max(2, (int)ceilf(spanX / sFog.cell));
    sFog.h = std::max(2, (int)ceilf(spanY / sFog.cell));
    sFog.lo[0] = t.lo[0]; sFog.lo[1] = t.lo[1];
    const size_t cells = (size_t)sFog.w * sFog.h;
    sFog.dist.assign(cells, 1e9f);
    sFog.cover.assign(cells, 0.0f);
    for (int i = 0; i < n; i++) {
        FogSegment(nodes[i].pos, nodes[i].pos);
        for (int e = 0; e < 4; e++) {
            if (nodes[i].next[e] <= i) continue;
            f32 pts[16][3];
            int m = PortWorldMapPath(i, e, pts, 16);
            if (m < 2) {
                m = 2;
                memcpy(pts[0], nodes[i].pos, sizeof(pts[0]));
                memcpy(pts[1], nodes[nodes[i].next[e]].pos, sizeof(pts[1]));
            }
            for (int k = 0; k + 1 < m; k++) FogSegment(pts[k], pts[k + 1]);
        }
    }
    // Two sweeps (a chamfer distance: a step across costs a cell, a diagonal one 1.414 cells).
    const f32 c1 = sFog.cell, c2 = sFog.cell * 1.41421f;
    std::vector<f32>& d = sFog.dist;
    const int W = sFog.w, H = sFog.h;
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            f32& o = d[(size_t)y * W + x];
            if (x > 0) o = fminf(o, d[(size_t)y * W + x - 1] + c1);
            if (y > 0) {
                o = fminf(o, d[(size_t)(y - 1) * W + x] + c1);
                if (x > 0) o = fminf(o, d[(size_t)(y - 1) * W + x - 1] + c2);
                if (x + 1 < W) o = fminf(o, d[(size_t)(y - 1) * W + x + 1] + c2);
            }
        }
    for (int y = H - 1; y >= 0; y--)
        for (int x = W - 1; x >= 0; x--) {
            f32& o = d[(size_t)y * W + x];
            if (x + 1 < W) o = fminf(o, d[(size_t)y * W + x + 1] + c1);
            if (y + 1 < H) {
                o = fminf(o, d[(size_t)(y + 1) * W + x] + c1);
                if (x + 1 < W) o = fminf(o, d[(size_t)(y + 1) * W + x + 1] + c2);
                if (x > 0) o = fminf(o, d[(size_t)(y + 1) * W + x - 1] + c2);
            }
        }
    // What the level models: the picture's coverage (its alpha), the most of the pixels in the cell.
    for (int y = 0; y < H; y++)
        for (int x = 0; x < W; x++) {
            const f32 wx0 = sFog.lo[0] + x * sFog.cell, wy0 = sFog.lo[1] + y * sFog.cell;
            const int px0 = (int)floorf((wx0 - t.lo[0]) / spanX * t.w), px1 = (int)floorf((wx0 + sFog.cell - t.lo[0]) / spanX * t.w);
            const int py0 = (int)floorf((t.hi[1] - wy0 - sFog.cell) / spanY * t.h), py1 = (int)floorf((t.hi[1] - wy0) / spanY * t.h);
            u32 a = 0;
            for (int py = std::max(py0, 0); py <= std::min(py1, (int)t.h - 1); py++)
                for (int px = std::max(px0, 0); px <= std::min(px1, (int)t.w - 1); px++) a = std::max(a, t.rgba[(size_t)py * t.w + px] >> 24);
            sFog.cover[(size_t)y * W + x] = a / 255.0f;
        }
    int clear = 0, thick = 0;                                     // without the clouds
    const PortMapFog& f = sStyle.fog;
    for (size_t i = 0; i < cells; i++) {
        const f32 v = fmaxf(Smooth(f.clear, f.full, sFog.dist[i]), Smooth(0.9f, 0.1f, sFog.cover[i]));
        clear += v < 0.05f;
        thick += v > 0.6f;
    }
    PortLog("minimap: fog of war for %s: %d x %d cells of %.2f units, %d%% clear, %d%% thick, in %.1f ms", level, W, H, sFog.cell,
            (int)(100.0 * clear / cells), (int)(100.0 * thick / cells),
            std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count());
}

f32 Smooth(f32 a, f32 b, f32 x) {
    f32 t = (x - a) / (b - a);
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return t * t * (3 - 2 * t);
}
// Value noise, 0..1: smooth between random values at whole coordinates.
f32 Hash(int x, int y) {
    u32 h = (u32)x * 374761393u + (u32)y * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0f;
}
f32 Noise(f32 x, f32 y) {
    const f32 fx = floorf(x), fy = floorf(y);
    const int ix = (int)fx, iy = (int)fy;
    const f32 ax = Smooth(0, 1, x - fx), ay = Smooth(0, 1, y - fy);
    const f32 a = Hash(ix, iy) + (Hash(ix + 1, iy) - Hash(ix, iy)) * ax;
    const f32 b = Hash(ix, iy + 1) + (Hash(ix + 1, iy + 1) - Hash(ix, iy + 1)) * ax;
    return a + (b - a) * ay;
}

// The level from above: asked for when a level with a map graph runs (again when its graph's box changes, which is a
// new area), a few times a second; the picture is drawn once on a worker thread and kept (port_modterrain.cpp).
void AskTerrain(void) {
    const PortMapTerrain& t = sStyle.terrain;
    static int tick;
    static char last[48];
    PortWorldView v;
    PortWorldGet(&v);
    if (!v.inLevel || !v.level[0]) { last[0] = 0; return; }
    if (!strcmp(last, v.level) && ++tick < 30) return;
    tick = 0;
    snprintf(last, sizeof(last), "%s", v.level);
    static PortMapNode nodes[1024];
    const int n = PortWorldMap(nodes, 1024);
    if (n <= 0) return;
    PortTerrainAsk ask = {};
    snprintf(ask.level, sizeof(ask.level), "%s", v.level);
    ask.lo[0] = ask.hi[0] = nodes[0].pos[0]; ask.lo[1] = ask.hi[1] = nodes[0].pos[1]; ask.top = nodes[0].pos[2];
    for (int i = 1; i < n; i++) {
        for (int k = 0; k < 2; k++) { ask.lo[k] = fminf(ask.lo[k], nodes[i].pos[k]); ask.hi[k] = fmaxf(ask.hi[k], nodes[i].pos[k]); }
        ask.top = fmaxf(ask.top, nodes[i].pos[2]);
    }
    // (a level without a real map, such as empty_level, can give nodes far apart: no picture then)
    if (!(ask.hi[0] - ask.lo[0] < 4000 && ask.hi[1] - ask.lo[1] < 4000 && ask.top > -1e5f && ask.top < 1e5f)) return;
    // Around the graph: the margin, and at least what the minimap shows around a node at the edge.
    const f32 around = fmaxf(t.margin, sStyle.range * 1.42f + 2);
    for (int k = 0; k < 2; k++) { ask.lo[k] = floorf(ask.lo[k] - around); ask.hi[k] = ceilf(ask.hi[k] + around); }
    ask.ceiling = t.ceiling;
    ask.zoom = t.zoom;
    ask.maxSize = (u32)t.size;
    ask.brightness = t.brightness;
    PortTerrainRequest(&ask);
    CheckTerrain(v.level, nodes, n);
    if (sStyle.fog.show) BuildFog(v.level, nodes, n);
}

}  // namespace

void PortModMapFrame(void) {
    if (!sRead) Read();
    if (sHave && !sAdded) sAdded = PortGxAddOverlay(Draw, NULL) != FALSE;
    else if (!sHave && sAdded) { PortGxRemoveOverlay(Draw, NULL); sAdded = false; }
    if (sHave && sStyle.terrain.show) AskTerrain();
}
void PortModMapReload(void) { sRead = false; PortTerrainForget(); sFog = FogField(); }

f32 PortModMapFog(f32 x, f32 y, f32 time) {
    const PortMapFog& f = sStyle.fog;
    if (!sHave || !f.show || !sFog.serial || sFog.w < 2) return 0;
    // The field, smoothly between cell centres; outside it: thick.
    const f32 gx = (x - sFog.lo[0]) / sFog.cell - 0.5f, gy = (y - sFog.lo[1]) / sFog.cell - 0.5f;
    if (!(gx >= 0 && gy >= 0 && gx < sFog.w - 1 && gy < sFog.h - 1)) return 1;
    const int ix = (int)gx, iy = (int)gy;
    const f32 ax = gx - ix, ay = gy - iy;
    auto at = [&](const std::vector<f32>& v) {
        const size_t i = (size_t)iy * sFog.w + ix;
        const f32 a = v[i] + (v[i + 1] - v[i]) * ax, b = v[i + sFog.w] + (v[i + sFog.w + 1] - v[i + sFog.w]) * ax;
        return a + (b - a) * ay;
    };
    const f32 dist = at(sFog.dist), cover = at(sFog.cover);
    // Clouds: two layers of noise on the world, drifting with time; they move the fog's edge and thin it in places.
    const f32 tt = time * f.drift;
    const f32 n = Noise(x * 0.16f + tt * 0.11f, y * 0.16f + tt * 0.07f) * 0.65f + Noise(x * 0.41f - tt * 0.17f, y * 0.41f + tt * 0.13f) * 0.35f;
    const f32 wobble = (f.full - f.clear) * 0.45f;
    f32 fog = Smooth(f.clear, f.full, dist + (n - 0.5f) * 2 * wobble);
    fog = fmaxf(fog, Smooth(0.9f, 0.1f, cover));                 // nothing modelled there: fog however near
    return fog * (0.6f + 0.4f * n);
}
const char* PortModMapMod(void) { return sHave ? sStyle.mod.c_str() : NULL; }
const PortMapStyle* PortModMapStyle(void) { return sHave ? &sStyle : NULL; }

int PortSelfTestModMap(void) {
    PortMapStyle s;
    std::string error;
    bool ok = PortMapParse("{\"format\": 1, \"corner\": \"bottom-left\", \"size\": 100, \"view\": \"fit\", \"turn\": true,"
                           " \"colors\": {\"panel\": \"#10203080\", \"player\": \"#FF0000\"},"
                           " \"terrain\": {\"show\": false, \"zoom\": 2, \"size\": 256, \"ceiling\": 10},"
                           " \"fog\": {\"clear\": 4, \"full\": 20, \"drift\": 0, \"color\": \"#808080\"},"
                           " \"levels\": {\"village_level\": {\"range\": 30, \"rotate\": 90}, \"castle_hall\": {\"hide\": true}}}", "m", &s, &error);
    ok = ok && s.corner == PORT_MINIMAP_BOTTOM_LEFT && s.size == 100 && s.fit && s.turn && s.panel[3] == 0x80 && s.player[0] == 255 &&
         s.player[3] == 255 && s.levels.size() == 2 && s.levels[0].range == 30 && s.levels[0].rotate == 90 && s.levels[1].hide &&
         !s.terrain.show && s.terrain.zoom == 2 && s.terrain.size == 256 && s.terrain.ceiling == 10 && s.terrain.margin == 30 &&
         s.fog.show && s.fog.clear == 4 && s.fog.full == 20 && s.fog.drift == 0 && s.fog.color[0] == 0x80 && s.fog.opacity > 0.9f;
    PortMapStyle t;
    std::string e2;
    ok = ok && !PortMapParse("{\"format\": 1, \"size\": 900}", "m", &t, &e2) && !PortMapParse("{\"corner\": \"top-left\"}", "m", &t, &e2) &&
         !PortMapParse("{\"format\": 1, \"colour\": {}}", "m", &t, &e2) &&
         !PortMapParse("{\"format\": 1, \"terrain\": {\"zoom\": 40}}", "m", &t, &e2) &&
         !PortMapParse("{\"format\": 1, \"fog\": {\"clear\": 9, \"full\": 5}}", "m", &t, &e2) &&
         !PortMapParse("{\"format\": 1, \"fog\": {\"mist\": 1}}", "m", &t, &e2);
    // A line is cut to the square; one outside it draws nothing.
    sBox[0] = 0; sBox[1] = 0; sBox[2] = 10; sBox[3] = 10;
    sOpacity = 1;
    sTris.clear();
    const u8 c[4] = {1, 2, 3, 4};
    Line(-5, 5, 15, 5, 2, c);
    ok = ok && sTris.size() == 6 && sTris[0].x >= -0.01f && sTris[1].x <= 10.01f;
    sTris.clear();
    Line(20, 20, 30, 30, 2, c);
    ok = ok && sTris.empty();
    sOpacity = 0;
    if (ok) PortLog("selftest modmap: ok (minimap.json read, lines cut to the map)");
    else PortLog("selftest modmap: failed (%s)", error.c_str());
    return ok ? 0 : 1;
}
#endif
