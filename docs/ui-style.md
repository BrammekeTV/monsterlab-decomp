# The look of the port's own windows

The launcher, the first-run disc screen, the mod tool and the settings screen (F1 in the game) share one look.
It lives in `include/port/port_theme.h` and `src/port/port_theme.cpp`; use it for anything new instead of
`ImGui::StyleColorsDark()` or colours of your own. Nothing in it is game art: the title, the backdrop and every
icon are drawn in code with lines and shapes.

The idea is the game's place, not its pictures: a dark laboratory at night. Near-black blue-green panels, squared
lab paper fading out behind the pages, one chemical green for what to press, copper for what needs a look, a
violet spark for the things that happen "live".

## Colours

| Name | Use |
|---|---|
| `kBg`, `kSide`, `kPanel`, `kPanel2`, `kBorder` | the window; side, top and status bars; cards and panes; hovered rows and popups; lines |
| `kText`, `kDim` | text; help text, labels, what is switched off |
| `kGreen`, `kGreenD` | the accent: the main button of a screen, what is selected or on, section headings |
| `kCopper` | warnings, a changed value, unsaved changes |
| `kRed` | errors, something missing |
| `kViolet` | the spark: hot reload, savestates, status messages |
| `kBlue` | levels |

One green button per screen at most (`GreenButton`): Play, Test in game, Create the mod. Everything else is a
plain button, with an icon in front when it helps (`IconButton`).

## Fonts

`ThFonts(size)` loads Segoe UI, Segoe UI Bold and Consolas from Windows (the built-in font if they are missing).
`ThBold()` for titles and headings, `ThMono()` for bytes and offsets, the regular one for everything else.
Sizes: 17 for text, 19-20 for a card's title, 28 for a page's title.

## Shapes

`ThApply(true)` is the launcher's roomy padding, `ThApply(false)` the mod tool's tighter one; `ThColours()` sets
only the colours (the settings screen sizes itself with the game's window). Cards and panes have rounded
corners and a one pixel border; nothing has a drop shadow.

## Icons

`DrawIcon(dl, ICON_..., centre, size, colour)` draws one of the icons of `ThIconId`: pages (game, mods, settings,
tools, home, file), mod categories (parts, textures, levels, gameplay, audio, UI, text, fixes, tool, other) and
actions (check, warning, folder, play, save, undo, plus, box, bolt, help, search...). To add one, add a case to
`DrawIcon` with coordinates in -1..1; keep to lines of the same weight and simple filled shapes.

`DrawLogo` is the title (the flask with its spark, MONSTER LAB and a small subtitle); `DrawFlask` the flask alone.

## Building blocks

| Function | What |
|---|---|
| `BeginCard` / `EndCard` | a panel with an icon and a title line |
| `Heading` | a section heading inside a pane |
| `Tip(text, keys)` | the tooltip of the item before it, wrapped, with its shortcut as a key cap. Every button gets one |
| `EmptyState(icon, title, text)` | help where a list or view has nothing in it yet: what goes here, what to press |
| `Pill`, `KeyCap` | a small label; a key in a line of text |
| `ThBackdrop` | the squared paper behind a page |

## Words

Short sentences in plain words, as in the rest of the docs. A button says what it does ("Package as a zip"), a
tooltip says what happens next and names the key. An error says what could not be done and what to do about it.
A status message that starts with "Cannot" or holds "could not" is shown in copper.

## Checking

`python tools/ui_shots.py` draws every screen of the launcher and the mod tool headless (no window) into PNGs in
`%TEMP%\monsterlab_ui_shots`, with the sample mod, and fails when one is missing, blank or without the accent
colour. Look at the pictures after a change. They show content of your own disc: never commit them.
