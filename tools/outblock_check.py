#!/usr/bin/env python3
"""Local blocks handed to a callee that reads or writes more than the C gave them.

CodeWarrior reserves the stack for what the callee really fills; a draft only sees how the caller uses the
result. `fn_801A9114` reads one float of the vector a widget's scale getter (second vtable, slot 0x40) returns
through its first argument, so the draft declared `f32 sp8` and passed `&sp8`: the getter wrote three floats,
on the PC over the saved register and the return address (the game crashed the first time a menu particle
effect emitted). The reverse is `CollisionShapes_SweepSegment`: one word passed where the callee reads three.

From the asm: how far each function reads and writes through each pointer argument (offset + width of the
loads and stores through r3..r10 and their copies, plus what it hands on to its own callees).
From the C: every call that passes `&local` or a local array, with the size of that local.
  - direct calls by name;
  - virtual calls through a UI widget's second vtable (`*(u8**)(w + 0x138) + 0xNN`): the largest extent
    among the functions in that slot of the widget vtables.
Lists the calls whose callee goes beyond the local. Candidates only: a callee that takes a pointer into a
larger object (the C passes the address of its first field on purpose) is a false positive; reviewed ones go in
tools/outblock_check_ok.txt (`caller callee  reason`).
Usage: python tools/outblock_check.py [-v] [--reads]   (writes only by default; exit code 1 on candidates)
"""
import collections, glob, os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import vcall_check as V          # noqa: E402
import check_protos as cp        # noqa: E402
import param_kind_check as pk    # noqa: E402

OK = os.path.join(ROOT, 'tools', 'outblock_check_ok.txt')
LOAD = {'lwz': 4, 'lhz': 2, 'lha': 2, 'lbz': 1, 'lfs': 4, 'lfd': 8}
STORE = {'stw': 4, 'sth': 2, 'stb': 1, 'stfs': 4, 'stfd': 8}
ARGS = ['r%d' % i for i in range(3, 11)]
VOLATILE = ['r0'] + ['r%d' % i for i in range(3, 13)]
UI_VTABLES = ['gUIElementGroupVtable', 'gUITextVtable', 'gUIImageVtable', 'gUIEntityVtable', 'gUIModelVtable', 'gUIParticleEffectVtable', 'gUISlideshowVtable',
              'gUISliderScaledTypeVtable', 'gUISliderIndicatorTypeVtable', 'gUISliderPalleteMapTypeVtable', 'gUISliderVtable', 'gUIGridVtable', 'gUIGridHighlightVtable', 'gUIGridItemVtable']
SIZES = {'f32': 4, 's32': 4, 'u32': 4, 'int': 4, 'BOOL': 4, 'float': 4, 's16': 2, 'u16': 2, 'u8': 1, 's8': 1, 'char': 1, 'bool': 1,
         'f64': 8, 's64': 8, 'u64': 8, 'double': 8, 'Vec3': 12, 'Quat': 16, 'Scalar': 4, 'Vec2': 8, 'Vec4': 16}
BIG = 0x400       # an "offset" beyond this is an address, not a field


