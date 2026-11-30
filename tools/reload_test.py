#!/usr/bin/env python3
"""Hot reload test (docs/modding.md): starts the game headless with an empty mod, and once the main menu is up
writes a red logo, a part and a table change into the mod. The running game must take them up: the log says so and
the picture at the end shows the red logo. Needs the game data (MONSTERLAB_DATA or orig/RM7P4F).

    python tools/reload_test.py [--no-build]
"""
import os, shutil, struct, subprocess, sys, tempfile, threading, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, "build", "pc", "monsterlab.exe")


def png(path, w, h, rgba):
    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d))
    rows = (b"\0" + bytes(rgba) * w) * h
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)) +
                           chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))


def main():
    if "--no-build" not in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, check=True)
    tmp = tempfile.mkdtemp(prefix="ml_reload_")
    mod = os.path.join(tmp, "mods", "Reload")
    os.makedirs(os.path.join(mod, "patches"))
    os.makedirs(os.path.join(mod, "textures"))
    shot = os.path.join(ROOT, "build", "smoke", "reload.png")
    os.makedirs(os.path.dirname(shot), exist_ok=True)
    env = dict(os.environ, PORT_SCRIPT_TRACE="1", MONSTERLAB_SAVE=os.path.join(tmp, "save"))
    p = subprocess.Popen([EXE, "--to-menu", "--frames", "3300", "--screenshot", shot, "--mods", os.path.join(tmp, "mods"),
                          "--no-audio", "--no-ini", "--res", "640x480", "--seconds", "150", "--verbose"],
                         cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace")
    watchdog = threading.Timer(200, p.kill)          # only this run's own process
    watchdog.start()
    log, written = [], False
    for line in p.stdout:
        log.append(line)
        if not written and "UIScreen_Push" in line and "frame 2639" in line:
            written = True
            png(os.path.join(mod, "textures", "MonsterLab_Logo.png"), 64, 32, (255, 0, 0, 255))
            open(os.path.join(mod, "patches", "p.json"), "w").write(
                '{"tables": [{"table": 22, "row": 73, "set": {"@0x46": 321}}],'
                ' "parts": [{"id": "head", "copy": 73, "names": ["Reloaded"]}]}')
    p.wait()
    watchdog.cancel()
    out = "".join(log)
    open(os.path.join(ROOT, "build", "smoke", "reload.log"), "w", errors="replace").write(out)
    fails = []
    for want in ("mods: reloaded", "mods: Reload changes row 73 of table 22", "mods: part Reload:head is row 186",
                 "texture MonsterLab_Logo"):
        if want not in out:
            fails.append("no '%s' in the log" % want)
    if p.returncode:
        fails.append("exit code %s" % p.returncode)
    shutil.rmtree(tmp, ignore_errors=True)
    print("RELOAD FAIL: " + "; ".join(fails) if fails else "RELOAD OK (screenshot %s)" % shot)
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
