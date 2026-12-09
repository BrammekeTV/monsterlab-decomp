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
| `blackhole.json` | **the mod's data**: the part's names, values and attacks, and each attack's effect timeline and animation ("The mod's data" below). Edit this, not the scripts |
| `icon.png` | the part's own icon (512x512, transparent); the build scales it to 64 and 256. Without it one is drawn |
| `make_beam.py` | run by `build_mod.py`: the Singularity Beam (the first attack's effect, the user's design): its mesh and its 256x256 picture (its timing and animation are in `blackhole.json`) |
| `make_assets.py` | run by `build_mod.py`; draws from code: the 256x256 colour and gloss sheets, the 64x64 and 256x256 part icons, the model (core, projector, disc, halo) as `.obj` and `.json` |
| `build_mod.py` | the one command: runs `make_assets.py` into a temporary folder and writes `parts/p_hd_sha077.part` (the format is in its header), `icons/` and `patches/head.json` |
| `sirlib.py` | small reader for the game's `.sir` containers, for looking at a template |

The model is placed and sized for the template's skeleton in `build_mod.py` (`SCALE`, `OFFSET`, `to_bone`: the
skull bone's up is +Z and its front +Y; the bone its vertices follow); the disc reaches from 1.35 to 3 core radii, the arc over the top to 1.9.

## How it gets into the game

The port's side is `src/port/port_mod_parts.cpp` (see also `docs/modding.md`, "Adding a part"):

- **Definition.** `patches/head.json` (written by `build_mod.py`) adds the part `BlackHoleHead:head` with a
  table patch (docs/modding.md): a copy of the row of a plain head of the player's disc, the "template"
  `p_hd_sha002` (row 73), with model number 77 and the four names, an early head's strength and health (tier 1 is open from rank 0; `stats` in `blackhole.json`) and two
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

The head's first attack is its own row of the action table ("Singularity Beam", 122 damage, 20 energy,
`"targets": "all"`: it hits torso, head, both arms and legs, the damage shared out). The game times it as a Sea
Splatter (the template has no beam clip: the game's own Optical Beam is meshes of its head's model moved by that
head's animation). On top of that the port plays two blocks of the `.part` file, both locked to the frame the game
deals the damage:

- **its animation** (kind 4, `attack_effects[0].animation` in `blackhole.json`): the skull coils up and back over the wind-up, is thrown forward as
  the beam fires, shakes while it holds, and eases back. Bone 2 of the head's skeleton is the skull (bone 1 the
  neck; +Z is up, +Y the front).
- **its effect** (kind 3: `make_beam.py` makes the mesh and picture, `blackhole.json` has the timeline,
  `build_mod.py` writes it) and **the effect's animation** (kind 5, `attack_effects[0].groups` and `.screen`):
  each of its 17 groups has its own frames, fades, size, spin and pulse, and four are particles. Counted from the
  effect's start, which is set so the impact (frame 62) lands on the game's:

| frames (60/s) | what |
|---|---|
| 0-56 | charge: a glow swells in the core, a thin lensing ring contracts round it, sparks spiral in; the head's disc and halo scroll up to 0.32 turns/s |
| 54-62 | release: a flash at the head, the beam grows from the core to the opponent |
| 56-148 | the beam: a black thread drawn over a white-hot rim, an amber fire sheath and a violet halo, fire ribbons twisting round it, sparks racing along it |
| 60-104 | impact: a flash, a shockwave and a burst of sparks on the opponent, a small screen flash and a shake (62-96) |
| 62-150 | a vortex swirls over the opponent inside an accretion ring, pulling sparks in |
| 126-150 | wind-down: the vortex winds into a point and goes out, the beam fades, the scroll eases back |

The beam starts at the core's centre and is turned at the opponent's chest (the box round their parts' draws in
the scene) and stretched to reach it, so it hits wherever the animation turns the head. The groups on the opponent
are scaled to cover them, but kept below about a sixth of their distance from the camera. The black thread is
drawn solid after the light (`"solid_over_light"`); everything else is added to the picture.

The picture (256x256, `make_beam.py`): columns 0-64 sheath, 64-96 ribbons, 96-104 rim, 104-112 core, 112-128 halo
(each wraps along the beam and scrolls); sprites swirl (128,0, 128 wide), glow (128,128), ring (192,128), spark
(128,192) and shock (192,192), 64 wide. Colours come from two ramps, `HOT` (ember to white) and `VIOLET`.

Checked as a player: the head equipped from the inventory (no `PORT_MODPART_EQUIP`), Singularity Beam picked in
the patrol battle after the first lab visit, in 16:9 and 4:3. The log says "impact in 94 frames, 5 of the
opponent's parts hit", the beam lands as the opponent reels, and the battle runs to its results screen with the
beam picked every round. Paced, the frames of the attack take the same time as the rest of the fight.

