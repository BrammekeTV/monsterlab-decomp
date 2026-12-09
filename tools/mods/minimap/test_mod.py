"""Minimap: is it drawn on the village map, in its corner at 16:9 and 4:3, and only with the mod?

    python tools/mods/minimap/test_mod.py [--no-build] [--keep]

Builds the mod into a temporary folder and runs the `--bench village` scenario headless (the playthrough's input to
the village map, idle there from about frame 4735) to frame 4900, three times: 16:9 with the mod, 4:3 with the mod,
16:9 with --no-mods. Passes when the log says the minimap is shown in village_level, the frame's gold is in the
top-right corner of the picture where the port puts it (at 16:9: at the edge of the wide picture, as the HUD), the
level's top-down picture was made and fills the square with many colours, the picture lines up with the paths (its
ground under the map's nodes and under the points the paths go through is at their height: the port's "terrain fits"
line), the paths have points between their nodes (they are drawn as the game walks them), the fog of war was
worked out with clear ground and thick fog, and the run without mods has
none of it there. Pictures and logs go to a temporary folder (--keep keeps it; they show the
game: never commit them). Needs the game data (MONSTERLAB_DATA or orig/RM7P4F) and Pillow. About two minutes.
"""
import os, re, shutil, subprocess, sys, tempfile

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
EXE = os.path.join(ROOT, "build", "pc", "monsterlab.exe")
FRAME = 4900
GOLD = (232, 198, 106)          # the frame's colour in minimap.json ("border")


def gold_box(path, box):
    """Pixels close to the frame's colour inside box (x0, y0, x1, y1), and their bounds."""
    im = Image.open(path).convert("RGB")
    x0, y0, x1, y1 = box
    n, bx = 0, [10 ** 6, 10 ** 6, -1, -1]
    px = im.load()
    for y in range(y0, y1):
        for x in range(x0, x1):
            r, g, b = px[x, y]
            if abs(r - GOLD[0]) < 40 and abs(g - GOLD[1]) < 40 and abs(b - GOLD[2]) < 50:
                n += 1
                bx = [min(bx[0], x), min(bx[1], y), max(bx[2], x), max(bx[3], y)]
    return n, bx


def run(tmp, tag, args, env_extra):
    shot = os.path.join(tmp, f"{tag}.png")
    log = os.path.join(tmp, f"{tag}.log")
    env = dict(os.environ, **env_extra)
    with open(log, "w", encoding="utf-8", errors="replace") as f:
        r = subprocess.run([EXE, "--bench", "village", "--no-audio", "--frames", str(FRAME), "--screenshot", shot] + args,
                           cwd=ROOT, stdout=f, stderr=subprocess.STDOUT, env=env, timeout=900)
    with open(log, encoding="utf-8", errors="replace") as f:
        text = f.read()
    return r.returncode, shot, text


