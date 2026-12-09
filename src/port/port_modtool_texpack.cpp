// PC port: the mod tool's "Textures" page (docs/modding.md "Texture packs in the mod tool"). The pictures of the
// mod's textures folder beside the game's textures they replace, found the way the game finds them (by name, by the
// 16-digit hash, by a Dolphin pack's name), with the rules of docs/modding.md checked: the file can be read, the
// shape of the original is kept, a ".wide" (16:9) picture is wide enough and holds the original in its middle three
// quarters. A warning says what to change and which sizes would do. A preview shows the picture on a 16:9 and a 4:3
// screen. The game's textures are found by reading the disc's files one per frame (port_modtool.cpp,
// MtScanGameTextures); nothing is written.
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "imgui.h"
#include "port/port.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"
#include "port/port_theme.h"

namespace {

enum { LV_OK, LV_INFO, LV_WARN, LV_ERROR };
struct Check { int level; std::string text; };

// A file of the pack.
struct PackFile {
    std::string rel, path;            // "ui/title_bg.wide.png" (under textures/), its full path
    int kind = PORT_TEXKEY_NONE;      // how the game finds what it replaces
    std::string key;
    u64 hash = 0;
    bool wide = false, dds = false;
    u32 w = 0, h = 0;                 // from the file's header
    std::string format;               // "PNG 8-bit RGBA", "DDS BC7"
    std::vector<Check> head;          // what the header tells
    std::vector<Check> checks;        // after the game's texture is found and both pictures are compared
    int orig = -1;                    // the game's texture (index), -1 while not found
    int twin = -1;                    // the plain file of a .wide one and the other way round
    bool shadowed = false;            // a DDS of the same texture beside it wins
    bool deep = false;                // the pictures were compared
    u64 stamp = 0;                    // its time and size: a file that did not change keeps what was found
    int worst = LV_OK;
};

struct Pic { unsigned long long srv = 0; u32 w = 0, h = 0; };

struct Page {
    std::string mod;
    std::vector<PackFile> files;
    int listAge = 0;
    int sel = -1;
    char filter[96] = "";
    bool onlyProblems = false, onlyWide = false;
    // the game's textures
    std::vector<std::string> disc;    // files to read
    size_t discNext = 0;
    bool discListed = false;
    std::vector<MtGameTex> tex;
    std::unordered_map<std::string, int> byName, byDolphin;
    std::unordered_map<u64, int> byHash;
    size_t deepNext = 0;              // the next pack file to compare
    std::string rawFile;              // the disc file last read for a picture
    std::vector<u8> raw;
    // the pictures of the selected file
    int picFor = -1;
    Pic orig, repl, twinPic;
    std::string pending;              // a file to select once the list is there
};

Page& P() { static Page p; return p; }

std::string Fmt(const char* f, ...) {
    char b[1024];
    va_list a;
    va_start(a, f);
    vsnprintf(b, sizeof(b), f, a);
    va_end(a);
    return b;
}

std::string Lower(std::string s) { for (char& c : s) c = (char)tolower((u8)c); return s; }

u32 Le32(const u8* p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }
u32 Be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

const char* GxFormat(u32 f) {
    switch (f) {
        case 0: return "I4"; case 1: return "I8"; case 2: return "IA4"; case 3: return "IA8"; case 4: return "RGB565";
        case 5: return "RGB5A3"; case 6: return "RGBA8"; case 8: return "C4"; case 9: return "C8"; case 10: return "C14X2";
        case 14: return "CMPR";
    }
    return "?";
}

// The aspect, as "4:3" when it is a small ratio, else "2.67:1".
std::string Aspect(u32 w, u32 h) {
    for (u32 d = 1; d <= 16; d++) {
        u64 n = (u64)w * d;
        if (n % h == 0 && n / h <= 64) return Fmt("%u:%u", (u32)(n / h), d);
    }
    return Fmt("%.2f:1", (f64)w / h);
}

// ---------------------------------------------------------------------------------------- reading the pack
bool ReadHead(const std::string& path, u8* b, u32 n, u32* got) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    *got = (u32)fread(b, 1, n, f);
    fclose(f);
    return true;
}

