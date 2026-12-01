"""Midnight Hall: models the Moon Library and its door in Blender and saves them as .blend files (run in Blender):

    blender --background --factory-startup --python tools/mods/midnight_hall/blender/build_scenes.py

Writes moon_library.blend and moon_door.blend beside this file (build_mod.py --remodel runs this, then exports
them with tools/blender/export_scene.py). Everything is this mod's own: boxes, cylinders and quads placed by the
code below, with the pictures of room_art.py (blender/textures/). Open the files in Blender to change the room by
hand; then run build_mod.py --export so the mod is built from your .blend files and not from this script.

The game's axes are Blender's: z up, a unit is a unit. The room is built around what stays of the level it is
entered through (rooms.json: "base"): the camera, which stands at CAMERA and looks along +y, and the Night Keeper,
who sits at KEEPER.
"""
import math
import os
import random

import bmesh
import bpy
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
TEXTURES = os.path.join(HERE, "textures")

CAMERA = (-1.35, -5.46, 2.51)          # the base level's camera in the room, and where it looks
CAMERA_LOOK = (0.121, 0.985, 0.123)
KEEPER = (1.7, 6.8)                    # where the base level's character sits
HEARTH = (-0.2, 13.5, 3.2)             # where the base level's fire burns: the fire bowl hangs under it
FLOOR = 0.0                            # the height of the room's floor in the level
# Where the door stands in the Grand Hall: its threshold's middle, and how far it is turned about z (degrees).
DOOR_AT, DOOR_TURN, DOOR_SCALE = (2.03, 5.38, 0.25), 0.0, 1.0

GLOW = {"mh_window": 1.7, "mh_moonwindow": 1.25, "mh_flame": 2.0, "mh_orb": 1.6, "mh_ceiling": 0.55}
SEE_THROUGH = ("mh_flame", "mh_cobweb")
DIFFUSE = {}                           # pictures whose surfaces also take the level's own lights (ml_diffuse)


