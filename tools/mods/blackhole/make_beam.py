"""Singularity Beam: the black hole head's first attack, as an effect the port draws.

    python tools/mods/blackhole/make_beam.py <bho_h_01.png> <out_dir>      (build_mod.py runs this itself)

Sibling of make_assets.py: builds the effect's mesh and its 256x256 picture from code. Writes into out_dir (never
committed):
    singularity_beam.json          the mesh (positions, normals, uvs, groups, strips, colours, lit, light, solid)
    singularity_beam.obj           the same, for a look in any viewer
    bho_fx_01.png                  the picture, black background (added to the frame)
When each group shows, how it grows, spins, pulses, where it sits and which groups are particles is data:
blackhole.json, attack_effects[0].groups (README.md, "The mod's data"); build_mod.py writes it as a block of kind 5.

The effect in four acts (frames of blackhole.json's timeline):
  charge   a glow swells in the core, a thin lensing ring contracts around it and sparks spiral into it; the head's
           disc spins up.
  fire     the beam: a black thread with a white-hot rim, an amber fire sheath, a wide violet halo and three fire
           ribbons twisting around it, sparks racing along it; a muzzle flash at the head.
  impact   on the whole opponent: a flash of the screen and a shake, a burst of sparks, a shockwave, a swirling
           vortex and an accretion ring round them, sparks pulled back into it.
  collapse the beam thins and fades, the vortex winds into a point and goes out.

How the port reads it (port_mod_parts.cpp, build_mod.py):
  * model space: +y up, +z the head's front; the core (radius 0.13) at (0, 0.36, 0). The beam runs along +z from the
    core; the port turns +z at the opponent and stretches it to reach them. build_mod.py scales by SCALE (3) into the
    head's units, except groups marked "raw" (made in the units the port gives them: on the opponent 1 is half the
    opponent's size, for particles the template is a unit quad).
  * the "lit" vertices come first and have no colour: the black thread, drawn solid. All others have a brightness:
    the port adds picture x brightness to the frame (1 shows the picture as it is).
  * uvs: v counts from the top of the picture (the GX order); the OBJ writes 1 - v.
  * strips [a0, b0, a1, b1, ...]; the port draws effects with both sides, so winding only matters for a viewer.
  * scroll: turns of the picture per second.
  * a billboard's vertices are offsets in the plane of the screen (x right, y up) around `centre`.
  * a particle group's first strip is the particle (a quad of offsets in the screen's plane): the port copies it.

Texture atlas (bho_fx_01.png), pixels. The columns tile in v over the whole height (they scroll); the sprites
fade to black well inside their cells (they are mipmapped and never scroll):
    x   0- 64  sheath fire    streaky amber tongues with dark gaps (also tiles in u: the tube wraps around it)
    x  64- 96  ribbon fire    amber body, white-gold leading edge
    x  96-104  rim            white-hot streaks
    x 104-112  core           near black, faint ember veins
    x 112-128  halo           soft violet streaks
    x 128-256, y   0-128     swirl   spiral arms, hot inside, violet outside, a dark eye
    x 128-192, y 128-192     glow    white core, gold, orange, a violet skirt
    x 192-256, y 128-192     ring    a thin Einstein ring, brighter on one side
    x 128-192, y 192-256     spark   a hot point with four glints
    x 192-256, y 192-256     shock   a thin ring with a soft trail inside
"""
import json
import math
import os
import sys

import numpy as np
from PIL import Image

import make_assets

DATA_PATH = os.path.join(os.path.dirname(os.path.abspath(__file__)), "blackhole.json")
with open(DATA_PATH, encoding="utf-8") as _f:
    DATA = json.load(_f)                                # the mod's data: part, attacks, timelines, animations

# --------------------------------------------------------------------------
# Tunables
# --------------------------------------------------------------------------
KEY = make_assets.MODEL_KEY + "_fx1"   # the head's model key + "_fx" + the attack slot: p_hd_sha077_fx1
CENTRE = (0.0, 0.36, 0.0)      # black core centre of bho_h_01
Z0, Z1 = 0.04, 1.64            # beam runs along +Z, starts inside the core
SIDES, RINGS = 12, 17          # beam shells
RIBBONS, RIBBON_SEGS = 3, 24
RIBBON_TURNS = 1.6             # helix turns over the beam

