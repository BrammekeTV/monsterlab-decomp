"""Arguments a function hands on in their registers without naming them (candidates to review).

Usage: python tools/passthru_check.py [-v] [--virtual]

On the PowerPC a function that gets (this, name) in r3/r4 and calls another function at once does not
touch r4: the callee finds the name where the caller's caller put it. The asm of the function in the
middle never reads r4, so a draft gives it one parameter, and tools/dropped_values.py (which looks for
registers a function reads) agrees. On the PC nothing is handed on: the callee reads a stray stack
word. The font constructor UIRfFont_Init lost the font's name this way, and PathCamera_Restart the time step
of the path camera's update (a float, the same thing in f1).

For every function this walks the asm from the entry to the first call on each path and reports a call
whose callee's C signature takes an integer argument register (or f1..f8) that
  - the function did not write before the call, and
  - the function's own C signature does not have.
Direct calls, tail calls, and calls through a vtable slot when the class is known: the function sits
in a vtable itself (a method calling a slot of its own object) or it stores a vtable before the call (a
constructor). --virtual adds the other virtual calls: reported when every C function found in that
slot of any vtable takes the register (weaker: the class is unknown).

Reviewed pairs go in tools/passthru_check_ok.txt (`<function> <callee> reason`).
Needs the asm in build/RM7P4F/asm. Candidates only: the callee's C signature may have a parameter it
never reads, or the register may hold something else on that path.
"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import vcall_check as V  # noqa: E402

LO, HI = 0x80006B40, 0x8022FEC4
INS = re.compile(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  [0-9A-F ]{11} \*/\s+(\S+)\s*(.*)$")
# instructions whose first operand is read, not written
READS_FIRST = ("st", "cmp", "b", "mt", "psq_st", "twi", "tw", "dcb", "icb")


def counts(sig):
    """(integer registers, float registers) the arguments of a signature string take."""
    args = sig.split(":")[1]
    return sum(1 for c in args if c not in "fd"), sum(1 for c in args if c in "fd")


def functions():
    """name -> list of (addr, op, args, label or None)."""
    out = {}
    for path in glob.glob(os.path.join(ROOT, "build", "RM7P4F", "asm", "*.s")):
        fn, body, label = None, None, None
        for line in open(path, encoding="utf-8", errors="replace"):
            m = re.match(r"\.fn (\w+),", line)
            if m:
                fn, body, label = m.group(1), [], None
                continue
            if line.startswith(".endfn"):
                if fn and body and LO <= body[0][0] < HI:
                    out[fn] = body
                fn = None
                continue
            if fn is None:
                continue
            m = re.match(r"(\.L_[0-9A-F]+):", line)
            if m:
                label = m.group(1)
                continue
            m = INS.match(line)
            if m:
                body.append((int(m.group(1), 16), m.group(2), m.group(3).strip(), label))
                label = None
    return out


def first_calls(body, known):
    """Calls reachable from the entry without passing another call: (callee or slot, registers not written)."""
    labels = {ins[3]: i for i, ins in enumerate(body) if ins[3]}
    seen, found, todo = set(), [], [(0, frozenset(), frozenset(["r3"]))]
    while todo:
        i, written, this = todo.pop()
        while i < len(body):
            if (i, written, this) in seen:
                break
            seen.add((i, written, this))
            addr, op, args, _ = body[i]
            ops = [a.strip() for a in args.split(",")] if args else []
            base = op.rstrip("+-.")
            if base in ("bl", "bctrl", "bctr") or (base == "b" and ops and not ops[0].startswith(".L_")):
                if base in ("bl", "b"):
                    if ops[0] in known:
                        found.append((ops[0], None, written, addr, False))
                else:
                    slot, own = None, False
                    for a2, op2, ar2, _ in reversed(body[max(0, i - 12):i]):
                        m = re.match(r"r12, (0x[0-9a-f]+|\d+)\((r\d+)\)", ar2)
                        if op2 == "lwz" and m and m.group(2) == "r12" and slot is None:
                            slot = int(m.group(1), 0)
                        elif op2 == "lwz" and m and slot is not None:
                            own = m.group(2) in this           # the vtable comes from the function's own object
                            break
                        elif op2 == "addi" and slot is not None and re.match(r"r12, r12, lbl_[0-9A-F]{8}@l", ar2):
                            own = True                         # a constructor: the vtable it has just stored
                            break
                    if slot is not None:
                        found.append((None, slot, written, addr, own))
                break
            if base in ("blr", "bctr"):
                break
            if base.startswith("b") and ops and ops[-1].startswith(".L_"):
                target = labels.get(ops[-1])
                if base == "b":
                    if target is None:
                        break
                    i = target
                    continue
                if target is not None:
                    todo.append((target, written, this))
            elif ops and not base.startswith(READS_FIRST) and re.fullmatch(r"[rf]\d+", ops[0]):
                written = written | {ops[0]}
                this = (this | {ops[0]}) if base == "mr" and ops[1] in this else (this - {ops[0]})
                if base in ("lwzu", "lbzu", "lhzu", "lfsu", "lfdu") and len(ops) > 1:
                    m = re.search(r"\((r\d+)\)", ops[1])
                    if m:
                        written = written | {m.group(1)}
            elif base in ("stwu", "stbu", "sthu", "stfsu", "stfdu") and len(ops) > 1:
                m = re.search(r"\((r\d+)\)", ops[1])
                if m and m.group(1) != "r1":
                    written = written | {m.group(1)}
            i += 1
    return found


def main():
    verbose = "-v" in sys.argv
    virtual = "--virtual" in sys.argv
    ok = set()
    okfile = os.path.join(ROOT, "tools", "passthru_check_ok.txt")
    if os.path.exists(okfile):
        for line in open(okfile):
            t = line.split()
            if len(t) >= 2 and not line.startswith("#"):
                ok.add((t[0], t[1]))
    asm = functions()
    if not asm:
        sys.exit("no asm found (build/RM7P4F/asm)")
    sig = {e["name"]: (e["sig"], e["file"]) for e in V.sigs.scan() if e["sig"]}
    byslot = collections.defaultdict(set)
    vt = V.vtables()
    classes = collections.defaultdict(set)                  # function -> vtables it sits in
    for o, d in vt.items():
        for off, fn in d.items():
            classes[fn].add(o)
            if fn in sig:
                byslot[off].add(fn)
    found = 0
    for fn in sorted(asm, key=lambda n: asm[n][0][0]):
        if fn not in sig:
            continue
        ni, nf = counts(sig[fn][0])
        reported = set()
        for callee, slot, written, addr, own_obj in first_calls(asm[fn], sig):
            if callee:
                cands, what = [callee], callee
            else:
                # the class: a vtable this function stores before the call, or the vtables it sits in
                own = {m for a, op, ar, _ in asm[fn] if a < addr for m in re.findall(r"(lbl_[0-9A-F]{8})@l", ar) if m in vt}
                if not own and len(classes[fn]) <= 60:
                    own = classes[fn]
                cands = sorted({vt[o][slot] for o in own if vt[o].get(slot) in sig}) if own_obj else []
                if not cands and virtual:
                    cands = sorted(byslot.get(slot, ()))
                what = f"slot_0x{slot:X}"
            if not cands or (fn, what) in ok or what in reported:
                continue
            need_i = min(counts(sig[c][0])[0] for c in cands)
            need_f = min(counts(sig[c][0])[1] for c in cands)
            lost = [f"r{3 + k}" for k in range(ni, min(need_i, 8)) if f"r{3 + k}" not in written]
            lost += [f"f{1 + k}" for k in range(nf, min(need_f, 8)) if f"f{1 + k}" not in written]
            if not lost:
                continue
            reported.add(what)
            found += 1
            where = what if callee else f"virtual slot 0x{slot:X} ({len(cands)} functions, e.g. {cands[0]})"
            print(f"{fn} [{os.path.basename(sig[fn][1])}] at {addr:08X} -> {where}: {', '.join(lost)} handed on, "
                  f"not a parameter of {fn}")
            if verbose:
                print(f"        {fn}: {sig[fn][0]}    " + "  ".join(f"{c}: {sig[c][0]}" for c in cands[:3]))
    print(f"passthru_check: {found} candidate(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
