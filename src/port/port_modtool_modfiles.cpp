// PC port: the mod tool's "Mod files" page (include/port/port_modschema.h, docs/modding.md "Every file of a mod in the
// mod tool"). Every file of the mod that is worked on, decoded by port_modschema.cpp into named fields: a tree of what
// the file holds on the left, the picked piece on the right with an editor per field (numbers with their unit, enums
// as lists, flags as check boxes, colours as colour pickers, positions as x/y/z, pictures as pictures that can be
// exported and replaced, JSON members by what they mean). Saving writes only the changed bytes back; a file that
// is saved with no change stays the same file (the "Check" button runs the round trip).
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#include <ctype.h>
#include <float.h>
#include <stdarg.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <map>
#include <string>
#include <vector>

#include "imgui.h"
#include "port/port.h"
#include "port/port_mods.h"
#include "port/port_modschema.h"
#include "port/port_modtool.h"
#include "port/port_theme.h"

namespace {

struct Pic { unsigned long long srv = 0; u32 w = 0, h = 0; };

struct Page {
    std::string mod;                          // the folder listed
    std::vector<std::string> files;           // its files, relative ("models/moon_library/moon_library.mlm")
    int listAge = 0;
    int file = -1;
    MsDoc doc;
    int item = 0;
    char filter[64] = "";
    std::string status;
    bool statusBad = false;
    std::map<int, Pic> pics;                  // by item
    std::map<std::string, std::string> texts; // the mod's data/strings.json: text number -> text
    std::vector<std::string> roomIds;         // the mod's rooms
    std::string want;                         // a selection asked for from the command line
    bool openSel = false;                     // open the tree down to the picked item once
    int tableRow = 0;                         // a table's record shown in full
    bool redecode = false;                    // bytes changed: read the labels again once no field is being typed in
    MsDoc strings;                            // the mod's data/strings.json, edited from the hotspots that show its texts
    std::string planIn;                       // the level or room the hotspot plan shows
};
Page& P() { static Page* p = new Page; return *p; }

std::string Fmt(const char* f, ...) {
    char b[512];
    va_list a;
    va_start(a, f);
    vsnprintf(b, sizeof(b), f, a);
    va_end(a);
    return b;
}

std::string ModDir(const std::string& mod) { return std::string(PortModsDir()) + "\\" + mod; }

void Walk(const std::string& root, const std::string& rel, std::vector<std::string>* out) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((root + (rel.empty() ? "" : "\\" + rel) + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        std::string r = rel.empty() ? std::string(fd.cFileName) : rel + "/" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) Walk(root, r, out);
        else out->push_back(r);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

void DropPics(Page& p) {
    for (auto& i : p.pics) MtPictureRelease(i.second.srv);
    p.pics.clear();
}

// The mod's own texts and rooms, for the editors of rooms.json (a note's number shows its text).
void ReadSide(Page& p) {
    p.texts.clear();
    p.roomIds.clear();
    p.strings.Sync();
    if (!p.strings.isJson || !p.strings.Dirty()) MsOpen(ModDir(p.mod) + "\\data\\strings.json", &p.strings);
    if (p.strings.isJson)
        if (MsJson* t = p.strings.json.Get("strings"))
            for (size_t i = 0; i < t->keys.size(); i++) if (t->kids[i].kind == 's') p.texts[t->keys[i]] = t->kids[i].str;
    MsDoc r;
    if (MsOpen(ModDir(p.mod) + "\\rooms.json", &r) && r.isJson)
        if (MsJson* rooms = r.json.Get("rooms"))
            for (MsJson& room : rooms->kids) if (MsJson* id = room.Get("id")) if (id->kind == 's') p.roomIds.push_back(id->str);
}

void List(Page& p) {
    p.files.clear();
    if (!p.mod.empty()) Walk(ModDir(p.mod), "", &p.files);
    std::sort(p.files.begin(), p.files.end(), [](const std::string& a, const std::string& b) {   // the mod's own files first, then folders
        const bool fa = a.find('/') != std::string::npos, fb = b.find('/') != std::string::npos;
        return fa != fb ? fb : _stricmp(a.c_str(), b.c_str()) < 0;
    });
    ReadSide(p);
    p.listAge = 0;
}

void OpenFile(Page& p, int i) {
    DropPics(p);
    p.file = i;
    p.item = 0;
    p.tableRow = 0;
    p.status.clear();
    if (i < 0 || i >= (int)p.files.size()) { p.doc = MsDoc(); return; }
    std::string path = ModDir(p.mod) + "\\" + p.files[i];
    for (char& c : path) if (c == '/') c = '\\';
    MsOpen(path, &p.doc);
    if (!p.doc.error.empty()) { p.status = "Read as bytes: " + p.doc.error; p.statusBad = true; }
}

// Re-reads the decoded items from the edited bytes (labels follow the values), keeping the picked item.
void Redecode(Page& p) {
    const int item = p.item;
    const size_t n = p.doc.items.size();
    std::vector<u8> disk = p.doc.disk;
    MsDecode(&p.doc);
    p.doc.disk = disk;
    if (p.doc.items.size() == n) p.item = item;
    else p.item = 0;
}

// ---------------------------------------------------------------------------------------- pictures

u32 Rgb565(u16 c) { return 0xFF000000u | ((c & 31) * 255 / 31) << 16 | ((c >> 5 & 63) * 255 / 63) << 8 | (c >> 11) * 255 / 31; }

// Level 0 of a GX picture as RGBA8 (red in the low byte).
bool DecodeGx(const u8* s, u32 fmt, u32 w, u32 h, std::vector<u32>* out) {
    out->assign(w * h, 0);
    auto put = [&](u32 x, u32 y, u32 c) { if (x < w && y < h) (*out)[y * w + x] = c; };
    auto grey = [](u32 i, u32 a) { return a << 24 | i << 16 | i << 8 | i; };
    if (fmt == 14) {                                         // CMPR: 8x8 tiles of four DXT1 blocks
        for (u32 ty = 0; ty < h; ty += 8) for (u32 tx = 0; tx < w; tx += 8)
            for (u32 b = 0; b < 4; b++, s += 8) {
                const u16 c0 = (u16)(s[0] << 8 | s[1]), c1 = (u16)(s[2] << 8 | s[3]);
                u32 pal[4] = {Rgb565(c0), Rgb565(c1), 0, 0};
                for (int k = 0; k < 3; k++) {
                    const u32 a = pal[0] >> (8 * k) & 255, z = pal[1] >> (8 * k) & 255;
                    if (c0 > c1) { pal[2] |= ((2 * a + z) / 3) << (8 * k); pal[3] |= ((a + 2 * z) / 3) << (8 * k); }
                    else pal[2] |= ((a + z) / 2) << (8 * k);
                }
                pal[2] |= 0xFF000000u;
                if (c0 > c1) pal[3] |= 0xFF000000u;
                const u32 bits = (u32)s[4] << 24 | s[5] << 16 | s[6] << 8 | s[7];
                for (u32 i = 0; i < 16; i++) put(tx + (b & 1) * 4 + i % 4, ty + (b >> 1) * 4 + i / 4, pal[bits >> (30 - 2 * i) & 3]);
            }
        return true;
    }
    u32 bw = 4, bh = 4;
    if (fmt == 0 || fmt == 8) { bw = 8; bh = 8; }
    else if (fmt == 1 || fmt == 2 || fmt == 9) { bw = 8; bh = 4; }
    if (fmt > 6) return false;
    for (u32 ty = 0; ty < h; ty += bh) for (u32 tx = 0; tx < w; tx += bw) {
        if (fmt == 6) {                                       // RGBA8: AR then GB
            for (u32 i = 0; i < 16; i++) {
                const u8 a = s[2 * i], r = s[2 * i + 1], g = s[32 + 2 * i], bl = s[33 + 2 * i];
                put(tx + i % 4, ty + i / 4, (u32)a << 24 | bl << 16 | g << 8 | r);
            }
            s += 64;
            continue;
        }
        for (u32 i = 0; i < bw * bh; i++) {
            const u32 x = tx + i % bw, y = ty + i / bw;
            switch (fmt) {
                case 0: { u32 v = (s[i / 2] >> (i & 1 ? 0 : 4) & 15) * 17; put(x, y, grey(v, 255)); break; }
                case 1: put(x, y, grey(s[i], 255)); break;
                case 2: { u32 a = (s[i] >> 4) * 17, v = (s[i] & 15) * 17; put(x, y, grey(v, a)); break; }
                case 3: put(x, y, grey(s[2 * i + 1], s[2 * i])); break;
                case 4: put(x, y, Rgb565((u16)(s[2 * i] << 8 | s[2 * i + 1]))); break;
                case 5: {
                    const u16 c = (u16)(s[2 * i] << 8 | s[2 * i + 1]);
                    if (c & 0x8000) put(x, y, 0xFF000000u | ((c & 31) * 255 / 31) << 16 | ((c >> 5 & 31) * 255 / 31) << 8 | (c >> 10 & 31) * 255 / 31);
                    else put(x, y, (u32)((c >> 12 & 7) * 255 / 7) << 24 | ((c & 15) * 17) << 16 | ((c >> 4 & 15) * 17) << 8 | (c >> 8 & 15) * 17);
                    break;
                }
            }
        }
        s += fmt == 0 ? 32 : 32;
    }
    return true;
}

// A picture made for a GX format (CMPR or RGBA8) with `levels` levels, each half the one before (box filter).
bool EncodeGx(std::vector<u32> img, u32 fmt, u32 w, u32 h, u32 levels, std::vector<u8>* out) {
    out->clear();
    if (fmt != 14 && fmt != 6) return false;
    for (u32 l = 0; l < levels; l++) {
        if (fmt == 6) {
            for (u32 ty = 0; ty < h; ty += 4) for (u32 tx = 0; tx < w; tx += 4) {
                u8 blk[64];
                for (u32 i = 0; i < 16; i++) {
                    const u32 x = std::min(w - 1, tx + i % 4), y = std::min(h - 1, ty + i / 4), c = img[y * w + x];
                    blk[2 * i] = (u8)(c >> 24); blk[2 * i + 1] = (u8)c; blk[32 + 2 * i] = (u8)(c >> 8); blk[33 + 2 * i] = (u8)(c >> 16);
                }
                out->insert(out->end(), blk, blk + 64);
            }
        } else {
            for (u32 ty = 0; ty < h; ty += 8) for (u32 tx = 0; tx < w; tx += 8)
                for (u32 b = 0; b < 4; b++) {
                    u32 px[16];
                    bool clear = false;
                    int lo[3] = {255, 255, 255}, hi[3] = {0, 0, 0};
                    for (u32 i = 0; i < 16; i++) {
                        const u32 x = std::min(w - 1, tx + (b & 1) * 4 + i % 4), y = std::min(h - 1, ty + (b >> 1) * 4 + i / 4);
                        px[i] = img[y * w + x];
                        if ((px[i] >> 24) < 128) { clear = true; continue; }
                        for (int k = 0; k < 3; k++) { int v = px[i] >> (8 * k) & 255; lo[k] = std::min(lo[k], v); hi[k] = std::max(hi[k], v); }
                    }
                    auto q = [](const int* c) { return (u16)((c[0] >> 3) << 11 | (c[1] >> 2) << 5 | c[2] >> 3); };
                    u16 a = q(hi), z = q(lo);
                    if (a == z && !clear) { if (a) z = a - 1; else a = 1; }
                    if (clear && a > z) std::swap(a, z);        // a <= z: three colours and see-through
                    if (!clear && a < z) std::swap(a, z);
                    u32 pal[4] = {Rgb565(a), Rgb565(z), 0, 0};
                    for (int k = 0; k < 3; k++) {
                        const u32 c0 = pal[0] >> (8 * k) & 255, c1 = pal[1] >> (8 * k) & 255;
                        if (!clear) { pal[2] |= ((2 * c0 + c1) / 3) << (8 * k); pal[3] |= ((c0 + 2 * c1) / 3) << (8 * k); }
                        else pal[2] |= ((c0 + c1) / 2) << (8 * k);
                    }
                    u32 bits = 0;
                    for (u32 i = 0; i < 16; i++) {
                        u32 best = 3, bestD = ~0u;
                        if (!(clear && (px[i] >> 24) < 128))
                            for (u32 c = 0; c < (clear ? 3u : 4u); c++) {
                                u32 dd = 0;
                                for (int k = 0; k < 3; k++) { int e = (int)(px[i] >> (8 * k) & 255) - (int)(pal[c] >> (8 * k) & 255); dd += e * e; }
                                if (dd < bestD) { bestD = dd; best = c; }
                            }
                        bits = bits << 2 | best;
                    }
                    const u8 blk[8] = {(u8)(a >> 8), (u8)a, (u8)(z >> 8), (u8)z, (u8)(bits >> 24), (u8)(bits >> 16), (u8)(bits >> 8), (u8)bits};
                    out->insert(out->end(), blk, blk + 8);
                }
        }
        if (l + 1 == levels) break;
        const u32 nw = std::max(1u, w / 2), nh = std::max(1u, h / 2);
        std::vector<u32> half(nw * nh);
        for (u32 y = 0; y < nh; y++) for (u32 x = 0; x < nw; x++) {
            u32 sum[4] = {};
            for (u32 k = 0; k < 4; k++) {
                const u32 c = img[std::min(h - 1, 2 * y + k / 2) * w + std::min(w - 1, 2 * x + k % 2)];
                for (int j = 0; j < 4; j++) sum[j] += c >> (8 * j) & 255;
            }
            half[y * nw + x] = (sum[3] / 4) << 24 | (sum[2] / 4) << 16 | (sum[1] / 4) << 8 | sum[0] / 4;
        }
        img.swap(half);
        w = nw;
        h = nh;
    }
    return true;
}

Pic PicOf(Page& p, int i) {
    auto it = p.pics.find(i);
    if (it != p.pics.end()) return it->second;
    Pic pic;
    const MsItem& m = p.doc.items[i];
    std::vector<u32> rgba;
    if (m.fmt == MS_FMT_PNG) {
        // The whole file is the picture: read it from the bytes as they are now.
        char tmp[MAX_PATH], dir[MAX_PATH];
        GetTempPathA(MAX_PATH, dir);
        GetTempFileNameA(dir, "mtp", 0, tmp);
        FILE* f = fopen(tmp, "wb");
        if (f) { fwrite(p.doc.bytes.data(), 1, p.doc.bytes.size(), f); fclose(f); }
        u32 w = 0, h = 0;
        const char* why = NULL;
        if (u32* px = PortPngRead(tmp, &w, &h, &why)) { rgba.assign(px, px + w * h); free(px); pic.w = w; pic.h = h; }
        DeleteFileA(tmp);
    } else if (m.off + m.size <= p.doc.bytes.size() && DecodeGx(p.doc.bytes.data() + m.off, m.fmt, m.w, m.h, &rgba)) {
        pic.w = m.w;
        pic.h = m.h;
    }
    if (!rgba.empty()) pic.srv = MtPictureUpload(rgba.data(), pic.w, pic.h);
    p.pics[i] = pic;
    return pic;
}

bool FileDialog(bool save, const char* filter, char* path) {
    OPENFILENAMEA o = {};
    o.lStructSize = sizeof(o);
    o.lpstrFilter = filter;
    o.lpstrFile = path;
    o.nMaxFile = MAX_PATH;
    o.Flags = save ? OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR : OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
    o.lpstrDefExt = "png";
    return save ? GetSaveFileNameA(&o) != 0 : GetOpenFileNameA(&o) != 0;
}

void PixelsPanel(Page& p, int i) {
    MsItem& m = p.doc.items[i];
    Pic pic = PicOf(p, i);
    if (m.fmt == MS_FMT_PNG) ImGui::Text("%u x %u PNG", pic.w, pic.h);
    else ImGui::Text("%u x %u, GX format %u, %u level%s, %u bytes at 0x%X", m.w, m.h, m.fmt, m.levels, m.levels == 1 ? "" : "s", m.size, m.off);
    if (ImGui::Button("Export PNG...") && pic.w) {
        char path[MAX_PATH] = "";
        if (FileDialog(true, "PNG picture\0*.png\0", path)) {
            std::vector<u32> rgba;
            if (m.fmt == MS_FMT_PNG) { FILE* f = fopen(path, "wb"); if (f) { fwrite(p.doc.bytes.data(), 1, p.doc.bytes.size(), f); fclose(f); } }
            else if (DecodeGx(p.doc.bytes.data() + m.off, m.fmt, m.w, m.h, &rgba)) PortPngWrite(path, rgba.data(), m.w, m.h);
            p.status = std::string("Exported ") + path;
            p.statusBad = false;
        }
    }
    Tip("Writes the picture as a PNG to paint over.");
    ImGui::SameLine();
    const bool canReplace = m.fmt == MS_FMT_PNG || m.fmt == 14 || m.fmt == 6;
    ImGui::BeginDisabled(!canReplace);
    if (ImGui::Button("Replace from PNG...")) {
        char path[MAX_PATH] = "";
        if (FileDialog(false, "PNG picture\0*.png\0", path)) {
            u32 w = 0, h = 0;
            const char* why = NULL;
            u32* px = PortPngRead(path, &w, &h, &why);
            if (!px) { p.status = std::string("Cannot read the PNG: ") + (why ? why : "?"); p.statusBad = true; }
            else if (m.fmt == MS_FMT_PNG) {
                FILE* f = fopen(path, "rb");
                std::vector<u8> b;
                if (f) { fseek(f, 0, SEEK_END); b.resize(ftell(f)); fseek(f, 0, SEEK_SET); fread(b.data(), 1, b.size(), f); fclose(f); }
                p.doc.bytes = b;
                Redecode(p);
                DropPics(p);
                p.status = "Replaced; save to keep it.";
                p.statusBad = false;
            } else if (w != m.w || h != m.h) {
                p.status = Fmt("The PNG is %u x %u; this picture is %u x %u (its size is fixed by the file).", w, h, m.w, m.h);
                p.statusBad = true;
            } else {
                std::vector<u8> enc;
                if (EncodeGx(std::vector<u32>(px, px + w * h), m.fmt, w, h, m.levels, &enc) && enc.size() == m.size) {
                    memcpy(p.doc.bytes.data() + m.off, enc.data(), enc.size());
                    MtPictureRelease(pic.srv);
                    p.pics.erase(i);
                    p.status = "Replaced; save to keep it.";
                    p.statusBad = false;
                } else { p.status = "Could not encode the picture in its format."; p.statusBad = true; }
            }
            free(px);
        }
    }
    ImGui::EndDisabled();
    Tip(canReplace ? "Reads a PNG of the same size and writes it in this picture's format, with all its smaller levels."
                   : "Only CMPR and RGBA8 pictures can be replaced here.");
    pic = PicOf(p, i);
    if (pic.srv) {
        const ImVec2 avail = ImGui::GetContentRegionAvail();
        f32 s = std::min(avail.x / pic.w, (avail.y - 8) / pic.h);
        if (s > 4) s = 4;
        if (s <= 0) s = 1;
        ImDrawList* dl = ImGui::GetWindowDrawList();
        const ImVec2 at = ImGui::GetCursorScreenPos(), size(pic.w * s, pic.h * s);
        for (f32 y = 0; y < size.y; y += 12) for (f32 x = 0; x < size.x; x += 12)   // a checker under see-through pixels
            dl->AddRectFilled(ImVec2(at.x + x, at.y + y), ImVec2(at.x + std::min(size.x, x + 12), at.y + std::min(size.y, y + 12)),
                              ((int)(x / 12) + (int)(y / 12)) & 1 ? IM_COL32(60, 60, 60, 255) : IM_COL32(90, 90, 90, 255));
        ImGui::Image((ImTextureID)pic.srv, size);
    } else ImGui::TextDisabled("(cannot show this format)");
}

// ---------------------------------------------------------------------------------------- fields

bool HexEdit(const char* id, u8* bytes, u32 n) {
    std::string t;
    for (u32 i = 0; i < n; i++) t += Fmt("%02X ", bytes[i]);
    if (!t.empty()) t.pop_back();
    char buf[1024];
    snprintf(buf, sizeof(buf), "%s", t.c_str());
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (!ImGui::InputText(id, buf, sizeof(buf), ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_EnterReturnsTrue)) return false;
    std::vector<u8> v;
    for (const char* c = buf; *c;) {
        while (*c == ' ') c++;
        if (!*c) break;
        char* e;
        unsigned long x = strtoul(c, &e, 16);
        if (e == c || x > 255) return false;
        v.push_back((u8)x);
        c = e;
    }
    if (v.size() != n) return false;
    memcpy(bytes, v.data(), n);
    return true;
}

// One field's editor; TRUE when it changed the bytes.
bool FieldEdit(const MsSchema& s, const MsField& f, u8* rec, bool compact) {
    ImGui::PushID(&f);
    bool ch = false;
    f32 w = compact ? ImGui::GetContentRegionAvail().x : std::min(ImGui::GetContentRegionAvail().x, 360.0f);
    if (!compact && !f.unit.empty() && !f.readOnly && f.view != MSV_ENUM) w -= ImGui::CalcTextSize(f.unit.c_str()).x + 12;   // room for the unit
    ImGui::SetNextItemWidth(w);
    if (f.readOnly) {
        ImGui::TextDisabled("%s", MsText(s, f, rec).c_str());
        if (!compact) Tip("Follows from the rest of the file: change it by changing what it counts or points at.");
    } else if (f.type == MS_BYTES) {
        if (f.count <= 64) ch = HexEdit("##b", rec + f.off, f.count);
        else ImGui::TextDisabled("%u bytes: %s", f.count, MsText(s, f, rec).c_str());
    } else if (f.view == MSV_TEXT) {
        std::vector<char> buf(f.count + 1, 0);
        memcpy(buf.data(), rec + f.off, f.count);
        if (ImGui::InputText("##t", buf.data(), f.count)) {
            memset(rec + f.off, 0, f.count);
            memcpy(rec + f.off, buf.data(), strnlen(buf.data(), f.count - 1));
            ch = true;
        }
    } else if (f.view == MSV_ENUM) {
        const long long v = (long long)MsGet(s, f, rec);
        std::string now = Fmt("%lld: ?", v);
        for (const MsName& n : f.names) if (n.value == v) now = Fmt("%lld: %s", v, n.name.c_str());
        if (ImGui::BeginCombo("##e", now.c_str())) {
            for (const MsName& n : f.names)
                if (ImGui::Selectable(Fmt("%lld: %s", n.value, n.name.c_str()).c_str(), n.value == v)) { MsSet(s, f, rec, (double)n.value); ch = true; }
            ImGui::EndCombo();
        }
    } else if (f.view == MSV_BITS) {
        u32 v = (u32)MsGet(s, f, rec);
        if (compact) ImGui::TextDisabled("%s", MsText(s, f, rec).c_str());
        else for (const MsBits& b : f.bits) {
            ImGui::PushID(b.shift);
            const u32 mask = ((1u << b.width) - 1) << b.shift;
            int x = (int)((v & mask) >> b.shift);
            std::string now = Fmt("%d", x);
            for (const MsName& e : b.names) if (e.value == x) now = e.name;
            ImGui::SetNextItemWidth(170);
            bool c = false;
            if (!b.names.empty()) {
                if (ImGui::BeginCombo("##bits", now.c_str())) {
                    for (const MsName& e : b.names) if (ImGui::Selectable(e.name.c_str(), e.value == x)) { x = (int)e.value; c = true; }
                    ImGui::EndCombo();
                }
            } else c = ImGui::SliderInt("##bits", &x, 0, (1 << b.width) - 1);
            ImGui::SameLine();
            ImGui::TextUnformatted(b.name.c_str());
            if (c) { v = (v & ~mask) | ((u32)x << b.shift & mask); MsSet(s, f, rec, v); ch = true; }
            ImGui::PopID();
        }
    } else if (f.view == MSV_FLAGS) {
        u32 v = (u32)MsGet(s, f, rec), known = 0;
        for (const MsName& n : f.names) {
            bool on = (v & (u32)n.value) != 0;
            known |= (u32)n.value;
            if (ImGui::Checkbox(n.name.c_str(), &on)) { v = on ? v | (u32)n.value : v & ~(u32)n.value; MsSet(s, f, rec, v); ch = true; }
            if (compact) ImGui::SameLine();
        }
        if (v & ~known) { ImGui::TextDisabled("other bits 0x%X", v & ~known); if (compact) ImGui::SameLine(); }
        if (compact) ImGui::NewLine();
    } else if (f.view == MSV_BOOL) {
        bool on = MsGet(s, f, rec) != 0;
        if (ImGui::Checkbox("##b", &on)) { MsSet(s, f, rec, on); ch = true; }
    } else if ((f.view == MSV_RGB || f.view == MSV_RGBA) && f.type == MS_U8) {
        float c[4] = {1, 1, 1, 1};
        const int n = f.view == MSV_RGBA ? 4 : 3;
        for (int i = 0; i < n; i++) c[i] = rec[f.off + i] / 255.0f;
        const ImGuiColorEditFlags fl = (compact ? ImGuiColorEditFlags_NoInputs : 0) | ImGuiColorEditFlags_Uint8;
        if (n == 4 ? ImGui::ColorEdit4("##c", c, fl | ImGuiColorEditFlags_AlphaPreviewHalf) : ImGui::ColorEdit3("##c", c, fl)) {
            for (int i = 0; i < n; i++) rec[f.off + i] = (u8)(c[i] * 255 + 0.5f);
            ch = true;
        }
    } else if ((f.view == MSV_RGB || f.view == MSV_RGBA) && f.type == MS_F32) {
        float c[4] = {1, 1, 1, 1};
        const int n = std::min<int>(f.count, f.view == MSV_RGBA ? 4 : 3);
        for (int i = 0; i < n; i++) c[i] = (float)MsGet(s, f, rec, i);
        const ImGuiColorEditFlags fl = ImGuiColorEditFlags_Float | ImGuiColorEditFlags_HDR | (compact ? ImGuiColorEditFlags_NoInputs : 0);
        if (n == 4 ? ImGui::ColorEdit4("##c", c, fl) : ImGui::ColorEdit3("##c", c, fl)) { for (int i = 0; i < n; i++) MsSet(s, f, rec, c[i], i); ch = true; }
    } else if (f.view == MSV_RGB565) {
        const u32 v = (u32)MsGet(s, f, rec);
        float c[3] = {(v >> 11) / 31.0f, (v >> 5 & 63) / 63.0f, (v & 31) / 31.0f};
        if (ImGui::ColorEdit3("##c", c, compact ? ImGuiColorEditFlags_NoInputs : 0)) {
            MsSet(s, f, rec, (u32)(c[0] * 31 + 0.5f) << 11 | (u32)(c[1] * 63 + 0.5f) << 5 | (u32)(c[2] * 31 + 0.5f));
            ch = true;
        }
    } else if (f.view == MSV_HEX || f.view == MSV_HASH) {
        for (u32 i = 0; i < f.count; i++) {
            if (i) ImGui::SameLine();
            u32 v = (u32)(s64)MsGet(s, f, rec, (int)i);
            ImGui::SetNextItemWidth(f.count > 1 ? w / f.count - 4 : w);
            ImGui::PushID((int)i);
            const char* hf = f.ElemSize() == 1 ? "%02X" : f.ElemSize() == 2 ? "%04X" : "%08X";
            if (ImGui::InputScalar("##h", ImGuiDataType_U32, &v, NULL, NULL, hf, ImGuiInputTextFlags_CharsHexadecimal)) { MsSet(s, f, rec, v, (int)i); ch = true; }
            ImGui::PopID();
        }
    } else {                                                  // numbers, positions, vectors
        double v[16];
        const int n = std::min<int>(f.count, 16);
        for (int i = 0; i < n; i++) v[i] = MsGet(s, f, rec, i) * f.scale;
        const bool fl = f.type == MS_F32 || f.scale != 1;
        const char* fmt = fl ? "%.4f" : "%.0f";
        bool changed;
        if (f.view == MSV_POS || (fl && n > 1)) changed = ImGui::DragScalarN("##v", ImGuiDataType_Double, v, n, fl ? 0.01f : 1.0f, NULL, NULL, fmt);
        else changed = ImGui::InputScalarN("##v", ImGuiDataType_Double, v, n, NULL, NULL, fmt);
        if (changed) { for (int i = 0; i < n; i++) MsSet(s, f, rec, v[i] / f.scale, i); ch = true; }
    }
    ImGui::PopID();
    return ch;
}

// An attack effect's timeline (schema "effect"): the six frames as markers on one bar, the phases between them
// coloured; drag a marker to move it (it stays between its neighbours). TRUE when one moved.
bool TimelinePanel(Page& p, const MsSchema& s, u32 off) {
    u8* rec = p.doc.bytes.data() + off;
    const MsField* t[6] = {};
    int n = 0;
    for (const MsField& f : s.fields) if (f.type == MS_F32 && f.unit == "frames" && n < 6) t[n++] = &f;
    if (n != 6) return false;
    f32 v[6];
    for (int i = 0; i < 6; i++) v[i] = (f32)MsGet(s, *t[i], rec);
    Heading("Timeline (frames at 60 per second; drag a marker)");
    const f32 end = std::max(v[5] * 1.1f, 30.0f);
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const f32 w = ImGui::GetContentRegionAvail().x - 20, h = 34;
    ImDrawList* dl = ImGui::GetWindowDrawList();
    auto X = [&](f32 fr) { return at.x + 10 + fr / end * w; };
    static const char* const kPhase[5] = {"wind-up", "beam grows", "", "fire", "recover"};
    const ImVec4 kCol[5] = {kBlue, kViolet, kViolet, kGreen, kDim};
    f32 from = 0;
    for (int i = 0; i < 6; i++) {
        const f32 to = v[i == 0 ? 0 : i];
        const int ph = i == 0 ? 0 : i == 1 ? -1 : i == 2 ? 1 : i == 3 ? -1 : i == 4 ? 3 : 4;
        if (ph >= 0 && to > from) {
            dl->AddRectFilled(ImVec2(X(from), at.y + 6), ImVec2(X(to), at.y + h - 6), Col(kCol[ph], 0.45f), 3);
            if (X(to) - X(from) > ImGui::CalcTextSize(kPhase[ph]).x + 8) dl->AddText(ImVec2(X(from) + 4, at.y + 9), Col(kText), kPhase[ph]);
        }
        from = std::max(from, to);
    }
    // the impact rings, from their frame to the end of the fire
    dl->AddRectFilled(ImVec2(X(v[3]), at.y + h - 9), ImVec2(X(v[4]), at.y + h - 5), Col(kCopper, 0.9f));
    for (f32 s60 = 0; s60 <= end; s60 += 15) {
        dl->AddLine(ImVec2(X(s60), at.y + h), ImVec2(X(s60), at.y + h + 4), Col(kDim));
        if ((int)s60 % 30 == 0) dl->AddText(ImVec2(X(s60) - 6, at.y + h + 4), Col(kDim), Fmt("%.1fs", s60 / 60).c_str());
    }
    bool ch = false;
    for (int i = 0; i < 6; i++) {
        const f32 x = X(v[i]);
        dl->AddLine(ImVec2(x, at.y), ImVec2(x, at.y + h), Col(i == 3 ? kCopper : kText), 2);
        ImGui::SetCursorScreenPos(ImVec2(x - 5, at.y));
        ImGui::PushID(i);
        ImGui::InvisibleButton("m", ImVec2(10, h));
        if (ImGui::IsItemHovered() || ImGui::IsItemActive()) ImGui::SetTooltip("%s: frame %.1f (%.2f s)", t[i]->name.c_str(), v[i], v[i] / 60);
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0)) {
            f32 nv = floorf((ImGui::GetIO().MousePos.x - at.x - 10) / w * end + 0.5f);
            const f32 lo = i ? v[i - 1] : 0, hi = i < 5 ? v[i + 1] : 1e6f;
            nv = std::min(std::max(nv, lo), hi);
            if (i == 3) nv = std::min(std::max(nv, v[1]), v[4]);   // the impact lies inside the fire
            if (nv != v[i]) { MsSet(s, *t[i], rec, nv); ch = true; }
        }
        ImGui::PopID();
    }
    ImGui::SetCursorScreenPos(ImVec2(at.x, at.y + h + 24));
    ImGui::Dummy(ImVec2(1, 1));
    return ch;
}

