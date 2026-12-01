// PC port: the mod tool's level editor (docs/concepts/mod-tools.md). Beside the model view of a level's zone: the
// zone's objects (scene items), the picked one's position, turn and scale, copies and removals, saved into
// mods/<mod>/levels/<level file>.json (port_modlevel.cpp), which the game applies when it reads the zone, or into
// the file of one of the mod's rooms made of this level (port_modrooms.cpp). The view
// shows a copy of the zone with the edits written into it, as the game does it.
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "imgui.h"
#include "port/port.h"
#include "port/port_modlevel.h"
#include "port/port_modrooms.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"
#include "port/port_theme.h"
#include "port/sir_loader.h"

namespace {

// at: its matrix in the zone; pos: the disc's position in it; centre, radius: of what it places, on the disc.
struct Object { u32 at; f32 pos[3]; u32 tris; f32 centre[3]; f32 radius; std::vector<u32> items; };

// A light of the zone, as the disc has it.
struct Light { u32 at; int kind; f32 pos[3], falloff[3], dir[3], color[3]; };

// A place: where something of the level is (and for some, how it is turned: three more floats, in radians).
struct Place { std::string what; u32 at, turnAt; f32 pos[3], turn[3]; };

struct Level {
    std::vector<Place> places;
    int place = -1;
    int tab = 0;                     // 0 scene objects, 1 lights, 2 places
    int wantTab = 0;                 // headless captures
    std::vector<Light> lights;
    int light = -1;                  // the picked light; the marker is on it while the Lights tab is open

