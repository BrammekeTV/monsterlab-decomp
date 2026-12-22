// PC port: the mod tool (ml_modtool.exe, docs/concepts/mod-tools.md). The port's own executable started
// as a tool: it opens the .sir files of the player's disc (image or extracted folder) or of a mod, shows
// their structure as a tree, the bytes as they are on the disc and the fields the game reads from them,
// side by side. The files are converted by the port's own loader (sir_loader.cpp), so what the tool
// shows is what the game gets. It only reads: nothing on the disc or in orig/ is ever opened for writing.
//
// It runs instead of the game, from PortBoot once the disc is open: a window of its own drawn with
// Dear ImGui (as the first-run picker), or headless into a PNG (--modtool-shot) for tests and docs.
#ifdef _WIN32
#include <windows.h>
#include <d3d11.h>
#include <shellapi.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <unordered_map>

#include "imgui.h"
#include "backends/imgui_impl_dx11.h"
#include "backends/imgui_impl_win32.h"
#include "port/port.h"
#include "port/port_mods.h"
#include "port/sir_loader.h"
#include "port/port_modschema.h"
#include "port/port_modtool.h"
#include "port/port_theme.h"

BOOL PortGxDecodeTexture(const u8* src, u32 w, u32 h, u32 fmt, const u8* tlut, u32 tlutFmt, u32* out);   // port_gfx_d3d11.cpp
u32  PortGxTextureBytes(u32 w, u32 h, u32 fmt);
BOOL PortPngWrite(const char* path, const u32* rgba, u32 w, u32 h);   // port_png.cpp
u32* PortPngRead(const char* path, u32* outW, u32* outH, const char** why);

#pragma comment(lib, "d3d11.lib")

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
BOOL PortGfxSaveTexture(ID3D11Device* dev, ID3D11DeviceContext* ctx, ID3D11Texture2D* tex, u32 w, u32 h, const char* path);

namespace {

// The game's StringHash: CRC-32 of the upper-cased string (as port_modpatch.cpp).
u32 NameHash(const char* s) {
    u32 c = 0xFFFFFFFFu;
    for (; *s; s++) {
        c ^= (u8)toupper((u8)*s);
        for (int k = 0; k < 8; k++) c = c >> 1 ^ (0xEDB88320u & (0u - (c & 1)));
    }
    return ~c;
}

static inline u32 Be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
static inline u32 Be16(const u8* p) { return (u32)p[0] << 8 | p[1]; }

// ---------------------------------------------------------------------------------------- names
// Hashes are shown with the text behind them when one of the strings of main.dol or of an open file
// hashes to it: the game's own names only.
std::unordered_map<u32, std::string>& Dict() {
    static auto* d = new std::unordered_map<u32, std::string>;   // no static objects in port files (port_runtime starts first)
    return *d;
}

void DictScan(const u8* p, size_t n) {
    for (size_t i = 0; i < n;) {
        size_t j = i;
        while (j < n && p[j] >= 0x20 && p[j] < 0x7F) j++;
        if (j < n && p[j] == 0 && j - i >= 2 && j - i < 80) {
            std::string s((const char*)p + i, j - i);
            Dict().emplace(NameHash(s.c_str()), s);
        }
        i = j + 1;
    }
}

// main.dol as LoadDol placed it: every committed page of MEM1.
void DictScanDol() {
    u8* p = (u8*)(uintptr_t)PORT_MEM1_BASE;
    u8* end = p + PORT_MEM1_SIZE;
    while (p < end) {
        MEMORY_BASIC_INFORMATION mbi;
        if (!VirtualQuery(p, &mbi, sizeof(mbi))) break;
        u8* next = (u8*)mbi.BaseAddress + mbi.RegionSize;
        if (mbi.State == MEM_COMMIT && (mbi.Protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE)))
            DictScan(p, (size_t)((next < end ? next : end) - p));
        p = next;
    }
}

std::string Hex32(u32 v) { char b[16]; snprintf(b, sizeof(b), "0x%08X", v); return b; }

std::string HashText(u32 h) {
    auto it = Dict().find(h);
    return it == Dict().end() ? Hex32(h) : it->second;
}

// ---------------------------------------------------------------------------------------- document
enum Kind { K_FILE, K_CONTAINER, K_SECTIONS, K_SECTION, K_HDR, K_SLOT, K_DB, K_TABLE, K_TEXLIST, K_TEX, K_STRINGS, K_STEX, K_PART, K_PBLOCK, K_PLIGHT };   // K_STEX: a texture section (shared_texture.sir)

struct Node {
    std::string label;
    int kind;
    u32 off, size;        // byte range in the file
    int a;                // section, slot offset, table, texture offset in the image
    int parent;
    std::vector<int> kids;
};

struct Field {
    std::string name, type, value;
    u32 off, size;        // in the file
};

struct GameDbView { u8 pad00[0xC]; u8* data; };   // include/game/part.h GameDb

struct Doc {
    std::string path, from, error;
    BOOL zones = FALSE;               // the sections are zone images (levels, arenas, rooms, shared_parts, shared_ui)
    // a .part file: its template zone of shared_parts.sir with the part's blocks written over it
    BOOL part = FALSE;
    std::vector<u8> zone;
    std::vector<MtLight> lights;
    u32 zoneNum = 0;
    std::vector<u8> raw;              // the file as on the disc
    std::vector<Node> nodes;          // [0] is the file
    std::vector<SirSection> secs;
    // global_binary.sir, converted by the loader as the game does
    BOOL converted = FALSE;
    std::vector<u8> hdr, image;
    u32 hdrOff = 0, imgOff = 0;
    u8* db = NULL;                    // table descriptors
    SirStringTable* strings = NULL;

    // File offset of a host pointer into the converted copy, or ~0u.
    u32 Off(const void* p) const {
        const u8* b = (const u8*)p;
        if (!image.empty() && b >= image.data() && b < image.data() + image.size()) return imgOff + (u32)(b - image.data());
        if (!hdr.empty() && b >= hdr.data() && b < hdr.data() + hdr.size()) return hdrOff + (u32)(b - hdr.data());
        return ~0u;
    }
    const GameDbTable* Table(int t) const { return db && t >= 0 && t < GAMEDB_TABLE_COUNT ? (const GameDbTable*)(db + t * GAMEDB_DESC_SIZE) : NULL; }
};

int Add(Doc* d, int parent, int kind, const std::string& label, u32 off, u32 size, int a = 0) {
    Node n{label, kind, off, size, a, parent, {}};
    d->nodes.push_back(n);
    int i = (int)d->nodes.size() - 1;
    if (parent >= 0) d->nodes[parent].kids.push_back(i);
    return i;
}

// What the known slots of global_binary.sir's header hold (sir_loader.h).
const char* SlotName(u32 off) {
    switch (off) {
        case 0x010: case 0x418: return "object pool";
        case 0x824: case 0x828: return "texture";
        case 0x82C: case 0x830: case 0x834: case 0x838: case 0x83C: case 0x840: return "effect definitions";
        case 0x844: return "action table";
        case 0xD94: return "texture list";
        case 0xD98: return "screen list";
        case 0xD9C: return "HUD";
        case 0xDA8: return "string table";
        case 0xDB0: return "UI root";
        case 0xDB4: return "font list";
        case 0xDB8: return "UI draw";
        case 0xDBC: return "UI pad";
        case 0xDC0: return "screen sets";
        case 0xDC4: return "input table";
        case GLOBAL_BINARY_HDR_GAMEDB: return "game database";
    }
    return NULL;
}

// Tables the decompiled code reads at a fixed place of GameDb::data (include/game/part.h); the others have
// only their layout hash.
const char* TableName(int t) {
    switch (t) {
        case 0: return "part action types";   // +0x008
        case 1: return "part actions";        // +0x430
        case 22: return "parts";              // +0x5B78 PartDef*
    }
    return NULL;
}

const char* kGxFormat(u32 f) {
    static const char* const k[] = {"I4", "I8", "IA4", "IA8", "RGB565", "RGB5A3", "RGBA8", "?7", "C4", "C8", "C14X2"};
    return f < 11 ? k[f] : f == 14 ? "CMPR" : "?";
}

// A texture stream section (sir_loader.cpp TextureStreamDims, TextureRecord_ReadFromStream): {"SG21" "WI00", two words, u32 size,
// name, format byte and three more, padding to 4, u16 width, u16 height, pixels, palette}.
u32 StreamTexFormatAt(const u8* d, u32 size) {            // offset of the format byte, or 0
    u32 end = 0x10 + Be32(d + 0x10), p = 0x14;
    if (end > size) return 0;
    while (p < end && d[p]) p++;
    return p + 1 < end ? p + 1 : 0;
}
u32 StreamTexDims(const u8* d, u32 size) {                 // offset of the width, or 0
    if (size < 0x20) return 0;
    u32 rec = Be32(d + 0x10);
    if (rec < 12 || rec > size - 0x10) return 0;
    u32 p = StreamTexFormatAt(d, size);
    if (!p) return 0;
    u32 q = (p + 7) & ~3u;                                   // as TextureRecord_ReadFromStream rounds the cursor (p - 1 + 8)
    return q + 4 <= 0x10 + rec ? q : 0;
}

// ---------------------------------------------------------------------------------------- textures
struct TexRef {
    std::string name;
    u32 w = 0, h = 0, fmt = 0, tlutFmt = 0, mips = 1;
    const u8* data = NULL;            // level 0 in GX layout, as on the disc
    const u8* tlut = NULL;            // big-endian palette entries, or NULL
    u32 bytes = 0;                    // of level 0
    std::vector<u8> tlutCopy;         // a stream texture's palette, padded to the whole GX palette
};

BOOL IsPaletted(u32 fmt) { return fmt == 8 || fmt == 9 || fmt == 10; }
u32 PaletteBytes(u32 fmt) { return fmt == 8 ? 32 : fmt == 9 ? 512 : fmt == 10 ? 0x8000 : 0; }

// A texture stream record as the game builds its header from it: TextureRecord_ReadFromStream reads {engine format, palette
// kind, flags, ...}; Image_InitHeader gives the palette size, Image_AllocData the GX format, the palette format, the
// sizes rounded to powers of two and the mip levels when flag 4 is set. Pixels of every level, then the palette.
BOOL StreamTex(const u8* sec, u32 size, TexRef* t) {
    u32 q = StreamTexDims(sec, size), p = StreamTexFormatAt(sec, size);
    if (!q) return FALSE;
    u32 engine = sec[p], pal = sec[p + 1], flags = sec[p + 2];
    u32 w = (u32)(sec[q] << 8 | sec[q + 1]), h = (u32)(sec[q + 2] << 8 | sec[q + 3]);
    u32 entries = engine == 4 || engine == 11 ? 16 : engine == 5 ? 256 : engine == 12 ? 32 : engine == 13 ? 8 : 0;
    if (entries) {
        t->fmt = engine == 11 ? 8 : 9;
        t->tlutFmt = pal == 4 ? 0 : pal == 6 ? 2 : 1;
    } else {
        switch (engine) {
            case 8: t->fmt = 14; break;  case 15: t->fmt = 0; break;  case 16: t->fmt = 2; break;
            case 17: t->fmt = 1; break;  case 18: t->fmt = 3; break;  case 19: t->fmt = 4; break;
            case 23: t->fmt = 5; break;  default: t->fmt = 6; break;
        }
    }
    u32 levels = 1, total = 0;
    if (flags & 4) {                                         // mip-mapped: powers of two
        u32 lw = 0, lh = 0;
        for (s32 v = (s32)w - 1; v > 0; v >>= 1) lw++;
        for (s32 v = (s32)h - 1; v > 0; v >>= 1) lh++;
        w = 1u << lw; h = 1u << lh;
        levels = (lw < lh ? lw : lh) + 1;
        if (engine == 8) levels = levels >= 3 ? levels - 2 : 1;
    }
    for (u32 i = 0; i < levels; i++) total += PortGxTextureBytes(w >> i ? w >> i : 1, h >> i ? h >> i : 1, t->fmt);
    t->name = (const char*)sec + 0x14;
    t->w = w; t->h = h; t->mips = levels;
    t->data = sec + q + 4;
    t->bytes = PortGxTextureBytes(w, h, t->fmt);
    u32 palBytes = entries * (pal == 3 ? 4 : 2);
    if (q + 4 + total + palBytes > size) return FALSE;
    if (entries) {                                           // the renderer reads a whole C4/C8 palette: pad a short one
        t->tlutCopy.assign(t->data + total, t->data + total + palBytes);
        t->tlutCopy.resize(PaletteBytes(t->fmt) > palBytes ? PaletteBytes(t->fmt) : palBytes, 0);
        t->tlut = t->tlutCopy.data();
    }
    return TRUE;
}

BOOL TexOf(const Doc* d, const Node& n, TexRef* t) {
    if (n.kind == K_TEX) {
        const SirTexture* tx = (const SirTexture*)(d->image.data() + n.a);
        t->name = tx->name; t->w = tx->size[0]; t->h = tx->size[1]; t->fmt = tx->format;
        t->tlutFmt = tx->tlutFormat & 3; t->mips = tx->mipCount ? tx->mipCount : 1;
        t->data = tx->data; t->tlut = IsPaletted(t->fmt) ? tx->palette : NULL;
        if (d->Off(tx->data) == ~0u || (t->tlut && d->Off(t->tlut) == ~0u)) return FALSE;
        t->bytes = PortGxTextureBytes(t->w, t->h, t->fmt);
    } else if (n.kind == K_STEX) {
        if (!StreamTex(d->raw.data() + n.off, n.size, t)) return FALSE;
    } else return FALSE;
    return t->w && t->h && t->w <= 4096 && t->h <= 4096 && (!IsPaletted(t->fmt) || t->tlut);
}

BOOL Decode(const TexRef& t, std::vector<u32>* rgba) {
    rgba->assign((size_t)t.w * t.h, 0);
    return PortGxDecodeTexture(t.data, t.w, t.h, t.fmt, t.tlut, t.tlutFmt, rgba->data());
}

// The name --dump-textures gives it (PortModsDumpTexture): a mod's textures folder matches the content hash in
// it, or <name>.png once renamed.
std::string PackName(const TexRef& t) {
    u64 hash = PortModsTextureHash(t.data, t.bytes, t.tlut, t.tlut ? PaletteBytes(t.fmt) : 0, t.w, t.h, t.fmt);
    std::string clean = t.name;
    for (char& c : clean) if (strchr("\\/:*?\"<>|", c) || (u8)c < 32) c = '_';
    char b[200];
    if (clean.empty()) snprintf(b, sizeof(b), "tex_%ux%u_f%u_%016llX", t.w, t.h, t.fmt, (unsigned long long)hash);
    else snprintf(b, sizeof(b), "tex_%ux%u_f%u_%.80s_%016llX", t.w, t.h, t.fmt, clean.c_str(), (unsigned long long)hash);
    return b;
}

// ---------------------------------------------------------------------------------------- the game's textures, for packs
BOOL ReadDiscFile(const std::string& discPath, std::vector<u8>* out, std::string* from);
// Texture headers (SirTexture) in a section as it is on the disc: headerSize 0x54, a sane size and GX format, a name at
// +0x35. Their pointers are addresses of where the section is loaded: the base is the one that makes the most "next"
// links (+0x28, to the next texture's +0x28) land on another header; the pixel data and palette must then lie in the section.
static void ScanSirTextures(const u8* raw, u32 fileSize, u32 secOff, u32 secSize, const std::string& file, std::vector<MtGameTex>* out) {
    const u8* z = raw + secOff;
    std::vector<u32> heads;
    for (u32 p = 0; p + SIR_TEXTURE_HEADER <= secSize; p += 4) {
        if (Be32(z + p) != SIR_TEXTURE_HEADER) continue;
        u32 w = Be16(z + p + 4), h = Be16(z + p + 6), fmt = z[p + 0x14], mips = z[p + 0x13];
        if (!w || !h || w > 4096 || h > 4096 || mips > 12 || !(fmt <= 6 || (fmt >= 8 && fmt <= 10) || fmt == 14)) continue;
        u32 n = 0;
        while (p + 0x35 + n < secSize && n < 120 && z[p + 0x35 + n] >= 0x20 && z[p + 0x35 + n] < 0x7F) n++;
        if (!n || p + 0x35 + n >= secSize || z[p + 0x35 + n]) continue;
        heads.push_back(p);
    }
    if (heads.empty()) return;
    std::unordered_map<u32, u32> votes;
    for (u32 hd : heads) {
        u32 nx = Be32(z + hd + 0x28);
        if (!nx) continue;
        for (u32 g : heads) if (g != hd) votes[nx - 0x28 - g]++;
    }
    u32 base = 0, best = 0;
    for (auto& kv : votes) if (kv.second > best || (kv.second == best && kv.first < base)) { best = kv.second; base = kv.first; }
    if (!best) {                                             // a lone texture: its pixels follow its header (32-byte aligned)
        u32 hd = heads[0], d = Be32(z + hd + 0x1C);
        u32 n = (u32)strlen((const char*)z + hd + 0x35);
        base = d - ((hd + 0x36 + n + 31) & ~31u);
    }
    for (u32 hd : heads) {
        const u8* t = z + hd;
        MtGameTex g;
        g.file = file;
        g.name = (const char*)t + 0x35;
        g.w = Be16(t + 8); g.h = Be16(t + 10); g.fmt = t[0x14]; g.tlutFmt = t[0x15] & 3; g.mips = t[0x13] ? t[0x13] : 1;
        if (!g.w || !g.h || g.w > 4096 || g.h > 4096) continue;
        u32 d = Be32(t + 0x1C) - base, bytes = PortGxTextureBytes(g.w, g.h, g.fmt);
        if (d >= secSize || bytes > secSize - d) continue;
        g.dataOff = secOff + d; g.dataBytes = bytes;
        if (IsPaletted(g.fmt)) {
            u32 pal = Be32(t + 0x20) - base;
            if (!Be32(t + 0x20) || pal >= secSize) continue;
            g.palOff = secOff + pal;
            g.palBytes = PaletteBytes(g.fmt);
            if (g.palOff + g.palBytes > fileSize) g.palBytes = fileSize - g.palOff;
        }
        out->push_back(g);
    }
}

}  // namespace

void MtScanGameTextures(const u8* raw, u32 n, const std::string& file, std::vector<MtGameTex>* out) {
    const size_t first = out->size();
    s32 count = SirContainerSectionCount(raw, n);
    for (s32 i = 0; i < count; i++) {
        SirSection s = {};
        if (!SirContainerSection(raw, n, i, &s) || !s.size || (u64)s.offset + s.size > n) continue;
        const u8* sec = raw + s.offset;
        if (s.size >= 0x20 && !memcmp(sec, "SG21WI00", 8)) {
            TexRef r;
            if (!StreamTex(sec, s.size, &r)) continue;
            MtGameTex g;
            g.named = false;
            g.file = file; g.name = r.name; g.w = r.w; g.h = r.h; g.fmt = r.fmt; g.tlutFmt = r.tlutFmt; g.mips = r.mips;
            g.dataOff = (u32)(r.data - raw); g.dataBytes = r.bytes;
            if (r.tlut) g.palCopy = r.tlutCopy;
            out->push_back(g);
        } else if (s.type != -1) ScanSirTextures(raw, n, s.offset, s.size, file, out);
    }
    for (size_t i = first; i < out->size(); i++) {
        MtGameTex& g = (*out)[i];
        const u8* pal = g.palCopy.empty() ? (g.palBytes ? raw + g.palOff : NULL) : g.palCopy.data();
        u32 palBytes = g.palCopy.empty() ? g.palBytes : (u32)g.palCopy.size();
        g.hash = PortModsTextureHash(raw + g.dataOff, g.dataBytes, pal, pal ? palBytes : 0, g.w, g.h, g.fmt);
        g.xxh = PortXxh64(raw + g.dataOff, g.dataBytes);
    }
}

bool MtDecodeGameTexture(const u8* raw, u32 n, const MtGameTex& g, std::vector<u32>* rgba) {
    if ((u64)g.dataOff + g.dataBytes > n) return false;
    std::vector<u8> pal = g.palCopy;
    if (pal.empty() && g.palBytes && (u64)g.palOff + g.palBytes <= n) pal.assign(raw + g.palOff, raw + g.palOff + g.palBytes);
    if (IsPaletted(g.fmt)) { if (pal.empty()) return false; pal.resize(std::max<size_t>(pal.size(), PaletteBytes(g.fmt)), 0); }
    rgba->assign((size_t)g.w * g.h, 0);
    return PortGxDecodeTexture(raw + g.dataOff, g.w, g.h, g.fmt, pal.empty() ? NULL : pal.data(), g.tlutFmt, rgba->data()) != 0;
}

std::vector<std::string> MtDiscFiles(void) {
    std::vector<std::string> files;
    std::vector<u8> cat;
    std::string from;
    if (ReadDiscFile("catalog.sir", &cat, &from)) {
        SirCatalog c = {};
        if (SirCatalogConvert(cat.data(), (u32)cat.size(), &c) == SIR_OK)
            for (u32 i = 0; i < c.fileCount; i++) {
                char name[0x39];
                memcpy(name, c.files[i].name, 0x38);
                name[0x38] = 0;
                files.push_back(std::string("streams/") + name);
            }
    }
    return files;
}

bool MtReadDiscFile(const std::string& path, std::vector<u8>* out) {
    std::string from;
    return ReadDiscFile(path, out, &from) != 0;
}

