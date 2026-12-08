// PC port: table patches and added parts (include/port/port_modpatch.h, docs/modding.md).
// mods/<name>/patches/*.json:
//   {"tables": [{"table": 5, "row": 3, "set": {"#2": 10}},                change a row
//               {"table": 5, "append": true, "copy": 3, "set": {...}}],   add a row (a copy of row "copy")
//    "parts":  [{"id": "head", "copy": 73, "set": {...}, "names": ["A", ...], "data": {"k": "v"},
//                "attacks": [{"slot": 1, "copy": 63, "name": "B", "set": {...}}]}]}
// An attack appends a row to the action table (a copy of row "copy") and, when it has a name of its own, a row
// to the action type table (a copy of that attack's type). The new type plays the animations of the copied one
// (PortModActionTypeBase, used by reaction_names.cpp).
// A column is "#<number>", "@<byte offset in the row>" or the column's name (the table stores name hashes).
// Mods apply in load order, "tables" before "parts" so a part copies the patched row. What the tables then
// point at lies in PortHostAlloc memory, which savestates hold.
#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <utility>
#include <vector>

#include "game/part.h"
#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modpatch.h"
#include "port/port_mods.h"

#define PART_TABLE   22
#define ACTION_TABLE 1
#define TYPE_TABLE   0
#define ATTACK_MAX   128                     // named attacks of all mods together
#define TEXT_KEY   0x4D4F4400u      // name hashes of mod parts: TEXT_KEY | (row - 186) << 2 | tier
#define NAME_SLOTS ((PORT_MAX_PART_ROWS - PORT_VANILLA_PARTS) * 4)
#define TEXT_SLOTS (NAME_SLOTS + ATTACK_MAX)         // part names, then attack names

// What a savestate must hold: the game's tables point at memory these describe.
PORT_SAVED_BEGIN
static BOOL sApplied;                    // the patches are in the tables
static char* sText[TEXT_SLOTS];           // a mod part's tier name or an attack's name, NULL = none
static s32  sTextId[TEXT_SLOTS];         // its id in the game's string table, 0 = not appended yet
static s32  sFirstType;                  // rows the action type table had before the attacks
static s32  sTypeCount;                  // named attacks added
static s32  sTypeBase[ATTACK_MAX];       // the type each of them was copied from
static u8*  sPristine;                   // the database as the disc has it (CloneDb), for a reload
static u8*  sLast;                       // what the last patch run made of it
PORT_SAVED_END

namespace {

typedef std::vector<std::pair<std::string, std::string>> Fields;   // column or data name -> value as written

struct TablePatch { int table, row, copy; BOOL append; Fields set; };
struct AttackPatch { int slot, copy; std::string name; Fields set; };
struct PartPatch {
    std::vector<AttackPatch> attacks;
    std::string key, modDir;
    int copy;
    Fields set, data;
    std::vector<std::string> names;
};
struct ModPatches { std::string mod; std::vector<TablePatch> tables; std::vector<PartPatch> parts; };

struct Reg { s32 row, copy; std::string key; };

}  // namespace

extern "C" const char* ReactionName(s32 id);                      // 0x8020E310 (reaction_names.cpp)
extern "C" s32 fn_80336BF8(u8* file, const char* fmt, ...);        // MSL fprintf (port_msl.cpp)
struct StringTable;
extern StringTable* gStringTable;                // the game's text table in use

