// PC port: buttons and screens of mods in I.G.O.R., the handheld menu (include/port/port_modigor.h, docs/modding.md
// "Adding I.G.O.R. buttons and screens"). No original code.
//
// I.G.O.R. is three screens of shared_ui.sir on the UI's stack: the device's frame, the row of tabs with the power
// button (kTabsScreen) and the page of the tab chosen. Its seven tabs and the power button fill the top of the device,
// so a mod's button goes on the device's left or right border, beside its glass. The buttons and the screens they open
// are I.G.O.R.'s own kinds of widget, copied from its tabs and pages (the copies live in the port's fixed heap, so a
// state keeps them), and the game updates, draws (in the tab row's UI group: at 16:9 they stay with the device),
// picks and animates them like its own:
//   - I.G.O.R.'s tiles are in the device's picture; a tab widget is only the highlight the pointer brings up. A button
//     is a tile of its own (the mod's icon on a dark tile; light green while its screen is open) under a copy of the
//     first tab with the icon on a light tile and no script, both in a group of their own in the tabs' group
//     (kTabsAnchor): the tab's animations bring the highlight up and press it, and A on it opens the button's screen
//     (PortModIgorPressed). A copy of the pointer's tab name shows the button's label;
//   - a screen is a copy of a page screen with copies of a page's banner, title, back arrow and panel, a text and a
//     picture. Opening it pops the page that is shown and pushes the copy; its back arrow or B pops it and pushes the
//     page again, as it was (its section never left). A tab pressed meanwhile does what it always does: its script pops
//     the top screen (the mod's) and pushes its page.
// The vanilla widgets are only read. Without an igor.json in an enabled mod, or with --no-mods, nothing is copied.
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>

#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modigor.h"
#include "port/port_mods.h"

extern "C++" void* gScreenSets;                     // 0x805FB654: the UI's screen sets (+0x7C: the pointer's cursor widget)
extern "C" void PlayGlobalGroupSound_NoLoad(u32 hash);   // the script call I.G.O.R.'s tabs play their sounds with
extern "C" f32 PortUiPickX(u8* obj, f32 x);        // port_gx.cpp: the pointer's x as a widget moved at 16:9 sees it
extern "C" void PortUiGroupRoot(u8* w, BOOL on);    // port_gx.cpp: a widget drawn as a UI group of its own
extern "C" {
void* ScreenSetsCurrent(void* sets);                // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);     // 0x80198E34: a screen of the set by name
s32   UIScreenSet_PushScreen(u8* set, u8* screen);  // 0x80198750
s32   ScreenSet_PopScreen(u8* set);                 // 0x8019892C
void  UISetText(void* el, const char* text, s32 a); // 0x8019EFC8
u8*   PortModTexture(const char* name, const u32* rgba, u32 w, u32 h);   // port_modicon.cpp
}
u32* PortPngRead(const char* path, u32* outW, u32* outH, const char** why);   // port_png.cpp