namespace {

// BC1 (opaque) or BC3 (with alpha) DDS of one level, which port_dds.cpp reads. Plain end points: the box of the
// block's colours, then the nearest of the steps. Width and height must be multiples of 4.
u16 To565(u32 c) { return (u16)(((c & 0xF8) << 8) | ((c >> 5) & 0x7E0) | ((c >> 19) & 0x1F)); }
u32 From565x(u16 v) {
    u32 r = v >> 11, g = v >> 5 & 63, b = v & 31;
    return (r << 3 | r >> 2) | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2) << 16;
}
void Bc1Block(const u32* px, u8* out) {
    u32 lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0};
    for (int i = 0; i < 16; i++)
        for (int k = 0; k < 3; k++) { u32 v = px[i] >> (k * 8) & 255; if (v < lo[k]) lo[k] = v; if (v > hi[k]) hi[k] = v; }
    u16 c0 = To565(hi[0] | hi[1] << 8 | hi[2] << 16), c1 = To565(lo[0] | lo[1] << 8 | lo[2] << 16);
    if (c0 < c1) { u16 x = c0; c0 = c1; c1 = x; }
    u32 pal[4] = {From565x(c0), From565x(c1), 0, 0};
    for (int k = 0; k < 3; k++) {
        u32 a = pal[0] >> (k * 8) & 255, b = pal[1] >> (k * 8) & 255;
        pal[2] |= ((2 * a + b) / 3) << (k * 8);
        pal[3] |= ((a + 2 * b) / 3) << (k * 8);
    }
    u32 idx = 0;
    for (int i = 0; i < 16; i++) {
        int best = 0, bestD = 1 << 30;
        for (int j = 0; j < (c0 == c1 ? 1 : 4); j++) {
            int dd = 0;
            for (int k = 0; k < 3; k++) { int e = (int)(px[i] >> (k * 8) & 255) - (int)(pal[j] >> (k * 8) & 255); dd += e * e; }
            if (dd < bestD) { bestD = dd; best = j; }
        }
        idx |= (u32)best << (i * 2);
    }
    out[0] = (u8)c0; out[1] = (u8)(c0 >> 8); out[2] = (u8)c1; out[3] = (u8)(c1 >> 8);
    memcpy(out + 4, &idx, 4);
}
void AlphaBlock(const u32* px, u8* out) {
    static const u8 kCode[8] = {0, 2, 3, 4, 5, 6, 7, 1};    // step 0 is a0, step 7 is a1
    u32 lo = 255, hi = 0;
    for (int i = 0; i < 16; i++) { u32 a = px[i] >> 24; if (a < lo) lo = a; if (a > hi) hi = a; }
    out[0] = (u8)hi; out[1] = (u8)lo;
    u64 bits = 0;
    for (int i = 0; i < 16; i++) {
        u32 a = px[i] >> 24, step = hi == lo ? 0 : ((hi - a) * 7 + (hi - lo) / 2) / (hi - lo);
        bits |= (u64)kCode[step] << (i * 3);
    }
    for (int k = 0; k < 6; k++) out[2 + k] = (u8)(bits >> (k * 8));
}
BOOL WriteDds(const char* path, const u32* rgba, u32 w, u32 h) {
    if (!w || !h || (w & 3) || (h & 3)) return FALSE;
    BOOL alpha = FALSE;
    for (u32 i = 0; i < w * h && !alpha; i++) alpha = (rgba[i] >> 24) != 255;
    u32 blockBytes = alpha ? 16 : 8;
    std::vector<u8> data((size_t)(w / 4) * (h / 4) * blockBytes);
    u8* o = data.data();
    for (u32 by = 0; by < h; by += 4)
        for (u32 bx = 0; bx < w; bx += 4, o += blockBytes) {
            u32 px[16];
            for (u32 y = 0; y < 4; y++) for (u32 x = 0; x < 4; x++) px[y * 4 + x] = rgba[(by + y) * w + bx + x];
            if (alpha) { AlphaBlock(px, o); Bc1Block(px, o + 8); }
            else Bc1Block(px, o);
        }
    u8 head[128] = {};
    auto le = [&](u32 off, u32 v) { memcpy(head + off, &v, 4); };
    memcpy(head, "DDS ", 4);
    le(4, 124); le(8, 0x1 | 0x2 | 0x4 | 0x1000 | 0x80000); le(12, h); le(16, w); le(20, (u32)data.size()); le(28, 1);
    le(76, 32); le(80, 4); memcpy(head + 84, alpha ? "DXT5" : "DXT1", 4); le(108, 0x1000);
    FILE* f = fopen(path, "wb");
    if (!f) return FALSE;
    BOOL ok = fwrite(head, 1, 128, f) == 128 && fwrite(data.data(), 1, data.size(), f) == data.size();
    fclose(f);
    return ok;
}

// Writes <dir>\<pack name>.png (and .dds when it can); the message for the status line.
std::string ExportTexture(const TexRef& t, const char* dir, BOOL dds) {
    std::vector<u32> rgba;
    if (!Decode(t, &rgba)) return "this texture format is not decoded";
    CreateDirectoryA(dir, NULL);
    std::string base = std::string(dir) + "\\" + PackName(t);
    if (!PortPngWrite((base + ".png").c_str(), rgba.data(), t.w, t.h)) return "cannot write " + base + ".png";
    if (dds && !WriteDds((base + ".dds").c_str(), rgba.data(), t.w, t.h)) return "wrote " + base + ".png (no DDS: the size is not a multiple of 4)";
    return "wrote " + base + (dds ? ".png and .dds" : ".png");
}

std::string SectionLabel(int i, const SirSection& s, BOOL level) {
    char b[96];
    const char* what = s.type == -1 ? "header block" : s.type == 0 ? (level ? "zone 0" : "image") : NULL;
    if (what) snprintf(b, sizeof(b), "section %d: %s, 0x%X bytes", i, what, s.size);
    else snprintf(b, sizeof(b), "section %d: %s %d, 0x%X bytes", i, level ? "zone" : "type", s.type, s.size);
    return b;
}

void BuildGlobalBinary(Doc* d, int root) {
    const SirSection& hs = d->secs[0];
    const SirSection& is = d->secs[1];
    d->hdrOff = hs.offset;
    d->imgOff = is.offset;
    d->hdr.assign(d->raw.begin() + hs.offset, d->raw.begin() + hs.offset + GLOBAL_BINARY_HDR_SIZE);
    d->image.assign(d->raw.begin() + is.offset, d->raw.begin() + is.offset + is.size);
    SirReloc r;
    SirRelocInit(&r, NULL, NULL);
    s32 fail = -1;
    void (*note)(const void*, const char*) = gSirTextureNote;
    gSirTextureNote = NULL;                              // not the game's textures: the renderer must not learn their names
    SirError e = GlobalBinaryConvert(&r, d->hdr.data(), d->image.data(), is.size, &fail);
    gSirTextureNote = note;
    if (e != SIR_OK) {
        char b[160];
        snprintf(b, sizeof(b), "the loader refuses it: %s (table %d)", SirErrorText(e), fail);
        d->error = b;
        d->hdr.clear(); d->image.clear();
        return;
    }
    d->converted = TRUE;
    // Header slots, from the disc bytes (Wii addresses).
    int hn = Add(d, root, K_HDR, "header slots", hs.offset, GLOBAL_BINARY_HDR_SIZE);
    for (u32 off = 0; off < GLOBAL_BINARY_HDR_SIZE; off += 4) {
        u32 v = Be32(&d->raw[hs.offset + off]);
        if (!v) continue;
        char b[96];
        const char* name = SlotName(off);
        snprintf(b, sizeof(b), "0x%03X %s%s%s", off, name ? name : "", name ? " " : "", Hex32(v).c_str());
        Add(d, hn, K_SLOT, b, hs.offset + off, 4, (int)off);
    }
    GameDbView* gdb = NULL;
    memcpy(&gdb, d->hdr.data() + GLOBAL_BINARY_HDR_GAMEDB, 4);
    if (gdb && d->Off(gdb) != ~0u && d->Off(gdb->data) != ~0u) {
        d->db = gdb->data;
        int dn = Add(d, root, K_DB, "game database (42 tables)", d->Off(d->db), GAMEDB_TABLE_COUNT * GAMEDB_DESC_SIZE);
        for (int t = 0; t < GAMEDB_TABLE_COUNT; t++) {
            const GameDbTable* tb = d->Table(t);
            char b[160];
            const char* name = TableName(t);
            snprintf(b, sizeof(b), "table %d: %s (%u rows, %u columns)", t, name ? name : HashText(tb->layoutHash).c_str(), tb->count, tb->fieldCount);
            Add(d, dn, K_TABLE, b, d->Off(tb), GAMEDB_DESC_SIZE, t);
        }
    }
    u8* texHead = NULL;
    memcpy(&texHead, d->hdr.data() + 0xD94, 4);
    if (texHead && d->Off(texHead) != ~0u) {
        const SirTextureList* list = (const SirTextureList*)(texHead + 4);
        char b[96];
        snprintf(b, sizeof(b), "textures (%u)", list->count);
        int tn = Add(d, root, K_TEXLIST, b, d->Off(list), sizeof(SirTextureList));
        u32 n = 0;
        for (u8* node = list->head; node && d->Off(node) != ~0u && n < list->count; node = ((SirTexture*)(node - SIR_TEXTURE_NODE))->next, n++) {
            const SirTexture* tx = (const SirTexture*)(node - SIR_TEXTURE_NODE);
            snprintf(b, sizeof(b), "%.48s  %ux%u %s", tx->name, tx->size[0], tx->size[1], kGxFormat(tx->format));
            Add(d, tn, K_TEX, b, d->Off(tx), SIR_TEXTURE_HEADER, (int)(d->Off(tx) - d->imgOff));
        }
    }
    memcpy(&d->strings, d->hdr.data() + 0xDA8, 4);
    if (d->strings && d->Off(d->strings) != ~0u) {
        char b[64];
        snprintf(b, sizeof(b), "string table (%u)", d->strings->count);
        Add(d, root, K_STRINGS, b, d->Off(d->strings), sizeof(SirStringTable));
        for (u32 i = 0; i < d->strings->count; i++)
            if (d->Off(d->strings->strings[i]) != ~0u) Dict().emplace(NameHash(d->strings->strings[i]), d->strings->strings[i]);
    } else d->strings = NULL;
}

BOOL ReadDiscFile(const std::string& discPath, std::vector<u8>* out, std::string* from);
u32 Le32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }
f32 LeF(const u8* p) { f32 v; memcpy(&v, p, 4); return v; }

// A mod's .part (tools/mods/blackhole/build_mod.py, read by port_mod_parts.cpp): the template zone of the player's
// shared_parts.sir, then the part's blocks written over it as the port does: kind 0 bytes, kind 1 the address of
// zone + target in a big-endian word, kind 2 draws of light.
void BuildPart(Doc* d, int root) {
    const u8* f = d->raw.data();
    u32 n = (u32)d->raw.size();
    if (n < 0x108 || memcmp(f, "MLP1", 4) || (Le32(f + 4) != 1 && Le32(f + 4) != 2)) { d->error = "not a .part file (MLP1, version 1 or 2)"; return; }
    char key[33];
    memcpy(key, f + 8, 32);
    key[32] = 0;
    u32 zoneSize = Le32(f + 0x3C);
    d->zoneNum = Le32(f + 0x34);
    Add(d, root, K_PART, std::string("part ") + key, 0, 0x108);
    u32 count = Le32(f + 0x104), o = 0x108;
    char b[160];
    snprintf(b, sizeof(b), "blocks (%u)", count);
    int bn = Add(d, root, K_SECTIONS, b, 0x104, 4);
    struct Blk { u32 kind, off, size, at; };
    std::vector<Blk> blocks;
    for (u32 i = 0; i < count; i++) {
        if (o + 12 > n) { d->error = "the blocks run past the end of the file"; return; }
        Blk k = {Le32(f + o), Le32(f + o + 4), Le32(f + o + 8), o + 12};
        if (k.at + k.size > n || k.kind > 5) { d->error = "a block runs past the end of the file, or has an unknown kind"; return; }
        if (k.kind == 3 && k.size >= 16) {                  // an attack's effect: the port draws it in a fight (port_mod_parts.cpp)
            snprintf(b, sizeof(b), "attack %u's effect: %u vertices in %u strips, %u groups", k.off, Le32(f + k.at) / 24, Le32(f + k.at + 4),
                     Le32(f + k.at + 8));
            Add(d, bn, K_PBLOCK, b, o, 12 + k.size, (int)blocks.size());
        } else if (k.kind == 4 && k.size >= 16) {           // an attack's animation: the port plays it on the limb's bones
            snprintf(b, sizeof(b), "attack %u's animation: %u bone track(s), %u keys", k.off, Le32(f + k.at), Le32(f + k.at + 4));
            Add(d, bn, K_PBLOCK, b, o, 12 + k.size, (int)blocks.size());
        } else if (k.kind == 5 && k.size >= 48) {           // an attack effect's animation: groups' timing, particles, shake, flash
            snprintf(b, sizeof(b), "attack %u's effect animation: %u group(s)%s", k.off, Le32(f + k.at),
                     (Le32(f + k.at + 4) & 1) ? ", solid over the light" : "");
            Add(d, bn, K_PBLOCK, b, o, 12 + k.size, (int)blocks.size());
        } else if (k.kind == 2 && k.size == 56) {
            const u8* l = f + k.at;
            MtLight ml = {Le32(l), Le32(l + 4), Le32(l + 12), {LeF(l + 44), LeF(l + 48)}, (Le32(l + 8) & 1) != 0};
            snprintf(b, sizeof(b), "light %u: draws %06X-%06X, picture at %06X%s", (u32)d->lights.size(), ml.first, ml.end, ml.texture,
                     ml.billboard ? ", billboard" : "");
            Add(d, bn, K_PLIGHT, b, o, 12 + k.size, (int)d->lights.size());
            d->lights.push_back(ml);
        } else {
            snprintf(b, sizeof(b), k.kind == 0 ? "bytes: 0x%X at zone +%06X" : "addresses: %u words", k.kind == 0 ? k.size : k.size / 8, k.off);
            Add(d, bn, K_PBLOCK, b, o, 12 + k.size, (int)blocks.size());
        }
        blocks.push_back(k);
        o = k.at + ((k.size + 3) & ~3u);
    }
    // The template, from the disc (or a mod's shared_parts.sir).
    std::vector<u8> sp;
    std::string from;
    if (!ReadDiscFile("streams/shared_parts.sir", &sp, &from)) { d->error = "cannot read shared_parts.sir"; return; }
    s32 secs = SirContainerSectionCount(sp.data(), (u32)sp.size());
    SirSection sec = {};
    BOOL found = FALSE;
    for (s32 i = 0; i < secs && !found; i++) found = SirContainerSection(sp.data(), (u32)sp.size(), i, &sec) && sec.type == (s32)d->zoneNum;
    if (!found) { snprintf(b, sizeof(b), "shared_parts.sir has no zone %u", d->zoneNum); d->error = b; return; }
    if (sec.size != zoneSize) {
        snprintf(b, sizeof(b), "the template zone %u is 0x%X bytes, the part expects 0x%X (another disc version?)", d->zoneNum, sec.size, zoneSize);
        d->error = b;
        return;
    }
    d->zone.assign(sp.begin() + sec.offset, sp.begin() + sec.offset + sec.size);
    MtZone tz;
    if (!MtZoneScan(d->zone.data(), zoneSize, &tz)) { d->error = "the template zone has no model: " + tz.error; d->zone.clear(); return; }
    for (const Blk& k : blocks) {
        if (k.kind == 0 && k.off <= zoneSize && k.size <= zoneSize - k.off) memcpy(&d->zone[k.off], f + k.at, k.size);
        for (u32 j = 0; k.kind == 1 && j + 8 <= k.size; j += 8) {
            u32 where = Le32(f + k.at + j), target = Le32(f + k.at + j + 4), a = tz.base + target;
            if (where + 4 > zoneSize || target >= zoneSize) continue;
            u8* w = &d->zone[where];
            w[0] = (u8)(a >> 24); w[1] = (u8)(a >> 16); w[2] = (u8)(a >> 8); w[3] = (u8)a;
        }
    }
    d->part = TRUE;
}

Doc* BuildDoc(const std::string& path, const std::string& from, std::vector<u8>&& bytes) {
    Doc* d = new Doc;
    d->path = path;
    d->from = from;
    d->raw = std::move(bytes);
    u32 n = (u32)d->raw.size();
    const char* base = strrchr(path.c_str(), '/');
    base = base ? base + 1 : path.c_str();
    int root = Add(d, -1, K_FILE, base, 0, n);
    if (strlen(base) > 5 && !_stricmp(base + strlen(base) - 5, ".part")) { BuildPart(d, root); return d; }
    s32 count = SirContainerSectionCount(d->raw.data(), n);
    if (count < 0) { d->error = "not a .sir container (no PNP0 header)"; return d; }
    DictScan(d->raw.data(), d->raw.size());
    Add(d, root, K_CONTAINER, "container header", 0, SIR_SECTION_TABLE);
    BOOL level = strstr(base, "_level") || strstr(base, "_arena") || strstr(base, "castle_") || strstr(base, "trouble_scope") ||
                 strstr(base, "shared_parts") || strstr(base, "shared_ui");
    d->zones = level;
    char b[64];
    snprintf(b, sizeof(b), "sections (%d)", count);
    int sn = Add(d, root, K_SECTIONS, b, SIR_SECTION_TABLE, (u32)count * SIR_SECTION_ENTRY);
    for (s32 i = 0; i < count; i++) {
        SirSection s = {};
        if (!SirContainerSection(d->raw.data(), n, i, &s)) { d->error = "a section lies outside the file"; s.offset = s.size = 0; }
        d->secs.push_back(s);
        std::string label = SectionLabel(i, s, level);
        int kind = K_SECTION;
        const u8* sec = d->raw.data() + s.offset;
        u32 q = s.size >= 0x20 && !memcmp(sec, "SG21WI00", 8) ? StreamTexDims(sec, s.size) : 0;
        if (q) {                                             // a texture of its own: name, size, format
            char lb[160];
            TexRef r;
            if (StreamTex(sec, s.size, &r)) snprintf(lb, sizeof(lb), "%.60s  %ux%u %s", r.name.c_str(), r.w, r.h, kGxFormat(r.fmt));
            else snprintf(lb, sizeof(lb), "%.60s  (texture record not understood)", (const char*)sec + 0x14);
            label = lb;
            kind = K_STEX;
        }
        Add(d, sn, kind, label, s.offset, s.size, i);
    }
    if (!strcmp(base, "global_binary.sir") && count == 2 && d->secs[0].type == -1 && d->secs[0].size == GLOBAL_BINARY_HDR_SIZE &&
        d->secs[1].type == 0 && d->secs[1].size)
        BuildGlobalBinary(d, root);
    return d;
}

// ---------------------------------------------------------------------------------------- files
u64 FileTime(const char* path) {
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &a)) return 0;
    return (u64)a.ftLastWriteTime.dwHighDateTime << 32 | a.ftLastWriteTime.dwLowDateTime | (u64)a.nFileSizeLow << 1;
}

std::string Lower(std::string s) { for (char& c : s) c = (char)tolower((u8)c); return s; }

BOOL ReadHost(const char* path, std::vector<u8>* out) {
    FILE* f = fopen(path, "rb");
    if (!f) return FALSE;
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    out->resize(len > 0 ? (size_t)len : 0);
    BOOL ok = len >= 0 && fread(out->data(), 1, out->size(), f) == out->size();
    fclose(f);
    return ok;
}

// A file of the disc by its path ("streams/global_binary.sir"): the last enabled mod's copy, else the disc.
BOOL ReadDiscFile(const std::string& discPath, std::vector<u8>* out, std::string* from) {
    char host[MAX_PATH];
    const char* mod = NULL;
    if (!gPortOptions.noMods && PortModsFindFile(discPath.c_str(), host, sizeof(host), &mod) && ReadHost(host, out)) {
        *from = std::string("mod ") + (mod ? mod : "?");
        return TRUE;
    }
    if (PortDiscIsOpen()) {
        u64 off;
        u32 size;
        if (!PortDiscFind(discPath.c_str(), &off, &size)) return FALSE;
        out->resize(size);
        *from = "disc image";
        return PortDiscRead(off, out->data(), size);
    }
    if (!gPortOptions.dataDir) return FALSE;
    std::string p = std::string(gPortOptions.dataDir) + "\\files\\" + discPath;
    for (char& c : p) if (c == '/') c = '\\';
    *from = "extracted disc";
    return ReadHost(p.c_str(), out);
}

// The picture settings of the Monster Constructor's room, for the game view's exposure: 0xA0 bytes of the level's
// world header (+0x1A80), as in the player's file. NULL without it.
// A level's own picture settings: the same 0xA0 bytes in its file's header section.
const u8* LevelPicture(const Doc* d) {
    SirSection s = {};
    if (!SirContainerSection(d->raw.data(), (u32)d->raw.size(), 0, &s) || s.type != -1 || s.size < 0x1B20 || (u64)s.offset + s.size > d->raw.size())
        return NULL;
    return d->raw.data() + s.offset + 0x1A80;
}

// A zone's slot in a level's header block (LEVEL_HEADER_SLOTS, a slot every gZoneResourceSize bytes), as in the file.
const u8* LevelSlot(const Doc* d, int zone) {
    SirSection s = {};
    if (zone < 0 || !SirContainerSection(d->raw.data(), (u32)d->raw.size(), 0, &s) || s.type != -1 || (u64)s.offset + s.size > d->raw.size())
        return NULL;
    const u8* h = d->raw.data() + s.offset;
    if (s.size < LEVEL_HEADER_SLOTS + 0x118) return NULL;
    const u32 first = Be32(h + LEVEL_HEADER_SLOTS + 0x114);   // World_LayoutZoneTables: each slot's first table at slot + 0x140
    u32 stride = 0;
    for (u32 k = LEVEL_SLOT_MIN_SIZE; k <= LEVEL_SLOT_MAX_SIZE && !stride; k += 4)
        if ((u64)LEVEL_HEADER_SLOTS + k + 0x118 <= s.size && Be32(h + LEVEL_HEADER_SLOTS + k + 0x114) == first + k) stride = k;
    if (!stride || (u64)LEVEL_HEADER_SLOTS + (u64)(zone + 1) * stride > s.size) return NULL;
    return h + LEVEL_HEADER_SLOTS + zone * stride;
}

