#!/usr/bin/env python3
"""Declarations of one function whose parameters travel differently on the PC.

On the PowerPC ints and floats use separate registers, so `f(obj, 1.0f, 3)` and `f(obj, 3, 1.0f)` are the
same call, and a float handed to an `int` parameter still arrives. Win32 cdecl is positional: a file that
declares `void f(void*, s32, f32)` and calls a definition written `void f(void*, f32, s32)` swaps the two
values, an `f32` argument read as `s32` (or the reverse) is a reinterpreted bit pattern, and `f64`/`s64`
or a struct by value against a pointer shifts every later argument. All game functions have C linkage, so
neither the compiler nor the linker sees it (`check_protos.py` compares return types and counts only).

Lists every function whose declarations disagree in the kind of a parameter (int/pointer, f32, f64, 64-bit
int, struct by value, `...`). With the asm in build/RM7P4F/asm, `-v` adds the float registers the code
reads before its first call, to show which declaration is right.
Reviewed names go in tools/param_kind_check_ok.txt (`name  reason`).
Usage: python tools/param_kind_check.py [-v] [names...]   (exit code 1 if candidates are found)
"""
import os, re, sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_protos as cp

ROOT = cp.ROOT
OK = os.path.join(ROOT, 'tools', 'param_kind_check_ok.txt')
INT = {'u8', 's8', 'u16', 's16', 'u32', 's32', 'int', 'BOOL', 'bool', 'char', 'unsigned', 'signed', 'short',
       'long', 'size_t', 'uintptr_t', 'intptr_t', 'wchar_t', 'ScriptValue', 'StringHash', 'uint', 'ulong',
       'u_long', 'uchar', 'ushort', 'GXBool', 'OSPriority', 'DWORD', 'HWND'}
F32 = {'f32', 'float'}
F64 = {'f64', 'double'}
I64 = {'s64', 'u64', 'OSTime', 'long long', 'unsigned long long', 'int64_t', 'uint64_t'}


def split_params(a):
    a = a.strip()
    if a in ('', 'void'):
        return []
    out, depth, cur = [], 0, ''
    for ch in a:
        depth += ch in '(<'
        depth -= ch in ')>'
        if ch == ',' and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += ch
    out.append(cur)
    return [p.strip() for p in out]


def kind(p, enums):
    if p == '...':
        return '...'
    if '*' in p or '&' in p or '[' in p or '(' in p:
        return 'int'
    p = re.sub(r'\b(const|volatile|struct|enum|register)\b', ' ', p)
    toks = p.split()
    if not toks:
        return 'int'
    # the last token is the parameter name unless the type stands alone
    types = toks[:-1] if len(toks) > 1 and toks[-1] not in INT | F32 | F64 | I64 else toks
    t = ' '.join(types)
    if t in F32:
        return 'f32'
    if t in F64:
        return 'f64'
    if t in I64 or 'long long' in t:
        return 'int64'
    if all(x in INT for x in types) or t in enums:
        return 'int'
    return 'struct ' + t