namespace {

struct State {
    std::vector<PartPatch> parts;        // the enabled mods' parts that are in the table
    std::vector<PortModPart> list;       // the same, as the API gives them out
};
// Made at first use: the mods are looked at before this file's static objects are built (port_runtime.cpp).
State& S(void) { static State* s = new State; return *s; }

// ---------------------------------------------------------------- reading the files

BOOL Number(Reader& r, long long* out) {
    r.Space();
    char* end = NULL;
    *out = strtoll(r.p, &end, 10);
    if (end == r.p || *end == '.' || *end == 'e') { r.Fail("a whole number expected"); return FALSE; }
    r.p = end;
    return TRUE;
}

BOOL ReadInt(Reader& r, int* out) {
    long long v;
    if (!Number(r, &v)) return FALSE;
    if (v < 0 || v > 100000) { r.Fail("the number is out of range"); return FALSE; }
    *out = (int)v;
    return TRUE;
}

// A value kept as text: a string, a number (any form strtod reads) or true / false.
BOOL Scalar(Reader& r, std::string* out) {
    r.Space();
    if (*r.p == '"') return r.Str(out);
    if (!strncmp(r.p, "true", 4)) { r.p += 4; *out = "1"; return TRUE; }
    if (!strncmp(r.p, "false", 5)) { r.p += 5; *out = "0"; return TRUE; }
    const char* a = r.p;
    while (*r.p && strchr("+-.0123456789eExXabcdfABCDF", *r.p)) r.p++;
    if (r.p == a) { r.Fail("a number or a string expected"); return FALSE; }
    out->assign(a, r.p);
    return TRUE;
}

// {"key": ...}: calls `member` for each key.
template <class F> BOOL Object(Reader& r, F member) {
    if (!r.Expect('{')) return FALSE;
    if (r.Eat('}')) return TRUE;
    do {
        std::string key;
        if (!r.Str(&key) || !r.Expect(':') || !member(key) || !r.err.empty()) return FALSE;
    } while (r.Eat(','));
    return r.Expect('}');
}

template <class F> BOOL Array(Reader& r, F element) {
    if (!r.Expect('[')) return FALSE;
    if (r.Eat(']')) return TRUE;
    do {
        if (!element() || !r.err.empty()) return FALSE;
    } while (r.Eat(','));
    return r.Expect(']');
}

BOOL Pairs(Reader& r, Fields* out) {
    return Object(r, [&](const std::string& k) {
        std::string v;
        if (!Scalar(r, &v)) return FALSE;
        out->push_back(std::make_pair(k, v));
        return TRUE;
    });
}

BOOL Unknown(Reader& r) { r.Fail("unknown key"); return FALSE; }

// An attack's "targets": "all" (every part of the opponent: torso, head, both arms, legs, as the game's own attacks that
// hit the whole monster) or a list of limbs ("head", "legs", "arm 1", "arm 2", "torso" or 0-4). The game hits them in
// that order and splits the damage over them. Written as the action's target column (@0x08: a limb a nibble, 0xF ends).
BOOL Targets(Reader& r, Fields* set) {
    static const char* const kLimbs[5] = {"head", "legs", "arm 1", "arm 2", "torso"};
    std::vector<int> limbs;
    r.Space();
    if (*r.p == '"') {
        std::string v;
        if (!r.Str(&v)) return FALSE;
        if (v != "all") { r.Fail("\"targets\" is \"all\" or a list of limbs"); return FALSE; }
        limbs = {4, 0, 2, 3, 1};
    } else if (!Array(r, [&]() {
                   std::string v;
                   if (!Scalar(r, &v)) return FALSE;
                   int at = -1;
                   for (int i = 0; i < 5; i++) if (v == kLimbs[i] || v == std::to_string(i)) at = i;
                   for (int l : limbs) if (l == at) at = -2;
                   if (at < 0) { r.Fail(at == -2 ? "a limb is in \"targets\" twice" : "a target is head, legs, arm 1, arm 2, torso or 0-4"); return FALSE; }
                   limbs.push_back(at);
                   return TRUE;
               })) {
        return FALSE;
    }
    if (limbs.empty()) { r.Fail("\"targets\" names no limb"); return FALSE; }
    u32 mask = 0xFFFFFFFFu;
    for (size_t i = 0; i < limbs.size(); i++) mask = (mask & ~(0xFu << (4 * i))) | ((u32)limbs[i] << (4 * i));
    set->push_back(std::make_pair(std::string("@0x08"), std::to_string(mask)));
    return TRUE;
}

BOOL ParseFile(const std::string& text, const char* mod, const std::string& modDir, ModPatches* out, std::string* err) {
    const char* p = text.c_str();
    if (!strncmp(p, "\xEF\xBB\xBF", 3)) p += 3;
    Reader r;
    r.p = r.start = p;
    ModPatches found;
    Object(r, [&](const std::string& top) {
        if (top == "tables") return Array(r, [&]() {
            TablePatch t = {-1, -1, -1, FALSE, Fields()};
            if (!Object(r, [&](const std::string& k) {
                    if (k == "table") return ReadInt(r, &t.table);
                    if (k == "row") return ReadInt(r, &t.row);
                    if (k == "copy") return ReadInt(r, &t.copy);
                    if (k == "append") { std::string v; if (!Scalar(r, &v)) return FALSE; t.append = v == "1"; return TRUE; }
                    if (k == "set") return Pairs(r, &t.set);
                    return Unknown(r);
                })) return FALSE;
            if (t.table < 0 || (t.append ? t.copy < 0 : t.row < 0)) { r.Fail("a table entry needs \"table\" and \"row\", or \"append\" and \"copy\""); return FALSE; }
            found.tables.push_back(t);
            return TRUE;
        });
        if (top == "parts") return Array(r, [&]() {
            PartPatch part;
            part.copy = -1;
            part.modDir = modDir;
            std::string id;
            if (!Object(r, [&](const std::string& k) {
                    if (k == "id") return (BOOL)r.Str(&id);
                    if (k == "copy") return ReadInt(r, &part.copy);
                    if (k == "set") return Pairs(r, &part.set);
                    if (k == "data") return Pairs(r, &part.data);
                    if (k == "attacks") return Array(r, [&]() {
                        AttackPatch a = {0, -1, "", Fields()};
                        if (!Object(r, [&](const std::string& f) {
                                if (f == "slot") return ReadInt(r, &a.slot);
                                if (f == "copy") return ReadInt(r, &a.copy);
                                if (f == "name") return (BOOL)r.Str(&a.name);
                                if (f == "set") return Pairs(r, &a.set);
                                if (f == "targets") return Targets(r, &a.set);
                                return Unknown(r);
                            })) return FALSE;
                        if (a.slot < 1 || a.slot > 2 || a.copy < 0) { r.Fail("an attack needs \"slot\" (1 or 2) and \"copy\" (an action's row)"); return FALSE; }
                        part.attacks.push_back(a);
                        return TRUE;
                    });
                    if (k == "names") return Array(r, [&]() { std::string n; if (!r.Str(&n)) return FALSE; part.names.push_back(n); return TRUE; });
                    return Unknown(r);
                })) return FALSE;
            BOOL good = !id.empty() && id.size() <= 40;
            for (char c : id) good = good && (isalnum((u8)c) || c == '_' || c == '-');
            if (!good) { r.Fail("a part needs an \"id\" of letters, digits, _ or -"); return FALSE; }
            if (part.copy < 0 || part.copy >= PORT_VANILLA_PARTS) { r.Fail("a part needs \"copy\": a vanilla part's row, 0-185"); return FALSE; }
            if (part.names.size() > 4) { r.Fail("a part has at most four names (one per tier)"); return FALSE; }
            part.key = std::string(mod) + ":" + id;
            found.parts.push_back(part);
            return TRUE;
        });
        return Unknown(r);
    });
    r.Space();
    if (r.err.empty() && *r.p) r.Fail("text after the end");
    if (!r.err.empty()) { *err = r.err; return FALSE; }
    out->tables.insert(out->tables.end(), found.tables.begin(), found.tables.end());
    out->parts.insert(out->parts.end(), found.parts.begin(), found.parts.end());
    return TRUE;
}

BOOL ReadWhole(const char* path, std::string* out) {
    FILE* f = fopen(path, "rb");
    if (!f) return FALSE;
    char buf[4096];
    size_t n;
    out->clear();
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && out->size() < (1u << 22)) out->append(buf, n);
    fclose(f);
    return TRUE;
}

std::vector<ModPatches> ReadMods(void) {
    std::vector<ModPatches> all;
    if (gPortOptions.noMods) return all;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        std::string dir = std::string(PortModsDir()) + "\\" + m->name;
        ModPatches mod;
        mod.mod = m->name;
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA((dir + "\\patches\\*.json").c_str(), &fd);   // NTFS gives the names in order
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            std::string path = dir + "\\patches\\" + fd.cFileName, text, err;
            if (!ReadWhole(path.c_str(), &text)) continue;
            if (!ParseFile(text, m->name, dir, &mod, &err))
                PortLog("mods: %s: %s: %s; the file is ignored", m->name, path.c_str(), err.c_str());
        } while (FindNextFileA(h, &fd));
        FindClose(h);
        all.push_back(mod);
    }
    return all;
}

// ---------------------------------------------------------------- the tables

GameDbTable* Table(u8* db, int t) { return t >= 0 && t < GAMEDB_TABLE_COUNT ? (GameDbTable*)(db + t * GAMEDB_DESC_SIZE) : NULL; }