// The fog of a level's zone, as the game applies it (fn_80133E60, ZoneLightAppend, Fog_ApplyRecord): its slot holds the
// colour at +0x30 and the range at +0x40 / +0x44, used when +0x18 is set. The game blends the slots of the zones around
// the player; the tool takes the shown zone's.
bool LevelFog(const Doc* d, int zone, f32* fog) {
    const u8* slot = LevelSlot(d, zone);
    if (!slot || !Be32(slot + 0x18)) return false;
    for (int k = 0; k < 6; k++) { u32 w = Be32(slot + 0x30 + k * 4); memcpy(&fog[k], &w, 4); }   // colour, start, end
    return fog[5] > fog[4] && fog[4] >= 0;
}

const u32 kZone0Base = 0x90540000u;   // where zone 0 of every level file is loaded

// Where a level is seen from at first. The game shows a level that is entered from one of its locators (header +0x24 how
// many, +0x28 their address in zone 0: {hash, -, position, turn}) towards another (Session_SetupLevelCamera): the big levels
// have a pair for their introduction, the rooms and arenas "camera_location" and "camera_target". Some look at the sky or
// into the fog, and some levels have none: then the view that shows most (MtSight), from the junctions the player walks
// along (header +0x38 their addresses, +0x3C how many), or around the middle of the zone.
void LevelCamera(const Doc* d, int zone, const MtZone& z, MtCamera* cam) {
    static const u32 kPairs[2][2] = {{0x4A9DC9E2u, 0x56D1FD27u}, {0x834C7963u, 0xAAE1A370u}};
    const f32 kEnough = 0.3f;                                      // of the picture
    cam->zUp = true;
    const u8* slot = LevelSlot(d, zone);
    SirSection s = {};
    if (zone < 1 || !slot || z.draws.empty() || !SirContainerSection(d->raw.data(), (u32)d->raw.size(), 0, &s)) return;
    const u8* h = d->raw.data() + s.offset;
    // An address of the shown zone or zone 0 in the file, or NULL.
    auto at = [&](u32 addr, u64 need) -> const u8* {
        SirSection q = {};
        for (s32 i = 1; i < SirContainerSectionCount(d->raw.data(), (u32)d->raw.size()); i++) {
            if (!SirContainerSection(d->raw.data(), (u32)d->raw.size(), i, &q) || (q.type != 0 && q.type != zone)) continue;
            const u32 o = addr - (q.type == 0 ? kZone0Base : z.base);
            if (!(o & 3) && o + need <= q.size && (u64)q.offset + q.size <= d->raw.size()) return d->raw.data() + q.offset + o;
        }
        return NULL;
    };
    auto vec = [](const u8* p, f32* out) { for (int k = 0; k < 3; k++) { const u32 v = Be32(p + k * 4); memcpy(&out[k], &v, 4); } };
    f32 fog[6];
    const f32 reach = LevelFog(d, zone, fog) ? fog[5] * 0.8f : 1000.0f;
    const MtSight sight(z);
    int best = -1;
    f32 bestEye[3], bestTo[3];
    auto consider = [&](const f32* eye, const f32* to, f32 least) {
        f32 filled;
        const int score = sight.Score(eye, to, reach, true, &filled);
        if (score > best && filled >= least) { best = score; memcpy(bestEye, eye, sizeof(bestEye)); memcpy(bestTo, to, sizeof(bestTo)); }
    };
    const u32 count = Be32(h + 0x24);
    const u8* locators = count < 0x10000 ? at(Be32(h + 0x28), (u64)count * 0x20) : NULL;
    for (int i = 0; i < 2 && locators; i++) {
        const u8 *from = NULL, *to = NULL;
        for (u32 k = 0; k < count; k++) {
            if (Be32(locators + k * 0x20) == kPairs[i][0]) from = locators + k * 0x20 + 8;
            if (Be32(locators + k * 0x20) == kPairs[i][1]) to = locators + k * 0x20 + 8;
        }
        if (!from || !to) continue;
        f32 eye[3], mid[3];
        vec(from, eye);
        vec(to, mid);
        consider(eye, mid, kEnough);
    }
    // castle_welding is nothing but entities, the plates (all at the origin; the game lays them in a row): its camera
    // hangs 11.25 over them (Welding_SetupCamera). Here a little to the side, over the middle of the first.
    size_t fixed = 0;
    for (bool placed : z.meshPlaced) fixed += !placed;
    if (!locators && !Be32(h + 0x3C) && z.entities.size() > 4 * fixed) {
        const f32 eye[3] = {2.6f, 11.25f, 0}, plate[3] = {2.6f, 0, 0};
        consider(eye, plate, kEnough);
    }
    if (best < 0) {
        struct Spot { int score; f32 eye[3], to[3]; };
        std::vector<Spot> spots;                                   // all seen with few rays, the best of them with more
        auto spot = [&](const f32* eye, const f32* to) {
            f32 filled;
            Spot p = {sight.Score(eye, to, reach, false, &filled)};
            memcpy(p.eye, eye, sizeof(p.eye));
            memcpy(p.to, to, sizeof(p.to));
            spots.push_back(p);
        };
        const u32 junctions = Be32(h + 0x3C);
        const u8* list = junctions && junctions < 0x10000 ? at(Be32(h + 0x38), (u64)junctions * 4) : NULL;
        const u32 step = junctions / 16 + 1;                       // some of them are enough
        for (u32 i = 0; list && i < junctions; i += step) {
            const u8* j = at(Be32(list + i * 4), 0xDC);
            if (!j) continue;
            f32 eye[3];
            vec(j + 0x18, eye);
            eye[2] += 2.5f;                                        // over the player's head
            for (int turn = 0; turn < 8; turn++) {
                const f32 a = turn * 0.785398f, to[3] = {eye[0] + 6 * cosf(a), eye[1] + 6 * sinf(a), eye[2] - 0.8f};
                spot(eye, to);
            }
        }
        f32 mid[3], half[3];
        vec(slot, mid);
        vec(slot + 0xC, half);
        const f32 down[3] = {0, 0, -1}, top[3] = {mid[0], mid[1], mid[2] + 3};
        const f32 floor = sight.Hit(top, down, 1000);
        for (int ring = 0; !list && ring < 2; ring++)
            for (int turn = 0; turn < 8; turn++) {
                const f32 a = turn * 0.785398f, r = (half[0] < half[1] ? half[0] : half[1]) * (ring ? 0.5f : 0.25f);
                const f32 ground = floor >= 0 ? top[2] - floor : mid[2];
                const f32 eye[3] = {mid[0] + r * cosf(a), mid[1] + r * sinf(a), ground + 3}, to[3] = {mid[0], mid[1], ground + 1.5f};
                spot(eye, to);
            }
        std::stable_sort(spots.begin(), spots.end(), [](const Spot& a, const Spot& b) { return a.score > b.score; });
        for (size_t i = 0; i < spots.size() && i < 12; i++) consider(spots[i].eye, spots[i].to, 0);
    }
    if (best > 0) MtLookFrom(cam, bestEye, bestTo);
}

// A level's zone 0 in its file, and what its objects start with (MtObjectStarts).
const u8* LevelZone0(const Doc* d, u32* size) {
    SirSection s = {};
    for (s32 i = 1; i < SirContainerSectionCount(d->raw.data(), (u32)d->raw.size()); i++)
        if (SirContainerSection(d->raw.data(), (u32)d->raw.size(), i, &s) && s.type == 0 && (u64)s.offset + s.size <= d->raw.size()) {
            *size = s.size;
            return d->raw.data() + s.offset;
        }
    return NULL;
}
void LevelObjectStarts(const Doc* d, const u8* zb, u32 zs, MtZone* z) {
    MtLevelBytes b = {zb, zs, z->base, NULL, 0, kZone0Base, NULL, d, 0};
    // The Grand Hall is location 7, the only one a start script asks for (its emblem glows there, not in the Command Room).
    if (d->path.find("castle_atrium.") != std::string::npos) b.location = 7;
    b.zone0 = LevelZone0(d, &b.zone0Size);
    b.scripts = [](const void* of, int zone) { const u8* slot = LevelSlot((const Doc*)of, zone); return slot ? Be32(slot + 0xD4) : 0; };
    MtObjectStarts(b, z);
}

// The effects placed in a level's zone (WorldOnZoneLoaded): its slot's +0x80 leads to +0x9C pointers to records {the
// effect's hash, position, direction, instance} in the zone's image; the effect library (header +0x7C count, +0x80
// address, +0x84 sorted) lies in zone 0, which every level file loads at the same address. With `objects` also those
// its objects start with.
bool LevelEffects(const Doc* d, int zone, const u8* zb, u32 zs, const MtZone& z, bool objects, MtEffects* fx) {
    const u32 base = z.base;
    const u8* slot = LevelSlot(d, zone);
    SirSection s = {};
    if (!slot || !SirContainerSection(d->raw.data(), (u32)d->raw.size(), 0, &s)) return false;
    const u8* h = d->raw.data() + s.offset;
    fx->count = Be32(h + 0x7C);
    fx->library = Be32(h + 0x80);
    fx->sorted = h[0x84] != 0;
    const u32 count = Be32(slot + 0x9C), list = Be32(slot + 0x80) - base;
    if (!fx->count) return false;
    for (size_t i = 0; objects && i < z.objectEffects.size(); i++) {
        MtEffect e = {};
        e.hash = z.objectEffects[i].hash;
        e.object = (s32)i;
        fx->placed.push_back(e);
    }
    const bool none = !count || (list & 3) || count > zs / 4 || (u64)list + count * 4 > zs;
    if (none && fx->placed.empty()) return false;
    fx->zone0 = LevelZone0(d, &fx->zone0Size);
    fx->zone0Base = kZone0Base;
    if (!fx->zone0) return false;
    for (u32 i = 0; !none && i < count; i++) {
        const u32 rec = Be32(zb + list + i * 4) - base;
        if ((rec & 3) || (u64)rec + 0x20 > zs) continue;                // an empty entry, too
        MtEffect e;
        e.object = -1;
        e.hash = Be32(zb + rec);
        for (int k = 0; k < 3; k++) {
            u32 w = Be32(zb + rec + 4 + k * 4); memcpy(&e.pos[k], &w, 4);
            w = Be32(zb + rec + 0x10 + k * 4); memcpy(&e.dir[k], &w, 4);
        }
        fx->placed.push_back(e);
    }
    return !fx->placed.empty();
}

const u8* RoomLight(void) {
    static std::vector<u8> room;
    static BOOL tried;
    if (!tried) {
        tried = TRUE;
        std::vector<u8> f;
        std::string from;
        SirSection s = {};
        if (ReadDiscFile("streams/castle_operating_theatre.sir", &f, &from) && SirContainerSectionCount(f.data(), (u32)f.size()) > 0 &&
            SirContainerSection(f.data(), (u32)f.size(), 0, &s) && s.type == -1 && s.size >= 0x1B20 && (u64)s.offset + s.size <= f.size())
            room.assign(f.begin() + s.offset + 0x1A80, f.begin() + s.offset + 0x1B20);
    }
    return room.empty() ? NULL : room.data();
}

enum { WS_START, WS_FILES, WS_LEVELS, WS_PARTS, WS_MODFILES, WS_TEXPACK, WS_COUNT };   // the workspaces of the top bar

struct Tool {
    std::vector<std::string> files;   // disc paths of the .sir files
    Doc* doc = NULL;
    int sel = 0;                      // node
    int row = -1;                     // table row / string id picked in the details
    int hover = -1;                   // field under the mouse
    std::string filter, status;
    int openFrames = 0;               // frames that open the tree down to the selection
    HWND wnd = NULL;
    BOOL quit = FALSE;
    u32 resizeW = 0, resizeH = 0;
    // texture view
    ID3D11Device* dev = NULL;
    ID3D11ShaderResourceView* srv = NULL;
    const Doc* texDoc = NULL;
    int texNode = -1;
    u32 texW = 0, texH = 0;
    f32 zoom = 0;                     // 0: fit
    char exportDir[MAX_PATH] = "";
    std::unordered_map<int, ID3D11ShaderResourceView*> thumbs;   // node -> picture, for the gallery of the open file
    // model view
    ID3D11DeviceContext* ctx = NULL;
    MtView* view = NULL;
    MtZone zone;
    const Doc* zoneDoc = NULL;
    int zoneNode = -1;
    int batch = -1;                   // -1: the whole zone
    MtCamera cam, first;                                       // first: where the shown zone is seen from at first
    std::string openPath;
    u64 openTime = 0;                 // a file from outside the disc: its time, to reload it when it changes
    int reloads = 0;
    int ws = WS_START;                // the workspace shown
    bool showHex = true;              // the bytes beside the fields (Files)
    bool focusFilter = false;         // Ctrl+F: the file filter takes the keyboard
    int dialogOpen = 0;               // a dialog to open this frame (DLG_*)
    std::string dropped;              // a file dropped on the window, opened at the next frame
};

ID3D11ShaderResourceView* MakeSrv(ID3D11Device* dev, const TexRef& r) {
    std::vector<u32> rgba;
    if (!dev || !Decode(r, &rgba)) return NULL;
    D3D11_TEXTURE2D_DESC td = {};
    td.Width = r.w; td.Height = r.h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_IMMUTABLE; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA sd = {rgba.data(), r.w * 4, 0};
    ID3D11Texture2D* tx = NULL;
    ID3D11ShaderResourceView* srv = NULL;
    if (SUCCEEDED(dev->CreateTexture2D(&td, &sd, &tx))) {
        dev->CreateShaderResourceView(tx, NULL, &srv);
        tx->Release();
    }
    return srv;
}

void DropThumbs(struct Tool* t);
Tool* sTool;

