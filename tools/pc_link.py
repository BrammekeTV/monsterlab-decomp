"""The link step of tools/build_pc.py: an incremental link that stays incremental when sources are added
and that several worktrees share, so savestates of one build load into another (docs/savestates.md).

What makes the linker (link /INCREMENTAL) lay everything out again, and what is done about it:

  an object is added        the link always names the same objects: the ones of the first full link plus
                            SPARES empty ones (spareNNN.obj). A source that is new since then is linked
                            under a spare's name, a removed one leaves its object empty.
  an object differs         the compiler lays a source's statics out by a hash that includes its full path:
  between worktrees         build_pc.py compiles with /experimental:deterministic /pathmap.
  object paths change       the .ilk holds absolute paths, so every worktree links in the same folder, the
                            stage: <git common dir>/monsterlab-link/<flags>/work. A worktree keeps what it
                            linked last (objects, .ilk, exe, map) in build/pc/link, puts it in the stage,
                            links, and takes it back.
  a directive changes       the linker options inside an object (/DEFAULTLIB...) are taken out of every object
                            and kept together in directives.obj, which only changes when an option nothing had
                            before appears. port_gen.obj's /alternatename list changes with the sources, so those
                            names become ordinary symbols there, or the references are renamed.
                            (Weak externals, what /alternatename makes, crash the incremental linker.)
  an absolute symbol is new a global at its Wii address is an absolute symbol: its address is written into the
  or changes                objects that use it, and the linker does not see the symbol.
  a shared constant goes    string literals and float constants: every object keeps its own copy, so none is
                            supplied by an object that may change.
  many objects change       an object that is the same code and data as the linked one is not replaced
                            (a header change or a fresh checkout compiles everything).
  a function leaves         a stub (a symbol of port_gen.obj) that a source now defines: the linker kept the old
  port_gen.obj (or joins it)  address in objects that call it and did not change (the call then reached another
                            function's stub). Those objects are written again with a new time stamp, and after the
                            link every call of such a function is checked in the exe; one that is still wrong (a
                            function that went back into port_gen.obj) makes a link from scratch.

The baseline (<stage>/base) is the link of master: made by the first clean master checkout to build a newer
master, on top of the one before (the first link made here stands in until then). A worktree without a link of
its own starts from it, and one whose branch has taken in a newer baseline commit goes over to it once, so the
states of that master build load there.
"""
import glob, hashlib, json, msvcrt, os, re, shutil, struct, subprocess, sys, time, zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SPARES = 200                      # new sources that can come before a full link is needed
SPARE = re.compile(r"spare\d{3}\.obj$")
PRODUCTS = ("monsterlab.exe", "monsterlab.map", "monsterlab.pdb")
LINK_TIMEOUT = 900                # seconds; a link takes well under a minute, so this only stops a stuck one


# ---------------------------------------------------------------- objects
def split_directives(data):
    """-> (the object with its linker options taken out, the options)."""
    if data[:4] == b"\0\0\xff\xff":
        return data, []
    out, found = bytearray(data), []
    nsec, optsize = struct.unpack_from("<H", data, 2)[0], struct.unpack_from("<H", data, 16)[0]
    for i in range(nsec):
        h = 20 + optsize + i * 40
        if data[h:h + 8] != b".drectve":
            continue
        size, ptr = struct.unpack_from("<II", data, h + 16)
        found += re.findall(rb'(?:[^ "\0]|"[^"]*")+', data[ptr:ptr + size].replace(b"\xef\xbb\xbf", b""))
        struct.pack_into("<II", out, h + 16, 0, 0)
    return bytes(out), [d.decode("latin-1") for d in found]


def vc_environment(vcvars_call):
    """The environment vcvars sets up, with upper-case names."""
    # /u: `set` then writes UTF-16, so paths with other letters than ASCII arrive whole
    r = subprocess.run('cmd /u /c "' + vcvars_call.lstrip("@").replace(">nul 2>nul", ">nul 2>nul && set") + '"',
                       capture_output=True, timeout=LINK_TIMEOUT)
    env = {}
    for line in r.stdout.decode("utf-16-le", errors="replace").splitlines():
        name, sep, value = line.partition("=")
        if sep and name:
            env[name.upper()] = value
    if "LIB" not in env:
        sys.exit("link: vcvars32 did not set up the compiler's environment")
    return env


