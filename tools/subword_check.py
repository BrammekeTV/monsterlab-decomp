#!/usr/bin/env python3
"""Sub-word reads of copied records: fields that sit in the other half on a little-endian PC.

CodeWarrior often copies a whole table row to the stack word by word and then reads one byte or
half of a copied word (lwz/stw ... then lha/lhz/lbz OFF(r1)). On the Wii that is the s16 or u8
column at row offset word+OFF. C that reads the 32-bit word and narrows it instead, e.g.
(s16)word, word >> 16 or word & 0xFF, gets the neighbouring column on the PC, where the
loader has converted each column by its own type (docs/loader.md).

For every such read this prints the record offset and reports the function when its C body never
mentions that offset. Default: only functions whose body also narrows a value with a cast, shift
or mask (the pattern of every bug found so far). -v: all of them (mostly helpers and typed structs).
Candidates only: check each against sh tools/dump.sh <name>. Needs the asm in build/RM7P4F/asm.
"""
import re, glob, sys
BS = chr(92)
lo, hi = 0x80006B40, 0x8022FEC4
res = {}
for path in glob.glob('build/RM7P4F/asm/*.s'):
    fn = None
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\.fn (\w+),', line)
        if m:
            fn = m.group(1); regsrc = {}; slot = {}; sub = set(); hits = []; continue
        if line.startswith('.endfn'):
            if fn and hits: res[fn] = hits
            fn = None; continue
        if not fn: continue
        m = re.search(r'\*/\s+(\w+)\s+(.*)$', line)
        if not m: continue
        op, args = m.group(1), m.group(2).strip()
        addr = line[3:11]
        m2 = re.match(r'(r\d+), (-?0x[0-9a-f]+|-?\d+)\((r\d+)\)', args)
        if m2:
            reg, off, base = m2.group(1), int(m2.group(2), 0), m2.group(3)
            if op == 'lwz':
                regsrc[reg] = off if base != 'r1' else None
            elif op == 'stw' and base == 'r1':
                slot[off] = regsrc.get(reg)
            elif op in ('sth', 'stb') and base == 'r1':
                sub.add(off & ~3)
            elif op in ('lha', 'lhz', 'lbz') and base == 'r1':
                w = off & ~3
                if w in slot and w not in sub and slot[w] is not None:
                    hits.append((addr, op, slot[w], off - w))
                regsrc[reg] = None
            elif op.startswith('l') or op in ('addi', 'li', 'mr'):
                regsrc[reg] = None
        else:
            m3 = re.match(r'(r\d+),', args)
            if m3 and not op.startswith('st') and not op.startswith('cmp') and not op.startswith('b'):
                if op == 'lwzx':
                    regsrc[m3.group(1)] = 0
                else:
                    regsrc[m3.group(1)] = None

srcs = {}
for p in glob.glob('src/**/*.cpp', recursive=True):
    if '/leaf/' in p.replace(BS, '/'): continue
    srcs[p] = open(p, encoding='utf-8', errors='replace').read().split('\n')

def body(n):
    for p, L in srcs.items():
        for i, l in enumerate(L):
            if l.startswith('// 0x'):
                for j in range(i + 1, min(i + 14, len(L))):
                    if L[j].startswith('// 0x'): break
                    if re.match(r'^[A-Za-z_].*\b' + re.escape(n) + r'\s*\(', L[j]) and not L[j].rstrip().endswith(';'):
                        k = j
                        while k < len(L) and L[k] != '}': k += 1
                        return p.replace(BS, '/'), j + 1, '\n'.join(L[j:k])
    return None, 0, ''

out = []
for f, h in res.items():
    a = int(h[0][0], 16)
    if not (lo <= a < hi): continue
    p, ln, b = body(f)
    miss = []
    for addr, op, roff, s in h:
        fo = roff + s
        w = 1 if op == 'lbz' else 2
        pats = [r'0x0*%X\b' % fo]
        if fo < 10: pats.append(r'\+\s*%d\b' % fo)
        if not any(re.search(q, b, re.I) for q in pats):
            miss.append('%s:%s rec+0x%X (word 0x%X+%d)' % (addr, op, fo, roff, s))
    if miss:
        out.append((a, f, p, ln, miss, b))
out.sort()
verbose = '-v' in sys.argv
narrow = re.compile(r'>>\s*(16|24|8)|\((s16|u16|s8|u8)\)\s*\(?[A-Za-z_]|&\s*0x[fF]{2,4}')
n = 0
for a, f, p, ln, miss, b in out:
    if not verbose and not narrow.search(b): continue
    n += 1
    print('%s  %s:%d' % (f, p, ln))
    for m in miss[:6]: print('    ', m)
print('%d candidate function(s)%s' % (n, '' if verbose else ' (-v lists %d without a narrowing cast too)' % len(out)))