void ListFiles(Tool* t) {
    t->files.clear();
    std::vector<u8> cat;
    std::string from;
    if (ReadDiscFile("catalog.sir", &cat, &from)) {
        SirCatalog c = {};
        if (SirCatalogConvert(cat.data(), (u32)cat.size(), &c) == SIR_OK)
            for (u32 i = 0; i < c.fileCount; i++) {
                char name[0x39];
                memcpy(name, c.files[i].name, 0x38);
                name[0x38] = 0;
                t->files.push_back(std::string("streams/") + name);
            }
    }
    t->files.push_back("catalog.sir");
    // The parts of every mod folder (their own files: shown and watched, never written).
    WIN32_FIND_DATAA fd, pd;
    std::string mods = PortModsDir();
    HANDLE h = FindFirstFileA((mods + "\\*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.') continue;
            std::string dir = mods + "\\" + fd.cFileName + "\\parts\\";
            HANDLE q = FindFirstFileA((dir + "*.part").c_str(), &pd);
            if (q == INVALID_HANDLE_VALUE) continue;
            do {
                std::string full = dir + pd.cFileName;
                for (char& c : full) if (c == '\\') c = '/';
                t->files.push_back(full);
            } while (FindNextFileA(q, &pd));
            FindClose(q);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

void OpenDoc(Tool* t, const std::string& path) {
    std::vector<u8> bytes;
    std::string from;
    BOOL ok = ReadDiscFile(path, &bytes, &from);
    if (!ok && ReadHost(path.c_str(), &bytes)) { ok = TRUE; from = "file"; }
    if (!ok) { t->status = "cannot read " + path; return; }
    std::string p = path;
    for (char& c : p) if (c == '\\') c = '/';
    DropThumbs(t);
    delete t->doc;
    t->doc = BuildDoc(p, from, std::move(bytes));
    t->sel = 0;
    t->row = -1;
    t->status = t->doc->error;
    t->openPath = path;
    t->openTime = from == "file" ? FileTime(path.c_str()) : 0;
}

// A .part (or any file opened from outside the disc) changed on disk: open it again where it was.
void ReloadIfChanged(Tool* t) {
    if (!t->openTime) return;
    u64 now = FileTime(t->openPath.c_str());
    if (!now || now == t->openTime) return;
    std::string label = t->doc ? t->doc->nodes[t->sel].label : "";
    int batch = t->batch;
    MtCamera cam = t->cam;
    OpenDoc(t, t->openPath);
    if (!t->doc) return;
    for (size_t i = 0; i < t->doc->nodes.size(); i++) if (t->doc->nodes[i].label == label) { t->sel = (int)i; break; }
    t->zoneDoc = NULL;
    t->batch = batch;
    t->cam = cam;
    t->reloads++;
    SYSTEMTIME st;
    GetLocalTime(&st);
    char b[96];
    snprintf(b, sizeof(b), "reloaded at %02d:%02d:%02d (%d times)", st.wHour, st.wMinute, st.wSecond, t->reloads);
    if (t->doc->error.empty()) t->status = b;
}

// Picks the first node whose label starts with `what` (headless runs, --modtool-select).
void Select(Tool* t, const char* what) {
    if (!t->doc || !what) return;
    for (size_t i = 0; i < t->doc->nodes.size(); i++)
        if (!strncmp(t->doc->nodes[i].label.c_str(), what, strlen(what))) { t->sel = (int)i; t->openFrames = 2; return; }
}

// ---------------------------------------------------------------------------------------- fields
void Push(std::vector<Field>* f, const char* name, const char* type, const std::string& value, u32 off, u32 size) {
    f->push_back(Field{name, type, value, off, size});
}

std::string Num(const char* fmt, double v) { char b[64]; snprintf(b, sizeof(b), fmt, v); return b; }
std::string Int(s64 v) { char b[32]; snprintf(b, sizeof(b), "%lld", (long long)v); return b; }

const char* kColType(u32 t) {
    switch (t) {
        case GAMEDB_T_INT: return "int"; case GAMEDB_T_FLOAT: return "float"; case GAMEDB_T_HASH: return "hash";
        case GAMEDB_T_SHORT: return "short"; case GAMEDB_T_FLAG: return "flag"; case GAMEDB_T_BYTE: return "byte";
        case GAMEDB_T_INT2: return "int";
    }
    return "?";
}

// The column's name as a patch writes it: the game's name, else #index.
std::string ColName(const GameDbTable* tb, u32 i) {
    auto it = Dict().find(tb->fieldName[i]);
    return it != Dict().end() ? it->second : "#" + Int(i);
}

void RowFields(const Doc* d, int t, int row, std::vector<Field>* out) {
    const GameDbTable* tb = d->Table(t);
    if (!tb || row < 0 || (u32)row >= tb->count) return;
    const u8* r = tb->rows + (u32)row * tb->rowSize;
    u32 base = d->Off(r), off = 0;
    for (u32 i = 0; i < tb->fieldCount && i < GAMEDB_MAX_FIELDS; i++) {
        u32 size = tb->fieldSize[i];
        if (size != 1 && size != 2 && size != 4) break;
        off = (off + size - 1) & ~(size - 1);
        if (off + size > tb->rowSize) break;
        const u8* p = r + off;
        std::string v;
        switch (tb->fieldType[i]) {
            case GAMEDB_T_FLOAT: v = Num("%g", *(const f32*)p); break;
            case GAMEDB_T_HASH: v = HashText(*(const u32*)p); break;
            case GAMEDB_T_SHORT: v = Int(*(const s16*)p); break;
            case GAMEDB_T_FLAG: case GAMEDB_T_BYTE: v = Int(*p); break;
            default: v = Int(*(const s32*)p); break;
        }
        if (tb->fieldRef[i] != 0xFFFFFFFFu && tb->fieldType[i] != GAMEDB_T_HASH) v += "  -> " + HashText(tb->fieldRef[i]);
        out->push_back(Field{ColName(tb, i), kColType(tb->fieldType[i]), v, base + off, size});
        off += size;
    }
}

void NodeFields(const Tool* t, std::vector<Field>* f) {
    const Doc* d = t->doc;
    const Node& n = d->nodes[t->sel];
    const u8* raw = d->raw.data();
    switch (n.kind) {
        case K_FILE: case K_CONTAINER:
            if (d->raw.size() < SIR_SECTION_TABLE || SirContainerSectionCount(raw, (u32)d->raw.size()) < 0) break;
            Push(f, "magic", "char[4]", "PNP0", 0, 4);
            for (u32 o = 4; o < 0x14; o += 4)
                Push(f, o == 8 ? "section count" : ("+" + Hex32(o).substr(6)).c_str(), "u32", Int(Be32(raw + o)), o, 4);
            break;
        case K_SECTION: {
            u32 e = SIR_SECTION_TABLE + (u32)n.a * SIR_SECTION_ENTRY;
            const SirSection& s = d->secs[n.a];
            Push(f, "type", "s32", Int(s.type), e, 4);
            Push(f, "offset", "u32", Hex32(s.offset), e + 4, 4);
            Push(f, "size", "u32", Hex32(s.size), e + 8, 4);
            Push(f, "+0x0C", "u32", Hex32(s.unk0C), e + 12, 4);
            Push(f, "+0x10", "u32", Hex32(s.unk10), e + 16, 4);
            Push(f, "hash", "u32", HashText(s.hash), e + 20, 4);
            break;
        }
        case K_SLOT: {
            u32 v = Be32(raw + n.off);
            const char* name = SlotName((u32)n.a);
            Push(f, name ? name : "slot", "pointer", Hex32(v), n.off, 4);
            if (v >= GLOBAL_BINARY_WII_BASE && v - GLOBAL_BINARY_WII_BASE < d->image.size())
                Push(f, "points at", "file offset", Hex32(d->imgOff + (v - GLOBAL_BINARY_WII_BASE)), d->imgOff + (v - GLOBAL_BINARY_WII_BASE), 4);
            break;
        }
        case K_TABLE: {
            const GameDbTable* tb = d->Table(n.a);
            u32 o = n.off;
            if (t->row >= 0) {                                   // the picked row first, then the table's layout
                RowFields(d, n.a, t->row, f);
                f->push_back(Field{"", "", "", 0, 0});
            }
            Push(f, "rows", "pointer", Hex32(d->Off(tb->rows)), o + 0x08, 4);
            Push(f, "count", "u32", Int(tb->count), o + 0x0C, 4);
            Push(f, "layout", "hash", HashText(tb->layoutHash), o + 0x14, 4);
            Push(f, "row size", "u32", Int(tb->rowSize), o + 0x18, 4);
            Push(f, "columns", "u32", Int(tb->fieldCount), o + 0x420, 4);
            for (u32 i = 0; i < tb->fieldCount && i < GAMEDB_MAX_FIELDS; i++) {
                std::string v = std::string(kColType(tb->fieldType[i])) + ", " + Int(tb->fieldSize[i]) + " bytes";
                if (tb->fieldRef[i] != 0xFFFFFFFFu) v += ", refers to " + HashText(tb->fieldRef[i]);
                Push(f, ("column " + ColName(tb, i)).c_str(), "column", v, o + 0x220 + i * 4, 4);
            }
            break;
        }
        case K_TEX: {
            const SirTexture* tx = (const SirTexture*)(d->image.data() + n.a);
            u32 o = n.off;
            Push(f, "name", "char[]", tx->name, o + 0x35, (u32)strlen(tx->name) + 1);
            Push(f, "width", "u16", Int(tx->size[0]), o + 0x04, 2);
            Push(f, "height", "u16", Int(tx->size[1]), o + 0x06, 2);
            Push(f, "format", "u8", std::string(kGxFormat(tx->format)) + " (" + Int(tx->format) + ")", o + 0x14, 1);
            Push(f, "mip levels", "u8", Int(tx->mipCount), o + 0x13, 1);
            Push(f, "palette format", "u8", Int(tx->tlutFormat), o + 0x15, 1);
            Push(f, "data size", "u32", Hex32(tx->dataSize), o + 0x18, 4);
            Push(f, "data", "pointer", Hex32(d->Off(tx->data)), o + 0x1C, 4);
            Push(f, "palette", "pointer", tx->palette ? Hex32(d->Off(tx->palette)) : "none", o + 0x20, 4);
            TexRef r;
            if (TexOf(d, n, &r)) Push(f, "texture pack name", "", PackName(r), 0, 0);
            break;
        }
        case K_STEX: {
            const u8* sec = raw + n.off;
            u32 q = StreamTexDims(sec, n.size), p = StreamTexFormatAt(sec, n.size);
            Push(f, "tags", "char[8]", "SG21 WI00", n.off, 8);
            Push(f, "record size", "u32", Hex32(Be32(sec + 0x10)), n.off + 0x10, 4);
            Push(f, "name", "char[]", (const char*)sec + 0x14, n.off + 0x14, p - 0x14);
            TexRef g;
            BOOL ok = StreamTex(sec, n.size, &g);
            Push(f, "engine format", "u8", Int(sec[p]) + (ok ? std::string(" (GX ") + kGxFormat(g.fmt) + ")" : ""), n.off + p, 1);
            Push(f, "palette kind", "u8", Int(sec[p + 1]), n.off + p + 1, 1);
            Push(f, "flags", "u8", Int(sec[p + 2]) + (sec[p + 2] & 4 ? " (mip-mapped)" : ""), n.off + p + 2, 1);
            Push(f, "+3", "u8", Int(sec[p + 3]), n.off + p + 3, 1);
            if (ok && g.mips > 1) Push(f, "mip levels", "", Int(g.mips), 0, 0);
            Push(f, "width", "u16", Int(sec[q] << 8 | sec[q + 1]), n.off + q, 2);
            Push(f, "height", "u16", Int(sec[q + 2] << 8 | sec[q + 3]), n.off + q + 2, 2);
            TexRef r;
            if (TexOf(d, n, &r)) {
                Push(f, "pixels", "GX", Int(r.bytes) + " bytes", n.off + q + 4, r.bytes);
                Push(f, "texture pack name", "", PackName(r), 0, 0);
            }
            break;
        }
        case K_PART: {
            Push(f, "magic, version", "", std::string("MLP1, ") + Int(Le32(raw + 4)), 0, 8);
            Push(f, "key", "char[32]", (const char*)raw + 8, 8, 32);
            Push(f, "template", "hash", HashText(Le32(raw + 0x30)), 0x30, 4);
            Push(f, "zones", "u32[2]", Int(Le32(raw + 0x34)) + ", " + Int(Le32(raw + 0x38)) + " of shared_parts.sir", 0x34, 8);
            Push(f, "zone size", "u32", Hex32(Le32(raw + 0x3C)), 0x3C, 4);
            Push(f, "name hash at", "u32", Hex32(Le32(raw + 0x40)), 0x40, 4);
            for (int k = 0; k < 4; k++) Push(f, ("name " + Int(k + 1)).c_str(), "char[48]", std::string((const char*)raw + 0x44 + 48 * k, strnlen((const char*)raw + 0x44 + 48 * k, 48)), 0x44 + 48 * k, 48);
            break;
        }
        case K_PBLOCK: {
            static const char* const kKinds[] = {"0: bytes", "1: addresses", "2: light", "3: an attack's effect", "4: an attack's animation", "5: an effect's animation"};
            const u32 kind = Le32(raw + n.off);
            Push(f, "kind", "u32", kind < 6 ? kKinds[kind] : Int(kind), n.off, 4);
            Push(f, kind >= 3 ? "attack slot" : "zone offset", "u32", Hex32(Le32(raw + n.off + 4)), n.off + 4, 4);
            Push(f, "size", "u32", Hex32(Le32(raw + n.off + 8)), n.off + 8, 4);
            break;
        }
        case K_PLIGHT: {
            const u8* l = raw + n.off + 12;
            u32 o = n.off + 12;
            Push(f, "first", "u32", Hex32(Le32(l)), o, 4);
            Push(f, "end", "u32", Hex32(Le32(l + 4)), o + 4, 4);
            Push(f, "flags", "u32", Le32(l + 8) & 1 ? "1: billboard" : "0", o + 8, 4);
            Push(f, "picture", "u32", Hex32(Le32(l + 12)), o + 12, 4);
            Push(f, "matrix", "u32", Int(Le32(l + 16)), o + 16, 4);
            Push(f, "centre", "f32[3]", Num("%g", LeF(l + 20)) + " " + Num("%g", LeF(l + 24)) + " " + Num("%g", LeF(l + 28)), o + 20, 12);
            Push(f, "axis", "f32[3]", Num("%g", LeF(l + 32)) + " " + Num("%g", LeF(l + 36)) + " " + Num("%g", LeF(l + 40)), o + 32, 12);
            Push(f, "scroll", "f32[2]", Num("%g", LeF(l + 44)) + " " + Num("%g", LeF(l + 48)) + " turns/s", o + 44, 8);
            Push(f, "gain", "f32", Num("%g", LeF(l + 52)) + " (not used yet)", o + 52, 4);
            break;
        }
        case K_STRINGS:
            Push(f, "count", "u32", Int(d->strings->count), n.off + 0x0C, 4);
            if (t->row >= 0 && (u32)t->row < d->strings->count) {
                const char* s = d->strings->strings[t->row];
                Push(f, ("string " + Int(t->row)).c_str(), "char[]", s, d->Off(s), (u32)strlen(s) + 1);
                std::string json = "\"" + Int(t->row) + "\": \"";          // the line a mod's data/strings.json takes
                for (const char* c = s; *c; c++) {
                    if (*c == '"' || *c == '\\') json += '\\';
                    if (*c == '\n') { json += "\\n"; continue; }
                    json += *c;
                }
                Push(f, "in strings.json", "", json + "\"", 0, 0);
            }
            break;
    }
}

// ---------------------------------------------------------------------------------------- drawing
void DrawHex(const Doc* d, u32 off, u32 size, const Field* hi) {
    if (off >= d->raw.size()) return;
    if (size > d->raw.size() - off) size = (u32)d->raw.size() - off;
    u32 first = off & ~15u, lines = (off + size - first + 15) / 16;
    ImGuiListClipper clip;
    clip.Begin((int)lines);
    ImVec4 dim = ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled), lit = kCopper;
    while (clip.Step())
        for (int l = clip.DisplayStart; l < clip.DisplayEnd; l++) {
            u32 a = first + (u32)l * 16;
            ImGui::TextDisabled("%08X ", a);
            for (u32 k = 0; k < 16; k++) {
                ImGui::SameLine(0, k == 8 ? 10 : 4);
                u32 x = a + k;
                if (x >= d->raw.size()) { ImGui::TextUnformatted("  "); continue; }
                BOOL inside = x >= off && x < off + size;
                BOOL hot = hi && x >= hi->off && x < hi->off + hi->size;
                ImGui::TextColored(hot ? lit : inside ? ImGui::GetStyleColorVec4(ImGuiCol_Text) : ImVec4(dim.x, dim.y, dim.z, 0.55f), "%02X", d->raw[x]);
            }
            char asc[17];
            for (u32 k = 0; k < 16; k++) { u32 x = a + k; u8 c = x < d->raw.size() ? d->raw[x] : ' '; asc[k] = c >= 0x20 && c < 0x7F ? (char)c : '.'; }
            asc[16] = 0;
            ImGui::SameLine(0, 14);
            ImGui::TextDisabled("%s", asc);
        }
}

void DrawTree(Tool* t, int i) {
    const Node& n = t->doc->nodes[i];
    ImGuiTreeNodeFlags fl = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
    if (n.kids.empty()) fl |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    if (i == t->sel) fl |= ImGuiTreeNodeFlags_Selected;
    if (i == 0) fl |= ImGuiTreeNodeFlags_DefaultOpen;
    if (t->openFrames && !n.kids.empty()) {                // open the way to the selection
        for (int p = t->doc->nodes[t->sel].parent; p >= 0; p = t->doc->nodes[p].parent)
            if (p == i) { ImGui::SetNextItemOpen(true); break; }
    }
    if (t->openFrames && i == t->sel) ImGui::SetScrollHereY(0.3f);
    BOOL open = ImGui::TreeNodeEx((void*)(intptr_t)i, fl, "%s", n.label.c_str());
    if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) { t->sel = i; t->row = -1; }
    if (open && !n.kids.empty()) {
        for (int k : n.kids) DrawTree(t, k);
        ImGui::TreePop();
    }
}

// The rows of a table or the strings, one line each; a click picks one for the fields.
void DrawList(Tool* t) {
    const Doc* d = t->doc;
    const Node& n = d->nodes[t->sel];
    if (n.kind == K_TABLE) {
        const GameDbTable* tb = d->Table(n.a);
        u32 cols = tb->fieldCount < 12 ? tb->fieldCount : 12;
        if (!cols || !ImGui::BeginTable("rows", (int)cols + 1, ImGuiTableFlags_ScrollX | ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg |
                                        ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable, ImVec2(0, ImGui::GetContentRegionAvail().y)))
            return;
        ImGui::TableSetupScrollFreeze(1, 1);
        ImGui::TableSetupColumn("row");
        for (u32 c = 0; c < cols; c++) ImGui::TableSetupColumn(ColName(tb, c).c_str());
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin((int)tb->count);
        std::vector<Field> f;
        while (clip.Step())
            for (int r = clip.DisplayStart; r < clip.DisplayEnd; r++) {
                f.clear();
                RowFields(d, n.a, r, &f);
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                char id[16];
                snprintf(id, sizeof(id), "%d", r);
                if (ImGui::Selectable(id, t->row == r, ImGuiSelectableFlags_SpanAllColumns)) t->row = r;
                for (u32 c = 0; c < cols && c < f.size(); c++) { ImGui::TableNextColumn(); ImGui::TextUnformatted(f[c].value.c_str()); }
            }
        ImGui::EndTable();
    } else if (n.kind == K_STRINGS) {
        static char find[64];
        ImGui::SetNextItemWidth(260);
        ImGui::InputTextWithHint("##find", "find text", find, sizeof(find));
        Tip("Shows only the lines of the game's text that hold these letters.");
        std::vector<int> hits;
        for (u32 i = 0; i < d->strings->count; i++)
            if (!find[0] || strstr(Lower(d->strings->strings[i]).c_str(), Lower(find).c_str())) hits.push_back((int)i);
        ImGui::BeginChild("strings", ImVec2(0, 0), ImGuiChildFlags_Borders);
        if (t->openFrames && t->row >= 0)                     // bring the picked string into view
            for (size_t k = 0; k < hits.size(); k++)
                if (hits[k] == t->row) { ImGui::SetScrollY(k * ImGui::GetTextLineHeightWithSpacing()); break; }
        ImGuiListClipper clip;
        clip.Begin((int)hits.size());
        while (clip.Step())
            for (int k = clip.DisplayStart; k < clip.DisplayEnd; k++) {
                int i = hits[k];
                char line[200];
                snprintf(line, sizeof(line), "%5d  %.180s", i, d->strings->strings[i]);
                if (ImGui::Selectable(line, t->row == i)) t->row = i;
            }
        ImGui::EndChild();
    }
}

// The picked texture, decoded as the renderer does, with zoom and export.
void DropThumbs(Tool* t) {
    for (auto& kv : t->thumbs) if (kv.second) kv.second->Release();
    t->thumbs.clear();
}

// Every texture under the picked node as a picture; a click opens it.
void DrawGallery(Tool* t) {
    const Doc* d = t->doc;
    std::vector<int> kids;
    for (int k : d->nodes[t->sel].kids) if (d->nodes[k].kind == K_TEX || d->nodes[k].kind == K_STEX) kids.push_back(k);
    const f32 cell = 112;
    int cols = (int)(ImGui::GetContentRegionAvail().x / (cell + 8));
    if (cols < 1) cols = 1;
    int rows = ((int)kids.size() + cols - 1) / cols;
    ImGuiListClipper clip;
    clip.Begin(rows, cell + 30);
    int pick = -1;
    while (clip.Step())
        for (int r = clip.DisplayStart; r < clip.DisplayEnd; r++)
            for (int c = 0; c < cols; c++) {
                int i = r * cols + c;
                if (i >= (int)kids.size()) break;
                int k = kids[i];
                auto it = t->thumbs.find(k);
                if (it == t->thumbs.end()) {
                    TexRef ref;
                    it = t->thumbs.emplace(k, TexOf(d, d->nodes[k], &ref) ? MakeSrv(t->dev, ref) : NULL).first;
                }
                if (c) ImGui::SameLine();
                ImGui::BeginGroup();
                ImGui::PushID(k);
                if (it->second) {
                    if (ImGui::ImageButton("t", (ImTextureID)(uintptr_t)it->second, ImVec2(cell, cell))) pick = k;
                } else if (ImGui::Button("?", ImVec2(cell + 6, cell + 6))) pick = k;
                ImGui::PopID();
                const std::string& lb = d->nodes[k].label;
                ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + cell);
                ImGui::TextDisabled("%.18s", lb.substr(0, lb.find("  ")).c_str());
                ImGui::PopTextWrapPos();
                ImGui::EndGroup();
            }
    if (pick >= 0) { t->sel = pick; t->openFrames = 2; }
}

void DrawTexture(Tool* t) {
    const Doc* d = t->doc;
    if (t->texDoc != d || t->texNode != t->sel) {          // decode it into a D3D texture once
        if (t->srv) { t->srv->Release(); t->srv = NULL; }
        t->texDoc = d;
        t->texNode = t->sel;
        t->texW = t->texH = 0;
        TexRef r;
        std::vector<u32> rgba;
        if (t->dev && TexOf(d, d->nodes[t->sel], &r) && Decode(r, &rgba)) {
            D3D11_TEXTURE2D_DESC td = {};
            td.Width = r.w; td.Height = r.h; td.MipLevels = 1; td.ArraySize = 1; td.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            td.SampleDesc.Count = 1; td.Usage = D3D11_USAGE_IMMUTABLE; td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA sd = {rgba.data(), r.w * 4, 0};
            ID3D11Texture2D* tx = NULL;
            if (SUCCEEDED(t->dev->CreateTexture2D(&td, &sd, &tx))) {
                t->dev->CreateShaderResourceView(tx, NULL, &t->srv);
                tx->Release();
                t->texW = r.w; t->texH = r.h;
            }
        }
    }
    if (!t->srv) { ImGui::TextDisabled("This texture cannot be decoded."); return; }
    if (ImGui::Button("Fit")) t->zoom = 0;
    Tip("As big as fits.");
    for (int z : {1, 2, 4}) {
        ImGui::SameLine();
        char b[8];
        snprintf(b, sizeof(b), "%dx", z);
        if (ImGui::Button(b)) t->zoom = (f32)z;
    }
    ImGui::SameLine();
    ImGui::TextDisabled("  %ux%u", t->texW, t->texH);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(320);
    ImGui::InputText("##dir", t->exportDir, sizeof(t->exportDir));
    Tip("The folder exported pictures go into.");
    ImGui::SameLine();
    TexRef r;
    BOOL have = TexOf(d, d->nodes[t->sel], &r);
    if (IconButton("png", ICON_TEXTURES, "Export PNG") && have) t->status = ExportTexture(r, t->exportDir, FALSE);
    Tip("Writes the picture under the name a texture pack uses. Paint over it and put it in your mod's textures folder: the game then draws yours.");
    ImGui::SameLine();
    if (ImGui::Button("PNG + DDS") && have) t->status = ExportTexture(r, t->exportDir, TRUE);
    Tip("Also as a DDS, the format big texture packs load fastest.");
    ImVec2 avail = ImGui::GetContentRegionAvail();
    f32 z = t->zoom;
    if (z <= 0) {
        z = avail.x / t->texW < avail.y / t->texH ? avail.x / t->texW : avail.y / t->texH;
        if (z > 8) z = 8;
    }
    ImGui::BeginChild("pic", ImVec2(0, 0), 0, ImGuiWindowFlags_HorizontalScrollbar);
    ImVec2 at = ImGui::GetCursorScreenPos(), size(t->texW * z, t->texH * z);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    for (f32 y = 0; y < size.y; y += 16)                     // a checkerboard behind see-through pixels
        for (f32 x = 0; x < size.x; x += 16)
            dl->AddRectFilled(ImVec2(at.x + x, at.y + y), ImVec2(at.x + (x + 16 < size.x ? x + 16 : size.x), at.y + (y + 16 < size.y ? y + 16 : size.y)),
                              ((int)(x / 16) + (int)(y / 16)) & 1 ? IM_COL32(70, 70, 76, 255) : IM_COL32(48, 48, 52, 255));
    ImGui::Image((ImTextureID)(uintptr_t)t->srv, size);
    ImGui::EndChild();
}

// The pose a part opens in: what the game shows a part on its own with ("hanging", the constructor's), else its
// resting idle; -1 (the bind pose) when the zone has neither. PORT_MODTOOL_ANIM=<part of a name> picks another.
int DefaultAnim(const MtZone& z) {
    const char* want = getenv("PORT_MODTOOL_ANIM");
    if (want) {
        for (size_t i = 0; i < z.anims.size(); i++) if (z.anims[i].name == want) return (int)i;
        for (size_t i = 0; i < z.anims.size(); i++) if (z.anims[i].name.find(want) != std::string::npos) return (int)i;
        return -1;
    }
    // Its own first; arms and torsos have none, only what they do on a pair of legs ("..._s_...").
    for (int own = 1; own >= 0; own--)
        for (const char* ending : {"_hanging", "_idlereg"})
            for (size_t i = 0; i < z.anims.size(); i++) {
                const std::string& n = z.anims[i].name;
                const size_t l = strlen(ending);
                if (n.size() >= l && !n.compare(n.size() - l, l, ending) && (!own || n.find("_s_") == std::string::npos)) return (int)i;
            }
    return -1;
}

