// PC port: the mod tool's decoders (include/port/port_modschema.h, docs/concepts/mod-tools.md "Decoders").
// Every file of a mod as named fields: schemas for the binary formats the port's mods use (.mlm models, .part
// parts with their display lists, vertex arrays, lights and attack effects, PNG and DDS pictures), a JSON tree that
// keeps every byte, and mod.ini's lines. The formats are the port's own (include/port/port_modmodels.h,
// src/port/port_mod_parts.cpp, tools/mods/blackhole/build_mod.py) and the console's GX command stream; no game data.
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include <algorithm>
#include <map>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/port_modschema.h"

// ======================================================================================== fields

u32 MsField::ElemSize() const {
    switch (type) {
        case MS_U8: case MS_S8: case MS_CHARS: case MS_BYTES: return 1;
        case MS_U16: case MS_S16: return 2;
        default: return 4;
    }
}

MsField& MsSchema::Add(const char* n, u32 off, MsType t, u16 count) {
    MsField f;
    f.name = n;
    f.off = off;
    f.type = t;
    f.count = count;
    if (t == MS_CHARS) f.view = MSV_TEXT;
    if (t == MS_BYTES) f.view = MSV_HEX;
    fields.push_back(f);
    return fields.back();
}

bool MsSchema::Finish(std::string* why) {
    std::stable_sort(fields.begin(), fields.end(), [](const MsField& a, const MsField& b) { return a.off < b.off; });
    std::vector<MsField> out;
    u32 at = 0;
    char b[64];
    for (const MsField& f : fields) {
        if (f.off < at || f.off + f.Size() > size) {
            if (why) *why = name + ": field " + f.name + " overlaps another or runs past the record";
            return false;
        }
        if (f.off > at) {
            snprintf(b, sizeof(b), "unknown +0x%X", at);
            MsField u;
            u.name = b; u.off = at; u.type = MS_BYTES; u.count = (u16)(f.off - at); u.view = MSV_HEX; u.unknown = true;
            out.push_back(u);
        }
        out.push_back(f);
        at = f.off + f.Size();
    }
    if (at < size) {
        snprintf(b, sizeof(b), "unknown +0x%X", at);
        MsField u;
        u.name = b; u.off = at; u.type = MS_BYTES; u.count = (u16)(size - at); u.view = MSV_HEX; u.unknown = true;
        out.push_back(u);
    }
    fields.swap(out);
    return true;
}

static u32 RdU(const u8* p, u32 n, bool le) {
    u32 v = 0;
    for (u32 i = 0; i < n; i++) v |= (u32)p[le ? i : n - 1 - i] << (8 * i);
    return v;
}
static void WrU(u8* p, u32 n, bool le, u32 v) {
    for (u32 i = 0; i < n; i++) p[le ? i : n - 1 - i] = (u8)(v >> (8 * i));
}

double MsGet(const MsSchema& s, const MsField& f, const u8* rec, int i) {
    const u8* p = rec + f.off + (u32)i * f.ElemSize();
    switch (f.type) {
        case MS_U8: case MS_CHARS: case MS_BYTES: return p[0];
        case MS_S8: return (s8)p[0];
        case MS_U16: return RdU(p, 2, s.little);
        case MS_S16: return (s16)RdU(p, 2, s.little);
        case MS_U32: return RdU(p, 4, s.little);
        case MS_S32: return (s32)RdU(p, 4, s.little);
        case MS_F32: { u32 u = RdU(p, 4, s.little); f32 v; memcpy(&v, &u, 4); return v; }
    }
    return 0;
}

void MsSet(const MsSchema& s, const MsField& f, u8* rec, double v, int i) {
    u8* p = rec + f.off + (u32)i * f.ElemSize();
    auto clamp = [](double x, double lo, double hi) { return x != x ? 0 : x < lo ? lo : x > hi ? hi : x; };
    switch (f.type) {
        case MS_U8: case MS_CHARS: case MS_BYTES: p[0] = (u8)clamp(floor(v + 0.5), 0, 255); break;
        case MS_S8: p[0] = (u8)(s8)clamp(floor(v + 0.5), -128, 127); break;
        case MS_U16: WrU(p, 2, s.little, (u32)clamp(floor(v + 0.5), 0, 65535)); break;
        case MS_S16: WrU(p, 2, s.little, (u32)(u16)(s16)clamp(floor(v + 0.5), -32768, 32767)); break;
        case MS_U32: WrU(p, 4, s.little, (u32)clamp(floor(v + 0.5), 0, 4294967295.0)); break;
        case MS_S32: WrU(p, 4, s.little, (u32)(s32)clamp(floor(v + 0.5), -2147483648.0, 2147483647.0)); break;
        case MS_F32: {
            u32 old = RdU(p, 4, s.little);
            f32 was;
            memcpy(&was, &old, 4);
            f32 now = (f32)v;
            if (was != was && now != now) break;            // NaN stays the NaN it was
            if (was == now && (old >> 31) == (signbit(now) ? 1u : 0u)) break;   // the same value (and sign of zero): leave the bits
            u32 u;
            memcpy(&u, &now, 4);
            WrU(p, 4, s.little, u);
            break;
        }
    }
}

namespace { std::string Fmt(const char* f, ...); }

static std::string Num(double v, bool fl) {
    char b[48];
    if (fl) snprintf(b, sizeof(b), "%.4g", v);
    else snprintf(b, sizeof(b), "%.0f", v);
    return b;
}

std::string MsText(const MsSchema& s, const MsField& f, const u8* rec) {
    char b[96];
    const bool fl = f.type == MS_F32 || f.scale != 1;
    if (f.type == MS_CHARS) {
        std::string t;
        for (u32 i = 0; i < f.count && rec[f.off + i]; i++) t += (char)rec[f.off + i];
        return "\"" + t + "\"";
    }
    if (f.type == MS_BYTES) {
        std::string t;
        for (u32 i = 0; i < f.count && i < 24; i++) { snprintf(b, sizeof(b), "%02X ", rec[f.off + i]); t += b; }
        if (f.count > 24) t += "...";
        else if (!t.empty()) t.pop_back();
        return t;
    }
    if (f.view == MSV_RGB565) {
        u32 c = (u32)MsGet(s, f, rec);
        snprintf(b, sizeof(b), "#%02X%02X%02X", (c >> 11) * 255 / 31, (c >> 5 & 63) * 255 / 63, (c & 31) * 255 / 31);
        return b;
    }
    if ((f.view == MSV_RGB || f.view == MSV_RGBA) && f.type == MS_U8) {
        std::string t = "#";
        for (u32 i = 0; i < f.count; i++) { snprintf(b, sizeof(b), "%02X", rec[f.off + i]); t += b; }
        return t;
    }
    std::string t;
    for (u32 i = 0; i < f.count; i++) {
        double v = MsGet(s, f, rec, (int)i) * f.scale;
        if (i) t += ", ";
        if (f.view == MSV_HEX || f.view == MSV_HASH) { snprintf(b, sizeof(b), f.ElemSize() == 4 ? "0x%08X" : "0x%X", (u32)(s64)v); t += b; }
        else t += Num(v, fl);
    }
    if (f.view == MSV_BITS) {
        const u32 v = (u32)MsGet(s, f, rec);
        std::string on;
        for (const MsBits& b : f.bits) {
            const u32 x = v >> b.shift & ((1u << b.width) - 1);
            std::string n = Fmt("%u", x);
            for (const MsName& e : b.names) if (e.value == (long long)x) n = e.name;
            if (!b.names.empty() && x == 0 && b.width <= 2 && n == "none") continue;      // leave out what is off
            on += (on.empty() ? "" : ", ") + b.name + " " + n;
        }
        return t + " (" + on + ")";
    }
    if (f.view == MSV_ENUM) {
        long long v = (long long)MsGet(s, f, rec);
        const char* n = "?";
        for (const MsName& e : f.names) if (e.value == v) n = e.name.c_str();
        t += std::string(" (") + n + ")";
    } else if (f.view == MSV_FLAGS) {
        u32 v = (u32)MsGet(s, f, rec);
        std::string on;
        for (const MsName& e : f.names) if (v & (u32)e.value) { if (!on.empty()) on += " | "; on += e.name; }
        t += " (" + (on.empty() ? std::string("none") : on) + ")";
    } else if (f.view == MSV_BOOL) {
        t = MsGet(s, f, rec) != 0 ? "yes" : "no";
    }
    if (!f.unit.empty() && f.view != MSV_ENUM && f.view != MSV_FLAGS) t += " " + f.unit;
    return t;
}

// ======================================================================================== JSON

namespace {

struct JParse {
    const char* p;
    const char* start;
    std::string err;
    void Fail(const char* what) {
        if (!err.empty()) return;
        int line = 1, col = 1;
        for (const char* c = start; c < p; c++) { if (*c == '\n') { line++; col = 1; } else col++; }
        char b[200];
        snprintf(b, sizeof(b), "line %d, column %d: %s", line, col, what);
        err = b;
    }
    std::string Space() {
        const char* a = p;
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
        return std::string(a, p);
    }
    bool Str(std::string* out) {                       // at the opening quote; UTF-8 out
        p++;
        out->clear();
        for (;;) {
            unsigned char c = (unsigned char)*p;
            if (!c) { Fail("the string is not closed"); return false; }
            if (c == '"') { p++; return true; }
            if (c < 0x20) { Fail("a line break inside a string"); return false; }
            if (c != '\\') { out->push_back((char)c); p++; continue; }
            p++;
            char e = *p++;
            u32 cp = 0;
            switch (e) {
                case '"': cp = '"'; break;
                case '\\': cp = '\\'; break;
                case '/': cp = '/'; break;
                case 'b': cp = 8; break;
                case 'f': cp = 12; break;
                case 'n': cp = 10; break;
                case 'r': cp = 13; break;
                case 't': cp = 9; break;
                case 'u':
                    for (int i = 0; i < 4; i++) {
                        char h = *p++;
                        int d = h >= '0' && h <= '9' ? h - '0' : h >= 'a' && h <= 'f' ? h - 'a' + 10 : h >= 'A' && h <= 'F' ? h - 'A' + 10 : -1;
                        if (d < 0) { p--; Fail("four hex digits expected after \\u"); return false; }
                        cp = cp << 4 | (u32)d;
                    }
                    break;
                default: p--; Fail("unknown escape in a string"); return false;
            }
            if (cp < 0x80) out->push_back((char)cp);
            else if (cp < 0x800) { out->push_back((char)(0xC0 | cp >> 6)); out->push_back((char)(0x80 | (cp & 63))); }
            else { out->push_back((char)(0xE0 | cp >> 12)); out->push_back((char)(0x80 | (cp >> 6 & 63))); out->push_back((char)(0x80 | (cp & 63))); }
        }
    }
    bool Value(MsJson* j, int depth) {
        if (depth > 40) { Fail("nested too deeply"); return false; }
        const char* a = p;
        if (*p == '{' || *p == '[') {
            const bool obj = *p == '{';
            const char close = obj ? '}' : ']';
            j->kind = obj ? 'o' : 'a';
            std::string gap(1, *p++);
            gap += Space();
            if (*p == close) { p++; j->gaps.push_back(gap + close); j->raw.assign(a, p); return true; }
            for (;;) {
                if (obj) {
                    if (*p != '"') { Fail("a key in quotes expected"); return false; }
                    const char* k = p;
                    std::string key;
                    if (!Str(&key)) return false;
                    gap.append(k, p);
                    gap += Space();
                    if (*p != ':') { Fail("':' expected"); return false; }
                    gap += *p++;
                    gap += Space();
                    j->keys.push_back(key);
                }
                j->gaps.push_back(gap);
                j->kids.push_back(MsJson());
                if (!Value(&j->kids.back(), depth + 1)) return false;
                gap = Space();
                if (*p == ',') { gap += *p++; gap += Space(); continue; }
                if (*p == close) { gap += *p++; j->gaps.push_back(gap); break; }
                Fail(obj ? "',' or '}' expected" : "',' or ']' expected");
                return false;
            }
            j->raw.assign(a, p);
            return true;
        }
        if (*p == '"') { j->kind = 's'; if (!Str(&j->str)) return false; j->raw.assign(a, p); return true; }
        if (!strncmp(p, "true", 4) || !strncmp(p, "false", 5)) { j->kind = 'b'; j->num = *p == 't'; p += *p == 't' ? 4 : 5; j->raw.assign(a, p); return true; }
        if (!strncmp(p, "null", 4)) { j->kind = 'z'; p += 4; j->raw.assign(a, p); return true; }
        char* e = NULL;
        double v = strtod(p, &e);
        if (e == p) { Fail("a value expected"); return false; }
        j->kind = 'n';
        j->num = v;
        p = e;
        j->raw.assign(a, p);
        return true;
    }
};

void Quote(const std::string& s, std::string* out) {
    *out += '"';
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') { *out += '\\'; *out += (char)c; }
        else if (c == '\n') *out += "\\n";
        else if (c == '\t') *out += "\\t";
        else if (c < 0x20) { char b[8]; snprintf(b, sizeof(b), "\\u%04x", c); *out += b; }
        else *out += (char)c;
    }
    *out += '"';
}

