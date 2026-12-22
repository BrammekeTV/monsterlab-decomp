# PC port: runtime, globals and platform layer

Roadmap step 5, first part: the Windows build links into a real executable and runs the game's
own `main()` as far as the decompiled code reaches. This note says how the exe gets the
original's globals and data, how code that is not decompiled yet is handled, and what the
platform layer implements.

Code: `include/port/port.h`, `src/port/port_runtime.cpp` (memory, traps, scheduler, self-test),
`port_os.cpp` (OS, MEM), `port_sdk.cpp` (DVD, VI, the libraries that do nothing yet),
`port_msl.cpp`. Generator: `tools/port_link.py`. Local build: `python tools/build_pc.py`.

## Running it

```
python tools/build_pc.py                       # compile, generate, link build/pc/monsterlab.exe
build\pc\monsterlab.exe --selftest             # no game data needed (CI runs this)
build\pc\monsterlab.exe                        # the launcher (docs/launcher.md), then the game
```

| Option | |
|---|---|
| `--data <dir>` or `MONSTERLAB_DATA` | extracted disc (`sys/main.dol`, `files/`); default: `orig/RM7P4F` in the current folder or above the exe |
| `--frames N` | stop after N presented frames (default 300) |
| `--fast-forward N` | run the first N frames unpaced (virtual clock, below), then continue in real time from the same game time. Nothing is presented and the sound device is not fed meanwhile; frames are still rendered |
| `--fast` | never pace: the whole run on the virtual clock (headless tests) |
| `--to-menu` | `--fast-forward 3200` plus `--press A@2600-2610`: unpaced through the splash screens and the title to the main menu, then real time. No frame or time limit unless `--frames` / `--seconds` is given. Try `--window --to-menu` |
| `--seconds N` | stop after N seconds and say where the main thread is (default 60) |
| `--keep-going` | a missing function returns 0 instead of stopping, and a semaphore nobody signals is passed after 0.5 s: a survey of what the boot path still needs. After the first one the run is no longer what the game does. |
| `--verbose` | log every skipped static initialiser and every SDK stub call |
| `--window` | open a window and draw into it |
| `--gpu` | draw on the graphics card without a window too (also `PORT_GPU=1`). Headless runs otherwise use the software rasteriser (WARP), so many test runs at once cannot make the display driver reset; `--bench` and `--perf-log` always use the card |
| `--wav FILE` | write everything the audio mixer produces to a WAV file (32 kHz stereo); works headless |
| `--no-audio` | never open the sound device (it is only opened with `--window`) |
| `--no-movies` | do not play the Bink cutscenes (the game skips them, as it does when a movie cannot be opened) |
| `--draw-every N` | draw only every Nth frame (whole frames; 0: none, 1: all, the default). The game does not read the pictures, so it runs the same: for headless tests, where software drawing is most of the time. Screenshots and the pictures in a savestate are those of the last drawn frame |
| `--screenshot FILE` | write the last picture shown as a PNG when the run stops (works without `--window`) |
| `--shot-at F,F,...` | also write `FILE_<F>.png` (from `--screenshot FILE`) at each of these frames, up to 64: one headless run gives a whole sequence |
| `--stats` | start with the stats overlay on (top-right; F3 turns it on and off in the window): frames per second, frame time split into game, render and wait, draw calls, GX vertices, frame-buffer copies, textures, audio voices, output size |
| `--screenshot-stats` | draw the stats overlay into the `--screenshot` picture too (it is left out otherwise) |
| `--capture-at N` | take the F12 capture at game frame N (headless tests; needs `--screenshot FILE` or `--window` so the renderer runs). `--capture-at FROM-TO/N` takes one every N frames from FROM to TO |
| F12 (in the window) | **capture** for picture problems that show on one machine: into `captures/` next to the exe, with a timestamped name: `capture_<stamp>_movie.png` (the decoded frame of the movie on show, BT.601 studio range, before any upload or draw), `_efb.png` (the frame buffer at the render resolution), `_picture.png` (the output picture), `_backbuffer.png` (the window's back buffer as presented, with the overlay) and `_settings.txt` (every setting, the window's client size, window size, DPI and monitor). Send the folder when reporting a rendering problem. Never commit captures (`captures/` is in `.gitignore`). `port_capture.cpp` |
| `PORT_NO_MOVIE_TARGET=1` (environment) | draw Bink movie frames straight into the frame buffer instead of through their own 640x480 target (to compare: at some output sizes thin vertical lines appear there, where a pixel centre lies on a block edge of the movie's tiling undo) |
| `--settings [display\|audio\|controls\|game\|mods]` | open the settings screen at the start (F1 or Esc opens and closes it in the window); with `--screenshot-stats` it is drawn into the screenshot |
| `--vsync`, `--fullscreen` | vertical sync; borderless fullscreen (both also in the settings screen) |
| `--no-ini` | do not read `monsterlab.ini` (next to the exe: display, audio and the key bindings, written by the settings screen; the command line wins over it) |
| `--iso FILE` | the game data is your own Monster Lab disc image (.iso, .wbfs or .rvz, RM7P4F), read as it is: nothing is extracted. A .wbfs is read through its block map (first disc only; split .wbf1 files are not joined). A .rvz (zstd, the Dolphin default; bzip2/LZMA are refused with a message) is read group by group: partition data is stored decrypted there, so no AES is used; RVZ-packed junk (disc padding) reads as zeros. Reading tested on synthetic images only. `--data` and `MONSTERLAB_DATA` take an image too. Another game or region is refused with a message |
| `--picker-screenshot FILE` | draw the first-run "choose your disc" screen into a PNG and stop (tests; with `--iso FILE` it shows the verdict for that file) |
| `--launcher` / `--no-launcher` | show the launcher ([docs/launcher.md](launcher.md)) even with `[launcher] skip = 1` / start the game at once. Without options the launcher opens first |
| `--launcher-shot FILE` | draw the launcher into a PNG and stop; `--launcher-tab game\|mods\|settings\|tools\|all` picks the page (`all`: `FILE_<page>.png` each) |
| `--dump-data DIR` | write the game's text table to `DIR\strings.json` and exit; mods change it with `data/strings.json` (`docs/modding.md`); the output is game data, keep it out of the repository |
| `--dump-textures DIR` | write every texture the game draws with to `DIR` as `tex_<w>x<h>_f<format>_<hash>.png`, for texture mods (`docs/modding.md`); the output is game data, keep it out of the repository |
| `--mods DIR`, `--no-mods` | use another mods folder than `mods` next to the exe; run without mods. With `--verbose` every file each mod replaces is listed (see `docs/modding.md`) |
| `--res WxH` | output size (default 1920x1080) |
| `--aspect 4:3\|16:9` | picture shape and the console's widescreen setting (default 16:9) |
| `--stretch-ui` | 16:9: stretch the 2D layer over the whole width, as the console does |
| `--ui-centred` | 16:9: narrow all of the 2D layer about the middle (no HUD kept at the sides) |
| `--no-wide-3d` | 16:9: stretch the 3D views the game makes 4:3 (castle, main menu, conversations) as the console does, instead of widening them |
| `--peek ADDR[:WORDS]` | print four words (or WORDS, up to 1024) of memory at a hex address when the run stops or crashes: Wii memory, or a game thread's stack (the crash report gives `esp`). Up to 16 |
| `--watch ADDR` | report every write of the game's threads to four bytes of Wii memory (hex address): writer, new value, stack |
| `--press BUTTON@FRAME[-FRAME]` | hold a Wii Remote button (a name from the binding table: `A`, `B`, `PLUS`, `STICK_UP`, `SWING`...) during those frames; a press without an end lasts 6 frames; `A@FROM-TO/N` is a 6-frame press every N frames in that range. For headless tests; can be given up to 2048 times |
| `--accel R\|N:X,Y[,Z]@FROM[-TO][/PERIOD[xLEN]]` | the remote's (`R`) or the Nunchuk's (`N`) accelerometer reads X,Y g (and Z, the remote's long axis: the tilt that steers the Hyper-Chopper; `TILT_LEFT` / `TILT_RIGHT`, keys J and L, give 0.5 g; while A or B is held they also turn the KPAD horizon, 1.5 rad/s, which twists the held piece in Ancient Puzzle) during those frames (at rest it reads gravity, 0,-1); with `/PERIOD` only the first LEN frames (default 6) of every PERIOD; a later entry wins. Strokes for the motion challenges' recognizers in headless tests; up to 512 (`port_input.cpp`) |
| `--input-file FILE` | `--press`, `--accel`, `--pointer` and `--pointer-path` from a file, one a line without the dashes (`press A@2400`, `pointer 960,540@3000`, `pointer-path FILE`; `#` lines skipped): for lists too long for Windows' command line |
| `--pointer X,Y@FRAME` | from that frame the pointer is at output pixel X,Y; a new entry also takes it back from the d-pad / arrow-key stepping, as a mouse move does |
| `--pointer-path FILE` | a pointer that moves: each line of the file is `FRAME X Y` (pixels of a 1920x1080 picture, `#` lines skipped); between two lines the pointer goes in a straight line, and from the file's first frame to its last it replaces `--pointer`. Repeatable (`port_input.cpp`) |
| `--save-state FILE@FRAME`, `--load-state FILE` | savestates (`docs/savestates.md`): write the whole running game at the end of that frame (repeatable); start from a state instead of booting. A state loads into the exe that wrote it and into later builds with the same layout; `--check-state FILE` says whether this exe loads one, `--state-strict` takes only its own |
| `--show-texture N` | development aid: when the boot stops, draw texture N of `global_binary.sir` through the engine's draw path instead of ending (see "GX: the renderer") |

Debugging aids: `--peek ADDR[:WORDS]` (up to 16) prints memory at the stop (unpaced runs repeat exactly, so the addresses of one run hold in the next);
`PORT_HEAP_CHECK=1` in the environment checks the heap's block list before every allocation and free
and stops at the first damaged block header, naming the block in front of it (then `--watch` on
that header's address finds the writer);
`PORT_SCRIPT_TRACE=1` in the environment logs every call the script engine makes to a registered
script function, by name; `PORT_HOOK_TRACE=1` logs every call the hook-script interpreter (`ScriptHook_Run`, the quest, conversation and map scripts of
the levels) makes, with its arguments and the result, and every integer compare and result-register jump with its two operands
(`GetGameProgressMarker() = 800`, then `op 6 (800, 600)`: what a script tested and which way it went); `PORT_HOOK_DUMP=start-end`
(hex addresses of a script program, taken from the pcs of that trace) lists the program's words from the start as instructions
(call with the function's name, jumps with their target; a program ends at a 0xFF word, so start the next run after it; words
that are data tables, such as a conversation's states, show up as odd instructions);
`PORT_STATE_LOG=1` prints a line whenever the game mode, the session state, the world's
load fields, the zone queue or the combat part zones change (what a "Loading" screen that stays is waiting
for), and while the player explores a map, the node they stand on (id, type, usable exits, challenge);
`PORT_GFX_TRACE=1` logs draws and copies; `PORT_SOUND_LOG=1` logs every sound request (`PlaySound` by
group hash, `PlaySoundAt` by sound object, voice records as `record`) with the frame, whether it was found, the sample
name and zone, and the audio slot it started or why it did not (`port_sound_log.cpp`); add `PORT_AUDIO_TRACE=1` to see
the mixer's voice starts after each one.

The run ends with a boot summary: what was reached and when, disc files opened, SDK calls that
do nothing yet, and the stop reason. Exit codes: 0 frame limit or the game asked to exit,
2 no game data, 3 missing function, 4 crash, 5 time limit, 6 `OSFatal`.

CI builds the `monsterlab` CMake target (Release) and runs `--selftest`.

## Status

What boots today, with the retail PAL disc:

1. `main.dol` data sections loaded at their original addresses and byte-swapped.
2. The original's static initialisers (`.ctors`): those that are decompiled run, the rest are
   skipped and counted.
3. `SysInit`: `OSInit`, `SCInit`, `DVDInit`, the MEM1 OS heap and the MEM2 expanded heap,
   WPAD/KPAD/AI/AX init (stubs).
4. The engine heap (`HeapInit`, `Heap_Alloc`: Doug Lea's malloc) takes the MEM2 block and
   serves every allocation.
5. `GameMain`: `EngineStartup` (core and input init) and `GameInit` run to the end.
6. `EngineInit` -> `RendInit`, all of it: `VideoInit` picks the TV mode (EURGB60, 640x480 at
   60 Hz: the PC layer answers "60 Hz on, progressive off"), allocates the two frame buffers
   and the GX FIFO and starts VI and GX; the render thread starts and runs the first display
   list (its draw-done interrupt arrives); the 13 render targets ("hdrRed", "hdrGreen", ...)
   are allocated from the engine heap.
7. The rest of `EngineInit`: `SgInit`, the two built-in font textures (palette conversion and
   GX tiling), the first `RendBeginFrame`, and the layer set-up of `SetRenderEnabled`.
8. `GameStart`: the subsystem set-up (`Engine_BootSetup`), whose audio part runs on stubs. The disc
   queue opens **`catalog.sir`**, reads it to `0x90400000`, and the file layer converts it
   (6,394 sections in 59 files); the loader then opens all 59 `.sir` files.
9. `global_binary.sir`: header (4 KB) and image (1.1 MB to `0x90400000`) are read through
   `SirLoad` and converted in place (5,615 pointers, the game database, input table, textures,
   strings and actions).
10. Script system set-up (`fn_8010F794`): signatures and all script functions registered.
11. `UiInit`, the rest of `GameStart` (save system on the PC save folder, language, string
    table) and `HomeButtonInit` (the SDK's HOME-menu library is stubbed).
12. The frame loop: `EngineFrame`, the UI update, `LoadingScreenTick` with `RendClear`.
13. The main loop runs: the game presents frames (mode 2, the front end) and its boot script
    calls `LoadLevel`. There is no controller: `KPADRead` gives no samples and `WPADProbe`
    answers "no controller".
14. The level load (`GameSession_Start`) crashes on the effect tables of `global_binary.sir` (header
    slots 0x82C-0x840), which are still big-endian (`docs/loader.md`). That is the first stop
    today. The frames up to it are black: nothing is in the scene yet.

Drawing works apart from that: with `--show-texture N` the run goes on from the stop and draws
a texture of `global_binary.sir` with the engine's own frame functions (`RendBeginFrame`, its
array draw, the post-processing chain, `RendEndFrame`), through the display lists, the render
thread, the command interpreter and Direct3D, to the window or a PNG.

The link report (`port_link.txt`, uploaded by CI) lists the stubs and the globals.

## 1. Globals and initialised data

### The Wii address space is mapped at its original addresses

The runtime reserves `0x80000000`-`0x817FFFFF` (MEM1) and `0x90000000`-`0x93FFFFFF` (MEM2) with
`VirtualAlloc` before any other code runs. A 32-bit Windows process can use these addresses when
the exe is linked `/LARGEADDRESSAWARE` and runs on 64-bit Windows. Everything else follows from
this one decision:

- **A global the sources do not define is its original address.** `tools/port_link.py` writes
  an absolute symbol for it into `port_gen.obj` (`gGame` = `0x803B53A0`). No storage is
  declared and no table is needed at run time.
- **Access by raw address works** (`*(u32*)0x805FBBC0`), and so do the pointers stored inside
  the data: a vtable pointer in `.data` still points at the vtable.
- **The heaps hand out Wii addresses.** The arenas are the same ranges as on the console, so
  code that tests a pointer against `0x80000000`, or stores one in a 4-byte slot, behaves the
  same.
- **`.sir` images load where they were built for.** `GameStart` reads `global_binary.sir` to
  `0x90400000`; its internal pointers are valid as they are (byte-swapped), without relocation.

Two names for one address (`gSaveSystem` in one file, `gSaveSystem` in another), or C linkage
in one file and C++ in another, resolve to the same place.

The cost: the exe is 32-bit, has a fixed base (`/FIXED /BASE:0x2B000000`) and needs 64-bit
Windows. That is no new limit: the decompiled code already needs 4-byte pointers. The 64-bit
build (roadmap step 6) replaces this scheme together with the raw offsets.

### Where the data comes from

No game data is in the repository or in the exe. At start-up the runtime reads the data sections
of the user's own `main.dol` (`.rodata`, `.data`, `.sdata`, `.sdata2`, `.ctors`) to their
addresses. `.bss` and `.sbss` are the zero-filled pages `VirtualAlloc` returns.

### Byte order

`main.dol` is big-endian. Each symbol's bytes are swapped by its layout; the table
(`gPortData`) is generated by `port_link.py` from, in this order:

1. `config/RM7P4F/port_data.txt` (optional overrides): `<name|0xADDR> <widths>`, the field
   widths in bytes, repeated over the symbol. `lbl_803A1234 4 4 2 2 1x4` is
   `{u32, u32, u16, u16, u8[4]}[]`.
2. The `data:` hint decomp-toolkit put in `symbols.txt` (`float`, `double`, `4byte`, `2byte`,
   `byte`, `string`): 6,900 symbols.
3. The type the sources declare the symbol with, when it is `u16`, `u32`, `f32`, a pointer or
   `f64`. A `u8`/`char` declaration is ignored: the decompiled code declares every untyped
   struct as a byte array.
4. Otherwise "auto", decided at load time from the user's data: printable text stays as it is;
   anything else that is 4-byte aligned is taken as 32-bit words (pointers, ints and floats,
   which is what CodeWarrior's data mostly is).

**Known gap.** Rule 4 is a guess. A struct that mixes `u16` or `u8` fields with words and has no
hint is swapped wrongly until it gets an entry in `port_data.txt`. About 1,300 symbols are
"auto"; most are vtables, jump tables and pointer tables, where the guess is right.

### Globals the sources define themselves

A global defined in a `.cpp` with its address (`u8 gQuitRequested; ORIG(0x805FB758)`) is
**moved to that address** at link time: `port_link.py` rewrites the symbol in the object file
into an absolute one. The storage the compiler reserved stays behind unused. So every global has
one copy, however code reaches it: by its name, as `gQuitRequested` from another file, or through
an address inside a larger object (a draft read the render thread's semaphore as
`lbl_8040D4C0`, which lies inside `sRend`). Its initial value is the one in `main.dol`, and its
size is the original's whatever the definition says.

This replaced three kinds of bug that each stopped the boot once: a second copy under another
name, a definition without the original's initial value, and a definition smaller than the
original object.

Two cases are not moved, and `port_link.txt` lists them:

- **`static` definitions.** Another file that uses the same address gets the original address
  and there are two copies ("Split globals", must stay 0). Fix: make the definition non-static.
- **A value in the sources for a global the original keeps in `.bss`.** Moving it would lose
  the value, so it keeps its own storage ("Not moved, because the sources give them a value").
  0 today.

Without game data (CI's self-test) the moved globals are zero-filled memory; nothing there runs
game code.

## 2. Functions

`port_gen.obj` has one table entry per function of the original executable (12,587: address,
size, name, and the PC implementation if one is linked: 6,900 today).

- **Calls by name** link normally.
- **Calls through an original address** (vtables and callback tables in `main.dol` data, a
  function pointer stored by a static initialiser) land in the original code range
  `0x80004000`-`0x80345AE0`. The runtime fills it at start-up: at the address of every function
  with a PC implementation, a 5-byte jump to it; everywhere else `ud2`. No pointer in the data is
  patched, so nothing is misread as a pointer. A function too short for the jump (548 of them, most
  one PowerPC instruction: 4 bytes) gets a 2-byte short jump back to five free bytes in the dead part
  of a function before it, where the 5-byte jump goes. Before, a call to one trapped and the
  exception handler sent it on: about 150 exceptions a frame in the village (`Stub_801B62D4`,
  `RenderObjectModel_SetTransform`, the body updates `Thunk_CharacterBase_Update` / `Thunk_AiCharacter_Update`), about 3 ms of a 23 ms frame. The trap
  is still there for any that finds no room (`--verbose` logs how many got the short jump).
- **Functions that are not decompiled yet** (and SDK functions without a PC implementation) get
  a generated stub, `mov eax, <original address>; jmp eax`, which lands on a `ud2`. The
  exception handler looks the address up and reports name, address, size, region and the caller,
  then stops:

  ```
  [port] missing function: SgPass1_InitDefaults (0x8017A618, 1440 bytes, game code)
  [port]   called from PassStateRecords_Create+0x51
  ```

  Stubs are never written by hand. They are weak (`/alternatename`): when the function is
  decompiled, or the C runtime has it (`memcpy`, `strlen`), the real one wins and the stub is
  gone.
- A name the sources use that is not in `symbols.txt` (`HudInit`, `gFrameBudget`) is resolved
  from the address comment on its declaration (`// 0x8012B3A4`, `ORIG(...)`), or from the
  address in the name (`lbl_803C73EC`). If the function at that address is decompiled under
  another name, the old name is aliased to it.
- A function decompiled as `static` has no symbol: it cannot be reached through its original
  address. The report lists these; it matters only for functions that data points at.

One difference from the console: a function pointer taken in PC code is a PC address, the same
function reached through `main.dol` data is its original address. Code that *compares* function
pointers from both sources would see them differ. None has been found.

Crashes are reported the same way (exception, address, registers, call stack). Names come from
the linker's map file beside the exe (`monsterlab.map`), which includes static functions.

### Start-up order

| When | What |
|---|---|
| Before all C++ static initialisers (`init_seg(compiler)`) | map the address space, load and swap `main.dol`, fill the code range, install the handler; `--selftest` runs here and exits |
| After all of them (`.CRT$XCY`), before `main` | start the OS layer, then run the original's static initialisers from `.ctors` |
| `main` (the game's, `sys_main.cpp`, unchanged) | `SysInit`, `GameMain` |

The original's start-up code does the same between loading the executable and calling `main`.
It cannot wait for `OSInit`: static initialisers allocate memory, and the game's `operator new`
calls `SysInit` itself when the heaps do not exist yet.

A static initialiser that is not decompiled is skipped (`.ctors` has 300 entries; 37 run and
262 are skipped). The globals it would set stay zero. These are
missing game functions like any other, but nothing calls them by name, so they never show up in
the link report: the boot summary counts them and `--verbose` lists them.

## 3. Platform layer

An SDK function is defined in `src/port/` under the name the game code calls it by, with the
callers' parameter list: on PC that is the ABI. `fn_8024F1E8` is `DVDOpen`; the definition says
so in a comment. When an SDK function is renamed with `tools/rename.py`, the definition in
`src/port/` is renamed with it.

| Library | State |
|---|---|
| OS arenas, `OSInitAlloc` / `OSCreateHeap`, MEM expanded heap and allocators, MSL `malloc` | implemented: one block list per heap, inside the heap's own memory |
| OS time (`OSGetTime`, `OSGetTick`) | implemented at the console's timer rate |
| OS threads, semaphores, alarms | implemented on Windows threads under one lock (below) |
| `OSReport`, `OSFatal`, restart / menu / shutdown | console output; the last three end the run |
| DVD (`DVDOpen`, `DVDClose`, `DVDReadAsync`, drive status) | implemented on `<data>/files/`; the completion callback arrives from the interrupt thread |
| VI | retrace callbacks at the rate of the mode `VIConfigure` got (50 Hz for PAL, else 60), `VIWaitForRetrace`; a frame is counted at `VISetNextFrameBuffer` + `VIFlush` (the first one is `VideoInit` showing the empty frame buffer) |
| AX, MIX, AXART (`port_audio.cpp`) | implemented: 64 AX voices (DSP-ADPCM, PCM16, PCM8, loops, streams, linear resampling), MIX levels and pan, AXART articulators (3D, pan, pitch, volume). The game's audio callback runs once per 3 ms AX frame from the interrupt thread, by the clock; the mix goes to a ring that a thread of its own plays on the wave device (only with `--window`), and to `--wav`. Aux sends A and B (MIX/AXART levels, panned) feed the effect the game registers on the bus (`port_axfx.cpp`: delay, chorus and the HiExp reverb; the stereo-mode set `fn_8025D2E0`/`E3E4`/`B4C0` families; the surround-mode (Dolby Pro Logic 2) variants are not done); the effect's output is mixed back into the main output. The reverb and chorus are written from the effects' published behaviour, not sample-identical. The Wii Remote speaker (voices with the remote flag, AXART type 0x18 level) is mixed into the output as a low-passed mono bus at 60 % (`[audio] remote_speaker`, settings checkbox); `AXRmtGetSamples` still reports no samples, so the game never starts its WPAD speaker stream. The low-pass filter articulator (type 0x14) is created with constant values for every sound and never changed by the game (no `AXSetVoiceLpf` call anywhere), so it is not mixed. Not done: the surround-mode effect variants |
| SC | fixed answers: 16:9, English, 60 Hz on, progressive off |
| GX | nothing is drawn. The state calls (about 80 so far: viewport, scissor, copy filter, matrices, blend, depth, vertex formats...) are recorded in `gPortGx` (`port.h`) for a later renderer. A display list handed to the graphics processor (`GXSetGPFifo`) is answered with the draw-done interrupt; its commands are not executed and draw-sync tokens are not delivered |
| MTX | `PSMTXIdentity` |
| Hardware registers | `0xCC000000`-`0xCC00FFFF` is plain memory: generated code writes the GX write-gather pipe (`0xCC008000`) and reads PI/VI registers by address. Writes are lost. One register is kept up to date: the FIFO write pointer at `0xCC003014` follows the pipe (`port_gx.cpp`), because the game reads it to see how full the display list it is recording is (`DisplayList_BytesWritten`) and moves on to the next list when it is nearly full |
| WPAD, KPAD | `KPADRead` / `WPADProbe` (`port_input.cpp`): a Wii Remote with a Nunchuk on channel 0, nothing on 1 to 3. Keyboard and mouse (while the window has the focus; a key or button already held when it gets or loses the focus, and a mouse button pressed outside the client area, such as the click that activates the window, are ignored until let go), the first XInput pad (only with a window) and `--press` give the buttons, the Nunchuk stick and the pointer; the bindings are one table, `gPortBindings` (`include/port/port_input.h`) |
| AI, AX | stubs |
| MSL | `__register_global_object`, array construction helpers, `ceil_`; the standard C functions come from the Windows C runtime |

A stub that does nothing calls `PortStubCall`: the first call is logged and the boot summary
shows the count. An SDK function that has no definition at all stops the run like a missing game
function, unless it is in the short `PortSoftSdk` table in `port_sdk.cpp` (by original address,
with what it is): those log and return 0. Add to that table only after reading the asm.

### Controls

Default bindings (`gPortBindings` in `port_input.cpp`; the game sees a Wii Remote + Nunchuk):

| Wii | Keyboard / mouse | XInput pad |
|---|---|---|
| A (confirm, interact) | E, Space, Enter, left mouse button | A |
| B (back, cancel) | Q, Backspace, right mouse button | B |
| 1 / 2 | 1 / 2 | none (bind them on the Controls page) |
| + / - | Tab or `=` / M or `-` | Start / Back |
| HOME | Home | |
| D-pad | arrow keys | D-pad |
| Z / C (Nunchuk) | left Shift / left Ctrl | right / left shoulder |
| Nunchuk stick | W A S D | left stick |
| pointer | the mouse inside the window | right stick moves it (sideways only when it is not twisting the remote) |
| move the remote with the mouse (`MOUSE_MOTION`) | middle mouse button or C (held) + move | X (held) + push the right stick (the stick is the mouse) |
| ... the Nunchuk instead (`MOUSE_NUNCHUK`) | also hold left Shift | |
| swing the remote in circles (`SWING`) | R (held) | right stick click (held) |
| shake the Nunchuk up and down (`NSWING`) | F (held) | left stick click (held) |
| stroke the remote left and right (`RSTROKE`) | G (held) | right trigger (held) |
| thrust the Nunchuk (`NTHRUST`) | V (held) | left trigger (held) |
| shake the remote up and down (`RSHAKE`) | T (held) | Y (held) |
| tilt / twist the remote (`TILT_LEFT`, `TILT_RIGHT`) | J / L (held) | right stick left / right (pushed past half way) |

All bindings can be changed on the Controls page of the settings screen (F1 or Esc) and the launcher, or under `[controls]` in `monsterlab.ini`; the page has a reset button and shows keys bound twice in orange. An ini from before these defaults takes the new ones for every row the player had not changed (`version = 3` marks a new one; version 2 rows that still hold the earlier defaults, such as 1 and 2 on X and Y, take the new ones too).

**Gamepad.** The right stick is the pointer, and it twists the remote when pushed sideways past half way (`TILT_LEFT` / `TILT_RIGHT`; the pointer keeps its vertical movement then). Holding X (`MOUSE_MOTION`) makes the right stick the mouse: the same shapes come from pushing it, sideways for `RSTROKE`, up and down for `RSHAKE`, and the stick's circles for `SWING`, and the pointer stays put. Y is `RSHAKE`; the triggers and stick clicks are as in the table. The pad has no button for `MOUSE_NUNCHUK`: `NTHRUST` on the left trigger does the same job. Any pad button or stick direction can be captured as a binding on the Controls page.

**Mouse motion.** While `MOUSE_MOTION` is held the game's pointer stays where it was and the mouse's movement is read as motion: mostly sideways drags give `RSTROKE`, mostly up-and-down flicks `RSHAKE`, circles `SWING` (the same way round), and with `MOUSE_NUNCHUK` any movement gives `NTHRUST`. The movement only picks the shape and when it runs; strength and length are the fixed strokes below. Shift is not also Z while it picks the Nunchuk. The game's on-screen button pictures stay the Wii's.

`SWING` is the first motion input: while it is held the accelerometer sample goes round in the remote's x-y plane (2 g around gravity, three turns a second), which is what the Field Repair wheel follows (`CyclicRotationRecognizer_Recognize`). `NSWING` shakes the Nunchuk: its accelerometer jumps between 2.5 g below and above gravity every quarter second. The motion challenges' spike recognizers (`AxialDirectionSpikeRecognizer`, update `MultidirectionalSpikeRecognizer_Recognize`) add up, sample by sample, how far the accelerometer goes past 0.2 g along an axis and want more than a set amount in one stroke (30 for Buried Treasure's shovel, which reads the Nunchuk), so short or gentle motions do not count. The game keeps every KPAD record in a history ring (`Pad_PollRemotes`); the port gives one record a frame where a real remote gives about three, so strokes must be about three times as long. `--accel` scripts any other stroke.

`RSTROKE`, `NTHRUST` and `RSHAKE` are strokes of 15 samples each way that repeat while held; a stroke once begun is finished, so a tap is one whole stroke. They work in `--press` too.

#### Motion challenges

**Buried Treasure** (four layers in 30 seconds):

- Scoop: hold the middle mouse button and drag left and right, or hold **G** (right trigger on a pad; or hold X and push the right stick left and right).
- When a skull or rock stops the shovel, also hold **Shift** and keep moving the mouse, or let go of G and hold **V** (left trigger), until it breaks; then go back to scooping. The shovel ignores thrusts while it is still scooping, so do not hold both.

Field Repair uses `SWING` (R). `RSHAKE` (T, Y on a pad) is for shake prompts; it has not been tried in the game.

**Stitch-O-Matic** (a control profile of its own: its rows count only while the staple gun is out, and there they take their keys and pad buttons from the usual rows; the Controls page lists them under "Stitch-O-Matic only"):

| | keyboard / mouse | gamepad |
|---|---|---|
| aim the staple gun | the mouse | right stick |
| twist the staple (`TWIST_LEFT`, `TWIST_RIGHT`) | mouse wheel: 7.5 degrees a notch, turned smoothly; Q / E (or J / L) held | left / right shoulder or trigger, held |
| fire a staple (`FIRE`) | left click | A |

The game reads the twist from the KPAD horizon (the staple turns three times as far as the remote, and is the same turned half round). Elsewhere the horizon turns only while A or B is held and is level again when both are let go (Ancient Puzzle); in the Stitch-O-Matic it stays where it is put, so J / L work there too. A `FIRE` press is one whole Nunchuk shake, down and up, however short the click (holding `NSWING`, F, still shakes it). Q / E are B / A outside the profile; the left click and the pad's A still also press A. In `--press`, `CLICK` / `RCLICK` / `MCLICK` hold a mouse button and `WHEEL_UP` / `WHEEL_DOWN` turn the wheel a notch at FROM (and at each `/PERIOD`): they reach the game through whichever rows are bound to them.

The game turns the remote's buttons into its own input registers through a static list of
register pairs (`lbl_80348268`, walked by `PadReg_ApplyUpdateList`); that list is u16 data
(`port_data.txt`).

### GX: the command stream

On the console every GX command is a run of big-endian bytes written to the write-gather pipe
at `0xCC008000`. They land in the FIFO the CPU is attached to, and the graphics processor
executes the FIFO it is attached to. The engine uses both ways: "immediate" (both on the main
FIFO), and its own display lists (it points the CPU FIFO at a buffer in `VideoBeginCapture`, and
the render thread attaches the GP to that buffer in `VideoRunDL`). Most of the engine's GX state
never goes through SDK functions: it writes BP, CP and XF register loads itself.

`port_gx.cpp` keeps exactly that model:

- **The pipe.** `GXWGFifo` is an object whose members append to the CPU's FIFO
  (`GXWGFifo._u32 = x` calls `PortGxWrite32`); the bytes in the buffer are the console's.
  `tools/gen_leaf.py` turns stores to `0xCC008000` into the same calls. Decompiled code must
  write the pipe through `GXWGFifo`, with the width of the original store.
- **The interpreter.** Attaching the GP to a FIFO that holds commands runs them
  (`GXSetGPFifo`; for the shared FIFO, at `GXFlush`, `GXDrawDone` and when the CPU moves away).
  It keeps the three register files (`PortGx`: BP with its write mask, CP, XF registers and
  matrix memory), follows display-list calls, and works out each draw's vertex size from the
  vertex descriptor and format registers. A byte that is no command stops the list and is
  reported with a hex dump of what came before: that is how a missing or wrongly sized pipe
  write shows up.
- **Interrupts.** The draw-done token (BP 0x45) and draw-sync tokens (BP 0x48) in the stream
  raise the two callbacks the game registered, from the interrupt thread.
- **The renderer interface.** `PortGxBackend` receives draws (primitive, vertex layout, the
  raw vertex bytes), frame-buffer copies and palette loads. The boot summary's `GX:` line
  counts what a run sent.

Data a command only points to (vertex arrays, textures, matrices for indexed loads) is read
from memory in host byte order: the game's own code writes it that way, and converters for
disc data have to leave it that way.

### GX: the renderer

`port_gfx_d3d11.cpp` is the backend: Direct3D 11.

**Why Direct3D 11 and not OpenGL.** It is part of Windows (no loader library, no extension
handling), its software rasteriser (WARP) gives the same picture on a machine without a
graphics card, which makes screenshots testable anywhere, and one device context may be used
from any thread as long as calls do not overlap. The game draws from two threads (immediate
commands on the main thread, display lists on the render thread) and the big lock already
serialises them; with OpenGL the context would have to be handed from thread to thread. The
renderer is one file behind `PortGxBackend`, so another API can be added beside it.

What it does:

- **Frame buffer, resolution, widescreen.** The output is `--res WxH` (default 1920x1080); the
  picture is the largest 16:9 or 4:3 part of it (`--aspect`, default 16:9), centred, with black
  beside it. The console's 640x528 "EFB" is a render target scaled so that its 640x480 picture
  is exactly that part (`sFx`, `sFy`: 3 x 2.25 for 1080p 16:9). Everything the game addresses in
  frame-buffer pixels (viewport, scissor, copy rectangles) is scaled here, so game code needs no
  change. Positions are rounded to whole pixels after adding the scissor offset (`PxX`, `PxY`),
  the same way for a band's draws and for its copy, so bands and copies meet without a seam at
  any scale. `--aspect` is also what `SCGetAspectRatio` reports. The game's own 16:9 mode
  (checked in the asm: `ViewCreate`, `CameraInit`, `HomeMenu_Setup2D`, the HOME menu) widens the 3D
  views only: the 2D layer is always laid out for 640x480 (`UIRenderModule_BeginFrame`, `gScreenWidth` is a
  constant) and the TV stretches it. The port narrows orthographic draws by 3/4 about the centre
  instead (`Draw`), except layers of the whole screen: draws that show a frame-buffer copy, and
  ones from edge to edge with no texture or a small one (fades, backdrops; a full-screen picture
  is narrowed). `--stretch-ui` gives the console's stretched 2D.
  HUD at the sides: `ScreenSet_Draw` tags each widget's draws with its group, the widget's top-level
  ancestor on its screen (`PortUiGroupMark`, BP 0x7E, which the console's GX does not use). A group
  that reached the left edge in the last frame and stayed in the left half is narrowed about the
  left edge instead of the centre (the battle's monster boxes keep to the sides of the wide picture);
  the same on the right, also a box in the right half that reaches the right edge (a character's
  conversation box), a panel in the bottom half that reaches the right edge and leans right (a battle's
  action menu: the selected part's bar, its link and the list of attacks move right as one piece) and the
  left-hand name box and Return button of a castle room. Menus and anything
  across the middle stay centred; the cursor is never grouped. A group is the whole widget, its pickable
  parts and the rest together (the battle's action buttons with their frame, slot numbers and bracket; a
  conversation box with its Yes/No choice). A small widget drawn over a big one that holds it (the glow on
  I.G.O.R.'s close button) moves as that one does, not to the edge it is near. A moved widget the pointer can act on is
  tested where it is drawn: `UIElement_PickCallback` and `UIElement_HitTestCursor` take the group's shift
  off the pointer (`PortUiPickX`). `--ui-centred` (`[display] ui_edges = 0`) centres everything.
  The loading screen (`LoadingScreenTick`, its draws marked by `PortUiLoading`): its bar of plates and
  gears reaches the edges of the 4:3 screen and is cut off there, so it is scaled by 4/3 about the middle
  in both directions and fills the 16:9 width in its own shape.
  4:3 cameras: the castle, the main menu and the conversations give their 3D views a 4:3 perspective
  whatever the console's setting (the battle's views follow it). At 16:9 a perspective of 4:3 shape over
  the whole viewport is widened to 16:9 in `Draw` (same height, more at the sides), so the 3D lines up with
  the narrowed 2D (the main menu's beam and its text). The view's frustum is built widened (`fn_8016E304` builds its
  corners from `PortCullHalfWidth`), so `View_ProjectPointRatios` measures across the drawn picture, stretched or widened.
  The castle's hover pick (`LabScan_UpdateTargetPick`, and the mods' hotspots) takes the narrowing off the cursor
  (`PortPointer3DScaleFor`) and, in a widened view, scales distances across by 4/3 (`PortPick3DWidthScale`) so a hit
  area is as round as the object is drawn. The frustum's width also means objects near the sides are culled only once they leave the wider picture. The
  Weld-O-Tron's gun is aimed so that its weld point is under the pointer at every aspect (`WeldAimUnderPointer`: the point
  of the gun's plane the view shows there, from `View_ProjectPointRatios`, which measures across that frustum, so across
  the drawn picture; `PortPointerPictureRatio`), where the console's aim led the pointer by 1/0.7. `--no-wide-3d` (`[display] wide_3d = 0`)
  stretches them as the console does. The playthrough and the tests that replay its pointer positions run
  with `--ui-centred --no-wide-3d`, the layout those positions were recorded in.
  2D the game places over a 3D position goes through `PortUiRatioFrom3D` (the battle's floating numbers).
  The mouse pointer goes through the same mapping (`PortGfxPointer`). All of this is in
  `gPortSettings` (port.h), which the settings screen will edit.
- **Vertices.** Decoded from the stream (or from the arrays a draw indexes), then transformed,
  lit and given their texture coordinates on the CPU from the XF registers and matrix memory:
  position and normal matrices, projection, the colour channels with their lights, the
  texture-coordinate generators with their matrices. That is the console's transform unit.
  Draws do this in the vertex shader instead: the CPU only decodes the attributes (with a decoder
  picked per format, component count and byte order), and the matrices, registers and lights the
  shader needs go into a per-draw record in a buffer the shader reads (the vertex carries the
  record's index; a record is reused while no XF register or memory was written, the lights are a
  block of their own). Draws that pick a position matrix per vertex (skinned meshes) or a texture
  matrix per vertex (texgens 0-2) get a matrix block with all position, texture and normal
  matrices, and the vertex carries the indices. 2D (orthographic) draws are drawn the same way; for
  the widescreen and movie decisions the CPU works out only where their positions land. A draw with
  a texture matrix per vertex for texgen 3-7 would stay on the CPU. `PORT_CPU_VERTS=1` puts
  everything back on the CPU (for comparisons). Draws are queued in batches of equal state, and the batches are
  uploaded with one Map per buffer at each frame-buffer copy or display, not one per batch.
- **TEV.** The pixel shader is generated from the TEV registers (stage count, order, colour and
  alpha combiners with bias, scale, clamp and compare modes, constant colour selection, swap
  tables, alpha test) and cached by those registers. Register and constant colours are shader
  constants.
- **Textures.** I4, I8, IA4, IA8, RGB565, RGB5A3, RGBA8, C4, C8, C14X2 and CMPR are decoded to
  RGBA8 and cached by address and content; palettes go through an emulated copy of the texture
  memory (`loadTlut`).
- **Output state.** Blending, colour/alpha write masks, depth test, culling, viewport and
  scissor from the BP and XF registers.
- **Indirect textures.** A stage's coordinate can be offset by a texture sampled in an
  "indirect stage" (BP 0x10+n, 0x27, the three matrices at 0x06-0x0E, coordinate scale and the
  wrap modes). The engine's post-processing depends on it: every frame it copies the red,
  green and blue channel of the frame buffer into three intensity textures and draws the
  screen three times, each pass looking its channel up in a 256x4 tone curve through an
  indirect stage. The two "dynamic" matrix kinds are not implemented.
- **Copies.** BP 0x52: a display copy shows the frame buffer in the window (and keeps it for
  `--screenshot`); a copy to a texture keeps a picture at the frame buffer's resolution, used
  when a texture with that address is bound: a single channel as an intensity texture when the
  copy format asks for red, green, blue or alpha, the colour picture otherwise; then the clear,
  if asked.

Not done: fog, Z textures, lines and points (counted as skipped draws), mipmaps, the copy
filter and gamma, the dynamic indirect matrices, specular lights.

**Byte order of texture data.** Texture pixels and palettes are decoded as console bytes: that
is what the disc data is. Textures the game builds at run time (`Image_Init4bppSwapped` for the built-in
font, the palette conversion, `Image_RowsToTiles`) are in host order and would come out wrong; the
code that produces them has to write console order on PC. Not done yet.

`PORT_GFX_TRACE=1` in the environment logs every draw and copy and saves the frame buffer
before each copy to `build/pc/efb_NN.png`.

**`--show-texture N`** (`port_demo.cpp`) exists because the boot does not reach the game's own
screens yet. When the main thread would stop (or still loops in game code at the time limit), it
goes on in the demo instead: it binds texture
N with the engine's bind function, calls `DrawFullscreenTexture` for the 2D state and
projection, and draws a quad with the engine's array draw. (`DrawFullscreenTexture`'s own quad
cannot be seen: it lies at view z = -1 while its projection shows 0 to 1, and the function it
calls to bind its texture, `fn_80154290`, is empty in this build.)

### NAND: save files

`port_nand.cpp` maps the console's flash file system to a folder on the PC: home directory,
change/create directory, create, delete, open, close, read, write, length, type, move, free space,
and the banner header. The functions are defined under the names the game calls (`fn_80266BA4` is
`NANDOpen`, ...); each comment says which SDK function it is.

Where the save folder is (the log says it: `[port] nand: save files are in ...`):

1. `MONSTERLAB_SAVE=<folder>` in the environment, if set (tests use it so they never touch your saves);
2. else `save` beside the executable, next to `monsterlab.ini` and `mods` (a portable install);
3. else, when that folder cannot be written (the game installed under Program Files),
   `%APPDATA%\MonsterLab\save`.

The title's data directory (`/title/00010000/524d3750/data`) is the folder itself; the NAND's
scratch directory `/tmp` is its subfolder `tmp`. What the game keeps there:

| File | What |
|---|---|
| `game.msa` | the save: 0x31E0 bytes, a CRC-32 word then the 0x31C0-byte block (options at +0xB80, four 0x988-byte profile slots at +0xB98; a slot is in use when its name, slot +0x268, is not empty). Written by `SaveManager_SaveData` (the game's own save points and autosaves) and `SaveManager_SaveOptions` (Join Now, the options screen) |
| `banner.bin` | the Wii menu's save banner; written to `tmp` first and moved up. Its CRC and length are kept in `game.msa` (+0xB8C, +0xB90) and checked at boot (`SaveManager_IsSaveDataCorrupted`) |

The data is written in the PC's byte order (little-endian): saves from a Wii do not load on PC
and the other way round. Delete the folder to start with no profiles.

Join Now picks the first free slot and writes only the options (`SaveManager_SaveOptions`); the
slot gets its name and its first `SaveManager_SaveData` later in the story (the scientist's name
entry), past the village map the port reaches now. Until then, `PORT_SAVE_AT=<frame>` in the
environment saves the running game into its slot at that frame as the game would (an unnamed
profile is called "Player"). A slot holds the progress (quests, badges, battle counts, monsters,
parts, items, play time) but not the map position: Continue loads it and the game's scripts
start in the castle's Grand Hall.

Round trip, headless (the press sequence of the first battle and Field Repair is in PR #222):

```
set MONSTERLAB_SAVE=build\shots\save_rt
set PORT_SAVE_AT=20300
build\pc\monsterlab.exe <first battle press sequence> --frames 20400
set PORT_SAVE_AT=
build\pc\monsterlab.exe --to-menu --fast --no-audio --no-movies --pointer 665,295@3400 --press A@3500-3506 --frames 5500 --screenshot build\shots\continue.png
```

### Threads and interrupts

The Wii has one core. Game threads never run at the same time, and interrupts (video retrace,
disc read completion, alarms) arrive between instructions. The decompiled code relies on that:
it has no locks of its own.

On PC every game thread is a Windows thread that runs only while it holds one lock. The lock is handed on
through a queue that only its holder changes, so the order is a matter of game state, not of timing. A
thread gives the lock up only where it would block or poll: waiting on a semaphore, and in `OSGetTime`
(busy-wait loops call it). Each game thread runs on a stack at a fixed address (`PORT_STACK_BASE`), which is
what lets a savestate hold it (`docs/savestates.md`).

Interrupts are delivered between those points, under the lock, by `PortInterruptPass` (queued disc
completions, alarms, the retrace, AX frames). In a paced run a thread of its own does that about once per
millisecond of real time. In an unpaced run (`--fast`, `--fast-forward`) the running game thread does it
itself wherever it polls or waits, and no other thread takes part: two unpaced runs with the same input are
identical, frame for frame and pixel for pixel. Either way an "interrupt" never preempts game code in the
middle of an update, which is stricter than the console.

A loop that waits for an interrupt to change memory without calling any SDK function would hang
(the time limit then reports where the main thread is). Such a loop gets `WAIT_FOR_INTERRUPT()`
(`types.h`) as its body: it lets the interrupt thread in and moves game time on while
fast-forwarding. Two so far, both waiting for a music stream to stop (`AudioStreams_Shutdown`, `draft_miss348.cpp`).

### The game clock and fast-forward

Game time (`PortTicks`, `port_os.cpp`) is a virtual clock in `OSTime` ticks. `OSGetTime`/`OSGetTick`, the VI retrace
(`PortViTick`), alarms, `OSSleepTicks` and the 3 ms AX frame (`PortAudioTick`) all read it. Paced, it is the real
clock; the retrace is exactly 1,215,000 ticks (50 Hz) or 1,012,500 (60 Hz).

While fast-forwarding the clock stands still while game code runs. When the last running game thread starts to
wait (`PortWaitChange`: semaphores, `VIWaitForRetrace`, `OSSleepTicks`) and no thread is ready and no interrupt is
queued, nothing can happen before the next event, and time jumps to the earliest of: next retrace, next AX frame, an
alarm, a sleep deadline; that thread then delivers the event. A game thread that polls `OSGetTime` in a busy loop
advances the clock 100 ticks per call so the loop ends. When the frame counter reaches the `--fast-forward` count the
clock switches to the real one with an offset, so game time continues without a jump. Presenting to the window and
writing to the sound device are skipped while fast (the mixer still runs, so game callbacks and `--wav` are the same);
drawing is not skipped: copies and screenshots stay right. While unpaced, the C library's `time()` as the game sees it
is a fixed date plus the game clock, and `rand()` is the original's single generator in game memory (`port_msl.cpp`).

In a window, a fast-forward still shows a picture four times a second (real time) with "Fast-forwarding... frame N / M" in the title bar; the window thread has its own message pump, so it stays responsive. A white window for a long time is the renderer, not a hang: the menu's 3D scene costs about 50 ms a frame (CPU vertex transform in the backend), so `--to-menu` takes about 110 s at 1080p even on a graphics card. `PORT_HIDDEN=1` in the environment creates the window hidden, `PORT_OFFSCREEN=1` visible but at -32000,-32000 (the real code path, off every monitor), `PORT_FAST_LOG=1` logs each progress picture. The title is set from the window's own thread (a posted message), and the progress also runs for the frames whose draws and copies are dropped.

With a frame target (`--fast-forward N`, `--to-menu`) the backend drops all draws and texture copies except in the last 30 frames before the target: the engine redraws and recopies everything each frame, so only the final frames matter, and the GX interpreter still decodes the dropped ones (state and copies go on). `--fast` has no target and draws everything. Hidden window, 1080p, graphics card: 3200 frames to the menu took 112-134 s before and 28 s after; the menu screenshot differs only by a few levels (animated text fade). The boot summary's `drawn:` line shows the backend time in draws and copies and the number of draws dropped.

Frames at the same count show the same screen (title at 2500, main menu at 3200 with `--press A@2600-2610`), but
effects that run on time (the title's sparks, the menu's scene) are in another phase from a paced run. Two unpaced
runs are identical; two paced runs are not pixel-identical (real time decides when interrupts arrive). Measured (this machine, headless, 3200 frames):
paced about 64 s to the menu; `--to-menu` without a renderer 22 s (about 145 frames per second); with
`--screenshot` the renderer (Direct3D WARP, software) is the cost: 640x480 about 60 s, so use `--res 640x480`
for screenshot checks and a window (GPU) for the rest.

### Disc files: conversion after the read

`DVDReadAsync` reads from the extracted disc and hands the bytes to `PortFileRead`
(`port_files.cpp`) before the game's callback runs. For a `.sir` file it finds the section the
read starts (by file name and offset, in a copy of the catalog's tables) and converts it in place
with `sir_loader.cpp`: the catalog itself when it is read, `global_binary.sir` when its image
arrives (the header section is kept until then: its pointers need the image). The game's
`SirLoad`, `SirFinishLoad` and catalog loader run unchanged. A section with no converter, a
packed one, or one read in pieces is left as it is and reported once.

The game polls `DVDGetDriveStatus` in a loop while a read is pending and relies on the drive's
interrupt to end it; on PC that call is where the interrupt thread gets to run.

## 4. Build

`port_link.py` reads the symbol tables of the compiled objects directly (COFF), so it needs no
failed link and no game data:

```
objects (game + src/port) --> port_link.py --> port_gen.obj + port_link.txt
objects + port_gen.obj    --> link /FIXED /BASE:0x2B000000 /LARGEADDRESSAWARE --> monsterlab.exe
```

`port_link.txt` is the link report: counts, address conflicts, aliases, split globals, static
functions, every stub (game and library) and the names left to the system libraries. A name in
that last list that is not a C runtime or Windows function is a typo or a symbol nobody gave an
address: the link fails on it.

The `monsterlab_link` target and `tools/missing_symbols.py` are unchanged: they still produce
the missing-symbols list for the progress site. That link fails by design.

MSVC only for now (absolute symbols, `/alternatename`, structured exception handling).

## Next: the shortest path to a first title-screen frame

1. **Follow the next stops** with `python tools/build_pc.py --run`: `fn_8018C8F4` in `UiInit`,
   then what a `--keep-going` run prints behind it.
2. **Converters for the other `.sir` sections.** The file layer (`src/port/port_files.cpp`)
   converts `catalog.sir` and `global_binary.sir`. Every other section the game loads is still
   big-endian: the boot summary's `data:` line counts the kinds it met, and the log names each
   one once (`disc: <file> section type N ... is not converted`). The title screen needs at
   least `shared_ui.sir` and `shared_texture.sir`. Packed sections are inflated through `port_zlib.cpp` (real zlib 1.3.1 in `third_party/zlib`,
   under the names the game links: `inflateInit_`, `inflate`, `inflateEnd`); the conversion runs when the
   stream ends (`PortFileInflateEnd`), on the output, instead of after the read. Not yet seen on a real
   packed section (the boot has not loaded one): the first one to load shows whether the stream is matched to its read.
3. **Static initialisers**: all 300 `.ctors` entries run except six in the C++ library range
   (0x802D1CE8 to 0x802E0CA8: locale/stream statics of the MSL, not game code). `monsterlab.exe --verbose` lists them.
4. **The rest of the renderer**: the SDK state calls now send their real BP/CP/XF writes
   (`src/port/port_gxstate.cpp`: blend, depth, alpha, fog, TEV order/op/konst/swap, texgens,
   channels, matrix indices, cull, generation mode; the lazily sent ones go out at GXBegin/GXFlush as in
   `__GXSetDirtyState`). Still only recorded: the copy-related calls (`GXSetCopyFilter`, `GXSetDispCopyYScale`,
   gamma, clamp, field), `GXSetScissor`, the Poke calls, the Z-texture draw; fog, Z textures, lines and points in the
   renderer; mipmaps. And the byte order of texture data built at run time (see there).
5. **SDK names**: the functions `port_sdk.cpp` defines as `fn_8024xxxx` are identified in its
   comments (`VIConfigure`, `GXSetViewport`, ...). Renaming them with `tools/rename.py` needs
   the definitions in `src/port/` and the callers renamed in the same change.
6. **Initialised data**: add `port_data.txt` entries where a mixed struct is read wrongly (the
   seven `GXRenderModeObj` tables are in).
7. **GX**: draw (OpenGL). Until then a "frame" is only a VI flip.

## Benchmark and frame-time log

`--perf-log FILE` writes one CSV row per shown frame (`frame, fast, wall_ms, game_ms, render_ms, wait_ms, present_ms, draws, vertices, copies,
textures, out_w, out_h, decode_ms, setup_ms, flush_ms, copy_ms,
shader_ms, texture_ms, cpu_mcycles`; `fast` is 1 while fast-forwarding) and, when the run ends, `FILE.summary.txt` with
the real-time frames' average, p50, p95, p99 and worst frame time, fps and the average split. The last four columns split `render_ms`: vertex
decode, the rest of the work per GX draw, batch upload and draw calls, and frame-buffer copies (the display copy's own time counts in the next
frame). `shader_ms` and `texture_ms` are the time of a frame spent on pixel shaders and textures seen for the first time.
`cpu_mcycles` is the million cycles all the process's threads took, which other programs on the PC change less than the wall time.
Compiled shaders are kept in `shadercache` beside the executable (`build\pc\shadercache`, safe to delete; `PORT_NO_SHADER_CACHE=1` turns it off). Next to them, `tev_states.bin` lists every TEV set-up this PC has drawn. At start-up, worker threads make those pixel shaders ahead of time, so a new shader generator or compiler (which misses every cached file) compiles them in the background rather than on the frame that first draws each one. This is off when `[graphics] worker_threads` is off or `PORT_NO_SHADER_WARM=1` is set. `PORT_SHADER_CACHE_DIR=<folder>` moves the cache (for tests). `--bench menu|village|battle|castle` is a fixed scenario: unpaced to the start of the scene, then 1200 frames of real time, then the
exit; the log goes to `build/pc/bench.csv` unless `--perf-log` says otherwise.

| Scenario | Measured frames |
|---|---|
| `menu` | from 3200: the main menu |
| `village` | from 4800: through the new-game conversation, idle on the village map |
| `battle` | from 8300: the first fight (the input of `tools/playthrough.py` up to the first attacks) |
| `castle` | from 3900: the Command Room after Join Now |

Same settings (`--res`, `--msaa`, `--render-scale`, `--vsync`, `--fps-cap`) give comparable runs. A benchmark leaves the player's
settings and saves out by itself: it runs without `monsterlab.ini` and mods, with an empty save folder of its own (`bench_save` beside the
executable, emptied at each start; `MONSTERLAB_SAVE` still names another), since a save adds "Continue" and the scripted input would end up
elsewhere. To measure what a mod costs, name a folder with only that mod: with `--mods DIR` a benchmark keeps every mod in `DIR` on
(`--bench village --mods build\pc\mm_mods`, a folder with the minimap of `tools/mods/minimap`). Add `--no-audio` to leave the sound out too. `--bench-loads` plays the scenario in real time from the main menu on (the same input,
ending where its 1200 frames end), so the frames that load a scene are in the log: the ones the fast-forward otherwise hides.
`PORT_SAMPLE=1` samples the instruction pointer of the game
thread, the one that draws (`PORT_SAMPLE=2`: the one the game logic runs on), and names the system functions the other
samples were in and who called them (`tools/sample_report.py`). `PORT_SAMPLE_FRAMES=FROM-TO` samples only while those frames run
(a stall: `PORT_SAMPLE=2 PORT_SAMPLE_FRAMES=4270-4280 ... --bench battle --bench-loads --frames 4400`) and adds every return address
on the stack, which the report lists as "on the stack" (inclusive time, a hint). End the run some frames after the window: the
samples are written every 200 of them.

Textures of the level files are made ahead of their first use: the loader hands each converted texture header to a worker thread
that decodes it and creates the Direct3D texture; the renderer takes it only when the bytes in memory are still exactly those it was
made from (otherwise it decodes as before, so the picture is the same). Textures with a palette, the streamed ones of
`shared_texture.sir` and mod replacements take the old way. `PORT_NO_TEXTURE_PREP=1` turns it off.

Threads. The game's own threads (the main loop, its render thread, the loaders) run one at a time under the port's scheduler, as
on the Wii, so a run is the same every time; the render thread interprets the GX FIFO and draws while it holds the game lock.
Vertex decoding is shared out: the draw thread queues each draw's vertices, and worker threads decode the queue with it before
the vertex buffer is unmapped and before the FIFO run ends (so the game never changes vertex data while it is read, and the bytes
are the same as with one thread). `[graphics] worker_threads` in `monsterlab.ini` (Settings > Graphics: Worker threads), or
`PORT_WORKER_THREADS`: `auto` (default: up to 2, when the PC has more than 3 cores), `off` (no extra threads at all, the
textures made ahead included), or 1-8. The game logic always runs on one thread.

On a PC with a monitor, run from the repository folder (the disc in `orig/` as usual), one scenario after the other with nothing else running:

```powershell
build\pc\monsterlab.exe --window --res 1920x1080 --bench menu --perf-log bench_menu_1080.csv
build\pc\monsterlab.exe --window --res 1920x1080 --bench village --perf-log bench_village_1080.csv
```

The window opens, the game fast-forwards (about 30 s for the menu, 60 s for the village), plays 1200 frames in real time and closes by itself. Send
`bench_*.csv` and `bench_*.csv.summary.txt`. Add `--msaa 4`, `--render-scale 1.5` or `--res 2560x1440` for the other settings.