// The pose of a part's skeleton: one of the game's animations that its zone carries, held at a time or playing.
void PosePicker(Tool* t, const MtZone& z) {
    if (t->cam.anim >= (int)z.anims.size()) t->cam.anim = -1;
    ImGui::SetNextItemWidth(420);
    if (ImGui::BeginCombo("Pose", t->cam.anim < 0 ? "bind pose" : z.anims[t->cam.anim].name.c_str(), ImGuiComboFlags_HeightLarge)) {
        static char filter[64];
        ImGui::InputTextWithHint("##filter", "filter", filter, sizeof(filter));
        if (ImGui::Selectable("bind pose", t->cam.anim < 0)) t->cam.anim = -1;
        for (int i = 0; i < (int)z.anims.size(); i++) {
            if (filter[0] && z.anims[i].name.find(filter) == std::string::npos) continue;
            ImGui::PushID(i);
            if (ImGui::Selectable(z.anims[i].name.c_str(), t->cam.anim == i)) { t->cam.anim = i; t->cam.animTime = 0; }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    if (t->cam.anim < 0) { t->cam.play = false; return; }
    const f32 length = z.anims[t->cam.anim].length;
    ImGui::SameLine();
    ImGui::Checkbox("Play", &t->cam.play);
    ImGui::SameLine();
    if (t->cam.play && length > 0) t->cam.animTime = fmodf(t->cam.animTime + ImGui::GetIO().DeltaTime, length);
    ImGui::SetNextItemWidth(160);
    ImGui::SliderFloat("##time", &t->cam.animTime, 0.0f, length, "%.2f s");
    if (t->cam.animTime > length) t->cam.animTime = length;
}

// The meshes of a zone image: the list of batches and the picture, turned with the mouse.
void DrawModel(Tool* t) {
    const Doc* d = t->doc;
    const Node& n = d->nodes[t->sel];
    const u8* zb = d->part ? d->zone.data() : d->raw.data() + n.off;
    u32 zs = d->part ? (u32)d->zone.size() : n.size;
    int key = d->part ? -1 : t->sel;
    // A level's zone: the editor's copy with the mod's changes is what is shown.
    const bool level = !d->part && d->zones && n.kind == K_SECTION && d->path.find("shared_") == std::string::npos &&
                       n.a >= 0 && n.a < (int)d->secs.size() && d->secs[n.a].type >= 0;
    if (level && t->zoneDoc == d && t->zoneNode == key && !t->zone.batches.empty()) {
        const std::string file = d->path.substr(d->path.find_last_of('/') + 1);
        SirSection head = {};
        const bool hasHead = SirContainerSection(d->raw.data(), (u32)d->raw.size(), 0, &head) && head.type == -1 &&
                             (u64)head.offset + head.size <= d->raw.size();
        zb = MtLevelOpen(file, d->secs[n.a].type, zb, &zs, hasHead ? d->raw.data() + head.offset : NULL, hasHead ? head.size : 0,
                         t->zone, t->row);
        if (MtLevelChanged()) {
            MtZoneScan(zb, zs, &t->zone, NULL);
            LevelObjectStarts(d, zb, zs, &t->zone);
            MtViewForget(t->view);
            MtGameViewForget();
        }
    }
    if (t->zoneDoc != d || t->zoneNode != key) {
        t->zoneDoc = d;
        t->zoneNode = key;
        if (!d->part) t->batch = -1;
        MtZoneScan(zb, zs, &t->zone, d->part ? &d->lights : NULL);
        if (level) LevelObjectStarts(d, zb, zs, &t->zone);
        if (t->batch >= (int)t->zone.batches.size()) t->batch = -1;
        t->first = MtCamera();
        if (level) LevelCamera(d, d->secs[n.a].type, t->zone, &t->first);
        t->cam.yaw = t->first.yaw; t->cam.pitch = t->first.pitch; t->cam.dist = t->first.dist; t->cam.zUp = t->first.zUp;
        memcpy(t->cam.pivot, t->first.pivot, sizeof(t->cam.pivot));
        t->cam.pivotRadius = t->first.pivotRadius;
        t->cam.anim = DefaultAnim(t->zone);
        const char* at = getenv("PORT_MODTOOL_TIME");           // seconds into the pose (comparisons)
        t->cam.animTime = at ? (f32)atof(at) : 0;
    }
    const MtZone& z = t->zone;
    if (z.batches.empty()) { EmptyState(ICON_CUBE, "No model here", z.error.c_str()); return; }
    ImGui::BeginChild("batches", ImVec2(level ? 330.0f : 230.0f, 0), ImGuiChildFlags_Borders);
    bool lists = !level;
    if (level && ImGui::BeginTabBar("levelside")) {
        if (ImGui::BeginTabItem("Edit")) { MtLevelPanel(&t->cam); ImGui::EndTabItem(); }
        if (ImGui::BeginTabItem("Display lists")) { lists = true; ImGui::EndTabItem(); }
        ImGui::EndTabBar();
    }
    if (lists) {
    ImGui::TextDisabled("zone at 0x%08X", z.base);
    Tip("The pieces the model is drawn in. Pick one to see it alone.");
    if (ImGui::Selectable("Whole model", t->batch < 0)) t->batch = -1;
    ImGuiListClipper clip;
    clip.Begin((int)z.batches.size());
    while (clip.Step())
        for (int i = clip.DisplayStart; i < clip.DisplayEnd; i++) {
            const MtBatch& b = z.batches[i];
            char lb[96];
            if (b.light >= 0) snprintf(lb, sizeof(lb), "  light %d  %u tris", b.light, b.count / 3);
            else snprintf(lb, sizeof(lb), "list %06X  %u tris%s", b.list, b.count / 3, b.texture != ~0u ? "" : "  (no texture)");
            if (ImGui::Selectable(lb, t->batch == i)) t->batch = i;
        }
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginGroup();
    bool tex = t->cam.textured, wire = t->cam.wire, game = t->cam.game, room = t->cam.room, glow = t->cam.glow, effects = t->cam.effects, entities = t->cam.entities;
    ImGui::Checkbox("As in game", &game);
    Tip("Drawn by the game's own code and renderer: materials, lighting, your graphics settings. Off: a flat debug view.");
    ImGui::SameLine();
    const bool aPart = d->part || d->path.find("shared_parts") != std::string::npos;   // a level has its own exposure
    if (game && level) {
        ImGui::Checkbox("Level picture", &room);
        Tip("The level's own picture settings over the view, as the game shows the level: its exposure and colour tables. Off: the models as drawn.");
        ImGui::SameLine();
        ImGui::Checkbox("Effects", &effects);
        Tip("The level's flames, smoke and other placed effects, playing as in the game.");
        ImGui::SameLine();
        ImGui::Checkbox("Objects", &entities);
        Tip("The level's doors, characters, machines and other things with a life of their own, where they start. Of many on one spot (the game keeps spares there) one is shown.");
        ImGui::SameLine();
    }
    if (game && aPart) {
        ImGui::Checkbox("Room exposure", &room);
        Tip("Brightened as the game brightens the whole picture in the Monster Constructor's dark room. Off: the model as drawn, as a bright place shows it.");
        ImGui::SameLine();
        if (room) {
            ImGui::Checkbox("Room glow", &glow);
            Tip("The soft halo of the Monster Constructor's room: the game blends a small, blurred copy of the picture over it.");
            ImGui::SameLine();
        }
    }
    if (!game) {
        ImGui::Checkbox("Textures", &tex);
        ImGui::SameLine();
        ImGui::Checkbox("Wireframe", &wire);
        ImGui::SameLine();
    }
    bool reset = IconButton("reset", ICON_UNDO, "Reset view");
    Tip("Back to the first camera angle and pose.", "R");
    if (ImGui::IsWindowHovered(ImGuiHoveredFlags_ChildWindows) && !ImGui::GetIO().WantTextInput && !ImGui::GetIO().KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_R, false)) reset = true;
    if (reset) { MtCamera c = t->first; c.textured = tex; c.wire = wire; c.game = game; c.room = room; c.glow = glow; c.effects = effects; c.entities = entities; c.anim = DefaultAnim(z); t->cam = c; }
    t->cam.textured = tex; t->cam.wire = wire; t->cam.game = game; t->cam.room = room; t->cam.glow = glow; t->cam.effects = effects; t->cam.entities = entities;
    ImGui::SameLine();
    ImGui::TextDisabled("  Drag to turn, wheel to zoom%s", game ? "" : "; drawn without the skeleton");
    if (game && !z.anims.empty()) PosePicker(t, z);
    ImVec2 avail = ImGui::GetContentRegionAvail();
    u32 w = avail.x > 64 ? (u32)avail.x : 64, h = avail.y > 64 ? (u32)avail.y : 64;
    if (!t->view && t->dev) t->view = MtViewCreate(t->dev);
    ID3D11ShaderResourceView* pic = NULL;
    ImVec2 uv0(0, 0), uv1(1, 1);
    if (t->view && game) {
        std::string why;
        f32 uv[4];
        MtCamera vc = t->cam;
        if (!aPart) vc.glow = false;                       // the room's glow is the Monster Constructor's
        f32 fog[6];
        MtGameViewSetFog(level && t->cam.room && LevelFog(d, d->secs[n.a].type, fog) ? fog : NULL);
        MtEffects fx;
        MtGameViewSetEffects(level && t->cam.effects && t->batch < 0 && LevelEffects(d, d->secs[n.a].type, zb, zs, z, t->cam.entities && !getenv("PORT_MODTOOL_NOOBJECTS"), &fx) ? &fx : NULL);
        pic = MtGameViewShow(t->view, t->dev, t->ctx, zb, zs, z, t->batch, w, h, vc, d->part ? t->openPath.c_str() : NULL,
                             !t->cam.room ? NULL : aPart ? RoomLight() : level ? LevelPicture(d) : NULL, uv, &why);
        if (pic) { uv0 = ImVec2(uv[0], uv[1]); uv1 = ImVec2(uv[2], uv[3]); }
        else ImGui::TextDisabled("The game's view cannot draw this: %s. Untick \"as in game\" for the debug view.", why.c_str());
    } else if (t->view) {
        pic = MtViewDraw(t->view, t->ctx, &t->zone, zb, zs, z, t->batch, w, h, t->cam);
    }
    if (pic) {
        ImGui::Image((ImTextureID)(uintptr_t)pic, ImVec2((f32)w, (f32)h), uv0, uv1);
        f32 at[3];
        if (level && MtLevelMarker(t->zone, at)) {                    // a ring where the picked object is, through the same camera
            f32 eye[3], mid[3], nz, fz;
            MtOrbit(z, t->batch, t->cam, eye, mid, &nz, &fz);
            f32 back[3], right[3], up[3];
            MtOrbitAxes(t->cam, eye, mid, right, up, back);
            f32 x = 0, y = 0, depth = 0;
            for (int k = 0; k < 3; k++) { x += right[k] * (at[k] - eye[k]); y += up[k] * (at[k] - eye[k]); depth -= back[k] * (at[k] - eye[k]); }
            if (depth > nz) {
                const f32 cot = 1.0f / tanf(0.4f);
                f32 sx = cot * x / depth * (f32)h / (f32)w;
                if (!game) sx = -sx;                         // the flat view is mirrored
                const ImVec2 o = ImGui::GetItemRectMin();
                const ImVec2 p(o.x + (sx + 1) * 0.5f * w, o.y + (1 - cot * y / depth) * 0.5f * h);
                ImGui::GetWindowDrawList()->AddCircle(p, 14, Col(kCopper), 0, 3.0f);
                ImGui::GetWindowDrawList()->AddCircleFilled(p, 3, Col(kCopper));
            }
        }
        if (ImGui::IsItemHovered()) {
            ImGuiIO& io = ImGui::GetIO();
            if (ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                t->cam.yaw -= io.MouseDelta.x * 0.01f;
                t->cam.pitch += io.MouseDelta.y * 0.01f;
                if (t->cam.pitch > 1.5f) t->cam.pitch = 1.5f;
                if (t->cam.pitch < -1.5f) t->cam.pitch = -1.5f;
            }
            if (io.MouseWheel) t->cam.dist *= io.MouseWheel > 0 ? 0.9f : 1.1f;
        }
    }
    ImGui::EndGroup();
}

// ---------------------------------------------------------------------------------------- the shell
// What the tool's window is made of (docs/ui-style.md): a menu bar, a top bar with the workspaces and the mod
// that is worked on, the workspace, a status bar.
const char* const kWsNames[WS_COUNT] = {"Start", "Files", "Levels", "Parts", "Mod files", "Textures"};
const int kWsIcons[WS_COUNT] = {ICON_HOME, ICON_FILE, ICON_LEVELS, ICON_PARTS, ICON_MODS, ICON_TEXTURES};
const char* const kWsTips[WS_COUNT] = {
    "Where to begin: make a mod, change something, try it in the game, share it.",
    "Every file of your disc: tables, text, textures, models, down to the bytes.",
    "The level editor: move, copy and remove things in a room, its lights and places.",
    "The part editor: names, strength, attacks, icons and models of monster parts.",
    "Every file of the mod you work on, decoded field by field: models, parts, effects, rooms, level edits, patches, texts, pictures.",
    "The mod's texture pack beside the game's textures, checked: shapes, 16:9 (.wide) versions, sizes and formats."};

enum { FK_DATA, FK_LEVEL, FK_PART };
int FileKind(const std::string& f) {
    if (f.size() > 5 && !_stricmp(f.c_str() + f.size() - 5, ".part")) return FK_PART;
    const char* slash = strrchr(f.c_str(), '/');
    const char* name = slash ? slash + 1 : f.c_str();
    if (!_strnicmp(name, "global_binary", 13) || !_strnicmp(name, "shared_", 7) || !_strnicmp(name, "catalog", 7)) return FK_DATA;
    return FK_LEVEL;
}
// A packed copy ("...C.sir") of a level that is listed too: the game reads either, the tool opens the plain one.
bool PackedTwin(const Tool* t, const std::string& f) {
    if (f.size() < 6 || _stricmp(f.c_str() + f.size() - 5, "c.sir")) return false;
    const std::string plain = f.substr(0, f.size() - 5) + ".sir";
    for (const std::string& o : t->files) if (!_stricmp(o.c_str(), plain.c_str())) return true;
    return false;
}
const char* FileHint(const std::string& f) {
    static const struct { const char* part; const char* hint; } k[] = {
        {"global_binary", "The game's tables (parts, attacks, prices...), every line of text, the menus' pictures."},
        {"shared_parts", "The models of every monster part, with their animations."},
        {"shared_texture", "Pictures used everywhere: part icons, items, effects."},
        {"shared_ui", "The pictures of the menus and the HUD."},
        {"shared_voice", "Voices."},
        {"catalog", "The list of the disc's files."},
        {"_arena", "A battle arena."}, {"_level", "A map you walk on."}, {"castle_", "A room of the castle (a minigame or a lab)."},
        {".part", "A part model a mod adds. It is opened again when the file changes."}};
    for (const auto& e : k) if (f.find(e.part) != std::string::npos) return e.hint;
    return "A file of your disc.";
}

void GoTo(Tool* t, int ws) {
    if (ws == WS_PARTS && t->ws != WS_PARTS && !MtPartEditorDirty()) MtPartEditorReset();   // read the patch files as they are now
    t->ws = ws;
}

bool IsZone(const Doc* d, const Node& n) {
    return d->zones && n.kind == K_SECTION && n.a >= 0 && n.a < (int)d->secs.size() && d->secs[n.a].type >= 0;
}

// The first zone of a level file: what the level editor shows.
void SelectFirstZone(Tool* t) {
    const Doc* d = t->doc;
    if (!d) return;
    for (size_t i = 0; i < d->nodes.size(); i++)
        if (IsZone(d, d->nodes[i])) { t->sel = (int)i; t->row = -1; t->openFrames = 2; return; }
}

void OpenAndShow(Tool* t, const std::string& path, const char* select) {
    OpenDoc(t, path);
    if (!t->doc) return;
    if (select) Select(t, select);
    t->ws = WS_FILES;
}

// ---- what the mods folder holds, for the start page and the "working on" list
struct ModInfo { std::string name, title; int models = 0, patches = 0, levels = 0, textures = 0; bool strings = false, files = false; };
std::vector<ModInfo> sMods;
int sModsAge = 0;

int CountFiles(const std::string& pattern) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern.c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    int n = 0;
    do { if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) n++; } while (FindNextFileA(h, &fd));
    FindClose(h);
    return n;
}

