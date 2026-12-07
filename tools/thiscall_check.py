"""Virtual calls on an object whose class is known: does the call site pass what that class's function takes?

Usage: python tools/thiscall_check.py [-v]

tools/vcall_check.py compares the overrides of one vtable slot with each other. This tool looks at the
call sites it can resolve: a function that sits in a vtable itself (a method) and calls a slot on its
own first parameter, and a constructor that stores a vtable into an object and then calls a slot on it.
For such a site the callee is known: the function in that slot of the same vtable(s). It reports

  args    the site's argument layout does not fit the callee's C signature and a float is involved, or
          the callee takes more arguments than the site passes. On the PowerPC a float that is still in
          f1 reaches the callee without being named (PathCamera_Restart tail-called the path camera's update
          with the 0.0f it had just stored: the draft passed nothing, and on the PC the update read its
          time step from a stray stack word). Either the site must pass it or the callee does not read it.
  return  the site reads a float result and the callee is not a float function in C, or the other way
          round (an unread x87 result stays on the register stack: see tools/vcall_check.py).

Reviewed sites go in tools/thiscall_check_ok.txt (`<caller> <slot> <callee> reason`).
Needs the asm in build/RM7P4F/asm (for the vtables). Candidates only: check them against the asm.
"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import vcall_check as V  # noqa: E402

TYPEDEF = re.compile(r"typedef\s+([\w\s\*]+?)\s*\(\s*\*\s*(\w+)\s*\)\s*\(([^)]*)\)")
# (*(T*)(*(u8**)(obj + K) + 0xNN))(first, ...   and the same with the pointer type written out
OBJ = (r"\(\*\((?:u8|void|char)\s*\*\*\)\s*\(?(?:\((?:u8|void)\s*\*\))?(\w+)(?: \+ (?:0x)?[0-9A-Fa-f]+)?\)?"
       r" \+ (0x[0-9A-Fa-f]+)\)\)\(\s*(?:\((?:u8|void)\s*\*\))?(\w+)")
SITE_TD = re.compile(r"\(\*\((\w+)\s*\*\)" + OBJ)
SITE_INLINE = re.compile(r"\(\*\(([\w\s\*]+?)\(\*\*\)\(([^)]*)\)\)" + OBJ)
VT_STORE = re.compile(r"\*\((?:void|u8)\s*\*\*\)\s*\(?\s*(\w+)(?: \+ (?:0x)?[0-9A-Fa-f]+)?\s*\)?\s*=\s*(?:\((?:void|u8)\s*\*\))?\s*&?(lbl_[0-9A-F]{8})\b")


def kinds(ret, params):
    """(return kind f/v/w, argument layout of words and floats) of a function-pointer type."""
    ret = ret.strip()
    rk = "f" if ret in ("f32", "float", "f64", "double") else ("v" if ret == "void" else "w")
    lay = ""
    for p in (x.strip() for x in params.split(",")):
        if not p or p == "void":
            continue
        if re.match(r"(const\s+)?(f32|float)\b(?!\s*\*)", p):
            lay += "f"
        elif re.match(r"(const\s+)?(f64|double)\b(?!\s*\*)", p):
            lay += "dd"
        else:
            lay += "w"
    return rk, lay


def main():
    verbose = "-v" in sys.argv
    ok = set()
    okfile = os.path.join(ROOT, "tools", "thiscall_check_ok.txt")
    if os.path.exists(okfile):
        for line in open(okfile):
            t = line.split()
            if len(t) >= 3 and not line.startswith("#"):
                ok.add((t[0], int(t[1], 0), t[2]))
    vt = V.vtables()
    if not vt:
        sys.exit("no vtables found: the asm is missing (build/RM7P4F/asm)")
    sig = {e["name"]: (e["sig"], e["file"]) for e in V.sigs.scan() if e["sig"]}
    classes = collections.defaultdict(set)              # function -> vtables it sits in
    for o, d in vt.items():
        for fn in d.values():
            classes[fn].add(o)
    names = {}
    for line in open(os.path.join(ROOT, "config", "RM7P4F", "symbols.txt")):
        m = re.match(r"(\w+) = \.\w+:0x([0-9A-F]{8})", line)
        if m:
            names[m.group(2)] = m.group(1)

    found = sites = 0
    for path in sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True)):
        if os.sep + "leaf" + os.sep in path or os.sep + "port" + os.sep in path:
            continue
        text = open(path, encoding="utf-8", errors="replace").read()
        tds = {m.group(2): kinds(m.group(1), m.group(3)) for m in TYPEDEF.finditer(text)}
        marks = [(m.start(), m.group(1)) for m in re.finditer(r"^// 0x([0-9A-Fa-f]{8})\s*$", text, re.M)]
        for k, (pos, addr) in enumerate(marks):
            body = text[pos:marks[k + 1][0] if k + 1 < len(marks) else len(text)]
            fn = names.get(addr.upper())
            if not fn:
                continue
            known = collections.defaultdict(set)        # variable -> vtables its object can have
            head = re.search(r"\n[\w\s\*]+?\b\w+\s*\(\s*(?:\w+\s*\*+|void\s*\*)\s*(\w+)", body)
            if head and fn in classes and len(classes[fn]) <= 60:
                known[head.group(1)] |= classes[fn]
            for m in VT_STORE.finditer(body):
                if m.group(2) in vt:
                    known[m.group(1)].add(m.group(2))
            if not known:
                continue
            calls = []
            for m in SITE_TD.finditer(body):
                if m.group(1) in tds:
                    calls.append((m.start(), tds[m.group(1)], m.group(2), int(m.group(3), 16), m.group(4)))
            for m in SITE_INLINE.finditer(body):
                calls.append((m.start(), kinds(m.group(1), m.group(2)), m.group(3), int(m.group(4), 16), m.group(5)))
            for at, (rk, lay), obj, slot, first in calls:
                if obj not in known or first != obj:
                    continue
                sites += 1
                line = text.count("\n", 0, pos + at) + 1
                for o in sorted(known[obj]):
                    callee = vt[o].get(slot)
                    if not callee or callee not in sig or (fn, slot, callee) in ok:
                        continue
                    crk, cargs = sig[callee][0].split(":")
                    clay = V.layout(cargs)
                    bad = []
                    if (rk == "f") != (crk in "fd"):
                        bad.append(f"return: the site reads {'a float' if rk == 'f' else 'no float'}, "
                                   f"the callee returns {'a float' if crk in 'fd' else 'none'}")
                    if ("f" in lay or "f" in clay or "d" in clay) and not (clay.startswith(lay) or lay.startswith(clay)):
                        bad.append(f"args: site ({lay}), callee ({clay})")
                    elif len(clay) > len(lay):
                        bad.append(f"args: the callee takes more: site ({lay}), callee ({clay})")
                    if bad:
                        found += 1
                        print(f"{os.path.relpath(path, ROOT)}:{line} {fn} calls slot 0x{slot:X} of {o}: "
                              f"{callee} [{os.path.basename(sig[callee][1])}]")
                        for b in bad:
                            print("        " + b)
                        if not verbose:
                            break
    print(f"thiscall_check: {found} candidate(s) at {sites} resolved call sites")
    return 0


if __name__ == "__main__":
    sys.exit(main())
