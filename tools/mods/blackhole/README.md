# Black hole head (mod)

A new head part for the PC port: a black hole as films draw it. A black ball; a thin, tilted, glowing disc of
streaky amber gas around it that crosses in front of the ball; the disc's light bent over the top of the ball
and under it (a wide arc and a thinner one, which always face the camera); a thin bright photon ring at the
ball's edge. Under it, on the neck, the only machine part: a small projector with an amber lens and a faint
beam up to the hole. No bolts, no lab parts on the hole itself. Disc, arcs, ring and beam glow (they are added
to the picture, not lit) and the gas turns.

```
python tools/mods/blackhole/build_mod.py       # the whole mod        -> build/pc/mods/BlackHoleHead
```

Needs `numpy` and `Pillow`. Nothing of the game is read and nothing of the game is in the mod: pictures,
model and draw commands are made by these scripts. Copy `BlackHoleHead` into the `mods` folder next to
`monsterlab.exe` (a build's own folder is `build/pc/mods`). The part then exists in the game ("Black Hole",
four tiers), but **nobody is given one yet**: see "Owning it".

| File | What |
|---|---|
| `icon.png` | the part's own icon (512x512, transparent); the build scales it to 64 and 256. Without it one is drawn |
| `make_beam.py` | run by `build_mod.py`: the Singularity Beam (the first attack's effect, the user's design): its mesh, its 256x256 picture and its timing |
| `make_assets.py` | run by `build_mod.py`; draws from code: the 256x256 colour and gloss sheets, the 64x64 and 256x256 part icons, the model (core, projector, disc, halo) as `.obj` and `.json` |
| `build_mod.py` | the one command: runs `make_assets.py` into a temporary folder and writes `parts/p_hd_sha077.part` (the format is in its header), `icons/` and `patches/head.json` |
| `sirlib.py` | small reader for the game's `.sir` containers, for looking at a template |

The model is placed and sized for the template's skeleton in `build_mod.py` (`SCALE`, `OFFSET`, `to_bone`: the
skull bone's up is +Z and its front +Y; the bone its vertices follow); the disc reaches from 1.35 to 3 core radii, the arc over the top to 1.9.

## How it gets into the game

The port's side is `src/port/port_mod_parts.cpp` (see also `docs/modding.md`, "Adding a part"):

- **Definition.** `patches/head.json` (written by `build_mod.py`) adds the part `BlackHoleHead:head` with a
  table patch (docs/modding.md): a copy of the row of a plain head of the player's disc, the "template"
  `p_hd_sha002` (row 73), with model number 77 and the four names, an early head's strength and health (tier 1 is open from rank 0; `STATS` in `build_mod.py`) and two
  attacks of its own, "Singularity Beam" (a Sea Splatter) and "Gravity Pull" (a Chomp): attacks the template head has animations for.
  The mod tool's part editor changes these in the patch; `build_mod.py` then keeps the edited file
  (`--reset-patch` writes it again). Its row (186 or later) is kept per save
  folder in `save.modparts`.
- **Model.** The level's part list (level header `+0x44`, entries `{users, name hash, object, zone}`, two per
  part: one per fighter) gets two entries for `p_hd_sha077_geoA` that name the template's zones (23 and 24 of
  `shared_parts.sir`). While the black hole is the part in use in such a zone, the port writes the mod's
  vertex arrays, draw commands and the two CMPR sheets over the template's in memory and sets the zone's name
  hash to the new key's (the game finds the list entry to release by that hash). When the template itself is
  in use again, the bytes are put back.
- **Names.** Four new text ids behind the game's string table; `TextIdFromHash` asks the port for keys it
  does not know.
- **Owning it.** The port gives it to the player once their first monster is made, with a notice
  (docs/modding.md, "Getting the parts"; `[modparts] give = 0` turns it off). With `PORT_MODPART_GIVE=1` (tests)
  a game gets it at once, also without a monster.

What the model keeps of the template: its skeleton and animations, its material (lit, environment map, rim
light) for the core and the projector, the matrix commands of its display list.

## The glow

The template has one material, and it is lit. So the port draws the glowing groups itself
(`port_mod_parts.cpp`, "draws of light"): the `.part` file names the range of the display list their draw
commands lie in (a block of kind 2 per light: disc with beam, and halo). When the game runs the list, those
draws are taken out of the stream and kept with a copy of the graphics registers; when the scene is complete
(just before the game copies the frame buffer, which it does once per scene pass) they are drawn with that copy
changed to: one stage, sheet x vertex colour x 2, added to the picture, no lights, no fog, both sides, depth
tested but not written. Drawn last, the glow is in front of what is behind it and hidden by what is in front,
whatever the order of the monster's parts. The game draws a model twice per scene; the second time the light
draws are dropped.

- **Brightness** is a colour per vertex (the disc is brighter on the side that turns towards the viewer, the
  arcs fade towards the disc). The template's one colour stays colour 0, for the lit groups.
- **Spin**: the sheet scrolls along u through a post-transform matrix (`scroll`, turns per second).
- **Billboard** (disc and halo): their vertices are offsets around the core's centre, x right, y up on the
  screen and z towards the eye. The port gives them a matrix that keeps the bone's place and size and faces the
  eye. So the hole shows every camera the same side: the disc seen from 14 degrees above its plane, its left
  end up by 13 degrees, the wide arc over it. A disc fixed to the head was tried first: the fight's cameras look
  up at the head, and it showed as a wide flat ring with nothing of the film look.