u32 NameHash(const char* s) {                     // the game's StringHash: CRC-32 of the upper-cased string
    u32 c = 0xFFFFFFFFu;
    for (; *s; s++) {
        c ^= (u8)toupper((u8)*s);
        for (int k = 0; k < 8; k++) c = c >> 1 ^ (0xEDB88320u & (0u - (c & 1)));
    }
    return ~c;
}

// The offset and type of the column `name` in a row of that table.
BOOL Column(const GameDbTable* t, const std::string& name, u32* offset, u32* type) {
    long index = -1, at = -1;
    if (name[0] == '#') index = strtol(name.c_str() + 1, NULL, 0);
    else if (name[0] == '@') at = strtol(name.c_str() + 1, NULL, 0);
    u32 off = 0, hash = NameHash(name.c_str());
    for (u32 i = 0; i < t->fieldCount && i < GAMEDB_MAX_FIELDS; i++) {
        u32 size = t->fieldSize[i];
        off = (off + size - 1) & ~(size - 1);    // packed in order, each aligned to its size (sir_loader.cpp)
        if (name[0] == '#' ? (long)i == index : name[0] == '@' ? (long)off == at : t->fieldName[i] == hash) {
            *offset = off;
            *type = t->fieldType[i];
            return off + size <= t->rowSize;
        }
        off += size;
    }
    return FALSE;
}

// Writes the fields into a row; all or nothing. On a mistake `why` says which.
BOOL SetFields(const GameDbTable* t, u8* row, const Fields& set, std::string* why) {
    std::vector<u8> copy(row, row + t->rowSize);
    for (const auto& f : set) {
        u32 off, type;
        if (f.first.empty() || !Column(t, f.first, &off, &type)) { *why = "there is no column " + f.first; return FALSE; }
        const char* v = f.second.c_str();
        char* end = NULL;
        if (type == GAMEDB_T_FLOAT) {
            f32 x = (f32)strtod(v, &end);
            memcpy(&copy[off], &x, 4);
        } else {
            long long x = strtoll(v, &end, 0);
            if (type == GAMEDB_T_HASH && (end == v || *end)) { x = NameHash(v); end = (char*)v + strlen(v); }
            u32 size = type == GAMEDB_T_SHORT ? 2 : type == GAMEDB_T_FLAG || type == GAMEDB_T_BYTE ? 1 : 4;
            long long low = size == 4 ? -2147483648LL : size == 2 ? -32768 : -128;
            long long high = size == 4 ? 4294967295LL : size == 2 ? 65535 : 255;
            if (x < low || x > high) { *why = "the value of " + f.first + " does not fit the column"; return FALSE; }
            memcpy(&copy[off], &x, size);        // little-endian: the low bytes are the value
        }
        if (end == v || *end) { *why = "the value of " + f.first + " is not a number"; return FALSE; }
    }
    memcpy(row, copy.data(), t->rowSize);
    return TRUE;
}

// The table with `count` rows: the old ones, then zeroed ones. FALSE when there is no memory.
BOOL Grow(GameDbTable* t, u32 count) {
    if (count <= t->count) return TRUE;
    u8* rows = (u8*)PortHostAlloc(count * t->rowSize);
    if (!rows) return FALSE;
    memcpy(rows, t->rows, t->count * t->rowSize);
    t->rows = rows;
    t->count = t->count2 = count;
    return TRUE;
}

void ApplyTable(u8* db, const char* mod, const TablePatch& p) {
    GameDbTable* t = Table(db, p.table);
    std::string why;
    if (!t || !t->count || !t->rows) why = "there is no such table";
    else if (p.append && p.table == PART_TABLE) why = "parts are added with \"parts\", which keeps saves working";
    else if (p.append) {
        std::vector<u8> row;
        if ((u32)p.copy >= t->count) why = "there is no row to copy";
        else {
            row.assign(t->rows + p.copy * t->rowSize, t->rows + (p.copy + 1) * t->rowSize);
            if (SetFields(t, row.data(), p.set, &why)) {
                u32 at = t->count;
                if (!Grow(t, at + 1)) why = "out of memory";
                else { memcpy(t->rows + at * t->rowSize, row.data(), t->rowSize); PortLog("mods: %s adds row %u to table %d", mod, at, p.table); }
            }
        }
    } else if ((u32)p.row >= t->count) why = "there is no such row";
    else if (SetFields(t, t->rows + p.row * t->rowSize, p.set, &why)) PortLog("mods: %s changes row %d of table %d", mod, p.row, p.table);
    if (!why.empty()) PortLog("mods: %s: table %d: %s; the entry is ignored", mod, p.table, why.c_str());
}

// ---------------------------------------------------------------- save.modparts and the parts

std::vector<Reg> ReadSidecar(const char* path) {
    std::vector<Reg> out;
    std::string text;
    if (!ReadWhole(path, &text)) return out;
    for (size_t a = 0; a < text.size();) {
        size_t b = text.find('\n', a);
        if (b == std::string::npos) b = text.size();
        std::string line = text.substr(a, b - a);
        a = b + 1;
        while (!line.empty() && (u8)line.back() <= ' ') line.pop_back();
        int row = 0, copy = 0, n = 0;
        if (sscanf(line.c_str(), "%d|%d|%n", &row, &copy, &n) < 2 || !n) continue;   // a comment, or not ours: left as it is
        if (row < PORT_VANILLA_PARTS || row >= PORT_MAX_PART_ROWS || copy < 0 || copy >= PORT_VANILLA_PARTS) continue;
        BOOL taken = FALSE;
        for (const Reg& g : out) taken = taken || g.row == row || g.key == line.substr(n);
        if (!taken) out.push_back(Reg{row, copy, line.substr(n)});
    }
    return out;
}

// Only ever appends: an entry that is there is never rewritten or removed.
BOOL AppendSidecar(const char* path, const Reg& g) {
    std::string old;
    ReadWhole(path, &old);
    FILE* f = fopen(path, "ab");
    if (!f) return FALSE;
    if (old.empty()) fputs("; Monster Lab PC port: which modded part each part number of the saves here is (row|vanilla row|mod:id).\n"
                           "; Keep this file with the saves.\n", f);
    else if (old.back() != '\n') fputc('\n', f);
    fprintf(f, "%d|%d|%s\n", g.row, g.copy, g.key.c_str());
    return fclose(f) == 0;
}

// Row `row` of the part table becomes a copy of row `from`, with its own number.
void CopyPart(GameDbTable* t, u32 row, u32 from) {
    u8* d = t->rows + row * t->rowSize;
    memcpy(d, t->rows + from * t->rowSize, t->rowSize);
    s32 index = (s32)row;
    memcpy(d, &index, 4);                        // column 0: PartDef::index, which becomes the part's defIndex
}

