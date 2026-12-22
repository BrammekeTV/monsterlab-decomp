#!/usr/bin/env python3
"""UI widget fields the game reads from the file that the PC loader may not convert.

The loader (src/port/sir_loader.cpp) converts a widget of shared_ui.sir field by field, from hand-written
schemas: "the fields the code reads". A widget class nobody wrote a schema for keeps its words big-endian,
and nothing fails: the particle effect widgets (kind 2, sub-kind 3) kept their effect hash at +0x140 that way,
SpawnEffectAt found no effect with the swapped hash, and none of the 143 effects of the menus was ever shown.

For every widget class (the vtable UIScreen_FixupNode installs for a kind / sub-kind) this lists the fields behind
the common part (+0x13C and up) that
  - a method of the class, or a function it hands its object to (two levels), reads as a word, half or float, and
  - hold data in the widgets of that class in the real shared_ui.sir (a field that is zero in every widget
    reads the same in either byte order).
Each such field must be converted by the loader, or be written by the game before it is read. Reviewed fields
go in tools/ui_fields_check_ok.txt (`vtable +0xOFF  reason`); the tool prints what is left.

Needs the asm in build/RM7P4F/asm and the game data (MONSTERLAB_DATA, or orig/RM7P4F here or in the main checkout).
Usage: python tools/ui_fields_check.py [-v]      (exit code 1 if candidates are found; -v lists reviewed ones too)
"""
import collections, glob, os, re, struct, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import vcall_check as V      # noqa: E402
import sir_decoder as S      # noqa: E402

OK = os.path.join(ROOT, 'tools', 'ui_fields_check_ok.txt')
BASE = 0x13C
# (kind, sub-kind) -> vtable, as UIScreen_FixupNode installs them (kinds 2 and 3 have the sub-kind at +0x13C).
CLASSES = {
    (0, -1): 'gUIElementGroupVtable', (1, -1): 'gUITextVtable',
    (2, 0): 'gUIImageVtable', (2, 1): 'gUIEntityVtable', (2, 2): 'gUIModelVtable', (2, 3): 'gUIParticleEffectVtable', (2, 4): 'gUISlideshowVtable',
    (3, 0): 'gUISliderScaledTypeVtable', (3, 1): 'gUISliderIndicatorTypeVtable', (3, 2): 'gUISliderPalleteMapTypeVtable',
    (4, -1): 'gUIGridVtable', (5, -1): 'gUIGridHighlightVtable', (6, -1): 'gUIGridItemVtable',
}
LOAD = {'lwz': 4, 'lhz': 2, 'lha': 2, 'lfs': 4, 'lfd': 8, 'lwzu': 4, 'lmw': 4, 'lwzx': 4}   # lbz: a byte needs no conversion
VOLATILE = ['r0'] + ['r%d' % i for i in range(3, 13)]


