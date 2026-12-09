# Minimap (mod)

A small map in a corner of the screen while you walk a level: the level itself seen from above, the paths you walk
along with the D-pad, the places on them and you as an arrow that points the way you face. Programmer art: a gold
frame, light blue paths, coloured points, a red arrow over the port's top-down picture of the level.

```
python tools/mods/minimap/build_mod.py      # -> build/pc/mods/Minimap   (--out MODS_DIR for another mods folder)
```

Needs only Python. The mod is three text files and one icon this script draws, and holds nothing of the game. The port draws
the map itself, every frame, from the level's own map graph (`src/port/port_modmap.cpp`), over a picture of the level
from above that it draws once per level from the level's own file (`src/port/port_modterrain.cpp`); the mod switches
it on and says how it looks.

| File | What |
|---|---|
| `minimap.json` | the minimap: look, size, corner, view, per-level settings (format below). Copied into the mod as it is |
| `igor.json` | the **Map** button on I.G.O.R.'s right border and its screen (below). Copied into the mod as it is |
| `build_mod.py` | writes `mod.ini`, `igor.json`, the button's icon `igor/map.png` and `minimap.json` into the mods folder, after checking the file as the port does; a `minimap.json` the mod tool changed there is kept (`--reset` writes this one again) |

## What it shows, and when

- **Paths**: the links between the level's map nodes (the points the player stops at and turns at), as dotted
  trails: smoothed, a dot every few pixels, never two on top of each other.
- **Points**: round marks in a white ring: a challenge (a minigame projector: light blue), a stop (a person to talk to
  or a place with a prompt: yellow), an exit (green), the landing point (white, in a dark ring).
- **Quests**: a gold badge with a "!" over the point where someone has a quest for you (the characters the game
  itself marks as quest givers, with the "!" over their head, while you have no quest taken). The I.G.O.R. Map
  screen also shows the quest you are on and what to do now, under the level's name.
- **You**: a red arrow with a black outline, pointing the way your monster faces.

Shown while you walk a level's map: the village and the towns, the swamp and the other levels. Hidden in battles,
challenges (minigames), conversations, the pause menu, menus and cutscenes, and while a level loads; it fades in and
out over eight frames. The castle has no map graph (its rooms are pointed at, not walked), so nothing is shown there.

In 16:9 it stays in its corner of the wide picture, as the game's HUD does with *Keep the HUD at the sides*
(`[display] ui_edges`); with the 2D layer centred or stretched it follows that choice too. In 4:3 it sits in the
corner of the picture.

The player's own settings: **Settings > Display** (F1 in the game, or the launcher): *Show a mod's minimap*, its size
(the mod's, small, medium, large) and corner (the mod's or one of the four); `[minimap]` in `monsterlab.ini`.

## The Map screen in I.G.O.R.