void ScanMods(void) {
    sMods.clear();
    sModsAge = 0;
    const std::string mods = PortModsDir();
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((mods + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || fd.cFileName[0] == '.') continue;
        ModInfo m;
        m.name = m.title = fd.cFileName;
        const std::string dir = mods + "\\" + m.name;
        if (FILE* f = fopen((dir + "\\mod.ini").c_str(), "rb")) {
            char line[256];
            while (fgets(line, sizeof(line), f)) {
                char* p = line;
                while (*p == ' ' || *p == '\t') p++;
                if (_strnicmp(p, "name", 4)) continue;
                p += 4;
                while (*p == ' ' || *p == '\t') p++;
                if (*p != '=') continue;
                p++;
                while (*p == ' ' || *p == '\t') p++;
                char* e = p + strlen(p);
                while (e > p && (e[-1] == '\n' || e[-1] == '\r' || e[-1] == ' ')) *--e = 0;
                if (*p) m.title = p;
                break;
            }
            fclose(f);
        }
        m.patches = CountFiles(dir + "\\patches\\*.json");
        m.models = CountFiles(dir + "\\parts\\*.part");
        m.levels = CountFiles(dir + "\\levels\\*.json");
        m.textures = CountFiles(dir + "\\textures\\*.png") + CountFiles(dir + "\\textures\\*.dds");
        m.strings = GetFileAttributesA((dir + "\\data\\strings.json").c_str()) != INVALID_FILE_ATTRIBUTES;
        m.files = GetFileAttributesA((dir + "\\files").c_str()) != INVALID_FILE_ATTRIBUTES;
        sMods.push_back(m);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

std::string ModHolds(const ModInfo& m) {
    std::string s;
    auto add = [&](int n, const char* one, const char* many) {
        if (!n) return;
        if (!s.empty()) s += "  \xC2\xB7  ";
        s += std::to_string(n) + " " + (n == 1 ? one : many);
    };
    add(m.patches, "data patch", "data patches");
    add(m.models, "part model", "part models");
    add(m.levels, "level", "levels");
    add(m.textures, "texture", "textures");
    if (m.strings) s += s.empty() ? "text" : "  \xC2\xB7  text";
    if (m.files) s += s.empty() ? "game files" : "  \xC2\xB7  game files";
    return s.empty() ? "empty so far" : s;
}

std::string ExeDir(void) {
    char exe[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, exe, MAX_PATH);
    char* slash = n && n < MAX_PATH ? strrchr(exe, '\\') : NULL;
    if (!slash) return ".";
    *slash = 0;
    return exe;
}

bool Unsaved(void) { return MtPartEditorDirty() || MtLevelDirty() || MtModFilesDirty(); }

// Starts monsterlab.exe next to the tool: the game itself (it reads the mods folder and takes up every save from
// here: hot reload, docs/modding.md), or its launcher on the Mods page.
void StartGame(Tool* t, bool launcher) {
    const std::string dir = ExeDir(), exe = dir + "\\monsterlab.exe";
    if (GetFileAttributesA(exe.c_str()) == INVALID_FILE_ATTRIBUTES) { t->status = "Cannot find monsterlab.exe next to the mod tool."; return; }
    if (!t->wnd) return;                                     // headless pictures start nothing
    if (gPortOptions.dataDir && !getenv("MONSTERLAB_DATA")) SetEnvironmentVariableA("MONSTERLAB_DATA", gPortOptions.dataDir);   // the same disc
    SetEnvironmentVariableA("MONSTERLAB_LAUNCHER_TAB", launcher ? "mods" : NULL);
    std::string line = "\"" + exe + "\" " + (launcher ? "--launcher" : "--no-launcher");
    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessA(exe.c_str(), &line[0], NULL, NULL, FALSE, 0, NULL, dir.c_str(), &si, &pi)) { t->status = "The game could not be started."; return; }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    t->status = launcher ? "The launcher is starting: switch your mod on there." : "The game is starting. Leave it open: what you save here shows in it at once.";
}

void OpenFolderOf(const std::string& dir) { ShellExecuteA(NULL, "open", dir.c_str(), NULL, NULL, SW_SHOWNORMAL); }

void OpenFileDialog(Tool* t) {
    char path[MAX_PATH] = "";
    OPENFILENAMEA of = {};
    of.lStructSize = sizeof(of);
    of.hwndOwner = t->wnd;
    of.lpstrFilter = "Game and mod files (*.sir, *.part)\0*.sir;*.part\0All files\0*.*\0";
    of.lpstrFile = path;
    of.nMaxFile = MAX_PATH;
    of.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
    if (t->wnd && GetOpenFileNameA(&of)) OpenAndShow(t, path, NULL);
}

void SaveChanges(Tool* t) {
    if (t->ws == WS_MODFILES && MtModFilesDirty()) MtModFilesSave();
    else if (t->ws == WS_PARTS && MtPartEditorDirty()) MtPartEditorSave();
    else if (MtLevelDirty()) MtLevelSave();
    else if (MtPartEditorDirty()) MtPartEditorSave();
    else if (MtModFilesDirty()) MtModFilesSave();
}

void Package(Tool* t) {
    std::string why;
    if (Unsaved()) { t->status = "Save or revert your changes first."; return; }
    const std::string zip = MtPackageMod(MtActiveMod(), t->exportDir, &why);
    if (zip.empty()) { t->status = why; return; }
    t->status = "Packaged: " + zip + why;
    if (t->wnd) ShellExecuteA(NULL, "open", "explorer.exe", ("/select,\"" + zip + "\"").c_str(), NULL, SW_SHOWNORMAL);
}

// ---- dialogs
enum { DLG_NONE, DLG_NEWMOD, DLG_KEYS, DLG_ABOUT };
const char* const kDlgNames[] = {"", "New mod", "Keyboard shortcuts", "About the mod tool"};

void KeyRow(const char* keys, const char* what) {
    ImGui::TableNextRow();
    ImGui::TableNextColumn(); KeyCap(keys);
    ImGui::TableNextColumn(); ImGui::TextUnformatted(what);
}

void Dialogs(Tool* t) {
    if (t->dialogOpen) { ImGui::OpenPopup(kDlgNames[t->dialogOpen]); t->dialogOpen = DLG_NONE; }
    const ImVec2 mid = ImGui::GetMainViewport()->GetCenter();
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(22, 18));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, kPanel);
    const ImGuiWindowFlags fl = ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove;

    ImGui::SetNextWindowPos(mid, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(kDlgNames[DLG_NEWMOD], NULL, fl)) {
        static char name[64], title[80], author[64], about[200];
        static int cat = 0;
        static std::string why;
        ImGui::Dummy(ImVec2(540, 0));
        Wrapped(kDim, "A mod is a folder in the mods folder. Everything you change in this tool is saved into it; your disc is never changed.");
        ImGui::Spacing();
        ImGui::PushItemWidth(360);
        if (ImGui::IsWindowAppearing()) ImGui::SetKeyboardFocusHere();
        ImGui::InputTextWithHint("Folder name", "MyFirstMod", name, sizeof(name));
        Tip("The folder's name identifies the mod. Letters, digits, spaces, _ and -.");
        ImGui::InputTextWithHint("Shown as", "the name players see (optional)", title, sizeof(title));
        ImGui::InputTextWithHint("Author", "you (optional)", author, sizeof(author));
        ImGui::InputTextWithHint("About", "one line on what it does (optional)", about, sizeof(about));
        ImGui::Combo("Category", &cat, kPortModCategoryNames, PORT_MODCAT_COUNT);
        Tip("The launcher shows the category's icon and can list one category only. You can change it later in mod.ini.");
        ImGui::PopItemWidth();
        if (!why.empty()) ImGui::TextColored(kCopper, "%s", why.c_str());
        ImGui::Spacing();
        const bool enter = ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false);
        ImGui::BeginDisabled(!name[0]);
        if (GreenButton("Create the mod", ImVec2(170, 0)) || (enter && name[0])) {
            if (Unsaved()) why = "Save or revert your changes first.";
            else if (MtNewMod(name, title, author, about, kPortModCategoryNames[cat], &why)) {
                MtSetActiveMod(name);
                ScanMods();
                t->status = std::string("Made the mod ") + name + ". What you change now is saved into it.";
                name[0] = title[0] = author[0] = about[0] = 0;
                why.clear();
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(100, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) { why.clear(); ImGui::CloseCurrentPopup(); }
        ImGui::EndPopup();
    }

    ImGui::SetNextWindowPos(mid, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(kDlgNames[DLG_KEYS], NULL, fl)) {
        if (ImGui::BeginTable("keys", 2, ImGuiTableFlags_SizingFixedFit)) {
            KeyRow("Ctrl+1 ... 6", "Start, Files, Levels, Parts, Mod files, Textures");
            KeyRow("Ctrl+N", "New mod");
            KeyRow("Ctrl+O", "Open a .sir or .part file");
            KeyRow("Ctrl+S", "Save what you changed into the mod");
            KeyRow("Ctrl+F", "Type in the filter of the list");
            KeyRow("F5", "Test in the game: start it (a running game takes up every save by itself)");
            KeyRow("Ctrl+P", "Package the mod as a zip");
            KeyRow("Ctrl+R", "Read the disc's file list and the mods folder again");
            KeyRow("Ctrl+B", "Show or hide the bytes of the file");
            KeyRow("F1", "This list");
            KeyRow("Mouse", "In a 3D view: drag to turn, wheel to zoom, R to reset the view");
            ImGui::EndTable();
        }
        ImGui::Spacing();
        if (ImGui::Button("Close", ImVec2(100, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    ImGui::SetNextWindowPos(mid, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
    if (ImGui::BeginPopupModal(kDlgNames[DLG_ABOUT], NULL, fl)) {
        const ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::Dummy(ImVec2(500, 84));
        DrawLogo(ImGui::GetWindowDrawList(), ImVec2(p.x, p.y + 4), 0.4f, "M O D   T O O L");
        Wrapped(kText, "Looks into the files of your own Monster Lab disc and saves what you change as a mod. It never writes to the disc, "
                       "and a mod should hold only what you made or changed.");
        Wrapped(kDim, "The guide is docs\\modding.md; how the tool is built is in docs\\concepts\\mod-tools.md.");
        ImGui::Spacing();
        if (ImGui::Button("Close", ImVec2(100, 0)) || ImGui::IsKeyPressed(ImGuiKey_Escape, false)) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::PopStyleColor();
    ImGui::PopStyleVar(3);
}

// ---- the menu bar
void MenuBar(Tool* t) {
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(10, 8));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(14, 7));
    if (ImGui::BeginMenuBar()) {
        const std::string mod = MtActiveMod();
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New mod...", "Ctrl+N")) t->dialogOpen = DLG_NEWMOD;
            if (ImGui::MenuItem("Open a file...", "Ctrl+O")) OpenFileDialog(t);
            if (ImGui::MenuItem("Save", "Ctrl+S", false, Unsaved())) SaveChanges(t);
            ImGui::Separator();
            if (ImGui::MenuItem("Open the mods folder")) OpenFolderOf(PortModsDir());
            if (ImGui::MenuItem("Open the export folder")) { CreateDirectoryA(t->exportDir, NULL); OpenFolderOf(t->exportDir); }
            ImGui::Separator();
            if (ImGui::MenuItem("Quit", "Alt+F4")) t->quit = TRUE;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View")) {
            for (int w = 0; w < WS_COUNT; w++) {
                char keys[8];
                snprintf(keys, sizeof(keys), "Ctrl+%d", w + 1);
                if (ImGui::MenuItem(kWsNames[w], keys, t->ws == w)) GoTo(t, w);
            }
            ImGui::Separator();
            ImGui::MenuItem("Bytes of the file", "Ctrl+B", &t->showHex);
            if (ImGui::MenuItem("Read the folders again", "Ctrl+R")) { ListFiles(t); ScanMods(); }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Mod")) {
            if (ImGui::BeginMenu("Work on")) {
                if (sMods.empty()) ImGui::MenuItem("(no mods yet)", NULL, false, false);
                for (const ModInfo& m : sMods)
                    if (ImGui::MenuItem(m.name.c_str(), NULL, m.name == mod, !Unsaved() || m.name == mod)) MtSetActiveMod(m.name);
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("New mod...", "Ctrl+N")) t->dialogOpen = DLG_NEWMOD;
            ImGui::Separator();
            if (ImGui::MenuItem("Test in the game", "F5")) StartGame(t, false);
            if (ImGui::MenuItem("Show in the launcher")) StartGame(t, true);
            if (ImGui::MenuItem("Package as a zip", "Ctrl+P", false, !mod.empty())) Package(t);
            ImGui::Separator();
            if (ImGui::MenuItem("Open its folder", NULL, false, !mod.empty())) OpenFolderOf(std::string(PortModsDir()) + "\\" + mod);
            if (ImGui::MenuItem("Every file of it, decoded", "Ctrl+5", false, !mod.empty())) GoTo(t, WS_MODFILES);
            if (ImGui::MenuItem("Its texture pack, checked", "Ctrl+6", false, !mod.empty())) GoTo(t, WS_TEXPACK);
            if (ImGui::MenuItem("Edit its mod.ini", NULL, false, !mod.empty()))
                ShellExecuteA(NULL, "open", "notepad.exe", ("\"" + std::string(PortModsDir()) + "\\" + mod + "\\mod.ini\"").c_str(), NULL, SW_SHOWNORMAL);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("Getting started", "Ctrl+1")) GoTo(t, WS_START);
            if (ImGui::MenuItem("Keyboard shortcuts", "F1")) t->dialogOpen = DLG_KEYS;
            if (ImGui::MenuItem("About")) t->dialogOpen = DLG_ABOUT;
            ImGui::EndMenu();
        }
        ImGui::EndMenuBar();
    }
    ImGui::PopStyleVar(2);
}

// ---- the top bar: the tool's name, the workspaces, the mod that is worked on, Test in game
const f32 kTopH = 58, kStatusH = 30;

void ModCombo(Tool* t, f32 width) {
    const std::string mod = MtActiveMod();
    const bool locked = Unsaved();
    ImGui::SetNextItemWidth(width);
    ImGui::BeginDisabled(locked);
    if (ImGui::BeginCombo("##activemod", mod.empty() ? "pick or make a mod" : mod.c_str())) {
        for (const ModInfo& m : sMods) {
            ImGui::PushID(m.name.c_str());
            if (ImGui::Selectable(m.name.c_str(), m.name == mod)) MtSetActiveMod(m.name);
            ImGui::PopID();
        }
        if (sMods.empty()) ImGui::TextDisabled("No mods yet.");
        ImGui::Separator();
        if (ImGui::Selectable("New mod...")) t->dialogOpen = DLG_NEWMOD;
        ImGui::EndCombo();
    }
    ImGui::EndDisabled();
    Tip(locked ? "You have changes that are not saved. Save or revert them before you switch to another mod."
               : "The mod you are working on. Everything you change is saved into its folder.");
}

// A green button with the spark: start the game to try the mod.
void TestButton(Tool* t, const char* id, f32 width) {
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const f32 fh = ImGui::GetFrameHeight();
    if (GreenButton(id, ImVec2(width, fh))) StartGame(t, false);
    Tip("Starts the game with your mods. Leave it running: every time you save here, it takes the change up within a second "
        "(\"Mods reloaded\"). A level changes the next time the game loads it.", "F5");
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const f32 tw = ThBold()->CalcTextSizeA(17, FLT_MAX, 0, "Test in game").x, x = p.x + (width - tw - 22) * 0.5f;
    DrawIcon(dl, ICON_BOLT, ImVec2(x + 8, p.y + fh * 0.5f), 16, Col(kBg));
    dl->AddText(ThBold(), 17, ImVec2(x + 22, p.y + (fh - 17) * 0.5f - 1), Col(kBg), "Test in game");
}

void TopBar(Tool* t, f32 w) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetCursorScreenPos();
    dl->AddRectFilled(ImVec2(0, o.y), ImVec2(w, o.y + kTopH), Col(kSide));
    dl->AddLine(ImVec2(0, o.y + kTopH), ImVec2(w, o.y + kTopH), Col(kBorder));
    DrawFlask(dl, ImVec2(32, o.y + 35), 15, t->cam.time);
    dl->AddText(ThBold(), 19, ImVec2(60, o.y + 10), Col(kText), "MONSTER");
    const f32 mw = ThBold()->CalcTextSizeA(19, FLT_MAX, 0, "MONSTER ").x;
    dl->AddText(ThBold(), 19, ImVec2(60 + mw, o.y + 10), Col(kGreen), "LAB");
    dl->AddText(ThRegular(), 12, ImVec2(61, o.y + 33), Col(kDim), "M O D   T O O L");
    f32 x = 226;
    for (int ws = 0; ws < WS_COUNT; ws++) {
        const f32 tw = ThBold()->CalcTextSizeA(17, FLT_MAX, 0, kWsNames[ws]).x, bw = tw + 56;
        ImGui::SetCursorScreenPos(ImVec2(x, o.y + 9));
        ImGui::PushID(ws);
        if (ImGui::InvisibleButton("ws", ImVec2(bw, 40))) GoTo(t, ws);
        const bool hov = ImGui::IsItemHovered(), sel = t->ws == ws;
        char keys[8];
        snprintf(keys, sizeof(keys), "Ctrl+%d", ws + 1);
        Tip(kWsTips[ws], keys);
        ImGui::PopID();
        if (sel || hov) dl->AddRectFilled(ImVec2(x, o.y + 9), ImVec2(x + bw, o.y + 49), Col(sel ? LCOL(30, 42, 34, 1) : kPanel), 8);
        if (sel) dl->AddRectFilled(ImVec2(x + 14, o.y + kTopH - 3), ImVec2(x + bw - 14, o.y + kTopH), Col(kGreen), 2);
        DrawIcon(dl, kWsIcons[ws], ImVec2(x + 24, o.y + 29), 18, Col(sel ? kGreen : kDim));
        dl->AddText(ThBold(), 17, ImVec2(x + 42, o.y + 18), Col(sel ? kText : kDim), kWsNames[ws]);
        x += bw + 6;
    }
    // right: the mod, test, help
    const f32 fh = ImGui::GetFrameHeight(), by = o.y + (kTopH - fh) * 0.5f;
    const f32 testW = 150, comboW = 210;
    f32 rx = w - 14 - fh;
    ImGui::SetCursorScreenPos(ImVec2(rx - 8, by));
    if (IconButton("help", ICON_HELP, NULL, NULL, Col(kDim))) t->dialogOpen = DLG_KEYS;
    Tip("Keyboard shortcuts.", "F1");
    rx -= testW + 16;
    ImGui::SetCursorScreenPos(ImVec2(rx, by));
    TestButton(t, "##test", testW);
    rx -= fh + 16;
    ImGui::SetCursorScreenPos(ImVec2(rx, by));
    if (IconButton("new", ICON_PLUS, NULL, NULL, Col(kGreen))) t->dialogOpen = DLG_NEWMOD;
    Tip("Make a new mod.", "Ctrl+N");
    rx -= comboW + 6;
    ImGui::SetCursorScreenPos(ImVec2(rx, by));
    ModCombo(t, comboW);
    const char* lab = Unsaved() ? "Working on (not saved)" : "Working on";
    const f32 lw = ImGui::CalcTextSize(lab).x;
    if (rx - lw - 10 > x + 8) dl->AddText(ImVec2(rx - lw - 10, by + ImGui::GetStyle().FramePadding.y), Col(Unsaved() ? kCopper : kDim), lab);
    ImGui::SetCursorScreenPos(ImVec2(o.x, o.y + kTopH + 1));
}

void StatusBar(Tool* t, f32 w, f32 h) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const f32 y = h - kStatusH;
    dl->AddRectFilled(ImVec2(0, y), ImVec2(w, h), Col(kSide));
    dl->AddLine(ImVec2(0, y), ImVec2(w, y), Col(kBorder));
    const char* src = PortDiscIsOpen() ? "disc image" : gPortOptions.dataDir ? gPortOptions.dataDir : "no game data";
    char right[MAX_PATH + 96];
    snprintf(right, sizeof(right), "Your disc is only read: %s%s", src, gPortOptions.noMods ? "  (mods off)" : "");
    const f32 rw = ImGui::CalcTextSize(right).x;
    dl->AddText(ImVec2(w - rw - 14, y + 5), Col(kDim), right);
    dl->PushClipRect(ImVec2(0, y), ImVec2(w - rw - 40, h), true);
    if (!t->status.empty()) {
        const std::string& s = t->status;
        const bool bad = s.find("annot") != std::string::npos || s.find("could not") != std::string::npos || s.find("not valid") != std::string::npos ||
                         s.find("first") != std::string::npos;
        DrawIcon(dl, bad ? ICON_WARN : ICON_BOLT, ImVec2(22, y + kStatusH * 0.5f), 14, Col(bad ? kCopper : kViolet));
        dl->AddText(ImVec2(38, y + 5), Col(bad ? kCopper : kText), s.c_str());
    } else if (t->doc && t->ws != WS_START && t->ws != WS_PARTS && t->ws != WS_MODFILES && t->ws != WS_TEXPACK) {
        char line[MAX_PATH + 96];
        snprintf(line, sizeof(line), "%s   from %s, %u bytes", t->doc->path.c_str(), t->doc->from.c_str(), (u32)t->doc->raw.size());
        dl->AddText(ImVec2(14, y + 5), Col(kDim), line);
    } else dl->AddText(ImVec2(14, y + 5), Col(kDim), "F1: keyboard shortcuts");
    dl->PopClipRect();
}

// ---- the start page
void StepCard(int n, const char* title, const char* text, bool done) {
    ImGui::PushID(n);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(18, 14));
    ImGui::BeginChild("step", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    dl->AddCircleFilled(ImVec2(p.x + 15, p.y + 15), 15, Col(done ? kGreen : kPanel2));
    dl->AddCircle(ImVec2(p.x + 15, p.y + 15), 15, Col(done ? kGreen : kBorder));
    char num[2] = {(char)('0' + n), 0};
    const f32 nw = ThBold()->CalcTextSizeA(18, FLT_MAX, 0, num).x;
    dl->AddText(ThBold(), 18, ImVec2(p.x + 15 - nw * 0.5f, p.y + 4), Col(done ? kBg : kText), num);
    ImGui::SetCursorScreenPos(ImVec2(p.x + 46, p.y));
    ImGui::BeginGroup();
    ImGui::PushFont(ThBold(), 19);
    ImGui::TextUnformatted(title);
    ImGui::PopFont();
    Wrapped(kDim, text);
    ImGui::Spacing();
}
void EndStepCard(void) { ImGui::EndGroup(); ImGui::EndChild(); ImGui::PopID(); ImGui::Spacing(); }

void StartPage(Tool* t, f32 w, f32 h) {
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImVec2 o = ImGui::GetCursorScreenPos();
    ThBackdrop(dl, ImVec2(0, o.y), ImVec2(w, h - kStatusH));
    const std::string mod = MtActiveMod();
    const f32 pad = 36, rightW = 400, bodyH = h - kStatusH - o.y - 40;
    ImGui::SetCursorScreenPos(ImVec2(pad, o.y + 22));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::BeginChild("startleft", ImVec2(w - rightW - pad * 3, bodyH));
    ImGui::PopStyleColor();
    ImGui::PushFont(ThBold(), 28);
    ImGui::TextUnformatted("What are you making today?");
    ImGui::PopFont();
    Wrapped(kDim, "A mod changes the game without touching your disc. Four steps:");
    ImGui::Spacing();

    StepCard(1, "Pick your mod, or make a new one", mod.empty() ? "Everything you change is saved into one mod's folder." :
             "Everything you change is saved into this mod's folder.", !mod.empty());
    ImGui::PushID("start");
    ModCombo(t, 260);
    ImGui::PopID();
    ImGui::SameLine();
    if (IconButton("newmod", ICON_PLUS, "New mod...", NULL, Col(kGreen))) t->dialogOpen = DLG_NEWMOD;
    Tip("Asks for a name and makes the folder with its mod.ini.", "Ctrl+N");
    EndStepCard();

    StepCard(2, "Change something", "Pick what to work on. Look around freely: nothing is saved until you press Save.", false);
    if (IconButton("parts", ICON_PARTS, "Monster parts", NULL, Col(kGreen))) GoTo(t, WS_PARTS);
    Tip("Names, strength, health, attacks, icons and models of the game's 186 parts and of the parts mods add.", "Ctrl+4");
    ImGui::SameLine();
    if (IconButton("levels", ICON_LEVELS, "Levels", NULL, Col(kBlue))) GoTo(t, WS_LEVELS);
    Tip("Move, turn, scale, copy and remove things in a room or on a map; its lights and places.", "Ctrl+3");
    ImGui::SameLine();
    if (IconButton("tables", ICON_TABLE, "Tables and text", NULL, Col(kCopper))) OpenAndShow(t, "streams/global_binary.sir", "game database");
    Tip("The game's database: every table of numbers and every line of text, in global_binary.sir.");
    ImGui::SameLine();
    if (IconButton("textures", ICON_TEXTURES, "Textures", NULL, Col(LCOL(240, 120, 170, 1)))) OpenAndShow(t, "streams/shared_texture.sir", "section 0");
    Tip("Look at the game's pictures and export one as a PNG. Paint over it and put it in your mod's textures folder under the same name.");
    EndStepCard();

    StepCard(3, "Try it in the running game", "Start the game once and leave it open. Each time you save here, it reads your mod again within a second and "
             "shows \"Mods reloaded\": part stats, text, textures and models change at once, a level the next time it is loaded.", false);
    TestButton(t, "##test2", 170);
    EndStepCard();

    StepCard(4, "Switch it on and share it", "A new mod is on by itself. The launcher's Mods page switches mods on and off and sets their order. "
             "A zip of the folder is all another player needs.", false);
    if (IconButton("launcher", ICON_MODS, "Show in the launcher")) StartGame(t, true);
    Tip("Opens the launcher on its Mods page.");
    ImGui::SameLine();
    ImGui::BeginDisabled(mod.empty());
    if (IconButton("zip", ICON_BOX, "Package as a zip")) Package(t);
    Tip("Writes <mod>.zip into the export folder. Share only what you made, never the game's own files.", "Ctrl+P");
    ImGui::SameLine();
    if (IconButton("folder", ICON_FOLDER, "Open its folder")) OpenFolderOf(std::string(PortModsDir()) + "\\" + mod);
    Tip("The mod's folder: mod.ini, patches, textures, levels, parts.");
    ImGui::EndDisabled();
    EndStepCard();
    ImGui::EndChild();

    // right: the mods there are, and the keys
    ImGui::SetCursorScreenPos(ImVec2(w - rightW - pad, o.y + 22));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 14));
    ImGui::BeginChild("startright", ImVec2(rightW, bodyH), ImGuiChildFlags_Borders | ImGuiChildFlags_AlwaysUseWindowPadding);
    ImGui::PopStyleVar();
    ImGui::PushFont(ThBold(), 19);
    ImGui::TextUnformatted("Your mods");
    ImGui::PopFont();
    ImGui::SameLine(ImGui::GetContentRegionMax().x - ImGui::GetFrameHeight() - 4);
    if (IconButton("modsdir", ICON_FOLDER, NULL)) OpenFolderOf(PortModsDir());
    Tip(PortModsDir());
    if (sMods.empty()) {
        ImGui::Spacing();
        Wrapped(kDim, "None yet. Press New mod to make your first one, or put a mod's folder into the mods folder.");
    }
    for (const ModInfo& m : sMods) {
        ImGui::PushID(m.name.c_str());
        const ImVec2 p = ImGui::GetCursorScreenPos();
        const f32 rw = ImGui::GetContentRegionAvail().x;
        const bool sel = m.name == mod;
        ImGui::BeginDisabled(Unsaved() && !sel);
        if (ImGui::InvisibleButton("mod", ImVec2(rw, 48))) MtSetActiveMod(m.name);
        ImGui::EndDisabled();
        const bool hov = ImGui::IsItemHovered();
        Tip(sel ? "The mod you are working on." : "Click to work on this mod.");
        ImDrawList* cdl = ImGui::GetWindowDrawList();
        if (sel || hov) cdl->AddRectFilled(p, ImVec2(p.x + rw, p.y + 48), Col(sel ? LCOL(30, 42, 34, 1) : kPanel2), 6);
        if (sel) cdl->AddRectFilled(ImVec2(p.x, p.y + 10), ImVec2(p.x + 3, p.y + 38), Col(kGreen), 2);
        cdl->PushClipRect(p, ImVec2(p.x + rw - 6, p.y + 48), true);
        cdl->AddText(ThBold(), 17, ImVec2(p.x + 14, p.y + 5), Col(sel ? kText : LCOL(200, 210, 204, 1)), m.title.c_str());
        cdl->AddText(ThRegular(), 14, ImVec2(p.x + 14, p.y + 27), Col(kDim), ModHolds(m).c_str());
        cdl->PopClipRect();
        ImGui::PopID();
    }
    Heading("Keys");
    if (ImGui::BeginTable("keys", 2, ImGuiTableFlags_SizingFixedFit)) {
        KeyRow("Ctrl+S", "Save into the mod");
        KeyRow("F5", "Test in the game");
        KeyRow("Ctrl+1 ... 6", "Start, Files, Levels, Parts, Mod files, Textures");
        KeyRow("F1", "Every shortcut");
        ImGui::EndTable();
    }
    ImGui::EndChild();
}

