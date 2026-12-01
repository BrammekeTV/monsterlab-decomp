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


def write_icons(out, key):
    os.makedirs(os.path.join(out, "icons"), exist_ok=True)
    icon(64).save(os.path.join(out, "icons", key + ".png"))
    icon(256).save(os.path.join(out, "icons", key + "_h.png"))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", required=True, help="folder to write into")
    a = ap.parse_args()
    write_icons(a.out, "p_hd_sha078")
    helmet_colour().save(os.path.join(a.out, "helmet.png"))


if __name__ == "__main__":
    main()
