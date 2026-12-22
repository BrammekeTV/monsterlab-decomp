// PC port: the mod tool's model view (port_modtool_mesh.cpp, docs/concepts/mod-tools.md). Finds the meshes of a
// zone image (a level zone, a part of shared_parts.sir) and decodes their display lists into triangles, the way the
// GX pipe reads them: a batch's list starts with its own vertex format and array addresses (CP writes), then the
// draws. Read from the big-endian image as it is on the disc; nothing is converted or written.
#ifndef PORT_MODTOOL_H
#define PORT_MODTOOL_H

#include <string>
#include <vector>
#include "types.h"

struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11ShaderResourceView;

struct MtVert {
    f32 p[3], n[3], uv[2];
    u32 rgba;                 // vertex colour 0 (white when the format has none)
};

struct MtBatch {
    u32 batch, list, size;    // offsets in the zone: the batch record, its display list and the list's size
    u32 material;             // offset of the material that draws it ({material, batch} of a mesh), or ~0u
    u32 texture;              // offset of the material's first texture, or ~0u
    u32 first, count;         // its triangles' vertices in MtZone::verts
    u32 skipped;              // draws of points and lines (not shown)
    int light;                // -1, or the MtLight its draws are (a .part's draws of light)
    u32 parent;               // a light: the batch whose list holds its draws
};

// A .part's draws of light (port_mod_parts.cpp, kind 2): the draws of [first, end) of the zone are drawn added
// to the picture, unlit, with the picture at `texture` scrolling.
struct MtLight {
    u32 first, end, texture;
    f32 scroll[2];
    bool billboard;
};

struct MtDraw { u32 batch, first, count; };   // a batch as a scene item places it (or as it is)

// One entry of a zone's animation set: its name (empty if the tool cannot work it out) and its clip.
struct MtAnim { std::string name; u32 clip = 0; f32 length = 0; };   // clip: offset in the zone; length in seconds
// A model of a level's entity (its scene object, type 3): the file has it at the origin, the game puts it where the
// entity starts (Entity_Reset, RenderObject_SetTransform). shown: not one of a pile of the same model on one spot.
// start: the animation its first script starts, idle: the one it has in the file (MtObjectStarts).
struct MtClip { u32 at = ~0u; f32 speed = 1; bool once = false; };   // offset in the zone, ~0: none
struct MtEntityModel { u32 entity, object, item; f32 m[12]; bool shown; MtClip start, idle; };
// An effect an object starts with: on a bone of its skeleton, on its item (the matrix `local` behind either: three
// axes, then the position) or at its feet (no matrix).
enum { MT_FX_ON_ITEM = -1, MT_FX_AT_FEET = -2 };
struct MtObjectEffect { u32 model, hash; s32 bone; f32 local[12]; };   // model: index in MtZone::entities
struct MtZone {
    std::vector<MtAnim> anims;   // a monster part's zone: the entries of its animation set, by name; else empty
    u32 base = 0;             // the zone's Wii address: what the pointers in it are relative to
    std::vector<MtBatch> batches;
    std::vector<MtDraw> draws; // the whole zone: every batch where its scene items put it
    u32 items = 0;            // scene items found
    std::vector<u32> itemAt;  // their offsets (the game's view draws these, port_modtool_game.cpp)
    std::vector<f32> itemBox; // per item: the box of what it places, lo x y z, hi x y z
    std::vector<MtEntityModel> entities;   // a level's: which of the items are entities' and where those stand
    std::vector<MtObjectEffect> objectEffects;   // and their effects (MtObjectStarts)
    std::vector<u32> meshAt;  // offsets of the meshes the items use and of those no item uses
    std::vector<bool> meshPlaced;   // per meshAt: an item draws it
    std::vector<std::pair<f32, f32>> lightScroll;   // per MtLight: turns of the picture per second
    std::vector<MtVert> verts;
    f32 lo[3] = {0, 0, 0}, hi[3] = {0, 0, 0};
    std::string error;
};

