// PC platform layer: the launcher, the window that opens before the game when monsterlab.exe is started
// without options. The player checks the game disc, picks mods and settings, and presses Play; the choices go
// into monsterlab.ini and the game boots in the same process. [launcher] skip = 1 in monsterlab.ini (or
// --no-launcher) starts the game at once; --launcher shows it even then. Runs with options (the tests:
// --frames, --load-state, headless runs...) never show it. Drawn with Dear ImGui in a window of its own
// (PortGuiWindowRun, port_picker.cpp); the title and every icon are drawn here, no game art is used.
// --launcher-shot FILE [--launcher-tab game|mods|settings|tools|all] draws it headless into a PNG.
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#include <d3d11.h>
#include <algorithm>
#include <map>
#include <string>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "imgui_internal.h"
#include "port/port.h"
#include "port/port_modpatch.h"
#include "port/port_mods.h"
#include "port/port_stateslots.h"
#include "port/port_theme.h"

#define sBold ThBold()
#define sRegular ThRegular()


const char* PortNandRoot(BOOL* isTestFolder);   // port_nand.cpp: the save folder

// ------------------------------------------------------------------ the launcher's state
enum { TAB_GAME, TAB_MODS, TAB_SETTINGS, TAB_TOOLS, TAB_COUNT };
static const char* const kTabNames[TAB_COUNT] = {"game", "mods", "settings", "tools"};
static const char* const kTabTitles[TAB_COUNT] = {"Play", "Mods", "Settings", "Tools"};
static const int kTabIcons[TAB_COUNT] = {ICON_GAME, ICON_MODS, ICON_SETTINGS, ICON_TOOLS};
static const char* const kTabTips[TAB_COUNT] = {
    "Your game disc, your save and where the game starts.",
    "Switch mods on and off and set their order.",
    "Graphics, sound and controls.",
    "The mod tool, texture dumps, logs and folders."};
static const char* const kTabSubs[TAB_COUNT] = {
    "Check your disc, then press Play.",
    "Changes to the game that you can switch on and off. Your disc is never changed.",
    "The same settings as F1 in the game.",
    "For modders, and for when something goes wrong."};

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
    BOOL focusSearch;            // Ctrl+F: the Mods page's search box takes the keyboard
    char note[160];              // what a button just did (the mod tool is starting...)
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

// ------------------------------------------------------------------ Play tab
static void TabGame(Launcher* L) {
    ImDrawList* dl;
    BOOL ready = L->verdict == PORT_DISC_OK;
    if (!ready) {                       // first start, or the disc is gone: say what to do, in order
        ImGui::PushStyleColor(ImGuiCol_ChildBg, LCOL(24, 34, 28, 1));
        ImGui::PushStyleColor(ImGuiCol_Border, Col(kGreenD, 0.55f));
        if (BeginCard("welcome", "Welcome to the lab", ICON_MODS, Col(kGreen))) {
            Wrapped(kText, "This is the PC port of Monster Lab. It plays the game from your own Wii disc, in a window or full screen, "
                           "at your screen's resolution, with mods if you like.");
            ImGui::Spacing();
            static const char* const kSteps[3] = {
                "Choose your game disc below (once: it is remembered).",
                "Look at Mods and Settings if you want to. You can leave them as they are.",
                "Press Play."};
            for (int i = 0; i < 3; i++) {
                ImVec2 p = ImGui::GetCursorScreenPos();
                dl = ImGui::GetWindowDrawList();
                dl->AddCircleFilled(ImVec2(p.x + 11, p.y + 11), 11, Col(i == 0 ? kGreen : kPanel2));
                char n[2] = {(char)('1' + i), 0};
                dl->AddText(sBold, 15, ImVec2(p.x + 7, p.y + 2), Col(i == 0 ? kBg : kDim), n);
                ImGui::SetCursorScreenPos(ImVec2(p.x + 32, p.y + 1));
                ImGui::TextColored(i == 0 ? kText : kDim, "%s", kSteps[i]);
            }
        }
        EndCard();
        ImGui::PopStyleColor(2);
    }
    if (BeginCard("disc", "Game disc", ICON_DISC, Col(kGreen))) {
        dl = ImGui::GetWindowDrawList();
        ImVec2 p = ImGui::GetCursorScreenPos();
        BOOL ok = ready;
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
        if (ready ? IconButton("pick", ICON_DISC, "Change disc image...") : GreenButton("Choose disc image...")) Choose(L, FALSE);
        Tip("A disc image of your own copy: .iso, .wbfs or .rvz. It is only read, never changed.");
        ImGui::SameLine();
        if (IconButton("folder", ICON_FOLDER, "Use an extracted folder...")) Choose(L, TRUE);
        Tip("The folder of a disc you extracted (the one that holds sys and files).");
        if (L->verdict >= 0) {
            ImGui::SameLine();
            if (ImGui::Button("Check again")) CheckDisc(L);
            Tip("Read the disc again, for instance after you moved or replaced it.", "F5");
        }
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
        Tip("Read the savestate slots again.");
    }
    EndCard();

    if (BeginCard("startup", "Starting the game", ICON_PLAY, Col(kDim))) {
        bool skip = gPortSettings.skipLauncher != 0;
        if (ImGui::Checkbox("Skip this launcher next time", &skip)) gPortSettings.skipLauncher = skip;
        Tip("The game then starts at once when you open monsterlab.exe.");
        Wrapped(kDim, "The game then starts at once. To see the launcher again, start monsterlab.exe --launcher, or set skip = 0 under [launcher] in monsterlab.ini. "
                      "In the game, F1 opens the settings.");
    }
    EndCard();
}

