// PC port: the mod tool's part editor (docs/concepts/mod-tools.md). Lists the parts the mods add (the "parts" of
// mods/<mod>/patches/*.json, port_modpatch.cpp) and the game's own, and edits every column of a part's row and of its
// attacks' rows, its names and its icons. A mod part is saved back into its patch file (what else the file holds is
// kept); changes to a game part go into the picked mod: patches/part_edits.json, data/strings.json, textures/.
// Values a patch does not set are shown from the player's own disc; the editor only writes inside the mods folder.
#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>
#include <ctype.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <utility>
#include <vector>

#include "imgui.h"
#include "game/part.h"
#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modpatch.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"
#include "port/port_theme.h"
#include "port/sir_loader.h"

#pragma comment(lib, "comdlg32.lib")

namespace {

// ---------------------------------------------------------------- JSON that keeps everything

struct Json {
    char kind = 'n';                 // 'o' object, 'a' array, 's' string, 'v' number / true / false / null
    std::string text;                // a string's bytes, or a value as written
    std::vector<std::pair<std::string, Json>> obj;
    std::vector<Json> arr;

    Json* Get(const char* key) {
        for (auto& m : obj) if (m.first == key) return &m.second;
        return NULL;
    }
    Json& Put(const char* key, char as) {
        if (Json* j = Get(key)) return *j;
        obj.push_back(std::make_pair(std::string(key), Json()));
        obj.back().second.kind = as;
        return obj.back().second;
    }
    void Erase(const char* key) {
        for (size_t i = 0; i < obj.size(); i++)
            if (obj[i].first == key) { obj.erase(obj.begin() + i); return; }
    }
    std::string StrOf(const char* key) { Json* j = Get(key); return j ? j->text : std::string(); }
    long IntOf(const char* key, long otherwise) {
        Json* j = Get(key);
        return j && !j->text.empty() ? strtol(j->text.c_str(), NULL, 0) : otherwise;
    }
    void SetStr(const char* key, const std::string& v) { Json& j = Put(key, 's'); j.kind = 's'; j.text = v; }
    void SetInt(const char* key, long v) { Json& j = Put(key, 'v'); j.kind = 'v'; j.text = std::to_string(v); }
};

bool Parse(Reader& r, Json* out, int depth) {
    r.Space();
    if (depth > 12) { r.Fail("nested too deeply"); return false; }
    if (r.Eat('{')) {
        out->kind = 'o';
        if (r.Eat('}')) return true;
        do {
            std::pair<std::string, Json> m;
            if (!r.Str(&m.first) || !r.Expect(':') || !Parse(r, &m.second, depth + 1)) return false;
            out->obj.push_back(std::move(m));
        } while (r.Eat(','));
        return r.Expect('}');
    }
    if (r.Eat('[')) {
        out->kind = 'a';
        if (r.Eat(']')) return true;
        do {
            out->arr.push_back(Json());
            if (!Parse(r, &out->arr.back(), depth + 1)) return false;
        } while (r.Eat(','));
        return r.Expect(']');
    }
    if (*r.p == '"') { out->kind = 's'; return r.Str(&out->text); }
    const char* a = r.p;
    while (*r.p && !strchr(",]} \t\r\n", *r.p)) r.p++;
    if (r.p == a) { r.Fail("a value expected"); return false; }
    out->kind = 'v';
    out->text.assign(a, r.p);
    return true;
}

bool ParseText(const std::string& text, Json* out) {
    const char* p = text.c_str();
    if (!strncmp(p, "\xEF\xBB\xBF", 3)) p += 3;
    Reader r;
    r.p = r.start = p;
    if (!Parse(r, out, 0)) return false;
    r.Space();
    return !*r.p;
}

void Quote(const std::string& s, std::string* out) {
    *out += '"';
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') { *out += '\\'; *out += (char)c; }
        else if (c < 0x20 || c >= 0x7F) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); *out += b; }
        else *out += (char)c;
    }
    *out += '"';
}

void WriteJson(const Json& j, int indent, std::string* out) {
    if (j.kind == 's') { Quote(j.text, out); return; }
    if (j.kind == 'v') { *out += j.text; return; }
    if (j.kind != 'o' && j.kind != 'a') { *out += "null"; return; }
    const bool o = j.kind == 'o';
    const size_t n = o ? j.obj.size() : j.arr.size();
    *out += o ? '{' : '[';
    for (size_t i = 0; i < n; i++) {
        *out += i ? ",\n" : "\n";
        out->append(indent + 2, ' ');
        if (o) { Quote(j.obj[i].first, out); *out += ": "; }
        WriteJson(o ? j.obj[i].second : j.arr[i], indent + 2, out);
    }
    if (n) { *out += '\n'; out->append(indent, ' '); }
    *out += o ? '}' : ']';
}

// ---------------------------------------------------------------- the mods' files

struct PatchFile {
    std::string mod, path;
    Json root;
    bool dirty = false;
};

// Where the changes to the game's own rows go: <mod>/patches/part_edits.json and, for names, <mod>/data/strings.json.
struct Target {
    std::string mod;                  // empty: none picked yet
    PatchFile patch, strings;
};

struct Editor {
    bool listed = false;
    std::vector<std::string> mods;
    std::vector<PatchFile> files;    // those with a "parts" array: the mods' own parts
    int file = -1, part = 0;         // a mod part (file >= 0) ...
    int stock = -1;                  // ... or a game part
    Target target;
    std::string status;
    char filter[48] = "", png[MAX_PATH] = "";
    bool focusFilter = false;
    std::string refused;             // a mod whose files could not be read: not tried again every frame
};
Editor sEd;

bool ReadText(const std::string& path, std::string* out) {
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) return false;
    char buf[4096];
    size_t n;
    out->clear();
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && out->size() < (1u << 22)) out->append(buf, n);
    fclose(f);
    return true;
}

bool Save(PatchFile& p) {
    std::string out;
    WriteJson(p.root, 0, &out);
    out += '\n';
    const std::string tmp = p.path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(out.data(), 1, out.size(), f) == out.size();
    ok = fclose(f) == 0 && ok;
    ok = ok && MoveFileExA(tmp.c_str(), p.path.c_str(), MOVEFILE_REPLACE_EXISTING);
    if (ok) p.dirty = false;
    return ok;
}