// FALSE (and why in out->error) when the image holds no display list the tool can read.
bool MtZoneScan(const u8* zone, u32 size, MtZone* out, const std::vector<MtLight>* lights = NULL);
// The animation and the effects each shown object of a level's zone starts with, from its player, its emitters and the
// script of its state machine's first state (port_modtool_objects.cpp). zone0: the level's, where the definitions lie.
struct MtLevelBytes {
    const u8* zone; u32 size, base;
    const u8* zone0; u32 zone0Size, zone0Base;
    u32 (*scripts)(const void* of, int zone); const void* of;   // Wii address of a zone's script table (slot +0xD4)
    u32 location;                                               // the level's place in a save (IsCurrentLocation), 0: other
};
void MtObjectStarts(const MtLevelBytes& bytes, MtZone* z);
// The texture a batch's material draws with, as RGBA8 (the renderer's decoder).
bool MtBatchTexture(const u8* zone, u32 size, const MtZone& z, const MtBatch& b, std::vector<u32>* rgba, u32* w, u32* h);
bool MtTextureAt(const u8* zone, u32 size, u32 base, u32 texture, std::vector<u32>* rgba, u32* w, u32* h);

// An off-screen view: orbit camera around the zone's (or one batch's) box.
struct MtView;
MtView* MtViewCreate(ID3D11Device* dev);
void    MtViewDestroy(MtView* v);
struct MtCamera { f32 yaw = 0.6f, pitch = 0.35f, dist = 2.2f; bool textured = true, wire = false; f32 time = 0;
                  bool game = true; bool room = true; bool glow = true; bool effects = true;   // effects: a level's flames and smoke
                  bool entities = true;   // a level's doors, characters, machines: the models of its entities
                  int anim = -1; f32 animTime = 0; bool play = false;
                  bool zUp = false;   // a level: up is +z (else +y, as the models of parts are turned)
                  f32 pivot[3] = {0, 0, 0}; f32 pivotRadius = 0; };   // a radius > 0: turn around pivot (the level editor)   // anim: index into MtZone::anims; -1: the bind pose   // game: through the game's own draw and renderer (port_modtool_game.cpp); else the flat debug view
// The orbit camera's eye, the point it looks at and the near and far planes, around the box of what is shown.
void MtOrbit(const MtZone& z, int only, const MtCamera& cam, f32* eye, f32* mid, f32* nearZ, f32* farZ);
// The axes of that camera, of length 1: right, up and back (from what it looks at to the eye).
void MtOrbitAxes(const MtCamera& cam, const f32* eye, const f32* mid, f32* right, f32* up, f32* back);
// The camera at `eye`, looking at `target`: it turns around a point in front of it, near enough to stay in a room.
void MtLookFrom(MtCamera* cam, const f32* eye, const f32* target);
// How much of a zone (up is +z) a view shows: how many of its draws rays over the picture hit, more than 2
// units away and nearer than `reach` (where its fog hides all). The rays pass what they meet from behind: it is not drawn.
// *filled: the part of the rays that hit, 0 to 1. fine: more rays, for a last choice.
struct MtSight {
    explicit MtSight(const MtZone& z);
    f32 Hit(const f32* from, const f32* dir, f32 reach, int* draw = NULL) const;   // the distance (dir: length 1), or -1
    int Score(const f32* eye, const f32* target, f32 reach, bool fine, f32* filled) const;
private:
    const MtZone& zone;
    std::vector<f32> boxes;       // of zone.draws, six floats each
};
// An RGBA8 picture (the game view's) as a picture the tool shows.
ID3D11ShaderResourceView* MtViewUpload(MtView* v, ID3D11DeviceContext* ctx, const u32* rgba, u32 w, u32 h);

