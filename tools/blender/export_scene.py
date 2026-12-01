"""Blender -> scene dump for the PC port's model files (run inside Blender 2.93 or later, tested with 3.3):

    blender --background ROOM.blend --python tools/blender/export_scene.py -- --out ROOM.npz [options]
    python tools/mlm.py ROOM.npz --textures DIR --out mods/<mod>/models/<level or room id>/ROOM.mlm

Every visible mesh object of the scene is written with its modifiers applied, in world space. Blender's axes are the
game's (z up, one unit is one unit), so a thing stands in the level where it stands in the file.

Materials: one drawn object per mesh object and material.
  picture    the image of the material's first Image Texture node; the dump holds its name without the extension
             (the PNG itself is given to tools/mlm.py), so name images as their files
  see-through  Blend Mode other than Opaque: drawn after the solid things, blended by the picture's alpha
  custom properties of the material (Material tab > Custom Properties):
    ml_glow     a number: the surface is not lit by the lamps but shown at this brightness (1 = the picture as it is,
                up to 2: brighter than the picture, for flames and windows)
    ml_diffuse  above 0 the level's own lights (the game's, which move and flicker) fall on the surface as well, and
                the game multiplies all its light by this number (0.8 is what the game's levels use). Default 0:
                the baked light alone, so the room looks as it does in Blender's lamps
    ml_texture  the picture's name, if it is not to come from a node

Light is baked into the vertex colours (the game adds them as the ambient light of a surface; a level's own
lights come on top). Unless --no-bake:
  every Point, Spot, Sun and Area lamp of the scene lights the vertices: colour x power / 100 W, falling off as
  1 / (1 + d x d) (a 200 W lamp shows a surface one metre away as its picture is; light can make it up to twice as bright), with soft shadows (--shadow-rays) and a
  lamp's own custom property ml_reach (metres after which it fades out, default 14);
  the world's colour x strength is the ambient light (or --ambient R,G,B), dimmed in corners (--ao-rays);
  a colour attribute called "Col" multiplies the result (paint dirt and stains there).
So model with real geometry: a big flat wall needs loop cuts (a vertex every metre or so) to show a pool of light.
--cell METRES (default 6) cuts large objects into pieces of that size, so the game can leave out what is not in
view and pick its lights per piece.
"""
import json
import math
import sys

import bmesh
import bpy
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree


def arguments():
    import argparse
    ap = argparse.ArgumentParser(prog="export_scene.py")
    ap.add_argument("--out", required=True)
    ap.add_argument("--no-bake", action="store_true", help="vertex colours as painted (white if none)")
    ap.add_argument("--ambient", help="R,G,B of the ambient light instead of the world's")
    ap.add_argument("--shadow-rays", type=int, default=4)
    ap.add_argument("--ao-rays", type=int, default=10)
    ap.add_argument("--ao-reach", type=float, default=1.6)
    ap.add_argument("--cell", type=float, default=6.0)
    return ap.parse_args(sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else [])


def material_info(mat):
    info = {"texture": "", "pass": 1, "diffuse": 0.0, "glow": None}
    if mat is None:
        return info
    if mat.use_nodes and mat.node_tree:
        for node in mat.node_tree.nodes:
            if node.type == "TEX_IMAGE" and node.image:
                name = node.image.name
                info["texture"] = name.rsplit(".", 1)[0] if name.lower().endswith((".png", ".jpg", ".tga")) else name
                break
    info["texture"] = mat.get("ml_texture", info["texture"])
    if mat.blend_method != "OPAQUE":
        info["pass"] = 3
    info["diffuse"] = float(mat.get("ml_diffuse", 0.0))
    if "ml_glow" in mat:
        info["glow"] = float(mat["ml_glow"])
        info["diffuse"] = 0.0
    return info


def gather(depsgraph):
    """Triangles of every visible mesh: lists per (object, material)."""
    groups = []
    for source in bpy.context.scene.objects:
        if source.type != "MESH" or source.hide_render:
            continue
        ob = source.evaluated_get(depsgraph)
        mesh = ob.to_mesh()
        bm = bmesh.new()
        bm.from_mesh(mesh)
        bmesh.ops.triangulate(bm, faces=bm.faces)
        bm.transform(ob.matrix_world)
        bm.normal_update()
        uv = bm.loops.layers.uv.active
        paint = bm.loops.layers.color.get("Col") or bm.loops.layers.float_color.get("Col")
        flipped = ob.matrix_world.determinant() < 0
        by_mat = {}
        for f in bm.faces:
            loops = list(f.loops)
            if flipped:
                loops.reverse()
            rows = by_mat.setdefault(f.material_index, [])
            for l in loops:
                n = l.vert.normal if f.smooth else f.normal
                if flipped:
                    n = -n
                c = l[paint] if paint else (1.0, 1.0, 1.0, 1.0)
                t = l[uv].uv if uv else (0.0, 0.0)
                rows.append((*l.vert.co, *n, t[0], 1.0 - t[1], c[0], c[1], c[2], c[3]))
        for index, rows in sorted(by_mat.items()):
            mat = ob.material_slots[index].material if index < len(ob.material_slots) else None
            groups.append((ob.name, mat, np.array(rows, np.float64)))
        bm.free()
        ob.to_mesh_clear()
    return groups


def lamps(depsgraph):
    out = []
    for source in bpy.context.scene.objects:
        if source.type != "LIGHT" or source.hide_render:
            continue
        ob = source.evaluated_get(depsgraph)
        d = ob.data
        m = ob.matrix_world
        out.append({"pos": np.array(m.translation), "colour": np.array(d.color) * d.energy / 100.0,
                    "sun": d.type == "SUN", "dir": np.array(m.to_3x3() @ Vector((0, 0, -1))),
                    "spot": math.cos(d.spot_size / 2) if d.type == "SPOT" else None,
                    "size": max(d.shadow_soft_size, 0.01), "reach": float(ob.get("ml_reach", 14.0))})
    return out