void Header(PackFile& f) {
    u8 b[160] = {};
    u32 got = 0;
    if (!ReadHead(f.path, b, sizeof(b), &got)) { f.head.push_back({LV_ERROR, "The file cannot be opened."}); return; }
    if (!f.dds) {
        static const u8 kSig[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
        if (got < 33 || memcmp(b, kSig, 8) || memcmp(b + 12, "IHDR", 4)) { f.head.push_back({LV_ERROR, "Not a PNG file (its first bytes are not a PNG's): the game cannot read it."}); return; }
        f.w = Be32(b + 16); f.h = Be32(b + 20);
        const u32 depth = b[24], colour = b[25], interlace = b[28];
        static const char* const kColour[7] = {"grey", "?", "RGB", "palette", "grey + alpha", "?", "RGBA"};
        f.format = Fmt("PNG %u-bit %s", depth, colour < 7 ? kColour[colour] : "?");
        if (interlace) f.head.push_back({LV_ERROR, "An interlaced PNG: the game does not read those. Save it again with interlacing off."});
        if (depth != 8 && depth != 16 && colour != 3) f.head.push_back({LV_ERROR, Fmt("%u bits per channel: the game reads 8 or 16. Save it as 8-bit.", depth)});
    } else {
        if (got < 128 || memcmp(b, "DDS ", 4)) { f.head.push_back({LV_ERROR, "Not a DDS file (it does not start with \"DDS \")."}); return; }
        f.h = Le32(b + 12); f.w = Le32(b + 16);
        const u32 mips = Le32(b + 28) ? Le32(b + 28) : 1;
        char cc[5] = {};
        memcpy(cc, b + 84, 4);
        std::string what = cc;
        if (what == "DXT1") what = "BC1";
        else if (what == "DXT5") what = "BC3";
        else if (what == "DX10" && got >= 148) {
            const u32 dxgi = Le32(b + 128);
            what = dxgi == 71 || dxgi == 72 ? "BC1" : dxgi == 77 || dxgi == 78 ? "BC3" : dxgi == 98 || dxgi == 99 ? "BC7" : Fmt("DXGI format %u", dxgi);
        }
        f.format = Fmt("DDS %s, %u mip level%s", what.c_str(), mips, mips == 1 ? "" : "s");
        if (what != "BC1" && what != "BC3" && what != "BC7")
            f.head.push_back({LV_ERROR, Fmt("%s: the game reads BC1 (DXT1), BC3 (DXT5) and BC7 only. Convert with tools/png2dds.py.", what.c_str())});
        if ((f.w & 3) || (f.h & 3))
            f.head.push_back({LV_ERROR, Fmt("%ux%u: a DDS must be a multiple of 4 in both directions, e.g. %ux%u.", f.w, f.h, (f.w + 3) & ~3u, (f.h + 3) & ~3u)});
        if (mips == 1 && f.w * f.h > 256 * 256)
            f.head.push_back({LV_INFO, "No mip levels: it can shimmer when drawn small or far away (tools/png2dds.py writes them)."});
    }
    if (f.w > 8192 || f.h > 8192) f.head.push_back({LV_ERROR, Fmt("%ux%u: the largest picture the game takes is 8192 in each direction.", f.w, f.h)});
    if (!f.w || !f.h) f.head.push_back({LV_ERROR, "The picture has no size."});
}

void Walk(const std::string& dir, const std::string& rel, std::vector<PackFile>* out) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((dir + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        std::string r = rel.empty() ? fd.cFileName : rel + "/" + fd.cFileName, full = dir + "\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { Walk(full, r, out); continue; }
        PackFile f;
        char key[160];
        BOOL wide = FALSE;
        f.kind = PortModsTextureKey(fd.cFileName, key, sizeof(key), &f.hash, &wide);
        if (f.kind == PORT_TEXKEY_NONE) continue;
        f.stamp = (u64)fd.ftLastWriteTime.dwHighDateTime << 32 ^ fd.ftLastWriteTime.dwLowDateTime ^ (u64)fd.nFileSizeLow << 7;
        f.rel = r; f.path = full; f.key = key; f.wide = wide != 0;
        size_t n = strlen(fd.cFileName);
        f.dds = n > 4 && !_stricmp(fd.cFileName + n - 4, ".dds");
        out->push_back(f);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

std::string PackDir(const std::string& mod) { return PortModsDir() + std::string("\\") + mod + "\\textures"; }

void DropPics(Page& p) {
    for (Pic* q : {&p.orig, &p.repl, &p.twinPic}) { MtPictureRelease(q->srv); *q = Pic(); }
    p.picFor = -1;
}

void List(Page& p) {
    std::vector<PackFile> files;
    Walk(PackDir(p.mod), "", &files);
    std::sort(files.begin(), files.end(), [](const PackFile& a, const PackFile& b) { return Lower(a.rel) < Lower(b.rel); });
    // Twins: the plain and the 16:9 file of one texture; a DDS beside a PNG of the same texture wins.
    std::map<std::string, std::vector<int>> same;
    for (size_t i = 0; i < files.size(); i++) same[Fmt("%d:", files[i].kind) + files[i].key].push_back((int)i);
    for (auto& kv : same)
        for (int a : kv.second)
            for (int b : kv.second) {
                if (a == b) continue;
                if (files[a].wide != files[b].wide) files[a].twin = b;
                else if (!files[a].dds && files[b].dds) files[a].shadowed = true;
            }
    std::map<std::string, const PackFile*> old;
    for (const PackFile& f : p.files) old[f.rel] = &f;
    for (PackFile& f : files) {
        auto it = old.find(f.rel);
        if (it != old.end() && it->second->stamp == f.stamp && it->second->deep) {   // unchanged: keep the checks
            const int twin = f.twin;
            const bool shadowed = f.shadowed;
            f = *it->second;
            if (f.twin != twin || f.shadowed != shadowed) f.deep = false;              // its neighbours changed: judge it again
            f.twin = twin; f.shadowed = shadowed;
            continue;
        }
        Header(f);
    }
    p.files.swap(files);
    p.deepNext = 0;
    p.listAge = 0;
}

// ---------------------------------------------------------------------------------------- the game's textures
void IndexAdd(Page& p, size_t from) {
    for (size_t i = from; i < p.tex.size(); i++) {
        const MtGameTex& g = p.tex[i];
        p.byHash.emplace(g.hash, (int)i);
        if (!g.name.empty()) {
            auto it = p.byName.find(Lower(g.name));                   // one the game finds by name wins over a stream texture
            if (it == p.byName.end()) p.byName.emplace(Lower(g.name), (int)i);
            else if (g.named && !p.tex[it->second].named) it->second = (int)i;
        }
        p.byDolphin.emplace(Fmt("%ux%u_%016llx_%u", g.w, g.h, (unsigned long long)g.xxh, g.fmt), (int)i);
    }
}

bool IndexDone(const Page& p) { return p.discListed && p.discNext >= p.disc.size(); }

// One disc file more; true when all are read.
bool IndexStep(Page& p) {
    if (!p.discListed) { p.disc = MtDiscFiles(); p.discListed = true; }
    if (p.discNext >= p.disc.size()) return true;
    std::vector<u8> raw;
    const std::string& f = p.disc[p.discNext++];
    if (MtReadDiscFile(f, &raw)) {
        const size_t from = p.tex.size();
        MtScanGameTextures(raw.data(), (u32)raw.size(), f, &p.tex);
        IndexAdd(p, from);
    }
    return p.discNext >= p.disc.size();
}

// The game's texture this file replaces, the way the game looks it up (port_mods.cpp TexTree).
int Find(const Page& p, const PackFile& f) {
    if (f.kind == PORT_TEXKEY_HASH) { auto it = p.byHash.find(f.hash); return it == p.byHash.end() ? -1 : it->second; }
    if (f.kind == PORT_TEXKEY_NAME) { auto it = p.byName.find(f.key); return it == p.byName.end() ? -1 : it->second; }
    // "tex1_<w>x<h>_<hash>[_<palette>]_<format>"
    std::vector<std::string> part;
    for (size_t at = 5;;) {
        size_t u = f.key.find('_', at);
        part.push_back(f.key.substr(at, u == std::string::npos ? u : u - at));
        if (u == std::string::npos) break;
        at = u + 1;
    }
    if (part.size() < 3 || part[1] == "$") return -1;
    auto it = p.byDolphin.find(part[0] + "_" + part[1] + "_" + part.back());
    return it == p.byDolphin.end() ? -1 : it->second;
}

bool GamePixels(Page& p, int i, std::vector<u32>* rgba) {
    const MtGameTex& g = p.tex[i];
    if (p.rawFile != g.file) {
        p.raw.clear();
        p.rawFile = g.file;
        if (!MtReadDiscFile(g.file, &p.raw)) return false;
    }
    return MtDecodeGameTexture(p.raw.data(), (u32)p.raw.size(), g, rgba);
}

// ---------------------------------------------------------------------------------------- the pictures
// BC1 and BC3 blocks to RGBA (red in the low byte); BC7 is shown by the graphics card only.
u32 Rgb565(u32 v) {
    u32 r = v >> 11 & 31, g = v >> 5 & 63, b = v & 31;
    return (r << 3 | r >> 2) | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2) << 16;
}
void Bc1(const u8* s, u32* px, bool alpha3) {
    const u32 c0 = s[0] | s[1] << 8, c1 = s[2] | s[3] << 8;
    u32 c[4] = {Rgb565(c0), Rgb565(c1), 0, 0};
    for (int k = 0; k < 3; k++) {
        const u32 a = c[0] >> (k * 8) & 255, b = c[1] >> (k * 8) & 255;
        if (c0 > c1 || !alpha3) { c[2] |= ((2 * a + b) / 3) << (k * 8); c[3] |= ((a + 2 * b) / 3) << (k * 8); }
        else c[2] |= ((a + b) / 2) << (k * 8);
    }
    for (int i = 0; i < 4; i++) c[i] |= 0xFF000000u;
    if (c0 <= c1 && alpha3) c[3] = 0;
    const u32 idx = Le32(s + 4);
    for (int i = 0; i < 16; i++) px[i] = c[idx >> (i * 2) & 3];
}
void Bc3Alpha(const u8* s, u32* px) {
    u32 a[8] = {s[0], s[1]};
    if (a[0] > a[1]) for (int i = 1; i < 7; i++) a[i + 1] = ((7 - i) * a[0] + i * a[1]) / 7;
    else { for (int i = 1; i < 5; i++) a[i + 1] = ((5 - i) * a[0] + i * a[1]) / 5; a[6] = 0; a[7] = 255; }
    u64 bits = 0;
    for (int k = 0; k < 6; k++) bits |= (u64)s[2 + k] << (k * 8);
    for (int i = 0; i < 16; i++) px[i] = (px[i] & 0xFFFFFF) | a[bits >> (i * 3) & 7] << 24;
}
bool DecodeBlocks(const PortModImage& im, std::vector<u32>* out) {
    const bool bc3 = im.dxgi == PORT_DXGI_BC3;
    if (im.dxgi != PORT_DXGI_BC1 && !bc3) return false;
    out->assign((size_t)im.w * im.h, 0);
    const u8* s = im.data;
    for (u32 by = 0; by < im.h; by += 4)
        for (u32 bx = 0; bx < im.w; bx += 4) {
            u32 px[16];
            if (bc3) { Bc1(s + 8, px, false); Bc3Alpha(s, px); s += 16; }
            else { Bc1(s, px, true); s += 8; }
            for (u32 y = 0; y < 4 && by + y < im.h; y++)
                for (u32 x = 0; x < 4 && bx + x < im.w; x++) (*out)[(size_t)(by + y) * im.w + bx + x] = px[y * 4 + x];
        }
    return true;
}

// The replacement as RGBA; for a BC7 DDS *blocks gets the picture (level 0) for the graphics card instead.
bool ReadPicture(const PackFile& f, std::vector<u32>* rgba, u32* w, u32* h, std::string* why, PortModImage* blocks) {
    if (!f.dds) {
        const char* reason = NULL;
        u32* px = PortPngRead(f.path.c_str(), w, h, &reason);
        if (!px) { *why = reason ? reason : "cannot be read"; return false; }
        rgba->assign(px, px + (size_t)*w * *h);
        free(px);
        return true;
    }
    PortModImage im = {};
    const char* reason = NULL;
    if (!PortDdsRead(f.path.c_str(), &im, &reason)) { *why = reason ? reason : "cannot be read"; return false; }
    *w = im.w; *h = im.h;
    const bool ok = DecodeBlocks(im, rgba);
    if (!ok && blocks) { *blocks = im; return true; }
    free(im.data);
    if (!ok) rgba->clear();
    return true;
}

// The picture in a grid of gw x gh cells (columns x0 .. x0+cw of it), as grey with its alpha folded in, 0..1.
std::vector<f32> Grid(const std::vector<u32>& px, u32 w, u32 h, f64 x0, f64 cw, u32 gw, u32 gh) {
    std::vector<f32> g((size_t)gw * gh, 0);
    for (u32 gy = 0; gy < gh; gy++)
        for (u32 gx = 0; gx < gw; gx++) {
            const u32 ya = gy * h / gh, yb = std::max(ya + 1, (gy + 1) * h / gh);
            const u32 xa = (u32)(x0 + cw * gx / gw), xb = std::max(xa + 1, (u32)(x0 + cw * (gx + 1) / gw));
            f64 sum = 0;
            u32 n = 0;
            for (u32 y = ya; y < yb && y < h; y += std::max(1u, (yb - ya) / 8))
                for (u32 x = xa; x < xb && x < w; x += std::max(1u, (xb - xa) / 8)) {
                    const u32 c = px[(size_t)y * w + x];
                    const f64 a = (c >> 24) / 255.0;
                    sum += a * (0.299 * (c & 255) + 0.587 * (c >> 8 & 255) + 0.114 * (c >> 16 & 255)) / 255.0;
                    n++;
                }
            g[(size_t)gy * gw + gx] = n ? (f32)(sum / n) : 0;
        }
    return g;
}

// How unlike two grids are: the mean difference after each is brought to the same brightness and contrast (a
// repainted picture is often lighter or darker), 0 = the same picture.
f32 Unlike(const std::vector<f32>& a, const std::vector<f32>& b) {
    auto norm = [](std::vector<f32> v) {
        f64 m = 0, s = 0;
        for (f32 x : v) m += x;
        m /= v.size();
        for (f32 x : v) s += (x - m) * (x - m);
        s = sqrt(s / v.size());
        for (f32& x : v) x = s > 0.02 ? (f32)((x - m) / s) : 0.0f;
        return v;
    };
    std::vector<f32> x = norm(a), y = norm(b);
    f64 d = 0;
    for (size_t i = 0; i < x.size(); i++) d += fabs(x[i] - y[i]);
    return (f32)(d / x.size());
}

// ---------------------------------------------------------------------------------------- the rules
// "341x64": the width that gives a picture of height `h` the shape of the original made `factor` times wider.
u32 WidthFor(const MtGameTex& g, u32 h, f64 factor) { return (u32)floor((f64)h * g.w / g.h * factor + 0.5); }

std::string Sizes(const MtGameTex& g, const PackFile& f, f64 factor) {
    std::string s = Fmt("%ux%u", WidthFor(g, g.h, factor), g.h);
    if (f.h && f.h != g.h) s += Fmt(" (at its own height: %ux%u)", WidthFor(g, f.h, factor), f.h);
    for (u32 k : {2u, 4u})
        if ((u64)g.h * k != f.h) s += Fmt(", %ux%u", WidthFor(g, g.h * k, factor), g.h * k);
    return s;
}

// The checks that need the game's texture (and both pictures, when `deep`).
void Judge(Page& p, PackFile& f, bool deep) {
    f.checks.clear();
    f.orig = IndexDone(p) || f.orig < 0 ? Find(p, f) : f.orig;
    if (f.shadowed) f.checks.push_back({LV_INFO, "Not used: a DDS of the same texture beside it wins. Keep it as the source of the DDS, or delete one."});
    if (f.orig < 0) {
        if (IndexDone(p)) {
            const std::string where = Fmt(" (looked through %d textures in %d files)", (int)p.tex.size(), (int)p.disc.size());
            const char* how = f.kind == PORT_TEXKEY_NAME ? "No texture of the game has this name: it replaces nothing. Check the spelling, or name the file after the texture's hash."
                            : f.kind == PORT_TEXKEY_HASH ? "No texture of the game has this hash: it replaces nothing. Check the 16 digits at the end of the name (an animated texture has a new hash for every state)."
                                                          : "No texture of the game has this Dolphin name (size, pixel hash and format): it replaces nothing.";
            f.checks.push_back({LV_WARN, how + where});
        }
        f.deep = deep;
        return;
    }
    const MtGameTex& g = p.tex[f.orig];
    if (f.kind == PORT_TEXKEY_NAME && !g.named)
        f.checks.push_back({LV_ERROR, Fmt("The game does not look this texture up by its name (it is a texture of %s, found by its hash only): it replaces nothing. "
                                          "Name the file tex_%ux%u_f%u_%s_%016llX%s.%s.", g.file.c_str(), g.w, g.h, g.fmt, g.name.c_str(), (unsigned long long)g.hash,
                                          f.wide ? ".wide" : "", f.dds ? "dds" : "png")});
    if (!f.w || !f.h) { f.deep = deep; return; }
    const f64 r = ((f64)f.w / f.h) / ((f64)g.w / g.h);
    const bool widened = f.wide || r >= 1.2;
    if (f.wide) {
        if (r < 1.2)
            f.checks.push_back({LV_ERROR, Fmt("Not wide enough for a .wide picture: %ux%u is %.2f times as wide for its height as the game's %ux%u; it must be at least 1.2 times, or it is "
                                              "squeezed into the 4:3 shape. %ux%u at 4:3 becomes %ux%u at 16:9. Sizes that fit: %s.",
                                              f.w, f.h, r, g.w, g.h, g.w, g.h, WidthFor(g, g.h, 4.0 / 3), g.h, Sizes(g, f, 4.0 / 3).c_str())});
        if (f.twin < 0) f.checks.push_back({LV_INFO, "There is no plain file of this texture: at 4:3 the game's own picture (or another mod's) is drawn."});
    } else if (fabs(r - 1) > 0.02 && r < 1.2) {
        f.checks.push_back({LV_WARN, Fmt("The shape differs: %ux%u is %s, the game's %ux%u is %s, so it is stretched %s by %.0f%%. Keep the shape, e.g. %ux%u, %ux%u or %ux%u.",
                                         f.w, f.h, Aspect(f.w, f.h).c_str(), g.w, g.h, Aspect(g.w, g.h).c_str(), r > 1 ? "narrower" : "wider",
                                         fabs(1 / r - 1) * 100, WidthFor(g, f.h, 1), f.h, g.w * 2, g.h * 2, g.w * 4, g.h * 4)});
    }
    if (widened && r >= 1.2) {
        if (r < 4.0 / 3 - 0.02)
            f.checks.push_back({LV_INFO, Fmt("Narrower than 16:9 (%.2f times the game's shape; 1.33 fills a 16:9 screen): it is stretched %.0f%% wider at 16:9. For %ux%u: %s.",
                                             r, (4.0 / 3 / r - 1) * 100, g.w, g.h, Sizes(g, f, 4.0 / 3).c_str())});
        else if (r > 4.0 / 3 + 0.02)
            f.checks.push_back({LV_WARN, Fmt("Wider than 16:9 (%.2f times the game's shape; 1.33 fills a 16:9 screen): it is squeezed %.0f%% at 16:9. For %ux%u: %s.",
                                             r, (1 - 4.0 / 3 / r) * 100, g.w, g.h, Sizes(g, f, 4.0 / 3).c_str())});
        if (!f.wide)
            f.checks.push_back({LV_INFO, "Wider than the original for its height: at 16:9 it is drawn as widescreen art; at 4:3 the same file is squeezed into the 4:3 shape. "
                                         "Name it .wide to keep it for 16:9 only."});
        if (g.w < 320)
            f.checks.push_back({LV_INFO, Fmt("The game's texture is %u wide: a picture narrower than 320 is never widened as a full-screen background (it is stretched to the "
                                             "width already); it is widened only as a 2D element (a bar, a panel, a button).", g.w)});
    }
    if (f.w % g.w && g.w % f.w && f.w > g.w && !widened)
        f.checks.push_back({LV_INFO, Fmt("%.2f times the game's size: whole multiples (2x, 4x) keep the pixels sharp.", (f64)f.w / g.w)});
    if (deep) {
        std::vector<u32> a, b;
        u32 w = 0, h = 0;
        std::string why;
        bool headBad = false;
        for (const Check& c : f.head) headBad |= c.level == LV_ERROR;
        bool read = ReadPicture(f, &b, &w, &h, &why, NULL);
        if (read && b.empty() && f.dds) {                     // BC7: the PNG it was made from, when it is beside it
            PackFile png = f;
            png.path = f.path.substr(0, f.path.size() - 4) + ".png";
            png.dds = false;
            std::string ignored;
            u32 pw = 0, ph = 0;
            if (GetFileAttributesA(png.path.c_str()) != INVALID_FILE_ATTRIBUTES && ReadPicture(png, &b, &pw, &ph, &ignored, NULL) && (u64)pw * h != (u64)ph * w)
                b.clear();                                    // a PNG of another shape is not the same picture
            else if (!b.empty()) { w = pw; h = ph; }
        }
        if (!read) { if (!headBad) f.checks.push_back({LV_ERROR, "The picture cannot be read: " + why + "."}); }
        else if (b.empty() && widened && r >= 1.2)
            f.checks.push_back({LV_INFO, "A BC7 DDS: the middle three quarters were not compared with the game's picture (keep the PNG beside it to have them compared)."});
        else if (!b.empty() && GamePixels(p, f.orig, &a)) {
            const u32 gw = 24, gh = std::max(4u, std::min(24u, (u32)(24.0 * g.h / g.w + 0.5)));
            const std::vector<f32> og = Grid(a, g.w, g.h, 0, g.w, gw, gh);
            if (widened && r >= 1.2) {
                const f64 cw = (f64)h * g.w / g.h, x0 = (w - cw) / 2;   // the middle: the original's shape at this height
                const f32 mid = Unlike(og, Grid(b, w, h, x0, cw, gw, gh)), all = Unlike(og, Grid(b, w, h, 0, w, gw, gh));
                if (all + 0.05f < mid && all < 0.5f)
                    f.checks.push_back({LV_WARN, "It looks like the game's picture stretched to the whole width: paint the original in the middle three quarters and add scenery "
                                                 "at the sides, or what the game draws on top (buttons, figures) will not line up."});
                else if (mid > 0.75f)
                    f.checks.push_back({LV_WARN, Fmt("The middle three quarters (%.0f of %u pixels) do not look like the game's picture: what the game draws on top of it may not "
                                                     "line up. A repainted picture can still be right; compare in the 16:9 preview.", cw, w)});
                else f.checks.push_back({LV_OK, "The game's picture is in the middle three quarters, as it should be."});
            } else if (Unlike(og, Grid(b, w, h, 0, w, gw, gh)) > 0.9f)
                f.checks.push_back({LV_INFO, "It looks very unlike the game's picture: fine for a new design, but check it replaces the texture you mean."});
        }
    }
    f.deep = deep;
}

void Worst(PackFile& f) {
    f.worst = LV_OK;
    for (auto* v : {&f.head, &f.checks})
        for (const Check& c : *v) f.worst = std::max(f.worst, c.level);
}

// ---------------------------------------------------------------------------------------- drawing
ImVec4 LevelColour(int lv) { return lv == LV_ERROR ? kRed : lv == LV_WARN ? kCopper : lv == LV_INFO ? kDim : kGreen; }

void CheckLine(const Check& c) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 at = ImGui::GetCursorScreenPos();
    DrawIcon(dl, c.level >= LV_WARN ? ICON_WARN : c.level == LV_OK ? ICON_CHECK : ICON_HELP, ImVec2(at.x + 8, at.y + 9), 14, Col(LevelColour(c.level)));
    ImGui::SetCursorScreenPos(ImVec2(at.x + 22, at.y));
    ImGui::PushTextWrapPos(0);
    if (c.level >= LV_WARN) ImGui::PushStyleColor(ImGuiCol_Text, LevelColour(c.level));
    ImGui::TextUnformatted(c.text.c_str());
    if (c.level >= LV_WARN) ImGui::PopStyleColor();
    ImGui::PopTextWrapPos();
    ImGui::Spacing();
}

Pic Upload(const std::vector<u32>& px, u32 w, u32 h) { Pic q; q.srv = MtPictureUpload(px.data(), w, h); q.w = w; q.h = h; return q; }

void LoadPics(Page& p, int i) {
    DropPics(p);
    p.picFor = i;
    const PackFile& f = p.files[i];
    std::vector<u32> px;
    u32 w = 0, h = 0;
    std::string why;
    PortModImage blocks = {};
    if (ReadPicture(f, &px, &w, &h, &why, &blocks)) {
        if (blocks.data) {
            u32 pitch = 0;
            PortModLevelBytes(blocks.dxgi, blocks.w, blocks.h, 0, &pitch);
            p.repl.srv = MtPictureUploadBlocks(blocks.dxgi, blocks.w, blocks.h, blocks.data, pitch);
            p.repl.w = w; p.repl.h = h;
            free(blocks.data);
        } else if (!px.empty()) p.repl = Upload(px, w, h);
    }
    if (f.orig >= 0 && GamePixels(p, f.orig, &px)) p.orig = Upload(px, p.tex[f.orig].w, p.tex[f.orig].h);
    if (f.twin >= 0) {
        blocks = PortModImage();
        if (ReadPicture(p.files[f.twin], &px, &w, &h, &why, &blocks)) {
            if (blocks.data) {
                u32 pitch = 0;
                PortModLevelBytes(blocks.dxgi, blocks.w, blocks.h, 0, &pitch);
                p.twinPic.srv = MtPictureUploadBlocks(blocks.dxgi, blocks.w, blocks.h, blocks.data, pitch);
                p.twinPic.w = w; p.twinPic.h = h;
                free(blocks.data);
            } else if (!px.empty()) p.twinPic = Upload(px, w, h);
        }
    }
}

// A picture fitted into a box of w x h with a checker under it (transparency), its size below.
void Picture(const char* title, const Pic& q, f32 w, f32 h, const char* note) {
    ImGui::BeginGroup();
    ImGui::PushFont(ThBold(), 0);
    ImGui::TextUnformatted(title);
    ImGui::PopFont();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetCursorScreenPos();
    dl->AddRectFilled(o, ImVec2(o.x + w, o.y + h), Col(kBorder, 0.35f), 4);
    if (q.srv) {
        const f32 s = std::min(w / q.w, h / q.h), dw = q.w * s, dh = q.h * s, x = o.x + (w - dw) / 2, y = o.y + (h - dh) / 2;
        for (f32 cy = y; cy < y + dh; cy += 8)
            for (f32 cx = x; cx < x + dw; cx += 8)
                if (((int)((cx - x) / 8) + (int)((cy - y) / 8)) & 1)
                    dl->AddRectFilled(ImVec2(cx, cy), ImVec2(std::min(cx + 8, x + dw), std::min(cy + 8, y + dh)), IM_COL32(255, 255, 255, 18));
        dl->AddImage((ImTextureID)(uintptr_t)q.srv, ImVec2(x, y), ImVec2(x + dw, y + dh));
    } else dl->AddText(ImVec2(o.x + 10, o.y + h / 2 - 8), Col(kDim), "no picture");
    ImGui::Dummy(ImVec2(w, h));
    if (note) ImGui::TextDisabled("%s", note);
    ImGui::EndGroup();
}

// A screen of the given shape with a full-screen picture as the port draws it: art at least 1.2 times wider than the
// game's texture fills a 16:9 screen; anything else keeps the 4:3 shape in the middle (pillarboxed).
void Screen(const char* title, const Pic& q, f64 r, bool wideScreen, f32 w, const char* note) {
    const f32 h = wideScreen ? w * 9 / 16 : w * 3 / 4;
    ImGui::BeginGroup();
    ImGui::PushFont(ThBold(), 0);
    ImGui::TextUnformatted(title);
    ImGui::PopFont();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetCursorScreenPos();
    dl->AddRectFilled(o, ImVec2(o.x + w, o.y + h), IM_COL32(0, 0, 0, 255));
    const f32 four = h * 4 / 3, fx = o.x + (w - four) / 2;   // the 4:3 picture in the middle
    if (q.srv) {
        if (wideScreen && r >= 1.2) dl->AddImage((ImTextureID)(uintptr_t)q.srv, o, ImVec2(o.x + w, o.y + h));
        else dl->AddImage((ImTextureID)(uintptr_t)q.srv, ImVec2(fx, o.y), ImVec2(fx + four, o.y + h));
    }
    if (wideScreen) {                                         // where the 4:3 picture is: what the game draws over it lines up with this
        for (f32 y = o.y; y < o.y + h; y += 10) {
            dl->AddLine(ImVec2(fx, y), ImVec2(fx, std::min(y + 5, o.y + h)), IM_COL32(255, 255, 255, 150));
            dl->AddLine(ImVec2(fx + four, y), ImVec2(fx + four, std::min(y + 5, o.y + h)), IM_COL32(255, 255, 255, 150));
        }
    }
    dl->AddRect(o, ImVec2(o.x + w, o.y + h), Col(kBorder));
    ImGui::Dummy(ImVec2(w, h));
    if (note) { ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + w); ImGui::TextDisabled("%s", note); ImGui::PopTextWrapPos(); }
    ImGui::EndGroup();
}

