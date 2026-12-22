# Playthrough test

`python tools/playthrough.py` plays the first part of the game headless and checks that each step still happens.
`tools/smoke.py` only reaches the title and the main menu; this test covers the gameplay behind them.

## When to run it

Before every PR that changes gameplay: `src/game`, `src/engine`, `src/system`, `src/leaf`, `include/`, the loader or
runtime in `src/port`, or `config/RM7P4F/` (a rename can leave a function unresolved). Run `tools/smoke.py` first.

It is a local step, not a CI job: it needs the game data, which is never uploaded. It is a separate tool rather than a
`smoke.py` mode because it takes about ten minutes instead of about one, and has its own stages and options.

```powershell
python tools/playthrough.py
```

The game is found as for any run (`orig/RM7P4F`, `MONSTERLAB_DATA` or `--iso PATH`). About 10 minutes for a full run (620 s on 2026-12-01, 73 stages; with every frame drawn it takes over two hours), longer when other copies of the game
are running on the same machine.

Only one frame in 100 is drawn (`--draw-every 100`, `docs/port_runtime.md`): software drawing took most of the run and the
game never reads the pictures, so the frames, stages and log lines are the same as with every frame drawn. The drawn
frames still send each level and screen through the renderer, so a renderer crash there is still found; one that only a
particular frame triggers may not be. `--draw` draws every frame (hours for a full run): use it after changing the
renderer, or when a crash has to be seen on the frame it happens. A `--from` run draws the same way.

Leave the rendering in software: parallel runs on the graphics card can crash the display driver. `--gpu` is only for
problems that need the card.

## Starting in the middle: savestates

A run from boot writes a savestate every 1200 frames (wider apart when that would be more than 500 states) into `build/pc/states` and keeps, at its end, the newest one before
each stage (`index.json` lists them and the frame each stage passed at). Then:

```powershell
python tools/playthrough.py --from name                      # load the state before 'name', play to the end
python tools/playthrough.py --from attack --stop-after won    # only the first fight
```

The stages before the one named are shown as `(ok) ... [in the savestate]`. The run gets the same input list as a full run,
so from the state on it is the same run: unpaced runs repeat exactly (`docs/savestates.md`).

The states survive a rebuild: `--from` loads the states of the last full run into a later build when its layout is the same
(`tools/build_pc.py` links incrementally; the exe checks it, `docs/savestates.md`, "States across builds"), and says so:

```
  from the savestate of frame 17500 (build\pc\states\f017500.mlst; made by build 661DC164 (linked ...), same layout as this exe (...))
```

When the layout changed (a full link, a saved static that outgrew its room, a change in a function a saved thread waits in)
it stops with the reason, and `python tools/playthrough.py --refresh` (a full run; any run without `--from` does the same) makes
the states again. `--strict` loads only states of this very exe. So: fix, rebuild, `--from` the stage, repeat. A state of an
older build has the older code's past in it, so make **one full run from boot with the final exe before the PR**, and one
whenever a fix changes what runs before the stage you start from.
The states are 10 to 27 MB each (a full run writes about 60 and keeps under 20) and are never committed (`build/` is ignored).

## What it checks

