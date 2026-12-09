// PC port: mod rooms and hotspots (include/port/port_modrooms.h).
//
// A mod room is a level of the disc entered under a name of its own: the hotspot that leads to it sends the game
// flow signal of a castle door (so the game's own transition, loading and way back run), and from the click on the
// hotspot the base level's zones are read with the room's level file instead of the base's.
#ifdef _WIN32
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/port.h"
#include "port/port_json.h"
#include "port/port_modrooms.h"
#include "port/port_modmodels.h"
#include "port/port_modpopup.h"
#include "port/port_mods.h"
#include "port/port_overlay.h"

struct StringTable;
extern "C++" StringTable* gStringTable;                    // 0x805FB910: strings at +0, count at +0xC
extern "C" {
extern u8  gLevelFlags[];                                  // 0x80369D60: 0x20 bytes per level, its name's pointer at +0
extern u8  gScriptCtx[];                                 // 0x803C4298: the current level's number at +0x1C
extern u8  gSirLoader[];                                      // 0x8048A8F0: the loader; eight preload requests
extern s32 gScreenWidth;
extern s32 gScreenHeight;
void View_ProjectPointRatios(f32* out, void* view, void* pos);         // 0x8016F854: a point on the screen, as ratios
f32  PortPick3DWidthScale(const void* view);                            // port_gfx_d3d11.cpp
u32  WasButtonPressed(u32 a0);                             // the game's script functions (include/game/script_callbacks.h,
                                                           // which cannot be included beside windows.h)
void PlayGlobalGroupSound_NoLoad(u32 a3);
void UIElement_PlayUIAnim(u32 a0, u32 a1);
void UIText_SetString_TextID(u32 a0, u32 a1);
void GameFlowSignal(s32 id, s32 arg1, s32 arg2);
}

namespace {

// The castle HUD's widgets and sounds of a door (the Grand Hall's door scripts use these).
const u32 kTooltip = 0x9C1EBBB8, kShow = 0x044B6761, kHide = 0x7B1A2B22, kTitle = 0x640078E4, kTitleOut = 0xD1EEA179;
const u32 kSoundOver = 0xA240B2C1, kSoundOff = 0x5D439FC8, kSoundClick = 0x033D9383;
const int kLeaveFrames = 24;          // the title and the click sound play before the game flow signal
const int kDoorFrames = 40;           // and a door of the mod's own swings open
const int kArriveFrames = 1800;       // a door the game flow does not follow is given up after these
const int kMaxSlots = 64;             // texts of hotspots and rooms

// Kept with a savestate: where the player is, what they point at, and the borrowed text slots.
struct Saved {
    char mod[64], pending[48], active[48];     // pending: clicked, on the way; active: the player is in it
    char base[48];                             // of pending
    char activeBase[48];                       // of active: pointing at another door does not change it
    int  going;                                // pending's door was clicked: frames left to get there
    char from[48];                             // the level pending was clicked in
    int  hover;                                // 1 + the hotspot the pointer is on
    int  leaving;                              // frames until the signal, 0: not leaving
    u32  signal;
    int  note;                                 // the next page of the hovered note
    int  slotCount;
    u32  slotId[kMaxSlots];
    const char* slotKeep[kMaxSlots];           // what the table had
    char slotText[kMaxSlots][240];
};
}  // namespace
PORT_SAVED_BEGIN
static Saved sS;
PORT_SAVED_END
namespace {

std::vector<PortRoomDef> sRooms;
std::vector<PortHotspotDef> sSpots;
bool sRead;
std::string sTexRoom;                 // the room whose textures are in the table

bool Hex(Reader& r, u32* out) {
    std::string v;
    if (!r.Str(&v)) return false;
    char* end = NULL;
    *out = (u32)strtoul(v.c_str(), &end, 16);
    if (end == v.c_str() || *end) { r.Fail("a hexadecimal number in quotes expected"); return false; }
    return true;
}

bool Real(Reader& r, f32* out) {
    r.Space();
    char* end = NULL;
    const double v = strtod(r.p, &end);
    if (end == r.p || !(v > -1e7 && v < 1e7)) { r.Fail("a number expected"); return false; }
    r.p = end;
    *out = (f32)v;
    return true;
}

bool Bool(Reader& r, bool* out) {
    r.Space();
    if (!strncmp(r.p, "true", 4)) { r.p += 4; *out = true; return true; }
    if (!strncmp(r.p, "false", 5)) { r.p += 5; *out = false; return true; }
    r.Fail("true or false expected");
    return false;
}

bool GoodId(const std::string& s) {
    if (s.empty() || s.size() > 40) return false;
    for (char c : s) if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) return false;
    return true;
}