namespace {

// Widgets of shared_ui.sir (StringHash values; their names are not in the hash dictionary).
const u32 kTabsScreen = 0xDF675773u;    // I.G.O.R.'s row of tabs and its power button
const u32 kTabsAnchor = 0x74C2BD01u;    // the group of the seven tabs, at (82, 60), x scaled by 1.05
const u32 kFirstTab   = 0x77758B5Fu;    // icon_ingredients, the first tab
const u32 kIngPage    = 0xC66383A7u;    // the Ingredients page: its group, banner, title, back arrow and panel
const u32 kIngGroup   = 0xDB8EF219u;    //   the group of its widgets (its animation brings it in to (0, 0) unscaled)
const u32 kIngBanner  = 0x6B811E83u;    //   the banner, 512 x 64 at (320, 150)
const u32 kIngTitle   = 0xBA4BBA9Du;    //   the title on it, at (142, 127)
const u32 kIngBack    = 0x935D4474u;    //   the left arrow, 55 x 55 at (105, 142)
const u32 kIngPanel   = 0x7B1C3E5Bu;    //   the panel, 512 x 260 at (320, 300)
const u32 kQuestPage  = 0xB4433AA7u;    // the Quest page: its quest's description and picture
const u32 kQuestGroup = 0x6E405A9Cu;
const u32 kQuestText  = 0xF2D3886Bu;    //   the description, size 20
const u32 kQuestPic   = 0xF8F73943u;    //   the quest giver's picture, 133 x 131, placed by its top left corner
const u32 kCursorText = 0x683CBB0Du;    // the text by the pointer that names the tab under it (the cursor widget's)
const u32 kHashBase   = 0x4D4F4400u;    // the copies' names: 'M' 'O' 'D' and a number

// The buttons: in the tabs' group (at (82, 60), x scaled by 1.05), centred on the borders (x 9..59 and 589..639 on
// the screen), from y 136 down, five a side. Each is a tab's copy at the tab's own place and size in a group of its
// own that makes it 46 wide: the tab's animations set place and size as they are for the tab.
const int kPerSide = 5;
const f32 kColX[2] = {(34 - 82) / 1.05f, (614 - 82) / 1.05f};
const f32 kRowY = 161 - 60, kRowStep = 58, kTileScale = 46.0f / 64;
// The screen (UI pixels: a page's group is where it starts, at (0, 0) unscaled).
const f32 kPanelX = 320, kPanelY = 301, kPanelW = 667, kPanelH = 266;   // the panel's frame is 3/4 of its picture: x 70..570
const f32 kBodyX = 76, kBodyY = 180, kBodyW = 488, kBodyH = 244;   // inside it
const f32 kTextX = 92, kTextY = 186, kTextWrap = 456;

const int kMaxTiles = 2 * kPerSide;
const u32 kImageSize = 0x2A0, kTextSize = 0x200, kScreenSize = 0x160;   // UIImage 0x294, UIText 0x1F4, screens/groups 0x154
const int kMaxPara = 12;                    // the body's paragraphs: a text each (the game makes line breaks spaces)
const f32 kLineH = 20, kParaGap = 8;        // a line of the body's text (size 20), and between paragraphs
struct TextMem { char src[0x400]; char buf[0x400]; u32 colours[0x400]; u8 page[0x200]; };
// Everything the game may point at, in the port's fixed heap (a state holds it whole).
struct Pool {
    u8 tile[kMaxTiles][kImageSize];             // a tab's copy: the highlight under the pointer (the tab's animations)
    u8 base[kMaxTiles][kImageSize];             // the button itself (I.G.O.R.'s own tiles are in the device's picture)
    u8 tileGroup[kMaxTiles][kScreenSize];
    u8 label[kTextSize];                        // the name by the pointer
    TextMem labelText;
    u8 screen[kScreenSize], group[kScreenSize];
    u8 banner[kImageSize], back[kImageSize], panel[kImageSize], picture[kImageSize];
    u8 title[kTextSize], body[kMaxPara][kTextSize];
    TextMem titleText, bodyText[kMaxPara];
    u8* named[6 + kMaxPara];        // the screen's list of its widgets (+0x140)
    u8* drawList[512];              // a longer draw list for a set whose own is too short
};
Pool* sPool;                    // a state is loaded in a new process, before any of this runs: a plain static will do

std::vector<PortIgorButtonDef>* sButtons;
bool sRead;
std::vector<const PortIgorScreenKind*>& Kinds() {
    static std::vector<const PortIgorScreenKind*>* k = new std::vector<const PortIgorScreenKind*>;
    return *k;
}

struct State {
    u8* set = NULL;             // the set the copies were made for
    BOOL page = FALSE;          // the screen's copies are made
    int open = -1;              // the button whose screen is open
    u8* under = NULL;           // the page it took the place of
    int pendingOpen = -1;       // A on a button: its screen opens at the next KPADRead (not while the UI walks its stack)
    BOOL pendingBack = FALSE;   // A on the back arrow
    int scroll = 0;             // "text": the first line shown
    int soundOver = -1;         // what the pointer was on last frame (a button, kMaxTiles: the back arrow; -1: neither)
    int labelOf = -1;           // the button the label names (-1: hidden)
    u8* look[kMaxTiles][3] = {};    // each button's textures (TileTexture)
    u8* anchor = NULL;          // the tabs' group the buttons are in
    u32 picW = 0, picH = 0;
} sS;

bool Real(Reader& r, f32* out) {
    r.Space();
    char* end = NULL;
    const double v = strtod(r.p, &end);
    if (end == r.p || !(v > -1e7 && v < 1e7)) { r.Fail("a number expected"); return false; }
    r.p = end;
    *out = (f32)v;
    return true;
}
// A string, number or true/false as text (the options of a screen).
bool Scalar(Reader& r, std::string* out) {
    r.Space();
    if (*r.p == '"') return r.Str(out);
    if (!strncmp(r.p, "true", 4)) { r.p += 4; *out = "1"; return true; }
    if (!strncmp(r.p, "false", 5)) { r.p += 5; *out = "0"; return true; }
    const char* s = r.p;
    f32 v;
    if (!Real(r, &v)) return false;
    out->assign(s, r.p);
    return true;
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
template <class F> bool Array(Reader& r, F element) {
    if (!r.Expect('[')) return false;
    if (r.Eat(']')) return true;
    do element(); while (r.err.empty() && r.Eat(','));
    return r.err.empty() && r.Expect(']');
}
bool GoodId(const std::string& s) {
    if (s.empty() || s.size() > 40) return false;
    for (char c : s) if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
    return true;
}
bool GoodPath(const std::string& s) {        // inside the mod's folder
    return !s.empty() && s.find("..") == std::string::npos && s[0] != '/' && s[0] != '\\' && s.find(':') == std::string::npos;
}

const PortIgorScreenKind* Kind(const std::string& name) {
    for (const PortIgorScreenKind* k : Kinds()) if (name == k->name) return k;
    return NULL;
}

void Read(void) {
    if (!sButtons) sButtons = new std::vector<PortIgorButtonDef>;
    sButtons->clear();
    sRead = true;
    if (gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string path = std::string(PortModsDir()) + "\\" + m->name + "\\igor.json";
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) continue;
        std::string text;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0) text.append(buf, n);
        fclose(f);
        std::string err;
        std::vector<PortIgorButtonDef> got;
        if (!PortIgorParse(text.c_str(), m->name, &got, &err)) { PortLog("mod %s: igor.json: %s", m->name, err.c_str()); continue; }
        for (PortIgorButtonDef& b : got) {
            b.modDir = std::string(PortModsDir()) + "\\" + m->name;
            PortLog("mod %s: I.G.O.R. button \"%s\" (%s screen)", m->name, b.label.c_str(), b.kind.c_str());
            sButtons->push_back(b);
        }
    }
    std::stable_sort(sButtons->begin(), sButtons->end(), [](const PortIgorButtonDef& a, const PortIgorButtonDef& b) { return a.order < b.order; });
    // Each button's place in its column; a full column leaves the rest out.
    int used[2] = {0, 0};
    for (size_t i = 0; i < sButtons->size();) {
        PortIgorButtonDef& b = (*sButtons)[i];
        const int side = b.side == "right" ? 1 : 0;
        if (used[side] >= kPerSide) {
            PortLog("I.G.O.R.: no room for \"%s\" of mod %s: the %s column holds %d buttons", b.label.c_str(), b.mod.c_str(), side ? "right" : "left", kPerSide);
            sButtons->erase(sButtons->begin() + i);
            continue;
        }
        b.slot = side * kPerSide + used[side]++;
        i++;
    }
}


