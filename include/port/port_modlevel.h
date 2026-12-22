// PC port: level mods (port_modlevel.cpp, docs/modding.md). mods/<mod>/levels/<level file>.json moves, turns,
// scales, removes and copies objects (scene items) of a level's zones:
//   {"objects": [{"zone": 1, "at": "0x1A2B0", "pos": [x, y, z], "turn": [x, y, z], "scale": 1, "was": [x, y, z]}]}
// "at" is the object's matrix in the zone's section of the disc's file (nine floats of rotation and scale, then the
// position), "was" the disc's position there: an entry that does not fit the player's disc is left out. The game
// writes the new matrix into the zone's bytes before it converts them, so a mod holds no game data.
// "remove": 1 takes the object away and "add": 1 puts a copy of it beside it; both name in "items" where the scene
// items that draw the object lie. A copy's "pos" is its offset from its original, and "turn"/"scale" change the
// original's axes: it follows an original the game moves. These two change no data: the engine's two item draws
// (fn_80170C28, Sg_QueueModel) ask here, leave a removed item out and draw an item again for each copy of it. A copy
// is so drawn when and how its original is, wherever the game keeps it.
// "lights" changes the zone's lights, in the zone's bytes like a move: "at" is the light's record, "was" the disc's
// position; "pos", "color" (red, green, blue; 1 is full, more is brighter), "falloff" (a, b, c: the light over the
// distance d weakens as a + b*d + c*d*d grows; all zero is off) and "dir" are written where given.
// A mod room (port_modrooms.h) has a file of its own, levels/<room id>.json, used instead of its base level's.
// "points" moves the level's places: three floats at "at" that are "was" on the disc become "pos". The mod tool
// writes these for entities (position and rotation), locators, junction points and camera boundary nodes.
#ifndef PORT_MODLEVEL_H
#define PORT_MODLEVEL_H

#include <string>
#include <vector>
#include "types.h"

enum { PORT_LEVEL_MOVE, PORT_LEVEL_REMOVE, PORT_LEVEL_ADD, PORT_LEVEL_LIGHT, PORT_LEVEL_POINT };
#define PORT_LEVEL_ITEM_SIZE 0xC4                 // a scene item: matrix +0x04, mesh +0x10, its list link +0xB8
// A light record: kind +0x10 (u16), position +0x20, falloff +0x2C, direction +0x38, colour +0x44.
#define PORT_LEVEL_LIGHT_SIZE 0x60
#define PORT_LEVEL_HAS_POS 1
#define PORT_LEVEL_HAS_COLOR 2
#define PORT_LEVEL_HAS_FALLOFF 4
#define PORT_LEVEL_HAS_DIR 8
#define PORT_LEVEL_MATRIX_SIZE 0x60               // its matrix, and behind it the one the engine draws with (written each frame)

struct PortLevelEdit {
    int kind = PORT_LEVEL_MOVE;
    std::vector<u32> items;                       // remove, add: the scene items, as offsets in the zone
    int zone = 0;
    u32 at = 0;
    f32 pos[3] = {0, 0, 0}, turn[3] = {0, 0, 0}, scale = 1, was[3] = {0, 0, 0};   // turn: degrees about x, y, z, in that order
    f32 color[3] = {0, 0, 0}, falloff[3] = {0, 0, 0}, dir[3] = {0, 0, 0};          // lights
    u32 has = 0;                                  // lights: PORT_LEVEL_HAS_*, what the edit writes
};

bool PortLevelParse(const char* text, std::vector<PortLevelEdit>* out, std::string* error);
std::string PortLevelWrite(const std::vector<PortLevelEdit>& edits);
// The vector turned (degrees about x, then y, then z) and scaled, as an edit changes an object's axes.
void PortLevelTurn(const f32* turn, f32 scale, f32* v);
// Writes one edit into a zone section as it is on the disc (big-endian). FALSE when it does not fit it.
bool PortLevelPatch(u8* zone, u32 size, const PortLevelEdit& e);

// The game read zone `zone` of level file `name` to `data` and will use it at `place`: every enabled mod's edits
// of it, a later mod's winning for the same object.
void PortModLevelApply(const char* name, int zone, u8* data, u32 size, u8* place);

// For the item draws. PortModLevelHidden: this item is removed. PortModLevelCopy: the next copy of `item` to draw,
// an item of its own with the copy's matrix, starting with *n = 0; NULL when there is no more.
extern "C" int PortModLevelHidden(const u8* item);
extern "C" u8* PortModLevelCopy(const u8* item, int* n);
int  PortSelfTestModLevel(void);

#endif
