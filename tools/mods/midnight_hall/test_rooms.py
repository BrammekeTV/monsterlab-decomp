"""Midnight Hall: the new door in the Grand Hall and the Moon Library behind it.

    python tools/mods/midnight_hall/test_rooms.py [--no-build] [--keep]

Headless, with an exe of its own name and a mod folder in a temporary place:
  0. builds the mod (from the committed scene dumps: no Blender needed),
  1. plays from boot without mods to just before the Grand Hall loads and saves the state there (about 90 s),
  2. from that state with the mod on: points at the door, clicks it, reads every note in the room, saves a state in
     the room, goes back, points at the door and away again (the plain library must be read again), enters again,
  3. from the state in the room: edits rooms.json while the game runs, then reads the edited hotspot and goes back,
  4. from the state in the room with --no-mods: goes back.
Needs the game data (MONSTERLAB_DATA or orig/RM7P4F), numpy and Pillow. --keep keeps the temporary folder.
Logs and pictures go to build/smoke/rooms/ (they show game content: never commit them).
"""
import os, re, shutil, subprocess, sys, tempfile, threading

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import playthrough as pt

OUT = os.path.join(ROOT, "build", "smoke", "rooms")
BEFORE_HALL = 32000                       # the Command Room is free; the hall loads when its exit is clicked
IN_ROOM = 35500                           # all notes read, not yet gone back

# Pointer places in a 1920x1080 picture, and presses of A.
DOOR, AWAY, BACK = "1066,760", "885,720", "330,900"
KEEPER, JOURNAL, BLUEPRINTS, TELESCOPE = "1139,764", "1548,777", "589,758", "1160,615"
FIRST = [DOOR + "@33300", "A@33450", "A@33900",                      # the first A closes the hall's own popup
         KEEPER + "@34100", "A@34200", "A@34300", "A@34400", "A@34500",     # a note is the game's own box: a press
         JOURNAL + "@34600", "A@34700", "A@34800",                          # reads a page, the next closes the box
         BLUEPRINTS + "@34900", "A@35000", "A@35100",
         TELESCOPE + "@35200", "A@35300", "A@35400"]
RETURN = [BACK + "@35600", "A@35700"]
AGAIN = [DOOR + "@36900", AWAY + "@37100",                           # pointed at twice and not clicked: a third
         DOOR + "@37200", AWAY + "@37250",                           # preload of one level crashed the game
         DOOR + "@37300", "A@37450"]                                 # and entered a second time


def play(exe, tmp, tag, events, end, args, edit=None):
    """One run -> its log. `edit(line)` sees each line as it comes and may change files."""
    stages = pt.STAGES[:[s.key for s in pt.STAGES].index("hall") + 1]
    lines = pt.input_lines(stages)
    for e in events:
        what, at = e.split("@")
        if "," in what:
            x, y = (int(v) for v in what.split(","))
            lines.append("pointer %d,%d@%s" % (round(x * pt.WIDTH / 1920), round(y * pt.HEIGHT / 1080), at))
        else:
            lines.append("press " + e)
    inp = os.path.join(tmp, tag + ".input")
    with open(inp, "w") as f:
        f.write("\n".join(lines) + "\n")
    cmd = [exe, "--to-menu", "--fast", "--no-audio", "--no-movies", "--no-ini", "--res", "%dx%d" % (pt.WIDTH, pt.HEIGHT),
           "--draw-every", "10", "--frames", str(end), "--seconds", "600", "--input-file", inp, "--verbose",
           "--screenshot", os.path.join(OUT, tag + ".png")] + args
    env = {k: v for k, v in os.environ.items() if not k.startswith("PORT_")}
    env.update(PORT_SCRIPT_TRACE="1", MONSTERLAB_SAVE=os.path.join(tmp, "save"))
    p = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    watchdog = threading.Timer(700, p.kill)                          # only this run's own process
    watchdog.start()
    log = []
    for line in p.stdout:
        log.append(line)
        if edit:
            edit(line)
    p.wait()
    watchdog.cancel()
    out = "".join(log)
    with open(os.path.join(OUT, tag + ".log"), "w", errors="replace") as f:
        f.write(out)
    if p.returncode:
        raise SystemExit("MIDNIGHT ROOMS FAIL: %s ended with exit code %s (%s)" % (tag, p.returncode, OUT))
    return out


def in_order(out, tag, wanted, fails):
    """Every string of `wanted` is in the log, each after the one before."""
    at = 0
    for w in wanted:
        found = out.find(w, at)
        if found < 0:
            fails.append("%s: no '%s' (after the ones before it) in the log" % (tag, w))
            return
        at = found + len(w)