def library_symbols(env, directives):
    """The names the C runtime and the other libraries of the link define."""
    dirs = env["LIB"].split(";")
    wanted = {"libcmt", "libvcruntime", "libucrt", "libcpmt", "kernel32"}
    wanted |= {d.split(":", 1)[1].strip('"').lower().removesuffix(".lib") for d in directives if d.upper().startswith("/DEFAULTLIB:")}
    found = set()
    for lib in sorted(wanted):
        path = next((p for p in (os.path.join(d, lib + ".lib") for d in dirs if d) if os.path.exists(p)), None)
        if not path:
            continue
        with open(path, "rb") as f:
            if f.read(8) != b"!<arch>\n":
                continue
            size = int(f.read(60)[48:58])            # the first member lists the library's symbols
            data = f.read(size)
        count = struct.unpack_from(">I", data, 0)[0]
        found.update(n.decode("latin-1") for n in data[4 + 4 * count:].split(b"\0")[:count])
    if "memcpy" not in found and "_memcpy" not in found:
        sys.exit("link: cannot read the C runtime's libraries (LIB of vcvars32)")
    return found


def coff_symbols(data):
    """-> (offset of the symbol table, its records, the string table without its size, [(index, name, value,
    section, class)] without the aux records) of a plain COFF object."""
    symoff, nsym = struct.unpack_from("<II", data, 8)
    records = bytearray(data[symoff:symoff + nsym * 18])
    strings = bytearray(data[symoff + nsym * 18 + 4:])
    found, i = [], 0
    while i < nsym:
        raw, value, sec, _, cls, naux = struct.unpack_from("<8sIhHBB", records, i * 18)
        if raw[:4] == b"\0\0\0\0":
            o = struct.unpack_from("<I", raw, 4)[0] - 4
            name = strings[o:strings.index(0, o)].decode("latin-1")
        else:
            name = raw.rstrip(b"\0").decode("latin-1")
        found.append((i, name, value, sec, cls))
        i += 1 + naux
    return symoff, records, strings, found


def coff_name(name, strings):
    b = name.encode("latin-1")
    if len(b) <= 8:
        return b.ljust(8, b"\0")
    at = 4 + len(strings)
    strings.extend(b + b"\0")
    return struct.pack("<II", 0, at)