// The game's view: the zone image copied to its Wii address, what the engine's draw reads of it converted by the
// loader, drawn by the engine (Sg_DrawListPass: material functions, Sg_DrawRecordedMesh's display list) into the game's GX
// interpreter and Direct3D 11 renderer, off screen, with a fixed light rig. `part` is the .part file the zone comes
// from (its draws of light, as port_mod_parts.cpp draws them in the game), or NULL. FALSE and why in `error`.
// It draws only when what it shows changed (and, under the room's glow, a few frames more until the blur is steady); the
// picture stays on the card: the renderer's shared copy (PortGfxSharePicture), opened on `dev`, else read back into
// `v`. The picture and its part of it in `uv` (x0, y0, x1, y1); NULL and why in `error`.
ID3D11ShaderResourceView* MtGameViewShow(MtView* v, ID3D11Device* dev, ID3D11DeviceContext* ctx, const u8* zone, u32 size, const MtZone& z,
                                         int only, u32 w, u32 h, const MtCamera& cam, const char* part, const u8* room, f32* uv,
                                         std::string* error);
// The window (on) draws the room's glow one frame per tool frame; a headless picture (off) all at once.
void MtGameViewInteractive(bool on);
// A level's fog, as Fog_ApplyRecord sets it from the zone's slot (ZoneLightAppend: +0x30 colour, +0x40 / +0x44 range):
// red, green, blue, alpha, start, end; NULL: none.
void MtGameViewSetFog(const f32* fog);
// A level's placed effects (flames, smoke): the shown zone's, from its slot in the level header, and the library their
// definitions come from, which lies in zone 0. The view spawns, runs and draws them with the game's code. The window
// lets them play on; a headless picture shows them after a few seconds. NULL: none.
// An object's effects (MtZone::objectEffects) go with them, unless its objects are not drawn.
struct MtEffect { u32 hash; f32 pos[3], dir[3]; s32 object; };   // object: index in MtZone::objectEffects, -1: placed
struct MtEffects {
    const u8* zone0 = NULL;   // zone 0 as in the file, its size and its Wii address
    u32 zone0Size = 0, zone0Base = 0;
    u32 library = 0, count = 0;   // Wii address and records of the effect library
    bool sorted = false;          // by their hash (header +0x84)
    std::vector<MtEffect> placed;
};
void MtGameViewSetEffects(const MtEffects* fx);
// Around the tool's draw of its window: the shared picture's keyed mutex.
void MtGameViewSyncBegin(void);
void MtGameViewSyncEnd(void);

// Draws the zone (only == -1) or one batch into a w x h picture; the picture to show, or NULL.
ID3D11ShaderResourceView* MtViewDraw(MtView* v, ID3D11DeviceContext* ctx, const void* key, const u8* zone, u32 size, const MtZone& z,
                                     int only, u32 w, u32 h, const MtCamera& cam);


// The game view and the flat view keep a zone they have seen: forget it after its bytes changed.
void MtViewForget(MtView* v);
void MtGameViewForget(void);
// Where the game view's time goes (PORT_MODTOOL_BENCH): per stage, summed over the timed frames.
enum { MT_PROF_LOAD, MT_PROF_SETUP, MT_PROF_MATRIX, MT_PROF_DRAW, MT_PROF_END, MT_PROF_READBACK, MT_PROF_UPLOAD, MT_PROF_COUNT };
u64  MtProfNow(void);
void MtProfAdd(int stage, u64 since);
void MtGameViewProfile(void);   // prints it (stderr) and starts again

// A file of the disc by its path ("streams/village_level.sir"): the last enabled mod's copy, else the disc. Not thread safe.
bool MtReadGameFile(const std::string& discPath, std::vector<u8>* out, std::string* from);

// ---- the mod that is worked on (port_modtool.cpp): one for the whole tool; both editors save into it ----
const std::string& MtActiveMod(void);        // "" until one is picked or made
void MtSetActiveMod(const std::string& mod);
// A new mod folder with its mod.ini (title, author, about and category may be NULL or ""). false and why.
bool MtNewMod(const std::string& name, const char* title, const char* author, const char* about, const char* category, std::string* why);
// A zip of the mod's folder in outDir (Windows' tar.exe). Its path, with a note to show in *why; "" and why when it failed.
std::string MtPackageMod(const std::string& mod, const char* outDir, std::string* why);

