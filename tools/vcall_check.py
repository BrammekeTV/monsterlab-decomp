"""Virtual calls whose arguments land in the wrong place on the PC (candidates to review).

Usage: python tools/vcall_check.py [--share N] [-v]

On the PowerPC integers and floats travel in separate registers, so two overrides of one vtable
slot may take (this, f32 dt) and (this, void* a, void* b, f32 dt) and one call site serves both.
In the Win32 build arguments are positional: the call site has one layout, and an override with
another layout reads its float from the wrong stack word (EntityTick, the camera sources of
GameCamera_BlendSources and the gesture recognisers of MotionRecognizer_Update had this). This tool lists:

  slot    vtables of one family (they share at least N slot functions, default 2) whose functions
          in one slot have C signatures with different argument layouts and a float among them.
          Either the call site must pick the signature per class (see EntityTick), or a C
          signature has a parameter the asm does not read. Subclass-only slots of unrelated
          branches show up too: check who calls the slot.
  sret    function-pointer typedefs that return a struct by value. MSVC reads such a result
          through eax after the call; an original that fills r3 is `void f(T* out, ...)` in C and
          leaves eax unset. Call those with the out-pointer signature.

Reviewed slots go in tools/vcall_check_ok.txt (`<first vtable of the family> <slot> reason`).
Needs the asm in build/RM7P4F/asm. Candidates only.
"""
import collections, glob, itertools, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools", "difftest"))
import sigs  # noqa: E402


def vtables():
    """Data objects made of function pointers: name -> {byte offset: function}."""
    vt = collections.defaultdict(dict)
    for f in sorted(glob.glob(os.path.join(ROOT, "build", "RM7P4F", "asm", "*data*.s"))):
        cur, off = None, 0
        for line in open(f, errors="ignore"):
            if line.startswith(".obj "):
                cur, off = line[5:].split(",")[0], 0
            elif line.startswith(".endobj"):
                cur = None
            elif cur:
                t = line.split()
                if not t:
                    continue
                if t[0] == ".4byte":
                    if re.match(r"^[A-Za-z_]\w*$", t[1]) and not t[1].startswith(("lbl_", "0x")):
                        vt[cur][off] = t[1]
                    off += 4
                else:
                    off = -10 ** 9          # strings and other data: not a vtable from here on
    return {k: v for k, v in vt.items() if len(v) >= 3}


def layout(args):
    return "".join("dd" if c == "d" else ("f" if c == "f" else "w") for c in args)


def main():
    share_min = int(sys.argv[sys.argv.index("--share") + 1]) if "--share" in sys.argv else 2
    verbose = "-v" in sys.argv
    ok = set()
    okfile = os.path.join(ROOT, "tools", "vcall_check_ok.txt")
    if os.path.exists(okfile):
        for line in open(okfile):
            t = line.split()
            if len(t) >= 2 and not line.startswith("#"):
                ok.add((t[0], int(t[1], 0)))

    vt = vtables()
    if not vt:
        sys.exit("no vtables found: the asm is missing (build/RM7P4F/asm)")
    sig = {e["name"]: (e["sig"], e["file"]) for e in sigs.scan() if e["sig"]}

    parent = {o: o for o in vt}

    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x

    users = collections.defaultdict(list)
    for o, d in vt.items():
        for item in d.items():
            users[item].append(o)
    shared = collections.Counter()
    for item, objs in users.items():
        if len(objs) > 80:                  # pure-virtual stubs and the like: no relation
            continue
        for a, b in itertools.combinations(objs, 2):
            shared[(a, b)] += 1
    for (a, b), n in shared.items():
        if n >= share_min:
            parent[find(a)] = find(b)
    families = collections.defaultdict(list)
    for o in vt:
        families[find(o)].append(o)

    found = 0
    for _, objs in sorted(families.items(), key=lambda x: (-len(x[1]), x[1][0])):
        if len(objs) < 2:
            continue
        objs.sort()
        slots = collections.defaultdict(lambda: collections.defaultdict(set))
        for o in objs:
            for off, fn in vt[o].items():
                if fn in sig:
                    slots[off][layout(sig[fn][0].split(":")[1])].add(fn)
        for off, by_layout in sorted(slots.items()):
            lays = list(by_layout)
            longest = max(lays, key=len)
            if not any("f" in k or "d" in k for k in lays) or all(longest.startswith(k) for k in lays):
                continue
            if (objs[0], off) in ok:
                continue
            found += 1
            print(f"slot  family of {len(objs)} vtables ({objs[0]} ...) slot 0x{off:X}:")
            for k in sorted(lays):
                fns = sorted(by_layout[k])
                shown = fns if verbose else fns[:4]
                print(f"        ({', '.join('f32' if c == 'f' else 'word' for c in k)}): "
                      + ", ".join(f"{fn} [{os.path.basename(sig[fn][1])}]" for fn in shown)
                      + (f" ... {len(fns)} in all" if len(fns) > len(shown) else ""))

    basic = r"void|bool|BOOL|char|short|int|long|unsigned|signed|float|double|size_t|[usf](8|16|32|64)|ScriptValue|\w+_t"
    td = re.compile(r"typedef\s+((?:const\s+|struct\s+)?[A-Za-z_]\w*)\s*\(\s*\*+\s*(\w+)\s*\)\s*\(")
    for f in sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True)
                    + glob.glob(os.path.join(ROOT, "include", "**", "*.h"), recursive=True)):
        if os.sep + "port" + os.sep in f or os.sep + "leaf" + os.sep in f:
            continue
        for i, line in enumerate(open(f, errors="ignore"), 1):
            m = td.search(line)
            if m and not re.fullmatch(basic, m.group(1).replace("const ", "").replace("struct ", "").strip()) \
                    and "vcall:ok" not in line:
                found += 1
                print(f"sret  {os.path.relpath(f, ROOT)}:{i} {m.group(2)} returns {m.group(1)} by value")
    print(f"vcall_check: {found} candidate(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
