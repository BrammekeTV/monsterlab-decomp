"""Singularity Beam: the black hole head's first attack, as an effect the port draws (the user's design).

    python tools/mods/blackhole/make_beam.py <bho_h_01.png> <out_dir>      (build_mod.py runs this itself)

Sibling of make_assets.py: builds the beam from code, in the same format as model/blackhole.json, and its picture.
The head's colour sheet (made by make_assets.py) is only read for its palette. Writes into out_dir (never committed):
    singularity_beam.json          the mesh (positions, normals, uvs, groups, strips, colours, lit, light, solid)
    singularity_beam.obj           the same, for a look in any viewer
    bho_fx_01.png                  256x256 picture, black background (added to the frame)
    singularity_beam_attack.json   wind-up / fire / recover timing (build_mod.py writes it into the .part)

As make_assets.py and the port read them (checked against make_assets.py, build_mod.py and port_mod_parts.cpp):
  * model space: +y up, +z the head's front; the core (radius 0.13) at (0, 0.36, 0). The beam runs along +z from
    the core; the port turns +z towards the opponent and stretches it to reach them (d / 1.6), so it hits whatever
    the head's animation does.
  * the "lit" vertices come first, `lit` is their count and their colour is null; here that is the dark core, which
    the port draws solid (unlit: the effect has no material of the template). All others have a brightness: the
    port draws picture x brightness added to the frame (x1: 1 shows the picture as it is; the head's own lie
    between 0 and 0.51). The values below were tuned for a x2 preview, so they are doubled (BRIGHT).
  * uvs: v counts from the top of the picture (the GX order); the OBJ writes 1 - v.
  * strips [a0, b0, a1, b1, ...]: the first triangle (a0, b0, a1) is wound as the triangle list, as make_assets.py's.
    The port draws effects with both sides, so the winding only matters for a viewer.
  * scroll: turns of the picture per second (the port moves the uvs by scroll x seconds).
  * a billboard's vertices are offsets in the plane of the screen (x right, y up, z towards the eye) around
    `centre`, as the head's disc and halo; the impact's centre is the beam's end, which the port puts on the opponent.
  * `light` groups are always drawn added to the frame, so the dark core is in `solid` (with its own scroll), not
    in `light`: added, black would be nothing.

Texture atlas (bho_fx_01.png). Every column tiles seamlessly in v over the
FULL texture height, so v-scroll can never walk into a neighbouring region:
    u 0.000-0.500  sheath fire   (also tiles in u: the tube wraps around it)
    u 0.500-0.750  ribbon fire   (cool edge -> hot white-gold edge)
    u 0.750-0.875  dark core     (near black with faint ember veins)
    u 0.875-1.000  glow band     (one soft hot band per period: shockwave)
"""
import json
import math
import os
import sys

import numpy as np
from PIL import Image

import make_assets

# --------------------------------------------------------------------------
# Tunables
# --------------------------------------------------------------------------
KEY = make_assets.MODEL_KEY + "_fx1"   # the head's model key + "_fx" + the attack slot: p_hd_sha077_fx1
CENTRE = (0.0, 0.36, 0.0)      # black core centre of bho_h_01
Z0, Z1 = 0.04, 1.64            # beam runs along +Z, starts inside the core
SHEATH_SIDES, SHEATH_RINGS = 10, 13
CORE_SIDES, CORE_RINGS = 8, 9
RIBBONS, RIBBON_SEGS = 3, 18
RIBBON_TURNS = 1.3             # helix turns over the beam, opposite the sheath
IMPACT_SIDES = 16

SCROLL_SHEATH = [0.0, -1.0]    # fast
SCROLL_RIBBON = [0.0, -0.35]   # slower, geometry twists the other way
SCROLL_CORE = [0.0, -0.08]     # slow crawl
SCROLL_VORTEX = [0.0, -0.6]    # fire sucked inward at the impact
SCROLL_SHOCK = [0.0, -0.8]     # shockwave band travelling outward
BRIGHT = 2.0                   # brightness scale: tuned for a x2 preview, the port shows picture x brightness