def functions():
    fn = {}
    for f in glob.glob(os.path.join(ROOT, 'build', 'RM7P4F', 'asm', '*text*.s')):
        t = open(f, encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^\.fn (\w+),.*?\n(.*?)^\.endfn', t, re.M | re.S):
            fn[m.group(1)] = [re.sub(r'/\*.*?\*/\s*', '', l).strip() for l in m.group(2).split('\n')
                              if l.strip() and not l.startswith(('.', '#'))]
    return fn


def scan(fn, name, depth, acc, seen):
    """Loads through the object pointer (r3 on entry and its copies), in file order; follows calls that pass it on."""
    if name in seen or name not in fn:
        return
    seen.add(name)
    alias = {'r3'}
    for l in fn[name]:
        m = re.match(r'(\S+)\s*(.*)', l)
        if not m:
            continue
        op, a = m.group(1), [x.strip() for x in m.group(2).split(',')]
        if op == 'mr' and len(a) == 2:
            (alias.add if a[1] in alias else alias.discard)(a[0])
            continue
        mm = re.match(r'(-?0x[0-9A-Fa-f]+|-?\d+)\((r\d+)\)', a[-1]) if a and a[-1] else None
        if mm and mm.group(2) in alias and (op in LOAD or op.startswith('st')):
            off = int(mm.group(1), 0)
            if off >= BASE:
                acc[off].add(('read ' if op in LOAD else 'write ') + name)
        if op == 'bl':
            if a[0].startswith(('_savegpr', '_restgpr', '_savefpr', '_restfpr')):
                continue
            if 'r3' in alias and depth > 0:
                scan(fn, a[0], depth - 1, acc, seen)
            alias.difference_update(VOLATILE)
        elif op == 'bctrl':
            alias.difference_update(VOLATILE)
        elif not op.startswith(('st', 'cmp', 'b')) and a and re.fullmatch(r'r\d+', a[0]):
            alias.discard(a[0])           # any other instruction that writes the register


def find_data():
    roots = [os.environ.get('MONSTERLAB_DATA'), os.path.join(ROOT, 'orig', 'RM7P4F')]
    r = subprocess.run(['git', 'rev-parse', '--path-format=absolute', '--git-common-dir'], cwd=ROOT, capture_output=True, text=True)
    if r.returncode == 0 and r.stdout.strip():
        roots.append(os.path.join(os.path.dirname(r.stdout.strip()), 'orig', 'RM7P4F'))
    for root in roots:
        p = root and os.path.join(root, 'files', 'streams', 'shared_ui.sir')
        if p and os.path.exists(p):
            return p
    return None


def widgets(path):
    """(kind, sub-kind) -> list of the bytes of each widget from +0x13C on (up to 0x200 bytes)."""
    out = collections.defaultdict(list)
    for s in S.read_archive(path)[1]:
        sec = s['data']
        if len(sec) < 0x140:
            continue
        u = lambda o: struct.unpack_from('>I', sec, o)[0]
        base = u(0x100) & 0xFFFF0000
        inz = lambda v, n=1: base <= v and v + n <= base + len(sec)
        ss = u(0x100)
        if not inz(ss, 0x40):
            continue

        def lst(a):
            if not inz(a, 0x14):
                return []
            n, d = u(a - base), u(a - base + 0x10)
            return [u(d - base + i * 4) for i in range(n)] if 0 < n <= 4096 and inz(d, n * 4) else []
        seen, stack = set(), []
        table = u(ss - base + 0x28)
        nodes, seen_n = ([u(table - base)] if inz(table, 0xC) else []), set()
        while nodes:
            n = nodes.pop()
            if not inz(n, 0x14) or n in seen_n:
                continue
            seen_n.add(n)
            stack.append((u(n - base + 4), True))
            nodes += [u(n - base + 0xC), u(n - base + 0x10)]
        while stack:
            w, screen = stack.pop()
            if not inz(w, BASE) or w in seen:
                continue
            seen.add(w)
            o = w - base
            kind = u(o + 0x60)
            sub = u(o + 0x13C) if kind in (2, 3) and inz(w, 0x140) else -1
            if not screen:
                out[(kind, sub)].append(sec[o + BASE:o + BASE + 0x200])
            stack += [(u(o + 0x120), False), (u(o + 0x124), False), (u(o + 0x130), False)]
            if kind == 3 and inz(w, 0x160):
                stack += [(v, False) for v in lst(u(o + 0x15C))]
            if kind == 4 and inz(w, 0x1C0):
                stack += [(u(o + 0x1B4), False)] + [(v, False) for v in lst(u(o + 0x1BC))]
            if kind == 5 and inz(w, 0x194):
                stack.append((u(o + 0x190), False))
            if kind == 2 and sub == 4 and inz(w, 0x16C):
                stack += [(u(o + 0x164), False), (u(o + 0x168), False)]
            if screen and inz(w, 0x150):
                n, names = u(o + 0x13C), u(o + 0x140)
                if n < 4096 and inz(names, n * 4):
                    stack += [(u(names - base + i * 4), False) for i in range(n)]
    return out


def main():
    verbose = '-v' in sys.argv[1:]
    data = find_data()
    if not os.path.isdir(os.path.join(ROOT, 'build', 'RM7P4F', 'asm')) or data is None:
        print('ui_fields_check: needs build/RM7P4F/asm and the game data (shared_ui.sir); skipped')
        return 0
    ok = {}
    if os.path.exists(OK):
        for l in open(OK, encoding='utf-8'):
            t = l.split('#')[0].split(None, 2)
            if len(t) >= 2:
                ok[(t[0], int(t[1], 16))] = t[2].strip() if len(t) > 2 else ''
    fn, vt, ws = functions(), V.vtables(), widgets(data)
    bad = 0
    for key in sorted(CLASSES):
        lbl = CLASSES[key]
        acc, seen = collections.defaultdict(set), set()
        for _, f in sorted(vt.get(lbl, {}).items()):
            scan(fn, f, 2, acc, seen)
        mine = ws.get(key, [])
        for off in sorted(acc):
            readers = sorted({x.split()[1] for x in acc[off] if x.startswith('read')})
            if not readers:
                continue
            vals = [struct.unpack_from('>I', w, off - BASE)[0] for w in mine if len(w) >= off - BASE + 4]
            used = sum(1 for v in vals if v)
            if used == 0:
                continue
            why = ok.get((lbl, off))
            if why is not None and not verbose:
                continue
            bad += why is None
            sample = collections.Counter(v for v in vals if v).most_common(3)
            print('%s kind %d%s +0x%X: %d of %d widgets hold data (%s); read by %s%s' % (
                lbl, key[0], ' sub-kind %d' % key[1] if key[1] >= 0 else '', off, used, len(vals),
                ' '.join('%08X' % v for v, _ in sample), ' '.join(readers[:4]), '   [ok: %s]' % why if why is not None else ''))
    print('ui_fields_check: %d candidate(s)' % bad)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
