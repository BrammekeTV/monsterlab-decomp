#!/usr/bin/env python3
"""Fields the C reads or writes with another width or sign than the asm.

A draft that reads `*(u32*)(p + 0x10)` where the original has `lbz r0, 0x10(r3)` works on the Wii
only by accident (or not at all); on the PC, where the loader converts every column by its own
type, a wider read takes the neighbouring fields along and a narrower one takes the other end of
the word. The same for sign: `lha` is an `s16`, `lhz` a `u16`.

From the asm: every displacement a function loads or stores through, with the width and the
load's sign (`lbz/stb` 1, `lhz/lha/sth` 2, `lwz/stw` 4, `lfs/stfs` float, `lfd/stfd` double;
stack and small-data accesses are left out, like C accesses to a local block; a displacement reached through `addi rX, rY, A`
counts for A + d as well). From the C: every `*(T*)(expr + OFF)` in the function with the
`// 0xADDR` marker.

Reported:
  WIDER    the C accesses OFF with a wider integer than any access the asm makes there
  NARROWER the C accesses OFF with a narrower integer; the asm only has wider accesses covering it
           (fine when the original copies the record to the stack first: then tools/subword_check.py
           is the judge; listed only with -v unless the asm never reads a sub-word from the stack)
  SIGN     the C reads `u16` where the asm only has `lha` there, or `s16` where it only has `lhz`
           and the function has no `extsh`; `s8` where the function has no `extsb`
Candidates only: check each against sh tools/dump.sh <name>. Reviewed ones go in
tools/field_width_check_ok.txt as `function offset` (hex) with the reason after a `#`.
Options: -v also the NARROWER entries with a stack copy; names limit the report to those functions.
"""
import re, glob, sys, os
BS = chr(92)
LO, HI = 0x80006B40, 0x8022FEC4
W = {'lbz': (1, 'u'), 'lbzu': (1, 'u'), 'stb': (1, ''), 'stbu': (1, ''),
     'lhz': (2, 'u'), 'lhzu': (2, 'u'), 'lha': (2, 's'), 'lhau': (2, 's'), 'sth': (2, ''), 'sthu': (2, ''),
     'lwz': (4, 'u'), 'lwzu': (4, 'u'), 'stw': (4, ''), 'stwu': (4, ''),
     'lfs': (4, 'f'), 'stfs': (4, 'f'), 'lfsu': (4, 'f'), 'stfsu': (4, 'f'),
     'lfd': (8, 'f'), 'stfd': (8, 'f')}
CT = {'u8': (1, 'u'), 's8': (1, 's'), 'char': (1, 's'), 'bool': (1, 'u'), 'u16': (2, 'u'), 's16': (2, 's'),
      'u32': (4, 'u'), 's32': (4, 's'), 'int': (4, 's'), 'BOOL': (4, 's'), 'f32': (4, 'f'), 'f64': (8, 'f')}


def read_asm():
    fns = {}
    for path in glob.glob('build/RM7P4F/asm/*.s'):
        cur = None
        for line in open(path, encoding='utf-8', errors='replace'):
            if line.startswith('.fn '):
                cur = {'name': line[4:].split(',')[0], 'acc': {}, 'addi': set(), 'ops': set(), 'stacksub': False,
                       'idx': set(), 'addr': None}
                continue
            if line.startswith('.endfn'):
                if cur and cur['addr'] is not None:
                    fns[cur['addr']] = cur
                cur = None
                continue
            if not cur:
                continue
            m = re.search(r'^/\* ([0-9A-F]{8}) .*\*/\s+(\w+)\s*(.*)$', line)
            if not m:
                continue
            if cur['addr'] is None:
                cur['addr'] = int(m.group(1), 16)
            op, args = m.group(2), m.group(3).strip()
            cur['ops'].add(op)
            if op in W:
                m2 = re.match(r'\w+, (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', args)
                if m2:
                    off, base = int(m2.group(1), 0), m2.group(2)
                    if base == 'r1':
                        if W[op][0] < 4 and op[0] == 'l':
                            cur['stacksub'] = True
                        continue
                    if base in ('r13', 'r2'):
                        continue
                    cur['acc'].setdefault(off, set()).add((W[op][0], W[op][1], op[0] == 'l'))
                    if op.endswith('u'):  # update form: the base moves on by the displacement
                        cur['addi'].add(off)
            elif op in ('addi', 'subi'):
                m2 = re.match(r'r\d+, (r\d+), (-?0x[0-9a-f]+|-?\d+)$', args)
                if m2 and m2.group(1) not in ('r1', 'r13', 'r2'):
                    v = int(m2.group(2), 0)
                    cur['addi'].add(-v if op == 'subi' else v)
            elif op in ('li',):
                m2 = re.match(r'r\d+, (-?0x[0-9a-f]+|-?\d+)$', args)
                if m2:
                    cur['addi'].add(int(m2.group(1), 0))
            elif re.match(r'(l|st)(bz|ha|hz|wz|b|h|w|fs|fd)u?x$', op):
                k = op.rstrip('x')
                k = k[:-1] if k.endswith('u') and k not in W else k
                if k in W:
                    cur['idx'].add(W[k][0])
    return fns