// ---- the copies ----

u8* FindChild(u8* w, u32 hash, int depth = 0) {
    for (u8* c = *(u8**)(w + 0x120); c; c = *(u8**)(c + 0x124)) {
        if (*(u32*)c == hash) return c;
        if (depth < 4)
            if (u8* f = FindChild(c, hash, depth + 1)) return f;
    }
    return NULL;
}
BOOL Mine(const u8* w) { return w && (*(u32*)w & 0xFFFFFF00u) == kHashBase; }

f32& F(u8* w, u32 off) { return *(f32*)(w + off); }

// A copy of `src` named kHashBase + n under `parent` (appended to its children): the animations and sounds it has
// by event stay (they are the template's, only read); its scripts, its animation player, its action words and its
// own children do not.
u8* Copy(u8* dst, u8* src, u32 size, u32 n, u8* parent, BOOL anims) {
    memcpy(dst, src, size);
    *(u32*)dst = kHashBase + n;
    *(void**)(dst + 0x04) = NULL;                   // scripts by event
    if (!anims) *(void**)(dst + 0x08) = *(void**)(dst + 0x0C) = NULL;
    *(void**)(dst + 0x10) = NULL;                   // animation player
    *(u32*)(dst + 0xA8) = *(u32*)(dst + 0xB0) = 0;  // action words
    *(void**)(dst + 0xBC) = NULL;                   // activation grid
    *(void**)(dst + 0x120) = *(void**)(dst + 0x124) = *(void**)(dst + 0x130) = NULL;
    *(u8**)(dst + 0x128) = parent;
    if (parent) {
        u8** link = (u8**)(parent + 0x120);
        while (*link) link = (u8**)(*link + 0x124);
        *link = dst;
    }
    return dst;
}
// Place and size, now and as the start values the game goes back to (+0x14 holds those of +0x68..+0xA4).
void Put(u8* w, f32 x, f32 y, f32 sw = 0, f32 sh = 0) {
    F(w, 0x68) = F(w, 0x14) = x;
    F(w, 0x6C) = F(w, 0x18) = y;
    if (sw) { F(w, 0x74) = F(w, 0x20) = sw; F(w, 0x78) = F(w, 0x24) = sh; }
    *(u32*)(w + 0x64) |= 8;                         // its matrix is made again (UIElement_Update)
}
// A text copy with buffers of its own (UISetText then allocates nothing) and no text id of the game's.
void OwnText(u8* w, TextMem* m) {
    memset(m, 0, sizeof(*m));
    *(void**)(w + 0x140) = NULL;                    // colour runs of the template's text
    *(s32*)(w + 0x144) = 0;
    *(u8*)(w + 0x148) = 0;
    *(s32*)(w + 0x150) = 0;
    *(s32*)(w + 0x168) = sizeof(m->buf);
    *(s32*)(w + 0x16C) = -1;                        // no text id: UIText_Update leaves the text alone
    *(char**)(w + 0x170) = m->buf;
    *(const char**)(w + 0x174) = NULL;
    *(u32**)(w + 0x178) = m->colours;
    *(u8**)(w + 0x1E0) = m->page;
    *(s32*)(w + 0x1E4) = *(s32*)(w + 0x1E8) = 0;
    *(s32*)(w + 0x1EC) = 1;
}
void SetText(u8* w, TextMem* m, const char* text) {
    strncpy(m->src, text, sizeof(m->src) - 1);      // UIText_SubstituteText copies from here again: it stays
    UISetText(w, m->src, 1);
}
void Show(u8* w, BOOL on) {                         // flag 2: drawn (UIScreen_AddDeferredRender), now and as it starts
    for (u32 off : {0x64u, 0x54u}) *(u32*)(w + off) = on ? *(u32*)(w + off) | 2 : *(u32*)(w + off) & ~2u;
}

// RGBA (bytes r, g, b, a) averaged down or repeated up to w x h.
std::vector<u32> Fit(const u32* src, u32 sw, u32 sh, u32 w, u32 h) {
    std::vector<u32> out((size_t)w * h);
    for (u32 y = 0; y < h; y++) {
        const u32 y0 = y * sh / h, y1 = std::max((y + 1) * sh / h, y0 + 1);
        for (u32 x = 0; x < w; x++) {
            const u32 x0 = x * sw / w, x1 = std::max((x + 1) * sw / w, x0 + 1);
            u32 sum[4] = {};
            for (u32 v = y0; v < y1; v++)
                for (u32 u = x0; u < x1; u++)
                    for (int c = 0; c < 4; c++) sum[c] += (src[(size_t)v * sw + u] >> (c * 8)) & 255;
            const u32 n = (y1 - y0) * (x1 - x0);
            for (int c = 0; c < 4; c++) out[(size_t)y * w + x] |= ((sum[c] + n / 2) / n) << (c * 8);
        }
    }
    return out;
}