The mod also puts a **Map** button (a folded map) on the right border of I.G.O.R., the menu MINUS opens. It opens a
larger map of the level you are in, in I.G.O.R.'s own panel: the same paths and points as the minimap, you as the red
arrow, the level's name at the top and a legend at the bottom. The D-pad moves the view, 1 and 2 zoom out and in,
PLUS centres it on you; the buttons on the map (top right: move, centre on you, zoom in and out, the whole map) do
the same with the pointer and A, and A held on the map drags it. B or the back arrow go back to I.G.O.R.'s page. The port draws it
(`src/port/port_modigor_map.cpp`, the `"map"` kind of [I.G.O.R. screen](../../../docs/modding.md#adding-igor-buttons-and-screens)).
In `igor.json` the screen can have `zoom` (start zoom), `rotate` (degrees, which way of the level is up) and
`follow` (true: start centred on you).

## minimap.json

One JSON object. Every key but `format` may be left out (the default is then used). An unknown key or a value out of
range makes the port skip the file; the log names the line and column (`mods: Minimap: ...: line 3, column 12: ...`).

| Key | Type | Range | Default | Meaning |
|---|---|---|---|---|
| `format` | number | `1` | (required) | the version of this format |
| `name`, `comment` | string | | | free text, not used |
| `corner` | string | `top-left`, `top-right`, `bottom-left`, `bottom-right` | `top-right` | where the map sits |
| `size` | number | 64-200 | 120 | the square's side, in pixels of the game's 640 x 480 screen (at 1080p one is 2.25 pixels) |
| `margin` | number | 0-60 | 14 | distance from the screen's edges, same pixels |
| `view` | string | `follow`, `fit` | `follow` | `follow`: you stay in the middle; `fit`: the whole map of the level |
| `range` | number | 2-500 | 24 | `follow`: game units from the middle of the map to its edge (bigger: more of the level) |
| `rotate` | number | -360-360 | 0 | degrees: the level's direction that is up on the map, from +y towards +x (0: +y up) |
| `turn` | bool | | `false` | the map turns so that you always face up |
| `opacity` | number | 0-1 | 1 | of all of it |
| `path_width` | number | 0.5-8 | 2 | the paths' width |
| `node_size` | number | 0-12 | 3 | the points' size; 0 hides them |
| `player_size` | number | 2-24 | 7 | the arrow's length |
| `border_width` | number | 0-8 | 1.5 | the frame; 0: none |
| `colors` | object | | | `"#RRGGBB"` or `"#RRGGBBAA"` (AA: 00 clear, FF solid) for each of `panel`, `border`, `path`, `node`, `challenge`, `stop`, `exit`, `landing`, `player`, `outline` |
| `levels` | object | | | per level file name (`village_level`, `swamp_level`, ...): an object with `hide` (bool), `range`, `rotate` (as above) |
| `terrain` | object | | | the level seen from above under the paths (below) |

### `terrain`: the level from above

Under the paths the minimap shows the level itself: the port draws the level's geometry from straight above with an
orthographic camera into a picture, once when the level is entered (and again when the map graph's area changes),
on a worker thread from the level's own file, and keeps it. The minimap shows the part around you, turning with the
map; I.G.O.R.'s Map screen shows all of it under its paths. Geometry more than `ceiling` above the map's highest
point is left out, so high roofs and tree tops do not hide the paths (unless nothing is under them). It is lit as the
game lights the level (its baked vertex light), and water is blended over what lies under it. The picture and the paths share one world ->
map mapping, and the paths are drawn through the points the game walks between two nodes, so they bend where the
walk bends and lie on the ground the picture shows. Every key may be left out.

| Key | Type | Range | Default | Meaning |
|---|---|---|---|---|
| `show` | bool | | `true` | draw it (`false`: the panel colour, as before) |
| `zoom` | number | 0.5-16 | 4 | detail: pixels of the picture per game unit |
| `size` | number | 64-1024 | 512 | the picture's longer side at most, in pixels (a big level gets a lower zoom instead) |
| `margin` | number | 0-500 | 30 | game units of the level drawn around the map graph's box (at least what `range` shows) |
| `ceiling` | number | 0-1000 | 4 | game units above the map's highest point; higher geometry is left out |
| `opacity` | number | 0-1 | 1 | over the panel colour (the Map screen uses it too) |
| `brightness` | number | 0.25-3 | 1 | the picture's colours times this |

`PORT_TERRAIN_PNG=<file>` writes the picture to a PNG when it is made (`PORT_TERRAIN_LOG=1`: the zones read). To try a
look without playing: `PORT_TERRAIN_TEST="village_level -70 -30 54 99 25" PORT_TERRAIN_PNG=t.png monsterlab.exe --selftest`
(the level, the area x0 y0 x1 y1 and the map's highest point). The picture shows the game: do not commit it. The log's
`minimap: terrain fits` line says how well a new picture lines up with the map (nodes and path points whose height
the picture's ground matches); `PORT_TERRAIN_MARK=1` draws a magenta cross into the picture under every node, to see
the map's marks land on them.

### `fog`: clouds over what you never go near

Beyond a smooth outline around the paths (`clear` game units around each, rounded), and over all the level does not
model, cumulus clouds seen from above cover the picture: big puffs deep in, small ones at the edge, lit from the upper
left, with a soft shadow on the ground. The outline comes from the level's map graph, so every level gets one. They are
drawn into the picture once and cost nothing per frame; on I.G.O.R.'s Map screen they go on beyond the picture. They
need `terrain`. Every key may be left out.

| Key | Type | Range | Default | Meaning |
|---|---|---|---|---|
| `show` | bool | | `true` | draw them |
| `clear` | number | 2-40 | 11 | game units kept clear around every path (nothing of the clouds comes within 0.7 of it) |
| `scale` | number | 1-40 | 8 | the big puffs' size in game units |
| `border` | number | 0-20 | 2.2 | game units puffs may reach over the clear part |
| `opacity` | number | 0-1 | 1 | over the ground (what is not modelled is always hidden) |
| `color` | string | | `"#F6F4FA"` | lit |
| `shadow` | string | | `"#706E91"` | in shade |

Sizes and widths are in pixels of the 640 x 480 screen. The level names are the level files' names without `.sir`;
`PORT_MINIMAP_LOG=1` logs the level the player is in and why the map is shown or hidden.

This mod's file:

```json
{
  "format": 1,
  "corner": "top-right", "size": 120, "margin": 14,
  "view": "follow", "range": 22, "rotate": 0, "turn": false, "opacity": 0.92,
  "path_width": 2.0, "node_size": 2.5, "player_size": 7, "border_width": 1.5,
  "colors": {"panel": "#141A26C0", "border": "#E8C66A", "path": "#93AEC4", "node": "#93AEC4",
             "challenge": "#5AD2FF", "stop": "#FFD94A", "exit": "#7CFF7C", "landing": "#FFFFFF",
             "player": "#FF5A3C", "outline": "#000000"},
  "levels": {"village_level": {"range": 22}, "swamp_level": {"range": 26}}
}
```

For an editor: the checks of `build_mod.py` (`check()`) are the port's (`PortMapParse` in `src/port/port_modmap.cpp`),
and the port reads the file again on a hot reload, so a change is seen in a running game at once.

## How it gets into the game

`docs/modding.md`, "A minimap", has the player's side and "For the port's mod features" the pieces of the port the
map is made of: an overlay drawn over each finished frame (`PortGxAddOverlay`), 2D drawing in the game's screen that
takes part in the HUD's widescreen edge snapping (`PortDraw2D`), and the world as the player is in it (`PortWorldGet`,
`PortWorldMap`: the level, whether the player walks its map, where they are and face, the map graph). They only read
the game's memory; a run without this mod draws nothing more.

Its cost: `monsterlab.exe --bench village --mods FOLDER` with a folder holding only this mod (compare with `--bench
village`).