bool RecordPanel(Page& p, const MsSchema& s, u32 off) {
    bool ch = false;
    u8* rec = p.doc.bytes.data() + off;
    if (!ImGui::BeginTable("fields", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit)) return false;
    ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthFixed, 190);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("offset", ImGuiTableColumnFlags_WidthFixed, 70);
    ImGui::TableSetupColumn("bytes", ImGuiTableColumnFlags_WidthFixed, 150);
    ImGui::TableHeadersRow();
    for (const MsField& f : s.fields) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        if (f.unknown) ImGui::TextColored(kCopper, "%s", f.name.c_str());
        else ImGui::TextUnformatted(f.name.c_str());
        if (!f.help.empty() || f.unknown)
            Tip(f.unknown ? "The tool does not know what these bytes mean: they are kept as they are. Change them only to try what they do."
                          : f.help.c_str());
        ImGui::TableNextColumn();
        if (FieldEdit(s, f, rec, false)) ch = true;
        if (!f.unit.empty() && f.view != MSV_ENUM && !f.readOnly) { ImGui::SameLine(); ImGui::TextDisabled("%s", f.unit.c_str()); }
        ImGui::TableNextColumn();
        ImGui::TextDisabled("+0x%X", f.off);
        Tip(Fmt("File offset 0x%X", off + f.off).c_str());
        ImGui::TableNextColumn();
        std::string hx;
        for (u32 i = 0; i < f.Size() && i < 8; i++) hx += Fmt("%02X ", rec[f.off + i]);
        if (f.Size() > 8) hx += "...";
        ImGui::PushFont(ThMono());
        ImGui::TextDisabled("%s", hx.c_str());
        ImGui::PopFont();
    }
    ImGui::EndTable();
    return ch;
}