// A button's textures, 64 x 64: its icon on a tile like I.G.O.R.'s (dark, `look` 0), on a white one for the highlight
// (1: the tab's animation tints it), on a light green one while its screen is open (2, like a chosen tab).
u8* TileTexture(int i, const PortIgorButtonDef& b, int look) {
    const u32 N = 64;
    const u32 face[3] = {0xF0353F3Eu, 0xFFFFFFFFu, 0xFFB4E696u}, rim[3] = {0xFF7E8A86u, 0xFFFFFFFFu, 0xFF8CC478u};   // ABGR words
    std::vector<u32> px((size_t)N * N, 0);
    for (u32 y = 0; y < N; y++)
        for (u32 x = 0; x < N; x++) {
            const int dx = std::min(x, N - 1 - x), dy = std::min(y, N - 1 - y);
            if (dx + dy < 6) continue;                                       // cut corners
            px[(size_t)y * N + x] = dx < 3 || dy < 3 || dx + dy < 9 ? rim[look] : face[look];
        }
    u32 iw = 0, ih = 0;
    const char* why = "";
    u32* icon = b.icon.empty() ? NULL : PortPngRead((b.modDir + "\\" + b.icon).c_str(), &iw, &ih, &why);
    if (icon && iw && ih) {
        const u32 S = 44, o = (N - S) / 2;
        const std::vector<u32> sm = Fit(icon, iw, ih, S, S);
        for (u32 y = 0; y < S; y++)
            for (u32 x = 0; x < S; x++) {
                u32 c = sm[(size_t)y * S + x];
                const u32 a = c >> 24;
                if (look) c = 0xFF2E2620u;                                   // dark on a light tile, as a tab's icon is
                u32& d = px[(size_t)(y + o) * N + x + o];
                u32 r = 0;
                for (int k = 0; k < 3; k++) {
                    const u32 sc = (c >> (k * 8)) & 255, dc = (d >> (k * 8)) & 255;
                    r |= ((sc * a + dc * (255 - a)) / 255) << (k * 8);
                }
                d = r | (std::max(a, d >> 24) << 24);
            }
    } else if (!b.icon.empty() && !look) PortLog("mod %s: I.G.O.R. icon %s: %s", b.mod.c_str(), b.icon.c_str(), why);
    free(icon);
    char name[32];
    snprintf(name, sizeof(name), "modigor_tile%d_%d", i, look);
    return PortModTexture(name, px.data(), N, N);
}

u8* Top(u8* set) { const s32 n = *(s32*)(set + 0x60); return n > 0 ? *(u8**)(set + 0x3C + n * 4) : NULL; }
BOOL OnStack(u8* set, u8* w) {
    for (s32 i = 0; i < *(s32*)(set + 0x60); i++) if (*(u8**)(set + 0x40 + i * 4) == w) return TRUE;
    return FALSE;
}

// The set's draw list holds at least `n` (it is sized for its biggest screen when it is loaded).
void DrawRoom(u8* set, s32 n) {
    if (*(s32*)(set + 0x08) >= n) return;
    if (n > (s32)(sizeof(sPool->drawList) / 4)) return;
    *(s32*)(set + 0x08) = (s32)(sizeof(sPool->drawList) / 4);
    *(u8***)(set + 0x10) = sPool->drawList;
    PortLog("I.G.O.R.: the screen set's draw list made longer for the mods' widgets");
}
s32 CountTree(u8* w) { s32 n = 0; for (u8* c = *(u8**)(w + 0x120); c; c = *(u8**)(c + 0x124)) n += 1 + CountTree(c); return n; }

// The buttons, put in the tab row when it has none of ours (a set loaded again, a state's, a mods reload).
void AddButtons(u8* set, u8* tabs) {
    u8* anchor = FindChild(tabs, kTabsAnchor);
    u8* tab = anchor ? FindChild(anchor, kFirstTab) : NULL;
    if (!tab) return;
    for (u8** link = (u8**)(anchor + 0x120); *link;) {          // ours from a state, or from before a reload: out
        if (Mine(*link)) *link = *(u8**)(*link + 0x124);
        else link = (u8**)(*link + 0x124);
    }
    if (!sPool) sPool = (Pool*)PortHostAlloc(sizeof(Pool));
    const std::vector<PortIgorButtonDef>& bs = *sButtons;
    for (size_t i = 0; i < bs.size(); i++) {
        const int col = bs[i].slot / kPerSide, row = bs[i].slot % kPerSide;
        u8* g = Copy(sPool->tileGroup[i], anchor, 0x154, 0x40 + (u32)i, anchor, FALSE);
        PortUiGroupRoot(g, TRUE);   // at 16:9 not one group with the tab highlight (which a button on the right border
                                    // would make look like a panel at the right edge, moved there with the highlight)
        const f32 tx = F(tab, 0x14), ty = F(tab, 0x18);          // the tab's start place, kept by the copy
        Put(g, kColX[col] - tx * kTileScale / 1.05f, kRowY + row * kRowStep - ty * kTileScale, kTileScale / 1.05f, kTileScale);
        u8* base = Copy(sPool->base[i], tab, 0x294, 0x20 + (u32)i, g, FALSE);
        for (u32 off : {0x64u, 0x54u}) *(u32*)(base + off) = (*(u32*)(base + off) & ~0x200u) | 2 | 8;   // drawn, not picked
        F(base, 0x8C) = F(base, 0x38) = 1;                       // opaque, white
        F(base, 0x80) = F(base, 0x84) = F(base, 0x88) = F(base, 0x2C) = F(base, 0x30) = F(base, 0x34) = 1;
        F(base, 0x5C) = F(tab, 0x5C) + 1;                        // drawn before the highlight
        for (int k = 0; k < 3; k++) sS.look[i][k] = TileTexture((int)i, bs[i], k);
        *(u8**)(base + 0x144) = sS.look[i][0];                  // a texture set by a script wins over the tab's own
        u8* w = Copy(sPool->tile[i], tab, 0x294, (u32)i, g, TRUE);
        *(u32*)(w + 0x64) |= 8;
        *(u8**)(w + 0x144) = sS.look[i][1];
    }
    sS.labelOf = -1;
    sS.anchor = anchor;
    *(u32*)sPool->label = 0;                                    // made when the pointer first comes onto a button
    DrawRoom(set, CountTree(tabs) + 1);
    PortLog("I.G.O.R.: %d mod button(s) put in (draw list %d, tab row %d widgets)", (int)bs.size(), *(s32*)(set + 0x08), CountTree(tabs));
    sS.set = set;
    sS.page = FALSE;
    sS.open = -1;
    sS.under = NULL;
}

