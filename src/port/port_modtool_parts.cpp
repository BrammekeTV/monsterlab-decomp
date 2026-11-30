// PC port: the mod tool's part editor (docs/concepts/mod-tools.md). Lists the parts the mods add (the "parts"
// of mods/<mod>/patches/*.json, port_modpatch.cpp), shows each one's names, description, strength per tier with
// the rank it asks for, health, discipline and two attacks, and saves the changes back into that file. Values a
// patch does not set are shown from the game's row the part copies, read from the player's own disc. The only
// thing it writes is the mod's patch file; whatever else the file holds is kept.
#ifdef _WIN32
#include <windows.h>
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
#include "port/sir_loader.h"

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
};

struct Editor {
    bool listed = false, dirty = false;
    std::vector<PatchFile> files;    // those with a "parts" array
    int file = 0, part = 0;
    std::string status;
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

void ListPatchFiles() {
    sEd = Editor();
    sEd.listed = true;
    const std::string mods = PortModsDir();
    WIN32_FIND_DATAA md, fd;
    HANDLE h = FindFirstFileA((mods + "\\*").c_str(), &md);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (!(md.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) || md.cFileName[0] == '.') continue;
        const std::string dir = mods + "\\" + md.cFileName + "\\patches\\";
        HANDLE q = FindFirstFileA((dir + "*.json").c_str(), &fd);
        if (q == INVALID_HANDLE_VALUE) continue;
        do {
            PatchFile p;
            p.mod = md.cFileName;
            p.path = dir + fd.cFileName;
            std::string text;
            if (!ReadText(p.path, &text)) continue;
            if (!ParseText(text, &p.root)) { sEd.status = p.path + " is not valid JSON and is not listed"; continue; }
            Json* parts = p.root.Get("parts");
            if (parts && parts->kind == 'a' && !parts->arr.empty()) sEd.files.push_back(std::move(p));
        } while (FindNextFileA(q, &fd));
        FindClose(q);
    } while (FindNextFileA(h, &md));
    FindClose(h);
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
    return ok && MoveFileExA(tmp.c_str(), p.path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

// ---------------------------------------------------------------- the game's values

const u8* Row(const MtGameDb& g, int table, long row) {
    if (!g.db) return NULL;
    const GameDbTable* t = (const GameDbTable*)(g.db + table * GAMEDB_DESC_SIZE);
    return t->rows && row >= 0 && (u32)row < t->count ? t->rows + row * t->rowSize : NULL;
}
u32 RowCount(const MtGameDb& g, int table) { return g.db ? ((const GameDbTable*)(g.db + table * GAMEDB_DESC_SIZE))->count : 0; }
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
    ImGui::SetNextItemWidth(420);
    if (!ImGui::InputTextWithHint(label, hint, buf, sizeof(buf))) return false;
    *value = Latin1(buf);
    return true;
}

// A column of a row: the patch's value ("set") when it has one, else the game's.
bool ValueSlider(Json& owner, const char* column, const char* label, long vanilla, int low, int high) {
    Json* set = owner.Get("set");
    int v = (int)(set ? set->IntOf(column, vanilla) : vanilla);
    ImGui::SetNextItemWidth(220);
    if (!ImGui::SliderInt(label, &v, low, high, "%d", ImGuiSliderFlags_AlwaysClamp)) return false;
    owner.Put("set", 'o').SetInt(column, v);
    return true;
}

bool Attack(const MtGameDb& g, Json& part, int slot, long vanillaAction) {
    bool changed = false;
    Json* list = part.Get("attacks");
    int at = -1;
    for (size_t i = 0; list && i < list->arr.size(); i++)
        if (list->arr[i].IntOf("slot", 0) == slot) at = (int)i;
    ImGui::PushID(slot);
    ImGui::SeparatorText(slot == 1 ? "First attack" : "Second attack");
    bool own = at >= 0;
    if (ImGui::Checkbox("The mod's own attack", &own)) {
        Json& all = part.Put("attacks", 'a');
        if (own) {
            Json a;
            a.kind = 'o';
            a.SetInt("slot", slot);
            a.SetInt("copy", vanillaAction);
            all.arr.push_back(a);
        } else all.arr.erase(all.arr.begin() + at);
        if (all.arr.empty()) part.Erase("attacks");
        ImGui::PopID();
        return true;
    }
    if (at < 0) {
        ImGui::TextDisabled("As the copied part: %s", ActionLabel(g, vanillaAction).c_str());
        ImGui::PopID();
        return false;
    }
    Json& a = list->arr[at];
    const long copy = a.IntOf("copy", vanillaAction);
    ImGui::SetNextItemWidth(420);
    if (ImGui::BeginCombo("Plays like", ActionLabel(g, copy).c_str())) {
        static char filter[48];
        ImGui::InputTextWithHint("##find", "filter by name", filter, sizeof(filter));
        for (u32 i = 0; i < RowCount(g, 1); i++) {
            const std::string label = ActionLabel(g, i);
            if (filter[0]) {
                std::string low = label, want = filter;
                _strlwr(&low[0]);
                _strlwr(&want[0]);
                if (low.find(want) == std::string::npos) continue;
            }
            if (ImGui::Selectable(Utf8(label).c_str(), (long)i == copy)) {
                a.SetInt("copy", i);
                a.Erase("set");              // the numbers of the newly picked attack
                changed = true;
            }
        }
        ImGui::EndCombo();
    }
    const u8* r = Row(g, 1, a.IntOf("copy", vanillaAction));
    std::string name = a.StrOf("name");
    if (TextBox("Attack name", &name, "empty: the copied attack's name")) {
        if (name.empty()) a.Erase("name");
        else a.SetStr("name", name);
        changed = true;
    }
    if (r) {
        changed |= ValueSlider(a, "@0x0E", "Damage", S16(r, 0x0E), 0, 999);
        changed |= ValueSlider(a, "@0x0C", "Defence", S16(r, 0x0C), 0, 999);
        changed |= ValueSlider(a, "@0x10", "Energy cost", (s8)r[0x10], 0, 99);
    }
    ImGui::PopID();
    return changed;
}

bool PartForm(const MtGameDb& g, Json& part) {
    bool changed = false;
    const long copy = part.IntOf("copy", 0);
    const u8* r = Row(g, 22, copy);
    ImGui::Text("id %s, a copy of the game's part %ld", part.StrOf("id").c_str(), copy);
    if (!r) { ImGui::TextDisabled("The game's part table is not there: only names and description can be edited."); }

    ImGui::SeparatorText("Name per tier");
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
        changed = true;
    }