def functions():
    fn = {}
    for f in glob.glob(os.path.join(ROOT, 'build', 'RM7P4F', 'asm', '*text*.s')):
        t = open(f, encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^\.fn (\w+),.*?\n(.*?)^\.endfn', t, re.M | re.S):
            fn[m.group(1)] = [re.sub(r'/\*.*?\*/\s*', '', l).strip() for l in m.group(2).split('\n')
                              if l.strip() and not l.startswith('#')]
    return fn


def extents(fn):
    """name -> {arg index: [read extent, write extent]} for the pointer arguments, straight-line approximation:
    a register stops standing for the argument when it is written, and at every label all copies but the
    callee-saved ones made in the entry block are dropped."""
    own = {}
    calls = collections.defaultdict(list)          # name -> [(callee, {callee arg index: own arg index})]
    for name, lines in fn.items():
        alias = {r: i for i, r in enumerate(ARGS)}
        saved = {}
        ext = collections.defaultdict(lambda: [0, 0])
        entry = True
        for l in lines:
            if l.startswith('.L') or l.endswith(':'):
                alias = dict(saved)                # after a branch target only the saved copies are certain
                entry = False
                continue
            m = re.match(r'(\S+)\s*(.*)', l)
            if not m:
                continue
            op, a = m.group(1), [x.strip() for x in m.group(2).split(',')]
            if op == 'mr' and len(a) == 2:
                if a[1] in alias:
                    alias[a[0]] = alias[a[1]]
                    if entry and int(a[0][1:]) >= 14:
                        saved[a[0]] = alias[a[1]]
                else:
                    alias.pop(a[0], None)
                    saved.pop(a[0], None)
                continue
            mm = re.match(r'(-?0x[0-9A-Fa-f]+|-?\d+)\((r\d+)\)', a[-1]) if a and a[-1] else None
            if (op in LOAD or op in STORE) and mm:
                if mm.group(2) in alias:
                    off = int(mm.group(1), 0)
                    if 0 <= off < BIG:
                        w = LOAD.get(op) or STORE[op]
                        e = ext[alias[mm.group(2)]]
                        k = 0 if op in LOAD else 1
                        e[k] = max(e[k], off + w)
                if op in LOAD and re.fullmatch(r'r\d+', a[0]):
                    alias.pop(a[0], None)
                    saved.pop(a[0], None)
                continue
            if op == 'bl' and a and a[0].startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
                continue                           # register save helpers, not calls
            if op in ('bl', 'b') and a and re.fullmatch(r'[A-Za-z_]\w*', a[0]) and not a[0].startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
                if a[0] in fn:
                    calls[name].append((a[0], {j: alias[r] for j, r in enumerate(ARGS) if r in alias}))
                if op == 'bl':
                    for r in VOLATILE:
                        alias.pop(r, None)
                continue
            if op == 'bctrl':
                for r in VOLATILE:
                    alias.pop(r, None)
                continue
            if op.startswith('b'):
                entry = False
                continue
            if a and re.fullmatch(r'r\d+', a[0]) and not op.startswith(('st', 'cmp')):
                alias.pop(a[0], None)
                saved.pop(a[0], None)
        own[name] = {i: e for i, e in ext.items()}
    for _ in range(3):                             # what a function hands on counts as its own
        for name, cl in calls.items():
            for callee, amap in cl:
                for j, i in amap.items():
                    ce = own.get(callee, {}).get(j)
                    if ce:
                        e = own[name].setdefault(i, [0, 0])
                        e[0], e[1] = max(e[0], ce[0]), max(e[1], ce[1])
    return own


DECL = re.compile(r'^[ \t]*(?:const\s+)?(' + '|'.join(SIZES) + r')\s+([^;()=]+);', re.M)
CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(([^;{}]*)\)\s*;')
VCALL = re.compile(r'\(\s*(\w+)\s*\+\s*(0x[0-9A-Fa-f]+)\s*\)\s*\)\s*\(([^;{}]*)\)\s*;')


def split_args(a):
    out, depth, cur = [], 0, ''
    for ch in a:
        depth += ch in '(['
        depth -= ch in ')]'
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def c_functions():
    for f in glob.glob(os.path.join(ROOT, 'src', '*', '*.cpp')):
        if os.sep + 'port' + os.sep in f or os.sep + 'leaf' + os.sep in f:
            continue
        raw = open(f, encoding='utf-8', errors='replace').read().replace('\r', '')
        marks = [(m.start(), m.group(1)) for m in re.finditer(r'^// 0x([0-9A-Fa-f]{8})[ \t]*$', raw, re.M)]
        for i, (pos, addr) in enumerate(marks):
            end = marks[i + 1][0] if i + 1 < len(marks) else len(raw)
            body = cp.strip_comments(raw[pos:end])
            m = re.search(r'^[A-Za-z_][\w \t\*:<>"]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', body, re.M)
            if not m:
                continue
            depth, k = 1, m.end()
            while k < len(body) and depth:           # the function's own braces: helpers behind it are not its body
                depth += (body[k] == '{') - (body[k] == '}')
                k += 1
            yield os.path.relpath(f, ROOT).replace(os.sep, '/'), raw.count('\n', 0, pos) + 1, m.group(1), body[m.end():k]


def local_sizes(body):
    loc = {}
    for m in DECL.finditer(body):
        base = SIZES[m.group(1)]
        for d in m.group(2).split(','):
            d = d.strip()
            mm = re.fullmatch(r'(\*?)\s*(\w+)\s*((?:\[\s*\w+\s*\])*)', d)
            if not mm or mm.group(1):
                continue
            n = 1
            dims = re.findall(r'\[\s*(\w+)\s*\]', mm.group(3))
            try:
                for x in dims:
                    n *= int(x, 0)
            except ValueError:
                continue
            loc[mm.group(2)] = (base * n, bool(dims))
    return loc


def passed_local(arg, loc):
    """(name, size) when the argument is the address of a whole local: `&x`, `(T*)&x`, or an array `x` / `(T*)x`."""
    a = re.sub(r'^(\(\s*(?:const\s+)?\w+\s*\*+\s*\)\s*)+', '', arg).strip()
    m = re.fullmatch(r'&\s*(\w+)', a)
    if m and m.group(1) in loc:
        return m.group(1), loc[m.group(1)][0]
    m = re.fullmatch(r'(\w+)', a)
    if m and m.group(1) in loc and loc[m.group(1)][1]:
        return m.group(1), loc[m.group(1)][0]
    return None


def main():
    args = sys.argv[1:]
    reads = '--reads' in args
    verbose = '-v' in args
    if not os.path.isdir(os.path.join(ROOT, 'build', 'RM7P4F', 'asm')):
        print('outblock_check: needs build/RM7P4F/asm; skipped')
        return 0
    ok = set()
    if os.path.exists(OK):
        for l in open(OK, encoding='utf-8'):
            t = l.split('#')[0].split()
            if len(t) >= 2:
                ok.add((t[0], t[1]))
    fn = functions()
    ext = extents(fn)
    # The C may call a function by another name than the asm has (fn_ADDR against a later name, or the reverse).
    addr = {}
    for f in glob.glob(os.path.join(ROOT, 'build', 'RM7P4F', 'asm', '*text*.s')):
        for m in re.finditer(r'^\.fn (\w+),[^\n]*\n/\* ([0-9A-F]{8}) ', open(f, encoding='utf-8', errors='replace').read(), re.M):
            addr[int(m.group(2), 16)] = m.group(1)
    for l in open(os.path.join(ROOT, 'config', 'RM7P4F', 'symbols.txt'), encoding='utf-8', errors='replace'):
        m = re.match(r'(\w+)\s*=\s*\.text:0x([0-9A-Fa-f]+);', l)
        if m and int(m.group(2), 16) in addr:
            a = int(m.group(2), 16)
            for alias in (m.group(1), 'fn_%08X' % a):
                if alias not in ext and addr[a] in ext:
                    ext[alias] = ext[addr[a]]
    sigs = pk.scan()
    vt = V.vtables()
    slot_ext = {}
    for lbl in UI_VTABLES:
        for off, f in vt.get(lbl, {}).items():
            for i, e in ext.get(f, {}).items():
                cur = slot_ext.setdefault(off, {}).setdefault(i, [0, 0, f, f])
                if e[0] > cur[0]:
                    cur[0], cur[2] = e[0], f
                if e[1] > cur[1]:
                    cur[1], cur[3] = e[1], f
    bad = 0
    for path, line, name, body in c_functions():
        loc = local_sizes(body)
        if not loc:
            continue
        ui = dict((m.group(1), 1) for m in re.finditer(r'(\w+)\s*=\s*\*\s*\(\s*u8\s*\*\*\s*\)\s*\(\s*\w+\s*\+\s*0x138\s*\)', body))
        sites = []
        for m in CALL.finditer(body):
            callee = m.group(1)
            if callee in ext and callee in sigs:
                kinds = sigs[callee][0][0]
                sites.append((callee, split_args(m.group(2)), kinds, ext[callee], None))
        for m in VCALL.finditer(body):
            pre = body[max(0, m.start() - 160):m.start()]
            if m.group(1) in ui or '0x138' in pre[pre.rfind(';') + 1:]:
                off = int(m.group(2), 16)
                if off in slot_ext:
                    sites.append(('slot 0x%X of a widget' % off, split_args(m.group(3)), None, slot_ext[off], off))
        for callee, cargs, kinds, e, slot in sites:
            reg = 0
            for j, arg in enumerate(cargs):
                if kinds is not None:
                    if j >= len(kinds):
                        break
                    if kinds[j] != 'int':
                        continue                      # floats travel in f1..f8, 64-bit values are not handled
                elif not re.search(r'[&*a-zA-Z_]', arg) or re.fullmatch(r'[\w.]*[fF]arg\w*|-?[\d.]+f?', arg):
                    continue
                pl = passed_local(arg, loc)
                ee = e.get(reg)
                reg += 1
                if not pl or not ee:
                    continue
                r, w = ee[0], ee[1]
                over_w, over_r = w > pl[1], r > pl[1]
                if not (over_w or (reads and over_r)):
                    continue
                key = (name, callee.split()[0] if slot is None else 'slot_0x%X' % slot)
                if key in ok and not verbose:
                    continue
                bad += key not in ok
                who = '' if slot is None else ' (%s)' % (ee[3] if over_w else ee[2])
                print('%s:%d %s: `%s` is %d bytes, %s%s %s' % (
                    path, line, name, pl[0], pl[1], callee, who,
                    ('writes %d' % w if over_w else 'reads %d' % r) + ('   [ok]' if key in ok else '')))
    print('outblock_check: %d candidate(s)' % bad)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