ACC = re.compile(r'\*\s*\(\s*(?:const\s+)?(\w+)\s*(\**)\s*\*\s*\)\s*\(')


def c_accesses(body):
    """(offset, width, kind, is_read_guess, text) for every *(T*)(expr + OFF) with a literal OFF."""
    out = []
    for m in ACC.finditer(body):
        t, stars = m.group(1), m.group(2)
        i = m.end()
        depth = 1
        j = i
        while j < len(body) and depth:
            c = body[j]
            if c == '(':
                depth += 1
            elif c == ')':
                depth -= 1
            j += 1
        expr = body[i:j - 1]
        m2 = re.search(r'\+\s*(0x[0-9A-Fa-f]+|\d+)\s*$', expr)
        if not m2:
            continue
        # the literal must be at the top level of the expression
        pre = expr[:m2.start()]
        if pre.count('(') != pre.count(')'):
            continue
        off = int(m2.group(1), 0)
        # a block on the function's own stack is not a field of game data
        mb = re.match(r'\s*&?\s*(\w+)\s*$', pre)
        if mb and re.search(r'\b\w+\s+%s\s*(\[|;|=\s*\{)' % re.escape(mb.group(1)), body):
            continue
        if stars:
            w, k = 4, 'u'
        elif t in CT:
            w, k = CT[t]
        else:
            continue
        rest = body[j:j + 4].lstrip()
        is_store = rest.startswith('=') and not rest.startswith('==')
        out.append((off, w, k, not is_store, body[m.start():j]))
    return out


def c_functions():
    for p in glob.glob('src/**/*.cpp', recursive=True):
        q = p.replace(BS, '/')
        if '/leaf/' in q or '/port/' in q:
            continue
        L = open(p, encoding='utf-8', errors='replace').read().split('\n')
        i = 0
        while i < len(L):
            m = re.match(r'// (0x[0-9A-Fa-f]{8})\s*$', L[i])
            if m:
                j = i + 1
                while j < len(L) and j < i + 14 and not (re.match(r'^[A-Za-z_]', L[j]) and '(' in L[j]):
                    j += 1
                if j < len(L) and j < i + 14:
                    k = j
                    while k < len(L) and L[k] != '}':
                        k += 1
                    if not L[j].rstrip().endswith(';'):
                        yield int(m.group(1), 16), q, j + 1, '\n'.join(L[j:k])
                    i = j
            i += 1


def main():
    verbose = '-v' in sys.argv
    names = [a for a in sys.argv[1:] if not a.startswith('-')]
    ok = set()
    okp = os.path.join(os.path.dirname(__file__), 'field_width_check_ok.txt')
    if os.path.exists(okp):
        for l in open(okp, encoding='utf-8'):
            l = l.split('#')[0].split()
            if len(l) >= 2:
                ok.add((l[0], int(l[1], 16)))
    asm = read_asm()
    n = 0
    for addr, path, line, body in sorted(c_functions()):
        if not (LO <= addr < HI) or addr not in asm:
            continue
        a = asm[addr]
        if names and a['name'] not in names:
            continue
        # every displacement the asm can reach: direct, and through one addi
        reach = {}
        for off, s in a['acc'].items():
            reach.setdefault(off, set()).update(s)
            for ad in a['addi']:
                reach.setdefault(off + ad, set()).update(s)
        seen = set()
        for off, w, k, is_read, text in c_accesses(body):
            if k == 'f' or (a['name'], off) in ok or (off, w, k) in seen:
                continue
            seen.add((off, w, k))
            here = reach.get(off, set())
            widths = {x[0] for x in here}
            kind = None
            if w in widths:
                if w == 2 and is_read:
                    loads = {x[1] for x in here if x[0] == 2 and x[2] and x[1] in 'us'}
                    if k == 'u' and loads == {'s'}:
                        kind = 'SIGN   asm lha'
                    elif k == 's' and loads == {'u'} and 'extsh' not in a['ops']:
                        kind = 'SIGN   asm lhz, no extsh'
                elif w == 1 and is_read and k == 's' and 'extsb' not in a['ops'] and t_is_s8(text):
                    kind = 'SIGN   no extsb'
            elif w in a['idx'] and not widths:
                continue
            elif widths and max(widths) < w:
                kind = 'WIDER  asm %s' % '/'.join(str(x) for x in sorted(widths))
            elif not widths:
                cover = [o for o in a['acc'] if o < off and any(o + x[0] > off for x in a['acc'][o])]
                if cover and (verbose or not a['stacksub']):
                    kind = 'NARROWER asm reads +0x%X wider' % max(cover)
                else:
                    continue
            elif min(widths) > w:
                if verbose or not a['stacksub']:
                    kind = 'NARROWER asm %s' % '/'.join(str(x) for x in sorted(widths))
            if kind:
                n += 1
                print('%s:%d %s +0x%X %s: %s' % (path, line, a['name'], off, kind, text))
    print('%d candidates' % n)


def t_is_s8(text):
    return re.match(r'\*\s*\(\s*s8', text) is not None


if __name__ == '__main__':
    main()