void Write(const MsJson& j, std::string* out) {
    if (j.kind == 'o' || j.kind == 'a') {
        bool changed = j.dirty;
        // A container is rewritten from its pieces: unchanged children give back their own text.
        if (!changed && j.gaps.size() == j.kids.size() + 1) {
            for (size_t i = 0; i < j.kids.size(); i++) { *out += j.gaps[i]; Write(j.kids[i], out); }
            *out += j.gaps.back();
            return;
        }
        // Rebuilt (elements added or removed): the gaps that are there are reused, new ones copy the last.
        const bool obj = j.kind == 'o';
        if (j.kids.empty()) { *out += obj ? "{}" : "[]"; return; }
        for (size_t i = 0; i < j.kids.size(); i++) {
            std::string gap;
            if (i < j.gaps.size() && i + 1 < j.gaps.size()) gap = j.gaps[i];
            else if (j.gaps.size() >= 3) gap = j.gaps[j.gaps.size() - 2];
            else gap = i ? (obj ? ", " : ", ") : (obj ? "{" : "[");
            if (obj) {                                        // the key in the gap is this member's
                size_t q = gap.find('"');
                std::string lead = q == std::string::npos ? gap : gap.substr(0, q);
                if (q == std::string::npos && !i) lead = obj ? "{" : "[";
                std::string key;
                Quote(j.keys[i], &key);
                gap = lead + key + ": ";
                if (i == 0 && lead.empty()) gap = "{" + gap;
            }
            *out += gap;
            Write(j.kids[i], out);
        }
        *out += j.gaps.size() >= 2 ? j.gaps.back() : (obj ? "}" : "]");
        return;
    }
    if (!j.dirty) { *out += j.raw; return; }
    if (j.kind == 's') Quote(j.str, out);
    else if (j.kind == 'b') *out += j.num ? "true" : "false";
    else if (j.kind == 'z') *out += "null";
    else {
        char b[40];
        if (j.num == floor(j.num) && fabs(j.num) < 1e15) snprintf(b, sizeof(b), "%.0f", j.num);
        else {
            snprintf(b, sizeof(b), "%.6g", j.num);
            if (strtod(b, NULL) != j.num) snprintf(b, sizeof(b), "%.9g", j.num);
        }
        *out += b;
    }
}

}  // namespace

MsJson* MsJson::Get(const char* key) {
    for (size_t i = 0; i < keys.size(); i++) if (keys[i] == key) return &kids[i];
    return NULL;
}
void MsJson::SetNum(double v) { if (kind == 'n' && v == num) return; kind = 'n'; num = v; dirty = true; }
void MsJson::SetStr(const std::string& v) { if (kind == 's' && v == str) return; kind = 's'; str = v; dirty = true; }
void MsJson::SetBool(bool v) { if (kind == 'b' && (num != 0) == v) return; kind = 'b'; num = v; dirty = true; }
MsJson& MsJson::Append(const MsJson& like) {
    kids.push_back(like);
    if (kind == 'o') keys.push_back(keys.empty() ? std::string("new") : keys.back() + "_copy");
    dirty = true;
    return kids.back();
}
void MsJson::Remove(size_t i) {
    if (i >= kids.size()) return;
    kids.erase(kids.begin() + i);
    if (kind == 'o') keys.erase(keys.begin() + i);
    if (i + 1 < gaps.size()) gaps.erase(gaps.begin() + i + (i ? 0 : 1));   // keep the opening gap
    dirty = true;
}

bool MsJsonParse(const std::string& text, MsJson* out, std::string* why) {
    JParse r;
    r.p = r.start = text.c_str();
    *out = MsJson();
    std::string lead = r.Space();
    if (!r.Value(out, 0)) { if (why) *why = r.err; return false; }
    std::string tail = r.Space();
    if (*r.p) { r.Fail("text after the end"); if (why) *why = r.err; return false; }
    // The text around the whole value rides on the root: before its first gap and after its last.
    if (out->kind == 'o' || out->kind == 'a') {
        out->gaps.front() = lead + out->gaps.front();
        out->gaps.back() += tail;
    } else out->raw = lead + out->raw + tail;
    return true;
}

std::string MsJsonWrite(const MsJson& j) {
    std::string out;
    Write(j, &out);
    return out;
}

// ======================================================================================== the document

int MsDoc::AddItem(int parent, MsItemKind k, const std::string& label, u32 off, u32 size, int schema) {
    MsItem it;
    it.label = label;
    it.kind = k;
    it.parent = parent;
    it.off = off;
    it.size = size;
    it.schema = schema;
    items.push_back(it);
    int i = (int)items.size() - 1;
    if (parent >= 0) items[parent].kids.push_back(i);
    return i;
}

int MsDoc::AddSchema(MsSchema* s) {
    schemas.emplace_back(s);
    return (int)schemas.size() - 1;
}

int MsDoc::Record(int parent, const std::string& label, int schema, u32 off) {
    return AddItem(parent, MSI_RECORD, label, off, schemas[schema]->size, schema);
}

bool MsDoc::Dirty(void) const { return bytes != disk; }

void MsDoc::Sync(void) {
    if (isJson) { std::string t = MsJsonWrite(json); bytes.assign(t.begin(), t.end()); }
    else if (isIni) { std::string t; for (const std::string& l : ini) t += l; bytes.assign(t.begin(), t.end()); }
}

// ======================================================================================== GX display lists