// {"key": value, ...}: `field` reads the value of `key`.
template <class F> bool Object(Reader& r, F field) {
    if (!r.Expect('{')) return false;
    if (r.Eat('}')) return true;
    do {
        std::string k;
        if (!r.Str(&k) || !r.Expect(':')) return false;
        field(k);
    } while (r.err.empty() && r.Eat(','));
    return r.err.empty() && r.Expect('}');
}
template <class F> bool Array(Reader& r, F element) {
    if (!r.Expect('[')) return false;
    if (r.Eat(']')) return true;
    do element(); while (r.err.empty() && r.Eat(','));
    return r.err.empty() && r.Expect(']');
}

void Read(void) {
    sRooms.clear();
    sSpots.clear();
    sRead = true;
    if (gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string path = std::string(PortModsDir()) + "\\" + m->name + "\\rooms.json";
        FILE* f = fopen(path.c_str(), "rb");
        if (!f) continue;
        std::string text, error;
        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), f)) > 0 && text.size() < (1u << 20)) text.append(buf, n);
        fclose(f);
        const size_t rooms = sRooms.size(), spots = sSpots.size();
        if (!PortRoomsParse(text.c_str(), m->name, &sRooms, &sSpots, &error)) {
            PortLog("mods: %s: %s: %s; the file is ignored", m->name, path.c_str(), error.c_str());
            continue;
        }
        PortLog("mods: %s: %d room(s), %d hotspot(s)", m->name, (int)(sRooms.size() - rooms), (int)(sSpots.size() - spots));
    }
}

const PortRoomDef* Room(const char* id) {
    if (!sRead) Read();
    for (size_t i = sRooms.size(); i-- > 0;)             // a later mod's wins
        if (sRooms[i].id == id) return &sRooms[i];
    return NULL;
}

const char* CurrentLevel(void) {
    const u8 level = gScriptCtx[0x1C];
    if (level >= 0x44) return "";
    const char* name = *(const char* const*)(gLevelFlags + level * 0x20);
    return name ? name : "";
}

// ---- texts: a hotspot's label is shown by the game's own widgets, which take a number of the text table. The
// port borrows entries the game does not use ("DELETED STRING: ...") and puts the mod's text there.
const char** Strings(u32* count) {
    u8* t = (u8*)gStringTable;
    if (!t) return NULL;
    *count = *(u32*)(t + 0xC);
    return *(const char***)t;
}

u32 Borrow(const std::string& text) {
    u32 count = 0;
    const char** s = Strings(&count);
    if (!s) return 0xFFFFFFFF;
    for (int i = 0; i < sS.slotCount; i++)
        if (!strncmp(sS.slotText[i], text.c_str(), sizeof(sS.slotText[i]) - 1)) { s[sS.slotId[i]] = sS.slotText[i]; return sS.slotId[i]; }
    if (sS.slotCount >= kMaxSlots) return 0xFFFFFFFF;
    for (u32 id = sS.slotCount ? sS.slotId[sS.slotCount - 1] + 1 : 0; id < count; id++) {
        if (!s[id] || strncmp(s[id], "DELETED STRING", 14)) continue;
        const int i = sS.slotCount++;
        sS.slotId[i] = id;
        sS.slotKeep[i] = s[id];
        snprintf(sS.slotText[i], sizeof(sS.slotText[i]), "%s", text.c_str());
        s[id] = sS.slotText[i];
        return id;
    }
    return 0xFFFFFFFF;
}

