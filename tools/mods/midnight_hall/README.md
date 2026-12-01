# Midnight Hall (mod)

The second sample mod: a new door in the castle's Grand Hall that leads to a new room, the **Moon Library**, with
things to read in it and a way back. It also adds a head, the Wisp Helm. The Grand Hall itself stays as the disc
has it: the extra door is the only change there. No code of its own.

```
python tools/mods/midnight_hall/build_mod.py      # the whole mod -> build/pc/mods/MidnightHall
python tools/mods/midnight_hall/test_rooms.py     # the door, the room, its notes and the way back, headless
python tools/mods/midnight_hall/test_mod.py       # it loads, and an edit of its files reaches the running game
```

It starts **switched off**: tick it on the Mods page of the launcher or of the settings screen.

Needs `numpy` and `Pillow`. Nothing of the game is read and nothing of the game is in the mod: every picture is
drawn by `art.py`, and the level files only say where in the player's own level data the changes go (with the
disc's position there, so that they are left out on a disc where they do not fit).

## Try it

Switch the mod on and play until you reach the Grand Hall (right after joining). Point at the new pink door between
the green and the pink one: the tooltip says **Moon Library**. Press A. In the room, point at the Night Keeper, the
blueprints, the telescope and the journal and press A to read (A again turns the page). The arrow button at the
bottom left goes back to the hall.

| What you see | How it is made | Where |
|---|---|---|
| One more door in the Grand Hall | level editor, **Copy** of a door, moved and turned | `levels/castle_atrium.sir.json` |
| The door can be clicked and leads to the room | a hotspot with `"room"` | `rooms.json` |
| The Moon Library: the Arcanium under its own name and title | a room with `"base": "castle_library"` | `rooms.json` |
| Floating crates and moonlight | the room's own level file, **Copy** and **Lights** | `levels/moon_library.json` |
| Night sky, drapes, carpets, blueprints | the room's own pictures | `art.py` -> `rooms/moon_library/textures/` |
| Four things to read | hotspots with `"note"` | `rooms.json` |
| A new head, the Wisp Helm, with its attacks Midnight Wail and Ectoplasm | part editor: a table patch | `patches/head.json` |
| ... its glowing skin and its icon | a `.part` file with two texture blocks; PNG icons | `build_mod.py`, `art.py` |

The real Arcanium of the story is not touched: the room's file, pictures and title apply only while you are in the
Moon Library. How rooms and doors are made: [docs/modding.md](../../../docs/modding.md), "New rooms and doors".

## Changing it

The files in `build/pc/mods/MidnightHall` are ordinary mod files. `build_mod.py` keeps a level file, `rooms.json` or
patch you have changed (`--reset-level`, `--reset-patch` write the repository's again). A running game takes up
`rooms.json`, the patch and the pictures at once, and a level file the next time that level is loaded. To keep a
change in the repository, copy the file back to `tools/mods/midnight_hall/`.

## The part

The Wisp Helm is a copy of the row of the "Taped Head" (`p_hd_sha016`, row 77) with model number 78, so it keeps
that head's model, animations and material; its two attacks are copies of that head's own, so they animate. The
port gives it to the player once their first monster is made (docs/modding.md, "Getting the parts"). It uses
another template than the black hole head, so both mods work together.
