# Mods

The PC port loads mods from a `mods` folder next to `monsterlab.exe`. A mod is one folder in it. Nothing
on your disc image is changed: a mod's files are read in place of the disc's files while the game runs.

```
monsterlab.exe
monsterlab.ini
mods\
  MyMod\
    mod.ini                 name, description, priority (optional)
    files\                  replaces files of the disc, by their disc path
      catalog.sir
      streams\...
    data\                   JSON that changes game data (the text table)
      strings.json
    patches\*.json          changes to the game's tables, new parts
    textures\               PNG or DDS pictures that replace game textures
      sky_4962D17B32AB899E.png
```

## The quick way: the mod tool

`ml_modtool.exe` (or **Make a mod** on the launcher's Mods page) opens on a Start page with the four steps:

1. **New mod** (`Ctrl+N`) makes the folder and its `mod.ini`; the mod you work on is shown in the top bar.
2. **Parts**, **Levels** or **Files** (tables, text, textures): change something and press **Save** (`Ctrl+S`).
3. **Test in game** (`F5`) starts the game. Leave it open: it takes up every save by itself ([hot reload](#hot-reload)).
4. **Show in the launcher** to switch mods on and off, **Package as a zip** to share the mod.

### Every file of a mod in the mod tool

The **Mod files** page (`Ctrl+5`, or **Mod > Every file of it, decoded**) lists every file of the mod you work on
and shows each one as what it means, field by field: models (`.mlm`: pictures, objects, display lists and their
vertices), parts (`.part`: header, vertex arrays, display lists, pictures, lights, attack effects with their
timeline and the animations of both), pictures (PNG, DDS), rooms and hotspots, level edits, table patches, texts and `mod.ini`. Numbers show
their unit, named values are lists, flags are check boxes, colours are colour pickers, positions are x/y/z; a
picture can be exported to PNG and replaced from a PNG of the same size. Bytes the tool does not understand are
shown as `unknown +0xNN` with their offset, and kept as they are.

**Save** (`Ctrl+S`) writes only the bytes you changed: a file saved with no change stays the same file, byte for
byte (**Check** proves it for the open file; `python tools/modtool_roundtrip_test.py` for every mod of
`tools/mods`). A running game takes the change up as it does any other change of the mod ([hot reload](#hot-reload)).

### Texture packs in the mod tool

The **Textures** page (`Ctrl+6`, or **Mod > Its texture pack, checked**) lists the PNG and DDS files of the mod's
`textures` folder and shows each one beside the game's texture it replaces, found the way the game finds it (by
name, by the 16-digit hash, by a Dolphin pack's name; see [below](#replacing-a-texture-with-a-png-or-dds)). To
find them, the page reads the game's files once when it opens (a bar shows how far it is; about half a minute from
a disc image). 16:9 versions (`.wide`) are marked **16:9** in the list. For each picture it checks the rules of
this page and says what to change:

- the file: a PNG that is not interlaced, 8 or 16 bits per channel; a DDS in BC1, BC3 or BC7 whose width and
  height are multiples of 4; at most 8192 in each direction; a DDS without mip levels; a PNG with a DDS of the
  same texture beside it (the DDS is used);
- what it replaces: a name or hash no texture of the game has (it replaces nothing), and a name the game does not
  look up (the textures of `shared_texture.sir` are found by hash only: the warning gives the file name to use);
- the shape: a plain replacement that is not the original's shape is stretched (with sizes that keep it);
- `.wide` pictures and other wide art: at least **1.2 times** wider for its height than the original, or it is
  squeezed into the 4:3 shape; narrower or wider than 16:9 (1.33 times) is stretched or squeezed. The warning
  gives the sizes that fit: **256x64 at 4:3 becomes 341x64 at 16:9** (and 2x, 4x of that). The page also compares
  the pictures: the original should fill the **middle three quarters**, with scenery added at the sides; a
  picture that is the original stretched to the full width is reported, since what the game draws over it would
  not line up.

Below the checks, three small screens show the texture as a full-screen picture: the game at 16:9 (kept in shape),
with this pack at 16:9, and with this pack at 4:3 (for a `.wide` file: the plain file, or the game's own picture).
The dashed lines mark where the 4:3 picture is.

The same from the command line, for scripts and release checks (from your own disc):

```
ml_modtool.exe --modtool-texcheck MyMod
ml_modtool.exe --modtool-textures C:\MonsterLabTextures
```

The first prints the checks of every picture of `mods\MyMod\textures` and ends with `TEXCHECK OK` (or `TEXCHECK
FAIL` and exit code 1 when a picture has an error). The second lists every texture of the game's files (name,
size, format, hash, file) and, with a folder, writes each one there as a PNG named as `--dump-textures` names it, so
a pack can be started without playing through the game. These are the game's own pictures: work from them, do not
share them.

The rest of this page describes what is in a mod's folder, for work by hand or with scripts.

## Start with the sample mod

```
python tools/make_sample_mod.py
```

writes `SampleMod` into `build\pc\mods` (`--out DIR` for another mods folder): a `mod.ini`, a
`data\strings.json` that renames *New Game* to *Modded Game*, a striped picture in place of the logo, and a
`patches\parts.json` that adds a part called *Sample Head* (see [table patches](#changing-and-adding-game-data-table-patches)).
Everything in it is made by the script. With `--data <your extracted disc>` it also copies
`files\text\str_en.txt` from your disc into the mod (one empty line added), to show a disc file being
replaced: that copy is the game's own text, so do not share it.

## Describing a mod: mod.ini

`mods\<mod name>\mod.ini` is optional, and so is every line in it:

```ini
[mod]
name = Sharper castle
description = New stone textures for the castle rooms.
author = Your name
version = 1.2
category = Textures/Visual
tags = castle, HD, stone
priority = 10
enabled = 1
```

| Key | Meaning |
|---|---|
| `name` | shown on the Mods page instead of the folder's name |
| `description`, `author`, `version` | shown with it |
| `category` | one of the categories below: the launcher shows its icon and can list one category only. Default `Other` |
| `tags` | words separated by commas, shown as labels and found by the launcher's search |
| `priority` | where the mod goes in the load order when it is **new**: a higher number is later in the list, and wins. Default 0 |
| `enabled` | `0`: a new mod starts switched off. Default 1 |

`priority` and `enabled` only count the first time the game sees the folder. After that the player's own list
(below) decides, so an update of a mod never switches it back on or moves it. The folder's name is what
identifies a mod: renaming the folder makes it a new mod.

`category` is one of a fixed list (case does not matter; either half of a two-word name, such as `Textures` or
`Visual`, works too; anything else counts as `Other`):

| Category | For |
|---|---|
| `Parts` | new or changed monster parts |
| `Textures/Visual` | texture packs, colours, models of the world |
| `Levels` | changed or new rooms and maps |
| `Gameplay/Balance` | stats, battles, prices, difficulty |
| `Audio` | music, sound effects, voices |
| `UI` | menus, the HUD, fonts |
| `Text/Translation` | the game's text, translations |
| `Fixes` | bug fixes |
| `Tools` | helpers for modders |
| `Other` | anything else |

## Replacing a game file

Put the file under `mods\<mod name>\files\` at the path it has on the disc. The game then reads that file
when it opens the disc path, whether it runs from an `.iso`, `.wbfs` or `.rvz` image or from an extracted
folder. Upper and lower case in the path do not matter.

The disc's paths are the ones under `files\` of an extracted disc (for example with Dolphin: right-click
the game, Properties, Filesystem, Extract Entire Disc). `main.dol` and the other system files are not
read through this and cannot be replaced.

This covers every file the game reads from the disc: level and data files (`.sir`), music and voices
(`.dsp`, `.pcm` and the voice banks), movies (`fmv\*.bik`) and the text files. A mod may also hold a file the
disc does not have. The log has one line for every file replaced, the first time the game opens it:

```
[port] mod: MyMod overrides Streams/global_binary.sir
```

A replacement must be in the format the game expects for that file (a `.sir` file is still big-endian
console data; the port converts it after reading, as it does for the disc's own).

## Replacing a texture with a PNG or DDS

A PNG (or a [DDS](#dds-for-big-packs)) under `mods\<mod name>\textures\` (sub-folders are fine) replaces one game texture. Which one is
told in one of three ways:

- **By name** (stable, the better choice): the file is called after the texture's name in the game's data,
  `MonsterLab_Logo.png` (case does not matter). `--dump-textures` writes the name into the file name when it
  knows it: `tex_256x128_f6_MonsterLab_Logo_FF636077E97CEA31.png`; rename it to `MonsterLab_Logo.png`.
- **By hash**: the **last 16 characters of the file name** are the texture's hash: `sky_4962D17B32AB899E.png`
  and `tex_256x256_f14_4962D17B32AB899E.png` replace the same texture; what stands before the hash is yours.
  The hash is the fallback: a texture without a name, or whose name no mod has, is looked up by hash.

- **By a Dolphin pack's name**: `tex1_<width>x<height>[_m]_<hash>[_<palette hash>]_<format>.png` (or `.dds`),
  the names of Dolphin's custom texture packs, so a pack made for this game in Dolphin can be copied into
  `mods\MyMod\textures\`. `_m` is ignored, `$` stands for any palette (or any pixels, for paletted textures).
  Separate mip files (`..._mip1`) are not read: use a DDS with mip levels. The names follow Dolphin's current
  scheme; it has been checked against the scheme's description, not yet against a pack dumped from Dolphin.
  Dolphin's older `GAMEID_...` names are not understood.

When more than one matches, the name wins, then the 16-character hash, then the Dolphin name. Names are known for the textures of `global_binary.sir` and of the level
files; textures of other files have a hash only, for now.

To get the originals with their hashes, export them from your own disc:

```
monsterlab.exe --dump-textures C:\MonsterLabTextures
```

Or switch it on while you play: the settings screen (F1 or Esc), page **Mods**, tick **Dump textures**.
From then on every texture the game draws with is saved, including the ones on screen at that moment, and
the page counts them. They go to `dump\textures` next to `monsterlab.exe`, or to the folder typed or chosen
there. Untick it to stop. Both are kept in `monsterlab.ini` (`[textures] dump` and `folder`), so dumping
stays on at the next start until you untick it. Dumping can make the game hitch when many new textures
appear at once.

Every texture the game draws with while it runs is written there once (a file that is there already is not
written again), as
`tex_<width>x<height>_f<format>_<name>_<hash>.png` (without `_<name>` where the name is not known). Only what was on screen gets dumped: play through the
places you want to change. The dumped pictures are the game's own art: use them to work from, do not
share them, and never put them into this repository.

Rules for a replacement:

- PNG, 8 or 16 bits per channel, grey, RGB or palette, with or without transparency, **not interlaced**.
- Any size: the picture is stretched over the same surface, so 4x the width and height gives a sharper
  texture. Keep the shape (width : height) of the original.
- The hash is of the texture as the game holds it (size, format, pixels, palette), so it is the same for
  everyone with this game. A texture the game changes while it runs (a few animated ones) has a new hash
  for every state and cannot be replaced this way.
- The game still lights, tints and fogs the texture as before: a replacement on a dark, tinted surface
  comes out dark and tinted too.

### DDS, for big packs

A `.dds` file works wherever a `.png` does: `mods\MyMod\textures\MonsterLab_Logo.dds` or
`sky_4962D17B32AB899E.dds`, matched by the same name or hash rules. When one mod has both a `.png` and a
`.dds` for a texture, the `.dds` is used.

A PNG has to be unpacked and takes 4 bytes per pixel of video memory. A DDS holds the picture already
compressed the way the graphics card reads it: it loads much faster, takes 0.5 byte (BC1) or 1 byte (BC7,
BC3) per pixel of video memory, and carries smaller versions of itself (mip levels) that keep it from
shimmering at a distance. (On disk a DDS is not necessarily smaller than the PNG; a zipped pack shrinks
well.) For a pack with many large pictures, ship DDS.

Convert a pack with the tool in this repository (Python with `numpy` and `Pillow`):

```
python tools/png2dds.py C:\path\to\mods\MyMod
```

It writes `name.dds` next to every `name.png`, with all mip levels: **BC7** where the picture has
transparency, **BC1** where it is opaque. Keep the PNGs as your originals (the game ignores a PNG that has
a DDS beside it); run the tool again after editing and only the changed pictures are converted.

| Option | Effect |
|---|---|
| `--format bc7` | BC7 for everything: better than BC1 on gradients and dark skies, twice the size (also `bc3`, `bc1`) |
| `--out DIR` | write the DDS files under `DIR` (same sub-folders), for a release folder without PNGs |
| `--delete-png` | delete each PNG once its DDS is written |
| `--force` | convert again even if the DDS is newer |
| `--no-mips` | the full-size picture only |

DDS files from other tools (for example `texconv`) work too. Accepted: a 2D texture in BC1 (DXT1), BC3
(DXT5) or BC7, width and height multiples of 4, up to 8192. The mip levels in the file are used as they
are (none are made for a DDS, whatever the filter setting). sRGB variants are read as plain ones. BC7
needs a Direct3D 11 graphics card.

### 16:9 art for backgrounds and loading screens

The game draws its 2D layer for a 4:3 screen. When the port runs at 16:9 it keeps 2D pictures in their
shape, in the middle of the screen. A replacement can be painted wider instead, and then fills the screen.
The rule: the quad is widened to the full width when **all** of these hold:

1. the game runs at 16:9 (and *Stretch the 2D layer* is off; with it on everything is stretched anyway);
2. the picture is drawn flat (2D) over the **whole screen**, edge to edge in both directions;
3. the game's own texture is **320 pixels wide or more** (smaller full-screen textures are stretched to the
   width already);
4. the replacement's width : height is **at least 1.2 times** the original's. For example 1.333 times for 4:3
   art redrawn at 16:9: a 640x480 original (4:3) replaced by 2560x1440 (16:9), or a 512x512 original by a
   picture with a 4:3 shape.

So paint the original's content in the **middle three quarters** of the new width and add scenery at the
sides: buttons and figures drawn on top of the background stay where they were. A picture that the game
builds from several tiles, or draws over part of the screen only, is not widened. At 4:3 the same file is
squeezed back into the 4:3 picture.

The same goes for any other 2D element (a HUD bar, a panel, a button): when its replacement is at least
1.2 times wider for its height than the game's texture, it is drawn at the width the console's stretched
picture gives it, with its middle where the port puts the element at 16:9. Art painted for 16:9 fills
that width instead of being squeezed; an element that spans the screen fills the 16:9 picture.

**16:9-only versions.** A file whose name ends in `.wide` before the extension (`title_bg.wide.png`,
`tex_640x480_f3_0123456789abcdef.wide.dds`, `tex1_..._3.wide.png`) is the 16:9 version of that texture. It
is used only when the game runs at 16:9 (with *Stretch the 2D layer* off), and then wins over the plain
file of the same texture, from any mod. At 4:3 it is not used: the plain file, or the game's own picture,
is drawn instead. So one pack can carry 4:3 art and wide art side by side.

### Big packs

The files are read and unpacked in the background, so the game does not stop while a pack loads: a texture
shows the game's own picture for the moment it takes to read its replacement. What has been read is kept in
memory (up to 256 MB, the longest unused goes first), and from the start of the game the pack is read
ahead until that is nearly full. At most about 24 MB of new pictures are handed to the graphics
card per frame. DDS files are by far the quickest to read, since nothing has to be unpacked.

A file edited while the game runs is read again after **Look again** on the Mods page.

With `--verbose` the log says `mods: texture <hash> comes from <mod>` the first time a replacement is
used. A replacement found by name is logged as `mods: texture <name> (<hash>) comes from <mod> by name`. A PNG or DDS that cannot be read is reported and the game's own texture is drawn.

## Changing the game's text with JSON

`mods\<mod name>\data\strings.json` changes entries of the game's text table (4,274 strings: menu and
HUD text, part and monster names, descriptions). The game reads a string by its number, so a file lists the
numbers it changes:

```json
{
  "strings": {
    "1552": "Start Game",
    "1404": "Resume"
  }
}
```

Get the original text from your own disc (this writes one file and exits; it is the game's own text, do not
share it and never commit it):

```
monsterlab.exe --dump-data C:\MonsterLabData
```

`C:\MonsterLabData\strings.json` has the form above with every string (`"format": 1`, `"table": "strings"`,
`"count"` and `"strings"`). Keep only the lines you change in your mod's file, or copy the whole file; both work.

Rules, checked when the game loads `global_binary.sir`:

- Keys are string numbers in quotes, `0` to `count - 1`; values are text. Standard JSON escapes work
  (`\n`, `\"`, `\u00E9`). The text is single-byte: characters up to U+00FF only, as the game's font has them.
  Special codes of the game stay as they are in the dump (for example `$newline`).
- Unknown keys, a string number that does not exist, a character above U+00FF or a syntax error make the
  **whole file ignored**, with a message that names the file, the line and the column:
  `mods: MyMod: ...\strings.json: line 3, column 5: string 99999 does not exist (the game has 4274: 0-4273); the file is ignored`.
- With several mods the later one in the load order wins per string.
- A running game reads the file again when it changes ([hot reload](#hot-reload)).

**Your own text numbers.** A key from `count` (4274) up is a new string of your own, for [popups](#popups): the game's
text table grows to the highest number any mod uses, and the numbers in between stay empty. Allowed: up to 1,023 past
the game's last string. The game's own lookups find them like any other, in the same boxes. Pick numbers far from
other mods' (Midnight Hall uses 4300 to 4311); two mods with the same number: the later one wins. A hot reload
that adds a number past the headroom the game kept (64 beyond the highest at start) needs a restart.

## Adding a part with its own model

A new part is a table patch (see [Adding a part](#adding-a-part) below): that gives it a row, names and saves.
Its model needs more. For a head there is one way so far: `mods/<mod name>/parts/<model key>.part` holds the
mod's own vertices and pictures and names a part of your disc as its template. While the new part is on a
monster the port draws them in place of the template's, in memory; skeleton, animations and material are the
template's. The mod's patch must add that part with the id `head`. Nobody is given the part yet.
A `.part` file can also mark some of its draws as light (glow, beams): the port draws those itself, added to the
picture, unlit, after the solid things of the scene, with a scrolling picture, and turned to the camera if asked.

**An attack's effect.** A `.part` file can carry an effect for one of the part's two attacks (a block of kind 3:
its own mesh and 256x256 picture, groups drawn solid or as light, and a timeline). While a fight plays that attack
of the part, the port runs the timeline so that the impact lands on the frame the game deals the damage (the
attack's impact frame in its clip; the log says "impact in N frames"): the head's light scrolls faster over the
wind-up, the effect grows out of the part, an impact shows on the opponent, and it fades out. The effect starts at
a point of the part and its +z is turned at the opponent and stretched to reach them, whatever the attack's
animation does with the head: the port finds the opponent among the draws of the scene (their parts' zones of
`shared_parts.sir`) and aims at the box around all their parts, a fifth of its height above the middle (their chest:
the box is of their bones, and the legs have the most). The impact groups (flag 2) sit there, turned to the camera
and scaled to cover the box, but never past about a sixth of their distance from the camera, so a close camera is
not filled. When no opponent is seen
the effect aims straight ahead of the part and the log says so once. The game's own beam attacks work differently:
the Optical Beam head carries its beam as meshes of its own model, moved by its own animation, so a template head
without that animation cannot show one.

**An attack's animation.** A block of kind 4 moves the bones of the limb that wears the part while that attack
plays, on top of (or instead of, with flag 1) the clip the game plays: tracks of keys, each key a frame counted
from the impact (negative before it), a turn in degrees about the bone's own x, y and z and a move in the parent's
units. Between keys the port eases (smoothstep); before the first and after the last key it holds; it blends in
and out over `blend` frames. Up to 64 bones and 4096 keys. The black hole's Singularity Beam
is the example of both blocks: its timeline and keys are in `tools/mods/blackhole/blackhole.json`, the mesh is
made by `make_beam.py`, and `build_mod.py`'s header has the binary format.

**An effect's animation.** A block of kind 5 (the same attack slot as a block of kind 3) times each group of the
effect on its own, adds particles and moves the screen. With it the effect is drawn from its first frame (without
it, from `grow`), so a charge-up can play before the beam. Per group (up to 64 entries, one per group listed):

| field | what |
|---|---|
| anchor | 0 the beam (stretched to the opponent), 1 the effect's start (the core, unstretched), 2 the opponent (the aim point, scaled to its size) |
| show, fade | the frames it is drawn (from the effect's start), and how long it fades in and out (smoothstep) |
| scale | its size at the start and end of `show`, eased; on the beam only across it, elsewhere in all three axes |
| spin | turns per second about the view axis (billboards) or the anchor's z |
| pulse, bright | a brightness wave (per second, depth 0-1) and a factor on its colours (on a solid group, on its alpha) |
| particles | 0: the group is drawn as it is. 1-512: its first strip (at most 8 vertices, a quad round 0) is drawn that many times as sprites facing the camera, each living `life` frames from a seeded random start, moving from `radius[0]` to `radius[1]` (units of the anchor) and shrinking from `size[0]` to `size[1]`: spiral in (round the anchor's z, `turns` turns on the way), along the beam (from its start to its end) or burst out (in every direction) |

The head adds a screen shake (frames, strength as a share of the picture's height, waves per second; only on
full-screen views; the port's `PortGfxShake`) and a flash (rise, peak and end frames, an RGB added over the
picture). The game blooms bright pictures: a flash much above 0.1 whites the screen out. Flag 1 of the head draws
the solid groups after the light, so a dark core shows through its own glow. For testing, `PORT_FX_ONLY=3,5`
draws only those groups (numbered as the block of kind 3 has them; `none`: no group) and no shake or flash.

`tools/mods/blackhole` is the worked example (a black hole head). One command builds the whole mod into
`build/pc/mods/BlackHoleHead`:

```
python tools/mods/blackhole/build_mod.py
```

What the mod is made of:

| | where | what |
|---|---|---|
| the part | `blackhole.json`, `part` | names of the four tiers, strength and health, description, the two attacks |
| Singularity Beam | `blackhole.json`, `part.attacks[0]` | its own action row: a copy of Sea Splatter (row 24) with 122 damage, 20 energy, `"targets": "all"` |
| its effect | `blackhole.json`, `attack_effects[0].timeline`; mesh and picture from `make_beam.py` | wind-up 0-12, grow 12-16, impact from 16 (on the game's impact), fire to 60, recover to 75 |
| its animation | `blackhole.json`, `attack_effects[0].animation` | 14 keys on bone 2 (the skull), frames -96 to 59 around the impact |
| Gravity Pull | `blackhole.json`, `part.attacks[1]` | a copy of Chomp (row 46), 168 damage, 20 energy, the template's own animation |
| the model | `make_assets.py`, placed by `build_mod.py` (`SCALE`, `OFFSET`) | core, projector, disc, halo, drawn over the template head `p_hd_sha002` |

`blackhole.json`'s layout, key by key, is in the mod's README ("The mod's data"). The build writes the `.part` file
(its header describes the format), the icons and the patch, and the README says how a part is stored and what does not work yet (no icon of its own, no model on the exploration
map).

A part's pictures (lab, I.G.O.R.) are `mods/<mod name>/icons/<model key>.png` (64x64) and `<model key>_h.png`
(256x256): the game asks for `ui/msa_parts/<model key>`, which the disc does not have for a mod's key, and the
port makes the texture from the file (`port_modicon.cpp`).

`tools/mods/midnight_hall` is the worked example for a new room and for a retinted part: a door added to the Grand
Hall that leads to the Moon Library, both modelled in Blender ("New rooms and doors" and "Your own models in a
level" below), and a new head with its own skin:

```
python tools/mods/midnight_hall/build_mod.py
```

## Hot reload

While the game runs, it watches the mods folder. Half a second after the last write there (the mod tool saving, a
paint program saving a picture, a build script) it reads the mods again, and the picture shows "Mods reloaded":

| Changed | Taken up |
|---|---|
| `patches/*.json`: table values, a part's stats, names and attacks, new parts | at once |
| `textures/` | at once |
| `data/strings.json` | at once, for text drawn from then on |
| `levels/` | the next time the level is loaded |
| `files/` | when the game next opens the file (a level change; a restart for the files read at the start) |
| `parts/*.part` (models) | at once, also on a monster that is on screen |
| `icons/` | at once for a picture that is loaded; a picture a part did not have yet shows when its screen is opened again |
| `igor.json` and its pictures | at once: I.G.O.R.'s mod buttons are put in again (an open mod screen goes back to its page) |

The tables are patched again from the disc's values, and only what differs from the last time is written into the
running game's tables, so what the game has changed in them itself stays. A part or monster the game has already
built may keep its old numbers until it is built again (the next battle, or opening the screen again). The Mods
page of the settings screen has a **Reload mods** button that does the same. `python tools/reload_test.py` checks it.

A changed icon is scaled to the size it was first loaded with, until the game loads it again. A `.part` file that is
deleted, or whose mod is switched off, keeps its model until the game is restarted. A file that is only half written
is left alone until the next change.

## Moving, removing and copying things in a level

`mods\<mod name>\levels\<level file>.json` (for example `levels\castle_sea.sir.json`) moves, turns and scales
objects of a level. The mod tool writes it: open a level file, pick one of its zones, and on the **Objects** tab pick
an object, change **move**, **turn** (degrees) or **scale**, and **Save**.

```json
{"objects": [
  {"zone": 1, "at": "0x545B90", "pos": [0, 1.2, 0], "turn": [0, 0, 0], "scale": 1, "was": [0, 0, 0]}
]}
```

The Objects tab also has **Copy** and **Remove**. In the file they are entries with `"add": 1` or `"remove": 1`
and `"items"`, where the scene items that draw the object lie:

```json
{"objects": [
  {"zone": 1, "at": "0x545B90", "items": ["0x545AC0"], "remove": 1, "pos": [0, 0, 0], "was": [0, 0, 0]},
  {"zone": 1, "at": "0x545B90", "items": ["0x545AC0"], "add": 1, "pos": [0.7, 0, 0], "turn": [0, 90, 0], "was": [0, 0, 0]}
]}
```

A copy uses the original's model: its `pos` is the offset from the original, and it follows an original that the
game moves; a copy of a character or another skinned object moves as its original does. It is drawn when its original is drawn, so a copy placed far from an original that is off screen can be
left out with it. A removed object is not drawn; its collision stays. Meshes that effects draw as particles (the
light cone of the menu's projector) are not objects and stay. At most 48 copies of items per level.

The **Lights** tab lists the zone's lights (point, spot and the ambient light) with their colour, position,
falloff and direction. They are saved in the same file:

```json
{"objects": [],
 "lights": [{"zone": 1, "at": "0x282FB0", "was": [2.435, 3.691, 5.594], "color": [1, 0, 0], "falloff": [1, 1, 0]}]}
```

`at` is the light's record in the zone, `was` the position the disc has; `pos`, `color` (1 is full, more is
brighter), `falloff` (a, b, c: at distance d the light weakens as a + b·d + c·d² grows; all zero switches it off)
and `dir` are changed only where given. Like moves they are written into the zone's data as it is read, so they
show the next time the level is loaded. The mod tool's view has its own light and does not preview them.

The **Places** tab lists where the level puts things: entities (characters, props, trigger volumes) with their
rotation, named locators (cameras aim between them, scripts place things on them), the exploration map's junction
points and the boundary nodes that say where a camera applies. They are saved as:

```json
{"objects": [],
 "points": [{"zone": 1, "at": "0x1234", "was": [1, 2, 3], "pos": [1, 2, 4.5]}]}
```

`at` is where the three numbers lie in the zone and `was` what the disc has there; they become `pos` when the zone
is read, so a change shows the next time the level is loaded. A rotation is an entry of its own (radians). The
game can move an entity from its starting place again (a walking character, a scripted prop). Camera angles,
trigger scripts and the map's path records are not editable yet.

`at` is where the object's matrix lies in the zone, `was` the position the disc has there (an entry that does not fit
is left out, with a line in the log), `pos` the new position; `turn` and `scale` change the disc's own axes. The game
writes these into the zone's data when it reads it, so a change shows **the next time the level is loaded**. Where
mods change the same object the later one in the load order wins. An object here is one of the zone's scene items:
some are placed again every frame by the game (characters, animated and scripted things), and a move does not hold
for those (copying and removing do). Not yet: new models, new lights or
places, camera angles, trigger scripts and the map's path records.

## New rooms and doors

`mods\<mod name>\rooms.json` adds rooms and places to click. A **room** is a level of the disc entered under a name
of its own (and, with a model file, a room that is all yours: see "Your own models in a level"); a **hotspot** is a place the Wii pointer can point at, beside the level's own targets.

```json
{
  "rooms": [
    {"id": "moon_library", "base": "castle_library", "enter": "0x58EA1F27", "base_hotspots": false,
     "strings": {"1501": "Moon Library"}}
  ],
  "hotspots": [
    {"in": "castle_atrium", "pos": [2.3, 5.8, 1.3], "radius": 0.75, "label": "Moon Library", "room": "moon_library"},
    {"in": "moon_library", "pos": [4.9, 6.6, 1.3], "radius": 0.8, "label": "Night Journal", "note": ["Page one.", "Page two."]}
  ]
}
```

A room:

| Key | Meaning |
|---|---|
| `id` | its name: `a-z`, `0-9`, `_`, other than `base` |
| `base` | the level it is made of, as its file is called without `.sir` |
| `enter` | the game flow signal that leads to `base` (table below) |
| `base_hotspots` | `false`: the base level's own doors and things cannot be pointed at (the back button stays) |
| `strings` | entries of the game's text table, by number, replaced while the player is in the room (1501 is the library's title) |

Signals of the Grand Hall's doors (the number is the place the game then goes to):

| Level | Signal | Place |
|---|---|---|
| the Arcanium (`castle_library`) | `0x58EA1F27` | 10 |
| | `0x5C1FCF1A` | 11 |
| | `0xB7287419` | 8 |
| | `0xBA36045E` | 12 |
| | `0x55F46F60` | 9 |

Only the first row has been tried with a room.

In the mod tool, **Mod files** shows `rooms.json` member by member: levels and rooms from a list, door signals by
name, positions as x/y/z, and the hotspots of a level drawn as its camera sees them, to drag. A note's pages show
their texts from `data/strings.json` and can be changed right there (both files are saved together).

### Popups

A hotspot's `note` is a list of pages, one per click; each entry is a line of text or the number of a text of
your `strings.json` (see "Your own text numbers"). `popup` says how a page is shown:

| `popup` | Box |
|---|---|
| `"conversation"` | the game's speech box (`ShowConversationPopup`): it pauses the walking characters, waits for A, which closes it and lets them go on, as in the game's own talks |
| `"event"` | the game's event box (`ShowEventPopup`): shows by itself and goes away after a few seconds; it belongs to the village and battle screens and is not drawn in the castle, where the port shows the text in its own box instead |
| `"overlay"` (default) | the port's own box at the top of the picture, also the fallback when a line has no text number to borrow |

```json
{"in": "moon_library", "pos": [1.7, 6.8, 1.5], "radius": 0.8, "label": "The Night Keeper",
 "popup": "conversation", "note": [4300, 4301, "A line given here is put in a spare entry of the text table."]}
```

A page is shown from the game's own update, one at a time: the next waits until the box of the last is closed, and
while a mod's page is up A belongs to its box, not to the hotspot under the pointer. Hotspot's `label` is the pointer's
tooltip, not a title of the box. Mods that give parts show the "New part unlocked" notice in the event box (or the port's own box where there is none).

A hotspot:

| Key | Meaning |
|---|---|
| `in` | the level or room it is in |
| `pos`, `radius` | where it is in the world, and how near the pointer must be (a sphere) |
| `label` | the tooltip's text |
| `room` | a click enters this room |
| `note` | a click shows these texts, one after the other |
| `signal` | a click sends this game flow signal (another way out) |
| `door` | objects of your own model that swing open ("Your own models in a level") |

What a room has of its own, only while the player is in it:

- `levels/<room id>.json`: a level file as in "Moving, removing and copying things in a level", with the offsets of the
  base level (open the base level's `.sir` in the mod tool and pick the room under **Saves to**);
- `rooms/<room id>/textures/<name>.png`: pictures, as in `textures/`;
- `models/<room id>/<name>.mlm`: your own geometry, which can stand in for the whole of the base level's.

The story's own visit to the base level stays as it is. In the mod tool, the level editor's **Saves to** list picks
whether the changes go into the level's file or into one of your mod's rooms made of that level.

To place a door, copy an existing one (**Copy** on the Objects tab) or model your own, and put a hotspot at its centre. With
`--verbose` the game logs where each hotspot lands on the screen. A hotspot's text takes an entry of the game's text
table that the game does not use. `rooms.json` is read again by hot reload. Not yet: characters that talk, and conditions on the story.

`python tools/mods/midnight_hall/test_rooms.py` plays the sample room headless.

## Your own models in a level (Blender)

`mods\<mod name>\models\<level or room id>\<name>.mlm` puts geometry of your own into a level: a door, a statue, or
a whole room. The level's id is its file's name without `.sir` (`castle_atrium`); for a mod room it is the room's
id. Every `.mlm` in the folder is loaded with the level. A file can also say that it **replaces the level's
scenery**: then nothing the level itself draws with its own meshes is shown (walls, furniture, props), and what is
left of the level is what a room needs to work: its camera, its characters, its lights and its way back.

The models are made in Blender (2.93 or later; 3.3 is what the sample was made with). Blender's axes are the game's
(z up, one unit is one unit), so a thing stands in the level where it stands in your scene.

```
blender --background ROOM.blend --python tools/blender/export_scene.py -- --out ROOM.npz
python tools/mlm.py ROOM.npz --textures PICTURES --out mods\MyMod\models\my_room\ROOM.mlm --hide-scenery
python tools/mlm.py --info mods\MyMod\models\my_room\ROOM.mlm
```

`export_scene.py` writes every visible mesh of the scene, with its modifiers applied, into a dump; `mlm.py` packs the
dump and the pictures it names (`PICTURES\<name>.png`, powers of two up to 1024) into the file the game reads.
Leave `--hide-scenery` out for something added to a level as it is.

## A minimap

`mods\<mod name>\minimap.json` switches on a small map in a corner of the screen while the player walks a level's
map (the village and the towns, the swamp and the other levels): the paths the player walks along with the D-pad, the
places on them (challenges, people to talk to, exits, the landing point) and the player as an arrow that points the
way they face. It is drawn every frame from the level's own data, so it needs no pictures and fits every level, a
mod's too. It is hidden in battles, challenges (minigames), conversations, menus, cutscenes and while a level loads;
the castle has no map graph (its rooms are pointed at, not walked), so none is shown there. In 16:9 it keeps to its
corner of the wide picture as the HUD does (*Keep the HUD at the sides*, `[display] ui_edges`). The sample is
`tools/mods/minimap` (`python tools/mods/minimap/build_mod.py` writes `build\pc\mods\Minimap`).

```json
{
  "format": 1,
  "corner": "top-right",
  "size": 120,
  "view": "follow",
  "range": 22,
  "colors": {"panel": "#141A26C0", "border": "#E8C66A", "player": "#FF5A3C"},
  "levels": {"swamp_level": {"range": 26}, "village_arena": {"hide": true}}
}
```

| Key | Meaning | Default |
|---|---|---|
| `format` | `1` (required) | |
| `corner` | `top-left`, `top-right`, `bottom-left`, `bottom-right` | `top-right` |
| `size` | side of the square in pixels of the game's 640 x 480 screen (64-200; 120 is a quarter of its height) | 120 |
| `margin` | from the screen's edges, same pixels (0-60) | 14 |
| `view` | `follow`: the player stays in the middle; `fit`: all of the level's map at once | `follow` |
| `range` | `follow`: game units from the middle to the edge (2-500) | 24 |
| `rotate` | degrees: the level's direction that is up on the map, turned from +y towards +x (-360-360) | 0 (+y up) |
| `turn` | `true`: the map turns so that the player always faces up | `false` |
| `opacity` | all of it, 0-1 | 1 |
| `path_width`, `node_size`, `player_size`, `border_width` | in the same pixels (0.5-8, 0-12, 2-24, 0-8); `node_size` 0 hides the points | 2, 3, 7, 1.5 |
| `colors` | `"#RRGGBB"` or `"#RRGGBBAA"` for `panel`, `border`, `path` (the trail's dots), `node` (unused: plain points are trail dots), `challenge`, `stop` (a person or place to stop at), `exit`, `landing`, `player`, `outline` (around the player's arrow and the trail's dots) | |
| `levels` | per level file name (`village_level`, `swamp_level`; `PORT_MINIMAP_LOG=1` logs the names): `hide`, `range`, `rotate` | |
| `terrain` | the level seen from above under the map (below) | shown |
| `name`, `comment` | free text, not used | |

**The level from above.** Under the paths the minimap shows the level itself: its geometry drawn by the port from
straight above with an orthographic camera into a picture, centred on the player and turning with the map like the
rest. The same picture is under the paths of I.G.O.R.'s Map screen ("The map screen"). It is drawn once when a level
is entered (and again when the map graph's area changes or the mods are reloaded), on a worker thread from the
level's own file (`streams/<level>.sir`, a mod's copy first: a mod's changed level shows as changed), and kept: it
costs nothing per frame but one more textured draw. The surface that is highest at a place wins, except geometry
more than `ceiling` game units above the map's highest point (high roofs, tree tops, the sky), unless nothing is
under it (a cliff top: then it shows); where the level has no geometry the panel's colour shows. It is lit as the game
lights the level: the light baked into the level's vertex colours (the village at dusk with its lamps), with a sun
from the upper left on the slopes. See-through surfaces (water) are blended over what lies under them, as in the game. The castle has no map graph, so nothing is drawn there. Meshes the level places
with an item are drawn where the item puts them, and a mesh without one (the village's ground) at the origin scaled by
the mesh's own scale, as the game draws it; the picture, the paths and the marks all go through one world -> map
mapping (world x right, world y up when the map is not turned), so the ground in the picture is under the paths. The
paths are drawn as the game walks them, through the points each path holds between its two nodes, as dotted trails:
a dot every few pixels along the smoothed path, never one on top of another where paths meet or run side by side; the
marked points are round, in a white ring, and a point the level has twice gets one mark. Quest givers (the characters
the game marks with its "!" quest effect: `PortWorldQuestGivers`) get a gold "!" badge over the nearest point, and the
Map screen writes the quest the player is on and its current step (`PortWorldQuest`) under the level's name.
`"terrain"` holds:

| Key | Meaning | Default |
|---|---|---|
| `show` | `true` / `false`: draw it (false: the panel's colour, as before) | `true` |
| `zoom` | detail: pixels of the picture per game unit (0.5-16) | 4 |
| `size` | the picture's longer side at most, in pixels (64-1024): a bigger level gets a lower zoom rather than a bigger picture | 512 |
| `margin` | game units of the level around the map graph's box that are drawn (0-500; at least what `range` shows around an edge node) | 30 |
| `ceiling` | game units above the map's highest point; geometry higher than that is left out (0-1000) | 4 |
| `opacity` | over the panel, 0-1 (on the Map screen too) | 1 |
| `brightness` | the picture's colours times this (0.25-3) | 1 |

`PORT_TERRAIN_PNG=<file>` writes each new picture to a PNG; `PORT_TERRAIN_LOG=1` logs the zones read. Without the game
running, `--selftest` with `PORT_TERRAIN_TEST="village_level -70 -30 54 99 25"` (level, x0 y0 x1 y1, highest point)
and `PORT_TERRAIN_PNG` draws one such picture, to try a look. Each new picture is checked against the map: the log's
`minimap: terrain fits` line says how many nodes and path points have the picture's ground within half a unit of their
height (`tools/mods/minimap/test_mod.py` wants most of them). `PORT_TERRAIN_MARK=1` puts a small magenta cross into
the picture under every node, where the picture's own mapping has it, so a capture shows the minimap's and the Map
screen's marks on top of them.

**Clouds over what the player never goes near.** Beyond a smooth outline around the paths the player walks (`clear`
game units around every path, rounded so it bends like a coastline and its edge wanders a little), and over all the
level does not model, the picture is covered by cumulus clouds seen from above: puffs, big ones deep in and small ones
at the edge (which reach at most `border` over the clear part), lit from the upper left from `color` to `shadow`, with
a soft shadow on the ground. The outline comes from the level's own map graph, so it works on every level with no
setting. The puffs repeat as a tile, so on the Map screen they go on beyond the picture. They are drawn into the
picture once, on its worker thread (about 0.3-0.5 s in the village), so they cost nothing per frame. They need the
terrain picture. `"fog"` holds:

| Key | Meaning | Default |
|---|---|---|
| `show` | `true` / `false`: draw them | `true` |
| `clear` | game units kept clear around every path (2-40), rounded; nothing comes within 0.7 of it | 11 |
| `scale` | the big puffs' size in game units (1-40) | 8 |
| `border` | game units the puffs may reach over the clear part (0-20) | 2.2 |
| `opacity` | over the ground, 0-1 (what is not modelled is always hidden) | 1 |
| `color` | lit, `"#RRGGBB"` | `"#F6F4FA"` |
| `shadow` | in shade, `"#RRGGBB"` | `"#706E91"` |

An unknown key or a value out of range makes the port skip the file, with the line and column in the log. When two
mods have a `minimap.json`, the later one in the load order is used. The player can switch the minimap off and pick
another size or corner under **Settings > Display** (`[minimap]` in `monsterlab.ini`: `show`, `size` = `mod`, `small`,
`medium`, `large`, `corner` = `mod` or a corner); `mod` keeps the mod's own. The file is read again on a hot reload.

### For the port's mod features

Mods are data: the minimap is code of the port (`src/port/port_modmap.cpp`) that a mod switches on and shapes. It is
built from general pieces that another such feature can use too (`include/port/port_modapi.h`):

- **Overlays** (`PortGxAddOverlay`, `port_gx.h`): a function that draws over each finished frame, at its copy to the
  display, after everything the game drew. It gets the game's registers to read and draws with registers of its own,
  so the game's drawing is never changed.
- **2D in the game's screen** (`PortDraw2DBegin`, `PortDraw2DTris`): coloured triangles in the 640 x 480 screen the
  game lays its 2D out in. They go through the same widescreen handling as the game's 2D: narrowed in 16:9, and with
  a UI group (`PortDraw2DGroup`) kept at the side of the wide picture they hug, as the HUD is.
- **Textured 2D** (`PortDraw2DImageBegin`, `PortDraw2DImageTris`): the same, with one RGBA8 GX texture times the
  vertex colour (u, v 0..1).
- **The level from above** (`PortTerrainRequest`, `PortTerrainGet`, `port_modterrain.cpp`): a picture of an area of a
  level's geometry seen from straight above, drawn once on a worker thread from the level's file (the mod tool's mesh
  reader) and kept, as RGBA for the CPU and as a texture at an address of its own that the renderer reads (it is not
  hashed again each frame: it changes only with its `serial`).
- **The world** (`PortWorldGet`): the level's name, whether the player walks its map (`exploring`, and `why` not:
  `conversation`, `challenge`, `paused`, `exploration screen` for battles and menus, `no map node` for the castle),
  the player's position, rotation and heading, and the map node they are at. `PortWorldMap` gives the level's map
  graph from there: each node's id, type, position, challenge and its neighbours through its four exits.
  `PortWorldMapPath` gives the shape of a path out of a node: the points the game walks through in straight lines
  (`PathFollowStep`) from that node to the neighbour, so a path that bends on the level is drawn bent.
  `PortTerrainHeight` gives the top surface's height of the picture at a world point.
- **Clouds** (`PortTerrainAsk::cloud*`, `keep`, `PortTerrainCloud`): the terrain picture can cover all but a smooth
  area around the given path segments (`keep`) with clouds; `PortTerrainCloud` gives their colour at a world point
  beyond the picture.

All of these only read the game's memory, and a run without mods adds no overlay.

What the exporter takes from the scene:

| In Blender | In the game |
|---|---|
| a mesh object, per material | one drawn object (cut into pieces of `--cell` metres, so the game can skip what is not in view) |
| the image of the material's first Image Texture node | its picture: the image's name is the PNG's name |
| Blend Mode other than Opaque | see-through: drawn after the solid things, blended by the picture's alpha |
| material custom property `ml_glow` (0 to 2) | not lit: shown at this brightness (1 is the picture as it is; flames, windows) |
| Point, Spot, Sun and Area lamps, the world's colour | **baked** into the vertex colours, with soft shadows and darker corners |
| lamp custom property `ml_reach` | where that lamp's light ends (metres, default 14) |
| a colour attribute called `Col` | multiplies the baked light (painted dirt) |
| material custom property `ml_diffuse` (above 0) | the level's own moving lights fall on the surface too |

Light is per vertex, as in the game's own levels: a large flat wall needs loop cuts (a vertex every metre or so) to
show a pool of light. A lamp of 200 W shows a surface one metre away as its picture is; brightness goes up to twice
the picture's. Faces are one-sided: their front is the side Blender's normal points to.

**A room of your own** is a mod room ("New rooms and doors") with such a file: pick a base level for its camera
and character, model the room around them, and export with `--hide-scenery`. To find out where things are, run the
game with `--verbose`: it logs where each hotspot of `rooms.json` lands on the screen, so a hotspot moved onto the
base level's character, fire or door tells you their place. The castle's rooms are looked at from one fixed camera
and nobody walks in them, so a room needs no collision and no walkable ground: what the camera sees is the room.
Effects of the base level that are not meshes (a fireplace's flames, candle sparks) stay: build something under them.

**A door that opens**: give the hotspot that leads to the room a `door`:

```json
{"in": "castle_atrium", "pos": [2.05, 5.3, 1.5], "radius": 1.0, "label": "Moon Library", "room": "moon_library",
 "door": {"object": "leaf", "hinge": [1.056, 5.37, 0.25], "angle": -75}}
```

The objects of your model whose name begins with `object` turn about the upright line through `hinge`: a little
while the door is pointed at, by `angle` degrees on the click (negative: towards the camera of the Grand Hall). `build_scenes.py`
prints the hinge of the sample's door when it models it.

`tools/mods/midnight_hall` is the worked example: `blender/build_scenes.py` models the Moon Library and its door from
code and saves `moon_library.blend` and `moon_door.blend`, `room_art.py` draws their pictures, and `build_mod.py`
packs them (`--export` after you changed a `.blend` by hand, `--remodel` to make the `.blend` files again from the
code). The file's layout is in `include/port/port_modmodels.h`. Not yet: models that move by themselves, bones,
more than one picture per surface, and hot reload (a changed `.mlm` is read the next time its level loads).

## Adding I.G.O.R. buttons and screens

A mod can add buttons to I.G.O.R., the handheld menu that MINUS opens. The seven tabs and the power button fill the
top of the device, so a mod's buttons go on its left and right borders, beside the glass, five a side. They are
I.G.O.R.'s own widgets: a button lights up under the pointer and presses like a tab does, the pointer names it as it
names a tab, and the button stays green while its screen is open. A button opens a screen in the place of the page
that is shown. The screen is made of the pages' own banner, title, back arrow, panel and text, so it looks like one
of I.G.O.R.'s pages. The back arrow or B brings back the page you came from, as you left it. A tab works as it
always does, and MINUS closes I.G.O.R.

The buttons are listed in `mods/<mod>/igor.json`:

```json
{
  "buttons": [
    {"id": "notes", "label": "Notes", "icon": "igor/notes.png", "side": "left", "order": 10,
     "screen": {"kind": "text", "title": "Lab notes",
                "lines": ["Each line is a paragraph.", "A long line wraps to the width of the panel."]}},
    {"id": "photo", "label": "Photo", "icon": "igor/photo.png", "side": "right",
     "screen": {"kind": "image", "title": "A photo", "image": "igor/photo_big.png"}}
  ]
}
```

| Key | Meaning |
|---|---|
| `id` | a-z, 0-9 and `_`; one per button in the mod |
| `label` | 1 to 24 characters: the name the pointer shows |
| `icon` | a PNG in the mod's folder (optional): drawn on the button's tile, 44 of its 64 pixels. Its colours are used on the dark tile, and its shape in dark on the light ones |
| `side` | `"left"` (default) or `"right"`: the border it goes on |
| `order` | a number (default 100): lower goes higher in its column. Buttons that do not fit (more than five on a side) are left out, with a line in the log |
| `screen` | what the button opens: `kind`, and whatever that kind reads |

Screens:

| `kind` | Reads | Shows |
|---|---|---|
| `"text"` | `title`, `lines` | the title on the banner and the lines as paragraphs, wrapped to the panel. UP and DOWN scroll a paragraph at a time |
| `"image"` | `title`, `image` | a PNG of the mod's, fitted into the panel with its shape kept (up to 512 pixels a side are kept; a larger one is scaled down) |
| others | anything | a kind the port's code adds. The minimap mod's `"map"` is one. Any other key of `screen` with a string, number or true/false value is handed to it |

`title` defaults to the label. A screen kind the port does not have shows a line that says so. The file is read
when the game starts and again on a hot reload. An error, such as a missing key, a bad `id` or a path outside the
mod's folder, leaves that mod's buttons out and names the line and column in the log. With no `igor.json` in any
enabled mod, or with `--no-mods`, I.G.O.R. is exactly the game's own.

For port code: `PortIgorRegisterKind` (`include/port/port_modigor.h`) adds a kind. Its `open` fills the screen in with
`PortIgorPageText` (paragraphs, one per line of the text) and `PortIgorPagePicture` (RGBA pixels; called again with the
same size, it writes the new pixels into the same texture, which is enough for a picture that changes every frame).
`update` runs each frame while the screen is open, gets the pointer and the buttons, and returns the buttons it used,
which the game then does not see. A and the pointer stay the game's, so they can press the screen's widgets. B always
goes back.

### The map screen

The minimap mod (`tools/mods/minimap`) also puts a **Map** button on I.G.O.R.'s right border. Its screen, of kind
`"map"`, is a larger map of the level the player is in, drawn by the port (`src/port/port_modigor_map.cpp`) from the
same map graph as the minimap: the paths, the challenges (light blue diamonds), people to talk to and places with a
prompt (yellow squares), exits (green diamonds), the landing point (white square), and the player as a red arrow that
points the way they face. The level's name is at the top, a legend and the controls at the bottom.

| Control | Does |
|---|---|
| D-pad | moves the view (no further than keeps its middle over the map) |
| 1 / 2 | zooms out / in (x0.5 to x12) |
| PLUS | centres the view on the player and keeps it there |
| the buttons on the map, top right | point and press A: a move pad (held: keeps moving) with "centre on you" in its middle, zoom in, zoom out, the whole map; the pointer on one names it |
| A held on the map | drags the map along with the pointer |
| B, the back arrow | back to I.G.O.R.'s page |

`screen` keys it reads: `zoom` (start zoom, default 1: all of the map fits), `rotate` (degrees: the level's direction
that is up, from +y towards +x, default 0) and `follow` (true: start centred on the player). Outside a level, or in a
level without a map graph, the screen says so. Under the paths it shows the level from above, the picture the minimap's `terrain` makes
(with its `show` and `opacity`); without it, a grid every 10 game units.

## Load order, switching mods on and off

`monsterlab.ini` keeps the list:

```ini
[mods]
BaseMod = 1
MyMod = 1
OldMod = 0
```

- One line per mod: `1` is on, `0` is off.
- The order of the lines is the load order. When two mods replace the same file, the one **later** in the
  list wins.
- A folder that is not in the list yet is added the next time the game starts: in front of the first mod
  with a higher `priority` in its `mod.ini` (without priorities: at the end), switched on unless its
  `mod.ini` says `enabled = 0`.
- A mod in the list whose folder is gone is skipped.
- Textures follow the same order: when two mods replace the same texture, the later one wins.

## The launcher's Mods page

The launcher (the window before the game, [launcher.md](launcher.md)) lists every mod with its name, version,
author, category icon, tags and description, and what it holds (files, textures, new parts, part models,
data patches, text). There you can:

- switch a mod on or off, and **drag** a mod up or down to change the load order (lower in the list wins);
- search by name, description, author or tag, and show one category only;
- see **conflicts**: two mods that are on and replace the same disc file or the same texture (the warning
  names both and which one wins), more new parts than a save has room for (rows 186-254: the 254-part
  limit, counting the parts `save.modparts` has given out already), and more than 8 part models at once;
- open the mods folder or a mod's own folder, and open a mod in the mod tool (its part model, if it has one).

The list is saved to `monsterlab.ini` when you press Play or close the launcher.

## The Mods page in the game

The settings screen (F1 or Esc in the game's window) has a **Mods** page: a tick box switches a mod on or
off and the arrows move it up or down in the load order. A change is written to `monsterlab.ini` at once
and counts for every file the game opens from then on; a file that is loaded already stays as it is until
the game loads it again (a level change, or a restart for the files read at the start). Textures change
at once.

## Command line

| Option | Effect |
|---|---|
| `--mods DIR` | use `DIR` as the mods folder instead of `mods` next to the exe |
| `--no-mods` | run without mods |
| `--dump-data DIR` | write the game's text table to `DIR\strings.json` and exit (from your own disc) |
| `--dump-textures DIR` | write every texture the game draws with to `DIR` as a PNG named by its name (where known) and hash (the same as *Dump textures* in the settings, for this run) |
| `--modtool-textures [DIR]` | list every texture of the game's files and, with `DIR`, write them there as PNGs ([texture packs in the mod tool](#texture-packs-in-the-mod-tool)) |
| `--modtool-texcheck MOD` | check the pictures of `mods\MOD\textures` against the rules of this page; exit code 1 on an error |
| `--verbose` | lists, at the start, every file each mod replaces and which mod wins where two have the same file |

## Worked example: replace one file

1. Extract your own disc (or just the one file) with Dolphin.
2. Make `mods\MyMod\files\` next to `monsterlab.exe`.
3. Copy the file you changed to the same path under it, e.g. `mods\MyMod\files\catalog.sir`.
4. Start the game with `--verbose`. The log shows

   ```
   [port] mods: 1 on, from ...\mods
   [port] mods: MyMod replaces catalog.sir
   [port] mod: MyMod overrides catalog.sir
   ```

## Worked example: a red sky

1. Export the textures of the main menu from your own disc. This runs without a window to the menu and stops:

   ```
   monsterlab.exe --to-menu --frames 3300 --dump-textures C:\MonsterLabTextures
   ```

2. Find the night sky in `C:\MonsterLabTextures`: `tex_256x256_f14_4962D17B32AB899E.png`.
3. Open it in a paint program, tint it red, and save it as
   `mods\RedSky\textures\sky_4962D17B32AB899E.png` next to `monsterlab.exe` (keep the 16 characters
   before `.png`).
4. Start the game. The sky behind the main menu is red; `--verbose` logs

   ```
   [port] mods: RedSky has 1 texture
   [port] mods: texture 4962D17B32AB899E comes from RedSky (256x256, ...\sky_4962D17B32AB899E.png)
   ```

5. Open the settings screen (F1), page Mods, and untick RedSky: the sky is the game's own again.

## Worked example: rename the menu

1. `monsterlab.exe --dump-data C:\MonsterLabData`, then look up the menu words in `strings.json`: `"1552": "New Game"`.
2. Make `mods\Words\data\strings.json` with just `{"strings": {"1552": "New Monster"}}`.
3. Start the game with `--verbose`: `mods: Words changes 1 string (data/strings.json)`. The main menu says
   "New Monster".

`python tools/mod_test.py` does these steps by itself in a temporary folder (dump, tint one texture red, run,
compare the screenshots; the same by name; dump the text, change menu text, a broken file); it is the test for this feature.

### The same by name

If the dump gave the texture a name (`tex_256x128_f6_MonsterLab_Logo_FF636077E97CEA31.png`), save your
version as `mods\MyMod\textures\MonsterLab_Logo.png` instead. `--verbose` logs
`mods: texture MonsterLab_Logo (FF636077E97CEA31) comes from MyMod by name`. `tools/mod_test.py` checks this too.

## Changing and adding game data: table patches

`mods\<mod name>\patches\*.json` changes the game database (the 42 tables of `global_binary.sir`: parts,
actions, tuning and more) in memory, after the game has loaded it from your disc. A mod holds only its own
entries, never the file, and two mods can add to the same table.

```json
{
  "tables": [
    {"table": 22, "row": 73, "set": {"@0x4A": 2}},
    {"table": 5, "append": true, "copy": 3, "set": {"#1": 40}}
  ],
  "parts": [
    {"id": "head", "copy": 73,
     "set": {"@0x4A": 77},
     "names": ["Black Hole", "Dark Hole", "Deep Hole", "Singularity"],
     "data": {"model": "parts/hole.part"}}
  ]
}
```

- `table` and `row` are numbers from 0. A column in `set` is `"#<column number>"`, `"@<byte offset in the
  row>"` or the column's own name (the tables store a hash of each name). Values are numbers; for a hash
  column a string is hashed as the game does it.
- `append` adds a row that starts as a copy of row `copy`. Appended rows get their numbers from the load
  order, so use them only for things a save does not remember. Parts are refused here: use `parts`.
- Mods apply in load order, every mod's `tables` before any `parts`, so a new part copies the patched row.
  Later changes win.
- An entry with a mistake (unknown column, a value that does not fit) is ignored as a whole; a file that is
  not valid is ignored as a whole. The log says why, with line and column for the file.
- A running game applies a changed patch at once ([hot reload](#hot-reload)).

### Adding a part

Each entry of `parts` is a new row of the part table (table 22, `PartDef` in `include/game/part.h`):

| Key | Meaning |
|---|---|
| `id` | letters, digits, `_` and `-`. The part's permanent key is `<mod folder>:<id>`: do not rename either |
| `copy` | the vanilla part (0-185) it starts from, and what it looks like to a player without the mod |
| `set` | columns to change, as above |
| `names` | up to four names, one per tier; tiers without one keep the copied part's |
| `attacks` | the part's own attacks (below); without them it has the copied part's |
| `data` | anything the port's own code for this part wants; the table patcher only passes it on |

Each entry of `attacks` replaces one of the part's two attacks with a new row of the action table (table 1):

```json
"attacks": [
  {"slot": 1, "copy": 24, "name": "Singularity Beam", "targets": "all", "set": {"@0x0E": 122, "@0x10": 20}},
  {"slot": 2, "copy": 46, "name": "Gravity Pull"}
]
```

`slot` is 1 or 2, `copy` an action of the game (its row, 0-371): the new attack hits the same limbs and plays
the same animations and effects. In `set`, `@0x0E` is the damage, `@0x0C` the defence, `@0x10` the energy cost.
With a `name` the attack also gets its own row of the action type table (table 0) so it can be called that; the
port makes it animate as the copied type. A part only has the animation clips of the attacks its model was made
with: copy an attack the model can play (for the black hole, the template head's: Sea Splatter, Chomp, Gnaw,
spit). An attack without a clip still does its damage, with a warning in the log and no movement; a `.part`
file's own animation (kind 4, above) still moves the part.
`targets` picks the limbs the attack hits instead of the copied attack's: `"all"` (the whole opponent: torso,
head, both arms, legs), or a list of `"head"`, `"torso"`, `"arm 1"`, `"arm 2"`, `"legs"` (or their numbers 0-4).
The damage is shared out over the limbs hit.
`PORT_MODPART_EQUIP=1` (tests) gives every fighter built in a battle the first mod part of the matching slot.

The columns of a part that matter most (`set` of the part): `@0x44`, `@0x42`, `@0x40`, `@0x48` are the strength
of tiers 1 to 4 in percent, which also decides the rank each tier asks for (rank 0 allows 15), `@0x46` the health,
`@0x1C` the discipline (0 mechanical, 1 biological, 2 alchemy). The mod tool's **Edit parts** button edits all
of this, for mod parts and the game's own (**Edit parts**, docs/concepts/mod-tools.md).

A new part is only a definition: this does not give it to the player, or give it a model or an icon. Code
that does asks `include/port/port_modpatch.h` (`PortModPartIndex("Mod:head")`, `PortModPartAt`,
`PortModPartData`).

### Saves and `save.modparts`

A save remembers a part as its row number, in one byte. So a modded part keeps its row for good, and the
save format is unchanged: `save.modparts` in the save folder (next to the save) lists
`row|vanilla row|mod:id`. A new part takes the next free row from 186 on; the line is only ever added, never
changed or removed. Reordering mods, adding mods and removing mods therefore never moves a part.

While a part's mod is off or gone, its row holds the vanilla part it was copied from: the player keeps the
part, it behaves as that vanilla part, it is saved under its own number again, and it is the mod's part
once the mod is back. Keep `save.modparts` with the saves when you move them. Without it a save with modded
parts still loads (unknown rows show as vanilla part 0), but the parts can then be matched to the wrong mod.
There is room for 69 modded parts per save folder (rows 186-254).

### Getting the parts

Nothing in the game hands a modded part out, so the port gives it: once a profile has a monster of its own
(the first one is made in the Lightning Tower, after the Weld-O-Tron), each part of the enabled mods goes into
its inventory once (tier 1, full quality) and a notice at the top of the picture names them ("New part unlocked
from mods: Black Hole Head"). A save that already has a monster gets a new mod's parts when it is loaded.
When the game next saves, `save.modparts` records each part given as `given|<save slot>|<scientist name>|mod:id`,
so a part is never given to that profile twice, also not after it was sold or scrapped. A player who loads or
quits without saving gets the part again. `[modparts] give = 0` in `monsterlab.ini` turns
this off. `PORT_MODPART_GIVE=1` (tests) gives the parts at once, also to a profile without a monster.

Not covered by table patches: level part lists and zones, models and icons (they are not in the game
database), and models and icons. New text lines are possible with `strings.json` (numbers past the game's last string, "Your own text numbers").

## Testing

`monsterlab.exe --selftest` checks the lookup, the load order, `mod.ini`, `rooms.json`, `minimap.json`, a mod's file opened through the
game's own disc functions, and table patches, added parts and `save.modparts` across adding, removing and
reordering mods (no game data needed). `python tools/smoke.py` runs the menu with the sample mod
and fails unless the game took its text, its new part and, with an extracted disc, its file.
`python tools/modtool_roundtrip_test.py` builds every mod of `tools/mods` and checks that the mod tool reads every
byte of every file into fields and writes the same file back (`monsterlab.exe --modtool-roundtrip DIR` does it for
any folder, no game data needed). `python tools/modtool_test.py` (with your disc) also checks a texture pack made of
plain pictures: a `.wide` file that is not wide enough and a name no texture has must be reported.

Do not share files of the game itself: a mod should hold only what you made or changed.
