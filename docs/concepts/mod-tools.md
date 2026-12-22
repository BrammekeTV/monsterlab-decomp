# Mod tools: `.sir` editor and `.part` viewer (design)

Status: step 1 (browse), step 2a (textures, strings) and 2b (model view) and 3 (`.part` viewer) built; a first part editor (below); other editing and the guide to come.

## Goal

Modders work on Monster Lab content without hex editors or Python dumps: open any `.sir` of their
own disc, see what is in it (typed, with names where the game gives them), look at textures,
meshes and strings, preview a `.part` mod with live reload, change values and save the result as
a mod. The tool never writes to the disc image or `orig/`, and nothing it shows ever goes into the
repository.

## Shape: one exe, two names

`ml_modtool.exe` is **the port's own executable started as the tool**. `tools/build_pc.py` (and
the CMake build) puts a copy of `monsterlab.exe` named `ml_modtool.exe` next to it; the exe looks
at its own file name (or `--modtool`) and runs the tool instead of the game.

Why not a second, separately linked executable (the shape first suggested):

- **Parsing and drawing as the game does means the game's code.** The `.sir` loader
  (`sir_loader.cpp`), the disc reader (`port_disc.cpp`, `.iso/.wbfs/.rvz`), the mods layer
  (`port_mods.cpp`, `port_modpatch.cpp`, `port_mod_parts.cpp`), the GX layer (`port_gx*.cpp`) and the
  D3D11 renderer are all in the one image that `tools/port_link.py` links at a fixed base with
  absolute addresses (`port_gen.obj`). The 3D view draws meshes by feeding their display lists and
  material GX state through that same GX layer, and the `.part` view uses the same filter
  (`PortGxFilter`) as the game. A second link would repeat 850 objects and the link glue, and
  could drift from the game's build.
- **One build, one test path.** CI already builds and self-tests `monsterlab.exe`; the tool's
  self-test runs in the same `--selftest` (no game data) plus `--modtool-test` (with data).
- The copy costs a few MB on disk and nothing in the build.

The tool starts before the game's boot (`PortBoot`, right after the disc or folder is opened and
`main.dol` is in place), runs its own window with Dear ImGui (Win32 + DX11 backends, as the
first-run picker does), and exits. The game's `main()` never runs in tool mode, so no game thread,
no interrupts, no sound.

Headless use (tests, screenshots for the docs) follows the picker: `--modtool-shot FILE.png` draws
the screen into a PNG without a window, `--modtool-open PATH` and `--modtool-select NODE` choose
what it shows.

## The window

One look with the launcher ([../ui-style.md](../ui-style.md)); code in `port_modtool.cpp` ("the shell").

- **Menu bar**: File (new mod, open a file, save, the mods and export folders), View (the workspaces, the bytes
  pane, read the folders again), Mod (which mod is worked on, test in the game, show in the launcher, package
  as a zip, its folder and `mod.ini`), Help (getting started, shortcuts, about).
- **Top bar**: the four workspaces, the mod that is **worked on** (one for the whole tool: the part editor and
  the level editor both save into it; it cannot be switched while there are unsaved changes), **+** for a new
  mod and **Test in game**.
- **Workspaces**:
  - **Start**: the four steps of making a mod as cards (pick or make the mod; change parts, levels, tables and
    text, textures; try it in the running game; switch it on in the launcher or package it), the mods there
    are and what each holds, the main keys.
  - **Files**: the disc's files in groups (game data, levels and rooms, part models of mods) with a tooltip
    saying what each is, the file's tree, and the views below (table rows, text, textures, 3D, fields, bytes).
  - **Levels**: the level editor on its own: the list of levels, the file's zones as buttons, the 3D view with
    the Edit panel (objects, lights, places). A level's zone opened from the command line lands here.
  - **Parts**: the part editor.
- **Status bar**: what the last action did (copper when it failed), and where the disc is read from.
- **Empty states**: a list or view with nothing in it yet says what goes there and what to press.
- **New mod** (`Ctrl+N`): folder name, shown name, author, one line about it and the category; writes the folder
  and its `mod.ini` (`MtNewMod`).
