"""Midnight Hall: every picture of the mod, drawn from code. No game data is read or written.

    python tools/mods/midnight_hall/art.py --out DIR      (build_mod.py runs this itself)

Needs numpy and Pillow.
"""
import argparse
import os

import numpy as np
from PIL import Image, ImageDraw, ImageFilter


def noise(h, w, cells, octaves, seed):
    """Value noise that tiles in both directions."""
    total, amp, norm = np.zeros((h, w)), 1.0, 0.0
    for o in range(octaves):
        n = cells << o
        g = np.random.default_rng(seed + o).random((n, n))
        y, x = np.arange(h) * n / h, np.arange(w) * n / w
        y0, x0 = y.astype(int), x.astype(int)
        fy, fx = (y - y0)[:, None], (x - x0)[None, :]
        fy, fx = fy * fy * (3 - 2 * fy), fx * fx * (3 - 2 * fx)
        y1, x1 = (y0 + 1) % n, (x0 + 1) % n
        total += amp * ((g[y0][:, x0] * (1 - fx) + g[y0][:, x1] * fx) * (1 - fy) + (g[y1][:, x0] * (1 - fx) + g[y1][:, x1] * fx) * fy)
        norm += amp
        amp *= 0.5
    return total / norm


def ramp(t, stops):
    """Colours along t (0..1) through (position, (r, g, b)) stops."""
    xs = [s[0] for s in stops]
    return np.stack([np.interp(t, xs, [s[1][k] for s in stops]) for k in range(3)], axis=-1)


def image(a):
    return Image.fromarray(np.clip(a, 0, 255).astype(np.uint8), "RGB")


def glow(img, draw, colour, radius):
    """Adds a soft light of `colour` in the shape `draw` paints (a function of an ImageDraw on a grey picture)."""
    mask = Image.new("L", img.size, 0)
    draw(ImageDraw.Draw(mask))
    soft = np.asarray(mask.filter(ImageFilter.GaussianBlur(radius)), float)[..., None] / 255
    return image(np.asarray(img, float) + soft * np.array(colour, float))


def sky(size=512):
    """The night behind the castle's windows: violet cloud with a green underside, stars and full moons. It is seen
    only through narrow windows, so the moon is repeated: some window always has one."""
    cloud = noise(size, size, 4, 5, 11)
    a = ramp(cloud, [(0.2, (14, 8, 34)), (0.45, (38, 22, 76)), (0.62, (62, 52, 120)), (0.8, (110, 200, 160))])
    rng = np.random.default_rng(5)
    for _ in range(420):
        y, x = rng.integers(0, size - 1, 2)
        a[y:y + 2, x:x + 2] += rng.integers(90, 210)
    img = image(a)
    r = size // 14
    for cx, cy in ((0.18, 0.22), (0.68, 0.16), (0.43, 0.57), (0.9, 0.7), (0.2, 0.84)):
        x, y = int(cx * size), int(cy * size)
        img = glow(img, lambda d: d.ellipse((x - r * 2, y - r * 2, x + r * 2, y + r * 2), fill=150), (80, 130, 140), r)
        d = ImageDraw.Draw(img)
        d.ellipse((x - r, y - r, x + r, y + r), fill=(232, 244, 222))
        for dx, dy, s in ((-0.35, -0.2, 0.28), (0.3, 0.25, 0.2), (0.15, -0.45, 0.14)):
            d.ellipse((x + (dx - s) * r, y + (dy - s) * r, x + (dx + s) * r, y + (dy + s) * r), fill=(192, 214, 196))
    return img


def banner(size=512):
    """The library's tapestry: the night shift's own banner, a flask under a crescent."""
    weave = noise(size, size, 64, 2, 71)
    a = ramp(weave, [(0.2, (46, 20, 70)), (0.8, (72, 34, 104))])
    a[:, ::8] *= 0.88
    img = image(a)
    d = ImageDraw.Draw(img)
    s = size / 512.0
    P = lambda pts: [(x * s, y * s) for x, y in pts]
    gold, slime = (190, 166, 92), (118, 226, 132)
    for inset, width in ((14, 12), (36, 4)):
        d.rectangle([inset * s, inset * s, size - inset * s, size - inset * s], outline=gold, width=int(width * s))
    flask = P([(226, 150), (286, 150), (286, 240), (372, 398), (350, 430), (162, 430), (140, 398), (226, 240)])
    img = glow(img, lambda m: m.polygon(flask, fill=200), (30, 110, 60), 22 * s)
    d = ImageDraw.Draw(img)
    d.polygon(P([(188, 310), (324, 310), (372, 398), (350, 430), (162, 430), (140, 398)]), fill=slime)
    d.line(flask + flask[:1], fill=gold, width=int(11 * s), joint="curve")
    d.line(P([(206, 150), (306, 150)]), fill=gold, width=int(16 * s))
    for x, y, r in ((230, 352, 16), (284, 380, 11), (262, 290, 9), (248, 262, 6), (266, 120, 13), (244, 88, 8)):
        d.ellipse([(x - r) * s, (y - r) * s, (x + r) * s, (y + r) * s], fill=(190, 255, 196))
    d.ellipse([368 * s, 66 * s, 448 * s, 146 * s], fill=(226, 232, 200))
    d.ellipse([392 * s, 56 * s, 464 * s, 128 * s], fill=(60, 28, 88))
    for x, y in ((96, 110), (130, 200), (410, 230)):
        d.polygon(P([(x - 42, y - 14), (x - 20, y - 4), (x - 8, y - 18), (x, y - 6), (x + 8, y - 18), (x + 20, y - 4),
                     (x + 42, y - 14), (x + 24, y + 12), (x + 10, y + 4), (x, y + 18), (x - 10, y + 4), (x - 24, y + 12)]), fill=(16, 8, 26))
    return img


