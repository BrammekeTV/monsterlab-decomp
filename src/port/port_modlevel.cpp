// PC port: level mods (include/port/port_modlevel.h).
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <set>

#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modlevel.h"
#include "port/port_mods.h"

extern "C" void fn_801731C8(void* node);                    // 0x801731C8: takes a node off its list
extern "C" void fn_8017323C(u8* list, u8* node);             // 0x8017323C: appends a node to a list {head, tail, count}

// Removals and copies of the zones in memory (kept with a savestate: the game's lists point into the copies).
#define MAX_OPS 1024
#define MAX_COPIES 48
namespace {
struct Op {
    u8* zone;                     // where the game uses the zone; NULL: free
    u32 size, item, at;           // the scene item and its matrix, as offsets
    u8  kind, done;
    u8  copy;                     // add: which of sCopies
    f32 matrix[12];               // add: the copy's matrix
};
}
PORT_SAVED_BEGIN
static Op sOps[MAX_OPS];
static u8 sCopies[MAX_COPIES][PORT_LEVEL_ITEM_SIZE + PORT_LEVEL_MATRIX_SIZE];   // an item and its matrices behind it
PORT_SAVED_END

namespace {

u32 BeW(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

f32 BeF(const u8* p) {
    const u32 v = (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3];
    f32 f;
    memcpy(&f, &v, 4);
    return f;
}
void PutBeF(u8* p, f32 f) {
    u32 v;
    memcpy(&v, &f, 4);
    p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v;
}

bool Number(Reader& r, f32* out) {
    r.Space();
    char* end = NULL;
    const double v = strtod(r.p, &end);
    if (end == r.p || !(v > -1e7 && v < 1e7)) { r.Fail("a number expected"); return false; }
    r.p = end;
    *out = (f32)v;
    return true;
}

bool Vector(Reader& r, f32* out) {
    return r.Expect('[') && Number(r, out) && r.Expect(',') && Number(r, out + 1) && r.Expect(',') && Number(r, out + 2) && r.Expect(']');
}

}  // namespace

void PortLevelTurn(const f32* turn, f32 scale, f32* v) {
    const f32 d = 3.14159265f / 180.0f;
    for (int axis = 0; axis < 3; axis++) {
        if (turn[axis] == 0) continue;
        const f32 c = cosf(turn[axis] * d), s = sinf(turn[axis] * d);
        const int a = (axis + 1) % 3, b = (axis + 2) % 3;
        const f32 x = v[a], y = v[b];
        v[a] = c * x - s * y;
        v[b] = s * x + c * y;
    }
    for (int i = 0; i < 3; i++) v[i] *= scale;
}

bool PortLevelParse(const char* text, std::vector<PortLevelEdit>* out, std::string* error) {
    Reader r;
    r.p = r.start = !strncmp(text, "\xEF\xBB\xBF", 3) ? text + 3 : text;
    std::vector<PortLevelEdit> found;
    std::string key;
    if (r.Expect('{') && r.Str(&key) && (key == "objects" || (r.Fail("\"objects\" expected"), false)) && r.Expect(':') && r.Expect('[') &&
        !r.Eat(']')) {
        do {
            PortLevelEdit e;
            bool at = false, pos = false, was = false;
            f32 flag = 0;
            if (!r.Expect('{')) break;
            do {
                std::string k, v;
                if (!r.Str(&k) || !r.Expect(':')) break;
                f32 n = 0;
                if (k == "zone") { if (Number(r, &n)) e.zone = (int)n; }
                else if (k == "at") { at = r.Str(&v); e.at = (u32)strtoul(v.c_str(), NULL, 0); }
                else if (k == "pos") pos = Vector(r, e.pos);
                else if (k == "turn") Vector(r, e.turn);
                else if (k == "scale") Number(r, &e.scale);
                else if (k == "was") was = Vector(r, e.was);
                else if (k == "remove") { if (Number(r, &flag) && flag != 0) e.kind = PORT_LEVEL_REMOVE; }
                else if (k == "add") { if (Number(r, &flag) && flag != 0) e.kind = PORT_LEVEL_ADD; }
                else if (k == "items") {
                    if (r.Expect('[') && !r.Eat(']')) {
                        do {
                            if (!r.Str(&v)) break;
                            e.items.push_back((u32)strtoul(v.c_str(), NULL, 0));
                        } while (r.Eat(',') && e.items.size() < 64);
                        r.Expect(']');
                    }
                }
                else r.Fail("unknown key");
            } while (r.err.empty() && r.Eat(','));
            if (r.err.empty() && !(at && pos && was)) r.Fail("an object needs \"at\", \"pos\" and \"was\"");
            if (r.err.empty() && e.kind != PORT_LEVEL_MOVE && e.items.empty()) r.Fail("\"remove\" and \"add\" need \"items\"");
            if (!r.err.empty() || !r.Expect('}')) break;
            found.push_back(e);
        } while (r.Eat(','));
        r.Expect(']');
    }
    r.Expect('}');
    r.Space();
    if (r.err.empty() && *r.p) r.Fail("text after the end");
    if (!r.err.empty()) { if (error) *error = r.err; return false; }
    out->insert(out->end(), found.begin(), found.end());
    return true;
}

std::string PortLevelWrite(const std::vector<PortLevelEdit>& edits) {
    std::string out = "{\"objects\": [";
    for (size_t i = 0; i < edits.size(); i++) {
        const PortLevelEdit& e = edits[i];
        char b[400];
        snprintf(b, sizeof(b), "%s\n  {\"zone\": %d, \"at\": \"0x%X\", \"pos\": [%.9g, %.9g, %.9g], \"turn\": [%.9g, %.9g, %.9g], \"scale\": %.9g, \"was\": [%.9g, %.9g, %.9g]}",
                 i ? "," : "", e.zone, e.at, e.pos[0], e.pos[1], e.pos[2], e.turn[0], e.turn[1], e.turn[2], e.scale, e.was[0], e.was[1], e.was[2]);
        out += b;
        if (e.kind != PORT_LEVEL_MOVE) {
            out.pop_back();                                 // the closing brace
            out += e.kind == PORT_LEVEL_REMOVE ? ", \"remove\": 1, \"items\": [" : ", \"add\": 1, \"items\": [";
            for (size_t k = 0; k < e.items.size(); k++) {
                snprintf(b, sizeof(b), "%s\"0x%X\"", k ? ", " : "", e.items[k]);
                out += b;
            }
            out += "]}";
        }
    }
    return out + "\n]}\n";
}

bool PortLevelPatch(u8* zone, u32 size, const PortLevelEdit& e) {
    if ((e.at & 3) || (u64)e.at + 48 > size) return false;
    u8* m = zone + e.at;
    for (int i = 0; i < 3; i++)
        if (!(fabsf(BeF(m + 36 + i * 4) - e.was[i]) <= 0.001f + fabsf(e.was[i]) * 1e-6f)) return false;
    for (int b = 0; b < 3; b++) {                            // the images of the object's x, y and z axes
        f32 v[3] = {BeF(m + b * 12), BeF(m + b * 12 + 4), BeF(m + b * 12 + 8)};
        PortLevelTurn(e.turn, e.scale, v);
        for (int i = 0; i < 3; i++) PutBeF(m + b * 12 + i * 4, v[i]);
    }
    for (int i = 0; i < 3; i++) PutBeF(m + 36 + i * 4, e.pos[i]);
    return true;
}

namespace {

bool Fits(const u8* data, u32 size, const PortLevelEdit& e) {
    if ((e.at & 3) || (u64)e.at + 48 > size) return false;
    for (int i = 0; i < 3; i++)
        if (!(fabsf(BeF(data + e.at + 36 + i * 4) - e.was[i]) <= 0.001f + fabsf(e.was[i]) * 1e-6f)) return false;
    return true;
}

// Queues the removal or the copies of one edit, from the zone's bytes as the disc has them.
bool Queue(const PortLevelEdit& e, const u8* data, u32 size, u8* place) {
    if (!Fits(data, size, e)) return false;
    if (e.items.empty() || e.items[0] + 8 > size) return false;
    const u32 matrixWord = BeW(data + e.items[0] + 4);        // the address the file has for the matrix
    for (u32 item : e.items)                                 // every item must be one that this matrix places
        if ((item & 3) || (u64)item + PORT_LEVEL_ITEM_SIZE > size || BeW(data + item + 4) != matrixWord) return false;
    f32 matrix[12];
    {
        u8 moved[48];                                        // the disc's matrix with the edit's turn, scale and place
        memcpy(moved, data + e.at, 48);
        PortLevelEdit local = e;
        local.at = 0;
        if (!PortLevelPatch(moved, sizeof(moved), local)) return false;
        for (int i = 0; i < 12; i++) matrix[i] = BeF(moved + i * 4);
    }
    for (u32 item : e.items) {
        int slot = -1;
        for (int i = 0; i < MAX_OPS && slot < 0; i++) if (!sOps[i].zone) slot = i;
        int copy = 0;
        if (e.kind == PORT_LEVEL_ADD) {
            bool used[MAX_COPIES] = {};
            for (const Op& o : sOps) if (o.zone && o.kind == PORT_LEVEL_ADD) used[o.copy] = true;
            while (copy < MAX_COPIES && used[copy]) copy++;
        }
        if (slot < 0 || copy >= MAX_COPIES) { PortLog("mods: too many removed or added objects (%d, %d copies)", MAX_OPS, MAX_COPIES); return true; }
        Op& o = sOps[slot];
        o.zone = place; o.size = size; o.item = item; o.at = e.at; o.kind = (u8)e.kind; o.done = 0; o.copy = (u8)copy;
        memcpy(o.matrix, matrix, sizeof(o.matrix));
    }
    return true;
}

bool Inside(const Op& o, const u8* p) { return p >= o.zone && p < o.zone + o.size; }

void RunOp(Op& o) {
    u8* item = o.zone + o.item;
    if (*(u8**)(item + 4) != o.zone + o.at) return;          // not converted yet, or the zone is gone
    u8* list = *(u8**)(item + 0xC0);                         // the list the item's link is on
    if (list && !Inside(o, list)) return;
    if (o.kind == PORT_LEVEL_REMOVE) {
        if (!list) return;
        fn_801731C8(item + 0xB8);
        if (!o.done) PortLog("mods: object item 0x%X taken off its zone's list", o.item);
        o.done = 1;
        return;
    }
    u8* copy = sCopies[o.copy];
    u8* link = copy + 0xB8;
    if (!list) {                                             // the original was removed after the copy was made
        list = o.done ? *(u8**)(copy + 0xC0) : NULL;
        if (!list || !Inside(o, list)) return;
    }
    int n = 0;
    for (u8* node = *(u8**)list; node && n < 100000; node = *(u8**)node, n++)
        if (node == link) return;                            // on the list already
    memcpy(copy, item, PORT_LEVEL_ITEM_SIZE);
    memcpy(copy + PORT_LEVEL_ITEM_SIZE, o.matrix, sizeof(o.matrix));
    memcpy(copy + PORT_LEVEL_ITEM_SIZE + 48, o.matrix, sizeof(o.matrix));
    *(u8**)(copy + 4) = copy + PORT_LEVEL_ITEM_SIZE;
    *(u32*)(copy + 0xC) &= ~4u;                              // not one the engine allocated: it must not free it
    memset(link, 0, 12);
    fn_8017323C(list, link);
    if (!o.done) PortLog("mods: object item 0x%X copied", o.item);
    o.done = 1;
}

}  // namespace

void PortModLevelFrame(void) {
    for (int kind : {PORT_LEVEL_ADD, PORT_LEVEL_REMOVE})     // copies first: a removed object may have copies
        for (Op& o : sOps)
            if (o.zone && o.kind == kind) RunOp(o);
}

void PortModLevelApply(const char* name, int zone, u8* data, u32 size, u8* place) {
    for (Op& o : sOps)                                       // what was in this memory is gone
        if (o.zone && place < o.zone + o.size && o.zone < place + size) o.zone = NULL;
    if (gPortOptions.noMods) return;
    std::string base = name;
    const size_t slash = base.find_last_of("/\\");
    if (slash != std::string::npos) base.erase(0, slash + 1);
    std::map<u32, std::pair<PortLevelEdit, const char*>> want;   // matrix -> the last mod's edit of it
    std::vector<std::pair<PortLevelEdit, const char*>> adds;
    std::set<u32> removed;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string path = std::string(PortModsDir()) + "\\" + m->name + "\\levels\\" + base + ".json";
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) continue;
        std::string text, error;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (1u << 22)) text.append(buf, n);
        fclose(f);
        std::vector<PortLevelEdit> edits;
        if (!PortLevelParse(text.c_str(), &edits, &error)) { PortLog("mods: %s: %s: %s; the file is ignored", m->name, path.c_str(), error.c_str()); continue; }
        for (const PortLevelEdit& e : edits) {
            if (e.zone != zone) continue;
            if (e.kind == PORT_LEVEL_ADD) adds.push_back(std::make_pair(e, m->name));
            else if (e.kind == PORT_LEVEL_MOVE) want[e.at] = std::make_pair(e, m->name);
            else if (removed.insert(e.at).second) adds.push_back(std::make_pair(e, m->name));
        }
    }
    int queued[3] = {};
    for (const auto& a : adds) {                             // before the moves: they read the disc's matrices
        if (Queue(a.first, data, size, place)) queued[a.first.kind]++;
        else PortLog("mods: %s: %s zone %d: no object at 0x%X is where the mod says; left out", a.second, base.c_str(), zone, a.first.at);
    }
    if (queued[PORT_LEVEL_REMOVE] || queued[PORT_LEVEL_ADD])
        PortLog("mods: %s zone %d: %d object(s) to remove, %d to add", base.c_str(), zone, queued[PORT_LEVEL_REMOVE], queued[PORT_LEVEL_ADD]);
    int done = 0;
    const char* last = "";
    for (const auto& w : want) {
        if (PortLevelPatch(data, size, w.second.first)) { done++; last = w.second.second; }
        else PortLog("mods: %s: %s zone %d: no object at 0x%X is where the mod says; left out", w.second.second, base.c_str(), zone, w.first);
    }
    if (done) PortLog("mods: %s zone %d: %d object%s moved (%s)", base.c_str(), zone, done, done == 1 ? "" : "s", last);
}

