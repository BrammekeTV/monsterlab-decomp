"""Builds the player release: a versioned zip of the PC port, the mod tool, the sample mods and the docs.

    python tools/package_release.py [--version V] [--skip-build] [--out DIR]
    python tools/package_release.py --check ZIP_OR_FOLDER

Writes build/release/MonsterLab-PC-<version>.zip (the version defaults to `git describe`). The zip holds one
folder, MonsterLab-PC-<version>/, with:

  monsterlab.exe              the game and its launcher (no options: the launcher opens first)
  ml_modtool.exe              the mod tool (the same program under another name)
  mods/SampleMod, mods/BlackHoleHead, mods/MidnightHall, mods/Minimap
                          sample mods, made here by their scripts (no game data)
  README.md                   docs/players.md: the player guide
  VERSION.txt                 version, commit and build time
  docs/launcher.md, docs/modding.md
  licenses/                   the licenses of the third-party code the exe is built from

It never contains game data: no disc image, no extracted disc (orig/, files/, sys/, .sir, .bik, .dsp ...),
no saves, savestates, logs, texture dumps, asm dumps or monsterlab.ini. `check_tree` enforces that on the
staged folder and again on the finished zip; the package is not written when a file fails it.

Needs Python, numpy and Pillow (the black hole mod's scripts) and, unless --skip-build, MSVC (build_pc.py).
"""
import os, shutil, struct, subprocess, sys, time, zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RELEASE = os.path.join(ROOT, "build", "release")

# Files that must never be in a release, by name or by the folder they sit in.
FORBIDDEN_NAMES = ("monsterlab.ini", "game.msa", "banner.bin", "save.modparts")
FORBIDDEN_DIRS = {"orig", "save", "saves", "states", "asm", "dump", "dumps", "streams", "sys", "disc",
                  "captures", "logs", "build", "tmp", "shots", ".git"}
# What may be in the zip: the exe, plain text and JSON, pictures and parts made by the scripts.
ALLOWED_EXT = {".exe", ".md", ".txt", ".json", ".png", ".ini", ".part", ".mlm"}
MOD_MODEL_MAGIC = b"MLM1"            # a mod's own models (tools/mlm.py); an .mlm must start with it
# Disc images and game containers, by their first bytes (wrong file names do not hide them).
MAGIC = (b"PNP0", b"WBFS", b"RVZ\x01")  # the game's .sir containers, a WBFS disc, an RVZ disc
DISC_MAGIC_AT = ((0x18, b"\x5d\x1c\x9e\xa3"), (0x1c, b"\xc2\x33\x9f\x3d"))  # Wii / GameCube disc headers
MAX_FILE_BYTES = 40 * 1024 * 1024   # a disc is over a gigabyte; no picture or part of ours is near this

LICENSES = [  # (source in the repository, name in licenses/)
    ("third_party/zlib/LICENSE", "zlib-LICENSE.txt"),
    ("third_party/zstd/LICENSE", "zstd-LICENSE.txt"),
    ("third_party/imgui/LICENSE.txt", "imgui-LICENSE.txt"),
    ("third_party/bink/COPYING.LGPLv2.1", "bink-COPYING.LGPLv2.1.txt"),
    ("third_party/bink/README.md", "bink-README.txt"),
]
DOCS = ["docs/launcher.md", "docs/modding.md"]


def fail(msg):
    sys.exit("PACKAGE FAIL: " + msg)


def run(cmd):
    r = subprocess.run(cmd, cwd=ROOT)
    if r.returncode:
        fail(f"{os.path.basename(cmd[1])} exited {r.returncode}")