const char* KindText(int kind) {
    return kind == PORT_TEXKEY_NAME ? "by name" : kind == PORT_TEXKEY_HASH ? "by hash" : kind == PORT_TEXKEY_DOLPHIN ? "by Dolphin name" : "?";
}

void Detail(Page& p, f32 width) {
    PackFile& f = p.files[p.sel];
    if (p.picFor != p.sel) LoadPics(p, p.sel);
    ImGui::PushFont(ThBold(), 20);
    ImGui::TextUnformatted(f.rel.c_str());
    ImGui::PopFont();
    std::string what = Fmt("%s %s", KindText(f.kind), f.key.c_str());
    if (f.wide) what += "  |  16:9 version (.wide)";
    ImGui::TextDisabled("%s", what.c_str());
    if (f.orig >= 0) {
        const MtGameTex& g = p.tex[f.orig];
        ImGui::TextDisabled("replaces %s in %s, hash %016llX", g.name.empty() ? "a texture without a name" : g.name.c_str(), g.file.c_str(), (unsigned long long)g.hash);
    } else if (!IndexDone(p)) ImGui::TextDisabled("looking for the game's texture ...");
    ImGui::Separator();
    // The two pictures.
    const f32 box = std::max(180.0f, std::min(320.0f, (width - 40) / 2));
    const MtGameTex* g = f.orig >= 0 ? &p.tex[f.orig] : NULL;
    std::string on = g ? Fmt("%ux%u  %s  %s, %u mip level%s", g->w, g->h, Aspect(g->w, g->h).c_str(), GxFormat(g->fmt), g->mips, g->mips == 1 ? "" : "s") : "not found";
    Picture("The game's texture", p.orig, box, box * 0.75f, on.c_str());
    ImGui::SameLine(0, 24);
    std::string rn = f.w ? Fmt("%ux%u  %s  %s", f.w, f.h, Aspect(f.w, f.h).c_str(), f.format.c_str()) : f.format;
    if (g && f.w) rn += Fmt("\n%.2fx the game's width, shape %.2fx", (f64)f.w / g->w, ((f64)f.w / f.h) / ((f64)g->w / g->h));
    Picture(f.wide ? "This pack (16:9)" : "This pack", p.repl, box, box * 0.75f, rn.c_str());
    ImGui::Spacing();
    // What was found.
    ImGui::PushFont(ThBold(), 0);
    ImGui::TextUnformatted("Checks");
    ImGui::PopFont();
    int shown = 0;
    for (auto* v : {&f.head, &f.checks})
        for (const Check& c : *v) { CheckLine(c); shown++; }
    if (!f.deep && IndexDone(p)) ImGui::TextDisabled("comparing the pictures ...");
    else if (!shown) CheckLine({LV_OK, "Nothing to warn about."});
    ImGui::Spacing();
    // On screen.
    if (g && f.w) {
        ImGui::PushFont(ThBold(), 0);
        ImGui::TextUnformatted("On screen, as a full-screen picture");
        ImGui::PopFont();
        ImGui::TextDisabled("A background or loading screen; an element (a bar, a button) is widened the same way, at its own place. Dashed: the 4:3 picture.");
        const f64 r = ((f64)f.w / f.h) / ((f64)g->w / g->h);
        const f32 sw = std::max(160.0f, std::min(300.0f, (width - 60) / 3));
        Screen("The game at 16:9", p.orig, 1, true, sw, "kept in shape, with bars at the sides");
        ImGui::SameLine(0, 18);
        const char* n16 = r >= 1.2 ? "fills the screen" : f.wide ? "not wide enough: drawn in the 4:3 shape" : "kept in the 4:3 shape";
        Screen("With this pack at 16:9", p.repl, r, true, sw, n16);
        ImGui::SameLine(0, 18);
        if (f.wide) Screen("With this pack at 4:3", p.twinPic.srv ? p.twinPic : p.orig, 1, false, sw * 0.75f,
                           p.twinPic.srv ? "the plain file of this texture" : "the game's own picture: a .wide file is not used at 4:3");
        else Screen("With this pack at 4:3", p.repl, 1, false, sw * 0.75f, r >= 1.2 ? "squeezed into the 4:3 shape" : NULL);
    }
}