TEX = 256
COLS = {"sheath": (0, 64), "ribbon": (64, 96), "rim": (96, 104), "core": (104, 112), "halo": (112, 128)}
SPRITES = {"swirl": (128, 0, 128), "glow": (128, 128, 64), "ring": (192, 128, 64), "spark": (128, 192, 64),
           "shock": (192, 192, 64)}      # x, y, size


def col_u(name, a):
    """0..1 across a column to u, inset by half a texel at each side."""
    x0, x1 = COLS[name]
    return (x0 + 0.5 + a * (x1 - x0 - 1)) / TEX


def sprite_uv(name, a, b):
    """0..1 across a sprite (a right, b down) to (u, v)."""
    x, y, s = SPRITES[name]
    return ((x + 0.5 + a * (s - 1)) / TEX, (y + 0.5 + b * (s - 1)) / TEX)


# --------------------------------------------------------------------------
# Small maths helpers
# --------------------------------------------------------------------------
def smooth(e0, e1, x):
    t = min(max((x - e0) / (e1 - e0), 0.0), 1.0)
    return t * t * (3 - 2 * t)


def ease_out(t):
    return 1 - (1 - t) ** 2


def norm(v):
    v = np.asarray(v, float)
    n = np.linalg.norm(v)
    return v / n if n > 1e-9 else v


def lerp(a, b, t):
    return a + (b - a) * t


def axis_point(t):
    """The beam's centre line: a slight wobble, pinned to the core at t = 0."""
    z = lerp(Z0, Z1, t)
    dx = 0.010 * math.sin(2 * math.pi * 1.5 * t + 0.4) * t
    dy = 0.008 * math.sin(2 * math.pi * 1.1 * t + 1.3) * t
    return np.array([CENTRE[0] + dx, CENTRE[1] + dy, z])


def profile(t):
    """The beam's radius along it (1 at its widest): pinched at the core, full a little way out, a flare at the end."""
    return (0.35 + 0.65 * ease_out(min(t / 0.25, 1.0))) * (1 + 0.35 * smooth(0.82, 1.0, t))


def ring_dir(theta):
    return np.array([-math.sin(theta), math.cos(theta), 0.0])


# --------------------------------------------------------------------------
# Mesh builder in the part format
# --------------------------------------------------------------------------
class Part:
    def __init__(self):
        self.P, self.N, self.UV, self.C = [], [], [], []
        self.groups, self.strips = {}, {}

    def vert(self, p, n, uv, c):
        self.P.append([float(x) for x in p])
        self.N.append([float(x) for x in norm(n)])
        self.UV.append([float(uv[0]), float(uv[1])])
        self.C.append(None if c is None else round(float(c), 3))
        return len(self.P) - 1

    def grid(self, name, rows):
        """rows: equal-length vertex index lists; triangles (a, b, b+1), (a, b+1, a+1), strips [a0, b0, a1, b1, ...]."""
        tris = self.groups.setdefault(name, [])
        strips = self.strips.setdefault(name, [])
        for ra, rb in zip(rows, rows[1:]):
            for j in range(len(ra) - 1):
                a, b, a1, b1 = ra[j], rb[j], ra[j + 1], rb[j + 1]
                tris += [[a, b, b1], [a, b1, a1]]
            strips.append(sum(([ra[j], rb[j]] for j in range(len(ra))), []))

    def quad(self, name, centre, r, sprite, c):
        """A square of half-size r in the plane x, y around `centre` (offsets for a billboard), showing `sprite`."""
        rows = []
        for b in (0, 1):
            row = []
            for a in (0, 1):
                p = np.array(centre, float) + np.array([(2 * a - 1) * r, (1 - 2 * b) * r, 0.0])
                row.append(self.vert(p, (0, 0, 1), sprite_uv(sprite, a, b), c))
            rows.append(row)
        self.grid(name, rows)


