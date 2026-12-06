#!/usr/bin/env python3
"""Ordered compares whose sign differs between the asm and the C.

`cmplw`/`cmplwi` followed by blt/bgt/ble/bge is an unsigned compare, `cmpw`/`cmpwi` a signed one.
A draft that declares the value `s32` where the original compares unsigned (or the other way round)
goes wrong for values from 0x80000000 on: every PC heap pointer cast to an integer, a count of -1,
a subtraction that wraps (`CharacterRepairPart` took every PC pointer for a zone number below 1000).

From the asm, per function: the ordered compares against a constant, with their sign. Left out are
compares that guard a jump table (`switch`), range checks the compiler builds itself
(`subi rX, rY, a; cmplwi rX, b` for `a <= x && x <= b`) and compares of two registers
(pointers and loop bounds: their sign follows from the C types, which this script does not parse).
From the C: every `expr < CONST`-style compare in the function with the `// 0xADDR` marker, with a
cast or `u`-suffix read as its sign when it has one.

Reported:
  UNSIGNED n  the asm compares unsigned against the constant n, and the C compares against n only
              with a signed cast or `(intptr_t)`
  SIGNED n    the asm compares signed against n, and the C compares against n only with an
              unsigned cast or a `u` suffix
  -v also: the asm has an unsigned compare against n, the C body compares against n, and the body
  has no unsigned type at all (a weak hint: the operand's declaration decides)
Candidates only: check each against sh tools/dump.sh <name>. Reviewed ones go in
tools/cmp_sign_check_ok.txt as `function constant(hex)  # reason`.
"""
import re, glob, sys, os
BS = chr(92)
LO, HI = 0x80006B40, 0x8022FEC4


def read_asm():
    fns = {}
    for path in glob.glob('build/RM7P4F/asm/*.s'):
        cur = None
        for line in open(path, encoding='utf-8', errors='replace'):
            if line.startswith('.fn '):
                cur = {'name': line[4:].split(',')[0], 'ins': [], 'addr': None}
                continue
            if line.startswith('.endfn'):
                if cur and cur['addr'] is not None:
                    fns[cur['addr']] = cur
                cur = None
                continue
            if not cur:
                continue
            m = re.search(r'^/\* ([0-9A-F]{8}) .*\*/\s+(\S+)\s*(.*)$', line)
            if not m:
                continue
            if cur['addr'] is None:
                cur['addr'] = int(m.group(1), 16)
            cur['ins'].append((m.group(2), m.group(3).strip()))
    for f in fns.values():
        uns, sig, rng = set(), set(), set()
        ins = f['ins']
        for i, (op, args) in enumerate(ins):
            if op not in ('cmplwi', 'cmpwi'):
                continue
            m = re.match(r'(?:cr\d, )?(r\d+), (-?0x[0-9a-f]+|-?\d+)$', args)
            if not m:
                continue
            reg, n = m.group(1), int(m.group(2), 0)
            made = any(re.match(r'(addi|subi|addis|subis|subf|add)$', ins[j][0]) and ins[j][1].startswith(reg + ',')
                       for j in range(max(0, i - 3), i))
            if op == 'cmplwi' and made:   # compiler-made range check, whatever uses the result
                rng.add(n)
                continue
            # the branch that uses it: the next conditional branch
            br = None
            for j in range(i + 1, min(i + 4, len(ins))):
                if re.match(r'b(lt|gt|le|ge)(lr)?[+-]?$', ins[j][0]):
                    br = j
                    break
                if ins[j][0].startswith('b') or ins[j][0].startswith('cmp'):
                    break
            if br is None:
                continue
            if op == 'cmplwi':
                # jump table guard
                if any(ins[j][0] in ('bctr',) for j in range(br, min(br + 8, len(ins)))):
                    rng.add(n)
                    continue
                # compiler-made range check: the register was just made by addi/subi/addis
                if any(re.match(r'(addi|subi|addis|subis|subf|add)$', ins[j][0]) and ins[j][1].startswith(reg + ',')
                       for j in range(max(0, i - 3), i)):
                    rng.add(n)
                    continue
                if n == 0:
                    continue
                uns.add(n)
            else:
                sig.add(n & 0xFFFFFFFF if n < 0 else n)
        f['uns'], f['sig'], f['rng'] = uns, sig, rng
    return fns


CMP = re.compile(r'(\((?:u8|u16|u32|unsigned|size_t|uintptr_t|s8|s16|s32|int|intptr_t)\)\s*)?([A-Za-z_][\w\.\[\]>\-]*|\([^()]*(?:\([^()]*\)[^()]*)*\))\s*(<=|>=|<|>)\s*(\(\s*(?:u32|s32|int)\s*\)\s*)?(-?0x[0-9A-Fa-f]+|-?\d+)([uU]?)\b')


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
    okp = os.path.join(os.path.dirname(__file__), 'cmp_sign_check_ok.txt')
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
        body_nc = re.sub(r'//[^\n]*', '', body)
        has_uns = re.search(r'\b(u8|u16|u32|unsigned|size_t|uintptr_t)\b', body_nc) is not None
        by = {}
        for m in CMP.finditer(body_nc):
            cast, lhs, op, cast2, num, suf = m.groups()
            v = int(num, 0) & 0xFFFFFFFF
            c = (cast or '').strip('() \t')
            kind = 'u' if (c in ('u8', 'u16', 'u32', 'unsigned', 'size_t', 'uintptr_t') or suf) else \
                   's' if c in ('s8', 's16', 's32', 'int', 'intptr_t') else '?'
            by.setdefault(v, []).append((kind, m.group(0)))
        for v, uses in sorted(by.items()):
            kinds = {k for k, _ in uses}
            # the asm constant may be n or n+-1 (x < n is x <= n-1)
            au = any(x in a['uns'] for x in (v, v - 1, v + 1))
            asg = any(x in a['sig'] for x in (v, (v - 1) & 0xFFFFFFFF, (v + 1) & 0xFFFFFFFF))
            what = None
            if au and not asg and kinds == {'s'}:
                what = 'UNSIGNED'
            elif asg and not au and kinds == {'u'} and v != 0 and v not in a['rng']:
                what = 'SIGNED'
            elif verbose and au and not asg and not has_uns and 'u' not in kinds:
                what = 'unsigned?'
            if what and (a['name'], v) not in ok:
                n += 1
                print('%s:%d %s %s 0x%X: %s' % (path, line, a['name'], what, v, ' | '.join(sorted({t for _, t in uses}))[:140]))
    print('%d candidates' % n)


if __name__ == '__main__':
    main()
