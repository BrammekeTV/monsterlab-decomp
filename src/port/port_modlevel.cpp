// PC port: level mods (include/port/port_modlevel.h).
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>

#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modlevel.h"
#include "port/port_mods.h"

namespace {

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
                else r.Fail("unknown key");
            } while (r.err.empty() && r.Eat(','));
            if (r.err.empty() && !(at && pos && was)) r.Fail("an object needs \"at\", \"pos\" and \"was\"");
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

void PortModLevelApply(const char* name, int zone, u8* data, u32 size) {
    if (gPortOptions.noMods) return;
    std::string base = name;
    const size_t slash = base.find_last_of("/\\");
    if (slash != std::string::npos) base.erase(0, slash + 1);
    std::map<u32, std::pair<PortLevelEdit, const char*>> want;   // matrix -> the last mod's edit of it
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
        for (const PortLevelEdit& e : edits)
            if (e.zone == zone) want[e.at] = std::make_pair(e, m->name);
    }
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
    if (ok) PortLog("selftest modlevel: ok (a level patch written, read and applied to a zone)");
    else PortLog("selftest modlevel: failed (%s)", error.c_str());
    return ok ? 0 : 1;
}
#endif
