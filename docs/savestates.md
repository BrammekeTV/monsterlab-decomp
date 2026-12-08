# Savestates

A savestate is the whole running game in one file. A headless test loads it and goes on from the middle of
the game instead of replaying from boot. Code: `src/port/port_state.cpp`, the scheduler in
`src/port/port_runtime.cpp`, the thread stacks in `src/port/port_os.cpp`.

```
build\pc\monsterlab.exe --fast ... --save-state village.mlst@5200 --save-state battle.mlst@9000
build\pc\monsterlab.exe --fast ... --load-state village.mlst --frames 5400
```

| Option | |
|---|---|
| `--save-state FILE@FRAME` | write the state at the end of frame FRAME (as `PortFrameDone` counts them); up to 512 per run |
| `--load-state FILE` | start from that state instead of booting. Frame numbers go on from the state's: `--frames`, `--press`, `--pointer`, `--shot-at` and `--save-state` mean the same frames as in the run that saved |
| `--check-state FILE` | print whether this exe loads the state (and why not), exit code 0 or 13 |
| `--state-strict` | load only states this very exe wrote (determinism checks); by default a later build with the same layout loads them too |

Give a run that loads a state the same input options as the run that saved it (the same `--press` and
`--pointer` list): input is by frame number and is not part of the state. The tests do this by passing the
whole list every time.

## Slots for the player

| Key | |
|---|---|
| F5 | save to the current slot |
| F8 | load the current slot |
| F6 / F7 | previous / next slot (1 to 10) |

The settings screen (F1) has a Savestates page with a save and a load button for each slot, when it was saved
and a small picture. A short line at the bottom of the picture says what happened ("State 3 saved",
"Incompatible state (different build)"). The files are `states\slotN.mlst` (and `slotN.thumb`) beside the exe,
so `build\pc\states\`; `MONSTERLAB_STATES` names another folder. The keys are `[savestates]` in
`monsterlab.ini` (`save_key`, `load_key`, `prev_key`, `next_key`: Windows virtual-key codes, 0 for none).

Code: `src/port/port_stateslots.cpp`. A save or load happens in `PortFrameDone`, between two game frames. A
save that falls on a frame that cannot be written (see below) is tried again for a few seconds. A load starts
the exe again with the same command line and `--load-state`; the old process keeps its window until the new one
has run a frame of the state, then ends. Audio voices, a playing movie and everything else outside the state so
start fresh, and a state that cannot be loaded leaves the running game as it was. The game's save files on disk
are not changed by a load (see the table below). No state can be saved while a movie plays.

Test: `python tools/state_slot_test.py` (headless; `--state-key save|load|prev|next@FRAME` takes the same path
as the keys). The window itself (key presses, the hand-over from the old window to the new one, fullscreen) has
no automatic test.

## States across builds

**A state loads into the exe that wrote it, and into a later build that kept in place what the state needs.** So after a fix,
`tools/playthrough.py --from STAGE` goes on from the states of the last full run instead of a 30-minute replay
from boot, as long as the change did not move what the state depends on. The exe decides, and says why when it
refuses:

```
[port] state: made by build 1A2B3C4D (linked 2026-11-30 17:10:01), same layout as this exe (5E6F7A8B, linked 2026-11-30 17:40:12)
[port] state: build/pc/states/f016000.mlst cannot be loaded: it was made by another build (...) than this exe (...), and the data of
       this exe is laid out differently (3 of the 291 data symbols the state needs are not at their address here; ?sQueue@@... is at
       another address): the build was a full link, or something saved or pointed to moved. Make the states again (tools/playthrough.py --refresh)