def tube(m, name, radius, column, inten, v_rep, twist, sides=SIDES, rings=RINGS):
    """A shell around the beam: radius(t) and brightness(t); v along it (v_rep periods), sheared by `twist` turns."""
    rows = []
    for i in range(rings):
        t = i / (rings - 1)
        c = axis_point(t)
        r = radius(t)
        row = []
        for j in range(sides + 1):
            a = j / sides
            d = ring_dir(2 * math.pi * a)
            row.append(m.vert(c + d * r, d, (col_u(column, a), v_rep * t + twist * a), None if inten is None else inten(t)))
        rows.append(row)
    m.grid(name, rows)


def build():
    m = Part()

    # ---- the black thread: solid, so it comes first
    tube(m, "beam_dark", lambda t: 0.02 * profile(t) * (1 - smooth(0.9, 1.0, t)), "core", None, 1.5, 0.0, sides=8, rings=9)
    lit = len(m.P)

    # ---- the beam's light, inside out
    tube(m, "beam_rim", lambda t: 0.030 * profile(t), "rim",
         lambda t: 0.65 * smooth(0.0, 0.06, t) * (1 - 0.3 * smooth(0.85, 1.0, t)), 3.0, 0.0)
    tube(m, "beam_sheath", lambda t: 0.062 * profile(t) * (1 + 0.06 * math.sin(2 * math.pi * 3 * t)), "sheath",
         lambda t: 0.55 * smooth(0.0, 0.1, t) * (1 - 0.35 * smooth(0.8, 1.0, t)), 2.0, 1.0)
    tube(m, "beam_halo", lambda t: 0.15 * profile(t), "halo",
         lambda t: 0.3 * smooth(0.0, 0.15, t) * (1 - 0.3 * smooth(0.85, 1.0, t)), 1.0, -1.0)

    # ---- fire ribbons, peeled off the disc and twisted round the beam
    for k in range(RIBBONS):
        phi0 = 2 * math.pi * k / RIBBONS + 0.3
        pts = []
        for i in range(RIBBON_SEGS + 1):
            t = i / RIBBON_SEGS
            c = axis_point(t)
            c[2] = lerp(0.0, Z1 - 0.04, t)
            R = lerp(0.2, 0.085 * profile(t), smooth(0.0, 0.28, t))
            pts.append((t, c, R, phi0 + 2 * math.pi * RIBBON_TURNS * t))
        rows = [[], []]
        for i, (t, c, R, phi) in enumerate(pts):
            p = c + ring_dir(phi) * R
            pa = (lambda q: q[1] + ring_dir(q[3]) * q[2])(pts[max(i - 1, 0)])
            pb = (lambda q: q[1] + ring_dir(q[3]) * q[2])(pts[min(i + 1, RIBBON_SEGS)])
            T = norm(pb - pa)
            er = ring_dir(phi)
            w0 = norm(np.cross(T, er))
            th = 0.6 * math.sin(2 * math.pi * 0.8 * t + 1.7 * k)
            W = w0 * math.cos(th) + np.cross(T, w0) * math.sin(th)
            N = norm(np.cross(W, T))
            width = 0.03 + 0.05 * ease_out(t)
            inten = 0.9 * smooth(0.0, 0.15, t) * (1 - 0.6 * smooth(0.75, 1.0, t))
            for s, side in enumerate((-0.5, 0.5)):
                rows[s].append(m.vert(p + W * width * side, N, (col_u("ribbon", s), 1.6 * t + k / RIBBONS), inten))
        m.grid("ribbons", [rows[0], rows[1]])

    # ---- sprites at the core (billboards around the core's centre: offsets)
    m.quad("charge_glow", (0, 0, 0), 0.30, "glow", 1.0)
    m.quad("lens_ring", (0, 0, 0), 0.34, "ring", 1.0)
    m.quad("muzzle", (0, 0, 0), 0.26, "glow", 1.0)

    # ---- on the opponent ("raw": one unit is half the opponent's size)
    m.quad("vortex", (0, 0, 0), 1.05, "swirl", 1.0)
    m.quad("shock", (0, 0, 0), 1.0, "shock", 1.0)
    m.quad("impact_flash", (0, 0, 0), 0.9, "glow", 1.0)
    m.quad("collapse", (0, 0, 0), 0.8, "glow", 1.0)
    rows = []                                           # the accretion ring: flat round them, in the beam's x-z plane
    for ri, (r, inten) in enumerate(((0.78, 0.0), (0.95, 0.9), (1.12, 0.6), (1.35, 0.0))):
        row = []
        for j in range(41):
            a = j / 40
            th = 2 * math.pi * a
            row.append(m.vert((r * math.cos(th), 0.0, r * math.sin(th)), (0, 1, 0), (col_u("sheath", a * 0.999), 0.25 * ri + a),
                              inten * (0.75 + 0.25 * math.cos(th - 0.6))))
        rows.append(row)
    m.grid("accretion", rows)

    # ---- particles: a unit quad each ("raw"), the port places the copies
    for name in ("infall", "beam_sparks", "burst", "suck"):
        m.quad(name, (0, 0, 0), 1.0, "spark", 1.0)

    fix_winding(m)
    raw = ["vortex", "shock", "impact_flash", "collapse", "accretion", "infall", "beam_sparks", "burst", "suck"]
    core = list(CENTRE)

    def light(g, scroll=(0.0, 0.0), billboard=False):
        return {"groups": [g], "billboard": billboard, "centre": core, "axis": [0.0, 0.0, 0.0], "scroll": list(scroll),
                "raw": g in raw}

    part = {
        "key": KEY,
        "positions": [[round(x, 5) for x in p] for p in m.P],
        "normals": [[round(x, 4) for x in n] for n in m.N],
        "uvs": [[round(x, 5) for x in uv] for uv in m.UV],
        "groups": m.groups,
        "strips": m.strips,
        "colours": m.C,
        "lit": lit,
        "winding": "ccw-outside",
        "light": [light("beam_halo", (0.0, -0.6)), light("beam_sheath", (0.0, -1.3)), light("ribbons", (0.0, -0.5)),
                  light("beam_rim", (0.0, -2.2)), light("accretion", (-0.35, 0.0)),
                  light("charge_glow", billboard=True), light("lens_ring", billboard=True), light("muzzle", billboard=True),
                  light("vortex", billboard=True), light("shock", billboard=True), light("impact_flash", billboard=True),
                  light("collapse", billboard=True),
                  light("infall"), light("beam_sparks"), light("burst"), light("suck")],
        "solid": [{"groups": ["beam_dark"], "scroll": [0.0, -0.1]}],
        "centre": core,
        "length": Z1 - Z0,
        "tip": Z1,
    }
    return part