def coff_join(data, symoff, records, strings):
    out = bytearray(data[:symoff])
    struct.pack_into("<I", out, 12, len(records) // 18)
    return bytes(out + records + struct.pack("<I", 4 + len(strings)) + strings)


def define_aliases(data, aliases):
    """Gives port_gen.obj a symbol `name` where its symbol `target` is, for every (name, target)."""
    symoff, records, strings, found = coff_symbols(data)
    where = {name: (value, sec) for _, name, value, sec, _ in found}
    for name, target in aliases:
        value, sec = where[target]
        records.extend(struct.pack("<8sIhHBB", coff_name(name, strings), value, sec, 0, 2, 0))
    return coff_join(data, symoff, records, strings)


def rename_references(data, renames):
    """Points an object's references to `name` at renames[name]."""
    if data[:4] == b"\0\0\xff\xff" or not renames:
        return data
    symoff, records, strings, found = coff_symbols(data)
    changed = False
    for i, name, value, sec, cls in found:
        if cls == 2 and sec == 0 and value == 0 and name in renames:
            records[i * 18:i * 18 + 8] = coff_name(renames[name], strings)
            changed = True
    return coff_join(data, symoff, records, strings) if changed else data


def absolute_symbols(data):
    """-> {name: value} of the external absolute symbols of a plain COFF object (globals at their Wii address)."""
    if data[:4] == b"\0\0\xff\xff":
        return {}
    return {name: value for _, name, value, sec, cls in coff_symbols(data)[3]
            if cls == 2 and sec == -1 and not name.startswith("@")}


def resolve_absolute(data, addresses):
    """Writes the address of every symbol in `addresses` into the object where it is used, as the linker would,
    and leaves the symbol local. The linker then sees no such symbol: an incremental link in which an absolute
    symbol is new or has another value is a full one."""
    if data[:4] == b"\0\0\xff\xff":
        return data
    symoff, records, strings, found = coff_symbols(data)
    mine = {i: addresses[name] for i, name, value, sec, cls in found
            if name in addresses and cls == 2 and (sec == -1 or (sec == 0 and value == 0))}
    if not mine:
        return data
    out = bytearray(data)
    nsec, optsize = struct.unpack_from("<H", data, 2)[0], struct.unpack_from("<H", data, 16)[0]
    for n in range(nsec):
        at = 20 + optsize + n * 40
        ptr, relptr = struct.unpack_from("<II", data, at + 20)
        nrel, chars = struct.unpack_from("<H", data, at + 32)[0], struct.unpack_from("<I", data, at + 36)[0]
        first = 0
        if chars & 0x01000000 and nrel == 0xFFFF:          # more relocations than the header can count
            nrel, first = struct.unpack_from("<I", data, relptr)[0], 1
        for r in range(first, nrel):
            where = relptr + r * 10
            off, sym, kind = struct.unpack_from("<IIH", data, where)
            if sym not in mine:
                continue
            if kind == 6:                                  # IMAGE_REL_I386_DIR32
                value = struct.unpack_from("<I", data, ptr + off)[0]
                struct.pack_into("<I", out, ptr + off, (value + mine[sym]) & 0xFFFFFFFF)
            elif not data[at:at + 8].startswith(b".debug"):
                sys.exit(f"link: relocation type {kind} to the fixed address 0x{mine[sym]:08X}")
            struct.pack_into("<H", out, where + 8, 0)      # IMAGE_REL_I386_ABSOLUTE: nothing left to do
    for i, value in mine.items():
        struct.pack_into("<Ih", records, i * 18 + 8, value, -1)
        records[i * 18 + 16] = 3                           # IMAGE_SYM_CLASS_STATIC
    out[symoff:symoff + len(records)] = records
    return bytes(out)


def own_constants(data):
    """Makes an object keep its own copy of its string literals and pooled float constants. The compiler leaves
    them for the linker to merge; an incremental link in which the object that supplied the shared copy changes
    and no longer has it is a full one."""
    if data[:4] == b"\0\0\xff\xff":
        return data
    symoff, records, strings, found = coff_symbols(data)
    out = bytearray(data)
    optsize = struct.unpack_from("<H", data, 16)[0]
    sections = {sec for _, name, _, sec, cls in found
                if cls == 2 and sec > 0 and name.startswith(("??_C@", "__real@", "__xmm@", "__ymm@", "__mask@"))}
    if not sections:
        return data
    for i, name, value, sec, cls in found:
        if sec not in sections:
            continue
        if cls == 2:
            records[i * 18 + 16] = 3                       # IMAGE_SYM_CLASS_STATIC
        elif cls == 3 and value == 0 and records[i * 18 + 17]:
            records[(i + 1) * 18 + 14] = 0                 # the section's symbol: no COMDAT selection
    for sec in sections:
        at = 20 + optsize + (sec - 1) * 40 + 36
        struct.pack_into("<I", out, at, struct.unpack_from("<I", out, at)[0] & ~0x1000)   # IMAGE_SCN_LNK_COMDAT
    out[symoff:symoff + len(records)] = records
    return bytes(out)


def directives_object(directives):
    """A COFF object that only carries linker options."""
    text = (" ".join(directives) + " ").encode("latin-1")
    section = struct.pack("<8sIIIIIIHHI", b".drectve", 0, 0, len(text), 60, 0, 0, 0, 0, 0x00100A00)
    symbols = 60 + len(text)
    head = struct.pack("<HHIIIHH", 0x14C, 1, 0, symbols, 1, 0, 0)
    return head + section + text + struct.pack("<8sIhHBB", b"@feat.00", 1, -1, 0, 3, 0) + struct.pack("<I", 4)


def object_key(data):
    """A hash of what an object puts in the exe: sections, relocations and symbols. Left out: the time stamp,
    the debug sections and the section checksums, which hold the object's own path."""
    if data[:4] == b"\0\0\xff\xff":                       # /bigobj: everything but the time stamp
        return hashlib.sha1(data[:8] + data[12:]).hexdigest()
    _, nsec, _, symoff, nsym, optsize = struct.unpack_from("<HHIIIH", data, 0)
    strtab = symoff + nsym * 18

    def name_of(raw):
        if raw[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", raw, 4)[0]
            return data[o:data.index(b"\0", o)]
        return raw.rstrip(b"\0")

    names, skip = [], set()
    for i in range(nsec):
        h = 20 + optsize + i * 40
        raw = data[h:h + 8].rstrip(b"\0")
        if raw.startswith(b"/"):                          # long section name
            o = strtab + int(raw[1:])
            raw = data[o:data.index(b"\0", o)]
        names.append(raw)
        if raw.startswith(b".debug") or raw == b".chks64":
            skip.add(i + 1)
    symbols, i = {}, 0
    out = []
    while i < nsym:
        raw, value, sec, typ, cls, naux = struct.unpack_from("<8sIhHBB", data, symoff + i * 18)
        symbols[i] = name_of(raw)
        if sec not in skip:
            aux = data[symoff + (i + 1) * 18:symoff + (i + 1 + naux) * 18]
            if cls == 103:                                # the source file's name
                aux = b""
            out.append(b"%s,%d,%d,%d,%d,%s;" % (symbols[i], value, sec, typ, cls, aux.hex().encode()))
        i += 1 + naux
    h = hashlib.sha1(b"".join(out))
    for i in range(nsec):
        if i + 1 in skip:
            continue
        at = 20 + optsize + i * 40
        size, ptr, relptr, _, nrel, _, chars = struct.unpack_from("<IIIIHHI", data, at + 16)
        h.update(b"%s,%d,%d;" % (names[i], size, chars))
        if ptr:
            h.update(data[ptr:ptr + size])
        for r in range(nrel):
            off, sym, kind = struct.unpack_from("<IIH", data, relptr + r * 10)
            h.update(b"%d,%s,%d;" % (off, symbols.get(sym, b""), kind))
    return h.hexdigest()


def empty_object():
    """A COFF object with nothing in it but the safe-SEH mark."""
    symbol = struct.pack("<8sIhHBB", b"@feat.00", 1, -1, 0, 3, 0)
    return struct.pack("<HHIIIHH", 0x14C, 0, 0, 20, 1, 0, 0) + symbol + struct.pack("<I", 4)


# ---------------------------------------------------------------- functions that leave port_gen.obj
# A function that was a stub (a symbol of port_gen.obj) and is now defined in a source: link /INCREMENTAL keeps
# the old address in the objects that call it and did not change (a call of the stub of another function, which
# took the place: #554, the Stitch-O-Matic's abs()). Those objects are written again (a new time stamp: the
# linker then fixes them up again), and after the link every such reference is checked in the exe.
def stub_names(port_gen_aliases):
    return sorted(name for name, target in port_gen_aliases if target.startswith("stub$"))


def references(data, names):
    """-> [(section number, offset, symbol, relocation type)] of the relocations of a plain object to `names`."""
    if data[:4] == b"\0\0\xff\xff":
        return []
    _, nsec, _, symoff, nsym, optsize = struct.unpack_from("<HHIIIH", data, 0)
    _, _, _, found = coff_symbols(data)
    index = {i: n for i, n, _, _, _ in found}
    out = []
    for k in range(nsec):
        at = 20 + optsize + k * 40
        relptr, nrel = struct.unpack_from("<I", data, at + 24)[0], struct.unpack_from("<H", data, at + 32)[0]
        for r in range(nrel):
            off, sym, kind = struct.unpack_from("<IIH", data, relptr + r * 10)
            if index.get(sym) in names:
                out.append((k + 1, off, index[sym], kind))
    return out


def stamp(data):
    """The object with a new time stamp (what the linker looks at to see a changed object)."""
    at = 8 if data[:4] == b"\0\0\xff\xff" else 4
    t = struct.unpack_from("<I", data, at)[0]
    return data[:at] + struct.pack("<I", (max(t, int(time.time())) + 1) & 0xFFFFFFFF) + data[at + 4:]


def read_map(path):
    """-> ({name: address}, {(name, object): address}) of a link map (publics and statics)."""
    pub, by_obj = {}, {}
    pat = re.compile(r"^\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{8})\s+(?:f\s+)?(?:i\s+)?(\S+)\s*$")
    with open(path, errors="replace") as f:
        for line in f:
            m = pat.match(line)
            if m:
                a = int(m.group(2), 16)
                pub.setdefault(m.group(1), a)
                by_obj[(m.group(1), m.group(3).split(":")[-1].lower())] = a
    return pub, by_obj


def check_references(exe_path, map_path, objects, names):
    """-> the references to `names` in `objects` ({module: bytes}) that do not reach the name's definition in the
    exe (directly or through one incremental-link jump), as text."""
    pub, by_obj = read_map(map_path)
    with open(exe_path, "rb") as f:
        exe = f.read()
    pe = struct.unpack_from("<I", exe, 0x3C)[0]
    nsec, optsize = struct.unpack_from("<H", exe, pe + 6)[0], struct.unpack_from("<H", exe, pe + 20)[0]
    base = struct.unpack_from("<I", exe, pe + 24 + 28)[0]
    secs = [struct.unpack_from("<IIII", exe, pe + 24 + optsize + i * 40 + 8) for i in range(nsec)]   # vsize, va, rawsize, raw

    def at(va):
        rva = va - base
        for vsize, sva, rawsize, raw in secs:
            if sva <= rva < sva + min(vsize, rawsize):
                return raw + rva - sva
        return None

    def follow(va):
        o = at(va)
        if o is not None and exe[o] == 0xE9:                 # an incremental-link jump
            return va + 5 + struct.unpack_from("<i", exe, o + 1)[0]
        return va

    bad = []
    for module, data in objects.items():
        refs = references(data, names)
        if not refs:
            continue
        _, _, _, found = coff_symbols(data)
        # where each section starts: a symbol defined at its offset 0 (each function has its own section, /Gy)
        start = {}
        for _, n, value, sec, cls in found:
            if sec > 0 and value == 0 and sec not in start and cls in (2, 3, 6):
                a = by_obj.get((n, module.lower()), pub.get(n) if cls == 2 else None)
                if a is not None:
                    start[sec] = a
        for sec, off, name, kind in refs:
            want = pub.get(name)
            if sec not in start or want is None:
                continue
            va = start[sec] + off
            o = at(va)
            if o is None:
                continue
            if kind == 0x14:                                 # REL32
                got = va + 4 + struct.unpack_from("<i", exe, o)[0]
            elif kind == 0x06:                               # DIR32
                got = struct.unpack_from("<I", exe, o)[0]
            else:
                continue
            if follow(got) != want and got != want:
                bad.append(f"{module} +{va - base:x}: {name} goes to {got:x}, not {want:x}")
    return bad


# ---------------------------------------------------------------- folders
def git(*args):
    r = subprocess.run(["git", "-C", ROOT] + list(args), capture_output=True, text=True)
    return r.returncode, r.stdout.strip()


def stage_root(out):
    if os.environ.get("MONSTERLAB_LINK_DIR"):
        return os.path.abspath(os.environ["MONSTERLAB_LINK_DIR"])
    code, common = git("rev-parse", "--git-common-dir")
    if code or not common:
        return os.path.join(out, "stage")
    return os.path.join(os.path.abspath(os.path.join(ROOT, common)), "monsterlab-link")


def files_of(folder):
    found = {}
    for base, _, names in os.walk(folder):
        for n in names:
            p = os.path.join(base, n)
            st = os.stat(p)
            found[os.path.relpath(p, folder)] = (st.st_size, st.st_mtime_ns)
    return found


def mirror(src, dst):
    """Makes dst hold the same files as src, with their file times: the linker goes by them."""
    have, want = files_of(dst), files_of(src)
    for rel in have:
        if rel not in want:
            os.remove(os.path.join(dst, rel))
    for rel, stamp in want.items():
        if have.get(rel) != stamp:
            os.makedirs(os.path.dirname(os.path.join(dst, rel)), exist_ok=True)
            shutil.copy2(os.path.join(src, rel), os.path.join(dst, rel))


class Lock:
    """One link at a time in a stage; the system releases it if the process dies."""
    def __init__(self, path):
        self.path = path

    def __enter__(self):
        self.f = open(self.path, "a+")
        told = False
        while True:
            try:
                self.f.seek(0)
                msvcrt.locking(self.f.fileno(), msvcrt.LK_NBLCK, 1)
                return self
            except OSError:
                if not told:
                    print("waiting for another build to finish linking")
                    told = True
                time.sleep(0.5)

    def __exit__(self, *exc):
        self.f.seek(0)
        msvcrt.locking(self.f.fileno(), msvcrt.LK_UNLCK, 1)
        self.f.close()


def manifest_of(folder, flags):
    try:
        with open(os.path.join(folder, "manifest.json")) as f:
            m = json.load(f)
    except (OSError, ValueError):
        return None
    needed = [os.path.join("obj", n) for n in m["keys"] if n != "port_gen.obj"] + ["port_gen.obj", "monsterlab.exe", "monsterlab.ilk"]
    if m.get("flags") != flags or any(not os.path.exists(os.path.join(folder, n)) for n in needed):
        return None
    return m


# ---------------------------------------------------------------- the link
def is_ancestor(commit, of="HEAD"):
    return bool(commit) and git("merge-base", "--is-ancestor", commit, of)[0] == 0


def clean_master():
    if not is_ancestor("HEAD", "origin/master"):
        return False
    code, changed = git("status", "--porcelain", "--", "src", "include", "third_party", "config", "tools")
    return code == 0 and not changed


def choose_start(out, stage, flags, clean, tell=True):
    """-> (folder to link on top of or None, its manifest, the baseline's manifest, publish to the baseline?)."""
    own_dir, base_dir = os.path.join(out, "link"), os.path.join(stage, "base")
    own, base = manifest_of(own_dir, flags), manifest_of(base_dir, flags)
    newer = base is not None and is_ancestor(base["commit"])
    # a clean master that has gone on from the baseline (or relinks everything) makes the next one
    publish = base is None or (newer and clean_master() and (clean or base["commit"] != git("rev-parse", "HEAD")[1]))
    if clean:
        return None, None, base, publish
    # ... on top of the one before, whatever this worktree linked last
    if base and (own is None or publish or (newer and own.get("seen") != base["commit"])):
        if tell:
            print(f"link: starting from the baseline of {base['commit'][:8]} ({base_dir})")
        return base_dir, base, base, publish
    return (own_dir if own else None), own, base, publish


def staged_objects(objdir, port_gen, env):
    """-> ({module name (the object's file name): the bytes to link}, their linker options)."""
    out, directives, aliases = {}, set(), []
    for path in sorted(glob.glob(os.path.join(objdir, "*.obj"))) + [port_gen]:
        name = os.path.basename(path).lower()
        with open(path, "rb") as f:
            out[name], found = split_directives(f.read())
        if name == "port_gen.obj":
            aliases = [tuple(d.split(":", 1)[1].split("=", 1)) for d in found if d.lower().startswith("/alternatename:")]
            found = [d for d in found if not d.lower().startswith("/alternatename:")]
        directives.update(found)
    # /alternatename takes effect only if nothing, no library either, defines the name: leave those out
    libs = library_symbols(env, directives)
    aliases = [a for a in aliases if a[0] not in libs]
    renames = {name: target for name, target in aliases if not target.startswith(("abs$", "stub$"))}
    for name in out:
        out[name] = rename_references(out[name], renames)
    # a function not decompiled yet: its name on the stub. A global at its Wii address: no symbol at all.
    out["port_gen.obj"] = define_aliases(out["port_gen.obj"], [a for a in aliases if a[1].startswith("stub$")])
    addresses = {name: int(target[4:], 16) for name, target in aliases if target.startswith("abs$")}
    for data in out.values():
        addresses.update(absolute_symbols(data))
    for name in out:
        out[name] = own_constants(resolve_absolute(out[name], addresses))
    return out, directives


def place(work, manifest, objects, force=()):
    """Writes the objects that changed (and those named in `force`) into the stage. -> False when the spares are used up."""
    keys, slots = manifest["keys"], manifest["slots"]
    objdir = os.path.join(work, "obj")

    def put(target, data, again=False):
        key = object_key(data)
        path = os.path.join(work, target) if target == "port_gen.obj" else os.path.join(objdir, target)
        if again:
            data = stamp(data)
        if again or keys.get(target) != key or not os.path.exists(path):
            with open(path, "wb") as f:
                f.write(data)
            keys[target] = key

    for name in [n for n in slots if n not in objects]:          # a source that is gone frees its spare
        put(slots.pop(name), empty_object())
    for name in [n for n in keys if n not in objects and not SPARE.match(n)]:
        put(name, empty_object())                                 # ... or leaves its own object empty
    for name, data in objects.items():
        if name in keys:
            put(name, data, name in force)
            continue
        if name not in slots:
            # by the source's name, so two worktrees that add the same file give it the same spare
            first = zlib.crc32(name.encode()) % SPARES
            used = set(slots.values())
            free = [s for s in (f"spare{(first + i) % SPARES:03d}.obj" for i in range(SPARES)) if s not in used]
            if not free:
                return False
            slots[name] = free[0]
            print(f"link: new source {name[:-4]} goes into {free[0]}")
        put(slots[name], data, name in force)
    return True


def defined_names(data):
    """The external symbols an object defines."""
    if not data or data[:4] == b"\0\0\xff\xff":
        return set()
    return {n for _, n, _, sec, cls in coff_symbols(data)[3] if cls == 2 and sec > 0}


def placed_names(manifest, objects):
    """-> {the object's name in the stage (and the map): its bytes}."""
    return {(n if n in manifest["keys"] else manifest["slots"].get(n, n)): d for n, d in objects.items()}


def stage_of(out, flags_text):
    """-> (the flags' hash, their stage): other flags or another compiler are another layout and baseline."""
    flags = hashlib.sha1(flags_text.encode()).hexdigest()[:10]
    return flags, os.path.join(stage_root(out), flags)


def out_of_date(out, flags_text):
    """Whether build/pc needs a link although nothing was compiled: it has none of these flags, or there is a
    baseline for it to go over to."""
    flags, stage = stage_of(out, flags_text)
    if manifest_of(os.path.join(out, "link"), flags) is None:
        return True
    return choose_start(out, stage, flags, False, tell=False)[0] == os.path.join(stage, "base")


def link(out, vcvars_call, link_flags, flags_text, clean):
    """Links build/pc. -> (exit code, why the link was a full one or None)."""
    flags, stage = stage_of(out, flags_text)
    work, own_dir, base_dir = os.path.join(stage, "work"), os.path.join(out, "link"), os.path.join(stage, "base")
    os.makedirs(work, exist_ok=True)
    env = vc_environment(vcvars_call)
    # link.exe by its full path, not through a batch file: cmd looks in the current folder first, so a
    # `link` in a link.bat ran the batch itself again (unless NoDefaultCurrentDirectoryInExePath is set)
    linker = shutil.which("link.exe", path=env["PATH"])
    if not linker:
        sys.exit("link: link.exe is not on the PATH vcvars32 sets up")
    with Lock(os.path.join(stage, "lock")):
        start, manifest, base, publish = choose_start(out, stage, flags, clean)
        objects, directives = staged_objects(os.path.join(out, "obj"), os.path.join(out, "port_gen.obj"), env)
        why = None
        if start:
            mirror(start, work)
            manifest = json.loads(json.dumps(manifest))
            # an option stays once it is there: taking it out would be a change too
            directives.update(manifest["directives"])
        objects["directives.obj"] = directives_object(sorted(directives))
        # stubs that left port_gen.obj (or came back) since the link we start from: who calls them is fixed up again, and checked
        moved, callers = set(), set()
        if start:
            try:
                with open(os.path.join(work, "port_gen.obj"), "rb") as f:
                    moved = defined_names(f.read()) ^ defined_names(objects["port_gen.obj"])   # (or came back to it)
            except OSError:
                moved = set()
            callers = {n for n, d in objects.items() if n != "port_gen.obj" and moved and references(d, moved)}
            if moved:
                print(f"link: {len(moved)} function(s) left or joined port_gen.obj; {len(callers)} object(s) that call them are linked again")
        if start and not place(work, manifest, objects, callers):
            start, why = None, f"all {SPARES} spare objects are in use"
        if not start:
            why = why or ("--clean" if clean else "no earlier link and no baseline")
            shutil.rmtree(work, ignore_errors=True)
            os.makedirs(os.path.join(work, "obj"))
            manifest = {"flags": flags, "keys": {n: None for n in objects}, "slots": {}}
            for i in range(SPARES):
                spare = f"spare{i:03d}.obj"
                with open(os.path.join(work, "obj", spare), "wb") as f:
                    f.write(empty_object())
                manifest["keys"][spare] = object_key(empty_object())
            place(work, manifest, objects)
        manifest["directives"] = sorted(directives)
        # a fresh log name per run: antivirus or a slow handle may still hold an older log open
        logname = "link-%d-%d.log" % (os.getpid(), int(time.time() * 1000))
        command = [linker] + link_flags + ["/OUT:monsterlab.exe", "obj\\*.obj", "port_gen.obj"]

        def run():
            with open(os.path.join(work, logname), "wb") as f:
                try:
                    code = subprocess.run(command, cwd=work, env=env, stdout=f, stderr=subprocess.STDOUT,
                                          timeout=LINK_TIMEOUT).returncode
                except subprocess.TimeoutExpired:
                    code = None
            with open(os.path.join(work, logname), errors="replace") as f:
                text = f.read()
            if code is None:
                text += "\nlink: error: link.exe did not finish in %d s and was stopped\n" % LINK_TIMEOUT
                return 1, text
            return code, text
        code, log = run()
        if code and start and "ExceptionCode" in log:     # the incremental linker crashed: lay it all out again
            os.remove(os.path.join(work, "monsterlab.ilk"))
            why = "the incremental link crashed"
            code, log = run()
        # Write the log out from memory: another process (antivirus, an editor, a second build) may
        # still hold the stage's link.log open, and shutil.move then fails with WinError 32.
        with open(os.path.join(out, "link.log"), "w", errors="replace") as f:
            f.write(log)
        try:
            os.remove(os.path.join(work, logname))
        except OSError:
            pass
        if not code and start and moved:
            bad = check_references(os.path.join(work, "monsterlab.exe"), os.path.join(work, "monsterlab.map"),
                                   placed_names(manifest, objects), moved)
            if bad:                                                  # the incremental linker kept an old address
                print("link: a call still goes to an old place (" + bad[0] + (f", and {len(bad) - 1} more" if len(bad) > 1 else "") + "): linking again from scratch")
                os.remove(os.path.join(work, "monsterlab.ilk"))
                why = "a call kept the old address of a function that left port_gen.obj"
                code, log = run()
        if code:
            return 3, why
        if "performing full link" in log:
            why = " / ".join(l.strip() for l in log.splitlines() if l.strip())[:300]
        manifest["commit"] = git("merge-base", "HEAD", "origin/master")[1] or git("rev-parse", "HEAD")[1]
        # the baseline commit this lineage has taken in (or is): a newer one is adopted once
        if publish:
            manifest["seen"] = manifest["commit"]
        elif start == base_dir or not start:
            manifest["seen"] = (base or {}).get("commit")
        with open(os.path.join(work, "manifest.json"), "w") as f:
            json.dump(manifest, f)
        mirror(work, own_dir)
        if publish:
            mirror(work, base_dir)
            print("link: this is now the baseline other worktrees start from")
        for n in PRODUCTS:
            if os.path.exists(os.path.join(work, n)):
                shutil.copy2(os.path.join(work, n), os.path.join(out, n))
        return 0, why