- **Test in game** (`F5`) starts `monsterlab.exe --no-launcher` next to the tool with the same disc
  (`MONSTERLAB_DATA`); the running game takes up every save (hot reload, docs/modding.md).
  **Show in the launcher** starts `monsterlab.exe --launcher` on its Mods page.
- **Package as a zip** (`Ctrl+P`) writes `export\<mod>.zip` with Windows' own `tar.exe` (`MtPackageMod`) and
  warns when the mod holds copies of game files (`files\`).
- A `.sir` or `.part` dropped on the window is opened.

| Key | What |
|---|---|
| `Ctrl+1` ... `Ctrl+4` | Start, Files, Levels, Parts |
| `Ctrl+N` / `Ctrl+O` / `Ctrl+S` | new mod / open a file / save into the mod |
| `Ctrl+F` | type in the filter of the list |
| `F5` | test in the game |
| `Ctrl+P` | package the mod as a zip |
| `Ctrl+R` | read the file list and the mods folder again |
| `Ctrl+B` | show or hide the bytes |
| `F1` | the list of shortcuts |
| `R` | over a 3D view: reset the view |

Headless: `--modtool-open start|files|levels|parts` picks the workspace, `PORT_MODTOOL_DIALOG=newmod|keys|about`
opens a dialog for the picture, and `python tools/ui_shots.py` draws every screen and checks the pictures.

## Data sources

| Source | How it is read |
|---|---|
| Disc image (`--iso`, `[game] path`) | `PortDiscFind` / `PortDiscRead` (the game partition's file table) |
| Extracted folder (`orig/RM7P4F`, `--data`) | `<data>/files/<disc path>` |
| Mod folder (`mods/<mod>/files/...`) | plain files; shown as an overlay of the disc path they replace |
| Any file (`--modtool-open FILE`, drag and drop) | plain file |

The file list is the disc's `files/` tree (from the catalog's 59 `.sir` names under `streams/`
plus the text files), with the enabled mods' replacements marked. Packed copies (`...C.sir`) are
listed but opened through their unpacked twin.

## Document model

An opened file keeps **two copies**: the raw big-endian bytes as on disc, and a copy converted by
the port's loader (`GlobalBinaryConvert`, `LevelHeaderConvert`/`LevelZoneConvert`,
`SirCatalogConvert`, ...). Every node of the tree knows its byte range in the raw copy, so the hex
view shows the disc bytes and the typed view shows what the game reads from them (host pointers
mapped back to file offsets). A file the loader refuses still opens as a container (sections and
hex) with the loader's error shown.

Tree, by file kind:

- every `.sir`: container header, section table (type, offset, size, hash);
- `global_binary.sir`: header slots (the known ones named after `sir_loader.h`), game database
  tables (rows x typed columns), texture list, string table, action table, UI root and fonts,
  screen state machines, effect tables;
- `*_level.sir` and rooms: world-state header, zone slots, zones (entities, scene items, meshes,
  materials, textures), as far as the loader types them;
- `catalog.sir`: entries and file records.

Names come only from the game: a hash is shown with the string behind it when one of the strings
of `main.dol` or the open file hashes to it (`StringHash`, CRC-32 of the upper-cased text),
else as `#index` / hex, the same spellings the patch format accepts.

## Viewers (step 2)

- **Textures**: decoded by the renderer's own decoder (`DecodeTexture`, all GX formats, palettes),
  zoom and mip level, export to PNG (`port_png.cpp`) or DDS (`port_dds.cpp`), with the file name
  a texture pack expects (`<name>_<hash>.png`).
- **3D** (`port_modtool_mesh.cpp`): the meshes of a zone image (a level zone, a part of `shared_parts.sir`).
  Every display list of the game starts with the CP writes of its own vertex format and array addresses, so
  the tool reads a list on its own, as the GX pipe does: batches are found by their list pointer (+0x18) and
  size (+0x24), the zone's address by the mesh parts that point at them, scene items place the meshes. Drawn
  with an orbit camera (drag to turn, wheel to zoom).
  **As in game** (default, `src/port/port_modtool_game.cpp`): the zone is copied to its Wii address, the loader
  converts what the engine's draw reads (`SirSceneDrawConvert`: scene items, meshes, materials with their records
  and textures, batches), and the engine draws it: `Sg_DrawListPass` per mesh and material pass (material "before"
  and "after" functions, `Sg_DrawRecordedMesh` with the display list; skinned meshes through the skinned pass
  `Sg_SkinVertices`) into the game's GX interpreter and Direct3D 11 renderer, off screen
  (`PortGfxStart(FALSE)`), so textures, TEV, light channels, blending and the player's graphics settings are the
  game's. The tool sets what the engine's frame would: camera, viewport, scissor, clear, the SDK's `GXInit`
  register defaults the port's `GXInit` leaves out (alpha compare, swap tables, identity texture and post
  matrices), each pass's state record sent whole (`Rend_SendPassState`), and the game's light rig (`fn_8017514C`: light 4 white,
  turned to the camera by a part's material from the item's +0xA4 as on the constructor, lights 5-7). A
  `.part`'s draws of light go through port_mod_parts.cpp as in the game. Untick it for the flat debug view (first
  texture, lit from the camera, wireframe; `PORT_MODTOOL_FLAT=1` starts there). The flat view is mirrored (it is
  left-handed); the game view is not.
  The zone copy is registered as section data (`PortNoteSectionData`): the renderer reads a vertex array as
  big-endian only inside a section image, so without that every array is read byte-swapped.
  **Room exposure** (checkbox for parts, on by default): after the 3D scene the game passes the whole picture through three
  colour tables that follow how dark the place is, between bounds in the level's picture settings (0xA0 bytes at
  +0x1A80 of the world header; `ColorRampFade_BuildTables` builds the tables). A dark room stays at the lower bound: the Monster
  Constructor's room (`castle_operating_theatre.sir`, bound 0.38) shows a part about 2.5 times as bright as it is
  drawn. The tool reads those settings from the player's disc, runs `ColorRampFade_BuildTables` and applies the tables (the same,
  entry for entry, as the running game's in that room), over black. Off: the model as drawn, as in a bright place.
  The tables are applied by the game's own composite: the tool ends the scene with `Rend_ApplyPendingMode` over the render
  targets `RendInitTargets` makes.
  **Room glow** (checkbox, on): the Monster Constructor's blur, frame effect level 3 (`FrameFx_Flash_Apply`, alpha 0.37): the
  80x60 copy of the last frame blended over the scene before the exposure, the soft halo around bright things. It feeds
  back into itself, so a still picture is drawn a few frames. As in the game, copies are kept at the render scale, so
  the halo is widest at the console's resolution.
  **Pose** (monster parts): a part's zone carries its animation set (hundreds of clips). The picker lists them by name
  (the hashes resolved with the game's naming pattern, `<limb>_<animset>[_s_<limb>_<animset>]_<action>`), with a time
  slider and "play". The skeleton goes through the game's player and bone walk (`AnimTrack_Sample`, `Skeleton_BuildBoneMatrices`) and the
  palette is made by `SgModel_RebuildBoneMatrices`. A part opens in its "hanging" or "idlereg" clip. A part's own space has its up along
  +z (the monster's bone stands it up), so the view turns it upright. `PORT_MODTOOL_ANIM=<name>` and
  `PORT_MODTOOL_TIME=<seconds>` pick a pose for headless captures, `PORT_MODTOOL_NOGLOW=1` unticks the glow.
  Not yet: the scene's own lights and posing in levels, whole assembled monsters.
  **Speed**: in the window the game's renderer draws on the graphics card (headless pictures keep the software
  rasteriser, as the game does without a window). The view is drawn only when what it shows changed (camera, pose,
  batch, size, the zone's bytes); under the room's glow one frame per frame of the tool and six more once the view
  stands still. The picture stays on the card: the renderer copies it into a texture the tool's device opens
  (`PortGfxSharePicture`, keyed mutex), with a readback only where the devices cannot share (`PORT_MODTOOL_READBACK=1`
  forces it). Each draw's matrices are made once per frame, a mesh is sent only in the passes it has parts in, and
  the rest palette of skinned meshes is filled only when it changes. `PORT_MODTOOL_BENCH=N` with `--modtool-shot`
  times N frames while the camera turns and prints where the time goes.
  **Where a level opens** (`LevelCamera`, port_modtool.cpp): levels have their up along +z, and the camera turns around
  that. A level is first seen through its own cameras: pairs of locators (header +0x24 / +0x28) the game uses when the
  level is entered (`Session_SetupLevelCamera`), an introduction pair in the big levels, `camera_location` and
  `camera_target` in rooms and arenas. A pair counts when geometry nearer than the fog fills 30% of its picture; of two,
  the one that shows more objects. Without one (village, junkyard, four arenas, castle_welding, empty_level), the view that shows most
  (`MtSight`: rays over the picture) from the junctions the player walks along, over head height, or around the middle of
  the zone. castle_welding, all plates and no place of its own, opens from where its minigame hangs the camera, 11.25
  over the plates (`Welding_SetupCamera`). **Reset view** goes back there. Items without a matrix (most of a level) stand at the origin in their mesh's
  scale (+0x54). A pointer pair inside a display list or a mesh is not a scene item, whatever it points at.
  **Levels as in the game**: a level zone's scene objects (type 2) are converted with the zone, and the view draws them
  through the game's own level path (`View_PushCamera` camera, `SgLights_Accumulate`, `Sg_DrawWorldList`: culling, light
  selection, draw queue), so items get their placement, mesh scale, billboards and lights as in play. Zones with
  animations, or `PORT_MODTOOL_OWNDRAW=1`, keep the tool's own pass loop. "Level picture" (on by default) uses the
  level's picture settings (header section +0x1A80) and settles the exposure as `ColorRampFade_Update` does, from the
  picture at 48x36 (`PORT_MODTOOL_EXPOSURE_LOG=1` prints it). `PORT_MODTOOL_CAMERA` (16 hex words: the game camera's
  +0x90..+0xBC, +0x180, +0x184, +0x194, +0x198) puts the view at an in-game camera, and `PORT_MODTOOL_PICTURE=<png>`
  saves the game view itself, for side-by-side checks with `--screenshot` (without `--no-wide-3d`, whose 4:3 view is
  stretched). Each frame starts from the game's frame state (`RendBeginFrame`: one lit colour channel, the materials'
  shadow flags cleared), without which type 0 materials (pipes, railings, the chandelier) drew unlit white. The camera
  gets its frustum (`fn_8016E304`), so the scene lists cull as in play. The shown zone's fog comes from its slot in the
  header block (+0x30 colour, +0x40 / +0x44 range, used when +0x18 is set; the game blends the slots around the player),
  as `Fog_ApplyRecord` sets it, and the frame clears to it: the village's teal. The zone's placed effects
  (flames, halos, smoke, sparks, water rings) are the game's too: the slot's list (+0x80, count +0x9C) is read from
  the file, zone 0, where the level's effect library (header +0x7C / +0x80), its textures and particle meshes lie, is
  copied to 0x90540000 and the library converted (`SirEffectLibraryConvert`); `SpawnEffectAt` starts each effect as
  `WorldOnZoneLoaded` does, `fn_801CE7FC` moves them on and `ParticleEffects_DrawSorted` draws them over the scene, in
  its fog. They have run 5 seconds before the first picture. In a view that stands still they play on at about 30
  pictures a second while the tool is the window in front; "Effects" turns them off (`PORT_MODTOOL_NOEFFECTS=1` for
  comparisons). **The entities' models** (doors, characters, machines, the minigames' parts) are not on the
  zone's list in the file: each hangs on its entity (scene object type 3), at the origin, and the game puts it on the list
  when it activates the entity (`Entity_Activate`), at the entity's start position and turn (+0xC8, +0xD4;
  `Entity_Reset`). `ScanEntities` finds them and `Load` does the same; of several with the same place and size (spares: 16
  bugs, 100 plates) one is shown. Moving an entity in "Places" moves its model; the box of "Scene objects" stays where
  the item's own matrix in the file puts it. "Objects" turns them off (`PORT_MODTOOL_NOOBJECTS=1`), for example the
  clouds that cover trouble_scope_map until the game clears them. Some rooms consist of them: castle_welding was black
  and castle_saw drew without its list, which is empty in the file (the zone's own list is the one of the object at
  its start, empty or not). A frame of the lists starts with the identity texture matrices (`FrameVertexState`):
  without them the pictures of most levels were smeared into stripes. castle_welding's black middle with the blue and
  red outline is a plate's weld mask as the file has it; the game recolours it (`WeldingPlate_ClassifyTexture`).
  empty_level is empty: its zone (0xEF4 bytes) holds one placeholder cube, `temp_propA`, white before white fog.
  **Objects move** (`port_modtool_objects.cpp`): an object's player in the file holds its idle animation (entity +0xA0,
  skeleton, +0x14). On waking, the game runs the script of the first state of the object's state machine (+0xA4), which
  can start another animation (`PlayAnim`) or hang effects on it (`AddCharacterParticleEffect`,
  `PlayAttachedParticleEffectAtEmitter`): the glow in the Grand Hall's doors and floor emblem, an effect
  at the feet of 4 objects of dark_forest_level and 7 of junkyard_level. `MtObjectStarts` follows those scripts in the file's bytes. What depends on a save is answered as when everything
  is open (doors, machines). Two choices for an editor: scripts that hide an object are not followed, and an animation
  of a single pose is skipped for the idle one, because that is where a minigame's object waits out of sight for its round
  (organ pipes, the cauldron, the grow juice's plant). Each picture poses only the moving objects the camera sees (up
  to 52 in the village), so the cost is within the noise of a frame; a still view plays on at about 30 pictures a second
  only while a moving object is in it. "Effects" and "Objects" cover the attached effects.
  `PORT_MODTOOL_TIME=<seconds>` sets how far the animations are in headless pictures, `PORT_MODTOOL_NOANIMS=1` keeps
  the poses of the file.
  Not yet: the zone's ropes, the animated texture matrices of materials (the flicker of the lightmaps, the pipes' scroll), zone 0's sky.
