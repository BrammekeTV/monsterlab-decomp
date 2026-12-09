// PC platform layer: mods. A folder mods/<name>/ next to the exe is a mod; what is under its
// files/ folder replaces the disc file of the same path, whether the game runs from a disc image or
// from an extracted folder (DVDOpen asks here first); its mod.ini says what the mod is; a PNG or DDS under its textures/ folder replaces a
// game texture, matched by content hash (the renderer asks here when it decodes one). The list, its order and which mods are on are
// kept in monsterlab.ini ([mods]); a later mod wins over an earlier one. See docs/modding.md.
#ifdef _WIN32
#include <windows.h>
#include <algorithm>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <deque>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "port/port.h"
#include "port/port_mods.h"
#include "port/port_modrooms.h"
#include "port/sir_loader.h"

PortMod gPortMods[PORT_MAX_MODS];
int     gPortModCount;

static char sDir[MAX_PATH];

const char* PortModsDir(void) {
    if (!sDir[0]) {
        DWORD n = GetModuleFileNameA(NULL, sDir, MAX_PATH - 8);
        char* slash = n && n < MAX_PATH - 8 ? strrchr(sDir, '\\') : NULL;
        if (slash) strcpy(slash + 1, "mods");
        else strcpy(sDir, "mods");
    }
    return sDir;
}

void PortModsSetDir(const char* dir) {
    snprintf(sDir, sizeof(sDir), "%s", dir);
    for (char* c = sDir; *c; c++) if (*c == '/') *c = '\\';
    size_t n = strlen(sDir);
    if (n > 3 && sDir[n - 1] == '\\') sDir[n - 1] = 0;
}

// A mod's name is one folder name: no path parts, so the ini cannot point outside the mods folder.
static BOOL GoodName(const char* name) {
    if (!name[0] || strlen(name) >= sizeof(gPortMods[0].name) || !strcmp(name, ".") || !strcmp(name, "..")) return FALSE;
    return strpbrk(name, "\\/:*?\"<>|") == NULL;
}

PortMod* PortModsAdd(const char* name, BOOL enabled) {
    if (!GoodName(name)) return NULL;
    for (int i = 0; i < gPortModCount; i++)
        if (!_stricmp(gPortMods[i].name, name)) { gPortMods[i].enabled = enabled; return &gPortMods[i]; }
    if (gPortModCount >= PORT_MAX_MODS) return NULL;
    PortMod* m = &gPortMods[gPortModCount++];
    memset(m, 0, sizeof(*m));
    strcpy(m->name, name);
    m->category = PORT_MODCAT_OTHER;
    m->enabled = enabled;
    return m;
}

static u32 WalkTree(const PortMod* m, const char* dir, const char* rel);
void PortModsRefreshTextures(void);

const char* const kPortModCategoryNames[PORT_MODCAT_COUNT] = {"Parts", "Textures/Visual", "Levels", "Gameplay/Balance", "Audio", "UI",
                                                             "Text/Translation", "Fixes", "Tools", "Other"};

// A category name of mod.ini: the whole name, or one of its halves ("Textures", "Visual"), or the singular.
int PortModCategory(const char* name) {
    while (*name == ' ') name++;
    static const struct { const char* word; int cat; } kMore[] = {{"Part", PORT_MODCAT_PARTS}, {"Level", PORT_MODCAT_LEVELS},
        {"Fix", PORT_MODCAT_FIXES}, {"Tool", PORT_MODCAT_TOOLS}, {"Texture", PORT_MODCAT_TEXTURES}, {"Sound", PORT_MODCAT_AUDIO}};
    for (int c = 0; c < PORT_MODCAT_COUNT; c++) {
        const char* full = kPortModCategoryNames[c];
        if (!_stricmp(name, full)) return c;
        const char* slash = strchr(full, '/');
        if (!slash) continue;
        size_t first = (size_t)(slash - full);
        if ((strlen(name) == first && !_strnicmp(name, full, first)) || !_stricmp(name, slash + 1)) return c;
    }
    for (const auto& m : kMore) if (!_stricmp(name, m.word)) return m.cat;
    return PORT_MODCAT_OTHER;
}

// mod.ini: "key = value" lines, with or without a [mod] header; ';' and '#' start a comment line.
static void ReadModIni(PortMod* m, BOOL* enabled) {
    m->title[0] = m->about[0] = m->author[0] = m->version[0] = m->tags[0] = 0;
    m->priority = 0;
    m->category = PORT_MODCAT_OTHER;
    *enabled = TRUE;
    char path[MAX_PATH];
    if ((u32)snprintf(path, sizeof(path), "%s\\%s\\mod.ini", PortModsDir(), m->name) >= sizeof(path)) return;
    FILE* f = fopen(path, "r");
    if (!f) return;
    char line[512];
    BOOL first = TRUE, other = FALSE;
    while (fgets(line, sizeof(line), f)) {
        char* p = line;
        if (first && !strncmp(p, "\xEF\xBB\xBF", 3)) p += 3;      // Notepad's byte order mark
        first = FALSE;
        while (*p == ' ' || *p == '\t') p++;
        char* end = p + strlen(p);
        while (end > p && (u8)end[-1] <= ' ') *--end = 0;
        if (*p == '[') { other = _stricmp(p, "[mod]") != 0; continue; }
        char* eq = strchr(p, '=');
        if (other || !eq || *p == ';' || *p == '#') continue;
        char* k = eq;
        while (k > p && (k[-1] == ' ' || k[-1] == '\t')) k--;
        *k = 0;
        const char* v = eq + 1;
        while (*v == ' ' || *v == '\t') v++;
        if (!_stricmp(p, "name")) snprintf(m->title, sizeof(m->title), "%s", v);
        else if (!_stricmp(p, "description")) snprintf(m->about, sizeof(m->about), "%s", v);
        else if (!_stricmp(p, "author")) snprintf(m->author, sizeof(m->author), "%s", v);
        else if (!_stricmp(p, "version")) snprintf(m->version, sizeof(m->version), "%s", v);
        else if (!_stricmp(p, "priority")) m->priority = atoi(v);
        else if (!_stricmp(p, "category")) m->category = PortModCategory(v);
        else if (!_stricmp(p, "tags")) snprintf(m->tags, sizeof(m->tags), "%s", v);
        else if (!_stricmp(p, "enabled")) *enabled = atoi(v) != 0;
    }
    fclose(f);
}

// A mod whose folder is there: what its mod.ini says and how many disc files it has.
static void Look(PortMod* m, BOOL* enabled) {
    m->present = TRUE;
    ReadModIni(m, enabled);
    char dir[MAX_PATH];
    m->fileCount = (u32)snprintf(dir, sizeof(dir), "%s\\%s\\files", PortModsDir(), m->name) < sizeof(dir) ? WalkTree(NULL, dir, "") : 0;
}

void PortModsScan(BOOL textures) {
    for (int i = 0; i < gPortModCount; i++) {
        PortMod* m = &gPortMods[i];
        m->present = FALSE;
        m->fileCount = 0;
        m->title[0] = m->about[0] = m->author[0] = m->version[0] = m->tags[0] = 0;
        m->priority = 0;
        m->category = PORT_MODCAT_OTHER;
    }
    char pattern[MAX_PATH + 8];
    snprintf(pattern, sizeof(pattern), "%s\\*", PortModsDir());
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) { if (textures) PortModsRefreshTextures(); return; }
    std::vector<PortMod> added;                  // folders the list does not have yet
    do {
        if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || !GoodName(fd.cFileName)) continue;
        PortMod* m = NULL;
        for (int i = 0; i < gPortModCount && !m; i++)
            if (!_stricmp(gPortMods[i].name, fd.cFileName)) m = &gPortMods[i];
        BOOL on;
        if (m) { Look(m, &on); continue; }
        PortMod fresh = {};
        strcpy(fresh.name, fd.cFileName);
        Look(&fresh, &on);
        fresh.enabled = on;
        added.push_back(fresh);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    // Lowest priority first; mods of the same priority keep the folder listing's order.
    std::stable_sort(added.begin(), added.end(), [](const PortMod& a, const PortMod& b) { return a.priority < b.priority; });
    for (const PortMod& fresh : added) {
        if (gPortModCount >= PORT_MAX_MODS) break;
        int at = 0;
        while (at < gPortModCount && gPortMods[at].priority <= fresh.priority) at++;
        memmove(&gPortMods[at + 1], &gPortMods[at], (size_t)(gPortModCount - at) * sizeof(PortMod));
        gPortMods[at] = fresh;
        gPortModCount++;
    }
    if (textures) PortModsRefreshTextures();
}

