# Monster Lab for PC: player guide

This is the PC port of Monster Lab (Wii, PAL). It runs the game from your own copy of the disc.

## What you need

- **Your own disc image of Monster Lab** (PAL, code `RM7P4F`), made from a disc you own: an `.iso`, a `.wbfs`
  or a `.rvz` file, or a folder of a disc you extracted. **The package does not include the game and never
  will.** Nothing is copied or changed: the launcher only reads the file.
- Windows and a graphics card with **Direct3D 11**.
- An Xbox-style controller is optional. The keyboard and mouse work fully.

## Starting the game

1. Unzip the package anywhere you like (not in a folder that needs administrator rights).
2. Double-click `monsterlab.exe`. The **launcher** opens first.
3. On the **Play** page press **Choose disc image...** and pick your `.iso`, `.wbfs` or `.rvz` file, or
   **Choose extracted folder...** for a disc you extracted. The disc card shows a verdict. **Play** stays greyed
   out until the disc is usable.
4. Optional: on **Mods** tick the mods you want (see below), and on **Settings** change the picture and sound.
5. Press **Play**. The game starts in its own window.

The launcher saves your choices to `monsterlab.ini` next to the exe when you press Play or close it. To skip
the launcher next time, tick **Skip this launcher next time** on the Play page. To open it again after that,
start the game with `monsterlab.exe --launcher`.

Savestates: with a savestate slot picked on the Play page, the button reads **Play from state** and the game
starts where that slot was saved.

## Mods

Mods change the game without changing your disc. The package has four sample mods in `mods\`:

- **SampleMod** renames "New Game" and paints a new logo. It is an example for modders and starts switched off.
- **BlackHoleHead** adds a black hole head part. Nobody is given it at once: it is given to you once you have
  made your first monster.
- **Midnight Hall** puts one new door in the castle's Grand Hall, which leads to a new room, the Moon Library,
  with things to read (point and press A; the arrow button goes back). It also adds a head, the Wisp Helm. It starts
  switched off: tick it on the Mods page.
- **Minimap** shows a small map in a corner while you walk a level, and adds a **Map** button to I.G.O.R. that opens a
  larger one. Its size and corner are on the Display page of the settings screen. The castle has no map.

To add a mod, copy its folder into `mods\` next to `monsterlab.exe`. On the **Mods** page, switch mods on or
off, drag them to change which one wins when two change the same thing, and use **Open mods folder**. The
[modding guide](docs/modding.md) explains how mods are made.

**The mod tool and the level editor.** The **Tools** page of the launcher opens the mod tool (`ml_modtool.exe`).
It edits a mod's table values, textures, parts and names. Its level editor moves, turns and scales the objects of a
level: open a level file, pick a zone, and use the **Objects** tab.

**Hot reload.** While the game runs, it watches the mods folder. Save a file of a mod (in the mod tool, a paint
program or a build script) and the game reads the mods again half a second later and shows "Mods reloaded". Most
changes show at once; a level file is taken up the next time that level loads. The Mods page of the settings screen
has a **Reload mods** button that does the same. The [modding guide](docs/modding.md#hot-reload) has the table.

## Controls

Keyboard and mouse, with the default bindings. All of them can be changed on the Controls page of the
settings screen (F1 or Esc in the game).

| Game button | Keyboard / mouse | Controller (XInput) |
|---|---|---|
| A: confirm, interact | E, Space, Enter, left mouse button | A |
| B: back, cancel | Q, Backspace, right mouse button | B |
| 1 / 2 | 1 / 2 | none (bind them on the Controls page) |
| + (menu) | Tab or `=` | Start |
| - | M or `-` | Back |
| Move (D-pad / stick) | W A S D or arrow keys | left stick / D-pad |
| Z / C | left Shift / left Ctrl | right / left shoulder |
| Pointer | the mouse | right stick (sideways is not the pointer while it twists the remote) |
| Move the remote with the mouse (hold, then move) | middle mouse button or C | X (hold), then push the right stick |
| Swing the remote in circles | R (hold) | right stick click (hold) |
| Shake the Nunchuk | F (hold) | left stick click (hold) |
| Stroke left and right | G (hold) | right trigger (hold) |
| Thrust the Nunchuk | V (hold) | left trigger (hold) |
| Shake the remote up and down | T (hold) | Y (hold) |
| Tilt the remote (Hyper-Chopper); twist a held piece (Ancient Puzzle, with A or B held) | J / L | right stick left / right |
| Home | Home | |

**Stitch-O-Matic.** While the staple gun is out it has its own controls:

| | Keyboard / mouse | Controller |
|---|---|---|
| Aim | the mouse | right stick |
| Twist the staple | mouse wheel, or hold Q / E or J / L | hold a shoulder button or trigger, left or right |
| Fire | left click | A |

Game keys:

| Key | What |
|---|---|
| F1 or Esc | settings screen (pages: Display, Audio, Controls, Game, Mods, Savestates) |
| F5 | save a savestate to the current slot |
| F8 | load the current slot |
| F6 / F7 | previous / next slot (1 to 10) |
| F12 | take a picture for a bug report (see troubleshooting) |

## Where your files are

Everything is kept next to `monsterlab.exe`, so the folder can be moved as a whole:

| What | Where |
|---|---|
| Your saves (the game's own save) | `save\` (`game.msa` and its banner) |
| Savestates (F5 / F8) | `states\` (`slot1.mlst` and a picture for each slot) |
| Your settings and launcher choices | `monsterlab.ini` |
| Mods | `mods\` |
| The log of the last run | `logs\monsterlab.log` (the run before: `logs\monsterlab.prev.log`) |
| Texture pictures, if you turn dumping on | `dump\textures` |

If that folder cannot be written (for example in Program Files), saves go to `%APPDATA%\MonsterLab\save`
instead. Keep a copy of `save\` before you try a new mod: a save made with modded parts keeps the list in
`save.modparts` next to it, and the two belong together.

Savestates only load into the build that made them, or a later build with the same layout. A state that
does not fit is refused with the reason (for example "Incompatible state (different build)").

## Troubleshooting

**The disc card says the disc is not usable.** Check that the file is a Monster Lab disc of the PAL version
(`RM7P4F`); other games and regions are refused on purpose. A `.wbfs` must be the whole disc in one file (split
`.wbf1` files are not joined), and an `.rvz` must use zstd compression, the Dolphin default. A bzip2 or LZMA `.rvz`
is refused with a message.

**Play is greyed out.** Choose a disc first. The launcher says what is missing in the line above the button.

**The game does not start, or closes at once.** Open **Tools > Open the last log** in the launcher (or
open `logs\monsterlab.log`). The last lines say what went wrong. A mod can be the cause: take it out of
`mods\` (or untick it on the Mods page) and try again.

**A mod does not change anything.** Check that it is ticked on the Mods page and that it is in `mods\` as a
folder with its files inside (not a zip). Start the game with the log open: a file a mod replaces is noted there.

**Two mods conflict.** The Mods page shows a warning and the name of the mod that wins. Drag the one you want
to win lower in the list.

**Picture or speed problems.** The Settings page has a frame rate cap, a render scale and graphics options.
To report a picture problem, press F12 in the game: it writes a folder of pictures in `captures\`. Send that
folder with your log.

**Reporting a problem.** Send the log (`logs\monsterlab.log`), the version (the file `VERSION.txt` in the
package) and what you did before the problem. Do not send your disc image or the game's own files.

## Legal

The package holds no part of the game. You need your own copy of the disc. The package's licenses for the
third-party code are in `licenses\`.
