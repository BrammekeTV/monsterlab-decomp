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
| **Settings** | graphics (resolution, aspect, frame rate cap, render scale, anti-aliasing, texture filtering, lighting and shadows), audio and controls: the settings screen's own pages (F1 in the game), the same code |
| **Tools** | open the mod tool on your disc, texture dumping and its folder, the game's log, and the game, saves, savestates and mods folders and `monsterlab.ini` |

What you choose is saved to `monsterlab.ini` when you press Play, and also when you close the launcher.

With no usable disc chosen yet (a first start), the Play page opens with a **Welcome** card that says what to do
in three steps, and the disc button is the green one. The Mods page with no mods explains what a mod is and
has **Make a mod**, which opens the mod tool on its Start page.

Every button has a tooltip (rest the mouse on it); the tooltip also names the button's key.

## Keys

| Key | What |
|---|---|
| `Ctrl+1` ... `Ctrl+4` | Play, Mods, Settings, Tools |
| `Enter` | Play (when a disc is chosen and no text box has the keyboard) |
| `F5` | check the disc, the savestates and the mods folder again |
| `Ctrl+F` | the Mods page, typing in its search box |
| `Ctrl+M` | open the mod tool |

The look (colours, fonts, icons) is shared with the mod tool and the settings screen: [ui-style.md](ui-style.md).

## The log

A game started from the launcher has no console to read, so its log goes to `logs\monsterlab.log` next to the
exe; the run before is kept as `logs\monsterlab.prev.log`. Tools > Logs opens them. Runs with options (the
tests, `--no-launcher`) keep writing to the console as before.

**Play** in the side bar is always there; it is greyed out until a usable disc is chosen. With a savestate
slot picked it reads "Play from state" and the game starts right where that slot was saved (like F8 in the
game; a state only loads into the build that saved it, other slots are greyed out with the reason).

## When it shows

| Start | Launcher |
|---|---|
| `monsterlab.exe` (no options) | shown, unless `[launcher] skip = 1` in `monsterlab.ini` |
| `monsterlab.exe --launcher` | always shown (also with `skip = 1`) |
| `monsterlab.exe --no-launcher` | not shown: the game starts at once |
| any other options (`--frames`, `--window`, `--load-state`, `--to-menu`, the tests...) | never shown |
| `ml_modtool.exe`, `--modtool`, `--selftest` | never shown |

A player's start (no options, or only `--launcher` / `--no-launcher`, also with `skip = 1`) plays in a window
without the test runs' frame and time limits, and a savestate loaded with F8 later keeps it that way.
Quitting the launcher (Quit, or the window's close box) ends the program without starting the game.

```ini
[launcher]
; 1: start the game at once when monsterlab.exe is started without options
skip = 0
```

## Pictures for tests and docs

`--launcher-shot FILE [--launcher-tab game|mods|settings|tools|all]` draws the launcher headless into a PNG
and exits (no window is opened). `python tools/ui_shots.py` draws every page of the launcher and of the mod tool
this way and checks the pictures. With `all`, every page is written as `FILE_<page>.png`. Use it with
`MONSTERLAB_DATA` or `--iso` so the disc card shows a verdict, and `--no-ini` to leave your own
`monsterlab.ini` out:

```
build\pc\monsterlab.exe --no-ini --iso D:\Games\MonsterLab.iso --launcher-shot %TEMP%\launcher.png --launcher-tab all
```