// ------------------------------------------------------------------ Mods tab
// What the launcher knows of each mod folder beyond mod.ini: the files and textures it replaces (for the
// conflict warnings) and the parts it adds. Read once per scan, by folder name.
struct ModLook {
    std::vector<std::string> files;      // disc paths under files\, lower case, '/'
    std::vector<std::string> textures;   // file names under textures\, lower case, without the extension
    std::vector<std::string> partKeys;   // "<mod>:<id>" of the parts its patches add
    int  partFiles;                      // parts\*.part
    int  patchFiles;                     // patches\*.json
    int  levelFiles;                     // levels\*.json
    BOOL strings;                        // data\strings.json
    BOOL minimap;                        // minimap.json (port_modmap.cpp)
    char firstPart[MAX_PATH];            // one of them, for the mod tool
};
// The launcher runs while the C++ statics of the program are still being made (PortBoot): objects with
// constructors are made at first use.
static std::map<std::string, ModLook>& Looks(void) { static std::map<std::string, ModLook>* m = new std::map<std::string, ModLook>; return *m; }

struct Conflict { int loser, winner; int count; std::string example; BOOL texture; };
struct ModsView {
    char search[96];
    int  category;                       // -1: all
    std::vector<Conflict> conflicts;
    std::vector<int> conflictCount;      // per mod index: how many of its files another mod also has
    int  partRows;                       // rows save.modparts holds plus the new parts the enabled mods add
    int  partFiles;                      // .part files of the enabled mods
    int  enabled;
    BOOL dirty;                          // recount
    BOOL changed;                        // the list was changed: saved with the rest
};
static ModsView& Mods(void) { static ModsView* v = new ModsView(); return *v; }

static void Lower(std::string* s) { for (char& c : *s) c = c == '\\' ? '/' : (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

static void Walk(const char* dir, const char* rel, std::vector<std::string>* out, BOOL stripExt, int depth) {
    char pattern[MAX_PATH + 8];
    if (depth > 12 || (u32)snprintf(pattern, sizeof(pattern), "%s\\*", dir) >= sizeof(pattern)) return;
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!strcmp(fd.cFileName, ".") || !strcmp(fd.cFileName, "..")) continue;
        char sub[MAX_PATH], subRel[MAX_PATH];
        if ((u32)snprintf(sub, sizeof(sub), "%s\\%s", dir, fd.cFileName) >= sizeof(sub)) continue;
        snprintf(subRel, sizeof(subRel), "%s%s%s", rel, rel[0] ? "/" : "", fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { Walk(sub, stripExt ? "" : subRel, out, stripExt, depth + 1); continue; }
        std::string name = stripExt ? fd.cFileName : subRel;
        if (stripExt) {
            size_t dot = name.rfind('.');
            if (dot == std::string::npos) continue;
            std::string ext = name.substr(dot);
            Lower(&ext);
            if (ext != ".png" && ext != ".dds") continue;
            name.resize(dot);
        }
        Lower(&name);
        out->push_back(name);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

// The ids in the "parts" arrays of a patch file (enough of JSON for that: strings and brackets).
static void PartIds(const std::string& text, const char* mod, std::vector<std::string>* out) {
    size_t at = text.find("\"parts\"");
    if (at == std::string::npos) return;
    at = text.find('[', at);
    if (at == std::string::npos) return;
    int depth = 0;
    BOOL wantId = FALSE;
    for (size_t i = at; i < text.size(); i++) {
        char c = text[i];
        if (c == '"') {
            size_t end = i + 1;
            while (end < text.size() && text[end] != '"') end += text[end] == '\\' ? 2 : 1;
            std::string s = text.substr(i + 1, end - i - 1);
            i = end;
            if (wantId) { out->push_back(std::string(mod) + ":" + s); wantId = FALSE; }
            else if (depth == 2 && s == "id") {
                size_t colon = text.find_first_not_of(" \t\r\n", i + 1);
                wantId = colon != std::string::npos && text[colon] == ':';
            }
            continue;
        }
        if (c == '[' || c == '{') depth++;
        else if (c == ']' || c == '}') { if (--depth == 0) break; }
    }
}

static const ModLook& LookAt(const PortMod* m) {
    auto it = Looks().find(m->name);
    if (it != Looks().end()) return it->second;
    ModLook& l = Looks()[m->name];
    l.partFiles = l.patchFiles = l.levelFiles = 0;
    l.firstPart[0] = 0;
    char probe[MAX_PATH + 32];
    snprintf(probe, sizeof(probe), "%s\\%s\\data\\strings.json", PortModsDir(), m->name);
    l.strings = GetFileAttributesA(probe) != INVALID_FILE_ATTRIBUTES;
    snprintf(probe, sizeof(probe), "%s\\%s\\minimap.json", PortModsDir(), m->name);
    l.minimap = GetFileAttributesA(probe) != INVALID_FILE_ATTRIBUTES;
    char dir[MAX_PATH];
    if ((u32)snprintf(dir, sizeof(dir), "%s\\%s\\files", PortModsDir(), m->name) < sizeof(dir)) Walk(dir, "", &l.files, FALSE, 0);
    if ((u32)snprintf(dir, sizeof(dir), "%s\\%s\\textures", PortModsDir(), m->name) < sizeof(dir)) Walk(dir, "", &l.textures, TRUE, 0);
    char pattern[MAX_PATH + 16];
    WIN32_FIND_DATAA fd;
    snprintf(pattern, sizeof(pattern), "%s\\%s\\levels\\*.json", PortModsDir(), m->name);
    HANDLE lv = FindFirstFileA(pattern, &fd);
    if (lv != INVALID_HANDLE_VALUE) {
        do l.levelFiles++; while (FindNextFileA(lv, &fd));
        FindClose(lv);
    }
    snprintf(pattern, sizeof(pattern), "%s\\%s\\parts\\*.part", PortModsDir(), m->name);
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!l.partFiles) snprintf(l.firstPart, sizeof(l.firstPart), "%s\\%s\\parts\\%s", PortModsDir(), m->name, fd.cFileName);
            l.partFiles++;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    snprintf(pattern, sizeof(pattern), "%s\\%s\\patches\\*.json", PortModsDir(), m->name);
    h = FindFirstFileA(pattern, &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            char path[MAX_PATH + 16];
            snprintf(path, sizeof(path), "%s\\%s\\patches\\%s", PortModsDir(), m->name, fd.cFileName);
            FILE* f = fopen(path, "rb");
            if (!f) continue;
            std::string text;
            char buf[4096];
            size_t n;
            while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (4u << 20)) text.append(buf, n);
            fclose(f);
            PartIds(text, m->name, &l.partKeys);
            l.patchFiles++;
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    return l;
}

// Which enabled mods replace the same file or texture (the later one in the list wins), and how many part
// rows the saves would need.
static void Recount(void) {
    ModsView& v = Mods();
    v.dirty = FALSE;
    v.conflicts.clear();
    v.conflictCount.assign(gPortModCount, 0);
    v.enabled = v.partFiles = 0;
    std::map<std::string, int> fileOwner, texOwner;   // the winner so far
    std::map<std::pair<int, int>, size_t> pairAt;
    auto note = [&](std::map<std::string, int>& owner, const std::string& key, int i, BOOL texture) {
        auto it = owner.find(key);
        if (it == owner.end()) { owner[key] = i; return; }
        int loser = it->second;
        it->second = i;
        v.conflictCount[loser]++;
        v.conflictCount[i]++;
        auto pa = pairAt.find(std::make_pair(loser, i));
        if (pa == pairAt.end()) {
            pairAt[std::make_pair(loser, i)] = v.conflicts.size();
            v.conflicts.push_back(Conflict{loser, i, 1, key, texture});
        } else v.conflicts[pa->second].count++;
    };
    std::vector<std::string> keys;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->present) continue;
        const ModLook& l = LookAt(m);
        if (!m->enabled) continue;
        v.enabled++;
        v.partFiles += l.partFiles;
        for (const std::string& f : l.files) note(fileOwner, f, i, FALSE);
        for (const std::string& t : l.textures) note(texOwner, t, i, TRUE);
        for (const std::string& k : l.partKeys) keys.push_back(k);
    }
    // save.modparts: rows given out for good; a part it does not name yet takes a new one.
    std::vector<std::string> taken;
    char path[MAX_PATH + 32];
    snprintf(path, sizeof(path), "%s\\save.modparts", PortSaveDir());
    if (FILE* f = fopen(path, "r")) {
        char line[512];
        while (fgets(line, sizeof(line), f)) {
            int row, copy, n = 0;
            if (sscanf(line, "%d|%d|%n", &row, &copy, &n) < 2 || !n) continue;
            std::string k = line + n;
            while (!k.empty() && (u8)k.back() <= ' ') k.pop_back();
            taken.push_back(k);
        }
        fclose(f);
    }
    v.partRows = (int)taken.size();
    for (const std::string& k : keys)
        if (std::find(taken.begin(), taken.end(), k) == taken.end()) v.partRows++;
}