// The screen's copies, made once per set (when a button is first pressed).
BOOL MakePage(u8* set) {
    if (sS.page) return TRUE;
    u8* ing = (u8*)ScreenSetFindWidget(set, kIngPage);
    u8* quest = (u8*)ScreenSetFindWidget(set, kQuestPage);
    u8* ig = ing ? FindChild(ing, kIngGroup) : NULL;
    u8* qg = quest ? FindChild(quest, kQuestGroup) : NULL;
    u8* banner = ig ? FindChild(ig, kIngBanner) : NULL;
    u8* title = ig ? FindChild(ig, kIngTitle) : NULL;
    u8* back = ig ? FindChild(ig, kIngBack) : NULL;
    u8* panel = ig ? FindChild(ig, kIngPanel) : NULL;
    u8* text = qg ? FindChild(qg, kQuestText) : NULL;
    u8* pic = qg ? FindChild(qg, kQuestPic) : NULL;
    if (!banner || !title || !back || !panel || !text || !pic) {
        PortLog("I.G.O.R.: the pages' widgets the mods' screens are made of were not found");
        return FALSE;
    }
    Pool* P = sPool;
    u8* scr = Copy(P->screen, ing, 0x154, 0x80, NULL, FALSE);
    u8* grp = Copy(P->group, ig, 0x154, 0x81, scr, FALSE);
    int n = 0;
    P->named[n++] = grp;
    P->named[n++] = Copy(P->panel, panel, 0x294, 0x82, grp, FALSE);
    P->named[n++] = Copy(P->banner, banner, 0x294, 0x83, grp, FALSE);
    P->named[n++] = Copy(P->title, title, 0x1F4, 0x84, grp, FALSE);
    P->named[n++] = Copy(P->back, back, 0x294, 0x85, grp, TRUE);          // its hover and press animations stay
    *(u32*)(P->back + 0x64) |= 0x200;                                     // pickable: the page's own arrow may be off
    *(u32*)(P->back + 0x54) |= 0x200;                                     // (its first page) when it is copied
    P->named[n++] = Copy(P->picture, pic, 0x294, 0x86, grp, FALSE);
    for (int i = 0; i < kMaxPara; i++) {
        u8* t = P->named[n++] = Copy(P->body[i], text, 0x1F4, 0x90 + (u32)i, grp, FALSE);
        OwnText(t, &P->bodyText[i]);
        *(s32*)(t + 0x160) = (s32)kTextWrap;
        Put(t, kTextX, kTextY);
        Show(t, FALSE);
    }
    Put(grp, 0, 0, 1, 1);
    Put(P->panel, kPanelX, kPanelY, kPanelW, kPanelH);
    OwnText(P->title, &P->titleText);
    // The screen's own fields: its named widgets, no activation grid, no looping sound.
    *(s32*)(scr + 0x13C) = n;
    *(u8***)(scr + 0x140) = P->named;
    *(void**)(scr + 0x144) = NULL;
    *(s32*)(scr + 0x14C) = -1;
    DrawRoom(set, n + 1);
    sS.page = TRUE;
    PortLog("I.G.O.R.: mods' screen made (wrap %d of the quest text's %d)", (s32)kTextWrap, *(s32*)(text + 0x160));
    return TRUE;
}

void Close(BOOL pushUnder) {
    const std::vector<PortIgorButtonDef>& bs = *sButtons;
    if (sS.open >= 0 && sS.open < (int)bs.size()) {
        const PortIgorScreenKind* k = Kind(bs[sS.open].kind);
        if (k && k->close) k->close(&bs[sS.open]);
        PortLog("I.G.O.R.: closed the screen of \"%s\"", bs[sS.open].label.c_str());
    }
    u8* set = sS.set;
    if (set && sPool && Top(set) == sPool->screen) {
        ScreenSet_PopScreen(set);
        if (pushUnder && sS.under && !OnStack(set, sS.under)) UIScreenSet_PushScreen(set, sS.under);
    }
    sS.open = -1;
    sS.under = NULL;
}

void Open(int i) {
    u8* set = sS.set;
    const std::vector<PortIgorButtonDef>& bs = *sButtons;
    if (!set || i < 0 || i >= (int)bs.size() || !MakePage(set)) return;
    u8* top = Top(set);
    if (top == sPool->screen) {                                 // another mod's screen is open: it gives way
        u8* under = sS.under;
        Close(FALSE);
        sS.under = under;
    } else if (top && *(u32*)top != kTabsScreen) {              // the page shown: it waits under ours
        sS.under = top;
        ScreenSet_PopScreen(set);
    }
    const PortIgorButtonDef& b = bs[i];
    sS.open = i;
    sS.scroll = 0;
    SetText(sPool->title, &sPool->titleText, (b.title.empty() ? b.label : b.title).c_str());
    PortIgorPageText(NULL);
    PortIgorPagePicture(NULL, 0, 0);
    const PortIgorScreenKind* k = Kind(b.kind);
    if (k && k->open) k->open(&b);
    else if (!k) PortIgorPageText("(a kind of screen this version of the port does not have)");
    UIScreenSet_PushScreen(set, sPool->screen);
    PortLog("I.G.O.R.: opened the screen of \"%s\" (%s)", b.label.c_str(), b.kind.c_str());
}