bool Shown(const Page& p, const PackFile& f) {
    if (p.onlyProblems && f.worst < LV_WARN) return false;
    if (p.onlyWide && !f.wide) return false;
    return !*p.filter || Lower(f.rel).find(Lower(p.filter)) != std::string::npos;
}

void Summary(Page& p) {
    int bad = 0, warn = 0, wide = 0, found = 0;
    for (const PackFile& f : p.files) { bad += f.worst == LV_ERROR; warn += f.worst == LV_WARN; wide += f.wide; found += f.orig >= 0; }
    EmptyState(ICON_TEXTURES, "Pick a picture on the left",
               Fmt(IndexDone(p) ? "%d pictures, %d of them 16:9 versions (.wide); %d matched to the game's textures. %d with errors, %d with warnings.\n\n"
                                : "%d pictures, %d of them 16:9 versions (.wide); %d matched so far (still reading the game's files). %d with errors, %d with warnings.\n\n"
                   "Each is shown beside the game's texture it replaces, with the rules of docs/modding.md checked: the file can be read, the shape is "
                   "kept, a .wide picture is at least 1.2 times wider and holds the original in its middle three quarters.",
                   (int)p.files.size(), wide, found, bad, warn).c_str());
}

void Progress(Page& p) {
    // A few disc files per frame while the page is shown; then the pictures are compared, one per frame.
    if (!IndexDone(p)) {
        const u64 until = GetTickCount64() + 30;
        while (!IndexStep(p) && GetTickCount64() < until) {}
        for (PackFile& f : p.files) if (f.orig < 0) { Judge(p, f, false); Worst(f); }
        if (IndexDone(p)) p.deepNext = 0;
        return;
    }
    while (p.deepNext < p.files.size() && p.files[p.deepNext].deep) p.deepNext++;   // unchanged since the last look
    if (p.deepNext < p.files.size()) {
        PackFile& f = p.files[p.deepNext++];
        Judge(p, f, true);
        Worst(f);
        if (p.picFor == (int)p.deepNext - 1) p.picFor = -1;    // the shown pictures again, now with the game's texture
    }
}

}  // namespace