// Reads a mod's JSON file, or starts an empty one. FALSE for a file that is there but not valid.
bool Load(PatchFile* p, const std::string& mod, const std::string& path) {
    p->mod = mod;
    p->path = path;
    p->root = Json();
    p->root.kind = 'o';
    p->dirty = false;
    std::string text;
    if (!ReadText(path, &text)) return true;
    Json j;
    if (!ParseText(text, &j) || j.kind != 'o') return false;
    p->root = j;
    return true;
}

bool OpenTarget(Target* t, const std::string& modsDir, const std::string& mod) {
    *t = Target();
    const std::string dir = modsDir + "\\" + mod;
    if (!Load(&t->patch, mod, dir + "\\patches\\part_edits.json") || !Load(&t->strings, mod, dir + "\\data\\strings.json")) return false;
    t->mod = mod;
    return true;
}

// The "tables" entry that changes (table, row), or NULL.
Json* Entry(Target& t, int table, long row, bool create) {
    Json* list = t.patch.root.Get("tables");
    for (size_t i = 0; list && i < list->arr.size(); i++)
        if (list->arr[i].IntOf("table", -1) == table && list->arr[i].IntOf("row", -1) == row) return &list->arr[i];
    if (!create) return NULL;
    Json& all = t.patch.root.Put("tables", 'a');
    Json e;
    e.kind = 'o';
    e.SetInt("table", table);
    e.SetInt("row", row);
    all.arr.push_back(e);
    return &all.arr.back();
}

bool SaveTarget(Target& t, const std::string& modsDir) {
    const std::string dir = modsDir + "\\" + t.mod;
    CreateDirectoryA(dir.c_str(), NULL);
    bool ok = true;
    if (t.patch.dirty) {
        if (Json* list = t.patch.root.Get("tables"))              // entries with nothing left in them go
            for (size_t i = list->arr.size(); i-- > 0;) {
                Json* set = list->arr[i].Get("set");
                if (!list->arr[i].Get("append") && (!set || set->obj.empty())) list->arr.erase(list->arr.begin() + i);
            }
        t.patch.root.Put("tables", 'a');
        CreateDirectoryA((dir + "\\patches").c_str(), NULL);
        ok = Save(t.patch);
    }
    if (t.strings.dirty) {
        t.strings.root.Put("strings", 'o');
        CreateDirectoryA((dir + "\\data").c_str(), NULL);
        ok = Save(t.strings) && ok;
    }
    return ok;
}

void ListMods() {
    sEd.mods.clear();
    sEd.files.clear();
    sEd.listed = true;
    const std::string mods = PortModsDir();
    WIN32_FIND_DATAA md, fd;
    HANDLE h = FindFirstFileA((mods + "\\*").c_str(), &md);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!(md.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || md.cFileName[0] == '.') continue;
        sEd.mods.push_back(md.cFileName);
        const std::string dir = mods + "\\" + md.cFileName + "\\patches\\";
        HANDLE q = FindFirstFileA((dir + "*.json").c_str(), &fd);
        if (q == INVALID_HANDLE_VALUE) continue;
        do {
            PatchFile p;
            if (!Load(&p, md.cFileName, dir + fd.cFileName)) { sEd.status = p.path + " is not valid JSON and is not listed"; continue; }
            Json* parts = p.root.Get("parts");
            if (parts && parts->kind == 'a' && !parts->arr.empty()) sEd.files.push_back(std::move(p));
        } while (FindNextFileA(q, &fd));
        FindClose(q);
    } while (FindNextFileA(h, &md));
    FindClose(h);
}

bool Dirty() {
    for (const PatchFile& p : sEd.files) if (p.dirty) return true;
    return sEd.target.patch.dirty || sEd.target.strings.dirty;
}

// ---------------------------------------------------------------- the game's values

const GameDbTable* Table(const MtGameDb& g, int table) { return (const GameDbTable*)(g.db + table * GAMEDB_DESC_SIZE); }
const u8* Row(const MtGameDb& g, int table, long row) {
    if (!g.db) return NULL;
    const GameDbTable* t = Table(g, table);
    return t->rows && row >= 0 && (u32)row < t->count ? t->rows + row * t->rowSize : NULL;
}
u32 RowCount(const MtGameDb& g, int table) { return g.db ? Table(g, table)->count : 0; }
long S16(const u8* r, u32 at) { s16 v; memcpy(&v, r + at, 2); return v; }
long S32(const u8* r, u32 at) { s32 v; memcpy(&v, r + at, 4); return v; }

std::string Text(const MtGameDb& g, u32 hash) {
    const s32 id = TextIdFromHash(hash);
    if (id < 0 || !g.strings || (u32)id >= g.strings->count) return "";
    return g.strings->strings[id];
}

// "63: Optical Beam, damage 168, cost 17"
std::string ActionLabel(const MtGameDb& g, long action) {
    const u8* a = Row(g, 1, action);
    if (!a) return std::to_string(action);
    const u8* t = Row(g, 0, S32(a, 4));
    std::string s = std::to_string(action) + ": " + (t ? Text(g, (u32)S32(t, 0x10)) : std::string("?"));
    if (S16(a, 0x0E)) s += ", damage " + std::to_string(S16(a, 0x0E));
    if (S16(a, 0x0C)) s += ", defence " + std::to_string(S16(a, 0x0C));
    s += ", cost " + std::to_string((s8)a[0x10]);
    return s;
}

// The first rank whose limit allows a part this strong (monster.cpp: PartComputeRequiredRank).
int RankFor(const MtGameDb& g, long base, long strength) {
    const u32 n = RowCount(g, 24);
    for (u32 r = 0; r < n; r++)
        if (S16(Row(g, 24, r), 0x0C) * 100 >= base * strength) return (int)r;
    return (int)n - 1;
}

// The columns of a table: packed in order, each aligned to its size (sir_loader.cpp, port_modpatch.cpp).
struct Column { u32 index, off, size, type, name, ref; };
std::vector<Column> Columns(const GameDbTable* t) {
    std::vector<Column> out;
    u32 off = 0;
    for (u32 i = 0; i < t->fieldCount && i < GAMEDB_MAX_FIELDS; i++) {
        const u32 size = t->fieldSize[i];
        if (!size) break;
        off = (off + size - 1) & ~(size - 1);
        if (off + size > t->rowSize) break;
        out.push_back(Column{i, off, size, t->fieldType[i], t->fieldName[i], t->fieldRef[i]});
        off += size;
    }
    return out;
}