namespace {

std::string Fmt(const char* f, ...) {
    char b[512];
    va_list a;
    va_start(a, f);
    vsnprintf(b, sizeof(b), f, a);
    va_end(a);
    return b;
}

// What the CP registers say about a vertex (GX: VCD lo/hi, VAT A/B/C per format), and the array strides.
struct GxState {
    u32 vcdLo = 0, vcdHi = 0, vat[8][3] = {}, stride[16] = {}, base[16] = {};
    bool baseAt[16] = {};
    u32 baseOff[16] = {};      // where the last array base word lies in the file (for the .part's address fixes)
    u32 lastVat = 0;
};

const char* const kAttr[21] = {"matrix index", "texture 0 matrix", "texture 1 matrix", "texture 2 matrix", "texture 3 matrix",
                               "texture 4 matrix", "texture 5 matrix", "texture 6 matrix", "texture 7 matrix", "position", "normal",
                               "colour 0", "colour 1", "texture 0", "texture 1", "texture 2", "texture 3", "texture 4", "texture 5",
                               "texture 6", "texture 7"};

u32 AttrType(const GxState& g, int a) {     // 0 none, 1 direct, 2 index8, 3 index16
    if (a == 0) return g.vcdLo & 1;
    if (a <= 8) return g.vcdLo >> a & 1;
    if (a <= 12) return g.vcdLo >> (9 + 2 * (a - 9)) & 3;
    return g.vcdHi >> (2 * (a - 13)) & 3;
}

// cnt, fmt, frac of an attribute in VAT format v (a >= 9)
void AttrFormat(const GxState& g, int v, int a, u32* cnt, u32* fmt, u32* frac) {
    const u32 A = g.vat[v][0], B = g.vat[v][1], C = g.vat[v][2];
    *frac = 0;
    switch (a) {
        case 9: *cnt = A & 1; *fmt = A >> 1 & 7; *frac = A >> 4 & 31; break;
        case 10: *cnt = A >> 9 & 1; *fmt = A >> 10 & 7; *frac = (A >> 10 & 7) == 1 ? 6 : (A >> 10 & 7) == 3 ? 14 : 0; break;
        case 11: *cnt = A >> 13 & 1; *fmt = A >> 14 & 7; break;
        case 12: *cnt = A >> 17 & 1; *fmt = A >> 18 & 7; break;
        case 13: *cnt = A >> 21 & 1; *fmt = A >> 22 & 7; *frac = A >> 25 & 31; break;
        case 14: *cnt = B & 1; *fmt = B >> 1 & 7; *frac = B >> 4 & 31; break;
        case 15: *cnt = B >> 9 & 1; *fmt = B >> 10 & 7; *frac = B >> 13 & 31; break;
        case 16: *cnt = B >> 18 & 1; *fmt = B >> 19 & 7; *frac = B >> 22 & 31; break;
        case 17: *cnt = B >> 27 & 1; *fmt = B >> 28 & 7; *frac = C & 31; break;
        case 18: *cnt = C >> 5 & 1; *fmt = C >> 6 & 7; *frac = C >> 9 & 31; break;
        case 19: *cnt = C >> 14 & 1; *fmt = C >> 15 & 7; *frac = C >> 18 & 31; break;
        default: *cnt = C >> 23 & 1; *fmt = C >> 24 & 7; *frac = C >> 27 & 31; break;
    }
}

// The fields of one attribute's value (direct, or an element of its array), added at `off`; its size.
u32 AddAttrValue(MsSchema* s, const GxState& g, int v, int a, u32 off) {
    u32 cnt, fmt, frac;
    AttrFormat(g, v, a, &cnt, &fmt, &frac);
    const char* n = kAttr[a];
    if (a == 11 || a == 12) {                        // colours
        static const u32 kSize[8] = {2, 3, 4, 2, 3, 4, 4, 4};
        if (fmt == 0) s->Add(n, off, MS_U16).View(MSV_RGB565).Help("5:6:5 colour");
        else if (fmt == 1) s->Add(n, off, MS_U8, 3).View(MSV_RGB);
        else if (fmt == 2) { s->Add(n, off, MS_U8, 3).View(MSV_RGB); s->Add("(not used)", off + 3, MS_U8).View(MSV_HEX); }
        else if (fmt == 5) s->Add(n, off, MS_U8, 4).View(MSV_RGBA);
        else s->Add(n, off, MS_BYTES, (u16)kSize[fmt]).Help(fmt == 3 ? "RGBA 4:4:4:4" : "RGBA 6:6:6:6");
        return kSize[fmt];
    }
    static const MsType kType[5] = {MS_U8, MS_S8, MS_U16, MS_S16, MS_F32};
    const MsType t = kType[fmt < 5 ? fmt : 4];
    u16 count = a == 9 ? (cnt ? 3 : 2) : a == 10 ? (cnt ? 9 : 3) : (cnt ? 2 : 1);
    MsField& f = s->Add(n, off, t, count);
    if (t != MS_F32 && frac) f.Scale(1.0 / (1u << frac));
    if (a == 9) f.View(count == 3 ? MSV_POS : MSV_NUM).Unit("units").Help("x, y, z in the space of its matrix");
    else if (a == 10) f.Help(count == 9 ? "normal, binormal, tangent" : "the surface's direction (length 1)");
    else f.Unit("x picture").Help("s, t: 1 is the picture's whole width / height");
    return f.Size();
}

// The schema of one vertex as a draw with VAT format v writes it.
MsSchema* VertexSchema(const GxState& g, int v, std::string* key) {
    MsSchema* s = new MsSchema("vertex", 0, false);
    u32 at = 0;
    for (int a = 0; a < 21; a++) {
        u32 t = AttrType(g, a);
        if (!t) continue;
        if (a <= 8) { s->Add(Fmt("%s (index)", kAttr[a]).c_str(), at, MS_U8).Help("a matrix slot x 3 (loaded by the list)"); at += 1; continue; }
        if (t == 1) at += AddAttrValue(s, g, v, a, at);
        else if (t == 2) { s->Add(Fmt("%s (index)", kAttr[a]).c_str(), at, MS_U8).Help("element of its array"); at += 1; }
        else { s->Add(Fmt("%s (index)", kAttr[a]).c_str(), at, MS_U16).Help("element of its array"); at += 2; }
    }
    s->size = at;
    *key = Fmt("v%08X%08X%08X%08X%08X", g.vcdLo, g.vcdHi, g.vat[v][0], g.vat[v][1], g.vat[v][2]);
    return s;
}

// The bit fields of the CP's vertex description and vertex format words (GX: VCD lo/hi, VAT A/B/C).
std::vector<MsBits> CpBits(u32 r) {
    const std::vector<MsName> type = {{0, "none"}, {1, "direct"}, {2, "8-bit index"}, {3, "16-bit index"}};
    const std::vector<MsName> num = {{0, "u8"}, {1, "s8"}, {2, "u16"}, {3, "s16"}, {4, "f32"}};
    const std::vector<MsName> col = {{0, "RGB565"}, {1, "RGB8"}, {2, "RGBX8"}, {3, "RGBA4"}, {4, "RGBA6"}, {5, "RGBA8"}};
    std::vector<MsBits> b;
    if (r == 0x50) {
        b.push_back({"matrix index", 0, 1, {{0, "none"}, {1, "direct"}}});
        for (u8 i = 0; i < 8; i++) b.push_back({Fmt("texture %u matrix", i), (u8)(1 + i), 1, {{0, "none"}, {1, "direct"}}});
        b.push_back({"position", 9, 2, type});
        b.push_back({"normal", 11, 2, type});
        b.push_back({"colour 0", 13, 2, type});
        b.push_back({"colour 1", 15, 2, type});
    } else if (r == 0x60) {
        for (u8 i = 0; i < 8; i++) b.push_back({Fmt("texture %u", i), (u8)(2 * i), 2, type});
    } else if (r >= 0x70 && r < 0x78) {
        b.push_back({"position count", 0, 1, {{0, "x y"}, {1, "x y z"}}});
        b.push_back({"position type", 1, 3, num});
        b.push_back({"position fraction bits", 4, 5, {}});
        b.push_back({"normal count", 9, 1, {{0, "normal"}, {1, "normal, binormal, tangent"}}});
        b.push_back({"normal type", 10, 3, num});
        b.push_back({"colour 0 count", 13, 1, {{0, "RGB"}, {1, "RGBA"}}});
        b.push_back({"colour 0 type", 14, 3, col});
        b.push_back({"colour 1 count", 17, 1, {{0, "RGB"}, {1, "RGBA"}}});
        b.push_back({"colour 1 type", 18, 3, col});
        b.push_back({"texture 0 count", 21, 1, {{0, "s"}, {1, "s t"}}});
        b.push_back({"texture 0 type", 22, 3, num});
        b.push_back({"texture 0 fraction bits", 25, 5, {}});
        b.push_back({"byte dequantise", 30, 1, {{0, "off"}, {1, "on"}}});
        b.push_back({"normal index 3", 31, 1, {{0, "off"}, {1, "on"}}});
    } else if (r >= 0x80 && r < 0x88) {
        for (u8 i = 1; i <= 3; i++) {
            const u8 at = (u8)(9 * (i - 1));
            b.push_back({Fmt("texture %u count", i), at, 1, {{0, "s"}, {1, "s t"}}});
            b.push_back({Fmt("texture %u type", i), (u8)(at + 1), 3, num});
            b.push_back({Fmt("texture %u fraction bits", i), (u8)(at + 4), 5, {}});
        }
        b.push_back({"texture 4 count", 27, 1, {{0, "s"}, {1, "s t"}}});
        b.push_back({"texture 4 type", 28, 3, num});
        b.push_back({"vertex cache enhance", 31, 1, {{0, "off"}, {1, "on"}}});
    } else if (r >= 0x90 && r < 0x98) {
        b.push_back({"texture 4 fraction bits", 0, 5, {}});
        for (u8 i = 5; i <= 7; i++) {
            const u8 at = (u8)(5 + 9 * (i - 5));
            b.push_back({Fmt("texture %u count", i), at, 1, {{0, "s"}, {1, "s t"}}});
            b.push_back({Fmt("texture %u type", i), (u8)(at + 1), 3, num});
            b.push_back({Fmt("texture %u fraction bits", i), (u8)(at + 4), 5, {}});
        }
    }
    return b;
}

const char* CpRegName(u32 r) {
    static char b[48];
    if (r == 0x30) return "matrix index A";
    if (r == 0x40) return "matrix index B";
    if (r == 0x50) return "vertex description (low)";
    if (r == 0x60) return "vertex description (high)";
    if (r >= 0x70 && r < 0x78) { snprintf(b, sizeof(b), "vertex format %u, word A", r & 7); return b; }
    if (r >= 0x80 && r < 0x88) { snprintf(b, sizeof(b), "vertex format %u, word B", r & 7); return b; }
    if (r >= 0x90 && r < 0x98) { snprintf(b, sizeof(b), "vertex format %u, word C", r & 7); return b; }
    if (r >= 0xA0 && r < 0xB0) { snprintf(b, sizeof(b), "array base: %s", r - 0xA0 < 12 ? kAttr[9 + r - 0xA0] : "?"); return b; }
    if (r >= 0xB0 && r < 0xC0) { snprintf(b, sizeof(b), "array stride: %s", r - 0xB0 < 12 ? kAttr[9 + r - 0xB0] : "?"); return b; }
    return "?";
}

const char* XfName(u32 a) {
    switch (a) {
        case 0x1008: return "light channels in use";
        case 0x1009: return "colour channels";
        case 0x100A: return "ambient colour 0";
        case 0x100B: return "ambient colour 1";
        case 0x100C: return "material colour 0";
        case 0x100D: return "material colour 1";
        case 0x100E: return "colour 0 control";
        case 0x100F: return "colour 1 control";
        case 0x1010: return "alpha 0 control";
        case 0x1011: return "alpha 1 control";
        case 0x1018: return "matrix index A";
        case 0x1019: return "matrix index B";
        case 0x103F: return "texture coordinates in use";
    }
    if (a < 0x400) return "matrix memory";
    if (a >= 0x400 && a < 0x500) return "normal matrices";
    if (a >= 0x600 && a < 0x680) return "lights";
    if (a >= 0x1040 && a < 0x1048) return "texture coordinate generation";
    return "?";
}

std::vector<MsName> DrawOps(void) {
    std::vector<MsName> n;
    static const char* const k[8] = {"quads", "quads (2)", "triangles", "triangle strip", "triangle fan", "lines", "line strip", "points"};
    for (u32 p = 0; p < 8; p++) for (u32 v = 0; v < 8; v++) n.push_back({(long long)(0x80 | p << 3 | v), Fmt("%s, vertex format %u", k[p], v)});
    return n;
}

struct DlCtx {
    MsDoc* d;
    std::map<std::string, int>* cache;   // schemas by key, shared over a file
    GxState* g;
};

// Commands of [off, off+size) of the file; FALSE when something there is not a command (then nothing is added).
// `strict`: only lists that are whole (a guess whether bytes are a list at all).
bool DecodeList(DlCtx& c, int parent, u32 off, u32 size, bool strict, std::vector<int>* added = NULL) {
    MsDoc* d = c.d;
    const u8* b = d->bytes.data();
    const u32 end = off + size;
    struct Cmd { std::string label; u32 at, len; int schema; u32 count; int vschema; u32 vat, n; };
    std::vector<Cmd> cmds;
    GxState g = *c.g;
    u32 p = off;
    auto schemaFor = [&](const std::string& key, MsSchema* s) -> int {
        auto it = c.cache->find(key);
        if (it != c.cache->end()) { delete s; return it->second; }
        s->Finish();
        int i = d->AddSchema(s);
        (*c.cache)[key] = i;
        return i;
    };
    while (p < end) {
        const u8 op = b[p];
        if (op == 0) {
            u32 q = p;
            while (q < end && !b[q]) q++;
            MsSchema* s = new MsSchema("padding", q - p, false);
            s->Add("nothing (no-op commands)", 0, MS_BYTES, (u16)std::min<u32>(q - p, 65535)).RO();
            if (q - p > 65535) { delete s; return false; }
            cmds.push_back({Fmt("padding: %u no-op bytes", q - p), p, q - p, schemaFor(Fmt("pad%u", q - p), s), 1, -1, 0, 0});
            p = q;
            continue;
        }
        if (op == 0x08) {
            if (p + 6 > end) return false;
            u32 reg = b[p + 1], v = RdU(b + p + 2, 4, false);
            if (reg == 0x50) g.vcdLo = v;
            else if (reg == 0x60) g.vcdHi = v;
            else if (reg >= 0x70 && reg < 0x98) { g.vat[reg & 7][(reg - 0x70) >> 4] = v; g.lastVat = reg & 7; }
            else if (reg >= 0xA0 && reg < 0xB0) { g.base[reg - 0xA0] = v; g.baseAt[reg - 0xA0] = true; g.baseOff[reg - 0xA0] = p + 2; }
            else if (reg >= 0xB0 && reg < 0xC0) g.stride[reg - 0xB0] = v;
            else if (strict && reg != 0x30 && reg != 0x40) return false;
            MsSchema* s = new MsSchema("CP register write", 6, false);
            s->Add("command", 0, MS_U8).Enum({{0x08, "load a CP register"}}).RO();
            MsField& r = s->Add("register", 1, MS_U8).View(MSV_HEX);
            r.Help(CpRegName(reg));
            MsField& val = s->Add("value", 2, MS_U32).View(MSV_HEX).Help(reg >= 0xA0 && reg < 0xB0 ? "the array's address (a .part's address fix sets it)" :
                                                                       reg >= 0xB0 && reg < 0xC0 ? "bytes from one element to the next" :
                                                                       "bit fields of the console's vertex format");
            if (!CpBits(reg).empty()) val.Bits(CpBits(reg));
            cmds.push_back({Fmt("CP: %s = 0x%08X", CpRegName(reg), v), p, 6, schemaFor(Fmt("cp%02X", reg), s), 1, -1, 0, 0});
            p += 6;
            continue;
        }
        if (op == 0x10) {
            if (p + 5 > end) return false;
            u32 n = RdU(b + p + 1, 2, false) + 1, a = RdU(b + p + 3, 2, false);
            if (p + 5 + 4 * n > end || n > 64) return false;
            MsSchema* s = new MsSchema("XF register load", 5 + 4 * n, false);
            s->Add("command", 0, MS_U8).Enum({{0x10, "load XF registers"}}).RO();
            s->Add("values - 1", 1, MS_U16).RO();
            s->Add("first register", 3, MS_U16).View(MSV_HEX).Help(XfName(a));
            for (u32 i = 0; i < n; i++) {
                const u32 r = a + i;
                if (r >= 0x100A && r <= 0x100D) s->Add(XfName(r), 5 + 4 * i, MS_U8, 4).View(MSV_RGBA).Help("red, green, blue, alpha");
                else s->Add(Fmt("%s (0x%04X)", XfName(r), r).c_str(), 5 + 4 * i, MS_U32).View(MSV_HEX);
            }
            cmds.push_back({Fmt("XF: %s%s", XfName(a), n > 1 ? Fmt(" (%u values)", n).c_str() : ""), p, 5 + 4 * n, schemaFor(Fmt("xf%04X_%u", a, n), s), 1, -1, 0, 0});
            p += 5 + 4 * n;
            continue;
        }
        if (op == 0x20 || op == 0x28 || op == 0x30 || op == 0x38) {
            if (p + 5 > end) return false;
            static const char* const k[4] = {"position matrix", "normal matrix", "texture matrix", "light"};
            MsSchema* s = new MsSchema("indexed XF load", 5, false);
            s->Add("command", 0, MS_U8).Enum({{0x20, "load a position matrix"}, {0x28, "load a normal matrix"}, {0x30, "load a texture matrix"}, {0x38, "load a light"}}).RO();
            s->Add("array element", 1, MS_U16);
            s->Add("length - 1 (4 bits), XF address (12 bits)", 3, MS_U16).View(MSV_HEX);
            cmds.push_back({Fmt("load %s %u", k[(op - 0x20) >> 3], RdU(b + p + 1, 2, false)), p, 5, schemaFor(Fmt("ix%02X", op), s), 1, -1, 0, 0});
            p += 5;
            continue;
        }
        if (op == 0x61) {
            if (p + 5 > end) return false;
            MsSchema* s = new MsSchema("BP register write", 5, false);
            s->Add("command", 0, MS_U8).Enum({{0x61, "load a BP register"}}).RO();
            s->Add("register", 1, MS_U8).View(MSV_HEX);
            s->Add("value (24 bits)", 2, MS_BYTES, 3);
            cmds.push_back({Fmt("BP: register 0x%02X = 0x%06X", b[p + 1], RdU(b + p + 2, 3, false)), p, 5, schemaFor("bp", s), 1, -1, 0, 0});
            p += 5;
            continue;
        }
        if (op == 0x48) {
            MsSchema* s = new MsSchema("invalidate vertex cache", 1, false);
            s->Add("command", 0, MS_U8).Enum({{0x48, "invalidate the vertex cache"}}).RO();
            cmds.push_back({"invalidate the vertex cache", p, 1, schemaFor("inv", s), 1, -1, 0, 0});
            p += 1;
            continue;
        }
        if (op >= 0x80 && op < 0xC0) {
            if (p + 3 > end) return false;
            const u32 v = op & 7, n = RdU(b + p + 1, 2, false);
            std::string key;
            MsSchema* vs = VertexSchema(g, (int)v, &key);
            if (!vs->size || (u64)p + 3 + (u64)vs->size * n > end) { delete vs; return false; }
            const int vsi = schemaFor(key, vs);
            MsSchema* s = new MsSchema("draw", 3, false);
            static std::vector<MsName> ops = DrawOps();
            MsField& f = s->Add("command", 0, MS_U8);
            f.names = ops;
            f.view = MSV_ENUM;
            s->Add("vertices", 1, MS_U16).RO().Help("the vertices follow the command");
            cmds.push_back({Fmt("draw %s: %u vertices", ops[(op & 0x3F) * 1].name.c_str(), n), p, 3, schemaFor("draw", s), 1, vsi, v, n});
            p += 3 + d->schemas[vsi]->size * n;
            continue;
        }
        return false;
    }
    for (const Cmd& m : cmds) {
        int i = c.d->Record(parent, m.label, m.schema, m.at);
        if (added) added->push_back(i);
        if (m.vschema >= 0 && m.n) {
            int t = c.d->AddItem(i, MSI_RECORD, Fmt("%u vertices", m.n), m.at + 3, c.d->schemas[m.vschema]->size * m.n, m.vschema);
            c.d->items[t].count = m.n;              // a table: `levels` records of the schema, one after the other
        }
    }
    *c.g = g;
    return true;
}

// ======================================================================================== pictures

u32 PixelBytes(u32 fmt, u32 w, u32 h) {
    // block sizes of the GX formats (I4 8x8, I8 8x4, IA4 8x4, IA8 4x4, RGB565 4x4, RGB5A3 4x4, RGBA8 4x4 (64), C4 8x8, C8 8x4, CMPR 8x8)
    u32 bw = 4, bh = 4, bb = 32;
    switch (fmt) {
        case 0: case 8: case 14: bw = 8; bh = 8; break;
        case 1: case 2: case 9: bw = 8; bh = 4; break;
        case 6: bb = 64; break;
    }
    return ((w + bw - 1) / bw) * ((h + bh - 1) / bh) * bb;
}
u32 ChainBytes(u32 fmt, u32 w, u32 h, u32 levels) {
    u32 n = 0;
    for (u32 l = 0; l < levels; l++) { n += PixelBytes(fmt, w, h); w = std::max(1u, w / 2); h = std::max(1u, h / 2); }
    return n;
}
const char* GxFmtName(u32 f) {
    static const char* const k[] = {"I4", "I8", "IA4", "IA8", "RGB565", "RGB5A3", "RGBA8", "?", "C4", "C8", "C14X2"};
    return f < 11 ? k[f] : f == 14 ? "CMPR" : "?";
}

int Pixels(MsDoc* d, int parent, const std::string& what, u32 off, u32 fmt, u32 w, u32 h, u32 levels) {
    const u32 size = ChainBytes(fmt, w, h, levels);
    int i = d->AddItem(parent, MSI_PIXELS, Fmt("%s: %u x %u %s, %u level%s", what.c_str(), w, h, GxFmtName(fmt), levels, levels == 1 ? "" : "s"), off, size);
    MsItem& it = d->items[i];
    it.w = w; it.h = h; it.fmt = fmt; it.levels = levels;
    return i;
}

// A CMPR picture with its smaller levels whose size is exactly `size` (square or 2:1): FALSE when none fits.
bool GuessCmpr(u32 size, u32* w, u32* h, u32* levels) {
    for (u32 s = 1024; s >= 8; s /= 2)
        for (u32 aspect = 0; aspect < 3; aspect++) {
            const u32 ww = aspect == 2 ? s / 2 : s, hh = aspect == 1 ? s / 2 : s;
            if (ww < 8 || hh < 8) continue;
            for (u32 l = 11; l >= 1; l--)
                if (ChainBytes(14, ww, hh, l) == size && (ww >> (l - 1)) >= 1) { *w = ww; *h = hh; *levels = l; return true; }
        }
    return false;
}

int Bytes(MsDoc* d, int parent, const std::string& label, u32 off, u32 size) {
    return d->AddItem(parent, MSI_BYTES, label, off, size);
}

// Bytes that only align what follows (zero when the builders write them): a known field of their own.
int Pad(MsDoc* d, int parent, const std::string& label, u32 off, u32 size) {
    if (size > 65535) return Bytes(d, parent, label, off, size);
    MsSchema* s = new MsSchema("padding", size, false);
    s->Add("padding", 0, MS_BYTES, (u16)size).Help("aligns what follows; the port does not read it");
    s->Finish();
    return d->Record(parent, label, d->AddSchema(s), off);
}

// ======================================================================================== .mlm

bool DecodeMlm(MsDoc* d) {
    const u8* f = d->bytes.data();
    const u32 n = (u32)d->bytes.size();
    if (n < 28 || memcmp(f, "MLM1", 4)) { d->error = "not a model file (MLM1)"; return false; }
    d->kind = "model (.mlm)";
    MsSchema* h = new MsSchema("model header", 28, true);
    h->Add("magic", 0, MS_CHARS, 4).RO();
    h->Add("version", 4, MS_U32).RO().Help("1");
    h->Add("level zone", 8, MS_U32).Help("the zone of the level the objects join (1: the level's own)");
    h->Add("flags", 12, MS_U32).Flags({{1, "hide the level's own scenery"}});
    h->Add("pictures", 16, MS_U32).RO();
    h->Add("objects", 20, MS_U32).RO();
    h->Add("data size", 24, MS_U32).RO().Unit("bytes");
    h->Finish();
    const u32 nt = RdU(f + 16, 4, true), no = RdU(f + 20, 4, true), ds = RdU(f + 24, 4, true);
    const u32 data = 28 + 48 * nt + 80 * no;
    if (nt > 4096 || no > 65536 || data > n || ds != n - data) { d->error = "the header's counts do not fit the file"; return false; }
    d->Record(0, "header", d->AddSchema(h), 0);

    std::vector<MsName> texNames = {{-1, "none (vertex colours only)"}};
    for (u32 i = 0; i < nt; i++) {
        char name[33] = {};
        memcpy(name, f + 28 + 48 * i, 32);
        texNames.push_back({(long long)i, name});
    }
    MsSchema* t = new MsSchema("picture", 48, true);
    t->Add("name", 0, MS_CHARS, 32).Help("the PNG it was made from (tools/mlm.py)");
    t->Add("width", 32, MS_U16).RO().Unit("px");
    t->Add("height", 34, MS_U16).RO().Unit("px");
    t->Add("format", 36, MS_U8).Enum({{14, "CMPR (compressed, cut-out alpha)"}, {6, "RGBA8 (soft alpha)"}, {5, "RGB5A3"}, {4, "RGB565"}, {1, "I8"}}).RO();
    t->Add("levels", 37, MS_U8).RO().Help("the picture and its smaller copies");
    t->Add("(not used)", 38, MS_U8, 2).View(MSV_HEX);
    t->Add("offset", 40, MS_U32).View(MSV_HEX).RO().Help("in the data");
    t->Add("size", 44, MS_U32).RO().Unit("bytes");
    t->Finish();
    const int ts = d->AddSchema(t);
    MsSchema* o = new MsSchema("object", 80, true);
    o->Add("name", 0, MS_CHARS, 32).Help("a door hotspot turns the objects whose name begins with its \"object\"");
    MsField& tf = o->Add("picture", 32, MS_S32);
    tf.names = texNames;
    tf.view = MSV_ENUM;
    o->Add("pass", 36, MS_U32).Enum({{1, "solid"}, {3, "see-through (blended, sorted)"}});
    o->Add("centre", 40, MS_F32, 3).View(MSV_POS).Unit("units").Help("of its bounding sphere (culling)");
    o->Add("radius", 52, MS_F32).Unit("units");
    o->Add("display list", 56, MS_U32).View(MSV_HEX).RO().Help("offset in the data");
    o->Add("list size", 60, MS_U32).RO().Unit("bytes");
    o->Add("vertices", 64, MS_U32).RO();
    o->Add("triangles", 68, MS_U32).RO();
    o->Add("diffuse", 72, MS_F32).Help("0: only its baked light. More: the level's own lights too, times this (levels use 0.8)");
    o->Add("(not used)", 76, MS_U32).View(MSV_HEX);
    o->Finish();
    const int os = d->AddSchema(o);

    int pics = d->AddItem(0, MSI_GROUP, Fmt("pictures (%u)", nt), 28, 48 * nt);
    for (u32 i = 0; i < nt; i++) d->Record(pics, Fmt("%u: %s", i, texNames[i + 1].name.c_str()), ts, 28 + 48 * i);
    int objs = d->AddItem(0, MSI_GROUP, Fmt("objects (%u)", no), 28 + 48 * nt, 80 * no);
    std::vector<std::pair<u32, u32>> lists;
    for (u32 i = 0; i < no; i++) {
        const u8* r = f + 28 + 48 * nt + 80 * i;
        char name[33] = {};
        memcpy(name, r, 32);
        const s32 tex = (s32)RdU(r + 32, 4, true);
        d->Record(objs, Fmt("%u: %s, %u triangles%s%s", i, name, RdU(r + 68, 4, true), tex >= 0 && (u32)tex < nt ? ", " : "",
                            tex >= 0 && (u32)tex < nt ? texNames[tex + 1].name.c_str() : ""), os, 28 + 48 * nt + 80 * i);
        lists.push_back({RdU(r + 56, 4, true), RdU(r + 60, 4, true)});
    }
    // The data: pictures and display lists at their offsets, padding between.
    struct Piece { u32 off, size; int what; u32 i; };
    std::vector<Piece> pieces;
    for (u32 i = 0; i < nt; i++) {
        const u8* r = f + 28 + 48 * i;
        pieces.push_back({RdU(r + 40, 4, true), RdU(r + 44, 4, true), 0, i});
    }
    for (u32 i = 0; i < no; i++) pieces.push_back({lists[i].first, lists[i].second, 1, i});
    std::sort(pieces.begin(), pieces.end(), [](const Piece& a, const Piece& b) { return a.off < b.off; });
    int dg = d->AddItem(0, MSI_GROUP, Fmt("data (%u bytes)", ds), data, ds);
    std::map<std::string, int> cache;
    u32 at = 0;
    for (const Piece& p : pieces) {
        if (p.off < at || p.off + p.size > ds) { d->error = "a picture or list overlaps another or runs past the data"; return false; }
        if (p.off > at) Pad(d, dg, Fmt("padding (%u bytes)", p.off - at), data + at, p.off - at);
        if (p.what == 0) {
            const u8* r = f + 28 + 48 * p.i;
            const u32 w = RdU(r + 32, 2, true), hh = RdU(r + 34, 2, true), fmt = r[36], lv = r[37];
            if (ChainBytes(fmt, w, hh, lv) == p.size) Pixels(d, dg, "picture " + texNames[p.i + 1].name, data + p.off, fmt, w, hh, lv);
            else Bytes(d, dg, "picture " + texNames[p.i + 1].name + " (its size does not fit its format)", data + p.off, p.size);
        } else {
            GxState g;
            DlCtx c{d, &cache, &g};
            int li = d->AddItem(dg, MSI_DLIST, Fmt("display list of object %u", p.i), data + p.off, p.size);
            if (!DecodeList(c, li, data + p.off, p.size, false)) {
                d->items[li].kind = MSI_BYTES;
                d->items[li].label += " (not a list the tool can read)";
            }
        }
        at = p.off + p.size;
    }
    if (at < ds) Pad(d, dg, Fmt("padding (%u bytes)", ds - at), data + at, ds - at);
    return true;
}

// ======================================================================================== .part

bool DecodePart(MsDoc* d) {
    const u8* f = d->bytes.data();
    const u32 n = (u32)d->bytes.size();
    if (n < 0x108 || memcmp(f, "MLP1", 4)) { d->error = "not a part file (MLP1)"; return false; }
    d->kind = "part (.part)";
    char key[33] = {};
    memcpy(key, f + 8, 32);
    MsSchema* h = new MsSchema("part header", 0x108, true);
    h->Add("magic", 0, MS_CHARS, 4).RO();
    h->Add("version", 4, MS_U32).Enum({{1, "1"}, {2, "2 (attack effects)"}}).RO();
    h->Add("model key", 8, MS_CHARS, 32).Help("the new part's model name (p_hd_sha077); its _geoA hash is what the level asks for");
    h->Add("template row", 0x28, MS_U32).Help("not read any more: patches/*.json copies the row");
    h->Add("model number", 0x2C, MS_U32).Help("not read any more: patches/*.json sets it (@0x4A)");
    h->Add("template model hash", 0x30, MS_U32).View(MSV_HASH).Help("name hash of the template's model as its zone holds it");
    h->Add("template zone, fighter 1", 0x34, MS_U32).Help("a zone of shared_parts.sir");
    h->Add("template zone, fighter 2", 0x38, MS_U32);
    h->Add("zone size", 0x3C, MS_U32).View(MSV_HEX).Unit("bytes").Help("the template zone's: another size means another disc");
    h->Add("model hash offset", 0x40, MS_U32).View(MSV_HEX).Help("where the zone holds the model's name hash");
    for (int i = 0; i < 4; i++) h->Add(Fmt("name, tier %d", i + 1).c_str(), 0x44 + 48 * i, MS_CHARS, 48).Help("not read any more: patches/*.json names it");
    h->Add("blocks", 0x104, MS_U32).RO();
    h->Finish();
    d->Record(0, Fmt("header: %s", key), d->AddSchema(h), 0);
    const u32 count = RdU(f + 0x104, 4, true);

    // The block headers, one schema per kind (the offset means something else in each).
    auto blockHead = [&](u32 kind) {
        MsSchema* s = new MsSchema("block", 12, true);
        s->Add("kind", 0, MS_U32).Enum({{0, "bytes written over the zone"}, {1, "address fixes"}, {2, "draws of light"}, {3, "an attack's effect"},
                                         {4, "an attack's animation"}, {5, "an effect's animation"}}).RO();
        if (kind == 0) s->Add("zone offset", 4, MS_U32).View(MSV_HEX).Help("where in the template zone the bytes go");
        else if (kind >= 3) {
            MsField& a = s->Add("attack", 4, MS_U32).Enum({{1, "first attack"}, {2, "second attack"}});
            if (kind == 3) a.Help("an effect's animation (kind 5) belongs to the effect of the same attack: change both");
            if (kind == 5) a.Help("the attack of the effect (kind 3) it animates; without one the game does not load the part");
        }
        else s->Add("(not used)", 4, MS_U32).View(MSV_HEX);
        s->Add("size", 8, MS_U32).RO().Unit("bytes");
        s->Finish();
        return d->AddSchema(s);
    };
    int bh[6];
    for (u32 k = 0; k < 6; k++) bh[k] = blockHead(k);

    struct Blk { u32 kind, zoff, size, at; int item; };
    std::vector<Blk> blocks;
    int bg = d->AddItem(0, MSI_GROUP, Fmt("blocks (%u)", count), 0x108, n - 0x108);
    u32 o = 0x108;
    for (u32 i = 0; i < count; i++) {
        if (o + 12 > n) { d->error = "the blocks run past the end of the file"; return false; }
        Blk k = {RdU(f + o, 4, true), RdU(f + o + 4, 4, true), RdU(f + o + 8, 4, true), o + 12, -1};
        if (k.kind > 5 || k.at + k.size > n) { d->error = Fmt("block %u: unknown kind or past the end", i); return false; }
        static const char* const kk[6] = {"bytes", "address fixes", "light", "attack effect", "attack animation", "effect animation"};
        k.item = d->AddItem(bg, MSI_GROUP, Fmt("block %u: %s", i, kk[k.kind]), o, 12 + ((k.size + 3) & ~3u));
        d->Record(k.item, "block header", bh[k.kind], o);
        if (k.size & 3) Pad(d, k.item, "padding to 4 bytes", k.at + k.size, 4 - (k.size & 3));
        blocks.push_back(k);
        o = k.at + ((k.size + 3) & ~3u);
    }
    if (o < n) Bytes(d, bg, Fmt("after the last block (%u bytes)", n - o), o, n - o);

    // Address fixes first: they say which word of a list is which array's address.
    std::map<u32, u32> fixes;                                // zone word -> zone target
    MsSchema* fx = new MsSchema("address fix", 8, true);
    fx->Add("word", 0, MS_U32).View(MSV_HEX).Help("zone offset of the big-endian word that is set");
    fx->Add("target", 4, MS_U32).View(MSV_HEX).Help("it becomes the address of zone + this");
    fx->Finish();
    const int fxs = d->AddSchema(fx);
    for (const Blk& k : blocks)
        for (u32 j = 0; k.kind == 1 && j + 8 <= k.size; j += 8) fixes[RdU(f + k.at + j, 4, true)] = RdU(f + k.at + j + 4, 4, true);

    // Display lists: blocks of kind 0 that read as commands, in file order (a list's draws may be a block of their own
    // after the block that sets the vertex format).
    std::map<std::string, int> cache;
    GxState g;
    struct Array { u32 attr, stride, vat; };
    std::map<u32, Array> arrays;                             // zone offset -> the array that starts there
    std::vector<bool> isList(blocks.size());
    for (size_t i = 0; i < blocks.size(); i++) {
        const Blk& k = blocks[i];
        if (k.kind != 0 || !k.size) continue;
        const u8 op = f[k.at];
        if (op != 0x08 && op != 0x10 && op != 0x61 && !(op >= 0x80 && op < 0xC0) && op != 0x20 && op != 0x28 && op != 0x30) continue;
        GxState before = g;
        DlCtx c{d, &cache, &g};
        int li = d->AddItem(k.item, MSI_DLIST, Fmt("display list at zone +0x%X", k.zoff), k.at, k.size);
        const size_t had = d->items.size();
        if (!DecodeList(c, li, k.at, k.size, true)) {
            d->items.resize(had);                            // (no children were added: DecodeList adds at the end only)
            d->items.pop_back();
            d->items[k.item].kids.pop_back();
            g = before;
            continue;
        }
        isList[i] = true;
        d->items[k.item].label += " (display list)";
        for (u32 a = 0; a < 12; a++) {
            if (!g.baseAt[a]) continue;
            const u32 word = k.zoff + (g.baseOff[a] - k.at);
            auto it = fixes.find(word);
            if (it != fixes.end()) arrays[it->second] = Array{a, g.stride[a], g.lastVat};
            g.baseAt[a] = false;
        }
    }

    int lightNo = 0;
    for (size_t i = 0; i < blocks.size(); i++) {
        const Blk& k = blocks[i];
        if (k.kind == 1) {
            int t = d->AddItem(k.item, MSI_RECORD, Fmt("%u address fixes", k.size / 8), k.at, k.size / 8 * 8, fxs);
            d->items[t].count = k.size / 8;
            if (k.size % 8) Bytes(d, k.item, "rest", k.at + k.size / 8 * 8, k.size % 8);
        } else if (k.kind == 2) {
            MsSchema* s = new MsSchema("draws of light", 56, true);
            s->Add("first", 0, MS_U32).View(MSV_HEX).Help("zone range of the display list whose draws glow");
            s->Add("end", 4, MS_U32).View(MSV_HEX);
            s->Add("flags", 8, MS_U32).Flags({{1, "billboard (turned to the camera)"}});
            s->Add("picture", 12, MS_U32).View(MSV_HEX).Help("zone offset of the picture they are drawn with");
            s->Add("matrix", 16, MS_U32).Help("the position matrix index their vertices name");
            s->Add("centre", 20, MS_F32, 3).View(MSV_POS).Unit("units").Help("a billboard's middle, in that matrix's space");
            s->Add("axis", 32, MS_F32, 3).Help("the direction a billboard's y follows");
            s->Add("scroll", 44, MS_F32, 2).Unit("turns/s").Help("the picture's scroll along u and v");
            s->Add("gain", 52, MS_F32).Help("not used yet");
            s->Finish();
            if (k.size == 56) {
                const u8* l = f + k.at;
                f32 scroll[2];
                for (int c = 0; c < 2; c++) { const u32 u = RdU(l + 44 + 4 * c, 4, true); memcpy(&scroll[c], &u, 4); }
                d->Record(k.item, Fmt("light %d: draws 0x%X-0x%X%s, scroll %.2f %.2f", lightNo++, RdU(l, 4, true), RdU(l + 4, 4, true),
                                      RdU(l + 8, 4, true) & 1 ? ", billboard" : "", scroll[0], scroll[1]),
                          d->AddSchema(s), k.at);
            }
            else { delete s; Bytes(d, k.item, "light (not 56 bytes: not read)", k.at, k.size); }
        } else if (k.kind == 3) {
            const u8* e = f + k.at;
            if (k.size < 64) { Bytes(d, k.item, "effect (too short)", k.at, k.size); continue; }
            const u32 vb = RdU(e, 4, true), ns = RdU(e + 4, 4, true), ng = RdU(e + 8, 4, true), tb = RdU(e + 12, 4, true);
            if (64 + 36ull * ng + 8ull * ns + vb + tb != k.size) { Bytes(d, k.item, "effect (its counts do not fit its size)", k.at, k.size); continue; }
            MsSchema* s = new MsSchema("effect", 64, true);
            s->Add("vertex bytes", 0, MS_U32).RO();
            s->Add("strips", 4, MS_U32).RO();
            s->Add("groups", 8, MS_U32).RO();
            s->Add("picture bytes", 12, MS_U32).RO();
            static const char* const kTime[6] = {"wind-up ends", "beam grows from", "beam grows to", "impact shows from", "fire ends", "recover ends (effect gone)"};
            for (int t = 0; t < 6; t++) s->Add(kTime[t], 16 + 4 * t, MS_F32).Unit("frames").Help("at 60 per second from the start of the attack");
            s->Add("head light scroll", 40, MS_F32, 2).Unit("turns/s").Help("what the head's draws of light reach at the end of the wind-up");
            s->Add("origin", 48, MS_F32, 3).View(MSV_POS).Unit("units").Help("where the effect starts, in the head's matrix space");
            s->Add("length", 60, MS_F32).Unit("units").Help("how far +z reaches; the port stretches it to the opponent");
            s->Finish();
            d->Record(k.item, "effect: timeline and origin", d->AddSchema(s), k.at);
            MsSchema* gs = new MsSchema("effect group", 36, true);
            gs->Add("mode", 0, MS_U32).Enum({{0, "solid"}, {1, "light (added to the frame)"}});
            gs->Add("flags", 4, MS_U32).Flags({{1, "billboard"}, {2, "impact (shown from the impact frame)"}});
            gs->Add("scroll", 8, MS_F32, 2).Unit("turns/s");
            gs->Add("centre", 16, MS_F32, 3).View(MSV_POS).Unit("units").Help("a billboard's, in effect space");
            gs->Add("first strip", 28, MS_U32);
            gs->Add("strips", 32, MS_U32);
            gs->Finish();
            int t = d->AddItem(k.item, MSI_RECORD, Fmt("%u groups", ng), k.at + 64, 36 * ng, d->AddSchema(gs));
            d->items[t].count = ng;
            MsSchema* ss = new MsSchema("strip", 8, true);
            ss->Add("vertex offset", 0, MS_U32).View(MSV_HEX).RO().Help("in the vertex data");
            ss->Add("vertices", 4, MS_U32).RO();
            ss->Finish();
            t = d->AddItem(k.item, MSI_RECORD, Fmt("%u strips", ns), k.at + 64 + 36 * ng, 8 * ns, d->AddSchema(ss));
            d->items[t].count = ns;
            MsSchema* vs = new MsSchema("effect vertex", 24, false);
            vs->Add("position", 0, MS_F32, 3).View(MSV_POS).Unit("units").Help("effect space: x right, y up, z forward (aimed at the opponent)");
            vs->Add("colour", 12, MS_U8, 4).View(MSV_RGBA).Help("128 shows the picture as it is (the port draws it x 2)");
            vs->Add("texture", 16, MS_F32, 2).Unit("x picture");
            vs->Finish();
            const u32 va = k.at + 64 + 36 * ng + 8 * ns;
            t = d->AddItem(k.item, MSI_RECORD, Fmt("%u vertices", vb / 24), va, vb / 24 * 24, d->AddSchema(vs));
            d->items[t].count = vb / 24;
            if (vb % 24) Bytes(d, k.item, "vertex data rest", va + vb / 24 * 24, vb % 24);
            u32 w, hh, lv;
            if (tb && GuessCmpr(tb, &w, &hh, &lv)) Pixels(d, k.item, "effect picture", va + vb, 14, w, hh, lv);
            else if (tb) Bytes(d, k.item, "effect picture", va + vb, tb);
        } else if (k.kind == 4) {                            // AnimHead, AnimTrack, AnimKey (port_mod_parts.cpp)
            const u32 nt = k.size >= 16 ? RdU(f + k.at, 4, true) : 0, nk = k.size >= 16 ? RdU(f + k.at + 4, 4, true) : 0;
            if (k.size < 16 || 16 + 12ull * nt + 28ull * nk != k.size) { Bytes(d, k.item, "animation (its counts do not fit its size)", k.at, k.size); continue; }
            MsSchema* s = new MsSchema("attack animation", 16, true);
            s->Add("bone tracks", 0, MS_U32).RO();
            s->Add("keys", 4, MS_U32).RO();
            s->Add("flags", 8, MS_U32).Flags({{1, "hold the pose (only these keys move the limb)"}});
            s->Add("blend", 12, MS_F32).Unit("frames").Help("to blend in at the start and out at the end; 0 or more");
            s->Finish();
            d->Record(k.item, "attack animation", d->AddSchema(s), k.at);
            s = new MsSchema("bone track", 12, true);
            s->Add("bone", 0, MS_U32).Help("its number in the limb's skeleton, 0-63");
            s->Add("first key", 4, MS_U32).RO();
            s->Add("keys", 8, MS_U32).RO();
            s->Finish();
            int t = d->AddSchema(s);
            if (nt) { t = d->AddItem(k.item, MSI_RECORD, Fmt("%u bone tracks", nt), k.at + 16, 12 * nt, t); d->items[t].count = nt; }
            s = new MsSchema("animation key", 28, true);
            s->Add("frame", 0, MS_F32).Unit("frames").Help("at 60 per second, 0 is the attack's impact; a track's keys must stay in frame order");
            s->Add("turn", 4, MS_F32, 3).Unit("degrees").Help("about the bone's own x, y and z, in that order");
            s->Add("move", 16, MS_F32, 3).View(MSV_POS).Unit("units").Help("along the bone's own x, y and z");
            s->Finish();
            t = d->AddSchema(s);
            if (nk) { t = d->AddItem(k.item, MSI_RECORD, Fmt("%u keys", nk), k.at + 16 + 12 * nt, 28 * nk, t); d->items[t].count = nk; }
        } else if (k.kind == 5) {                            // FxAnimHead, FxAnimGroup (port_mod_parts.cpp)
            const u32 ne = k.size >= 48 ? RdU(f + k.at, 4, true) : 0;
            if (k.size < 48 || 48 + 84ull * ne != k.size) { Bytes(d, k.item, "effect animation (its count does not fit its size)", k.at, k.size); continue; }
            MsSchema* s = new MsSchema("effect animation", 48, true);
            s->Add("groups", 0, MS_U32).RO();
            s->Add("flags", 4, MS_U32).Flags({{1, "solid groups drawn over the light"}});
            s->Add("shake from, to", 8, MS_F32, 2).Unit("frames").Help("at 60 per second from the effect's start, as every time here");
            s->Add("shake strength", 16, MS_F32).Unit("x picture height");
            s->Add("shakes", 20, MS_F32).Unit("per second");
            s->Add("flash from, peak, to", 24, MS_F32, 3).Unit("frames");
            s->Add("flash colour", 36, MS_F32, 3).View(MSV_RGB).Help("added to the picture at the peak; much above 0.1 whites the screen out");
            s->Finish();
            d->Record(k.item, "effect animation: screen", d->AddSchema(s), k.at);
            s = new MsSchema("animated group", 84, true);
            s->Add("group", 0, MS_U32).Help("the group of the attack's effect (block of kind 3), counted from 0");
            s->Add("anchor", 4, MS_U32).Enum({{0, "beam (stretched to the opponent)"}, {1, "core (the effect's start)"}, {2, "opponent"}});
            s->Add("particles", 8, MS_U32).Help("0: the group as it is; 1-512: copies of its first strip (at most 8 vertices)");
            s->Add("motion", 12, MS_U32).Enum({{0, "spiral in"}, {1, "along the beam"}, {2, "burst out"}}).Help("of the particles");
            s->Add("show from, to", 16, MS_F32, 2).Unit("frames").Help("the end must lie after the start");
            s->Add("fade in, out", 24, MS_F32, 2).Unit("frames").Help("0 or more");
            s->Add("size at start, end", 32, MS_F32, 2).Unit("x");
            s->Add("spin", 40, MS_F32).Unit("turns/s");
            s->Add("pulse", 44, MS_F32).Unit("per second").Help("a wave in its brightness");
            s->Add("pulse depth", 48, MS_F32).Help("0-1");
            s->Add("brightness", 52, MS_F32).Unit("x");
            s->Add("particle life", 56, MS_F32).Unit("frames").Help("more than 0 when it has particles");
            s->Add("particle distance at birth, death", 60, MS_F32, 2).Unit("units").Help("from the anchor");
            s->Add("particle size at birth, death", 68, MS_F32, 2);
            s->Add("particle turns", 76, MS_F32).Unit("turns").Help("about the anchor over one life");
            s->Add("seed", 80, MS_U32).Help("another number: other random starts");
            s->Finish();
            const int gs = d->AddSchema(s);
            if (ne) { const int t = d->AddItem(k.item, MSI_RECORD, Fmt("%u animated groups", ne), k.at + 48, 84 * ne, gs); d->items[t].count = ne; }
        } else if (k.kind == 0 && !isList[i]) {
            // A vertex array that a list names (through an address fix), else a picture by its size, else bytes.
            const Array* arr = NULL;
            u32 start = 0;
            for (auto& a : arrays)
                if (a.first <= k.zoff && (!arr || a.first > start) && a.second.stride) { arr = &a.second; start = a.first; }
            if (arr) {
                GxState ag = g;
                MsSchema* s = new MsSchema("array element", 0, false);
                const u32 size = AddAttrValue(s, ag, (int)arr->vat, (int)(9 + arr->attr), 0);
                s->size = std::max(size, arr->stride);
                const u32 skip = (k.zoff - start) % arr->stride;
                const u32 first = (k.zoff - start + arr->stride - 1) / arr->stride;
                if (size <= arr->stride && s->Finish()) {
                    const int si = d->AddSchema(s);
                    u32 lead = skip ? arr->stride - skip : 0;
                    if (lead > k.size) lead = k.size;
                    if (lead) Bytes(d, k.item, "the rest of an element the block starts inside", k.at, lead);
                    const u32 cnt = (k.size - lead) / arr->stride;
                    int t = d->AddItem(k.item, MSI_RECORD, Fmt("%s array: elements %u-%u", kAttr[9 + arr->attr], first, first + cnt - 1),
                                       k.at + lead, cnt * arr->stride, si);
                    d->items[t].count = cnt;
                    d->items[k.item].label += Fmt(" (%s array)", kAttr[9 + arr->attr]);
                    const u32 rest = k.size - lead - cnt * arr->stride;
                    if (rest) Bytes(d, k.item, "after the last element", k.at + k.size - rest, rest);
                    continue;
                }
                delete s;
            }
            u32 w, hh, lv;
            if (GuessCmpr(k.size, &w, &hh, &lv)) {
                Pixels(d, k.item, Fmt("picture at zone +0x%X (format from its size)", k.zoff), k.at, 14, w, hh, lv);
                d->items[k.item].label += " (picture)";
            } else Bytes(d, k.item, Fmt("bytes for zone +0x%X", k.zoff), k.at, k.size);
        }
    }
    return true;
}

// ======================================================================================== PNG, DDS

bool DecodePng(MsDoc* d) {
    const u8* f = d->bytes.data();
    const u32 n = (u32)d->bytes.size();
    static const u8 kSig[8] = {0x89, 'P', 'N', 'G', 13, 10, 26, 10};
    if (n < 8 || memcmp(f, kSig, 8)) return false;
    d->kind = "picture (.png)";
    d->isPng = true;
    MsSchema* sig = new MsSchema("PNG signature", 8, false);
    sig->Add("signature", 0, MS_BYTES, 8).RO();
    sig->Finish();
    d->Record(0, "signature", d->AddSchema(sig), 0);
    MsSchema* ch = new MsSchema("chunk", 8, false);
    ch->Add("length", 0, MS_U32).RO().Unit("bytes");
    ch->Add("type", 4, MS_CHARS, 4).RO();
    ch->Finish();
    const int chs = d->AddSchema(ch);
    MsSchema* crc = new MsSchema("chunk check", 4, false);
    crc->Add("CRC-32", 0, MS_U32).View(MSV_HEX).RO().Help("of the type and data");
    crc->Finish();
    const int crcs = d->AddSchema(crc);
    MsSchema* ih = new MsSchema("IHDR", 13, false);
    ih->Add("width", 0, MS_U32).RO().Unit("px");
    ih->Add("height", 4, MS_U32).RO().Unit("px");
    ih->Add("bit depth", 8, MS_U8).RO();
    ih->Add("colour type", 9, MS_U8).Enum({{0, "grey"}, {2, "RGB"}, {3, "palette"}, {4, "grey + alpha"}, {6, "RGBA"}}).RO();
    ih->Add("compression", 10, MS_U8).Enum({{0, "deflate"}}).RO();
    ih->Add("filter", 11, MS_U8).Enum({{0, "adaptive"}}).RO();
    ih->Add("interlace", 12, MS_U8).Enum({{0, "none"}, {1, "Adam7"}}).RO();
    ih->Finish();
    const int ihs = d->AddSchema(ih);
    u32 o = 8;
    while (o + 12 <= n) {
        const u32 len = RdU(f + o, 4, false);
        if (o + 12 + (u64)len > n) break;
        char type[5] = {};
        memcpy(type, f + o + 4, 4);
        int c = d->AddItem(0, MSI_GROUP, Fmt("chunk %s (%u bytes)", type, len), o, 12 + len);
        d->Record(c, "length and type", chs, o);
        if (!strcmp(type, "IHDR") && len == 13) {
            d->Record(c, Fmt("header: %u x %u", RdU(f + o + 8, 4, false), RdU(f + o + 12, 4, false)), ihs, o + 8);
            if (d->items[0].w == 0) { d->items[0].w = RdU(f + o + 8, 4, false); d->items[0].h = RdU(f + o + 12, 4, false); }
        } else if (!strcmp(type, "IDAT") && len) {             // the pixels, deflated: shown and replaced as the whole picture
            int px = d->AddItem(c, MSI_PIXELS, "pixels, compressed (the picture)", o + 8, len);
            d->items[px].fmt = MS_FMT_PNG;
            d->items[px].w = d->items[0].w;
            d->items[px].h = d->items[0].h;
        } else if (len) Bytes(d, c, Fmt("%s data", type), o + 8, len);
        d->Record(c, "check", crcs, o + 8 + len);
        o += 12 + len;
    }
    if (o < n) Bytes(d, 0, "after the last chunk", o, n - o);
    return true;
}

bool DecodeDds(MsDoc* d) {
    const u8* f = d->bytes.data();
    const u32 n = (u32)d->bytes.size();
    if (n < 128 || memcmp(f, "DDS ", 4)) return false;
    d->kind = "picture (.dds)";
    MsSchema* h = new MsSchema("DDS header", 128, true);
    h->Add("magic", 0, MS_CHARS, 4).RO();
    h->Add("header size", 4, MS_U32).RO();
    h->Add("flags", 8, MS_U32).Flags({{1, "caps"}, {2, "height"}, {4, "width"}, {8, "pitch"}, {0x1000, "pixel format"}, {0x20000, "mip count"}, {0x80000, "linear size"}});
    h->Add("height", 12, MS_U32).RO().Unit("px");
    h->Add("width", 16, MS_U32).RO().Unit("px");
    h->Add("pitch or linear size", 20, MS_U32).RO();
    h->Add("depth", 24, MS_U32).RO();
    h->Add("mip levels", 28, MS_U32).RO();
    h->Add("(reserved)", 32, MS_U32, 11).View(MSV_HEX);
    h->Add("pixel format size", 76, MS_U32).RO();
    h->Add("pixel format flags", 80, MS_U32).Flags({{1, "alpha pixels"}, {4, "four-character code"}, {0x40, "RGB"}});
    h->Add("four-character code", 84, MS_CHARS, 4).RO().Help("DXT1 = BC1, DXT5 = BC3");
    h->Add("bits per pixel", 88, MS_U32).RO();
    h->Add("red mask", 92, MS_U32).View(MSV_HEX).RO();
    h->Add("green mask", 96, MS_U32).View(MSV_HEX).RO();
    h->Add("blue mask", 100, MS_U32).View(MSV_HEX).RO();
    h->Add("alpha mask", 104, MS_U32).View(MSV_HEX).RO();
    h->Add("caps", 108, MS_U32).Flags({{8, "complex"}, {0x1000, "texture"}, {0x400000, "mipmap"}});
    h->Add("caps 2-4, reserved", 112, MS_U32, 4).View(MSV_HEX);
    h->Finish();
    d->Record(0, Fmt("header: %u x %u", RdU(f + 16, 4, true), RdU(f + 12, 4, true)), d->AddSchema(h), 0);
    Bytes(d, 0, "pixels (BC blocks)", 128, n - 128);
    return true;
}

// ======================================================================================== JSON files, mod.ini

// What a member means, by the file it is in and its key (docs/modding.md, port_modrooms.h, port_modlevel.h, port_modpatch.h).
// `ctx`: the object keys from the root to the member's parent ("/parts/attacks/set").
std::string JsonMeaning(const std::string& file, const std::string& key, const std::string& ctx) {
    const size_t slash = ctx.find_last_of('/');
    const std::string parent = slash == std::string::npos ? ctx : ctx.substr(slash + 1);
    struct H { const char* key; const char* what; };
    static const H kRooms[] = {
        {"id", "the room's name (levels/<id>.json and rooms/<id>/ are its files)"},
        {"base", "the disc's level the room is entered as (its people and effects stay)"},
        {"enter", "the game flow signal of a castle door that leads to the base level"},
        {"base_hotspots", "whether the base level's own things can be pointed at"},
        {"strings", "text table entries while the player is in the room"},
        {"in", "the level or room the hotspot is in"},
        {"pos", "where it is (x, y, z in the level's units)"},
        {"radius", "how near the pointer must be (level units)"},
        {"label", "the tooltip"},
        {"room", "the mod room a click leads to"},
        {"note", "pages a click shows: a text, or a number of data/strings.json"},
        {"popup", "which box shows a note: conversation, event or the port's own"},
        {"signal", "a game flow signal a click sends"},
        {"door", "objects of the mod's model that swing open"},
        {"object", "the start of the names of the objects that turn"},
        {"hinge", "the upright line they turn about (x, y, z)"},
        {"angle", "degrees when open"},
    };
    static const H kLevel[] = {
        {"zone", "the zone of the level file"},
        {"at", "offset of the record in the zone (the disc's bytes)"},
        {"was", "the disc's position there: an entry that does not fit the player's disc is left out"},
        {"pos", "the new position (x, y, z)"},
        {"turn", "degrees about x, then y, then z"},
        {"scale", "size, 1 as it was"},
        {"color", "red, green, blue: 1 is full, more is brighter"},
        {"falloff", "a, b, c: the light weakens as a + b*d + c*d*d grows"},
        {"dir", "the light's direction"},
        {"remove", "1: the object is taken away"},
        {"add", "1: a copy of it is put beside it"},
        {"items", "the scene items that draw the object"},
    };
    static const H kPatch[] = {
        {"table", "the game database's table (22: parts, 1: attacks)"},
        {"row", "the row it changes"},
        {"set", "columns and their new values"},
        {"id", "the new part's name in the mod (<mod>:<id>)"},
        {"copy", "the row of the game's part it starts as a copy of"},
        {"names", "its names, tiers 1 to 4"},
        {"attacks", "its own attacks (copies of attack rows)"},
        {"slot", "which of the part's two attacks it replaces: 1 or 2"},
        {"name", "the attack's own name (a new row of the attack type table)"},
        {"data", "texts: description and more"},
    };
    static const H kTerrain[] = {      // minimap.json "terrain" (port_modmap.h, PortMapTerrain)
        {"show", "true: the level drawn from above under the paths"},
        {"zoom", "detail: pixels of the picture per game unit (0.5-16)"},
        {"size", "the picture's longer side at most, in pixels (64-1024)"},
        {"margin", "game units of the level drawn around the map graph (0-500)"},
        {"ceiling", "game units above the map's highest point; higher geometry is left out (0-1000)"},
        {"opacity", "over the panel, 0-1"},
        {"brightness", "the picture's colours times this (0.25-3)"},
    };
    static const H kFog[] = {          // minimap.json "fog" (port_modmap.h, PortMapFog)
        {"show", "true: clouds over all the player never goes near (in the terrain picture)"},
        {"clear", "game units kept clear around every path (2-40), rounded"},
        {"scale", "the big puffs' size, game units (1-40)"},
        {"border", "game units the puffs may reach over the clear part (0-20)"},
        {"opacity", "over the ground, 0-1 (the unmodelled is always hidden)"},
        {"color", "lit, \"#RRGGBB\""},
        {"shadow", "in shade, \"#RRGGBB\""},
    };
    if (file == "minimap" && parent == "fog")
        for (const H& h : kFog) if (key == h.key) return h.what;
    if (file == "minimap" && key == "fog") return "clouds over all the player never goes near (needs terrain)";
    if (file == "minimap" && parent == "terrain")
        for (const H& h : kTerrain) if (key == h.key) return h.what;
    if (file == "minimap" && key == "terrain") return "the level seen from above under the map (once per level, kept)";
    const H* t = NULL;
    size_t n = 0;
    if (file == "rooms") { t = kRooms; n = sizeof(kRooms) / sizeof(*kRooms); }
    else if (file == "level") { t = kLevel; n = sizeof(kLevel) / sizeof(*kLevel); }
    else if (file == "patch") { t = kPatch; n = sizeof(kPatch) / sizeof(*kPatch); }
    if (file == "patch" && parent == "set" && key.size() > 3 && key[0] == '@') {
        static const struct { u32 off; const char* what; } kPart[] = {
            {0x04, "name, tier 1"}, {0x08, "name, tier 2"}, {0x0C, "name, tier 3"}, {0x10, "name, tier 4"}, {0x14, "first attack"},
            {0x18, "slot"}, {0x1C, "discipline"}, {0x2C, "second attack"}, {0x34, "animation set (model)"}, {0x40, "strength, tier 3"},
            {0x42, "strength, tier 2"}, {0x44, "strength, tier 1"}, {0x46, "health"}, {0x48, "strength, tier 4"}, {0x4A, "model number"},
            {0x4C, "rank base"}};
        static const struct { u32 off; const char* what; } kAttack[] = {
            {0x04, "attack type (name)"}, {0x0C, "defence"}, {0x0E, "damage"}, {0x10, "energy cost"}};
        u32 off = (u32)strtoul(key.c_str() + 1, NULL, 0);
        if (ctx.find("/attacks/") != std::string::npos) {
            for (auto& k : kAttack) if (k.off == off) return std::string("attack table column: ") + k.what;
            return "a column of the attack row (table 1), by its byte offset";
        }
        if (ctx.find("/tables/") != std::string::npos) return "a column of the row, by its byte offset";
        for (auto& k : kPart) if (k.off == off) return std::string("part table column: ") + k.what;
        return "a column of the part row (table 22), by its byte offset";
    }
    if (file == "strings" && parent == "strings") return "text number " + key + " of the game's text table";
    for (size_t i = 0; i < n; i++) if (key == t[i].key) return t[i].what;
    return "";
}

std::string JsonBrief(const MsJson& j) {
    switch (j.kind) {
        case 's': return "\"" + (j.str.size() > 60 ? j.str.substr(0, 57) + "..." : j.str) + "\"";
        case 'n': return Num(j.num, j.num != floor(j.num));
        case 'b': return j.num ? "true" : "false";
        case 'z': return "null";
        case 'a': {
            bool nums = !j.kids.empty() && j.kids.size() <= 4;
            for (const MsJson& k : j.kids) nums = nums && k.kind == 'n';
            if (nums) {
                std::string t = "(";
                for (size_t i = 0; i < j.kids.size(); i++) t += (i ? ", " : "") + Num(j.kids[i].num, true);
                return t + ")";
            }
            return Fmt("[%u]", (u32)j.kids.size());
        }
        case 'o': {
            for (const char* k : {"id", "label", "name"})
                for (size_t i = 0; i < j.keys.size(); i++)
                    if (j.keys[i] == k && j.kids[i].kind == 's') return Fmt("{%s: \"%s\"}", k, j.kids[i].str.c_str());
            std::string t;                                  // no name: its first plain members
            for (size_t i = 0; i < j.kids.size() && t.size() < 50; i++)
                if (j.kids[i].kind == 's' || j.kids[i].kind == 'n' || (j.kids[i].kind == 'a' && j.kids[i].kids.size() <= 4))
                    t += (t.empty() ? "" : ", ") + j.keys[i] + " " + JsonBrief(j.kids[i]);
            return t.empty() ? Fmt("{%u}", (u32)j.kids.size()) : "{" + t + "}";
        }
    }
    return "";
}

void JsonItems(MsDoc* d, int parent, const MsJson& j, std::vector<int>& path, const std::string& key, const std::string& ctx, bool inObject) {
    const std::string note = JsonMeaning(d->kind, key, ctx);
    std::string name = key.empty() ? std::string("(file)") : key;
    const size_t colon = note.find("column: ");
    if (colon != std::string::npos) name += " " + note.substr(colon + 8);   // "@0x4A model number"
    int i = d->AddItem(parent, MSI_JSON, name + ": " + JsonBrief(j));
    d->items[i].json = path;
    d->items[i].note = note;
    const std::string inner = inObject && !key.empty() ? ctx + "/" + key : ctx;
    for (size_t k = 0; k < j.kids.size(); k++) {
        path.push_back((int)k);
        std::string kk = j.kind == 'o' ? j.keys[k] : Fmt("%u", (u32)k);
        JsonItems(d, i, j.kids[k], path, kk, inner, j.kind == 'o');
        path.pop_back();
    }
}

bool DecodeJson(MsDoc* d) {
    std::string text(d->bytes.begin(), d->bytes.end());
    std::string why;
    d->isJson = true;
    if (!MsJsonParse(text, &d->json, &why)) { d->error = why; return false; }
    std::string p = d->path;
    for (char& c : p) if (c == '\\') c = '/';
    if (p.find("/levels/") != std::string::npos) d->kind = "level";
    else if (p.find("/patches/") != std::string::npos) d->kind = "patch";
    else if (p.size() >= 10 && !_stricmp(p.c_str() + p.size() - 10, "rooms.json")) d->kind = "rooms";
    else if (p.size() >= 12 && !_stricmp(p.c_str() + p.size() - 12, "strings.json")) d->kind = "strings";
    else if (p.size() >= 12 && !_stricmp(p.c_str() + p.size() - 12, "minimap.json")) d->kind = "minimap";
    else d->kind = "json";
    std::vector<int> path;
    JsonItems(d, 0, d->json, path, "", "", true);
    d->items[0].kids.erase(d->items[0].kids.begin());     // the root's own item is the file
    int root = (int)d->items.size() > 1 ? 1 : -1;
    if (root > 0) {
        d->items[0].kids = d->items[1].kids;
        for (int k : d->items[0].kids) d->items[k].parent = 0;
        d->items[1].kids.clear();
        d->items[1].parent = -1;                           // left in the array, not in the tree
        d->items[0].json = d->items[1].json;
        d->items[0].note = d->items[1].note;
    }
    return true;
}

bool DecodeIni(MsDoc* d) {
    d->isIni = true;
    d->kind = "mod.ini";
    std::string text(d->bytes.begin(), d->bytes.end());
    size_t a = 0;
    while (a < text.size()) {
        size_t e = text.find('\n', a);
        e = e == std::string::npos ? text.size() : e + 1;
        d->ini.push_back(text.substr(a, e - a));
        a = e;
    }
    std::string section;
    for (size_t i = 0; i < d->ini.size(); i++) {
        std::string l = d->ini[i];
        while (!l.empty() && (l.back() == '\n' || l.back() == '\r')) l.pop_back();
        size_t s = l.find_first_not_of(" \t");
        if (s == std::string::npos || l[s] == ';' || l[s] == '#') continue;
        if (l[s] == '[') { section = l.substr(s); continue; }
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        std::string k = l.substr(s, eq - s);
        while (!k.empty() && (k.back() == ' ' || k.back() == '\t')) k.pop_back();
        int it = d->AddItem(0, MSI_INI, section + " " + k);
        d->items[it].line = (int)i;
        static const struct { const char* k; const char* what; } kKeys[] = {
            {"title", "the name the Mods pages show"}, {"author", "who made it"}, {"version", "its version"},
            {"description", "a few lines about it (\\n for a new line)"}, {"category", "Parts, Textures / Visual, Levels, Gameplay / Balance, Audio, UI, Text / Translation, Fixes, Tools or Other"},
            {"tags", "extra words to find it by"}, {"enabled", "1: on when first found"}, {"priority", "later wins over earlier"}};
        for (auto& kk : kKeys) if (!_stricmp(k.c_str(), kk.k)) d->items[it].note = kk.what;
    }
    return true;
}

bool EndsWith(const std::string& s, const char* e) {
    size_t n = strlen(e);
    return s.size() >= n && !_stricmp(s.c_str() + s.size() - n, e);
}

}  // namespace

