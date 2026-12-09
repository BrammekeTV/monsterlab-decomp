"""Rebuild every mod in tools/mods (each folder with a build_mod.py).

    python tools/mods/build_all.py                 # all mods -> build/pc/mods
    python tools/mods/build_all.py minimap         # only the named ones
    python tools/mods/build_all.py --out D:/mods   # another mods folder
    python tools/mods/build_all.py --test          # also run each mod's test_*.py afterwards

Edits made in the mod tool are kept: each build_mod.py only rewrites them when
given its own --reset* flags, which you can run on that mod directly.
"""
import argparse
import glob
import os
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    mods = sorted(os.path.basename(os.path.dirname(p))
                  for p in glob.glob(os.path.join(HERE, "*", "build_mod.py")))
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("only", nargs="*", help="mods to build (default: all of %s)" % ", ".join(mods))
    ap.add_argument("--out", help="the mods folder (default: each mod's own default, build/pc/mods)")
    ap.add_argument("--test", action="store_true", help="run each mod's test_*.py after building it")
    args = ap.parse_args()

    unknown = [m for m in args.only if m not in mods]
    if unknown:
        ap.error("unknown mod(s): %s (have: %s)" % (", ".join(unknown), ", ".join(mods)))
    todo = args.only or mods

    failed = []
    for name in todo:
        steps = [[os.path.join(HERE, name, "build_mod.py")] + (["--out", args.out] if args.out else [])]
        if args.test:
            steps += [[t] for t in sorted(glob.glob(os.path.join(HERE, name, "test_*.py")))]
        for step in steps:
            print("== %s: %s" % (name, os.path.basename(step[0])), flush=True)
            t = time.time()
            rc = subprocess.call([sys.executable] + step)
            print("   %s in %.1f s" % ("ok" if rc == 0 else "FAILED (exit %d)" % rc, time.time() - t), flush=True)
            if rc:
                failed.append("%s/%s" % (name, os.path.basename(step[0])))
                break

    print()
    if failed:
        print("Failed: " + ", ".join(failed))
        return 1
    print("Built: " + ", ".join(todo))
    return 0


if __name__ == "__main__":
    sys.exit(main())
