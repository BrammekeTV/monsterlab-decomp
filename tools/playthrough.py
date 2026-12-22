"""Headless playthrough test of the PC port: run it before opening a PR that changes gameplay.

    python tools/playthrough.py [--iso PATH] [--no-build] [--stop-after STAGE] [--seconds N] [--retries N] [--gpu] [--draw]
    python tools/playthrough.py --from STAGE [--stop-after STAGE]      (start at a stage, from a savestate)
    python tools/playthrough.py --refresh                              (one full run that makes the savestates again)
    python tools/playthrough.py --list
    python tools/playthrough.py --check-log FILE          (judge a saved log, run nothing)

Builds incrementally (tools/build_pc.py), fails at once if a game function is only a link stub,
then plays one continuous, unpaced run (no window, no sound, no movies, fixed random seed, empty
save folder) from boot through the story so far, with scripted --press and
--pointer input. Only every 100th frame is drawn (--draw draws them all): drawing in software takes most of the
time and the game does not read the pictures. A stage passes when its game-state markers show up in the log (script calls,
level loads and PORT_STATE_LOG lines, never pixels) before the stage's deadline frame. The game
is stopped at the first missed deadline, crash or stall, and as soon as the last marker is seen.
A stall (hang) fails the test; --retries N repeats a stalled run and names it in the verdict.
Prints one line per stage and a verdict; exits 0/1. The log is build/playthrough/run.log.
Needs the game in orig/RM7P4F, MONSTERLAB_DATA or --iso PATH.

Savestates (docs/savestates.md): a run from boot writes a state every 1200 frames (wider apart in a very long run) into build/pc/states and,
at its end, keeps the one each stage needs (index.json lists them). --from STAGE loads the newest state
before that stage and plays on from there with the same input: seconds instead of minutes. After a rebuild
the states of the last full run still load when the new exe has the same layout (the build links
incrementally; the exe checks it, --check-state): --from says which build made the state. When the layout
changed (a full link, a saved structure that changed size, a change in the code a saved thread waits in),
--from says why and asks for --refresh (one full run). --strict takes only states of this very exe.
Make a full run from boot before a PR anyway: a state of an older build can hide what the new code does
before the state's frame (docs/savestates.md, "States across builds").

Adding a later stage: append a Stage to STAGES with the input it needs (absolute frame numbers)
and one or more markers. See docs/playthrough.md.
"""
import argparse, glob, json, os, queue, re, shutil, subprocess, sys, threading, time, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PC = os.path.join(ROOT, "build", "pc")
OUT = os.path.join(ROOT, "build", "playthrough")      # the exe copy, its empty save folder and the log
# Its own name, with the checkout's folder in it: a `taskkill /IM monsterlab.exe` meant for another run, or for
# the playthrough of another worktree, must not end this one.
EXE = os.path.join(OUT, "ml_playthrough_" + re.sub(r"[^A-Za-z0-9]+", "_", os.path.basename(ROOT))[-24:] + ".exe")
LOG = os.path.join(OUT, "run.log")
INPUT = os.path.join(OUT, "input.txt")                 # the scripted input of the run (--input-file)
WIDTH, HEIGHT = 640, 360                              # small: headless runs draw in software (WARP)
DRAW_EVERY = 100                                      # draw one frame in this many (the renderer still sees every screen)
STALL = 90                                            # wall seconds without a new frame number
STATES = os.path.join(PC, "states")                   # savestates of the last run from boot (never committed)
INDEX = os.path.join(STATES, "index.json")
STATE_EVERY = 1200                                    # a run from boot writes a state at least every this many frames
STATE_MAX = 500                                       # the exe takes 512 --save-state (and the command line ends at 32k):
                                                      # a longer run spaces its states wider

FRAME = re.compile(r"^\[script\] .*frame (\d+)\)|^\[state\] frame (\d+):")


# A marker is (description, pattern, earliest frame). It is searched in every log line; its frame is the
# latest frame number the log has shown.
def call(name, after=0):
    """The script engine calls the function `name` at frame `after` or later."""
    return (f"call {name}", re.compile(r"^\[script\] " + name + r"\+0x"), after)


def level(name, after=0):
    """The level file `name`.sir is loaded and converted."""
    return (f"load {name}.sir", re.compile(r"^\[port\] " + name + r"\.sir header converted"), after)


def state(what, pattern, after=0):
    """A [state] line (PORT_STATE_LOG) matching `pattern`."""
    return (what, re.compile(r"^\[state\] frame \d+: " + pattern), after)


class Stage:
    def __init__(self, key, what, deadline, markers, press=(), pointer=(), path=None, accel=(), driver=()):
        self.key, self.what, self.deadline = key, what, deadline
        self.markers = markers                  # all must be seen (in any order; one log line counts once)
        self.press, self.pointer = press, pointer
        self.driver = driver                    # "d@FROM-TO": the battle driver plays the player's side in those frames
        self.accel = accel                      # --accel strokes of the remote or Nunchuk (docs/port_runtime.md)
        self.path_shift = 0                     # frames the path file is moved by SHIFTS
        self.path = path                        # a file in tools/ for --pointer-path: a pointer that moves ("FRAME X Y" lines)


# Frames are PortFrameDone counts. The timeline repeats (fixed seed); the deadlines leave a few hundred
# frames for small changes. Pointer positions are given in pixels of
# a 1920x1080 picture and scaled to the size the game renders at (WIDTH x HEIGHT).
# A on the map is "interact": no stray A presses there.

# The Robo-Evolver's smashes: (frame, the stick held from it for 50 frames: "" for the middle robot). Each round
# the robot whose symbol matches the screen is left alone and the other two are smashed.
# The matching robot is drawn at random each round (right, right, left, middle, right, middle, right, right, lef
# t, left, right, left, right here), so the list goes with the run's random numbers: re-record it when they shift.
ROBO_SMASHES = [(106800, "LEFT"), (106860, ""), (107120, "LEFT"), (107180, ""), (107440, ""), (107500, "RIGHT"),
                (107760, "LEFT"), (107820, "RIGHT"), (108080, "LEFT"), (108140, ""), (108400, "LEFT"), (108460, "RIGHT"),
                (108720, "LEFT"), (108780, ""), (109040, "LEFT"), (109100, ""), (109360, ""), (109420, "RIGHT"),
                (109680, ""), (109740, "RIGHT"), (110000, "LEFT"), (110060, ""), (110320, ""), (110380, "RIGHT"),
                (110640, "LEFT"), (110700, "")]

# The Hyper-Chopper's steering (frames of the run): the remote tilted left or right, 0.5 g, to drive over the energy
# pads and around the obstacles. Recorded by a search (a temporary energy probe in CastleSaw_GetMeter, 120 frames ahead, three choices per 40 frames); the track is
# chosen at random, so a change that moves the random numbers needs it recorded again (last: after #621).
HYPER_CHOPPER_TILTS = """
    TILT_LEFT@224665-224704 TILT_LEFT@224705-224744 TILT_LEFT@224745-224784 TILT_RIGHT@224785-224824
    TILT_RIGHT@224905-224944 TILT_RIGHT@224945-224984 TILT_LEFT@224985-225024 TILT_RIGHT@225385-225424
    TILT_LEFT@225425-225464 TILT_LEFT@225705-225744 TILT_LEFT@225745-225784 TILT_RIGHT@225785-225824
    TILT_RIGHT@225825-225864 TILT_LEFT@225985-226024 TILT_RIGHT@226105-226144 TILT_RIGHT@226145-226184
    TILT_LEFT@226185-226224 TILT_RIGHT@226305-226344 TILT_RIGHT@226345-226384 TILT_LEFT@226385-226424
    TILT_RIGHT@226465-226504 TILT_LEFT@226585-226624 TILT_RIGHT@226625-226664 TILT_LEFT@226665-226704
    TILT_LEFT@226705-226744 TILT_RIGHT@226745-226784 TILT_RIGHT@226785-226824 TILT_RIGHT@226825-226864
    TILT_RIGHT@226865-226904 TILT_RIGHT@226905-226944 TILT_RIGHT@226945-226984 TILT_LEFT@226985-227024
    TILT_LEFT@227065-227104 TILT_RIGHT@227105-227144 TILT_RIGHT@227185-227224 TILT_LEFT@227225-227264
    TILT_RIGHT@227305-227344 TILT_RIGHT@227345-227384 TILT_RIGHT@227385-227424 TILT_RIGHT@227425-227464
    TILT_RIGHT@227465-227504 TILT_LEFT@227505-227544 TILT_RIGHT@227665-227704 TILT_RIGHT@227705-227744
    TILT_LEFT@227745-227784 TILT_LEFT@227785-227824 TILT_RIGHT@227825-227864 TILT_RIGHT@227865-227904
    TILT_LEFT@227905-227944 TILT_LEFT@227945-227984 TILT_LEFT@228105-228144 TILT_LEFT@228145-228184
    TILT_LEFT@228185-228224 TILT_RIGHT@228225-228264 TILT_RIGHT@228265-228304 TILT_RIGHT@228305-228344
    TILT_RIGHT@228345-228384 TILT_RIGHT@228385-228424 TILT_RIGHT@228425-228464 TILT_LEFT@228465-228504
""".split()