// ---- the screens that come with the port ----

void TextShow(const PortIgorButtonDef* b) {
    std::string t;
    for (size_t i = (size_t)sS.scroll; i < b->lines.size(); i++) { t += b->lines[i]; t += '\n'; }
    PortIgorPageText(t.c_str());
}
void TextOpen(const PortIgorButtonDef* b) { TextShow(b); }
u32 TextUpdate(const PortIgorButtonDef* b, const PortIgorInput* in) {
    const int before = sS.scroll;
    if ((in->pressed & PORT_W_DOWN) && sS.scroll + 1 < (int)b->lines.size()) sS.scroll++;
    if ((in->pressed & PORT_W_UP) && sS.scroll > 0) sS.scroll--;
    if (sS.scroll != before) TextShow(b);
    return PORT_W_UP | PORT_W_DOWN;
}
const PortIgorScreenKind kText = {"text", TextOpen, NULL, TextUpdate};

void ImageOpen(const PortIgorButtonDef* b) {
    u32 w = 0, h = 0;
    const char* why = "";
    u32* rgba = PortPngRead((b->modDir + "\\" + b->image).c_str(), &w, &h, &why);
    if (!rgba || !w || !h) { PortIgorPageText((std::string("(no picture: ") + why + ")").c_str()); free(rgba); return; }
    u32 tw = w, th = h;                                          // up to 512 a side, in steps of 4
    const f32 s = std::min(1.0f, 512.0f / (f32)std::max(w, h));
    tw = std::max(4u, (u32)(w * s) & ~3u);
    th = std::max(4u, (u32)(h * s) & ~3u);
    if (tw != w || th != h) {
        const std::vector<u32> fit = Fit(rgba, w, h, tw, th);
        PortIgorPagePicture(fit.data(), tw, th);
    } else PortIgorPagePicture(rgba, w, h);
    free(rgba);
}
const PortIgorScreenKind kImage = {"image", ImageOpen, NULL, NULL};

void Builtins(void) {
    static bool done;
    if (done) return;
    done = true;
    PortIgorRegisterKind(&kText);
    PortIgorRegisterKind(&kImage);
    PortIgorRegisterMapKind();                  // "map" (port_modigor_map.cpp)
}

}  // namespace

void PortIgorPageText(const char* text) {
    if (!sPool || !sS.page) return;
    // A paragraph a line of `text`, each below the one before by its lines as the game wrapped them; what does not fit
    // in the body is not shown.
    f32 y = kTextY;
    int i = 0;
    for (const char* p = text; p && *p && i < kMaxPara;) {
        const char* e = strchr(p, '\n');
        const std::string para(p, e ? (size_t)(e - p) : strlen(p));
        p = e ? e + 1 : p + para.size();
        if (para.empty()) { y += kLineH; continue; }
        if (y + kLineH > kBodyY + kBodyH) break;
        u8* t = sPool->body[i];
        SetText(t, &sPool->bodyText[i], para.c_str());
        Put(t, kTextX, y);
        Show(t, TRUE);
        int lines = 1;
        for (const char* c = *(char**)(t + 0x170); c && *c; c++) lines += *c == '\n';
        y += lines * kLineH + kParaGap;
        i++;
    }
    for (; i < kMaxPara; i++) Show(sPool->body[i], FALSE);
}

BOOL PortIgorPagePicture(const u32* rgba, u32 w, u32 h) {
    if (!sPool || !sS.page) return FALSE;
    u8* p = sPool->picture;
    if (!rgba || !w || !h || w > 512 || h > 512 || w % 4 || h % 4) { Show(p, FALSE); return FALSE; }
    char name[32];
    snprintf(name, sizeof(name), "modigor_pic%ux%u", w, h);
    u8* tex = PortModTexture(name, rgba, w, h);
    if (!tex) { Show(p, FALSE); return FALSE; }
    *(u8**)(p + 0x144) = tex;
    *(u32*)(p + 0x64) |= 2;                                     // its texture is the script's (UIImage_SetTexture)
    if (w != sS.picW || h != sS.picH) {                         // fitted into the body, aspect kept, centred
        const f32 s = std::min(kBodyW / (f32)w, kBodyH / (f32)h);
        Put(p, kBodyX + (kBodyW - w * s) * 0.5f, kBodyY + (kBodyH - h * s) * 0.5f, w * s, h * s);
        sS.picW = w;
        sS.picH = h;
    }
    Show(p, TRUE);
    return TRUE;
}

void PortIgorPageBody(f32* x, f32* y, f32* w, f32* h) {
    *x = kBodyX;
    *y = kBodyY;
    *w = kBodyW;
    *h = kBodyH;
}

void PortIgorRegisterKind(const PortIgorScreenKind* kind) {
    for (const PortIgorScreenKind*& k : Kinds()) if (!strcmp(k->name, kind->name)) { k = kind; return; }
    Kinds().push_back(kind);
}