def fix_winding(m):
    """ccw-outside: every triangle's face normal agrees with its vertex normals; flips a whole group when reversed."""
    P, N = np.array(m.P), np.array(m.N)
    for g, tris in m.groups.items():
        score = 0.0
        for a, b, c in tris:
            score += np.dot(np.cross(P[b] - P[a], P[c] - P[a]), N[a] + N[b] + N[c])
        if score < 0:
            m.groups[g] = [[a, c, b] for a, b, c in tris]
            m.strips[g] = [sum(([s[i + 1], s[i]] for i in range(0, len(s), 2)), []) for s in m.strips[g]]


# --------------------------------------------------------------------------
# Textures
# --------------------------------------------------------------------------
HOT = np.array([[0, 0, 0], [62, 14, 4], [176, 58, 10], [250, 132, 28], [255, 196, 96], [255, 242, 212], [255, 255, 255]], float)
VIOLET = np.array([[0, 0, 0], [22, 10, 58], [62, 38, 150], [120, 100, 240], [200, 190, 255]], float)


def ramp(table, i):
    i = np.clip(i, 0, 1) * (len(table) - 1)
    lo = np.floor(i).astype(int)
    hi = np.minimum(lo + 1, len(table) - 1)
    f = (i - lo)[..., None]
    return table[lo] * (1 - f) + table[hi] * f


def gaussian_filter(img, sigma):
    """Gaussian blur that wraps around both edges (numpy only, through the FFT)."""
    sy, sx = (sigma, sigma) if np.isscalar(sigma) else sigma
    h, w = img.shape
    fy, fx = np.fft.fftfreq(h)[:, None], np.fft.fftfreq(w)[None, :]
    k = np.exp(-2 * np.pi ** 2 * ((sy * fy) ** 2 + (sx * fx) ** 2))
    return np.real(np.fft.ifft2(np.fft.fft2(img) * k))