// The member of a "set" object that writes this column, under any of the patch format's spellings.
int FindSet(const Json* set, const Column& c) {
    for (size_t i = 0; set && i < set->obj.size(); i++) {
        const std::string& k = set->obj[i].first;
        if (k.size() < 2) continue;
        if (k[0] == '@' && strtol(k.c_str() + 1, NULL, 0) == (long)c.off) return (int)i;
        if (k[0] == '#' && strtol(k.c_str() + 1, NULL, 0) == (long)c.index) return (int)i;
    }
    return -1;
}

std::string OwnKey(const Column& c) {
    char b[16];
    snprintf(b, sizeof(b), "@0x%02X", c.off);
    return b;
}

// The disc's value of a column, as the patch writes it.
std::string Vanilla(const u8* row, const Column& c) {
    char b[32];
    if (c.type == GAMEDB_T_FLOAT) { f32 v; memcpy(&v, row + c.off, 4); snprintf(b, sizeof(b), "%.9g", v); }
    else if (c.type == GAMEDB_T_HASH) { u32 v; memcpy(&v, row + c.off, 4); snprintf(b, sizeof(b), "0x%08X", v); }
    else if (c.size == 2) snprintf(b, sizeof(b), "%ld", S16(row, c.off));
    else if (c.size == 1) snprintf(b, sizeof(b), "%d", c.type == GAMEDB_T_FLAG ? row[c.off] : (s8)row[c.off]);
    else snprintf(b, sizeof(b), "%ld", S32(row, c.off));
    return b;
}

// A row being edited: the disc's row, and the object that holds the "set" of its changes (made when first needed).
struct RowRef {
    const u8* row = NULL;
    const GameDbTable* table = NULL;
    Json* (*owner)(void*, bool create) = NULL;
    void* ctx = NULL;
    bool* dirty = NULL;

    Json* Set(bool create) const {
        Json* o = owner(ctx, create);
        if (!o) return NULL;
        return create ? &o->Put("set", 'o') : o->Get("set");
    }
    bool Find(u32 off, Column* out) const {
        for (const Column& c : Columns(table)) if (c.off == off) { *out = c; return true; }
        return false;
    }
    // The value in effect: the patch's, else the disc's.
    long Get(u32 off) const {
        Column c;
        if (!Find(off, &c)) return 0;
        const Json* set = Set(false);
        const int at = FindSet(set, c);
        return (long)strtoll((at >= 0 ? set->obj[at].second.text : Vanilla(row, c)).c_str(), NULL, 0);   // hashes use all 32 bits
    }
    // Writes a value; the disc's own takes the entry out again.
    void Put(const Column& c, const std::string& v, bool text) const {
        Json* set = Set(false);
        int at = FindSet(set, c);
        if (v == Vanilla(row, c)) {
            if (at < 0) return;
            set->obj.erase(set->obj.begin() + at);
        } else {
            if (at < 0) {
                set = Set(true);
                set->Put(OwnKey(c).c_str(), 'v');
                at = FindSet(set, c);
            }
            set->obj[at].second.kind = text ? 's' : 'v';
            set->obj[at].second.text = v;
        }
        *dirty = true;
    }
    void Put(u32 off, long v) const {
        Column c;
        if (Find(off, &c)) Put(c, std::to_string(v), false);
    }
    bool Changed(u32 off) const {
        Column c;
        return Find(off, &c) && FindSet(Set(false), c) >= 0;
    }
};

// ---------------------------------------------------------------- the controls

std::string Utf8(const std::string& latin1) {
    std::string s;
    for (unsigned char c : latin1) {
        if (c < 0x80) s += (char)c;
        else { s += (char)(0xC0 | c >> 6); s += (char)(0x80 | (c & 0x3F)); }
    }
    return s;
}

// Back to the game's single-byte text; what it has no byte for becomes '?'.
std::string Latin1(const char* s) {
    std::string out;
    for (const unsigned char* p = (const unsigned char*)s; *p;) {
        if (*p < 0x80) out += (char)*p++;
        else if ((*p == 0xC2 || *p == 0xC3) && (p[1] & 0xC0) == 0x80) { out += (char)((*p & 3) << 6 | (p[1] & 0x3F)); p += 2; }
        else { out += '?'; p++; while ((*p & 0xC0) == 0x80) p++; }
    }
    return out;
}

bool TextBox(const char* label, std::string* value, const char* hint) {
    char buf[200];
    snprintf(buf, sizeof(buf), "%s", Utf8(*value).c_str());
    ImGui::SetNextItemWidth(300);
    if (!ImGui::InputTextWithHint(label, hint, buf, sizeof(buf))) return false;
    *value = Latin1(buf);
    return true;
}

void Slider(const RowRef& r, u32 off, const char* label, int low, int high) {
    int v = (int)r.Get(off);
    const bool changed = r.Changed(off);
    ImGui::SetNextItemWidth(220);
    if (changed) ImGui::PushStyleColor(ImGuiCol_Text, kCopper);
    if (ImGui::SliderInt(label, &v, low, high, "%d", ImGuiSliderFlags_AlwaysClamp)) r.Put(off, v);
    if (changed) ImGui::PopStyleColor();
}

// What the known columns hold (include/game/part.h).
const char* Meaning(int table, u32 off) {
    if (table == 22) switch (off) {
        case 0x00: return "row number";
        case 0x04: return "name, tier 1";
        case 0x08: return "name, tier 2";
        case 0x0C: return "name, tier 3";
        case 0x10: return "name, tier 4";
        case 0x14: return "first attack";
        case 0x18: return "slot";
        case 0x1C: return "discipline";
        case 0x2C: return "second attack";
        case 0x34: return "animation set (model)";
        case 0x40: return "strength, tier 3";
        case 0x42: return "strength, tier 2";
        case 0x44: return "strength, tier 1";
        case 0x46: return "health";
        case 0x48: return "strength, tier 4";
        case 0x4A: return "model number";
        case 0x4C: return "rank base";
    }
    if (table == 1) switch (off) {
        case 0x00: return "row number";
        case 0x04: return "attack type (name)";
        case 0x0C: return "defence";
        case 0x0E: return "damage";
        case 0x10: return "energy cost";
    }
    if (table == 0 && off == 0x10) return "name";
    return "";
}