BOOL PortModsNoteOverride(const char* modName, const char* discPath) {
    static std::set<std::string>* seen = new std::set<std::string>;   // made at first use, as Tex() is
    while (*discPath == '/' || *discPath == '\\') discPath++;
    std::string key = std::string(modName) + "|" + discPath;
    for (char& ch : key) ch = ch == '\\' ? '/' : ch >= 'A' && ch <= 'Z' ? (char)(ch + 32) : ch;
    if (!seen->insert(key).second) return FALSE;
    PortLog("mod: %s overrides %s", modName, discPath);
    return TRUE;
}

BOOL PortModsMove(int index, int dir) {
    int other = index + (dir < 0 ? -1 : 1);
    if (index < 0 || index >= gPortModCount || other < 0 || other >= gPortModCount) return FALSE;
    PortMod t = gPortMods[index];
    gPortMods[index] = gPortMods[other];
    gPortMods[other] = t;
    return TRUE;
}

BOOL PortModsFindFile(const char* discPath, char* host, u32 n, const char** modName) {
    while (*discPath == '/' || *discPath == '\\') discPath++;
    if (gPortOptions.noMods || !*discPath || strstr(discPath, "..")) return FALSE;
    for (int i = gPortModCount - 1; i >= 0; i--) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        if ((u32)snprintf(host, n, "%s\\%s\\files\\%s", PortModsDir(), m->name, discPath) >= n) continue;
        for (char* c = host; *c; c++) if (*c == '/') *c = '\\';
        DWORD a = GetFileAttributesA(host);
        if (a == INVALID_FILE_ATTRIBUTES || (a & FILE_ATTRIBUTE_DIRECTORY)) continue;
        if (modName) *modName = m->name;
        return TRUE;
    }
    return FALSE;
}

// Every file under dir (a mod's files folder), as its disc path: counted, and logged for a mod m.
static u32 WalkTree(const PortMod* m, const char* dir, const char* rel) {
    char pattern[MAX_PATH + 8];
    if ((u32)snprintf(pattern, sizeof(pattern), "%s\\*", dir) >= sizeof(pattern)) return 0;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return 0;
    u32 count = 0;
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")) continue;
        char sub[MAX_PATH], subRel[MAX_PATH];
        if ((u32)snprintf(sub, sizeof(sub), "%s\\%s", dir, fd.cFileName) >= sizeof(sub)) continue;
        snprintf(subRel, sizeof(subRel), "%s%s%s", rel, rel[0] ? "/" : "", fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { count += WalkTree(m, sub, subRel); continue; }
        count++;
        if (!m) continue;
        // Shadowed when a later mod has the file too.
        char host[MAX_PATH];
        const char* winner = NULL;
        PortModsFindFile(subRel, host, sizeof(host), &winner);
        if (winner && _stricmp(winner, m->name)) PortLog("mods: %s has %s, but %s comes later and wins", m->name, subRel, winner);
        else PortLog("mods: %s replaces %s", m->name, subRel);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    return count;
}

void PortModsLogOverrides(void) {
    if (gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->present) { PortLog("mods: %s is listed in monsterlab.ini but not in %s", m->name, PortModsDir()); continue; }
        if (!m->enabled) { PortLog("mods: %s is switched off", m->name); continue; }
        char dir[MAX_PATH];
        snprintf(dir, sizeof(dir), "%s\\%s\\files", PortModsDir(), m->name);
        if (!WalkTree(m, dir, "") && !m->textureCount) PortLog("mods: %s replaces no disc file and no texture", m->name);
        if (m->textureCount) PortLog("mods: %s has %u texture%s", m->name, m->textureCount, m->textureCount == 1 ? "" : "s");
    }
}

// ------------------------------------------------------------------ textures
// A PNG or DDS under mods/<name>/textures/ (any depth of folders) replaces the game texture whose content
// hash is the last 16 characters of its name (before the extension): "anything_0123456789ABCDEF.png", the name --dump-textures
// gives it. The hash is over the texture as the game holds it (size, format, pixel data, palette),
// so it is the same on every disc of this game and no game data is needed to tell which is which.
// Made at first use: the mods are scanned before this file's static objects are built (port_runtime.cpp).
struct TexState {
    std::map<u64, std::string> files;            // hash -> PNG or DDS, from the last enabled mod that has it
    std::map<u64, std::string> mods;             // hash -> that mod's name
    std::set<u64> dumped, logged;
    std::map<std::string, std::string> byName;   // lower-case texture name -> PNG (a file whose name has no hash)
    std::map<std::string, std::string> nameMods; // lower-case name -> that mod's name
    std::map<uintptr_t, std::string> names;      // pixel data of a texture the loader converted -> its name
    std::set<std::string> loggedNames;
    std::map<std::string, std::string> dolphin;       // "tex1_WxH_hash[_tlut]_fmt" (no _m) -> file
    std::map<std::string, std::string> dolphinMods;   // that key -> mod
    std::map<u64, std::string> aliases;               // content hash of a drawn texture -> its key in `dolphin`
};
static TexState& Tex(void) { static TexState* t = new TexState; return *t; }
#define sTexFiles  Tex().files
#define sTexMods   Tex().mods
#define sTexDumped Tex().dumped
#define sTexLogged Tex().logged
static char sDumpingTo[MAX_PATH];                 // the folder sTexDumped is about
static u32 sDumpWritten, sDumpThere, sDumpFailed;

static std::string Lower(const char* s) {
    std::string r = s;
    for (char& c : r) if (c >= 'A' && c <= 'Z') c += 32;
    return r;
}

// The loader calls this for every texture it converts: which pixel data has which name.
static void NoteTexture(const void* pixels, const char* name) { Tex().names[(uintptr_t)pixels] = name; }
static void HookNames(void) { gSirTextureNote = NoteTexture; }

const char* PortModsTextureName(const void* pixels) {
    auto it = Tex().names.find((uintptr_t)pixels);
    return it == Tex().names.end() ? NULL : it->second.c_str();
}

u64 PortModsTextureHash(const u8* data, u32 bytes, const u8* palette, u32 paletteBytes, u32 w, u32 h, u32 fmt) {
    u64 hash = 14695981039346656037ull;
    const u8 head[5] = {(u8)w, (u8)(w >> 8), (u8)h, (u8)(h >> 8), (u8)fmt};
    for (u8 c : head) hash = (hash ^ c) * 1099511628211ull;
    for (u32 i = 0; i < bytes; i++) hash = (hash ^ data[i]) * 1099511628211ull;
    for (u32 i = 0; i < paletteBytes; i++) hash = (hash ^ palette[i]) * 1099511628211ull;
    return hash;
}

static BOOL IsExt(const char* name, const char* ext) {
    size_t n = strlen(name);
    return n > 4 && !_stricmp(name + n - 4, ext);
}

// XXH64 (Yann Collet's xxHash, public specification), seed 0: what Dolphin puts into texture names.
u64 PortXxh64(const u8* p, size_t n) {
    static const u64 P1 = 11400714785074694791ull, P2 = 14029467366897019727ull, P3 = 1609587929392839161ull,
                     P4 = 9650029242287828579ull, P5 = 2870177450012600261ull;
    auto rot = [](u64 v, int r) { return v << r | v >> (64 - r); };
    auto read = [](const u8* q, int bytes) { u64 v = 0; memcpy(&v, q, bytes); return v; };
    auto round = [&](u64 acc, u64 v) { return rot(acc + v * P2, 31) * P1; };
    const u8* end = p + n;
    u64 h;
    if (n >= 32) {
        u64 v[4] = {P1 + P2, P2, 0, 0 - P1};
        for (; end - p >= 32; p += 32)
            for (int i = 0; i < 4; i++) v[i] = round(v[i], read(p + i * 8, 8));
        h = rot(v[0], 1) + rot(v[1], 7) + rot(v[2], 12) + rot(v[3], 18);
        for (int i = 0; i < 4; i++) h = (h ^ round(0, v[i])) * P1 + P4;
    } else h = P5;
    h += (u64)n;
    for (; end - p >= 8; p += 8) h = rot(h ^ round(0, read(p, 8)), 27) * P1 + P4;
    if (end - p >= 4) { h = rot(h ^ read(p, 4) * P1, 23) * P2 + P3; p += 4; }
    for (; p < end; p++) h = rot(h ^ *p * P5, 11) * P1;
    h = (h ^ h >> 33) * P2;
    h = (h ^ h >> 29) * P3;
    return h ^ h >> 32;
}