// A table of records: one line each, the known fields as columns; the picked line in full under it.
bool TablePanel(Page& p, const MsSchema& s, const MsItem& it) {
    bool ch = false;
    std::vector<const MsField*> cols;
    for (const MsField& f : s.fields) if (!f.unknown) cols.push_back(&f);
    const int nc = (int)std::min<size_t>(cols.size(), 12);
    const f32 h = std::max(160.0f, ImGui::GetContentRegionAvail().y * 0.55f);
    if (ImGui::BeginTable("records", nc + 1, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_ScrollY |
                          ImGuiTableFlags_ScrollX | ImGuiTableFlags_SizingFixedFit, ImVec2(0, h))) {
        ImGui::TableSetupScrollFreeze(1, 1);
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 48);
        for (int c = 0; c < nc; c++)
            ImGui::TableSetupColumn(cols[c]->name.c_str(), ImGuiTableColumnFlags_WidthFixed,
                                    cols[c]->count >= 3 && cols[c]->view != MSV_RGB && cols[c]->view != MSV_RGBA ? 250.0f : 130.0f);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin((int)it.count);
        while (clip.Step())
            for (int r = clip.DisplayStart; r < clip.DisplayEnd; r++) {
                ImGui::PushID(r);
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (ImGui::Selectable(Fmt("%d", r).c_str(), p.tableRow == r, ImGuiSelectableFlags_SpanAllColumns | ImGuiSelectableFlags_AllowOverlap)) p.tableRow = r;
                u8* rec = p.doc.bytes.data() + it.off + (u32)r * s.size;
                for (int c = 0; c < nc; c++) {
                    ImGui::TableNextColumn();
                    if (FieldEdit(s, *cols[c], rec, true)) ch = true;
                }
                ImGui::PopID();
            }
        ImGui::EndTable();
    }
    if (p.tableRow >= (int)it.count) p.tableRow = 0;
    ImGui::Spacing();
    Heading(Fmt("%s %d of %u, at 0x%X", s.name.c_str(), p.tableRow, it.count, it.off + p.tableRow * s.size).c_str());
    ImGui::PushID("row");
    if (RecordPanel(p, s, it.off + (u32)p.tableRow * s.size)) ch = true;
    ImGui::PopID();
    return ch;
}