```

### Why the whole state, and why the layout

The state is the whole running game (MEM1, MEM2, the thread stacks, the saved sections; see below), not only the
Wii memory: the game threads are continued where they waited, and the port's emulated console lives in the exe's
statics. That memory holds addresses of the exe. Measured by linking one build at two base addresses and comparing
the states of two runs that are otherwise identical (frame 6500, the village): about 400 words of MEM1 and MEM2
are addresses in the exe (function pointers the decompiled code stored in game objects, nearly all of them to game
functions: 336 to one callback, `RenderObjectModel_StepKeyTrack`; the engine's memory callbacks; the AX voice array), plus the return
addresses and saved registers on the two threads' stacks (main: `main`, `GameMain`, `EngineFrame`, `RendBeginFrame`,
waiting for the render thread; render thread: `RendThreadMain`, `VIFlush`, `PortFrameDone`, the save itself), and
the pointers between the saved statics. Scanning the memory for such values to translate them is not safe: textures
and vertex data are full of 32-bit words that look like exe addresses (about 30 000 at that frame, nearly all false).

So instead the addresses stay the same:

- **The build links incrementally** (`tools/build_pc.py`: `/INCREMENTAL`). The linker leaves room after every
  function and every piece of data and replaces only what changed; a function or a static that grows into its room
  keeps its address, everything else does not move, and calls and function pointers go through a jump table (the
  incremental link table) whose entries stay put even when a function has to move.
- **`tools/pc_link.py` keeps it incremental** (next section), also when sources are added and in another worktree.
- **The state carries what it needs of the layout** (the first chunk, `CHUNK_LAYOUT`), found when it is saved with
  the names from `monsterlab.map` beside the exe (next section).

Another build loads the state when **every data symbol the state needs is at the same address** in it, **every
function pointer in the state leads to the function of the same name**, and **every function a thread waits in has
the same bytes**. Everything else may move: strings and host statics nothing points to, a rewritten tool's data.
The header still has the CRC of the exe: the same build loads as before, without the check.

### What a state needs

| Needed | Found by |
|---|---|
| every data symbol of `.savd`/`.savb` | all of them: their contents are copied back to where they were |
| other data symbols (strings, vtables, constant tables, host statics) | a word of the state that points there |
| functions | a word of the state that is a function pointer; the name is stored |
| the code the threads wait in | every word of a live stack that follows a call, and where each thread waits; stored with a CRC of the function's bytes (without the linker's padding after it) |

Which words count depends on where they are:

- **Stacks, registers and the saved sections**: any word that points into a data symbol (one at a symbol's start also
  asks for the symbol before, whose end it may be) or at a function (its start or its jump-table entry).
- **MEM1, MEM2, the port's heap and named blocks**: mostly textures and vertices. There a word counts if it is a
  data symbol's start, lies in a constant table (`.rdata`, not a string literal), or is a function's entry in the
  incremental link table (what `&function` is). So the one assumption: these never hold a pointer into the middle
  of a string literal or of a host static outside `.savd`/`.savb`, nor a direct pointer to a `static` function
  (which has no table entry). Port code that would need one must keep it in a saved static.

A word that only looks like a pointer is asked for too: that can refuse a state, never load one that should not.
To keep such words rare the exe is linked at **0x2B000000** (`/BASE`). At the default 0x400000 pairs of `s16`
vertex coordinates (`0x00C80036`) and colours look like addresses in the exe: a village state then asked for
1 450 of 10 460 symbols, 37 of which a mod tool rewrite moved, all false. At 0x2B000000 it asks for about 290.

Names are compared without the block number the compiler puts into a local static's name (`?line@?O@??Fn...`),
which an edit above it changes. Not compared: the float and vector constants the compiler pools (`__real@...`,
`__xmm@...`) and the import table, which only code reads (the code is linked to wherever they are).

Two things keep old return addresses out of a state, since each would ask for its function to be unchanged: the
dead stack is zeroed before `PortFrameDone` and the state writer make their frames (`PortStateScrubStack`), and the
port's per-frame work is in `FrameWork`, not in `PortFrameDone`, where the saving thread waits. **Add per-frame
work to `FrameWork`.**

After a load from another build:

- the original's code range (0x80004000-0x80345AE0: a jump into this exe for every decompiled function, made at
  start) is this exe's, not the state's (a function decompiled since gets its jump);
- a static of `.savd`/`.savb` that is new in this build keeps its initial value (the saving build never wrote it);
  a static that was removed or renamed refuses the state;
- everything else is the state's: the new code runs on the saved game.

### Staying incremental (`tools/pc_link.py`)

The linker does a **full link**, which moves everything, for more than a deleted `.ilk` or other flags. Each of these
was seen (`build/pc/link.log` says which: `/VERBOSE:INCR`) and is handled by linking patched copies of the objects:

| The linker's reason | When it happened | What `pc_link.py` does |
|---|---|---|
| `object file added` | a merge adds a source | the link names the objects of the first full link and 200 empty ones (`spareNNN.obj`); a new source is linked under a spare's name (chosen by a hash of the source's name, so two worktrees choose the same) |
| `... not built by the last incremental link` / every object `Removed` | another worktree: the `.ilk` holds absolute paths | every worktree links in one folder, the stage: `<git common dir>/monsterlab-link/<flags>/work`; its own objects, `.ilk`, exe and map are in `build/pc/link` between builds |
| (objects differ between folders: `.bss` statics in another order) | another worktree: the compiler's hashes include the source's path | `build_pc.py` compiles with `/experimental:deterministic /pathmap:` (not with `--debug`) |
| `directives changed` | a new global or function is used, or one is decompiled (`port_gen.obj`'s `/alternatename` list) | the names are made ordinary symbols or the references renamed; all other linker options sit in `directives.obj` |
| `absolute symbol ... changed` | a Wii global is used for the first time | the address is written into the objects; the linker sees no symbol |
| `symbol ... not defined by modified objects but referenced by non-modified objects` | the object that supplied a shared string literal changed | every object keeps its own string and float constants |
| the linker crashes (`ExceptionCode`) | an incremental link with a new weak external (so none are used) | links again, fully, and says so |

An object that comes out with the same code and data as the linked one is left alone (a header change or a fresh
checkout compiles everything). Compiling everything again does not matter to the link.

**The baseline** (`<stage>/base`) is how states travel between worktrees. It is the link of master: the first clean
checkout of a newer master to build makes the next one, on top of the one before (until there is one, the first link
on the machine stands in). A worktree with no link of its own starts from it; one whose branch has taken in a newer
baseline commit goes over to it once. Otherwise a worktree goes on from its own last link. So states made with a
master build load into branch builds in any worktree, and states made on a branch load into that worktree's later
builds. (A worktree that goes over to a new baseline may lose the states it made on its branch.)
`MONSTERLAB_LINK_DIR` puts the stage somewhere else; `--clean` links from nothing, and on a clean newer master that
becomes the baseline, which makes older states stale everywhere.

### What keeps a state from loading

| Change | Loads? |
|---|---|
| A game or port function that was not running when the state was taken (the usual fix) | yes |
| A new log line, a new string, a new static, a new function, a new source file | yes |
| A large rewrite of host code (the mod tool): its strings, statics and functions move | yes, unless a word of the state points at one of them (see "Measured") |
| New per-frame work in `FrameWork` | yes |
| The same states in another worktree, from the baseline | yes |
| A header edit that recompiles everything but changes nothing else (a new declaration) | yes |
| A function that was decompiled since (it had a stub) | yes: its jump is this exe's |
| A function a saved thread waits in: `GameMain`, `EngineFrame`, `RendBeginFrame`, `RendThreadMain`, `VIFlush`, the scheduler (`Block`, `PortWaitChange`), `PortFrameDone`, the state writer... | no: "the function X changed in this build, and a saved thread was in the middle of it" |
| A saved static, or one the state points to, that grows past the room after it; a struct that changes size in a widely included header | no: "laid out differently" |
| A function the state holds a pointer to is removed, renamed or moves with its table entry | no: "functions the state points to are not where they were" |
| `--clean`, other compiler or link flags, another compiler version, no `build/pc/link` and no baseline, 200 new sources since the last full link | no |
| Other game data (main.dol) | no |

A change in the order or meaning of fields of a saved port structure without a change in size is not detected:
bump `kVersion` in `port_state.cpp` when you make one. (Version 3: the layout chunk lists only what a load needs;
states of version 2 are refused.)

`--state-strict` (exe) and `--strict` (`playthrough.py --from`) load only states of this very exe, for determinism
checks. `monsterlab.exe --check-state FILE` prints whether this exe loads a state and why not (exit code 0 or 13);
`playthrough.py --from` asks it before it starts.

2026-11-30, with `pc_link.py` (the playthrough to `mayor`, states up to frame 6500):

1. States of worktree 2 into this worktree (seeded from the baseline; 0 objects differ): all load, `--from battle
   --stop-after attack` passes (frame 10601).
2. The same states after adding a source with a static, a new library function (`erff`) and a new Wii global: the
   link saw 2 changed objects, nothing moved, all load, the same `--from` run passes.
3. History: states of the master before PR #329 (28 callbacks, 2 new sources) load into the build with it, and
   `--from battle` passes. With the check of format 2 (every data symbol) states from before PR #331 (the mod
   tool's part editor, then its level editor) were refused: about 490 of 10 447 data symbols had moved.

2026-11-30, format 3. Build A: the sources before PR #331 with this check; build B: the sources with PRs #331 to
#339 (the mod tool rewrite, 6 new sources, every header edit recompiling everything), linked on top of A.

1. A, one run from boot to `repaired`; each state asks for about 290 of 10 463 data symbols and 2 250 function
   pointers.
2. B: `--check-state` says all 10 kept states load (frames 2500 to 19000).
3. B, `--from attack --stop-after won` (state of frame 7500): `attack` at 10601 and `won` at 15097, the frames of
   A's run. `--from rewards --stop-after repaired` (state of frame 15000): 16502, 17802 and 19063, the same.

### Replay from boot now and then

A state of an older build has the older build's past in it: everything before the state's frame ran on the old
code. A fix that changes what happens earlier (a level loaded differently, a value the game computes once at boot,
a table built at the main menu) is not in a run that starts from the state, and a bug the new code makes before
that frame does not show. So:

- iterate with `--from` (seconds to a few minutes);
- make **one full run from boot before every PR** (`python tools/playthrough.py`, which also makes the states again),
  and one whenever a fix touches what runs before the stage you test from;
- when a `--from` run fails in a way that makes no sense, `--refresh` first.

### Measured

2026-11-30, the playthrough's input, 640x360, software rasteriser:

1. Build A, one run from boot to `repaired` (11 stages, frame 19063, 314 s) made 10 states.
2. Build B: a log line and a new static in `CameraUpdate` (game code) and a new declaration in `include/types.h`
   (all 890 sources compiled again; 889 came out the same, so the link saw 2 changed objects). 21 s to build.
   Nothing in the map moved but three pooled float constants of the changed object; `--check-state` said all 10
   states load ("same layout").
3. B, `--from repair --stop-after repaired` (state of frame 17500): both stages at the frames of A's full run
   (17802, 19063), **46 s**. Twice: the `[state]` and `[script]` lines of frames 17501-19063 (16 442) identical
   between the two runs **and with A's straight run**.
4. B, `--from attack --stop-after won` (state of frame 7500, through the whole first fight): 147 s; 51 578 lines of
   frames 7501-15096 identical with A's straight run.
5. Refused, with the reason: B with a saved port array grown from 64 to 4096 entries (`sItems` in `port_uinav.cpp`:
   "4 of the state's 9769 data symbols are not at their address here; ?gCurY@@3MA is at another address"); a
   change in `RendBeginFrame`, where the main thread waits ("the function RendBeginFrame changed in this build, and
   a saved thread was in the middle of it"; the same state loads again once the change is undone);
   `playthrough.py --strict` with a state of A. Once something moved, it stays moved in later incremental links:
   make the states again.
6. Speed: incremental linking costs nothing measurable (to frame 5400 headless: 45.3/45.8 s non-incremental,
   46.3/45.8 s incremental); the exe is 6.4 MB instead of 3.7 MB.

So a fix in a stage now takes a rebuild (about 20 s) and a `--from` run (under a minute to a few minutes) instead of
a full replay from boot (18 minutes to the name entry, about 45 for the whole test, as the story stood then).

2026-12-01: headless test runs draw only one frame in 100 (`--draw-every`, `docs/playthrough.md`), which takes the
whole test back to about ten minutes. A state's pictures are then those of the last drawn frame, so the first
frames after a load show an old picture until the game has drawn it again (screenshots only: the game runs the same).
For a state whose pictures must be exact, save it with `--draw-every 1`.

## What is in the file

| Part | How |
|---|---|
| MEM1, MEM2, the hardware register page | whole, in 4 MB pieces (XPRESS-Huffman from Windows' compression API; an all-zero piece takes no space) |
| The game threads' stacks | the main thread and every `OSCreateThread` thread run on stacks at fixed addresses (`PORT_STACK_BASE`, 0xA0000000, 5 MB apart); the used part of each is saved, with the registers of the place where the thread waits |
| The game code's statics | every static of a source that does not include `port/port.h` goes into the exe sections `.savd`/`.savb` (`types.h` sets them); both are saved whole. Globals with `ORIG(...)` live in MEM1 anyway |
| The emulated console | the port's statics between `PORT_SAVED_BEGIN` and `PORT_SAVED_END` are in the same sections: OS heaps, arenas, alarms, thread table, the game clock, the scheduler's queues, queued interrupts, open disc files, VI counters and callbacks, the GX register files (BP, CP, XF) and FIFO state, the SDK's GX shadow state, AX voices, MIX and AXART state, the last controller sample, the frame counter, the `[state]` log's last values, the script-trace table |
| The port's fixed heap | `PortHostAlloc` (0xB0000000): the catalog copy, the loader's lists of what it converted in a level (`SirLoaderSetAllocator`), level-load bookkeeping and zlib streams, so a level that loads after the state, or is loading while it is taken, converts as in the straight run |
| Named blocks | the renderer's palette memory (`PortStateBlob`) |
| The renderer's pictures | the frame buffer and every frame-buffer copy, read back from the graphics device as RGBA (`PortGfxStateSave`): the next frame is made from them |
| The save folder | `game.msa`, `banner.bin` and `tmp\*`, as files. They are written back only into a `MONSTERLAB_SAVE` folder (tests); a player's own save folder is never touched by a load |

Not in the file, made again after a load: textures, shaders and vertex buffers of the renderer (decoded
again when first used); the depth buffer (the game clears it every frame); the audio effects' delay lines
(reverb, chorus and delay start from silence: sound only, the game does not read them); the sound device; the
window. The pictures are at the saving run's render size: a run that loads at another `--res` or `--msaa` says
so and draws its first frames without them.

Sizes: about 10 MB at the main menu, 22 to 27 MB in a level (at 640x360; the pictures grow with the render size).

Not written, with a log line saying why: while a Bink movie plays (use `--no-movies`), while the game has a
save file open, and at a frame that ends inside an interrupt of a paced run (save in `--fast` runs).

## How a load works

The process starts as usual (memory mapped, `main.dol` loaded, renderer started). Instead of running the
game's static initialisers and `main()`, `PortStateLoad` checks the header, puts the memory, stacks, sections
and blocks back, reopens the open disc files, and starts one Windows thread per saved game thread. Each
switches to its saved stack and continues at the place where the saved thread waited for the lock
(`Block` in `port_runtime.cpp`). The main thread continues inside `PortStateFrame`, where the saving run was
when it wrote the file, and returns from there into the game's frame loop.

Three things make that possible:

- **Fixed stacks.** A game thread's Windows thread switches to its slot's stack (`PortStackEnter`) and sets
  the thread's stack bounds and exception chain to match, as a fiber switch does. The exe's entry point
  (`PortEntry`) sets MSVC's buffer-overrun cookie to a constant before the C runtime starts, because the
  cookie is in every checked stack frame.
- **Statics by section.** Port sources are host state by default; what belongs to the emulated console is
  marked. Game sources are saved by default.
- **A scheduler that is data.** See the next section.

### Rules for port code

- A static in `src/port/` that the game's behaviour depends on belongs between `PORT_SAVED_BEGIN` and
  `PORT_SAVED_END` (file scope; function-local statics are hoisted). Handles, `FILE*`, C-heap pointers,
  options and anything read from the environment stay outside (`PORT_HOST_BEGIN`/`END` inside a saved
  region).
- Port buffers the game's state points into come from `PortHostAlloc`, not `malloc`.
- What must be made again in the new process (an open file) registers a function with `PortStateOnLoad`.
- Host memory outside the sections registers with `PortStateBlob`.
- `kVersion` in `port_state.cpp` changes when the file layout changes, and when a saved port structure changes its
  fields without changing its size (the layout check only sees addresses and sizes).
- Do not keep a pointer to a `static` function, or into the middle of a host static or string, in game memory or
  the port's heap (see "What a state needs"); in a saved static it is fine.

## The scheduler, and why unpaced runs now repeat

Before, the lock between game threads was a ticket lock on Windows primitives, and a thread of its own
delivered the "interrupts" (retrace, disc read done, alarms, AX frames) about once a millisecond of real
time. Which thread got the lock next, and at which poll of a game thread an interrupt arrived, depended on
real time. Two `--fast` runs with the same input drifted apart: `[state]` lines at different frames after a
few thousand frames, fights of different lengths.

Now the lock is handed on through a queue that only the lock holder changes. In an unpaced run (`--fast`,
`--fast-forward`) nothing else takes part: the running thread delivers what is due itself where it polls
(`OSGetTime`, `DVDGetDriveStatus`, a semaphore signal: `PortYield`), and when every thread waits, the last
one to wait moves the game clock to the next event and delivers it (`PortWaitChange`). The interrupt thread
only works in paced runs.

Two more sources of difference between runs were removed:

- `rand()`/`srand()` were the C runtime's, which keeps one state per thread and outside the game's memory.
  They are now the original's (one generator, state at 0x805FAE38: `PortRand`/`PortSrand` in `port_msl.cpp`, which `types.h` maps `rand`/`srand` to).
- The game seeds it from `time()`. In an unpaced run `time()` is a fixed date plus the game clock.

Paced runs (a window, real time) are as before: real time decides when the interrupt thread gets in.

## Exactness

`python tools/savestate_test.py` does this (run it after changing the state code): one straight run that saves a
state at each point N and takes a screenshot at N + 200; then, per point, a new process that loads the state and
runs to N + 200. Compared: every `[state]` and `[script]` log line of the frames between, and the screenshot
(640x360, software rasteriser), byte for byte.

Results (the playthrough's input, `PORT_SCRIPT_TRACE=1 PORT_STATE_LOG=1`):

| Point | Saved at | Compared at | Log lines | Picture | State file |
|---|---|---|---|---|---|
| main menu | 3200 | 3400 | 1001, identical | identical | 10.0 MB |
| village map | 5200 | 5400 | 1868, identical | identical | 22.1 MB |
| walking into the first enemy (the arena level loads after the state) | 7500 | 7700 | 1831, identical | identical | 22.1 MB |
| first battle, mid-fight | 10000 | 10200 | 1607, identical | identical | 26.5 MB |
| rewards screen (the village level loads after the state) | 16400 | 16600 | 1540, identical | identical | 26.7 MB |
| castle, Fuseless talking before the name entry | 29000 | 29200 | 662, identical | identical | 24.1 MB |

The playthrough itself is the longer check: `--from name` (state of frame 28500) passes the name entry stage at frame
29035, the frame the full run passes it at, in half a minute instead of 18.

There is no rendering noise to allow for: two straight runs of the same exe are identical too (checked to frame
5400: all 15,531 log lines, and the pictures at 3300 and 5400 byte for byte; three full playthroughs passed all 17
stages at the same frames). Before the frame buffer and its
copies were put into the state, a loaded run's picture differed from the straight run's in about 1 % of the
bytes by up to 3 levels, 200 frames later: the engine's feedback effects read the last frame's copies, and 8-bit
feedback never quite forgets. That is why they are in the file.

Also checked by hand: a paced (real-time) headless run saves and a paced run loads; a file that is no state is refused
with a message.

## Not done

- The words a state needs are found by looking at their values, so a texture word can still ask for a symbol or a
  function that then moves. Return addresses are found the same way: a leftover one in an uninitialised local of a
  waiting function asks for that function to be unchanged.
- **States across a full link** (after `--clean`, other flags, a moved symbol): they would need the saved function pointers and
  return addresses translated, which cannot be done safely by scanning memory (see "States across builds").
- The audio effects' delay lines and the depth buffer are not in the file (see above).
- Loading into a window (`--window --load-state`, also what F8 does) is written (the clock goes on from the state's game time
  in real time) but was not tested: the tests run headless.