First the link report: any game function linked as a stub (`build/pc/port_link.txt`) fails the test before the game
starts. Then one continuous run with `--to-menu --fast --no-audio --no-movies --no-ini --no-mods --draw-every 100` and an empty save folder
(`MONSTERLAB_SAVE` points into `build/playthrough/`, so your own saves are neither read nor written; the exe is copied
there as `ml_playthrough_<checkout folder>.exe`, so that stopping other runs by name, also another worktree's playthrough, does not end it). Rendering is
the headless default (WARP, the software rasteriser) at 640x360. Markers come from `PORT_SCRIPT_TRACE=1` (script calls), `PORT_STATE_LOG=1` (`[state]` lines) and the level
load messages, never from pictures.

| Stage | Passes when |
|---|---|
| boot | the splash screen script runs |
| menu | the menu level `castle_sea` is loaded and a screen is pushed |
| join | `StartQuest` and the Command Room level (`castle_communication`) |
| intro | briefing conversation, `village_level`, the coffin lands |
| mayor | Fuseless closes, the monster walks, the Mayor's conversation opens and closes |
| battle | `village_arena`, combat HUD, battle round 1 |
| attack | the first attack is chosen (`SetActionSelected`) |
| won | battle phase 8 (enemy defeated), results screen |
| rewards | rewards screen |
| repair | back in the village, `StartChallenge`, `LoadChallengeUI` |
| repaired | time-up, `DeinitChallenge`, health handed back |
| freemap | conversation closed, exploration HUD, a walk to the next node and arrival (the `map node` line of `PORT_STATE_LOG`) |
| battle2 | the walk up meets the second monster: `CombatPlaceholderEntry`, `village_arena`, combat HUD, battle round 1 |
| won2 | battle phase 8, results screen |
| awards | Combat Awards screen, `village_level` again, the next monster is spawned, exploration HUD |
| thanks | the Mayor's node, his conversation, `GotoCastleLocation`, the castle level, `HandleReturnToCastle`, the next `StartQuest` |
| name | Fuseless's lines in the castle, `EnterName_Init`: the scientist name entry screen (the first screen with a grid widget) |
| named | two letters typed on the keys (`EnterName_AddLetter`), the tick confirms: `EnterName_SaveNameToPlayerName`, `EnterName_Destroy`, Fuseless's welcome |
| igor | Fuseless's welcome, I.G.O.R. opens on its ingredients page and closes (`InitLabBooks`, `CloseBooks`, `DestroyLabBooks`), his second talk, `SetCastleAccess`, the castle HUD is free in the Command Room |
| hall | the Command Room's exit button: `castle_atrium` (the Grand Hall), the Dat-O-Saver talk opens and closes, the castle HUD is free |
| mechlab | the orange door: `castle_mechlab`, Fuseless's talk, `StartIngredientsSelection`: I.G.O.R.'s Select Ingredients page |
| ingredients | Select Ingredients: a key and a secondary ingredient go into the slots (`SelectKeyIngredient`, `SelectSecondaryIngredient`), the tick confirms (`ConfirmIngredientSelection`), `castle_welding` (the Weld-O-Tron) loads |
| weld | the Weld-O-Tron level starts (`RegisterExperimentSound`), its screens load (`LoadExperimentUI`), the instructions open (`SetInstructionsHeaderString`) and the right arrow turns to page 2 of 2 (`GetNextInstructionsString`, `IsLastPage`) |
| weldgun | the button after the instructions (`InstructionsExitted`): the experiment's screen is pushed (`PushExperimentUI`), the gun swings in (`UpdateWeldingGunIntroPos`, `InterpolateGunFromIntroPosition`) and gameplay begins with the gun off (`minigame_gameflow_control_gameplay_entry`, `WeldingGunOffUpdate`) |
| weldpass | the weld: B held from the moment the brush is over the trench (`WeldingGunOnUpdate`, `WeldingOverTrench`), the pointer follows `tools/playthrough_weld_path.txt` along the 64 seconds of seam, the experiment ends with SUCCESS! (`minigame_gameflow_control_success_outro_entry`, `SetFinalExperimentScore`) |
| weldback | A on the SUCCESS! screen (`GameFlowQuitGameDone`): the Mechanical Lab loads again (`LoadLevel`) and knows the experiment was won (`GetWonLastMinigame`, `GetRewardedItemId`) |
| reward | the results: the quality meter counts up (`minigame_gameflow_control_result_animate_quality_exit`), I.G.O.R. shows the part received, its arrow closes the book (`DestroyLabBooks`), a movie (`PlayMovie`, skipped) and Fuseless's talk (`StartConversationID`) |
| towercall | Fuseless sends the player to the Lightning Tower: his talk closes (`StopConversation`), `AddJournalEntry`, the castle HUD is free in the Workshop |
| hall2 | the Workshop's back button: `castle_atrium` (the Grand Hall) again, `SpawnRandomLightningBetweenNodes` |
| tower | the door on the Grand Hall's balcony (`IsCastleAccessBlocked`): `castle_operating_theatre` (the Lightning Tower), Fuseless's talk opens and closes, `SetGameProgressBitFlag` |
| constructor | the hologram in the Lightning Tower: `InitializeOperatingTable`, `CreateEmptyMonster` (the Monster Constructor), Fuseless's tutorial (`LT_SetTutorialText`); from here the pointer follows `tools/playthrough_cobbleshire_path.txt` |
| sticks | the stick tutorial: every body area picked with the stick (`LT_AllPartsForStickTutorialSelected`), `LT_ForceSelectPart`, `LT_MarkCurrentBodyPart` |
| head | the head first: stick up held while the arrow is clicked (`IncrementOption`, `LT_ForceSelectPart`) |
| parts | arms (stick right / left), legs (stick down) and torso (`LT_PartSelectionMatches`), Charge Monster: Fuseless asks for a name |
| charged | the "New Monster" banner: the name keyboard (`MPNameInput`), letters (`NameAddLetter`), the tick (`IsValidName`), `LightningTowerChargeMonster`, `SaveMonster` |
| deploy | Fuseless sends the player to the Command Room: `EndQuest`, `StartQuest`, `AddPlayerQuestReward` |
| command | the Lightning Tower's back button (`castle_atrium`), the floor disc (`castle_communication`, the Command Room), Fuseless's talk, `SetCastleAccess` |
| scope | the left monitor (the Trouble-Scope): `trouble_scope_map`, Cobbleshire picked (`SetNextRegion`), the monster to send (`Troublescope_Init`) |
| cobbleshire | the launch button: `Troublescope_SetCurrentMonster`, `village_level`, `ExplorationInit` |
| mayor2 | Cobbleshire again: the D-pad walks node to node (a key held 100 frames) to the town gate (`map node 954463866`): the Mayor's talk, I.G.O.R.'s quest log (`QuestLog_HasQuest`), MINUS closes it (`CloseBooks`) |
| patrol | RIGHT from the town gate walks into a patrolling monster: `village_arena`, battle round 1 |
| won3 | the patrol battle won (round 12), the Victory screen |
| awards3 | results, Combat Awards, `ExplorationInit` back in `village_level` |
| leo | after a wait (new patrols spawn after a battle), UP and RIGHT without stopping to Leo (`map node 230183137`): his talk, `StartSubQuest` |
| treasure | waiting at Leo until a patrol has passed, the walk to the Buried Treasure projector (`map node 878628534`, challenge A41D84B9): its talk, `StartChallenge`, the instructions, the digging (`DiggingRockPresent`) |
| dig | Buried Treasure won: 200-frame blocks of sideways remote strokes (`--accel R:`, scoops: `DiggingDecrementScoop`) and Nunchuk thrusts (`--accel N:`, the skulls: `DiggingDecrementRock`), `minigame_gameflow_control_success_outro_entry` |
| floodlight | the Success screen's arrow (a Floodlight found): `DeinitChallenge`, back on the projector's node, `CompleteJournalEntryStep` |
| robostart | the Robo-Evolver's instructions: the arrow, then the exit; the round timer counts down (`ExperimentBase_Update` passes the frame delta to the experiment's own update, PR #324) and three robots land, each with a symbol (`RobotEvolutionExperiment_RobotShowAnswer`) |
| robowin | each round the two robots whose symbol is not the one on the screen are smashed: the stick picks the robot (`RobotEvolution_UpdateSelection`: left, none for the middle, right) and a stroke of the remote down then up (`--accel R:0,-3.5` then `R:0,2.5`, 15 frames each) drops the smasher (`RobotEvolutionExperiment_SmasherHit`); `ROBO_SMASHES` in `tools/playthrough.py`. After the timer the round ends with SUCCESS! (`SetFinalExperimentScore`) |
| goofbot | the Success screen's A: back in the workshop, I.G.O.R. shows the part made (`GetRewardedItemId`, `PartQuery_SetPart`: a Goofbot v1.0 head) |
| goodwork | the part page's arrow: Fuseless's praise, `EndQuest` (the Robo-Evolver quest) |
| hall4, command2, scope2, cobbleshire3 | back to Cobbleshire: the Workshop's back button, the Grand Hall's floor disc, the Trouble-Scope, Cobbleshire, the launch button (no A on the landing node: it returns to the castle) |
| patrol2 | LEFT, UP, RIGHT toward the Mayor: `SaveCheckPoint` on the first move (crashed before #327), a patrol meets the walk two nodes below the Mayor's: `village_arena` |
| won4 | the patrol battle won in round 14 with A and the stick up (round 2 hung before #335) |
| awards4 | results, Combat Awards, `ExplorationInit` back on the map |
| mayor3 | RIGHT, UP, LEFT to the Mayor's node, A talks to him; Yes to dispersing the monsters: `StartQuest` (0/3 on the map) |
| mob1 | the Mayor's quest (counter 0/3): UP to the town gate, RIGHT; a town monster meets the walk: `village_arena` |
| mobwon1 | that battle won in round 12 (A on the first attack, the stick up) |
| repair1 | results, the Combat Awards screen's wrench (shown beside the arrow while the monster is damaged): Field Repair opens in town. Parts stay damaged between battles; without this the second town monster wins |
| mobcount1 | the instructions' arrow and exit, the stick up (the head) and swings until the time is up: 1/3 (`AssignFieldRepairHealthPointsToPlayer`, `QuestCounterUpdateNumber`) |
| mob2, mobwon2, mobcount2 | LEFT of the town gate: the second monster, won in round 8; Field Repair again (head, then arms): 2/3 |
| mob3, mobwon3, mobcount3 | the upper town: the third monster, won in round 11; results and Combat Awards |
| mayor4 | the Mayor waits at the town gate: his thanks, `EndQuest` (MINUS shows the quest log's "Speak with Mayor Neidervoten") |
| castle4 | to the landing node, A: the Command Room |
| hyper | the quest log says "Speak with Fuseless in his Workshop": the Grand Hall, the orange door, Fuseless offers the Hyper-Chopper (mechanical legs) |
| legsquest | Yes to the Hyper-Chopper: `StartQuest`, I.G.O.R. opens |
| sawpick | the Hyper-Chopper (the machine on the right): ingredients, `castle_saw` loads and its instructions open |
| sawstart, sawwin | 2 held, steering by tilting the remote (`TILT_LEFT` / `TILT_RIGHT`, `HYPER_CHOPPER_TILTS`) over the energy pads: SUCCESS! |
| legs | Gearwork Legs, Fuseless's praise, `EndQuest` |
| pumpkinoffer | the Workshop: Fuseless talks, Yes: the Pumpkin Panic quest (`StartQuest`, `AddJournalEntry`) |
| cobbleshire4 | the Grand Hall, the Command Room, the Trouble-Scope, Cobbleshire, the launch button |
| patrol5 | toward the town gate a patrol meets the walk, won by the battle driver; results, back on the map |
| mayor5 | the Mayor at the town gate: the pumpkin counter 0/8. A pumpkin on the way is not shaken and gets away (it froze the map before the loader converted the walking speed, PR #391) |
| pumpkin1 | a pumpkin LEFT of the gate: the remote shaken (`RSHAKE`), it dies (`PumpkinDeathExit`) |
| patrol6 | a patrol, beaten in round 4; results |
| pumpkin2 | a pumpkin walks into the monster: smashed, 2/8 |
| pumpkin3 | a pumpkin walks into the monster waiting on its node: shaken, 3/8 |
| pumpkin4 | since #621 the patrol on the node reaches the monster before a fourth pumpkin: the arena |
| patrol7, repair7 | a patrol (Eric VonCreepy) beaten by the battle driver (below); the wrench on Combat Awards (since #621 the awards come with the fourth A): Field Repair, then back on the map |
| pumpkin5 | the fifth pumpkin, shaken as it walks into the monster |
| pumpkin8 | the town walked with the remote shaking until the counter is full: `AddJournalEntry`, `QuestCounterCleanUp` ("Speak with Mayor Neidervoten") |
| mayor6 | the Mayor at the town gate: A, his confession, `EndQuest` (Pumpkin Panic) |
| castle5 | to the landing node, A: the Command Room |
| fusion | the Grand Hall, the orange door, a click on Fuseless: he offers the Fusion Compactor (a torso), Yes or No |
| torsoquest | Yes to the Fusion Compactor: `StartQuest`, I.G.O.R. closes (`CloseBooks`), the new machine opens its ingredients |
| torsopick | the Fusion Compactor: ingredients, the tick, `castle_reactor`, both instruction pages, the start button (`InstructionsExitted`) |
| hammer | strokes of the remote down then up (`--accel R:0,-3.5` / `R:0,2.5`, 15 frames each, every 60) hammer the loose bolts (`ReactorLeakManipulateFastener`); SUCCESS! A swing that is not made hammers nothing and the experiment fails (the wrapper `ReactorLeakManipulationDetected` read the hammer's byte result as a word, so every frame counted as a hit) |
| torsodone | A on SUCCESS!, the Truck Rig page (`GetRewardedItemId`), its arrow, Fuseless's praise, `EndQuest` |
| tscope | out of the castle through the Trouble-Scope (`Troublescope_Init`), the Cobbleshire map (`ExplorationInit`) |
| patrol1 | the first patrol battle, the walk to the Mayor: he sends you to the house on the hill (`StartQuest`, `AddJournalEntry`) |
| patrols | more patrol battles won by the battle driver, each with the results and a Field Repair; since #621 two patrols come to the monster, and the walk on to the node below the hill (left 600 frames later, where the fight is won) ends in the journal entry |
| residentula | since #621 no patrol comes to the foot of the hill: the repair after the last fight of `patrols` ends |
| mayorback | the walk back to the Mayor at node 954463866 (`StartConversationID`, `AddJournalEntry`), then down to the castle landing node |
| castle6 | A on the landing node, the Grand Hall, the orange door, a click on Fuseless: he talks of the Neverglades (`StartConversationID`) |
| neverglades | Yes: `StartQuest` (find Dr. Sonderbar), the talk ends (`StopConversation`) |
| swamp | the Command Room's left monitor, the Neverglades on the region map (`SetNextRegion`), the launch button: `swamp_level`, `ExplorationInit` |
| zig | the monster lands on the landing node: Zig (a scientist) talks (`StartConversationID`), A carries his lines (`StopConversation`) |
| swamppatrol | UP meets a patrol (Ambisagrus), won in round 8 with A and the stick up, results, Field Repair (`AssignFieldRepairHealthPointsToPlayer`) |
| zig2 | Zig's thanks, UP to the first forcefield node (`map node 387135989`): he talks of the forcefields, then the Electro-Trace instructions and start (`StartChallenge`, `minigame_gameflow_control_gameplay_entry`) |
| swtrace | Electro-Trace: the picture is picked at random, this run's is a spiral under three waves; `tools/playthrough_neverglades_trace_path.txt` (from the screen's white pixels, thinned and followed from the top left end to the spiral's centre, 3.5 px a frame) wins it first try (`SetFinalChallengeScore`) |
| swportal | the Success screen's A (`DeinitChallenge`): the forcefield is gone, the node is an Enter node and A walks to the pad beyond (`map node 1172547493`) |
| bugpatrol | UP onto the Bug Mashing node meets a patrol (Soulcrusher) first: the battle driver wins it (round 21), results, Field Repair |
| bugmash | Bug Mashing, the Neverglades' moving challenge: the monster's event (`+0x6B4`, converted by the loader) starts it, the instructions, the hand swats the bugs while the Nunchuk is swung (`tools/playthrough_neverglades_bug_path.txt`), the Success screen's A (`DeinitChallenge`), back on the map |
| trace2 | the second forcefield: A, Electro-Trace (the start frame picks the recorded picture) |
| bugmash2 | UP: Bug Mashing again, with the first one's input |
| trace3 | UP is blocked by a forcefield: Electro-Trace |
| bugmash3 | LEFT past the forcefield: Bug Mashing |
| trace4 | the next forcefield: Electro-Trace |
| bugmash4 | the moving challenge arrives by itself: Bug Mashing |
| bugmash4b | since #621 it comes back at once: Bug Mashing, won by the Bug Mashing driver (below), as are bugmash5, bugmash6, swampbug2, swampbug3, wreckbug1, search2, search3, search4 and pieces |
| trace4b | a short LEFT to the next forcefield: Electro-Trace |
| swpatrol2 | UP to the character node, RIGHT: a patrol, won by the battle driver; results, Field Repair |
| trace5 | the forcefield behind the patrol: Electro-Trace |
| zigdome | Zig's thanks at the dome (`AddJournalEntry`), then LEFT, LEFT, UP to `map node -210920438` |
| sonderbar | Dr. Sonderbar's talk: the quest to find her ends (`EndQuest`) and she asks for tree samples |
| samples | Yes: the tree samples quest starts (`StartQuest`, counter 0/5) |
| shrub1, shrub2 | down to the first tree and east to the second: Shrub Shakedown (below), tree samples 1/5 and 2/5 |
| ivor, bugmash5 | south to Ivor's talk; the moving challenge, Bug Mashing, on the way on |
| shrub3 | the third tree: sample 3/5; a journal entry and a new quest level |
| bugmash6, sonderbar2 | Bug Mashing again on the way back; Dr. Sonderbar wants five samples |
| ivortrap | Ivor's trap: a battle, won by the battle driver; results, Field Repair |
| handin | Dr. Sonderbar takes the samples: back in the castle's Command Room, the quest ends (`EndQuest`), on to the Bio-Chamber |
| biochamber, stitchin | through the Grand Hall to the Bio-Chamber: Dr. Sonderbar's next quest, the ingredients, the Stitch-O-Matic |
| stitch | the Stitch-O-Matic, played by its driver (below) and won |
| rootlegs | Part Received: Root Legs; the quest ends |
| derad | Dr. Sonderbar: spread the De-Radioactivator; the quest starts |
| swampback | back to the Neverglades through the Trouble-Scope |
| zigmeet | Zig asks for his ship; Dr. Sonderbar calls |
| leinad | a patrol, won |
| swampbug1 | the results and a Field Repair (since #621 the next patrol comes before a Bug Mashing) |
| spinecracker | Spinecracker, won |
| swampbug2 | Bug Mashing, won |
| swampbug3 | radioactive junctions walked over; another Bug Mashing, won |
| swampfight | a checkpoint and its patrol, won |
| zigship | Zig's crashed ship: crack the security codes |
| code1 | the four lights repeated on the pads |
| code2 | five lights |
| code3 | six lights: the ship opens |
| manuallabor | the radioactive spots that are left, all over the swamp: it is safe, the quest ends |
| transmitter | Zig lends the Metal Detector: find his transmitter pieces; the wreckage opens |
| wreck1, wreck2 | two checkpoint patrols beyond the wreckage, close fights, won with the driver's policies 3 and 345 |
| wreckbug1, search2..search4 | the junctions beyond walked, Bug Mashing on the way, won |
| pieces | three pieces found on the Search junctions |
| zigtimer, countdown, zigdone | a wait that lets the moving challenge pass, then two more against the clock; the quest ends |

`python tools/playthrough.py --list` prints the markers and deadlines. The stages' input goes to the exe as `--input-file build/playthrough/input.txt` (as options it passed Windows' 32k command line).

### The battle driver

A fight a fixed script can not win (the monster is hurt, the enemy picks its moves at random) is played by a driver in the
exe: a stage with `driver=("d@FROM-TO",)` writes `driver FROM-TO` into the input file, and in those frames
`PortBattleDriver` (port_runtime.cpp) plays the player's side. Each round, a frame into the choice (phase 1), it reads the enemy's
choice (a limb 0 to 3 is an attack) and our energy, and commits at once: a block with the first block action when an attack comes
and the energy is 2 or more, an attack with 4 or more, else a recharge (action kinds 1, 0 and 3/2 of the action table; legs and
jaw before the arms). It writes the action and limb into the fighter's choice (+0x38 / +0x40) and sets the player owner's done flag
(owner +4) the way the card UI does, so no stick or pointer input is needed (the UI picks its limb from where it was left,
which a script can not see). It prints `[state] frame N: battle result: victory` (or `defeat`) when the battle is over, which the
stage's marker waits for; the winner is the one the game itself recorded (`gBattle+0xA4C`, as its `IsCombatWon` reads it). `PORT_BATTLE_LOG=1` prints each round's numbers (the sides' action, limb, energy and limb hit points, our
usable cards) and the driver's decision. Any change to the driver changes the rounds, so the frames of every later stage move.

`FROM-TO:N` picks a policy: 1 (none given) as above, 2 blocks and saves energy, 3 attacks first when the energy allows, and 100 and up
play policy 2 with some choices replaced, picked by N and the round. For a close fight that all of them lose, try numbers from
a savestate just before it: the same number always plays the same fight.

### The Bug Mashing driver

The bugs walk at random, so recorded swats win only the round they were recorded in. In a `driver` window `PortBugMashDriver`
(port_bugmash.cpp) reads the bugs' positions, points the hand at where the nearest one will be, swings the Nunchuk when the hand is
there, and leaves bugs next to a curved target alone. `PORT_BUG_LOG=1` prints each landing.

### Shrub Shakedown

The tree challenge needs two things at once: the remote swung to shake items down (scripted as `RSTROKE`) and the Nunchuk
stick to move the catcher under them. The items are random, so in a `driver` window the driver also steers the stick: it
heads for the lowest item it can still reach and dodges the one kind that stuns the catcher. Only three trees can be
reached; the third sample leads on to Ivor's trap, which ends the quest.

### Stitch-O-Matic

Staples have to land on the guides along a scrolling wound, turned the same way, or the meter runs out; no fixed script
can do that. In a `driver` window `PortStitchDriver` (port_stitch.cpp) points the gun at the nearest guide it has not
stapled, twists the remote until the staple lies the guide's way, and swings the Nunchuk.

## Reading a failure

```
PLAYTHROUGH FAIL (180s): stage 'battle': not reached by frame 8100; waiting for 'load village_arena.sir'; last passed: mayor; log ends at frame 8101
```

The stages above the failed one passed. The last lines of the log without the script trace are printed below the
verdict; the whole log is `build/playthrough/run.log`. The other reasons are `crash at frame N` (the crash report is in the
log), `game stopped` (a `[port] STOP:` line: missing function, abort), `stalled` (no new frame for 90 s: a hang) and
`ended early` (the process vanished without a report: killed, or MSVC's stack check on a buffer overrun).

`--stop-after STAGE` ends the run after that stage while you work on it. `--check-log FILE` judges a saved log again,
which is the quick way to try new markers.

### The hang on the graphics card (worked around)

Before WARP became the headless default, about 4 of 12 runs stopped during the first battle (frames 7947, 8627, 10160)
with one core busy: `RingNext` (`src/port/port_gfx_d3d11.cpp`) waited without limit for a Direct3D event query that was
not reported. All of those runs shared an AMD card (RX 6800) with other running games.

The root cause is not established. The renderer's use of Direct3D was checked and no fault found: every use of the
device context during a run is serialised (`sGfxLock`), and a query is ended again only after it has signalled. With the
game alone on the card, 21 runs had no wait over 2 s. A driver problem under a shared card is the likely explanation, but
it was not reproduced: parallel runs on the card can crash the display driver.

The wait is now limited to 2 s. After that the buffer is mapped with DISCARD, which is safe whatever the GPU still
reads, and the run goes on. The log then has a line starting `gfx: no GPU mark for the`, with the query's result
(`0x00000001` = still not signalled) and the device state (`GetDeviceRemovedReason`, `0x00000000` = not removed). If you
see it, keep the log: those two values are what is missing to name the cause.

A stalled run therefore fails the test. `--retries N` still repeats one if you ask for it (the first run's log is then
in `build/playthrough/stall.log`).

## Adding a stage

Append a `Stage` to `STAGES` in `tools/playthrough.py`:

```python
Stage("lab", "walk back to the castle", 23000,                  # key, text, deadline frame
      [call("SomeScriptFunction", 20500), level("castle_lab", 20500)],   # markers, any order
      press=("A@20600-20606",), pointer=("960,540@20550",)),
```

- Frame numbers count from the start of the run; `--press` / `--pointer` syntax is in `docs/port_runtime.md`.
  Pointer positions are pixels of a 1920x1080 picture (the script scales them).
- A stage whose pointer must move takes `path="file"`: a file in `tools/` with `FRAME X Y` lines (1920x1080 pixels), given to the
  exe as `--pointer-path`; the pointer moves in straight lines between them. The Weld-O-Tron's file was computed from the seam
  tiles' cell maps: the brush (0.8 x 0.8 world units, placed at the camera's centre by the pointer at 1020,516) sweeps across
  the trench's width every 28 frames. Welds must cover about two thirds of the trench cells or the meter runs out, and the
  gun heats up while its brush is over plate, so B is only held once the brush has reached the trench.
  Since the weld lands under the pointer 1:1 (`WeldAimUnderPointer`, welding.cpp), the file holds where the brush went on the
  picture with the console's aim (it led the pointer by 1/0.7), so that the brush takes the same path as before.
- Markers: `call(name, after)`, `level(name, after)`, `state(label, regex, after)`. Give an `after` frame so that an
  earlier occurrence does not count. Many script functions (`target_node_selected`, `GetPerformFieldRepair`,
  `character_exploration_move_update`...) are polled every frame and prove nothing; check with `--check-log` on a run
  without your input that the marker does not appear.
- Leave a few hundred frames between the expected frame and the deadline. The timeline repeats closely but not to the
  frame (the battle intro camera's length varies, so the first attack lands at 10601 or 10901).
- A script function whose code is identical to another's is logged under one name for both.
- On the map, A is "interact": no stray A presses there.
- A savestate load ends the port's d-pad pointer mode. Input found by playing on from state to state therefore needs a
  `--pointer` entry (same position) at each frame a state was loaded, or the straight run walks differently.

## After a change of the random numbers

How long a room takes to load counts too: the particles draw numbers every frame. #637 (castle rooms preloaded from their packed files, a few
frames sooner) moved every patrol from `patrol` on. The playthrough therefore sets `PORT_PLAIN_PRELOAD=1`, which keeps the plain files
the route was recorded with; the game itself always uses the packed ones, so the playthrough does not cover that path.

Walks and patrols go with the run's random numbers. A change that shifts them (as #530 did: the controller no longer reports a low battery at random) is fixed stage by stage with `--from`: a later start (`SHIFTS`) dodges a patrol or draws the same Electro-Trace picture; the Robo-Evolver's smashes and the Hyper-Chopper's tilts are searched again; long walks are recorded step by step from savestates, with the battle driver on. The lights of Zig's ship (`code1`..`code3`) are drawn from the same numbers: read them from screenshots again and rewrite the pad walks.
