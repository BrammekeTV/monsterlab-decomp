#!/usr/bin/env python3
"""Hot reload test (docs/modding.md): starts the game headless with an empty mod, and once the main menu is up
writes a red logo, a part, a table change, a part model (.part) and an icon into the mod, then changes the model and
the icon. The running game must take them up: the log says so and the picture at the end shows the red logo. When the
playthrough's savestates are there (build/pc/states), a second run goes on from a battle, adds the black hole head
(tools/mods/blackhole, needs numpy and Pillow) to the running game and then changes it: the monster's zone must take
the model both times. Needs the game data (MONSTERLAB_DATA or orig/RM7P4F).

    python tools/reload_test.py [--no-build]
"""
import os, re, shutil, struct, subprocess, sys, tempfile, threading, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, "build", "pc", "monsterlab.exe")


def png(path, w, h, rgba):
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    rows = (b"\0" + bytes(rgba) * w) * h
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)) +
                           chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def part(path, colour):
    """A .part file of this test's own (tools/mods/blackhole/build_mod.py has the format): one block, no game data."""
    d = bytearray(0x108)
    d[:8] = b"MLP1" + struct.pack("<I", 2)
    d[8:20] = b"p_hd_test001"
    struct.pack_into("<IIIII", d, 0x30, 0x12345678, 1, 2, 0x100, 0)   # template hash, two zones, zone size, hash offset
    struct.pack_into("<I", d, 0x104, 1)
    open(path, "wb").write(bytes(d) + struct.pack("<IIII", 0, 8, 4, colour))


def battle(tmp):
    """The second run, from a savestate of the playthrough; the failures, or None when there is no usable state."""
    sys.path.insert(0, os.path.join(ROOT, "tools"))
    import playthrough as pt
    keys = [s.key for s in pt.STAGES]
    found = pt.state_for(pt.STAGES, keys.index("won"))             # the newest state before the first fight is won
    if isinstance(found, str):
        print("reload test: no battle run (%s)" % found)
        return None
    state, frame = found[0], found[1]
    built = os.path.join(tmp, "built")
    subprocess.run([sys.executable, os.path.join(ROOT, "tools", "mods", "blackhole", "build_mod.py"), "--out", built],
                   cwd=ROOT, check=True, stdout=subprocess.DEVNULL)
    mods = os.path.join(tmp, "battlemods")
    os.makedirs(mods)
    cmd = [EXE, "--to-menu", "--fast", "--no-audio", "--no-movies", "--no-ini", "--ui-centred", "--no-wide-3d", "--mods", mods, "--load-state", state,
           "--res", "%dx%d" % (pt.WIDTH, pt.HEIGHT), "--frames", str(frame + 3000), "--seconds", "250"]
    for st in pt.STAGES[:keys.index("won") + 1]:
        for p in st.press:
            cmd += ["--press", p]
        for p in st.pointer:
            xy, at = p.split("@")
            x, y = (int(v) for v in xy.split(","))
            cmd += ["--pointer", "%d,%d@%s" % (round(x * pt.WIDTH / 1920), round(y * pt.HEIGHT / 1080), at)]
    env = dict(os.environ, MONSTERLAB_SAVE=os.path.join(tmp, "battlesave"), PORT_MODPART_SHOW="1", PORT_SCRIPT_TRACE="1")
    p = subprocess.Popen(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    watchdog = threading.Timer(300, p.kill)                       # only this run's own process
    watchdog.start()
    log, step = [], 0
    for line in p.stdout:
        log.append(line)
        at = re.search(r"frame (\d+)\)", line)
        if step == 0 and at and int(at.group(1)) >= frame + 50:    # the game watches the folder from its first frame on
            step = 1
            shutil.copytree(os.path.join(built, "BlackHoleHead"), os.path.join(mods, "BlackHoleHead"))
        elif step == 1 and "now holds p_hd_sha077" in line:
            step = 2
            path = os.path.join(mods, "BlackHoleHead", "parts", "p_hd_sha077.part")
            d = bytearray(open(path, "rb").read())
            d[0x44] ^= 1                                            # a name the port does not read: a changed file
            open(path, "wb").write(d)
        elif step == 2 and "part p_hd_sha077 read again" in line:
            step = 3
            p.kill()                                                # this run's own process: nothing more to see
    p.wait()
    watchdog.cancel()
    open(os.path.join(ROOT, "build", "smoke", "reload_battle.log"), "w", errors="replace").write("".join(log))
    return [] if step == 3 else ["battle run: stopped after step %d of 3 (build/smoke/reload_battle.log)" % step]


def main():
    if "--no-build" not in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, check=True)
    tmp = tempfile.mkdtemp(prefix="ml_reload_")
    mod = os.path.join(tmp, "mods", "Reload")
    os.makedirs(os.path.join(mod, "patches"))
    os.makedirs(os.path.join(mod, "textures"))
    os.makedirs(os.path.join(mod, "parts"))
    os.makedirs(os.path.join(mod, "icons"))
    shot = os.path.join(ROOT, "build", "smoke", "reload.png")
    os.makedirs(os.path.dirname(shot), exist_ok=True)
    env = dict(os.environ, PORT_SCRIPT_TRACE="1", PORT_MODICON_LOAD="p_hd_test001", MONSTERLAB_SAVE=os.path.join(tmp, "save"))
    p = subprocess.Popen([EXE, "--to-menu", "--frames", "3300", "--screenshot", shot, "--mods", os.path.join(tmp, "mods"),
                          "--no-audio", "--no-ini", "--res", "640x480", "--seconds", "150", "--verbose"],
                         cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    watchdog = threading.Timer(200, p.kill)          # only this run's own process
    watchdog.start()
    log, written, changed = [], False, False
    for line in p.stdout:
        log.append(line)
        if not written and "UIScreen_Push" in line and "frame 2639" in line:
            written = True
            png(os.path.join(mod, "textures", "MonsterLab_Logo.png"), 64, 32, (255, 0, 0, 255))
            open(os.path.join(mod, "patches", "p.json"), "w").write(
                '{"tables": [{"table": 22, "row": 73, "set": {"@0x46": 321}}],'
                ' "parts": [{"id": "head", "copy": 73, "names": ["Reloaded"]}]}')
            part(os.path.join(mod, "parts", "test.part"), 1)
            png(os.path.join(mod, "icons", "p_hd_test001.png"), 64, 64, (255, 0, 0, 255))
        elif written and not changed and "mods: reloaded" in line:
            changed = True
            part(os.path.join(mod, "parts", "test.part"), 2)
            png(os.path.join(mod, "icons", "p_hd_test001.png"), 64, 64, (0, 255, 0, 255))
    p.wait()
    watchdog.cancel()
    out = "".join(log)
    open(os.path.join(ROOT, "build", "smoke", "reload.log"), "w", errors="replace").write(out)
    fails = []
    for want in ("mods: reloaded", "mods: Reload changes row 73 of table 22", "mods: part Reload:head is row 186",
                 "texture MonsterLab_Logo", "mods: part p_hd_test001 read again", "mods: icon p_hd_test001 from",
                 "mods: icon p_hd_test001 read again", "1 part models, 1 icons"):
        if want not in out:
            fails.append("no '%s' in the log" % want)
    if p.returncode:
        fails.append("exit code %s" % p.returncode)
    ran = battle(tmp)
    fails += ran or []
    shutil.rmtree(tmp, ignore_errors=True)
    print("RELOAD FAIL: " + "; ".join(fails) if fails else
          "RELOAD OK (%s; screenshot %s)" % ("without the battle run" if ran is None else "with the battle run", shot))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