TEX = 256
COLS = {  # atlas columns, in pixels [x0, x1)
    "sheath": (0, 128),
    "ribbon": (128, 192),
    "core": (192, 224),
    "glow": (224, 256),
}


def col_u(name, a):
    """Map 0..1 across a column to u, inset by half a texel at each side."""
    x0, x1 = COLS[name]
    return (x0 + 0.5 + a * (x1 - x0 - 1)) / TEX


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


# Beam profile shared by every layer --------------------------------------
def axis_point(t):
    """Wobbling centre line; pinned to the core at t=0."""
    z = lerp(Z0, Z1, t)
    dx = 0.013 * math.sin(2 * math.pi * 1.5 * t + 0.4) * t
    dy = 0.010 * math.sin(2 * math.pi * 1.1 * t + 1.3) * t
    return np.array([CENTRE[0] + dx, CENTRE[1] + dy, z])


def sheath_radius(t):
    r = 0.032 + 0.072 * ease_out(t)               # narrow at core, widens
    return r * (1 + 0.08 * math.sin(2 * math.pi * 2.5 * t + 0.7))  # wobble


def ring_dir(theta):
    # angle measured from +Y towards -X: with rows running along +Z this
    # makes (a, b, b+1) triangles ccw seen from outside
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
        self.C.append(None if c is None else round(c * BRIGHT, 3))
        return len(self.P) - 1

    def grid(self, name, rows):
        """rows: list of equal-length vertex index lists. Adds triangles
        (a, b, b+1), (a, b+1, a+1) and strips [a0, b0, a1, b1, ...]."""
        tris = self.groups.setdefault(name, [])
        strips = self.strips.setdefault(name, [])
        for ra, rb in zip(rows, rows[1:]):
            s = []
            for j in range(len(ra) - 1):
                a, b, a1, b1 = ra[j], rb[j], ra[j + 1], rb[j + 1]
                tris += [[a, b, b1], [a, b1, a1]]
            for j in range(len(ra)):
                s += [ra[j], rb[j]]
            strips.append(s)