void MtTexPackDraw(void) {
    Page& p = P();
    const std::string mod = MtActiveMod();
    if (mod != p.mod || ++p.listAge > 600) {
        const bool changed = mod != p.mod;
        const std::string was = p.sel >= 0 && p.sel < (int)p.files.size() ? p.files[p.sel].rel : "";
        p.mod = mod;
        if (changed) p.files.clear();
        List(p);
        for (PackFile& f : p.files) if (!f.deep) { Judge(p, f, false); Worst(f); }
        p.sel = -1;
        if (!changed && !was.empty())
            for (size_t i = 0; i < p.files.size(); i++) if (p.files[i].rel == was) p.sel = (int)i;
        if (!p.pending.empty())
            for (size_t i = 0; i < p.files.size(); i++)
                if (Lower(p.files[i].rel).find(Lower(p.pending)) != std::string::npos) { p.sel = (int)i; p.pending.clear(); break; }
        DropPics(p);
    }
    if (mod.empty()) {
        EmptyState(ICON_TEXTURES, "No mod picked", "Pick or make a mod in the bar at the top: this page then shows the pictures of its textures folder beside the game's textures they replace.");
        return;
    }
    Progress(p);
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    const f32 listW = 320;
    ImGui::BeginChild("tp_list", ImVec2(listW, avail.y), ImGuiChildFlags_Borders);
    Heading(("Textures of " + mod).c_str());
    if (!IndexDone(p))
        ImGui::ProgressBar(p.disc.empty() ? 0.0f : (f32)p.discNext / p.disc.size(), ImVec2(-FLT_MIN, 0),
                           Fmt("reading the game's textures: %d of %d files", (int)p.discNext, (int)p.disc.size()).c_str());
    else if (p.deepNext < p.files.size())
        ImGui::ProgressBar((f32)p.deepNext / std::max<size_t>(1, p.files.size()), ImVec2(-FLT_MIN, 0), Fmt("comparing: %d of %d", (int)p.deepNext, (int)p.files.size()).c_str());
    else ImGui::TextDisabled("%d textures of the game in %d files", (int)p.tex.size(), (int)p.disc.size());
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputTextWithHint("##tp_filter", "find a picture", p.filter, sizeof(p.filter));
    ImGui::Checkbox("Only with warnings", &p.onlyProblems);
    ImGui::SameLine();
    ImGui::Checkbox("Only .wide", &p.onlyWide);
    ImGui::Separator();
    ImGui::BeginChild("tp_rows");
    std::string folder;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    for (size_t i = 0; i < p.files.size(); i++) {
        const PackFile& f = p.files[i];
        if (!Shown(p, f)) continue;
        const size_t s = f.rel.find_last_of('/');
        const std::string dir = s == std::string::npos ? "" : f.rel.substr(0, s);
        if (dir != folder) { folder = dir; if (!dir.empty()) ImGui::TextDisabled("%s/", dir.c_str()); }
        ImGui::PushID((int)i);
        const ImVec2 at = ImGui::GetCursorScreenPos();
        if (ImGui::Selectable(Fmt("      %s", s == std::string::npos ? f.rel.c_str() : f.rel.c_str() + s + 1).c_str(), p.sel == (int)i)) p.sel = (int)i;
        DrawIcon(dl, f.worst >= LV_WARN ? ICON_WARN : ICON_CHECK, ImVec2(at.x + 9, at.y + 9), 14,
                 Col(f.worst >= LV_WARN ? LevelColour(f.worst) : f.orig >= 0 ? kGreen : kDim));
        std::string tags = std::string(f.wide ? "16:9 " : "") + (f.dds ? "DDS" : "");
        if (!tags.empty()) {
            const ImVec2 ts = ImGui::CalcTextSize(tags.c_str());
            dl->AddText(ImVec2(at.x + ImGui::GetContentRegionAvail().x - ts.x - 4, at.y + 1), Col(f.wide ? kBlue : kDim), tags.c_str());
        }
        if (ImGui::IsItemHovered()) {
            std::string tip;
            for (auto* v : {&f.head, &f.checks}) for (const Check& c : *v) if (c.level >= LV_WARN) tip += (tip.empty() ? "" : "\n") + c.text;
            if (!tip.empty()) Tip(tip.c_str());
        }
        ImGui::PopID();
    }
    if (p.files.empty()) {
        ImGui::PushTextWrapPos(0);
        ImGui::TextDisabled("No PNG or DDS under %s\\textures. Put the pictures there (sub-folders are fine), named after the texture, its hash or a Dolphin pack's name.", mod.c_str());
        ImGui::PopTextWrapPos();
    }
    ImGui::EndChild();
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("tp_detail", ImVec2(0, avail.y));
    if (p.sel >= 0 && p.sel < (int)p.files.size()) Detail(p, ImGui::GetContentRegionAvail().x);
    else Summary(p);
    ImGui::EndChild();
}

