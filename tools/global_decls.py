"""Globals of the original that the sources declare with more than one effective type.

    python tools/global_decls.py                 # summary, asm-contradicted uses first, then the risky globals
    python tools/global_decls.py --all           # every global with differing declarations, with each file
    python tools/global_decls.py NAME|0xADDR     # the declarations and uses of one global

A global the sources do not define is its original address (docs/port_runtime.md), so nothing checks that two
files agree: `u8* x` loads the word stored at the address, `u8 x[]` is the address itself, `u8 x` and `s32 x`
access different widths. Names that stand for one address (gSaveSystem, lbl_805FBBE0) are grouped.

Two reports:
  asm     a function whose C use of the global contradicts what its own asm does with the symbol (the C adds
          an offset to the address where the asm adds it to the loaded pointer or the other way round, loads
          a width the asm never loads, or takes the address where the asm only loads). These are
          bug candidates; read the asm. Needs build/RM7P4F/asm. Section-relative addressing and inlined
          code make some of them false.
  decls   globals declared in several ways, by risk: POINTER/ARRAY (one file says pointer variable, another
          array or struct object), WIDTH (different access sizes or int against float), SIGN, LINKAGE.
"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

BASE = {"u8": (1, "u"), "s8": (1, "s"), "char": (1, "s"), "unsigned char": (1, "u"), "signed char": (1, "s"),
        "bool": (1, "u"), "u16": (2, "u"), "s16": (2, "s"), "short": (2, "s"), "unsigned short": (2, "u"),
        "u32": (4, "u"), "s32": (4, "s"), "int": (4, "s"), "unsigned": (4, "u"), "unsigned int": (4, "u"),
        "long": (4, "s"), "unsigned long": (4, "u"), "BOOL": (4, "s"), "size_t": (4, "u"), "intptr_t": (4, "s"),
        "uintptr_t": (4, "u"), "ScriptValue": (4, "s"), "f32": (4, "f"), "float": (4, "f"), "f64": (8, "f"),
        "double": (8, "f"), "u64": (8, "u"), "s64": (8, "s")}
LOADS = {"lbz": (1, "i"), "stb": (1, "i"), "lbzu": (1, "i"), "stbu": (1, "i"), "lhz": (2, "i"), "lha": (2, "i"),
         "sth": (2, "i"), "lwz": (4, "i"), "stw": (4, "i"), "lwzu": (4, "i"), "stwu": (4, "i"), "lfs": (4, "f"),
         "stfs": (4, "f"), "lfd": (8, "f"), "stfd": (8, "f"),
         "lhzu": (2, "i"), "sthu": (2, "i"), "lfsu": (4, "f"), "stfsu": (4, "f")}
ADDR_OPS = {"addi", "li", "la", "subi"}
CAST = re.compile(r"\*\s*\(\s*(?:volatile\s+)?([\w ]+?\s*\**)\s*\*\s*\)\s*(\(?)\s*$")


class Decl:
    def __init__(self, name, kind, elem, linkage, path, line):
        self.name, self.kind, self.elem, self.linkage, self.path, self.line = name, kind, elem, linkage, path, line

    def text(self):
        t = {"pointer": "%s*", "array": "%s[]", "value": "%s"}[self.kind] % self.elem
        return t + (' (extern "C")' if self.linkage == "C" else "")


def load_symbols():
    by_name, by_addr = {}, {}
    for line in open(os.path.join(ROOT, "config", "RM7P4F", "symbols.txt")):
        m = re.match(r"(\S+) = \.(\w+):0x([0-9A-F]{8}); // type:object(?: size:0x([0-9A-F]+))?", line)
        if m:
            a = int(m.group(3), 16)
            by_name[m.group(1)] = a
            by_addr[a] = (m.group(1), m.group(2), int(m.group(4) or "0", 16))
    return by_name, by_addr


def blank(text):
    """Comments and string contents replaced by spaces; line structure kept. extern "C" survives."""
    def sub(m):
        s = m.group(0)
        if s in ('"C"', '"C++"'):
            return s
        return "".join(c if c == "\n" else " " for c in s)
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', sub, text, flags=re.S)


def statements(code):
    """(statement, start offset, linkage) for every `...;` at file or extern/namespace block scope."""
    stack, start, i, out = [], 0, 0, []
    other = 0                                   # depth inside function / class / initialiser braces
    for i, c in enumerate(code):
        if c == "{":
            head = code[start:i]
            m = re.search(r'extern\s+"(C(?:\+\+)?)"\s*$', head)
            if other == 0 and (m or re.search(r"\bnamespace\b[^;{}()=]*$", head)):
                stack.append(m.group(1) if m else (stack[-1] if stack else "C++"))
                start = i + 1
            else:
                stack.append(None)
                other += 1
        elif c == "}":
            if stack and stack.pop() is None:
                other -= 1
                if other == 0 and re.search(r"\)\s*(const\s*)?$", code[start:code.find("{", start)]):
                    start = i + 1               # end of a function body
            else:
                start = i + 1
        elif c == ";" and other == 0:
            out.append((code[start:i], start, stack[-1] if stack else "C++"))
            start = i + 1
    return out


def parse_decls(path, code, raw_lines, known):
    out = []
    for stmt, off, linkage in statements(code):
        s = re.sub(r"^\s*#[^\n]*$", "", stmt, flags=re.M)
        s = re.sub(r"\bORIG\([^)]*\)", " ", s).strip()
        m = re.match(r'(?:extern\s+"(C(?:\+\+)?)"\s+)?((?:(?:extern|static|const|volatile|struct|class)\s+)*)(.*)$',
                     s, flags=re.S)
        if m.group(1):
            linkage = m.group(1)
        rest = m.group(3).split("=")[0]
        if "(" in rest or "typedef" in s or "using " in s or not rest:
            continue
        t = re.match(r"((?:unsigned|signed)\s+\w+|[A-Za-z_]\w*(?:::\w+)*)((?:\s*(?:const\b)?\s*\*(?:\s*const\b)?)*)"
                     r"\s*(.*)$", rest, flags=re.S)
        if not t:
            continue
        base, stars, tail = re.sub(r"\s+", " ", t.group(1)), t.group(2).count("*"), t.group(3)
        for n, d in enumerate(tail.split(",")):
            dm = re.match(r"\s*([\s*]*)([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*$", d)
            if not dm or dm.group(2) not in known:
                continue
            depth = (stars if n == 0 else 0) + dm.group(1).count("*")
            if dm.group(3):
                kind, elem = "array", base + "*" * depth
            elif depth:
                kind, elem = "pointer", base + "*" * (depth - 1)
            else:
                kind, elem = "value", base
            line = code.count("\n", 0, off + max(stmt.find(dm.group(2)), 0)) + 1
            out.append(Decl(dm.group(2), kind, elem, linkage, path, line))
    return out


def functions(code, raw):
    """(address, name, body) for every definition under a `// 0xADDR` marker."""
    for m in re.finditer(r"^// 0x(80[0-9A-Fa-f]{6})\b[^\n]*\n", raw, flags=re.M):
        brace = code.find("{", m.end())
        if brace < 0:
            continue
        depth, i = 0, brace
        while i < len(code):
            depth += {"{": 1, "}": -1}.get(code[i], 0)
            if depth == 0:
                break
            i += 1
        head = code[m.end():brace]
        names = re.findall(r"([A-Za-z_]\w*)\s*\(", head)
        yield int(m.group(1), 16), names[0] if names else "?", code[brace:i + 1]


def load_asm():
    """function address -> symbol -> set of ('addr',) / ('offset',) / ('mem', width, 'i'|'f') for the operands
    naming the symbol, and ('static', n) / ('deref', n) for the offsets reached through the register that
    holds its address / the word loaded from it (followed in straight line order; a call forgets them)."""
    out, cur, regs = {}, None, {}
    for path in glob.glob(os.path.join(ROOT, "build", "RM7P4F", "asm", "*.s")):
        for line in open(path, encoding="utf-8", errors="replace"):
            if line.startswith((".fn ", ".endfn")):
                cur = None
                continue
            m = re.match(r"/\* ([0-9A-F]{8}) [0-9A-F]{8}  [0-9A-F ]{11} \*/\t(\S+)(?:\s+(.*))?", line)
            if not m:
                continue
            if cur is None:
                cur, regs = out.setdefault(int(m.group(1), 16), {}), {}
            op, args = m.group(2), (m.group(3) or "").strip()
            ar = [x.strip() for x in args.split(",")]
            via = re.match(r"(-?0x[0-9a-fA-F]+)\((r\d+)\)$", ar[-1])
            if via and via.group(2) in regs:
                sym, kind, base = regs[via.group(2)]
                cur[sym].add((kind, base + int(via.group(1), 16)))
            new = None
            s = re.search(r"\b([A-Za-z_]\w*)(\+0x[0-9A-Fa-f]+)?@(sda21|sda2|l|ha)\b", args)
            if s and s.group(3) != "ha":
                sym = s.group(1)
                uses = cur.setdefault(sym, set())
                if op in ADDR_OPS:
                    uses.add(("addr",))
                    if not s.group(2):
                        new = (sym, "static", 0)
                elif op in LOADS:
                    uses.add(("offset",) if s.group(2) else ("mem",) + LOADS[op])
                    if op.endswith("u"):            # update form: the register keeps the address
                        uses.add(("addr",))
                    if op == "lwz" and not s.group(2):
                        new = (sym, "deref", 0)
            elif op == "addi" and len(ar) == 3 and ar[1] in regs and re.match(r"-?0x", ar[2]):
                sym, kind, base = regs[ar[1]]
                new = (sym, kind, base + int(ar[2], 16))
                cur[sym].add((kind, new[2]))
            elif op == "mr" and len(ar) == 2 and ar[1] in regs:
                new = regs[ar[1]]
            if op in ("bl", "bctrl", "blrl"):
                for r in range(13):
                    regs.pop("r%d" % r, None)
            elif re.match(r"r\d+$", ar[0]) and not op.startswith(("st", "cmp", "b")):
                regs.pop(ar[0], None)
                if new:
                    regs[ar[0]] = new
    return out


def offset_findings(body, decl, uses):
    """Constant offsets the C adds to the global that the asm adds to the other thing."""
    if decl.kind == "value" or (decl.kind == "array" and not width_of(decl.elem)):
        return None
    mine, other = ("static", "deref") if decl.kind == "array" else ("deref", "static")
    size = width_of(decl.elem)[0] if width_of(decl.elem) else 0
    for m in re.finditer(r"(?<![\w.>:])%s\b\s*(?:\+\s*(0x[0-9a-fA-F]+|\d+)\b(?!\s*\*)|\[(0x[0-9a-fA-F]+|\d+)\])"
                         % re.escape(decl.name), body):
        cast = CAST.search(body[:m.start()])
        if cast and not cast.group(2):
            continue                        # *(T*)name + n: the offset goes on the loaded value
        n = int(m.group(1) or m.group(2), 0) * size
        if n and (other, n) in uses and (mine, n) not in uses:
            return "C adds 0x%X to the %s, asm to the %s" % (
                (n,) + (("address", "loaded value") if decl.kind == "array" else ("loaded value", "address")))
    return None


def width_of(elem):
    if elem.endswith("*"):
        return (4, "p")
    return BASE.get(elem)


def c_uses(body, decl):
    """How a function body uses the global: set of the same shapes as load_asm (without offsets)."""
    got = set()
    body = re.sub(r"\(\s*\(\s*u8\s*\*\s*\)\s*&\s*(%s)\s*\)" % re.escape(decl.name), r"", body)
    for m in re.finditer(r"(?<![\w.>:])%s\b" % re.escape(decl.name), body):
        before, after = body[:m.start()].rstrip(), body[m.end():].lstrip()
        if before.endswith("&") and not before.endswith("&&"):
            cast = CAST.search(before[:-1])
            w = width_of(cast.group(1).replace(" *", "*").strip()) if cast and not cast.group(2) else None
            got.add(("mem", w[0], "f" if w[1] == "f" else "i") if w else ("addr",))
            continue
        cast = CAST.search(before)
        if decl.kind == "array":
            if after.startswith("[") or re.search(r"(?:^|[=(,;{!&|?:<>+\-]|return)\s*\*\s*\(?\s*$", before):
                continue                        # element access: either shape is right
            if cast and not (cast.group(2) and after.startswith("+")):   # *(T*)x + n loads; *(T*)(x + n) does not
                t = cast.group(1).replace(" *", "*").strip()
                w = width_of(t)
                if w:
                    got.add(("mem", w[0], "f" if w[1] == "f" else "i"))
                continue                        # a typedef this tool does not know: nothing to compare
            got.add(("addr",))
        else:
            if re.match(r"[+-]?=(?!=)", after) is None and decl.kind == "value" and width_of(decl.elem) is None:
                continue                        # a struct object: member access, nothing to compare
            w = (4, "p") if decl.kind == "pointer" else width_of(decl.elem)
            if w:
                got.add(("mem", w[0], "f" if w[1] == "f" else "i"))
    return got


def contradiction(decl, c, a):
    mem = {u for u in a if u[0] == "mem"}
    for use in c:
        if use[0] == "mem" and use not in mem and not (decl.kind == "array" and use[1] == 4
                                                      and ("mem", 4, "i") in mem):   # punned register
            if mem:
                return "C accesses %d byte %s, asm %s" % (use[1], "float" if use[2] == "f" else "int", ", ".join(
                    "%d byte %s" % (u[1], "float" if u[2] == "f" else "int") for u in sorted(mem)))
            if decl.kind == "pointer" and a:
                return "C loads the pointer, asm only takes the address"
        if use[0] == "addr" and decl.kind == "array" and a and all(u[0] == "mem" for u in a):
            return "C takes the address, asm only loads the value"
    return None


def risk(decls, size):
    kinds = {d.kind for d in decls}
    if "pointer" in kinds and (kinds & {"array"} or any(d.kind == "value" and width_of(d.elem) is None
                                                        for d in decls)):
        return 0, "POINTER/ARRAY"
    widths = set()
    for d in decls:
        w = (4, "p") if d.kind == "pointer" else width_of(d.elem) if d.kind == "value" else None
        if w:
            widths.add((w[0], "f" if w[1] == "f" else "i"))
    if len(widths) > 1:
        return 1, "WIDTH"
    elems = {width_of(d.elem)[0] for d in decls if d.kind == "array" and width_of(d.elem)}
    if len(elems) > 1:
        return 2, "ELEMENT"
    signs = {width_of(d.elem)[1] for d in decls if d.kind == "value" and width_of(d.elem)}
    if {"s", "u"} <= signs:
        return 3, "SIGN"
    if len({d.linkage for d in decls}) > 1:
        return 5, "LINKAGE"
    if len({(d.kind, d.elem) for d in decls}) > 1:
        return 4, "OTHER"
    return None, None


def scan():
    by_name, by_addr = load_symbols()
    files = sorted(glob.glob(os.path.join(ROOT, "src", "**", "*.cpp"), recursive=True) +
                   glob.glob(os.path.join(ROOT, "src", "**", "*.h"), recursive=True) +
                   glob.glob(os.path.join(ROOT, "include", "**", "*.h"), recursive=True))
    texts = {}
    for f in files:
        raw = open(f, encoding="utf-8", errors="replace").read()
        texts[f] = raw
        for m in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]\n]*\]\s*)*;\s*(?:ORIG\(|//\s*)0x(8[0-9A-Fa-f]{7})\b", raw):
            if int(m.group(2), 16) in by_addr:
                by_name.setdefault(m.group(1), int(m.group(2), 16))
        for m in re.finditer(r"\blbl_(8[0-9A-F]{7})\b", raw):
            if int(m.group(1), 16) in by_addr:
                by_name.setdefault(m.group(0), int(m.group(1), 16))
    decls, codes = collections.defaultdict(list), {}
    for f in files:
        codes[f] = blank(texts[f])
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        for d in parse_decls(rel, codes[f], texts[f], by_name):
            decls[by_name[d.name]].append(d)
    return by_name, by_addr, decls, texts, codes


def asm_findings(by_name, by_addr, decls, texts, codes):
    asm = load_asm()
    per_file = collections.defaultdict(dict)
    header = {}
    for ds in decls.values():
        for d in ds:
            (header if d.path.endswith(".h") else per_file[d.path]).setdefault(d.name, d)
    out = []
    for f in texts:
        rel = os.path.relpath(f, ROOT).replace("\\", "/")
        if not f.endswith(".cpp") or rel.startswith("src/port/"):
            continue
        for addr, fname, body in functions(codes[f], texts[f]):
            used = asm.get(addr)
            if not used:
                continue
            for name in set(re.findall(r"\b[A-Za-z_]\w*\b", body)):
                d = per_file[rel].get(name) or header.get(name)
                if not d:
                    continue
                sym = by_addr[by_name[name]][0]
                if sym not in used:
                    continue
                why = offset_findings(body, d, used[sym]) or contradiction(d, c_uses(body, d), used[sym])
                if why:
                    out.append((by_name[name], name, d, fname, addr, why))
    return out, bool(asm)


def main():
    args = [a for a in sys.argv[1:]]
    by_name, by_addr, decls, texts, codes = scan()
    found, have_asm = asm_findings(by_name, by_addr, decls, texts, codes)
    if args and args[0] != "--all":
        a = int(args[0], 16) if args[0].startswith("0x") else by_name.get(args[0])
        if a not in decls:
            sys.exit("no declarations of " + args[0])
        print("0x%08X %s (%s, 0x%X bytes)" % ((a,) + by_addr[a]))
        for d in decls[a]:
            print("  %-34s %-20s %s:%d" % (d.text(), d.name, d.path, d.line))
        for _, name, d, fname, addr, why in found:
            if by_name[name] == a:
                print("  asm: %s 0x%08X (%s): %s" % (fname, addr, d.path, why))
        return
    ranked = []
    for a, ds in decls.items():
        r, label = risk(ds, by_addr[a][2])
        if r is not None:
            ranked.append((r, -len(ds), a, label, ds))
    ranked.sort(key=lambda x: x[:3])
    counts = collections.Counter(x[3] for x in ranked)
    print("globals declared in the sources: %d; with differing declarations: %d (%s)" % (
        len(decls), len(ranked), ", ".join("%s %d" % c for c in counts.most_common())))
    if not have_asm:
        print("no asm in build/RM7P4F/asm: the asm check was skipped")
    print("\nasm contradicts the C use: %d function(s)" % len(found))
    for a, name, d, fname, addr, why in sorted(found, key=lambda x: (x[0], x[4])):
        print("  %s (%s) in %s 0x%08X %s:%d: %s" % (name, d.text(), fname, addr, d.path, d.line, why))
    print("\nby risk:")
    for r, n, a, label, ds in ranked:
        if "--all" not in args and r > 1:
            continue
        forms = collections.Counter("%s %s" % (d.text(), d.name) for d in ds)
        print("  %-13s 0x%08X %s (0x%X): %s" % (label, a, by_addr[a][0], by_addr[a][2],
                                                "; ".join("%s x%d" % f for f in forms.most_common())))
        if "--all" in args:
            for d in ds:
                print("        %-30s %s:%d" % (d.text(), d.path, d.line))


if __name__ == "__main__":
    main()