void BytesPanel(Page& p, const MsItem& it) {
    ImGui::TextWrapped("%u bytes at 0x%X that the tool does not decode. They are kept exactly as they are.", it.size, it.off);
    ImGui::PushFont(ThMono());
    const u32 n = std::min<u32>(it.size, 4096);
    ImGuiListClipper clip;
    clip.Begin((int)((n + 15) / 16));
    while (clip.Step())
        for (int l = clip.DisplayStart; l < clip.DisplayEnd; l++) {
            std::string t = Fmt("%08X  ", it.off + l * 16);
            for (u32 i = 0; i < 16 && l * 16 + i < n; i++) t += Fmt("%02X ", p.doc.bytes[it.off + l * 16 + i]);
            ImGui::TextUnformatted(t.c_str());
        }
    if (it.size > n) ImGui::TextDisabled("... %u more bytes", it.size - n);
    ImGui::PopFont();
}

// ---------------------------------------------------------------------------------------- JSON

MsJson* JsonAt(MsDoc& d, const std::vector<int>& path, std::string* key = NULL) {
    MsJson* j = &d.json;
    for (size_t i = 0; i < path.size(); i++) {
        if (path[i] < 0 || path[i] >= (int)j->kids.size()) return NULL;
        if (key) *key = j->kind == 'o' ? j->keys[path[i]] : Fmt("%d", path[i]);
        j = &j->kids[path[i]];
    }
    return j;
}

