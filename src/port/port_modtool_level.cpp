// PC port: the mod tool's level editor (docs/concepts/mod-tools.md). Beside the model view of a level's zone: the
// zone's objects (scene items), the picked one's position, turn and scale, saved into
// mods/<mod>/levels/<level file>.json (port_modlevel.cpp), which the game applies when it reads the zone. The view
// shows a copy of the zone with the edits written into it, as the game does it.
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

#include "imgui.h"
#include "port/port.h"
#include "port/port_modlevel.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"

namespace {

// at: its matrix in the zone; pos: the disc's position in it; centre, radius: of what it places, on the disc.
struct Object { u32 at; f32 pos[3]; u32 tris; f32 centre[3]; f32 radius; size_t item; };

struct Level {
    std::string file;                // the level file's name
    int zone = -1;
    const u8* disc = NULL;
    u32 size = 0;
    std::vector<Object> objects;
    std::vector<std::string> mods;
    std::string mod, status;
    std::vector<PortLevelEdit> edits;   // every edit of the mod's file for this level, other zones' too
    std::vector<u8> patched;
    int selected = -1;
    bool dirty = false, changed = true, focus = false;
    char newMod[48] = "";
};
Level sL;

u32 Be32At(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
f32 BeFAt(const u8* p) { const u32 v = Be32At(p); f32 f; memcpy(&f, &v, 4); return f; }

std::string FilePath(const std::string& mod) { return std::string(PortModsDir()) + "\\" + mod + "\\levels\\" + sL.file + ".json"; }

void Repatch() {
    sL.patched.assign(sL.disc, sL.disc + sL.size);
    for (const PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone) PortLevelPatch(sL.patched.data(), sL.size, e);
    sL.changed = true;
}

void LoadMod(const std::string& mod) {
    sL.mod = mod;
    sL.edits.clear();
    sL.dirty = false;
    sL.status.clear();
    if (FILE* f = fopen(FilePath(mod).c_str(), "rb")) {
        std::string text, error;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (1u << 22)) text.append(buf, n);
        fclose(f);
        if (!PortLevelParse(text.c_str(), &sL.edits, &error)) { sL.status = mod + ": " + error; sL.mod.clear(); }
    }
    Repatch();
}

void ListMods() {
    sL.mods.clear();
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((std::string(PortModsDir()) + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && fd.cFileName[0] != '.') sL.mods.push_back(fd.cFileName);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

// The objects of the zone: each scene item's matrix (+0x04), as MtZoneScan found them.
void ListObjects(const MtZone& z) {
    sL.objects.clear();
    for (size_t i = 0; i < z.itemAt.size() && i * 6 + 6 <= z.itemBox.size(); i++) {
        const u32 item = z.itemAt[i];
        const u32 at = Be32At(sL.disc + item + 4) - z.base;
        if ((at & 3) || (u64)at + 48 > sL.size) continue;
        bool known = false;
        for (const Object& o : sL.objects) known = known || o.at == at;
        const f32* box = &z.itemBox[i * 6];
        if (known || box[0] > box[3]) continue;
        Object o = {at, {BeFAt(sL.disc + at + 36), BeFAt(sL.disc + at + 40), BeFAt(sL.disc + at + 44)}, 0, {0, 0, 0}, 0, i};
        for (int k = 0; k < 3; k++) {
            o.centre[k] = (box[k] + box[k + 3]) * 0.5f;
            o.radius += (box[k + 3] - box[k]) * (box[k + 3] - box[k]);
        }
        o.radius = sqrtf(o.radius) * 0.5f;
        const u32 mesh = Be32At(sL.disc + item + 0x10) - z.base;
        if ((u64)mesh + 0x70 <= sL.size) {
            const u32 parts = Be32At(sL.disc + mesh + 0x6C);
            for (u32 k = 0; k < parts && k < 256 && (u64)mesh + 0x78 + 8 * k <= sL.size; k++) {
                const u32 batch = Be32At(sL.disc + mesh + 0x74 + 8 * k) - z.base;
                for (const MtBatch& b : z.batches) if (b.batch == batch && b.light < 0) o.tris += b.count / 3;
            }
        }
        sL.objects.push_back(o);
    }
}

// An object turns and scales about its middle, and is moved from where the disc has it. The file holds the matrix's
// new position instead: pos = middle + move - turned(middle - disc position).
void Arm(const Object& o, const PortLevelEdit& e, f32* arm) {
    for (int k = 0; k < 3; k++) arm[k] = o.centre[k] - o.pos[k];
    PortLevelTurn(e.turn, e.scale, arm);
}
void MoveOf(const Object& o, const PortLevelEdit& e, f32* move) {
    f32 arm[3];
    Arm(o, e, arm);
    for (int k = 0; k < 3; k++) move[k] = e.pos[k] + arm[k] - o.centre[k];
}
void SetMove(const Object& o, PortLevelEdit* e, const f32* move) {
    f32 arm[3];
    Arm(o, *e, arm);
    for (int k = 0; k < 3; k++) e->pos[k] = o.centre[k] + move[k] - arm[k];
}

PortLevelEdit* EditOf(const Object& o, bool create) {
    for (PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.at == o.at) return &e;
    if (!create) return NULL;
    PortLevelEdit e;
    e.zone = sL.zone;
    e.at = o.at;
    memcpy(e.pos, o.pos, sizeof(e.pos));
    memcpy(e.was, o.pos, sizeof(e.was));
    sL.edits.push_back(e);
    return &sL.edits.back();
}

bool SaveFile() {
    const std::string dir = std::string(PortModsDir()) + "\\" + sL.mod;
    CreateDirectoryA((dir + "\\levels").c_str(), NULL);
    const std::string path = FilePath(sL.mod), tmp = path + ".tmp", text = PortLevelWrite(sL.edits);
    FILE* f = fopen(tmp.c_str(), "wb");
    if (!f) return false;
    bool ok = fwrite(text.data(), 1, text.size(), f) == text.size();
    ok = fclose(f) == 0 && ok;
    return ok && MoveFileExA(tmp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}

bool NewMod(const char* name) {
    if (!name[0]) return false;
    for (const char* c = name; *c; c++)
        if (!isalnum((u8)*c) && !strchr(" _-", *c)) return false;
    const std::string dir = std::string(PortModsDir()) + "\\" + name;
    CreateDirectoryA(PortModsDir(), NULL);
    if (!CreateDirectoryA(dir.c_str(), NULL)) return false;
    FILE* f = fopen((dir + "\\mod.ini").c_str(), "wb");
    if (!f) return false;
    fprintf(f, "[mod]\nname = %s\ncategory = Levels\n", name);
    return fclose(f) == 0;
}

}  // namespace

const u8* MtLevelOpen(const std::string& file, int zone, const u8* disc, u32 size, const MtZone& z, int pick) {
    if (sL.file != file || sL.zone != zone || sL.disc != disc) {
        sL = Level();
        sL.file = file;
        sL.zone = zone;
        sL.disc = disc;
        sL.size = size;
        ListMods();
        // The mod that already edits this level, else the first one.
        std::string mod = sL.mods.empty() ? "" : sL.mods[0];
        for (const std::string& m : sL.mods)
            if (GetFileAttributesA(FilePath(m).c_str()) != INVALID_FILE_ATTRIBUTES) mod = m;
        if (!mod.empty()) LoadMod(mod);
        else Repatch();
        ListObjects(z);
        if (pick >= 0 && pick < (int)sL.objects.size()) { sL.selected = pick; sL.focus = true; }
    }
    return sL.patched.data();
}

bool MtLevelChanged(void) {
    const bool c = sL.changed;
    sL.changed = false;
    return c;
}

void MtLevelPanel(MtCamera* cam) {
    ImGui::SetNextItemWidth(170);
    if (ImGui::BeginCombo("mod", sL.mod.empty() ? "(pick one)" : sL.mod.c_str())) {
        for (const std::string& m : sL.mods)
            if (ImGui::Selectable(m.c_str(), m == sL.mod)) {
                if (sL.dirty) sL.status = "Save or revert first.";
                else LoadMod(m);
            }
        ImGui::EndCombo();
    }
    ImGui::SetNextItemWidth(170);
    ImGui::InputTextWithHint("##newlevelmod", "new mod's name", sL.newMod, sizeof(sL.newMod));
    ImGui::SameLine();
    if (ImGui::Button("Create")) {
        if (!NewMod(sL.newMod)) sL.status = "Letters, digits, spaces, _ or -, a name not in use.";
        else { sL.mods.push_back(sL.newMod); if (!sL.dirty) LoadMod(sL.newMod); sL.newMod[0] = 0; }
    }
    ImGui::BeginDisabled(!sL.dirty || sL.mod.empty());
    if (ImGui::Button("Save")) {
        if (SaveFile()) { sL.dirty = false; sL.status = "Saved. The game uses it when it next loads the level."; }
        else sL.status = "Cannot write " + FilePath(sL.mod);
    }
    ImGui::SameLine();
    if (ImGui::Button("Revert")) LoadMod(sL.mod);
    ImGui::EndDisabled();
    if (!sL.status.empty()) ImGui::TextWrapped("%s", sL.status.c_str());

    ImGui::SeparatorText("Object");
    if (sL.selected >= 0 && sL.selected < (int)sL.objects.size()) {
        const Object& o = sL.objects[sL.selected];
        PortLevelEdit* e = EditOf(o, false);
        PortLevelEdit v;
        if (e) v = *e;
        else memcpy(v.pos, o.pos, sizeof(v.pos));
        f32 move[3] = {0, 0, 0};
        if (e) MoveOf(o, *e, move);
        ImGui::Text("%d, matrix at 0x%X%s", sL.selected, o.at, e ? "  (changed)" : "");
        ImGui::TextDisabled("middle %.1f, %.1f, %.1f; size %.1f", o.centre[0], o.centre[1], o.centre[2], o.radius * 2);
        bool changed = false;
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat3("move", move, 0.05f, 0, 0, "%.2f");
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat3("turn", v.turn, 1.0f, -360, 360, "%.0f");
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat("scale", &v.scale, 0.01f, 0.05f, 20, "%.2f");
        ImGui::BeginDisabled(sL.mod.empty());
        if (changed && !sL.mod.empty()) {
            PortLevelEdit* mine = EditOf(o, true);
            memcpy(mine->turn, v.turn, sizeof(v.turn));
            mine->scale = v.scale;
            SetMove(o, mine, move);
            sL.dirty = true;
            Repatch();
        }
        if (e && ImGui::Button("Put back")) {
            sL.edits.erase(sL.edits.begin() + (e - sL.edits.data()));
            sL.dirty = true;
            Repatch();
        }
        ImGui::EndDisabled();
        if (ImGui::Button("Look at it")) sL.focus = true;
        ImGui::SameLine();
        if (ImGui::Button("Whole zone")) cam->pivotRadius = 0;
        if (sL.focus) {
            memcpy(cam->pivot, o.centre, sizeof(cam->pivot));
            f32 move[3] = {0, 0, 0};
            if (const PortLevelEdit* now = EditOf(o, false)) MoveOf(o, *now, move);
            for (int k = 0; k < 3; k++) cam->pivot[k] += move[k];
            cam->pivotRadius = o.radius > 0.5f ? o.radius * 1.4f : 0.7f;
            sL.focus = false;
        }
    } else ImGui::TextDisabled("Pick one below.");

    ImGui::SeparatorText("Objects of the zone");
    ImGui::BeginChild("objects");
    ImGuiListClipper clip;
    clip.Begin((int)sL.objects.size());
    while (clip.Step())
        for (int i = clip.DisplayStart; i < clip.DisplayEnd; i++) {
            const Object& o = sL.objects[i];
            char label[96];
            snprintf(label, sizeof(label), "%s%d  (%.1f, %.1f, %.1f)  %u tris##%d", EditOf(o, false) ? "* " : "", i, o.centre[0], o.centre[1], o.centre[2], o.tris, i);
            if (ImGui::Selectable(label, sL.selected == i)) { sL.selected = i; if (cam->pivotRadius > 0) sL.focus = true; }
        }
    ImGui::EndChild();
}

// Where the picked object is now, for the mark in the view; false when none is picked.
bool MtLevelMarker(const MtZone& z, f32* pos) {
    if (sL.selected < 0 || sL.selected >= (int)sL.objects.size()) return false;
    const size_t i = sL.objects[sL.selected].item;
    if (i * 6 + 6 > z.itemBox.size()) return false;
    for (int k = 0; k < 3; k++) pos[k] = (z.itemBox[i * 6 + k] + z.itemBox[i * 6 + k + 3]) * 0.5f;
    return true;
}
#endif