// One row more at the end of a table; its number, or -1.
s32 AppendRow(GameDbTable* t, const std::vector<u8>& row) {
    u32 at = t->count;
    if (!Grow(t, at + 1)) return -1;
    memcpy(t->rows + at * t->rowSize, row.data(), t->rowSize);
    return (s32)at;
}

char* HostText(const std::string& s) {
    char* text = (char*)PortHostAlloc((u32)s.size() + 1);
    if (text) memcpy(text, s.c_str(), s.size() + 1);
    return text;
}

// The part's own attacks: a new action row for each, and for a named one a new action type row. `vanilla` is
// the number of actions the game has (attacks copy those, never another mod's).
void ApplyAttacks(u8* db, u8* part, const PartPatch& p, u32 vanilla) {
    GameDbTable* acts = Table(db, ACTION_TABLE);
    GameDbTable* types = Table(db, TYPE_TABLE);
    for (const AttackPatch& a : p.attacks) {
        std::string why;
        std::vector<u8> row;
        if (!acts->rows || !types->rows || acts->rowSize < 0x14 || types->rowSize < 0x20) why = "the attack tables are not as expected";
        else if ((u32)a.copy >= vanilla) why = "there is no action to copy";
        else {
            row.assign(acts->rows + a.copy * acts->rowSize, acts->rows + (a.copy + 1) * acts->rowSize);
            SetFields(acts, row.data(), a.set, &why);
        }
        if (why.empty()) {
            s32 at = (s32)acts->count;
            memcpy(&row[0], &at, 4);             // column 0: the action's key is its row (battle code indexes with it)
            s32 type = 0;
            memcpy(&type, &row[4], 4);
            if (!a.name.empty() && sTypeCount < ATTACK_MAX && type >= 0 && type < sFirstType) {
                std::vector<u8> named(types->rows + type * types->rowSize, types->rows + (type + 1) * types->rowSize);
                u32 slot = NAME_SLOTS + (u32)sTypeCount, hash = TEXT_KEY | slot;
                for (int k = 0; k < 4; k++) memcpy(&named[0x10 + k * 4], &hash, 4);     // the name, per tier
                char* text = HostText(a.name);
                s32 added = text ? AppendRow(types, named) : -1;
                if (added == sFirstType + sTypeCount) {
                    sText[slot] = text;
                    sTypeBase[sTypeCount++] = type;
                    memcpy(&row[4], &added, 4);
                }
            }
            if (AppendRow(acts, row) != at) why = "out of memory";
            else memcpy(part + (a.slot == 1 ? 0x14 : 0x2C), &at, 4);             // PartDef::action1 / action2
        }
        if (!why.empty()) PortLog("mods: %s: attack %d: %s; it is ignored", p.key.c_str(), a.slot, why.c_str());
    }
}

void ApplyParts(u8* db, const char* sidecar, const std::vector<ModPatches>& mods) {
    GameDbTable* t = Table(db, PART_TABLE);
    std::vector<Reg> reg = ReadSidecar(sidecar);
    std::vector<const PartPatch*> want;
    for (const ModPatches& m : mods)
        for (const PartPatch& p : m.parts) want.push_back(&p);
    if (reg.empty() && want.empty()) return;
    if (!t || t->count != PORT_VANILLA_PARTS || t->rowSize < 0x50) {
        PortLog("mods: the part table is not as expected (%u rows); no part is added", t ? t->count : 0);
        return;
    }
    // New parts get the next free row, in load order, and keep it.
    s32 next = PORT_VANILLA_PARTS;
    for (const Reg& g : reg) if (g.row >= next) next = g.row + 1;
    for (const PartPatch* p : want) {
        BOOL known = FALSE;
        for (const Reg& g : reg) known = known || g.key == p->key;
        if (known) continue;
        if (next >= PORT_MAX_PART_ROWS) { PortLog("mods: %s: no part number is left; the part is not added", p->key.c_str()); continue; }
        Reg g = {next, p->copy, p->key};
        // Not in the file means a save made now could not be read back as this part, so then it is not added.
        if (!AppendSidecar(sidecar, g)) { PortLog("mods: cannot write %s; %s is not added", sidecar, p->key.c_str()); continue; }
        next++;
        reg.push_back(g);
    }
    if (!Grow(t, (u32)next)) return;
    // Every row first holds a vanilla part: the one the sidecar names, so a missing mod's part still works.
    for (s32 row = PORT_VANILLA_PARTS; row < next; row++) {
        s32 from = 0;
        for (const Reg& g : reg) if (g.row == row) from = g.copy;
        CopyPart(t, (u32)row, (u32)from);
    }
    const u32 vanillaActions = Table(db, ACTION_TABLE)->count;
    sFirstType = (s32)Table(db, TYPE_TABLE)->count;   // lint:ok a count
    sTypeCount = 0;
    for (const PartPatch* p : want) {
        s32 row = -1;
        for (const Reg& g : reg) if (g.key == p->key) row = g.row;
        BOOL twice = FALSE;
        for (const PartPatch& have : S().parts) twice = twice || have.key == p->key;
        if (row < 0 || twice) continue;
        CopyPart(t, (u32)row, (u32)p->copy);
        std::string why;
        if (!SetFields(t, t->rows + row * t->rowSize, p->set, &why)) PortLog("mods: %s: %s; \"set\" is ignored", p->key.c_str(), why.c_str());
        for (size_t tier = 0; tier < 4; tier++) {
            if (tier >= p->names.size()) continue;
            char* text = HostText(p->names[tier]);
            if (!text) continue;
            u32 slot = (u32)(row - PORT_VANILLA_PARTS) * 4 + (u32)tier;
            sText[slot] = text;
            u32 hash = TEXT_KEY | slot;
            memcpy(t->rows + row * t->rowSize + 4 + tier * 4, &hash, 4);   // PartDef::tierName
        }
        S().parts.push_back(*p);
        ApplyAttacks(db, t->rows + row * t->rowSize, *p, vanillaActions);
        PortLog("mods: part %s is row %d of the part table", p->key.c_str(), row);
    }
    for (const Reg& g : reg) {
        BOOL on = FALSE;
        for (const PartPatch& p : S().parts) on = on || p.key == g.key;
        if (!on) PortLog("mods: part %s (row %d) is not there: saves keep it, and it shows as vanilla part %d", g.key.c_str(), g.row, g.copy);
    }
}