bool IsVec(const MsJson& j, size_t n, const std::string& key = "") {
    if (j.kind != 'a' || j.kids.size() != n || key == "note" || key == "items" || key == "names") return false;
    for (const MsJson& k : j.kids) if (k.kind != 'n') return false;
    return true;
}

// Known game flow signals of the castle's doors (docs/modding.md "New rooms and doors").
const struct { const char* hex; const char* what; } kSignals[] = {
    {"0x58EA1F27", "Arcanium door (castle_library, location 10)"}, {"0x5C1FCF1A", "location 11"}, {"0xB7287419", "location 8"},
    {"0xBA36045E", "location 12"}, {"0x55F46F60", "location 9"}};

bool ValueEdit(Page& p, MsJson& j, const std::string& key, bool compact) {
    bool ch = false;
    ImGui::PushID(&j);
    const f32 w = compact ? ImGui::GetContentRegionAvail().x : std::min(ImGui::GetContentRegionAvail().x, 420.0f);
    ImGui::SetNextItemWidth(w);
    const std::string& kind = p.doc.kind;
    if ((key == "color" || key == "colour") && IsVec(j, 3)) {
        float c[3] = {(float)j.kids[0].num, (float)j.kids[1].num, (float)j.kids[2].num};
        if (ImGui::ColorEdit3("##c", c, ImGuiColorEditFlags_Float | ImGuiColorEditFlags_HDR)) { for (int i = 0; i < 3; i++) j.kids[i].SetNum(floor(c[i] * 1000 + 0.5) / 1000); ch = true; }
    } else if ((IsVec(j, 3, key) || IsVec(j, 2, key)) && j.kind == 'a') {
        double v[3];
        const int n = (int)j.kids.size();
        for (int i = 0; i < n; i++) v[i] = j.kids[i].num;
        if (ImGui::DragScalarN("##v", ImGuiDataType_Double, v, n, key == "turn" ? 0.5f : 0.01f, NULL, NULL, "%.3f")) {
            for (int i = 0; i < n; i++) j.kids[i].SetNum(floor(v[i] * 1000 + 0.5) / 1000);
            ch = true;
        }
    } else if (j.kind == 'n' && key == "angle") {
        float a = (float)j.num;
        if (ImGui::SliderFloat("##a", &a, -180, 180, "%.0f degrees")) { j.SetNum(floor(a + 0.5f)); ch = true; }
    } else if (j.kind == 'n' && kind == "patch" && key.size() && key[0] != '@' && (key == "table" || key == "row" || key == "copy")) {
        double v = j.num;
        if (ImGui::InputDouble("##n", &v, 1, 10, "%.0f")) { j.SetNum(floor(v)); ch = true; }
    } else if (j.kind == 'n') {
        double v = j.num;
        if (ImGui::InputDouble("##n", &v, 0, 0, j.num == floor(j.num) ? "%.0f" : "%.4f")) { j.SetNum(v); ch = true; }
    } else if (j.kind == 'b') {
        bool v = j.num != 0;
        if (ImGui::Checkbox("##b", &v)) { j.SetBool(v); ch = true; }
    } else if (j.kind == 's' && kind == "rooms" && (key == "in" || key == "room" || key == "base")) {
        std::vector<std::string> opts = p.roomIds;
        for (const char* l : {"castle_atrium", "castle_library", "castle_operating_theatre", "castle_sea"}) opts.push_back(l);
        if (ImGui::BeginCombo("##r", j.str.c_str())) {
            for (const std::string& o : opts) if (ImGui::Selectable(o.c_str(), o == j.str)) { j.SetStr(o); ch = true; }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        char buf[128];
        snprintf(buf, sizeof(buf), "%s", j.str.c_str());
        ImGui::SetNextItemWidth(160);
        if (ImGui::InputText("##rt", buf, sizeof(buf), ImGuiInputTextFlags_EnterReturnsTrue)) { j.SetStr(buf); ch = true; }
        Tip("A room of this mod or a level file of the disc (its name without .sir).");
    } else if (j.kind == 's' && kind == "rooms" && key == "popup") {
        static const char* const k[] = {"conversation", "event", "overlay"};
        if (ImGui::BeginCombo("##p", j.str.c_str())) {
            for (const char* o : k) if (ImGui::Selectable(o, j.str == o)) { j.SetStr(o); ch = true; }
            ImGui::EndCombo();
        }
    } else if (j.kind == 's' && kind == "rooms" && (key == "enter" || key == "signal")) {
        std::string now = j.str;
        for (auto& s : kSignals) if (!_stricmp(s.hex, j.str.c_str())) now += std::string(": ") + s.what;
        if (ImGui::BeginCombo("##s", now.c_str())) {
            for (auto& s : kSignals) if (ImGui::Selectable(Fmt("%s: %s", s.hex, s.what).c_str(), !_stricmp(s.hex, j.str.c_str()))) { j.SetStr(s.hex); ch = true; }
            ImGui::EndCombo();
        }
    } else if (j.kind == 's') {
        std::vector<char> buf(j.str.size() + 1024, 0);
        memcpy(buf.data(), j.str.data(), j.str.size());
        const bool multi = !compact && (j.str.size() > 60 || kind == "strings");
        if (multi ? ImGui::InputTextMultiline("##s", buf.data(), buf.size(), ImVec2(w, 70)) : ImGui::InputText("##s", buf.data(), buf.size())) {
            j.SetStr(buf.data());
            ch = true;
        }
    } else if (j.kind == 'z') ImGui::TextDisabled("null");
    else ImGui::TextDisabled("%s", j.kind == 'o' ? Fmt("{%u members}", (u32)j.kids.size()).c_str() : Fmt("[%u]", (u32)j.kids.size()).c_str());
    // A note page given as a number: its text from data/strings.json.
    if (kind == "rooms" && j.kind == 'n') {
        auto t = p.texts.find(Fmt("%.0f", j.num));
        if (t != p.texts.end()) { ImGui::SameLine(); ImGui::TextDisabled("\"%s\"", t->second.c_str()); }
    }
    ImGui::PopID();
    return ch;
}

// The text of number `id` in the mod's data/strings.json (made when `make`), or NULL.
MsJson* TextNode(Page& p, const std::string& id, bool make) {
    if (!p.strings.isJson) {
        if (!make) return NULL;
        p.strings = MsDoc();
        p.strings.path = ModDir(p.mod) + "\\data\\strings.json";
        p.strings.isJson = true;
        MsJsonParse("{\n \"strings\": {}\n}\n", &p.strings.json, NULL);
    }
    MsJson* t = p.strings.json.Get("strings");
    if (!t || t->kind != 'o') return NULL;
    if (MsJson* n = t->Get(id.c_str())) return n;
    if (!make) return NULL;
    MsJson blank;
    blank.kind = 's';
    t->Append(blank);
    t->keys.back() = id;
    t->kids.back().dirty = true;
    return &t->kids.back();
}

// A hotspot's note pages: each page's number with its text from data/strings.json, edited there (saved with the
// file that is open), or the line itself. TRUE when something changed.
bool compactNotes(Page& p, MsJson& m) {
    bool ch = false;
    for (size_t k = 0; k < m.kids.size(); k++) {
        MsJson& e = m.kids[k];
        ImGui::PushID((int)k);
        if (e.kind == 'n') {
            const std::string id = Fmt("%.0f", e.num);
            ImGui::TextDisabled("%s", id.c_str());
            ImGui::SameLine(46);
            MsJson* t = TextNode(p, id, false);
            if (!t) {
                if (ImGui::SmallButton("make this text")) { TextNode(p, id, true); ch = true; }
                ImGui::SameLine();
                ImGui::TextColored(kCopper, "not in data/strings.json");
            } else {
                std::vector<char> buf(t->str.size() + 1024, 0);
                memcpy(buf.data(), t->str.data(), t->str.size());
                ImGui::SetNextItemWidth(-FLT_MIN);
                if (ImGui::InputText("##text", buf.data(), buf.size())) { t->SetStr(buf.data()); p.texts[id] = t->str; ch = true; }
                Tip("Text number of data/strings.json: saved into that file with this one.");
            }
        } else if (e.kind == 's') {
            std::vector<char> buf(e.str.size() + 1024, 0);
            memcpy(buf.data(), e.str.data(), e.str.size());
            ImGui::SetNextItemWidth(-FLT_MIN);
            if (ImGui::InputText("##line", buf.data(), buf.size())) { e.SetStr(buf.data()); ch = true; }
        }
        ImGui::PopID();
    }
    return ch;
}

// The hotspots of one level or room as the fixed camera sees them (x across, z up): a point per hotspot with the
// circle the pointer must reach, and a door's hinge. Drag a point to move it. TRUE when something moved.
bool HotspotPlan(Page& p, MsJson& spots, const MsJson* picked) {
    std::vector<std::string> levels;
    for (MsJson& h : spots.kids)
        if (MsJson* in = h.Get("in")) if (in->kind == 's' && std::find(levels.begin(), levels.end(), in->str) == levels.end()) levels.push_back(in->str);
    if (levels.empty()) return false;
    if (picked) if (MsJson* in = const_cast<MsJson*>(picked)->Get("in")) if (in->kind == 's') p.planIn = in->str;
    if (std::find(levels.begin(), levels.end(), p.planIn) == levels.end()) p.planIn = levels[0];
    Heading("Where they are (seen from the room's camera: x across, z up)");
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo("##planin", p.planIn.c_str())) {
        for (const std::string& l : levels) if (ImGui::Selectable(l.c_str(), l == p.planIn)) p.planIn = l;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::TextDisabled("drag a point to move it; y (depth) stays");
    struct Pt { MsJson* v; std::string label; f32 r; bool hinge, picked; };
    std::vector<Pt> pts;
    f32 lo[2] = {1e9f, 1e9f}, hi[2] = {-1e9f, -1e9f};
    for (MsJson& h : spots.kids) {
        MsJson* in = h.Get("in");
        if (!in || in->str != p.planIn) continue;
        MsJson* lab = h.Get("label");
        MsJson* rad = h.Get("radius");
        const std::string label = lab && lab->kind == 's' ? lab->str : "?";
        if (MsJson* pos = h.Get("pos")) if (IsVec(*pos, 3)) pts.push_back({pos, label, rad && rad->kind == 'n' ? (f32)rad->num : 0.5f, false, &h == picked});
        if (MsJson* door = h.Get("door")) if (MsJson* hg = door->Get("hinge")) if (IsVec(*hg, 3)) pts.push_back({hg, label + " hinge", 0, true, &h == picked});
    }
    for (const Pt& t : pts) {
        const f32 x = (f32)t.v->kids[0].num, z = (f32)t.v->kids[2].num;
        lo[0] = std::min(lo[0], x - t.r); hi[0] = std::max(hi[0], x + t.r);
        lo[1] = std::min(lo[1], z - t.r); hi[1] = std::max(hi[1], z + t.r);
    }
    const ImVec2 at = ImGui::GetCursorScreenPos();
    const ImVec2 size(ImGui::GetContentRegionAvail().x, 300);
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(at, ImVec2(at.x + size.x, at.y + size.y), Col(kSide));
    dl->AddRect(at, ImVec2(at.x + size.x, at.y + size.y), Col(kBorder));
    const f32 span = std::max(std::max(hi[0] - lo[0], hi[1] - lo[1]), 1.0f) * 1.25f;
    const f32 sc = std::min(size.x, size.y) / span;
    const f32 cx = (lo[0] + hi[0]) / 2, cz = (lo[1] + hi[1]) / 2;
    auto toScreen = [&](f32 x, f32 z) { return ImVec2(at.x + size.x / 2 + (x - cx) * sc, at.y + size.y / 2 - (z - cz) * sc); };
    for (f32 g = floorf(cx - size.x / sc / 2); g <= cx + size.x / sc / 2; g += 1) {      // a 1-unit grid
        const ImVec2 a = toScreen(g, 0);
        if (a.x > at.x && a.x < at.x + size.x) dl->AddLine(ImVec2(a.x, at.y), ImVec2(a.x, at.y + size.y), Col(kBorder, 0.5f));
    }
    for (f32 g = floorf(cz - size.y / sc / 2); g <= cz + size.y / sc / 2; g += 1) {
        const ImVec2 a = toScreen(0, g);
        if (a.y > at.y && a.y < at.y + size.y) dl->AddLine(ImVec2(at.x, a.y), ImVec2(at.x + size.x, a.y), Col(kBorder, 0.5f));
    }
    bool ch = false;
    for (size_t i = 0; i < pts.size(); i++) {
        Pt& t = pts[i];
        const ImVec2 c = toScreen((f32)t.v->kids[0].num, (f32)t.v->kids[2].num);
        ImGui::SetCursorScreenPos(ImVec2(c.x - 7, c.y - 7));
        ImGui::PushID((int)i);
        ImGui::InvisibleButton("pt", ImVec2(14, 14));
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left, 0)) {
            const ImVec2 d = ImGui::GetIO().MouseDelta;
            t.v->kids[0].SetNum(floor((t.v->kids[0].num + d.x / sc) * 1000 + 0.5) / 1000);
            t.v->kids[2].SetNum(floor((t.v->kids[2].num - d.y / sc) * 1000 + 0.5) / 1000);
            ch = true;
        }
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s\nx %.3f  y %.3f  z %.3f", t.label.c_str(), t.v->kids[0].num, t.v->kids[1].num, t.v->kids[2].num);
        ImGui::PopID();
        const ImU32 col = Col(t.hinge ? kCopper : t.picked ? kGreen : kBlue);
        if (t.r > 0) dl->AddCircle(c, t.r * sc, Col(t.picked ? kGreen : kBlue, 0.6f), 40, 1.5f);
        if (t.hinge) dl->AddRectFilled(ImVec2(c.x - 4, c.y - 4), ImVec2(c.x + 4, c.y + 4), col);
        else dl->AddCircleFilled(c, 5, col);
        dl->AddText(ImVec2(c.x + 8, c.y - 8), Col(t.picked ? kText : kDim), t.label.c_str());
    }
    ImGui::SetCursorScreenPos(ImVec2(at.x, at.y + size.y + 6));
    ImGui::Dummy(ImVec2(1, 1));
    return ch;
}

