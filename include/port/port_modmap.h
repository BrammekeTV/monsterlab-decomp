// PC port: the minimap a mod can switch on (port_modmap.cpp, docs/modding.md, "A minimap"). mods/<mod>/minimap.json
// describes it (look, size, corner, per-level view); the port draws it over the picture while the player walks a
// level's map: the level's map graph (the paths and points the player walks between) around the player, the player as
// an arrow that shows where they face. The player's settings ([minimap] in monsterlab.ini, Settings > Display) can
// hide it and pick another size or corner.
#pragma once
#include <string>
#include <vector>
#include "types.h"

struct PortMapLevel {               // "levels": {"<level file name>": {...}}: a level's own view
    std::string level;
    bool hide = false;              // no minimap in this level
    f32  range = -1;                // game units from the middle of the map to its edge (< 0: the map's)
    f32  rotate = -1000;            // which way of the level is up on the map (< -999: the map's)
};
struct PortMapTerrain {             // "terrain": the level drawn from above under the map (PortTerrainRequest)
    bool show = true;               // "show": draw it
    f32  zoom = 4;                  // "zoom": picture pixels per game unit (detail; 0.5-16)
    f32  size = 512;                // "size": the picture's longer side at most (pixels, 64-1024; it lowers the zoom)
    f32  margin = 30;               // "margin": game units of the level around the map graph's box (0-500)
    f32  ceiling = 4;               // "ceiling": game units above the map's highest point; higher geometry is left out (0-1000)
    f32  opacity = 1;               // "opacity": 0-1, over the panel colour
    f32  brightness = 1;            // "brightness": 0.25-3
};
struct PortMapFog {                 // "fog": fog of war over what the player never walks to and what the level does not model
    bool show = true;               // "show": draw it (it needs the terrain picture: it is where that has no ground)
    f32  clear = 3;                 // "clear": game units around every path that stay clear (0-100)
    f32  full = 10;                 // "full": game units from the paths where the fog is thick (more than clear, at most 200)
    f32  opacity = 0.92f;           // "opacity": the thick fog's, 0-1
    f32  drift = 1;                 // "drift": how fast its clouds drift, 0 (still) to 10
    u8   color[4] = {118, 130, 148, 255};   // "color": "#RRGGBB" or "#RRGGBBAA"
};
struct PortMapStyle {
    std::string mod;                // the mod the file is from
    int  corner = 2;                // PORT_MINIMAP_TOP_LEFT ... BOTTOM_RIGHT ("corner")
    f32  size = 120;                // the square's side, in pixels of the game's 640 x 480 screen ("size", 64-200)
    f32  margin = 14;               // from the screen's edges ("margin")
    bool fit = false;               // "view": "fit" shows all of the map; "follow" (default) keeps the player in the middle
    f32  range = 24;                // "range" (follow): game units from the middle to the edge
    f32  rotate = 0;                // "rotate": degrees; the level's direction that is up on the map, from +y towards +x
    bool turn = false;              // "turn": the map turns with the player, who always faces up
    f32  opacity = 1;               // "opacity": all of it, 0-1
    f32  pathWidth = 2, nodeSize = 3, playerSize = 7, borderWidth = 1.5f;   // "path_width", "node_size", "player_size", "border_width"
    u8   panel[4] = {20, 26, 38, 190}, border[4] = {232, 198, 106, 255}, path[4] = {150, 178, 200, 255},
         node[4] = {150, 178, 200, 255}, challenge[4] = {90, 210, 255, 255}, stop[4] = {255, 217, 74, 255},
         exit[4] = {124, 255, 124, 255}, landing[4] = {255, 255, 255, 255}, player[4] = {255, 90, 60, 255},
         outline[4] = {0, 0, 0, 255};  // "colors": {"panel": "#RRGGBBAA", ...}
    PortMapTerrain terrain;
    PortMapFog fog;
    std::vector<PortMapLevel> levels;
};
// Reads one minimap.json; FALSE with the line and column in *error.
bool PortMapParse(const char* text, const char* mod, PortMapStyle* out, std::string* error);
// Every frame (PortFrameDone): reads the mods' minimap.json once, and adds the overlay when one has it.
void PortModMapFrame(void);
// The mods changed: minimap.json is read again.
void PortModMapReload(void);
// The mod whose minimap is used, NULL: none (the settings screen shows the minimap's options only then).
const char* PortModMapMod(void);
// The minimap.json in use, NULL: none.
const PortMapStyle* PortModMapStyle(void);
// The fog of war at world x, y (0 clear .. 1 thick, the style's opacity not in it) at `time` seconds (its clouds
// drift with time); 0 when there is no fog (none in the style, or no terrain picture yet). The Map screen uses it too.
f32  PortModMapFog(f32 x, f32 y, f32 time);
int  PortSelfTestModMap(void);
