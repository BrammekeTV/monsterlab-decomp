"""Test of the player release zip (tools/package_release.py).

    python tools/release_test.py [--zip PATH]

Unzips the package (the newest build/release/*.zip by default) into a temporary folder outside the repository and:
  1. checks the unzipped tree with the package's own rules (no game data, no saves, no disc images);
  2. checks that the rules fail on a tree that has a disc image, a save and an asm dump in it;
  3. runs the game's exe headless: `monsterlab.exe --selftest` (no game data needed) and the launcher's own check,
     `--no-ini --launcher-shot FILE --launcher-tab all` (draws every launcher page into a PNG and exits);
  4. runs the mod tool's self-test, `ml_modtool.exe --selftest`.
MONSTERLAB_DATA is passed on to the exe when it is set (the launcher then shows the disc card's verdict).
The exe is started with --selftest or --launcher-shot only: no window is opened, nothing is written next to the
exe except the PNGs in the temporary folder, and the temporary folder is removed at the end.
"""
import glob, os, shutil, struct, subprocess, sys, tempfile, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import package_release  # noqa: E402

TIMEOUT = 300   # seconds for each run; the selftest takes seconds


def fail(msg):
    sys.exit("RELEASE TEST FAIL: " + msg)


def run_exe(exe, args, env):
    """Runs an exe with args and fails unless it exits with 0. Only this child is ever stopped (by its own pid)."""
    print("  >", os.path.basename(exe), " ".join(args))
    try:
        r = subprocess.run([exe] + args, cwd=os.path.dirname(exe), env=env, timeout=TIMEOUT,
                           capture_output=True, text=True, errors="replace")
    except subprocess.TimeoutExpired:
        fail(f"{os.path.basename(exe)} {' '.join(args)} did not finish in {TIMEOUT} s")
    if r.returncode:
        tail = (r.stdout + r.stderr).strip().splitlines()[-15:]
        print("\n".join("    " + l for l in tail))
        fail(f"{os.path.basename(exe)} {' '.join(args)} exited {r.returncode}")
    return r


def png_ok(path):
    with open(path, "rb") as f:
        head = f.read(24)
    return len(head) == 24 and head[:8] == b"\x89PNG\r\n\x1a\n" and struct.unpack(">II", head[16:24]) != (0, 0)


def negative_check(work):
    """The package rules must fail on game data, a save and an asm dump (and pass on a clean folder)."""
    bad = os.path.join(work, "bad")
    os.makedirs(os.path.join(bad, "orig", "RM7P4F", "files"))
    open(os.path.join(bad, "monsterlab.exe"), "wb").close()
    open(os.path.join(bad, "orig", "RM7P4F", "files", "disc.iso"), "wb").close()
    os.makedirs(os.path.join(bad, "save"))
    open(os.path.join(bad, "save", "game.msa"), "wb").close()
    open(os.path.join(bad, "catalog.s"), "wb").close()
    with open(os.path.join(bad, "streams_global_binary.sir"), "wb") as f:
        f.write(b"PNP0" + b"\0" * 60)
    with open(os.path.join(bad, "renamed.mlm"), "wb") as f:   # only tools/mlm.py's own models may be .mlm
        f.write(b"\0" * 64)
    found = package_release.check_tree(package_release.files_of(bad))
    for needle in ("disc.iso", "game.msa", "catalog.s", "streams_global_binary.sir", "renamed.mlm"):
        if not any(needle in p for p in found):
            fail(f"the package check did not flag {needle}: {found}")
    print(f"  negative check flags {len(found)} file(s) as expected")


def main():
    argv = sys.argv[1:]
    zips = [argv[argv.index("--zip") + 1]] if "--zip" in argv else sorted(
        glob.glob(os.path.join(ROOT, "build", "release", "*.zip")), key=os.path.getmtime)
    if not zips:
        fail("no package found: run tools/package_release.py first")
    zip_path = os.path.abspath(zips[-1])
    print("package:", zip_path)
    work = tempfile.mkdtemp(prefix="monsterlab_release_test_")
    try:
        with zipfile.ZipFile(zip_path) as z:
            z.extractall(work)
        tops = [d for d in glob.glob(os.path.join(work, "*")) if os.path.isdir(d)]
        if len(tops) != 1:
            fail("the zip must hold one folder")
        top = tops[0]
        exe = os.path.join(top, "monsterlab.exe")
        tool = os.path.join(top, "ml_modtool.exe")
        for need in (exe, tool, os.path.join(top, "README.md"), os.path.join(top, "VERSION.txt"),
                     os.path.join(top, "mods", "SampleMod", "mod.ini"),
                     os.path.join(top, "mods", "BlackHoleHead", "patches", "head.json"),
                     os.path.join(top, "mods", "MidnightHall", "models", "castle_atrium", "moon_door.mlm"),
                     os.path.join(top, "mods", "Minimap", "minimap.json"),
                     os.path.join(top, "mods", "MidnightHall", "rooms.json")):
            if not os.path.exists(need):
                fail("missing in the package: " + os.path.relpath(need, work))
        print("1. package rules on the unzipped tree")
        files = package_release.files_of(top)
        problems = package_release.check_tree(files)
        if problems:
            fail("the unzipped package holds: " + "; ".join(problems))
        print(f"   {len(files)} files, all clean")
        print("2. the rules catch game data, saves and asm dumps")
        negative_check(work)
        env = dict(os.environ)
        env.pop("MONSTERLAB_SAVE", None)   # the saves of the test go to the temporary folder, not the user's
        env["MONSTERLAB_SAVE"] = os.path.join(work, "save")
        env["MONSTERLAB_STATES"] = os.path.join(work, "states")
        print("3. the game, headless")
        run_exe(exe, ["--selftest"], env)
        shot = os.path.join(work, "launcher.png")
        run_exe(exe, ["--no-ini", "--launcher-shot", shot, "--launcher-tab", "all"], env)
        pages = [p for p in glob.glob(os.path.join(work, "launcher_*.png"))]
        if not pages and not os.path.exists(shot):
            fail("the launcher wrote no picture")
        for p in pages or [shot]:
            if not png_ok(p):
                fail(f"not a PNG: {p}")
        print(f"   launcher pictures: {len(pages) or 1}")
        print("4. the mod tool, headless")
        run_exe(tool, ["--selftest"], env)
        if os.path.exists(os.path.join(top, "monsterlab.ini")):
            fail("the run wrote monsterlab.ini into the package")
        print("RELEASE TEST OK", os.path.basename(zip_path))
    finally:
        shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