bool JsonPanel(Page& p, int i) {
    bool ch = false;
    std::string key;
    MsJson* j = JsonAt(p.doc, p.doc.items[i].json, &key);
    if (!j) return false;
    if (j->kind != 'o' && j->kind != 'a') {
        ch = ValueEdit(p, *j, key, false);
        return ch;
    }
    // A container: its members as a grid; containers inside are links into the tree.
    const MsItem& it = p.doc.items[i];
    if (p.doc.kind == "rooms") {                               // hotspots: where they are, to drag
        MsJson* spots = p.doc.json.Get("hotspots");
        const bool isList = j == spots, isSpot = spots && j->kind == 'o' && j->Get("pos") && j->Get("in");
        if (spots && (isList || isSpot) && HotspotPlan(p, *spots, isSpot ? j : NULL)) ch = true;
    }
    if (j->kind == 'a' && IsVec(*j, 3, key)) { if (ValueEdit(p, *j, key, false)) ch = true; ImGui::Spacing(); }
    if (ImGui::BeginTable("members", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit)) {
        ImGui::TableSetupColumn("member", ImGuiTableColumnFlags_WidthFixed, 230);
        ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 60);
        int remove = -1;
        for (size_t k = 0; k < j->kids.size(); k++) {
            MsJson& m = j->kids[k];
            const std::string mk = j->kind == 'o' ? j->keys[k] : Fmt("%u", (u32)k);
            const int child = k < it.kids.size() ? it.kids[k] : -1;
            ImGui::PushID((int)k);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(mk.c_str());
            if (child >= 0 && !p.doc.items[child].note.empty()) {
                const std::string& n = p.doc.items[child].note;
                const size_t c = n.find("column: ");
                if (c != std::string::npos) { ImGui::SameLine(); ImGui::TextDisabled("%s", n.c_str() + c + 8); }   // a table column by name
                Tip(n.c_str());
            }
            ImGui::TableNextColumn();
            if (m.kind == 'a' && mk == "note") {
                if (compactNotes(p, m)) ch = true;
                if (child >= 0 && ImGui::SmallButton("pages...")) { p.item = child; p.openSel = true; }
            } else if ((m.kind == 'o' || m.kind == 'a') && !IsVec(m, 3, mk) && !IsVec(m, 2, mk)) {
                std::string brief = child >= 0 ? p.doc.items[child].label : mk;
                if (ImGui::Selectable(brief.c_str(), false) && child >= 0) { p.item = child; p.openSel = true; }
            } else if (ValueEdit(p, m, mk, true)) ch = true;
            ImGui::TableNextColumn();
            if (j->kind == 'a' && ImGui::SmallButton("remove")) remove = (int)k;
            ImGui::PopID();
        }
        ImGui::EndTable();
        if (remove >= 0) { j->Remove((size_t)remove); ch = true; }
    }
    if (j->kind == 'a' && !j->kids.empty()) {
        if (ImGui::Button("Add a copy of the last")) { j->Append(j->kids.back()); j->kids.back().dirty = true; ch = true; }
        Tip("A new element like the last one: change it after.");
    }
    return ch;
}