def bake(groups, lights, ambient, a):
    """Light per vertex (r, g, b), 1 = the picture as it is."""
    verts, faces = [], []
    for _, _, rows in groups:
        base = len(verts)
        verts.extend(map(tuple, rows[:, :3]))
        faces.extend((base + i, base + i + 1, base + i + 2) for i in range(0, len(rows), 3))
    tree = BVHTree.FromPolygons(verts, faces, epsilon=0.0)
    rng = np.random.default_rng(7)
    ball = rng.normal(size=(64, 3))
    ball /= np.linalg.norm(ball, axis=1)[:, None]
    done = {}
    out = []
    for name, mat, rows in groups:
        info = material_info(mat)
        light = np.zeros((len(rows), 3))
        if info["glow"] is not None:
            light[:] = info["glow"]
            out.append(light)
            continue
        for i, r in enumerate(rows):
            key = (round(r[0], 3), round(r[1], 3), round(r[2], 3), round(r[3], 2), round(r[4], 2), round(r[5], 2))
            if key in done:
                light[i] = done[key]
                continue
            p, n = Vector(r[:3]), Vector(r[3:6])
            start = p + n * 0.02
            total = np.zeros(3)
            for L in lights:
                if L["sun"]:
                    to, dist = Vector(-L["dir"]), 1e4
                    fall = 1.0
                else:
                    to = Vector(L["pos"]) - p
                    dist = to.length
                    if dist > L["reach"] or dist < 1e-6:
                        continue
                    to /= dist
                    fall = 1.0 / (1.0 + dist * dist) * min(1.0, 2.0 * (1.0 - dist / L["reach"]))
                    if L["spot"] is not None and -to.dot(Vector(L["dir"])) < L["spot"]:
                        continue
                facing = (n.dot(to) + 0.2) / 1.2                # a little light wraps around an edge
                if facing <= 0:
                    continue
                lit = 0
                for k in range(max(a.shadow_rays, 1)):
                    if L["sun"]:
                        d, far = to, 1e4
                    else:
                        target = Vector(L["pos"]) + Vector(ball[(i * 7 + k * 13) % 64]) * (L["size"] if a.shadow_rays > 1 else 0)
                        d = target - start
                        far = d.length
                        d /= far
                    if tree.ray_cast(start, d, far - 0.03)[0] is None:
                        lit += 1
                total += L["colour"] * fall * facing * lit / max(a.shadow_rays, 1)
            open_sky = 1.0
            if a.ao_rays > 0:
                hit = 0
                for k in range(a.ao_rays):
                    d = Vector(ball[(i * 5 + k * 11) % 64])
                    if d.dot(n) < 0:
                        d = -d
                    d = (d + n * 0.4).normalized()
                    if tree.ray_cast(start, d, a.ao_reach)[0] is not None:
                        hit += 1
                open_sky = 1.0 - 0.75 * hit / a.ao_rays
            light[i] = done[key] = total + ambient * open_sky
        out.append(light)
    return out


def main():
    a = arguments()
    depsgraph = bpy.context.evaluated_depsgraph_get()
    groups = gather(depsgraph)
    world = bpy.context.scene.world
    ambient = np.array([0.25, 0.25, 0.3])
    if a.ambient:
        ambient = np.array([float(v) for v in a.ambient.split(",")])
    elif world is not None:
        strength, colour = 1.0, np.array(world.color)
        node = world.node_tree.nodes.get("Background") if world.use_nodes and world.node_tree else None
        if node:
            colour, strength = np.array(node.inputs[0].default_value[:3]), node.inputs[1].default_value
        ambient = colour * strength
    lights = [np.ones((len(rows), 3)) for _, _, rows in groups] if a.no_bake else bake(groups, lamps(depsgraph), ambient, a)
    objects, pos, nrm, col, uv = [], [], [], [], []
    count = 0
    for (name, mat, rows), light in zip(groups, lights):
        info = material_info(mat)
        scale = 128.0 / (2.0 * info["diffuse"]) if info["diffuse"] > 0 else 128.0   # 128 shows the picture as it is
        rgb = np.clip(light * rows[:, 8:11] * scale, 0, 255)
        rgba = np.concatenate([rgb, np.clip(rows[:, 11:12] * 255.0, 0, 255)], 1)
        centres = rows[:, :3].reshape(-1, 3, 3).mean(1)
        cells = np.floor(centres / a.cell).astype(int) if a.cell > 0 else np.zeros_like(centres, int)
        keys = sorted(set(map(tuple, cells)))
        for n, key in enumerate(keys):
            pick = np.repeat((cells == key).all(1), 3)
            part = rows[pick]
            piece = ".%d" % n if len(keys) > 1 else ""
            label = (name + ("." + mat.name if mat else ""))[:31 - len(piece)] + piece   # the object's own name comes first: the game finds a door's parts by it
            objects.append({"name": label, "texture": info["texture"], "pass": info["pass"], "diffuse": info["diffuse"],
                            "first": count, "count": len(part)})
            pos.append(part[:, :3]); nrm.append(part[:, 3:6]); uv.append(part[:, 6:8]); col.append(rgba[pick])
            count += len(part)
    np.savez_compressed(a.out, meta=json.dumps({"objects": objects}), pos=np.concatenate(pos).astype(np.float32),
                        nrm=np.concatenate(nrm).astype(np.float32), uv=np.concatenate(uv).astype(np.float32),
                        col=np.concatenate(col).round().astype(np.uint8))
    print("export_scene: %d object(s), %d triangle(s) -> %s" % (len(objects), count // 3, a.out))


main()