bool PortIgorParse(const char* text, const char* mod, std::vector<PortIgorButtonDef>* out, std::string* error) {
    Reader r;
    r.p = r.start = !strncmp(text, "\xEF\xBB\xBF", 3) ? text + 3 : text;
    std::vector<PortIgorButtonDef> got;
    Object(r, [&](const std::string& top) {
        if (top == "buttons") Array(r, [&] {
            PortIgorButtonDef d;
            d.mod = mod;
            bool screen = false;
            Object(r, [&](const std::string& k) {
                if (k == "id") r.Str(&d.id);
                else if (k == "label") r.Str(&d.label);
                else if (k == "icon") r.Str(&d.icon);
                else if (k == "order") Real(r, &d.order);
                else if (k == "side") { r.Str(&d.side); if (r.err.empty() && d.side != "left" && d.side != "right") r.Fail("\"side\" is \"left\" or \"right\""); }
                else if (k == "screen") {
                    screen = true;
                    Object(r, [&](const std::string& s) {
                        if (s == "kind") r.Str(&d.kind);
                        else if (s == "title") r.Str(&d.title);
                        else if (s == "image") r.Str(&d.image);
                        else if (s == "lines") Array(r, [&] { std::string l; if (r.Str(&l)) d.lines.push_back(l); });
                        else { std::string v; if (Scalar(r, &v)) d.opts[s] = v; }
                    });
                } else r.Fail("unknown key of a button (id, label, icon, side, order, screen)");
            });
            if (!r.err.empty()) return;
            if (!GoodId(d.id)) r.Fail("a button needs an \"id\" of a-z, 0-9 and _");
            else if (d.label.empty() || d.label.size() > 24) r.Fail("a button needs a \"label\" of 1 to 24 characters");
            else if (!screen || d.kind.empty()) r.Fail("a button needs a \"screen\" with a \"kind\"");
            else if (!d.icon.empty() && !GoodPath(d.icon)) r.Fail("\"icon\" is a path inside the mod's folder");
            else if (d.kind == "image" && !GoodPath(d.image)) r.Fail("an \"image\" screen needs \"image\": a PNG inside the mod's folder");
            for (const PortIgorButtonDef& o : got) if (o.id == d.id) r.Fail("two buttons with the same \"id\"");
            got.push_back(d);
        });
        else r.Fail("unknown key (the file has \"buttons\")");
    });
    if (!r.err.empty()) { *error = r.err; return false; }
    r.Space();
    if (*r.p) { r.Fail("text after the end of the file's object"); *error = r.err; return false; }
    out->insert(out->end(), got.begin(), got.end());
    return true;
}

const std::vector<PortIgorButtonDef>& PortIgorButtons(void) {
    if (!sRead) { Builtins(); Read(); }
    return *sButtons;
}

void PortIgorReload(void) {
    if (sRead && sS.open >= 0) Close(TRUE);
    sS.set = NULL;                                              // the buttons are put in again
    sRead = false;
}

extern "C" void PortModIgorAfterScreen(u8* set, s32 index, u8* screen) {
    (void)index;
    if (gPortOptions.noMods || *(u32*)screen != kTabsScreen) return;
    if (PortIgorButtons().empty()) return;
    u8* anchor = FindChild(screen, kTabsAnchor);
    if (!anchor) return;
    BOOL ours = FALSE;
    for (u8* c = *(u8**)(anchor + 0x120); c; c = *(u8**)(c + 0x124)) if (sPool && c == sPool->tileGroup[0]) ours = TRUE;
    if (!ours || set != sS.set) AddButtons(set, screen);         // drawn from the next frame on
}

// The sounds of I.G.O.R.'s tabs (their scripts play them): the pointer comes onto one, A on one.
const u32 kSoundRollover = 0x7745DD55u;   // "hud_inventory_item_rollover"
const u32 kSoundSelect = 0xF63E83A8u;     // "hud_inventory_item_select"

extern "C" void PortModIgorPressed(u8* el) {
    if (!sPool || !Mine(el)) return;
    for (size_t i = 0; i < sButtons->size() && i < (size_t)kMaxTiles; i++)
        if (el == sPool->tile[i]) { sS.pendingOpen = (int)i; PlayGlobalGroupSound_NoLoad(kSoundSelect); }
    if (el == sPool->back) { sS.pendingBack = TRUE; PlayGlobalGroupSound_NoLoad(kSoundSelect); }
}

namespace {
// The label by the pointer while it is on a button (as a tab's script shows the tab's name); a button whose screen is
// open looks chosen.
void Hover(u8* set) {
    (void)set;
    const std::vector<PortIgorButtonDef>& bs = *sButtons;
    u8* picked = *(u8**)((u8*)gScreenSets + 0x70);
    int over = -1;
    for (size_t i = 0; i < bs.size() && i < (size_t)kMaxTiles; i++) {
        if (picked == sPool->tile[i]) over = (int)i;
        *(u8**)(sPool->base[i] + 0x144) = sS.look[i][sS.open == (int)i ? 2 : 0];
    }
    const int on = over >= 0 ? over : picked && picked == sPool->back ? kMaxTiles : -1;   // a button, or the back arrow
    if (on >= 0 && on != sS.soundOver) PlayGlobalGroupSound_NoLoad(kSoundRollover);
    sS.soundOver = on;
    u8* l = sPool->label;
    u8* cursor = *(u8**)((u8*)gScreenSets + 0x7C);
    if (*(u32*)l != kHashBase + 0x70) {                          // the label: a copy of the cursor's own, in the tabs' group
        u8* name = cursor && over >= 0 ? FindChild(cursor, kCursorText) : NULL;
        if (!name) return;
        Copy(l, name, 0x1F4, 0x70, sS.anchor, FALSE);
        OwnText(l, &sPool->labelText);
        F(l, 0x8C) = F(l, 0x38) = 1;
        sS.labelOf = -1;
    }
    if (over >= 0 && cursor) {
        if (over != sS.labelOf) SetText(l, &sPool->labelText, bs[over].label.c_str());
        // The text is centred on its place (about 9 pixels a letter at size 20): right of the pointer, as a tab's name
        // is, or left of it on the right border, where the pointer's hand would cover it.
        const f32 half = 4.5f * (f32)bs[over].label.size();
        const f32 x = bs[over].slot >= kPerSide ? F(cursor, 0x68) + 6 - half : F(cursor, 0x68) + 46 + half;
        Put(l, (x - 82) / 1.05f, F(cursor, 0x6C) + 20 - 60);
        Show(l, TRUE);
    } else if (sS.labelOf >= 0) Show(l, FALSE);
    sS.labelOf = over;
}
}