bool IniPanel(Page& p, int i) {
    std::string& line = p.doc.ini[p.doc.items[i].line];
    const size_t eq = line.find('=');
    if (eq == std::string::npos) return false;
    size_t vs = line.find_first_not_of(" \t", eq + 1);
    if (vs == std::string::npos) vs = line.size();
    size_t ve = line.find_last_not_of("\r\n");
    ve = ve == std::string::npos || ve < vs ? vs : ve + 1;
    std::string value = line.substr(vs, ve - vs);
    char buf[1024];
    snprintf(buf, sizeof(buf), "%s", value.c_str());
    ImGui::TextUnformatted(p.doc.items[i].label.c_str());
    if (!p.doc.items[i].note.empty()) ImGui::TextDisabled("%s", p.doc.items[i].note.c_str());
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (ImGui::InputText("##ini", buf, sizeof(buf))) {
        line = line.substr(0, vs) + buf + line.substr(ve);
        return true;
    }
    return false;
}

// ---------------------------------------------------------------------------------------- the page

bool Match(const std::string& s, const char* f) {
    if (!*f) return true;
    std::string a = s, b = f;
    for (char& c : a) c = (char)tolower((unsigned char)c);
    for (char& c : b) c = (char)tolower((unsigned char)c);
    return a.find(b) != std::string::npos;
}

bool Under(const Page& p, int item, int sel) {
    for (int i = sel; i >= 0; i = p.doc.items[i].parent) if (i == item) return true;
    return false;
}

void Tree(Page& p, int i) {
    const MsItem& it = p.doc.items[i];
    ImGuiTreeNodeFlags fl = ImGuiTreeNodeFlags_OpenOnArrow | ImGuiTreeNodeFlags_SpanAvailWidth;
    if (it.kids.empty()) fl |= ImGuiTreeNodeFlags_Leaf | ImGuiTreeNodeFlags_NoTreePushOnOpen;
    if (p.item == i) fl |= ImGuiTreeNodeFlags_Selected;
    if (i == 0) fl |= ImGuiTreeNodeFlags_DefaultOpen;
    if (p.openSel && Under(p, i, p.item) && i != p.item) ImGui::SetNextItemOpen(true);
    const ImVec4 col = it.kind == MSI_BYTES ? kCopper : it.kind == MSI_PIXELS ? kViolet : it.kind == MSI_DLIST ? kBlue : kText;
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    const bool open = ImGui::TreeNodeEx((void*)(intptr_t)i, fl, "%s", it.label.c_str());
    ImGui::PopStyleColor();
    if (ImGui::IsItemClicked() && !ImGui::IsItemToggledOpen()) { p.item = i; p.tableRow = 0; }
    if (p.openSel && p.item == i) ImGui::SetScrollHereY(0.3f);
    if (!it.note.empty()) Tip(it.note.c_str());
    if (open && !it.kids.empty()) {
        for (int k : it.kids) Tree(p, k);
        ImGui::TreePop();
    }
}

const char* FileKindNote(const std::string& f) {
    if (f.find(".mlm") != std::string::npos) return "a model of the mod's own (tools/mlm.py)";
    if (f.find(".part") != std::string::npos) return "a part's model and effects over a template (port_mod_parts.cpp)";
    if (f.find("rooms.json") != std::string::npos) return "new rooms, doors and hotspots";
    if (f.find("levels/") != std::string::npos) return "moves, copies and lights of a level or room";
    if (f.find("patches/") != std::string::npos) return "table patches: parts, attacks, names";
    if (f.find("strings.json") != std::string::npos) return "texts by number";
    if (f.find("mod.ini") != std::string::npos) return "the mod's name, author, description and category";
    if (f.find(".png") != std::string::npos) return "a picture";
    return "";
}

void SelectWanted(Page& p) {
    if (p.want.empty() || p.files.empty()) return;
    std::string w = p.want, item;
    size_t h = w.find('#');
    if (h != std::string::npos) { item = w.substr(h + 1); w = w.substr(0, h); }
    for (size_t i = 0; i < p.files.size(); i++)
        if (Match(p.files[i], w.c_str())) {
            OpenFile(p, (int)i);
            if (!item.empty())
                for (size_t k = 0; k < p.doc.items.size(); k++)
                    if (p.doc.items[k].parent >= 0 && !p.doc.items[k].label.compare(0, item.size(), item)) { p.item = (int)k; p.openSel = true; break; }
            break;
        }
    p.want.clear();
}

}  // namespace

bool MtModFilesDirty(void) {
    Page& p = P();
    p.strings.Sync();
    if (p.strings.isJson && p.strings.Dirty()) return true;
    if (p.file < 0) return false;
    p.doc.Sync();
    return p.doc.Dirty();
}