def build():
    m = Part()

    # 1) dark core channel: LIT (opaque black), so it comes first ----------
    rows = []
    for i in range(CORE_RINGS):
        t = i / (CORE_RINGS - 1)
        c = axis_point(t)
        r = 0.46 * sheath_radius(t) * (1 - smooth(0.86, 1.0, t))  # closes at tip
        row = []
        for j in range(CORE_SIDES + 1):
            a = j / CORE_SIDES
            d = ring_dir(2 * math.pi * a)
            row.append(m.vert(c + d * r, d, (col_u("core", a), 1.5 * t), None))
        rows.append(row)
    m.grid("beamcore", rows)
    lit = len(m.P)

    # 2) outer fire sheath --------------------------------------------------
    rows = []
    for i in range(SHEATH_RINGS):
        t = i / (SHEATH_RINGS - 1)
        c = axis_point(t)
        r = sheath_radius(t)
        dr = (sheath_radius(min(t + 0.01, 1)) - sheath_radius(max(t - 0.01, 0))) / (
            0.02 * (Z1 - Z0))
        inten = 0.3 * smooth(0.0, 0.12, t) * (1 - 0.45 * smooth(0.72, 1.0, t))
        row = []
        for j in range(SHEATH_SIDES + 1):
            a = j / SHEATH_SIDES
            d = ring_dir(2 * math.pi * a)
            n = d - np.array([0, 0, dr])            # tilt for the taper
            # v sheared by exactly one texture period around the tube, so the
            # seam still matches and the flames spiral (one way)
            uv = (col_u("sheath", a), 2.0 * t + a)
            row.append(m.vert(c + d * r, n, uv, round(inten, 3)))
        rows.append(row)
    m.grid("sheath", rows)

    # 3) twisted fire ribbons, peeled off the disc --------------------------
    for k in range(RIBBONS):
        phi0 = 2 * math.pi * k / RIBBONS + 0.3
        rows = [[], []]
        pts = []
        for i in range(RIBBON_SEGS + 1):
            t = i / RIBBON_SEGS
            c = axis_point(t)
            c[2] = lerp(0.0, Z1 - 0.06, t)        # start in the disc plane
            hug = sheath_radius(t) * 1.14 + 0.006
            R = lerp(0.19, hug, smooth(0.0, 0.3, t))  # disc inner r -> beam
            phi = phi0 + 2 * math.pi * RIBBON_TURNS * t  # twists the other way
            pts.append((t, c, R, phi))

        def pos(t, c, R, phi):
            return c + ring_dir(phi) * R

        for i, (t, c, R, phi) in enumerate(pts):
            p = pos(t, c, R, phi)
            pa = pos(*pts[max(i - 1, 0)])
            pb = pos(*pts[min(i + 1, RIBBON_SEGS)])
            T = norm(pb - pa)
            er = ring_dir(phi)
            w0 = norm(np.cross(T, er))           # across the ribbon, on surface
            th = 0.65 * math.sin(2 * math.pi * 0.8 * t + 1.7 * k)  # self-twist
            W = w0 * math.cos(th) + np.cross(T, w0) * math.sin(th)
            N = norm(np.cross(W, T))
            if np.dot(N, er) < 0:
                N = -N
            width = 0.022 + 0.05 * ease_out(t)
            inten = 0.42 * smooth(0.0, 0.18, t) * (1 - 0.7 * smooth(0.7, 1.0, t))
            v = 1.6 * t + k / RIBBONS
            for s, side in enumerate((-0.5, 0.5)):
                rows[s].append(m.vert(p + W * width * side, N,
                                      (col_u("ribbon", s), v), round(inten, 3)))
        # rows are the two long edges; transpose into ring pairs along t so the
        # grid helper keeps (a, b, b+1) ordering; then check facing below
        m.grid("ribbons", [rows[0], rows[1]])

    # 4) impact: implosion vortex + shockwave (billboards, XY plane, +Z) -----
    def annulus(name, radii, vs, intens, column, spiral):
        rows = []
        for r, v, inten in zip(radii, vs, intens):
            row = []
            for j in range(IMPACT_SIDES + 1):
                a = j / IMPACT_SIDES
                d = ring_dir(2 * math.pi * a)
                # glow is constant across u: pin u to the column centre so
                # mip levels never bleed the neighbouring column into the seam
                ua = col_u(column, a) if spiral else col_u(column, 0.5)
                uv = (ua, v + (a if spiral else 0.0))
                row.append(m.vert(d * r, (0, 0, 1), uv, inten))
            rows.append(row)
        m.grid(name, rows)

    # outer -> inner, v grows inward so negative scroll pulls fire inward
    annulus("vortex", [0.27, 0.17, 0.09, 0.035], [0.0, 0.4, 0.75, 1.0],
            [0.0, 0.25, 0.4, 0.15], "sheath", spiral=True)
    # inner -> outer, v grows outward so the glow band travels outward
    annulus("shock", [0.05, 0.18, 0.31, 0.44], [0.0, 0.33, 0.67, 1.0],
            [0.4, 0.3, 0.15, 0.0], "glow", spiral=False)

    fix_winding(m)
    impact_centre = [CENTRE[0], CENTRE[1], round(Z1, 3)]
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
        "light": [
            {"groups": ["sheath"], "billboard": False, "scroll": SCROLL_SHEATH},
            {"groups": ["ribbons"], "billboard": False, "scroll": SCROLL_RIBBON},
            {"groups": ["vortex"], "billboard": True, "centre": impact_centre,
             "axis": [0.0, 0.0, 0.0], "scroll": SCROLL_VORTEX},
            {"groups": ["shock"], "billboard": True, "centre": impact_centre,
             "axis": [0.0, 0.0, 0.0], "scroll": SCROLL_SHOCK},
        ],
        "solid": [{"groups": ["beamcore"], "scroll": SCROLL_CORE}],
        "centre": list(CENTRE),
        "length": Z1 - Z0,
        "tip": Z1,                  # where the beam ends (the impact), along +z
    }
    return part