// Every column of a row, editable. A changed one is coloured and can be put back.
void AllColumns(const char* id, const RowRef& r, int table) {
    if (!ImGui::BeginTable(id, 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_SizingFixedFit)) return;
    ImGui::TableSetupColumn("column");
    ImGui::TableSetupColumn("meaning", ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn("value", ImGuiTableColumnFlags_WidthFixed, 130);
    ImGui::TableSetupColumn("disc", ImGuiTableColumnFlags_WidthFixed, 110);
    ImGui::TableHeadersRow();
    static const char* const kTypes[12] = {"", "", "", "int", "float", "hash", "short", "flag", "byte", "", "", "int"};
    for (const Column& c : Columns(r.table)) {
        ImGui::PushID((int)c.off);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("#%u @0x%02X %s", c.index, c.off, c.type < 12 ? kTypes[c.type] : "?");
        ImGui::TableNextColumn();
        if (c.ref != 0xFFFFFFFFu && c.type != GAMEDB_T_HASH && !*Meaning(table, c.off)) ImGui::TextDisabled("row of table %08X", c.ref);
        else ImGui::TextUnformatted(Meaning(table, c.off));
        ImGui::TableNextColumn();
        const Json* set = r.Set(false);
        const int at = FindSet(set, c);
        const std::string vanilla = Vanilla(r.row, c), now = at >= 0 ? set->obj[at].second.text : vanilla;
        if (at >= 0) ImGui::PushStyleColor(ImGuiCol_Text, kCopper);
        ImGui::SetNextItemWidth(-FLT_MIN);
        if (c.off == 0) ImGui::TextDisabled("%s", now.c_str());                // the row's own number
        else if (c.type == GAMEDB_T_FLOAT) {
            f32 v = (f32)strtod(now.c_str(), NULL);
            if (ImGui::InputFloat("##v", &v, 0, 0, "%.4g")) {
                char b[32];
                snprintf(b, sizeof(b), "%.9g", v);
                r.Put(c, b, false);
            }
        } else if (c.type == GAMEDB_T_HASH) {
            char buf[64];
            snprintf(buf, sizeof(buf), "%s", now.c_str());
            if (ImGui::InputText("##v", buf, sizeof(buf), ImGuiInputTextFlags_EnterReturnsTrue) && buf[0]) r.Put(c, buf, true);
        } else if (c.type == GAMEDB_T_FLAG && c.size == 1 && strtol(vanilla.c_str(), NULL, 0) <= 1) {
            bool v = strtol(now.c_str(), NULL, 0) != 0;
            if (ImGui::Checkbox("##v", &v)) r.Put(c, v ? "1" : "0", false);
        } else {
            int v = (int)strtol(now.c_str(), NULL, 0);
            if (ImGui::InputInt("##v", &v)) {
                if (c.size == 1) v = v < -128 ? -128 : v > 255 ? 255 : v;
                if (c.size == 2) v = v < -32768 ? -32768 : v > 65535 ? 65535 : v;
                r.Put(c, std::to_string(v), false);
            }
        }
        if (at >= 0) ImGui::PopStyleColor();
        ImGui::TableNextColumn();
        if (at >= 0) {
            if (ImGui::SmallButton("undo")) r.Put(c, vanilla, false);
            Tip("Puts the value of the disc back.");
            ImGui::SameLine();
        }
        ImGui::TextDisabled("%s", vanilla.c_str());
        ImGui::PopID();
    }
    ImGui::EndTable();
}

bool ActionCombo(const MtGameDb& g, const char* label, long* action) {
    bool picked = false;
    ImGui::SetNextItemWidth(300);
    if (!ImGui::BeginCombo(label, Utf8(ActionLabel(g, *action)).c_str())) return false;
    static char filter[48];
    ImGui::InputTextWithHint("##find", "filter by name", filter, sizeof(filter));
    for (u32 i = 0; i < RowCount(g, 1); i++) {
        const std::string text = ActionLabel(g, i);
        if (filter[0]) {
            std::string low = text, want = filter;
            _strlwr(&low[0]);
            _strlwr(&want[0]);
            if (low.find(want) == std::string::npos) continue;
        }
        if (ImGui::Selectable(Utf8(text).c_str(), (long)i == *action)) { *action = i; picked = true; }
    }
    ImGui::EndCombo();
    return picked;
}

// The part's model key, as the game names its model and pictures (PartAnimKey, reaction_names.cpp).
std::string ModelKey(const RowRef& r) {
    static const char* const kLimb[5] = {"hd", "lg", "la", "ra", "to"};
    static const char* const kSet[21] = {"hum", "gun", "pin", "pou", "bla", "ski", "thi", "bac", "sha", "med", "bul", "lea",
                                         "hun", "flo", "fee", "jbo", "vbo", "sbo", "gbo", "fbo", "mbo"};
    const long slot = r.Get(0x18), set = r.Get(0x34), number = r.Get(0x4A);
    if (slot < 0 || slot > 4 || set < 0 || set > 20) return "";
    char b[32];
    snprintf(b, sizeof(b), "p_%s_%s%03ld", kLimb[slot], kSet[set], number);
    return b;
}

// The two icons of a part: the disc's picture, or the mod's file in its place; a PNG given here becomes that file.
// `own`: a mod part, whose pictures are icons/<key>.png; a game part's go to textures/ under their pack name.
void Icons(const std::string& key, const std::string& modDir, bool own) {
    Heading("Icon");
    if (key.empty()) { ImGui::TextDisabled("Slot and animation set give no model key, so there is no icon."); return; }
    static const char* const kEnd[2] = {"", "_h"};
    ImGui::SetNextItemWidth(300);
    ImGui::InputTextWithHint("##png", "path of a PNG", sEd.png, sizeof(sEd.png));
    ImGui::SameLine();
    if (ImGui::Button("Browse...")) {
        OPENFILENAMEA o = {};
        o.lStructSize = sizeof(o);
        o.lpstrFilter = "PNG pictures\0*.png\0";
        o.lpstrFile = sEd.png;
        o.nMaxFile = sizeof(sEd.png);
        o.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
        GetOpenFileNameA(&o);
    }
    for (int i = 0; i < 2; i++) {
        const std::string name = key + kEnd[i];
        MtIcon disc = MtDiscIcon(name);
        std::string file;
        if (!modDir.empty() && (own || !disc.pack.empty()))
            file = modDir + (own ? "\\icons\\" + name + ".png" : "\\textures\\" + disc.pack + ".png");
        const bool replaced = !file.empty() && GetFileAttributesA(file.c_str()) != INVALID_FILE_ATTRIBUTES;
        ImTextureID shown = replaced ? MtFileIcon(file) : disc.picture;
        ImGui::PushID(i);
        ImGui::BeginGroup();
        const f32 side = i ? 128.0f : 64.0f;
        if (shown) ImGui::Image(shown, ImVec2(side, side));
        else ImGui::Dummy(ImVec2(side, side));
        ImGui::TextDisabled("%s%s", i ? "large" : "small", replaced ? ", the mod's" : shown ? "" : ", none");
        ImGui::BeginDisabled(file.empty() || !sEd.png[0]);
        if (ImGui::SmallButton("Use PNG")) {
            CreateDirectoryA(modDir.c_str(), NULL);
            CreateDirectoryA((modDir + (own ? "\\icons" : "\\textures")).c_str(), NULL);
            sEd.status = CopyFileA(sEd.png, file.c_str(), FALSE) ? "Wrote " + file : std::string("Cannot copy ") + sEd.png;
            MtForgetFileIcons();
        }
        ImGui::EndDisabled();
        if (replaced) {
            ImGui::SameLine();
            if (ImGui::SmallButton("Remove")) { DeleteFileA(file.c_str()); MtForgetFileIcons(); }
        }
        ImGui::EndGroup();
        ImGui::PopID();
        ImGui::SameLine(0, 24);
    }
    ImGui::NewLine();
}

void StatSections(const MtGameDb& g, const RowRef& r) {
    static const struct { const char* label; u32 at; } kTiers[4] = {
        {"Tier 1 strength", 0x44}, {"Tier 2 strength", 0x42}, {"Tier 3 strength", 0x40}, {"Tier 4 strength", 0x48}};
    Heading("Strength and rank");
    for (int i = 0; i < 4; i++) {
        Slider(r, kTiers[i].at, kTiers[i].label, 1, 127);
        ImGui::SameLine();
        ImGui::TextDisabled("needs rank %d", RankFor(g, r.Get(0x4C), r.Get(kTiers[i].at)));
    }
    Slider(r, 0x4C, "Rank base", 1, 127);
    Slider(r, 0x46, "Health", 1, 999);
    int d = (int)r.Get(0x1C);
    ImGui::SetNextItemWidth(220);
    if (ImGui::Combo("Discipline", &d, "Mechanical\0Biological\0Alchemy\0")) r.Put(0x1C, d);
    Heading("Model");
    const std::string key = ModelKey(r);
    ImGui::Text("model key %s  (slot, animation set and number below)", key.empty() ? "-" : key.c_str());
    static const char* const kSets = "humanoid\0gun\0pincher\0pounder\0blade\0skinnybiped\0thickbiped\0backwardknee\0sharedhead\0"
                                     "medium\0bulky\0lean\0hunched\0floater\0feeler\0jboss\0vboss\0sboss\0gboss\0fboss\0mboss\0";
    int slot = (int)r.Get(0x18);
    slot = slot == 4 ? 3 : slot;
    ImGui::SetNextItemWidth(220);
    if (ImGui::Combo("Slot", &slot, "Head\0Legs\0Arm\0Torso\0")) r.Put(0x18, slot == 3 ? 4 : slot);
    int set = (int)r.Get(0x34);
    ImGui::SetNextItemWidth(220);
    if (ImGui::Combo("Animation set", &set, kSets)) r.Put(0x34, set);
    Slider(r, 0x4A, "Model number", 0, 127);
}

// ---------------------------------------------------------------- a mod's own part

Json* PartOwner(void* ctx, bool) { return (Json*)ctx; }

void ModPartForm(const MtGameDb& g, PatchFile& p, Json& part) {
    const long copy = part.IntOf("copy", 0);
    const std::string modDir = std::string(PortModsDir()) + "\\" + p.mod;
    ImGui::Text("id %s, a copy of the game's part %ld", part.StrOf("id").c_str(), copy);
    RowRef r;
    r.row = Row(g, 22, copy);
    r.table = r.row ? Table(g, 22) : NULL;
    r.owner = PartOwner;
    r.ctx = &part;
    r.dirty = &p.dirty;

    ImGui::Columns(2, "modpartcols");
    Heading("Name per tier");
    Json* names = part.Get("names");
    for (int i = 0; i < 4; i++) {
        std::string v = names && i < (int)names->arr.size() ? names->arr[i].text : std::string();
        char label[16];
        snprintf(label, sizeof(label), "Tier %d##n", i + 1);
        if (!TextBox(label, &v, "the copied part's name")) continue;
        Json& all = part.Put("names", 'a');
        while ((int)all.arr.size() <= i) { Json s; s.kind = 's'; all.arr.push_back(s); }
        all.arr[i].kind = 's';
        all.arr[i].text = v;
        names = &all;
        p.dirty = true;
    }
    Json* data = part.Get("data");
    std::string description = data ? data->StrOf("description") : std::string();
    std::string model = data ? data->StrOf("model") : std::string();
    Heading("Description and model file");
    if (TextBox("Description", &description, "for the mod's own record")) { part.Put("data", 'o').SetStr("description", description); p.dirty = true; }
    ImGui::TextDisabled("The game has no description text for parts: it stays in the patch.");
    if (TextBox("Model file", &model, "parts/<model key>.part")) { part.Put("data", 'o').SetStr("model", model); p.dirty = true; }
    if (!r.row) {
        ImGui::TextDisabled("Without the game's part table only these can be edited.");
        ImGui::Columns(1);
        return;
    }
    StatSections(g, r);
    Icons(ModelKey(r), modDir, true);

    ImGui::NextColumn();
    long first = S32(r.row, 0x14), second = S32(r.row, 0x2C);
    if (first < 0) first = second;
    if (second < 0) second = first;
    for (int slot = 1; slot <= 2; slot++) {
        const long vanilla = slot == 1 ? first : second;
        Json* list = part.Get("attacks");
        int at = -1;
        for (size_t i = 0; list && i < list->arr.size(); i++)
            if (list->arr[i].IntOf("slot", 0) == slot) at = (int)i;
        ImGui::PushID(slot);
        Heading(slot == 1 ? "First attack" : "Second attack");
        bool own = at >= 0;
        if (ImGui::Checkbox("The mod's own attack", &own)) {
            Json& all = part.Put("attacks", 'a');
            if (own) {
                Json a;
                a.kind = 'o';
                a.SetInt("slot", slot);
                a.SetInt("copy", vanilla);
                all.arr.push_back(a);
            } else all.arr.erase(all.arr.begin() + at);
            if (all.arr.empty()) part.Erase("attacks");
            p.dirty = true;
        } else if (at < 0) ImGui::TextDisabled("As the copied part: %s", Utf8(ActionLabel(g, vanilla)).c_str());
        else {
            Json& a = list->arr[at];
            long from = a.IntOf("copy", vanilla);
            if (ActionCombo(g, "Plays like", &from)) { a.SetInt("copy", from); a.Erase("set"); p.dirty = true; }
            std::string name = a.StrOf("name");
            if (TextBox("Attack name", &name, "empty: the copied attack's name")) {
                if (name.empty()) a.Erase("name");
                else a.SetStr("name", name);
                p.dirty = true;
            }
            RowRef row;
            row.row = Row(g, 1, from);
            if (row.row) {
                row.table = Table(g, 1);
                row.owner = PartOwner;
                row.ctx = &a;
                row.dirty = &p.dirty;
                Slider(row, 0x0E, "Damage", 0, 999);
                Slider(row, 0x0C, "Defence", 0, 999);
                Slider(row, 0x10, "Energy cost", 0, 99);
                if (ImGui::TreeNode("Every column of the attack")) { AllColumns("attack", row, 1); ImGui::TreePop(); }
            }
        }
        ImGui::PopID();
    }
    Heading("Every column of the part");
    AllColumns("part", r, 22);
    ImGui::Columns(1);
}

// ---------------------------------------------------------------- a part of the game

struct EntryRef { Target* t; int table; long row; };
Json* EntryOwner(void* ctx, bool create) {
    EntryRef* e = (EntryRef*)ctx;
    return Entry(*e->t, e->table, e->row, create);
}

RowRef GameRow(const MtGameDb& g, EntryRef* e) {
    RowRef r;
    r.row = Row(g, e->table, e->row);
    r.table = Table(g, e->table);
    r.owner = EntryOwner;
    r.ctx = e;
    r.dirty = &e->t->patch.dirty;
    return r;
}

// A text of the game's, changed through the mod's data/strings.json.
void GameText(const MtGameDb& g, Target& t, const char* label, u32 hash) {
    const s32 id = TextIdFromHash(hash);
    if (id < 0 || !g.strings || (u32)id >= g.strings->count) { ImGui::TextDisabled("%s: the game has no text for it", label); return; }
    const std::string key = std::to_string(id), disc = g.strings->strings[id];
    Json* strings = t.strings.root.Get("strings");
    Json* mine = strings ? strings->Get(key.c_str()) : NULL;
    std::string v = mine ? mine->text : disc;
    if (!TextBox(label, &v, disc.c_str())) return;
    Json& all = t.strings.root.Put("strings", 'o');
    if (v.empty() || v == disc) all.Erase(key.c_str());
    else all.SetStr(key.c_str(), v);
    t.strings.dirty = true;
}

void StockForm(const MtGameDb& g, Target& t, long index) {
    EntryRef part = {&t, 22, index};
    const RowRef r = GameRow(g, &part);
    if (!r.row) { ImGui::TextDisabled("The game's part table is not there."); return; }
    ImGui::Text("The game's part %ld", index);
    ImGui::Columns(2, "stockcols");
    Heading("Name per tier");
    for (int i = 0; i < 4; i++) {
        char label[16];
        snprintf(label, sizeof(label), "Tier %d", i + 1);
        ImGui::PushID(i);
        GameText(g, t, label, (u32)r.Get(4 + i * 4));
        ImGui::PopID();
    }
    ImGui::TextDisabled("The game has no description text for parts.");
    StatSections(g, r);
    Icons(ModelKey(r), std::string(PortModsDir()) + "\\" + t.mod, false);

    ImGui::NextColumn();
    for (int slot = 1; slot <= 2; slot++) {
        const u32 off = slot == 1 ? 0x14 : 0x2C;
        long action = r.Get(off);
        ImGui::PushID(slot);
        Heading(slot == 1 ? "First attack" : "Second attack");
        if (action < 0) ImGui::TextDisabled("none");
        if (ActionCombo(g, "Attack", &action)) r.Put(off, action);
        EntryRef a = {&t, 1, action};
        const RowRef row = GameRow(g, &a);
        if (row.row) {
            ImGui::TextDisabled("Its numbers and name belong to the attack: every part that uses it changes.");
            if (const u8* type = Row(g, 0, row.Get(4))) GameText(g, t, "Attack name", (u32)S32(type, 0x10));
            Slider(row, 0x0E, "Damage", 0, 999);
            Slider(row, 0x0C, "Defence", 0, 999);
            Slider(row, 0x10, "Energy cost", 0, 99);
            if (ImGui::TreeNode("Every column of the attack")) { AllColumns("attack", row, 1); ImGui::TreePop(); }
        }
        ImGui::PopID();
    }
    Heading("Every column of the part");
    AllColumns("part", r, 22);
    ImGui::Columns(1);
}

void PickTarget(const std::string& mod) {
    if (sEd.target.patch.dirty || sEd.target.strings.dirty) { sEd.status = "Save or revert the changes first."; return; }
    if (!OpenTarget(&sEd.target, PortModsDir(), mod)) sEd.status = mod + ": part_edits.json or strings.json is not valid JSON";
}

std::string SlotName(long slot) { return slot == 0 ? "head" : slot == 1 ? "legs" : slot == 2 ? "arm" : slot == 4 ? "torso" : "?"; }

void PartList(const MtGameDb& g) {
    ImGui::BeginChild("partlist", ImVec2(300, 0), ImGuiChildFlags_Borders);
    ImGui::SetNextItemWidth(-FLT_MIN);
    if (sEd.focusFilter) { ImGui::SetKeyboardFocusHere(); sEd.focusFilter = false; }
    ImGui::InputTextWithHint("##filter", "filter parts", sEd.filter, sizeof(sEd.filter));
    Tip("Shows only the parts whose name, number or slot holds these letters.", "Ctrl+F");
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
    ImGui::BeginChild("partrows");
    ImGui::PopStyleColor();
    std::string want = sEd.filter;
    if (!want.empty()) _strlwr(&want[0]);
    auto shown = [&](std::string s) {
        if (want.empty()) return true;
        _strlwr(&s[0]);
        return s.find(want) != std::string::npos;
    };
    Heading("Parts the mods add");
    for (size_t f = 0; f < sEd.files.size(); f++) {
        std::vector<Json>& parts = sEd.files[f].root.Get("parts")->arr;
        for (size_t i = 0; i < parts.size(); i++) {
            const std::string label = sEd.files[f].mod + ":" + parts[i].StrOf("id");
            if (!shown(label)) continue;
            ImGui::PushID((int)(f * 256 + i));
            if (ImGui::Selectable(label.c_str(), sEd.file == (int)f && sEd.part == (int)i)) { sEd.file = (int)f; sEd.part = (int)i; sEd.stock = -1; }
            ImGui::PopID();
        }
    }
    if (sEd.files.empty()) Wrapped(kDim, "None yet. A mod adds a part with a patch file: docs/modding.md, \"Adding a part\".");
    Heading("The game's parts");
    for (u32 i = 0; i < RowCount(g, 22); i++) {
        const u8* r = Row(g, 22, i);
        std::string label = std::to_string(i) + "  " + Text(g, (u32)S32(r, 4)) + "  (" + SlotName(S32(r, 0x18)) + ")";
        if (!shown(label)) continue;
        const bool edited = !sEd.target.mod.empty() && Entry(sEd.target, 22, i, false);
        if (edited) ImGui::PushStyleColor(ImGuiCol_Text, kCopper);
        if (ImGui::Selectable(Utf8(label).c_str(), sEd.stock == (int)i)) { sEd.stock = (int)i; sEd.file = -1; }
        if (edited) { ImGui::PopStyleColor(); Tip("Your mod changes this part."); }
    }
    ImGui::EndChild();
    ImGui::EndChild();
}

bool SaveAll() {
    bool ok = true;
    for (PatchFile& p : sEd.files)
        if (p.dirty) ok = Save(p) && ok;
    if (!sEd.target.mod.empty()) ok = SaveTarget(sEd.target, PortModsDir()) && ok;
    return ok;
}

}  // namespace

