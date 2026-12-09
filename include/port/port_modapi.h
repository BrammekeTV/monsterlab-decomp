// PC port: what the port gives the mod features it runs itself (port_modapi.cpp, docs/modding.md, "For the port's
// mod features"). Mods are data: a feature such as the minimap (port_modmap.cpp) is the port's code, switched on and
// shaped by a mod's files. These are the general pieces such a feature is built from:
//
// - Overlays: a function that draws over each finished frame (PortGxAddOverlay, port_gx.h).
// - 2D drawing in the game's own 640 x 480 screen (PortDraw2D): coloured triangles, drawn as the game's 2D layer is,
//   so the widescreen handling applies to them too (narrowed in 16:9 and, in a UI group, kept at the side of the
//   wide picture it hugs, as the HUD is: docs/port_runtime.md, "HUD at the sides").
// - The world as the player is in it (PortWorldGet): the level, whether the player walks the map, where the player
//   is and which way they face, and the level's map graph (PortWorldMap): the nodes the player walks between.
//
// All of it only reads the game's memory; nothing here changes what the game does, so runs without mods are as
// before and savestates do not hold any of it.
#pragma once
#include "types.h"
#include "port/port_gx.h"

// ---- 2D drawing
// One vertex: a point of the 640 x 480 screen (x right, y down) and a colour (r, g, b, a: 0-255).
typedef struct PortVert2D { f32 x, y; u8 rgba[4]; } PortVert2D;
// Registers of our own for 2D: everything the game set is kept except what 2D drawing needs (an orthographic
// projection over the screen, the whole screen as viewport and scissor, untextured vertex colour, alpha blending,
// no depth). `group`: 0 = none, else a UI group (PortDraw2DGroup) the widescreen edge snapping handles as one widget.
typedef struct PortDraw2D {
    PortGx       regs;
    PortGxLayout layout;
} PortDraw2D;
void PortDraw2DBegin(PortDraw2D* d, const PortGx* game, u32 group);
// `n` vertices, three per triangle (either winding).
void PortDraw2DTris(PortDraw2D* d, const PortVert2D* v, u32 n);
// The UI group id for one widget of a feature (`key`: any number the feature picks; the same key is the same widget
// in every frame). 0 when the 2D layer is not narrowed (4:3, or stretched): then nothing is snapped.
u32  PortDraw2DGroup(u32 key);
// Textured 2D: the same registers with one texture (an RGBA8 GX texture at `texAddr`, w x h, linear filter, edges
// clamped) times the vertex colour. u, v: 0..1 across the texture.
typedef struct PortVert2DUV { f32 x, y, u, v; u8 rgba[4]; } PortVert2DUV;
void PortDraw2DImageBegin(PortDraw2D* d, const PortGx* game, u32 group, u32 texAddr, u32 w, u32 h);
void PortDraw2DImageTris(PortDraw2D* d, const PortVert2DUV* v, u32 n);

// ---- the world
typedef struct PortWorldView {
    BOOL inLevel;          // a level runs, or is paused under a menu such as I.G.O.R. (script state 5 or 7), its world ready
    BOOL exploring;        // the player walks the level's map: its exploration screen is up, no conversation,
                           // challenge, battle or pause menu (see `why` for the first reason it is not)
    const char* why;       // when not exploring: why not (a short word, for logs)
    char level[48];        // the level file's name ("village_level"), "" outside a level
    BOOL hasPlayer;        // the player's character exists
    f32  pos[3];           // where it is (game units, z up)
    f32  rot[4];           // its rotation (quaternion x, y, z, w)
    f32  heading;          // the way it faces on the ground, radians from +y towards +x (0 = +y, pi/2 = +x)
    s32  node;             // the map node it is at (its id); while it walks between two: the last one it was at. 0: none
    BOOL walking;          // between two nodes
} PortWorldView;
void PortWorldGet(PortWorldView* v);