void PortModsDolphinName(u64 content, const u8* data, u32 bytes, const u8* palette, u32 w, u32 h, u32 fmt) {
    if (Tex().dolphin.empty()) return;
    char tex[24], tlut[24] = "", key[96];
    snprintf(tex, sizeof(tex), "%016llx", PortXxh64(data, bytes));
    if (fmt >= 8 && fmt <= 10) {                             // the palette's hash covers only the entries the texture uses
        u32 low = 0xFFFF, high = 0;
        for (u32 i = 0; i < bytes; i++) {
            u32 a, b;
            if (fmt == 8) { a = data[i] & 15; b = data[i] >> 4; }
            else if (fmt == 9) a = b = data[i];
            else { a = b = ((u32)data[i] << 8 | data[i + 1]) & 0x3FFF; i++; }
            if (a < low) low = a;
            if (b < low) low = b;
            if (a > high) high = a;
            if (b > high) high = b;
        }
        if (low > high) return;
        snprintf(tlut, sizeof(tlut), "%016llx", PortXxh64(palette + 2 * low, 2 * (high + 1 - low)));
    }
    // The texture's own name, then the forms with "$" for any palette or any pixels.
    for (int form = 0; form < (tlut[0] ? 3 : 1); form++) {
        snprintf(key, sizeof(key), "tex1_%ux%u_%s%s%s_%u", w, h, form == 2 ? "$" : tex, tlut[0] ? "_" : "", form == 1 ? "$" : tlut, fmt);
        if (!Tex().dolphin.count(key)) continue;
        Tex().aliases[content] = key;
        return;
    }
}

// The hash a texture file's name ends in ("..._0123456789abcdef.png" or ".dds"), FALSE for another name.
static BOOL NameHash(const char* name, u64* hash) {
    size_t n = strlen(name);
    if (n < 20) return FALSE;
    u64 v = 0;
    for (size_t i = n - 20; i < n - 4; i++) {
        char c = name[i];
        int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
        if (d < 0) return FALSE;
        v = v << 4 | (u64)d;
    }
    *hash = v;
    return TRUE;
}

// Puts a file into the table under `key`. A later mod overwrites an earlier one; within one mod a DDS
// wins over a PNG of the same texture. The ".wide" files (sTexWidePass) win over every plain one.
static BOOL sTexWidePass;
template <class K>
static void TexAdd(std::map<K, std::string>& files, std::map<K, std::string>& mods, const K& key, const char* path, const PortMod* m, const char* what) {
    auto old = mods.find(key);
    if (old != mods.end() && !sTexWidePass) {
        if (_stricmp(old->second.c_str(), m->name)) PortLog("mods: %s and %s both replace texture %s: %s comes later and wins", old->second.c_str(), m->name, what, m->name);
        else if (IsExt(files[key].c_str(), ".dds") && !IsExt(path, ".dds")) return;
    }
    files[key] = path;
    mods[key] = m->name;
}

// A Dolphin pack's file name, "tex1_64x64_m_0123456789abcdef_fedcba9876543210_9.png" (the palette hash only for
// paletted formats, "$" for any), as the key textures are looked up by: lower case, without "_m" and the
// extension. FALSE for another name, and for the files of single smaller levels ("..._mip1").
static BOOL DolphinKey(const char* file, std::string& key) {
    std::string s = Lower(file);
    if (s.compare(0, 5, "tex1_")) return FALSE;
    s.resize(s.size() - 4);
    std::vector<std::string> part;
    for (size_t at = 5;;) {
        size_t u = s.find('_', at);
        part.push_back(s.substr(at, u == std::string::npos ? u : u - at));
        if (u == std::string::npos) break;
        at = u + 1;
    }
    if (part.size() > 1 && part[1] == "m") part.erase(part.begin() + 1);
    if (part.size() < 3 || part.size() > 4 || part[0].find('x') == std::string::npos) return FALSE;
    for (size_t i = 1; i + 1 < part.size(); i++)
        if (part[i] != "$" && (part[i].size() != 16 || part[i].find_first_not_of("0123456789abcdef") != std::string::npos)) return FALSE;
    if (part.back().empty() || part.back().find_first_not_of("0123456789") != std::string::npos) return FALSE;
    key = "tex1";
    for (auto& p : part) key += "_" + p;
    return TRUE;
}