void MtPartEditorReset(void) { sEd = Editor(); }
bool MtPartEditorDirty(void) { return Dirty(); }
void MtPartEditorFocusFilter(void) { sEd.focusFilter = true; }

bool MtPartEditorSave(void) {
    // Marks a mod part as hand-edited, so a mod's build script leaves the file alone.
    for (PatchFile& p : sEd.files)
        if (p.dirty)
            for (Json& part : p.root.Get("parts")->arr) part.Put("data", 'o').SetInt("edited", 1);
    const bool ok = SaveAll();
    sEd.status = ok ? "Saved. A running game takes it up at once." : "Cannot write the mod's files.";
    return ok;
}

// --modtool-select of the part editor: a game part's row, "<mod>:<id>", and "@<mod>" for the mod to save into.
void MtPartEditorSelect(const char* what) {
    ListMods();
    if (!what) return;
    std::string s = what;
    const size_t at = s.find('@');
    if (at != std::string::npos) { PickTarget(s.substr(at + 1)); s.erase(at); }
    if (!s.empty() && isdigit((u8)s[0])) { sEd.stock = atoi(s.c_str()); sEd.file = -1; return; }
    for (size_t f = 0; f < sEd.files.size(); f++) {
        std::vector<Json>& parts = sEd.files[f].root.Get("parts")->arr;
        for (size_t i = 0; i < parts.size(); i++)
            if (sEd.files[f].mod + ":" + parts[i].StrOf("id") == s) { sEd.file = (int)f; sEd.part = (int)i; sEd.stock = -1; }
    }
}