static const char* ModTitle(const PortMod* m) { return m->title[0] ? m->title : m->name; }

// Explorer on a folder (made first when it is not there).
static void OpenFolder(const char* path) {
    CreateDirectoryA(path, NULL);
    ShellExecuteA(NULL, "open", path, NULL, NULL, SW_SHOWNORMAL);
}

// The mod tool (ml_modtool.exe next to the game; else this exe with --modtool), on the chosen disc, optionally
// opening one file. A process of its own: the launcher stays.
static BOOL StartModTool(const Launcher* L, const char* open) {
    char exe[MAX_PATH], tool[MAX_PATH + 32];
    DWORD n = GetModuleFileNameA(NULL, exe, MAX_PATH);
    if (!n || n >= MAX_PATH) return FALSE;
    char* slash = strrchr(exe, '\\');
    snprintf(tool, sizeof(tool), "%.*s\\ml_modtool.exe", slash ? (int)(slash - exe) : 0, exe);
    BOOL own = GetFileAttributesA(tool) == INVALID_FILE_ATTRIBUTES;
    std::string line = "\"";
    line += own ? exe : tool;
    line += "\"";
    if (own) line += " --modtool";
    if (L->verdict == PORT_DISC_OK) { line += " --iso \""; line += L->path; line += "\""; }
    if (open && open[0]) { line += " --modtool-open \""; line += open; line += "\""; }
    STARTUPINFOA si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};
    if (!CreateProcessA(own ? exe : tool, &line[0], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) return FALSE;
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return TRUE;
}

// An on/off switch: a pill with a knob, green when on.
static BOOL Toggle(const char* id, BOOL* on) {
    ImVec2 p = ImGui::GetCursorScreenPos();
    const f32 w = 40, h = 22;
    BOOL clicked = ImGui::InvisibleButton(id, ImVec2(w, h));
    if (clicked) *on = !*on;
    BOOL hov = ImGui::IsItemHovered();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(p, ImVec2(p.x + w, p.y + h), Col(*on ? (hov ? kGreen : kGreenD) : (hov ? LCOL(70, 84, 92, 1) : LCOL(52, 64, 72, 1))), h * 0.5f);
    dl->AddCircleFilled(ImVec2(*on ? p.x + w - h * 0.5f : p.x + h * 0.5f, p.y + h * 0.5f), h * 0.5f - 3, Col(*on ? kBg : kText));
    return clicked;
}

