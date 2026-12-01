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


def portrait_back(w, h, seed):
    t = noise(h, w, 4, 4, seed)
    return image(ramp(t, [(0.2, (10, 12, 20)), (0.8, (38, 34, 62))]))


def painting_ghost(w=128, h=256):
    img = portrait_back(w, h, 21)
    body = [(30, 215), (34, 120), (42, 70), (64, 52), (86, 70), (94, 120), (98, 215), (86, 196), (74, 222), (64, 198), (52, 222), (42, 196)]
    img = glow(img, lambda d: d.polygon(body, fill=255), (50, 150, 110), 9)
    d = ImageDraw.Draw(img)
    d.polygon(body, fill=(178, 232, 208))
    for x in (50, 78):
        d.ellipse((x - 8, 92, x + 8, 116), fill=(20, 24, 40))
    d.ellipse((54, 130, 74, 162), fill=(20, 24, 40))
    return img


def painting_jar(w=128, h=256):
    """A specimen jar with something that looks back."""
    img = portrait_back(w, h, 33)
    img = glow(img, lambda d: d.ellipse((20, 60, 108, 220), fill=220), (40, 140, 60), 14)
    d = ImageDraw.Draw(img)
    d.rounded_rectangle((28, 62, 100, 214), 22, fill=(52, 118, 84), outline=(190, 225, 200), width=3)
    d.rectangle((38, 42, 90, 66), fill=(106, 84, 62), outline=(168, 140, 100), width=2)
    d.ellipse((42, 104, 86, 150), fill=(232, 230, 210))
    d.ellipse((54, 116, 74, 140), fill=(170, 60, 190))
    d.ellipse((60, 122, 68, 136), fill=(14, 8, 20))
    for x in (50, 64, 78):
        d.line([(x, 150), (x - 6, 170), (x + 4, 186), (x - 2, 200)], fill=(168, 210, 170), width=4)
    d.line([(36, 80), (36, 196)], fill=(150, 205, 175), width=3)
    return img


def painting_moon(w=128, h=256):
    """The castle's tower against the moon."""
    img = portrait_back(w, h, 47)
    img = glow(img, lambda d: d.ellipse((26, 36, 102, 112), fill=255), (80, 110, 130), 12)
    d = ImageDraw.Draw(img)
    d.ellipse((32, 42, 96, 106), fill=(226, 240, 214))
    d.polygon([(40, 256), (48, 130), (36, 130), (64, 78), (92, 130), (80, 130), (88, 256)], fill=(8, 6, 16))
    d.polygon([(0, 256), (0, 196), (44, 214), (84, 206), (128, 182), (128, 256)], fill=(6, 5, 12))
    for x, y in ((58, 150), (70, 150), (64, 190)):
        d.rectangle((x - 3, y - 6, x + 3, y + 6), fill=(150, 255, 160))
    for x, y in ((20, 60), (104, 30), (108, 96)):
        d.line([(x - 9, y - 3), (x - 4, y + 2), (x, y - 1), (x + 4, y + 2), (x + 9, y - 3)], fill=(8, 6, 16), width=3)
    return img


def banner(size=512):
    """The hall's tapestry: the night shift's own banner, a flask under a crescent."""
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


# Texture name in the game's data -> picture: the mod's textures/ folder holds one PNG per name.
TEXTURES = {
    "make32_Castle_sky": sky,
    "painting_01": painting_ghost,
    "painting_02": painting_jar,
    "painting_03": painting_moon,
    "tapestry_01": banner,
}


def write(out):
    """The mod's textures and icons into `out`/textures and `out`/icons (the part's model key names the icons)."""
    os.makedirs(os.path.join(out, "textures"), exist_ok=True)
    for name, draw in TEXTURES.items():
        draw().save(os.path.join(out, "textures", name + ".png"))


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