def map_coordinates(img, y, x):
    """Bilinear lookup at (y, x) that wraps around both edges."""
    h, w = img.shape
    y0, x0 = np.floor(y).astype(int), np.floor(x).astype(int)
    fy, fx = y - y0, x - x0
    a, b = img[y0 % h, x0 % w], img[y0 % h, (x0 + 1) % w]
    c, d = img[(y0 + 1) % h, x0 % w], img[(y0 + 1) % h, (x0 + 1) % w]
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def pnoise(rng, h, w, octaves):
    """Periodic (wrap-around) fBm, 0..1."""
    out = np.zeros((h, w))
    for (sy, sx), wt in octaves:
        n = gaussian_filter(rng.standard_normal((h, w)), (sy, sx))
        out += wt * n / (n.std() + 1e-9)
    out -= out.min()
    return out / out.max()


def warp(rng, img, amount, sigma):
    h, w = img.shape
    dy = (pnoise(rng, h, w, [((sigma, sigma), 1)]) - 0.5) * amount
    dx = (pnoise(rng, h, w, [((sigma, sigma), 1)]) - 0.5) * amount
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    return map_coordinates(img, yy + dy, xx + dx)


def polar(size):
    """Radius (0 at the middle, 1 at the cell's edge) and angle of each pixel of a size x size cell."""
    c = (np.arange(size) + 0.5) / size * 2 - 1
    x, y = np.meshgrid(c, -c)
    return np.hypot(x, y), np.arctan2(y, x)


def window(r, edge=0.92):
    """1 inside, down to 0 well before the cell's edge (the mip levels stay clean)."""
    return 1 - np.clip((r - edge * 0.8) / (edge * 0.2), 0, 1)


