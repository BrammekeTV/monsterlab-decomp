"""Black hole head: builds the whole mod folder the PC port can load.

    python tools/mods/blackhole/build_mod.py [--out MODS_DIR] [--assets DIR] [--reset-patch]

Pictures and model are made by make_assets.py into a temporary folder (--assets DIR keeps them there).

Writes MODS_DIR/BlackHoleHead/parts/p_hd_sha077.part and patches/head.json (default MODS_DIR: build/pc/mods,
never committed). The patch adds the part "BlackHoleHead:head": its row of the part table and its names.
Needs numpy and Pillow. Nothing of the game is read and nothing of the game is in the pack: it holds this
mod's own vertices, draw commands and pictures, and says where in the zone of a head of the player's own
disc (the "template", p_hd_sha002) the port writes them when that zone is in memory for the black hole.

What the port keeps of the template: its skeleton, animations, material (lit, environment map, rim light),
the matrix commands at the start of its display list and its one vertex colour.

The model's "light" groups (disc, halo, beam) are drawn by the port itself and not with the template's material:
added to the picture, unlit, both sides, after the solid things of the scene, with the sheet scrolling and, for
a billboard group, turned to the camera. A block of kind 2 says which draw commands those are.

The .part file (little-endian; src/port/port_mod_parts.cpp reads it):
  "MLP1", u32 version (2)
  char key[32]                  model key (p_hd_sha077)
  u32 templateRow, modelNumber  not read any more (patches/head.json)
  u32 templateHash              name hash of the template's model, as it stands in its zone
  u32 zone[2], zoneSize         the template's two zones of shared_parts.sir (one per fighter) and their size
  u32 defIdOffset               where the zone holds that hash
  char name[4][48]              not read any more (patches/head.json)
  u32 blockCount, then blocks {u32 kind, u32 offset, u32 size, data padded to 4 bytes}
     kind 0: bytes written at zone + offset (vertex arrays, draw commands and texture data, in the console's layout)
     kind 1: pairs {u32 where, u32 target}: the big-endian word at zone + where becomes the address of zone + target
     kind 2: draws of light (offset 0): {u32 first, end: the range of the display list their commands lie in;
             u32 flags (1: billboard); u32 texture: where the picture they are drawn with lies in the zone;
             u32 matrix: the position matrix index their vertices name; f32 centre[3], axis[3]: a billboard's
             middle and the direction its y follows, in that matrix's space; f32 scroll[2]: turns of the picture
             per second along u and v; f32 gain: not used yet}
     kind 3: an attack's effect, drawn by the port while the part's attack plays (offset: the attack slot, 1 or 2):
             u32 vertexBytes, strips, groups, textureBytes
             f32 timeline[6]   frames at 60 per second from the start of the attack: wind-up ends, the beam grows from
                               .. to, the impact shows from, fire ends, recover ends (the effect is gone)
             f32 headScroll[2] the scroll the head's draws of light reach at the end of the wind-up (eased there and back)
             f32 origin[3]     where the effect starts, in the space of the head's matrix (the core's centre)
             f32 length        how far its +z reaches in effect space; the port stretches z so that it ends on the opponent
             groups x {u32 mode (0 solid, 1 light: added to the frame); u32 flags (1 billboard, 2 impact: shown from
                       timeline[3]); f32 scroll[2]; f32 centre[3] (a billboard's, in effect space); u32 firstStrip, strips}
             strips x {u32 offset in the vertex data, u32 vertices}
             vertex data: per vertex f32 x, y, z, u8 r, g, b, a, f32 s, t (big-endian, as a GX stream), effect space:
                          the head's units, origin at `origin`, x right, y up, z forward (the port aims z at the opponent)
             texture: 256x256 CMPR, 7 levels
     kind 4: an attack's animation, played by the port on the bones of the limb that wears the part (offset: the slot):
             u32 tracks, keys, flags (1: the limb keeps its pose from the attack's start: only these keys move it);
             f32 blend (frames to blend in and out)
             tracks x {u32 bone (its number in the limb's skeleton), u32 firstKey, u32 keys}
             keys x {f32 frame (60/s, 0 at the game's impact; in order per track), f32 turn[3] (degrees about the bone's
                     own x, y, z, in that order), f32 move[3] (along the bone's own axes, the head's units)}
"""
import argparse
import json
import os
import shutil
import tempfile
import struct
import zlib

import numpy as np
from PIL import Image