- **Checked**: with a quarter turn more scroll the same frame differs only in the streaks of disc and halo.

## Checked in the game

Headless, from a savestate of the playthrough's first battle, with the mod on:

- the row is added (`part p_hd_sha077 is row 186`), the two list entries are added in the village and again in
  the arena level; with `PORT_MODPART_GIVE=1` the inventory gets the part (6 parts instead of 5);
- with `PORT_MODPART_SHOW=1` (a test switch: the new model is drawn wherever the template is in use) the
  monster that wears the template head in that fight shows the black hole: black core, photon ring, the arcs, the tilted disc across it, glowing and
  turning, and the fight goes on through the tutorial to the first attack choice (frame 10400) without a crash.

Not checked: putting the part on a monster in the lab (the playthrough does not get that far with a head
choice), so the path "the game claims the new list entry" is exercised only up to the list and the inventory;
the name in the parts list on screen; a save and load with the part.

The template, `p_hd_sha002`, is the head of a monster of the first battle, so template and mod do meet in one
game: that is what the put-back of the template's bytes is for.

## Found on the way

- A part's zone is read from disc only when another zone took its place in memory (one address per limb and
  fighter): putting on the same part again does not read it again. So the port checks every frame which of
  the two (template or mod) a zone must show, not only at the read.
- 186 is fixed in two places: `PART_DEFS` in `src/game/battle_core.cpp` (stepping to the next part of
  the same limb: it never reaches row 186) and `PartDefEnumName` (a name per row, with a fallback for
  other rows). A save stores a part's row in one byte (0xFF = none), so row 186 fits. Without the mod the
  row of a saved black hole shows as the template head (`save.modparts`).

## Singularity Beam

The head's first attack plays the Sea Splatter's animation (the template has no beam clip: the game's own Optical
Beam is meshes of its head's model moved by that head's animation). The beam is drawn by the port on top, from the
`.part` file's block of kind 3 (`make_beam.py` makes it, `build_mod.py` writes it):

| frames (60/s) | what |
|---|---|
| 0-12 | wind-up: the disc and halo scroll from 0.04 to 0.15 turns/s, eased in |
| 12-16 | the beam grows out of the core's centre to the opponent |
| 16-60 | fire: the impact (an implosion vortex and a shockwave ring, facing the camera) shows on the opponent |
| 60-75 | recover: the beam fades out and the scroll eases back to 0.04 |

The beam starts at the core's centre and its +z is turned at the middle of the opponent and stretched to reach them
(their parts' draws in the scene tell the port where they are), so it hits wherever the animation turns the head.
The dark core is drawn solid; sheath, ribbons, vortex and shockwave are added to the picture as the head's own light.
The timeline does not depend on the exchange: the effect ends at frame 75 whatever the animation does.

Checked in the first battle (every fighter given the head with `PORT_MODPART_EQUIP=1`, the playthrough's input):
the effect starts when the player picks Singularity Beam, ends cleanly 75 frames later, and the game keeps 59 fps
(16.7 ms a frame during the effect, as before it).

## What is left

- **Icon.** The two icon pictures are made, but the game still shows its placeholder: the icon is a section
  of `shared_texture.sir` found through the catalog, and the port cannot add a section yet. The lab book asks for
  `ui/msa_parts/p_hd_sha077`; the port answers a name the catalog does not have with the placeholder.
- **Map model.** No low-detail entry (`_lr`): on the exploration map the game falls back to head 001 and logs
  "The part list is missing a part it should have".
- **Description text** and a place in the shop or as a reward: it is only given to the inventory.

## Editing it in the mod tool

Build the mod, open `ml_modtool.exe`, pick **BlackHoleHead** in the top bar and go to **Mod files** (`Ctrl+5`):

| File | What the tool shows and edits |
|---|---|
| `parts/p_hd_sha077.part` | the header (model key, template model hash, template zones and size); the vertex arrays the model's display list names, decoded through the address fixes (positions and normals in the skull bone's space, colours, texture coordinates, fixed point scaled); the display lists, command by command, with the vertex format words split into named fields; the colour and gloss sheets as pictures (export to PNG, replace from a PNG of the same size); the address fixes; each draw of light (its draw range, billboard flag, picture, matrix, centre, axis, scroll per second); and the Singularity Beam |
| ... the Singularity Beam (block of kind 3) | its timeline as a bar to drag (wind-up, the beam growing, the impact, fire, recover; frames at 60 per second), the head lights' scroll, origin and length; its groups (solid or light, billboard, impact, scroll, centre), strips, every vertex (position, colour, texture coordinates) and its 256x256 picture |
| `patches/head.json` | the part's row: columns by name (model number, strength per tier, health), its names, its two attacks (slot, copied row, name, damage, energy cost), description |
| `icons/*.png` | the part's icons: shown, exported, replaced |

**Show in 3D** opens the part over its template in the Files workspace (its model, lights and effect; it reloads
when the file is saved). **Save** writes back only what changed: a file saved unchanged is the same file, byte for
byte (`python tools/modtool_roundtrip_test.py blackhole`). `build_mod.py` writes the `.part` from the scripts again,
so copy a `.part` you changed in the tool somewhere safe before you rebuild; a changed `patches/head.json` is kept.
