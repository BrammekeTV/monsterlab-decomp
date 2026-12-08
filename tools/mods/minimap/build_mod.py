"""Minimap: builds the mod folder the PC port loads.

    python tools/mods/minimap/build_mod.py [--out MODS_DIR] [--reset]

Writes MODS_DIR/Minimap (default MODS_DIR: build/pc/mods, never committed):
  mod.ini        name, description, author, version, category, tags
  minimap.json   the minimap: look, size, corner, view, per-level settings (format: README.md)

The port draws the minimap itself (src/port/port_modmap.cpp) from the level's own map graph; this mod only switches
it on and shapes it, so it holds no pictures and nothing of the game. A minimap.json the mod tool has changed in
MODS_DIR is kept (--reset writes this folder's again); it is checked first, so a broken one is not left in place.
"""
import argparse
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
MOD = "Minimap"

MOD_INI = """[mod]
name = Minimap
description = A small map in a corner of the screen while you walk a level: its paths, the places to visit (challenges, people, exits) and you as an arrow. Hidden in battles, challenges, conversations and menus. Size and corner: Settings > Display.
author = Monster Lab PC port
version = 1.0
category = UI
tags = minimap, map, HUD
"""

CORNERS = ("top-left", "top-right", "bottom-left", "bottom-right")
COLOURS = ("panel", "border", "path", "node", "challenge", "stop", "exit", "landing", "player", "outline")
RANGES = {"size": (64, 200), "margin": (0, 60), "range": (2, 500), "rotate": (-360, 360), "opacity": (0, 1),
          "path_width": (0.5, 8), "node_size": (0, 12), "player_size": (2, 24), "border_width": (0, 8)}


def check(m):
    """The checks the port makes (port_modmap.cpp, PortMapParse): a list of problems, empty when the file is good."""
    bad = []
    if m.get("format") != 1:
        bad.append('"format": 1 is missing')
    for k, v in m.items():
        if k in ("format", "name", "comment"):
            continue
        if k == "corner":
            if v not in CORNERS:
                bad.append(f'"corner": one of {", ".join(CORNERS)}')
        elif k == "view":
            if v not in ("follow", "fit"):
                bad.append('"view": "follow" or "fit"')
        elif k == "turn":
            if not isinstance(v, bool):
                bad.append('"turn": true or false')
        elif k in RANGES:
            lo, hi = RANGES[k]
            if not isinstance(v, (int, float)) or not lo <= v <= hi:
                bad.append(f'"{k}": {lo} to {hi}')
        elif k == "colors":
            for c, val in v.items():
                ok = isinstance(val, str) and val.startswith("#") and len(val) in (7, 9)
                if c not in COLOURS or not ok:
                    bad.append(f'"colors": "{c}" must be one of {", ".join(COLOURS)} with "#RRGGBB" or "#RRGGBBAA"')
                else:
                    try:
                        int(val[1:], 16)
                    except ValueError:
                        bad.append(f'"colors": "{c}": not a hex colour')
        elif k == "levels":
            for name, lv in v.items():
                for lk, lval in lv.items():
                    if lk == "hide" and isinstance(lval, bool):
                        continue
                    if lk in ("range", "rotate") and isinstance(lval, (int, float)) and RANGES[lk][0] <= lval <= RANGES[lk][1]:
                        continue
                    bad.append(f'"levels": "{name}": "{lk}" is not a key or out of range')
        else:
            bad.append(f'unknown key "{k}"')
    return bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "pc", "mods"), help="the mods folder (default build/pc/mods)")
    ap.add_argument("--reset", action="store_true", help="write this folder's minimap.json over one the mod tool changed")
    a = ap.parse_args()
    src = os.path.join(HERE, "minimap.json")
    with open(src, encoding="utf-8") as f:
        m = json.load(f)
    bad = check(m)
    if bad:
        sys.exit("minimap.json: " + "; ".join(bad))
    out = os.path.join(a.out, MOD)
    os.makedirs(out, exist_ok=True)
    with open(os.path.join(out, "mod.ini"), "w", encoding="utf-8", newline="\n") as f:
        f.write(MOD_INI)
    dst = os.path.join(out, "minimap.json")
    keep = os.path.exists(dst) and not a.reset
    if keep:
        try:
            with open(dst, encoding="utf-8") as f:
                keep = not check(json.load(f))
        except (OSError, ValueError):
            keep = False
    if not keep:
        with open(src, encoding="utf-8") as f, open(dst, "w", encoding="utf-8", newline="\n") as g:
            g.write(f.read())
    print(f"{out}: mod.ini, minimap.json{' (kept: changed by the mod tool; --reset writes it again)' if keep else ''}")


if __name__ == "__main__":
    main()