class Builder:
    """Collects quads per (object, picture) and makes Blender meshes of them."""

    def __init__(self):
        self.parts = {}
        self.xf = Matrix.Identity(4)
        self.lamps = []

    def part(self, obj, mat, smooth=False):
        return self.parts.setdefault((obj, mat), {"v": [], "f": [], "uv": [], "smooth": smooth})

    def quad(self, obj, mat, a, b, c, d, uv=(0, 0, 1, 1), tile=None, cell=0.9, smooth=False):
        """A four-sided face, corners counter-clockwise seen from its front, cut into pieces of about `cell`.
        uv: (u0, v0, u1, v1) for a..c; tile: metres per repeat of the picture instead."""
        p = self.part(obj, mat, smooth)
        a, b, c, d = (Vector(q) for q in (a, b, c, d))
        w, h = max((b - a).length, (c - d).length), max((d - a).length, (c - b).length)
        nu, nv = max(1, round(w / cell)), max(1, round(h / cell))
        if tile:
            uv = (0, 0, w / tile, h / tile)
        for j in range(nv):
            for i in range(nu):
                corners = []
                for s, t in ((i, j), (i + 1, j), (i + 1, j + 1), (i, j + 1)):
                    s, t = s / nu, t / nv
                    q = (a + (b - a) * s) * (1 - t) + (d + (c - d) * s) * t
                    corners.append((self.xf @ q, (uv[0] + (uv[2] - uv[0]) * s, uv[1] + (uv[3] - uv[1]) * t)))
                base = len(p["v"])
                p["v"].extend(q[0][:] for q in corners)
                p["uv"].extend(q[1] for q in corners)
                p["f"].append((base, base + 1, base + 2, base + 3))

    def box(self, obj, mat, lo, hi, tile=1.0, skip="", cell=0.9, uv=None):
        """An axis-aligned box. skip: faces to leave out, of "x- x+ y- y+ z- z+"."""
        (x0, y0, z0), (x1, y1, z1) = lo, hi
        faces = {"x-": ((x0, y1, z0), (x0, y0, z0), (x0, y0, z1), (x0, y1, z1)),
                 "x+": ((x1, y0, z0), (x1, y1, z0), (x1, y1, z1), (x1, y0, z1)),
                 "y-": ((x0, y0, z0), (x1, y0, z0), (x1, y0, z1), (x0, y0, z1)),
                 "y+": ((x1, y1, z0), (x0, y1, z0), (x0, y1, z1), (x1, y1, z1)),
                 "z-": ((x0, y1, z0), (x1, y1, z0), (x1, y0, z0), (x0, y0, z0)),
                 "z+": ((x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1))}
        for name, q in faces.items():
            if name not in skip.split():
                if uv:
                    self.quad(obj, mat, *q, uv=uv, cell=cell)
                else:
                    self.quad(obj, mat, *q, tile=tile, cell=cell)

    def tube(self, obj, mat, base, r0, r1, h, seg=10, caps="top", tile=1.0, rings=1):
        """A cylinder or cone standing on `base`, smooth around."""
        x, y, z = base
        for k in range(rings):
            za, zb = z + h * k / rings, z + h * (k + 1) / rings
            ra, rb = r0 + (r1 - r0) * k / rings, r0 + (r1 - r0) * (k + 1) / rings
            for i in range(seg):
                a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
                u0, u1 = i / seg * max(1, round(2 * math.pi * r0 / tile)), (i + 1) / seg * max(1, round(2 * math.pi * r0 / tile))
                self.quad(obj, mat, (x + ra * math.cos(a0), y + ra * math.sin(a0), za), (x + ra * math.cos(a1), y + ra * math.sin(a1), za),
                          (x + rb * math.cos(a1), y + rb * math.sin(a1), zb), (x + rb * math.cos(a0), y + rb * math.sin(a0), zb),
                          uv=(u0, za / tile, u1, zb / tile), cell=99, smooth=True)
        for cap, zc, r in (("top", z + h, r1), ("bottom", z, r0)):
            if cap in caps and r > 0:
                for i in range(seg):
                    a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
                    pts = [(x, y, zc), (x + r * math.cos(a0), y + r * math.sin(a0), zc), (x + r * math.cos(a1), y + r * math.sin(a1), zc)]
                    if cap == "bottom":
                        pts.reverse()
                    uvs = [(0.5 + 0.5 * (q[0] - x) / r, 0.5 + 0.5 * (q[1] - y) / r) for q in pts]
                    p = self.part(obj + ".cap", mat)
                    n = len(p["v"])
                    p["v"].extend((self.xf @ Vector(q))[:] for q in pts)
                    p["uv"].extend(uvs)
                    p["f"].append((n, n + 1, n + 2))

    def ball(self, obj, mat, centre, r, seg=14):
        x, y, z = centre
        for j in range(seg // 2):
            t0, t1 = math.pi * j / (seg // 2) - math.pi / 2, math.pi * (j + 1) / (seg // 2) - math.pi / 2
            for i in range(seg):
                a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
                q = lambda a, t: (x + r * math.cos(t) * math.cos(a), y + r * math.cos(t) * math.sin(a), z + r * math.sin(t))
                self.quad(obj, mat, q(a0, t0), q(a1, t0), q(a1, t1), q(a0, t1), uv=(i / seg, j / (seg / 2), (i + 1) / seg, (j + 1) / (seg / 2)), cell=99, smooth=True)

    def ring(self, obj, mat, centre, r0, r1, depth, seg=24, axis="y", start=0.0, end=2 * math.pi, tile=1.0):
        """A flat ring (or part of one) of blocks: around z when axis is "z", standing up facing -y when "y"."""
        cx, cy, cz = centre
        for i in range(seg):
            a0, a1 = start + (end - start) * i / seg, start + (end - start) * (i + 1) / seg
            pts = [(r0, a0), (r1, a0), (r1, a1), (r0, a1)]
            if axis == "y":
                at = lambda r, a, off: (cx + r * math.cos(a), cy + off, cz + r * math.sin(a))
                front, back = [at(r, a, -depth) for r, a in pts], [at(r, a, 0) for r, a in pts]
                self.quad(obj, mat, front[0], front[1], front[2], front[3], tile=tile, cell=99)
                self.quad(obj, mat, front[1], back[1], back[2], front[2], tile=tile, cell=99)       # outer rim
                self.quad(obj, mat, back[0], front[0], front[3], back[3], tile=tile, cell=99)       # inner rim
            else:
                at = lambda r, a, off: (cx + r * math.cos(a), cy + r * math.sin(a), cz + off)
                low, top = [at(r, a, 0) for r, a in pts], [at(r, a, depth) for r, a in pts]
                self.quad(obj, mat, top[0], top[1], top[2], top[3], tile=tile, cell=99)
                self.quad(obj, mat, low[3], low[2], low[1], low[0], tile=tile, cell=99)
                self.quad(obj, mat, low[1], low[2], top[2], top[1], tile=tile, cell=99)
                self.quad(obj, mat, low[3], low[0], top[0], top[3], tile=tile, cell=99)

    def candle(self, obj, at, height=0.28, lamp=0.0):
        x, y, z = at
        self.tube(obj + ".wax", "mh_wax", at, 0.035, 0.035, height, seg=6)
        for ang in (0.0, math.pi / 2):                                   # two crossed panes for the flame
            dx, dy = 0.07 * math.cos(ang), 0.07 * math.sin(ang)
            for s in (1, -1):
                self.quad(obj + ".flame", "mh_flame", (x - dx * s, y - dy * s, z + height), (x + dx * s, y + dy * s, z + height),
                          (x + dx * s, y + dy * s, z + height + 0.26), (x - dx * s, y - dy * s, z + height + 0.26),
                          uv=(0, 0, 1, 1) if s > 0 else (1, 0, 0, 1), cell=99)
        if lamp:
            self.lamp((x, y, z + height + 0.25), (1.0, 0.78, 0.5), lamp, reach=6)

    def lamp(self, at, colour, watts, reach=14.0, size=0.25):
        self.lamps.append(((self.xf @ Vector(at))[:], colour, watts, reach, size))

    def make(self, ambient):
        """A new scene of everything collected."""
        bpy.ops.wm.read_factory_settings(use_empty=True)
        scene = bpy.context.scene
        mats = {}
        for (obj, mat), p in sorted(self.parts.items()):
            if mat not in mats:
                m = bpy.data.materials.new(mat)
                m.use_nodes = True
                image = bpy.data.images.load(os.path.join(TEXTURES, mat + ".png"))
                image.name = mat
                tex = m.node_tree.nodes.new("ShaderNodeTexImage")
                tex.image = image
                tex.location = (-320, 300)
                bsdf = m.node_tree.nodes["Principled BSDF"]
                m.node_tree.links.new(tex.outputs["Color"], bsdf.inputs["Base Color"])
                bsdf.inputs["Roughness"].default_value = 0.8
                if mat in GLOW:
                    m["ml_glow"] = GLOW[mat]
                    m.node_tree.links.new(tex.outputs["Color"], bsdf.inputs["Emission"])
                    bsdf.inputs["Emission Strength"].default_value = GLOW[mat]
                if mat in DIFFUSE:
                    m["ml_diffuse"] = DIFFUSE[mat]
                if mat in SEE_THROUGH:
                    m.blend_method = "BLEND"
                    m.node_tree.links.new(tex.outputs["Alpha"], bsdf.inputs["Alpha"])
                mats[mat] = m
            mesh = bpy.data.meshes.new(obj)
            mesh.from_pydata(p["v"], [], p["f"])
            layer = mesh.uv_layers.new(name="UVMap")
            for poly in mesh.polygons:
                poly.use_smooth = p["smooth"]
                for li, vi in zip(poly.loop_indices, poly.vertices):
                    layer.data[li].uv = p["uv"][vi]
            mesh.materials.append(mats[mat])
            bm = bmesh.new()
            bm.from_mesh(mesh)
            bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.0005)
            bm.to_mesh(mesh)
            bm.free()
            ob = bpy.data.objects.new(obj if obj.endswith(mat) else obj + "." + mat[3:], mesh)
            scene.collection.objects.link(ob)
        for i, (at, colour, watts, reach, size) in enumerate(self.lamps):
            data = bpy.data.lights.new("lamp%02d" % i, "POINT")
            data.color, data.energy, data.shadow_soft_size = colour, watts, size
            ob = bpy.data.objects.new("lamp%02d" % i, data)
            ob.location = at
            ob["ml_reach"] = reach
            scene.collection.objects.link(ob)
        world = bpy.data.worlds.new("night")
        world.use_nodes = True
        world.node_tree.nodes["Background"].inputs[0].default_value = (*ambient, 1)
        scene.world = world
        return scene


def save(name):
    path = os.path.join(HERE, name)
    bpy.context.preferences.filepaths.save_version = 0                # no .blend1 beside it
    bpy.ops.wm.save_as_mainfile(filepath=path, check_existing=False, relative_remap=True, compress=True)
    for image in bpy.data.images:
        if image.filepath:
            image.filepath = "//textures/" + os.path.basename(image.filepath)
    bpy.ops.wm.save_mainfile()
    print("saved", path)


def game_camera(scene):
    data = bpy.data.cameras.new("game camera")
    data.sensor_fit, data.angle = "VERTICAL", math.radians(53)
    ob = bpy.data.objects.new("game camera", data)
    ob.location = CAMERA
    ob.rotation_euler = Vector(CAMERA_LOOK).to_track_quat("-Z", "Y").to_euler()
    scene.collection.objects.link(ob)
    scene.camera = ob


def shelves(b, side, y0, y1, z0, z1, name):
    """Books along a side wall (side -1: the left one), with wooden uprights and boards."""
    wall, face = side * 8.0, side * 7.45
    a, c = ((face, y0), (face, y1)) if side < 0 else ((face, y1), (face, y0))
    b.quad(name, "mh_books", (a[0], a[1], z0), (c[0], c[1], z0), (c[0], c[1], z1), (a[0], a[1], z1),
           uv=(0, 0, round((y1 - y0) / 2.4), round((z1 - z0) / 0.75) / 2), cell=1.0)
    lo, hi = min(wall, face - side * 0.1), max(wall, face - side * 0.1)
    y = y0
    while y <= y1 + 0.01:                                                 # uprights
        b.box(name + ".frame", "mh_wood", (min(face - side * 0.02, face + side * 0.1), y - 0.07, z0), (max(face - side * 0.02, face + side * 0.1), y + 0.07, z1), tile=1.2, skip="z-")
        y += 2.4
    b.box(name + ".frame", "mh_wood", (min(wall, face + side * 0.14), y0 - 0.07, z1), (max(wall, face + side * 0.14), y1 + 0.07, z1 + 0.14), tile=1.2)
    del lo, hi


def library():
    b = Builder()
    b.xf = Matrix.Translation((0, 0, FLOOR))
    H = 9.0
    # --- the shell: floor, walls with a three-sided end, a painted ceiling under beams
    b.quad("floor", "mh_floor", (-8, -8, 0), (8, -8, 0), (8, 18, 0), (-8, 18, 0), tile=1.7, cell=1.0)
    b.quad("rug", "mh_rug", (-3.3, 1.2, 0.03), (3.3, 1.2, 0.03), (3.3, 9.6, 0.03), (-3.3, 9.6, 0.03), cell=0.9)
    walls = [((-8, 14), (-8, -8)), ((-8, -8), (8, -8)), ((8, -8), (8, 14)), ((8, 14), (4, 18)), ((4, 18), (-4, 18)), ((-4, 18), (-8, 14))]
    for (xa, ya), (xb, yb) in walls:
        b.quad("walls", "mh_stone", (xb, yb, 0), (xa, ya, 0), (xa, ya, H), (xb, yb, H), tile=2.2, cell=1.0)
    b.quad("ceiling", "mh_ceiling", (-8, 18, H), (8, 18, H), (8, -8, H), (-8, -8, H), tile=8.0, cell=2.0)
    for y in (-5, -1.5, 2, 5.5, 9, 12.5):
        b.box("beams", "mh_wood", (-8, y - 0.18, H - 0.45), (8, y + 0.18, H), tile=1.5, skip="z+", cell=1.2)
    for x in (-3.2, 3.2):
        b.box("beams", "mh_wood", (x - 0.15, -8, H - 0.3), (x + 0.15, 16.5, H), tile=1.5, skip="z+", cell=1.5)
    # --- the great moon window in the end wall
    wc = (0, 17.94, 5.2)
    seg, R = 28, 3.0
    for i in range(seg):
        a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
        p = b.part("window", "mh_window")
        n = len(p["v"])
        pts = [(0, 0), (math.cos(a0), math.sin(a0)), (math.cos(a1), math.sin(a1))]
        p["v"].extend((b.xf @ Vector((wc[0] + R * u, wc[1], wc[2] + R * v)))[:] for u, v in pts)
        p["uv"].extend((0.5 + 0.5 * u, 0.5 + 0.5 * v) for u, v in pts)
        p["f"].append((n, n + 1, n + 2))
    b.ring("window.frame", "mh_stone", (0, 17.99, 5.2), R - 0.05, R + 0.5, 0.4, seg=24, tile=1.4)
    b.ring("window.bars", "mh_iron", (0, 17.9, 5.2), 1.42, 1.5, 0.06, seg=24)
    for ang in range(0, 180, 45):
        m = Matrix.Translation((0, 17.86, 5.2 + FLOOR)) @ Matrix.Rotation(math.radians(ang), 4, "Y")
        keep, b.xf = b.xf, m
        b.box("window.bars", "mh_iron", (-R, -0.03, -0.04), (R, 0.03, 0.04), tile=1.0, cell=99)
        b.xf = keep
    b.box("window.sill", "mh_stone", (-3.6, 17.3, 1.7), (3.6, 18, 1.95), tile=1.4)
    # --- columns
    for x in (-5.7, 5.7):
        for y in (-2.5, 4.2, 10.9):
            b.box("columns", "mh_stone", (x - 0.6, y - 0.6, 0), (x + 0.6, y + 0.6, 0.5), tile=1.4, skip="z-")
            b.tube("columns", "mh_stone", (x, y, 0.5), 0.42, 0.38, 7.6, seg=10, caps="", tile=1.6, rings=8)
            b.box("columns", "mh_stone", (x - 0.62, y - 0.62, 8.1), (x + 0.62, y + 0.62, 8.55), tile=1.4)
    # --- books: two storeys on both sides, the upper one behind a gallery
    for side, tag in ((-1, "left"), (1, "right")):
        shelves(b, side, -7.0, 13.4, 0.0, 4.5, "shelves." + tag)
        shelves(b, side, -7.0, 13.4, 4.95, 7.95, "shelves.up." + tag)
        x0, x1 = (-8, -6.1) if side < 0 else (6.1, 8)
        b.box("gallery." + tag, "mh_wood", (x0, -7.2, 4.66), (x1, 13.6, 4.92), tile=1.5, cell=1.0)
        rail = side * 6.16
        b.box("gallery." + tag, "mh_wood", (rail - 0.06, -7.2, 5.82), (rail + 0.06, 13.6, 5.94), tile=1.5, cell=1.5)
        y = -7.0
        while y < 13.7:
            b.box("gallery.posts." + tag, "mh_wood", (rail - 0.04, y - 0.04, 4.92), (rail + 0.04, y + 0.04, 5.82), tile=1.5, skip="z- z+", cell=99)
            y += 0.86
    # a ladder against the left shelves
    keep = b.xf
    b.xf = Matrix.Translation((-6.1, 1.3, FLOOR)) @ Matrix.Rotation(math.radians(-17), 4, "Y")
    for y in (-0.3, 0.3):
        b.box("ladder", "mh_wood", (-0.04, y - 0.04, 0), (0.04, y + 0.04, 4.9), tile=1.5, cell=99)
    for k in range(11):
        b.box("ladder", "mh_wood", (-0.03, -0.3, 0.35 + k * 0.42), (0.03, 0.3, 0.41 + k * 0.42), tile=1.5, cell=99)
    b.xf = keep
    # --- the telescope on its round dais
    tx, ty = 3.6, 12.4
    b.tube("dais", "mh_stone", (tx, ty, 0), 2.7, 2.7, 0.22, seg=20, tile=1.4)
    b.tube("dais", "mh_stone", (tx, ty, 0.22), 2.15, 2.15, 0.22, seg=20, tile=1.4)
    for k in range(3):
        ang = k * 2 * math.pi / 3 + 0.5
        foot = Vector((tx + 0.8 * math.cos(ang), ty + 0.8 * math.sin(ang), 0.44 + FLOOR))
        top = Vector((tx, ty, 2.05 + FLOOR))
        b.xf = Matrix.Translation(foot) @ (top - foot).to_track_quat("Z", "Y").to_matrix().to_4x4()
        b.tube("telescope.legs", "mh_wood", (0, 0, 0), 0.045, 0.035, (top - foot).length, seg=6, caps="")
    aim = (Vector((wc[0], wc[1], wc[2] + 0.6)) - Vector((tx, ty, 2.15))).normalized()
    b.xf = Matrix.Translation((tx, ty, 2.15 + FLOOR)) @ aim.to_track_quat("Z", "Y").to_matrix().to_4x4()
    b.tube("telescope", "mh_brass", (0, 0, -1.1), 0.17, 0.26, 2.7, seg=12, caps="top bottom", rings=3)
    b.tube("telescope", "mh_brass", (0, 0, 1.45), 0.3, 0.3, 0.16, seg=12, caps="top bottom")
    b.tube("telescope", "mh_iron", (0, 0, -1.42), 0.08, 0.08, 0.34, seg=8, caps="bottom")
    b.xf = keep
    b.tube("telescope.mount", "mh_brass", (tx, ty, 1.95), 0.13, 0.09, 0.2, seg=8)
    # --- the work table with the blueprints
    wx, wy = -2.7, 6.3
    b.box("table", "mh_wood", (wx - 1.3, wy - 0.7, 0.9), (wx + 1.3, wy + 0.7, 1.0), tile=1.3, cell=0.7)
    for dx in (-1.15, 1.15):
        for dy in (-0.55, 0.55):
            b.box("table", "mh_wood", (wx + dx - 0.07, wy + dy - 0.07, 0), (wx + dx + 0.07, wy + dy + 0.07, 0.9), tile=1.3, skip="z- z+", cell=99)
    b.xf = keep @ Matrix.Translation((wx - 0.2, wy + 0.25, 1.0)) @ Matrix.Rotation(math.radians(8), 4, "Z") @ Matrix.Rotation(math.radians(62), 4, "X")
    b.box("drafting", "mh_wood", (-0.75, 0.0, -0.05), (0.75, 1.3, 0.0), tile=1.3, cell=0.5)
    b.box("drafting", "mh_wood", (-0.75, 0.0, 0.0), (0.75, 0.05, 0.06), tile=1.3, cell=99)
    b.quad("blueprint", "mh_blueprint", (-0.62, 0.08, 0.012), (0.62, 0.08, 0.012), (0.62, 1.24, 0.012), (-0.62, 1.24, 0.012), cell=0.4)
    b.xf = keep
    b.box("drafting", "mh_wood", (wx - 0.6, wy + 0.78, 1.0), (wx - 0.52, wy + 0.86, 2.1), tile=1.3, skip="z-", cell=99)
    b.box("drafting", "mh_wood", (wx + 0.3, wy + 0.78, 1.0), (wx + 0.38, wy + 0.86, 2.1), tile=1.3, skip="z-", cell=99)
    b.xf = keep @ Matrix.Translation((wx + 0.85, wy + 0.2, 1.06)) @ Matrix.Rotation(math.radians(70), 4, "Z") @ Matrix.Rotation(math.radians(90), 4, "X")
    b.tube("scrolls", "mh_blueprint", (0, 0, -0.4), 0.055, 0.055, 0.8, seg=8, caps="top bottom")
    b.tube("scrolls", "mh_pages", (0.13, 0.0, -0.3), 0.045, 0.045, 0.7, seg=8, caps="top bottom")
    b.xf = keep
    b.candle("table.candle", (wx - 1.0, wy + 0.4, 1.0), lamp=55)
    # --- the journal on its lectern
    lx, ly = 4.9, 5.9
    b.box("lectern", "mh_wood", (lx - 0.32, ly - 0.32, 0), (lx + 0.32, ly + 0.32, 0.12), tile=1.3, skip="z-")
    b.tube("lectern", "mh_wood", (lx, ly, 0.12), 0.09, 0.07, 1.05, seg=8, caps="")
    b.xf = keep @ Matrix.Translation((lx, ly, 1.24)) @ Matrix.Rotation(math.radians(38), 4, "X")
    b.box("lectern", "mh_wood", (-0.45, -0.32, -0.04), (0.45, 0.32, 0.0), tile=1.3, cell=99)
    b.box("journal", "mh_velvet", (-0.38, -0.26, 0.0), (0.38, 0.26, 0.05), tile=0.6, cell=99)
    b.quad("journal.pages", "mh_pages", (-0.35, -0.23, 0.056), (0.35, -0.23, 0.056), (0.35, 0.23, 0.056), (-0.35, 0.23, 0.056), cell=0.3)
    b.xf = keep
    b.candle("lectern.candle", (lx + 0.55, ly + 0.1, 0.0), height=1.35, lamp=45)
    # --- the Keeper's seat and side table
    kx, ky = KEEPER
    b.tube("seat", "mh_wood", (kx, ky, 0), 0.5, 0.46, 0.34, seg=12, tile=1.2)
    b.tube("seat", "mh_velvet", (kx, ky, 0.34), 0.52, 0.5, 0.16, seg=12, tile=0.6)
    sx, sy = kx + 1.15, ky + 0.35
    b.tube("sidetable", "mh_wood", (sx, sy, 0), 0.1, 0.07, 0.78, seg=8, caps="")
    b.tube("sidetable", "mh_wood", (sx, sy, 0.78), 0.45, 0.45, 0.06, seg=12, tile=1.2, caps="top bottom")
    rnd = random.Random(5)
    for k, (w, d) in enumerate(((0.36, 0.26), (0.32, 0.24), (0.3, 0.2))):
        b.xf = keep @ Matrix.Translation((sx - 0.1, sy + 0.08, 0.84 + k * 0.07)) @ Matrix.Rotation(rnd.uniform(-0.5, 0.5), 4, "Z")
        b.box("sidetable.books", ("mh_velvet", "mh_brass", "mh_pages")[k], (-w / 2, -d / 2, 0), (w / 2, d / 2, 0.065), tile=0.5, cell=99)
    b.xf = keep
    b.candle("sidetable.candle", (sx + 0.24, sy - 0.16, 0.84), lamp=55)
    # --- the chandelier
    cx, cy, cz = 0.0, 4.6, 6.2
    b.ring("chandelier", "mh_iron", (cx, cy, cz), 1.45, 1.6, 0.1, seg=16, axis="z")
    for k in range(4):
        ang = k * math.pi / 2 + 0.4
        b.box("chandelier", "mh_iron", (cx + 1.5 * math.cos(ang) - 0.02, cy + 1.5 * math.sin(ang) - 0.02, cz + 0.1),
              (cx + 1.5 * math.cos(ang) + 0.02, cy + 1.5 * math.sin(ang) + 0.02, H - 0.3), tile=1.0, skip="z- z+", cell=99)
    for k in range(8):
        ang = k * math.pi / 4
        b.candle("chandelier.candles", (cx + 1.52 * math.cos(ang), cy + 1.52 * math.sin(ang), cz + 0.1), height=0.24)
    b.lamp((cx, cy, cz - 0.5), (1.0, 0.78, 0.5), 520, reach=13, size=1.2)
    # --- the moon orb on its pedestal
    ox, oy = -4.3, 10.6
    b.tube("pedestal", "mh_stone", (ox, oy, 0), 0.42, 0.3, 1.25, seg=10, tile=1.2, rings=2)
    b.ball("orb", "mh_orb", (ox, oy, 1.95), 0.5)
    for tilt in (25, -40):
        b.xf = keep @ Matrix.Translation((ox, oy, 1.95)) @ Matrix.Rotation(math.radians(tilt), 4, "X") @ Matrix.Rotation(math.radians(tilt * 0.6), 4, "Y")
        b.ring("orb.rings", "mh_brass", (0, 0, -0.02), 0.7, 0.76, 0.04, seg=20, axis="z")
    b.xf = keep
    b.lamp((ox, oy, 2.0), (0.3, 1.0, 0.9), 200, reach=8, size=0.5)
    # --- candles and books that float
    for k in range(11):
        x, y, z = rnd.uniform(-5, 5), rnd.uniform(-1.5, 11), rnd.uniform(3.6, 6.6)
        b.candle("floating.candles", (x, y, z), height=0.34, lamp=35 if k % 3 == 0 else 0)
    for k in range(8):
        x, y, z = rnd.uniform(-4.6, 4.6), rnd.uniform(0, 11.5), rnd.uniform(2.6, 5.4)
        b.xf = keep @ Matrix.Translation((x, y, z)) @ Matrix.Rotation(rnd.uniform(0, 6.3), 4, "Z") @ Matrix.Rotation(rnd.uniform(-0.6, 0.6), 4, "X")
        cover = ("mh_velvet", "mh_brass", "mh_door")[k % 3]
        b.box("floating.books", cover, (-0.27, -0.2, -0.045), (0.27, 0.2, 0.045), tile=0.6, skip="y+ x+ x-", cell=99)
        b.box("floating.books", "mh_pages", (-0.25, -0.18, -0.035), (0.25, 0.2, 0.035), uv=(0.05, 0.05, 0.4, 0.4), skip="z+ z- y-", cell=99)
    b.xf = keep
    # --- cobwebs in the corners under the gallery and by the beams
    for x, y, z, s in ((-7.9, -6.9, 4.6, 1), (7.9, -6.9, 4.6, -1), (-7.9, 13.3, 8.9, 1), (7.9, 13.3, 8.9, -1)):
        b.quad("cobwebs", "mh_cobweb", (x, y + 0.05, z), (x + 1.6 * s, y + 0.05, z), (x + 1.6 * s, y + 0.05, z - 1.6), (x, y + 0.05, z - 1.6), uv=(0, 1, 1, 0), cell=99)
    # --- the moon hearth: a fire bowl on chains before the window (the base level's own fire burns here)
    hx, hy, hz = HEARTH
    b.tube("hearth", "mh_iron", (hx, hy, hz - 0.45), 0.22, 0.8, 0.45, seg=14, caps="bottom", tile=0.8)
    b.ring("hearth", "mh_brass", (hx, hy, hz), 0.78, 0.9, 0.07, seg=14, axis="z")
    b.tube("hearth.coals", "mh_flame", (hx, hy, hz - 0.12), 0.7, 0.7, 0.0, seg=14, caps="top")
    for k in range(3):
        ang = k * 2 * math.pi / 3 + 0.3
        b.box("hearth.chains", "mh_iron", (hx + 0.84 * math.cos(ang) - 0.02, hy + 0.84 * math.sin(ang) - 0.02, hz),
              (hx + 0.84 * math.cos(ang) + 0.02, hy + 0.84 * math.sin(ang) + 0.02, H), tile=1.0, skip="z- z+", cell=99)
    b.lamp((hx, hy, hz + 0.5), (1.0, 0.62, 0.34), 240, reach=9, size=0.5)
    # --- light: the moon through the window, lanterns under the galleries
    b.lamp((0, 17.4, 5.2), (0.5, 0.66, 1.0), 3200, reach=32, size=1.5)
    for y in (11.0, 5.0, -1.0):
        b.lamp((0, y, 8.2), (0.45, 0.56, 1.0), 800, reach=16, size=1.0)
    for x in (-6.6, 6.6):
        for y in (-0.5, 7.5):
            b.lamp((x, y, 3.6), (1.0, 0.76, 0.5), 110, reach=7, size=0.3)
            b.lamp((x, y, 7.2), (0.5, 0.6, 1.0), 110, reach=7, size=0.3)
    scene = b.make((0.25, 0.29, 0.46))
    game_camera(scene)
    save("moon_library.blend")


# The door's outline (x to the right, z up, metres from the threshold's middle): crooked and five-cornered like
# the hall's own doors, wide at the floor and leaning, to fill the gap between its two neighbours.
DOOR_OUTLINE = [(-1.109, -0.086), (1.549, -0.144), (0.824, 2.996), (-0.087, 3.227), (-0.874, 2.41)]
LEAF_INSET = 0.885                      # the leaf is the outline drawn this much smaller about its middle


def moon_door():
    """The door: a beam frame whose outer edge is DOOR_OUTLINE, and in it, set back, a leaf with a raised panel and a
    round moon window in a brass ring. Everything that has depth goes back from the outline's plane or lies inside
    it, so the door's silhouette stays the outline."""
    b = Builder()
    b.xf = Matrix.Translation(DOOR_AT) @ Matrix.Rotation(math.radians(DOOR_TURN), 4, "Z") @ Matrix.Scale(DOOR_SCALE, 4)
    out = DOOR_OUTLINE
    n = len(out)
    mx, mz = sum(q[0] for q in out) / n, sum(q[1] for q in out) / n - 0.25

    def inset(pts, f, floor=None):
        """The outline drawn smaller about the door's middle; its two floor corners stay on the floor."""
        return [(mx + (x - mx) * f, (max(z, 0.02) if floor is None else floor) if i < 2 else mz + (z - mz) * f) for i, (x, z) in enumerate(pts)]

    # The profile is the Grand Hall's own doors' (measured on the player's disc, numbers only): the whole door is 0.30
    # thick; the frame is a beam about 0.2 wide that rises from the wall to a crest 0.30 out, and the leaf lies 0.15
    # below the crest, its panel standing 0.05 out of its rim.
    crest_a, crest_b, inner = inset(out, 0.94, out[0][1]), inset(out, 0.9, out[0][1]), inset(out, LEAF_INSET)
    crest_a[1], crest_b[1] = (crest_a[1][0], out[1][1]), (crest_b[1][0], out[1][1])
    wall = 0.1                                                         # the plane the outline is fitted in: the wall
    y_out, y_crest, y_crest_in, y_leaf, y_panel = wall, wall - 0.30, wall - 0.27, wall - 0.11, wall - 0.16
    print("the leaf's hinge (rooms.json, \"door\"): %s" % [round(v, 3) for v in (b.xf @ Vector((inner[0][0], y_leaf, 0)))])

    def band(obj, mat, far, ya, near, yb, skip_floor=True, tile=0.9):
        """Quads from polygon `far` (further from the middle) at depth ya to polygon `near` at depth yb."""
        for i in range(n):
            if skip_floor and i == 0:
                continue
            (x0, z0), (x1, z1) = far[i], far[(i + 1) % n]
            (u0, w0), (u1, w1) = near[i], near[(i + 1) % n]
            b.quad(obj, mat, (u0, yb, w0), (x0, ya, z0), (x1, ya, z1), (u1, yb, w1), tile=tile, cell=0.5)

    def fan(obj, mat, pts, y, box):
        """A flat many-cornered face at depth y, its picture stretched over `box` (x0, z0, x1, z1)."""
        cx, cz = sum(q[0] for q in pts) / len(pts), sum(q[1] for q in pts) / len(pts)
        uv = lambda x, z: ((x - box[0]) / (box[2] - box[0]), (z - box[1]) / (box[3] - box[1]))
        part = b.part(obj, mat)
        for i in range(len(pts)):
            (x0, z0), (x1, z1) = pts[i], pts[(i + 1) % len(pts)]
            k = len(part["v"])
            part["v"].extend((b.xf @ Vector(q))[:] for q in ((cx, y, cz), (x0, y, z0), (x1, y, z1)))
            part["uv"].extend((uv(cx, cz), uv(x0, z0), uv(x1, z1)))
            part["f"].append((k, k + 1, k + 2))

    # the frame: up from the wall to its crest, across it, and down its inner side to the leaf
    band("frame", "mh_frame", out, y_out, crest_a, y_crest)
    band("frame", "mh_frame", crest_a, y_crest, crest_b, y_crest_in)
    band("frame", "mh_frame", crest_b, y_crest_in, inner, y_leaf)
    # the leaf: a rim, a bevel and a raised panel, all with the one picture laid flat over them
    xs, zs = [q[0] for q in inner], [q[1] for q in inner]
    box = (min(xs), min(zs), max(xs), max(zs))
    rim, panel = inset(inner, 0.9), inset(inner, 0.84)
    uvq = lambda x, z: ((x - box[0]) / (box[2] - box[0]), (z - box[1]) / (box[3] - box[1]))

    def leaf_band(far, ya, near, yb):
        part = b.part("leaf", "mh_door")
        for i in range(n):
            (x0, z0), (x1, z1) = far[i], far[(i + 1) % n]
            (u0, w0), (u1, w1) = near[i], near[(i + 1) % n]
            k = len(part["v"])
            part["v"].extend((b.xf @ Vector(q))[:] for q in ((u0, yb, w0), (x0, ya, z0), (x1, ya, z1), (u1, yb, w1)))
            part["uv"].extend((uvq(u0, w0), uvq(x0, z0), uvq(x1, z1), uvq(u1, w1)))
            part["f"].append((k, k + 1, k + 2, k + 3))

    leaf_band(inner, y_leaf, rim, y_leaf)
    leaf_band(rim, y_leaf, panel, y_panel)
    fan("leaf", "mh_door", panel, y_panel, box)
    fan("beyond", "mh_ceiling", inner, y_leaf + 0.07, (box[0], box[1], box[0] + 2.4, box[1] + 2.4))   # the night of the room beyond
    # the moon window: glass a little back in a brass ring that stands out of the panel
    wx, wz, wr = sum(q[0] for q in panel) / n + 0.02, mz + 0.55, 0.4
    b.ring("leaf.ring", "mh_brass", (wx, y_panel, wz), wr, wr + 0.1, 0.05, seg=18, tile=0.5)
    seg = 18
    for i in range(seg):
        a0, a1 = 2 * math.pi * i / seg, 2 * math.pi * (i + 1) / seg
        part = b.part("leaf.glass", "mh_moonwindow")
        k = len(part["v"])
        pts = [(0, 0), (math.cos(a0), math.sin(a0)), (math.cos(a1), math.sin(a1))]
        part["v"].extend((b.xf @ Vector((wx + wr * u, y_panel - 0.015, wz + wr * v)))[:] for u, v in pts)
        part["uv"].extend((0.5 + 0.5 * u, 0.5 + 0.5 * v) for u, v in pts)
        part["f"].append((k, k + 1, k + 2))
    # slats under the window, and a ring to pull
    for k in range(4):
        x = wx - 0.36 + k * 0.24
        b.box("leaf.slats", "mh_frame", (x - 0.09, y_panel - 0.03, wz - 1.05), (x + 0.09, y_panel, wz - 0.75), tile=0.5, skip="y+", cell=99)
    b.ring("leaf.pull", "mh_brass", (max(q[0] for q in panel) - 0.22, y_panel, wz - 0.7), 0.06, 0.1, 0.05, seg=10, tile=0.3)
    b.lamp((-0.6, -2.0, 2.6), (1.0, 0.92, 0.8), 140, reach=6, size=0.5)           # the hall's own light, from the upper left
    b.lamp((1.0, -1.2, 0.8), (0.55, 0.6, 0.85), 40, reach=4, size=0.5)            # a little cool light back from the floor
    scene = b.make((0.3, 0.28, 0.28))
    save("moon_door.blend")


moon_door()
library()