    Json* data = part.Get("data");
    std::string description = data ? data->StrOf("description") : std::string();
    ImGui::SeparatorText("Description");
    if (TextBox("##description", &description, "for the mod's own record")) {
        part.Put("data", 'o').SetStr("description", description);
        changed = true;
    }
    ImGui::TextDisabled("The game has no description text for parts: this is kept in the patch and not shown in the game.");

    if (!r) return changed;
    static const struct { const char* column; const char* label; u32 at; } kTiers[4] = {
        {"@0x44", "Tier 1 strength", 0x44}, {"@0x42", "Tier 2 strength", 0x42},
        {"@0x40", "Tier 3 strength", 0x40}, {"@0x48", "Tier 4 strength", 0x48}};
    ImGui::SeparatorText("Strength and rank");
    for (int i = 0; i < 4; i++) {
        changed |= ValueSlider(part, kTiers[i].column, kTiers[i].label, S16(r, kTiers[i].at), 1, 127);
        Json* set = part.Get("set");
        const long strength = set ? set->IntOf(kTiers[i].column, S16(r, kTiers[i].at)) : S16(r, kTiers[i].at);
        ImGui::SameLine();
        ImGui::TextDisabled("needs rank %d", RankFor(g, (s8)r[0x4C], strength));
    }
    changed |= ValueSlider(part, "@0x46", "Health", S16(r, 0x46), 1, 999);
    {
        Json* set = part.Get("set");
        int d = (int)(set ? set->IntOf("@0x1C", S32(r, 0x1C)) : S32(r, 0x1C));
        ImGui::SetNextItemWidth(220);
        if (ImGui::Combo("Discipline", &d, "Mechanical\0Biological\0Alchemy\0")) {
            part.Put("set", 'o').SetInt("@0x1C", d);
            changed = true;
        }
    }
    ImGui::TextDisabled("A part only has the animations of its own kind of attack: another attack works but does not move.");
    long first = S32(r, 0x14), second = S32(r, 0x2C);
    if (first < 0) first = second;
    if (second < 0) second = first;
    changed |= Attack(g, part, 1, first);
    changed |= Attack(g, part, 2, second);
    return changed;
}

}  // namespace