void MtTexPackSelect(const char* what) {
    Page& p = P();
    if (!what || !*what) return;                              // the page reads the game's files a few per frame
    std::string w = what;
    const size_t slash = w.find('/');                         // "<mod>/<file>": that mod is worked on
    if (slash != std::string::npos) {
        const std::string mod = w.substr(0, slash);
        const DWORD at = GetFileAttributesA((PortModsDir() + std::string("\\") + mod).c_str());
        if (at != INVALID_FILE_ATTRIBUTES && (at & FILE_ATTRIBUTE_DIRECTORY)) { MtSetActiveMod(mod); w = w.substr(slash + 1); }
    } else if (GetFileAttributesA((PortModsDir() + std::string("\\") + w).c_str()) != INVALID_FILE_ATTRIBUTES) {
        MtSetActiveMod(w);                                    // "<mod>" alone: the page as it opens, reading a few files per frame
        return;
    }
    p.pending = w;
    // Headless ("<mod>/" or "<mod>/<file>"): read every file now, so the picture is complete.
    p.mod = MtActiveMod();
    List(p);
    while (!IndexStep(p)) {}
    for (PackFile& f : p.files) { Judge(p, f, true); Worst(f); }
    p.deepNext = p.files.size();
    p.sel = -1;
    for (size_t i = 0; i < p.files.size() && !p.pending.empty(); i++)
        if (Lower(p.files[i].rel).find(Lower(p.pending)) != std::string::npos) { p.sel = (int)i; p.pending.clear(); }
    p.listAge = 0;
}