void MtPartEditorDraw(void) {
    if (!sEd.listed) ListMods();
    // The mod the changes go into is the one the tool works on (the top bar); with none picked yet, the first.
    {
        const std::string act = MtActiveMod();
        bool known = act.empty();
        for (const std::string& m : sEd.mods) known |= m == act;
        if (!known) sEd.mods.push_back(act);             // made a moment ago
        if (act.empty()) {
            if (sEd.target.mod.empty() && !sEd.mods.empty() && sEd.status.empty()) PickTarget(sEd.mods[0]);
            if (!sEd.target.mod.empty()) MtSetActiveMod(sEd.target.mod);
        } else if (act != sEd.target.mod && act != sEd.refused && !Dirty()) {
            PickTarget(act);
            if (sEd.target.mod != act) sEd.refused = act;
        }
    }
    MtGameDb g = {};
    MtGameData(&g);

    PartList(g);
    ImGui::SameLine();
    ImGui::BeginChild("partform", ImVec2(0, 0), ImGuiChildFlags_Borders);
    const bool dirty = Dirty();
    ImGui::BeginDisabled(!dirty);
    if (dirty) ImGui::PushStyleColor(ImGuiCol_Button, Col(kGreenD, 0.55f));
    if (IconButton("save", ICON_SAVE, "Save")) MtPartEditorSave();
    if (dirty) ImGui::PopStyleColor();
    Tip("Writes your changes into the mod. A running game takes them up at once.", "Ctrl+S");
    ImGui::SameLine();
    const bool revert = IconButton("revert", ICON_UNDO, "Revert");
    Tip("Throws away what you changed since the last save.");
    ImGui::EndDisabled();
    if (revert) {
        const std::string mod = sEd.target.mod;
        const int file = sEd.file, part = sEd.part, stock = sEd.stock;
        sEd = Editor();
        ListMods();
        if (!mod.empty()) PickTarget(mod);
        sEd.file = file < (int)sEd.files.size() ? file : -1;
        sEd.part = part;
        sEd.stock = stock;
    }
    ImGui::SameLine(0, 16);
    ImGui::AlignTextToFramePadding();
    if (dirty) ImGui::TextColored(kCopper, "Changed, not saved yet");
    else if (!sEd.target.mod.empty()) ImGui::TextDisabled("Changes to the game's parts are saved into %s", sEd.target.mod.c_str());
    if (!sEd.status.empty()) ImGui::TextColored(sEd.status.compare(0, 5, "Saved") ? kCopper : kGreen, "%s", sEd.status.c_str());
    ImGui::Separator();

    ImGui::BeginChild("partbody", ImVec2(0, 0));
    if (sEd.file >= 0 && sEd.file < (int)sEd.files.size()) {
        std::vector<Json>& parts = sEd.files[sEd.file].root.Get("parts")->arr;
        if (sEd.part < (int)parts.size()) {
            ImGui::PushID(sEd.file * 256 + sEd.part);
            ModPartForm(g, sEd.files[sEd.file], parts[sEd.part]);
            ImGui::PopID();
        }
    } else if (sEd.stock >= 0) {
        if (sEd.target.mod.empty())
            EmptyState(ICON_PLUS, "First pick or make your mod",
                       "A change to one of the game's parts is saved into a mod. Pick yours under \"Working on\" in the top bar, "
                       "or press the + beside it (Ctrl+N) to make a new one.");
        else {
            ImGui::PushID(sEd.stock);
            StockForm(g, sEd.target, sEd.stock);
            ImGui::PopID();
        }
    } else EmptyState(ICON_PARTS, "Pick a part on the left",
                      "You can change its name, strength, health, attacks, icon and model. A changed value turns copper, and \"undo\" beside it "
                      "puts the disc's value back. Save writes only what differs from the disc into your mod.");
    ImGui::EndChild();
    ImGui::EndChild();
}

