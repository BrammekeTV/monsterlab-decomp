# The launcher

`monsterlab.exe` started without options (a double-click) opens the **launcher** first: a window where you
check your game disc, choose mods and settings, and press **Play**. Your choices go into `monsterlab.ini`
next to the exe, and the game then starts in the same process.

Code: `src/port/port_launcher.cpp`. It draws with Dear ImGui in a window of its own
(`PortGuiWindowRun` in `src/port/port_picker.cpp`, shared with the first-run disc screen). The title, the
icons and the backdrop are drawn in code: no game art is in the repository or in the launcher.

## Pages

| Page | What |
|---|---|
| **Play** | the game disc (disc image or extracted folder, checked like the first-run screen does), when you last saved, starting from one of your savestate slots (with its picture), and "Skip this launcher next time" |
| **Mods** | every mod with its category icon, tags and description; switch on or off, drag to reorder, search and filter by category; conflict warnings (same file or texture, the 254-part limit); open the mods folder, a mod's folder, or a mod in the mod tool. See [modding.md](modding.md#the-launchers-mods-page) |

**Play** in the side bar is always there; it is greyed out until a usable disc is chosen. With a savestate
slot picked it reads "Play from state" and the game starts right where that slot was saved (like F8 in the
game; a state only loads into the build that saved it, other slots are greyed out with the reason).

## When it shows

| Start | Launcher |
|---|---|
| `monsterlab.exe` (no options) | shown, unless `[launcher] skip = 1` in `monsterlab.ini` |
| `monsterlab.exe --launcher` | always shown (also with `skip = 1`) |
| `monsterlab.exe --no-launcher` | never shown: the game starts at once |
| any other options (`--frames`, `--window`, `--load-state`, `--to-menu`, the tests...) | never shown |
| `ml_modtool.exe`, `--modtool`, `--selftest` | never shown |

Quitting the launcher (Quit, or the window's close box) ends the program without starting the game.

```ini
[launcher]
; 1: start the game at once when monsterlab.exe is started without options
skip = 0
```

## Pictures for tests and docs

`--launcher-shot FILE [--launcher-tab game|mods|settings|tools|all]` draws the launcher headless into a PNG
and exits (no window is opened). With `all`, every page is written as `FILE_<page>.png`. Use it with
`MONSTERLAB_DATA` or `--iso` so the disc card shows a verdict, and `--no-ini` to leave your own
`monsterlab.ini` out:

```
build\pc\monsterlab.exe --no-ini --iso D:\Games\MonsterLab.iso --launcher-shot %TEMP%\launcher.png --launcher-tab all
```