void MtPartEditorReset(void) { sEd = Editor(); }

void MtPartEditorDraw(void) {
    if (!sEd.listed) ListPatchFiles();
    MtGameDb g = {};
    MtGameData(&g);

    ImGui::BeginChild("modparts", ImVec2(300, 0), ImGuiChildFlags_Borders);
    ImGui::TextDisabled("Parts the mods add");
    for (size_t f = 0; f < sEd.files.size(); f++) {
        std::vector<Json>& parts = sEd.files[f].root.Get("parts")->arr;
        for (size_t i = 0; i < parts.size(); i++) {
            const std::string label = sEd.files[f].mod + ":" + parts[i].StrOf("id") + "##" + std::to_string(f) + "." + std::to_string(i);
            if (ImGui::Selectable(label.c_str(), sEd.file == (int)f && sEd.part == (int)i)) {
                if (sEd.dirty && sEd.file != (int)f) sEd.status = "Save or revert the changes first.";
                else { sEd.file = (int)f; sEd.part = (int)i; }
            }
        }
    }
    if (sEd.files.empty()) ImGui::TextWrapped("No mod in %s adds a part (patches/*.json with \"parts\").", PortModsDir());
    ImGui::EndChild();
    ImGui::SameLine();

    ImGui::BeginChild("modpart", ImVec2(0, 0), ImGuiChildFlags_Borders);
    if (sEd.file < (int)sEd.files.size()) {
        PatchFile& p = sEd.files[sEd.file];
        std::vector<Json>& parts = p.root.Get("parts")->arr;
        ImGui::BeginDisabled(!sEd.dirty);
        if (ImGui::Button("Save")) {
            // Marks the file as hand-edited, so a mod's build script leaves it alone.
            parts[sEd.part].Put("data", 'o').SetInt("edited", 1);
            if (Save(p)) { sEd.dirty = false; sEd.status = "Saved. A running game takes it up at once."; }
            else sEd.status = "Cannot write " + p.path;
        }
        ImGui::SameLine();
        if (ImGui::Button("Revert")) {
            const int file = sEd.file, part = sEd.part;
            ListPatchFiles();
            sEd.file = file;
            sEd.part = part;
            ImGui::EndDisabled();
            ImGui::EndChild();
            return;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::TextDisabled("%s%s", p.path.c_str(), sEd.dirty ? "  (changed)" : "");
        if (!sEd.status.empty()) ImGui::TextColored(ImVec4(1.0f, 0.75f, 0.4f, 1.0f), "%s", sEd.status.c_str());
        if (sEd.part < (int)parts.size() && PartForm(g, parts[sEd.part])) { sEd.dirty = true; sEd.status.clear(); }
    } else if (!sEd.status.empty()) ImGui::TextWrapped("%s", sEd.status.c_str());
    ImGui::EndChild();
}

// No game data (--selftest): a patch read, changed and written keeps what the editor does not know.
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
    if (!fails) PortLog("selftest modtool parts: ok (a patch edited and saved keeps the rest)");
    return fails;
}
#endif
