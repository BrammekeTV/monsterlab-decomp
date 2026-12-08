"""Round trip of the mod tool's decoders over the project's mods (docs/modding.md, "Every file of a mod in the mod tool").

    python tools/modtool_roundtrip_test.py [--no-build] [--keep DIR] [MOD ...]

Builds every mod of tools/mods (or the ones named) into a temporary folder with its own build_mod.py, then runs
`monsterlab.exe --modtool-roundtrip` on it: every file is decoded into its fields (models, parts with their display
lists, vertex arrays, lights and effects, pictures, rooms, level edits, table patches, texts, mod.ini), encoded
again and compared with the file byte for byte; every byte must belong to exactly one decoded piece. Prints one
line per file with what is not understood, then ROUNDTRIP OK or ROUNDTRIP FAIL. Needs numpy and Pillow (the mods'
builders), no game data. The mods are built outside the repository and deleted afterwards (--keep DIR keeps them).
"""
import os
import shutil
import subprocess
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MODS = os.path.join(ROOT, "tools", "mods")


def main():
    args = sys.argv[1:]
    keep = None
    if "--keep" in args:
        i = args.index("--keep")
        keep = args[i + 1]
        del args[i:i + 2]
    build = "--no-build" not in args
    names = [a for a in args if not a.startswith("--")] or sorted(
        d for d in os.listdir(MODS) if os.path.exists(os.path.join(MODS, d, "build_mod.py")))
    if build and subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")]).returncode:
        sys.exit("ROUNDTRIP FAIL: build")
    exe = os.path.join(ROOT, "build", "pc", "monsterlab.exe")
    work = keep or tempfile.mkdtemp(prefix="modtool_roundtrip_")
    out = os.path.join(work, "mods")
    os.makedirs(out, exist_ok=True)
    try:
        for name in names:
            cmd = [sys.executable, os.path.join(MODS, name, "build_mod.py"), "--out", out]
            r = subprocess.run(cmd, capture_output=True, text=True)
            if r.returncode:
                print(r.stdout[-2000:] + r.stderr[-2000:])
                sys.exit("ROUNDTRIP FAIL: %s did not build (numpy and Pillow?)" % name)
            print("built %s" % name)
        r = subprocess.run([exe, "--modtool-roundtrip", out], capture_output=True, text=True, timeout=600)
        lines = [l for l in r.stderr.splitlines() if l.startswith("[roundtrip]") or l.startswith("ROUNDTRIP")]
        print("\n".join(lines))
        if r.returncode or not any(l.startswith("ROUNDTRIP OK") for l in lines):
            sys.exit("ROUNDTRIP FAIL")
    finally:
        if not keep:
            shutil.rmtree(work, ignore_errors=True)


if __name__ == "__main__":
    main()