// --modtool-textures [DIR]: every texture of the game's files (name, size, format, hash, file); with DIR each one as a PNG
// named as --dump-textures names it, so a pack can be started without playing through the game.
int PortModToolTextures(const char* dir) {
    Page& p = P();
    while (!IndexStep(p)) {}
    if (dir && *dir) CreateDirectoryA(dir, NULL);
    u32 written = 0, failed = 0;
    std::vector<u32> px;
    for (size_t i = 0; i < p.tex.size(); i++) {
        const MtGameTex& g = p.tex[i];
        printf("%-40s %4ux%-4u %-6s %016llX %s\n", g.name.empty() ? "-" : g.name.c_str(), g.w, g.h, GxFormat(g.fmt), (unsigned long long)g.hash, g.file.c_str());
        if (!dir || !*dir) continue;
        std::string clean = g.name;
        for (char& c : clean) if (strchr("\\/:*?\"<>|", c) || (u8)c < 32) c = '_';
        std::string out = std::string(dir) + "\\" +
                          (clean.empty() ? Fmt("tex_%ux%u_f%u_%016llX.png", g.w, g.h, g.fmt, (unsigned long long)g.hash)
                                         : Fmt("tex_%ux%u_f%u_%.80s_%016llX.png", g.w, g.h, g.fmt, clean.c_str(), (unsigned long long)g.hash));
        if (GetFileAttributesA(out.c_str()) != INVALID_FILE_ATTRIBUTES) continue;   // the same texture in another file
        if (GamePixels(p, (int)i, &px) && PortPngWrite(out.c_str(), px.data(), g.w, g.h)) written++;
        else failed++;
    }
    fprintf(stderr, "[textures] %u textures in %u files%s\n", (u32)p.tex.size(), (u32)p.disc.size(),
            dir && *dir ? Fmt(", %u written to %s, %u not decoded", written, dir, failed).c_str() : "");
    return 0;
}