// ---- the list of files, in groups
void FileList(Tool* t, bool levelsOnly) {
    static char filt[64];
    ImGui::SetNextItemWidth(-1);
    if (t->focusFilter) { ImGui::SetKeyboardFocusHere(); t->focusFilter = false; }
    ImGui::InputTextWithHint("##filter", levelsOnly ? "filter levels" : "filter files", filt, sizeof(filt));
    Tip("Shows only the names that hold these letters.", "Ctrl+F");
    static const char* const kGroups[3] = {"Game data", "Levels and rooms", "Part models of mods"};
    static const int kIcons[3] = {ICON_TABLE, ICON_LEVELS, ICON_CUBE};
    const ImVec4 cols[3] = {kCopper, kBlue, kGreen};
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::BeginChild("filelist", ImVec2(0, 0));
    ImGui::PopStyleColor();
    int shown = 0;
    for (int g = levelsOnly ? FK_LEVEL : FK_DATA; g <= (levelsOnly ? FK_LEVEL : FK_PART); g++) {
        bool head = false;
        for (const std::string& f : t->files) {
            if (FileKind(f) != g) continue;
            if (filt[0] && !strstr(Lower(f).c_str(), Lower(filt).c_str())) continue;
            const bool twin = PackedTwin(t, f);
            if (twin && levelsOnly) continue;
            if (!head && !levelsOnly) { Heading(kGroups[g]); head = true; }
            const char* slash = strrchr(f.c_str(), '/');
            std::string name = slash ? slash + 1 : f;
            if (g == FK_PART) {                              // "<mod> / file.part"
                const size_t parts = f.rfind("/parts/");
                const size_t modAt = parts == std::string::npos || !parts ? std::string::npos : f.rfind('/', parts - 1);
                if (modAt != std::string::npos) name = f.substr(modAt + 1, parts - modAt - 1) + " / " + name;
            } else if (name.size() > 4) name.erase(name.size() - 4);
            const ImVec2 p = ImGui::GetCursorScreenPos();
            const bool sel = t->doc && t->doc->path == f;
            ImGui::PushID(f.c_str());
            if (ImGui::Selectable("##f", sel)) {
                if (MtLevelDirty() && !sel) t->status = "Save or revert your changes to the level first.";
                else {
                    OpenDoc(t, f);
                    if (levelsOnly) SelectFirstZone(t);
                }
            }
            Tip(twin ? "The packed copy of the same level. The tool shows the plain one." : FileHint(f));
            ImGui::PopID();
            ImDrawList* dl = ImGui::GetWindowDrawList();
            DrawIcon(dl, kIcons[g], ImVec2(p.x + 11, p.y + ImGui::GetTextLineHeight() * 0.5f + 1), 13, Col(cols[g], twin ? 0.35f : sel ? 1.0f : 0.75f));
            dl->AddText(ImVec2(p.x + 26, p.y), Col(twin ? kDim : kText, twin ? 0.6f : 1.0f), name.c_str());
            shown++;
        }
    }
    if (!shown) ImGui::TextDisabled(filt[0] ? "No file has that in its name." : "No files found on the disc.");
    ImGui::EndChild();
}

void Crumbs(Tool* t) {
    const Doc* d = t->doc;
    const char* slash = strrchr(d->path.c_str(), '/');
    ImGui::PushFont(ThBold(), 0.0f);
    ImGui::TextUnformatted(slash ? slash + 1 : d->path.c_str());
    ImGui::PopFont();
    if (t->sel > 0) {
        ImGui::SameLine(0, 8); ImGui::TextDisabled(">");
        ImGui::SameLine(0, 8); ImGui::TextUnformatted(d->nodes[t->sel].label.c_str());
    }
}

void FilesPage(Tool* t, f32 w, f32 avail) {
    ImGui::BeginChild("files", ImVec2(260, avail), ImGuiChildFlags_Borders);
    FileList(t, false);
    ImGui::EndChild();
    ImGui::SameLine();
    if (!t->doc) {
        ImGui::BeginChild("nofile", ImVec2(0, avail), ImGuiChildFlags_Borders);
        EmptyState(ICON_FILE, "Pick a file on the left",
                   "global_binary holds the game's tables and all its text. shared_parts has the models of the monster parts, "
                   "shared_texture and shared_ui the pictures. The other files are levels and rooms. "
                   "Hover over a file to see what it is. Nothing here changes your disc.");
        ImGui::EndChild();
        return;
    }
    ImGui::BeginChild("tree", ImVec2(w * 0.2f, avail), ImGuiChildFlags_Borders | ImGuiChildFlags_ResizeX);
    DrawTree(t, 0);
    ImGui::EndChild();
    ImGui::SameLine();

    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::BeginChild("details", ImVec2(0, avail));
    ImGui::PopStyleColor();
    const Node& n = t->doc->nodes[t->sel];
    std::vector<Field> fields;
    NodeFields(t, &fields);
    Crumbs(t);
    if (!t->doc->error.empty()) ImGui::TextColored(kCopper, "%s", t->doc->error.c_str());
    BOOL list = n.kind == K_TABLE || n.kind == K_STRINGS, tex = n.kind == K_TEX || n.kind == K_STEX;
    if (t->doc->part || IsZone(t->doc, n)) {
        ImGui::BeginChild("model", ImVec2(0, ImGui::GetContentRegionAvail().y * 0.62f), ImGuiChildFlags_Borders);
        DrawModel(t);
        ImGui::EndChild();
    }
    BOOL gallery = FALSE;
    for (int k : n.kids) gallery |= t->doc->nodes[k].kind == K_TEX || t->doc->nodes[k].kind == K_STEX;
    if (gallery) {
        ImGui::BeginChild("gallery", ImVec2(0, ImGui::GetContentRegionAvail().y * 0.7f), ImGuiChildFlags_Borders);
        DrawGallery(t);
        ImGui::EndChild();
    }
    f32 top = ImGui::GetContentRegionAvail().y;
    if (list || tex) {
        ImGui::BeginChild("list", ImVec2(0, top * (tex ? 0.55f : 0.38f)), ImGuiChildFlags_Borders);
        if (tex) DrawTexture(t);
        else DrawList(t);
        ImGui::EndChild();
    }
    ImGui::BeginChild("fields", ImVec2(t->showHex ? ImGui::GetContentRegionAvail().x - 590 : 0.0f, 0), ImGuiChildFlags_Borders);
    t->hover = -1;
    if (fields.empty()) ImGui::TextDisabled(list ? "Pick a row above to see its values." : "Pick something in the tree to see its values.");
    else if (ImGui::BeginTable("fields", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_Resizable)) {
        ImGui::TableSetupColumn("field");
        ImGui::TableSetupColumn("type");
        ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("offset");
        ImGui::TableHeadersRow();
        for (size_t i = 0; i < fields.size(); i++) {
            const Field& fd = fields[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            if (fd.size) {
                ImGui::Selectable(fd.name.c_str(), false, ImGuiSelectableFlags_SpanAllColumns);
                if (ImGui::IsItemHovered()) t->hover = (int)i;
            } else ImGui::TextDisabled("%s", fd.name.c_str());
            ImGui::TableNextColumn(); ImGui::TextDisabled("%s", fd.type.c_str());
            ImGui::TableNextColumn(); ImGui::TextUnformatted(fd.value.c_str());
            ImGui::TableNextColumn(); if (fd.size) { ImGui::PushFont(ThMono(), 15.0f); ImGui::TextDisabled("%08X", fd.off); ImGui::PopFont(); }
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
    if (t->showHex) {
        ImGui::SameLine();
        ImGui::BeginChild("hex", ImVec2(0, 0), ImGuiChildFlags_Borders);
        u32 off = n.off, size = n.size;
        if (n.kind == K_TABLE && t->row >= 0) {          // the picked row's bytes
            const GameDbTable* tb = t->doc->Table(n.a);
            off = t->doc->Off(tb->rows + (u32)t->row * tb->rowSize);
            size = tb->rowSize;
        } else if (n.kind == K_STRINGS && t->row >= 0 && fields.size() > 1) { off = fields[1].off; size = fields[1].size; }
        const Field* hi = t->hover >= 0 ? &fields[t->hover] : fields.size() == 1 || (n.kind == K_STRINGS && fields.size() > 1) ? &fields.back() : NULL;
        if (n.kind == K_SLOT && fields.size() > 1) { off = fields[1].off; size = 0x40; }
        ImGui::TextDisabled("Bytes on the disc, %08X-%08X", off, off + size);
        Tip("The file as it is on your disc. Hover over a field on the left to see which bytes it is read from.", "Ctrl+B");
        ImGui::PushFont(ThMono(), 15.0f);
        DrawHex(t->doc, off, size, hi);
        ImGui::PopFont();
        ImGui::EndChild();
    }
    ImGui::EndChild();
}

void LevelsPage(Tool* t, f32 avail) {
    ImGui::BeginChild("levels", ImVec2(260, avail), ImGuiChildFlags_Borders);
    FileList(t, true);
    ImGui::EndChild();
    ImGui::SameLine();
    const Doc* d = t->doc;
    const bool level = d && d->zones && FileKind(d->path) == FK_LEVEL;
    ImGui::BeginChild("leveledit", ImVec2(0, avail), ImGuiChildFlags_Borders);
    if (!level) {
        EmptyState(ICON_LEVELS, "Pick a level on the left",
                   "You get the room in 3D, drawn as the game draws it, and the list of its objects. Pick an object to move, turn, scale, "
                   "copy or remove it; the Lights and Places tabs change the lights and where characters and cameras stand. "
                   "Save writes the changes into your mod; the game uses them the next time it loads the level.");
        ImGui::EndChild();
        return;
    }
    if (!IsZone(d, d->nodes[t->sel])) SelectFirstZone(t);
    // the file's zones as a row of buttons
    const char* slash = strrchr(d->path.c_str(), '/');
    ImGui::AlignTextToFramePadding();
    ImGui::PushFont(ThBold(), 0.0f);
    ImGui::TextUnformatted(slash ? slash + 1 : d->path.c_str());
    ImGui::PopFont();
    int zones = 0;
    for (size_t i = 0; i < d->nodes.size(); i++) {
        const Node& n = d->nodes[i];
        if (!IsZone(d, n)) continue;
        char lb[48];
        snprintf(lb, sizeof(lb), "Zone %d", d->secs[n.a].type);
        ImGui::SameLine(0, zones ? 6.0f : 16.0f);
        const bool sel = (int)i == t->sel;
        if (sel) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_Header));
        ImGui::BeginDisabled(MtLevelDirty() && !sel);
        if (ImGui::Button(lb)) { t->sel = (int)i; t->row = -1; }
        ImGui::EndDisabled();
        if (sel) ImGui::PopStyleColor();
        char tip[128];
        snprintf(tip, sizeof(tip), "A level file is made of zones that the game loads one by one. This one is %.1f MB.", n.size / 1048576.0f);
        Tip(tip);
        zones++;
    }
    if (!zones) { ImGui::TextDisabled("   This file has no zone the tool can show."); ImGui::EndChild(); return; }
    ImGui::SameLine(0, 16);
    if (ImGui::Button("Show in Files")) t->ws = WS_FILES;
    Tip("The same file with its sections, values and bytes.", "Ctrl+2");
    DrawModel(t);
    ImGui::EndChild();
}

void Keys(Tool* t) {
    ImGuiIO& io = ImGui::GetIO();
    if (ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId)) return;
    static const ImGuiKey kDigits[WS_COUNT] = {ImGuiKey_1, ImGuiKey_2, ImGuiKey_3, ImGuiKey_4, ImGuiKey_5, ImGuiKey_6};
    if (io.KeyCtrl) {
        for (int ws = 0; ws < WS_COUNT; ws++) if (ImGui::IsKeyPressed(kDigits[ws], false)) GoTo(t, ws);
        if (ImGui::IsKeyPressed(ImGuiKey_N, false)) t->dialogOpen = DLG_NEWMOD;
        if (ImGui::IsKeyPressed(ImGuiKey_O, false)) OpenFileDialog(t);
        if (ImGui::IsKeyPressed(ImGuiKey_S, false)) SaveChanges(t);
        if (ImGui::IsKeyPressed(ImGuiKey_P, false)) Package(t);
        if (ImGui::IsKeyPressed(ImGuiKey_B, false)) t->showHex = !t->showHex;
        if (ImGui::IsKeyPressed(ImGuiKey_R, false)) { ListFiles(t); ScanMods(); t->status = "Read the file list and the mods folder again."; }
        if (ImGui::IsKeyPressed(ImGuiKey_F, false)) {
            if (t->ws == WS_START) t->ws = WS_FILES;
            if (t->ws == WS_PARTS) MtPartEditorFocusFilter();
            else t->focusFilter = true;
        }
    }
    if (ImGui::IsKeyPressed(ImGuiKey_F5, false)) StartGame(t, false);
    if (ImGui::IsKeyPressed(ImGuiKey_F1, false)) t->dialogOpen = DLG_KEYS;
}

void Build(Tool* t, f32 w, f32 h) {
    if (++sModsAge > 180) ScanMods();                        // a folder made outside the tool shows up by itself
    Keys(t);
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(w, h));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("modtool", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                 ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);
    ImGui::PopStyleVar();
    MenuBar(t);
    TopBar(t, w);
    const f32 top = ImGui::GetCursorScreenPos().y;
    if (t->ws == WS_START) StartPage(t, w, h);
    else {
        const f32 pad = 10, avail = h - kStatusH - top - pad * 2;
        ImGui::SetCursorScreenPos(ImVec2(pad, top + pad));
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
        ImGui::BeginChild("workspace", ImVec2(w - pad * 2, avail));
        ImGui::PopStyleColor();
        if (t->ws == WS_PARTS) MtPartEditorDraw();
        else if (t->ws == WS_MODFILES) MtModFilesDraw();
        else if (t->ws == WS_TEXPACK) MtTexPackDraw();
        else if (t->ws == WS_LEVELS) LevelsPage(t, avail);
        else FilesPage(t, w, avail);
        ImGui::EndChild();
    }
    StatusBar(t, w, h);
    Dialogs(t);
    ImGui::End();
    if (t->openFrames) t->openFrames--;
}

LRESULT CALLBACK ToolProc(HWND w, UINT m, WPARAM wp, LPARAM lp) {
    if (ImGui_ImplWin32_WndProcHandler(w, m, wp, lp)) return 1;
    if (m == WM_CLOSE && sTool) { sTool->quit = TRUE; return 0; }
    if (m == WM_DROPFILES && sTool) {                    // a .sir or .part dropped on the window
        char path[MAX_PATH];
        if (DragQueryFileA((HDROP)wp, 0, path, MAX_PATH)) sTool->dropped = path;
        DragFinish((HDROP)wp);
        return 0;
    }
    if (m == WM_SIZE && sTool && wp != SIZE_MINIMIZED) { sTool->resizeW = LOWORD(lp); sTool->resizeH = HIWORD(lp); return 0; }
    return DefWindowProcA(w, m, wp, lp);
}

}  // namespace

bool MtReadGameFile(const std::string& discPath, std::vector<u8>* out, std::string* from) { return ReadDiscFile(discPath, out, from) != FALSE; }

// ---- the mod that is worked on: one for the whole tool (the part editor and the level editor save into it)
static std::string& sActiveMod(void) { static std::string* s = new std::string; return *s; }
const std::string& MtActiveMod(void) { return sActiveMod(); }
void MtSetActiveMod(const std::string& mod) { sActiveMod() = mod; }

// A new mod folder with its mod.ini. false and why when the name will not do or the folder cannot be made.
bool MtNewMod(const std::string& name, const char* title, const char* author, const char* about, const char* category, std::string* why) {
    std::string none;
    if (!why) why = &none;
    if (name.empty() || name[0] == ' ' || name.back() == ' ') { *why = "A mod needs a name."; return false; }
    for (char c : name)
        if (!isalnum((u8)c) && !strchr(" _-", c)) { *why = "Use letters, digits, spaces, _ and - in the folder's name."; return false; }
    const std::string dir = std::string(PortModsDir()) + "\\" + name;
    CreateDirectoryA(PortModsDir(), NULL);
    if (!CreateDirectoryA(dir.c_str(), NULL)) {
        *why = GetLastError() == ERROR_ALREADY_EXISTS ? "There is a mod of that name already." : "Cannot make the folder " + dir;
        return false;
    }
    FILE* f = fopen((dir + "\\mod.ini").c_str(), "wb");
    if (!f) { *why = "Cannot write " + dir + "\\mod.ini"; return false; }
    fprintf(f, "[mod]\r\nname = %s\r\n", title && title[0] ? title : name.c_str());
    if (about && about[0]) fprintf(f, "description = %s\r\n", about);
    if (author && author[0]) fprintf(f, "author = %s\r\n", author);
    fprintf(f, "version = 1.0\r\ncategory = %s\r\n", category && category[0] ? category : "Other");
    if (fclose(f) != 0) { *why = "Cannot write " + dir + "\\mod.ini"; return false; }
    return true;
}

// A zip of the mod's folder in `outDir`, made by Windows' own tar.exe. The zip's path; "" and why when it failed.
// With a zip, *why is a note to show after its path.
std::string MtPackageMod(const std::string& mod, const char* outDir, std::string* why) {
    if (mod.empty()) { *why = "Pick the mod to package first."; return ""; }
    const std::string dir = std::string(PortModsDir()) + "\\" + mod;
    if (GetFileAttributesA(dir.c_str()) == INVALID_FILE_ATTRIBUTES) { *why = "Cannot find the folder " + dir; return ""; }
    char sys[MAX_PATH];
    UINT n = GetSystemDirectoryA(sys, MAX_PATH);
    const std::string tar = std::string(n && n < MAX_PATH ? sys : "C:\\Windows\\System32") + "\\tar.exe";
    if (GetFileAttributesA(tar.c_str()) == INVALID_FILE_ATTRIBUTES) { *why = "Cannot zip: this Windows has no tar.exe. Zip the mod's folder by hand."; return ""; }
    CreateDirectoryA(outDir, NULL);
    const std::string zip = std::string(outDir) + "\\" + mod + ".zip";
    DeleteFileA(zip.c_str());
    std::string line = "\"" + tar + "\" -a -c -f \"" + zip + "\" -C \"" + PortModsDir() + "\" \"" + mod + "\"";
    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessA(tar.c_str(), &line[0], NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) { *why = "Cannot start tar.exe."; return ""; }
    DWORD code = 1;
    if (WaitForSingleObject(pi.hProcess, 120000) == WAIT_OBJECT_0) GetExitCodeProcess(pi.hProcess, &code);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (code || GetFileAttributesA(zip.c_str()) == INVALID_FILE_ATTRIBUTES) { *why = "Cannot write " + zip; return ""; }
    *why = GetFileAttributesA((dir + "\\files").c_str()) != INVALID_FILE_ATTRIBUTES
               ? "   Careful: its files\\ folder holds copies of game files. Do not share those."
               : "   Players unzip it into their mods folder.";
    return zip;
}

// Exports go next to the exe (export	extures), never into the game data.
static void DefaultExportDir(Tool* t) {
    char exe[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, exe, MAX_PATH);
    char* slash = n && n < MAX_PATH ? strrchr(exe, '\\') : NULL;
    if (slash) *slash = 0;
    snprintf(t->exportDir, sizeof(t->exportDir), "%s\\export", slash ? exe : ".");
}