// The parts of the enabled mods with the rows the sidecar gives them, for the API (also after a savestate,
// whose tables are patched already).
void MakeList(const char* sidecar) {
    std::vector<Reg> reg = ReadSidecar(sidecar);
    S().list.clear();
    for (const PartPatch& p : S().parts)
        for (const Reg& g : reg)
            if (g.key == p.key) S().list.push_back(PortModPart{p.key.c_str(), g.row, p.copy, p.modDir.c_str()});
}

const char* SidecarPath(void) {
    static char path[MAX_PATH + 32];
    if (!path[0]) snprintf(path, sizeof(path), "%s\\save.modparts", PortSaveDir());
    return path;
}

// TRUE when anything could need the sidecar or the patches (so a run without mods does not touch the save folder early).
BOOL Wanted(void) {
    if (!gPortOptions.noMods)
        for (int i = 0; i < gPortModCount; i++)
            if (gPortMods[i].enabled && gPortMods[i].present) return TRUE;
    return GetFileAttributesA(SidecarPath()) != INVALID_FILE_ATTRIBUTES;
}

}  // namespace

void PortModPatchRun(u8* db, const char* sidecar) {
    std::vector<ModPatches> mods = ReadMods();
    S().parts.clear();
    memset(sText, 0, sizeof(sText));
    memset(sTextId, 0, sizeof(sTextId));
    sFirstType = sTypeCount = 0;
    for (const ModPatches& m : mods)
        for (const TablePatch& p : m.tables) ApplyTable(db, m.mod.c_str(), p);
    ApplyParts(db, sidecar, mods);
    MakeList(sidecar);
    sApplied = TRUE;
}

namespace {

// A copy of a database block whose tables own their rows.
u8* CloneDb(const u8* db) {
    u8* out = (u8*)PortHostAlloc(GAMEDB_TABLE_COUNT * GAMEDB_DESC_SIZE);
    if (!out) return NULL;
    memcpy(out, db, GAMEDB_TABLE_COUNT * GAMEDB_DESC_SIZE);
    for (int i = 0; i < GAMEDB_TABLE_COUNT; i++) {
        GameDbTable* t = Table(out, i);
        if (!t->rows || !t->count || !t->rowSize) { t->rows = NULL; continue; }
        u8* rows = (u8*)PortHostAlloc(t->count * t->rowSize);
        if (rows) memcpy(rows, t->rows, t->count * t->rowSize);
        t->rows = rows;
    }
    return out;
}

void FreeDb(u8* db) {
    if (!db) return;
    for (int i = 0; i < GAMEDB_TABLE_COUNT; i++)
        if (Table(db, i)->rows) PortHostFree(Table(db, i)->rows);
    PortHostFree(db);
}

}  // namespace

void PortModPatchSnapshot(const u8* db) {
    FreeDb(sPristine);
    FreeDb(sLast);
    sPristine = db ? CloneDb(db) : NULL;
    sLast = NULL;
}

void PortModPatchSnapshotApplied(const u8* db) {
    FreeDb(sLast);
    sLast = CloneDb(db);
}

// Patches a copy of the disc's tables again and writes into the live ones what differs from the last run, so a
// value the game has changed since stays unless a patch now says otherwise. The number of bytes written.
int PortModPatchReload(u8* db, const char* sidecar) {
    if (!sPristine) return -1;
    u8* next = CloneDb(sPristine);
    if (!next) return -1;
    // The names keep their numbers in the game's string table.
    static char* oldText[TEXT_SLOTS];
    static s32 oldId[TEXT_SLOTS];
    memcpy(oldText, sText, sizeof(oldText));
    memcpy(oldId, sTextId, sizeof(oldId));
    PortModPatchRun(next, sidecar);
    SirStringTable* strings = (SirStringTable*)gStringTable;
    for (int i = 0; i < TEXT_SLOTS; i++) {
        if (!sText[i] || oldId[i] <= 0 || !strings || !strings->strings || (u32)oldId[i] >= strings->count ||
            strings->strings[oldId[i]] != oldText[i]) continue;
        strings->strings[oldId[i]] = sText[i];
        sTextId[i] = oldId[i];
    }
    int written = 0;
    u8* was = sLast ? sLast : sPristine;
    for (int i = 0; i < GAMEDB_TABLE_COUNT; i++) {
        GameDbTable* live = Table(db, i);
        const GameDbTable* now = Table(next, i);
        const GameDbTable* before = Table(was, i);
        if (!now->rows || !live->rows || now->rowSize != live->rowSize) continue;
        const u32 size = now->rowSize, had = live->count;
        if (now->count > had && !Grow(live, now->count)) continue;
        for (u32 row = 0; row < now->count; row++) {
            u8* d = live->rows + row * size;
            const u8* n = now->rows + row * size;
            const u8* b = row < had && row < before->count && before->rows ? before->rows + row * size : NULL;
            for (u32 at = 0; at < size; at++)
                if ((!b || n[at] != b[at]) && d[at] != n[at]) { d[at] = n[at]; written++; }
        }
        live->count = live->count2 = now->count;
    }
    FreeDb(sLast);
    sLast = next;
    return written;
}

int PortModPatchReloadLive(void) {
    if (!gGameDb || !gGameDb->data || !sPristine) return -1;
    return PortModPatchReload(gGameDb->data, SidecarPath());
}

void PortModPatchApply(u8* globalHdr) {
    GameDb* gdb = NULL;
    memcpy(&gdb, globalHdr + GLOBAL_BINARY_HDR_GAMEDB, sizeof(gdb));
    sApplied = TRUE;
    if (!gdb || !gdb->data) return;
    PortModPatchSnapshot(gdb->data);
    if (Wanted()) PortModPatchRun(gdb->data, SidecarPath());
    PortModPatchSnapshotApplied(gdb->data);
}

// A savestate made with other mods (or none) skips the conversion: patch what it holds, or find out the
// parts for the API. `gGameDb` is the game's own pointer, restored by the state.
void PortModPatchFrame(void) {
    static BOOL listed;                          // host memory: false again in a process that loads a state
    if (listed) return;
    if (!sApplied) {
        if (!gGameDb || !gGameDb->data) return;
        sApplied = TRUE;
        PortModPatchSnapshot(gGameDb->data);
        if (Wanted()) PortModPatchRun(gGameDb->data, SidecarPath());
        PortModPatchSnapshotApplied(gGameDb->data);
    } else if (S().parts.empty() && Wanted()) {  // the tables came with the state
        for (const ModPatches& m : ReadMods())
            for (const PartPatch& p : m.parts) S().parts.push_back(p);
        MakeList(SidecarPath());
    }
    listed = TRUE;
}