// Every PNG and DDS under dir goes into the table. `seen` collects the textures this mod replaces.
// A file whose name ends in ".wide" before the extension (title.wide.png, tex_..._<hash>.wide.dds) is the 16:9 version
// of that texture: it is used only in widescreen with the 2D layer kept in shape, and then wins over the plain file
// (pass 1, after every mod's plain files); in 4:3 the plain file, or the game's own texture, is used.
static BOOL WideTextures(void) { return gPortSettings.wide && !gPortSettings.stretchUi; }
static void TexTree(const PortMod* m, const char* dir, BOOL add, std::set<std::string>& seen, int pass = 0) {
    char pattern[MAX_PATH + 8];
    if ((u32)snprintf(pattern, sizeof(pattern), "%s\\*", dir) >= sizeof(pattern)) return;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")) continue;
        char sub[MAX_PATH];
        if ((u32)snprintf(sub, sizeof(sub), "%s\\%s", dir, fd.cFileName) >= sizeof(sub)) continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { TexTree(m, sub, add, seen, pass); continue; }
        if (!IsExt(fd.cFileName, ".png") && !IsExt(fd.cFileName, ".dds")) continue;
        char nm[MAX_PATH];                                   // the name without ".wide"
        snprintf(nm, sizeof(nm), "%s", fd.cFileName);
        const size_t len = strlen(nm);
        const BOOL wideFile = len > 9 && !_strnicmp(nm + len - 9, ".wide", 5);
        if (wideFile) memmove(nm + len - 9, nm + len - 4, 5);
        if (wideFile != (pass == 1)) {                       // the other pass adds it; pass 0 counts it
            if (pass == 0) { std::string k = Lower(nm); k.resize(k.size() - 4); seen.insert(k); }   // (counted with the mod's textures)
            continue;
        }
        if (wideFile && !WideTextures()) continue;
        u64 hash;
        std::string dolphin;
        if (DolphinKey(nm, dolphin)) {             // before NameHash: such a name can end in 16 hex digits too
            seen.insert(dolphin);
            if (add) TexAdd(Tex().dolphin, Tex().dolphinMods, dolphin, sub, m, dolphin.c_str());
        } else if (NameHash(nm, &hash)) {
            char what[24];
            snprintf(what, sizeof(what), "%016llX", hash);
            seen.insert(what);
            if (add) TexAdd(sTexFiles, sTexMods, hash, sub, m, what);
        } else {                                             // no hash: the name of the texture in the game's data
            std::string key = Lower(nm);
            key.resize(key.size() - 4);
            seen.insert(key);
            if (add) TexAdd(Tex().byName, Tex().nameMods, key, sub, m, key.c_str());
        }
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

int PortModsTextureKey(const char* file, char* key, u32 keySize, u64* hash, BOOL* wide) {
    const char* base = strrchr(file, '\\');
    const char* slash = strrchr(file, '/');
    if (slash && (!base || slash > base)) base = slash;
    base = base ? base + 1 : file;
    if (!IsExt(base, ".png") && !IsExt(base, ".dds")) return PORT_TEXKEY_NONE;
    char nm[MAX_PATH];
    snprintf(nm, sizeof(nm), "%s", base);
    const size_t len = strlen(nm);
    const BOOL w = len > 9 && !_strnicmp(nm + len - 9, ".wide", 5);
    if (w) memmove(nm + len - 9, nm + len - 4, 5);
    if (wide) *wide = w;
    std::string k;
    int kind;
    u64 hv = 0;
    if (DolphinKey(nm, k)) kind = PORT_TEXKEY_DOLPHIN;
    else if (NameHash(nm, &hv)) {
        char b[24];
        snprintf(b, sizeof(b), "%016llX", (unsigned long long)hv);
        k = b;
        kind = PORT_TEXKEY_HASH;
    } else {
        k = Lower(nm);
        k.resize(k.size() - 4);
        kind = PORT_TEXKEY_NAME;
    }
    if (hash) *hash = hv;
    if (key && keySize) snprintf(key, keySize, "%s", k.c_str());
    return kind;
}

// ---- reading the files ----
// A pack can hold hundreds of large pictures, so they are read and unpacked by worker threads, never by the
// renderer: it draws the game's own texture until the replacement is there. What was read stays in memory up
// to a budget (the one used longest ago goes first), so a level that comes back costs no reading, and from
// the first texture the game draws the pack is read ahead until the budget is near.
#define TEX_CACHE_BYTES (256u << 20)           // a 32-bit process has no room for much more
#define TEX_AHEAD_BYTES (TEX_CACHE_BYTES / 4 * 3)

enum { LOAD_QUEUED, LOAD_BUSY, LOAD_READY, LOAD_FAILED };
struct Loaded {
    int state = LOAD_QUEUED;
    PortModImage im = {};
    const char* why = NULL;
    u32 bytes = 0;
    u64 used = 0;
};
struct Loader {
    SRWLOCK lock = SRWLOCK_INIT;
    CONDITION_VARIABLE wake = CONDITION_VARIABLE_INIT;
    std::map<std::string, Loaded> cache;       // by file path
    std::deque<std::string> wanted, ahead;     // asked for by the renderer; read ahead when there is nothing else
    u32 bytes = 0, epoch = 0;                  // epoch: the table was rebuilt, what is being read is thrown away
    u64 clock = 0;
    BOOL started = FALSE, aheadDone = FALSE;
};
static Loader& Load(void) { static Loader* l = new Loader; return *l; }

// The smaller levels of a PNG (2x2 box), after the picture itself, so the renderer has nothing to compute.
static void AddMips(PortModImage* im) {
    u32 levels = 1, total = 0;
    while (levels < 16 && ((im->w >> levels) || (im->h >> levels))) levels++;
    for (u32 i = 0; i < levels; i++) total += PortModLevelBytes(0, im->w, im->h, i, NULL);
    u8* data = (u8*)realloc(im->data, total);
    if (!data) return;                         // the picture alone
    im->data = data;
    u32 *src = (u32*)data, sw = im->w, sh = im->h;
    for (u32 level = 1; level < levels; level++) {
        u32 nw = sw > 1 ? sw / 2 : 1, nh = sh > 1 ? sh / 2 : 1;
        u32* dst = src + (size_t)sw * sh;
        for (u32 y = 0; y < nh; y++) {
            const u32* top = src + (size_t)(y * 2 < sh ? y * 2 : sh - 1) * sw;
            const u32* bottom = src + (size_t)(y * 2 + 1 < sh ? y * 2 + 1 : sh - 1) * sw;
            for (u32 x = 0; x < nw; x++) {
                u32 x0 = x * 2 < sw ? x * 2 : sw - 1, x1 = x * 2 + 1 < sw ? x * 2 + 1 : sw - 1;
                u32 a = top[x0], b = top[x1], c = bottom[x0], d = bottom[x1];
                u32 even = ((a & 0x00FF00FF) + (b & 0x00FF00FF) + (c & 0x00FF00FF) + (d & 0x00FF00FF) + 0x00020002) >> 2 & 0x00FF00FF;
                u32 odd = ((a >> 8 & 0x00FF00FF) + (b >> 8 & 0x00FF00FF) + (c >> 8 & 0x00FF00FF) + (d >> 8 & 0x00FF00FF) + 0x00020002) >> 2 & 0x00FF00FF;
                dst[(size_t)y * nw + x] = even | odd << 8;
            }
        }
        src = dst; sw = nw; sh = nh;
    }
    im->levels = levels;
}

static BOOL ReadImage(const char* path, PortModImage* im, const char** why) {
    memset(im, 0, sizeof(*im));
    if (IsExt(path, ".dds")) return PortDdsRead(path, im, why);
    im->data = (u8*)PortPngRead(path, &im->w, &im->h, why);
    if (!im->data) return FALSE;
    im->levels = 1;
    AddMips(im);
    return TRUE;
}

static u32 ImageBytes(const PortModImage* im) {
    u32 total = 0;
    for (u32 i = 0; i < im->levels; i++) total += PortModLevelBytes(im->dxgi, im->w, im->h, i, NULL);
    return total;
}

static DWORD WINAPI LoadThread(void*) {
    Loader& l = Load();
    AcquireSRWLockExclusive(&l.lock);
    for (;;) {
        std::string path;
        if (!l.wanted.empty()) { path = l.wanted.front(); l.wanted.pop_front(); }
        else if (!l.ahead.empty() && l.bytes < TEX_AHEAD_BYTES) { path = l.ahead.front(); l.ahead.pop_front(); l.cache[path]; }
        else { SleepConditionVariableSRW(&l.wake, &l.lock, INFINITE, 0); continue; }
        auto it = l.cache.find(path);
        if (it == l.cache.end() || it->second.state != LOAD_QUEUED) continue;     // read already, or thrown away
        it->second.state = LOAD_BUSY;
        u32 epoch = l.epoch;
        ReleaseSRWLockExclusive(&l.lock);
        PortModImage im;
        const char* why = NULL;
        BOOL ok = ReadImage(path.c_str(), &im, &why);
        AcquireSRWLockExclusive(&l.lock);
        it = l.cache.find(path);
        if (epoch != l.epoch || it == l.cache.end() || it->second.state != LOAD_BUSY) { free(im.data); continue; }
        Loaded& e = it->second;
        e.state = ok ? LOAD_READY : LOAD_FAILED;
        e.im = im;
        e.why = why;
        e.bytes = ok ? ImageBytes(&im) : 0;
        e.used = ++l.clock;
        l.bytes += e.bytes;
    }
}

// Empties the cache: the mods changed, or their files may have.
static void ForgetLoaded(void) {
    Loader& l = Load();
    AcquireSRWLockExclusive(&l.lock);
    for (auto& e : l.cache) free(e.second.im.data);
    l.cache.clear();
    l.wanted.clear();
    l.ahead.clear();
    l.bytes = 0;
    l.epoch++;
    l.aheadDone = FALSE;
    ReleaseSRWLockExclusive(&l.lock);
}

// Starts the workers, and has them read the pack ahead: at the first texture the game draws after the mods
// were (re)read, so what is needed later is mostly there already.
static void ReadAhead(void) {
    Loader& l = Load();
    AcquireSRWLockExclusive(&l.lock);
    if (!l.started) {
        l.started = TRUE;
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        u32 threads = si.dwNumberOfProcessors >= 8 ? 3 : si.dwNumberOfProcessors > 2 ? 2 : 1;
        for (u32 i = 0; i < threads; i++) {
            HANDLE t = CreateThread(NULL, 0, LoadThread, NULL, 0, NULL);
            if (t) CloseHandle(t);
        }
    }
    if (!l.aheadDone) {
        l.aheadDone = TRUE;
        for (auto& f : Tex().byName) l.ahead.push_back(f.second);
        for (auto& f : sTexFiles) l.ahead.push_back(f.second);
        for (auto& f : Tex().dolphin) l.ahead.push_back(f.second);
        WakeAllConditionVariable(&l.wake);
    }
    ReleaseSRWLockExclusive(&l.lock);
}

// The state of a file, queued for reading if it is new. Only the renderer's thread calls this, and only here
// are pictures dropped, so the one handed out stays until the next call.
static int Request(const std::string& path, const PortModImage** image, const char** why) {
    Loader& l = Load();
    AcquireSRWLockExclusive(&l.lock);
    int state;
    auto it = l.cache.find(path);
    if (it == l.cache.end()) {
        l.cache[path];
        l.wanted.push_back(path);
        state = LOAD_QUEUED;
    } else {
        Loaded& e = it->second;
        state = e.state;
        if (state == LOAD_READY) {
            e.used = ++l.clock;
            *image = &e.im;
            while (l.bytes > TEX_CACHE_BYTES) {
                auto old = l.cache.end();
                for (auto o = l.cache.begin(); o != l.cache.end(); ++o)
                    if (o->second.state == LOAD_READY && o != it && (old == l.cache.end() || o->second.used < old->second.used)) old = o;
                if (old == l.cache.end()) break;
                l.bytes -= old->second.bytes;
                free(old->second.im.data);
                l.cache.erase(old);
            }
        } else if (state == LOAD_FAILED) *why = e.why;
        else if (state == LOAD_QUEUED) {                     // read ahead but not asked for until now: to the front
            BOOL queued = FALSE;
            for (auto& w : l.wanted) queued |= w == path;
            if (!queued) l.wanted.push_back(path);
        }
    }
    ReleaseSRWLockExclusive(&l.lock);
    WakeAllConditionVariable(&l.wake);
    return state;
}

void PortModsRefreshTextures(void) {
    ForgetLoaded();
    sTexFiles.clear();
    sTexMods.clear();
    Tex().dolphin.clear();
    Tex().dolphinMods.clear();
    Tex().aliases.clear();
    sTexLogged.clear();
    Tex().byName.clear();
    Tex().nameMods.clear();
    Tex().loggedNames.clear();
    HookNames();
    for (int i = 0; i < gPortModCount; i++) {
        PortMod* m = &gPortMods[i];
        m->textureCount = 0;
        if (!m->present) continue;
        char dir[MAX_PATH];
        if ((u32)snprintf(dir, sizeof(dir), "%s\\%s\\textures", PortModsDir(), m->name) >= sizeof(dir)) continue;
        std::set<std::string> seen;
        TexTree(m, dir, m->enabled && !gPortOptions.noMods, seen);
        const char* roomMod = NULL;                          // a mod room's own pictures, while the player is in it
        const char* room = PortModRoomTextures(&roomMod);
        if (room && !strcmp(roomMod, m->name) &&
            (u32)snprintf(dir, sizeof(dir), "%s\\%s\\rooms\\%s\\textures", PortModsDir(), m->name, room) < sizeof(dir))
            TexTree(m, dir, m->enabled && !gPortOptions.noMods, seen);
        m->textureCount = (u32)seen.size();
    }
    sTexWidePass = TRUE;
    for (int i = 0; i < gPortModCount; i++) {                // the 16:9 versions (".wide") over the plain files
        PortMod* m = &gPortMods[i];
        if (!m->present || !m->enabled || gPortOptions.noMods) continue;
        char dir[MAX_PATH];
        std::set<std::string> seen;
        if ((u32)snprintf(dir, sizeof(dir), "%s\\%s\\textures", PortModsDir(), m->name) < sizeof(dir)) TexTree(m, dir, TRUE, seen, 1);
        const char* roomMod = NULL;
        const char* room = PortModRoomTextures(&roomMod);
        if (room && !strcmp(roomMod, m->name) &&
            (u32)snprintf(dir, sizeof(dir), "%s\\%s\\rooms\\%s\\textures", PortModsDir(), m->name, room) < sizeof(dir))
            TexTree(m, dir, TRUE, seen, 1);
    }
    sTexWidePass = FALSE;
}

static BOOL HaveTextures(void) { return !sTexFiles.empty() || !Tex().byName.empty() || !Tex().dolphin.empty(); }
BOOL PortModsTexturesWanted(void) { return HaveTextures() || PortModsDumpDir() != NULL; }

// The file that replaces a texture (and the mod it is from), NULL for none. `key` is the name it was found by.
static const std::string* FindTexture(u64 hash, const char* name, const std::string** modOut, std::string& key) {
    const std::string* file = NULL;
    const std::string* mod = NULL;
    key.clear();
    if (name) {                                              // by the name in the game's data first, the hash is the fallback
        key = Lower(name);
        auto n = Tex().byName.find(key);
        if (n != Tex().byName.end()) { file = &n->second; mod = &Tex().nameMods[key]; }
    }
    if (!file) {
        auto it = sTexFiles.find(hash);
        if (it != sTexFiles.end()) {
            file = &it->second;
            mod = &sTexMods[hash];
        } else {                                             // last: the name a Dolphin pack gives it
            auto a = Tex().aliases.find(hash);
            if (a == Tex().aliases.end()) return NULL;
            file = &Tex().dolphin[a->second];
            mod = &Tex().dolphinMods[a->second];
        }
        key.clear();
    }
    *modOut = mod;
    return file;
}

int PortModsTexture(u64 hash, const char* name, const PortModImage** image) {
    if (!HaveTextures()) return PORT_MODTEX_NONE;
    ReadAhead();
    std::string key;
    const std::string* mod = NULL;
    const std::string* file = FindTexture(hash, name, &mod, key);
    if (!file) return PORT_MODTEX_NONE;
    const char* why = NULL;
    int state = Request(*file, image, &why);
    if (state == LOAD_QUEUED || state == LOAD_BUSY) return PORT_MODTEX_WAIT;
    BOOL first = key.empty() ? sTexLogged.insert(hash).second : Tex().loggedNames.insert(key).second;   // once per texture: the game decodes some again and again
    if (first) {
        if (state == LOAD_FAILED) fprintf(stderr, "[port] mods: %s %s; the game's texture is used\n", file->c_str(), why ? why : "cannot be read");
        else {
            const PortModImage* im = *image;
            char kind[48] = "";
            if (im->dxgi) snprintf(kind, sizeof(kind), ", %s, %u mip level%s", im->dxgi == PORT_DXGI_BC1 ? "BC1" : im->dxgi == PORT_DXGI_BC3 ? "BC3" : "BC7", im->levels, im->levels == 1 ? "" : "s");
            if (key.empty()) PortLog("mods: texture %016llX comes from %s (%ux%u%s, %s)", hash, mod->c_str(), im->w, im->h, kind, file->c_str());
            else PortLog("mods: texture %s (%016llX) comes from %s by name (%ux%u%s, %s)", name, hash, mod->c_str(), im->w, im->h, kind, file->c_str());
        }
    }
    return state == LOAD_READY ? PORT_MODTEX_READY : PORT_MODTEX_NONE;
}

const char* PortModsDumpFolder(void) {
    static char folder[MAX_PATH];
    const char* set = gPortSettings.dumpDir;
    if (set[0] && (set[0] == '\\' || set[0] == '/' || set[1] == ':')) return set;
    DWORD n = GetModuleFileNameA(NULL, folder, MAX_PATH);    // none set, or a relative one: from the exe's folder
    char* slash = n && n < MAX_PATH ? strrchr(folder, '\\') : NULL;
    size_t at = slash ? (size_t)(slash + 1 - folder) : 0;
    snprintf(folder + at, sizeof(folder) - at, "%s", set[0] ? set : "dump\\textures");
    return folder;
}

const char* PortModsDumpDir(void) {
    if (gPortOptions.dumpTextures) return gPortOptions.dumpTextures;   // the command line wins
    return gPortSettings.dumpTextures ? PortModsDumpFolder() : NULL;
}

// Makes the folder and those above it.
static void MakeFolders(const char* dir) {
    char path[MAX_PATH];
    snprintf(path, sizeof(path), "%s", dir);
    for (char* c = path + 1; *c; c++)
        if ((*c == '\\' || *c == '/') && c[-1] != ':') { char keep = *c; *c = 0; CreateDirectoryA(path, NULL); *c = keep; }
    CreateDirectoryA(path, NULL);
}

void PortModsDumpTexture(u64 hash, const char* name, const u32* rgba, u32 w, u32 h, u32 fmt) {
    const char* dir = PortModsDumpDir();
    if (!dir) return;
    if (strcmp(dir, sDumpingTo)) {                           // another folder: it gets every texture drawn from now on
        snprintf(sDumpingTo, sizeof(sDumpingTo), "%s", dir);
        sTexDumped.clear();
        sDumpWritten = sDumpThere = sDumpFailed = 0;
    }
    if (!sTexDumped.insert(hash).second) return;
    char path[MAX_PATH + 160];
    if (name && *name) {                                     // tex_<w>x<h>_f<fmt>_<name>_<hash>.png: works by hash as it is; rename it to <name>.png to match by name
        char clean[96];
        snprintf(clean, sizeof(clean), "%s", name);
        for (char* c = clean; *c; c++) if (strchr("\\/:*?\"<>|", *c) || (u8)*c < 32) *c = '_';
        snprintf(path, sizeof(path), "%s\\tex_%ux%u_f%u_%s_%016llX.png", dir, w, h, fmt, clean, hash);
    } else
        snprintf(path, sizeof(path), "%s\\tex_%ux%u_f%u_%016llX.png", dir, w, h, fmt, hash);
    if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) { sDumpThere++; return; }
    MakeFolders(dir);
    if (PortPngWrite(path, rgba, w, h)) sDumpWritten++;
    else if (!sDumpFailed++) fprintf(stderr, "[port] texture dumping: cannot write %s\n", path);
}