int PortSelfTestModLevel(void) {
    u8 zone[64] = {};
    const f32 matrix[12] = {1, 0, 0, 0, 1, 0, 0, 0, 1, 10, 20, 30};
    for (int i = 0; i < 12; i++) PutBeF(zone + 8 + i * 4, matrix[i]);
    PortLevelEdit e;
    e.zone = 3; e.at = 8; e.scale = 2;
    e.pos[0] = 1.5f; e.pos[1] = -2; e.pos[2] = 3;
    e.turn[2] = 90;
    memcpy(e.was, matrix + 9, sizeof(e.was));
    std::vector<PortLevelEdit> back;
    std::string error;
    bool ok = PortLevelParse(PortLevelWrite({e}).c_str(), &back, &error) && back.size() == 1 && back[0].zone == 3 && back[0].at == 8 &&
              back[0].turn[2] == 90 && back[0].pos[1] == -2;
    ok = ok && PortLevelPatch(zone, sizeof(zone), back[0]);
    // x turned 90 degrees about z is y, twice as long.
    ok = ok && fabsf(BeF(zone + 8)) < 1e-5f && fabsf(BeF(zone + 12) - 2) < 1e-5f && BeF(zone + 8 + 36) == 1.5f;
    ok = ok && !PortLevelPatch(zone, sizeof(zone), back[0]);   // the position is no longer the disc's: left out
    e.at = 60;
    ok = ok && !PortLevelPatch(zone, sizeof(zone), e) && !PortLevelParse("{\"objects\": [{\"zone\": 1}]}", &back, &error);
    PortLevelEdit gone = e;
    gone.at = 8;
    gone.kind = PORT_LEVEL_ADD;
    gone.items = {0x40, 0x120};
    back.clear();
    ok = ok && PortLevelParse(PortLevelWrite({gone}).c_str(), &back, &error) && back.size() == 1 && back[0].kind == PORT_LEVEL_ADD &&
         back[0].items.size() == 2 && back[0].items[1] == 0x120;
    gone.kind = PORT_LEVEL_REMOVE;
    back.clear();
    ok = ok && PortLevelParse(PortLevelWrite({gone}).c_str(), &back, &error) && back[0].kind == PORT_LEVEL_REMOVE;
    if (ok) PortLog("selftest modlevel: ok (a level patch written, read and applied to a zone)");
    else PortLog("selftest modlevel: failed (%s)", error.c_str());
    return ok ? 0 : 1;
}
#endif
