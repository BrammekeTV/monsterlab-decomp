"""Minimap: builds the mod folder the PC port loads.

    python tools/mods/minimap/build_mod.py [--out MODS_DIR] [--reset]

Writes MODS_DIR/Minimap (default MODS_DIR: build/pc/mods, never committed):
  mod.ini        name, description, author, version, category, tags
  minimap.json   the minimap: look, size, corner, view, per-level settings (format: README.md)
  igor.json      the Map button on I.G.O.R.'s right border and its screen (docs/modding.md, "Adding I.G.O.R. buttons
                 and screens")
  igor/map.png   the button's icon, drawn by this script

The port draws the minimap itself (src/port/port_modmap.cpp) from the level's own map graph; this mod only switches
it on and shapes it, so it holds nothing of the game (its one picture, the Map button's icon, is drawn here). A minimap.json the mod tool has changed in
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
TERRAIN = {"zoom": (0.5, 16), "size": (64, 1024), "margin": (0, 500), "ceiling": (0, 1000), "opacity": (0, 1),
           "brightness": (0.25, 3)}
FOG = {"clear": (0, 100), "full": (0, 200), "opacity": (0, 1), "drift": (0, 10)}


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
        elif k == "terrain":
            if not isinstance(v, dict):
                bad.append('"terrain": an object')
                continue
            for tk, tv in v.items():
                if tk == "show":
                    if not isinstance(tv, bool):
                        bad.append('"terrain": "show": true or false')
                elif tk in TERRAIN:
                    lo, hi = TERRAIN[tk]
                    if isinstance(tv, bool) or not isinstance(tv, (int, float)) or not lo <= tv <= hi:
                        bad.append(f'"terrain": "{tk}": {lo} to {hi}')
                else:
                    bad.append(f'"terrain": unknown key "{tk}"')
        elif k == "fog":
            if not isinstance(v, dict):
                bad.append('"fog": an object')
                continue
            for fk, fv in v.items():
                if fk == "show":
                    if not isinstance(fv, bool):
                        bad.append('"fog": "show": true or false')
                elif fk == "color":
                    ok = isinstance(fv, str) and fv.startswith("#") and len(fv) in (7, 9)
                    try:
                        ok = ok and int(fv[1:], 16) >= 0
                    except ValueError:
                        ok = False
                    if not ok:
                        bad.append('"fog": "color": "#RRGGBB" or "#RRGGBBAA"')
                elif fk in FOG:
                    lo, hi = FOG[fk]
                    if isinstance(fv, bool) or not isinstance(fv, (int, float)) or not lo <= fv <= hi:
                        bad.append(f'"fog": "{fk}": {lo} to {hi}')
                else:
                    bad.append(f'"fog": unknown key "{fk}"')
            if v.get("full", 10) <= v.get("clear", 3):
                bad.append('"fog": "full" must be more than "clear"')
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


def map_icon(size=64):
    """The Map button's icon: a folded paper map with a pin, drawn here (RGBA PNG bytes), so the mod holds nothing of
    the game."""
    s = size / 64.0
    px = [[(0, 0, 0, 0)] * size for _ in range(size)]

    def inside(poly, x, y):
        c = False
        j = len(poly) - 1
        for i in range(len(poly)):
            xi, yi = poly[i]
            xj, yj = poly[j]
            if (yi > y) != (yj > y) and x < (xj - xi) * (y - yi) / (yj - yi) + xi:
                c = not c
            j = i
        return c

    def fill(poly, col, sub=4):
        poly = [(x * s, y * s) for x, y in poly]
        for y in range(size):
            for x in range(size):
                n = sum(inside(poly, x + (i + 0.5) / sub, y + (k + 0.5) / sub) for i in range(sub) for k in range(sub))
                if n:
                    a = n / (sub * sub) * col[3] / 255.0
                    r, g, b, a0 = px[y][x]
                    a0 /= 255.0
                    out = a + a0 * (1 - a)
                    mix = lambda c0, c1: int((c1 * a + c0 * a0 * (1 - a)) / out) if out else 0
                    px[y][x] = (mix(r, col[0]), mix(g, col[1]), mix(b, col[2]), int(out * 255))

    def circle(cx, cy, r, col, steps=24):
        import math
        fill([(cx + r * math.cos(t * 2 * math.pi / steps), cy + r * math.sin(t * 2 * math.pi / steps)) for t in range(steps)], col)

    edge = (40, 30, 18, 255)
    panels = [[(6, 14), (22, 8), (22, 54), (6, 60)], [(22, 8), (42, 14), (42, 60), (22, 54)],
              [(42, 14), (58, 8), (58, 54), (42, 60)]]
    shades = [(236, 214, 150, 255), (214, 188, 120, 255), (236, 214, 150, 255)]
    for p, c in zip(panels, shades):          # an outline: the panel a little larger, dark, under it
        cx = sum(x for x, _ in p) / 4
        cy = sum(y for _, y in p) / 4
        fill([(cx + (x - cx) * 1.0 + (2.2 if x > cx else -2.2), cy + (y - cy) + (2.2 if y > cy else -2.2)) for x, y in p], edge)
    for p, c in zip(panels, shades):
        fill(p, c)
    fill([(12, 44), (20, 36), (28, 40), (36, 30), (44, 34), (52, 24), (53, 26), (44, 37), (36, 33), (28, 43), (20, 39), (13, 46)],
         (70, 120, 160, 255))                 # a path across it
    fill([(36, 36), (30, 22), (42, 22)], edge)   # the pin
    circle(36, 20, 8, edge)
    circle(36, 20, 6, (230, 70, 50, 255))
    circle(34, 18, 2, (255, 200, 180, 255))
    return png(px)


def png(px):
    import struct
    import zlib
    h = len(px)
    w = len(px[0])
    raw = b"".join(b"\0" + bytes(c for p in row for c in p) for row in px)

    def chunk(t, d):
        return struct.pack(">I", len(d)) + t + d + struct.pack(">I", zlib.crc32(t + d) & 0xFFFFFFFF)

    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
            + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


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
    with open(os.path.join(HERE, "igor.json"), encoding="utf-8") as f, open(os.path.join(out, "igor.json"), "w", encoding="utf-8", newline="\n") as g:
        g.write(f.read())
    os.makedirs(os.path.join(out, "igor"), exist_ok=True)
    with open(os.path.join(out, "igor", "map.png"), "wb") as f:
        f.write(map_icon())
    print(f"{out}: mod.ini, igor.json, igor/map.png, minimap.json{' (kept: changed by the mod tool; --reset writes it again)' if keep else ''}")


if __name__ == "__main__":
    main()