def fix_winding(m):
    """Enforce ccw-outside: every triangle's face normal must agree with its
    vertex normals. Flips a whole group (tris + strips) when it is reversed."""
    P, N = np.array(m.P), np.array(m.N)
    for g, tris in m.groups.items():
        score = 0.0
        for a, b, c in tris:
            fn = np.cross(P[b] - P[a], P[c] - P[a])
            score += np.dot(fn, N[a] + N[b] + N[c])
        if score < 0:
            m.groups[g] = [[a, c, b] for a, b, c in tris]
            # swapping each strip's pairs reverses every strip triangle
            m.strips[g] = [sum(([s[i + 1], s[i]] for i in range(0, len(s), 2)), [])
                           for s in m.strips[g]]


# --------------------------------------------------------------------------
# Textures
# --------------------------------------------------------------------------
def disc_palette(head_png, bins=64):
    """Luminance -> colour ramp sampled from the accretion disc band at the
    top of bho_h_01.png (rows 4..68). Index 0 is black, top is pale gold;
    a touch of white-hot is added only at the very top."""
    a = np.asarray(Image.open(head_png).convert("RGB"), float)[4:69].reshape(-1, 3)
    lum = a @ [0.299, 0.587, 0.114] / 255.0
    ramp = np.zeros((bins, 3))
    have = np.zeros(bins, bool)
    idx = np.clip((lum * (bins - 1)).round().astype(int), 0, bins - 1)
    for b in range(bins):
        sel = idx == b
        if sel.sum() >= 4:
            ramp[b] = a[sel].mean(0)
            have[b] = True
    xs = np.arange(bins)
    for ch in range(3):
        ramp[:, ch] = np.interp(xs, xs[have], ramp[have, ch])
    ramp[0] = 0
    ramp = np.vstack([ramp, [255, 248, 222]])     # white-hot tip, only at 1.0
    return ramp


def apply_ramp(ramp, i):
    i = np.clip(i, 0, 1) * (len(ramp) - 1)
    lo = np.floor(i).astype(int)
    hi = np.minimum(lo + 1, len(ramp) - 1)
    f = (i - lo)[..., None]
    return ramp[lo] * (1 - f) + ramp[hi] * f


def gaussian_filter(img, sigma, mode="wrap"):
    """Gaussian blur that wraps around both edges (numpy only, through the FFT)."""
    sy, sx = (sigma, sigma) if np.isscalar(sigma) else sigma
    h, w = img.shape
    fy, fx = np.fft.fftfreq(h)[:, None], np.fft.fftfreq(w)[None, :]
    k = np.exp(-2 * np.pi ** 2 * ((sy * fy) ** 2 + (sx * fx) ** 2))
    return np.real(np.fft.ifft2(np.fft.fft2(img) * k))


def map_coordinates(img, coords, order=1, mode="grid-wrap"):
    """Bilinear lookup at (y, x) that wraps around both edges."""
    h, w = img.shape
    y, x = coords
    y0, x0 = np.floor(y).astype(int), np.floor(x).astype(int)
    fy, fx = y - y0, x - x0
    a, b = img[y0 % h, x0 % w], img[y0 % h, (x0 + 1) % w]
    c, d = img[(y0 + 1) % h, x0 % w], img[(y0 + 1) % h, (x0 + 1) % w]
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def pnoise(rng, h, w, octaves):
    """Periodic (wrap-around) fBm: blurred white noise with mode='wrap'."""
    out = np.zeros((h, w))
    for (sy, sx), wt in octaves:
        n = gaussian_filter(rng.standard_normal((h, w)), (sy, sx), mode="wrap")
        out += wt * n / (n.std() + 1e-9)
    out -= out.min()
    return out / out.max()


