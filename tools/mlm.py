"""Model files of the PC port's mods (.mlm): packs a scene dump and its pictures into one.

    python tools/mlm.py SCENE.npz --textures DIR --out FILE.mlm [--zone 1] [--hide-scenery] [--flip]
    python tools/mlm.py --info FILE.mlm

A scene dump is what tools/blender/export_scene.py writes from a Blender file (a numpy .npz):
  meta   a JSON text: {"objects": [{"name", "texture", "pass", "diffuse", "first", "count"}]}
         first, count: the object's vertices in the arrays, three per triangle
  pos    (n, 3) float32, in the game's axes (y up)     nrm  (n, 3) float32
  col    (n, 4) uint8, the baked light and alpha        uv   (n, 2) float32, v down
DIR holds <texture>.png for every texture named. A picture with see-through pixels is stored as RGBA8, the others as
CMPR, with all their smaller levels; sizes must be powers of two, at most 1024.

The file's layout is in include/port/port_modmodels.h; the game reads it from mods/<mod>/models/<level or room>/.
Nothing of the game is read here. Needs numpy and Pillow.
"""
import argparse
import json
import struct
import sys

import numpy as np

VERSION = 1
HIDE_SCENERY = 1
CMPR, RGBA8 = 14, 6
# One vertex in a display list: position, normal, colour, texture coordinate, all written out (no arrays).
VCD_LO = 1 << 9 | 1 << 11 | 1 << 13          # position, normal, colour 0: direct
VCD_HI = 1                                    # texture coordinate 0: direct
VAT_A = 1 | 4 << 1 | 4 << 10 | 1 << 13 | 5 << 14 | 1 << 21 | 4 << 22 | 1 << 30   # xyz f32, normal f32, RGBA8, st f32
VAT = 2                                       # the vertex format slot the game's own level lists use
MAX_DRAW = 65535 // 3 * 3


def pad32(b):
    return b + b"\0" * (-len(b) % 32)


