// PC port: data mods. A mod's data/strings.json overrides entries of the game's text table (global_binary.sir,
// header slot 0xDA8: 4,274 strings that the game's string lookups read by number). --dump-data DIR writes the
// original table from the player's own disc in the same format, so it can be edited and put back.
// See docs/modding.md. The dump is game data: it never goes into the repository.
#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#include "port/port.h"
#include "port/port_json.h"
#include "port/port_mods.h"
#include "port/sir_loader.h"

struct StringTable;
extern "C++" StringTable* gStringTable;                    // 0x805FB910: the game's text table (a SirStringTable)

// For a reload: the table's strings before any mod, and which of them a mod replaced (saved with a state).
PORT_SAVED_BEGIN
static SirStringTable* sTable;
static const char** sOrig;
static u8* sChanged;
static u32 sOrigCount;
static u32 sGameCount;                    // the game's own number of strings: new numbers start here
PORT_SAVED_END

namespace {

struct Change { u32 id; std::string text; };

// Parses the whole file; fills `out` or sets r.err. Nothing is applied here.
static void ParseStrings(Reader& r, u32 count, std::vector<Change>* out) {
    if (!r.Expect('{')) return;
    bool seen = false;
    if (!r.Eat('}')) {
        for (;;) {
            std::string key;
            r.Space();
            const char* keyAt = r.p;
            if (!r.Str(&key)) return;
            if (!r.Expect(':')) return;
            if (key == "format") {
                r.Space();
                if (*r.p != '1') { r.Fail("\"format\" must be 1"); return; }
                r.p++;
            } else if (key == "table") {
                std::string t;
                if (!r.Str(&t)) return;
                if (t != "strings") { r.Fail("\"table\" must be \"strings\""); return; }
            } else if (key == "count") {
                r.Space();
                while (*r.p >= '0' && *r.p <= '9') r.p++;    // informational, written by the dump
            } else if (key == "strings") {
                seen = true;
                if (!r.Expect('{')) return;
                if (!r.Eat('}')) {
                    for (;;) {
                        std::string id, text;
                        r.Space();
                        const char* at = r.p;
                        if (!r.Str(&id)) return;
                        char* end = NULL;
                        unsigned long v = id.empty() ? 0 : strtoul(id.c_str(), &end, 10);
                        if (id.empty() || id[0] < '0' || id[0] > '9' || *end) { r.p = at; r.Fail("a string number in quotes expected (\"12\")"); return; }
                        if (v >= count) {
                            char buf[120];
                            snprintf(buf, sizeof(buf), "string %lu does not exist (the game has %u: 0-%u)", v, count, count - 1);
                            r.p = at;
                            r.Fail(buf);
                            return;
                        }
                        if (!r.Expect(':') || !r.Str(&text)) return;
                        out->push_back({(u32)v, text});
                        if (r.Eat(',')) continue;
                        if (!r.Expect('}')) return;
                        break;
                    }
                }
            } else {
                r.p = keyAt;
                std::string msg = "unknown key \"" + key + "\" (expected format, table, count, strings)";
                r.Fail(msg.c_str());
                return;
            }
            if (r.Eat(',')) continue;
            if (!r.Expect('}')) return;
            break;
        }
    }
    r.Space();
    if (*r.p) { r.Fail("text after the end of the object"); return; }
    if (!seen) r.Fail("no \"strings\" object");
}

static bool ReadWhole(const char* path, std::string* out) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    char buf[4096];
    size_t n;
    out->clear();
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) out->append(buf, n);
    fclose(f);
    if (out->size() >= 3 && !memcmp(out->data(), "\xEF\xBB\xBF", 3)) out->erase(0, 3);   // a BOM
    return true;
}

static void DumpStrings(const SirStringTable* t, const char* dir) {
    CreateDirectoryA(dir, NULL);
    char path[MAX_PATH + 32];
    snprintf(path, sizeof(path), "%s\\strings.json", dir);
    FILE* f = fopen(path, "wb");
    if (!f) { fprintf(stderr, "[port] --dump-data: cannot write %s\n", path); return; }
    fprintf(f, "{\n  \"format\": 1,\n  \"table\": \"strings\",\n  \"count\": %u,\n  \"strings\": {\n", t->count);
    for (u32 i = 0; i < t->count; i++) {
        fprintf(f, "    \"%u\": \"", i);
        const char* s = t->strings[i];
        for (; s && *s; s++) {
            unsigned char c = (unsigned char)*s;
            if (c == '"') fputs("\\\"", f);
            else if (c == '\\') fputs("\\\\", f);
            else if (c == '\n') fputs("\\n", f);
            else if (c < 0x20 || c >= 0x7F) fprintf(f, "\\u%04X", c);
            else fputc(c, f);
        }
        fprintf(f, "\"%s\n", i + 1 < t->count ? "," : "");
    }
    fputs("  }\n}\n", f);
    fclose(f);
    fprintf(stderr, "[port] --dump-data: %u strings written to %s\n", t->count, path);
}

}  // namespace

int PortModsApplyStrings(const char* json, const char** strings, u32 count, char* err, u32 errSize) {
    Reader r;
    r.p = r.start = json;
    std::vector<Change> changes;
    ParseStrings(r, count, &changes);
    if (!r.err.empty()) { snprintf(err, errSize, "%s", r.err.c_str()); return -1; }
    for (const Change& c : changes) {
        char* copy = (char*)PortHostAlloc((u32)c.text.size() + 1);   // lives as long as the game, and a savestate holds it
        if (!copy) continue;
        memcpy(copy, c.text.c_str(), c.text.size() + 1);
        strings[c.id] = copy;
    }
    return (int)changes.size();
}