// One node of the level's map graph: the points the player walks between with the D-pad.
enum { PORT_NODE_PLAIN = 1, PORT_NODE_CHALLENGE = 2, PORT_NODE_STOP = 4, PORT_NODE_EXIT = 8, PORT_NODE_LANDING = 16 };
typedef struct PortMapNode {
    s32 id;
    u32 type;              // PORT_NODE_* as the level gives it (other values can occur)
    u32 challenge;         // the challenge's name hash on a challenge node, else 0
    f32 pos[3];
    s32 next[4];           // the neighbours through the node's four exits (up, right, down, left): indices, -1: none
} PortMapNode;
// The nodes reachable from the player's node (that one first), at most `max`. 0 when there is no map.
int  PortWorldMap(PortMapNode* out, int max);
// The shape of the path out of node `node` (an index of the last PortWorldMap) through `exit` (0-3): the points the
// game walks through in straight lines (PathFollowStep), from that node's position to the neighbour's; at most `max`
// (14 always fits). 0 when there is no path there.
int  PortWorldMapPath(int node, int exit, f32 (*out)[3], int max);
// Where the characters stand that the game marks as quest givers now (the ones with the quest effect over them, who
// have something for the player): at most `max`, world x y z each. 0 outside a level.
int  PortWorldQuestGivers(f32 (*out)[3], int max);
// The quest the player is on (the quest log's name) and what to do now (its step's text, "" when it has none).
// FALSE when there is none.
BOOL PortWorldQuest(char* name, int nameSize, char* goal, int goalSize);

// ---- a top-down picture of the level (port_modterrain.cpp)
// The level's own geometry seen from straight above with an orthographic camera: its file (streams/<level>.sir, a
// mod's copy first) is read once when asked for, and a worker thread finds the meshes of its zones (the mod tool's
// reader, MtZoneScan), decodes their textures and draws them into an RGBA picture with a z-buffer (the highest surface
// wins; geometry more than `ceiling` above the highest point of the area is left out, so roofs and treetops do not hide
// the paths). Kept until another level or area is asked for: no cost per frame. Nothing of the game is changed.
typedef struct PortTerrainAsk {
    char level[48];        // the level file's name, as PortWorldView::level
    f32  lo[2], hi[2];     // the area: world x, y (z up)
    f32  top;              // the highest point that matters (the paths'): geometry above top + ceiling is left out
    f32  ceiling;          // game units
    f32  zoom;             // picture pixels per game unit
    u32  maxSize;          // the picture's longer side is at most this (pixels; it lowers the zoom)
    f32  brightness;       // 1: as lit; the picture's colours times this
    // Clouds (cumulus from above) over all the player never goes near: beyond `cloudClear` game units around the
    // paths in `keep` (rounded), and over what the level does not model. cloudScale: the big puffs' size, game units
    // (0: no clouds); cloudBorder: how far puffs may reach over the clear part; cloudOpacity: over the ground.
    f32  cloudScale, cloudBorder, cloudOpacity, cloudClear;
    u8   cloudColor[4], cloudShadow[4];  // lit, and in shade
    const f32* keep;                     // keepCount segments, x0 y0 x1 y1 each (world); copied by PortTerrainRequest
    u32  keepCount;
    u32  keepHash;                       // (set by PortTerrainRequest)
} PortTerrainAsk;
typedef struct PortTerrain {
    u32  serial;           // a new number for each new picture; 0: none
    u32  w, h;             // pixels (multiples of 4)
    f32  lo[2], hi[2];     // the world x, y the picture covers: column 0 is lo[0], row 0 is hi[1] (north up)
    const u32* rgba;       // w * h pixels, r g b a bytes; alpha 0 where there is no geometry (and on the outer pixels)
    u32  texAddr;          // the same picture as an RGBA8 GX texture, at an address only the port's renderer reads
} PortTerrain;
// Asks for the picture of an area (the same one again: nothing happens). Call from the game's thread.
void PortTerrainRequest(const PortTerrainAsk* ask);
// The picture of the level `level` (NULL: any), when one is ready. FALSE while it is drawn, or for another level.
BOOL PortTerrainGet(const char* level, PortTerrain* out);
void PortTerrainForget(void);
// The height of the shown picture's top surface at world x, y (the pixel there). FALSE: outside it or nothing drawn.
BOOL PortTerrainHeight(f32 x, f32 y, f32* z);
// The clouds at world x, y beyond the shown picture (all clouds there; their repeating tile): r, g, b. FALSE when the
// picture has no clouds.
BOOL PortTerrainCloud(f32 x, f32 y, u8 rgb[3]);
// For the renderer: a texture at `addr` that is a terrain picture changes only with its serial; 0 for other addresses.
u32  PortTerrainTextureGen(u32 addr);
u8*  PortTerrainHostPtr(u32 phys);
// PORT_TERRAIN_PNG=<file>: each new picture is also written there (tests).
int  PortSelfTestTerrain(void);

int  PortSelfTestModApi(void);
