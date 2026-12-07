// PC port: mod rooms and hotspots (port_modrooms.cpp, docs/modding.md "New rooms and doors").
// mods/<mod>/rooms.json:
//   {"rooms": [{"id": "moon_library", "base": "castle_library", "enter": "0x58EA1F27",
//               "base_hotspots": false, "strings": {"1501": "Moon Library"}}],
//    "hotspots": [{"in": "castle_atrium", "pos": [x, y, z], "radius": 0.5, "label": "Moon Library", "room": "moon_library"},
//                 {"in": "moon_library", "pos": [x, y, z], "radius": 0.5, "label": "Journal", "note": ["page 1", "page 2"]}]}
// A "note" page is a text or the number of a text of data/strings.json; "popup": "conversation" | "event" | "overlay" says which box
// shows it (port_modpopup.h).
// A hotspot may name a door of the mod's own model: "door": {"object": "leaf", "hinge": [x, y, z], "angle": 80}. Those
// objects open a little while it is pointed at and all the way on the click.
// A room is an existing level of the disc ("base") entered under its own name: levels/<id>.json and
// rooms/<id>/textures/ apply only while the player is in it, so the base level stays as it is for the story.
// A hotspot is a place the Wii selector (the pointing hand) can point at beside the level's own.
// A room's door preloads nothing: its level is read after the click, with the room's edits.
#ifndef PORT_MODROOMS_H
#define PORT_MODROOMS_H

#include <string>
#include <vector>
#include "types.h"

struct PortRoomDef {
    std::string mod, id, base;
    u32 enter = 0;                       // the game flow signal of a castle door that leads to `base`
    bool baseHotspots = true;            // FALSE: the base level's own selectable things cannot be pointed at
    std::vector<std::pair<u32, std::string>> strings;   // entries of the text table while the player is in the room
};

struct PortHotspotDef {
    std::string mod, in, label, room;    // room: the mod room a click leads to
    std::vector<std::string> notes;      // texts a click shows, one after the other
    std::vector<u32> noteIds;            // beside notes: a number of the text table (strings.json), or 0xFFFFFFFF: the line itself
    int popup = 0;                       // how a note is shown: 0 the port's box, 1 the game's conversation box, 2 its event box
    u32 signal = 0;                      // a game flow signal a click sends (a way out)
    f32 pos[3] = {0, 0, 0};
    f32 radius = 0.5f;
    std::string door;                    // objects of a model file (port_modmodels.h) that swing open: their name's start
    f32 hinge[3] = {0, 0, 0};            // the upright line they turn about
    f32 swing = 80;                      // degrees when open
};

// Reads one rooms.json (`mod` fills the entries' mod); FALSE with the line and column in *error.
bool PortRoomsParse(const char* text, const char* mod, std::vector<PortRoomDef>* rooms, std::vector<PortHotspotDef>* spots,
                    std::string* error);

// The room whose level file edits replace those of level `base` ("castle_library") for a zone read now, NULL: none.
const char* PortModRoomFor(const char* base);
// The room (of mod *mod) whose textures are used now, NULL: none.
const char* PortModRoomTextures(const char** mod);

// The Wii selector (LabScan_UpdateTargetPick). PortModRoomsTick: every frame it runs; non-zero when the tick took the press.
// PortModRoomsHideEntities: the level's own targets are off. PortModRoomsPick: a mod hotspot is under the pointer
// and is nearer than the level's target at distance `entityDist` (squared pixels, < 0: none).
extern "C" int PortModRoomsTick(void);
extern "C" int PortModRoomsHideEntities(void);
extern "C" int PortModRoomsPick(void* view, const f32* center, const f32* dir, f32 entityDist);
// A spare entry of the text table holding `text` (the same entry for the same text); 0xFFFFFFFF: none left.
u32  PortModTextBorrow(const char* text);
// Every frame (PortFrameDone): follows which level the game is in.
void PortModRoomsFrame(void);
// The mods changed: rooms.json is read again.
void PortModRoomsReload(void);
int  PortSelfTestModRooms(void);

#endif