u32 PortModIgorPad(u32 held, u32 pressed) {
    if (gPortOptions.noMods || !sRead || !sButtons || sButtons->empty() || !sPool || !sS.set) return 0;
    u8* set = sS.set;
    if (!gScreenSets || ScreenSetsCurrent(gScreenSets) != set || !OnStack(set, (u8*)ScreenSetFindWidget(set, kTabsScreen))) {
        sS.open = -1;                                           // I.G.O.R. closed (its set goes)
        sS.under = NULL;
        sS.pendingOpen = -1;
        sS.pendingBack = FALSE;
        return 0;
    }
    if (sS.open >= 0 && Top(set) != sPool->screen) {            // a tab took its place (its script popped ours)
        PortLog("I.G.O.R.: the screen of \"%s\" left for a tab", (*sButtons)[sS.open].label.c_str());
        sS.open = -1;
        sS.under = NULL;
    }
    Hover(set);
    if (sS.pendingOpen >= 0) { const int i = sS.pendingOpen; sS.pendingOpen = -1; if (i != sS.open) Open(i); return 0; }
    if (sS.pendingBack) { sS.pendingBack = FALSE; if (sS.open >= 0) Close(TRUE); return 0; }
    if (sS.open < 0) return 0;
    if (pressed & PORT_W_B) { Close(TRUE); return PORT_W_B; }
    const PortIgorButtonDef& b = (*sButtons)[sS.open];
    const PortIgorScreenKind* k = Kind(b.kind);
    u32 took = PORT_W_B;
    if (k && k->update) {
        PortIgorInput in;
        u8* cursor = *(u8**)((u8*)gScreenSets + 0x7C);
        in.x = cursor ? F(cursor, 0x68) : -1;
        in.y = cursor ? F(cursor, 0x6C) : -1;
        in.x = PortUiPickX(sPool->panel, in.x);                // at 16:9, where the panel is drawn (as the game picks)
        f32 bx, by, bw, bh;
        PortIgorPageBody(&bx, &by, &bw, &bh);
        in.pointer = cursor && in.x >= bx && in.x < bx + bw && in.y >= by && in.y < by + bh;
        in.held = held;
        in.pressed = pressed;
        took |= k->update(&b, &in) & ~(PORT_W_A | PORT_W_MINUS);
    }
    return took;
}

int PortSelfTestModIgor(void) {
    int fails = 0;
    std::vector<PortIgorButtonDef> b;
    std::string err;
    const char* good = "{\"buttons\": [{\"id\": \"map\", \"label\": \"Map\", \"icon\": \"igor/map.png\", \"side\": \"right\", \"order\": 5,"
                       " \"screen\": {\"kind\": \"map\", \"title\": \"Area map\", \"zoom\": 2, \"grid\": true}},"
                       " {\"id\": \"about\", \"label\": \"About\", \"screen\": {\"kind\": \"text\", \"lines\": [\"one\", \"two\"]}}]}";
    if (!PortIgorParse(good, "m", &b, &err) || b.size() != 2 || b[0].order != 5 || b[0].Opt("zoom") != "2" || b[0].Opt("grid") != "1" ||
        b[0].title != "Area map" || b[1].lines.size() != 2 || b[1].order != 100 || b[0].side != "right" || b[1].side != "left") fails++;
    const char* bad[] = {
        "{\"buttons\": [{\"id\": \"Map\", \"label\": \"Map\", \"screen\": {\"kind\": \"text\"}}]}",           // id
        "{\"buttons\": [{\"id\": \"map\", \"label\": \"Map\"}]}",                                                // no screen
        "{\"buttons\": [{\"id\": \"map\", \"label\": \"Map\", \"icon\": \"../x.png\", \"screen\": {\"kind\": \"text\"}}]}",
        "{\"buttons\": [{\"id\": \"a\", \"label\": \"A\", \"screen\": {\"kind\": \"text\"}}, {\"id\": \"a\", \"label\": \"B\", \"screen\": {\"kind\": \"text\"}}]}",
        "{\"button\": []}",
        "{\"buttons\": [{\"id\": \"a\", \"label\": \"A\", \"side\": \"top\", \"screen\": {\"kind\": \"text\"}}]}",
    };
    for (const char* t : bad) {
        std::vector<PortIgorButtonDef> x;
        std::string e;
        if (PortIgorParse(t, "m", &x, &e) || e.empty()) fails++;
    }
    PortLog("selftest modigor: %s", fails ? "failed" : "ok (igor.json read, 6 bad files refused)");
    return fails;
}
#endif
