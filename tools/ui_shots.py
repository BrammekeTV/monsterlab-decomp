"""Pictures of every main screen of the launcher and the mod tool, drawn headless (docs/ui-style.md).

    python tools/ui_shots.py [--iso PATH] [--out DIR] [--skip-build]

Builds incrementally, makes the sample mod in a temporary mods folder, then draws each screen into a PNG
(no window is opened): the launcher's four pages and its first-run screen, and the mod tool's Start, Files,
Levels and Parts workspaces with a table, a model, a level and its dialogs. Fails when a picture is missing,
blank, or has none of the accent green in it (the theme did not load). Run it after changes to
src/port/port_theme.cpp, port_launcher.cpp, port_picker.cpp or the port_modtool*.cpp files, and look at the
pictures. They show your own disc's content: DIR defaults to a folder in %TEMP%, never commit them.
Needs the game data (orig/RM7P4F, MONSTERLAB_DATA or --iso).
"""
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PC = os.path.join(ROOT, "build", "pc")


def check(path):
    """None when the picture looks like a themed screen, else what is wrong with it."""
    if not os.path.exists(path):
        return "missing"
    try:
        from PIL import Image
    except ImportError:
        return None if os.path.getsize(path) > 20000 else "blank"   # no Pillow: a flat PNG compresses to almost nothing
    im = Image.open(path).convert("RGB").resize((160, 90))
    px = list(im.getdata())
    if len(set((r >> 3, g >> 3, b >> 3) for r, g, b in px)) < 8:
        return "blank"
    if not any(g > 140 and g > r + 30 and g > b + 50 for r, g, b in px):
        return "no accent colour in it"
    return None


def main():
    args = sys.argv[1:]
    out = args[args.index("--out") + 1] if "--out" in args else os.path.join(tempfile.gettempdir(), "monsterlab_ui_shots")
    data = ["--iso", args[args.index("--iso") + 1]] if "--iso" in args else []
    if os.path.abspath(out).startswith(ROOT + os.sep) and not os.path.abspath(out).startswith(os.path.join(ROOT, "build") + os.sep):
        sys.exit("UI SHOTS FAIL: --out is inside the repository (the pictures show game content)")
    if "--skip-build" not in args:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], check=True, stdout=subprocess.DEVNULL)
    game, tool = os.path.join(PC, "monsterlab.exe"), os.path.join(PC, "ml_modtool.exe")
    os.makedirs(out, exist_ok=True)
    work = tempfile.mkdtemp(prefix="ui_shots_")
    mods = os.path.join(work, "mods")
    fails = []
    try:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "make_sample_mod.py"), "--out", mods], check=True, stdout=subprocess.DEVNULL)
        none = os.path.join(work, "none")
        level = ["--modtool-open", "streams/castle_operating_theatre.sir", "--modtool-select", "section 2:", "--modtool-row", "3"]
        # name, exe, options, environment, the pictures it writes, mods folder
        shots = [
            ("launcher", game, ["--launcher-shot", os.path.join(out, "launcher.png"), "--launcher-tab", "all"], {},
             ["launcher_game", "launcher_mods", "launcher_settings", "launcher_tools"], mods),
            ("launcher without mods", game, ["--launcher-shot", os.path.join(out, "launcher_nomods.png"), "--launcher-tab", "mods"], {},
             ["launcher_nomods"], none),
            ("first-run screen", game, ["--picker-screenshot", os.path.join(out, "picker.png")], {}, ["picker"], mods),
            ("start", tool, ["--modtool-open", "start"], {}, ["modtool_start"], mods),
            ("start without mods", tool, ["--modtool-open", "start"], {}, ["modtool_start_nomods"], none),
            ("files, nothing open", tool, ["--modtool-open", "files"], {}, ["modtool_files_empty"], mods),
            ("levels, nothing open", tool, ["--modtool-open", "levels"], {}, ["modtool_levels_empty"], mods),
            ("a table", tool, ["--modtool-open", "streams/global_binary.sir", "--modtool-select", "table 22", "--modtool-row", "5"], {},
             ["modtool_table"], mods),
            ("a part model", tool, ["--modtool-open", "streams/shared_parts.sir", "--modtool-select", "section 3"], {}, ["modtool_model"], mods),
            ("a level", tool, level, {}, ["modtool_level"], mods),
            ("a game part", tool, ["--modtool-open", "parts", "--modtool-select", "73@SampleMod"], {}, ["modtool_part"], mods),
            ("a mod's part", tool, ["--modtool-open", "parts", "--modtool-select", "SampleMod:sample_head"], {}, ["modtool_modpart"], mods),
            ("parts, nothing picked", tool, ["--modtool-open", "parts"], {}, ["modtool_parts_empty"], none),
            ("new mod dialog", tool, ["--modtool-open", "start"], {"PORT_MODTOOL_DIALOG": "newmod"}, ["modtool_newmod"], mods),
            ("shortcuts dialog", tool, ["--modtool-open", "files"], {"PORT_MODTOOL_DIALOG": "keys"}, ["modtool_keys"], mods),
        ]
        for name, exe, opts, env, files, folder in shots:
            if exe is tool:
                opts = opts + ["--modtool-shot", os.path.join(out, files[0] + ".png")]
            for f in files:
                if os.path.exists(os.path.join(out, f + ".png")):
                    os.remove(os.path.join(out, f + ".png"))
            r = subprocess.run([exe, "--no-ini", "--mods", folder] + data + opts, cwd=ROOT, env=dict(os.environ, **env),
                               capture_output=True, text=True, timeout=300)
            for f in files:
                why = check(os.path.join(out, f + ".png"))
                if why:
                    fails.append(f"{name}: {f}.png {why} (exit {r.returncode})")
    finally:
        shutil.rmtree(work, ignore_errors=True)
    if fails:
        print("UI SHOTS FAIL")
        for f in fails:
            print("  " + f)
        sys.exit(1)
    print(f"UI SHOTS PASS: {sum(len(s[4]) for s in shots)} pictures in {out}")


if __name__ == "__main__":
    main()