def main():
    if "--no-build" not in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, check=True)
    tmp = tempfile.mkdtemp(prefix="ml_rooms_")
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(OUT)
    mods = os.path.join(tmp, "mods")
    subprocess.run([sys.executable, os.path.join(HERE, "build_mod.py"), "--out", mods], check=True, stdout=subprocess.DEVNULL)
    mod = os.path.join(mods, "MidnightHall")
    ini = os.path.join(mod, "mod.ini")
    with open(ini, encoding="utf-8") as f:
        text = f.read()
    with open(ini, "w", encoding="utf-8") as f:                       # it ships switched off
        f.write(text.replace("enabled = 0", "enabled = 1"))
    exe = os.path.join(tmp, "ml_midnight_rooms_test.exe")             # a name of its own
    shutil.copy2(os.path.join(ROOT, "build", "pc", "monsterlab.exe"), exe)
    shutil.copy2(os.path.join(ROOT, "build", "pc", "monsterlab.map"), exe[:-4] + ".map")
    hall, room = os.path.join(tmp, "before_hall.mlst"), os.path.join(tmp, "in_room.mlst")
    with_mod = ["--mods", mods]
    fails = []

    play(exe, tmp, "to_hall", [], BEFORE_HALL + 1, ["--no-mods", "--save-state", "%s@%d" % (hall, BEFORE_HALL)])
    if not os.path.exists(hall):
        raise SystemExit("MIDNIGHT ROOMS FAIL: no state before the hall (%s)" % OUT)

    shots = ",".join(("33800", "33920", "34250", "34350", "35050", "36050", "37000", "37900"))
    out = play(exe, tmp, "visit", FIRST + RETURN + AGAIN, 38000,
               with_mod + ["--load-state", hall, "--save-state", "%s@%d" % (room, IN_ROOM), "--shot-at", shots])
    in_order(out, "visit", [
        "mods: MidnightHall: 1 room(s), 5 hotspot(s)",
        'room: pointing at "Moon Library"',
        'room: entering "moon_library" (castle_library)',
        'room: in "moon_library"',
        "mods: MidnightHall: model moon_library.mlm:",
        "mods: moon_library zone 1: 75 lights changed",
        "model object(s) are in the level",
        'room: reading "The Night Keeper" page 1',
        "popup: conversation box, text 4300:",
        'room: reading "The Night Keeper" page 2',
        "popup: conversation box, text 4301:",
        'room: reading "Night Journal" page 1',
        'room: reading "Part Blueprints" page 1',
        'room: reading "Moon Telescope" page 1',
        'room: left "moon_library" for castle_atrium',
        'room: pointing at "Moon Library"',
        'room: pointing at "Moon Library"',
        'room: pointing at "Moon Library"',
        'room: entering "moon_library" (castle_library)',
        'room: in "moon_library"'], fails)
    # Entered twice: the library was read for those two entries, each time as the room (no preload by the mod's door).
    moon = out.count("mods: MidnightHall: model moon_library.mlm:")
    reads = len(re.findall(r"castle_library\.sir zone 1:", out))
    if (moon, reads) != (2, 2):
        fails.append("visit: the library was read %d times, %d of them as the room (expected 2 and 2)" % (reads, moon))
    before = out.split('room: entering')[0]
    if "mods: MidnightHall: model moon_door.mlm:" not in before or "lights changed" in before or "object(s) to remove" in before:
        fails.append("visit: the Grand Hall is not just the disc's with the mod's own door added")
    if "left out" in out or "the file is ignored" in out:
        fails.append("visit: the log says an entry was left out or a file ignored")

    rooms = os.path.join(mod, "rooms.json")
    edited = []

    def change():
        with open(rooms, encoding="utf-8") as f:
            doc = f.read()
        with open(rooms, "w", encoding="utf-8") as f:
            f.write(doc.replace("The Night Keeper", "The Day Keeper"))

    def edit(line):                      # two seconds after the state is in: the game watches the folder by then
        if not edited and "state: loaded" in line:
            edited.append(threading.Timer(2, change))
            edited[0].start()

    out = play(exe, tmp, "reload_in_room", [KEEPER + "@52000", "A@52100", "A@52200", BACK + "@52300", "A@52400"], 52700,
               with_mod + ["--load-state", room], edit)
    in_order(out, "reload_in_room", ["mods: reloaded", 'room: pointing at "The Day Keeper"',
                                     'room: reading "The Day Keeper" page 1', 'room: left "moon_library" for castle_atrium'], fails)

    out = play(exe, tmp, "no_mods", [BACK + "@35600", "A@35700"], 36100, ["--no-mods", "--load-state", room])
    in_order(out, "no_mods", ['room: left "moon_library" for castle_atrium'], fails)
    if "room: pointing at" in out or "mods: moon_library" in out:
        fails.append("no_mods: the mod's room is still there")

    if "--keep" in sys.argv:
        print("kept %s" % tmp)
    else:
        shutil.rmtree(tmp, ignore_errors=True)
    print("MIDNIGHT ROOMS FAIL: %s (%s)" % ("; ".join(fails), OUT) if fails else "MIDNIGHT ROOMS OK (pictures in %s)" % OUT)
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