- **Strings**: the string table with ids, search, and the JSON key a `data/strings.json` uses.

## `.part` viewer (step 3)

Loads `mods/<mod>/parts/*.part` (versions 1 and 2, the format of `tools/mods/blackhole/build_mod.py` and
`port_mod_parts.cpp`; every mod folder's parts are in the file list). The template zone comes from the
player's `shared_parts.sir` and the part's blocks are written over a copy of it as the port does (kind 0
bytes, kind 1 addresses with the zone's address, kind 2 draws of light); then the model view draws it.
The draws of light are split out of the display list by their byte range and drawn after the solid ones,
added to the picture, unlit, with their sheet scrolling by the tool's clock. The file's time is checked
every 20 frames and the part is opened again when it changes (same node, same camera), so `build_mod.py`
and the view form a loop of seconds.

Not yet: the part attached to a whole monster (needs the skeleton and the other parts' zones), and a
billboard light turned to the camera (it is drawn as it lies in the file).

## Part editor

**Edit parts** (`port_modtool_parts.cpp`; headless `--modtool-open parts --modtool-select "73@MyMod"` or
`"MyMod:head" --modtool-shot F.png`) lists the parts the mods add and the game's 186, with a filter.

| Section | What it edits |
|---|---|
| Name per tier | a mod part: `names` of its patch; a game part: the game's text, in the mod's `data/strings.json` |
| Strength and rank, health, discipline | the row's columns, with the rank each tier asks for |
| Model | slot, animation set and model number, which make the model key; a mod part also its `.part` file (`data.model`) and a description for its own record |
| Icon | the disc's small and large picture; **Use PNG** puts yours in `icons/<key>.png` (mod part) or `textures/<pack name>.png` (game part) |
| Attacks | a mod part: its own attacks (which action each plays like, name, numbers); a game part: which actions it has, and their names and numbers (shared by every part that uses them) |
| Every column | every column of the part's row and of each attack's row, by offset and type; a changed value is coloured, **undo** puts the disc's back |

**Save** writes a mod part back into its patch file, keeping what the editor does not know (and sets `data.edited` so a
mod's build script leaves it alone). Changes to a game part go into the mod picked at the top (or a new one made
there): `patches/part_edits.json` holds only the values that differ from the disc. A running game takes both up at
once (hot reload, docs/modding.md). Not yet: adding or removing a mod part.

## Level editor (first part)

A zone of a level file shown in the model view has an **Objects** tab (`port_modtool_level.cpp`): the zone's scene
items (by their matrix), each with the middle of what it places and its triangle count. The picked one is ringed in the
view; **Look at it** turns the camera around it. **move**, **turn** and **scale** change it about its own middle, and
the view shows the zone as the game will: both write the matrix into a copy of the zone with the same function
(`port_modlevel.cpp`). **Save** writes `mods/<mod>/levels/<level file>.json` (docs/modding.md). Headless:
`--modtool-open streams/castle_operating_theatre.sir --modtool-select "section 2:" --modtool-row 3 --modtool-shot F.png`.

**Copy** and **Remove** add a copy of an object (its own offset, turn and scale) or take it away
(docs/modding.md); the game does both in its item draws and changes no data. `PORT_MODTOOL_LEVELDO=copy|remove|remove-all`
does it headless and saves.

The **Lights** tab edits the zone's light records and the **Places** tab positions and rotations of entities,
locators, junction points and camera boundary nodes (found with the loader's own list of the zone's roots,
`LevelZoneRootsCollect`); both are written into the zone's bytes as the game reads them.

Not yet: picking by clicking in the view, handles to drag, objects with other models, camera angles, trigger
scripts, the map's path records; a level view without the level's own lights and exposure.

## Editing and saving as a mod (step 4)

- Typed fields of game database rows, strings, part stats: edited in place in the converted copy;
  every edit is recorded as `{table, row, column, old, new}`.
- Saving writes **only** into `mods/<mod>/`:
  - table edits: `patches/modtool.json` in the format of #286 (`{"tables": [{"table", "row",
    "set"}]}`), columns by name when the game has one, else `#index`;
  - string edits: `data/strings.json`;
  - texture replacements from a PNG: `textures/<name>_<hash>.png`;
  - anything else changed in a file: the whole file under `files/<disc path>`.