def version_name(arg):
    if arg:
        return arg
    try:
        v = subprocess.run(["git", "describe", "--tags", "--always", "--dirty"], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout.strip()
    except (OSError, subprocess.CalledProcessError):
        v = "dev"
    return "".join(c if c.isalnum() or c in "._-" else "_" for c in v) or "dev"


def check_tree(files):
    """files: (path inside the package, absolute path on disk). Returns the list of problems (empty = clean)."""
    problems = []
    for rel, path in files:
        parts = [p.lower() for p in rel.replace("\\", "/").split("/")]
        name = parts[-1]
        ext = os.path.splitext(name)[1]
        if name in FORBIDDEN_NAMES:
            problems.append(f"{rel}: a player's own file")
        if any(p in FORBIDDEN_DIRS for p in parts[:-1]):
            problems.append(f"{rel}: in a folder that holds game data or player files")
        if ext not in ALLOWED_EXT:
            problems.append(f"{rel}: file type {ext or '(none)'} is not in a release")
        if ext == ".asm" or name.endswith(".s"):
            problems.append(f"{rel}: an asm dump")
        if ext in (".iso", ".wbfs", ".wbf1", ".rvz", ".bik", ".dsp", ".pcm", ".sir", ".dol", ".mlst", ".thumb", ".msa"):
            problems.append(f"{rel}: game data or a save")
        size = os.path.getsize(path)
        if size > MAX_FILE_BYTES:
            problems.append(f"{rel}: {size} bytes, too big for anything in a release")
        if ext != ".exe":
            with open(path, "rb") as f:
                head = f.read(0x20)
            if ext == ".mlm" and not head.startswith(MOD_MODEL_MAGIC):
                problems.append(f"{rel}: not a model made by tools/mlm.py")
            if head.startswith(MAGIC):
                problems.append(f"{rel}: starts like a disc image or game container")
            for off, magic in DISC_MAGIC_AT:
                if len(head) >= off + 4 and head[off:off + 4] == magic:
                    problems.append(f"{rel}: has a disc header")
    return problems


def files_of(folder):
    out = []
    for dirpath, _, names in os.walk(folder):
        for n in names:
            p = os.path.join(dirpath, n)
            out.append((os.path.relpath(p, folder).replace("\\", "/"), p))
    return sorted(out)


def check_or_die(files, where):
    problems = check_tree(files)
    if problems:
        print("\n".join("  " + p for p in problems))
        fail(f"{where} holds {len(problems)} file(s) that must not be in a release")


def stage(version, out_dir, skip_build):
    if not skip_build:
        run([sys.executable, os.path.join(ROOT, "tools", "build_pc.py")])
    pc = os.path.join(ROOT, "build", "pc")
    exe, tool = os.path.join(pc, "monsterlab.exe"), os.path.join(pc, "ml_modtool.exe")
    for p in (exe, tool):
        if not os.path.exists(p):
            fail(f"{p} is missing (build it with tools/build_pc.py)")
    top = os.path.join(out_dir, f"MonsterLab-PC-{version}")
    if os.path.exists(top):
        shutil.rmtree(top)
    os.makedirs(top)
    shutil.copy2(exe, top)
    shutil.copy2(tool, top)
    # The sample mods, made by their scripts into the release's own mods folder.
    mods = os.path.join(top, "mods")
    run([sys.executable, os.path.join(ROOT, "tools", "make_sample_mod.py"), "--out", mods])
    ini = os.path.join(mods, "SampleMod", "mod.ini")   # an example for modders: players get the game's own menu and logo
    with open(ini, encoding="utf-8") as f:
        text = f.read()
    if "enabled = 1" not in text:
        fail("SampleMod's mod.ini has no 'enabled = 1' to switch off")
    with open(ini, "w", encoding="utf-8") as f:
        f.write(text.replace("enabled = 1", "enabled = 0"))
    run([sys.executable, os.path.join(ROOT, "tools", "mods", "blackhole", "build_mod.py"),
         "--out", mods, "--assets", os.path.join(out_dir, "_bh_assets")])
    shutil.rmtree(os.path.join(out_dir, "_bh_assets"), ignore_errors=True)
    run([sys.executable, os.path.join(ROOT, "tools", "mods", "midnight_hall", "build_mod.py"), "--out", mods])
    run([sys.executable, os.path.join(ROOT, "tools", "mods", "minimap", "build_mod.py"), "--out", mods])
    shutil.copy2(os.path.join(ROOT, "docs", "players.md"), os.path.join(top, "README.md"))
    os.makedirs(os.path.join(top, "docs"))
    for d in DOCS:
        shutil.copy2(os.path.join(ROOT, d), os.path.join(top, "docs", os.path.basename(d)))
    os.makedirs(os.path.join(top, "licenses"))
    for src, name in LICENSES:
        shutil.copy2(os.path.join(ROOT, src), os.path.join(top, "licenses", name))
    commit = subprocess.run(["git", "rev-parse", "--short", "HEAD"], cwd=ROOT, capture_output=True, text=True).stdout.strip()
    with open(os.path.join(top, "VERSION.txt"), "w", encoding="utf-8") as f:
        f.write(f"Monster Lab PC port {version}\ncommit {commit or 'unknown'}\n"
                f"built {time.strftime('%Y-%m-%d %H:%M', time.localtime())}\n"
                "Needs your own legally dumped disc image (ISO, WBFS or RVZ) of Monster Lab (PAL, RM7P4F).\n")
    return top


def write_zip(top, zip_path):
    base = os.path.dirname(top)
    if os.path.exists(zip_path):
        os.remove(zip_path)
    with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED) as z:
        for rel, p in files_of(top):
            z.write(p, os.path.relpath(p, base).replace("\\", "/"))


def check_zip(zip_path):
    """The same rules on the finished zip (a file can only be checked here by its name and first bytes)."""
    with zipfile.ZipFile(zip_path) as z:
        names = z.namelist()
        if not names:
            fail("the zip is empty")
        tmp = os.path.join(RELEASE, "_zipcheck")
        if os.path.exists(tmp):
            shutil.rmtree(tmp)
        os.makedirs(tmp)
        try:
            entries = []
            for n in names:
                if n.endswith("/"):
                    continue
                target = os.path.join(tmp, n)
                os.makedirs(os.path.dirname(target), exist_ok=True)
                with z.open(n) as src, open(target, "wb") as dst:
                    shutil.copyfileobj(src, dst)
                entries.append((n.split("/", 1)[1] if "/" in n else n, target))
            check_or_die(entries, zip_path)
        finally:
            shutil.rmtree(tmp, ignore_errors=True)
    return names


def main():
    argv = sys.argv[1:]
    if "--check" in argv:
        target = argv[argv.index("--check") + 1]
        if os.path.isdir(target):
            check_or_die(files_of(target), target)
        else:
            check_zip(target)
        print("CHECK OK", target)
        return
    version = version_name(argv[argv.index("--version") + 1] if "--version" in argv else None)
    out_dir = argv[argv.index("--out") + 1] if "--out" in argv else RELEASE
    os.makedirs(out_dir, exist_ok=True)
    top = stage(version, out_dir, "--skip-build" in argv)
    check_or_die(files_of(top), "the staged package")
    zip_path = os.path.join(out_dir, f"MonsterLab-PC-{version}.zip")
    write_zip(top, zip_path)
    names = check_zip(zip_path)
    print(f"zip: {zip_path} ({os.path.getsize(zip_path) // 1024} KiB, {len(names)} entries)")
    with zipfile.ZipFile(zip_path) as z:
        for info in z.infolist():
            print(f"  {info.file_size:>10}  {info.filename}")
    shutil.rmtree(top, ignore_errors=True)   # the staged folder is in the zip; keep only the zip


if __name__ == "__main__":
    main()