// The room's own words for entries of the text table (its title), while the player is in it.
struct Kept { u32 id; const char* was; char text[64]; };
}  // namespace
PORT_SAVED_BEGIN
static Kept sKept[8];
static int  sKeptCount;
PORT_SAVED_END
namespace {

void RoomStrings(const PortRoomDef* room) {
    u32 count = 0;
    const char** s = Strings(&count);
    if (!s) return;
    while (sKeptCount > 0) { sKeptCount--; s[sKept[sKeptCount].id] = sKept[sKeptCount].was; }
    if (!room) return;
    for (const auto& e : room->strings) {
        if (e.first >= count || sKeptCount >= 8) continue;
        Kept& k = sKept[sKeptCount++];
        k.id = e.first;
        k.was = s[e.first];
        snprintf(k.text, sizeof(k.text), "%s", e.second.c_str());
        s[e.first] = k.text;
    }
}

void Textures(void) {
    const std::string want = sS.active[0] ? sS.mod + std::string("/") + sS.active : std::string();
    if (want == sTexRoom) return;
    sTexRoom = want;
    PortModsRefreshTextures();
    PortGfxReloadTextures();
}

// The hotspots of where the player is: of the room they are in, else of the level.
bool Here(const PortHotspotDef& h, const char* level) {
    if (sS.active[0]) return h.in == sS.active && h.mod == sS.mod;
    return h.in == level;
}

void Unhover(void) {
    if (!sS.hover) return;
    sS.hover = 0;
    if (!sS.leaving) {
        UIElement_PlayUIAnim(kTooltip, kHide);
        PlayGlobalGroupSound_NoLoad(kSoundOff);
    }
}

// A level is about to be entered as a room: its zones must be read now, with the room's edits. The level start takes
// what a door preloaded instead (SirFinishLoad's requests: size at +0x46C, the .sir's name at +0x22C), so the
// requests for it are forgotten, as the loader forgets all of them when it starts over. The mod's own door does not
// preload: the game keeps only eight requests and a level preloaded again and again fills them with stale ones.
void ForgetPreload(const char* base) {
    char sir[64];
    snprintf(sir, sizeof(sir), "%s.sir", base);
    for (int i = 0; i < 8; i++)
        if (!_strnicmp((const char*)gSirLoader + 0x22C + i * 0x40, sir, 0x40)) *(s32*)(gSirLoader + 0x46C + i * 4) = 0;
}

void Hover(int spot) {
    const PortHotspotDef& h = sSpots[spot];
    sS.hover = spot + 1;
    sS.note = 0;
    const u32 id = Borrow(h.label);
    if (id != 0xFFFFFFFF) {
        UIText_SetString_TextID(kTooltip, id);
        UIElement_PlayUIAnim(kTooltip, kShow);
    }
    PlayGlobalGroupSound_NoLoad(kSoundOver);
    PortLog("room: pointing at \"%s\"", h.label.c_str());
}

void Click(void) {
    const PortHotspotDef& h = sSpots[sS.hover - 1];
    if (!h.notes.empty()) {                                      // a page at a time, as the port's notice at the top
        const int page = sS.note++ % (int)h.notes.size();
        PortLog("room: reading \"%s\" page %d", h.label.c_str(), page + 1);
        PortModPopup(h.popup, h.noteIds[page], h.notes[page].c_str(), h.label.c_str());
        PlayGlobalGroupSound_NoLoad(kSoundClick);
        return;
    }
    u32 signal = h.signal;
    if (!h.room.empty()) {
        const PortRoomDef* r = Room(h.room.c_str());
        if (!r) { PortLog("mods: %s: no room \"%s\"", h.mod.c_str(), h.room.c_str()); return; }
        signal = r->enter;
        snprintf(sS.mod, sizeof(sS.mod), "%s", r->mod.c_str());
        snprintf(sS.pending, sizeof(sS.pending), "%s", r->id.c_str());
        snprintf(sS.base, sizeof(sS.base), "%s", r->base.c_str());
        snprintf(sS.from, sizeof(sS.from), "%s", CurrentLevel());
        sS.going = kArriveFrames;
        ForgetPreload(sS.base);
        PortLog("room: entering \"%s\" (%s)", r->id.c_str(), r->base.c_str());
    }
    if (!signal) return;
    PlayGlobalGroupSound_NoLoad(kSoundClick);
    UIElement_PlayUIAnim(kTooltip, kHide);
    UIElement_PlayUIAnim(kTitle, kTitleOut);
    sS.signal = signal;
    sS.leaving = h.door.empty() ? kLeaveFrames : kDoorFrames;
}

}  // namespace

