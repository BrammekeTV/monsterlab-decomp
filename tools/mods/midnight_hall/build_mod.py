"""Midnight Hall: builds the whole mod folder the PC port can load.

    python tools/mods/midnight_hall/build_mod.py [--out MODS_DIR] [--reset-patch] [--reset-level]

Writes MODS_DIR/MidnightHall (default MODS_DIR: build/pc/mods, never committed):
  mod.ini                              name, description, author, version, category, tags; starts switched off
  levels/castle_atrium.sir.json        one new door in the Grand Hall; nothing else of the hall changes
  rooms.json, levels/moon_library.json the room behind the door: the Moon Library, its hotspots and its level edits
  rooms/moon_library/textures/         the room's own pictures (a night sky, drapes, carpets, crates)
  patches/head.json                    the new part "MidnightHall:head", a table patch
  parts/p_hd_sha078.part               its skin: two pictures of this mod over a head of the player's disc
  icons/                               its pictures in the lab and I.G.O.R.
A level file or patch that the mod tool has changed in MODS_DIR is kept (--reset-level, --reset-patch write
this folder's again). Needs numpy and Pillow. Nothing of the game is read and nothing of it is in the mod.

The part keeps the template's model, animations and material: the .part file (tools/mods/blackhole/build_mod.py
has the format) only writes the colour and gloss sheets over the template's own.
"""
import argparse
import importlib.util
import json
import os
import struct
import sys

import art

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
MOD = "MidnightHall"
LEVELS = ("castle_atrium.sir.json", "moon_library.json")   # the Grand Hall, and the room behind its new door
# Version 1.0 redecorated the Grand Hall: its pictures, which a folder built then still holds.
RETIRED = ("make32_Castle_sky", "painting_01", "painting_02", "painting_03", "tapestry_01", "door_atrium_library")

MOD_INI = """[mod]
name = Midnight Hall
description = A new door in the Grand Hall leads to the Moon Library, a new room with things to read; the hall itself stays as it is. Also a new head, the Wisp Helm.
author = Monster Lab PC port
version = 2.0
category = Levels
tags = castle, spooky, new room, level editor, new part, sample
enabled = 0
"""

KEY = "p_hd_sha078"
TEMPLATE_KEY = "p_hd_sha016"
TEMPLATE_ROW = 77               # PartDef row of the template ("Taped Head")
MODEL_NUMBER = 78
ZONES = (51, 52)                # its zones of shared_parts.sir, one per fighter (PAL RM7P4F)
ZONE_SIZE = 0xC15B4
DEF_ID = 0x1A8
TEX_COLOUR, TEX_GLOSS, TEX_BYTES = 0xCE0, 0xE320, 0xAAC0   # 256x256 CMPR, 7 levels each (records at 0xCB8, 0xE2D8)
NAMES = ("Wisp Helm", "Phantom Helm", "Wraith Helm", "Specter Helm")
# Columns by byte offset in the row: strength of tiers 1 to 4 in percent, health.
STATS = {"@0x44": 16, "@0x42": 38, "@0x40": 64, "@0x48": 90, "@0x46": 240}
# The template's own two attacks (rows 162 and 163 of the action table) under the mod's names, so their
# animations are there. @0x0E damage, @0x10 energy cost.
ATTACKS = [{"slot": 1, "copy": 162, "name": "Midnight Wail", "set": {"@0x0E": 108, "@0x10": 26}},
           {"slot": 2, "copy": 163, "name": "Ectoplasm", "set": {"@0x0E": 78, "@0x10": 20}}]
DESCRIPTION = "A helmet full of something that glows."


def black_hole_tools():
    """The black hole head's builder, for its picture compression and .part blocks."""
    folder = os.path.join(ROOT, "tools", "mods", "blackhole")
    sys.path.append(folder)                                              # for its own `import make_assets`
    spec = importlib.util.spec_from_file_location("blackhole_build", os.path.join(folder, "build_mod.py"))
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def part_file(bh, colour_picture, gloss_picture):
    colour, gloss = bh.cmpr_chain(colour_picture), bh.cmpr_chain(gloss_picture)
    assert len(colour) == TEX_BYTES and len(gloss) == TEX_BYTES
    blocks = [bh.block(0, TEX_COLOUR, colour), bh.block(0, TEX_GLOSS, gloss)]
    head = b"MLP1" + struct.pack("<I", 2) + KEY.encode().ljust(32, b"\0")
    head += struct.pack("<III", TEMPLATE_ROW, MODEL_NUMBER, bh.string_hash(TEMPLATE_KEY + "_geoA"))
    head += struct.pack("<IIII", ZONES[0], ZONES[1], ZONE_SIZE, DEF_ID)
    head += b"".join(n.encode().ljust(48, b"\0") for n in NAMES)
    return head + struct.pack("<I", len(blocks)) + b"".join(blocks)


def patch():
    return {"parts": [{"id": "head", "copy": TEMPLATE_ROW, "set": dict({"@0x4A": MODEL_NUMBER}, **STATS),
                       "names": list(NAMES), "attacks": ATTACKS, "data": {"description": DESCRIPTION}}]}


def write_text(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def read_text(path):
    if not os.path.exists(path):
        return None
    with open(path, encoding="utf-8") as f:
        return f.read()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=os.path.join(ROOT, "build", "pc", "mods"))
    ap.add_argument("--reset-patch", action="store_true", help="write patches/head.json even if the mod tool has edited it")
    ap.add_argument("--reset-level", action="store_true", help="write the level file even if it differs from this folder's")
    a = ap.parse_args()
    mod = os.path.join(a.out, MOD)
    if "version = 1.0" in (read_text(os.path.join(mod, "mod.ini")) or ""):
        a.reset_level = True                      # its level file is the old redecoration of the hall
        for name in RETIRED:
            path = os.path.join(mod, "textures", name + ".png")
            if os.path.exists(path):
                os.remove(path)
        print("the folder held version 1.0: its changes to the Grand Hall are taken out")
    write_text(os.path.join(mod, "mod.ini"), MOD_INI)
    art.write(mod)
    art.write_icons(mod, KEY)
    os.makedirs(os.path.join(mod, "parts"), exist_ok=True)
    with open(os.path.join(mod, "parts", KEY + ".part"), "wb") as f:
        f.write(part_file(black_hole_tools(), art.helmet_colour(), art.helmet_gloss()))

    path = os.path.join(mod, "patches", "head.json")
    old = read_text(path)
    if old and not a.reset_patch and any(p.get("data", {}).get("edited") for p in json.loads(old).get("parts", [])):
        print("patches/head.json was edited in the mod tool and is kept (--reset-patch writes it again)")
    else:
        write_text(path, json.dumps(patch(), indent=2))

    for source_name, name, option in [("levels/" + n, "levels/" + n, "--reset-level") for n in LEVELS] + [("rooms.json", "rooms.json", "--reset-level")]:
        source = read_text(os.path.join(HERE, source_name))
        path = os.path.join(mod, name)
        old = read_text(path)
        if old and old != source and not a.reset_level:
            print("%s differs from tools/mods/midnight_hall's and is kept (%s writes it again)" % (name, option))
        else:
            write_text(path, source)
    print("midnight hall -> %s" % mod)


if __name__ == "__main__":
    main()