int PortModPartCount(void) { return (int)S().list.size(); }
const PortModPart* PortModPartAt(int i) { return i >= 0 && i < (int)S().list.size() ? &S().list[i] : NULL; }

s32 PortModPartIndex(const char* key) {
    for (const PortModPart& p : S().list)
        if (!_stricmp(p.key, key)) return p.defIndex;
    return -1;
}

const char* PortModPartName(int i) {
    const PortModPart* at = PortModPartAt(i);
    if (!at) return NULL;
    for (const PartPatch& p : S().parts)
        if (p.key == at->key && !p.names.empty() && !p.names[0].empty()) return p.names[0].c_str();
    return at->key;
}

const char* PortModPartsSidecar(void) { return SidecarPath(); }

const char* PortModPartData(int i, const char* name) {
    const PortModPart* at = PortModPartAt(i);
    if (!at) return NULL;
    for (const PartPatch& p : S().parts)
        if (p.key == at->key)
            for (const auto& d : p.data)
                if (d.first == name) return d.second.c_str();
    return NULL;
}

// Appends the mods' names to the string table in use. This cannot be done when the database is patched: the
// game starts with global_binary.sir's table and then replaces it with the language's (game_init.cpp,
// TEXT/STR_<language>.TXT), so the names go in when one is first asked for, into whichever table that is.
// One empty entry comes first: the game's count, 0x10B2, is also its "no text" mark (small_8007b.cpp). The
// array at +4 has a word per string too, zero for these.
static void AppendNames(SirStringTable* t) {
    u32 had = t->count, total = had + 1;
    for (int i = 0; i < TEXT_SLOTS; i++) total += sText[i] != NULL;
    const char** strings = (const char**)PortHostAlloc(total * sizeof(char*));
    u32* words = (u32*)PortHostAlloc(total * sizeof(u32));
    char* none = HostText("");
    if (!strings || !words || !none) return;
    memcpy(strings, t->strings, had * sizeof(char*));
    memset(words, 0, total * sizeof(u32));
    if (t->unk04) memcpy(words, t->unk04, had * sizeof(u32));
    u32 id = had;
    strings[id++] = none;
    for (int i = 0; i < TEXT_SLOTS; i++)
        if (sText[i]) { strings[id] = sText[i]; sTextId[i] = (s32)id++; }
    t->strings = strings;
    t->unk04 = (u8*)words;
    t->count = total;
    PortLog("mods: %u names added to the text table (now %u strings)", total - had - 1, total);
}

extern "C" s32 PortModTextId(u32 hash) {
    if ((hash & 0xFFFFFC00u) != TEXT_KEY) return -1;
    u32 slot = hash & 0x3FF;
    SirStringTable* t = (SirStringTable*)gStringTable;
    if (slot >= TEXT_SLOTS || !sText[slot] || !t || !t->strings) return -1;
    const s32 id = sTextId[slot];
    if (id <= 0 || (u32)id >= t->count || t->strings[id] != sText[slot]) AppendNames(t);
    return sTextId[slot] ? sTextId[slot] : -1;
}

// PORT_MODPART_EQUIP=1 (tests): every monster built from a spec (the battles' fighters) gets the first mod
// part in place of its part of the same slot, so a fight uses the mod's row, attacks and model.
extern "C" s32 PortModTestEquip(s32 def) {
    static int on = -1;
    if (on < 0) on = getenv("PORT_MODPART_EQUIP") != NULL;
    if (!on || !PortModPartCount() || def < 0 || def >= PORT_VANILLA_PARTS) return def;
    PartDef was, mine;
    const s32 row = PortModPartAt(0)->defIndex;
    PartDbGetDef(&was, gGameDb, def);
    PartDbGetDef(&mine, gGameDb, row);
    if (was.slot != mine.slot) return def;
    PortLog("mods: test: a monster gets part row %d in place of %d", row, def);
    return row;
}

// The rows of the part table: where the game's own code stops at its 186, a mod's part must still be answered.
// The difftest sets gPortVanillaParts: its gGameDb is random memory, and the original only knows the 186.
extern "C" int gPortVanillaParts = 0;
extern "C" s32 PortPartRows(void) {
    if (gPortVanillaParts || !gGameDb || !gGameDb->data) return PORT_VANILLA_PARTS;
    return (s32)Table(gGameDb->data, PART_TABLE)->count;   // lint:ok a count
}

extern "C" s32 PortModActionTypeBase(s32 type) {
    s32 i = type - sFirstType;
    return sFirstType > 0 && i >= 0 && i < sTypeCount ? sTypeBase[i] : type;
}

// A save names a part row that the table does not have (save.modparts was lost): add copies of vanilla part 0
// up to it, so nothing reads past the table and saving again keeps the number.
extern "C" void PortModPartEnsureRow(s32 def) {
    if (def < PORT_VANILLA_PARTS || def >= PORT_MAX_PART_ROWS || !gGameDb || !gGameDb->data) return;
    GameDbTable* t = Table(gGameDb->data, PART_TABLE);
    u32 had = t->count;
    if ((u32)def < had || !had || !Grow(t, (u32)def + 1)) return;
    for (u32 row = had; row < (u32)def + 1; row++) CopyPart(t, row, 0);
    PortLog("mods: a save has part number %d, which no mod and no save.modparts explains; it shows as vanilla part 0", def);
}

// ---------------------------------------------------------------- self-test (no game data)

