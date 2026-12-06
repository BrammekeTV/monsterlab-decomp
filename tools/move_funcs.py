#!/usr/bin/env python3
"""Move whole hand-decompiled functions from one source file to another without changing code.

    python tools/move_funcs.py --list [FILES|GLOBS]            table: file, address, name, size (lines)
    python tools/move_funcs.py --to src/game/battle.cpp NAME_OR_0xADDR ...   [--dry-run]
    python tools/move_funcs.py --to DEST --names-file FILE      (one name or 0xADDR per line, # comments)
    python tools/move_funcs.py --count                          `// 0xADDR` markers in src/ (total, unique, duplicates)

What a move does (the function text, its `// 0xADDR` marker and the comments directly above it stay byte for byte):
  * the function leaves its source file and goes to the end of DEST, in address order, inside
    `extern "C" { }` when it was in one;
  * declarations it needs (extern globals, prototypes, structs, enums, typedefs, #defines, static helpers)
    are copied to DEST when DEST lacks them (a different declaration of the same name is an error);
    `#include` lines are copied;
  * a declaration the source no longer uses after the move is dropped from the source, and a source file with no
    function or data definition left is deleted;
  * prototypes are added for functions that DEST calls before they are defined (address order);
  * nothing in tools/ or CMake lists files (sources are globbed), so no build list changes.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MARK = re.compile(r'^\s*//\s*(0x[0-9A-Fa-f]{8})\s*$')
IDENT = re.compile(r'[A-Za-z_]\w*')


def strip_code(text):
    """Text without comments, string and char literal contents (same length not kept)."""
    out = []
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i)
            i = n if j < 0 else j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2)
            i = n if j < 0 else j + 2
            out.append(' ')
        elif c == '"':
            j = i + 1
            while j < n and text[j] != '"':
                j += 2 if text[j] == '\\' else 1
            out.append('""')
            i = j + 1
        elif c == "'":
            j = i + 1
            while j < n and text[j] != "'":
                j += 2 if text[j] == '\\' else 1
            out.append("''")
            i = j + 1
        else:
            out.append(c)
            i += 1
    return ''.join(out)


def norm(text):
    return re.sub(r'\s+', ' ', strip_code(text)).strip()


def var_same(a, b):
    """Two variable declarations that differ only in linkage (port_link resolves both spellings)."""
    ka, kb = dnorm(a), dnorm(b)
    return ka[1] == kb[1] and '(' not in ka[1]


def dnorm(u):
    """Declaration key: effective linkage + text without the `extern "C++"` prefix, BOOL spelled s32."""
    link = u.linkage or 'C++'
    t = re.sub(r'/\*.*?\*/|//.*', ' ', u.text).strip()
    m = re.match(r'extern\s*"(C\+\+|C)"\s*(?!\{)(.*)$', t, flags=re.S)
    if m:
        link, t = m.group(1), m.group(2)
    t = re.sub(r'\s+', ' ', strip_code(t)).strip()
    t = t.replace('BOOL ', 's32 ')
    t = re.sub(r'^extern ', '', t)
    return link, t


class Unit:
    def __init__(self, kind, start, end, text, linkage):
        self.kind = kind          # fn | decl | pp | comment
        self.start, self.end = start, end   # line indexes, inclusive (leading comments included)
        self.text = text
        self.linkage = linkage    # None | "C" | "C++"
        self.names = set()        # names this unit declares/defines
        self.name = None          # function name
        self.addr = None
        self.static = False
        self.header = ''

    def code(self):
        return strip_code(self.text)


def parse(path):
    with open(path, encoding='utf-8', newline='') as f:
        src = f.read()
    crlf = '\r\n' in src
    src = src.replace('\r\n', '\n')
    lines = src.split('\n')
    # char offset of each line start
    offs = []
    o = 0
    for l in lines:
        offs.append(o)
        o += len(l) + 1
    n = len(src)

    def line_of(off):
        lo, hi = 0, len(offs) - 1
        while lo < hi:
            m = (lo + hi + 1) // 2
            if offs[m] <= off:
                lo = m
            else:
                hi = m - 1
        return lo

    units = []
    stack = []   # linkage stack
    pos = 0

    def skip_ws(p):
        while p < n and src[p] in ' \t\r\n':
            p += 1
        return p

    def scan_code_until(p, stop_at):
        """Scan from p; returns (index after unit, header_end_index_of_first_brace or None, ...)."""
        raise NotImplementedError

    while True:
        pos = skip_ws(pos)
        if pos >= n:
            break
        ls = line_of(pos)
        cur_link = stack[-1] if stack else None
        if src[pos] == '}' and stack:
            stack.pop()
            pos += 1
            # consume trailing `;` or comment on same line
            e = src.find('\n', pos)
            rest = src[pos:e if e >= 0 else n]
            pos = (e if e >= 0 else n)
            continue
        if src.startswith('//', pos) or src.startswith('/*', pos):
            if src.startswith('//', pos):
                e = src.find('\n', pos)
                e = n if e < 0 else e
            else:
                e = src.find('*/', pos + 2)
                e = n if e < 0 else e + 2
            if units and units[-1].kind != 'comment' and units[-1].end == ls and src[offs[ls]:pos].strip():
                units[-1].end = max(units[-1].end, line_of(max(pos, e - 1)))   # trailing comment
            else:
                units.append(Unit('comment', ls, line_of(max(pos, e - 1)), src[pos:e], cur_link))
            pos = e
            continue
        if src[pos] == '#':
            e = pos
            while True:
                nl = src.find('\n', e)
                nl = n if nl < 0 else nl
                if nl > 0 and src[nl - 1] == '\\' and nl < n:
                    e = nl + 1
                    continue
                e = nl
                break
            units.append(Unit('pp', ls, line_of(max(pos, e - 1)), src[pos:e], cur_link))
            pos = e
            continue
        # code unit
        i = pos
        depth = 0
        first_brace = None
        end = None
        while i < n:
            c = src[i]
            if src.startswith('//', i):
                j = src.find('\n', i)
                i = n if j < 0 else j
                continue
            if src.startswith('/*', i):
                j = src.find('*/', i + 2)
                i = n if j < 0 else j + 2
                continue
            if c == '"':
                j = i + 1
                while j < n and src[j] != '"':
                    j += 2 if src[j] == '\\' else 1
                i = j + 1
                continue
            if c == "'":
                j = i + 1
                while j < n and src[j] != "'":
                    j += 2 if src[j] == '\\' else 1
                i = j + 1
                continue
            if c == '{':
                if first_brace is None:
                    first_brace = i
                    hdr = norm(src[pos:i])
                    m = re.match(r'^extern\s*""\s*$', hdr)  # strings stripped to ""
                    raw = re.sub(r'\s+', ' ', src[pos:i]).strip()
                    mm = re.match(r'^extern\s*"(C\+\+|C)"$', raw)
                    if depth == 0 and (mm or re.match(r'^namespace\b', hdr)):
                        stack.append(mm.group(1) if mm else (cur_link))
                        end = i + 1
                        break
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    # function body or struct/initializer end
                    hdr = norm(src[pos:first_brace])
                    is_fn = ('(' in hdr and '=' not in hdr and
                             not re.match(r'^(typedef\s+)?(struct|union|enum|class)\b', hdr) and
                             not hdr.startswith('typedef'))
                    if is_fn:
                        end = i + 1
                        break
            elif c == ';' and depth == 0:
                end = i + 1
                break
            i += 1
        if end is None:
            raise SystemExit(f'{path}: cannot parse unit at line {ls + 1}')
        if first_brace is not None and src[end - 1] == '{':
            # linkage block opener: no unit
            pos = end
            continue
        text = src[pos:end]
        u = Unit('decl', ls, line_of(end - 1), text, cur_link)
        hdr = norm(src[pos:first_brace]) if first_brace is not None and first_brace < end else None
        if hdr is not None and '(' in hdr and '=' not in hdr and not hdr.startswith('typedef') \
                and not re.match(r'^(struct|union|enum|class)\b', hdr):
            u.kind = 'fn'
            u.header = src[pos:first_brace]
            hc = strip_code(u.header)
            m = re.search(r'([A-Za-z_]\w*)\s*\(', hc)
            u.name = m.group(1) if m else None
            u.names = {u.name} if u.name else set()
            u.static = re.search(r'\bstatic\b', hc) is not None
        units.append(u)
        pos = end

    # attach comments: a comment unit directly above (adjacent line) a code unit joins it
    merged = []
    pend = []
    for u in units:
        if u.kind == 'comment':
            if pend and u.start == pend[-1].end + 1:
                pend.append(u)
            else:
                merged.extend(pend)
                pend = [u]
            continue
        if pend and pend[-1].end + 1 == u.start and u.kind in ('fn', 'decl'):
            u.start = pend[0].start
            u.text = '\n'.join(lines[u.start:u.end + 1])
            pend = []
        else:
            merged.extend(pend)
            pend = []
        merged.append(u)
    merged.extend(pend)
    units = merged

    for u in units:
        # unit text from source lines (full lines, so comments before and trailing comments stay)
        u.text = '\n'.join(lines[u.start:u.end + 1])
        if u.kind == 'fn':
            for l in lines[u.start:u.end + 1]:
                m = MARK.match(l)
                if m and u.addr is None:
                    u.addr = int(m.group(1), 16)
        if u.kind == 'decl':
            u.names = decl_names(u)
        if u.kind == 'pp':
            m = re.match(r'\s*#\s*define\s+([A-Za-z_]\w*)', u.text)
            if m:
                u.names = {m.group(1)}
    return dict(path=path, lines=lines, units=units, crlf=crlf)


def is_fnptr_var(head):
    """`void (*fp)(int)`: the first parenthesis opens the declarator, not a parameter list."""
    i = head.find('(')
    return i >= 0 and head[i + 1:].lstrip().startswith('*')


def decl_names(u):
    code = strip_code(u.text).strip()
    code = re.sub(r'^extern\s*""(\s*)', '', code) if code.startswith('extern ""') else code
    names = set()
    if re.match(r'^(typedef\s+)?(struct|union|enum|class)\b', code) or code.startswith('typedef'):
        m = re.match(r'^(?:typedef\s+)?(?:struct|union|enum|class)\s+([A-Za-z_]\w*)', code)
        if m:
            names.add(m.group(1))
        if code.startswith('typedef'):
            m = re.search(r'\(\s*\*\s*([A-Za-z_]\w*)\s*\)', code)
            if m:
                names.add(m.group(1))
            else:
                m = re.search(r'([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*$', code)
                if m:
                    names.add(m.group(1))
        if 'enum' in code.split('{')[0]:
            body = code[code.find('{') + 1:code.rfind('}')] if '{' in code else ''
            for item in body.split(','):
                m = IDENT.match(item.strip())
                if m:
                    names.add(m.group(0))
        return names
    head = code.split('=')[0]
    if is_fnptr_var(head):
        m = re.search(r'\(\s*\*\s*([A-Za-z_]\w*)', head)
        names.add(m.group(1))
        return names
    if '(' in head:
        m = re.search(r'([A-Za-z_]\w*)\s*\(', head)
        if m:
            names.add(m.group(1))
        return names
    head = re.sub(r'\[[^\]]*\]', '', head).rstrip('; \n')
    m = re.search(r'([A-Za-z_]\w*)\s*$', head)
    if m:
        names.add(m.group(1))
    return names


def idents(text):
    return set(IDENT.findall(strip_code(text)))


def is_proto(u):
    c = strip_code(u.text)
    head = c.split('=')[0]
    return u.kind == 'decl' and '(' in head and not re.match(r'\s*(typedef|struct|union|enum)\b', c) \
        and not is_fnptr_var(head)


def is_definition_data(u):
    """A variable definition (not extern, not typedef/type/proto)."""
    if u.kind != 'decl':
        return False
    c = strip_code(u.text).lstrip()
    if re.match(r'(extern\b|typedef\b|struct\b[^=;(]*[{;]|union\b|enum\b|using\b)', c) and not re.search(r'=', c.split('{')[0]):
        return False
    if is_proto(u):
        return False
    if re.match(r'static\s+const', c):
        return False   # file-local constant: copied like a helper
    return True


def all_files():
    out = []
    for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.cpp'), recursive=True) + \
            glob.glob(os.path.join(ROOT, 'src', '**', '*.c'), recursive=True):
        out.append(p)
    return sorted(out)


def count_markers():
    cnt = {}
    for p in all_files():
        with open(p, encoding='utf-8', errors='replace') as f:
            for l in f:
                m = MARK.match(l)
                if m:
                    a = int(m.group(1), 16)
                    cnt[a] = cnt.get(a, 0) + 1
    return cnt


def rel(p):
    return os.path.relpath(p, ROOT).replace('\\', '/')


def resolve_key(k):
    k = k.strip()
    if re.fullmatch(r'0[xX][0-9A-Fa-f]+', k):
        return ('addr', int(k, 16))
    return ('name', k)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--list', nargs='*', default=None)
    ap.add_argument('--count', action='store_true')
    ap.add_argument('--to')
    ap.add_argument('--names-file')
    ap.add_argument('--dry-run', action='store_true')
    ap.add_argument('keys', nargs='*')
    a = ap.parse_args()

    if a.count:
        c = count_markers()
        print(f'markers total={sum(c.values())} unique={len(c)} duplicated={sum(1 for v in c.values() if v > 1)}')
        return
    if a.list is not None:
        pats = a.list or ['src/**/draft_*.cpp', 'src/game/small_accessors_*.cpp']
        files = []
        for pat in pats:
            files += glob.glob(os.path.join(ROOT, pat), recursive=True)
        for p in sorted(set(files)):
            for u in parse(p)['units']:
                if u.kind == 'fn' and not u.static:
                    print(f'{rel(p)}\t{u.addr:#010x}' if u.addr else f'{rel(p)}\t-', u.name, u.end - u.start + 1, sep='\t')
        return
    if not a.to:
        ap.error('--to or --list or --count needed')

    keys = list(a.keys)
    if a.names_file:
        for l in open(a.names_file, encoding='utf-8'):
            l = l.split('#')[0].strip()
            if l:
                keys.append(l)
    wanted = [resolve_key(k) for k in keys]
    dest_path = os.path.join(ROOT, a.to) if not os.path.isabs(a.to) else a.to

    before = count_markers()
    srcs = {}
    for p in all_files():
        if p == dest_path or os.path.abspath(p) == os.path.abspath(dest_path):
            continue
        srcs[p] = None   # parse lazily by text search first

    # find units
    found = {}   # key -> (path, unit)
    parsed = {}
    for p in srcs:
        with open(p, encoding='utf-8', errors='replace') as f:
            txt = f.read()
        hit = False
        for kind, v in wanted:
            if kind == 'addr' and (f'0x{v:08X}'.lower() in txt.lower()):
                hit = True
            if kind == 'name' and re.search(r'\b' + re.escape(v) + r'\b', txt):
                hit = True
        if not hit:
            continue
        P = parse(p)
        parsed[p] = P
        for u in P['units']:
            if u.kind != 'fn' or u.static:
                continue
            for kind, v in wanted:
                if (kind == 'addr' and u.addr == v) or (kind == 'name' and u.name == v and u.addr):
                    key = (kind, v)
                    if key in found:
                        raise SystemExit(f'{key} defined twice: {rel(found[key][0])} and {rel(p)}')
                    found[key] = (p, u)
    missing = [k for k in wanted if k not in found]
    if missing:
        print('not found (no marked definition):', missing)
    if not found:
        raise SystemExit(1)

    if os.path.exists(dest_path):
        D = parse(dest_path)
    else:
        D = dict(path=dest_path, lines=[], units=[], crlf=False)
    dest_names = set()
    dest_fn = {}
    dest_decl = {}
    for u in D['units']:
        dest_names |= u.names
        if u.kind == 'fn':
            dest_fn[u.name] = u
        if u.kind in ('decl', 'pp') or (u.kind == 'fn' and u.static):
            for nm in u.names:
                dest_decl.setdefault(nm, []).append(u)
    dest_includes = {u.text.strip() for u in D['units'] if u.kind == 'pp' and re.match(r'\s*#\s*include', u.text)}

    moved_by_src = {}
    for key, (p, u) in found.items():
        moved_by_src.setdefault(p, []).append(u)
    moved_fns = [u for _, u in found.values()]
    for u in moved_fns:
        if u.name in dest_fn:
            raise SystemExit(f'{u.name} already defined in destination')

    new_decls = []       # (source path, unit) copied to dest, in discovery order
    new_keys = set()     # normalized text for dedup
    errors = []
    used_from_src = {}   # src path -> set of unit ids to drop later

    def need_closure(p, P, roots):
        """Units of source P (decls/pp/static fns) needed by root units, transitively."""
        by_name = {}
        for u in P['units']:
            if u.kind in ('decl', 'pp') or (u.kind == 'fn' and u.static):
                for nm in u.names:
                    by_name.setdefault(nm, []).append(u)
        need = []
        seen = set()
        work = [idents(r.text) - r.names if r.kind == 'fn' else idents(r.text) for r in roots]
        work_ids = set().union(*work) if work else set()
        queue = list(work_ids)
        done_ids = set()
        while queue:
            nm = queue.pop()
            if nm in done_ids:
                continue
            done_ids.add(nm)
            for du in by_name.get(nm, []):
                if id(du) in seen or du in roots:
                    continue
                seen.add(id(du))
                need.append(du)
                queue.extend(idents(du.text) - du.names)
        return need

    drop = {}   # path -> set of Unit objects to remove from source (moved functions + now-unused decls)
    appended_decls = []  # (unit, from path)
    for p, us in moved_by_src.items():
        P = parsed[p]
        need = need_closure(p, P, us)
        need.sort(key=lambda x: x.start)
        drop.setdefault(p, set()).update(us)
        for du in need:
            if du.kind == 'pp' and re.match(r'\s*#\s*include', du.text):
                continue
            if is_definition_data(du):
                errors.append(f'{rel(p)}: {sorted(du.names)} is a data definition used by the moved code (move by hand)')
                continue
            if du.kind == 'decl' and du.names and du.names <= {m.name for m in moved_fns}:
                drop[p].add(du)      # the function itself is defined in the destination
                continue
            clash = [x for nm in du.names for x in dest_decl.get(nm, [])]
            if clash:
                if any(dnorm(x) == dnorm(du) or var_same(x, du) for x in clash):
                    pass
                else:
                    errors.append(f'{rel(p)}: {sorted(du.names)} declared differently in destination: '
                                  f'{dnorm(du)!r} vs {[dnorm(x) for x in clash]}')
            else:
                k = dnorm(du)
                dup_var = any(du.names & x.names and var_same(x, du) for x, _ in appended_decls)
                if k not in new_keys and not dup_var:
                    new_keys.add(k)
                    appended_decls.append((du, p))
                # a helper copy from a second source with the same name but different text
            drop[p].add(du)
    # same name from two sources with different text
    seen_nm = {}
    for du, p in appended_decls:
        for nm in du.names:
            if nm in seen_nm and dnorm(seen_nm[nm]) != dnorm(du) and not var_same(seen_nm[nm], du):
                errors.append(f'{nm}: {dnorm(seen_nm[nm])!r} vs {dnorm(du)!r} ({rel(p)})')
            seen_nm[nm] = du
    if errors:
        print('\n'.join(errors))
        raise SystemExit('conflicts: resolve by hand')

    # includes
    inc_new = []
    for p in moved_by_src:
        for u in parsed[p]['units']:
            if u.kind == 'pp' and re.match(r'\s*#\s*include', u.text):
                t = u.text.strip()
                if t not in dest_includes and (t, u.linkage) not in inc_new:
                    inc_new.append((t, u.linkage))

    moved_fns.sort(key=lambda u: (u.addr, u.name))
    order = {u.name: i for i, u in enumerate(moved_fns)}

    # drop declarations in sources that nothing remaining uses
    for p, P in parsed.items():
        if p not in drop:
            continue
        removed = drop[p]
        keep_units = [u for u in P['units'] if u not in removed]
        # a dropped decl/helper stays if a remaining unit mentions one of its names
        changed = True
        while changed:
            changed = False
            used = set()
            for u in keep_units:
                if u.kind in ('fn', 'decl', 'pp') and not (u.kind == 'pp'):
                    used |= idents(u.text) - (u.names if u.kind == 'fn' else set())
                if u.kind == 'decl':
                    used |= idents(u.text) - u.names
            for u in list(removed):
                if u.kind == 'fn' and u in moved_fns:
                    continue
                if u.names & used and u not in keep_units:
                    # still used by a remaining unit: keep it in the source
                    removed.discard(u)
                    keep_units.append(u)
                    changed = True

    # prototypes needed in dest: moved function calls a later moved/dest-defined function without declaration
    declared_in_dest = set(dest_names) | {nm for du, _ in appended_decls for nm in du.names}
    protos = []
    for i, u in enumerate(moved_fns):
        ids = idents(u.text) - u.names
        for v in moved_fns[i + 1:]:
            if v.name in ids and v.name not in declared_in_dest and not v.static:
                hdr = re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/|//.*', ' ', v.header)).strip()
                protos.append((v, hdr + ';'))
                declared_in_dest.add(v.name)
    # callers in dest that call moved functions are already declared in the sources they came from; ignore

    # emit dest additions
    def block(units_text, link):
        if link in ('C', 'C++'):
            return f'extern "{link}" {{\n' + '\n\n'.join(units_text) + '\n}'
        return '\n\n'.join(units_text)

    def group(items):
        """items: list of (linkage, text) -> text with consecutive same-linkage runs in one block."""
        out = []
        run = []
        cur = object()
        for link, t in items:
            if run and link != cur:
                out.append(block(run, cur))
                run = []
            cur = link
            run.append(t)
        if run:
            out.append(block(run, cur))
        return '\n\n'.join(out)

    inc_txt = '\n'.join([t for t, l in inc_new if l not in ('C', 'C++')])
    inc_c = [t for t, l in inc_new if l == 'C']
    if inc_c:
        inc_txt = (inc_txt + '\n' if inc_txt else '') + 'extern "C" {\n' + '\n'.join(inc_c) + '\n}'
    decl_items = []
    for du, p in appended_decls:
        if du.kind == 'pp':
            decl_items.append((None, du.text))
        else:
            decl_items.append((du.linkage if du.linkage else None, du.text))
    for v, pr in protos:
        decl_items.append((v.linkage, f'{pr}  // 0x{v.addr:08X}' if v.addr else pr))
    fn_items = [(u.linkage, u.text) for u in moved_fns]
    add = ''
    if inc_txt:
        add += inc_txt + '\n\n'
    if decl_items:
        add += group(decl_items) + '\n\n'
    add += group(fn_items) + '\n'

    # compose
    dest_text = '\n'.join(D['lines'])
    if dest_text and not dest_text.endswith('\n'):
        dest_text += '\n'
    if dest_text:
        dest_text += '\n'
    new_dest = dest_text + add

    # sources
    new_srcs = {}
    deleted = []
    for p, P in parsed.items():
        if p not in drop:
            continue
        rm = drop[p]
        lines = list(P['lines'])
        out = []
        marks = set()
        rng = []
        for u in rm:
            for i in range(u.start, u.end + 1):
                marks.add(i)
        # prototypes for moved functions the rest of the source still calls
        remaining0 = [u for u in P['units'] if u not in rm]
        stubs = {}
        for u in sorted(moved_by_src[p], key=lambda x: (x.addr, x.name)):
            used = False
            declared = False
            for r in remaining0:
                if u.name in r.names and r.kind == 'decl':
                    declared = True
                elif u.name in idents(r.text) and r.kind in ('fn', 'decl'):
                    used = True
            if used and not declared:
                hdr = re.sub(r'\s+', ' ', re.sub(r'/\*.*?\*/|//.*', ' ', u.header)).strip()
                tgt = next((r for r in remaining0 if r.kind == 'fn' and r.linkage == u.linkage), None)
                at = tgt.start if tgt else u.start
                stubs.setdefault(at, []).append((u.linkage, f'{hdr};  // 0x{u.addr:08X}'))
        res = []
        for i, l in enumerate(lines):
            if i in stubs:
                items = stubs[i]
                if items[0][0] in ('C', 'C++'):
                    res.append('extern "%s" {' % items[0][0])
                    res.extend(t for _, t in items)
                    res.append('}')
                else:
                    res.extend(t for _, t in items)
                res.append('')
            res.append(None if i in marks else l)
        # collapse blanks around removals
        final = []
        for i, l in enumerate(res):
            if l is None:
                if final and final[-1] is None:
                    continue
                final.append(None)
            else:
                final.append(l)
        # now treat None as one blank where neighbours are blank
        out = []
        for i, l in enumerate(final):
            if l is None:
                prev_blank = bool(out) and out[-1].strip() == ''
                nxt = final[i + 1] if i + 1 < len(final) else ''
                next_blank = nxt is None or nxt.strip() == ''
                if prev_blank or next_blank:
                    continue
                out.append('')
            else:
                if l.strip() == '' and out and out[-1].strip() == '' and any(
                        final[j] is None for j in range(max(0, i - 2), i)):
                    continue
                out.append(l)
        remaining = [u for u in P['units'] if u not in rm]
        has_def = any(u.kind == 'fn' or is_definition_data(u) for u in remaining)
        if not has_def:
            deleted.append(p)
        else:
            new_srcs[p] = '\n'.join(out)

    print(f'move {len(moved_fns)} functions -> {rel(dest_path)}; copy {len(appended_decls)} declarations, '
          f'{len(protos)} prototypes, {len(inc_new)} includes; delete {len(deleted)} files; '
          f'{len(new_srcs)} sources shrink')
    if a.dry_run:
        for p in deleted:
            print('  delete', rel(p))
        return
    nl = '\r\n' if D.get('crlf') else '\n'
    os.makedirs(os.path.dirname(dest_path), exist_ok=True)
    with open(dest_path, 'w', encoding='utf-8', newline='') as f:
        f.write(new_dest.replace('\n', nl))
    for p, t in new_srcs.items():
        crlf = parsed[p]['crlf']
        with open(p, 'w', encoding='utf-8', newline='') as f:
            f.write(t.replace('\n', '\r\n') if crlf else t)
    for p in deleted:
        os.remove(p)
    after = count_markers()
    print('markers before', sum(before.values()), 'unique', len(before), '-> after', sum(after.values()), 'unique', len(after))
    if before != after:
        raise SystemExit('MARKER COUNT CHANGED')


if __name__ == '__main__':
    main()