def scan():
    sigs = defaultdict(list)
    enums = set()
    files = []
    for base in ('src', 'include'):
        for dp, _, fs in os.walk(os.path.join(ROOT, base)):
            if os.sep + 'port' in dp:
                continue
            for f in fs:
                if f.endswith(('.cpp', '.h', '.c', '.hpp')):
                    files.append(os.path.join(dp, f))
    texts = {}
    for path in files:
        s = cp.strip_comments(open(path, encoding='utf-8', errors='replace').read())
        texts[path] = s
        enums.update(re.findall(r'\benum\s+(?:class\s+)?(\w+)', s))
        enums.update(re.findall(r'\btypedef\s+(?:unsigned\s+|signed\s+)?(?:u8|s8|u16|s16|u32|s32|int|char|short|long|BOOL)\s+(\w+)\s*;', s))
        enums.update(re.findall(r'\btypedef\s+enum\b[^;]*?\}\s*(\w+)\s*;', s, flags=re.S))
        enums.update(re.findall(r'\btypedef\s+[^;()]*\*\s*(\w+)\s*;', s))          # pointer typedefs
        enums.update(re.findall(r'\btypedef\s+[^;]*\(\s*\*\s*(\w+)\s*\)\s*\(', s))  # function pointers
    for path, s in texts.items():
        for m in cp.DECL.finditer(s):
            name = m.group('name')
            ret = cp.norm_ret(m.group('ret'))
            if name in cp.KEYWORDS or name == 'ORIG' or ret in cp.KEYWORDS or ret.startswith(('default', 'case', 'static')) or \
                    re.search(r'\bstatic\b', s[m.start():m.start('ret')]):
                continue
            if m.group('end') == ';' and '=' in m.group('args'):
                continue
            if not re.match(r'^[A-Za-z_]', ret):
                continue
            line = s.count('\n', 0, m.start('name')) + 1
            kinds = tuple(kind(p, enums) for p in split_params(m.group('args')))
            sigs[name].append((kinds, os.path.relpath(path, ROOT).replace(os.sep, '/'), line, m.group('end') == '{'))
    return sigs


def asm_float_regs(name):
    """Float argument registers the function reads before it writes them, up to its first call."""
    d = os.path.join(ROOT, 'build', 'RM7P4F', 'asm')
    if not os.path.isdir(d):
        return None
    if not hasattr(asm_float_regs, 'idx'):
        idx = {}
        for f in os.listdir(d):
            if f.endswith('.s'):
                t = open(os.path.join(d, f), encoding='utf-8', errors='replace').read()
                for m in re.finditer(r'^\.fn (\w+),.*?\n(.*?)^\.endfn', t, re.M | re.S):
                    idx[m.group(1)] = m.group(2)
        asm_float_regs.idx = idx
    body = asm_float_regs.idx.get(name)
    if body is None:
        return None
    read, written = set(), set()
    for l in body.split('\n'):
        m = re.match(r'\s*(?:/\*.*?\*/)?\s*(\w+\.?)\s+(.*)', l)
        if not m:
            continue
        op, args = m.group(1), m.group(2)
        if op in ('bl', 'bctrl', 'blr', 'bctr', 'b'):
            break
        regs = re.findall(r'\bf(\d+)\b', args)
        if not regs:
            continue
        if op.startswith(('stf', 'fcmp')):
            srcs, dst = regs, None
        else:
            dst, srcs = regs[0], regs[1:]
        for r in srcs:
            if r not in written and 1 <= int(r) <= 8:
                read.add(int(r))
        if dst:
            written.add(dst)
    return sorted(read)


def main():
    args = sys.argv[1:]
    verbose = '-v' in args
    only = {a for a in args if not a.startswith('-')}
    ok = {}
    if os.path.exists(OK):
        for l in open(OK, encoding='utf-8'):
            l = l.split('#')[0].strip()
            if l:
                ok[l.split()[0]] = l
    sigs = scan()
    bad = 0
    for name in sorted(sigs):
        if only and name not in only:
            continue
        if name in ok and not only:
            continue
        v = sigs[name]
        diffs = set()
        ref = v[0][0]
        for kinds, *_ in v[1:]:
            for i, (a, b) in enumerate(zip(ref, kinds)):
                if a != b:
                    diffs.add(i)
        if not diffs:
            continue
        bad += 1
        print(f'{name}: parameter {", ".join(str(i + 1) for i in sorted(diffs))} differs')
        seen = set()
        for kinds, p, line, d in v:
            key = (kinds, d)
            if key in seen and not verbose:
                continue
            seen.add(key)
            print(f'    {p}:{line}  ({", ".join(kinds)}){" [def]" if d else ""}')
        if verbose:
            fr = asm_float_regs(name)
            if fr is not None:
                print(f'    asm reads float registers: {", ".join("f%d" % r for r in fr) or "none"}')
    print(f'param_kind_check: {bad} candidate(s)')
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