    std::string file;                // the level file's name
    int zone = -1;
    const u8* disc = NULL;
    u32 size = 0;
    u32 base = 0;                    // the zone's Wii address
    std::vector<Object> objects;
    std::vector<std::string> mods;
    std::string mod, status;
    std::vector<std::string> rooms;     // the mod's rooms made of this level
    std::string room;                   // whose file is edited, "": the level's own
    std::vector<PortLevelEdit> edits;   // every edit of the mod's file for this level, other zones' too
    std::vector<u8> patched;
    std::vector<std::pair<size_t, u32>> copies;   // added objects shown: edit index -> its first item in `patched`
    int selected = -1;
    int copy = -1;                   // the picked added object (an index into edits), -1: an object of the disc
    bool dirty = false, changed = true, focus = false;
    std::string refused;             // a mod whose level file could not be read: not tried again every frame
};
Level sL;

u32 Be32At(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
f32 BeFAt(const u8* p) { const u32 v = Be32At(p); f32 f; memcpy(&f, &v, 4); return f; }

std::string FilePath(const std::string& mod) {
    return std::string(PortModsDir()) + "\\" + mod + "\\levels\\" + (sL.room.empty() ? sL.file : sL.room) + ".json";
}

// The rooms of the mod's rooms.json whose base is the level of the open file ("castle_library.sir").
void ListRooms(const std::string& mod) {
    sL.rooms.clear();
    std::string stem = sL.file.substr(0, sL.file.rfind('.'));
    const size_t slash = stem.find_last_of("/\\");
    if (slash != std::string::npos) stem.erase(0, slash + 1);
    for (char& c : stem) c = (char)tolower((unsigned char)c);
    if (FILE* f = fopen((std::string(PortModsDir()) + "\\" + mod + "\\rooms.json").c_str(), "rb")) {
        std::string text, error;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (1u << 20)) text.append(buf, n);
        fclose(f);
        std::vector<PortRoomDef> rooms;
        std::vector<PortHotspotDef> spots;
        if (PortRoomsParse(text.c_str(), mod.c_str(), &rooms, &spots, &error))
            for (const PortRoomDef& r : rooms)
                if (r.base == stem) sL.rooms.push_back(r.id);
    }
    bool still = false;
    for (const std::string& r : sL.rooms) still = still || r == sL.room;
    if (!still) sL.room.clear();
}

void PutBe(u8* p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }

// The zone as the game will have it: moved matrices, removed items without a mesh, and behind the disc's bytes the
// added objects' items and matrices (the view finds items by what they point at).
void Repatch() {
    sL.patched.assign(sL.disc, sL.disc + sL.size);
    sL.copies.clear();
    for (const PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.kind == PORT_LEVEL_MOVE) PortLevelPatch(sL.patched.data(), sL.size, e);
    for (size_t i = 0; i < sL.edits.size(); i++) {
        const PortLevelEdit e = sL.edits[i];
        if (e.zone != sL.zone || e.kind != PORT_LEVEL_ADD || !sL.base || (u64)e.at + 48 > sL.size) continue;
        // As the game makes it: the original's matrix (moved, if the mod moves it) turned, scaled and offset.
        u8 matrix[PORT_LEVEL_MATRIX_SIZE] = {};
        for (int b = 0; b < 4; b++) {
            f32 v[3] = {BeFAt(&sL.patched[e.at + b * 12]), BeFAt(&sL.patched[e.at + b * 12 + 4]), BeFAt(&sL.patched[e.at + b * 12 + 8])};
            if (b < 3) PortLevelTurn(e.turn, e.scale, v);
            for (int k = 0; k < 3; k++) {
                if (b == 3) v[k] += e.pos[k];
                u32 w;
                memcpy(&w, &v[k], 4);
                PutBe(matrix + b * 12 + k * 4, w);
                PutBe(matrix + 48 + b * 12 + k * 4, w);
            }
        }
        const u32 mat = (u32)(sL.patched.size() + 31) & ~31u;
        sL.patched.resize(mat + sizeof(matrix));
        memcpy(&sL.patched[mat], matrix, sizeof(matrix));
        bool first = true;
        for (u32 item : e.items) {
            if ((u64)item + PORT_LEVEL_ITEM_SIZE > sL.size) continue;
            const u32 at = (u32)(sL.patched.size() + 31) & ~31u;
            sL.patched.resize(at + PORT_LEVEL_ITEM_SIZE);
            memcpy(&sL.patched[at], sL.disc + item, PORT_LEVEL_ITEM_SIZE);
            PutBe(&sL.patched[at + 4], sL.base + mat);
            if (first) sL.copies.push_back({i, at});
            first = false;
        }
    }
    for (const PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.kind == PORT_LEVEL_REMOVE)
            for (u32 item : e.items)
                if ((u64)item + 0x14 <= sL.size) PutBe(&sL.patched[item + 0x10], 0);
    sL.changed = true;
}

void LoadMod(const std::string& mod) {
    sL.mod = mod;
    ListRooms(mod);
    sL.edits.clear();
    sL.copy = -1;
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
        for (Object& o : sL.objects)
            if (o.at == at) { o.items.push_back(item); known = true; }
        const f32* box = &z.itemBox[i * 6];
        if (known || box[0] > box[3]) continue;
        Object o = {at, {BeFAt(sL.disc + at + 36), BeFAt(sL.disc + at + 40), BeFAt(sL.disc + at + 44)}, 0, {0, 0, 0}, 0, {item}};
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
// A copy's file position is its offset from the original, so the original's disc position drops out.
void MoveOf(const Object& o, const PortLevelEdit& e, f32* move) {
    f32 arm[3];
    Arm(o, e, arm);
    for (int k = 0; k < 3; k++) move[k] = e.pos[k] + arm[k] - (e.kind == PORT_LEVEL_ADD ? o.centre[k] - o.pos[k] : o.centre[k]);
}
void SetMove(const Object& o, PortLevelEdit* e, const f32* move) {
    f32 arm[3];
    Arm(o, *e, arm);
    for (int k = 0; k < 3; k++) e->pos[k] = (e->kind == PORT_LEVEL_ADD ? o.centre[k] - o.pos[k] : o.centre[k]) + move[k] - arm[k];
}

// The zone's lights: records of kind 0-4 whose links (next, previous, list) lead into the zone.
void ListLights() {
    sL.lights.clear();
    for (u32 r = 0; sL.base && r + PORT_LEVEL_LIGHT_SIZE <= sL.size; r += 4) {
        const u8* p = sL.disc + r;
        const u32 kind = (u32)p[0x10] << 8 | p[0x11], flags = (u32)p[0x12] << 8 | p[0x13];
        if (kind < 1 || kind > 3 || flags > 0x100) continue;
        const u32 next = Be32At(p + 4), prev = Be32At(p + 8), list = Be32At(p + 0xC);
        auto inside = [&](u32 w) { return w == 0 || (w >= sL.base && w - sL.base < sL.size); };
        if (!list || !inside(list) || !inside(next) || !inside(prev)) continue;
        bool sane = true;
        for (u32 k = 0x14; k < PORT_LEVEL_LIGHT_SIZE; k += 4) {
            const f32 v = BeFAt(p + k);
            sane = sane && v == v && fabsf(v) < 1e5f && (v == 0 || fabsf(v) > 1e-6f);
        }
        if (!sane) continue;
        Light l;
        l.at = r;
        l.kind = (int)kind;
        for (int i = 0; i < 3; i++) {
            l.pos[i] = BeFAt(p + 0x20 + i * 4);
            l.falloff[i] = BeFAt(p + 0x2C + i * 4);
            l.dir[i] = BeFAt(p + 0x38 + i * 4);
            l.color[i] = BeFAt(p + 0x44 + i * 4);
        }
        sL.lights.push_back(l);
        r += PORT_LEVEL_LIGHT_SIZE - 4;
    }
}

PortLevelEdit* LightEdit(const Light& l, bool create) {
    for (PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.at == l.at && e.kind == PORT_LEVEL_LIGHT) return &e;
    if (!create) return NULL;
    PortLevelEdit e;
    e.kind = PORT_LEVEL_LIGHT;
    e.zone = sL.zone;
    e.at = l.at;
    memcpy(e.was, l.pos, sizeof(e.was));
    sL.edits.push_back(e);
    return &sL.edits.back();
}

bool Sane(u32 at) {
    if ((at & 3) || (u64)at + 12 > sL.size) return false;
    for (int i = 0; i < 3; i++) {
        const f32 v = BeFAt(sL.disc + at + i * 4);
        if (!(v == v && fabsf(v) < 1e6f)) return false;
    }
    return true;
}

void AddPlace(const char* what, int number, u32 at, u32 turnAt) {
    if (!Sane(at) || (turnAt && !Sane(turnAt))) return;
    for (const Place& p : sL.places) if (p.at == at) return;
    Place p = {};
    char name[64];
    snprintf(name, sizeof(name), "%s %d", what, number);
    p.what = name;
    p.at = at;
    p.turnAt = turnAt;
    for (int i = 0; i < 3; i++) {
        p.pos[i] = BeFAt(sL.disc + at + i * 4);
        if (turnAt) p.turn[i] = BeFAt(sL.disc + turnAt + i * 4);
    }
    sL.places.push_back(p);
}

// The zone's places, found with the loader's own list of what the level header leads to in this zone. `header` is
// the level's header block as on the disc.
void ListPlaces(const u8* header, u32 headerSize) {
    sL.places.clear();
    if (!header || !headerSize || !sL.base) return;
    std::vector<u8> hdr(header, header + headerSize);
    const u32 hdrBase = LevelHeaderWiiBase(hdr.data(), headerSize);
    static SirReloc reloc;
    SirRelocInit(&reloc, NULL, NULL);
    if (!hdrBase) return;
    SirRelocAddRange(&reloc, hdrBase, headerSize, hdr.data());
    SirRelocAddRange(&reloc, 0x90000000u, 0x04000000u, (u8*)(uintptr_t)0x90000000u);
    if (LevelHeaderConvert(&reloc, hdr.data(), headerSize) != SIR_OK) return;
    LevelZoneRoots roots;
    if (!LevelZoneRootsCollect(hdr.data(), headerSize, (const u8*)(uintptr_t)sL.base, sL.size, sL.base, NULL, &roots)) return;   // not read through
    // An address of the zone as an offset, 0 when it lies elsewhere.
    auto off = [&](u32 addr, u32 need) -> u32 { return addr >= sL.base && (u64)(addr - sL.base) + need <= sL.size ? addr - sL.base : 0; };
    auto word = [&](u32 at) { return Be32At(sL.disc + at); };
    for (u32 i = 0; i < roots.entityCount; i++) {
        const u32 e = off(roots.entities[i], 0x1B4);
        if (!e) continue;
        const u32 record = off(word(e + 4), 0x40);
        const int type = record ? sL.disc[record + 0x34] : -1;
        const char* what = type == 6 || type == 0x0C || type == 0x0F || type == 0x10 ? "prop" : type == 8 ? "trigger" :
                           type == 9 ? "timed trigger" : "entity";
        AddPlace(what, (int)i, e + 0xC8, e + 0xD4);
    }
    if (const u32 locators = off(roots.locators, roots.locatorCount * 0x20))
        for (u32 i = 0; i < roots.locatorCount && i < 4096; i++) AddPlace("locator", (int)i, locators + i * 0x20 + 8, locators + i * 0x20 + 0x14);
    if (const u32 junctions = off(roots.junctions, roots.junctionCount * 4))
        for (u32 i = 0; i < roots.junctionCount && i < 1024; i++) {
            const u32 j = off(word(junctions + i * 4), 0xDC);
            if (!j) continue;
            const u32 count = word(j + 0xD8);
            for (u32 k = 0; k < count && k < 12; k++) AddPlace("junction point", (int)(i * 100 + k), j + 0x18 + k * 0x10, 0);
        }
    // Camera sources: the zone slots' lists of objects; +0x0C how many boundary nodes, +0x10 the nodes.
    int node = 0;
    for (u32 i = 0; i < roots.slotObjectCount; i++) {
        const u32 count = roots.slotObjects[i * 2 + 1], list = off(roots.slotObjects[i * 2], count * 4);
        for (u32 k = 0; list && k < count && k < 256; k++) {
            const u32 o = off(word(list + k * 4), 0x64);
            if (!o) continue;
            const u32 n = word(o + 0x0C), nodes = n && n < 256 ? off(word(o + 0x10), n * 0x14) : 0;
            for (u32 m = 0; nodes && m < n; m++) AddPlace("camera node", node++, nodes + m * 0x14 + 4, 0);
        }
    }
    LevelZoneRootsFree(&roots);
}

// The edit of the three floats at `at` (position or turn), made when `create`.
PortLevelEdit* PointEdit(u32 at, const f32* was, bool create) {
    for (PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.at == at && e.kind == PORT_LEVEL_POINT) return &e;
    if (!create) return NULL;
    PortLevelEdit e;
    e.kind = PORT_LEVEL_POINT;
    e.zone = sL.zone;
    e.at = at;
    memcpy(e.was, was, sizeof(e.was));
    memcpy(e.pos, was, sizeof(e.pos));
    sL.edits.push_back(e);
    return &sL.edits.back();
}

const char* LightKind(int kind) { return kind == 1 ? "point" : kind == 2 ? "spot" : kind == 3 ? "ambient" : "other"; }

PortLevelEdit* EditOf(const Object& o, bool create, int kind = PORT_LEVEL_MOVE) {
    for (PortLevelEdit& e : sL.edits)
        if (e.zone == sL.zone && e.at == o.at && e.kind == kind) return &e;
    if (!create) return NULL;
    PortLevelEdit e;
    e.kind = kind;
    if (kind != PORT_LEVEL_MOVE) e.items = o.items;
    e.zone = sL.zone;
    e.at = o.at;
    memcpy(e.pos, o.pos, sizeof(e.pos));
    memcpy(e.was, o.pos, sizeof(e.was));
    sL.edits.push_back(e);
    return &sL.edits.back();
}

int ObjectAt(u32 at) {
    for (size_t i = 0; i < sL.objects.size(); i++) if (sL.objects[i].at == at) return (int)i;
    return -1;
}

// A copy of object `o`, beside it so that it can be seen.
void AddCopy(const Object& o) {
    PortLevelEdit e;
    e.kind = PORT_LEVEL_ADD;
    e.items = o.items;
    e.zone = sL.zone;
    e.at = o.at;
    memcpy(e.was, o.pos, sizeof(e.was));
    e.pos[0] = o.radius > 0.5f ? o.radius : 0.5f;
    sL.edits.push_back(e);
    sL.copy = (int)sL.edits.size() - 1;
    sL.dirty = true;
    Repatch();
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

}  // namespace

const u8* MtLevelOpen(const std::string& file, int zone, const u8* disc, u32* size_, const u8* header, u32 headerSize,
                      const MtZone& z, int pick) {
    const u32 size = *size_;
    if (sL.file != file || sL.zone != zone || sL.disc != disc) {
        sL = Level();
        sL.file = file;
        sL.zone = zone;
        sL.disc = disc;
        sL.size = size;
        sL.base = z.base;
        ListMods();
        // The mod the tool works on (the top bar); with none picked yet, the one that already edits this level, else the first.
        std::string mod = MtActiveMod();
        if (mod.empty()) {
            mod = sL.mods.empty() ? "" : sL.mods[0];
            for (const std::string& m : sL.mods)
                if (GetFileAttributesA(FilePath(m).c_str()) != INVALID_FILE_ATTRIBUTES) mod = m;
        }
        // Headless tests: PORT_MODTOOL_ROOM picks the room whose file is edited.
        if (const char* room = getenv("PORT_MODTOOL_ROOM")) sL.room = room;
        if (!mod.empty()) LoadMod(mod);
        else Repatch();
        if (MtActiveMod().empty() && !sL.mod.empty()) MtSetActiveMod(sL.mod);
        // The list is of the disc's objects: the zone is scanned as it is, not as the mod leaves it.
        MtZone plain;
        MtZoneScan(disc, size, &plain, NULL);
        ListObjects(plain);
        ListLights();
        ListPlaces(header, headerSize);
        if (pick >= 0 && pick < (int)sL.objects.size()) { sL.selected = pick; sL.focus = true; }
        // Headless tests: PORT_MODTOOL_LEVELDO="copy" or "remove" does that to the picked object, "remove-all" to every one.
        // "light-red" turns every light's colour red, as bright as it was; "light" picks light number `pick`.
        const char* test = getenv("PORT_MODTOOL_LEVELDO");
        if (test && !strncmp(test, "light", 5) && !sL.mod.empty()) {
            if (!strcmp(test, "light-red")) {
                for (const Light& l : sL.lights) {
                    PortLevelEdit* e = LightEdit(l, true);
                    e->color[0] = l.color[0] > l.color[1] ? (l.color[0] > l.color[2] ? l.color[0] : l.color[2]) : (l.color[1] > l.color[2] ? l.color[1] : l.color[2]);
                    e->color[1] = e->color[2] = 0;
                    e->has |= PORT_LEVEL_HAS_COLOR;
                }
                sL.dirty = true;
                Repatch();
                if (SaveFile()) sL.dirty = false;
            }
            if (pick >= 0 && pick < (int)sL.lights.size()) { sL.light = pick; sL.tab = sL.wantTab = 1; sL.focus = true; }
        }
        // "places-<name>": every place whose name starts with <name> is moved by 1.5 along x and z.
        else if (test && !strncmp(test, "places-", 7) && !sL.mod.empty()) {
            int moved = 0;
            for (const Place& p : sL.places) {
                if (strncmp(p.what.c_str(), test + 7, strlen(test + 7))) continue;
                PortLevelEdit* e = PointEdit(p.at, p.pos, true);
                e->pos[0] = p.pos[0] + 1.5f;
                e->pos[2] = p.pos[2] + 1.5f;
                moved++;
            }
            PortLog("modtool: %d of %u places moved", moved, (u32)sL.places.size());
            sL.dirty = true;
            if (SaveFile()) sL.dirty = false;
            sL.tab = sL.wantTab = 2;
            if (pick >= 0 && pick < (int)sL.places.size()) { sL.place = pick; sL.focus = true; }
        }
        else if (test && sL.selected >= 0 && !sL.mod.empty()) {
            const Object& o = sL.objects[sL.selected];
            if (!strcmp(test, "copy")) AddCopy(o);
            else if (!strcmp(test, "remove")) { EditOf(o, true, PORT_LEVEL_REMOVE); sL.dirty = true; Repatch(); }
            else if (!strcmp(test, "remove-all")) {
                for (const Object& each : sL.objects) EditOf(each, true, PORT_LEVEL_REMOVE);
                sL.dirty = true;
                Repatch();
            }
            if (SaveFile()) sL.dirty = false;
        }
    }
    *size_ = (u32)sL.patched.size();
    return sL.patched.data();
}

bool MtLevelChanged(void) {
    const bool c = sL.changed;
    sL.changed = false;
    return c;
}

namespace {

void LightPanel(MtCamera* cam) {
    if (sL.lights.empty()) { ImGui::TextDisabled("This zone has no lights."); return; }
    ImGui::TextWrapped("The view here has its own light: changes to lights show in the game.");
    if (sL.light >= 0 && sL.light < (int)sL.lights.size()) {
        const Light& l = sL.lights[sL.light];
        PortLevelEdit* e = LightEdit(l, false);
        f32 pos[3], falloff[3], dir[3], color[3];
        memcpy(pos, e && (e->has & PORT_LEVEL_HAS_POS) ? e->pos : l.pos, sizeof(pos));
        memcpy(falloff, e && (e->has & PORT_LEVEL_HAS_FALLOFF) ? e->falloff : l.falloff, sizeof(falloff));
        memcpy(dir, e && (e->has & PORT_LEVEL_HAS_DIR) ? e->dir : l.dir, sizeof(dir));
        memcpy(color, e && (e->has & PORT_LEVEL_HAS_COLOR) ? e->color : l.color, sizeof(color));
        ImGui::Text("%d, %s light at 0x%X%s", sL.light, LightKind(l.kind), l.at, e ? "  (changed)" : "");
        ImGui::BeginDisabled(sL.mod.empty());
        u32 changed = 0;
        ImGui::SetNextItemWidth(210);
        if (ImGui::ColorEdit3("colour", color, ImGuiColorEditFlags_Float | ImGuiColorEditFlags_HDR)) changed |= PORT_LEVEL_HAS_COLOR;
        if (l.kind != 3) {
            ImGui::SetNextItemWidth(210);
            if (ImGui::DragFloat3("position", pos, 0.05f, 0, 0, "%.2f")) changed |= PORT_LEVEL_HAS_POS;
            ImGui::SetNextItemWidth(210);
            if (ImGui::DragFloat3("falloff", falloff, 0.005f, 0, 100, "%.3f")) changed |= PORT_LEVEL_HAS_FALLOFF;
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("a, b, c: at distance d the light weakens as a + b*d + c*d*d grows.\nAll zero switches it off.");
        }
        if (l.kind == 2) {
            ImGui::SetNextItemWidth(210);
            if (ImGui::DragFloat3("direction", dir, 0.01f, -1, 1, "%.2f")) changed |= PORT_LEVEL_HAS_DIR;
        }
        if (changed && !sL.mod.empty()) {
            PortLevelEdit* mine = LightEdit(l, true);
            mine->has |= changed;
            memcpy(mine->pos, pos, sizeof(pos));
            memcpy(mine->falloff, falloff, sizeof(falloff));
            memcpy(mine->dir, dir, sizeof(dir));
            memcpy(mine->color, color, sizeof(color));
            sL.dirty = true;
        }
        if (e && ImGui::Button("Put back")) {
            sL.edits.erase(sL.edits.begin() + (e - sL.edits.data()));
            sL.dirty = true;
        }
        ImGui::EndDisabled();
        if (l.kind != 3 && ImGui::Button("Look at it")) sL.focus = true;
        Tip("Turns the camera around it.");
        if (sL.focus && l.kind != 3) {
            memcpy(cam->pivot, pos, sizeof(cam->pivot));
            cam->pivotRadius = 3;
            sL.focus = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Whole zone")) cam->pivotRadius = 0;
        Tip("The camera turns around the whole zone again.");
    } else Wrapped(kDim, "Pick one in the list below to change it. It is ringed in the view.");
    Heading("Lights of the zone");
    ImGui::BeginChild("lights");
    for (int i = 0; i < (int)sL.lights.size(); i++) {
        const Light& l = sL.lights[i];
        char label[96];
        snprintf(label, sizeof(label), "%s%d  %s  (%.1f, %.1f, %.1f)##l%d", LightEdit(l, false) ? "* " : "", i, LightKind(l.kind), l.pos[0], l.pos[1], l.pos[2], i);
        if (ImGui::Selectable(label, sL.light == i)) { sL.light = i; if (cam->pivotRadius > 0) sL.focus = true; }
    }
    ImGui::EndChild();
}

void PlacePanel(MtCamera* cam) {
    if (sL.places.empty()) { ImGui::TextDisabled("This zone has no places the editor knows."); return; }
    if (sL.place >= 0 && sL.place < (int)sL.places.size()) {
        const Place& p = sL.places[sL.place];
        const PortLevelEdit* moved = PointEdit(p.at, p.pos, false);
        const PortLevelEdit* turned = p.turnAt ? PointEdit(p.turnAt, p.turn, false) : NULL;
        f32 pos[3], turn[3];
        memcpy(pos, moved ? moved->pos : p.pos, sizeof(pos));
        memcpy(turn, turned ? turned->pos : p.turn, sizeof(turn));
        ImGui::Text("%s at 0x%X%s", p.what.c_str(), p.at, moved || turned ? "  (changed)" : "");
        ImGui::BeginDisabled(sL.mod.empty());
        ImGui::SetNextItemWidth(210);
        if (ImGui::DragFloat3("position", pos, 0.05f, 0, 0, "%.2f") && !sL.mod.empty()) {
            memcpy(PointEdit(p.at, p.pos, true)->pos, pos, sizeof(pos));
            sL.dirty = true;
        }
        if (p.turnAt) {
            ImGui::SetNextItemWidth(210);
            if (ImGui::DragFloat3("rotation", turn, 0.02f, -7, 7, "%.2f") && !sL.mod.empty()) {
                memcpy(PointEdit(p.turnAt, p.turn, true)->pos, turn, sizeof(turn));
                sL.dirty = true;
            }
        }
        if ((moved || turned) && ImGui::Button("Put back")) {
            for (size_t i = sL.edits.size(); i-- > 0;)
                if (sL.edits[i].zone == sL.zone && sL.edits[i].kind == PORT_LEVEL_POINT && (sL.edits[i].at == p.at || (p.turnAt && sL.edits[i].at == p.turnAt)))
                    sL.edits.erase(sL.edits.begin() + i);
            sL.dirty = true;
        }
        ImGui::EndDisabled();
        if (ImGui::Button("Look at it")) sL.focus = true;
        Tip("Turns the camera around it.");
        ImGui::SameLine();
        if (ImGui::Button("Whole zone")) cam->pivotRadius = 0;
        Tip("The camera turns around the whole zone again.");
        if (sL.focus) {
            memcpy(cam->pivot, pos, sizeof(cam->pivot));
            cam->pivotRadius = 3;
            sL.focus = false;
        }
    } else Wrapped(kDim, "Pick one in the list below to change it. It is ringed in the view.");
    Heading("Places of the zone");
    ImGui::BeginChild("places");
    ImGuiListClipper clip;
    clip.Begin((int)sL.places.size());
    while (clip.Step())
        for (int i = clip.DisplayStart; i < clip.DisplayEnd; i++) {
            const Place& p = sL.places[i];
            const bool changed = PointEdit(p.at, p.pos, false) || (p.turnAt && PointEdit(p.turnAt, p.turn, false));
            char label[112];
            snprintf(label, sizeof(label), "%s%s  (%.1f, %.1f, %.1f)##p%d", changed ? "* " : "", p.what.c_str(), p.pos[0], p.pos[1], p.pos[2], i);
            if (ImGui::Selectable(label, sL.place == i)) { sL.place = i; if (cam->pivotRadius > 0) sL.focus = true; }
        }
    ImGui::EndChild();
}

}  // namespace

bool MtLevelDirty(void) { return sL.dirty; }

bool MtLevelSave(void) {
    if (!sL.dirty || sL.mod.empty()) return false;
    const bool ok = SaveFile();
    if (ok) { sL.dirty = false; sL.status = "Saved. The game uses it when it next loads the level."; }
    else sL.status = "Cannot write " + FilePath(sL.mod);
    return ok;
}

void MtLevelPanel(MtCamera* cam) {
    // The changes go into the mod the tool works on (the top bar).
    {
        const std::string act = MtActiveMod();
        if (!act.empty() && act != sL.mod && act != sL.refused && !sL.dirty) {
            LoadMod(act);
            if (sL.mod != act) sL.refused = act;
        }
    }
    ImGui::BeginDisabled(!sL.dirty || sL.mod.empty());
    if (sL.dirty) ImGui::PushStyleColor(ImGuiCol_Button, Col(kGreenD, 0.55f));
    if (IconButton("save", ICON_SAVE, "Save")) MtLevelSave();
    if (sL.dirty) ImGui::PopStyleColor();
    Tip("Writes the changes to this level into the mod. The game uses them the next time it loads the level.", "Ctrl+S");
    ImGui::SameLine();
    if (IconButton("revert", ICON_UNDO, "Revert")) LoadMod(sL.mod);
    Tip("Throws away what you changed since the last save.");
    ImGui::EndDisabled();
    if (sL.mod.empty()) Wrapped(kCopper, "Pick or make your mod first: \"Working on\" in the top bar, or the + beside it.");
    else if (sL.dirty) ImGui::TextColored(kCopper, "Changed, not saved yet");
    else ImGui::TextDisabled("Saved into %s", sL.mod.c_str());
    if (!sL.rooms.empty()) {
        // The level's own changes, or those of a room made of it. Not while there are changes to lose.
        const char* shown = sL.room.empty() ? "the level itself" : sL.room.c_str();
        ImGui::BeginDisabled(sL.dirty);
        ImGui::SetNextItemWidth(210);
        if (ImGui::BeginCombo("Saves to", shown)) {
            for (int i = -1; i < (int)sL.rooms.size(); i++) {
                const std::string id = i < 0 ? std::string() : sL.rooms[i];
                if (ImGui::Selectable(i < 0 ? "the level itself" : id.c_str(), id == sL.room) && id != sL.room) {
                    sL.room = id;
                    LoadMod(sL.mod);
                    break;
                }
            }
            ImGui::EndCombo();
        }
        ImGui::EndDisabled();
        Tip("A mod room has its own file (levels/<room>.json): its changes show only in that room.");
    }
    if (!sL.status.empty()) Wrapped(sL.status.compare(0, 5, "Saved") ? kCopper : kGreen, sL.status.c_str());

    if (ImGui::BeginTabBar("leveledit")) {
        // Headless captures: the tab the test option asked for stays picked.
        const int want = getenv("PORT_MODTOOL_LEVELDO") ? sL.wantTab : -1;
        const char* names[3] = {"Scene objects", "Lights", "Places"};
        for (int i = 0; i < 3; i++)
            if (ImGui::BeginTabItem(names[i], NULL, want == i ? ImGuiTabItemFlags_SetSelected : 0)) {
                if (want < 0 || want == i) sL.tab = i;
                ImGui::EndTabItem();
            }
        ImGui::EndTabBar();
    }
    if (sL.tab == 1) { LightPanel(cam); return; }
    if (sL.tab == 2) { PlacePanel(cam); return; }
    Heading("Object");
    if (sL.copy >= (int)sL.edits.size()) sL.copy = -1;
    if (sL.selected >= 0 && sL.selected < (int)sL.objects.size()) {
        const Object& o = sL.objects[sL.selected];
        const bool added = sL.copy >= 0;
        const bool removed = !added && EditOf(o, false, PORT_LEVEL_REMOVE);
        PortLevelEdit* e = added ? &sL.edits[sL.copy] : EditOf(o, false);
        PortLevelEdit v;
        if (e) v = *e;
        else memcpy(v.pos, o.pos, sizeof(v.pos));
        if (added) v.kind = PORT_LEVEL_ADD;
        f32 move[3] = {0, 0, 0};
        if (e) MoveOf(o, *e, move);
        ImGui::Text("%s%d, matrix at 0x%X%s", added ? "copy of " : "", sL.selected, o.at,
                    removed ? "  (removed)" : added ? "" : e ? "  (changed)" : "");
        ImGui::TextDisabled("middle %.1f, %.1f, %.1f; size %.1f", o.centre[0], o.centre[1], o.centre[2], o.radius * 2);
        bool changed = false;
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat3("move", move, 0.05f, 0, 0, "%.2f");
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat3("turn", v.turn, 1.0f, -360, 360, "%.0f");
        ImGui::SetNextItemWidth(210);
        changed |= ImGui::DragFloat("scale", &v.scale, 0.01f, 0.05f, 20, "%.2f");
        ImGui::BeginDisabled(sL.mod.empty());
        if (changed && !sL.mod.empty() && !removed) {
            PortLevelEdit* mine = added ? e : EditOf(o, true);
            memcpy(mine->turn, v.turn, sizeof(v.turn));
            mine->scale = v.scale;
            SetMove(o, mine, move);
            sL.dirty = true;
            Repatch();
        }
        if (added) {
            if (ImGui::Button("Delete copy")) {
                sL.edits.erase(sL.edits.begin() + sL.copy);
                sL.copy = -1;
                sL.dirty = true;
                Repatch();
            }
        } else {
            if (ImGui::Button("Copy")) AddCopy(o);
            Tip("Adds a second one beside it, with its own place, turn and size.");
            ImGui::SameLine();
            if (!removed && ImGui::Button("Remove")) { EditOf(o, true, PORT_LEVEL_REMOVE); sL.dirty = true; Repatch(); }
            PortLevelEdit* undo = removed ? EditOf(o, false, PORT_LEVEL_REMOVE) : EditOf(o, false);
            if (undo) {
                if (!removed) ImGui::SameLine();
                if (ImGui::Button("Put back")) {
                    sL.edits.erase(sL.edits.begin() + (undo - sL.edits.data()));
                    sL.dirty = true;
                    Repatch();
                }
            }
        }
        ImGui::EndDisabled();
        if (ImGui::Button("Look at it")) sL.focus = true;
        Tip("Turns the camera around it.");
        ImGui::SameLine();
        if (ImGui::Button("Whole zone")) cam->pivotRadius = 0;
        Tip("The camera turns around the whole zone again.");
        if (sL.focus) {
            memcpy(cam->pivot, o.centre, sizeof(cam->pivot));
            f32 move[3] = {0, 0, 0};
            if (const PortLevelEdit* now = sL.copy >= 0 ? &sL.edits[sL.copy] : EditOf(o, false)) MoveOf(o, *now, move);
            for (int k = 0; k < 3; k++) cam->pivot[k] += move[k];
            cam->pivotRadius = o.radius > 0.5f ? o.radius * 1.4f : 0.7f;
            sL.focus = false;
        }
    } else Wrapped(kDim, "Pick one in the list below to change it. It is ringed in the view.");

    Heading("Objects of the zone");
    ImGui::BeginChild("objects");
    for (size_t i = 0; i < sL.edits.size(); i++) {           // the added ones first
        const PortLevelEdit& e = sL.edits[i];
        const int from = e.zone == sL.zone && e.kind == PORT_LEVEL_ADD ? ObjectAt(e.at) : -1;
        if (from < 0) continue;
        char label[96];
        snprintf(label, sizeof(label), "+ copy of %d##c%d", from, (int)i);
        if (ImGui::Selectable(label, sL.copy == (int)i)) { sL.copy = (int)i; sL.selected = from; if (cam->pivotRadius > 0) sL.focus = true; }
    }
    ImGuiListClipper clip;
    clip.Begin((int)sL.objects.size());
    while (clip.Step())
        for (int i = clip.DisplayStart; i < clip.DisplayEnd; i++) {
            const Object& o = sL.objects[i];
            char label[96];
            snprintf(label, sizeof(label), "%s%d  (%.1f, %.1f, %.1f)  %u tris##%d",
                     EditOf(o, false, PORT_LEVEL_REMOVE) ? "x " : EditOf(o, false) ? "* " : "", i, o.centre[0], o.centre[1], o.centre[2], o.tris, i);
            if (ImGui::Selectable(label, sL.selected == i && sL.copy < 0)) { sL.selected = i; sL.copy = -1; if (cam->pivotRadius > 0) sL.focus = true; }
        }
    ImGui::EndChild();
}

// Where the picked object is now, for the mark in the view; false when none is picked.
bool MtLevelMarker(const MtZone& z, f32* pos) {
    if (sL.tab == 2) {
        if (sL.place < 0 || sL.place >= (int)sL.places.size()) return false;
        const Place& p = sL.places[sL.place];
        const PortLevelEdit* e = PointEdit(p.at, p.pos, false);
        memcpy(pos, e ? e->pos : p.pos, 3 * sizeof(f32));
        return true;
    }
    if (sL.tab == 1) {
        if (sL.light < 0 || sL.light >= (int)sL.lights.size() || sL.lights[sL.light].kind == 3) return false;
        const Light& l = sL.lights[sL.light];
        const PortLevelEdit* e = LightEdit(l, false);
        memcpy(pos, e && (e->has & PORT_LEVEL_HAS_POS) ? e->pos : l.pos, 3 * sizeof(f32));
        return true;
    }
    if (sL.selected < 0 || sL.selected >= (int)sL.objects.size()) return false;
    u32 item = sL.objects[sL.selected].items[0];
    for (const auto& c : sL.copies) if ((int)c.first == sL.copy) item = c.second;
    for (size_t i = 0; i < z.itemAt.size() && i * 6 + 6 <= z.itemBox.size(); i++) {
        if (z.itemAt[i] != item || z.itemBox[i * 6] > z.itemBox[i * 6 + 3]) continue;
        for (int k = 0; k < 3; k++) pos[k] = (z.itemBox[i * 6 + k] + z.itemBox[i * 6 + k + 3]) * 0.5f;
        return true;
    }
    return false;
}
#endif