// ---- the level editor (port_modtool_level.cpp) ----
// A zone of a level file is shown: the bytes to show, with the mod's edits (`pick`: an object to select at first).
// *size: the zone's; comes back as the size of the copy (added objects lie behind the disc's bytes).
// header: the level file's header block (its first section) as on the disc.
const u8* MtLevelOpen(const std::string& file, int zone, const u8* disc, u32* size, const u8* header, u32 headerSize,
                      const MtZone& z, int pick);
bool MtLevelChanged(void);                   // the bytes changed since the last call
void MtLevelPanel(MtCamera* cam);
bool MtLevelDirty(void);                     // changes that are not saved
bool MtLevelSave(void);                      // into the mod that is worked on
bool MtLevelMarker(const MtZone& z, f32* pos);   // the middle of the picked object, as the shown zone has it

// ---- the part editor (port_modtool_parts.cpp) ----
#include "port/sir_loader.h"
// The game database and string table of the player's global_binary.sir, as the loader converts them.
struct MtGameDb { const u8* db = nullptr; const SirStringTable* strings = nullptr; };
bool MtGameData(MtGameDb* out);              // port_modtool.cpp; false without the game's files
void MtPartEditorDraw(void);
void MtPartEditorReset(void);
bool MtPartEditorDirty(void);                // changes that are not saved
bool MtPartEditorSave(void);
void MtPartEditorFocusFilter(void);          // Ctrl+F: the part filter takes the keyboard
void MtPartEditorSelect(const char* what);   // a game part's row or "<mod>:<id>", "@<mod>" to save into
// A part picture: shared_texture.sir's texture of that name (the picture to show and the name a texture pack gives
// it, both empty when the disc has none), and a PNG of a mod's (port_modtool.cpp).
struct MtIcon { unsigned long long picture = 0; std::string pack; };
MtIcon MtDiscIcon(const std::string& name);
unsigned long long MtFileIcon(const std::string& path);
void MtForgetFileIcons(void);
// An RGBA8 picture (red in the low byte) as a picture the tool shows (0 when it cannot), and its release.
unsigned long long MtPictureUpload(const u32* rgba, u32 w, u32 h);
void MtPictureRelease(unsigned long long picture);
// Compressed blocks (a DDS level: BC1, BC3, BC7 as DXGI numbers) as a picture; `pitch`: bytes of a row of blocks.
unsigned long long MtPictureUploadBlocks(u32 dxgi, u32 w, u32 h, const void* blocks, u32 pitch);
// Opens a file in the Files workspace (a .part: its 3D view over the template, with live reload).
void MtOpenInFiles(const std::string& path);
int  PortSelfTestModToolParts(void);

// ---- texture packs (port_modtool.cpp finds the game's textures, port_modtool_texpack.cpp is the page) ----
// A texture of the game's files, as a pack replaces it: where its pixels and palette lie in the file, the content hash
// (PortModsTextureHash) and the XXH64 of its pixels (a Dolphin pack's name).
struct MtGameTex {
    std::string file, name;
    u32 w = 0, h = 0, fmt = 0, tlutFmt = 0, mips = 1;
    u32 dataOff = 0, dataBytes = 0, palOff = 0, palBytes = 0;
    std::vector<u8> palCopy;      // a stream texture's palette, padded as the renderer reads it (else palOff/palBytes)
    u64 hash = 0, xxh = 0;
    bool named = true;            // the game knows it by its name (a stream texture, SG21WI00, is found by hash only)
};
void MtScanGameTextures(const u8* raw, u32 n, const std::string& file, std::vector<MtGameTex>* out);
bool MtDecodeGameTexture(const u8* raw, u32 n, const MtGameTex& g, std::vector<u32>* rgba);
std::vector<std::string> MtDiscFiles(void);   // the .sir files the catalog lists ("streams/...")
bool MtReadDiscFile(const std::string& path, std::vector<u8>* out);   // a mod's copy, else the disc
void MtTexPackDraw(void);
void MtTexPackSelect(const char* what);       // a file of the mod's textures folder (headless screenshots)


#endif
