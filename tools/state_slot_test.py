#!/usr/bin/env python3
"""Headless test of the player's savestate slots (F5/F8 path, docs/savestates.md): `--state-key` presses
save at one frame and load at a later one; the load starts a new process, which plays on to the frame limit.
Then the slot's file is made to look like another build's: with the same layout it loads (states across
builds), with one data symbol or function moved or with --state-strict it must be refused while the game goes on.

    python tools/state_slot_test.py [--iso PATH]        (after python tools/build_pc.py)
"""
import argparse, ctypes, os, shutil, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, "build", "pc", "monsterlab.exe")
OUT = os.path.join(ROOT, "build", "state_slot_test")


def run(name, extra, iso, fast=True):
    env = dict(os.environ, MONSTERLAB_STATES=os.path.join(OUT, "slots"), MONSTERLAB_SAVE=os.path.join(OUT, "save"))
    cmd = [EXE, "--to-menu", "--no-audio", "--no-movies", "--no-ini", "--no-mods", "--res", "640x360",
           "--seconds", "300", "--screenshot", os.path.join(OUT, name + ".png"), "--screenshot-stats"] + extra
    if fast:                            # without it real time starts at frame 3300, as in the player's window
        cmd += ["--fast"]
    if iso:
        cmd += ["--iso", iso]
    r = subprocess.run(cmd, cwd=ROOT, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=600)
    log = r.stdout.decode("utf-8", "replace")
    with open(os.path.join(OUT, name + ".log"), "w", encoding="utf-8") as f:
        f.write(log)
    return r.returncode, log


HEADER = 8 * 4 + 32 + 34 * 9 * 4 + 34 + 2 + 4         # struct Header of src/port/port_state.cpp


def xpress(data, pack):
    """Windows' XPRESS-Huffman (the state's compression) through cabinet.dll."""
    cab = ctypes.WinDLL("cabinet.dll")
    h = ctypes.c_void_p()
    if pack:
        cab.CreateCompressor(4, None, ctypes.byref(h))
        out = ctypes.create_string_buffer(len(data) + 0x10000)
        got = ctypes.c_size_t()
        assert cab.Compress(h, data, len(data), out, len(out), ctypes.byref(got))
        return out.raw[:got.value]
    size, data = data
    cab.CreateDecompressor(4, None, ctypes.byref(h))
    out = ctypes.create_string_buffer(size)
    got = ctypes.c_size_t()
    assert cab.Decompress(h, data, len(data), out, size, ctypes.byref(got)) and got.value == size
    return out.raw


def other_build(src, dst, moved):
    """A copy of state src as if another build had made it: other build hash; with moved="data" one data symbol
    of its layout is at another address, with "function" one function pointer led to another function."""
    with open(src, "rb") as f:
        d = bytearray(f.read())
    build = struct.unpack_from("<I", d, 8)[0]
    struct.pack_into("<I", d, 8, build ^ 1)
    if moved:
        kind, addr, size, packed, name = struct.unpack_from("<4I16s", d, HEADER)
        assert kind == 7, "the first chunk is not the layout"
        lay = bytearray(xpress((size, bytes(d[HEADER + 32:HEADER + 32 + packed])), False))
        data, code, pointers, _ = struct.unpack_from("<4I", lay, 0)   # struct LayoutHead
        assert data > 100 and pointers > 100
        if moved == "data":                               # a data symbol in the middle: its address + 16
            at = 16 + 8 * (data // 2) + 4
            struct.pack_into("<I", lay, at, struct.unpack_from("<I", lay, at)[0] + 16)
        else:                                             # a function pointer: another function's name
            at = 16 + 8 * data + 12 * code + 8 * (pointers // 2) + 4
            struct.pack_into("<I", lay, at, struct.unpack_from("<I", lay, at)[0] ^ 1)
        new = xpress(bytes(lay), True)
        d[HEADER:HEADER + 32 + packed] = struct.pack("<4I16s", kind, addr, size, len(new), name) + new
    with open(dst, "wb") as f:
        f.write(d)


def expect(fails, name, code, log, wanted):
    if code != 0:
        fails.append(f"{name}: exit code {code}")
    at = 0
    for text in wanted:
        found = log.find(text, at)
        if found < 0:
            fails.append(f"{name}: no '{text}' (in this order) in {os.path.join(OUT, name + '.log')}")
            return
        at = found + len(text)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--iso")
    args = ap.parse_args()
    shutil.rmtree(OUT, ignore_errors=True)
    os.makedirs(os.path.join(OUT, "save"))
    fails = []
    slot = os.path.join(OUT, "slots", "slot2.mlst")

    code, log = run("roundtrip", ["--frames", "3450", "--state-key", "next@3150", "--state-key", "save@3200",
                                  "--state-key", "load@3300"], args.iso)
    expect(fails, "roundtrip", code, log, ["State 2 saved (frame 3200)", "Loading state 2... (frame 3300)",
                                           "state: loaded frame 3200", "State 2 loaded (frame 3201)",
                                           "frame limit reached (3450 frames)"])
    if log.count("Loading state") != 1:
        fails.append(f"roundtrip: the load ran {log.count('Loading state')} times")
    if not os.path.exists(slot) or not os.path.exists(slot[:-4] + "thumb"):
        fails.append("roundtrip: no slot file or picture")

    code, log = run("paced", ["--frames", "3650", "--state-key", "save@3400", "--state-key", "load@3500"], args.iso, fast=False)
    expect(fails, "paced", code, log, ["State 1 saved", "state: loaded frame", "State 1 loaded", "frame limit reached (3650 frames)"])

    if os.path.exists(slot):
        made = os.path.join(OUT, "made.mlst")
        shutil.copy2(slot, made)
        other_build(made, slot, None)                   # another build, the same layout: loads
        code, log = run("otherbuild", ["--frames", "3450", "--state-key", "next@3150", "--state-key", "load@3200"], args.iso)
        expect(fails, "otherbuild", code, log, ["Loading state 2... (frame 3200)", "same layout as this exe",
                                                "state: loaded frame 3200", "State 2 loaded (frame 3201)",
                                                "frame limit reached (3450 frames)"])
        code, log = run("strict", ["--frames", "3300", "--state-strict", "--state-key", "next@3150", "--state-key", "load@3200"], args.iso)
        expect(fails, "strict", code, log, ["Incompatible state (different build) (frame 3200)", "frame limit reached (3300 frames)"])
        # another build with something the state needs somewhere else: refused
        for name, moved, why in (("otherlayout", "data", "data symbols the state needs"),
                                 ("otherfunction", "function", "functions the state points to")):
            other_build(made, slot, moved)
            check = subprocess.run([EXE, "--check-state", slot] + (["--iso", args.iso] if args.iso else []), cwd=ROOT,
                                   capture_output=True, text=True, errors="replace", timeout=120)
            if check.returncode != 13 or why not in check.stdout:
                fails.append(f"{name}: --check-state (exit code {check.returncode}) does not say '{why}'")
            code, log = run(name, ["--frames", "3300", "--state-key", "next@3150", "--state-key", "load@3200"], args.iso)
            expect(fails, name, code, log, ["Incompatible state (different layout) (frame 3200)",
                                            "frame limit reached (3300 frames)"])

    if fails:
        print("STATE SLOT TEST FAIL\n  " + "\n  ".join(fails))
        return 1
    print(f"STATE SLOT TEST PASS: saved, loaded in a new process, another build with the same layout loaded, "
          f"--state-strict and another layout refused ({OUT})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