// The tool: a window until it is closed, or with `shot` one picture into that PNG. `open` is a disc path
// ("streams/global_binary.sir") or a file, `select` the start of a tree label, `row` a row or string to pick.
int PortModToolRun(const char* open, const char* select, int row, const char* shot) {
    u32 W = 1600, H = 900;
    Tool t;
    sActiveMod().clear();
    if (getenv("PORT_MODTOOL_FLAT")) t.cam.game = false;   // PORT_MODTOOL_FLAT=1: the model view starts in the flat debug view (comparisons)
    if (getenv("PORT_MODTOOL_NOGLOW")) t.cam.glow = false;   // =1: "room glow" starts unticked (comparisons)
    sTool = &t;
    DefaultExportDir(&t);
    DictScanDol();
    ListFiles(&t);
    ScanMods();
    // --modtool-open: a workspace (start, files, levels, parts) or a file; a level's zone opens in the level editor.
    static const char* const kWsOpen[WS_COUNT] = {"start", "files", "levels", "parts", "modfiles", "textures"};
    int ws = -1;
    for (int i = 0; open && i < WS_COUNT; i++) if (!_stricmp(open, kWsOpen[i])) ws = i;
    if (ws >= 0) t.ws = ws;
    else if (open) { OpenDoc(&t, open); t.ws = WS_FILES; }
    if (t.ws == WS_PARTS) MtPartEditorSelect(select);
    else if (t.ws == WS_MODFILES) MtModFilesSelect(select);
    else if (t.ws == WS_TEXPACK) MtTexPackSelect(select);
    else Select(&t, select);
    t.row = row;
    if (ws < 0 && t.doc && !t.doc->part && FileKind(t.doc->path) == FK_LEVEL && IsZone(t.doc, t.doc->nodes[t.sel])) t.ws = WS_LEVELS;
    if (const char* dlg = getenv("PORT_MODTOOL_DIALOG"))    // headless pictures of a dialog: newmod, keys, about
        t.dialogOpen = !strcmp(dlg, "newmod") ? DLG_NEWMOD : !strcmp(dlg, "keys") ? DLG_KEYS : !strcmp(dlg, "about") ? DLG_ABOUT : DLG_NONE;
    if (!shot) {
        WNDCLASSA wc = {};
        wc.lpfnWndProc = ToolProc;
        wc.hInstance = GetModuleHandleA(NULL);
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = "MonsterLabModTool";
        RegisterClassA(&wc);
        RECT r = {0, 0, (LONG)W, (LONG)H};
        AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
        t.wnd = CreateWindowA(wc.lpszClassName, "Monster Lab mod tool", WS_OVERLAPPEDWINDOW | WS_VISIBLE, CW_USEDEFAULT, CW_USEDEFAULT,
                              r.right - r.left, r.bottom - r.top, NULL, NULL, wc.hInstance, NULL);
        if (!t.wnd) { sTool = NULL; return 1; }
        DragAcceptFiles(t.wnd, TRUE);
    }
    ID3D11Device* dev = NULL;
    ID3D11DeviceContext* ctx = NULL;
    IDXGISwapChain* swap = NULL;
    ID3D11Texture2D* target = NULL;
    ID3D11RenderTargetView* rtv = NULL;
    static const D3D_DRIVER_TYPE kDrivers[2] = {D3D_DRIVER_TYPE_HARDWARE, D3D_DRIVER_TYPE_WARP};
    HRESULT hr = E_FAIL;
    // PORT_MODTOOL_BENCH=N (headless, with --modtool-shot): N frames of the model view while the camera turns, timed;
    // on the hardware device, as the window uses.
    const char* benchEnv = getenv("PORT_MODTOOL_BENCH");
    const int bench = benchEnv ? atoi(benchEnv) : 0;
    for (int i = shot && !bench ? 1 : 0; i < 2 && FAILED(hr); i++) {
        if (t.wnd) {
            DXGI_SWAP_CHAIN_DESC sd = {};
            sd.BufferCount = 2; sd.BufferDesc.Width = W; sd.BufferDesc.Height = H; sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; sd.OutputWindow = t.wnd; sd.SampleDesc.Count = 1; sd.Windowed = TRUE;
            hr = D3D11CreateDeviceAndSwapChain(NULL, kDrivers[i], NULL, 0, NULL, 0, D3D11_SDK_VERSION, &sd, &swap, &dev, NULL, &ctx);
        } else {
            hr = D3D11CreateDevice(NULL, kDrivers[i], NULL, 0, NULL, 0, D3D11_SDK_VERSION, &dev, NULL, &ctx);
        }
    }
    auto makeTarget = [&]() {
        if (swap) swap->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&target);
        else {
            D3D11_TEXTURE2D_DESC d = {};
            d.Width = W; d.Height = H; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            d.SampleDesc.Count = 1; d.BindFlags = D3D11_BIND_RENDER_TARGET;
            dev->CreateTexture2D(&d, NULL, &target);
        }
        if (target) dev->CreateRenderTargetView(target, NULL, &rtv);
    };
    if (SUCCEEDED(hr)) makeTarget();
    // The game's view: in the window (and timed) on the graphics card, one frame of the room's glow per frame of the
    // tool; the game's renderer would otherwise take the software rasteriser, as it does without a window.
    if (t.wnd || bench) gPortOptions.gpu = TRUE;
    MtGameViewInteractive(t.wnd || bench);
    int result = 1;
    if (rtv) {
        ImGuiContext* gui = ImGui::CreateContext();
        ImGui::SetCurrentContext(gui);
        ImGuiIO& io = ImGui::GetIO();
        io.IniFilename = NULL;
        ThFonts(17.0f);
        ThApply(false);
        if (t.wnd) ImGui_ImplWin32_Init(t.wnd);
        ImGui_ImplDX11_Init(dev, ctx);
        t.dev = dev;
        t.ctx = ctx;
        f32 clear[4] = {kBg.x, kBg.y, kBg.z, 1.0f};
        for (int frame = 0; !t.quit; frame++) {
            if (t.wnd) {
                MSG msg;
                while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) { TranslateMessage(&msg); DispatchMessageA(&msg); }
                if (t.resizeW && t.resizeH) {
                    rtv->Release(); target->Release(); rtv = NULL; target = NULL;
                    swap->ResizeBuffers(0, t.resizeW, t.resizeH, DXGI_FORMAT_UNKNOWN, 0);
                    W = t.resizeW; H = t.resizeH; t.resizeW = t.resizeH = 0;
                    makeTarget();
                    if (!rtv) break;
                }
                ImGui_ImplWin32_NewFrame();
            } else {
                io.DisplaySize = ImVec2((f32)W, (f32)H);
                io.DeltaTime = 1.0f / 60.0f;
            }
            ImGui_ImplDX11_NewFrame();
            ImGui::NewFrame();
            t.cam.time = t.wnd ? (f32)ImGui::GetTime() : 0.25f;
            if (t.wnd && frame % 20 == 0) ReloadIfChanged(&t);
            if (!t.dropped.empty()) { OpenAndShow(&t, t.dropped, NULL); t.dropped.clear(); }
            Build(&t, io.DisplaySize.x, io.DisplaySize.y);
            ImGui::Render();
            ctx->OMSetRenderTargets(1, &rtv, NULL);
            ctx->ClearRenderTargetView(rtv, clear);
            MtGameViewSyncBegin();
            ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
            MtGameViewSyncEnd();
            if (swap) swap->Present(1, 0);
            else if (bench > 0 && frame >= 3 && frame < 3 + bench) {   // timed frames: the camera turns as a drag turns it
                ID3D11Query* q = NULL;
                D3D11_QUERY_DESC qd = {D3D11_QUERY_EVENT, 0};
                if (SUCCEEDED(dev->CreateQuery(&qd, &q))) {
                    ctx->End(q);
                    BOOL done = FALSE;
                    while (ctx->GetData(q, &done, sizeof(done), 0) == S_FALSE) {}
                    q->Release();
                }
                static LARGE_INTEGER last, freq;
                static std::vector<f64> ms;
                LARGE_INTEGER now;
                QueryPerformanceCounter(&now);
                if (!freq.QuadPart) QueryPerformanceFrequency(&freq);
                else ms.push_back((now.QuadPart - last.QuadPart) * 1000.0 / freq.QuadPart);
                last = now;
                t.cam.yaw += 0.05f;
                if (frame == 2 + bench) {
                    std::vector<f64> s = ms;
                    std::sort(s.begin(), s.end());
                    f64 sum = 0;
                    for (f64 v : s) sum += v;
                    if (!s.empty())
                        fprintf(stderr, "[modtool] bench: %u frames, mean %.2f ms (%.1f fps), median %.2f, p95 %.2f, max %.2f\n", (u32)s.size(),
                                sum / s.size(), 1000.0 * s.size() / sum, s[s.size() / 2], s[s.size() * 95 / 100], s.back());
                    MtGameViewProfile();
                }
            }
            else if (frame >= 3) {                               // the layout has settled
                ctx->OMSetRenderTargets(0, NULL, NULL);
                result = PortGfxSaveTexture(dev, ctx, target, W, H, shot) ? 0 : 1;
                if (result) fprintf(stderr, "[modtool] cannot write %s\n", shot);
                break;
            }
        }
        if (t.wnd) result = 0;
        ImGui_ImplDX11_Shutdown();
        if (t.wnd) ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext(gui);
    }
    if (rtv) rtv->Release();
    if (target) target->Release();
    if (swap) swap->Release();
    if (ctx) ctx->Release();
    if (dev) dev->Release();
    if (t.wnd) { DestroyWindow(t.wnd); UnregisterClassA("MonsterLabModTool", GetModuleHandleA(NULL)); }
    if (t.srv) t.srv->Release();
    MtViewDestroy(t.view);
    DropThumbs(&t);
    delete t.doc;
    sTool = NULL;
    return result;
}

// With the player's disc (tools/modtool_test.py): opens a few files and checks what the tree holds.
int PortModToolTest(const char* part) {
    int fails = 0;
    DictScanDol();
    Tool t;
    ListFiles(&t);
    if (t.files.size() < 40) { fprintf(stderr, "[modtool] test: only %u files listed\n", (u32)t.files.size()); fails++; }
    struct Want { const char* path; int minSections; } wants[] = {
        {"catalog.sir", 0}, {"streams/global_binary.sir", 2}, {"streams/village_level.sir", 3}, {"streams/shared_texture.sir", 1}};
    for (const Want& w : wants) {
        OpenDoc(&t, w.path);
        if (!t.doc || (s32)t.doc->secs.size() < w.minSections || (w.minSections && !t.doc->error.empty())) {
            fprintf(stderr, "[modtool] test: %s: %s\n", w.path, t.doc ? t.doc->error.c_str() : t.status.c_str());
            fails++;
            continue;
        }
        fprintf(stderr, "[modtool] test: %s: %u bytes, %u sections, %u nodes\n", w.path, (u32)t.doc->raw.size(), (u32)t.doc->secs.size(),
                (u32)t.doc->nodes.size());
        if (!strcmp(w.path, "streams/global_binary.sir")) {
            int tables = 0, textures = 0, slots = 0;
            for (const Node& n : t.doc->nodes) tables += n.kind == K_TABLE, textures += n.kind == K_TEX, slots += n.kind == K_SLOT;
            const GameDbTable* parts = t.doc->Table(0);
            std::vector<Field> f;
            for (int k = 0; k < GAMEDB_TABLE_COUNT && f.empty(); k++)
                if (t.doc->Table(k)->count) RowFields(t.doc, k, 0, &f);
            fprintf(stderr, "[modtool] test: global_binary.sir: %d tables, %d textures, %d header slots, %u strings, first row %u fields\n",
                    tables, textures, slots, t.doc->strings ? t.doc->strings->count : 0, (u32)f.size());
            int decoded = 0;
            for (const Node& n : t.doc->nodes) {
                TexRef r;
                std::vector<u32> rgba;
                decoded += n.kind == K_TEX && TexOf(t.doc, n, &r) && Decode(r, &rgba);
            }
            fprintf(stderr, "[modtool] test: global_binary.sir: %d of %d textures decoded\n", decoded, textures);
            if (decoded != textures) fails++;
            if (!t.doc->converted || tables != GAMEDB_TABLE_COUNT || textures < 10 || slots < 10 || !t.doc->strings || f.empty() || !parts) fails++;
            // The typed bytes of a field are the disc bytes the loader converted: a 4-byte int column read
            // big-endian from the raw copy must give the value of the converted row.
            for (const Field& x : f)
                if (x.size == 4 && x.type == "int" && x.value.find("->") == std::string::npos &&
                    (s32)Be32(&t.doc->raw[x.off]) != atoi(x.value.c_str())) { fprintf(stderr, "[modtool] test: %s at %08X differs\n", x.name.c_str(), x.off); fails++; }
        }
    }
    // Models: the black hole's template head (shared_parts.sir zone 23) and the village's own zone.
    struct WantModel { const char* path; s32 zone; u32 minTris; } models[] = {{"streams/shared_parts.sir", 23, 300}, {"streams/village_level.sir", 1, 20000}};
    for (const WantModel& m : models) {
        OpenDoc(&t, m.path);
        BOOL found = FALSE;
        for (const Node& n : t.doc->nodes) {
            if (n.kind != K_SECTION || t.doc->secs[n.a].type != m.zone) continue;
            found = TRUE;
            MtZone z;
            bool ok = MtZoneScan(t.doc->raw.data() + n.off, n.size, &z);
            u32 textured = 0;
            for (const MtBatch& b : z.batches) {
                std::vector<u32> rgba;
                u32 w, h;
                textured += MtBatchTexture(t.doc->raw.data() + n.off, n.size, z, b, &rgba, &w, &h) ? 1 : 0;
            }
            fprintf(stderr, "[modtool] test: %s zone %d: base %08X, %u display lists (%u with a texture), %u triangles%s%s\n", m.path, m.zone, z.base,
                    (u32)z.batches.size(), textured, (u32)z.verts.size() / 3, ok ? "" : ": ", z.error.c_str());
            if (!ok || z.verts.size() / 3 < m.minTris || !textured) fails++;
        }
        if (!found) { fprintf(stderr, "[modtool] test: %s has no zone %d\n", m.path, m.zone); fails++; }
    }
    // Every texture of shared_texture.sir decodes; one goes out as PNG and DDS and comes back the same.
    OpenDoc(&t, "streams/shared_texture.sir");
    int texTotal = 0, texDecoded = 0;
    const Node* first = NULL;
    for (const Node& n : t.doc->nodes) {
        if (n.kind != K_STEX) continue;
        texTotal++;
        TexRef r;
        std::vector<u32> rgba;
        if (TexOf(t.doc, n, &r) && Decode(r, &rgba)) { texDecoded++; if (!first && !(r.w & 3) && !(r.h & 3)) first = &n; }
    }
    fprintf(stderr, "[modtool] test: shared_texture.sir: %d of %d textures decoded\n", texDecoded, texTotal);
    if (texTotal < 500 || texDecoded != texTotal || !first) fails++;
    else {
        char dir[MAX_PATH + 64];
        DWORD n = GetTempPathA(MAX_PATH, dir);
        snprintf(dir + n, sizeof(dir) - n, "modtool_test_%lu", GetCurrentProcessId());
        TexRef r;
        std::vector<u32> rgba;
        TexOf(t.doc, *first, &r);
        Decode(r, &rgba);
        std::string msg = ExportTexture(r, dir, TRUE);
        std::string base = std::string(dir) + "\\" + PackName(r);
        u32 w = 0, h = 0;
        const char* why = NULL;
        u32* back = PortPngRead((base + ".png").c_str(), &w, &h, &why);
        PortModImage dds = {};
        BOOL ddsOk = PortDdsRead((base + ".dds").c_str(), &dds, &why);
        BOOL same = back && w == r.w && h == r.h && !memcmp(back, rgba.data(), rgba.size() * 4);
        fprintf(stderr, "[modtool] test: export %s: %s; PNG %s, DDS %s\n", r.name.c_str(), msg.c_str(), same ? "same pixels" : "DIFFERS",
                ddsOk && dds.w == r.w && dds.h == r.h ? "read back" : "NOT READ");
        if (!same || !ddsOk || dds.w != r.w) fails++;
        free(back);
        free(dds.data);
        DeleteFileA((base + ".png").c_str());
        DeleteFileA((base + ".dds").c_str());
        RemoveDirectoryA(dir);
    }
    // A mod's .part (tools/modtool_test.py builds the black hole head into %TEMP%): over its template, with its lights,
    // and opened again when the file changes.
    if (part) {
        char copy[MAX_PATH + 64];
        DWORD n = GetTempPathA(MAX_PATH, copy);
        snprintf(copy + n, sizeof(copy) - n, "modtool_test_%lu.part", GetCurrentProcessId());
        std::vector<u8> bytes;
        BOOL read = ReadHost(part, &bytes);
        FILE* f = read ? fopen(copy, "wb") : NULL;
        if (f) { fwrite(bytes.data(), 1, bytes.size(), f); fclose(f); }
        OpenDoc(&t, copy);
        MtZone z;
        bool ok = f && t.doc->part && MtZoneScan(t.doc->zone.data(), (u32)t.doc->zone.size(), &z, &t.doc->lights);
        u32 lightTris = 0, solidTris = 0;
        for (const MtBatch& b : z.batches) (b.light >= 0 ? lightTris : solidTris) += b.count / 3;
        fprintf(stderr, "[modtool] test: %s: zone %u, %u lights, %u solid and %u light triangles%s%s\n", part, t.doc->zoneNum,
                (u32)t.doc->lights.size(), solidTris, lightTris, t.doc->error.empty() ? "" : ": ", t.doc->error.c_str());
        if (!ok || !solidTris || (t.doc->lights.size() && !lightTris)) fails++;
        // Change the file (one byte of a name) and look again, as the window does every 20 frames.
        Sleep(20);
        bytes[0x44] ^= 1;
        f = fopen(copy, "wb");
        if (f) { fwrite(bytes.data(), 1, bytes.size(), f); fclose(f); }
        ReloadIfChanged(&t);
        fprintf(stderr, "[modtool] test: changed on disk: %s\n", t.reloads == 1 ? "opened again" : "NOT SEEN");
        if (t.reloads != 1) fails++;
        DeleteFileA(copy);
    }
    delete t.doc;
    fprintf(stderr, fails ? "MODTOOL FAIL (%d)\n" : "MODTOOL OK\n", fails);
    return fails ? 1 : 0;
}

// For the part editor: the pictures of the parts. ImTextureID is the view itself.
static std::map<std::string, ID3D11ShaderResourceView*> sFileIcons;

MtIcon MtDiscIcon(const std::string& name) {
    static Doc* doc;
    static BOOL tried;
    static std::map<std::string, MtIcon> made;
    if (!tried) {
        tried = TRUE;
        std::vector<u8> bytes;
        std::string from;
        if (ReadDiscFile("streams/shared_texture.sir", &bytes, &from)) doc = BuildDoc("streams/shared_texture.sir", from, std::move(bytes));
    }
    auto it = made.find(name);
    if (it != made.end()) return it->second;
    MtIcon icon;
    for (size_t i = 0; doc && sTool && i < doc->nodes.size(); i++) {
        const Node& n = doc->nodes[i];
        if (n.kind != K_STEX || n.label.compare(0, name.size() + 2, name + "  ")) continue;
        TexRef r;
        if (!TexOf(doc, n, &r)) continue;
        icon.picture = (unsigned long long)(uintptr_t)MakeSrv(sTool->dev, r);
        icon.pack = PackName(r);
        break;
    }
    made[name] = icon;
    return icon;
}

unsigned long long MtFileIcon(const std::string& path) {
    auto it = sFileIcons.find(path);
    if (it == sFileIcons.end()) {
        u32 w = 0, h = 0;
        const char* why = NULL;
        u32* rgba = PortPngRead(path.c_str(), &w, &h, &why);
        ID3D11ShaderResourceView* srv = NULL;
        if (rgba && sTool && sTool->dev) {
            D3D11_TEXTURE2D_DESC d = {};
            d.Width = w; d.Height = h; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
            d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
            D3D11_SUBRESOURCE_DATA init = {rgba, w * 4, 0};
            ID3D11Texture2D* tx = NULL;
            if (SUCCEEDED(sTool->dev->CreateTexture2D(&d, &init, &tx))) {
                sTool->dev->CreateShaderResourceView(tx, NULL, &srv);
                tx->Release();
            }
        }
        free(rgba);
        it = sFileIcons.insert(std::make_pair(path, srv)).first;
    }
    return (unsigned long long)(uintptr_t)it->second;
}

unsigned long long MtPictureUpload(const u32* rgba, u32 w, u32 h) {
    if (!rgba || !w || !h || !sTool || !sTool->dev) return 0;
    D3D11_TEXTURE2D_DESC d = {};
    d.Width = w; d.Height = h; d.MipLevels = 1; d.ArraySize = 1; d.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA init = {rgba, w * 4, 0};
    ID3D11Texture2D* tx = NULL;
    ID3D11ShaderResourceView* srv = NULL;
    if (SUCCEEDED(sTool->dev->CreateTexture2D(&d, &init, &tx))) {
        sTool->dev->CreateShaderResourceView(tx, NULL, &srv);
        tx->Release();
    }
    return (unsigned long long)(uintptr_t)srv;
}

unsigned long long MtPictureUploadBlocks(u32 dxgi, u32 w, u32 h, const void* blocks, u32 pitch) {
    if (!blocks || !w || !h || !sTool || !sTool->dev) return 0;
    D3D11_TEXTURE2D_DESC d = {};
    d.Width = w; d.Height = h; d.MipLevels = 1; d.ArraySize = 1; d.Format = (DXGI_FORMAT)dxgi;
    d.SampleDesc.Count = 1; d.Usage = D3D11_USAGE_IMMUTABLE; d.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    D3D11_SUBRESOURCE_DATA init = {blocks, pitch, 0};
    ID3D11Texture2D* tx = NULL;
    ID3D11ShaderResourceView* srv = NULL;
    if (SUCCEEDED(sTool->dev->CreateTexture2D(&d, &init, &tx))) {
        sTool->dev->CreateShaderResourceView(tx, NULL, &srv);
        tx->Release();
    }
    return (unsigned long long)(uintptr_t)srv;
}

void MtPictureRelease(unsigned long long picture) {
    if (picture) ((ID3D11ShaderResourceView*)(uintptr_t)picture)->Release();
}

void MtOpenInFiles(const std::string& path) {
    if (sTool) OpenAndShow(sTool, path, NULL);
}

void MtForgetFileIcons(void) {
    for (auto& i : sFileIcons) if (i.second) i.second->Release();
    sFileIcons.clear();
}

// For the part editor: global_binary.sir converted once and kept.
bool MtGameData(MtGameDb* out) {
    static Doc* doc;
    static BOOL tried;
    if (!tried) {
        tried = TRUE;
        std::vector<u8> bytes;
        std::string from;
        if (ReadDiscFile("streams/global_binary.sir", &bytes, &from)) doc = BuildDoc("streams/global_binary.sir", from, std::move(bytes));
    }
    if (!doc || !doc->db) return false;
    out->db = doc->db;
    out->strings = doc->strings;
    return true;
}

// No game data (--selftest): a small container made here, through the same document code.
int PortSelfTestModTool(void) {
    int fails = 0;
    {   // a new mod's folder name: refused before anything is written
        std::string why;
        if (MtNewMod("bad/name", NULL, NULL, NULL, NULL, &why) || why.empty() || MtNewMod("", NULL, NULL, NULL, NULL, NULL) ||
            MtNewMod(" lead", NULL, NULL, NULL, NULL, NULL)) {
            PortLog("selftest modtool: a bad mod name is not refused");
            fails++;
        }
    }
    std::vector<u8> f(0x1000, 0);
    auto put = [&](u32 o, u32 v) { f[o] = (u8)(v >> 24); f[o + 1] = (u8)(v >> 16); f[o + 2] = (u8)(v >> 8); f[o + 3] = (u8)v; };
    put(0, SIR_MAGIC); put(4, 3); put(8, 2);
    put(0x40, (u32)-1); put(0x44, 0x800); put(0x48, 0x100); put(0x54, NameHash("SELFTEST"));
    put(0x58, 7); put(0x5C, 0x900); put(0x60, 0x200);
    memcpy(&f[0x900], "SELFTEST", 9);
    Doc* d = BuildDoc("streams/selftest_level.sir", "test", std::move(f));
    int sections = 0;
    for (const Node& n : d->nodes) sections += n.kind == K_SECTION;
    if (sections != 2 || !d->error.empty()) { PortLog("selftest modtool: %d sections, error '%s'", sections, d->error.c_str()); fails++; }
    else if (d->nodes.back().label != "section 1: zone 7, 0x200 bytes") { PortLog("selftest modtool: label '%s'", d->nodes.back().label.c_str()); fails++; }
    if (HashText(NameHash("selftest")) != "SELFTEST") { PortLog("selftest modtool: the name of a hash is not found"); fails++; }
    delete d;
    std::vector<u8> junk(16, 0x41);
    d = BuildDoc("x.sir", "test", std::move(junk));
    if (d->error.empty()) { PortLog("selftest modtool: a file without PNP0 was taken for a container"); fails++; }
    delete d;
    if (!fails) PortLog("selftest modtool: ok (container tree, names of hashes)");
    fails += PortSelfTestModToolParts();
    return fails;
}
#endif