def warp(rng, img, amount, sigma):
    h, w = img.shape
    dy = (pnoise(rng, h, w, [((sigma, sigma), 1)]) - 0.5) * amount
    dx = (pnoise(rng, h, w, [((sigma, sigma), 1)]) - 0.5) * amount
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    return map_coordinates(img, [yy + dy, xx + dx], order=1, mode="grid-wrap")


def soft(img, s=1.0):
    return gaussian_filter(img, s, mode="wrap")


def make_textures(head_png, out_dir, seed=77):
    rng = np.random.default_rng(seed)
    ramp = disc_palette(head_png)
    inten = np.zeros((TEX, TEX))

    # sheath: streaky tongues with dark gaps (lets the black core read through)
    x0, x1 = COLS["sheath"]
    n = pnoise(rng, TEX, x1 - x0, [((22, 7), 1.0), ((11, 4), 0.55),
                                   ((5, 2), 0.3), ((2, 1), 0.12)])
    n = warp(rng, n, 14, 10)
    s = np.clip((n - 0.28) / 0.5, 0, 1)
    inten[:, x0:x1] = soft(s ** 0.95, 1.2)

    # ribbon: amber body, hot white-gold leading edge, black at both sides
    x0, x1 = COLS["ribbon"]
    w = x1 - x0
    u = (np.arange(w) + 0.5) / w
    body = np.sin(np.pi * u) ** 0.9
    edge = np.exp(-((u - 0.8) / 0.08) ** 2)
    n1 = pnoise(rng, TEX, w, [((14, 5), 1.0), ((6, 2), 0.4)])
    n2 = pnoise(rng, TEX, w, [((9, 3), 1.0)])
    gaps = np.clip((pnoise(rng, TEX, w, [((18, 40), 1.0)]) - 0.25) / 0.4, 0, 1)
    r = (body * (0.25 + 0.5 * n1) + edge * (0.45 + 0.55 * n2)) * (0.35 + 0.65 * gaps)
    r *= np.clip(np.sin(np.pi * u) * 3, 0, 1)    # hard zero at the borders
    inten[:, x0:x1] = soft(np.clip(r, 0, 1), (1.0, 0.6))

    # dark core: black with faint, slow ember veins
    x0, x1 = COLS["core"]
    n = pnoise(rng, TEX, x1 - x0, [((16, 5), 1.0), ((6, 2), 0.4)])
    veins = np.clip(1 - np.abs(n - 0.5) * 9, 0, 1) ** 2
    inten[:, x0:x1] = soft(veins * 0.2, 1.0)

    # glow band: one soft hot ring per period, trail on the low-v side
    x0, x1 = COLS["glow"]
    y = np.arange(TEX) + 0.5
    band = np.exp(-((y - 150) / 7) ** 2)
    trail = np.where(y < 150, np.exp(-((y - 150) / 40) ** 2) * 0.45, 0)
    g = np.clip(band + trail, 0, 1)
    g = g[:, None] * (0.85 + 0.15 * pnoise(rng, TEX, x1 - x0, [((6, 3), 1)]))
    inten[:, x0:x1] = g

    rgb = apply_ramp(ramp, inten)
    os.makedirs(out_dir, exist_ok=True)
    Image.fromarray(rgb.round().clip(0, 255).astype(np.uint8), "RGB").save(
        os.path.join(out_dir, "bho_fx_01.png"))
    return ramp


# --------------------------------------------------------------------------
# Writers
# --------------------------------------------------------------------------
def write_obj(part, path):
    """make_assets.py's writer (vt as 1 - v)."""
    m = type("Mesh", (), {})()
    m.pos, m.uv, m.nrm, m.groups = part["positions"], part["uvs"], part["normals"], part["groups"]
    make_assets.write_obj(m, path)