def cmpr(rgb, alpha=None):
    """GX CMPR (DXT1 blocks in 8x8 tiles, big-endian) of an (h, w, 3) uint8 picture, h and w multiples of 8.
    alpha: (h, w) bool, True where the pixel is see-through (the block then uses the 3-colour mode)."""
    h, w = rgb.shape[:2]
    px = rgb.astype(np.int64).reshape(h // 8, 2, 4, w // 8, 2, 4, 3).transpose(0, 3, 1, 4, 2, 5, 6).reshape(-1, 16, 3)
    clear = np.zeros((px.shape[0], 16), bool) if alpha is None else \
        alpha.reshape(h // 8, 2, 4, w // 8, 2, 4).transpose(0, 3, 1, 4, 2, 5).reshape(-1, 16)
    big = np.where(clear[..., None], -1, px).max(1)
    small = np.where(clear[..., None], 256, px).min(1)
    empty = clear.all(1)
    big[empty], small[empty] = 0, 0
    q = lambda c: (c[:, 0] >> 3) << 11 | (c[:, 1] >> 2) << 5 | c[:, 2] >> 3
    c0, c1 = q(big), q(small)
    same = c0 == c1
    c0 = np.where(same & (c0 == 0), 1, c0)
    c1 = np.where(same & (c1 == c0), c1 - 1, c1)             # two different colours, the larger first
    hi, lo = np.maximum(c0, c1), np.minimum(c0, c1)
    punch = clear.any(1)
    first, second = np.where(punch, lo, hi), np.where(punch, hi, lo)     # first <= second: index 3 is see-through
    e = lambda c: np.stack([(c >> 11) * 255 // 31, (c >> 5 & 63) * 255 // 63, (c & 31) * 255 // 31], -1)
    p0, p1 = e(first), e(second)
    p2 = np.where(punch[:, None], (p0 + p1) // 2, (2 * p0 + p1) // 3)
    p3 = np.where(punch[:, None], 10 ** 6, (p0 + 2 * p1) // 3)
    pal = np.stack([p0, p1, p2, p3], 1)
    idx = ((px[:, :, None, :] - pal[:, None, :, :]) ** 2).sum(3).argmin(2)
    idx = np.where(clear, 3, idx)
    bits = np.zeros(px.shape[0], np.uint32)
    for i in range(16):
        bits = bits << np.uint32(2) | idx[:, i].astype(np.uint32)
    out = np.zeros(px.shape[0], dtype=[("a", ">u2"), ("b", ">u2"), ("c", ">u4")])
    out["a"], out["b"], out["c"] = first, second, bits
    return out.tobytes()


def rgba8(px):
    """GX RGBA8 (4x4 tiles: 16 x alpha, red then 16 x green, blue) of an (h, w, 4) uint8 picture."""
    h, w = px.shape[:2]
    t = px.reshape(h // 4, 4, w // 4, 4, 4).transpose(0, 2, 1, 3, 4).reshape(-1, 16, 4)
    return np.concatenate([t[:, :, [3, 0]].reshape(-1, 32), t[:, :, [1, 2]].reshape(-1, 32)], 1).tobytes()


def texture(path):
    """(format, width, height, levels, bytes) of a PNG with every smaller level."""
    from PIL import Image
    img = Image.open(path).convert("RGBA")
    w, h = img.size
    if w & (w - 1) or h & (h - 1) or max(w, h) > 1024 or min(w, h) < 8:
        raise ValueError("%s: %dx%d is not a power of two from 8 to 1024" % (path, w, h))
    a = np.asarray(img)[..., 3]
    soft = ((a > 8) & (a < 247)).mean() > 0.002               # real see-through, not just cut out
    cut = (a < 128).any()
    fmt = RGBA8 if soft else CMPR
    out, levels = b"", 0
    while w >= 8 and h >= 8:
        level = np.asarray(img.resize((w, h), Image.LANCZOS) if levels else img)
        out += rgba8(level) if fmt == RGBA8 else cmpr(level[..., :3], level[..., 3] < 128 if cut else None)
        levels += 1
        w, h = w // 2, h // 2
    return fmt, img.size[0], img.size[1], levels, out


def display_list(pos, nrm, col, uv, baked_only=True):
    """A whole list for one object: its vertex format, then its triangles. baked_only: the material colour is set to
    white first (XF 0x100C), where the game has put the colour of the level's lights at the object."""
    out = struct.pack(">BHHI", 0x10, 0, 0x100C, 0xFFFFFFFF) if baked_only else b""
    out += struct.pack(">BBI", 8, 0x50, VCD_LO) + struct.pack(">BBI", 8, 0x60, VCD_HI) + struct.pack(">BBI", 8, 0x70 + VAT, VAT_A)
    v = np.zeros(len(pos), dtype=[("p", ">f4", 3), ("n", ">f4", 3), ("c", "u1", 4), ("t", ">f4", 2)])
    v["p"], v["n"], v["c"], v["t"] = pos, nrm, col, uv
    for i in range(0, len(v), MAX_DRAW):
        part = v[i:i + MAX_DRAW]
        out += struct.pack(">BH", 0x90 | VAT, len(part)) + part.tobytes()
    return pad32(out)


def pack(scene, textures_dir, zone=1, hide_scenery=False, flip=False, log=print):
    """The bytes of a .mlm for a scene dump (a path or a dict of its arrays)."""
    import os
    s = np.load(scene) if isinstance(scene, str) else scene
    meta = json.loads(str(s["meta"]))
    pos, nrm, col, uv = (np.asarray(s[k]) for k in ("pos", "nrm", "col", "uv"))
    data, tex_rows, tex_index, obj_rows = b"", [], {}, []
    for o in meta["objects"]:
        name = o.get("texture") or ""
        if name and name not in tex_index:
            fmt, w, h, levels, raw = texture(os.path.join(textures_dir, name + ".png"))
            tex_index[name] = len(tex_rows)
            tex_rows.append(struct.pack("<32sHHBBxxII", name.encode()[:31], w, h, fmt, levels, len(data), len(raw)))
            data += pad32(raw)
    triangles = 0
    for o in meta["objects"]:
        a, n = o["first"], o["count"]
        if n == 0 or n % 3:
            raise ValueError("object %s: %d vertices is not a whole number of triangles" % (o["name"], n))
        order = np.arange(a, a + n)
        if flip:
            order = order.reshape(-1, 3)[:, ::-1].reshape(-1)
        p = pos[order]
        centre = (p.min(0) + p.max(0)) / 2
        radius = float(np.sqrt(((p - centre) ** 2).sum(1).max())) + 0.01
        dl = display_list(p, nrm[order], col[order], uv[order], float(o.get("diffuse", 0.0)) <= 0)
        obj_rows.append(struct.pack("<32siI4fIIIIfI", o["name"].encode()[:31], tex_index.get(o.get("texture") or "", -1),
                                    int(o.get("pass", 1)), centre[0], centre[1], centre[2], radius, len(data), len(dl), n, n // 3,
                                    float(o.get("diffuse", 0.0)), 0))
        data += dl
        triangles += n // 3
    head = b"MLM1" + struct.pack("<6I", VERSION, zone, HIDE_SCENERY if hide_scenery else 0, len(tex_rows), len(obj_rows), len(data))
    log("%d object(s), %d triangle(s), %d picture(s), %d KB" % (len(obj_rows), triangles, len(tex_rows), (len(data) + 1023) // 1024))
    return head + b"".join(tex_rows) + b"".join(obj_rows) + data


def info(path):
    b = open(path, "rb").read()
    if b[:4] != b"MLM1":
        raise ValueError(path + ": not a model file")
    version, zone, flags, nt, no, size = struct.unpack_from("<6I", b, 4)
    print("version %d, zone %d, flags %d, %d KB of data" % (version, zone, flags, size // 1024))
    at = 28
    for i in range(nt):
        name, w, h, fmt, levels, off, n = struct.unpack_from("<32sHHBBxxII", b, at)
        print("  picture %-24s %4dx%-4d %s, %d levels" % (name.split(b"\0")[0].decode(), w, h, "CMPR" if fmt == CMPR else "RGBA8", levels))
        at += 48
    for i in range(no):
        name, tex, pas, cx, cy, cz, r, off, n, verts, tris, diffuse, _ = struct.unpack_from("<32siI4fIIIIfI", b, at)
        print("  object  %-24s %5d triangles, picture %d, pass %d, centre %.2f %.2f %.2f, radius %.2f" % (name.split(b"\0")[0].decode(), tris, tex, pas, cx, cy, cz, r))
        at += 80


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("scene", nargs="?")
    ap.add_argument("--textures", help="the folder of the scene's PNGs")
    ap.add_argument("--out")
    ap.add_argument("--zone", type=int, default=1, help="the level's zone the model goes into (1: the level's own)")
    ap.add_argument("--hide-scenery", action="store_true", help="the level's own scenery is not drawn")
    ap.add_argument("--flip", action="store_true", help="turn every triangle over")
    ap.add_argument("--info", metavar="FILE", help="list what a .mlm holds")
    a = ap.parse_args()
    if a.info:
        return info(a.info)
    if not (a.scene and a.textures and a.out):
        ap.error("SCENE, --textures and --out are needed")
    with open(a.out, "wb") as f:
        f.write(pack(a.scene, a.textures, a.zone, a.hide_scenery, a.flip))


if __name__ == "__main__":
    sys.exit(main())