def main():
    if "--no-build" not in sys.argv:
        subprocess.run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")], cwd=ROOT, check=True)
    tmp = tempfile.mkdtemp(prefix="ml_minimap_")
    mods = os.path.join(tmp, "mods")
    subprocess.run([sys.executable, os.path.join(HERE, "build_mod.py"), "--out", mods], check=True, stdout=subprocess.DEVNULL)
    bad = []
    # 1920 x 1080. The square: 120 of the 640 x 480 screen at 14 from the top and right edges, a frame of 1.5 around it.
    # 16:9: the 2D layer is narrowed by 3/4 and the group kept at the right edge: right edge at x 1888, left at 1618.
    # 4:3: the picture is 1440 x 1080 from x 240: right edge at 1649, left at 1379. Top at y 28-32 in both.
    cases = [("wide", [], (1600, 0, 1920, 330), (1880, 1897), (1608, 1625)),
             ("narrow", ["--aspect", "4:3"], (1360, 0, 1680, 330), (1640, 1658), (1370, 1387))]
    for tag, extra, box, right, left in cases:
        code, shot, log = run(tmp, tag, ["--mods", mods] + extra, {"PORT_MINIMAP_LOG": "1"})
        if code != 0:
            bad.append(f"{tag}: exit code {code}")
            continue
        if "a minimap (top-right" not in log:
            bad.append(f"{tag}: the mod's minimap.json was not read")
        if "shown  village_level" not in log:
            bad.append(f"{tag}: the minimap was never shown in village_level")
        n, bx = gold_box(shot, box)
        print(f"{tag}: {n} frame pixels, x {bx[0]}..{bx[2]} y {bx[1]}..{bx[3]}")
        if n < 800:
            bad.append(f"{tag}: the frame is not in the top-right corner ({n} pixels of its colour)")
        elif not (right[0] <= bx[2] <= right[1] and left[0] <= bx[0] <= left[1] and 24 <= bx[1] <= 36):
            bad.append(f"{tag}: the frame is at x {bx[0]}..{bx[2]}, y {bx[1]}; expected x {left}..{right}, y 28-32")
        # The level from above under the paths: its picture was made, and the square's inside is not one flat colour.
        if "terrain: village_level:" not in log:
            bad.append(f"{tag}: no top-down picture of village_level was made")
        else:
            m = re.search(r"terrain fits village_level: nodes (\d+) of (\d+) within 0\.5 \(median ([\d.-]+)\), path points (\d+) of (\d+)", log)
            if not m:
                bad.append(f"{tag}: no 'terrain fits' line: the picture was not checked against the paths")
            else:
                nn, nt, med, pn, pt = int(m[1]), int(m[2]), float(m[3]), int(m[4]), int(m[5])
                print(f"{tag}: picture fits: nodes {nn}/{nt} (median {med}), path points {pn}/{pt}")
                if nt < 20 or nn < 0.85 * nt or med > 0.3:
                    bad.append(f"{tag}: the picture does not line up with the nodes ({nn} of {nt} within 0.5, median {med})")
                if pt < 50 or pn < 0.85 * pt:
                    bad.append(f"{tag}: the paths' points are not on the picture's ground ({pn} of {pt}), or the paths have none")
        # Fog of war: worked out for the picture, with both clear ground along the paths and thick fog away from them.
        m = re.search(r"fog of war for village_level: .*?, (\d+)% clear, (\d+)% thick", log)
        if not m:
            bad.append(f"{tag}: no fog of war was worked out")
        else:
            clear, thick = int(m[1]), int(m[2])
            print(f"{tag}: fog {clear}% clear, {thick}% thick")
            if not (5 <= clear <= 60 and 20 <= thick <= 95):
                bad.append(f"{tag}: the fog is {clear}% clear and {thick}% thick: expected some of both")
        if "terrain: village_level:" in log and n >= 800:
            colours = len(set(Image.open(shot).convert("RGB").crop((bx[0] + 8, bx[1] + 8, bx[2] - 8, bx[1] + 200)).getdata()))
            print(f"{tag}: {colours} colours inside the square")
            if colours < 2000:
                bad.append(f"{tag}: the square shows {colours} colours: no picture of the level under the paths")
    code, shot, log = run(tmp, "nomods", ["--no-mods"], {})
    n, _ = gold_box(shot, (1600, 0, 1920, 330)) if code == 0 else (0, None)
    if code != 0:
        bad.append(f"no mods: exit code {code}")
    elif n >= 200:
        bad.append(f"no mods: {n} pixels of the frame's colour in the corner")
    print(f"pictures and logs: {tmp}")
    if "--keep" not in sys.argv and not bad:
        shutil.rmtree(tmp, ignore_errors=True)
    if bad:
        print("MINIMAP FAIL: " + "; ".join(bad))
        sys.exit(1)
    print("MINIMAP OK: shown in the village with the level from above lined up with the paths as walked, in the top-right corner at 16:9 and 4:3, nothing without the mod")


if __name__ == "__main__":
    main()