static ImVec4 CategoryColour(int c) {
    static const ImVec4 k[PORT_MODCAT_COUNT] = {
        LCOL(142, 224, 74, 1), LCOL(240, 120, 170, 1), LCOL(110, 190, 120, 1), LCOL(224, 160, 69, 1), LCOL(110, 170, 250, 1),
        LCOL(160, 140, 255, 1), LCOL(240, 210, 100, 1), LCOL(232, 96, 74, 1), LCOL(150, 170, 180, 1), LCOL(138, 154, 147, 1)};
    return k[c >= 0 && c < PORT_MODCAT_COUNT ? c : PORT_MODCAT_OTHER];
}
static const int kCategoryIcons[PORT_MODCAT_COUNT] = {ICON_PARTS, ICON_TEXTURES, ICON_LEVELS, ICON_GAMEPLAY, ICON_AUDIO, ICON_UI, ICON_TEXT, ICON_FIXES, ICON_TOOL, ICON_OTHER};

static void CategoryBadge(ImDrawList* dl, ImVec2 p, f32 size, int cat) {
    ImVec4 c = CategoryColour(cat);
    dl->AddRectFilled(p, ImVec2(p.x + size, p.y + size), Col(c, 0.16f), 8);
    dl->AddRect(p, ImVec2(p.x + size, p.y + size), Col(c, 0.45f), 8);
    DrawIcon(dl, kCategoryIcons[cat >= 0 && cat < PORT_MODCAT_COUNT ? cat : PORT_MODCAT_OTHER], ImVec2(p.x + size * 0.5f, p.y + size * 0.5f), size * 0.5f, Col(c));
}

static BOOL Matches(const PortMod* m, const char* search) {
    if (!search[0]) return TRUE;
    std::string hay = std::string(m->name) + " " + m->title + " " + m->about + " " + m->author + " " + m->tags + " " + kPortModCategoryNames[m->category];
    std::string needle = search;
    Lower(&hay);
    Lower(&needle);
    return hay.find(needle) != std::string::npos;
}

static void MoveMod(int from, int to) {
    while (from < to && PortModsMove(from, 1)) from++;
    while (from > to && PortModsMove(from, -1)) from--;
    Mods().dirty = Mods().changed = TRUE;
}

static void Rescan(void) { Looks().clear(); PortModsScan(); Mods().dirty = TRUE; }