int PortSelfTestModPatch(void) {
    int fails = 0;
#define PCHECK(cond, ...) do { if (!(cond)) { PortLog("selftest modpatch: " __VA_ARGS__); fails++; } } while (0)
    static PortMod keep[PORT_MAX_MODS];
    memcpy(keep, gPortMods, sizeof(keep));
    int keepCount = gPortModCount;
    BOOL keepOff = gPortOptions.noMods;
    char keepDir[MAX_PATH], tmp[MAX_PATH], base[MAX_PATH + 64];
    snprintf(keepDir, sizeof(keepDir), "%s", PortModsDir());
    GetTempPathA(MAX_PATH, tmp);
    snprintf(base, sizeof(base), "%smonsterlab_selftest_patch_%lu", tmp, GetCurrentProcessId());
    CreateDirectoryA(base, NULL);
    std::string root = base, sidecar = root + "\\save.modparts";
    auto put = [&](const std::string& file, const std::string& text) {
        FILE* f = fopen((root + "\\" + file).c_str(), "wb");
        if (f) { fwrite(text.data(), 1, text.size(), f); fclose(f); } else fails++;
    };
    const char* names[3] = {"A", "B", "C"};
    for (int i = 0; i < 3; i++) {
        CreateDirectoryA((root + "\\" + names[i]).c_str(), NULL);
        CreateDirectoryA((root + "\\" + names[i] + "\\patches").c_str(), NULL);
        std::string json = "{\"parts\": [{\"id\": \"head\", \"copy\": " + std::to_string(10 + i) +
                           ", \"set\": {\"power\": " + std::to_string(100 + i) + "}, \"names\": [\"Head " + names[i] + "\"], \"data\": {\"model\": \"m.bin\"}}]}";
        put(std::string(names[i]) + "\\patches\\parts.json", json);
    }
    put("A\\patches\\tables.json", "{\"tables\": [{\"table\": 5, \"row\": 1, \"set\": {\"power\": -3, \"@0\": 7}},"
                                   "{\"table\": 5, \"append\": true, \"copy\": 1, \"set\": {\"#0\": 9}},"
                                   "{\"table\": 5, \"row\": 0, \"set\": {\"#0\": 1, \"nothing\": 2}}]}");
    put("A\\patches\\broken.json", "{\"tables\": [{\"table\": 5, \"row\": 1, \"sett\": {}}]}");

    // A game database of two tables: parts (22: index, four names, power) and table 5 (a number, power).
    u8* db = (u8*)calloc(GAMEDB_TABLE_COUNT, GAMEDB_DESC_SIZE);
    static const char* parts[PORT_VANILLA_PARTS];
    SirStringTable strings = {};
    auto fresh = [&]() {
        for (int k = 0; k < 2; k++) {                       // actions (key, type, -, damage) and action types
            GameDbTable* t = Table(db, k ? TYPE_TABLE : ACTION_TABLE);
            memset(t, 0, GAMEDB_DESC_SIZE);
            t->count = t->count2 = k ? 146 : 3;
            t->rowSize = k ? 0x24 : 0x14;
            t->fieldCount = t->rowSize / 4;
            for (u32 i = 0; i < t->fieldCount; i++) { t->fieldType[i] = GAMEDB_T_INT; t->fieldSize[i] = 4; }
            t->rows = (u8*)PortHostAlloc(t->count * t->rowSize);
            memset(t->rows, 0, t->count * t->rowSize);
            for (u32 i = 0; i < t->count; i++) { s32* r = (s32*)(t->rows + i * t->rowSize); r[0] = (s32)i; if (!k) { r[1] = (s32)i; r[3] = 50; } }
        }
        for (int k = 0; k < 2; k++) {
            GameDbTable* t = Table(db, k ? 5 : PART_TABLE);
            memset(t, 0, GAMEDB_DESC_SIZE);
            t->count = t->count2 = k ? 2 : PORT_VANILLA_PARTS;
            t->rowSize = k ? 8 : 0x50;
            t->fieldCount = k ? 2 : 20;
            for (u32 i = 0; i < t->fieldCount; i++) { t->fieldType[i] = GAMEDB_T_INT; t->fieldSize[i] = 4; t->fieldName[i] = 0; }
            t->fieldName[k ? 1 : 5] = NameHash("Power");
            t->rows = (u8*)PortHostAlloc(t->count * t->rowSize);
            for (u32 i = 0; i < t->count; i++) { s32* r = (s32*)(t->rows + i * t->rowSize); r[0] = (s32)i; if (!k) { r[1] = 0x1000 + i; r[5] = (s32)i; } }
        }
        strings.strings = parts;
        strings.count = PORT_VANILLA_PARTS;
        strings.unk04 = NULL;
        gPortModCount = 0;
        PortModsScan();
    };
    auto use = [&](const char* order) {          // the mods named, in this order; the others are off
        gPortModCount = 0;
        for (const char* c = order; *c; c++) { char n[2] = {*c, 0}; PortModsAdd(n, TRUE); }
        for (const char* n : names) if (!strchr(order, n[0])) PortModsAdd(n, FALSE);
        PortModsScan();
        PortModPatchRun(db, sidecar.c_str());
    };
    auto row = [&](int r) { return (const s32*)(Table(db, PART_TABLE)->rows + r * 0x50); };

    StringTable* keepTable = gStringTable;
    gStringTable = (StringTable*)&strings;
    gPortOptions.noMods = FALSE;
    PortModsSetDir(base);
    fresh();
    use("AB");
    PCHECK(PortModPartIndex("A:head") == 186 && PortModPartIndex("b:HEAD") == 187 && PortModPartCount() == 2 && Table(db, PART_TABLE)->count == 188,
           "two mods did not get rows 186 and 187 (%d, %d)", PortModPartIndex("A:head"), PortModPartIndex("B:head"));
    PCHECK(row(186)[0] == 186 && row(186)[5] == 100 && row(187)[5] == 101 && row(10)[5] == 10, "a part is not a patched copy");
    s32 text = PortModTextId((u32)row(186)[1]);
    PCHECK(text >= PORT_VANILLA_PARTS && (u32)text < strings.count && !strcmp(strings.strings[text], "Head A") && row(186)[2] == 0,
           "a part's names are wrong");
    PCHECK(text > PORT_VANILLA_PARTS && strings.unk04 && !((const u32*)strings.unk04)[text], "a new string has no zero word of its own");
    {
        // The game replaces the table after the patches (the language's text file): the names follow.
        strings.strings = parts;
        strings.unk04 = NULL;
        strings.count = PORT_VANILLA_PARTS;
        const s32 again = PortModTextId((u32)row(186)[1]);
        PCHECK(again == text && strings.count > PORT_VANILLA_PARTS && !strcmp(strings.strings[again], "Head A"),
               "a name is lost when the game loads another string table");
    }
    PCHECK(PortModPartData(0, "model") && !strcmp(PortModPartData(0, "model"), "m.bin") && !PortModPartData(0, "none"), "\"data\" is not passed on");
    {
        GameDbTable* t = Table(db, 5);
        const s32* r = (const s32*)t->rows;
        PCHECK(t->count == 3 && t->count2 == 3 && r[0] == 0 && r[1] == 0 && r[2] == 7 && r[3] == -3 && r[4] == 9 && r[5] == -3,
               "the table patches gave %d %d %d %d %d %d", r[0], r[1], r[2], r[3], r[4], r[5]);
    }
    fresh();
    use("BA");                                   // reordered
    PCHECK(PortModPartIndex("A:head") == 186 && PortModPartIndex("B:head") == 187, "changing the load order moved a part");
    fresh();
    use("B");                                    // A removed
    PCHECK(PortModPartIndex("A:head") == -1 && PortModPartIndex("B:head") == 187 && Table(db, PART_TABLE)->count == 188 &&
           row(186)[0] == 186 && row(186)[5] == 10 && row(186)[1] == 0x100A, "a removed mod's part is not shown as its vanilla part");
    fresh();
    use("CB");                                   // a new mod does not take the free row
    PCHECK(PortModPartIndex("C:head") == 188 && PortModPartIndex("B:head") == 187, "a new mod took a used row");
    fresh();
    use("");                                     // no mod: every row is still there
    PCHECK(PortModPartCount() == 0 && Table(db, PART_TABLE)->count == 189 && row(188)[5] == 12, "without mods the rows are gone");
    fresh();
    use("ABC");
    PCHECK(PortModPartIndex("A:head") == 186 && PortModPartIndex("B:head") == 187 && PortModPartIndex("C:head") == 188 && row(186)[5] == 100,
           "switching the mods on again did not restore their parts");
    std::string kept;
    ReadWhole(sidecar.c_str(), &kept);
    PCHECK(kept.find("186|10|A:head\n187|11|B:head\n188|12|C:head\n") != std::string::npos, "save.modparts is not as expected: %s", kept.c_str());
    {
        GameDb fake = {};
        fake.data = db;
        GameDb* keepDb = gGameDb;
        gGameDb = &fake;
        PortModPartEnsureRow(191);
        PCHECK(PortPartRows() == 192, "the part callbacks would not answer a mod's row (%d rows)", PortPartRows());
        PCHECK(Table(db, PART_TABLE)->count == 192 && row(191)[0] == 191 && row(186)[5] == 100, "an unknown row of a save was not added");
        gGameDb = keepDb;
    }
    // An animation the head lacks is only a warning (MSL fprintf): the battle goes on.
    PCHECK(fn_80336BF8(NULL, "selftest: %s\n", "a warning of the game") > 0, "the game's warnings cannot be printed");
    put("C\\patches\\parts.json", "{\"parts\": [{\"id\": \"head\", \"copy\": 12, \"names\": [\"Head C\"], "
                                  "\"attacks\": [{\"slot\": 2, \"copy\": 1, \"name\": \"Pull\", \"set\": {\"#3\": 77}}]}]}");
    DeleteFileA(sidecar.c_str());
    fresh();
    use("C");
    {
        const u8* part = Table(db, PART_TABLE)->rows + 186 * 0x50;
        const s32 action = *(const s32*)(part + 0x2C);
        GameDbTable* acts = Table(db, ACTION_TABLE);
        const s32* a = action == 3 && acts->count == 4 ? (const s32*)(acts->rows + 3 * 0x14) : NULL;
        const u32 added = 146;
        PCHECK(a && a[0] == 3 && a[3] == 77 && a[1] == (s32)added && Table(db, TYPE_TABLE)->count == added + 1, "an attack was not added");
        if (a) {
            const s32 id = PortModTextId(*(const u32*)(Table(db, TYPE_TABLE)->rows + added * 0x24 + 0x10));
            PCHECK(id > 0 && !strcmp(strings.strings[id], "Pull") && PortModActionTypeBase(added) == 1 && PortModActionTypeBase(2) == 2,
                   "a named attack is wrong");
            // As a battle reads it: the choice carries the action's key, which indexes the action table, and the
            // animation's name comes from the action's type (reaction_names.cpp).
            const PartAction* rows = (const PartAction*)acts->rows;
            PCHECK(rows[a[0]].key == (u32)action && rows[a[0]].type == (s32)added && !strcmp(ReactionName(rows[a[0]].type), ReactionName(1)),
                   "a battle would not find the attack or its animation (%s)", ReactionName(rows[a[0]].type));
        }
    }
    {
        // Hot reload: the file changes, the live table follows, and what the game changed itself stays.
        DeleteFileA(sidecar.c_str());
        auto head = [&](const char* body) { put("C\\patches\\parts.json", std::string("{\"parts\": [{\"id\": \"head\", \"copy\": 12, ") + body + "}]}"); };
        head("\"set\": {\"power\": 55}, \"names\": [\"Head C\"]");
        fresh();
        PortModPatchSnapshot(db);
        use("C");
        PortModPatchSnapshotApplied(db);
        const s32 id = PortModTextId((u32)row(186)[1]);
        ((s32*)(Table(db, PART_TABLE)->rows + 5 * 0x50))[6] = 1234;       // the game's own change
        head("\"set\": {\"power\": 56}, \"names\": [\"Head Z\"]");
        PortModPatchReload(db, sidecar.c_str());
        PCHECK(row(186)[5] == 56 && row(5)[6] == 1234, "a reload gave power %d, and %d for the game's own value", row(186)[5], row(5)[6]);
        PCHECK(PortModTextId((u32)row(186)[1]) == id && !strcmp(strings.strings[id], "Head Z"), "a reloaded name is wrong");
        head("\"names\": [\"Head Z\"]");
        PortModPatchReload(db, sidecar.c_str());
        PCHECK(row(186)[5] == 12, "a value taken out of a patch stayed (%d)", row(186)[5]);
        PortModPatchSnapshot(NULL);
    }
#undef PCHECK
    DeleteFileA(sidecar.c_str());
    for (const char* n : names) {
        for (const char* f : {"\\patches\\parts.json", "\\patches\\tables.json", "\\patches\\broken.json"}) DeleteFileA((root + "\\" + n + f).c_str());
        RemoveDirectoryA((root + "\\" + n + "\\patches").c_str());
        RemoveDirectoryA((root + "\\" + n).c_str());
    }
    RemoveDirectoryA(base);
    free(db);
    S().parts.clear();
    S().list.clear();
    memset(sText, 0, sizeof(sText));
    memset(sTextId, 0, sizeof(sTextId));
    sFirstType = sTypeCount = 0;
    sApplied = FALSE;
    gStringTable = keepTable;
    memcpy(gPortMods, keep, sizeof(keep));
    gPortModCount = keepCount;
    gPortOptions.noMods = keepOff;
    PortModsSetDir(keepDir);
    PortModsRefreshTextures();
    if (!fails) PortLog("selftest modpatch: ok (table patches, added parts, names, save.modparts across adding, removing and reordering mods)");
    return fails;
}
#endif