## The mod's data

`blackhole.json` holds everything about the part that is a choice rather than a model: what the game calls it,
how strong it is, its attacks, and how the Singularity Beam is timed and moves the head. `build_mod.py` reads it
(through `make_beam.DATA`) and writes `patches/head.json` and the `.part` file's blocks of kind 3, 4 and 5 from it.
Frames are at 60 per second throughout.

```
{
  "format": "blackhole-mod 1: ...",          the version of this layout
  "part": {                                  -> patches/head.json, "parts"[0] (docs/modding.md, "Adding a part")
    "id": "head",                               the patch's id: the part is "BlackHoleHead:head"
    "key": "p_hd_sha077",                       the model key (must match build_mod.KEY)
    "names": [4 strings],                       tiers 1 to 4
    "description": string,                      passed on as the part's data
    "stats": {"@0x44", "@0x42", "@0x40", "@0x48": strength of tiers 1-4 in percent, "@0x46": health},
    "attacks": [                                docs/modding.md, the attacks of "Adding a part"
      {"slot": 1 or 2, "copy": action row 0-371, "name": string,
       "targets": "all" or a list of limbs (optional),
       "set": {"@0x0E": damage, "@0x0C": defence, "@0x10": energy cost}}
    ]
  },
  "attack_effects": [                        -> the .part file: one entry per attack with an effect drawn by the port
    {
      "slot": 1 or 2,                           the attack (as in part.attacks)
      "name": string,                           for people; not written
      "timeline": {                             kind 3's timeline, frames from the effect's start (none going back)
        "windup_end": 12,                         the head's light has sped up
        "grow": [12, 16],                         the beam grows from the core to the opponent
        "impact": 16,                             the vortex and shockwave show; the port puts this frame on the
                                                  game's impact (when the damage is dealt)
        "fire_end": 60,                           the beam starts to fade
        "recover_end": 75                         the effect is gone
      },
      "head_light_scroll": [u, v],              the scroll (turns per second) the head's disc and halo reach at
                                                windup_end, eased there from their own and back over the recover
      "solid_over_light": true,                 kind 5's flag 1: the solid groups are drawn after the light
      "groups": {                               kind 5: one entry per group of the effect, by its name in make_beam.py
        "beam_rim": {
          "anchor": "beam",                       "beam", "core" (the effect's start) or "opponent"
          "show": [56, 148], "fade": [3, 30],     frames it is drawn; frames to fade in and out
          "scale": [1.3, 0.5],                    size at the start and end of show
          "spin": 0.5,                            turns per second (optional)
          "pulse": [9, 0.25],                     brightness wave: per second, depth (optional)
          "bright": 1.2,                          factor on its colours (optional, 1)
          "particles": {                          optional: draw the group's quad this many times
            "count": 48, "motion": "along the beam",   or "spiral in", "burst out"
            "life": 16, "radius": [0.02, 0.12], "size": [0.06, 0.03], "turns": 1.0, "seed": 23},
          "note": string}                         for people
      },
      "screen": {                               kind 5's head
        "shake": {"frames": [62, 96], "strength": 0.012, "per_second": 20},
        "flash": {"frames": [rise, peak, end], "colour": [r, g, b]}   added over the picture; keep it near 0.1
      },
      "animation": {                            kind 4
        "flags": 1,                               1: the limb keeps the pose it had when the attack started, so only
                                                  these keys move it; 0: the keys add to the game's clip
        "blend": 8,                               frames to blend in at the first key and out at the last
        "tracks": [                               at most 64 bones and 4096 keys in all
          {"bone": 2,                               the bone's number in the limb's skeleton; for this template
                                                    0 root, 1 neck, 2 skull (the black hole follows it), 3 none
           "keys": [                                in frame order
             {"frame": -96,                         0 is the impact (the same moment as timeline.impact)
              "turn": [x, y, z],                    degrees about the bone's own axes, in that order
              "move": [x, y, z],                    along the bone's own axes, the head's units (+Z up, +Y front)
              "note": string}                       optional, for people
           ]}
        ]
      }
    }
  ]
}
```

Between keys the port eases (smoothstep); before the first key and after the last the limb is as the game has
it. The beam's mesh and picture are made in code by `make_beam.py` (only slot 1 has one); its groups' flags and
scrolls come with the mesh. The port scales the impact up to cover the opponent, whatever its size here.
`python build_mod.py --data other.json` builds from another copy of the data (for trying values).
`build_mod.py` checks that keys and timeline are in order; moving the data out of the scripts left the built
`.part` and `head.json` byte for byte the same.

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