// No game data (--selftest): a patch read, changed and written keeps what the editor does not know, and an edit of
// a game row, saved and loaded the way the game loads it, gives the new value.
int PortSelfTestModToolParts(void) {
    int fails = 0;
    const std::string in = "{\"tables\": [{\"table\": 5, \"row\": 1, \"set\": {\"#0\": -3}}], "
                           "\"parts\": [{\"id\": \"head\", \"copy\": 73, \"names\": [\"Caf\\u00e9 \\\"A\\\"\"], \"data\": {\"k\": \"v\"}}]}";
    Json a, b;
    std::string out, again;
    if (!ParseText(in, &a)) { PortLog("selftest modtool parts: the patch is not read"); return 1; }
    Json& part = a.Get("parts")->arr[0];
    part.Put("set", 'o').SetInt("@0x44", 14);
    WriteJson(a, 0, &out);
    if (!ParseText(out, &b)) { PortLog("selftest modtool parts: what was written is not read: %s", out.c_str()); return 1; }
    WriteJson(b, 0, &again);
    Json& back = b.Get("parts")->arr[0];
    if (out != again || !b.Get("tables") || back.Get("set")->IntOf("@0x44", 0) != 14 || back.Get("data")->StrOf("k") != "v" ||
        back.Get("names")->arr[0].text != "Caf\xe9 \"A\"" || Latin1(Utf8("Caf\xe9").c_str()) != "Caf\xe9") {
        PortLog("selftest modtool parts: the patch changed on the way: %s", out.c_str());
        fails++;
    }

    // A game row of two columns (a short at 2 after a byte, an int at 4), edited, put back and saved into a mod.
    static GameDbTable table;
    static u8 rows[2 * 8];
    memset(&table, 0, sizeof(table));
    memset(rows, 0, sizeof(rows));
    table.rows = rows;
    table.count = table.count2 = 2;
    table.rowSize = 8;
    table.fieldCount = 3;
    const u32 types[3] = {GAMEDB_T_BYTE, GAMEDB_T_SHORT, GAMEDB_T_INT}, sizes[3] = {1, 2, 4};
    for (int i = 0; i < 3; i++) { table.fieldType[i] = types[i]; table.fieldSize[i] = sizes[i]; table.fieldRef[i] = 0xFFFFFFFFu; }
    char tmp[MAX_PATH];
    GetTempPathA(MAX_PATH, tmp);
    const std::string dir = std::string(tmp) + "monsterlab_selftest_edit_" + std::to_string(GetCurrentProcessId());
    CreateDirectoryA(dir.c_str(), NULL);
    Target t;
    if (!OpenTarget(&t, dir, "M")) fails++;
    EntryRef ref = {&t, 22, 1};
    RowRef r;
    r.row = rows + 8;
    r.table = &table;
    r.owner = EntryOwner;
    r.ctx = &ref;
    r.dirty = &t.patch.dirty;
    r.Put(2u, 5);
    r.Put(2u, 0);                                            // back to the disc's value: nothing to save
    const bool empty = !r.Changed(2);
    r.Put(2u, -7);
    r.Put(4u, 123456);
    Target second;
    if (!SaveTarget(t, dir) || !OpenTarget(&second, dir, "M")) fails++;
    Json* e = Entry(second, 22, 1, false);
    Json* set = e ? e->Get("set") : NULL;
    if (!empty || !set || set->IntOf("@0x02", 0) != -7 || set->IntOf("@0x04", 0) != 123456 || set->obj.size() != 2) {
        PortLog("selftest modtool parts: an edit of a game row did not come back");
        fails++;
    }
    DeleteFileA((dir + "\\M\\patches\\part_edits.json").c_str());
    RemoveDirectoryA((dir + "\\M\\patches").c_str());
    RemoveDirectoryA((dir + "\\M").c_str());
    RemoveDirectoryA(dir.c_str());
    if (!fails) PortLog("selftest modtool parts: ok (a patch edited and saved keeps the rest; edits of game rows)");
    return fails;
}
#endif