def attack_timeline():
    return {
        "attack": "singularity_beam",
        "head_part": "bho_h_01",
        "effect_part": KEY,
        "origin": list(CENTRE),
        "forward": [0.0, 0.0, 1.0],
        "fps": 60,
        "phases": [
            {"name": "windup", "frames": [0, 12],
             "head_light_scroll": {"groups": ["disc", "halo"],
                                   "from": [0.04, 0.0], "to": [0.15, 0.0],
                                   "ease": "in"}},
            {"name": "fire", "frames": [12, 60],
             "show_effect": True,
             "grow_along_forward": {"frames": [12, 16], "from": 0.0, "to": 1.0},
             "impact_visible_from": 16,
             "head_light_scroll": {"groups": ["disc", "halo"],
                                   "hold": [0.15, 0.0]}},
            {"name": "recover", "frames": [60, 75],
             "effect_intensity": {"from": 1.0, "to": 0.0},
             "head_light_scroll": {"groups": ["disc", "halo"],
                                   "from": [0.15, 0.0], "to": [0.04, 0.0],
                                   "ease": "out"}},
        ],
    }


# --------------------------------------------------------------------------
# The head's own attack animation (build_mod.py writes it as a block of kind 4; the port plays it on the limb's skeleton)
# --------------------------------------------------------------------------
# Frames at 60/s with 0 at the impact: the port starts the attack so that this frame comes when the game's opponent is
# hit, whatever clip carries the attack (the beam's own frame 16, impact_visible_from, is that moment too). Before the
# first key and after the last the head is as the game has it; in between it keeps the pose it had when the attack
# started (ANIM_FLAGS 1), so the motion is all ours. Keys: (frame, turn in degrees about the bone's own x, y, z, move
# along them in the head's units). The template head's skeleton has four bones: 0 the root (the game puts it back at
# the body's place), 1 the neck, 2 the skull on it, 3 one that moves nothing of ours. The black hole follows the skull
# (found by moving each bone in a fight): +Z is up, +Y the front.
ANIM_FLAGS, ANIM_BLEND = 1, 8
IMPACT = 16                                         # the beam's frame of the impact
ANIM = {2: [
    (-96, (0, 0, 0), (0, 0, 0)),
    (-60, (-8, 0, 4), (0, -0.08, 0.06)),           # gathers: leans back and rises, a slow pull
    (-36, (-12, 0, -4), (0, -0.14, 0.10)),
    (-16, (-18, 0, 0), (0, -0.24, 0.16)),           # the wind-up (the beam's frames 0-12): coiled
    (-5, (-22, 0, 0), (0, -0.28, 0.18)),
    (-1, (10, 0, 0), (0, 0.24, 0.0)),              # thrown forward as the beam reaches out (frames 12-16)
    (4, (6, 0, 0), (0, 0.16, 0.02)),               # recoil while it fires, shaking
    (10, (8, 0, 4), (0.05, 0.20, 0.0)),
    (16, (5, 0, -4), (-0.05, 0.17, 0.02)),
    (22, (8, 0, 4), (0.05, 0.20, 0.0)),
    (28, (5, 0, -4), (-0.05, 0.17, 0.02)),
    (34, (7, 0, 3), (0.03, 0.18, 0.0)),
    (44, (3, 0, 0), (0, 0.10, 0.0)),               # the beam fades (frames 60-75): back to rest
    (59, (0, 0, 0), (0, 0, 0)),
]}


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    write(sys.argv[1], sys.argv[2])


def write(head_png, out_dir):
    """Picture, mesh and timing into out_dir."""
    os.makedirs(out_dir, exist_ok=True)
    make_textures(head_png, out_dir)
    part = build()
    with open(os.path.join(out_dir, "singularity_beam.json"), "w") as f:
        json.dump(part, f)
    write_obj(part, os.path.join(out_dir, "singularity_beam.obj"))
    with open(os.path.join(out_dir, "singularity_beam_attack.json"), "w") as f:
        json.dump(attack_timeline(), f, indent=2)
    tris = sum(len(t) for t in part["groups"].values())
    print("verts %d (lit %d), tris %d" % (len(part["positions"]), part["lit"], tris))


if __name__ == "__main__":
    main()