// --modtool-texcheck MOD: the checks of the Textures page for every picture of the mod, one line each; 1 when any has an error.
int PortModToolTexCheck(const char* mod) {
    Page& p = P();
    p.mod = mod ? mod : "";
    List(p);
    while (!IndexStep(p)) {}
    int errors = 0, warnings = 0;
    static const char* const kLevel[4] = {"ok   ", "note ", "WARN ", "ERROR"};
    for (PackFile& f : p.files) {
        Judge(p, f, true);
        Worst(f);
        errors += f.worst == LV_ERROR;
        warnings += f.worst == LV_WARN;
        std::string orig = f.orig >= 0 ? Fmt("%s %ux%u (%s)", p.tex[f.orig].name.empty() ? "?" : p.tex[f.orig].name.c_str(), p.tex[f.orig].w, p.tex[f.orig].h,
                                             p.tex[f.orig].file.c_str()) : "not found";
        printf("%s %s  %ux%u %s -> %s\n", kLevel[f.worst], f.rel.c_str(), f.w, f.h, f.format.c_str(), orig.c_str());
        for (auto* v : {&f.head, &f.checks})
            for (const Check& c : *v) printf("        %s %s\n", kLevel[c.level], c.text.c_str());
    }
    printf("TEXCHECK %s: %d pictures, %d with errors, %d with warnings\n", errors ? "FAIL" : "OK", (int)p.files.size(), errors, warnings);
    fflush(stdout);
    return errors ? 1 : 0;
}

int PortSelfTestTexPack(void) {
    int bad = 0;
#define TP_CHECK(c, m) do { if (!(c)) { fprintf(stderr, "[selftest] texpack: %s\n", m); bad++; } } while (0)
    MtGameTex g;
    g.w = 256; g.h = 64;
    TP_CHECK(WidthFor(g, 64, 4.0 / 3) == 341, "256x64 at 4:3 is not 341x64 at 16:9");
    g.w = 640; g.h = 480;
    TP_CHECK(WidthFor(g, 1440, 4.0 / 3) == 2560, "640x480 at 1440 high is not 2560 wide at 16:9");
    TP_CHECK(Aspect(640, 480) == "4:3" && Aspect(2560, 1440) == "16:9" && Aspect(256, 64) == "4:1", "aspect text");
    // A picture and the same one with sides added: the middle matches, the stretched copy does not.
    std::vector<u32> a(64 * 48), b(86 * 48);
    for (u32 y = 0; y < 48; y++)
        for (u32 x = 0; x < 64; x++) a[y * 64 + x] = 0xFF000000u | ((x * 4) & 255) * 0x010101u * (y > 20);
    for (u32 y = 0; y < 48; y++)
        for (u32 x = 0; x < 86; x++) b[y * 86 + x] = x >= 11 && x < 75 ? a[y * 64 + x - 11] : 0xFF404040u;
    const std::vector<f32> og = Grid(a, 64, 48, 0, 64, 16, 12);
    const f32 mid = Unlike(og, Grid(b, 86, 48, 11, 64, 16, 12)), all = Unlike(og, Grid(b, 86, 48, 0, 86, 16, 12));
    TP_CHECK(mid < 0.1f && all > mid + 0.05f, "the middle-three-quarters test does not find the original in the middle");
    // The names the game reads (port_mods.cpp).
    char key[160];
    u64 h = 0;
    BOOL wide = FALSE;
    TP_CHECK(PortModsTextureKey("ui\\Title_BG.wide.png", key, sizeof(key), &h, &wide) == PORT_TEXKEY_NAME && wide && !strcmp(key, "title_bg"), "a .wide name");
    TP_CHECK(PortModsTextureKey("sky_4962D17B32AB899E.dds", key, sizeof(key), &h, &wide) == PORT_TEXKEY_HASH && !wide && h == 0x4962D17B32AB899Eull, "a hash name");
    TP_CHECK(PortModsTextureKey("tex1_64x64_m_0123456789abcdef_3.wide.png", key, sizeof(key), &h, &wide) == PORT_TEXKEY_DOLPHIN && wide &&
             !strcmp(key, "tex1_64x64_0123456789abcdef_3"), "a Dolphin name");
    TP_CHECK(PortModsTextureKey("notes.txt", key, sizeof(key), &h, &wide) == PORT_TEXKEY_NONE, "a text file taken for a texture");
#undef TP_CHECK
    return bad;
}

#endif