def make_textures(out_dir, seed=77):
    rng = np.random.default_rng(seed)
    rgb = np.zeros((TEX, TEX, 3))

    def column(name, img):
        x0, x1 = COLS[name]
        rgb[:, x0:x1] = img

    # sheath: streaky tongues with dark gaps
    w = COLS["sheath"][1] - COLS["sheath"][0]
    n = warp(rng, pnoise(rng, TEX, w, [((22, 6), 1.0), ((10, 3), 0.55), ((4, 1.5), 0.3)]), 12, 9)
    s = np.clip((n - 0.3) / 0.5, 0, 1) ** 1.1
    column("sheath", ramp(HOT, gaussian_filter(s, 1.0) * 0.92))

    # ribbon: amber body, white-gold leading edge, black at both sides
    w = COLS["ribbon"][1] - COLS["ribbon"][0]
    u = (np.arange(w) + 0.5) / w
    body = np.sin(np.pi * u) ** 0.9
    edge = np.exp(-((u - 0.78) / 0.1) ** 2)
    n1, n2 = pnoise(rng, TEX, w, [((14, 5), 1.0), ((6, 2), 0.4)]), pnoise(rng, TEX, w, [((9, 3), 1.0)])
    gaps = np.clip((pnoise(rng, TEX, w, [((20, 40), 1.0)]) - 0.2) / 0.4, 0, 1)
    r = (body * (0.3 + 0.45 * n1) + edge * (0.5 + 0.5 * n2)) * (0.6 + 0.4 * gaps)
    r *= np.clip(np.sin(np.pi * u) * 3, 0, 1)
    column("ribbon", ramp(HOT, np.clip(gaussian_filter(r, (1.0, 0.5)), 0, 1)))

    # rim: white-hot, long streaks
    w = COLS["rim"][1] - COLS["rim"][0]
    n = pnoise(rng, TEX, w, [((30, 2), 1.0), ((8, 1), 0.5)])
    column("rim", ramp(HOT, 0.5 + 0.32 * n))

    # core: near black with faint ember veins
    w = COLS["core"][1] - COLS["core"][0]
    n = pnoise(rng, TEX, w, [((16, 3), 1.0)])
    column("core", ramp(HOT, 0.25 * np.clip(1 - np.abs(n - 0.5) * 8, 0, 1) ** 2))

    # halo: soft violet streaks
    w = COLS["halo"][1] - COLS["halo"][0]
    n = pnoise(rng, TEX, w, [((26, 4), 1.0), ((10, 2), 0.4)])
    column("halo", ramp(VIOLET, 0.2 + 0.3 * n) * 0.6 + ramp(HOT, 0.25 + 0.2 * n) * 0.5)

    def sprite(name, img):
        x, y, s = SPRITES[name]
        rgb[y:y + s, x:x + s] = img

    # glow: white core, gold, orange, a violet skirt
    r, a = polar(64)
    hot = np.exp(-(r / 0.16) ** 2) + 0.55 * np.exp(-(r / 0.38) ** 2)
    skirt = 0.6 * np.exp(-(r / 0.62) ** 2)
    sprite("glow", np.clip((ramp(HOT, np.clip(hot, 0, 1)) + ramp(VIOLET, skirt) * 0.3) * window(r)[..., None], 0, 255))

    # ring: a thin Einstein ring, brighter on one side, a faint glow inside it
    r, a = polar(64)
    band = np.exp(-((r - 0.62) / 0.035) ** 2)
    side = 0.55 + 0.45 * np.cos(a - 0.8)
    inner = 0.18 * np.exp(-((r - 0.5) / 0.12) ** 2)
    sprite("ring", ramp(HOT, np.clip(band * side * 0.95 + inner, 0, 1)) * window(r)[..., None])

    # swirl: spiral arms winding into a dark eye
    r, a = polar(128)
    rr = np.maximum(r, 1e-3)
    n = pnoise(rng, 128, 128, [((6, 6), 1.0), ((2.5, 2.5), 0.4)])
    arms = 0.5 + 0.5 * np.cos(3 * (a + 2.6 * np.log(rr)) + 3.0 * (n - 0.5))
    radial = np.exp(-((r - 0.42) / 0.28) ** 2) * np.clip((r - 0.08) / 0.12, 0, 1)
    i = arms ** 1.6 * radial
    hotness = np.clip(1.15 - r * 1.3, 0, 1)
    col = ramp(HOT, np.clip(i * (0.55 + 0.45 * hotness), 0, 1)) + ramp(VIOLET, np.clip(i * (1 - hotness), 0, 1)) * 0.35
    sprite("swirl", np.clip(col * window(r, 0.95)[..., None], 0, 255))

    # spark: a hot point with four glints
    r, a = polar(64)
    pt = np.exp(-(r / 0.09) ** 2) + 0.35 * np.exp(-(r / 0.25) ** 2)
    glint = 0.5 * np.exp(-(r / 0.55) ** 2) * (np.abs(np.cos(2 * a)) ** 40)
    sprite("spark", ramp(HOT, np.clip(pt + glint, 0, 1)) * window(r)[..., None])

    # shock: a thin ring with a soft trail inside
    r, a = polar(64)
    band = np.exp(-((r - 0.72) / 0.04) ** 2) + 0.35 * np.exp(-((r - 0.6) / 0.12) ** 2) * (r < 0.72)
    shock = ramp(HOT, np.clip(band * 0.85, 0, 1)) * 0.6 + ramp(VIOLET, np.clip(band, 0, 1)) * 0.6
    sprite("shock", np.clip(shock * window(r)[..., None], 0, 255))

    os.makedirs(out_dir, exist_ok=True)
    Image.fromarray(rgb.round().clip(0, 255).astype(np.uint8), "RGB").save(os.path.join(out_dir, "bho_fx_01.png"))


# --------------------------------------------------------------------------
# Writers
# --------------------------------------------------------------------------
def write_obj(part, path):
    """make_assets.py's writer (vt as 1 - v)."""
    m = type("Mesh", (), {})()
    m.pos, m.uv, m.nrm, m.groups = part["positions"], part["uvs"], part["normals"], part["groups"]
    make_assets.write_obj(m, path)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    write(sys.argv[1], sys.argv[2])


def write(head_png, out_dir):
    """Picture and mesh into out_dir (`head_png` is not read any more: the effect has palettes of its own)."""
    os.makedirs(out_dir, exist_ok=True)
    make_textures(out_dir)
    part = build()
    with open(os.path.join(out_dir, "singularity_beam.json"), "w") as f:
        json.dump(part, f)
    write_obj(part, os.path.join(out_dir, "singularity_beam.obj"))
    tris = sum(len(t) for t in part["groups"].values())
    print("verts %d (lit %d), tris %d" % (len(part["positions"]), part["lit"], tris))


if __name__ == "__main__":
    main()
