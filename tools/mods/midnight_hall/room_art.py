"""Midnight Hall: the pictures of the Moon Library and of its door, drawn from code. No game data is read.

    python tools/mods/midnight_hall/room_art.py [--out DIR]      (default: blender/textures, which is committed so
                                                                   the .blend files open with their pictures)

Every picture is `mh_<name>.png`, a power of two in size. The Blender scenes (blender/build_scenes.py) name them in
their materials, tools/mlm.py packs them into the model files, and build_mod.py also puts them into the mod's
textures/ folder, where the game takes the PNG itself instead of the packed copy. Needs numpy and Pillow.
"""
import argparse
import math
import os

import numpy as np
from PIL import Image, ImageDraw, ImageFilter

from art import noise, ramp

HERE = os.path.dirname(os.path.abspath(__file__))


def img(a):
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8))


def shade(base, value):
    """An (h, w) brightness field times a colour."""
    return value[..., None] * np.array(base, float)[None, None, :]


def bricks(h, w, rows, cols, seed, gap=0.045, stagger=True):
    """(mortar mask 0..1, per-brick random value, bevel 0..1) of a wall of blocks that tiles."""
    y, x = np.mgrid[0:h, 0:w]
    fy = y * rows / h
    row = fy.astype(int)
    fx = x * cols / w + (0.5 * (row % 2) if stagger else 0)
    col = fx.astype(int) % cols
    ty, tx = fy - row, fx - np.floor(fx)
    edge = np.minimum(np.minimum(ty, 1 - ty) * (cols / rows) * (w / h) ** 0, np.minimum(tx, 1 - tx))
    edge = np.minimum(np.minimum(ty, 1 - ty), np.minimum(tx, 1 - tx) * (rows / cols) * (w / h))
    mortar = np.clip(1 - edge / gap, 0, 1)
    rnd = np.random.default_rng(seed).random((rows, cols))[row, col]
    bevel = np.clip(edge / (gap * 3), 0, 1)
    light = np.clip((ty - 0.5) * -0.5 + 0.5, 0, 1)                       # top edges a little lighter
    return mortar, rnd, bevel, light


def stone(size=256):
    """Castle wall: big cool-grey blocks with purple shadows."""
    mortar, rnd, bevel, light = bricks(size, size, 4, 2, 11)
    n = noise(size, size, 8, 5, 21)
    fine = noise(size, size, 48, 2, 22)
    v = 0.50 + 0.22 * (rnd - 0.5) + 0.30 * (n - 0.5) + 0.10 * (fine - 0.5)
    v = v * (0.72 + 0.28 * bevel) * (0.9 + 0.2 * light)
    c = ramp(np.clip(v, 0, 1), [(0, (34, 30, 52)), (0.45, (92, 92, 122)), (0.75, (140, 142, 168)), (1, (176, 180, 200))])
    c = c * (1 - mortar[..., None]) + np.array((30, 26, 44)) * mortar[..., None]
    return img(c)


