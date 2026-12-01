"""Midnight Hall: does the mod load, and does an edit of its files reach the running game?

    python tools/mods/midnight_hall/test_mod.py [--no-build]

Builds the mod into a temporary folder and plays headless from boot to the Grand Hall (the playthrough test's
input, about three minutes). At the main menu it edits two of the mod's files: it takes one place out of the level
file and changes the new part's health. The running game must reload the mods, and the Grand Hall, loaded later,
must show the level file as edited. Needs the game data (MONSTERLAB_DATA or orig/RM7P4F), numpy and Pillow.
"""
import json, os, re, shutil, subprocess, sys, tempfile, threading

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import playthrough as pt

LOG = os.path.join(ROOT, "build", "smoke", "midnight_hall.log")
SHOT = os.path.join(ROOT, "build", "smoke", "midnight_hall.png")


def main():
    if "--no-build" not in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, check=True)
    tmp = tempfile.mkdtemp(prefix="ml_midnight_")
    mods = os.path.join(tmp, "mods")
    subprocess.run([sys.executable, os.path.join(HERE, "build_mod.py"), "--out", mods], check=True, stdout=subprocess.DEVNULL)
    mod = os.path.join(mods, "MidnightHall")
    ini = os.path.join(mod, "mod.ini")
    with open(ini, encoding="utf-8") as f:
        text = f.read()
    with open(ini, "w", encoding="utf-8") as f:                       # it ships switched off
        f.write(text.replace("enabled = 0", "enabled = 1"))
    level = os.path.join(mod, "levels", "castle_atrium.sir.json")
    with open(level, encoding="utf-8") as f:
        edits = json.load(f)
    removes = sum(1 for e in edits["objects"] if e.get("remove"))
    adds = sum(1 for e in edits["objects"] if e.get("add"))
    os.makedirs(os.path.dirname(LOG), exist_ok=True)
    exe = os.path.join(tmp, "ml_midnight_hall_test.exe")             # a name of its own
    shutil.copy2(os.path.join(ROOT, "build", "pc", "monsterlab.exe"), exe)
    shutil.copy2(os.path.join(ROOT, "build", "pc", "monsterlab.map"), exe[:-4] + ".map")

    stages = pt.STAGES[:[s.key for s in pt.STAGES].index("hall") + 1]
    last = 33700
    cmd = [exe, "--to-menu", "--fast", "--no-audio", "--no-movies", "--no-ini", "--mods", mods, "--res", "640x360",
           "--draw-every", "100", "--frames", str(last + 1), "--seconds", "900", "--screenshot", SHOT, "--verbose"]
    for st in stages:
        for p in st.press:
            cmd += ["--press", p]
        for p in st.pointer:
            xy, at = p.split("@")
            x, y = (int(v) for v in xy.split(","))
            cmd += ["--pointer", "%d,%d@%s" % (round(x * 640 / 1920), round(y * 360 / 1080), at)]
    env = {k: v for k, v in os.environ.items() if not k.startswith("PORT_")}
    env.update(PORT_SCRIPT_TRACE="1", MONSTERLAB_SAVE=os.path.join(tmp, "save"))
    p = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    watchdog = threading.Timer(1000, p.kill)                           # only this run's own process
    watchdog.start()
    log, edited = [], False
    for line in p.stdout:
        log.append(line)
        at = re.search(r"frame (\d+)\)", line)
        if not edited and at and int(at.group(1)) >= 2639:             # the game watches the folder by now
            edited = True
            with open(level, "w", encoding="utf-8") as f:
                json.dump(dict(edits, points=edits["points"][1:]), f)
            patch = os.path.join(mod, "patches", "head.json")
            with open(patch, encoding="utf-8") as f:
                doc = json.load(f)
            doc["parts"][0]["set"]["@0x46"] += 1
            with open(patch, "w", encoding="utf-8") as f:
                json.dump(doc, f)
    p.wait()
    watchdog.cancel()
    out = "".join(log)
    with open(LOG, "w", errors="replace") as f:
        f.write(out)
    want = ["mods: MidnightHall draws the part p_hd_sha078",
            "mods: part MidnightHall:head is row",
            "mods: reloaded",
            "castle_atrium.sir zone 1: %d object(s) to remove, %d to add" % (removes, adds),
            "castle_atrium.sir zone 1: %d lights changed" % len(edits["lights"]),
            "castle_atrium.sir zone 1: %d places changed" % (len(edits["points"]) - 1),
            "texture make32_Castle_sky"]
    fails = ["no '%s' in the log" % w for w in want if w not in out]
    if "left out" in out or "the file is ignored" in out:
        fails.append("the log says an entry was left out or a file ignored")
    if p.returncode:
        fails.append("exit code %s" % p.returncode)
    shutil.rmtree(tmp, ignore_errors=True)
    print("MIDNIGHT HALL FAIL: %s (%s)" % ("; ".join(fails), LOG) if fails else "MIDNIGHT HALL OK (screenshot %s)" % SHOT)
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