bool PortRoomsParse(const char* text, const char* mod, std::vector<PortRoomDef>* rooms, std::vector<PortHotspotDef>* spots,
                    std::string* error) {
    Reader r;
    r.p = r.start = !strncmp(text, "\xEF\xBB\xBF", 3) ? text + 3 : text;
    std::vector<PortRoomDef> gotRooms;
    std::vector<PortHotspotDef> gotSpots;
    Object(r, [&](const std::string& top) {
        if (top == "rooms") Array(r, [&] {
            PortRoomDef d;
            d.mod = mod;
            Object(r, [&](const std::string& k) {
                if (k == "id") r.Str(&d.id);
                else if (k == "base") r.Str(&d.base);
                else if (k == "enter") Hex(r, &d.enter);
                else if (k == "base_hotspots") Bool(r, &d.baseHotspots);
                else if (k == "strings") Object(r, [&](const std::string& id) {
                    std::string v;
                    if (r.Str(&v)) d.strings.push_back({(u32)strtoul(id.c_str(), NULL, 10), v});
                });
                else r.Fail("unknown key of a room");
            });
            if (r.err.empty() && (!GoodId(d.id) || !GoodId(d.base) || !d.enter || d.id == d.base))
                r.Fail("a room needs \"id\" (a-z, 0-9, _), \"base\" and \"enter\"");
            gotRooms.push_back(d);
        });
        else if (top == "hotspots") Array(r, [&] {
            PortHotspotDef d;
            d.mod = mod;
            Object(r, [&](const std::string& k) {
                if (k == "in") r.Str(&d.in);
                else if (k == "label") r.Str(&d.label);
                else if (k == "room") r.Str(&d.room);
                else if (k == "signal") Hex(r, &d.signal);
                else if (k == "radius") Real(r, &d.radius);
                else if (k == "pos") { if (r.Expect('[') && Real(r, d.pos) && r.Expect(',') && Real(r, d.pos + 1) && r.Expect(',') && Real(r, d.pos + 2)) r.Expect(']'); }
                else if (k == "note") Array(r, [&] {          // a line, or the number of a text of strings.json
                    r.Space();
                    if (*r.p == '"') { std::string v; if (r.Str(&v)) { d.notes.push_back(v); d.noteIds.push_back(PORT_POPUP_NO_ID); } }
                    else { f32 v; if (Real(r, &v) && v >= 0) { d.notes.push_back(std::string()); d.noteIds.push_back((u32)v); } else r.Fail("a text or a text number expected"); }
                });
                else if (k == "popup") {
                    std::string v;
                    if (r.Str(&v)) { d.popup = PortModPopupKind(v.c_str()); if (d.popup < 0) { d.popup = 0; r.Fail("\"popup\" is \"conversation\", \"event\" or \"overlay\""); } }
                }
                else if (k == "door") Object(r, [&](const std::string& dk) {
                    if (dk == "object") r.Str(&d.door);
                    else if (dk == "angle") Real(r, &d.swing);
                    else if (dk == "hinge") { if (r.Expect('[') && Real(r, d.hinge) && r.Expect(',') && Real(r, d.hinge + 1) && r.Expect(',') && Real(r, d.hinge + 2)) r.Expect(']'); }
                    else r.Fail("unknown key of a door");
                });
                else r.Fail("unknown key of a hotspot");
            });
            if (r.err.empty() && (d.in.empty() || d.label.empty() || !(d.radius > 0))) r.Fail("a hotspot needs \"in\", \"label\", \"pos\" and a radius above 0");
            gotSpots.push_back(d);
        });
        else r.Fail("\"rooms\" or \"hotspots\" expected");
    });
    r.Space();
    if (r.err.empty() && *r.p) r.Fail("text after the end");
    if (!r.err.empty()) { if (error) *error = r.err; return false; }
    rooms->insert(rooms->end(), gotRooms.begin(), gotRooms.end());
    spots->insert(spots->end(), gotSpots.begin(), gotSpots.end());
    return true;
}