def helmet_colour(size=256):
    """The new head's skin: ectoplasm, pale green swirls with violet shadows. No layout: any UVs show it well."""
    a, b = noise(size, size, 4, 4, 81), noise(size, size, 4, 4, 91)
    swirl = 0.5 + 0.5 * np.sin((a * 5 + b * 3) * np.pi)
    return image(ramp(swirl, [(0.0, (54, 30, 104)), (0.35, (40, 104, 112)), (0.7, (96, 206, 150)), (1.0, (214, 255, 218))]))


def helmet_gloss(size=256):
    g = 90 + 150 * noise(size, size, 8, 3, 97)
    return image(np.repeat(g[..., None], 3, axis=2))


def icon(size):
    """The part's icon: a glowing ghost-head, transparent around."""
    big = 512
    body = [(96, 440), (104, 240), (130, 130), (196, 68), (256, 52), (316, 68), (382, 130), (408, 240), (416, 440),
            (372, 396), (326, 456), (294, 402), (256, 462), (218, 402), (186, 456), (140, 396)]
    halo = Image.new("L", (big, big), 0)
    ImageDraw.Draw(halo).polygon(body, fill=220)
    halo = halo.filter(ImageFilter.GaussianBlur(20))
    out = Image.new("RGBA", (big, big), (90, 230, 160, 0))
    out.putalpha(halo)
    skin = helmet_colour(big).point(lambda v: min(255, v + 36)).convert("RGBA")
    mask = Image.new("L", (big, big), 0)
    ImageDraw.Draw(mask).polygon(body, fill=255)
    out.paste(skin, (0, 0), mask)
    d = ImageDraw.Draw(out)
    d.line(body + body[:1], fill=(20, 30, 50, 255), width=12, joint="curve")
    for x in (196, 316):
        d.ellipse((x - 38, 192, x + 38, 286), fill=(16, 12, 36, 255))
        d.ellipse((x - 12, 224, x + 12, 252), fill=(226, 255, 150, 255))
    d.ellipse((228, 316, 284, 392), fill=(16, 12, 36, 255))
    return out.convert("RGBa").resize((size, size), Image.LANCZOS).convert("RGBA")


def stars(d, rng, w, h, n, colour=(226, 236, 255)):
    for _ in range(n):
        x, y, r = rng.integers(0, w), rng.integers(0, h), rng.integers(1, 3)
        d.ellipse((x - r, y - r, x + r, y + r), fill=colour)


def crescent(img, x, y, r, back, halo=(70, 100, 170)):
    img = glow(img, lambda m: m.ellipse((x - r, y - r, x + r, y + r), fill=210), halo, r / 2)
    d = ImageDraw.Draw(img)
    d.ellipse((x - r, y - r, x + r, y + r), fill=(224, 232, 244))
    d.ellipse((x - r * 0.35, y - r * 1.12, x + r * 1.45, y + r * 0.68), fill=back)
    return img