u32 PortModsDumpCount(void) { return sDumpWritten; }
u32 PortModsDumpPresent(void) { return sDumpThere; }
u32 PortModsDumpFailed(void) { return sDumpFailed; }

// Two mods made in a temporary folder (no game data): order, switching off, missing files.
int PortSelfTestMods(void) {
    int fails = 0;
    PortMod keep[PORT_MAX_MODS];
    int keepCount = gPortModCount;
    char keepDir[MAX_PATH];
    BOOL keepOff = gPortOptions.noMods;
    gPortOptions.noMods = FALSE;
    memcpy(keep, gPortMods, sizeof(keep));
    strcpy(keepDir, sDir);
    char base[MAX_PATH], path[MAX_PATH + 64];
    DWORD n = GetTempPathA(MAX_PATH - 40, base);
    snprintf(base + n, sizeof(base) - n, "monsterlab_selftest_mods_%lu", GetCurrentProcessId());
    static const char* const kFiles[] = {"first\\files\\Streams\\a.sir", "first\\files\\only_first.bin", "second\\files\\Streams\\a.sir"};
    static const char* const kDirs[] = {"", "\\first", "\\first\\files", "\\first\\files\\Streams", "\\second", "\\second\\files", "\\second\\files\\Streams"};
    for (const char* d : kDirs) { snprintf(path, sizeof(path), "%s%s", base, d); CreateDirectoryA(path, NULL); }
    for (const char* f : kFiles) {
        snprintf(path, sizeof(path), "%s\\%s", base, f);
        FILE* fp = fopen(path, "wb");
        if (fp) { fputs("mod", fp); fclose(fp); } else { PortLog("selftest mods: cannot write %s", path); fails++; }
    }
    gPortModCount = 0;
    PortModsSetDir(base);
    PortModsAdd("second", TRUE);                       // the ini lists second, then gone; the scan appends first
    PortModsAdd("gone", TRUE);
    PortModsScan();
    char host[MAX_PATH];
    const char* who = NULL;
#define MOD_CHECK(cond, ...) do { if (!(cond)) { PortLog("selftest mods: " __VA_ARGS__); fails++; } } while (0)
    MOD_CHECK(gPortModCount == 3 && !strcmp(gPortMods[2].name, "first") && gPortMods[2].enabled && gPortMods[0].present && !gPortMods[1].present,
              "the scan gave %d mods", gPortModCount);
    MOD_CHECK(PortModsFindFile("/Streams/a.sir", host, sizeof(host), &who) && !strcmp(who, "first"), "the later mod did not win (%s)", who ? who : "none");
    MOD_CHECK(PortModsFindFile("streams\\A.SIR", host, sizeof(host), &who), "a path with other case and slashes was not found");
    gPortMods[2].enabled = FALSE;
    MOD_CHECK(PortModsFindFile("Streams/a.sir", host, sizeof(host), &who) && !strcmp(who, "second"), "a mod switched off still wins");
    MOD_CHECK(!PortModsFindFile("only_first.bin", host, sizeof(host), &who), "a file of a mod switched off was found");
    gPortMods[2].enabled = TRUE;
    MOD_CHECK(PortModsFindFile("only_first.bin", host, sizeof(host), &who), "only_first.bin was not found");
    MOD_CHECK(!PortModsFindFile("Streams/none.sir", host, sizeof(host), &who) && !PortModsFindFile("Streams", host, sizeof(host), &who) &&
              !PortModsFindFile("../first/files/only_first.bin", host, sizeof(host), &who), "a file that no mod replaces was found");
    MOD_CHECK(gPortMods[2].fileCount == 2 && gPortMods[0].fileCount == 1, "the scan counted %u and %u files", gPortMods[2].fileCount, gPortMods[0].fileCount);
    MOD_CHECK(PortModsMove(2, -1) && PortModsMove(1, -1) && !PortModsMove(0, -1) && !strcmp(gPortMods[0].name, "first") &&
              PortModsFindFile("Streams/a.sir", host, sizeof(host), &who) && !strcmp(who, "second"), "moving a mod up did not change who wins");
    MOD_CHECK(!PortModsAdd("..\\outside", TRUE) && !PortModsAdd("", TRUE), "a name that is no folder name was accepted");
    // mod.ini: the description, and for a folder new to the list its priority and whether it starts on.
    {
        auto put = [&](const char* file, const char* text) {
            snprintf(path, sizeof(path), "%s\\%s", base, file);
            FILE* fp = fopen(path, "wb");
            if (fp) { fputs(text, fp); fclose(fp); } else fails++;
        };
        put("first\\mod.ini", "\xEF\xBB\xBF[mod]\r\nname = The First \r\n; priority = 9\r\ndescription=a = b\r\nauthor = me\r\nversion = 1.2\r\npriority = 5\r\nenabled = 0\r\ncategory = textures\r\ntags = red, sky\r\n");
        put("second\\mod.ini", "priority = -1\n");
        gPortModCount = 0;
        PortModsScan();
        MOD_CHECK(gPortModCount == 2 && !strcmp(gPortMods[0].name, "second") && gPortMods[0].enabled && !strcmp(gPortMods[1].name, "first") &&
                  !gPortMods[1].enabled, "priority and enabled of mod.ini were not used for new mods");
        MOD_CHECK(!strcmp(gPortMods[1].title, "The First") && !strcmp(gPortMods[1].about, "a = b") && !strcmp(gPortMods[1].author, "me") &&
                  !strcmp(gPortMods[1].version, "1.2") && gPortMods[1].priority == 5 && gPortMods[1].category == PORT_MODCAT_TEXTURES &&
                  !strcmp(gPortMods[1].tags, "red, sky") && gPortMods[0].category == PORT_MODCAT_OTHER, "mod.ini was not read ('%s', '%s')", gPortMods[1].title, gPortMods[1].about);
        gPortModCount = 0;
        PortModsAdd("first", TRUE);                  // the player's list wins over mod.ini
        PortModsScan();
        MOD_CHECK(gPortModCount == 2 && !strcmp(gPortMods[0].name, "second") && !strcmp(gPortMods[1].name, "first") && gPortMods[1].enabled,
                  "mod.ini changed what the list already had, or a new mod of a lower priority did not go in front");
        MOD_CHECK(PortModsNoteOverride("first", "/Streams/a.sir") && !PortModsNoteOverride("first", "streams\\A.SIR") &&
                  PortModsNoteOverride("second", "Streams/a.sir"), "an override was not logged once per file and mod");
        for (const char* f : {"first\\mod.ini", "second\\mod.ini"}) { snprintf(path, sizeof(path), "%s\\%s", base, f); DeleteFileA(path); }
        gPortModCount = 0;                           // the list as the moves left it, for the checks below
        PortModsAdd("first", TRUE);
        PortModsAdd("second", TRUE);
        PortModsAdd("gone", TRUE);
        PortModsScan();
    }

    // Textures: a real PNG (deflated, three row filters, a transparent colour), the writer's own output, the name rule.
    {
        static const u8 kPng[] = {0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48, 0x44, 0x52, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x03, 0x08, 0x02, 0x00, 0x00, 0x00, 0xD4, 0x54, 0x52, 0xAF, 0x00, 0x00, 0x00, 0x06, 0x74, 0x52, 0x4E, 0x53, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0xC9, 0x4B, 0xAB, 0xF5, 0x00, 0x00, 0x00, 0x2D, 0x49, 0x44, 0x41, 0x54, 0x78, 0xDA, 0x63, 0x64, 0x60, 0xF8, 0x6F, 0xC4, 0x7E, 0x03, 0x8E, 0x58, 0x44, 0xA2, 0x18, 0x44, 0xD8, 0x19, 0xE6, 0x2E, 0x0C, 0x71, 0x4B, 0x6C, 0x01, 0x32, 0x98, 0xE5, 0xDA, 0x1B, 0x94, 0x0D, 0xDF, 0xC4, 0xA7, 0x38, 0x01, 0x49, 0x20, 0x02, 0x00, 0x4B, 0xC3, 0x0E, 0x97, 0xF6, 0x97, 0x2F, 0x8C, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45, 0x4E, 0x44, 0xAE, 0x42, 0x60, 0x82};
        static const u32 kWant[15] = {0xFFFF0000u, 0xFFD70732u, 0xFFAF0E64u, 0xFF871596u, 0xFF5F1CC8u, 0xFFFF5A14u, 0xFFD76146u, 0x00030201u, 0xFF876FAAu, 0xFF5F76DCu, 0xFFFFB428u, 0xFFD7BB5Au, 0xFFAFC28Cu, 0xFF87C9BEu, 0xFF5FD0F0u};
        static const char* const kTexDirs[] = {"\\first\\textures", "\\first\\textures\\ui", "\\second\\textures"};
        static const char* const kTexFiles[] = {"first\\textures\\ui\\logo_00000000000000AB.png", "second\\textures\\x_00000000000000ab.png",
                                                "second\\textures\\own_00000000000000CD.png", "second\\textures\\noname.png"};
        for (const char* d : kTexDirs) { snprintf(path, sizeof(path), "%s%s", base, d); CreateDirectoryA(path, NULL); }
        for (int i = 0; i < 2; i++) {
            snprintf(path, sizeof(path), "%s\\%s", base, kTexFiles[i]);
            FILE* fp = fopen(path, "wb");
            if (fp) { fwrite(kPng, 1, sizeof(kPng), fp); fclose(fp); } else fails++;
        }
        u32 own[6] = {0x11223344u, 0xFF000000u, 0x00FFFFFFu, 0x80402010u, 1, 0xFFFFFFFFu};
        snprintf(path, sizeof(path), "%s\\%s", base, kTexFiles[2]);
        MOD_CHECK(PortPngWrite(path, own, 3, 2), "the PNG writer failed");
        snprintf(path, sizeof(path), "%s\\%s", base, kTexFiles[3]);
        PortPngWrite(path, own, 3, 2);
        gPortMods[0].enabled = gPortMods[1].enabled = gPortMods[2].enabled = TRUE;   // order now: first, second, gone
        PortModsRefreshTextures();
        u32 tw = 0, th = 0;
        // The RGBA picture of a replacement, as the checks below want it.
        auto wait = [](u64 hash, const char* name, const PortModImage** im) -> BOOL {
            int r = PORT_MODTEX_WAIT;
            for (int tries = 0; tries < 5000 && (r = PortModsTexture(hash, name, im)) == PORT_MODTEX_WAIT; tries++) Sleep(1);
            return r == PORT_MODTEX_READY;
        };
        auto read = [&wait](u64 hash, const char* name, u32* pw, u32* ph) -> u32* {
            const PortModImage* im;
            if (!wait(hash, name, &im)) return NULL;
            *pw = im->w; *ph = im->h;
            u32* copy = (u32*)malloc((size_t)im->w * im->h * 4);
            if (copy) memcpy(copy, im->data, (size_t)im->w * im->h * 4);
            return copy;
        };
        u32* px = read(0xABull, NULL, &tw, &th);
        MOD_CHECK(px && tw == 5 && th == 3 && !memcmp(px, kWant, sizeof(kWant)), "a deflated PNG was not read right (%ux%u)", tw, th);
        free(px);
        MOD_CHECK(sTexMods.count(0xAB) && sTexMods[0xAB] == "second", "the later mod's texture did not win");
        {
            const PortModImage* im = NULL;                   // the PNG's smaller levels come with it: 5x3, 2x1, 1x1
            MOD_CHECK(wait(0xABull, NULL, &im) && im->levels == 3 && !im->dxgi, "a PNG came without its mip levels");
        }
        px = read(0xCDull, NULL, &tw, &th);
        MOD_CHECK(px && tw == 3 && th == 2 && !memcmp(px, own, sizeof(own)), "the PNG writer's file was not read back");
        free(px);
        MOD_CHECK(gPortMods[0].textureCount == 1 && gPortMods[1].textureCount == 3 && sTexFiles.size() == 2, "the texture scan found %u and %u", gPortMods[0].textureCount, gPortMods[1].textureCount);
        // By name: noname.png has no hash, so it replaces the texture called "NoName" (any case); the name wins over the hash.
        px = read(0x1234ull, "NoName", &tw, &th);
        MOD_CHECK(px && tw == 3 && th == 2 && !memcmp(px, own, sizeof(own)), "a texture was not found by its name");
        free(px);
        MOD_CHECK(!read(0x1234ull, "Other", &tw, &th) && PortModsTexturesWanted(), "a texture was found by the wrong name");
        px = read(0xABull, "NoName", &tw, &th);
        MOD_CHECK(px && tw == 3, "the name did not win over the hash");
        free(px);
        px = read(0xABull, "Other", &tw, &th);
        MOD_CHECK(px && tw == 5, "the hash is not the fallback for a name no mod has");
        free(px);
        gPortMods[1].enabled = FALSE;
        PortModsRefreshTextures();
        MOD_CHECK(sTexMods.count(0xAB) && sTexMods[0xAB] == "first" && !read(0xCDull, NULL, &tw, &th), "a texture of a mod switched off is used");
        // DDS: an 8x4 BC1 file with two mip levels wins over the PNG of the same hash in its mod; a cut one is refused.
        {
            u8 dds[128 + 16 + 8] = {'D', 'D', 'S', ' ', 124};
            dds[12] = 4; dds[16] = 8; dds[28] = 2; dds[76] = 32; dds[80] = 4;
            memcpy(dds + 84, "DXT1", 4);
            for (int i = 128; i < (int)sizeof(dds); i++) dds[i] = (u8)i;
            static const char* const kDds[] = {"first\\textures\\logo_00000000000000AB.dds", "first\\textures\\cut.dds", "first\\textures\\logo_00000000000000AB.png"};
            for (int i = 0; i < 3; i++) {
                snprintf(path, sizeof(path), "%s\\%s", base, kDds[i]);
                if (i == 2) { PortPngWrite(path, own, 3, 2); continue; }
                FILE* fp = fopen(path, "wb");
                if (fp) { fwrite(dds, 1, i ? sizeof(dds) - 1 : sizeof(dds), fp); fclose(fp); } else fails++;
            }
            PortModsRefreshTextures();
            const PortModImage* im = NULL;
            BOOL ok = wait(0xABull, NULL, &im);
            MOD_CHECK(ok && im->dxgi == PORT_DXGI_BC1 && im->w == 8 && im->h == 4 && im->levels == 2 && !memcmp(im->data, dds + 128, 24),
                      "a DDS was not read or did not win over a PNG");
            MOD_CHECK(!wait(0x1234ull, "cut", &im), "a DDS that is cut short was accepted");
            MOD_CHECK(gPortMods[0].textureCount == 2, "a PNG and a DDS of one texture were counted as %u", gPortMods[0].textureCount);
            Sleep(100);                                      // the workers may be reading ahead
            for (const char* f : kDds) { snprintf(path, sizeof(path), "%s\\%s", base, f); DeleteFileA(path); }
            PortModsRefreshTextures();
        }
        // Dolphin names: the published XXH64 values, then a paletted texture found by its pixel and used-palette hashes.
        {
            MOD_CHECK(PortXxh64((const u8*)"", 0) == 0xEF46DB3751D8E999ull && PortXxh64((const u8*)"abc", 3) == 0x44BC2CF5AD770999ull &&
                      PortXxh64((const u8*)"Nobody inspects the spammish repetition", 39) == 0xFBCEA83C8A378BF1ull, "XXH64 is wrong");
            u8 pix[32], pal[512];
            for (int i = 0; i < 32; i++) pix[i] = (u8)(3 + i % 5);             // C8, entries 3-7
            for (int i = 0; i < 512; i++) pal[i] = (u8)(i * 7);
            char name[128];
            snprintf(name, sizeof(name), "first\\textures\\tex1_8x4_m_%016llx_%016llx_9.png", PortXxh64(pix, 32), PortXxh64(pal + 6, 10));
            snprintf(path, sizeof(path), "%s\\%s", base, name);
            PortPngWrite(path, own, 3, 2);
            PortModsRefreshTextures();
            PortModsDolphinName(0x99, pix, 32, pal, 8, 4, 9);
            u32* got = read(0x99ull, NULL, &tw, &th);
            MOD_CHECK(got && tw == 3 && th == 2, "a texture was not found by its Dolphin name");
            free(got);
            PortModsDolphinName(0x98, pix, 32, pal, 8, 8, 9);
            MOD_CHECK(!read(0x98ull, NULL, &tw, &th), "a Dolphin name matched a texture of another size");
            Sleep(100);
            DeleteFileA(path);
            PortModsRefreshTextures();
        }
        const u8 bytes[4] = {1, 2, 3, 4};
        MOD_CHECK(PortModsTextureHash(bytes, 4, NULL, 0, 8, 8, 6) != PortModsTextureHash(bytes, 4, NULL, 0, 8, 4, 6) &&
                  PortModsTextureHash(bytes, 4, bytes, 2, 8, 8, 9) != PortModsTextureHash(bytes, 4, bytes, 3, 8, 8, 9), "the texture hash ignores the size or the palette");
        Sleep(100);
        for (const char* f : kTexFiles) { snprintf(path, sizeof(path), "%s\\%s", base, f); DeleteFileA(path); }
        for (int i = 2; i >= 0; i--) { snprintf(path, sizeof(path), "%s%s", base, kTexDirs[i]); RemoveDirectoryA(path); }
    }
    // Dumping: off by default; switched on in the settings it writes each texture once into the folder.
    {
        const char* keepCli = gPortOptions.dumpTextures;
        PortSettings keepSet = gPortSettings;
        gPortOptions.dumpTextures = NULL;
        gPortSettings.dumpTextures = FALSE;
        MOD_CHECK(!PortModsDumpDir(), "textures are dumped while it is off");
        gPortSettings.dumpTextures = TRUE;
        gPortSettings.dumpDir[0] = 0;
        MOD_CHECK(PortModsDumpDir() && strstr(PortModsDumpDir(), "\\dump\\textures"), "the default dump folder is wrong");
        snprintf(gPortSettings.dumpDir, sizeof(gPortSettings.dumpDir), "%s\\dumps\\sub", base);
        const u32 one[4] = {1, 2, 3, 4};
        PortModsDumpTexture(0x11, NULL, one, 2, 2, 6);
        PortModsDumpTexture(0x11, NULL, one, 2, 2, 6);
        PortModsDumpTexture(0x12, "name", one, 2, 2, 6);
        MOD_CHECK(PortModsDumpCount() == 2 && !PortModsDumpFailed(), "%u textures were dumped, %u failed", PortModsDumpCount(), PortModsDumpFailed());
        sDumpingTo[0] = 0;                                   // as in a later run: the files are there
        PortModsDumpTexture(0x11, NULL, one, 2, 2, 6);
        MOD_CHECK(PortModsDumpCount() == 0 && PortModsDumpPresent() == 1, "a dumped file was written again");
        for (const char* file : {"dumps\\sub\\tex_2x2_f6_0000000000000011.png", "dumps\\sub\\tex_2x2_f6_name_0000000000000012.png"}) {
            snprintf(path, sizeof(path), "%s\\%s", base, file);
            MOD_CHECK(DeleteFileA(path), "%s was not written", file);
        }
        snprintf(path, sizeof(path), "%s\\dumps\\sub", base);
        RemoveDirectoryA(path);
        snprintf(path, sizeof(path), "%s\\dumps", base);
        RemoveDirectoryA(path);
        gPortOptions.dumpTextures = keepCli;
        gPortSettings = keepSet;
        sTexDumped.clear();
        sDumpingTo[0] = 0;
        sDumpWritten = sDumpThere = sDumpFailed = 0;
    }
    // Text table: a JSON file changes strings; a mistake is reported with its place and changes nothing.
    {
        const char* table[4] = {"a", "b", "c", "d"};
        char err[256];
        int n = PortModsApplyStrings("{\"format\": 1, \"strings\": {\"1\": \"B\\u00E9\\n\", \"3\": \"D\\u00E9\"}}", table, 4, err, sizeof(err));
        MOD_CHECK(n == 2 && !strcmp(table[0], "a") && !strcmp(table[1], "B\xE9\n") && !strcmp(table[3], "D\xE9"), "strings.json was not applied (%d, %s)", n, err);
        MOD_CHECK(PortModsApplyStrings("{\"strings\": {\"0\": \"x\",\n \"4\": \"y\"}}", table, 4, err, sizeof(err)) < 0 && strstr(err, "line 2") && strstr(err, "does not exist") && !strcmp(table[0], "a"),
                  "a string number out of range was accepted or not placed (%s)", err);
        MOD_CHECK(PortModsApplyStrings("{\"strings\": {\"0\": \"\\u0416\"}}", table, 4, err, sizeof(err)) < 0 && strstr(err, "U+0416"), "a character outside U+00FF was accepted (%s)", err);
        MOD_CHECK(PortModsApplyStrings("{\"strings\": {\"0\": \"x\"", table, 4, err, sizeof(err)) < 0, "a file that stops early was accepted");
        MOD_CHECK(PortModsApplyStrings("{\"strngs\": {}}", table, 4, err, sizeof(err)) < 0 && strstr(err, "unknown key"), "an unknown key was accepted (%s)", err);
        MOD_CHECK(PortModsApplyStrings("{\"strings\": {\"zero\": \"x\"}}", table, 4, err, sizeof(err)) < 0, "a string number that is no number was accepted");
        MOD_CHECK(!strcmp(table[0], "a") && !strcmp(table[2], "c"), "a broken file changed a string");
    }
#undef MOD_CHECK
    for (const char* f : kFiles) { snprintf(path, sizeof(path), "%s\\%s", base, f); DeleteFileA(path); }
    for (int i = (int)(sizeof(kDirs) / sizeof(kDirs[0])) - 1; i >= 0; i--) { snprintf(path, sizeof(path), "%s%s", base, kDirs[i]); RemoveDirectoryA(path); }
    memcpy(gPortMods, keep, sizeof(keep));
    gPortModCount = keepCount;
    strcpy(sDir, keepDir);
    gPortOptions.noMods = keepOff;
    PortModsRefreshTextures();
    if (!(PortModCategory("Gameplay/Balance") == PORT_MODCAT_GAMEPLAY && PortModCategory("balance") == PORT_MODCAT_GAMEPLAY &&
          PortModCategory("Translation") == PORT_MODCAT_TEXT && PortModCategory("UI") == PORT_MODCAT_UI && PortModCategory("Part") == PORT_MODCAT_PARTS &&
          PortModCategory("Visual") == PORT_MODCAT_TEXTURES && PortModCategory("Weird") == PORT_MODCAT_OTHER)) {
        PortLog("selftest mods: mod.ini categories are not recognised");
        fails++;
    }
    if (!fails) PortLog("selftest mods: ok (file lookup, order, moving, switched off, mod.ini, override log, PNG and DDS textures, Dolphin names, dumping, text table)");
    return fails;
}
#endif