STAGES = [
    Stage("boot", "boot to the splash screens", 2300,
          [call("ShowSplashScreen")]),
    Stage("menu", "title, A, main menu", 3500,                      # A@2600 is --to-menu's own
          [level("castle_sea"), call("UIScreen_Push", 2900)],
          press=("A@3000-3006",)),
    Stage("join", "Join Now loads the Command Room", 3900,
          [call("StartQuest", 3500), level("castle_communication", 3500)],
          press=("A@3600-3610",), pointer=("663,200@3500",)),
    Stage("intro", "village intro: briefing, village, coffin lands", 5100,
          [call("StartConversationID", 3700), call("StopConversation", 4000),
           level("village_level", 4000), call("SetCoffinLanded", 4300)],
          press=("A@4000-4006", "A@4200-4206")),
    Stage("mayor", "walk to the Mayor and hear them out", 6900,     # Fuseless's "don't return" first
          [call("StopConversation", 5400), call("StartConversationID", 5650), call("StopConversation", 6500)],
          press=("A@5300-5306", "A@5500-5506", "LEFT@5650-5700",
                 "A@6000-6006", "A@6200-6206", "A@6400-6406", "A@6600-6606")),
    Stage("battle", "meet the enemy, arena and combat HUD up", 8100,
          [level("village_arena", 7400), call("UpdateCombatHUD", 7400),
           state("battle round 1", r"battle phase \d+ round 1 ", 7400)],
          press=("UP@7250-7300", "UP@7450-7500")),
    Stage("attack", "tutorial lines, first attack chosen", 11500,
          [call("SetActionSelected", 10000)],
          press=("A@8500-9250/150", "STICK_UP@9450-13300", "A@9600-10400/200", "A@10600"),
          pointer=("1380,720@10500",)),
    Stage("won", "battle won, Victory screen", 16000,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 11000),
           call("SetUpCombatResultsScreen", 11000)],
          press=("A@10900-13300/150", "A@13500-14250/150", "A@14400-16000/150",
                 "STICK_UP@14300-15200", "STICK_UP@15500-16400")),
    Stage("rewards", "results continue, rewards screen", 16900,
          [call("SetUpCombatRewardsScreen", 16000)],
          pointer=("1430,940@16400",)),
    Stage("repair", "back in the village, Field Repair instructions, minigame starts", 18300,
          [level("village_level", 16500), call("StartChallenge", 16500), call("LoadChallengeUI", 17400)],
          press=("A@16500-17300/150", "A@17500", "A@17800"),
          pointer=("1400,790@17400", "1395,935@17700")),
    Stage("repaired", "Field Repair played to time-up, health handed back", 19300,
          [call("DeinitChallenge", 18500), call("AssignFieldRepairHealthPointsToPlayer", 18500)],
          press=("STICK_UP@18000-18300", "SWING@18300-19000")),
    Stage("freemap", "free on the village map: conversation closed, a walk works", 19900,
          [call("StopConversation", 19100),
           state("exploration HUD", r"hud machine 090B84CE \(depth 1\) state 0 ", 19100),
           call("target_node_changed", 19500), call("character_exploration_idle_entry", 19600),
           state("on the node right of the battle node", r"map node -1238753613 ", 19500)],
          press=("A@19150-19320/150", "RIGHT@19500-19550")),
    Stage("battle2", "walk up into the second monster, arena and combat HUD up", 20600,
          [call("CombatPlaceholderEntry", 19800), level("village_arena", 19800), call("UpdateCombatHUD", 19800),
           state("battle round 1", r"battle phase \d+ round 1 ", 19900)],
          press=("UP@19800-19850",)),
    # The second fight's length differs between runs (2300 to 4200 frames seen), so its input goes on until 26500:
    # A presses on the Victory screen with the pointer off its arrow do nothing. The screens after it start at 26700.
    Stage("won2", "second battle won, Victory screen", 26600,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 20600),
           call("SetUpCombatResultsScreen", 20600)],
          press=("A@20550-26500/150", "STICK_UP@20450-21350", "STICK_UP@21650-22550", "STICK_UP@22850-23750",
                 "STICK_UP@24050-24950", "STICK_UP@25250-26150"),
          pointer=("1380,720@20400",)),
    Stage("awards", "results continue, Combat Awards, back on the map with the next quest step", 27800,
          [call("SetUpCombatRewardsScreen", 26700), level("village_level", 26900),
           call("SpawnDatabaseMonsterAtNode", 26900),
           state("exploration HUD", r"hud machine 090B84CE \(depth 1\) state 0 ", 26900)],
          press=("A@26800", "A@27150"),                                 # the awards' arrow is not where the results' is
          pointer=("1430,940@26700", "1350,855@27050")),
    Stage("thanks", "walk to the Mayor, his thanks, the game returns to the castle", 29400,
          [state("on the Mayor's node", r"map node -369066522 ", 27500),
           call("StartConversationID", 28100), call("GotoCastleLocation", 28100),
           level("castle_communication", 28100), call("HandleReturnToCastle", 28100), call("StartQuest", 28100)],
          press=("LEFT@27500-27550", "A@28100", "A@28250-28700/150")),
    # In the castle Fuseless talks; his last line needs A. The pointer leaves the place of the name entry's confirm
    # button first, so the A presses that come after the screen opened do not confirm an empty name.
    Stage("name", "Fuseless in the castle, the scientist name entry screen opens", 30200,
          [call("EnterName_Init", 28500), call("MPNameInput", 28500),
           state("name entry HUD state", r"hud machine 96773521 \(depth 1\) state 20 ", 28500)],
          press=("A@29000-29900/150",), pointer=("960,1040@28900",)),
    # The letter keys are the cells of a grid widget: point at one, A types it. Then the green tick confirms.
    Stage("named", "type a name on the letter keys, confirm, Fuseless's welcome", 31300,
          [call("EnterName_AddLetter", 30300), call("EnterName_SaveNameToPlayerName", 30700),
           call("EnterName_Destroy", 30700), call("StartConversationID", 30800)],
          press=("A@30400", "A@30600", "A@30850"),
          pointer=("445,325@30300", "520,325@30500", "1370,880@30750")),
    # A carries Fuseless's welcome, the first look at I.G.O.R. (the lab book opens on its ingredients page and
    # closes again) and his second talk; then the Command Room is free.
    Stage("igor", "Fuseless's welcome, I.G.O.R. opens and closes, free in the Command Room", 32900,
          [call("InitLabBooks", 31300), call("LabBooks_Ingredients_RenderList_Generate", 31300), call("CloseBooks", 31300),
           call("DestroyLabBooks", 31300), call("SetCastleAccess", 31900), call("StopConversation", 32000),
           state("castle HUD free", r"hud machine 96773521 \(depth 1\) state 1 ", 32000)],
          press=("A@31000-32400/150",)),
    # The arrow in the Command Room points at its exit button (bottom left): the Grand Hall, where Fuseless
    # explains the Dat-O-Saver.
    Stage("hall", "leave the Command Room: the Grand Hall, the Dat-O-Saver talk", 33800,
          [level("castle_atrium", 32600), call("SetCurrentLocation", 32600), call("StartConversationID", 32700),
           call("StopConversation", 33200), state("castle HUD free", r"hud machine 96773521 \(depth 1\) state 1 ", 33350)],
          press=("A@32700", "A@33300"), pointer=("330,900@32600",)),
    # The orange door is the only one open (the green and the pink one answer IsCastleAccessBlocked). In the
    # Mechanical Lab Fuseless talks, then the experiment's "Select Ingredients" page of I.G.O.R. opens by itself.
    Stage("mechlab", "the orange door: the Mechanical Lab, Fuseless, Select Ingredients opens", 35000,
          [call("PreloadLevel", 33650), level("castle_mechlab", 33700), call("StopConversation", 34600),
           call("StartIngredientsSelection", 34600), call("InitLabBooks", 34600), call("UpdateSelectedIngredientsRecipe", 34600)],
          press=("A@33700", "A@34050-34650/150"), pointer=("570,765@33600",)),
    # Select Ingredients: the first slot opens the Key Ingredient list (the two starting items), its first cell
    # goes into the slot; the same for the second slot; the tick confirms and the experiment's level loads.
    Stage("ingredients", "pick a key and a secondary ingredient, confirm: the Weld-O-Tron level loads", 36700,
          [call("SelectKeyIngredient", 35000), call("LabBooks_Ingredients_RenderList_Generate", 35000),
           call("SelectSecondaryIngredient", 35600), call("ConfirmIngredientSelection", 36200),
           call("EndIngredientsSelection", 36200), level("castle_welding", 36300)],
          press=("A@35100", "A@35400", "A@35700", "A@36000", "A@36300"),
          pointer=("591,615@35000", "660,480@35300", "900,615@35600", "660,480@35900", "1305,921@36200")),
    # The experiment's level starts (the arc welder prop, the seam's tiles), its screens load and the
    # instructions open: the right arrow turns to page 2 of 2. (The button after it starts the experiment.)
    Stage("weld", "the Weld-O-Tron level starts, its instructions open, page 2", 37200,
          [call("RegisterExperimentSound", 36400), call("LoadExperimentUI", 36400), call("SetInstructionsHeaderString", 36400),
           call("GetNextInstructionsString", 36750), call("IsLastPage", 36750)],
          press=("A@36800",), pointer=("1146,954@36700",)),
    # The button right of the arrows leaves the instructions: the experiment's own screen (with the welding
    # meter, a 3D model widget) is pushed, the gun swings in and the gameplay state begins (gun off, B not held).
    Stage("weldgun", "leave the instructions: the experiment's screen, the gun swings in, gameplay begins", 37500,
          [call("InstructionsExitted", 37000), call("PushExperimentUI", 37000), call("UpdateWeldingGunIntroPos", 37000),
           call("InterpolateGunFromIntroPosition", 37000), call("minigame_gameflow_control_gameplay_entry", 37000),
           call("WeldingGunOffUpdate", 37000)],
          press=("A@37050",), pointer=("1380,954@36950",)),
    # The weld itself. B is held from the moment the brush is over the trench (over plate the gun heats up and breaks);
    # the pointer follows tools/playthrough_weld_path.txt, which sweeps the brush across the trench's width as the view
    # travels the 64 seconds of seam (welds must cover about two thirds of the trench or the meter runs out).
    Stage("weldpass", "the Weld-O-Tron: weld the whole seam, SUCCESS!", 41400,
          [call("WeldingGunOnUpdate", 37380), call("WeldingOverTrench", 40000),
           call("minigame_gameflow_control_success_outro_entry", 40900), call("SetFinalExperimentScore", 41200)],
          press=("B@37385-41300",), path="playthrough_weld_path.txt"),
    # A on the SUCCESS! screen: back to the Mechanical Lab, which knows the experiment was won.
    Stage("weldback", "A leaves the experiment: the Mechanical Lab again, the experiment counted as won", 41650,
          [call("GameFlowQuitGameDone", 41450), call("LoadLevel", 41450), call("GetWonLastMinigame", 41500),
           call("GetRewardedItemId", 41500)],
          press=("A@41450-41456",)),
    # The results: the quality meter counts up, then I.G.O.R. shows the part received (the Buckler Shield); its arrow
    # closes the lab book, a movie plays (skipped here) and Fuseless talks.
    Stage("reward", "the experiment's results, Part Received, its arrow: a movie and Fuseless's talk", 42200,
          [call("minigame_gameflow_control_result_animate_quality_exit", 41700), call("DestroyLabBooks", 42000),
           call("PlayMovie", 42000), call("StartConversationID", 42000)],
          press=("A@42000",), pointer=("1380,909@41950",)),
    # Fuseless: "Meet me in the Lightning Tower!" A carries his lines; then a journal entry and the Workshop is free.
    Stage("towercall", "Fuseless sends the player to the Lightning Tower, free in the Workshop", 42700,
          [call("StopConversation", 42300), call("AddJournalEntry", 42300),
           state("castle HUD free", r"hud machine 96773521 \(depth 1\) state 1 ", 42600)],
          press=("A@42300-42600/150",)),
    # The Workshop's back button (bottom left): the Grand Hall again.
    Stage("hall2", "the Workshop's back button: the Grand Hall", 42950,
          [level("castle_atrium", 42700), call("SpawnRandomLightningBetweenNodes", 42700)],
          press=("A@42700",), pointer=("354,894@42650",)),
    # The door up on the balcony (between the chandelier's arms) is the Lightning Tower's: Fuseless waits there.
    Stage("tower", "the balcony door: the Lightning Tower, Fuseless's talk, a journal entry", 44700,
          [call("IsCastleAccessBlocked", 43100), level("castle_operating_theatre", 43100), call("StartConversationID", 43300),
           call("StopConversation", 44400), call("SetGameProgressBitFlag", 44400)],
          press=("A@43150", "A@43600-44500/150"), pointer=("951,540@43100",)),
    # From here on the pointer follows tools/playthrough_cobbleshire_path.txt (a path keeps the --pointer list short).
    # The hologram in the middle of the Lightning Tower opens the Monster Constructor; Fuseless's tutorial starts.
    Stage("constructor", "the hologram: the Monster Constructor opens with an empty monster, Fuseless's tutorial", 45000,
          [call("InitializeOperatingTable", 44650), call("CreateEmptyMonster", 44650), call("LT_SetTutorialText", 44800)],
          press=("A@44700-44706",), path="playthrough_cobbleshire_path.txt"),
    # The stick tutorial: each body area is picked with the stick (up head, down legs, left/right arms).
    Stage("sticks", "the stick tutorial: every body area picked with the stick", 48300,
          [call("LT_AllPartsForStickTutorialSelected", 45400), call("LT_ForceSelectPart", 46900),
           call("LT_MarkCurrentBodyPart", 47900)],
          press=("A@44900-46106/200", "STICK_UP@46400-46420", "STICK_DOWN@46600-46620", "STICK_LEFT@46800-46820",
                 "STICK_RIGHT@47000-47020", "A@47200-49006/200")),
    # The head goes first ("Whoops. I want you to choose a head."): stick up held while the arrow is clicked.
    Stage("head", "stick up and the arrow: a head on the monster", 51800,
          [call("IncrementOption", 51600), call("LT_ForceSelectPart", 51600)],
          press=("A@49400-49406", "A@49800-49806", "STICK_UP@49900-50600", "A@50100-50106", "STICK_UP@50750-51250",
                 "A@50900-50906", "A@51350-51356", "STICK_UP@51450-52050", "A@51650-51656")),
    # The arms (stick right / left), the legs (stick down) and the torso (no stick), then Charge Monster.
    Stage("parts", "arms, legs and torso go on, Charge Monster asks for a name", 55700,
          [call("LT_PartSelectionMatches", 53200), call("LT_ForceSelectPart", 54800), call("LT_SetTutorialText", 54800)],
          press=("A@52200-52606/200", "A@52900-52906", "STICK_RIGHT@53100-53500", "A@53300-53306",
                 "STICK_LEFT@53600-54000", "A@53800-53806", "STICK_DOWN@54100-54500", "A@54300-54306",
                 "A@54850-54856", "A@55200-55206", "A@55400-55406", "A@55600-55606")),
    # The "New Monster" banner opens the name keyboard: two letters and the tick. The monster is charged and saved.
    Stage("charged", "the monster's name typed, the monster charged and saved", 57300,
          [call("MPNameInput", 56100), call("NameAddLetter", 56500), call("IsValidName", 56900),
           call("LightningTowerChargeMonster", 56900), call("SaveMonster", 56900)],
          press=("A@56100-56106", "A@56300-56306", "A@56600-56606", "A@56800-56806", "A@57000-57006")),
    # Fuseless: "head down to the Command Room"; the quest ends and the next one starts.
    Stage("deploy", "Fuseless sends the player to the Command Room: quest complete, a new quest", 58800,
          [call("EndQuest", 57800), call("StartQuest", 58000), call("AddPlayerQuestReward", 58200)],
          press=("A@57700-58706/200",)),
    # Back button to the Grand Hall, the floor disc down to the Command Room: Fuseless explains the Trouble-Scope.
    Stage("command", "the Grand Hall's floor disc: the Command Room, Fuseless's talk, the castle free", 63300,
          [level("castle_atrium", 59100), level("castle_communication", 59800), call("StartConversationID", 59900),
           call("SetCastleAccess", 61400)],
          press=("A@59100-59106", "A@59800-59806", "A@60700-63106/200")),
    # The left monitor is the Trouble-Scope: the region map, Cobbleshire, the monster to send, the launch button.
    Stage("scope", "the Trouble-Scope: the region map, Cobbleshire, the monster chosen", 65000,
          [level("trouble_scope_map", 63500), call("SetNextRegion", 64500), call("Troublescope_Init", 64500)],
          press=("A@63550-63556", "A@64400-64406")),
    Stage("cobbleshire", "the launch button: the monster lands in Cobbleshire", 66500,
          [call("Troublescope_SetCurrentMonster", 65300), level("village_level", 65300), call("ExplorationInit", 65300)],
          press=("A@65350-65356",)),
    # Cobbleshire again. The D-pad walks from node to node (a key held 100 frames); the town gate's node starts the
    # Mayor's talk about the stranger, then I.G.O.R.'s quest log opens; MINUS closes it.
    Stage("mayor2", "the walk to the town gate: the Mayor's talk, the quest log", 71800,
          [state("on the town gate's node", r"map node 954463866 ", 68700), call("StartConversationID", 68700),
           call("QuestLog_HasQuest", 69600), call("CloseBooks", 71500)],
          press=("LEFT@66650-66750", "UP@67050-67150", "RIGHT@67450-67550", "UP@67850-67950", "LEFT@68250-68350",
                 "UP@68700-68800", "A@69200-71100/150", "MINUS@71600-71606")),
    # Monsters patrol Cobbleshire's paths; one walking into the player starts a battle. RIGHT from the town gate meets one.
    Stage("patrol", "walk right into a patrolling monster: arena and battle round 1", 74000,
          [state("on the node above the town gate", r"map node 1129971232 ", 72450), level("village_arena", 72450),
           state("battle round 1", r"battle phase \d+ round 1 ", 72800)],
          press=("RIGHT@72450-72550",)),
    # Won in round 12 (78500); as in won2, A presses with the pointer off the Victory screen's arrow do nothing.
    Stage("won3", "the patrol battle won, Victory screen", 80900,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 74000), call("SetUpCombatResultsScreen", 74000)],
          press=("A@73650-80800/150", "STICK_UP@73700-74600", "STICK_UP@74900-75800", "STICK_UP@76100-77000",
                 "STICK_UP@77300-78200", "STICK_UP@78500-79400", "STICK_UP@79700-80600"),
          pointer=("1380,720@73500",)),
    Stage("awards3", "results, Combat Awards, back on the village map", 81700,
          [call("SetUpCombatRewardsScreen", 80900), level("village_level", 81300), call("ExplorationInit", 81300)],
          press=("A@81000", "A@81350"),
          pointer=("1430,940@80900", "1350,855@81250")),
    # New patrols spawn after the battle; walking at once runs into one. Waiting until 82850 and not stopping on the
    # way (UP, then RIGHT as soon as the walk reaches the junction) gets to Leo the inventor without a battle.
    # His talk starts the sub-quest of his challenges.
    Stage("leo", "the walk to Leo: his talk, his sub-quest starts", 84700,
          [state("on Leo's node", r"map node 230183137 ", 81600), call("StartConversationID", 83300),
           call("StartSubQuest", 84000), call("AddJournalEntry", 84000)],
          press=("UP@81480-81580", "RIGHT@81680-81780", "A@83400", "A@83600-84300/150")),
    # Leo's first challenge, Buried Treasure, is the projector east of the junction below him. A patrol passes the
    # junction next to Leo: the walk starts at 87200 (SHIFTS), between two passes (the menus' particle effects draw random
    # numbers since the loader converts them, which moved the patrols: 300 frames later one meets the walk at the
    # first junction, 300 earlier another does). The projector's talk, then the instructions' right arrow and the
    # start button.
    Stage("treasure", "the walk to the Buried Treasure projector: its talk, the instructions, the digging starts", 90750,
          [state("on the projector's node", r"map node 878628534 .*challenge A41D84B9", 88400),
           call("StartChallenge", 89050), call("SetInstructionsHeaderString", 89050),
           call("minigame_gameflow_control_gameplay_entry", 90050), call("DiggingRockPresent", 90050)],
          press=("LEFT@86800-86900", "RIGHT@87200-87300", "DOWN@87600-87700", "RIGHT@88000-88100", "RIGHT@88400-88500",
                 "A@89050", "A@89250-89650/200", "A@89950", "A@90250"),
          pointer=("1395,786@89850", "1389,936@90150")),
    # Digging, four layers in 30 s. A sideways stroke of the remote (2.5 g for a quarter second each way) is a scoop;
    # after 5 to 12 scoops a skull blocks the shovel, and six thrusts of the Nunchuk (a quarter second at 3.5 g up
    # past gravity, then down: its down-axis recognizer wants more than 40) crush it. A stroke keeps the shovel
    # animating, which shuts out the thrusts, so the input alternates 200 frames of each.
    Stage("dig", "Buried Treasure: scoops, the skulls crushed, the treasure found", 92050,
          [call("ShovelDirection", 90650), call("DiggingDecrementScoop", 90650), call("DiggingDecrementRock", 90650),
           call("minigame_gameflow_control_success_outro_entry", 90650)],
          accel=tuple(a for t in range(90650, 92250, 400) for a in (
              f"R:-2.5,-1@{t}-{t + 199}/30x15", f"R:2.5,-1@{t + 15}-{t + 199}/30x15",
              f"N:0,-3.5@{t + 200}-{t + 399}/30x15", f"N:0,2.5@{t + 215}-{t + 399}/30x15"))),
    # The Success screen (a Floodlight found, 3000 points): its arrow ends the challenge (DeinitChallenge deletes its
    # arrays with the runtime's __destroy_new_array) and the map comes back, on the projector's node; the quest log
    # ticks a step of Leo's quest.
    Stage("floodlight", "Buried Treasure's Success screen, back on the village map", 92650,
          [call("SetFinalChallengeScore", 91450), call("DeinitChallenge", 92050),
           state("back on the projector's node", r"map node 878628534 ", 92100), call("CompleteJournalEntryStep", 92100)],
          press=("A@92150",), pointer=("1320,855@92050",)),
    # Leo's next challenge, Electro-Trace, is the projector north of the junction west of the Buried Treasure path:
    # LEFT, UP, LEFT and UP the moment the walk reaches that junction (stopping there lets a patrol catch up). Its
    # talk, the instructions' right arrow and the start button.
    Stage("electro", "the walk to the Electro-Trace projector: its talk, the instructions, the tracing starts", 94610,
          [state("on the projector's node", r"map node 858983087 .*challenge 5D664B82", 93110),
           call("StartChallenge", 93310), call("SetInstructionsHeaderString", 93310),
           call("minigame_gameflow_control_gameplay_entry", 94410)],
          press=("LEFT@92160-92260", "UP@92560-92660", "LEFT@92960-93020", "UP@93035-93160",
                 "A@93363", "A@93810", "A@94110"),   # 93363: the frame decides which picture the challenge picks
          pointer=("1395,786@93710", "1389,936@94010")),
    # Electro-Trace: hold A and follow the green spiral with the pointer (tools/playthrough_electrotrace_path.txt,
    # 12 s from end to end). It is won when 95% of the line's pixels are covered; more than 0.4 s off the line
    # fails a try. The win cannot come before the tracing is done (it came at the first touch while the tuning
    # floats were left big-endian).
    Stage("trace", "Electro-Trace: the line traced, the challenge won", 95510,
          [call("minigame_gameflow_control_success_outro_entry", 95110), call("SetFinalChallengeScore", 95110)],
          press=("A@94550-95320",), path="playthrough_electrotrace_path.txt"),
    # The Success screen (Scrap Iron found): its arrow ends the challenge and the map comes back on the projector.
    Stage("scrapiron", "Electro-Trace's Success screen, back on the village map", 96210,
          [call("DeinitChallenge", 95510), state("back on the projector's node", r"map node 858983087 ", 95510)],
          press=("A@95710",), pointer=("1320,855@95610",)),
    # Back to Leo (DOWN, RIGHT, UP, RIGHT, each held as the walk reaches the junction: standing at one lets a
    # patrol catch up). His talk ends his sub-quest (EndQuest).
    Stage("leo2", "the walk back to Leo: his talk, his sub-quest ends", 97010,
          [state("on Leo's node", r"map node 230183137 ", 96210), call("StartConversationID", 96360),
           call("EndQuest", 96810)],
          press=("DOWN@95860-95910", "RIGHT@95910-95990", "UP@96000-96070", "RIGHT@96110-96170", "A@96410-96910/150")),
    # A talks to him again: the node's conversation (his idle line). character_conversation_entry passes the node's
    # conversation id to StartConversationID; with a constant 1 the game waited forever after his sub-quest.
    Stage("leo3", "Leo's idle line from the map node, back to exploring", 97510,
          [call("character_conversation_entry", 97010), call("SetNpcLineID", 97010), call("StopConversation", 97110),
           call("character_conversation_exit", 97110)],
          press=("A@97010", "A@97160")),
    # Home: the castle is reached from the node the monster landed on (-1355730958). Wait on Leo's node until the
    # patrols have passed (98810), then a fresh press of each direction from just before each junction (a held key
    # does not carry on past one): LEFT, DOWN x6, LEFT, DOWN x2, RIGHT.
    Stage("homeward", "the walk from Leo back to the landing node", 100060,
          [state("on the landing node", r"map node -1355730958 ", 99810)],
          press=("LEFT@98860-98930", "DOWN@98950-99020", "DOWN@99062-99132", "DOWN@99134-99204",
                 "DOWN@99242-99312", "DOWN@99303-99373", "DOWN@99431-99501", "LEFT@99479-99549",
                 "DOWN@99638-99708", "DOWN@99701-99771", "RIGHT@99870-99940")),
    # A on the landing node leaves Cobbleshire: the castle's Command Room loads.
    Stage("castle3", "the landing node's A: back in the castle's Command Room", 101110,
          [call("LoadLevel", 100110), level("castle_communication", 100110)],
          press=("A@100110",)),
    # The Command Room's exit button: the Grand Hall. Fuseless stands by the orange door; his Talk box is where he is
    # drawn since #320 (the hover pick read his position big-endian before). He offers to teach a new monster part:
    # Yes, a journal entry, his last line.
    Stage("hall3", "the Command Room's exit: the Grand Hall again", 100910,
          [call("PreloadLevel", 100710), level("castle_atrium", 100710)],
          press=("A@100710",), pointer=("330,900@100610",)),
    Stage("professor", "Fuseless in the Grand Hall: Yes to learning a new monster part, a journal entry", 101910,
          [call("StartConversationID", 101310), call("AddJournalEntry", 101460), call("StopConversation", 101710)],
          press=("A@101310", "A@101460", "A@101710"), pointer=("711,795@101110", "1290,594@101390")),
    # The orange door: the Workshop. Fuseless talks (the Mechanical Head, from Leo's C-Clamp recipe), a journal
    # entry, then I.G.O.R.'s Select Ingredients page opens by itself.
    Stage("workshop2", "the orange door: the Workshop, Fuseless's talk, Select Ingredients opens", 103610,
          [level("castle_mechlab", 102010), call("StartConversationID", 102110), call("AddJournalEntry", 103010),
           call("StopConversation", 103210), call("StartIngredientsSelection", 103310), call("InitLabBooks", 103310)],
          press=("A@102010", "A@102310-103260/150"), pointer=("534,750@101910", "960,1020@102110")),
    # That I.G.O.R. page belongs to the Robo-Evolver (the Mechanical Head experiment; no recipe for it yet: Leo's C-Clamp
    # is an arm, kind 4). Back out, click the Robo-Evolver (the machine on the left), pick the Floodlight and the Bent
    # Screw, confirm: the experiment's level loads and its instructions open.
    Stage("robo", "the Robo-Evolver: Floodlight + Bent Screw, the experiment's level and instructions", 105910,
          [call("StartIngredientsSelection", 103910), call("SelectKeyIngredient", 104210), call("SelectSecondaryIngredient", 104710),
           call("ConfirmIngredientSelection", 105210), call("EndIngredientsSelection", 105210), level("castle_robot_evolution", 105310),
           call("LoadExperimentUI", 105310)],
          press=("A@103510", "A@103910", "A@104310", "A@104560", "A@104810", "A@105060", "A@105310"),
          pointer=("525,939@103410", "240,660@103810", "591,615@104210", "870,480@104460", "900,615@104710",
                   "681,480@104960", "1305,921@105210")),
    # The instructions' arrow, then their exit: three robots come out, each shows a symbol and the screen below shows
    # one; the round timer (70 s) counts down with the frame delta (ExperimentBase_Update passes it to RobotEvolution_UpdateGame, PR #324).
    Stage("robostart", "the Robo-Evolver's instructions closed, the robots come out", 106910,
          [call("InstructionsExitted", 106210), call("minigame_gameflow_control_gameplay_entry", 106514),
           call("RobotEvolutionExperiment_RobotLanded", 106560), call("RobotEvolutionExperiment_RobotShowAnswer", 106610)],
          press=("A@105910", "A@106210"), pointer=("1146,954@105860", "1380,954@106160")),
    # The robots whose symbol is not the one on the screen are smashed: the stick picks the robot (left, none for the
    # middle one, right; RobotEvolution_UpdateSelection) and a stroke of the remote down then up drops the smasher (the spike recognizer
    # at +0x35C). Every smash scores; the round after the timer ends goes to the Success screen.
    Stage("robowin", "the Robo-Evolver won: the wrong robots smashed until the timer ends, Success", 111410,
          [call("RobotEvolutionExperiment_SmasherHit", 107310), call("RobotEvolutionExperiment_RobotGameOver", 107510),
           call("minigame_gameflow_control_success_outro_entry", 110700), call("SetFinalExperimentScore", 110800)],
          press=tuple(f"STICK_{d}@{f}-{f + 50}" for f, d in ROBO_SMASHES if d),
          accel=tuple(a for f, d in ROBO_SMASHES for a in (f"R:0,-3.5@{f + 5}-{f + 19}", f"R:0,2.5@{f + 20}-{f + 34}"))),
    # The Success screen's A: back in the workshop, I.G.O.R. shows the part the experiment made (a Goofbot v1.0 head).
    Stage("goofbot", "back in the workshop, the Robo-Evolver's part received", 113410,
          [call("GameFlowQuitGame", 112857), level("castle_mechlab", 112865), call("GetWonLastMinigame", 112898),
           call("GetRewardedItemId", 112898), call("PartQuery_SetPart", 112898)],
          press=("A@112760",)),
    # The part page's arrow: Fuseless's last line of the Robo-Evolver quest ("Excellent work!"), the quest ends.
    Stage("goodwork", "the part page closed: Fuseless's praise, the Robo-Evolver quest ends", 118910,
          [call("StartConversationID", 114610), call("StopConversation", 116510), call("EndQuest", 116510)],
          press=("A@114560", "A@116560-118510/150"), pointer=("1380,915@114530",)),
    # Back to Cobbleshire: the Workshop's back button, the Grand Hall's floor disc, the Trouble-Scope (left monitor),
    # Cobbleshire on the region map, the launch button. No A on the landing node: it is "Return to Castle".
    Stage("hall4", "the Workshop's back button: the Grand Hall", 120410,
          [level("castle_atrium", 119560)],
          press=("A@119560",), pointer=("354,894@119520",)),
    Stage("command2", "the floor disc: the Command Room", 123310,
          [level("castle_communication", 120960)],
          press=("A@120960", "A@121810-123210/200"), pointer=("960,936@120920",)),
    Stage("scope2", "the Trouble-Scope: the region map, Cobbleshire, the monster page", 126210,
          [level("trouble_scope_map", 123460), call("SetNextRegion", 124810), call("Troublescope_Init", 124810)],
          press=("A@123460", "A@124810", "A@125410"), pointer=("300,450@123420", "1065,900@124720")),
    Stage("cobbleshire3", "the launch button: the third visit to Cobbleshire (quest: speak with the Mayor)", 127510,
          [call("Troublescope_SetCurrentMonster", 126360), level("village_level", 126360), call("ExplorationInit", 126360)],
          press=("A@126360",), pointer=("1434,954@126320",)),
    # The way to the Mayor (LEFT, UP, RIGHT, ...): the first move saves a checkpoint (SaveCheckPoint; it crashed
    # before #327) and a patrolling monster meets the walk two nodes below the Mayor's.
    Stage("patrol2", "the walk toward the Mayor: a checkpoint, a patrol, the arena", 129410,
          [call("SaveCheckPoint", 127560), level("village_arena", 128310), state("battle round 1", r"battle phase \d+ round 1 ", 128310)],
          press=("LEFT@127560-127660", "UP@127960-128060", "RIGHT@128360-128460")),
    # Won in round 14 with A and the stick up (round 2 hung before #335: the charge window ran on garbage time).
    Stage("won4", "the patrol battle against Tammer Terror won, Victory screen", 134910,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 131000), call("SetUpCombatResultsScreen", 131000)],
          press=("A@128760-140810/150",) + tuple(f"STICK_UP@{t}-{t + 900}" for t in range(128810, 139911, 1200)),
          pointer=("1380,720@128710",)),
    Stage("awards4", "results, Combat Awards, back on the village map", 141910,
          [call("SetUpCombatRewardsScreen", 140960), level("village_level", 141310), call("ExplorationInit", 141310)],
          press=("A@140960", "A@141310"), pointer=("1431,939@140920", "1350,855@141260")),
    # UP, LEFT to the Mayor's node; A talks to him (the node does not start it). He asks to disperse the monsters:
    # Yes starts his quest (0/3 on the map).
    Stage("mayor3", "the Mayor: Yes to dispersing the monsters, his quest starts", 151410,
          [state("on the Mayor's node", r"map node -369066522 ", 142610), call("character_conversation_entry", 144460),
           call("StartQuest", 150460), call("StopConversation", 150710)],
          press=("RIGHT@142210-142310", "UP@142610-142710", "LEFT@143010-143110", "A@144460", "A@146960-149510/150", "A@150460", "A@150710"),
          pointer=("1200,594@150420",)),
    # The Mayor's quest: monsters in the town (its counter, top left, 0/3). UP to the town gate, RIGHT: one meets the
    # walk on the next node. (The A presses on the Mayor's node after his talk do nothing; they were in the run.)
    Stage("mob1", "through the town gate: the first of the Mayor's monsters, the arena", 154910,
          [state("right of the town gate", r"map node 1129971232 ", 154210), level("village_arena", 154210),
           state("battle round 1", r"battle phase \d+ round 1 ", 154210)],
          press=("A@150860-152510/150", "UP@153460-153560", "RIGHT@154210-154310")),
    # Won in round 13, at 163972 (A on the first attack, the stick up); the A presses before 156910 were not there.
    Stage("mobwon1", "the first town monster beaten, Victory screen", 164910,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 158910), call("SetUpCombatResultsScreen", 158910)],
          press=("A@156960-162810/150", "A@162960-169810/150")
                + tuple(f"STICK_UP@{t}-{t + 900}" for t in range(157010, 161811, 1200))
                + tuple(f"STICK_UP@{t}-{t + 900}" for t in range(163010, 169011, 1200)),
          pointer=("1380,720@156920", "1380,720@162920")),
    # Parts stay damaged between battles: with no repair the second town monster wins (round 32). The Combat Awards
    # screen has a wrench beside its arrow while the monster is damaged: Field Repair, in the town.
    Stage("repair1", "results, the awards screen's wrench: Field Repair opens in town", 170910,
          [call("SetUpCombatRewardsScreen", 169910), call("StartChallenge", 170310),
           call("SetInstructionsHeaderString", 170310)],
          press=("A@169960", "A@170310"), pointer=("1431,939@169920", "570,849@170260")),
    # The instructions' arrow and exit; the stick up picks the head, swings repair it until the time is up.
    Stage("mobcount1", "the head repaired, back in town: the quest counter 1/3", 173610,
          [call("AssignFieldRepairHealthPointsToPlayer", 172410), call("QuestCounterUpdateNumber", 172810)],
          press=("A@171360", "A@171610", "STICK_UP@171760-172060", "SWING@172010-172810"),
          pointer=("1395,786@171330", "1389,936@171510")),
    Stage("mob2", "left of the town gate: the second monster, the arena", 174410,
          [state("left of the town gate", r"map node -1814248126 ", 173310), level("village_arena", 173310),
           state("battle round 1", r"battle phase \d+ round 1 ", 173710)],
          press=("LEFT@173260-173360",)),
    # The stick right, not up: the head's attack works once in this battle and then only the recharge is left. The
    # stick is pushed for every other A, so the right arm's attack (choice 140) is picked when it is ready and the
    # head's (4E) when it is not: since #621's random numbers it wins in round 8, at 178984.
    Stage("mobwon2", "the second town monster beaten (round 8), Victory screen", 178910,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 174410), call("SetUpCombatResultsScreen", 174410)],
          press=("A@173960-178810/150", *(f"STICK_RIGHT@{t - 60}-{t + 10}" for t in range(174110, 178810, 300))),
          pointer=("1380,720@173910",)),
    # The wrench again; the head first, then the arms.
    Stage("mobcount2", "results, Field Repair, back in town: the quest counter 2/3", 182510,
          [call("StartChallenge", 179260), call("AssignFieldRepairHealthPointsToPlayer", 181410),
           call("QuestCounterUpdateNumber", 181810)],
          press=("A@178960", "A@179260", "A@180260", "A@180510", "STICK_UP@180910-181210", "SWING@180960-181860",
                 "STICK_LEFT@181410-181560", "STICK_RIGHT@181610-181760"),
          pointer=("1431,939@178910", "570,849@179210", "1395,786@180210", "1389,936@180410")),
    # Up into the upper town; no monster passes the node above it for a while, one waits left of it.
    Stage("mob3", "the upper town: the third monster, the arena", 188710,
          [state("on the third monster's node", r"map node -1800339109 ", 187810), level("village_arena", 187810),
           state("battle round 1", r"battle phase \d+ round 1 ", 188210)],
          press=("UP@182260-182360", "UP@182660-182760", "UP@183360-183460", "RIGHT@184260-184360",
                 "UP@184660-184760", "UP@185060-185160", "LEFT@187880-187940")),
    Stage("mobwon3", "the third town monster beaten (round 11), Victory screen", 194910,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 188910), call("SetUpCombatResultsScreen", 188910)],
          press=("A@188610-198810/150",) + tuple(f"STICK_UP@{t}-{t + 900}" for t in range(188660, 198010, 1200)),
          pointer=("1380,720@188560",)),
    Stage("mobcount3", "results, Combat Awards, back in town with all three beaten", 200410,
          [call("ExplorationInit", 199210), call("QuestCounterUpdateNumber", 199510)],
          press=("A@198960", "A@199310"), pointer=("1431,939@198910", "1350,849@199260")),
    # Back to the town gate, where the Mayor waits now ("Speak with Mayor Neidervoten"; MINUS twice shows and closes
    # the quest log). His thanks end the quest.
    Stage("mayor4", "the Mayor at the town gate: his thanks, the quest ends", 205710,
          [state("on the town gate's node", r"map node 954463866 ", 204010), call("StartConversationID", 204510),
           call("EndQuest", 205110)],
          press=("RIGHT@200380-200440", "DOWN@200770-200830", "DOWN@201160-201220", "DOWN@201550-201610",
                 "DOWN@201940-202000", "A@202410", "A@202810", "MINUS@203510-203516", "MINUS@203860-203866",
                 "UP@204110-204170", "A@204610")),
    # A on the Mayor repeats his "return to the Castle" line (the last A@206910 closes it); then to the landing node.
    Stage("castle4", "back to the landing node and the castle's Command Room", 210910,
          [state("on the landing node", r"map node -1355730958 ", 209510), level("castle_communication", 209960)],
          press=("A@205110-206610/200", "A@206910", "DOWN@207180-207240", "DOWN@207570-207630", "DOWN@207960-208020",
                 "LEFT@208350-208410", "DOWN@208740-208800", "DOWN@209130-209190", "RIGHT@209520-209580", "A@209960")),
    # The quest log: "Speak with Fuseless in his Workshop". The Grand Hall, the orange door, Fuseless: the next
    # experiment, the Hyper-Chopper (mechanical legs).
    Stage("hyper", "the Workshop: Fuseless offers the Hyper-Chopper", 216310,
          [level("castle_atrium", 212360), level("castle_mechlab", 213660), call("StartConversationID", 215560)],
          press=("MINUS@211710-211716", "MINUS@212110-212116", "A@212360", "A@213660", "A@213910-215410/150",
                 "A@215610", "A@215810-216310/150"),
          pointer=("330,900@212260", "534,750@213560", "960,1020@213760", "954,810@215510")),
    # Yes to the Hyper-Chopper: its quest starts and I.G.O.R. opens on another machine's page ("no recipes").
    Stage("legsquest", "Yes: the Hyper-Chopper quest starts, I.G.O.R. opens", 217410,
          [call("StartQuest", 215760), call("StartIngredientsSelection", 215810)],
          press=("A@215760", "A@216010-217210/300"), pointer=("1212,594@215710",)),
    # The warning's tick, the back button, the quest log (MINUS twice), then the Hyper-Chopper itself, the machine on the
    # right: Metal Platter, the first secondary ingredient, the tick. Its level loads (it crashed on loading: too small
    # buffers for the hit tests' two results, and a too small matrix in PathTrackRing_OnPieceAdded).
    Stage("sawpick", "the Hyper-Chopper: ingredients picked, its level and instructions", 223510,
          [call("EndIngredientsSelection", 217710), call("StartIngredientsSelection", 219310),
           level("castle_saw", 222110), call("SetInstructionsHeaderString", 222210)],
          press=("A@217410", "A@217710", "MINUS@218510-218516", "MINUS@219010-219016", "A@219310", "A@220410",
                 "A@220810", "A@221060", "A@221410", "A@222110"),
          pointer=("1260,846@217310", "540,948@217610", "1680,780@219210", "591,615@220310", "681,486@220710",
                   "900,615@220960", "681,486@221310", "1314,918@222010")),
    # Page 2, the start button; 2 held accelerates and the tilt steers. The track scrolls, pads are collected and
    # obstacles hit (none of which happened: dropped frame times and distances, big-endian box shapes).
    Stage("sawstart", "the Hyper-Chopper's instructions closed, the race starts", 224910,
          [call("InstructionsExitted", 224210), call("minigame_gameflow_control_gameplay_entry", 224410)],
          press=("A@223610", "A@224210", "2@224510-229910"), pointer=("1149,960@223510", "1380,960@224060")),
    Stage("sawwin", "the Hyper-Chopper won: the pads collected until the time is up, Success", 229410,
          [call("minigame_gameflow_control_success_outro_entry", 228310), call("SetFinalExperimentScore", 228310)],
          press=tuple(HYPER_CHOPPER_TILTS)),
    # A on the Success screen: Gearwork Legs; the part page's arrow, Fuseless's praise, the quest ends.
    Stage("legs", "Gearwork Legs received, Fuseless's praise, the Hyper-Chopper quest ends", 234410,
          [call("GetRewardedItemId", 230010), call("StartConversationID", 232510), call("EndQuest", 233110)],
          press=("A@229910", "A@232460", "A@233110"), pointer=("1380,915@232410",)),
    # The next story step. A click on Fuseless (his Talk box), A through his talk, Yes: the Pumpkin Panic quest.
    Stage("pumpkinoffer", "Fuseless in the Workshop: Yes to Pumpkin Panic", 237000,
          [call("StartConversationID", 235000), call("StartQuest", 236000), call("AddJournalEntry",
           236000)],
          press=("A@235050-235600/250", "A@236100", "A@236500"),
          pointer=("954,810@235000", "1260,594@236000")),
    # The Workshop's back button, the floor disc, the Trouble-Scope, Cobbleshire, the launch button.
    Stage("cobbleshire4", "back to Cobbleshire: Grand Hall, Command Room, Trouble-Scope, launch", 245500,
          [level("castle_atrium", 237000), level("castle_communication", 238400), level("trouble_scope_map",
           240900), call("Troublescope_SetCurrentMonster", 243800), call("ExplorationInit", 243800)],
          press=("A@237040", "A@238440", "A@240940", "A@242290", "A@242890", "A@243840"),
          pointer=("354,894@237000", "960,936@238400", "300,450@240900", "1065,900@242200", "1434,954@243800")),
    # LEFT, UP and RIGHT from the landing node run into a patrol; A on the first attack with the stick up, then
    # the results screens.
    Stage("patrol5", "toward the town gate: a patrol meets the walk and the battle driver beats it", 257200,
          [level("village_arena", 246700), state("battle phase 8 (enemy defeated)", r"battle phase 8 ",
           247800), call("SetUpCombatRewardsScreen", 253000), call("ExplorationInit", 253000)],
          press=("LEFT@245930-246030", "UP@246430-246530", "RIGHT@246930-247030", "RIGHT@247430-247530",
                 "A@253931", "A@254431", "A@255431", "A@255931", "A@256531"),
          pointer=("1434,954@246000", "1434,954@246500", "1434,954@247000", "1434,954@247500",
                 "1431,939@253731", "1350,855@255331"),
          driver=("d@247000-253600:2",)),
    # On to the Mayor. A pumpkin wanders over the junction on the way: not shaken, it gets away and the walk goes
    # on as it leaves (before PR #391 it never finished leaving and the map stayed paused).
    Stage("mayor5", "the Mayor at the town gate: the pumpkin counter 0/8", 262500,
          [state("on the Mayor's node", r"map node 954463866 ", 258000), call("StartConversationID",
           261450), call("AddJournalEntry", 261500)],
          press=("RIGHT@254876-254976", "RIGHT@255537-255657", "UP@256027-256127", "UP@256729-256849",
                 "LEFT@257219-257319", "LEFT@257680-257800", "LEFT@258170-258270", "LEFT@258620-258740",
                 "LEFT@259110-259210", "LEFT@259560-259680", "LEFT@260050-260150", "LEFT@260500-260620",
                 "UP@260990-261090", "A@261500", "A@262100"),
          pointer=("1350,855@254846", "1350,855@255997", "1350,855@257189", "1350,855@258140",
                 "1350,855@259080", "1350,855@260020", "1350,855@260960")),
    # LEFT of the gate: a pumpkin. The remote shaken (RSHAKE) smashes it; A closes Fuseless's radio message.
    Stage("pumpkin1", "the first pumpkin smashed by shaking the remote", 264400,
          [call("PumpkinShakeEntry", 262690), call("PumpkinDeathExit", 262900)],
          press=("LEFT@262690-262790", "RSHAKE@262907-263207", "A@263587", "A@263887", "A@264287"),
          pointer=("1350,855@262660",)),
    # RIGHT meets a pumpkin and then a patrol: the battle and its results screens.
    Stage("patrol6", "a patrol on the way, beaten", 285000,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 266500), call("ExplorationInit",
           273000)],
          press=("RIGHT@264617-264717", "RSHAKE@264908-265208", "A@265588", "A@265888",
                 "A@265940-277700/150") +
                tuple(f"STICK_UP@{t}-{t + 900}" for t in range(265890, 277700, 1200)),
          pointer=("1350,855@264587", "1380,720@265890", "1431,939@276120", "1350,855@277620")),
    # Back on the map a pumpkin walks into the monster: shaken. A closes the radio message.
    Stage("pumpkin2", "the second pumpkin smashed: 2/8", 271100,
          [call("PumpkinShakeEntry", 269400), call("PumpkinDeathExit", 269700)],
          press=("RSHAKE@269509-270309", "A@269630", "A@270189", "A@270230", "A@270489", "A@270889")),
    # Another pumpkin comes to the monster on its node: shaken again.
    Stage("pumpkin3", "a third pumpkin walks into the monster: 3/8", 271700,
          [call("PumpkinShakeEntry", 270000), call("QuestCounterUpdateNumber", 270300)],
          press=("RSHAKE@270265-271065", "A@270795", "A@271095", "A@271495"),
          pointer=("1350,855@271640",)),
    # Since #621's random numbers the patrol on the node reaches the monster before a fourth pumpkin does.
    Stage("pumpkin4", "the patrol on the node meets the monster: the arena", 270500,
          [level("village_arena", 269300)]),
    # The battle driver plays it.
    Stage("patrol7", "a patrol beaten (a long battle, the battle driver), the Victory screen", 290000,
          [state("battle won", r"battle result: victory", 274000)],
          press=("A@273089", "A@273389"), driver=("d@271000-289800",),
          pointer=("1380,720@271791", "1431,939@284250")),
    # The monster is damaged from the patrols: the wrench, the head and the arms repaired.
    # Since #621 the results take one A more: the awards screen comes with the fourth A.
    Stage("repair7", "results, the awards screen's wrench: Field Repair, back on the map", 284300,
          [call("StartChallenge", 280000), call("AssignFieldRepairHealthPointsToPlayer", 282000)],
          press=("A@279677", "A@280027", "A@281027", "A@281337", "A@281437", "A@282437", "A@282687",
                 "STICK_UP@283087-283387", "SWING@283137-284037", "STICK_LEFT@283587-283737", "STICK_RIGHT@283787-283937"),
          pointer=("570,849@279977", "570,849@281387", "1395,786@282407", "1389,936@282587")),
    # On the way up the town.
    Stage("pumpkin5", "the fifth pumpkin: 5/8", 284700,
          [call("QuestCounterUpdateNumber", 282600)],
          press=("RIGHT@282870-282970", "RSHAKE@282565-283499")),
    # The last pumpkins: the walk wanders the town with the remote shaking, so that any pumpkin that walks in dies
    # (recorded step by step from savestates; the route goes with the run's random numbers).
    Stage("pumpkin8", "the last pumpkins: the Pumpkin Panic counter is full", 290600,
          [call("QuestCounterUpdateNumber", 286300), call("AddJournalEntry", 286300), call("QuestCounterCleanUp", 286300)],
          press=("A@283800", "A@284100", "A@284500", "UP@285009-285109", "RSHAKE@285009-285298", "DOWN@285308-285408",
                 "RSHAKE@285308-285597", "DOWN@285607-285707", "RSHAKE@285607-285896", "LEFT@285906-286006",
                 "RSHAKE@285906-286195", "RIGHT@286205-286305", "RSHAKE@286205-286494", "RIGHT@286504-286604",
                 "RSHAKE@286504-286793", "DOWN@286803-286903", "RSHAKE@286803-287092", "DOWN@287102-287202",
                 "RSHAKE@287102-287391", "DOWN@287401-287501", "RSHAKE@287401-287690", "UP@287700-287800",
                 "RSHAKE@287700-287989", "A@288289", "A@288589", "A@288989", "LEFT@289198-289298", "RSHAKE@289198-289487", "A@290385",
                 "A@290685", "A@291085"),
          driver=("d@283500-291285:2",)),
    # Back to the town gate. A on the Mayor: he admits the Baron made him allow the house on the hill; Fuseless
    # calls the player home.
    Stage("mayor6", "the quest log says Speak with the Mayor: his thanks, Pumpkin Panic ends", 297990,
          [state("on the Mayor's node", r"map node 954463866 ", 290100), call("StartConversationID", 291600),
           call("EndQuest", 295100)],
          press=("UP@291294-291394", "A@292083", "A@292583", "A@293183", "A@293783", "A@294383", "A@294783", "A@295183",
                 "A@295583", "A@295983", "A@296383"),
          pointer=("1350,855@291983", "1350,855@297683"),
          driver=("d@291284-297983:2",)),
    # Down the town to the landing node; A returns to the castle.
    Stage("castle5", "to the landing node, A: the Command Room", 300980,
          [state("on the landing node", r"map node -1355730958 ", 298000), level("castle_communication",
           299500)],
          press=("DOWN@297992-298092", "DOWN@298291-298391", "LEFT@298590-298690", "DOWN@298889-298989",
                 "RIGHT@299188-299288", "A@299577"),
          driver=("d@297982-300977:2",)),
    # The Grand Hall, the orange door, a click on Fuseless: the next experiment, Yes or No.
    Stage("fusion", "the Workshop: Fuseless offers the Fusion Compactor (a torso)", 312600,
          [level("castle_atrium", 306100), level("castle_mechlab", 307600), call("StartConversationID",
           309500)],
          press=("A@306100", "A@307600", "A@309500", "A@310000-312400/300"),
          pointer=("330,900@306000", "534,750@307500", "954,810@309400")),
    # Yes to the Fusion Compactor (a torso). I.G.O.R. opens on its own page: the back button, then the new machine
    # in the Workshop.
    Stage("torsoquest", "Yes: the Fusion Compactor quest starts, I.G.O.R. closes, the new machine opens its ingredients", 316000,
          [call("StartQuest", 312600), call("CloseBooks", 313900), call("StartIngredientsSelection",
           315500)],
          press=("A@312700", "A@314000", "A@315800"),
          pointer=("1260,594@312600", "534,936@313900", "1194,666@315400")),
    # A key and a secondary ingredient, the tick, both instruction pages, the start button.
    Stage("torsopick", "the Fusion Compactor: ingredients picked, its level and instructions", 319500,
          [level("castle_reactor", 316000), call("SetInstructionsHeaderString", 318000),
           call("InstructionsExitted", 319000)],
          press=("A@316500", "A@316900", "A@317300", "A@317700", "A@318100", "A@318700", "A@319400"),
          pointer=("591,615@316400", "681,486@316800", "900,615@317200", "681,486@317600", "1314,918@318000",
                 "1152,954@318600", "1395,945@319300")),
    # Strokes of the remote down then up (--accel R:0,-3.5 then R:0,2.5) every second hammer the loose bolts
    # (ReactorLeakManipulationDetected reads the hammer's flag byte; as a word its upper bytes were left over and
    # every frame hit).
    Stage("hammer", "the Fusion Compactor: bolts hammered with downward remote strokes, SUCCESS!", 322900,
          [call("ReactorLeakManipulateFastener", 319700),
           call("minigame_gameflow_control_success_outro_entry", 322000), call("SetFinalExperimentScore",
           322300)],
          accel=("R:0,-3.5@319700-322500/60x15", "R:0,2.5@319715-322500/60x15")),
    # Back in the Workshop I.G.O.R. shows the torso made; its arrow, Fuseless's praise, the quest ends.
    Stage("torsodone", "A on SUCCESS!, the Truck Rig page, Fuseless's praise: the quest ends", 324600,
          [call("GetWonLastMinigame", 323000), call("GetRewardedItemId", 323000), call("StopConversation",
           323700), call("EndQuest", 323700)],
          press=("A@323000", "A@323600", "A@324000"),
          pointer=("1380,915@323500",)),
    Stage("tscope", "Out of the castle to the Trouble-Scope, the map of Cobbleshire loaded", 331200,
          [call("Troublescope_Init", 329000), call("Troublescope_Deinit", 330000), call("ExplorationInit", 330900)],
          press=(
         "A@324140", "A@325540", "A@328040", "A@329340", "A@329940", "A@330940",
),
          pointer=(
         "354,894@324100", "960,936@325500", "300,450@328000", "1065,900@329300", "1434,954@330900",
         "960,936@327995", "1065,900@329995",
)),
    Stage("patrol1", "Patrol battle won (the battle driver), back to the Mayor: he sends you to the house on the hill (StartQuest, journal)", 361121,
          [state("battle won", r"battle result: victory", 336000), call("SetUpCombatRewardsScreen", 339321), call("StartQuest", 357321), call("AddJournalEntry", 360321)],
          press=(
         "LEFT@333030-333130", "UP@333530-333630", "RIGHT@334030-334130", "UP@334530-334630", "A@346857", "A@347207",
         "A@348207", "A@348457", "STICK_UP@348857-349157", "SWING@348907-349807", "STICK_LEFT@349357-349507",
         "STICK_RIGHT@349557-349707", "A@350357", "UP@350887-350987", "RIGHT@351387-351487", "UP@351887-351987",
         "RIGHT@352387-352487", "UP@352887-352987", "LEFT@353387-353487", "UP@353887-353987", "A@354377", "A@356377",
         "A@357977", "RIGHT@358587-358687", "RIGHT@359087-359187", "RIGHT@359587-359687", "RIGHT@360087-360187",
         "A@360577",
),
          driver=("d@333000-352000",),
          pointer=(
         "1434,954@332995", "1434,954@333495", "1434,954@333995", "1434,954@334495", "1434,954@334995",
         "1434,954@336131", "1380,720@336136", "1431,939@346657", "570,849@347157", "1395,786@348177",
         "1389,936@348357", "1350,855@350257", "1350,855@350852", "1350,855@352852", "1350,855@353352", "1350,855@353852", "1350,855@354352",
         "1350,855@355552", "1260,594@355577", "1260,594@356352", "1260,594@357252", "1260,594@357277",
         "1260,594@357952", "1260,594@358552", "1260,594@359052", "1260,594@359552", "1260,594@360052",
         "1260,594@360552",
)),
    # Three patrols on the way, each won by the battle driver, with the results and a Field Repair after it; the third
    # one adds a journal entry. (Recorded step by step from savestates; the walk goes with the run's random numbers.)
    # Since #621 the second patrol reaches the monster on its node after the first repair; the walk then meets the third.
    Stage("patrols", "Three more patrol battles won (the monster grows), with repairs; the journal entry", 423500,
          [state("battle won", r"battle result: victory", 366123),
           state("battle won", r"battle result: victory", 375123),
           state("battle won", r"battle result: victory", 387123),
           call("AddJournalEntry", 396000)],
          press=("DOWN@359933-360033", "DOWN@360232-360332", "UP@360531-360631", "LEFT@360830-360930",
                 "UP@361129-361229", "RIGHT@361428-361528", "RIGHT@361727-361827", "UP@362026-362126",
                 "UP@362325-362425", "A@369000", "A@369350", "A@370350", "A@370600", "STICK_UP@371000-371300",
                 "SWING@371050-371950", "STICK_LEFT@371500-371650", "STICK_RIGHT@371700-371850", "A@372600",
                 "A@383571", "A@383921", "A@384921", "A@385171", "STICK_UP@385571-385871", "SWING@385621-386521",
                 "STICK_LEFT@386071-386221", "STICK_RIGHT@386271-386421", "A@387171",
                 "A@397157", "A@397507", "A@398507", "A@398757",
                 "STICK_UP@399157-399457", "SWING@399207-400107",
                 "STICK_LEFT@399657-399807", "STICK_RIGHT@399857-400007", "A@400757", "UP@401700-401800", "UP@402000-402100",
                 "LEFT@402300-402400", "LEFT@402600-402700",
                 "A@411787", "A@412137", "A@413137", "A@413387", "STICK_UP@413787-414087", "SWING@413837-414737",
                 "STICK_LEFT@414287-414437", "STICK_RIGHT@414487-414637", "A@415387"),
          pointer=("1431,939@368800", "570,849@369300", "1395,786@370320", "1389,936@370500", "1350,855@372400",
                   "1431,939@383371", "570,849@383871", "1395,786@384891", "1389,936@385071", "1350,855@386971",
                   "1431,939@396957", "570,849@397457", "1395,786@398477", "1389,936@398657", "1350,855@400557",
                   "1431,939@411587", "570,849@412087", "1395,786@413107", "1389,936@413287", "1350,855@415187"),
          driver=("d@359923-423499:2",)),
    # Since #621 no patrol meets the walk below the junction before the house on the hill.
    Stage("residentula", "The repair after the last fight of `patrols` ends (since #621 no patrol comes to the foot of the hill)", 406163,
          [call("AssignFieldRepairHealthPointsToPlayer", 394000)]),
    Stage("mayorback", "The Mayor thanks you; down the map to the castle landing", 413773,
          [call("StartConversationID", 406623),
           call("AddJournalEntry", 407123),
           state("map: the castle landing", r"map node -1355730958 ", 409123)],
          press=("DOWN@406173-406273", "RIGHT@406472-406572", "RIGHT@406771-406871", "DOWN@407070-407170",
                 "DOWN@407369-407469", "A@407763", "A@408283", "A@408858", "A@409458", "A@410058", "A@410658",
                 "DOWN@411667-411767", "DOWN@411966-412066", "LEFT@412265-412365", "DOWN@412564-412664",
                 "RIGHT@412863-412963")),
    # The landing node, A: the castle. The Grand Hall, the orange door, a click on Fuseless: the Neverglades.
    Stage("castle6", "back in the castle: the Grand Hall, the Workshop door, Fuseless talks of the Neverglades", 429500,
          [call("StartConversationID", 428000)],
          press=("A@419800", "A@421300", "A@422860", "A@426150", "A@427550", "A@428660", "A@429000-431000/250"),
          pointer=("330,900@421250", "534,750@422860", "354,894@426110", "960,936@427510", "705,765@428610")),
    # Yes: Fuseless sends you to the Neverglades to find Dr. Sonderbar; the quest starts.
    Stage("neverglades", "Yes: the Neverglades quest (find Dr. Sonderbar) starts, the talk ends", 434000,
          [call("StartQuest", 431900), call("AddJournalEntry", 431900), call("StopConversation", 432500)],
          press=("A@432000", "A@433000-433900/250"),
          pointer=("1050,594@431900",)),
    # The Command Room's left monitor, the region map: the Neverglades (the swamp island), the launch button. Zig, a scientist,
    # meets the monster, a patrol on the first walk, Zig's thanks; the first forcefield on the way to Dr. Sonderbar is an
    # Electro-Trace (the picture is picked at random: this run's is a spiral and three waves).
    Stage("swamp", "Fuseless's quest: the Command Room's Trouble-Scope, the Neverglades picked on the region map, the launch button: the swamp level", 436500,
          [call("SetNextRegion", 434000), level("swamp_level", 434500), call("ExplorationInit", 435000)],
          press=(
         "A@433200", "A@434400", "A@435100",
),
          pointer=(
         "300,450@433100", "450,645@434300", "1434,954@435000",
)),
    Stage("zig", "the monster lands in the Neverglades: Zig talks (StartConversationID), A carries his lines", 441500,
          [call("StartConversationID", 435500), call("StopConversation", 438000)],
          press=(
         "A@437500", "A@437800", "A@438100",
),
          pointer=(
         "1434,954@439245", "1434,954@439745", "1434,954@440495", "1434,954@441495",
)),
    Stage("swamppatrol", "UP meets a patrol (Ambisagrus): won in round 8, results, Combat Awards, Field Repair", 451000,
          [state("battle phase 8 (patrol beaten)", r"battle phase 8 ", 442000), call("SetUpCombatRewardsScreen", 445000), call("AssignFieldRepairHealthPointsToPlayer", 449000)],
          press=(
         "UP@441530-441630", "A@442647-445843/150", "STICK_UP@442597-443497", "STICK_UP@443797-444697",
         "STICK_UP@444997-445843", "A@446643", "A@446993", "A@447993", "A@448243", "STICK_UP@448643-448943",
         "SWING@448693-449593", "STICK_LEFT@449143-449293", "STICK_RIGHT@449343-449493",
),
          pointer=(
         "1434,954@442592", "1380,720@442597", "1431,939@446443", "570,849@446943", "1395,786@447963",
         "1389,936@448143", "1350,855@450043",
)),
    Stage("zig2", "Zig's thanks, UP to the first forcefield node: Zig talks of the forcefields, the Electro-Trace instructions and start", 456700,
          [call("StopConversation", 452000), state("map node 387135989 (the forcefield)", r"map node 387135989 ", 453000), call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000)],
          press=(
         "A@450143", "UP@450673-450773", "UP@451173-451273", "UP@451673-451773", "A@452163", "A@452463", "A@452763",
         "UP@453073-453173", "UP@453573-453673", "UP@454073-454173", "A@454563", "A@454863", "A@455163", "A@455463",
         "A@455863", "A@456263",
),
          pointer=(
         "1350,855@450638", "1350,855@451138", "1350,855@451638", "1350,855@452138", "1350,855@452438",
         "1350,855@452738", "1350,855@453038", "1350,855@453538", "1350,855@454038", "1350,855@454538",
         "1350,855@454838", "1350,855@455138", "1350,855@455438", "1350,855@455738", "1401,786@455763",
         "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238", "1401,930@456638",
)),
    Stage("swtrace", "Electro-Trace on the forcefield (a spiral and three waves, tools/playthrough_neverglades_trace_path.txt): the challenge won", 457500,
          [call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=(
         "A@456760-457450",
),
          pointer=(
         "1401,930@456640",
),
          path="playthrough_neverglades_trace_path.txt"),
    Stage("swportal", "the Success screen, the forcefield is gone: A on the Enter node walks to the pad beyond (map node 1172547493)", 458400,
          [call("DeinitChallenge", 457500), state("the pad beyond the forcefield", r"map node 1172547493 ", 457800)],
          press=(
         "A@457530", "A@457763",
),
          pointer=(
         "1320,855@457480", "1320,855@457738", "1320,855@458338",
)),
    # The Enter node's UP starts the Neverglades' moving challenge, Bug Mashing: the instructions (two As), then the hand
    # sweeps the arena while the Nunchuk is swung (the bugs are random but a run is deterministic); the Success screen's A
    # ends it and the map is back.
    # UP onto the Bug Mashing node meets a patrol (Soulcrusher) first: the battle driver wins it (round 21).
    Stage("bugpatrol", "UP onto the Bug Mashing node meets a patrol (Soulcrusher): won by the battle driver, results, Field Repair", 472461,
          [state("battle won", r"battle result: victory", 459000), call("SetUpCombatRewardsScreen", 465000),
           call("AssignFieldRepairHealthPointsToPlayer", 468000)],
          press=("UP@459000-459100", "A@468830", "A@469180", "A@470180", "A@470430", "STICK_UP@470830-471130",
                 "SWING@470880-471780", "STICK_LEFT@471330-471480", "STICK_RIGHT@471530-471680"),
          driver=("d@459000-471611:2",),
          pointer=("900,1350@458900", "1431,939@468630", "570,849@469130", "1395,786@470150", "1389,936@470330",
                   "1350,855@472230")),
    Stage("bugmash", "Bug Mashing: the instructions, the bugs swatted, the Success screen", 463100,
          [call("StartChallenge", 459000), call("minigame_gameflow_control_gameplay_entry", 461000),
           call("minigame_gameflow_control_success_outro_entry", 461800), call("minigame_gameflow_control_success_outro_exit", 462300),
           ],
          press=("A@460450", "A@460850", "NSWING@461400-462400", "A@462530"),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490"),
          path="playthrough_neverglades_bug_path.txt"),
    # Back on the map the monster stands at the next forcefield: A, then Electro-Trace again (the frame picks the
    # picture; SHIFTS puts the start where it draws the recorded spiral and waves).
    Stage("trace2", "the second forcefield: Electro-Trace again, the challenge won", 458100,
          [call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000),
           call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=("A@455263", "A@455863", "A@456263", "A@456760-457450"),
          pointer=("1401,786@455763", "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238",
                   "1401,930@456638"),
          path="playthrough_neverglades_trace_path.txt"),
    # The Success screen's A, then UP from the forcefield: another Bug Mashing, played with the first one's input (its frames, moved by SHIFTS).
    Stage("bugmash2", "UP: Bug Mashing again, the bugs swatted, the Success screen", 463100,
          [call("StartChallenge", 458700), call("minigame_gameflow_control_gameplay_entry", 461000),
           call("minigame_gameflow_control_success_outro_entry", 461800), call("minigame_gameflow_control_success_outro_exit", 462300)],
          press=("A@456964", "UP@458694-458794", "A@460450", "A@460850", "NSWING@461400-462400", "A@462530"),
          pointer=("1320,855@456904", "1401,786@460400", "1401,930@460800", "1320,855@462490"),
          path="playthrough_neverglades_bug_path.txt"),
    Stage("trace3", "UP is blocked by a forcefield: Electro-Trace, the challenge won", 458100,
          [call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000),
           call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=("A@455263", "A@455863", "A@456263", "A@456760-457450"),
          pointer=("1401,786@455763", "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238",
                   "1401,930@456638"),
          path="playthrough_neverglades_trace_path.txt"),
    Stage("bugmash3", "past the forcefield: Bug Mashing (since #621 it starts without the LEFT), the challenge won", 463100,
          [call("StartChallenge", 458800), call("minigame_gameflow_control_gameplay_entry", 461000),
           call("minigame_gameflow_control_success_outro_entry", 461800), call("minigame_gameflow_control_success_outro_exit", 462300)],
          press=("A@458028", "A@460450", "A@460850", "NSWING@461400-462400", "A@462530"),
          pointer=("1320,855@457973", "1401,786@460400", "1401,930@460800", "1320,855@462490"),
          path="playthrough_neverglades_bug_path.txt"),
    Stage("trace4", "the next forcefield: Electro-Trace, the challenge won", 458100,
          [call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000),
           call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=("A@455263", "A@455863", "A@456263", "A@456760-457450"),
          pointer=("1401,786@455763", "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238",
                   "1401,930@456638"),
          path="playthrough_neverglades_trace_path.txt"),
    Stage("bugmash4", "the moving challenge arrives: Bug Mashing, the challenge won", 463100,
          [call("StartChallenge", 458900), call("minigame_gameflow_control_gameplay_entry", 461000),
           call("minigame_gameflow_control_success_outro_entry", 461800), call("minigame_gameflow_control_success_outro_exit", 462300)],
          press=("A@457922", "A@460450", "A@460850", "NSWING@461400-462400", "A@462530"),
          pointer=("1320,855@457867", "1401,786@460400", "1401,930@460800", "1320,855@462490"),
          path="playthrough_neverglades_bug_path.txt"),
    # Since #621 the moving challenge comes back onto the monster at once, and the recorded swats do not fit its bugs:
    # the Bug Mashing driver (src/port/port_bugmash.cpp) swats them.
    Stage("bugmash4b", "the moving challenge comes back: Bug Mashing again, won by the driver", 469500,
          [call("StartChallenge", 465000), call("minigame_gameflow_control_success_outro_entry", 468000),
           call("minigame_gameflow_control_success_outro_exit", 468800)],
          press=("A@467386", "A@467786", "A@468997"),
          pointer=("1401,786@467336", "1401,930@467736", "1320,855@468957"),
          driver=("d@467836-468900",)),
    Stage("trace4b", "a short LEFT to the forcefield's node (since #621 the monster is still one node east), A: Electro-Trace, won", 458100,
          [call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000),
           call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=("LEFT@454163-454193", "A@455263", "A@455863", "A@456263", "A@456760-457450", "A@457922"),
          pointer=("1401,786@455763", "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238",
                   "1401,930@456638", "1320,855@457867"),
          path="playthrough_neverglades_trace_path.txt"),
    # The way to the lab: north is blocked, east a patrol holds a forcefield.
    Stage("swpatrol2", "UP to the character node, RIGHT: a patrol, won by the battle driver, results, Field Repair", 480055,
          [state("battle won", r"battle result: victory", 472632),
           call("ExplorationInit", 474632),
           call("DeinitChallenge", 477632)],
          press=("UP@465142-465242", "RIGHT@467141-467241", "A@476488", "A@476838", "A@477838", "A@478088", "STICK_UP@478488-478788",
                 "SWING@478538-479438", "STICK_LEFT@478988-479138", "STICK_RIGHT@479188-479338"),
          pointer=("1431,939@476288", "570,849@476788", "1395,786@477808", "1389,936@477988", "1350,855@479888"),
          driver=("d@467131-480054:2",)),
    Stage("trace5", "the forcefield behind the patrol: Electro-Trace, the challenge won", 458100,
          [call("StartChallenge", 455000), call("minigame_gameflow_control_gameplay_entry", 456000),
           call("minigame_gameflow_control_success_outro_entry", 457000), call("SetFinalChallengeScore", 457000)],
          press=("A@455263", "A@455863", "A@456263", "A@456760-457450"),
          pointer=("1401,786@455763", "1401,786@455838", "1401,786@456138", "1401,930@456163", "1401,930@456238",
                   "1401,930@456638"),
          path="playthrough_neverglades_trace_path.txt"),
    # Zig's last words at the dome, then LEFT, LEFT and UP to Dr. Sonderbar.
    Stage("zigdome", "Zig's thanks at the dome, the walk to Dr. Sonderbar's node", 469859,
          [call("StartConversationID", 457559), call("AddJournalEntry", 457559),
           state("on Dr. Sonderbar's node", r"map node -210920438 ", 468859)],
          press=("A@457529", "A@460159-465359/300", "LEFT@465869-465969",
                 "LEFT@467469-467569", "UP@469169-469269"),
          pointer=("1320,855@457479",)),
    Stage("sonderbar", "Dr. Sonderbar: her talk, the quest to find her ends, she asks for tree samples (Yes / No)", 477359,
          [call("StartConversationID", 470059), call("EndQuest", 472859)],
          press=("A@470159", "A@470959-476859/300")),
    Stage("samples", "Yes: the tree samples quest starts (0/5)", 480059,
          [call("StartQuest", 478859), call("AddJournalEntry", 478859), call("StopConversation", 479059)],
          press=("A@479009", "A@479459"),
          pointer=("1215,594@478909",)),
    Stage("shrub1", "down to the first tree: Shrub Shakedown (the remote stroked, the driver steers the catcher), sample 1/5", 489359,
          [call("StartChallenge", 482859), call("minigame_gameflow_control_success_outro_entry", 485559), call("QuestCounterUpdateNumber", 488359)],
          press=("DOWN@481369-481469", "LEFT@482059-482159", "DOWN@482759-482859", "A@483759", "A@484759", "A@485159", "RSTROKE@485519-487559", "A@488459",),
          pointer=("1401,786@484669", "1401,930@485059", "1320,855@488379",),
          driver=("d@485519-487559",)),
    Stage("shrub2", "east past Dr. Sonderbar to the second tree: sample 2/5", 498859,
          [call("StartChallenge", 492859), call("minigame_gameflow_control_success_outro_entry", 495259), call("QuestCounterUpdateNumber", 498159)],
          press=("STICK_RIGHT@489869-489909", "STICK_DOWN@490569-490609", "STICK_RIGHT@490569-490609", "STICK_RIGHT@491269-491309", "STICK_RIGHT@491969-492009", "STICK_RIGHT@492669-492709", "A@493459", "A@494459", "A@494859", "RSTROKE@495219-497259", "A@498159",),
          pointer=("1401,786@494369", "1401,930@494759", "1320,855@498079",),
          driver=("d@495219-497259",)),
    Stage("ivor", "south to Ivor: Ivor's talk", 502759,
          [call("StartConversationID", 499359)],
          press=("STICK_LEFT@498869-498909", "STICK_DOWN@499569-499609", "A@500759", "A@501059", "A@501359", "A@501659", "A@501959", "A@502259",)),
    Stage("bugmash5", "on south: the moving challenge, Bug Mashing, won", 462867,
          [call("StartChallenge", 458867), call("minigame_gameflow_control_success_outro_entry", 460367), call("DeinitChallenge", 462367)],
          press=("STICK_DOWN@458377-458417", "STICK_LEFT@459097-459137", "A@460450", "A@460850", "A@462530",),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("shrub3", "to the third tree: sample 3/5, a new journal entry", 471767,
          [call("StartChallenge", 466367), call("minigame_gameflow_control_success_outro_entry", 468367), call("QuestCounterUpdateNumber", 471267)],
          press=("STICK_RIGHT@462977-463017", "STICK_DOWN@464377-464417", "STICK_RIGHT@463677-463717", "STICK_RIGHT@465377-465417", "A@466577", "A@467577", "A@467977", "RSTROKE@468337-470377", "A@471277",),
          pointer=("1401,786@467487", "1401,930@467877", "1320,855@471197",),
          driver=("d@468337-470377",)),
    Stage("bugmash6", "back north: Bug Mashing again, won", 463084,
          [call("StartChallenge", 458384), call("minigame_gameflow_control_success_outro_entry", 460784), call("DeinitChallenge", 461784)],
          press=("STICK_LEFT@458294-458334", "STICK_UP@458994-459034", "A@460450", "A@460850", "A@462530",),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("sonderbar2", "Dr. Sonderbar with three samples: not enough", 469584,
          [call("StartConversationID", 468384)],
          press=("STICK_UP@462694-462734", "STICK_LEFT@463094-463134", "STICK_UP@463794-463834", "STICK_RIGHT@464494-464534", "STICK_LEFT@465194-465234", "STICK_LEFT@465894-465934", "STICK_UP@466594-466634", "A@468504", "A@469194",)),
    Stage("ivortrap", "Ivor again: the trap, a battle (won by the driver), results, Field Repair", 489684,
          [call("LoadLevel", 473784), state("battle won", r"battle result: victory", 474784), call("AssignFieldRepairHealthPointsToPlayer", 487784)],
          press=("STICK_DOWN@469594-469634", "STICK_RIGHT@470294-470334", "STICK_RIGHT@470994-471034", "STICK_DOWN@471694-471734", "A@472994", "A@473694", "A@473784", "A@485834", "A@486184", "A@487184", "A@487434", "STICK_UP@487834-488134", "SWING@487884-488784", "STICK_LEFT@488334-488484", "STICK_RIGHT@488534-488684",),
          pointer=("1431,939@485634", "570,849@486134", "1395,786@487154", "1389,936@487334", "1350,855@489234",),
          driver=("d@473694-484984:3",)),
    Stage("handin", "Dr. Sonderbar takes the samples: back in the castle, the quest ends, on to the Bio-Chamber", 498784,
          [call("StartConversationID", 492584), call("EndQuest", 497784)],
          press=("STICK_RIGHT@489794-489834", "STICK_LEFT@490494-490534", "STICK_LEFT@491194-491234", "STICK_UP@491894-491934", "A@492684", "A@493294", "A@493794", "A@494294", "A@494794", "A@495294", "A@495794", "A@496294", "A@496794", "A@497294", "A@497794",)),
    Stage("biochamber", "back to the Grand Hall, into the Bio-Chamber: Dr. Sonderbar starts the Stitch-O-Matic quest", 504984,
          [call("StartConversationID", 502984), call("StartQuest", 503784)],
          press=("A@499834", "A@501844", "A@503344", "A@503994", "A@504544",),
          pointer=("354,894@499794", "891,735@501794", "735,780@503294", "1212,594@504494",)),
    Stage("stitchin", "the ingredients picked and confirmed: the Stitch-O-Matic and its instructions", 511734,
          [call("minigame_gameflow_control_gameplay_entry", 510784)],
          press=("A@505184", "A@505784", "A@506284", "A@506784", "A@507284", "A@510884", "A@511484",),
          pointer=("591,615@505094", "681,486@505694", "900,615@506194", "681,486@506694", "1314,918@507194", "1152,954@510794", "1395,945@511394",)),
    Stage("stitch", "the Stitch-O-Matic: the driver aims, twists and swings at the guides; won", 517434,
          [call("Stitching_Reticle_FireStaple", 511784), call("minigame_gameflow_control_success_outro_entry", 514784)],
          driver=("d@511734-517384",)),
    Stage("rootlegs", "Part Received: Root Legs; Dr. Sonderbar's thanks, the quest ends", 521784,
          [call("LoadLevel", 517384), call("StartConversationID", 518784), call("EndQuest", 520784)],
          press=("A@517484", "A@519734", "A@521094",),
          pointer=("1374,906@519694",)),
    # The "Manual Labor" quest: the De-Radioactivator is spread by walking over the radioactive junctions of the
    # swamp, and Zig's crashed ship opens when the pads around it repeat its lights.
    Stage("derad", "Dr. Sonderbar: spread the De-Radioactivator; the quest starts", 527784,
          [call("StartConversationID", 521884), call("StartQuest", 525784)],
          press=("A@521944", "A@522994", "A@523394", "A@523794", "A@524194", "A@524594", "A@524994", "A@525394", "A@525794", "A@526284",),
          pointer=("735,780@521884", "1212,594@526234",)),
    Stage("swampback", "the Trouble-Scope: back to the Neverglades", 533784,
          [call("LoadLevel", 530784), call("ExplorationInit", 531784)],
          press=("A@530334", "A@531184", "A@532184",),
          pointer=("300,450@530234", "450,645@531084", "1434,954@532084",)),
    Stage("zigmeet", "Zig asks for his ship; through the portal, Dr. Sonderbar calls", 538584,
          [call("StartConversationID", 535784), call("AddJournalEntry", 536284)],
          press=("UP@534314-534414", "UP@536314-536414", "A@536994", "A@537394", "STICK_UP@537794-537834", "A@537894", "A@538244",)),
    Stage("leinad", "the patrol is fought and beaten", 549584,
          [state("battle won", r"battle result: *victory", 541000)],
          driver=("d@538884-548934:3",)),
    # Since #621 Spinecracker's patrol meets the monster right after the repair (a Bug Mashing came first before).
    Stage("swampbug1", "the results, Field Repair", 459000,
          [call("ExplorationInit", 455700), call("AssignFieldRepairHealthPointsToPlayer", 458300)],
          press=("A@455686", "A@456036", "A@457036", "A@457286", "STICK_UP@457686-457986", "SWING@457736-458636", "STICK_LEFT@458186-458336", "STICK_RIGHT@458386-458536",),
          pointer=("1431,939@455486", "570,849@455986", "1395,786@457006", "1389,936@457186",)),
    Stage("spinecracker", "Spinecracker is fought and beaten", 471583,
          [state("battle won", r"battle result: *victory", 463500)],
          press=("A@459080", "A@459480"),       # Dr. Sonderbar calls right after the repair; the world stands still until it is read
          driver=("d@458600-471113:2",)),
    Stage("swampbug2", "the results; the walk meets Bug Mashing again, won", 463186,
          [call("StartChallenge", 456400), call("minigame_gameflow_control_success_outro_entry", 461300)],
          press=("A@453468", "A@453818", "A@454818", "A@455068", "STICK_UP@455468-455768", "SWING@455518-456418", "STICK_LEFT@455968-456118", "STICK_RIGHT@456168-456318", "STICK_UP@458696-458736", "STICK_LEFT@458995-459035", "A@460450", "A@460850", "A@462530",),
          pointer=("1431,939@453268", "570,849@453768", "1395,786@454788", "1389,936@454968", "1350,855@456868", "1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("swampbug3", "the radioactive spots are walked over; another Bug Mashing, won", 466026,
          [call("SetQuestFlag", 456726), call("minigame_gameflow_control_success_outro_entry", 464000)],
          press=("STICK_UP@456733-456773", "STICK_LEFT@457032-457072", "STICK_DOWN@457331-457371", "STICK_DOWN@457630-457670", "STICK_RIGHT@457929-457969", "STICK_RIGHT@458228-458268", "STICK_LEFT@458527-458567", "STICK_DOWN@458826-458866", "STICK_UP@459125-459165", "A@463250", "A@463650", "A@465330", "STICK_UP@465993-466033",),
          pointer=("1401,786@463200", "1401,930@463600", "1320,855@465290",),
          driver=("d@464008-465200",)),
    Stage("swampfight", "more spots cleared, a checkpoint and the patrol it brings: won", 473726,
          [call("SaveCheckPoint", 464226), state("battle won", r"battle result: *victory", 469226)],
          press=("STICK_LEFT@463492-463532", "STICK_RIGHT@463791-463831", "STICK_RIGHT@464090-464130",),
          pointer=("1431,939@472635",),
          driver=("d@464826-473436:2",)),
    Stage("zigship", "the results and the walk to Zig's crashed ship; he cannot open it: crack the codes", 485626,
          [call("StartConversationID", 480726), call("AddJournalEntry", 484726)],
          press=("A@472835", "A@473185", "A@474185", "A@474435", "STICK_UP@474835-475135", "SWING@474885-475785", "STICK_LEFT@475335-475485", "STICK_RIGHT@475535-475685", "A@476435", "STICK_LEFT@477377-477417", "STICK_LEFT@478270-478310", "STICK_LEFT@479170-479210", "STICK_DOWN@480070-480110", "STICK_UP@480961-481001", "A@481550", "A@481899", "A@482248", "A@482597", "A@482946", "A@483295", "A@483644", "STICK_DOWN@483703-483743", "A@484292", "A@484641", "A@484990", "A@485339",),
          pointer=("570,849@473135", "1395,786@474155", "1389,936@474335", "1350,855@476235",)),
    # The lights are random: they repeat with the run's fixed seed, but an input or fix that changes the numbers drawn
    # before the talk changes them. The pads: screenshots 26 frames after each SpawnParticleAtJunction of the longer code
    # (50 apart) show which one lights. A wrong pad shows the code again; no input counts while it is shown.
    Stage("code1", "four lights repeated on the pads: the first code", 489216,
          [call("SpawnParticleAtJunction", 488033)],
          press=("STICK_UP@485636-485676", "STICK_UP@485935-485975", "A@486244", "STICK_DOWN@486533-486573", "A@486842", "STICK_UP@487131-487171", "A@487440", "STICK_DOWN@487729-487769", "A@488038",)),
    Stage("code2", "five lights: the second code", 493105,
          [call("SpawnParticleAtJunction", 491623)],
          press=("STICK_UP@488927-488967", "A@489236", "STICK_DOWN@489525-489565", "A@489834", "STICK_UP@490123-490163", "A@490432", "STICK_DOWN@490721-490761", "A@491030", "STICK_LEFT@491319-491359", "A@491628",)),
    Stage("code3", "six lights: the ship opens, Zig's thanks", 499604,
          [call("CompleteJournalEntryStep", 497311), call("StartConversationID", 497311), call("StopConversation", 497911)],
          press=("STICK_UP@494012-494052", "STICK_RIGHT@494311-494351", "A@494620", "STICK_DOWN@494909-494949", "A@495218", "STICK_UP@495507-495547", "A@495816", "STICK_DOWN@496105-496145", "A@496414", "STICK_LEFT@496703-496743", "A@497012", "STICK_UP@497301-497341", "A@497610", "A@497910", "A@498259", "A@498608",)),
    Stage("manuallabor", "the last radioactive spots: the swamp is safe, the quest ends", 507042,
          [call("SetQuestLevel", 505042), call("EndQuest", 505242)],
          press=("STICK_DOWN@499560-499600", "STICK_RIGHT@499890-499930", "STICK_DOWN@500220-500260", "STICK_LEFT@500550-500590", "STICK_RIGHT@500880-500920", "STICK_DOWN@501210-501250", "STICK_RIGHT@501210-501250", "STICK_UP@501540-501580", "STICK_DOWN@501870-501910", "STICK_RIGHT@502200-502240", "STICK_RIGHT@502530-502570", "STICK_RIGHT@502860-502900", "STICK_LEFT@503190-503230", "STICK_DOWN@503520-503560", "STICK_DOWN@503850-503890", "STICK_LEFT@504180-504220", "STICK_DOWN@504510-504550", "STICK_RIGHT@504840-504880", "STICK_RIGHT@505170-505210", "A@505860", "A@506210",)),
    # Zig's transmitter: the pieces lie on junctions with a "Search" prompt (PathGetNodeText), found by A there. The
    # checkpoint patrols beyond the wreckage are close fights for the damaged monster: they were won by stepping onto
    # the junction a moment later than at first try; the driver's policy 1 lost them. Since #621
    # policy 2 loses them as well: policy 3 wins the first, the numbered policy 345 (found by trying numbers) the second.
    Stage("transmitter", "back to Zig: find the transmitter pieces with his Metal Detector; the wreckage opens", 510063,
          [call("StartQuest", 508363), call("UnlockJunctionPath", 509363)],
          press=("STICK_LEFT@502776-502816", "STICK_UP@503106-503146", "STICK_LEFT@503436-503476", "STICK_UP@503766-503806", "STICK_RIGHT@504096-504136", "STICK_LEFT@504426-504466", "STICK_LEFT@504756-504796", "STICK_LEFT@505086-505126", "STICK_DOWN@505416-505456", "STICK_UP@505746-505786", "A@506055", "A@506454", "A@506803", "A@507152", "A@507501", "A@507850", "A@508199", "A@508647", "A@508946", "A@509295", "A@509644",),
          pointer=("1212,594@508548",)),
    Stage("wreck1", "past the wreckage: a checkpoint and its patrol, won", 522763,
          [call("SaveCheckPoint", 511563), state("battle won", r"battle result: *victory", 512863)],
          press=("STICK_UP@510972-511012", "STICK_UP@511302-511342", "STICK_UP@511632-511672", "STICK_UP@511962-512002", "A@519915", "A@520265", "A@521265", "A@521515", "STICK_UP@521915-522215", "SWING@521965-522865", "STICK_LEFT@522415-522565", "STICK_RIGHT@522615-522765",),
          pointer=("1431,939@519715", "570,849@520215", "1395,786@521235", "1389,936@521415",),
          driver=("d@512263-519463:3",)),
    Stage("wreck2", "a second checkpoint and patrol, won", 530863,
          [state("battle won", r"battle result: *victory", 521363)],
          press=("A@520515",),
          pointer=("1350,855@520315",),
          driver=("d@519863-530663:345",)),
    Stage("wreckbug1", "the results; Bug Mashing on the map, won", 463397,
          [call("StartChallenge", 458497), call("minigame_gameflow_control_success_outro_entry", 461300)],
          press=("A@456260", "A@456610", "A@457610", "A@457860", "STICK_UP@458260-458560", "SWING@458310-459210", "STICK_LEFT@458760-458910", "STICK_RIGHT@458960-459110", "A@460450", "A@460850", "A@462530", "STICK_LEFT@463193-463233",),
          pointer=("1431,939@456060", "570,849@456560", "1395,786@457580", "1389,936@457760", "1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("search2", "the junctions beyond walked; Bug Mashing again, won", 463013,
          [call("minigame_gameflow_control_success_outro_entry", 461013)],
          press=("STICK_LEFT@456008-456048", "STICK_RIGHT@456307-456347", "STICK_LEFT@456606-456646", "STICK_DOWN@456905-456945", "STICK_DOWN@457204-457244", "STICK_DOWN@457503-457543", "STICK_DOWN@457802-457842", "STICK_UP@458101-458141", "STICK_UP@458400-458440", "STICK_UP@458699-458739", "STICK_UP@458998-459038", "A@460450", "A@460850", "A@462530",),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("search3", "more walking; another Bug Mashing, won", 464909,
          [call("minigame_gameflow_control_success_outro_entry", 463200)],
          press=("STICK_RIGHT@456389-456429", "STICK_DOWN@456688-456728", "STICK_UP@456987-457027", "STICK_RIGHT@457286-457326", "STICK_LEFT@457585-457625", "STICK_RIGHT@457884-457924", "STICK_LEFT@458183-458223", "STICK_LEFT@458482-458522", "STICK_LEFT@458781-458821", "STICK_RIGHT@459080-459120", "A@462350", "A@462750", "A@464430",),
          pointer=("1401,786@462300", "1401,930@462700", "1320,855@464390",),
          driver=("d@463108-464300",)),
    Stage("search4", "more walking; another Bug Mashing, won", 463070,
          [call("minigame_gameflow_control_success_outro_entry", 461300)],
          press=("STICK_DOWN@456454-456494", "STICK_UP@456753-456793", "STICK_UP@457052-457092", "STICK_LEFT@457351-457391", "STICK_RIGHT@457650-457690", "STICK_UP@457949-457989", "STICK_DOWN@458248-458288", "STICK_UP@458547-458587", "STICK_DOWN@458846-458886", "STICK_DOWN@459145-459185", "A@460450", "A@460850", "A@462530",),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    Stage("pieces", "A on the Search junctions: three transmitter pieces (1/3 to 3/3)", 466043,
          [call("minigame_gameflow_control_success_outro_entry", 461300), call("AddJournalEntry", 464543), call("QuestCounterCleanUp", 464543)],
          press=("STICK_DOWN@456266-456306", "STICK_UP@456565-456605", "STICK_DOWN@456864-456904", "STICK_DOWN@457163-457203", "A@457472", "A@457771", "A@458070", "STICK_DOWN@458359-458399", "STICK_UP@458658-458698", "STICK_UP@458957-458997", "A@460450", "A@460850", "A@462530", "STICK_UP@463193-463233", "STICK_LEFT@463492-463532", "A@463801", "STICK_RIGHT@464190-464230", "STICK_DOWN@464489-464529", "STICK_RIGHT@464788-464828", "A@465097",),
          pointer=("1401,786@460400", "1401,930@460800", "1320,855@462490",),
          driver=("d@461208-462400",)),
    # Since #621 the talk waits: the moving challenge would stop the timed walk (90 frames sooner or later works too).
    Stage("zigtimer", "the pieces to Zig: two more, against the clock", 474633,
          [call("StartQuestTimer", 474233)],
          press=("STICK_LEFT@465280-465320", "STICK_LEFT@465580-465620", "STICK_DOWN@465880-465920", "STICK_DOWN@466180-466220", "STICK_DOWN@466480-466520", "A@472480", "A@473109", "A@473458", "A@473807", "A@474156", "A@474505",)),
    # Which junctions hold the two pieces is random; the countdown (60 s, the way back included) leaves no time to try
    # all five Search junctions.
    Stage("countdown", "both pieces found on the Search junctions in time", 471443,
          [call("QuestCounterCleanUp", 470543)],
          press=("STICK_UP@469447-469477", "STICK_UP@469596-469626", "STICK_UP@469745-469775", "STICK_UP@469894-469924", "STICK_DOWN@470043-470073", "A@470197", "STICK_UP@470291-470321", "STICK_UP@470440-470470", "STICK_UP@470589-470619", "A@470743", "STICK_DOWN@470837-470867", "STICK_DOWN@470986-471016", "STICK_LEFT@471135-471165", "STICK_DOWN@471284-471314", "STICK_DOWN@471433-471463",)),
    Stage("zigdone", "back to Zig before the clock runs out: the quest ends, Dr. Sonderbar waits in her Bio-Chamber", 473743,
          [call("EndQuest", 472543)],
          press=("STICK_DOWN@471582-471612", "A@472106", "A@472425", "A@472774",)),
    # Later stages go here (a deadline after 553200, frames counted from the run's start).
]

# Stages that run later than the frames written above: (first stage, frames). Everything from that stage on is
# moved as a whole: deadlines, markers and input. A battle that takes more rounds than it did (the random numbers
# of a run shift when a fix adds or removes a draw) needs one line here, not new numbers in every later stage.
SHIFTS = [
    ("transmitter", 3664),   # the spots left in `manuallabor` are more than in the first recording
    ("countdown", 5190),   # the wait before the talk in `zigtimer`
    ("search4", 1900),   # since #621 the Bug Mashing of `search3` comes later
    ("wreck2", 3000),   # room for the longer fight of `wreck1` (since #621)
    ("swampfight", 2800),   # since #621 the Bug Mashing of `swampbug3` comes 2800 frames later
    ("wreckbug1", 74866),   # wreckbug1: where the Bug Mashing starts
    ("search2", 7484),   # search2: where the Bug Mashing starts
    ("search3", 6804),   # search3: where the Bug Mashing starts
    ("search4", 6739),   # search4: where the Bug Mashing starts
    ("pieces", 6927),   # pieces: where the Bug Mashing starts
    ("zigship", 1363),   # the checkpoint battle ends 1363 frames later than the recording the stages after it were written from
    ("swampbug1", 94101),   # swampbug1: where the Bug Mashing starts
    ("swampbug2", 18497),   # swampbug2: where the Bug Mashing starts
    ("swampbug3", 6460),   # swampbug3: where the Bug Mashing starts
    ("bugmash5", 44492),   # bugmash5: where the Bug Mashing starts
    ("bugmash6", 13583),   # bugmash6: where the Bug Mashing starts
    ("trace5", 24895),   # the fifth forcefield (24888, 24895 and 24898 draw the recorded picture since #621)
    ("bugmash4", -389),  # the moving challenge arrives at 508552
    ("trace4", 9287),    # the fourth forcefield (9281, 9287 and 9291 draw the recorded picture since #621)
    ("trace4b", 15174),   # the forcefield beside the junction (15167, 15169, 15174 and 15180 draw the recorded picture)
    ("swpatrol2", -6589),  # since #621 the walk leaves right after trace4b (the moving challenge comes if it waits); this start wins the fight
    ("bugmash3", -470),  # this start frame lets the recorded swats win (since #621: -440, -470, -500, -560 do)
    ("trace3", 9447),    # the third forcefield (9442 and 9447 draw the recorded picture since #621)
    ("bugmash2", 572),   # the second Bug Mashing starts at 490000
    ("trace2", 8443),    # the second forcefield: this start frame draws the recorded picture
    ("zig2", 12),        # the frame picks the Electro-Trace picture: this one draws the recorded spiral and waves (7, 12 and 15 since #621)
    ("bugmash", 1611),   # since #621 the Soulcrusher patrol is won 1611 frames later
    ("fusion", -4023),   # the castle is reached at 320521 since the re-recorded pumpkin hunt
    ("pumpkin4", 850),   # the fourth pumpkin comes later now that patrol6 is short
    ("mayor5", 2700),    # the patrol before it is a nineteen round fight for the battle driver
    ("leo2", 200),       # a patrol on the way back
    ("electro", 450),    # a patrol again; since #621 this start also picks the recorded Electro-Trace picture (400 does too, not leo2)
    ("treasure", 225),   # #621 (1:1 weld aim) moved the random numbers: 200-250 walks between two patrols
    ("mayor5", 300),     # a pumpkin on the way keeps the walk waiting about 300 frames longer
    ("pumpkin1", 150),   # and the first pumpkin met 150 frames later still
    ("pumpkin2", 8500),  # patrol6's results are clicked late (recorded when that fight took eleven rounds)
    ("pumpkin3", 700),   # and the third pumpkin is met 700 frames later
    ("pumpkin4", 550),   # the fourth 550 frames later still
    ("repair7", 6350),   # the battle driver wins patrol7 at frame 294254; the screens after it follow
    ("castle6", -5977),  # the landing is reached at 430628 since the re-recorded patrols
    ("bugmash", 10900),  # a patrol meets the monster on the Bug Mashing node: battle, results and repair first
    ("mobcount2", -300), # since #621 the second town monster is beaten in round 8, at 178984: the Hyper-Chopper then starts 300 frames earlier
    ("pumpkin2", -80),   # and the second pumpkin comes 80 frames sooner after patrol6
    ("repair7", -3137),  # patrol7 is met before the fourth pumpkin and won at 291117
    ("pumpkin5", 1410),  # Field Repair starts with the fourth A on the results
    ("patrols", 1500),   # the patrol meets the monster at the walk's first step: three more steps to the Mayor
    ("residentula", 19883), # `patrols` (one fight more, one lost and avoided) ends 19883 frames later than recorded
]


def _shifted(text, by):
    """An input string ("A@100-200/50", "1380,720@100", "R:0,-3.5@100-119") `by` frames later."""
    return re.sub(r"@(\d+)(?:-(\d+))?",
                  lambda m: f"@{int(m.group(1)) + by}" + (f"-{int(m.group(2)) + by}" if m.group(2) else ""), text)


for _first, _by in SHIFTS:
    for _st in STAGES[[st.key for st in STAGES].index(_first):]:
        _st.path_shift += _by
        _st.deadline += _by
        _st.markers = [(what, pattern, after + _by if after else 0) for what, pattern, after in _st.markers]
        _st.press = tuple(_shifted(x, _by) for x in _st.press)
        _st.pointer = tuple(_shifted(x, _by) for x in _st.pointer)
        _st.accel = tuple(_shifted(x, _by) for x in _st.accel)
        _st.driver = tuple(_shifted(x, _by) for x in _st.driver)


class Judge:
    """Reads log lines and tracks the stages. `failed` holds the reason once the run is lost.
    `skipped` stages were passed by the run that made the savestate this run starts from (their frames in `done`)."""
    def __init__(self, stages, done=(), frame=0):
        self.stages, self.stage, self.frame = stages, len(done), frame
        self.skipped = len(done)
        self.missing = list(stages[self.stage].markers)   # the current stage's markers not seen yet
        self.done = list(done)                  # frame at which each passed stage was complete
        self.failed = None
        self.t0, self.wall = time.time(), {}    # wall seconds from the run's start at which each stage passed
        self.tail = []                          # the last lines that are not script trace

    @property
    def finished(self):
        return self.stage == len(self.stages)

    def line(self, s):
        m = FRAME.match(s)
        if m:
            self.frame = max(self.frame, int(m.group(1) or m.group(2)))
        if not s.startswith("[script]"):
            self.tail = (self.tail + [s.rstrip()[:200]])[-12:]
        if self.failed or self.finished:
            return
        if "crash: exception" in s:
            self.failed = f"crash at frame {self.frame}"
            return
        if s.startswith(("[port] --press ", "[port] --pointer ", "[port] --accel ", "[port] --save-state ")):   # an input or state the exe refused (or had no room for)
            self.failed = f"input refused: {s.strip()[:200]}"
            return
        if s.startswith("[port] STOP:") and "frame limit reached" not in s:
            self.failed = f"game stopped at frame {self.frame}: {s[len('[port] STOP: '):].strip()[:300]}"
            return
        for i, (what, pattern, after) in enumerate(self.missing):
            if self.frame >= after and pattern.search(s):
                del self.missing[i]
                break
        if not self.missing:
            self.wall[self.stage] = time.time() - self.t0
            self.done.append(self.frame)
            self.stage += 1
            if not self.finished:
                self.missing = list(self.stages[self.stage].markers)
        if not self.finished and self.frame > self.stages[self.stage].deadline:
            self.failed = f"not reached by frame {self.stages[self.stage].deadline}"

    def report(self, why, seconds, note=""):
        for i, st in enumerate(self.stages):
            if i < self.skipped:
                print(f"  (ok)  {st.key:9} frame {self.done[i]:>6}  {st.what}  [in the savestate]")
            elif i < len(self.done):
                at = f" {self.wall[i]:6.0f}s" if i in self.wall else ""
                print(f"  PASS  {st.key:9} frame {self.done[i]:>6}{at}  {st.what}")
            elif i == len(self.done):
                print(f"  FAIL  {st.key:9} {'':12}  {st.what}")
            else:
                print(f"  ----  {st.key:9} {'':12}  {st.what}")
        timing = f" ({seconds:.0f}s)" if seconds is not None else ""
        if self.finished:
            print(f"PLAYTHROUGH OK{timing}: {len(self.done)}/{len(self.stages)} stages, frame {self.frame}{note}")
            return 0
        st = self.stages[self.stage]
        waiting = "', '".join(m[0] for m in self.missing)
        reached = self.stages[self.stage - 1].key if self.stage else "nothing"
        print(f"PLAYTHROUGH FAIL{timing}: stage '{st.key}': {why}; waiting for '{waiting}'; "
              f"last passed: {reached}; log ends at frame {self.frame}{note}")
        for s in self.tail:
            print("    | " + s)
        return 1


def stub_count():
    """Game functions that were linked as stubs (an undefined function, e.g. after a rename)."""
    names, inside = [], False
    with open(os.path.join(PC, "port_link.txt"), errors="replace") as f:
        for s in f:
            if s.startswith("Game function stubs:"):
                inside = True
            elif inside:
                if not s.startswith("  0x"):
                    break
                names.append(s.strip())
    return names


def build():
    r = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        print("PLAYTHROUGH FAIL: build failed\n" + (r.stdout + r.stderr)[-2000:])
        return False
    return True


def exe_build(path=None):
    """The exe's identity as a savestate records it: the CRC-32 of the file, and when it was linked."""
    with open(path or os.path.join(PC, "monsterlab.exe"), "rb") as f:
        data = f.read()
    pe = int.from_bytes(data[0x3C:0x40], "little")
    stamp = int.from_bytes(data[pe + 8:pe + 12], "little")
    return f"{zlib.crc32(data) & 0xFFFFFFFF:08X}", time.strftime("%Y-%m-%d %H:%M:%S", time.localtime(stamp))


def read_index():
    try:
        with open(INDEX, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return None


def check_state(path, iso):
    """Asks the exe whether it loads that state -> (True, how) or (False, why)."""
    cmd = [os.path.join(PC, "monsterlab.exe"), "--check-state", path, "--no-ini", "--no-mods"] + (["--iso", iso] if iso else [])
    env = {k: v for k, v in os.environ.items() if not k.startswith("PORT_")}
    r = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors="replace", timeout=120)
    line = next((l for l in (r.stdout + r.stderr).splitlines() if l.startswith("state ")), (r.stdout + r.stderr).strip()[-400:])
    text = line.split(": ", 1)[1] if ": " in line else line
    return r.returncode == 0, text


def state_for(stages, first, iso=None, strict=False):
    """The savestate to start stage number `first` from -> (path, frame, frames the earlier stages passed at, note),
    or a message that says why there is none."""
    index = read_index()
    build, built = exe_build()
    if not index:
        return f"no savestates in {os.path.relpath(STATES, ROOT)}: run `python tools/playthrough.py --refresh` once (a full run)"
    other = index.get("build") != build
    if other and strict:
        return (f"--strict: the savestates were made by build {index.get('build')} (linked {index.get('built')}), "
                f"the exe is build {build} (linked {built}): run `python tools/playthrough.py --refresh` (a full run)")
    done = []
    for st in stages[:first]:
        if st.key not in index["done"]:
            return (f"the run that made the savestates did not pass stage '{st.key}', so there is no state to start "
                    f"'{stages[first].key}' from: fix that stage first, or start at an earlier one")
        done.append(index["done"][st.key])
    frames = [f for f in index["states"] if f <= done[-1]]
    if not frames:
        return f"no savestate before stage '{stages[first].key}' (it starts at frame {done[-1]})"
    path = os.path.join(STATES, f"f{max(frames):06d}.mlst")
    if not os.path.exists(path):
        return f"{os.path.relpath(path, ROOT)} is gone: run `python tools/playthrough.py --refresh`"
    note = "made by this build"
    if other:
        ok, how = check_state(path, iso)
        if not ok:
            return f"this exe cannot load the savestates: {how}. Run `python tools/playthrough.py --refresh` (a full run)"
        note = how
    return path, max(frames), done, note


def write_index(stages, judge):
    """After a run from boot: keep, for every stage, the newest state before it started; list them."""
    build, built = exe_build(EXE)                             # the copy that ran: build/pc may have been rebuilt meanwhile
    done = {st.key: judge.done[i] for i, st in enumerate(stages) if i < len(judge.done)}
    have = sorted(int(os.path.basename(p)[1:7]) for p in glob.glob(os.path.join(STATES, "f??????.mlst")))
    keep = set()
    for frame in list(done.values()) + [judge.frame]:        # the last one: where a failed stage can be tried again from
        before = [f for f in have if f <= frame]
        if before:
            keep.add(max(before))
    for f in have:
        if f not in keep:
            os.remove(os.path.join(STATES, f"f{f:06d}.mlst"))
    with open(INDEX, "w", encoding="utf-8") as f:
        json.dump({"build": build, "built": built, "made": time.strftime("%Y-%m-%d %H:%M:%S"),
                   "done": done, "states": sorted(keep)}, f, indent=1)


def input_lines(stages):
    """The stages' scripted input as the lines of an --input-file."""
    lines = []
    for st in stages:
        lines += [f"press {p}" for p in st.press]
        lines += [f"accel {p}" for p in st.accel]
        lines += [f"driver {p.split('@')[1]}" for p in st.driver]
        for p in st.pointer:
            xy, at = p.split("@")
            x, y = (int(v) for v in xy.split(","))
            lines.append(f"pointer {round(x * WIDTH / 1920)},{round(y * HEIGHT / 1080)}@{at}")
        if st.path:
            src = os.path.join(ROOT, 'tools', st.path)
            if st.path_shift:       # a shifted copy of the path file (its frames are moved like the stage's)
                os.makedirs(os.path.join(ROOT, 'build', 'playthrough'), exist_ok=True)
                src = os.path.join(ROOT, 'build', 'playthrough', f"shifted_{st.key}_{st.path}")
                with open(os.path.join(ROOT, 'tools', st.path), encoding="utf-8") as fin, open(src, "w", encoding="utf-8") as fout:
                    for ln in fin:
                        t = ln.split()
                        fout.write(f"{int(t[0]) + st.path_shift} {t[1]} {t[2]}" + chr(10) if len(t) == 3 and t[0].isdigit() else ln)
            lines.append(f"pointer-path {os.path.relpath(src, ROOT)}")
    return lines


def state_every(end):
    """Frames between the savestates of a run to frame `end`: STATE_EVERY, wider when that would be too many."""
    every = STATE_EVERY
    while end // every > STATE_MAX:
        every += 100
    return every


def run(stages, iso, seconds, gpu=False, start=None, draw=False):
    """start: (state file, its frame, frames the stages before passed at) to go on from a savestate; None plays from boot
    and writes the savestates."""
    judge = Judge(stages, start[2], start[1]) if start else Judge(stages)
    os.makedirs(OUT, exist_ok=True)
    shutil.rmtree(os.path.join(OUT, "save"), ignore_errors=True)    # a save would add "Continue" and move the menu
    shutil.copy2(os.path.join(PC, "monsterlab.exe"), EXE)
    shutil.copy2(os.path.join(PC, "monsterlab.map"), os.path.splitext(EXE)[0] + ".map")   # names in crash reports
    # --ui-centred --no-wide-3d: the widescreen layout the pointer positions were recorded for (2D centred, the 4:3 views
    # stretched); the other layouts move what the pointer hits on the screen.
    cmd = [EXE, "--to-menu", "--fast", "--no-audio", "--no-movies", "--no-ini", "--no-mods", "--ui-centred", "--no-wide-3d",
           "--res", f"{WIDTH}x{HEIGHT}", "--draw-every", "1" if draw else str(DRAW_EVERY),
           "--frames", str(stages[-1].deadline + 1), "--seconds", str(seconds)]
    every = state_every(stages[-1].deadline)
    if start:
        cmd += ["--load-state", start[0]]
        # the states after the start too, so that a stage that fails later can be tried again from just before it
        for frame in range(every, stages[-1].deadline, every):
            if frame > start[1]:
                cmd += ["--save-state", os.path.relpath(os.path.join(STATES, f"f{frame:06d}.mlst"), ROOT) + f"@{frame}"]
    else:
        os.makedirs(STATES, exist_ok=True)
        # States of an older build are of no use. Only this tool's files go: the folder also has the player's slots.
        for old in glob.glob(os.path.join(STATES, "f??????.mlst")) + glob.glob(INDEX):
            os.remove(old)
        # Relative to the run's folder (cwd=ROOT): about 230 absolute paths went past Windows' 32k command line.
        for frame in range(every, stages[-1].deadline, every):
            cmd += ["--save-state", os.path.relpath(os.path.join(STATES, f"f{frame:06d}.mlst"), ROOT) + f"@{frame}"]
    # The scripted input goes into a file: as options it grew past Windows' 32k command line.
    with open(INPUT, "w", encoding="utf-8") as f:
        f.write("\n".join(input_lines(stages)) + "\n")
    cmd += ["--input-file", os.path.relpath(INPUT, ROOT)]
    if iso:
        cmd += ["--iso", iso]
    if gpu:
        cmd += ["--gpu"]
    env = {k: v for k, v in os.environ.items() if not k.startswith("PORT_")}
    # PORT_PLAIN_PRELOAD: castle rooms preload from their plain files, as when the route was recorded. From the packed ones
    # (#637) they are there a few frames sooner; the particles then draw other random numbers and every later patrol moves.
    env.update(PORT_SCRIPT_TRACE="1", PORT_STATE_LOG="1", PORT_PLAIN_PRELOAD="1", MONSTERLAB_SAVE=os.path.join(OUT, "save"))
    proc = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            text=True, errors="replace")
    lines = queue.Queue(maxsize=10000)

    def pump():
        for s in proc.stdout:
            lines.put(s)
        lines.put(None)

    threading.Thread(target=pump, daemon=True).start()
    why, frame, moved, grace = None, 0, time.time(), None
    with open(LOG, "w", encoding="utf-8", errors="replace") as log:
        while True:
            try:
                s = lines.get(timeout=1)
            except queue.Empty:
                s = ""
            if s is None:
                break
            if s:
                log.write(s)
                judge.line(s)
            now = time.time()
            if judge.frame != frame:
                frame, moved = judge.frame, now
            if judge.finished:
                break
            if judge.failed:
                # a crash report or STOP follows over the next lines: read on briefly
                grace = grace or now + (3 if judge.failed.startswith(("crash", "game stopped")) else 0)
                if now >= grace:
                    why = judge.failed
                    break
            elif now - moved > STALL:
                why = f"stalled: no new frame for {STALL}s (the game hangs or loops)"
                break
    if proc.poll() is None and (judge.finished or why):
        proc.kill()
    code = proc.wait()
    if not judge.finished and why is None and code == 0:
        why = judge.failed or "markers not seen before the frame limit"
    elif not judge.finished and why is None:
        why = judge.failed or f"the game ended early with exit code {code} (no crash report: killed, or MSVC's stack check)"
    write_index(stages, judge)
    return judge, why


def main():
    ap = argparse.ArgumentParser(description="headless playthrough test of the PC port")
    ap.add_argument("--iso", help="disc image or extracted disc (default: orig/RM7P4F or MONSTERLAB_DATA)")
    ap.add_argument("--no-build", action="store_true", help="use the exe in build/pc as it is")
    ap.add_argument("--stop-after", metavar="STAGE", help="end the test after this stage")
    ap.add_argument("--seconds", type=int, default=4000, help="wall-clock limit of the game run (default 4000; a full run takes about 10 minutes, with --draw hours)")
    ap.add_argument("--retries", type=int, default=0, help="runs to repeat after a stall (default 0; crashes are never retried)")
    ap.add_argument("--gpu", action="store_true", help="draw on the graphics card; only for problems that need it (parallel runs can crash the driver)")
    ap.add_argument("--draw", action="store_true", help=f"draw every frame, not one in {DRAW_EVERY} (many times slower; for renderer problems)")
    ap.add_argument("--from", dest="start", metavar="STAGE", help="start at this stage from a savestate of the last full run (build/pc/states)")
    ap.add_argument("--refresh", action="store_true", help="play from boot and make the savestates again (what a run without --from does anyway)")
    ap.add_argument("--strict", action="store_true", help="with --from: only a state of this very exe, not of an earlier build with the same layout")
    ap.add_argument("--list", action="store_true", help="list the stages")
    ap.add_argument("--check-log", metavar="FILE", help="judge a saved log instead of running the game")
    a = ap.parse_args()
    stages = STAGES
    if a.stop_after:
        keys = [s.key for s in STAGES]
        if a.stop_after not in keys:
            ap.error(f"unknown stage {a.stop_after}; stages: {', '.join(keys)}")
        stages = STAGES[:keys.index(a.stop_after) + 1]
    if a.list:
        for s in stages:
            print(f"{s.key:9} by frame {s.deadline:>6}  {s.what}  [{'; '.join(m[0] for m in s.markers)}]")
        return 0
    if a.check_log:
        judge = Judge(stages)
        with open(a.check_log, encoding="utf-8", errors="replace") as f:
            for s in f:
                judge.line(s)
        return judge.report(judge.failed or "marker not in the log", None)
    t0 = time.time()
    if not a.no_build and not build():
        return 1
    stubs = stub_count()
    if stubs:
        print(f"PLAYTHROUGH FAIL: {len(stubs)} game function(s) linked as stubs (build/pc/port_link.txt):\n    "
              + "\n    ".join(stubs[:15]))
        return 1
    start = None
    if a.start and not a.refresh:
        keys = [s.key for s in stages]
        if a.start not in keys:
            ap.error(f"unknown stage {a.start}; stages: {', '.join(keys)}")
        if keys.index(a.start) > 0:
            start = state_for(stages, keys.index(a.start), a.iso, a.strict)
            if isinstance(start, str):
                print(f"PLAYTHROUGH FAIL: {start}")
                return 1
            print(f"  from the savestate of frame {start[1]} ({os.path.relpath(start[0], ROOT)}; {start[3]})", flush=True)
    judge, why = run(stages, a.iso, a.seconds, a.gpu, start, a.draw)
    note = ""
    for n in range(a.retries):
        if not (why and why.startswith("stalled")):
            break
        kept = os.path.join(OUT, "stall.log")
        shutil.copy2(LOG, kept)
        note = f"; NOTE: the first run hung at frame {judge.frame} ({os.path.relpath(kept, ROOT)}), this is a retry"
        print(f"  {why} at frame {judge.frame}; retrying", flush=True)
        judge, why = run(stages, a.iso, a.seconds, a.gpu, start, a.draw)
    code = judge.report(why, time.time() - t0, note)
    if code:
        print(f"    full log: {os.path.relpath(LOG, ROOT)}")
    return code


if __name__ == "__main__":
    sys.exit(main())