static void TabMods(Launcher* L) {
    ModsView& v = Mods();
    if (v.dirty) Recount();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    // ---- tool bar
    ImGui::SetNextItemWidth(260);
    if (L->focusSearch) { ImGui::SetKeyboardFocusHere(); L->focusSearch = FALSE; }
    ImGui::InputTextWithHint("##search", "Search mods, tags, authors", v.search, sizeof(v.search));
    Tip("Shows only the mods whose name, description, author or tags hold these letters.", "Ctrl+F");
    ImGui::SameLine();
    ImGui::SetNextItemWidth(210);
    if (ImGui::BeginCombo("##cat", v.category < 0 ? "All categories" : kPortModCategoryNames[v.category])) {
        if (ImGui::Selectable("All categories", v.category < 0)) v.category = -1;
        for (int c = 0; c < PORT_MODCAT_COUNT; c++) {
            ImGui::PushID(c);
            ImVec2 p = ImGui::GetCursorScreenPos();
            if (ImGui::Selectable("##c", v.category == c, 0, ImVec2(0, 22))) v.category = c;
            DrawIcon(ImGui::GetWindowDrawList(), kCategoryIcons[c], ImVec2(p.x + 10, p.y + 11), 15, Col(CategoryColour(c)));
            ImGui::GetWindowDrawList()->AddText(ImVec2(p.x + 26, p.y + 1), Col(kText), kPortModCategoryNames[c]);
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (IconButton("modsdir", ICON_FOLDER, "Mods folder")) OpenFolder(PortModsDir());
    Tip("Opens the mods folder. To install a mod, put its folder in there and press Look again.");
    ImGui::SameLine();
    if (ImGui::Button("Look again")) Rescan();
    Tip("Read the mods folder again.", "F5");
    ImGui::SameLine();
    ImGui::BeginDisabled(L->verdict != PORT_DISC_OK);
    if (IconButton("newmod", ICON_PLUS, "Make a mod", NULL, Col(kGreen))) StartModTool(L, "start");
    ImGui::EndDisabled();
    Tip(L->verdict == PORT_DISC_OK ? "Opens the mod tool, where you make a new mod and edit parts, tables, text and levels."
                                   : "The mod tool reads your disc: choose it on the Play page first.", "Ctrl+M");
    ImGui::PushTextWrapPos(0.0f);
    if (gPortModCount)
        ImGui::TextDisabled("%d mod%s, %d on. Drag a mod to change the load order: a mod lower in the list wins where two change the same thing.",
                            gPortModCount, gPortModCount == 1 ? "" : "s", v.enabled);
    ImGui::PopTextWrapPos();
    ImGui::Spacing();

    // ---- warnings
    const int room = PORT_MAX_PART_ROWS - PORT_VANILLA_PARTS;
    BOOL warnParts = v.partRows > room, warnFiles = v.partFiles > 8;
    if (!v.conflicts.empty() || warnParts || warnFiles) {
        ImGui::PushStyleColor(ImGuiCol_ChildBg, LCOL(40, 32, 20, 1));
        ImGui::PushStyleColor(ImGuiCol_Border, LCOL(110, 80, 36, 1));
        if (BeginCard("warn", "Check these", ICON_WARN, Col(kCopper))) {
            int shown = 0;
            for (const Conflict& c : v.conflicts) {
                if (shown++ == 6) { ImGui::TextDisabled("... and %d more pairs.", (int)v.conflicts.size() - 6); break; }
                char line[512];
                snprintf(line, sizeof(line), "%s and %s both replace %s%s%s (%s wins: it is lower in the list).",
                         ModTitle(&gPortMods[c.loser]), ModTitle(&gPortMods[c.winner]), c.count > 1 ? "" : (c.texture ? "the texture " : ""),
                         c.count > 1 ? "" : c.example.c_str(), c.count > 1 ? (c.texture ? "the same textures" : "the same files") : "",
                         ModTitle(&gPortMods[c.winner]));
                if (c.count > 1) {
                    char more[96];
                    snprintf(more, sizeof(more), " %d of them, e.g. %s", c.count, c.example.c_str());
                    std::string s = line;
                    size_t at = s.find(" (");
                    s.insert(at, more);
                    snprintf(line, sizeof(line), "%s", s.c_str());
                }
                Wrapped(kText, line);
            }
            if (warnParts) {
                char line[256];
                snprintf(line, sizeof(line), "The mods on add parts that need %d part numbers, but a save has room for %d (rows %d-%d, the 254-part limit). "
                         "Parts past the limit are not added. Switch off a part mod you do not use.", v.partRows, room, PORT_VANILLA_PARTS, PORT_MAX_PART_ROWS - 1);
                Wrapped(kText, line);
            }
            if (warnFiles) {
                char line[200];
                snprintf(line, sizeof(line), "The mods on have %d part models (.part files); only the first 8 in load order are used.", v.partFiles);
                Wrapped(kText, line);
            }
        }
        EndCard();
        ImGui::PopStyleColor(2);
    }

    if (gPortOptions.noMods) Wrapped(kCopper, "Started with --no-mods: the list is kept, but no mod is used in this run.");
    if (!gPortModCount) {
        ImGui::BeginChild("nomods", ImVec2(0, 300), ImGuiChildFlags_Borders);
        EmptyState(ICON_MODS, "No mods yet",
                   "A mod is a folder in the mods folder. Put one there and press Look again, or press Make a mod "
                   "to build your own in the mod tool. Mods never change your disc.");
        ImGui::EndChild();
        return;
    }

    // ---- the list
    int dragFrom = -1, dropAt = -1;
    for (int i = 0; i < gPortModCount; i++) {
        PortMod* m = &gPortMods[i];
        if (v.category >= 0 && m->category != v.category) continue;
        if (!Matches(m, v.search)) continue;
        const ModLook& l = LookAt(m);
        ImGui::PushID(i);
        f32 w = ImGui::GetContentRegionAvail().x;
        ImVec2 p = ImGui::GetCursorScreenPos();
        // the row's height: title line, the description wrapped beside the buttons, the counts line
        f32 textW = w - 16 - 22 - 52 - 56 - 190;
        f32 descH = m->about[0] ? ImGui::CalcTextSize(m->about, NULL, false, textW).y : 0;
        f32 rowH = 100 + (descH ? descH + 6 : 0);
        // background: the drag handle and the drop target
        ImGui::SetNextItemAllowOverlap();
        ImGui::InvisibleButton("row", ImVec2(w, rowH));
        BOOL hov = ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenOverlappedByItem);
        if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceNoPreviewTooltip)) {
            ImGui::SetDragDropPayload("ML_MOD", &i, sizeof(int));
            ImGui::EndDragDropSource();
        }
        BOOL dragging = ImGui::GetDragDropPayload() && ImGui::GetDragDropPayload()->IsDataType("ML_MOD");
        BOOL beingDragged = dragging && *(const int*)ImGui::GetDragDropPayload()->Data == i;
        if (ImGui::BeginDragDropTarget()) {
            BOOL below = ImGui::GetIO().MousePos.y > p.y + rowH * 0.5f;
            if (const ImGuiPayload* pl = ImGui::AcceptDragDropPayload("ML_MOD", ImGuiDragDropFlags_AcceptBeforeDelivery | ImGuiDragDropFlags_AcceptNoDrawDefaultRect)) {
                f32 ly = below ? p.y + rowH + 5 : p.y - 5;
                dl->AddLine(ImVec2(p.x + 6, ly), ImVec2(p.x + w - 6, ly), Col(kGreen), 3);
                dl->AddCircleFilled(ImVec2(p.x + 6, ly), 5, Col(kGreen));
                if (pl->IsDelivery()) { dragFrom = *(const int*)pl->Data; dropAt = below ? i + 1 : i; }
            }
            ImGui::EndDragDropTarget();
        }
        BOOL on = m->enabled && m->present;
        dl->AddRectFilled(p, ImVec2(p.x + w, p.y + rowH), Col(beingDragged ? LCOL(30, 42, 34, 1) : hov ? kPanel2 : kPanel), 8);
        dl->AddRect(p, ImVec2(p.x + w, p.y + rowH), Col(beingDragged ? kGreen : kBorder), 8);
        if (on) dl->AddRectFilled(ImVec2(p.x, p.y + 10), ImVec2(p.x + 3, p.y + rowH - 10), Col(kGreen), 2);
        // load order number and the grip
        char num[8];
        snprintf(num, sizeof(num), "%d", i + 1);
        dl->AddText(sBold, 13, ImVec2(p.x + 14, p.y + 12), Col(kDim), num);
        DrawIcon(dl, ICON_GRIP, ImVec2(p.x + 20, p.y + rowH * 0.5f + 6), 16, Col(hov ? kText : kDim, 0.8f));
        if (hov && !dragging) ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
        // the switch
        ImGui::SetCursorScreenPos(ImVec2(p.x + 38, p.y + 16));
        BOOL en = m->enabled;
        ImGui::BeginDisabled(!m->present);
        if (Toggle("on", &en)) { m->enabled = en; v.dirty = v.changed = TRUE; }
        Tip(m->present ? "On: the game uses this mod. Drag the row to change the load order." : "Its folder is gone from the mods folder.");
        ImGui::EndDisabled();
        // category
        CategoryBadge(dl, ImVec2(p.x + 92, p.y + 14), 40, m->category);
        // title, version, author, tags
        f32 tx = p.x + 148, ty = p.y + 14;
        dl->AddText(sBold, 18, ImVec2(tx, ty), Col(on ? kText : kDim), ModTitle(m));
        f32 x = tx + sBold->CalcTextSizeA(18, FLT_MAX, 0, ModTitle(m)).x + 10;
        char by[96] = "";
        if (m->version[0] || m->author[0]) snprintf(by, sizeof(by), "%s%s%s%s", m->version[0] ? "v" : "", m->version, m->version[0] && m->author[0] ? "  " : "", m->author[0] ? "by " : "");
        if (m->author[0]) strncat(by, m->author, sizeof(by) - strlen(by) - 1);
        if (by[0]) { dl->AddText(ImVec2(x, ty + 2), Col(kDim), by); x += ImGui::CalcTextSize(by).x + 12; }
        x = tx;
        f32 py = ty + 26;
        x += Pill(dl, ImVec2(x, py), kPortModCategoryNames[m->category], CategoryColour(m->category)) + 6;
        if (m->tags[0]) {
            char tags[sizeof(m->tags)];
            snprintf(tags, sizeof(tags), "%s", m->tags);
            for (char* t = strtok(tags, ","); t; t = strtok(NULL, ",")) {
                while (*t == ' ') t++;
                char* e = t + strlen(t);
                while (e > t && e[-1] == ' ') *--e = 0;
                if (*t && x < tx + textW - 60) x += Pill(dl, ImVec2(x, py), t, kDim) + 6;
            }
        }
        if (!m->present) x += Pill(dl, ImVec2(x, py), "folder not found", kRed) + 6;
        if (v.conflictCount.size() > (size_t)i && v.conflictCount[i] && on) x += Pill(dl, ImVec2(x, py), "conflict", kCopper) + 6;
        f32 cy = py + 26;
        if (m->about[0]) {
            ImGui::SetCursorScreenPos(ImVec2(tx, cy));
            ImGui::PushTextWrapPos(tx - ImGui::GetWindowPos().x + textW);
            ImGui::PushStyleColor(ImGuiCol_Text, on ? LCOL(200, 210, 204, 1) : kDim);
            ImGui::TextUnformatted(m->about);
            ImGui::PopStyleColor();
            ImGui::PopTextWrapPos();
            cy += descH + 6;
        }
        char counts[160];
        int n = 0;
        counts[0] = 0;
        auto add = [&](u32 c, const char* one, const char* many) {
            if (!c) return;
            n += snprintf(counts + n, sizeof(counts) - n, "%s%u %s", n ? "  \xC2\xB7  " : "", c, c == 1 ? one : many);
        };
        add((u32)l.files.size(), "file", "files");
        add((u32)l.textures.size(), "texture", "textures");
        add((u32)l.partKeys.size(), "new part", "new parts");
        add((u32)l.partFiles, "part model", "part models");
        add((u32)l.patchFiles, "data patch", "data patches");
        add((u32)l.levelFiles, "changed level", "changed levels");
        if (l.strings) n += snprintf(counts + n, sizeof(counts) - n, "%stext changes", n ? "  \xC2\xB7  " : "");
        if (l.minimap) n += snprintf(counts + n, sizeof(counts) - n, "%sa minimap", n ? "  \xC2\xB7  " : "");
        if (!n) snprintf(counts, sizeof(counts), "%s", m->present ? "Nothing in it the game uses yet" : "-");
        dl->AddText(sRegular, 14, ImVec2(tx, cy), Col(kDim), counts);
        // buttons on the right
        ImGui::SetCursorScreenPos(ImVec2(p.x + w - 180, p.y + 16));
        ImGui::BeginDisabled(!m->present);
        if (ImGui::Button("Mod tool", ImVec2(82, 0))) StartModTool(L, l.firstPart[0] ? l.firstPart : "start");
        Tip(l.firstPart[0] ? "Open its part model in the mod tool." : "Open the mod tool on your disc.");
        ImGui::SameLine(0, 6);
        if (ImGui::Button("Folder", ImVec2(76, 0))) {
            char dir[MAX_PATH + 72];
            snprintf(dir, sizeof(dir), "%s\\%s", PortModsDir(), m->name);
            OpenFolder(dir);
        }
        Tip("Open this mod's folder.");
        ImGui::EndDisabled();
        ImGui::SetCursorScreenPos(ImVec2(p.x, p.y + rowH + 8));
        ImGui::Dummy(ImVec2(w, 0));
        ImGui::PopID();
    }
    if (dragFrom >= 0 && dropAt >= 0) MoveMod(dragFrom, dropAt > dragFrom ? dropAt - 1 : dropAt);
}