def floor(size=256):
    """Worn flagstones: square tiles set diagonal-free, with a dark inlaid diamond at the crossings."""
    mortar, rnd, bevel, _ = bricks(size, size, 2, 2, 31, gap=0.03, stagger=False)
    n = noise(size, size, 6, 5, 32)
    fine = noise(size, size, 64, 2, 33)
    v = 0.46 + 0.16 * (rnd - 0.5) + 0.34 * (n - 0.5) + 0.12 * (fine - 0.5)
    v *= 0.8 + 0.2 * bevel
    c = ramp(np.clip(v, 0, 1), [(0, (40, 36, 60)), (0.5, (104, 100, 128)), (1, (168, 164, 184))])
    c = c * (1 - mortar[..., None]) + np.array((26, 22, 40)) * mortar[..., None]
    y, x = np.mgrid[0:size, 0:size]
    half = size // 2
    d = np.abs((x + half // 2) % half - half // 2) + np.abs((y + half // 2) % half - half // 2)
    inlay = np.clip((size * 0.07 - d) / 2.0, 0, 1)
    c = c * (1 - inlay[..., None]) + shade((58, 44, 96), 0.7 + 0.5 * n) * inlay[..., None]
    return img(c)


def wood(size=256, tint=(118, 78, 52), seed=41, planks=4):
    """Planks running up the picture."""
    y, x = np.mgrid[0:size, 0:size]
    p = x * planks // size
    rnd = np.random.default_rng(seed).random(planks)[p]
    grain = noise(size, size, 3, 4, seed + 1)
    streak = noise(size, size, 40, 2, seed + 2)[:, :1] * 0 + noise(size, size, 40, 3, seed + 2)
    streak = np.repeat(streak[:1, :], size, 0) * 0.6 + 0.4 * grain
    v = 0.55 + 0.25 * (rnd - 0.5) + 0.45 * (streak - 0.5)
    gapx = (x * planks / size) % 1.0
    gap = np.clip(1 - np.minimum(gapx, 1 - gapx) / 0.03, 0, 1)
    v = v * (1 - 0.75 * gap)
    return img(shade(tint, np.clip(v * 1.5, 0, 2)))


def books(w=512, h=256, seed=51):
    """Two shelves of book spines; tiles sideways."""
    rng = np.random.default_rng(seed)
    a = np.zeros((h, w, 3))
    a[:] = (16, 12, 22)
    pal = [(112, 44, 52), (52, 70, 120), (60, 104, 84), (126, 96, 48), (88, 56, 116), (60, 60, 76), (140, 120, 92), (44, 92, 112)]
    shelf_h = h // 2
    for s in range(2):
        top = s * shelf_h
        x = 0
        while x < w:
            bw = int(rng.integers(9, 22))
            if x + bw > w:
                bw = w - x
            bh = int(shelf_h * rng.uniform(0.62, 0.86))
            if rng.random() < 0.06:                                     # a gap with a leaning shadow
                x += bw
                continue
            base = np.array(pal[int(rng.integers(len(pal)))], float) * rng.uniform(0.7, 1.15)
            y0, y1 = top + shelf_h - 14 - bh, top + shelf_h - 14
            xs = np.linspace(-1, 1, bw)
            round_ = 0.55 + 0.45 * np.sqrt(np.clip(1 - xs * xs, 0, 1))
            a[y0:y1, x:x + bw] = base[None, None, :] * round_[None, :, None]
            for _ in range(int(rng.integers(1, 4))):                     # bands of gilt
                by = int(rng.integers(y0 + 4, max(y1 - 6, y0 + 5)))
                a[by:by + 2, x + 1:x + bw - 1] = (196, 168, 96)
            if rng.random() < 0.35:                                     # a moon on the spine
                cy = (y0 + y1) // 2
                a[cy - 2:cy + 3, x + bw // 2 - 1:x + bw // 2 + 2] = (220, 214, 180)
            x += bw
        a[top + shelf_h - 14:top + shelf_h] = shade((96, 62, 40), 0.8 + 0.4 * noise(14, w, 16, 2, seed + s))   # the board
        a[top:top + 6] *= 0.35                                           # shadow under the board above
    return img(a)


def night(size=512, seed=61, moon=True):
    """A night sky; with the moon it is the great window, without it the painted ceiling."""
    y, x = np.mgrid[0:size, 0:size] / size
    n = noise(size, size, 4, 5, seed)
    c = ramp(np.clip(0.25 + 0.5 * n + 0.25 * (1 - y), 0, 1), [(0, (6, 10, 34)), (0.5, (16, 32, 84)), (0.8, (36, 58, 128)), (1, (70, 96, 170))])
    out = img(c)
    d = ImageDraw.Draw(out)
    rng = np.random.default_rng(seed + 1)
    for _ in range(170 if moon else 260):
        sx, sy = rng.integers(0, size, 2)
        b = int(rng.integers(130, 255))
        r = 1 if rng.random() < 0.85 else 2
        d.ellipse([sx - r, sy - r, sx + r, sy + r], fill=(b, b, min(255, b + 20)))
    if not moon:                                                       # constellations: thin gold lines
        for _ in range(9):
            px, py = rng.integers(40, size - 40, 2)
            for _ in range(int(rng.integers(2, 5))):
                qx, qy = px + rng.integers(-70, 70), py + rng.integers(-70, 70)
                d.line([px, py, qx, qy], fill=(150, 130, 80), width=1)
                d.ellipse([qx - 3, qy - 3, qx + 3, qy + 3], fill=(240, 226, 170))
                px, py = qx, qy
        return out
    glow = Image.new("RGB", (size, size), (0, 0, 0))
    g = ImageDraw.Draw(glow)
    cx, cy, r = size * 0.5, size * 0.46, size * 0.27
    g.ellipse([cx - r * 1.5, cy - r * 1.5, cx + r * 1.5, cy + r * 1.5], fill=(40, 70, 150))
    glow = glow.filter(ImageFilter.GaussianBlur(size * 0.07))
    out = Image.fromarray(np.clip(np.asarray(out).astype(int) + np.asarray(glow), 0, 255).astype(np.uint8))
    yy, xx = np.mgrid[0:size, 0:size]
    dist = np.hypot(xx - cx, yy - cy)
    disc = np.clip(r - dist, 0, 1)
    crater = noise(size, size, 9, 4, seed + 2)
    face = ramp(np.clip(0.35 + 0.75 * crater + 0.25 * (1 - dist / r), 0, 1), [(0, (150, 160, 190)), (0.6, (226, 232, 244)), (1, (255, 255, 250))])
    a = np.asarray(out).astype(float)
    a = a * (1 - disc[..., None]) + face * disc[..., None]
    return img(a)


def rug(size=512):
    """A round-cornered rug: deep violet, a gold border and the phases of the moon around a star."""
    y, x = np.mgrid[0:size, 0:size]
    n = noise(size, size, 64, 2, 71)
    weave = 0.92 + 0.08 * np.sin(y * math.pi / 2) * np.sin(x * math.pi / 2)
    a = shade((70, 34, 104), (0.8 + 0.4 * n) * weave)
    out = img(a)
    d = ImageDraw.Draw(out)
    gold, pale = (204, 170, 92), (226, 222, 200)
    for inset, width in ((14, 6), (30, 2), (size // 2 - 150, 2)):
        d.rectangle([inset, inset, size - inset, size - inset], outline=gold, width=width)
    for k in range(0, size - 60, 26):                                   # a border of little diamonds
        for px, py in ((40 + k, 22), (40 + k, size - 22), (22, 40 + k), (size - 22, 40 + k)):
            d.polygon([(px, py - 5), (px + 5, py), (px, py + 5), (px - 5, py)], fill=gold)
    c = size / 2
    for k in range(8):                                                 # moon phases on a circle
        ang = k * math.pi / 4
        px, py = c + math.cos(ang) * 150, c + math.sin(ang) * 150
        d.ellipse([px - 26, py - 26, px + 26, py + 26], fill=pale)
        off = (k - 4) * 13
        if k != 4:
            d.ellipse([px - 26 + off, py - 26, px + 26 + off, py + 26], fill=(70, 34, 104))
        d.ellipse([px - 26, py - 26, px + 26, py + 26], outline=gold, width=2)
    pts = []
    for k in range(16):
        r = 78 if k % 2 == 0 else 30
        pts.append((c + math.cos(k * math.pi / 8 - math.pi / 2) * r, c + math.sin(k * math.pi / 8 - math.pi / 2) * r))
    d.polygon(pts, fill=gold)
    d.ellipse([c - 18, c - 18, c + 18, c + 18], fill=(70, 34, 104), outline=pale, width=3)
    return out


def metal(size=128, tint=(190, 150, 70), seed=81):
    """Brushed metal (brass by default)."""
    n = noise(size, size, 4, 4, seed)
    streak = np.repeat(noise(1, size, 48, 3, seed + 1), size, 0)
    return img(shade(tint, 0.65 + 0.35 * n + 0.3 * (streak - 0.5)))


def blueprint(size=256):
    """The plan on the work table: a helmet in white lines on blue paper."""
    n = noise(size, size, 6, 4, 91)
    out = img(shade((36, 70, 150), 0.85 + 0.3 * n))
    d = ImageDraw.Draw(out)
    line = (214, 228, 255)
    for k in range(0, size, 16):
        d.line([k, 0, k, size], fill=(52, 92, 176))
        d.line([0, k, size, k], fill=(52, 92, 176))
    d.rectangle([8, 8, size - 8, size - 8], outline=line, width=2)
    d.arc([70, 50, 186, 170], 180, 360, fill=line, width=3)             # the dome
    d.line([70, 110, 70, 168], fill=line, width=3)
    d.line([186, 110, 186, 168], fill=line, width=3)
    d.rectangle([60, 168, 196, 184], outline=line, width=3)             # the collar
    d.ellipse([100, 92, 156, 148], outline=line, width=3)               # the glass
    d.line([128, 30, 128, 50], fill=line, width=2)
    d.ellipse([120, 16, 136, 32], outline=line, width=2)
    for yy in (200, 212, 224):
        d.line([24, yy, 150 + (yy % 40), yy], fill=line, width=1)
    d.line([200, 60, 236, 60], fill=line)
    d.line([200, 56, 200, 64], fill=line)
    d.line([236, 56, 236, 64], fill=line)
    return out


def pages(size=256):
    """An open journal: two cream pages of lines, a moon drawn on the right one."""
    n = noise(size, size, 5, 4, 101)
    out = img(shade((222, 208, 170), 0.85 + 0.25 * n))
    d = ImageDraw.Draw(out)
    ink = (60, 44, 70)
    d.line([size // 2, 0, size // 2, size], fill=(120, 100, 80), width=4)
    rng = np.random.default_rng(102)
    for yy in range(26, size - 20, 14):
        d.line([16, yy, size // 2 - 14 - int(rng.integers(0, 40)), yy], fill=ink, width=2)
        if yy > 130:
            d.line([size // 2 + 14, yy, size - 16 - int(rng.integers(0, 40)), yy], fill=ink, width=2)
    d.ellipse([size * 0.62, 30, size * 0.62 + 64, 94], outline=ink, width=3)
    d.ellipse([size * 0.62 + 18, 30, size * 0.62 + 82, 94], fill=(222, 208, 170))
    d.arc([size * 0.62, 30, size * 0.62 + 64, 94], 60, 300, fill=ink, width=3)
    return out


def flame(size=64):
    """A candle flame, see-through around it."""
    y, x = np.mgrid[0:size, 0:size] / (size - 1.0)
    dx, dy = (x - 0.5) * 2, y
    width = 0.42 * np.sin(np.clip(dy, 0, 1) * math.pi) ** 0.8 * (0.35 + 0.65 * dy)
    core = np.clip(1 - np.abs(dx) / np.maximum(width, 1e-3), 0, 1) * (dy > 0.06)
    rgb = ramp(np.clip(core * (0.5 + 0.7 * dy), 0, 1), [(0, (255, 110, 20)), (0.5, (255, 196, 70)), (1, (255, 250, 220))])
    alpha = np.clip(core * 2.2, 0, 1) * 255
    return Image.fromarray(np.dstack([np.clip(rgb, 0, 255), alpha]).astype(np.uint8), "RGBA")


def orb(size=128):
    """The moon orb's glow: teal light with slow swirls."""
    n = noise(size, size, 4, 5, 111)
    return img(ramp(np.clip(n * 1.2, 0, 1), [(0, (20, 120, 130)), (0.5, (80, 220, 210)), (1, (220, 255, 250))]))


def cobweb(size=128):
    """A corner cobweb: threads from the top left corner, see-through between them."""
    out = Image.new("RGBA", (size, size), (0, 0, 0, 0))
    d = ImageDraw.Draw(out)
    thread = (214, 214, 230, 150)
    for k in range(7):
        ang = k * math.pi / 12
        d.line([0, 0, math.cos(ang) * size * 1.1, math.sin(ang) * size * 1.1], fill=thread, width=1)
    for r in range(16, size, 14):
        pts = [(math.cos(k * math.pi / 12) * r * (0.92 if k % 2 else 1.0), math.sin(k * math.pi / 12) * r * (0.92 if k % 2 else 1.0)) for k in range(7)]
        d.line(pts, fill=thread, width=1)
    return out


def door(size=256):
    """The door to the Moon Library, in the manner of the Grand Hall's doors: chunky painted planks in one strong
    colour (indigo), a raised panel that follows the door's crooked outline, a round moon window and a brass plate."""
    planks = np.asarray(wood(size, tint=(74, 66, 150), seed=121, planks=4)).astype(float)
    y, x = np.mgrid[0:size, 0:size]
    planks *= (0.8 + 0.3 * (1 - y / size))[..., None]                   # darker toward the floor
    out = img(planks)
    d = ImageDraw.Draw(out)
    dark, light, brass = (38, 34, 86), (120, 112, 200), (214, 176, 96)
    s = size / 256.0
    panel = [(48, 236), (214, 236), (196, 112), (150, 40), (104, 40), (62, 96)]
    d.line([(px * s, py * s) for px, py in panel + panel[:1]], fill=dark, width=int(7 * s))
    d.line([((px + 3) * s, (py + 3) * s) for px, py in panel + panel[:1]], fill=light, width=int(2 * s))
    cx, cy, r = 128 * s, 104 * s, 36 * s                               # the moon window
    d.ellipse([cx - r - 7 * s, cy - r - 7 * s, cx + r + 7 * s, cy + r + 7 * s], fill=brass)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=(18, 24, 72))
    d.ellipse([cx - r * 0.72, cy - r * 0.78, cx + r * 0.62, cy + r * 0.6], fill=(246, 242, 206))
    d.ellipse([cx - r * 0.3, cy - r * 0.95, cx + r * 0.95, cy + r * 0.35], fill=(18, 24, 72))
    for k in range(4):                                                 # rivets on the window's ring
        ang = k * math.pi / 2 + math.pi / 4
        px, py = cx + math.cos(ang) * (r + 3.5 * s), cy + math.sin(ang) * (r + 3.5 * s)
        d.ellipse([px - 3 * s, py - 3 * s, px + 3 * s, py + 3 * s], fill=(120, 96, 50))
    d.rectangle([84 * s, 176 * s, 172 * s, 206 * s], fill=dark, outline=light)   # a vent of slats, as the green door has
    for k in range(4):
        d.rectangle([(92 + k * 19) * s, 181 * s, (104 + k * 19) * s, 201 * s], fill=(96, 88, 176))
    d.ellipse([196 * s, 150 * s, 216 * s, 170 * s], outline=brass, width=int(4 * s))   # the ring to pull
    return out


def moonglass(size=128):
    """The little window over the door: a pale glowing crescent on night blue."""
    out = Image.new("RGB", (size, size), (20, 24, 70))
    d = ImageDraw.Draw(out)
    d.ellipse([24, 20, 104, 100], fill=(246, 244, 214))
    d.ellipse([46, 12, 126, 92], fill=(20, 24, 70))
    out = out.filter(ImageFilter.GaussianBlur(1.2))
    return out


PICTURES = {
    "mh_stone": stone, "mh_floor": floor, "mh_wood": wood, "mh_books": books, "mh_window": night,
    "mh_ceiling": lambda: night(256, 67, moon=False), "mh_rug": rug, "mh_brass": metal,
    "mh_iron": lambda: metal(128, (70, 70, 88), 83), "mh_blueprint": blueprint, "mh_pages": pages, "mh_flame": flame,
    "mh_orb": orb, "mh_cobweb": cobweb, "mh_door": door, "mh_moonglass": moonglass,
    "mh_wax": lambda: img(shade((232, 222, 190), 0.85 + 0.3 * noise(32, 32, 4, 3, 131))),
    "mh_frame": lambda: wood(128, tint=(84, 52, 36), seed=141, planks=2),
    "mh_velvet": lambda: img(shade((96, 40, 120), 0.7 + 0.6 * noise(64, 64, 8, 4, 133))),
}


def write(out):
    os.makedirs(out, exist_ok=True)
    for name, make in PICTURES.items():
        make().save(os.path.join(out, name + ".png"))
    return sorted(PICTURES)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=os.path.join(HERE, "blender", "textures"))
    a = ap.parse_args()
    print("%d pictures -> %s" % (len(write(a.out)), a.out))


if __name__ == "__main__":
    main()