- A **diff** page lists what the mod changes against the disc: patch rows (old -> new), strings,
  textures, replaced files.
- The tool refuses any save path outside the mods folder and never opens disc sources for
  writing.

## Decoders: every file of a mod (the "Mod files" page)

`include/port/port_modschema.h`, `src/port/port_modschema.cpp` (decoders), `src/port/port_modtool_modfiles.cpp`
(the page, `Ctrl+5`). Every file of the mod that is worked on is decoded into named fields, so nothing of it is
shown as raw bytes where its meaning is known:

- **Schemas** describe a binary record: per field its name, offset, type (u8 ... f32, chars, bytes), count,
  endianness (the schema's), unit, help text, and a view: number (with a fixed-point scale), hex, enum (named
  values), flags (named bits, shown as check boxes), bit fields (a word of named sub-fields: the CP's vertex
  description and vertex format words), bool, colour (RGB / RGBA bytes, HDR floats, RGB565), position (x, y, z),
  text (zero-padded chars), hash. `MsSchema::Finish` covers every byte no field names with an `unknown +0xNN`
  field, so what is not understood stays visible with its offset and can still be edited as bytes.
- **Items**: a file becomes a tree of items: headings, records (one record or a table of records), pictures (GX
  formats or a PNG's own rows), display lists, JSON values and mod.ini lines. Every byte of a binary file belongs to
  exactly one record, picture or (not understood) byte range.
- **Formats** (all the port's own or the console's command stream; no game data is embedded):
  - `.mlm` models (`port_modmodels.h`): header (zone, flags), pictures (name, size, format, levels), objects
    (name, picture, pass, bounding sphere, diffuse), and in the data every picture as a picture and every display
    list as its commands (XF loads, CP writes, draws with their vertices as a table: position, normal, colour,
    texture coordinates).
  - `.part` parts (`port_mod_parts.cpp`): header, blocks by kind: kind 0 bytes decoded as display lists, as the
    vertex arrays those lists name (through the kind 1 address fixes: position, normal, colour, texture
    coordinates, fixed point scaled), or as CMPR pictures (format from the size); kind 1 address fixes; kind 2
    draws of light; kind 3 attack effects (timeline in frames, origin, length, groups, strips, vertices, picture);
    kind 4 attack animations (bone tracks, keys); kind 5 effect animations (screen shake and flash, and per group its
    timing, anchor, size, spin, pulse and particles).
  - PNG (chunks, `IHDR`, the picture) and DDS (header) pictures.
  - JSON (`rooms.json`, `levels/*.json`, `patches/*.json`, `data/strings.json`): a tree that keeps every byte
    of the text (`MsJson`): unchanged values are written back as they were read, a changed one fresh. Members are
    edited by what they mean: positions as x/y/z, colours as colour pickers, rooms and levels from a list, door
    signals by name, a hotspot's note pages with their texts, part table columns (`@0x..`) by name.
  - `mod.ini`: its lines; a value is changed inside its line.
- **Editing** writes the fields into the file's own bytes and nothing else; pictures can be exported to PNG and
  replaced from a PNG of the same size (encoded as CMPR or RGBA8 with every level). **Save** writes only inside
  the mods folder. **Check** decodes the file on disk, encodes every field again and compares.
- **Round trip** (`MsRoundTrip`): every field of every record is read and written again into a copy, which must
  equal the file byte for byte, and every byte must belong to one item. `--modtool-roundtrip DIR` runs it over
  every file under a folder (no game data); `tools/modtool_roundtrip_test.py` builds every mod of `tools/mods`
  into a temporary folder and runs it.

## Texture packs (the "Textures" page)

`src/port/port_modtool_texpack.cpp` (`Ctrl+6`, `--modtool-open textures`). The game's textures are indexed once
per run by `MtScanGameTextures` (`port_modtool.cpp`), one disc file per frame: stream textures (`SG21WI00`
sections, `StreamTex`) and the `SirTexture` headers of every other section, found by their shape (header size
0x54, sane size and GX format, a name at +0x35) with the section's load address taken from their `next` links.
Each gets the content hash the renderer computes (`PortModsTextureHash`) and the XXH64 of its pixels (Dolphin
names). A pack file's key comes from `PortModsTextureKey` (`port_mods.cpp`, the same rules as the game's
`TexTree`). The checks are those of docs/modding.md ("Texture packs in the mod tool"); the middle-three-quarters
test compares 24-cell grids of both pictures after bringing them to the same brightness and contrast.
`--modtool-texcheck MOD` prints them; `--modtool-textures [DIR]` lists (and writes) the index.