// ------------------------------------------------------------------ Settings tab
// The settings screen's own pages (port_settings_gui.cpp): the same code as F1 in the game.
static void TabSettings(Launcher*) {
    if (BeginCard("settings", NULL, 0, 0)) {
        if (ImGui::BeginTabBar("pages")) {
            static const struct { const char* name; int page; } kPages[] = {
                {"Graphics", PORT_GUI_PAGE_DISPLAY}, {"Audio", PORT_GUI_PAGE_AUDIO}, {"Controls", PORT_GUI_PAGE_CONTROLS}};
            for (const auto& pg : kPages) {
                if (!ImGui::BeginTabItem(pg.name)) continue;
                ImGui::Spacing();
                if (pg.page == PORT_GUI_PAGE_CONTROLS) {
                    ImGui::BeginChild("controls", ImVec2(0, 430));
                    PortGuiEmbedPage(pg.page);
                    ImGui::EndChild();
                } else PortGuiEmbedPage(pg.page);
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    EndCard();
}

// ------------------------------------------------------------------ Tools tab
static void ExeDir(char* out, u32 n) {
    DWORD len = GetModuleFileNameA(NULL, out, n);
    char* slash = len && len < n ? strrchr(out, '\\') : NULL;
    if (slash) *slash = 0;
    else snprintf(out, n, ".");
}

static void LogPath(char* out, u32 n, const char* name) {
    char dir[MAX_PATH];
    ExeDir(dir, sizeof(dir));
    snprintf(out, n, "%s\\logs%s%s", dir, name ? "\\" : "", name ? name : "");
}

static void FolderButton(const char* label, const char* path) {
    if (IconButton(label, ICON_FOLDER, label)) OpenFolder(path);
    Tip(path);
}

static void TabTools(Launcher* L) {
    char* note = L->note;
    if (BeginCard("modtool", "Mod tool", ICON_TOOL, Col(kGreen))) {
        Wrapped(kDim, "Look inside your disc: files, tables, text, textures, models and parts. Export what you need and make mods from it "
                      "(docs/concepts/mod-tools.md). It opens in a window of its own; the launcher stays.");
        ImGui::Spacing();
        ImGui::BeginDisabled(L->verdict != PORT_DISC_OK);
        if (GreenButton("Open the mod tool")) snprintf(note, sizeof(L->note), "%s", StartModTool(L, "start") ? "The mod tool is starting..." : "The mod tool could not be started.");
        ImGui::EndDisabled();
        Tip("Make mods: new parts, changed stats and text, moved things in levels, your own textures.", "Ctrl+M");
        if (L->verdict != PORT_DISC_OK) { ImGui::SameLine(); ImGui::TextColored(kCopper, "Choose your game disc first (Play)."); }
        else if (note[0]) { ImGui::SameLine(); ImGui::TextDisabled("%s", note); }
    }
    EndCard();

    if (BeginCard("dump", "Texture dump", ICON_TEXTURES, Col(CategoryColour(PORT_MODCAT_TEXTURES)))) {
        PortGuiEmbedPage(PORT_GUI_PAGE_DUMP);
        ImGui::Spacing();
        FolderButton("Open texture dump folder", PortModsDumpFolder());
        ImGui::SameLine();
        ImGui::TextDisabled("A texture pack replaces them by the same names (docs/modding.md).");
    }
    EndCard();

    if (BeginCard("logs", "Logs", ICON_TEXT, Col(kViolet))) {
        char log[MAX_PATH + 32], dir[MAX_PATH + 16];
        LogPath(log, sizeof(log), "monsterlab.log");
        LogPath(dir, sizeof(dir), NULL);
        WIN32_FILE_ATTRIBUTE_DATA d;
        BOOL there = GetFileAttributesExA(log, GetFileExInfoStandard, &d);
        Wrapped(kDim, "A game started from here writes what it does to logs\\monsterlab.log next to the game (the run before to monsterlab.prev.log). "
                      "Add it when you report a problem.");
        ImGui::Spacing();
        ImGui::BeginDisabled(!there);
        if (ImGui::Button("Open the last log")) ShellExecuteA(NULL, "open", log, NULL, NULL, SW_SHOWNORMAL);
        ImGui::EndDisabled();
        ImGui::SameLine();
        FolderButton("Open logs folder", dir);
        if (there) {
            FILETIME local;
            SYSTEMTIME st;
            FileTimeToLocalFileTime(&d.ftLastWriteTime, &local);
            FileTimeToSystemTime(&local, &st);
            ImGui::SameLine();
            ImGui::TextDisabled("last written %04u-%02u-%02u %02u:%02u, %lu KB", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, d.nFileSizeLow / 1024);
        }
    }
    EndCard();

    if (BeginCard("folders", "Folders", ICON_FOLDER, Col(kDim))) {
        char game[MAX_PATH], states[MAX_PATH + 40];
        ExeDir(game, sizeof(game));
        PortStateSlotPath(1, states, sizeof(states));
        if (char* slash = strrchr(states, '\\')) *slash = 0;
        FolderButton("Game", game);
        ImGui::SameLine();
        FolderButton("Saves", L->saveDir);
        ImGui::SameLine();
        FolderButton("Savestates", states);
        ImGui::SameLine();
        FolderButton("Mods", PortModsDir());
        ImGui::SameLine();
        if (ImGui::Button("monsterlab.ini")) {
            if (GetFileAttributesA(PortSettingsPath()) == INVALID_FILE_ATTRIBUTES) PortSettingsSave(PortSettingsPath(), &gPortSettings);
            ShellExecuteA(NULL, "open", "notepad.exe", PortSettingsPath(), NULL, SW_SHOWNORMAL);
        }
        Tip("Every setting and the list of mods, as text. Opens in Notepad.");
    }
    EndCard();
}

// The game's log goes to logs\monsterlab.log (the one before is kept as monsterlab.prev.log): a player who
// started from the launcher has no console to read it in.
void PortLauncherLog(void) {
    char dir[MAX_PATH + 16], log[MAX_PATH + 32], prev[MAX_PATH + 32];
    LogPath(dir, sizeof(dir), NULL);
    LogPath(log, sizeof(log), "monsterlab.log");
    LogPath(prev, sizeof(prev), "monsterlab.prev.log");
    CreateDirectoryA(dir, NULL);
    MoveFileExA(log, prev, MOVEFILE_REPLACE_EXISTING);
    fprintf(stderr, "[port] the log goes to %s\n", log);
    fflush(stderr);
    if (!freopen(log, "w", stderr)) return;
    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(stderr, "[port] Monster Lab PC port, started from the launcher %04u-%02u-%02u %02u:%02u:%02u\n", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    fflush(stderr);
}

// ------------------------------------------------------------------ the frame
static void TabBody(Launcher* L, int tab) {
    switch (tab) {
    case TAB_GAME: TabGame(L); break;
    case TAB_MODS: TabMods(L); break;
    case TAB_SETTINGS: TabSettings(L); break;
    case TAB_TOOLS: TabTools(L); break;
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
    ThBackdrop(dl, ImVec2(side, 0), ImVec2(w, h));

    // ---- keys: Ctrl+1..4 the pages, Enter plays, F5 looks again, Ctrl+F searches the mods, Ctrl+M the mod tool
    BOOL ready = L->verdict == PORT_DISC_OK;
    if (!ImGui::IsPopupOpen("", ImGuiPopupFlags_AnyPopupId)) {
        ImGuiIO& io = ImGui::GetIO();
        static const ImGuiKey kDigits[TAB_COUNT] = {ImGuiKey_1, ImGuiKey_2, ImGuiKey_3, ImGuiKey_4};
        for (int t = 0; t < TAB_COUNT; t++) if (io.KeyCtrl && ImGui::IsKeyPressed(kDigits[t], false)) L->tab = t;
        if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false)) { L->tab = TAB_MODS; L->focusSearch = TRUE; }
        if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_M, false) && ready)
            snprintf(L->note, sizeof(L->note), "%s", StartModTool(L, "start") ? "The mod tool is starting..." : "The mod tool could not be started.");
        if (ImGui::IsKeyPressed(ImGuiKey_F5, false)) { CheckDisc(L); ReadSlots(L); Rescan(); }
        if (!io.WantTextInput && !ImGui::IsAnyItemActive() && !ImGui::IsAnyItemFocused() && ready &&
            (ImGui::IsKeyPressed(ImGuiKey_Enter, false) || ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false))) L->play = TRUE;
    }

    // ---- the side bar: title, the pages, Play
    dl->AddRectFilled(ImVec2(0, 0), ImVec2(side, h), Col(kSide));
    dl->AddLine(ImVec2(side - 1, 0), ImVec2(side - 1, h), Col(kBorder));
    DrawLogo(dl, ImVec2(22, 26), L->time, "P C   P O R T");
    f32 y = 128;
    for (int t = 0; t < TAB_COUNT; t++) {
        ImGui::SetCursorScreenPos(ImVec2(12, y));
        ImGui::PushID(t);
        if (ImGui::InvisibleButton("tab", ImVec2(side - 24, 44))) L->tab = t;
        BOOL hov = ImGui::IsItemHovered(), sel = L->tab == t;
        { char keys[8]; snprintf(keys, sizeof(keys), "Ctrl+%d", t + 1); Tip(kTabTips[t], keys); }
        ImGui::PopID();
        if (sel || hov) dl->AddRectFilled(ImVec2(12, y), ImVec2(side - 12, y + 44), Col(sel ? LCOL(30, 42, 34, 1) : kPanel), 8);
        if (sel) dl->AddRectFilled(ImVec2(12, y + 10), ImVec2(16, y + 34), Col(kGreen), 2);
        DrawIcon(dl, kTabIcons[t], ImVec2(42, y + 22), 20, Col(sel ? kGreen : kDim));
        dl->AddText(sBold, 17, ImVec2(64, y + 12), Col(sel ? kText : kDim), kTabTitles[t]);
        y += 50;
    }
    // Play: big, green, always there.
    f32 by = h - 132;
    ImGui::SetCursorScreenPos(ImVec2(20, by));
    ImGui::BeginDisabled(!ready);
    ImGui::PushFont(sBold, 22);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10);
    if (GreenButton("##play", ImVec2(side - 40, 58))) L->play = TRUE;
    BOOL playHov = ImGui::IsItemHovered();
    Tip(L->slot ? "Starts the game right where that savestate was made." : "Starts the game. Your choices here are saved first.", "Enter");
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
    Tip("Closes the launcher without starting the game. Your choices are saved.");
    ImGui::SameLine();
    ImGui::TextDisabled("  In the game: F1 settings");

    // ---- the page
    const f32 pad = 36;
    ImGui::SetCursorScreenPos(ImVec2(side + pad, 26));
    ImGui::PushFont(sBold, 28);
    ImGui::TextUnformatted(kTabTitles[L->tab]);
    ImGui::PopFont();
    ImGui::SetCursorScreenPos(ImVec2(side + pad, 60));
    ImGui::TextDisabled("%s", kTabSubs[L->tab]);
    ImGui::SetCursorScreenPos(ImVec2(side + pad, 92));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::BeginChild("page", ImVec2(w - side - pad * 1.5f, h - 92 - 18), ImGuiChildFlags_None);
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
    ThFonts(17.0f);
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    ThApply(true);
    PortGuiEmbedBegin(PortGuiWindowHandle());       // the settings pages edit a copy of the settings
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
    Mods() = ModsView();
    Mods().category = -1;
    Mods().dirty = TRUE;
    Looks().clear();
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
    if (!tab) tab = getenv("MONSTERLAB_LAUNCHER_TAB");       // the mod tool's "Show in the launcher": the page it opens on
    for (int t = 0; tab && t < TAB_COUNT; t++) if (!_stricmp(tab, kTabNames[t])) L.tab = t;
    BOOL ran = RunOnce(&L, NULL);
    if (ran) PortGuiEmbedEnd();                             // the settings chosen; kept when the launcher is closed too
    if (Mods().changed) PortModsRefreshTextures();          // the game uses the list as it is now
    BOOL play = ran && L.play && L.verdict == PORT_DISC_OK;
    if (play) snprintf(gPortSettings.gamePath, sizeof(gPortSettings.gamePath), "%s", L.path);
    if (ran && !PortSettingsSave(PortSettingsPath(), &gPortSettings)) fprintf(stderr, "[port] cannot write %s\n", PortSettingsPath());
    if (!play) return FALSE;
    if (out) {
        snprintf(out->path, sizeof(out->path), "%s", L.path);
        out->stateSlot = L.slot;
    }
    return TRUE;
}
#endif