// New text numbers: a mod may use numbers past the game's last string for its own lines. The table grows to the
// highest number any mod uses (plus some room so a hot reload can add a few); the new entries start empty.
static const u32 kMaxNewStrings = 1024, kNewHeadroom = 64;

static u32 WantedCount(u32 count) {
    u32 want = count;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        char path[MAX_PATH + 64];
        if ((u32)snprintf(path, sizeof(path), "%s\\%s\\data\\strings.json", PortModsDir(), m->name) >= sizeof(path)) continue;
        std::string text;
        if (!ReadWhole(path, &text)) continue;
        Reader r;
        r.p = r.start = text.c_str();
        std::vector<Change> changes;
        ParseStrings(r, count + kMaxNewStrings, &changes);
        if (!r.err.empty()) continue;                         // reported by ApplyAll
        for (const Change& c : changes) if (c.id + 1 > want) want = c.id + 1;
    }
    return want > count ? want + kNewHeadroom : count;
}

static void ApplyAll(const char** strings, u32 count) {
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        char path[MAX_PATH + 64];
        if ((u32)snprintf(path, sizeof(path), "%s\\%s\\data\\strings.json", PortModsDir(), m->name) >= sizeof(path)) continue;
        std::string text;
        char err[256];
        if (!ReadWhole(path, &text)) continue;
        int n = PortModsApplyStrings(text.c_str(), strings, count, err, sizeof(err));
        if (n < 0) fprintf(stderr, "[port] mods: %s: %s: %s; the file is ignored\n", m->name, path, err);
        else PortLog("mods: %s changes %d string%s (data/strings.json)", m->name, n, n == 1 ? "" : "s");
    }
}

// The table grows to `want` entries (new ones start empty): the game's lookups read its pointer and count.
static void Grow(u32 want) {
    if (!sTable || want <= sTable->count || !sOrig || !sChanged) return;
    const char** grown = (const char**)PortHostAlloc(want * sizeof(char*));
    const char** orig = (const char**)PortHostAlloc(want * sizeof(char*));
    u8* changed = (u8*)PortHostAlloc(want);
    u32* side = (u32*)PortHostAlloc(want * sizeof(u32));     // the table's second array: a word per string (text styling), 0 for new ones
    if (!grown || !orig || !changed || !side) return;
    if (sTable->unk04) memcpy(side, sTable->unk04, sTable->count * sizeof(u32));
    memcpy(grown, sTable->strings, sTable->count * sizeof(char*));
    memcpy(orig, sOrig, sOrigCount * sizeof(char*));
    memcpy(changed, sChanged, sOrigCount);
    for (u32 i = sTable->count; i < want; i++) grown[i] = "";
    for (u32 i = sOrigCount; i < want; i++) orig[i] = "";
    PortLog("mods: the text table grows from %u to %u strings for the mods' own text", sTable->count, want);
    sTable->strings = grown;
    sTable->unk04 = (u8*)side;
    sTable->count = want;
    sOrig = orig;
    sChanged = changed;
    sOrigCount = want;
}

static void Setup(SirStringTable* t);

bool PortModsEnsureText(u32 id) {
    SirStringTable* now = (SirStringTable*)gStringTable;
    if (now && now != sTable && now->strings && now->count && !gPortOptions.noMods) Setup(now);   // a state saved before the mods were on
    if (!sTable) return false;
    if (!sGameCount) sGameCount = sOrigCount;                // a state of an exe that did not keep it
    if (id < sTable->count) return true;
    if (id >= sGameCount + kMaxNewStrings || gPortOptions.noMods) return false;
    PortModsReloadStrings();                                 // reads the files again and grows the table for them
    return id < sTable->count;
}

int PortModsReloadStrings(void) {
    if (!sGameCount) sGameCount = sOrigCount;
    if (sTable && !gPortOptions.noMods) Grow(WantedCount(sGameCount));
    if (!sTable || !sOrig || gPortOptions.noMods || sTable->count < sOrigCount) return 0;
    std::vector<const char*> want(sOrig, sOrig + sOrigCount);
    ApplyAll(want.data(), sOrigCount);
    int changed = 0;
    for (u32 i = 0; i < sOrigCount; i++) {
        const BOOL mine = want[i] != sOrig[i];
        if (!mine && !sChanged[i]) continue;
        if (!sTable->strings[i] || !want[i] || strcmp(sTable->strings[i], want[i])) changed++;
        sTable->strings[i] = want[i];
        sChanged[i] = mine ? 1 : 0;
    }
    return changed;
}

static void Setup(SirStringTable* t) {
    sTable = t;
    sGameCount = t->count;
    sOrigCount = t->count;
    sOrig = (const char**)PortHostAlloc(t->count * sizeof(char*));
    sChanged = (u8*)PortHostAlloc(t->count);
    if (!sOrig || !sChanged) { sTable = NULL; return; }
    memcpy(sOrig, t->strings, t->count * sizeof(char*));
    if (gPortOptions.noMods) return;
    Grow(WantedCount(sGameCount));
    ApplyAll(t->strings, t->count);
    for (u32 i = 0; i < t->count; i++) sChanged[i] = t->strings[i] != sOrig[i];
}

void PortModsApplyData(u8* globalHdr) {
    SirStringTable* t = NULL;
    if (globalHdr) memcpy(&t, globalHdr + 0xDA8, sizeof(t));
    if (!t || !t->strings || !t->count) return;
    if (gPortOptions.dumpData) {
        DumpStrings(t, gPortOptions.dumpData);
        fflush(stderr);
        ExitProcess(0);                                      // the original is what was asked for: stop before any mod is applied
    }
    Setup(t);
}
#endif