bool MtModFilesSave(void) {
    Page& p = P();
    if (p.file < 0) return true;
    std::string why;
    const std::string dir = PortModsDir();
    if (_strnicmp(p.doc.path.c_str(), dir.c_str(), dir.size())) { p.status = "Only files in the mods folder are saved."; p.statusBad = true; return false; }
    p.strings.Sync();
    if (p.strings.isJson && p.strings.Dirty()) {             // texts changed from a hotspot
        CreateDirectoryA((ModDir(p.mod) + "\\data").c_str(), NULL);
        if (!MsSave(&p.strings, &why)) { p.status = why; p.statusBad = true; return false; }
    }
    p.doc.Sync();
    if (p.doc.Dirty() && !MsSave(&p.doc, &why)) { p.status = why; p.statusBad = true; return false; }
    Redecode(p);
    if (p.doc.kind == "strings" || p.doc.kind == "rooms") ReadSide(p);
    p.status = "Saved " + p.files[p.file] + " (a running game with the mod on takes it up at once or at the next load)";
    p.statusBad = false;
    return true;
}

// "<mod>/<file>#<item>": the mod becomes the one worked on (when it has a folder), then the file and item are picked.
void MtModFilesSelect(const char* what) {
    if (!what) return;
    std::string w = what;
    const size_t slash = w.find('/');
    if (slash != std::string::npos) {
        const std::string mod = w.substr(0, slash);
        const DWORD a = GetFileAttributesA(ModDir(mod).c_str());
        if (a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY)) { MtSetActiveMod(mod); w = w.substr(slash + 1); }
    }
    P().want = w;
}

void MtModFilesDraw(void) {
    Page& p = P();
    const std::string mod = MtActiveMod();
    if (mod != p.mod || ++p.listAge > 240) {
        const bool changed = mod != p.mod;
        const std::string was = p.file >= 0 && p.file < (int)p.files.size() ? p.files[p.file] : "";
        p.mod = mod;
        List(p);
        if (changed) { p.file = -1; p.doc = MsDoc(); DropPics(p); }
        else if (!was.empty()) {                              // keep the open file where it moved to in the new list
            auto it = std::find(p.files.begin(), p.files.end(), was);
            p.file = it == p.files.end() ? -1 : (int)(it - p.files.begin());
        }
    }
    SelectWanted(p);
    if (mod.empty()) {
        EmptyState(ICON_MODS, "No mod picked", "Pick or make a mod in the bar at the top: this page then shows every file of it, decoded into fields you can edit.");
        return;
    }
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    const f32 listW = 250, treeW = std::max(300.0f, avail.x * 0.34f);
    // Files of the mod.
    ImGui::BeginChild("mf_files", ImVec2(listW, avail.y), ImGuiChildFlags_Borders);
    Heading(("Files of " + mod).c_str());
    std::string folder;
    for (size_t i = 0; i < p.files.size(); i++) {
        const std::string& f = p.files[i];
        size_t s = f.find_last_of('/');
        std::string dir = s == std::string::npos ? "" : f.substr(0, s);
        if (dir != folder) { folder = dir; if (!dir.empty()) ImGui::TextDisabled("%s/", dir.c_str()); }
        ImGui::PushID((int)i);
        ImGui::Indent(dir.empty() ? 0.0f : 10.0f);
        const bool dirty = (int)i == p.file && MtModFilesDirty();
        if (ImGui::Selectable(Fmt("%s%s", s == std::string::npos ? f.c_str() : f.c_str() + s + 1, dirty ? " *" : "").c_str(), (int)i == p.file)) {
            if ((int)i != p.file && !(p.file >= 0 && MtModFilesDirty())) OpenFile(p, (int)i);
            else if ((int)i != p.file) { p.status = "Save or revert the open file first."; p.statusBad = true; }
        }
        if (*FileKindNote(f)) Tip(FileKindNote(f));
        ImGui::Unindent(dir.empty() ? 0.0f : 10.0f);
        ImGui::PopID();
    }
    if (p.files.empty()) ImGui::TextDisabled("The mod's folder is empty.");
    ImGui::EndChild();
    ImGui::SameLine();
    if (p.file < 0) {
        ImGui::BeginChild("mf_empty", ImVec2(0, avail.y));
        EmptyState(ICON_FILE, "Pick a file", "Models, parts, rooms, level edits, table patches, texts and pictures: each is shown as what it means, field by field, and every field can be changed.");
        ImGui::EndChild();
        return;
    }
    // What the file holds.
    ImGui::BeginChild("mf_tree", ImVec2(treeW, avail.y), ImGuiChildFlags_Borders);
    ImGui::TextUnformatted(p.files[p.file].c_str());
    ImGui::TextDisabled("%s: %s", p.doc.kind.c_str(), MsSummary(p.doc).c_str());
    ImGui::SetNextItemWidth(-FLT_MIN);
    ImGui::InputTextWithHint("##mf_filter", "find in this file", p.filter, sizeof(p.filter));
    ImGui::BeginChild("mf_treelist");
    if (*p.filter) {
        int shown = 0;
        for (size_t i = 1; i < p.doc.items.size() && shown < 500; i++) {
            if (p.doc.items[i].parent < 0 || !Match(p.doc.items[i].label, p.filter)) continue;
            shown++;
            ImGui::PushID((int)i);
            if (ImGui::Selectable(p.doc.items[i].label.c_str(), p.item == (int)i)) { p.item = (int)i; p.tableRow = 0; }
            ImGui::PopID();
        }
    } else Tree(p, 0);
    p.openSel = false;
    ImGui::EndChild();
    ImGui::EndChild();
    ImGui::SameLine();
    // The picked piece.
    ImGui::BeginChild("mf_detail", ImVec2(0, avail.y), ImGuiChildFlags_Borders);
    const bool dirty = MtModFilesDirty();
    ImGui::BeginDisabled(!dirty);
    if (GreenButton("Save")) MtModFilesSave();
    ImGui::SameLine();
    if (ImGui::Button("Revert")) {
        if (p.strings.isJson) MsOpen(p.strings.path, &p.strings);
        p.doc.bytes = p.doc.disk;
        MsDecode(&p.doc);
        DropPics(p);
        p.status = "Back as it is on disk.";
        p.statusBad = false;
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
    if (p.doc.kind == "part (.part)") {
        if (ImGui::Button("Show in 3D")) MtOpenInFiles(p.doc.path);
        Tip("Opens the part over its template in the Files workspace: its model, lights and effects, reloaded when it is saved.");
        ImGui::SameLine();
    }
    if (ImGui::Button("Check")) {
        MsDoc fresh;
        MsOpen(p.doc.path, &fresh);
        const std::string rt = MsRoundTrip(fresh);
        p.status = rt.empty() ? "Round trip: read and written again, the file on disk stays the same byte for byte." : "Round trip: " + rt;
        p.statusBad = !rt.empty();
    }
    Tip("Decodes the file on disk into its fields, encodes them again and compares: nothing may change.");
    if (!p.status.empty()) { ImGui::SameLine(); ImGui::TextColored(p.statusBad ? kRed : kGreen, "%s", p.status.c_str()); }
    ImGui::Separator();
    if (p.item < 0 || p.item >= (int)p.doc.items.size()) p.item = 0;
    const MsItem it = p.doc.items[p.item];
    ImGui::PushFont(ThBold());
    ImGui::TextWrapped("%s", it.label.c_str());
    ImGui::PopFont();
    if (!it.note.empty()) Wrapped(kDim, it.note.c_str());
    ImGui::Spacing();
    bool ch = false;
    const MsSchema* s = p.doc.SchemaOf(it);
    if (it.kind == MSI_RECORD && s && s->name == "effect" && TimelinePanel(p, *s, it.off)) ch = true;
    if (it.kind == MSI_RECORD && s) { if (it.count ? TablePanel(p, *s, it) : RecordPanel(p, *s, it.off)) ch = true; }
    else if (it.kind == MSI_PIXELS) PixelsPanel(p, p.item);
    else if (it.kind == MSI_BYTES) BytesPanel(p, it);
    else if (it.kind == MSI_JSON || (p.item == 0 && p.doc.isJson)) ch = JsonPanel(p, p.item);
    else if (it.kind == MSI_INI) ch = IniPanel(p, p.item);
    else {
        ImGui::TextDisabled("%u parts, bytes 0x%X-0x%X", (u32)it.kids.size(), it.off, it.off + it.size);
        if (p.item == 0 && p.doc.isPng) { for (size_t k = 0; k < p.doc.items.size(); k++) if (p.doc.items[k].kind == MSI_PIXELS) { PixelsPanel(p, (int)k); break; } }
        else for (int k : it.kids) {
            ImGui::PushID(k);
            if (ImGui::Selectable(p.doc.items[k].label.c_str())) { p.item = k; p.openSel = true; p.tableRow = 0; }
            ImGui::PopID();
        }
    }
    if (ch && !p.doc.isJson && !p.doc.isIni) p.redecode = true;
    if (p.redecode && !ImGui::IsAnyItemActive()) { p.redecode = false; Redecode(p); }
    if (ch) p.status.clear();
    ImGui::EndChild();
}
#endif