import make_assets
import make_beam

KEY = "p_hd_sha077"
TEMPLATE_KEY = "p_hd_sha002"
TEMPLATE_ROW = 73               # PartDef row of p_hd_sha002 (set sha, number 2)
MODEL_NUMBER = 77
ZONES = (23, 24)
ZONE_SIZE = 0xA54F4
DEF_ID = 0x1A8
NAMES = ("Black Hole", "Dense Black Hole", "Massive Black Hole", "Supermassive Black Hole")   # tiers 1 to 4

# The template's layout (PAL RM7P4F, zones 23 and 24 are the same apart from addresses).
POS, COLOUR = 0x1AB20, 0x1BA24               # arrays: positions, then normals, up to the template's one colour (kept: our
ARRAY_END = 0x1C400                          # colour 0); behind it our colours, then the uvs, up to the display list
LIST = 0x1C400                               # display list: 0x42 bytes of array and format commands,
LIST_SETUP = 0x42                            # then 0x45 bytes of matrix commands (kept), then the draws
LIST_DRAWS = 0x1C487
LIST_END = 0x1F200
TEX_COLOUR, TEX_GLOSS, TEX_BYTES = 0xD00, 0xE340, 0xAAC0   # 256x256 CMPR, 7 levels each
BONE, TEX_MTX = 9, 39           # matrix numbers a vertex names: the template's skull (position, and its environment map)
SCALE = 3.0                     # model units -> the head's units
# The skull bone's own axes, read off the template (a diving helmet in bone space: dome up +Z, from z -0.4 at the
# collar to 1.0, middle about y 0.15): +Z is up and +Y forward. The model is made with +Y up and +Z forward.
OFFSET = (0.0, -0.2, 0.15)      # in the model's axes: the projector sits in the neck, the hole where the head was


PROJECTOR_OFFSET = (0.0, 0.25, -0.15)   # on top of OFFSET: back over the neck joint and up out of the chest


def to_bone(v):
    """A direction or point of the model in the skull bone's axes (a rotation, so triangles keep their winding)."""
    v = np.asarray(v, dtype=float)
    return np.stack([-v[..., 0], v[..., 2], v[..., 1]], axis=-1)

# The part's values (columns by byte offset in the row, include/game/part.h). The rank a tier asks for is the first
# whose limit is at least its strength (src/game/monster.cpp; rank 0 allows 15). The template's own are rank 5 and up;
# these are those of an early head.
STATS = {"@0x44": 14, "@0x42": 35, "@0x40": 62, "@0x48": 86,     # strength of tiers 1 to 4, percent
         "@0x46": 210}                                           # health
# Two attacks under the mod's own names. A head only has the animations of the clips in its own data, and the model is
# drawn over the template's: so both are attacks the template can play (Sea Splatter's spray and a Chomp's lunge; it has
# none for an optical beam or a roar). Copied by row of the action table; @0x0E damage, @0x10 energy cost.
ATTACKS = ({"slot": 1, "copy": 24, "name": "Singularity Beam", "targets": "all", "set": {"@0x0E": 122, "@0x10": 20}},   # Sea Splatter
           {"slot": 2, "copy": 46, "name": "Gravity Pull", "set": {"@0x0E": 168, "@0x10": 20}})       # Chomp
DESCRIPTION = "A black hole where a head should be."


def string_hash(s):
    return zlib.crc32(s.upper().encode("latin1")) & 0xFFFFFFFF