def drapes(w=256, h=512):
    """The Moon Library's curtains: night-blue velvet with a crescent and the Wisp Helm."""
    x = np.linspace(0, 1, w)[None, :]
    fold = 0.5 + 0.35 * np.sin(x * np.pi * 10) + 0.3 * (noise(h, w, 4, 3, 111) - 0.5)
    img = image(ramp(fold, [(0.1, (8, 10, 30)), (0.5, (24, 32, 82)), (0.95, (54, 70, 140))]))
    img = crescent(img, w * 0.5, h * 0.2, w * 0.2, (20, 28, 72))
    helm = icon(128)
    img.paste(helm, (w // 2 - 64, int(h * 0.42)), helm)
    d = ImageDraw.Draw(img)
    stars(d, np.random.default_rng(13), w, h, 60, (190, 204, 240))
    for y in (h - 60, h - 28):
        d.line([(0, y), (w, y)], fill=(160, 176, 206), width=6)
    return img


def blueprint(w=512, h=256):
    """The cloth on the work table: the night shift's plans for a monster, part by part."""
    a = ramp(noise(h, w, 8, 4, 121), [(0.2, (16, 38, 86)), (0.8, (28, 58, 118))])
    a[::16, :] += 22
    a[:, ::16] += 22
    img = image(a)
    d = ImageDraw.Draw(img)
    ink = (208, 230, 255)
    def part(cx, cy, draw):
        draw(cx, cy)
        d.line([(cx - 40, cy + 62), (cx + 40, cy + 62)], fill=ink, width=2)
        for k in range(-40, 41, 10):
            d.line([(cx + k, cy + 58), (cx + k, cy + 66)], fill=ink, width=1)
    def head(x, y):
        d.ellipse((x - 34, y - 46, x + 34, y + 30), outline=ink, width=4)
        for e in (-13, 13):
            d.ellipse((x + e - 8, y - 18, x + e + 8, y - 2), outline=ink, width=3)
        d.line([(x - 16, y + 12), (x - 8, y + 20), (x, y + 12), (x + 8, y + 20), (x + 16, y + 12)], fill=ink, width=3)
        d.line([(x, y - 46), (x, y - 60)], fill=ink, width=3)
        d.ellipse((x - 5, y - 68, x + 5, y - 58), outline=ink, width=2)
    def torso(x, y):
        d.polygon([(x - 40, y - 46), (x + 40, y - 46), (x + 26, y + 40), (x - 26, y + 40)], outline=ink, width=4)
        d.ellipse((x - 14, y - 22, x + 14, y + 6), outline=ink, width=3)
        for k in range(3):
            d.line([(x - 20, y + 16 + k * 8), (x + 20, y + 16 + k * 8)], fill=ink, width=2)
    def arm(x, y):
        d.line([(x - 30, y - 48), (x, y - 6), (x - 6, y + 30)], fill=ink, width=10)
        d.ellipse((x - 12, y - 18, x + 12, y + 6), outline=ink, width=3)
        for k in (-16, 0, 16):
            d.line([(x - 6, y + 30), (x - 6 + k, y + 50)], fill=ink, width=4)
    for cx, f in ((80, head), (206, torso), (336, arm), (448, head)):
        part(cx, 140, f)
    d.rectangle((8, 8, w - 8, h - 8), outline=ink, width=3)
    return img


def carpet(size=256, seed=131):
    a = ramp(noise(size, size, 32, 3, seed), [(0.2, (14, 18, 46)), (0.8, (32, 40, 92))])
    img = image(a)
    d = ImageDraw.Draw(img)
    c = size // 2
    silver = (126, 144, 190)
    for r in (c - 6, c - 22):
        d.polygon([(c, c - r), (c + r, c), (c, c + r), (c - r, c)], outline=silver, width=4)
    d.ellipse((c - 34, c - 34, c + 34, c + 34), fill=(190, 204, 232))
    d.ellipse((c - 20, c - 40, c + 44, c + 24), fill=(22, 28, 68))
    stars(d, np.random.default_rng(seed), size, size, 24, silver)
    return img


def crate(size=256):
    """The floating crates: specimen boxes."""
    a = ramp(noise(size, size, 4, 5, 141), [(0.2, (44, 34, 62)), (0.8, (96, 80, 124))])
    a[::size // 5, :] *= 0.5
    img = image(a)
    d = ImageDraw.Draw(img)
    iron = (44, 48, 70)
    d.rectangle((4, 4, size - 5, size - 5), outline=iron, width=18)
    d.line([(14, 14), (size - 14, size - 14)], fill=iron, width=16)
    c = size // 2
    img = glow(img, lambda m: m.ellipse((c - 44, c - 44, c + 44, c + 44), fill=255), (60, 190, 130), 20)
    d = ImageDraw.Draw(img)
    d.ellipse((c - 36, c - 36, c + 36, c + 36), fill=(190, 255, 206))
    d.ellipse((c - 16, c - 44, c + 48, c + 20), fill=(54, 66, 98))
    return img


# Texture name in the game's data -> picture. All of them apply only while the player is in the Moon Library
# (rooms/moon_library/textures/): the rest of the castle keeps its own pictures.
ROOM_TEXTURES = {
    "make32_Castle_sky": sky,
    "library_drapes_01": drapes,
    "library_tablecloth_01": blueprint,
    "velvet_carpet_red": carpet,
    "velvet_carpet_red_02": lambda: carpet(seed=151),
    "tapestry_01": banner,
    "crate": crate,
}


def write(out):
    """The room's textures into `out`/rooms/moon_library/textures."""
    folder = os.path.join(out, "rooms", "moon_library", "textures")
    os.makedirs(folder, exist_ok=True)
    for name, draw in ROOM_TEXTURES.items():
        draw().save(os.path.join(folder, name + ".png"))


def write_icons(out, key):
    os.makedirs(os.path.join(out, "icons"), exist_ok=True)
    icon(64).save(os.path.join(out, "icons", key + ".png"))
    icon(256).save(os.path.join(out, "icons", key + "_h.png"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", required=True, help="folder to write into")
    a = ap.parse_args()
    write(a.out)
    write_icons(a.out, "p_hd_sha078")
    helmet_colour().save(os.path.join(a.out, "helmet.png"))


if __name__ == "__main__":
    main()