// ======================================================================================== entry points

bool MsDecode(MsDoc* d) {
    d->items.clear();
    d->schemas.clear();
    d->error.clear();
    d->isJson = d->isIni = d->isPng = false;
    d->ini.clear();
    std::string base = d->path;
    size_t slash = base.find_last_of("/\\");
    d->name = slash == std::string::npos ? base : base.substr(slash + 1);
    d->AddItem(-1, MSI_GROUP, d->name, 0, (u32)d->bytes.size());
    const u8* b = d->bytes.data();
    const u32 n = (u32)d->bytes.size();
    bool ok = true;
    if (n >= 4 && !memcmp(b, "MLM1", 4)) ok = DecodeMlm(d);
    else if (n >= 4 && !memcmp(b, "MLP1", 4)) ok = DecodePart(d);
    else if (DecodePng(d) || DecodeDds(d)) ok = true;
    else if (EndsWith(d->path, ".json")) ok = DecodeJson(d);
    else if (EndsWith(d->path, ".ini")) ok = DecodeIni(d);
    else {
        d->kind = "file";
        if (n) Bytes(d, 0, Fmt("%u bytes (a kind of file the tool does not decode)", n), 0, n);
    }
    if (ok && !d->isJson && !d->isIni)                    // every piece in file order under its heading
        for (MsItem& it : d->items)
            std::stable_sort(it.kids.begin(), it.kids.end(), [d](int a, int b) { return d->items[a].off < d->items[b].off; });
    if (!ok) {                                            // shown as bytes, with why
        std::string why = d->error;
        d->items.resize(1);
        d->items[0].kids.clear();
        d->schemas.clear();
        d->isJson = false;
        if (n) Bytes(d, 0, "bytes", 0, n);
        d->error = why;
    }
    return ok;
}