def cmpr(rgb):
    """GX CMPR (DXT1 in 8x8 tiles of four blocks, big-endian) of an (h, w, 3) float picture; h and w multiples of 8
    (smaller levels are padded by repeating)."""
    h, w = rgb.shape[:2]
    if h < 8 or w < 8:
        rgb = np.tile(rgb, (8 // h, 8 // w, 1))
        h, w = 8, 8
    px = np.clip(rgb * 255 + 0.5, 0, 255).astype(np.int32)
    out = bytearray()
    for ty in range(0, h, 8):
        for tx in range(0, w, 8):
            for by, bx in ((0, 0), (0, 4), (4, 0), (4, 4)):
                b = px[ty + by:ty + by + 4, tx + bx:tx + bx + 4].reshape(16, 3)
                lo, hi = b.min(0), b.max(0)
                q = lambda c: ((c[0] >> 3) << 11) | ((c[1] >> 2) << 5) | (c[2] >> 3)
                c0, c1 = q(hi), q(lo)
                if c0 == c1:
                    if c0 == 0:
                        c0 = 1
                    else:
                        c1 = c0 - 1 if c0 & 0x1F else c0 - 0x20 if c0 & 0x7E0 else c0 - 0x800
                    idx = [0] * 16 if q(hi) == c0 else [1] * 16
                else:
                    e = lambda c: np.array([(c >> 11) * 255 // 31, ((c >> 5) & 63) * 255 // 63, (c & 31) * 255 // 31])
                    p0, p1 = e(c0), e(c1)
                    pal = np.array([p0, p1, (2 * p0 + p1) // 3, (p0 + 2 * p1) // 3])
                    idx = ((b[:, None, :] - pal[None]) ** 2).sum(2).argmin(1)
                bits = 0
                for i in idx:
                    bits = (bits << 2) | int(i)
                out += struct.pack(">HHI", c0, c1, bits)
    return bytes(out)


def cmpr_chain(img, levels=7):
    out = b""
    for l in range(levels):
        s = img.width >> l
        out += cmpr(np.asarray(img.resize((s, s), Image.LANCZOS).convert("RGB")) / 255.0)
    return out


def block(kind, off, data):
    return struct.pack("<III", kind, off, len(data)) + data + b"\0" * (-len(data) % 4)


def main():
    root = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--assets", help="keep the pictures and the model in this folder (default: a temporary one)")
    ap.add_argument("--out", default=os.path.join(root, "build", "pc", "mods"))
    ap.add_argument("--reset-patch", action="store_true", help="write patches/head.json even if the mod tool has edited it")
    a = ap.parse_args()
    with tempfile.TemporaryDirectory() as temp:
        a.assets = a.assets or temp
        make_assets.write(a.assets)
        make_beam.write(os.path.join(a.assets, "textures", "bho_h_01.png"), os.path.join(a.assets, "effects"))
        build(a)


def anim_block(slot):
    """The head's own animation of the Singularity Beam (make_beam.ANIM) as a block of kind 4, for attack `slot`."""
    tracks, keys = bytearray(), bytearray()
    n = 0
    for bone, ks in sorted(make_beam.ANIM.items()):
        tracks += struct.pack("<III", bone, n, len(ks))
        for frame, rot, move in ks:
            keys += struct.pack("<7f", frame, *rot, *move)
        n += len(ks)
    return block(4, slot, struct.pack("<IIIf", len(make_beam.ANIM), n, make_beam.ANIM_FLAGS, make_beam.ANIM_BLEND) + tracks + keys)


def effect_block(assets, slot, origin):
    """The Singularity Beam (make_beam.py) as a block of kind 3, for attack `slot`."""
    with open(os.path.join(assets, "effects", "singularity_beam.json")) as f:
        m = json.load(f)
    with open(os.path.join(assets, "effects", "singularity_beam_attack.json")) as f:
        t = {p["name"]: p for p in json.load(f)["phases"]}
    centre = np.array(m["centre"])
    pos = (np.array(m["positions"]) - centre) * SCALE
    billboard = {g for light in m["light"] if light["billboard"] for g in light["groups"]}
    groups = [(g, 0, [0.0, 0.0, 0.0], s["scroll"]) for s in m["solid"] for g in s["groups"]]
    for light in m["light"]:
        c = (np.array(light.get("centre", centre)) - centre) * SCALE
        groups += [(g, 1, list(c), light["scroll"]) for g in light["groups"]]
    verts, strips, grp = bytearray(), bytearray(), bytearray()
    nstrips = 0
    for name, mode, c, scroll in groups:
        first = nstrips
        for s in m["strips"][name]:
            strips += struct.pack("<II", len(verts), len(s))
            for i in s:
                col = m["colours"][i]
                level = 128 if col is None else min(255, int(round(col / 2 * 255)))   # the port draws x 2
                p = pos[i] if name not in billboard else np.array(m["positions"][i]) * SCALE   # a billboard's: offsets
                verts += struct.pack(">3f4B2f", *p, level, level, level, 255, *m["uvs"][i])
            nstrips += 1
        flags = (1 | 2) if name in billboard else 0                    # the impact's rings face the camera
        grp += struct.pack("<II2f3fII", mode, flags, *scroll, *c, first, nstrips - first)
    with Image.open(os.path.join(assets, "effects", "bho_fx_01.png")) as img:
        tex = cmpr_chain(img)
    assert len(tex) == TEX_BYTES
    timeline = (t["windup"]["frames"][1], *t["fire"]["grow_along_forward"]["frames"], t["fire"]["impact_visible_from"],
                t["fire"]["frames"][1], t["recover"]["frames"][1])
    length = (m["tip"] - centre[2]) * SCALE                          # the tip from the core's centre
    head = struct.pack("<4I6f2f3ff", len(verts), nstrips, len(groups), len(tex), *timeline,
                       *t["windup"]["head_light_scroll"]["to"], *origin, length)
    return block(3, slot, head + bytes(grp) + bytes(strips) + bytes(verts) + tex)


def build(a):
    with open(os.path.join(a.assets, "model", "blackhole.json")) as f:
        m = json.load(f)
    n = len(m["positions"])
    pos = np.array(m["positions"]) * SCALE
    billboard = set()                                                   # vertices given as offsets from a billboard's centre
    for light in m["light"]:
        if light["billboard"]:
            billboard.update(i for g in light["groups"] for s in m["strips"][g] for i in s)
    fixed = [i for i in range(n) if i not in billboard]                 # a billboard's stay: x right, y up on the screen
    projector = sorted({i for s in m["strips"]["projector"] for i in s})
    pos[projector] += np.array(PROJECTOR_OFFSET)
    pos[fixed] = to_bone(pos[fixed] + np.array(OFFSET))
    assert np.abs(pos).max() < 3.99, "the model does not fit the position format (s16, 13 fraction bits)"
    pos_b = b"".join(struct.pack(">3h", *(int(round(c * 8192)) for c in p)) for p in pos)
    lit = m["lit"]                                                      # only these have a normal; the others name normal 0
    nrm_b = b"".join(struct.pack(">3b", *(max(-64, min(64, int(round(c * 64)))) for c in v)) for v in to_bone(m["normals"][:lit]))
    NRM = POS + len(pos_b)
    # Colours (RGB565; a light vertex's brightness, at half: the port doubles it). Number 0 is the template's own.
    level = lambda c: min(31, int(round(c / 2 * 31)))
    levels = sorted({level(c) for c in m["colours"] if c is not None})
    col_b = b"".join(struct.pack(">H", (v << 11) | (min(63, 2 * v + (v >> 4)) << 5) | v) for v in levels)
    col_of = [0 if c is None else 1 + levels.index(level(c)) for c in m["colours"]]
    UV = (COLOUR + 2 + len(col_b) + 3) & ~3
    uv = np.array(m["uvs"])
    assert uv.min() >= 0 and uv.max() < 255
    uv_b = b"".join(struct.pack(">2H", *(int(round(c * 256)) for c in t)) for t in uv)
    assert NRM + len(nrm_b) <= COLOUR and UV + len(uv_b) <= ARRAY_END, "arrays too big for the template"

    # The start of the display list: where the arrays are, what a vertex is made of, the formats.
    # A vertex: position matrix, texture matrix 1 (bytes), position, normal (16-bit indices), colour (8-bit), uv (16-bit).
    setup = bytearray()
    fix = []
    for reg, target in ((0xA0, POS), (0xA1, NRM), (0xA2, COLOUR), (0xA4, UV)):
        fix.append((LIST + len(setup) + 2, target))
        setup += struct.pack(">BBI", 0x08, reg, 0)
    setup += struct.pack(">BBI", 0x08, 0x50, 0x5E05) + struct.pack(">BBI", 0x08, 0x60, 0x3)
    for reg, stride in ((0xB0, 6), (0xB1, 3), (0xB2, 2), (0xB4, 4)):
        setup += struct.pack(">BBI", 0x08, reg, stride)
    # format 2: position xyz s16 >> 13, normal s8, colour RGB565, uv u16 >> 8 (the template's word with our position format)
    setup += struct.pack(">BBI", 0x08, 0x72, 0x50A00000 | 1 | (3 << 1) | (13 << 4) | (1 << 10))
    assert len(setup) == LIST_SETUP
    draws = bytearray()
    count = 0
    span = {}                                                           # per group: where its draw commands lie in the zone
    light_groups = [g for light in m["light"] for g in light["groups"]]
    for group in [g for g in m["strips"] if g not in light_groups] + light_groups:     # the solid groups first
        first = LIST_DRAWS + len(draws)
        for s in m["strips"][group]:
            draws += struct.pack(">BH", 0x9A, len(s))
            for i in s:
                draws += struct.pack(">BBHHBH", BONE, TEX_MTX, i, i if i < lit else 0, col_of[i], i)
            count += len(s)
        span[group] = (first, LIST_DRAWS + len(draws))
    lights = []
    for light in m["light"]:
        first, end = span[light["groups"][0]][0], span[light["groups"][-1]][1]
        assert end - first == sum(b - a for a, b in (span[g] for g in light["groups"])), "the groups of one light must follow each other"
        centre = to_bone(np.array(light.get("centre", (0, 0, 0))) * SCALE + np.array(OFFSET))
        lights.append(struct.pack("<5I9f", first, end, 1 if light["billboard"] else 0, TEX_COLOUR, BONE, *centre, *to_bone(light.get("axis", (0, 1, 0))),
                                  *light["scroll"], light.get("gain", 1.0)))
    assert LIST_DRAWS + len(draws) <= LIST_END, "display list too big for the template"
    draws += b"\0" * (LIST_END - LIST_DRAWS - len(draws))              # GX no-ops to the end of the template's list

    tex = os.path.join(a.assets, "textures")
    with Image.open(os.path.join(tex, "bho_h_01.png")) as c, Image.open(os.path.join(tex, "bho_h_01spec.png")) as g:
        colour, gloss = cmpr_chain(c), cmpr_chain(g)
    assert len(colour) == TEX_BYTES and len(gloss) == TEX_BYTES

    blocks = [block(0, POS, pos_b), block(0, NRM, nrm_b), block(0, COLOUR + 2, col_b), block(0, UV, uv_b), block(0, LIST, bytes(setup)),
              block(0, LIST_DRAWS, bytes(draws)), block(0, TEX_COLOUR, colour), block(0, TEX_GLOSS, gloss),
              block(1, 0, b"".join(struct.pack("<II", w, t) for w, t in fix))] + [block(2, 0, l) for l in lights]
    blocks.append(effect_block(a.assets, 1, to_bone(np.array(make_beam.CENTRE) * SCALE + np.array(OFFSET))))   # Singularity Beam
    blocks.append(anim_block(1))                                        # and the head's own motion for it
    head = b"MLP1" + struct.pack("<I", 2) + KEY.encode().ljust(32, b"\0")
    head += struct.pack("<III", TEMPLATE_ROW, MODEL_NUMBER, string_hash(TEMPLATE_KEY + "_geoA"))
    head += struct.pack("<IIII", ZONES[0], ZONES[1], ZONE_SIZE, DEF_ID)
    head += b"".join(nm.encode().ljust(48, b"\0") for nm in NAMES)
    head += struct.pack("<I", len(blocks))
    out = os.path.join(a.out, "BlackHoleHead", "parts")
    os.makedirs(out, exist_ok=True)
    path = os.path.join(out, KEY + ".part")
    with open(path, "wb") as f:
        f.write(head + b"".join(blocks))
    icons = os.path.join(a.out, "BlackHoleHead", "icons")             # the part's pictures in the lab and I.G.O.R.
    os.makedirs(icons, exist_ok=True)
    for name in (KEY + ".png", KEY + "_h.png"):
        shutil.copyfile(os.path.join(a.assets, "icons", name), os.path.join(icons, name))
    patches = os.path.join(a.out, "BlackHoleHead", "patches")
    os.makedirs(patches, exist_ok=True)
    patch = os.path.join(patches, "head.json")
    edited = False
    if os.path.exists(patch) and not a.reset_patch:                      # keep what the mod tool saved
        with open(patch, encoding="utf-8") as f:
            edited = any(p.get("data", {}).get("edited") for p in json.load(f).get("parts", []))
    if edited:
        print("patches/head.json was edited in the mod tool and is kept (--reset-patch writes it again)")
    else:
        with open(patch, "w", encoding="utf-8") as f:
            # a copy of the template's row; the byte at +0x4A is the model number of its name (p_hd_sha077)
            json.dump({"parts": [{"id": "head", "copy": TEMPLATE_ROW, "set": dict({"@0x4A": MODEL_NUMBER}, **STATS),
                                  "names": list(NAMES), "attacks": list(ATTACKS),
                                  "data": {"description": DESCRIPTION}}]}, f, indent=2)
    print("black hole head: %d vertices, %d strip vertices, %d bytes -> %s" % (n, count, os.path.getsize(path), path))


if __name__ == "__main__":
    main()
