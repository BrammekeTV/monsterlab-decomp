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

Savestates (docs/savestates.md): a run from boot writes a state every 1000 frames into build/pc/states and,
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
STATE_EVERY = 1200                                    # a run from boot writes a state every this many frames
                                                      # (500 pushed the command line past Windows' 32k)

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
# The matching robot is drawn at random each round (left, right, right, right, left, middle, left, middle, right,
# left, right, left, right here), so the list goes with the run's random numbers: re-record it when they shift.
ROBO_SMASHES = [(106800, ""), (106860, "RIGHT"), (107120, "LEFT"), (107180, ""), (107440, "LEFT"), (107500, ""),
                (107760, "LEFT"), (107820, ""), (108080, ""), (108140, "RIGHT"), (108400, "LEFT"), (108460, "RIGHT"),
                (108720, ""), (108780, "RIGHT"), (109040, "LEFT"), (109100, "RIGHT"), (109360, "LEFT"), (109420, ""),
                (109680, ""), (109740, "RIGHT"), (110000, "LEFT"), (110060, ""), (110320, ""), (110380, "RIGHT"),
                (110640, "LEFT"), (110700, "")]

# The Hyper-Chopper's steering (frames of the run): the remote tilted left or right, 0.5 g, to drive over the energy
# pads and around the obstacles. Recorded by a search (a temporary energy probe, 80 frames ahead, three choices per 40 frames); the track is
# chosen at random, so a change that moves the random numbers needs it recorded again.
HYPER_CHOPPER_TILTS = """
    TILT_RIGHT@224734-224773 TILT_LEFT@224774-224813 TILT_RIGHT@224814-224853 TILT_LEFT@224894-224933
    TILT_RIGHT@224974-225013 TILT_LEFT@225094-225133 TILT_LEFT@225174-225213 TILT_RIGHT@225214-225253
    TILT_RIGHT@225294-225333 TILT_LEFT@225334-225373 TILT_RIGHT@225654-225693 TILT_LEFT@225694-225733
    TILT_RIGHT@225774-225813 TILT_LEFT@225814-225893 TILT_RIGHT@225894-225933 TILT_RIGHT@226054-226093
    TILT_LEFT@226094-226133 TILT_RIGHT@226134-226173 TILT_LEFT@226174-226213 TILT_RIGHT@226294-226333
    TILT_LEFT@226334-226373 TILT_RIGHT@226374-226413 TILT_LEFT@226414-226453 TILT_LEFT@226574-226613
    TILT_RIGHT@226654-226693 TILT_LEFT@226734-226773 TILT_RIGHT@226814-226853 TILT_LEFT@226854-226893
    TILT_RIGHT@226974-227013 TILT_RIGHT@227134-227173 TILT_LEFT@227174-227213 TILT_RIGHT@227214-227253
    TILT_LEFT@227374-227413 TILT_RIGHT@227494-227533 TILT_LEFT@227574-227613 TILT_RIGHT@227654-227693
    TILT_RIGHT@227774-227813 TILT_LEFT@227814-227853 TILT_RIGHT@227854-227893 TILT_LEFT@227894-227933
    TILT_RIGHT@228014-228053 TILT_LEFT@228094-228133 TILT_RIGHT@228254-228293 TILT_LEFT@228454-228493
    TILT_RIGHT@228494-228533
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
    # junction next to Leo: the walk starts at 86800, between two passes (the menus' particle effects draw random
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
    # before #327) and a patrolling monster meets the walk on the node below the Mayor's.
    Stage("patrol2", "the walk toward the Mayor: a checkpoint, a patrol, the arena", 129410,
          [call("SaveCheckPoint", 127560), level("village_arena", 128510), state("battle round 1", r"battle phase \d+ round 1 ", 128510)],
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
          press=("UP@142210-142310", "LEFT@142610-142710", "A@144460", "A@146960-149510/150", "A@150460", "A@150710"),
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
    # The stick right, not up: the head's attack works once in this battle and then only the recharge is left
    # (choice 4E every round, lost in round 25); the right arm's attack (choice 140) wins in round 9, at 178452.
    Stage("mobwon2", "the second town monster beaten (round 9), Victory screen", 178910,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 174410), call("SetUpCombatResultsScreen", 174410)],
          press=("A@173960-178810/150", "STICK_RIGHT@174010-174910", "STICK_RIGHT@175210-176110",
                 "STICK_RIGHT@176410-177310", "STICK_RIGHT@177610-178510", "STICK_RIGHT@178810-178910"),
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
    # buffers for the hit tests' two results, and a too small matrix in fn_800C44C0).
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
          [call("minigame_gameflow_control_success_outro_entry", 228610), call("SetFinalExperimentScore", 228810)],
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
    Stage("patrol5", "toward the town gate: a patrol meets the walk and is beaten", 254500,
          [level("village_arena", 247000), state("battle phase 8 (enemy defeated)", r"battle phase 8 ",
           247800), call("SetUpCombatRewardsScreen", 250400), call("ExplorationInit", 250400)],
          press=("LEFT@245930-246030", "UP@246430-246530", "RIGHT@246930-247030", "RIGHT@247430-247530",
                 "STICK_UP@248124-248974", "A@248174-250446/150", "STICK_UP@249274-250174", "A@251246",
                 "A@251746", "A@252746", "A@253246", "A@253846"),
          pointer=("1434,954@246000", "1434,954@246500", "1434,954@247000", "1434,954@247500",
                 "1380,720@248124", "1431,939@251046", "1350,855@252646")),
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
    Stage("patrol6", "a patrol on the way, beaten (a long battle)", 285000,
          [state("battle phase 8 (enemy defeated)", r"battle phase 8 ", 271400), call("ExplorationInit",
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
    # Waiting out a patrol on the node, a fourth pumpkin walks in.
    Stage("pumpkin4", "the fourth pumpkin smashed; the patrol on the node meets the monster at once", 273000,
          [call("PumpkinDeathExit", 270700)],
          press=("UP@272325-272425", "RSHAKE@270659-270959"),
          pointer=("1350,855@271890", "1350,855@272290")),
    # UP meets a patrol: A on the attacks with the stick up.
    Stage("patrol7", "a patrol beaten (a long battle, the battle driver), the Victory screen", 290000,
          [level("village_arena", 270700), state("battle won", r"battle result: victory", 274000)],
          press=("A@273089", "A@273389"), driver=("d@271000-289800",),
          pointer=("1380,720@271791", "1431,939@284250")),
    # The monster is damaged from the patrols: the wrench, the head and the arms repaired.
    Stage("repair7", "results, the awards screen's wrench: Field Repair, back on the map", 282800,
          [call("StartChallenge", 280000), call("AssignFieldRepairHealthPointsToPlayer", 282000)],
          press=("A@279677", "A@280027", "A@281027", "A@281277", "STICK_UP@281677-281977",
                 "SWING@281727-282627", "STICK_LEFT@282177-282327", "STICK_RIGHT@282377-282527"),
          pointer=("570,849@279977", "1395,786@280997", "1389,936@281177")),
    # On the way up the town.
    Stage("pumpkin5", "the fifth pumpkin: 5/8", 284700,
          [call("QuestCounterUpdateNumber", 282600)],
          press=("RIGHT@282870-282970", "RSHAKE@282565-282865")),
    # A patrol meets the idle monster here, so it walks away at once; three steps to the next junction, where the
    # pumpkin walks in: shaken (6/8). A closes the radio message.
    Stage("pumpkin6", "the sixth pumpkin: 6/8", 285950,
          [call("QuestCounterUpdateNumber", 283500)],
          press=("RIGHT@283075-283175", "UP@283575-283675", "LEFT@284075-284175", "RSHAKE@283310-283610",
                 "A@283990", "A@284290", "A@284690")),
    # The walk goes on until a patrol turns up (left of the junction): A on the attacks every 150 frames, the
    # stick up for 900 of every 1200 (the other 300 recharge), then the results screens.
    Stage("patrol8", "a patrol in the way: beaten (the battle driver), the results", 299450,
          [state("battle won", r"battle result: victory", 290000), call("ExplorationInit",
           296100)],
          press=("UP@285716-285816", "DOWN@286216-286316", "LEFT@286716-286816", "UP@287216-287316",
                 "RIGHT@287716-287816", "LEFT@288216-288316", "UP@288716-288816", "A@294666", "A@295166", "A@296166",
                 "A@296666", "A@297266"),
          driver=("d@284400-310000",),
          pointer=("1431,939@294466", "1350,855@296066")),
    # No pumpkin comes for a long time: the walk looks at one junction after the other (found with build/drive.py,
    # see the hand-over notes) until one walks into the monster on the way to the east.
    Stage("pumpkin7", "the seventh pumpkin: 7/8", 319350,
          [call("QuestCounterUpdateNumber", 316800)],
          press=("RIGHT@299889-299989", "LEFT@300389-300489", "UP@300889-300989", "DOWN@301389-301489",
                 "LEFT@301889-301989", "UP@302389-302489", "RIGHT@302889-302989", "UP@303389-303489",
                 "RIGHT@303889-303989", "LEFT@304389-304489", "DOWN@304889-304989", "RIGHT@305389-305489",
                 "DOWN@305889-305989", "RIGHT@306389-306489", "LEFT@306889-306989", "DOWN@307389-307489",
                 "LEFT@307889-307989", "LEFT@308389-308489", "UP@308889-308989", "DOWN@309389-309489",
                 "RIGHT@309889-309989", "UP@310389-310489", "DOWN@310889-310989", "LEFT@311389-311489",
                 "LEFT@311889-311989", "DOWN@312389-312489", "RIGHT@315389-315489", "DOWN@315889-315989",
                 "DOWN@316389-316489", "RIGHT@316889-316989", "RSHAKE@316710-317010", "A@317340", "A@317640",
                 "A@318040")),
    # LEFT, then the last pumpkin walks in: at 8/8 the counter goes and the quest log gets its next entry.
    Stage("pumpkin8", "the eighth pumpkin: the Pumpkin Panic counter is full", 322350,
          [call("AddJournalEntry", 317200), call("QuestCounterCleanUp", 317300)],
          press=("RSHAKE@317110-317410", "A@317740", "A@318040", "A@318440", "LEFT@318700-318800")),
    # Back to the town gate. A on the Mayor: he admits the Baron made him allow the house on the hill; Fuseless
    # calls the player home.
    Stage("mayor6", "the quest log says Speak with the Mayor: his thanks, Pumpkin Panic ends", 332850,
          [state("on the Mayor's node", r"map node 954463866 ", 326050), call("StartConversationID",
           326550), call("EndQuest", 330050)],
          press=("UP@324049-324149", "RIGHT@324549-324649", "UP@325049-325149", "LEFT@325549-325649",
                 "UP@326049-326149", "A@326619", "A@327119", "A@327719", "A@328319", "A@328919-331019/400",
                 "DOWN@332300-332400"),
          pointer=("1350,855@326539", "1350,855@332270")),
    # Down the town to the landing node; A returns to the castle.
    Stage("castle5", "to the landing node, A: the Command Room", 306000,
          [state("on the landing node", r"map node -1355730958 ", 301100), level("castle_communication",
           303600)],
          press=("DOWN@301554-301654", "LEFT@302054-302154", "DOWN@302554-302654", "RIGHT@303054-303154",
                 "A@303600"),
          pointer=("1350,855@301519", "1350,855@302019", "1350,855@302519", "1350,855@303019",
                 "1350,855@303519")),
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
    Stage("patrol1", "Patrol battle won, back to the Mayor: he sends you to the house on the hill (StartQuest, journal)", 352800,
          [state("battle phase 8 (patrol monster beaten)", r"battle phase 8 ", 337000), call("SetUpCombatRewardsScreen", 338500), call("StartQuest", 349000), call("AddJournalEntry", 352000)],
          press=(
         "LEFT@333030-333130", "UP@333530-333630", "RIGHT@334030-334130", "UP@334530-334630", "A@336186-339236/150",
         "STICK_UP@336136-337036", "STICK_UP@337336-338236", "STICK_UP@338536-339236", "A@340036", "A@340386",
         "A@341386", "A@341636", "STICK_UP@342036-342336", "SWING@342086-342986", "STICK_LEFT@342536-342686",
         "STICK_RIGHT@342736-342886", "A@343536", "RIGHT@344066-344166", "UP@344566-344666", "LEFT@345066-345166", "UP@345566-345666", "A@346056", "A@348056",
         "A@349656", "RIGHT@350266-350366", "RIGHT@350766-350866", "RIGHT@351266-351366", "RIGHT@351766-351866",
         "A@352256",
),
          pointer=(
         "1434,954@332995", "1434,954@333495", "1434,954@333995", "1434,954@334495", "1434,954@334995",
         "1434,954@336131", "1380,720@336136", "1431,939@339836", "570,849@340336", "1395,786@341356",
         "1389,936@341536", "1350,855@343436", "1350,855@344031", "1350,855@344531", "1350,855@345031", "1350,855@345531", "1350,855@346031",
         "1350,855@347231", "1260,594@347256", "1260,594@348031", "1260,594@348931", "1260,594@348956",
         "1260,594@349631", "1260,594@350231", "1260,594@350731", "1260,594@351231", "1260,594@351731",
         "1260,594@352231",
)),
    # Three more patrol battles (generic input: A every 150 frames, the stick up for 900 of every 1200, the wrench and the
    # repairs after each) while the walk looks for them to the east and north, then up to the junction next to Residentula's house.
    Stage("patrols", "Three more patrol battles won (the monster grows) and the walk to the junction before the house on the hill", 394404,
          [state("battle phase 8 (patrol monster beaten)", r"battle phase 8 ", 362104), call("SetUpCombatRewardsScreen", 363604), state("on the junction before the house", r"map node -780119217 ", 393104)],
          press=("DOWN@354479-354579", "UP@354979-355079", "DOWN@355479-355579", "UP@355979-356079",
                 "DOWN@356479-356579", "UP@356979-357079", "DOWN@357479-357579", "UP@357979-358079",
                 "DOWN@358479-358579", "UP@358979-359079", "LEFT@359479-359579", "UP@359979-360079",
                 "RIGHT@360479-360579", "UP@360979-361079", "A@361763-363853/150", "STICK_UP@361713-362613",
                 "STICK_UP@362913-363813", "A@365403", "A@365753", "A@366753", "A@367003",
                 "STICK_UP@367403-367703", "SWING@367453-368353", "STICK_LEFT@367903-368053",
                 "STICK_RIGHT@368103-368253", "A@368903", "UP@369183-369283", "LEFT@369683-369783",
                 "LEFT@370183-370283", "A@370750-374790/150", "STICK_UP@370700-371600",
                 "STICK_UP@371900-372800", "STICK_UP@373100-374000", "STICK_UP@374300-374790", "A@376340",
                 "A@376690", "A@377690", "A@377940", "STICK_UP@378340-378640", "SWING@378390-379290",
                 "STICK_LEFT@378840-378990", "STICK_RIGHT@379040-379190", "A@379840", "LEFT@380120-380220",
                 "LEFT@380620-380720", "LEFT@381420-381520", "A@381990-387230/150", "STICK_UP@381940-382840",
                 "STICK_UP@383140-384040", "STICK_UP@384340-385240", "STICK_UP@385540-386440",
                 "STICK_UP@386740-387230", "A@388780", "A@389130", "A@390130", "A@390380",
                 "STICK_UP@390780-391080", "SWING@390830-391730", "STICK_LEFT@391280-391430",
                 "STICK_RIGHT@391480-391630", "A@392280", "LEFT@392560-392660", "UP@393060-393100",
                 "LEFT@393133-393233",),
          pointer=("1380,720@361713", "1431,939@365203", "570,849@365703", "1395,786@366723", "1389,936@366903",
                 "1350,855@368803", "1380,720@370700", "1431,939@376140", "570,849@376640", "1395,786@377660",
                 "1389,936@377840", "1350,855@379740", "1380,720@381940", "1431,939@388580", "570,849@389080",
                 "1395,786@390100", "1389,936@390280", "1350,855@392180", "1350,855@393040",)),
    Stage("residentula", "Residentula beaten: left arm blocks (return damage) on the odd rounds, the legs' Side Kick on the even ones", 412000,
          [state("battle phase 8 (Residentula beaten)", r"battle phase 8 round 3\d ", 411000), call("SetUpCombatRewardsScreen", 411000), call("AddBadge", 411000)],
          press=(
         "A@398950-416000/40", "STICK_LEFT@398954-399354", "STICK_DOWN@399374-399774", "STICK_LEFT@399729-400129",
         "STICK_DOWN@399918-400318", "STICK_LEFT@400105-400505", "STICK_DOWN@400338-400738",
         "STICK_LEFT@401133-401533", "STICK_DOWN@401373-401773", "STICK_LEFT@401753-402153",
         "STICK_DOWN@401934-402334", "STICK_LEFT@402315-402715", "STICK_DOWN@402973-403373",
         "STICK_LEFT@403399-403799", "STICK_DOWN@403618-404018", "STICK_LEFT@404488-404888",
         "STICK_DOWN@404666-405066", "STICK_LEFT@405041-405441", "STICK_DOWN@405258-405658",
         "STICK_LEFT@405616-406016", "STICK_DOWN@406253-406653", "STICK_LEFT@406731-407131",
         "STICK_DOWN@406872-407272", "STICK_LEFT@407768-408168", "STICK_DOWN@407978-408378",
         "STICK_LEFT@408431-408831", "STICK_DOWN@408906-409306", "STICK_LEFT@409183-409583",
         "STICK_DOWN@409334-409734", "STICK_LEFT@409769-410169", "STICK_DOWN@410013-410413",
         "STICK_LEFT@410886-411286",
),
          pointer=(
         "1380,720@398930", "1380,900@398954", "1380,720@399374", "1380,900@399729", "1380,720@399918",
         "1380,900@400105", "1380,720@400338", "1380,900@401133", "1380,720@401373", "1380,900@401753",
         "1380,720@401934", "1380,900@402315", "1380,720@402973", "1380,900@403399", "1380,720@403618",
         "1380,900@404488", "1380,720@404666", "1380,900@405041", "1380,720@405258", "1380,900@405616",
         "1380,720@406253", "1380,900@406731", "1380,720@406872", "1380,900@407768", "1380,720@407978",
         "1380,900@408431", "1380,720@408906", "1380,900@409183", "1380,720@409334", "1380,900@409769",
         "1380,720@410013", "1380,900@410886", "1350,855@411810",
)),
    Stage("mayorback", "The Mayor thanks you, the quest ends; down the map to the castle landing", 419800,
          [call("StartConversationID", 414000), call("AddJournalEntry", 414000), state("map: the castle landing", r"map node -1355730958 ", 418500)],
          press=(
         "DOWN@412130-412230", "RIGHT@412630-412730", "RIGHT@413130-413230", "DOWN@413630-413730",
         "DOWN@414130-414230", "A@414640-415000/150", "A@415160", "DOWN@415280-415380", "DOWN@415780-415880",
         "LEFT@416280-416380", "DOWN@416780-416880", "DOWN@417280-417380", "LEFT@417780-417880",
         "DOWN@418280-418380", "DOWN@418780-418880", "RIGHT@419280-419380",
),
          pointer=(
         "1350,855@412095", "1350,855@412595", "1350,855@413095", "1350,855@413595", "1350,855@414095",
         "1350,855@414595", "1350,855@415245", "1350,855@415745", "1350,855@416245", "1350,855@416745",
         "1350,855@417245", "1350,855@417745", "1350,855@418245", "1350,855@418745", "1350,855@419245",
         "1350,855@419745",
)),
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
    Stage("bugmash", "Bug Mashing: the instructions, the bugs swatted, the Success screen, back on the map", 463000,
          [call("StartChallenge", 459000), call("minigame_gameflow_control_gameplay_entry", 461000),
           call("minigame_gameflow_control_success_outro_entry", 462000), call("DeinitChallenge", 462400),
           state("back on the map", r"map node -1910871985 ", 462600)],
          press=("UP@459000-459100", "A@460450", "A@460850", "NSWING@461400-462400", "A@462530"),
          pointer=("900,1350@458900", "1401,786@460400", "1401,930@460800", "1320,855@462490"),
          path="playthrough_neverglades_bug_path.txt"),
    # Later stages go here (a deadline after 458400, frames counted from the run's start).
]

# Stages that run later than the frames written above: (first stage, frames). Everything from that stage on is
# moved as a whole: deadlines, markers and input. A battle that takes more rounds than it did (the random numbers
# of a run shift when a fix adds or removes a draw) needs one line here, not new numbers in every later stage.
SHIFTS = [
    ("mayor5", 300),     # a pumpkin on the way keeps the walk waiting about 300 frames longer
    ("pumpkin1", 150),   # and the first pumpkin met 150 frames later still
    ("pumpkin2", 8500),  # the patrol of patrol6 takes eleven rounds, not four
    ("pumpkin3", 700),   # and the third pumpkin is met 700 frames later
    ("pumpkin4", 550),   # the fourth 550 frames later still
    ("repair7", 6350),   # the battle driver wins patrol7 at frame 294254; the screens after it follow
    ("pumpkin6", 1300),  # the fifth pumpkin is met later
    ("castle5", 31246),  # pumpkins 6 to 8: a long walk and a third battle
    ("patrols", 1000),   # the first patrol is met at another node: two more steps to the Mayor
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


def run(stages, iso, seconds, gpu=False, start=None, draw=False):
    """start: (state file, its frame, frames the stages before passed at) to go on from a savestate; None plays from boot
    and writes the savestates."""
    judge = Judge(stages, start[2], start[1]) if start else Judge(stages)
    os.makedirs(OUT, exist_ok=True)
    shutil.rmtree(os.path.join(OUT, "save"), ignore_errors=True)    # a save would add "Continue" and move the menu
    shutil.copy2(os.path.join(PC, "monsterlab.exe"), EXE)
    shutil.copy2(os.path.join(PC, "monsterlab.map"), os.path.splitext(EXE)[0] + ".map")   # names in crash reports
    cmd = [EXE, "--to-menu", "--fast", "--no-audio", "--no-movies", "--no-ini", "--no-mods",
           "--res", f"{WIDTH}x{HEIGHT}", "--draw-every", "1" if draw else str(DRAW_EVERY),
           "--frames", str(stages[-1].deadline + 1), "--seconds", str(seconds)]
    if start:
        cmd += ["--load-state", start[0]]
        # the states after the start too, so that a stage that fails later can be tried again from just before it
        for frame in range(STATE_EVERY, stages[-1].deadline, STATE_EVERY):
            if frame > start[1]:
                cmd += ["--save-state", os.path.relpath(os.path.join(STATES, f"f{frame:06d}.mlst"), ROOT) + f"@{frame}"]
    else:
        os.makedirs(STATES, exist_ok=True)
        # States of an older build are of no use. Only this tool's files go: the folder also has the player's slots.
        for old in glob.glob(os.path.join(STATES, "f??????.mlst")) + glob.glob(INDEX):
            os.remove(old)
        # Relative to the run's folder (cwd=ROOT): about 230 absolute paths went past Windows' 32k command line.
        for frame in range(STATE_EVERY, stages[-1].deadline, STATE_EVERY):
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
    env.update(PORT_SCRIPT_TRACE="1", PORT_STATE_LOG="1", MONSTERLAB_SAVE=os.path.join(OUT, "save"))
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