u32 PortModTextBorrow(const char* text) { return Borrow(text); }

const char* PortModRoomFor(const char* base) {
    if (gPortOptions.noMods) return NULL;
    if (sS.pending[0] && !strcmp(sS.base, base)) return sS.pending;
    if (sS.active[0] && !strcmp(sS.activeBase, base)) return sS.active;
    return NULL;
}

const char* PortModRoomTextures(const char** mod) {
    if (!sS.active[0]) return NULL;
    *mod = sS.mod;
    return sS.active;
}

void PortModRoomsReload(void) {
    sRead = false;
    if (sS.hover) sS.hover = -1;        // no hotspot's: the next pick puts the tooltip away and points anew
}

void PortModRoomsFrame(void) {
    if (!sS.pending[0] && !sS.active[0]) { Textures(); return; }
    const char* level = CurrentLevel();
    if (sS.going && sS.pending[0] && !sS.leaving && !strcmp(level, sS.base)) {     // arrived
        memcpy(sS.active, sS.pending, sizeof(sS.active));
        memcpy(sS.activeBase, sS.base, sizeof(sS.activeBase));
        sS.pending[0] = 0;
        sS.going = 0;
        sS.hover = 0;
        RoomStrings(Room(sS.active));
        PortLog("room: in \"%s\"", sS.active);
    } else if (sS.going && !sS.leaving && !strcmp(level, sS.from) && --sS.going == 0) {
        PortLog("room: the way to \"%s\" did not open", sS.pending);
        sS.pending[0] = 0;
    } else if (sS.active[0] && level[0] && strcmp(level, sS.activeBase)) {
        PortLog("room: left \"%s\" for %s", sS.active, level);
        sS.active[0] = 0;
        sS.hover = 0;
        sS.leaving = 0;
        RoomStrings(NULL);
    }
    Textures();
}

// Doors of the mods' own models: ajar while pointed at, open after the click. Only a picture: nothing of it is kept
// in a savestate, and a level read again has its doors shut.
static void Doors(void) {
    static f32 sAngle[64];
    for (size_t i = 0; i < sSpots.size() && i < 64; i++) {
        const PortHotspotDef& h = sSpots[i];
        if (h.door.empty()) continue;
        const bool mine = sS.hover == (int)i + 1;
        const f32 want = mine && sS.leaving ? h.swing : mine ? h.swing * 0.16f : 0;
        const f32 step = (want - sAngle[i]) * (sS.leaving ? 0.16f : 0.2f);
        if (fabsf(want - sAngle[i]) < 0.05f && sAngle[i] == want) continue;
        sAngle[i] = fabsf(want - sAngle[i]) < 0.05f ? want : sAngle[i] + step;
        PortModModelsTurn(h.door.c_str(), h.hinge, sAngle[i]);
    }
}

extern "C" int PortModRoomsTick(void) {
    if (gPortOptions.noMods) return 0;
    if (!sRead) Read();
    Doors();
    if (sS.leaving) {
        if (--sS.leaving == 0) {
            sS.hover = 0;
            if (sS.pending[0]) ForgetPreload(sS.base);
            GameFlowSignal((s32)sS.signal, 0, 0);
        }
        return 1;
    }
    if (PortModPopupBusy()) return 0;                    // a page is up: A belongs to its box
    if (sS.hover > 0 && sS.hover <= (int)sSpots.size() && WasButtonPressed(1)) {
        Click();
        return 1;
    }
    return 0;
}

extern "C" int PortModRoomsHideEntities(void) {
    if (!sS.active[0]) return 0;
    const PortRoomDef* r = Room(sS.active);
    return r && !r->baseHotspots;
}

