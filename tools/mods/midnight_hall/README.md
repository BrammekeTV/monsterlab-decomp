# Midnight Hall (mod)

The second sample mod: it shows what the mod tools do without any code of its own. The castle's Grand Hall, which
the player reaches right after joining, after midnight.

```
python tools/mods/midnight_hall/build_mod.py      # the whole mod -> build/pc/mods/MidnightHall
python tools/mods/midnight_hall/test_mod.py       # it loads, and an edit of its files reaches the running game
```

It starts **switched off**, because it changes a room of the story: tick it on the Mods page of the launcher or of the
settings screen.

Needs `numpy` and `Pillow`. Nothing of the game is read and nothing of the game is in the mod: every picture is
drawn by `art.py`, and the level file only says where in the player's own level data the changes go (with the
disc's position there, so that it is left out on a disc where it does not fit).

| What you see | How it is made | Where |
|---|---|---|
| The pink door is gone: a glowing portal | level editor, **Remove** | `levels/castle_atrium.sir.json`, `"remove"` |
| Two doors float at the balcony | level editor, **Copy**, with move, turn and scale | the same file, `"add"` |
| The Dat-O-Saver hovers, turned; two doors hang crooked | level editor, **Places** (positions and rotations) | `"points"` |
| Ghost-green and violet light on the doors and characters | level editor, **Lights** (all 35) | `"lights"` |
| A violet night with full moons in the windows, three new portraits, a new tapestry | texture replacement by name | `art.py` -> `textures/` |
| A new head, the Wisp Helm, with its attacks Midnight Wail and Ectoplasm | part editor: a table patch | `patches/head.json` |
| ... its glowing skin and its icon | a `.part` file with two texture blocks; PNG icons | `build_mod.py`, `art.py` |

The hall's walls are lit in advance (in their pictures and vertices), so the lights tint only what the game lights
as it draws: doors, characters, props.

## Changing it

The files in `build/pc/mods/MidnightHall` are ordinary mod files: open `streams/castle_atrium.sir` in
`ml_modtool.exe` (zone 1 has the lights, places and doors) or the part in **Edit parts**, and save. `build_mod.py`
keeps a level file or patch you have changed (`--reset-level`, `--reset-patch` write the repository's again). A
running game takes up the patch and the pictures at once and the level file the next time the hall is loaded.
To keep a level change in the repository, copy the level file back to `tools/mods/midnight_hall/levels/`.

## The part

The Wisp Helm is a copy of the row of the "Taped Head" (`p_hd_sha016`, row 77) with model number 78, so it keeps
that head's model, animations and material; its two attacks are copies of that head's own, so they animate. The
port gives it to the player once their first monster is made (docs/modding.md, "Getting the parts"). It uses
another template than the black hole head, so both mods work together.
