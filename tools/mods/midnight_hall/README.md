# Midnight Hall (mod)

The second sample mod: a new door in the castle's Grand Hall that leads to a new room, the **Moon Library**, with
things to read in it and a way back. Door and room are **this mod's own models and pictures**, made in Blender.
It also adds a head, the Wisp Helm. The Grand Hall itself stays as the disc has it: the extra door is the only
change there. No code of its own.

```
python tools/mods/midnight_hall/build_mod.py      # the whole mod -> build/pc/mods/MidnightHall
python tools/mods/midnight_hall/test_rooms.py     # the door, the room, its notes and the way back, headless
python tools/mods/midnight_hall/test_mod.py       # it loads, and an edit of its files reaches the running game
```

It starts **switched off**: tick it on the Mods page of the launcher or of the settings screen.

Needs `numpy` and `Pillow`; Blender only to change the models. Nothing of the game is read and nothing of the game
is in the mod: every picture is drawn by `art.py` and `room_art.py`, every triangle comes from
`blender/build_scenes.py`, and the room's level file only says where in the player's own level data the colours of
the lights go.

## Try it

Switch the mod on and play until you reach the Grand Hall (right after joining). Between the green and the pink
door there is a third one, indigo, with a moon in its window. Point at it: it opens a little and the tooltip says
**Moon Library**. Press A: it swings open and you go in. In the room, point at the Night Keeper, the blueprints on
the drawing board, the telescope and the journal on its lectern and press A to read (A again turns the page). The
arrow button at the bottom left goes back to the hall.

| What you see | How it is made | Where |
|---|---|---|
| The door in the Grand Hall | a model: a frame fitted between its neighbours and a leaf with a moon window | `blender/moon_door.blend` -> `models/castle_atrium/moon_door.mlm` |
| It opens when pointed at and clicked, and leads to the room | a hotspot with `"room"` and `"door"` | `rooms.json` |
| The Moon Library: walls, floor, ceiling, shelves on two storeys, columns, the moon window, telescope, drawing board, lectern, chandelier, fire bowl, orb, floating books and candles | a model that replaces the scenery of the level the room is entered through | `blender/moon_library.blend` -> `models/moon_library/moon_library.mlm` |
| Its light: moon through the window, candles, the orb | Blender lamps, baked into the vertex colours by the exporter | `tools/blender/export_scene.py` |
| Every picture on them | drawn from code | `room_art.py` -> `blender/textures/` |
| Four things to read, in the game's own speech box | hotspots with `"note"` (text numbers 4300-4311) and `"popup": "conversation"` | `rooms.json`, `data/strings.json` |
| The Night Keeper, the fire in the bowl, the sparks in the air | the base level's own character and effects, which stay (the mod holds none of them) | `rooms.json`: `"base": "castle_library"` |
| A new head, the Wisp Helm, with its attacks Midnight Wail and Ectoplasm | part editor: a table patch | `patches/head.json` |
| ... its glowing skin and its icon | a `.part` file with two texture blocks; PNG icons | `build_mod.py`, `art.py` |

The real Arcanium of the story is not touched: the room's model, level file and title apply only while you are in
the Moon Library. How models, rooms and doors are made: [docs/modding.md](../../../docs/modding.md), "Your own
models in a level (Blender)" and "New rooms and doors".

## The models

```
blender/build_scenes.py      models both scenes from code (boxes, tubes, quads) and saves the .blend files
blender/moon_door.blend      the door          blender/moon_door.npz       its dump (what build_mod.py packs)
blender/moon_library.blend   the room          blender/moon_library.npz
blender/textures/            the pictures the .blend files show (room_art.py writes them)
```

`build_mod.py` alone packs the committed dumps, so it needs no Blender. After changing a `.blend` in Blender run
`build_mod.py --export` (Blender is found under Program Files, or set `BLENDER`); `--remodel` first makes the
`.blend` files again from `build_scenes.py`, which throws away changes made by hand. The constants at the top of
`build_scenes.py` say where the base level's camera, character and fire are, and where the door stands in the hall.
The castle's rooms are seen from one fixed camera and nobody walks in them: the room has no collision of its own
and needs none.

## Changing it

The files in `build/pc/mods/MidnightHall` are ordinary mod files. `build_mod.py` keeps a level file, `rooms.json` or
patch you have changed (`--reset-level`, `--reset-patch` write the repository's again). A running game takes up
`rooms.json`, the patch and the pictures at once, and a level file or model the next time that level is loaded. To
keep a change in the repository, copy the file back to `tools/mods/midnight_hall/`.

## Editing it in the mod tool

Build the mod, open `ml_modtool.exe`, pick **MidnightHall** in the top bar and go to **Mod files** (`Ctrl+5`). Every
file of the mod is there, decoded; nothing of it is shown as bytes:

| File | What the tool shows and edits |
|---|---|
| `rooms.json` | the room (id, base level, the door's game flow signal by name, base hotspots on or off, its title text); every hotspot with its level or room (a list), position (x/y/z), radius, label, popup kind and the door (object, hinge, angle as a slider). The hotspots of one level are drawn as the room's camera sees them: drag a point to move it. A note's pages show their texts from `data/strings.json` and are edited right there (saved into `strings.json` with `rooms.json`) |
| `data/strings.json` | every text by its number |
| `levels/moon_library.json` | each light: zone, record offset, the disc's position (a check: an entry that does not fit the player's disc is left out) and its colour as a colour picker (above 1 is brighter) |
| `models/*/*.mlm` | header (zone, "hide the level's own scenery"), every picture (name, size, format, levels) shown as a picture, exported to PNG and replaced from a PNG of the same size, every object (name, picture as a list, solid or see-through, bounding sphere, diffuse), and every display list down to its vertices (position, normal, baked light colour, texture coordinates) |
| `parts/p_hd_sha078.part` | header (model key, template zones) and the two pictures written over the template |
| `patches/head.json` | the part: template row, columns by name (model number, strength per tier, health), names, its two attacks (slot, copied row, name, damage, energy cost) and description |
| `mod.ini` | title, author, description, category |

**Save** (`Ctrl+S`) writes back only what changed, so a file saved unchanged is the same file. `build_mod.py` keeps a
level file, `rooms.json` or patch the tool has changed. `python tools/modtool_roundtrip_test.py midnight_hall` builds the
mod and checks that every byte of every file is decoded and written back the same.

## The part

The Wisp Helm is a copy of the row of the "Taped Head" (`p_hd_sha016`, row 77) with model number 78, so it keeps
that head's model, animations and material; its two attacks are copies of that head's own, so they animate. The
port gives it to the player once their first monster is made (docs/modding.md, "Getting the parts"). It uses
another template than the black hole head, so both mods work together.
