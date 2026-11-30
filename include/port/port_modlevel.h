// PC port: level mods (port_modlevel.cpp, docs/modding.md). mods/<mod>/levels/<level file>.json moves, turns and
// scales objects (scene items) of a level's zones:
//   {"objects": [{"zone": 1, "at": "0x1A2B0", "pos": [x, y, z], "turn": [x, y, z], "scale": 1, "was": [x, y, z]}]}
// "at" is the object's matrix in the zone's section of the disc's file (nine floats of rotation and scale, then the
// position), "was" the disc's position there: an entry that does not fit the player's disc is left out. The game
// writes the new matrix into the zone's bytes before it converts them, so a mod holds no game data.
#ifndef PORT_MODLEVEL_H
#define PORT_MODLEVEL_H

#include <string>
#include <vector>
#include "types.h"

struct PortLevelEdit {
    int zone = 0;
    u32 at = 0;
    f32 pos[3] = {0, 0, 0}, turn[3] = {0, 0, 0}, scale = 1, was[3] = {0, 0, 0};   // turn: degrees about x, y, z, in that order
};

bool PortLevelParse(const char* text, std::vector<PortLevelEdit>* out, std::string* error);
std::string PortLevelWrite(const std::vector<PortLevelEdit>& edits);
// The vector turned (degrees about x, then y, then z) and scaled, as an edit changes an object's axes.
void PortLevelTurn(const f32* turn, f32 scale, f32* v);
// Writes one edit into a zone section as it is on the disc (big-endian). FALSE when it does not fit it.
bool PortLevelPatch(u8* zone, u32 size, const PortLevelEdit& e);

// The game read zone `zone` of level file `name`: every enabled mod's edits of it, a later mod's winning.
void PortModLevelApply(const char* name, int zone, u8* data, u32 size);
int  PortSelfTestModLevel(void);

#endif