// `center` is the pointer in pixels of the 3D picture, `dir` the camera's right: as the selector has them.
extern "C" int PortModRoomsPick(void* view, const f32* center, const f32* dir, f32 entityDist) {
    if (gPortOptions.noMods) return 0;
    if (sSpots.empty()) { Unhover(); return 0; }
    // A room's door was clicked and its level loads: pointing at a door now would start a preload into that load.
    if (sS.going) return 1;
    const char* level = CurrentLevel();
    const f32 w = (f32)gScreenWidth, h = (f32)gScreenHeight;
    const f32 kx = PortPick3DWidthScale(view);   // a widened view's pixels across, as wide as its pixels down
    const f32 len = sqrtf(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    int best = -1;
    f32 bestD = entityDist;
    static u64 logged;
    for (size_t i = 0; i < sSpots.size() && len > 0; i++) {
        const PortHotspotDef& s = sSpots[i];
        if (!Here(s, level)) continue;
        f32 pos[3] = {s.pos[0], s.pos[1], s.pos[2]};
        f32 edge[3] = {pos[0] + dir[0] / len * s.radius, pos[1] + dir[1] / len * s.radius, pos[2] + dir[2] / len * s.radius};
        f32 sp[3], sp2[3];
        View_ProjectPointRatios(sp, view, pos);
        if (sp[0] < 0 || sp[1] < 0 || sp[0] > 1 || sp[1] > 1) continue;
        View_ProjectPointRatios(sp2, view, edge);
        const f32 dx = (w * sp[0] - center[0]) * kx, dy = h * sp[1] - center[1];
        const f32 dist = dx * dx + dy * dy, rpx = fabsf(w * (sp[0] - sp2[0])) * kx;
        if (gPortOptions.verbose && !(logged >> (i & 63) & 1)) {
            logged |= 1ull << (i & 63);
            PortLog("room: hotspot \"%s\" is at %.3f %.3f of the screen, %.0f pixels", s.label.c_str(), sp[0], sp[1], rpx);
        }
        if (rpx * rpx < dist) continue;
        if (bestD < 0 || dist < bestD) { best = (int)i; bestD = dist; }
    }
    if (best < 0) { Unhover(); return 0; }
    if (sS.hover != best + 1) { Unhover(); Hover(best); }
    return 1;
}

int PortSelfTestModRooms(void) {
    std::vector<PortRoomDef> rooms;
    std::vector<PortHotspotDef> spots;
    std::string error;
    bool ok = PortRoomsParse("{\"rooms\": [{\"id\": \"attic\", \"base\": \"castle_library\", \"enter\": \"0x58EA1F27\", \"base_hotspots\": false,"
                             " \"strings\": {\"1501\": \"Attic\"}}], \"hotspots\": [{\"in\": \"castle_atrium\", \"pos\": [1, -2, 3.5], \"radius\": 0.7,"
                             " \"label\": \"Attic\", \"room\": \"attic\"}, {\"in\": \"attic\", \"pos\": [0, 0, 0], \"label\": \"Note\", \"note\": [\"a\", \"b\"]}]}",
                             "m", &rooms, &spots, &error);
    ok = ok && rooms.size() == 1 && rooms[0].enter == 0x58EA1F27 && !rooms[0].baseHotspots && rooms[0].strings.size() == 1 &&
         rooms[0].strings[0].first == 1501 && spots.size() == 2 && spots[0].pos[1] == -2 && spots[0].room == "attic" && spots[1].notes.size() == 2;
    ok = ok && !PortRoomsParse("{\"rooms\": [{\"id\": \"x\"}]}", "m", &rooms, &spots, &error) && rooms.size() == 1;
    ok = ok && !PortRoomsParse("{\"hotspots\": [{\"in\": \"a\"}]}", "m", &rooms, &spots, &error) && spots.size() == 2;
    if (ok) PortLog("selftest modrooms: ok (rooms and hotspots read)");
    else PortLog("selftest modrooms: failed (%s)", error.c_str());
    return ok ? 0 : 1;
}
#endif