bool MsOpen(const std::string& path, MsDoc* d) {
    *d = MsDoc();
    d->path = path;
    FILE* f = fopen(path.c_str(), "rb");
    if (!f) { d->error = "cannot read the file"; return false; }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    d->bytes.resize(n > 0 ? (size_t)n : 0);
    size_t got = n > 0 ? fread(d->bytes.data(), 1, (size_t)n, f) : 0;
    fclose(f);
    if ((long)got != n) { d->error = "cannot read the file"; return false; }
    d->disk = d->bytes;
    return MsDecode(d);
}

bool MsSave(MsDoc* d, std::string* why) {
    d->Sync();
    FILE* f = fopen(d->path.c_str(), "wb");
    if (!f) { if (why) *why = "cannot write " + d->path; return false; }
    const bool ok = fwrite(d->bytes.data(), 1, d->bytes.size(), f) == d->bytes.size();
    fclose(f);
    if (!ok) { if (why) *why = "cannot write " + d->path; return false; }
    d->disk = d->bytes;
    return true;
}

std::string MsRoundTrip(const MsDoc& d) {
    if (d.isJson) {
        std::string t = MsJsonWrite(d.json);
        if (t.size() != d.disk.size() || memcmp(t.data(), d.disk.data(), t.size())) {
            size_t i = 0;
            while (i < t.size() && i < d.disk.size() && t[i] == (char)d.disk[i]) i++;
            return Fmt("JSON written again differs at byte %u", (u32)i);
        }
        return "";
    }
    if (d.isIni) {
        std::string t;
        for (const std::string& l : d.ini) t += l;
        if (t.size() != d.disk.size() || memcmp(t.data(), d.disk.data(), t.size())) return "mod.ini written again differs";
        return "";
    }
    std::vector<u8> copy = d.disk;
    std::vector<u8> cover(copy.size());
    for (const MsItem& it : d.items) {
        if (it.kind == MSI_RECORD) {
            const MsSchema* s = d.SchemaOf(it);
            const u32 count = it.count ? it.count : 1;
            if (!s || (u64)it.off + (u64)s->size * count > copy.size()) return "record " + it.label + " runs past the end of the file";
            for (u32 r = 0; r < count; r++) {
                u8* rec = copy.data() + it.off + r * s->size;
                for (const MsField& f : s->fields)
                    for (u32 e = 0; e < f.count; e++) MsSet(*s, f, rec, MsGet(*s, f, rec, (int)e), (int)e);
            }
            for (u32 b = it.off; b < it.off + s->size * count; b++) cover[b]++;
        } else if (it.kind == MSI_PIXELS || it.kind == MSI_BYTES) {
            if ((u64)it.off + it.size > copy.size()) return it.label + " runs past the end of the file";
            for (u32 b = it.off; b < it.off + it.size; b++) cover[b]++;
        }
    }
    for (size_t i = 0; i < copy.size(); i++)
        if (copy[i] != d.disk[i]) {
            for (const MsItem& it : d.items) {
                const MsSchema* s = d.SchemaOf(it);
                const u32 count = it.count ? it.count : 1;
                if (it.kind != MSI_RECORD || !s || i < it.off || i >= it.off + s->size * count) continue;
                const u32 in = (u32)(i - it.off) % s->size;
                for (const MsField& f : s->fields)
                    if (in >= f.off && in < f.off + f.Size()) return Fmt("byte 0x%X (%s, field %s) changes when written again", (u32)i, it.label.c_str(), f.name.c_str());
            }
            return Fmt("byte 0x%X changes when written again", (u32)i);
        }
    for (size_t i = 0; i < cover.size(); i++) {
        if (cover[i] == 1) continue;
        return Fmt("byte 0x%X belongs to %s item", (u32)i, cover[i] ? "more than one" : "no");
    }
    return "";
}

