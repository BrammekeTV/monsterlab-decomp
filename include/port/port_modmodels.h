// PC port: a mod's own models in a level (port_modmodels.cpp, docs/modding.md "Your own models in a level").
// mods/<mod>/models/<level or room id>/<name>.mlm holds meshes and pictures made by the mod (tools/blender/
// export_mlm.py writes them from a Blender scene); every such file is put into that level when it is loaded.
// The port makes a scene item for each object of the file and links it into the level's own list of items, so the
// engine culls, lights and draws it as it does the level's: the vertex colours are the baked light (the engine adds
// them as the ambient term), the level's lights come on top.
//
// The file (little-endian header; display lists, vertices and pictures in the console's layout):
//   "MLM1", u32 version (1), u32 zone, u32 flags, u32 textures, u32 objects, u32 dataSize
//   textures x {char name[32]; u16 width, height; u8 format, levels, 2 unused; u32 offset, size}
//   objects  x {char name[32]; s32 texture; u32 pass; f32 centre[3], radius; u32 list, listSize, vertices, triangles;
//               f32 diffuse; u32 unused}
//   data     dataSize bytes: `offset` and `list` are offsets in it, multiples of 32
// flags: 1 = the level's own scenery (every item of that zone without a skeleton) is not drawn.
// pass: 1 solid, 3 see-through (blended, sorted). A vertex colour is the light baked for it: 128 shows the picture as
// it is, 255 twice as bright. diffuse 0: nothing else lights the object. diffuse > 0: the level's own lights fall on
// it too, and the game multiplies all of its light by this (0.8 is what the levels use).
// A display list is whole: it sets its vertex format itself and names no array.
#ifndef PORT_MODMODELS_H
#define PORT_MODMODELS_H

#include "types.h"

#define PORT_MLM_HIDE_SCENERY 1

#pragma pack(push, 1)
struct PortMlmHeader { char magic[4]; u32 version, zone, flags, textures, objects, dataSize; };
struct PortMlmTexture { char name[32]; u16 width, height; u8 format, levels, unused[2]; u32 offset, size; };
struct PortMlmObject { char name[32]; s32 texture; u32 pass; f32 centre[3], radius; u32 list, listSize, vertices, triangles; f32 diffuse; u32 unused; };
#pragma pack(pop)

// Checks a file's bytes; NULL when it is good, else what is wrong with it.
const char* PortMlmCheck(const u8* file, u32 size);

// The game read zone `zone` of the level (or room) `level` to `data`, to use it at `place`: what was made for that memory before
// is freed, and the enabled mods' models for it are loaded (none with `level` NULL). They join the level when it
// first draws.
void PortModModelsApply(const char* level, int zone, const u8* data, u8* place, u32 size);
// From the item draws (PortModLevelHidden): non-zero when `item` is scenery that a model file replaces.
int  PortModModelsItem(const u8* item);
// The level queues `item` to be drawn (Sg_QueueModel): waiting models go on its list.
extern "C" void PortModModelsQueued(const u8* item);
// Turns the objects whose name begins with `name` by `degrees` about the upright line through `hinge` (a door's
// leaf; 0 puts them back). How many were turned.
int  PortModModelsTurn(const char* name, const f32* hinge, f32 degrees);
// An address of the port's own heap as a display list or a picture names it, or NULL.
u8*  PortModModelsHostPtr(u32 phys);
int  PortSelfTestModModels(void);

#endif