## Tests

- `--selftest` (CI, no game data): the tool's document model on a small `.sir` made in memory
  (container, sections, a game-database table), and a patch round trip: edit -> JSON -> the
  patch code of the game (`PortModPatchRun`) -> the same values.
- `--selftest` also runs the decoders (`selftest modschema`) on a model, a part and a mod.ini made in memory and
  a JSON text: decode, encode, same bytes; a changed JSON value touches only its own text.
- `tools/modtool_roundtrip_test.py` (no game data; numpy and Pillow): every file of every mod of `tools/mods`
  decoded and encoded again, byte for byte (`ROUNDTRIP OK`).
- `--selftest` runs `selftest texpack`: the size suggestions (256x64 -> 341x64), the middle-three-quarters
  test on a picture made in memory, and the file names the game reads (name, hash, Dolphin, `.wide`).
- `tools/modtool_test.py` (with the player's disc) checks a pack of plain pictures with `--modtool-texcheck`.
- `--modtool-test` (local, with the player's disc; `tools/modtool_test.py`): opens
  `catalog.sir`, `global_binary.sir` and a level file, checks counts against the loader, makes a
  mod with one table edit in a temporary folder, loads it the way the game does and compares.

## Steps (one PR each)

1. Design, tool mode, open and browse (tree, hex + typed fields), headless screenshot, tests.
2. Texture, string and 3D viewers; PNG/DDS export.
3. `.part` viewer with live reload.
4. Editing, save as mod, diff.
5. Modder's guide in `docs/modding.md` with a worked example.