std::string MsSummary(const MsDoc& d) {
    u32 records = 0, pictures = 0, lists = 0, values = 0, fields = 0;
    u64 unknown = 0, total = d.bytes.size();
    for (const MsItem& it : d.items) {
        const u32 count = it.count ? it.count : 1;
        if (it.kind == MSI_RECORD && d.SchemaOf(it)) {
            records += count;
            for (const MsField& f : d.SchemaOf(it)->fields) { fields += count; if (f.unknown) unknown += (u64)f.Size() * count; }
        }
        else if (it.kind == MSI_PIXELS) pictures++;
        else if (it.kind == MSI_DLIST) lists++;
        else if (it.kind == MSI_BYTES) unknown += it.size;
        else if (it.kind == MSI_JSON || it.kind == MSI_INI) values++;
    }
    if (d.isJson || d.isIni) return Fmt("%u values", values);
    std::string s = Fmt("%u records (%u fields)", records, fields);
    if (lists) s += Fmt(", %u display lists", lists);
    if (pictures) s += Fmt(", %u pictures", pictures);
    s += Fmt(", %llu of %llu bytes not understood", (unsigned long long)unknown, (unsigned long long)total);
    return s;
}

// ======================================================================================== --modtool-roundtrip

#ifdef _WIN32
static void Walk(const std::string& dir, std::vector<std::string>* out) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((dir + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        std::string p = dir + "\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) Walk(p, out);
        else out->push_back(p);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    std::sort(out->begin(), out->end());
}

int PortModToolRoundTrip(const char* dir) {
    std::vector<std::string> files;
    Walk(dir, &files);
    int fails = 0;
    for (const std::string& p : files) {
        MsDoc d;
        const bool ok = MsOpen(p, &d);
        std::string rt = MsRoundTrip(d);
        const char* rel = p.c_str() + strlen(dir) + (p.size() > strlen(dir) ? 1 : 0);
        if (!ok && d.kind != "file") { fails++; fprintf(stderr, "[roundtrip] FAIL %s: %s\n", rel, d.error.c_str()); continue; }
        if (!rt.empty()) { fails++; fprintf(stderr, "[roundtrip] FAIL %s: %s\n", rel, rt.c_str()); continue; }
        fprintf(stderr, "[roundtrip] ok   %s: %s, %s\n", rel, d.kind.c_str(), MsSummary(d).c_str());
        int shown = 0;                                     // what is not understood, with its offset
        for (const MsItem& it : d.items) {
            if (it.kind == MSI_BYTES && shown++ < 6) fprintf(stderr, "[roundtrip]        not understood: %s (%u bytes at 0x%X)\n", it.label.c_str(), it.size, it.off);
            const MsSchema* s = d.SchemaOf(it);
            for (size_t f = 0; s && it.kind == MSI_RECORD && f < s->fields.size(); f++)
                if (s->fields[f].unknown && shown++ < 6)
                    fprintf(stderr, "[roundtrip]        not understood: %s, %s (%u bytes)\n", it.label.c_str(), s->fields[f].name.c_str(), s->fields[f].Size());
        }
    }
    if (files.empty()) { fprintf(stderr, "[roundtrip] no files under %s\n", dir); fails++; }
    if (fails) fprintf(stderr, "ROUNDTRIP FAIL %d of %u files\n", fails, (u32)files.size());
    else fprintf(stderr, "ROUNDTRIP OK %u files\n", (u32)files.size());
    fflush(stderr);
    return fails ? 1 : 0;
}
#endif

// ======================================================================================== self-test

int PortSelfTestModSchema(void) {
    int fails = 0;
#define MSCHECK(c) do { if (!(c)) { fprintf(stderr, "selftest modschema: %s failed (line %d)\n", #c, __LINE__); fails++; } } while (0)
    // A schema with a gap gets an unknown field.
    {
        MsSchema s("t", 12, false);
        s.Add("a", 0, MS_U16);
        s.Add("c", 8, MS_F32);
        MSCHECK(s.Finish());
        MSCHECK(s.fields.size() == 3 && s.fields[1].unknown && s.fields[1].off == 2 && s.fields[1].count == 6);
        u8 rec[12] = {0x12, 0x34, 1, 2, 3, 4, 5, 6, 0x3F, 0xC0, 0, 0};
        MSCHECK(MsGet(s, s.fields[0], rec) == 0x1234 && MsGet(s, s.fields[2], rec) == 1.5);
        MsSet(s, s.fields[2], rec, 2.0);
        MSCHECK(rec[8] == 0x40 && rec[9] == 0);
    }
    // JSON keeps every byte, and a change touches only its value.
    {
        const std::string t = "{\n \"rooms\": [ {\"id\":\"a\",  \"pos\": [1.50, 2e0, -0]} ],\n\t\"x\": true }\n";
        MsJson j;
        std::string why;
        MSCHECK(MsJsonParse(t, &j, &why));
        MSCHECK(MsJsonWrite(j) == t);
        j.Get("rooms")->kids[0].Get("pos")->kids[1].SetNum(3.25);
        MSCHECK(MsJsonWrite(j) == "{\n \"rooms\": [ {\"id\":\"a\",  \"pos\": [1.50, 3.25, -0]} ],\n\t\"x\": true }\n");
        j.Get("rooms")->kids[0].Get("pos")->Remove(2);
        MsJson back;
        MSCHECK(MsJsonParse(MsJsonWrite(j), &back, &why) && back.Get("rooms")->kids[0].Get("pos")->kids.size() == 2);
        j.Get("rooms")->kids[0].Get("pos")->Append(j.Get("rooms")->kids[0].Get("pos")->kids[0]);
        MSCHECK(MsJsonParse(MsJsonWrite(j), &back, &why) && back.Get("rooms")->kids[0].Get("pos")->kids.size() == 3);
        MSCHECK(!MsJsonParse("{\"a\": }", &back, &why) && why.find("line 1") == 0);
    }
    // A small model file: header, one picture, one object with its list; every byte read and written back.
    {
        std::vector<u8> f;
        auto le = [&](u32 v) { for (int i = 0; i < 4; i++) f.push_back((u8)(v >> 8 * i)); };
        auto be = [&](std::vector<u8>& o, u32 v, int n) { for (int i = n - 1; i >= 0; i--) o.push_back((u8)(v >> 8 * i)); };
        std::vector<u8> pix(32, 0x55), list;
        list.push_back(0x08); list.push_back(0x50); be(list, 1 << 9 | 1 << 11 | 1 << 13, 4);
        list.push_back(0x08); list.push_back(0x60); be(list, 1, 4);
        list.push_back(0x08); list.push_back(0x72); be(list, 1 | 4 << 1 | 4 << 10 | 1 << 13 | 5 << 14 | 1 << 21 | 4 << 22 | 1u << 30, 4);
        list.push_back(0x92); be(list, 3, 2);
        for (int v = 0; v < 3; v++) { for (int k = 0; k < 6; k++) be(list, 0x3F800000, 4); be(list, 0x808080FF, 4); be(list, 0, 4); be(list, 0x3F000000, 4); }
        while (list.size() % 32) list.push_back(0);
        f.insert(f.end(), {'M', 'L', 'M', '1'});
        le(1); le(1); le(1); le(1); le(1); le((u32)(pix.size() + list.size()));
        char name[32] = "pic";
        f.insert(f.end(), name, name + 32);
        f.push_back(8); f.push_back(0); f.push_back(8); f.push_back(0); f.push_back(14); f.push_back(1); f.push_back(0); f.push_back(0);
        le(0); le(32);
        char on[32] = "leaf";
        f.insert(f.end(), on, on + 32);
        le(0); le(1); for (int k = 0; k < 4; k++) le(0x3F800000); le(32); le((u32)list.size()); le(3); le(1); le(0); le(0);
        f.insert(f.end(), pix.begin(), pix.end());
        f.insert(f.end(), list.begin(), list.end());
        MsDoc d;
        d.path = "selftest.mlm";
        d.bytes = d.disk = f;
        MSCHECK(MsDecode(&d) && d.error.empty());
        MSCHECK(MsRoundTrip(d).empty());
        int pics = 0, draws = 0;
        for (const MsItem& it : d.items) { pics += it.kind == MSI_PIXELS; draws += it.kind == MSI_RECORD && it.count == 3; }
        MSCHECK(pics == 1 && draws == 1);
        if (!MsRoundTrip(d).empty()) fprintf(stderr, "selftest modschema: %s\n", MsRoundTrip(d).c_str());
    }
    // A .part with a light, an effect and the two animations; an edit changes its own bytes only.
    {
        std::vector<u8> f(0x108);
        memcpy(f.data(), "MLP1", 4);
        f[4] = 2;
        memcpy(f.data() + 8, "p_test", 6);
        f[0x104] = 4;
        auto le = [&](u32 v) { for (int i = 0; i < 4; i++) f.push_back((u8)(v >> 8 * i)); };
        le(2); le(0); le(56); for (int i = 0; i < 14; i++) le(i == 2 ? 1 : 0);
        le(3); le(1); le(64 + 36 + 8 + 24 + 32);
        le(24); le(1); le(1); le(32); for (int i = 0; i < 12; i++) le(0x3F800000);
        le(1); le(3); for (int i = 0; i < 5; i++) le(0); le(0); le(1);
        le(0); le(1);
        for (int i = 0; i < 6; i++) le(0x3F800000);
        for (int i = 0; i < 8; i++) le(0x11223344);
        le(5); le(1); le(48 + 84);
        const u32 fxa = (u32)f.size();
        le(1); for (int i = 1; i < 12; i++) le(0x3F800000);
        for (int i = 0; i < 21; i++) le(i < 4 ? 1 : i == 20 ? 77 : 0x3F800000);
        le(4); le(1); le(16 + 12 + 28);
        le(1); le(1); le(1); le(0x40800000);
        le(3); le(0); le(1);
        for (int i = 0; i < 7; i++) le(0x3F800000);
        MsDoc d;
        d.path = "selftest.part";
        d.bytes = d.disk = f;
        MSCHECK(MsDecode(&d) && d.error.empty());
        std::string rt = MsRoundTrip(d);
        MSCHECK(rt.empty());
        if (!rt.empty()) fprintf(stderr, "selftest modschema: %s\n", rt.c_str());
        int raw = 0, edited = 0;
        for (const MsItem& it : d.items) {
            const MsSchema* s = d.SchemaOf(it);
            raw += it.kind == MSI_BYTES;
            for (size_t i = 0; s && i < s->fields.size(); i++) {
                MSCHECK(!s->fields[i].unknown);
                if (s->name != "animated group" || s->fields[i].name != "seed") continue;
                MSCHECK(MsGet(*s, s->fields[i], d.bytes.data() + it.off) == 77);
                MsSet(*s, s->fields[i], d.bytes.data() + it.off, 78);
                edited++;
            }
        }
        f[fxa + 48 + 80] = 78;
        MSCHECK(!raw && edited == 1 && d.bytes == f);
    }
    // mod.ini keeps its lines.
    {
        MsDoc d;
        d.path = "mod.ini";
        const char* t = "[mod]\r\ntitle = A\n; note\ncategory=Levels";
        d.bytes.assign(t, t + strlen(t));
        d.disk = d.bytes;
        MSCHECK(MsDecode(&d) && d.items.size() == 3 && MsRoundTrip(d).empty());
    }
    if (!fails) fprintf(stderr, "selftest modschema: ok\n");
    return fails;
#undef MSCHECK
}
