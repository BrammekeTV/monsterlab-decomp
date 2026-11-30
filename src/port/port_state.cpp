// PC port: savestates. --save-state FILE@FRAME writes the whole running game to a file at the end of that
// frame; --load-state FILE starts a new process from it instead of booting. No original code.
// Design and limits: docs/savestates.md.
//
// What a state holds:
//   - the mapped Wii memory (MEM1, MEM2, the hardware register page),
//   - the stacks of the game threads, which live at fixed addresses for this (PORT_STACK_BASE), and the
//     registers each thread had where it waits,
//   - the sections .savd/.savb of the exe: every static of the game code and the port's emulated-console
//     state (OS, DVD, VI, GX registers, AX voices, input, scheduler),
//   - the port's fixed-address heap (PortHostAlloc) and a few named blocks (the renderer's palette memory).
// Stacks and statics hold addresses of this exe. A state loads into the exe that wrote it, and into a later
// build whose layout is the same where it matters (docs/savestates.md, "States across builds"): the build is
// linked incrementally (tools/build_pc.py), so a rebuild leaves everything that did not change where it was.
// The state carries the exe's layout (every data symbol and its address, from the linker's map beside the
// exe) and the code its threads wait in; another exe loads it when all of that is unchanged there.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <compressapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

#include "port/port.h"
#include "port/port_stateslots.h"

#pragma comment(lib, "cabinet.lib")
#pragma warning(disable : 4733)   // fs:[0] is set on purpose: a thread continues the exception chain of its saved stack

BOOL PortNandBusy(void);   // port_nand.cpp
const char* PortNandRoot(BOOL* isTestFolder);
u32  PortGfxStateSave(u8** block);          // port_gfx_d3d11.cpp: the frame buffer and its copies
void PortGfxStateLoad(const u8* p, u32 n);

static const u32 kMagic = 0x54534C4D;      // "MLST"
static const u32 kVersion = 2;             // 2: the layout chunk (states across builds)
enum { CHUNK_MEM = 1, CHUNK_SECTION = 2, CHUNK_BLOB = 3, CHUNK_END = 4, CHUNK_FILE = 5, CHUNK_GFX = 6,   // FILE: a file of the save folder, stored as it is
       CHUNK_LAYOUT = 7 };                 // the first chunk: what another build must have in the same place
static const u32 kPiece = 0x400000;        // memory is packed in pieces of this size

struct Header {
    u32  magic, version;
    u32  buildHash;        // CRC-32 of the exe file
    u32  dataHash;         // CRC-32 of main.dol
    s32  frame;
    u32  width, height;    // the output size of the run that saved (information only)
    u32  flags;            // bit 0: saved while fast-forwarding; bit 1: no layout (no map beside the exe): this build only
    char built[32];        // when the exe was linked, for the message
    PortCtx ctx[PORT_STACK_SLOTS];
    u8   active[PORT_STACK_SLOTS];
    u8   pad[2];
    u32  layoutHash;       // CRC-32 of the layout chunk's data symbols (information: equal hashes, equal data layout)
};
struct Chunk { u32 kind, addr, size, packed; char name[16]; };   // packed 0: all zero, nothing stored

struct Request { char path[400]; s32 frame; };
static Request sSave[512];            // a playthrough from boot asks for one every 500 frames: past 64000 frames with 128
static s32     sSaveCount;
static char    sLoadPath[400];
static BOOL    sLoaded;
struct Blob { const char* name; void* p; u32 size; };
static Blob sBlobs[16];
static s32  sBlobCount;
static void (*sOnLoad[16])(void);
static s32  sOnLoadCount;
static void* sHostEsp[PORT_STACK_SLOTS];   // each thread's own Windows stack pointer while it runs on a slot stack
static void* sHostTib[PORT_STACK_SLOTS][3];
static BOOL  sStrict;                      // --state-strict: only the exe that wrote a state may load it
static char  sCheckPath[400];              // --check-state FILE: say whether this exe can load it, then end

// ------------------------------------------------------------------ contexts and stacks
// setjmp/longjmp without the unwinding: the callee-saved registers, the stack pointer, the return address,
// the exception chain and the floating-point control words.
extern "C" __declspec(naked) int __cdecl PortCtxCapture(PortCtx* c) {
    __asm {
        mov eax, [esp + 4]
        mov [eax]PortCtx.ebp, ebp
        mov [eax]PortCtx.ebx, ebx
        mov [eax]PortCtx.esi, esi
        mov [eax]PortCtx.edi, edi
        lea ecx, [esp + 4]
        mov [eax]PortCtx.esp, ecx            // as after the return
        mov ecx, [esp]
        mov [eax]PortCtx.eip, ecx
        mov ecx, fs:[0]
        mov [eax]PortCtx.seh, ecx
        fnstcw word ptr [eax]PortCtx.fcw
        stmxcsr [eax]PortCtx.mxcsr
        xor eax, eax
        ret
    }
}
extern "C" __declspec(naked) void __cdecl PortCtxResume(const PortCtx* c) {
    __asm {
        mov eax, [esp + 4]
        fninit
        fldcw word ptr [eax]PortCtx.fcw
        ldmxcsr [eax]PortCtx.mxcsr
        mov ecx, [eax]PortCtx.seh
        mov fs:[0], ecx
        mov ebp, [eax]PortCtx.ebp
        mov ebx, [eax]PortCtx.ebx
        mov esi, [eax]PortCtx.esi
        mov edi, [eax]PortCtx.edi
        mov esp, [eax]PortCtx.esp
        mov ecx, [eax]PortCtx.eip
        mov eax, 1
        jmp ecx
    }
}

u32 PortStackTop(s32 slot) { return PORT_STACK_BASE + (u32)(slot + 1) * PORT_STACK_SLOT; }

// The thread information block's stack bounds and exception chain: Windows checks exception frames against
// the bounds, and the chain on a slot stack must not lead back to the thread's own stack.
static void TibEnter(s32 slot, u32 size) {
    NT_TIB* tib = (NT_TIB*)NtCurrentTeb();
    sHostTib[slot][0] = tib->StackBase;
    sHostTib[slot][1] = tib->StackLimit;
    sHostTib[slot][2] = tib->ExceptionList;
    tib->StackBase = (void*)(uintptr_t)PortStackTop(slot);
    tib->StackLimit = (void*)(uintptr_t)(PortStackTop(slot) - size);
    tib->ExceptionList = (EXCEPTION_REGISTRATION_RECORD*)(uintptr_t)0xFFFFFFFF;
}
static void __cdecl TibLeave(s32 slot) {
    NT_TIB* tib = (NT_TIB*)NtCurrentTeb();
    tib->StackBase = sHostTib[slot][0];
    tib->StackLimit = sHostTib[slot][1];
    tib->ExceptionList = (EXCEPTION_REGISTRATION_RECORD*)sHostTib[slot][2];
}
static BOOL CommitStack(s32 slot, u32 size) {
    return VirtualAlloc((void*)(uintptr_t)(PortStackTop(slot) - size), size, MEM_COMMIT, PAGE_READWRITE) != NULL;
}

// Switches to the slot's stack, calls fn(arg) there and comes back. The frame it builds at the top of the slot
// stack is the same in every process of this exe, so a thread a loaded state continues can return through it.
static __declspec(naked) void __cdecl StackCall(s32 slot, u32 top, void (__cdecl* fn)(void*), void* arg) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov esi, [esp + 20]                  // slot
        mov eax, [esp + 24]                  // top
        mov ecx, [esp + 28]                  // fn
        mov edx, [esp + 32]                  // arg
        mov sHostEsp[esi * 4], esp
        mov esp, eax
        push esi                             // kept on the slot stack for the way back
        push edx
        call ecx
        add esp, 4
        pop esi
        push esi
        call TibLeave
        add esp, 4
        mov esp, sHostEsp[esi * 4]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
// A new thread takes the place of a saved one: its own stack pointer is remembered for the day the thread
// function returns (through StackCall's tail above), then it continues the saved registers.
static __declspec(naked) void __cdecl StackContinue(s32 slot, const PortCtx* c) {
    __asm {
        push ebp
        push ebx
        push esi
        push edi
        mov esi, [esp + 20]
        mov eax, [esp + 24]
        mov sHostEsp[esi * 4], esp
        push eax
        call PortCtxResume
    }
}

void PortStackEnter(s32 slot, u32 size, void (__cdecl* fn)(void*), void* arg) {
    if (!CommitStack(slot, size)) PortStop(7, "cannot map the stack of game thread %d", slot);
    TibEnter(slot, size);
    StackCall(slot, PortStackTop(slot), fn, arg);
}
void PortStackResume(s32 slot, const PortCtx* c) {
    TibEnter(slot, slot == 0 ? 0x400000 : 0x100000);
    StackContinue(slot, c);
}

void PortStateInit(void) {
    void* s = VirtualAlloc((void*)(uintptr_t)PORT_STACK_BASE, PORT_STACK_SLOT * PORT_STACK_SLOTS, MEM_RESERVE, PAGE_READWRITE);
    void* h = VirtualAlloc((void*)(uintptr_t)PORT_HOSTMEM_BASE, PORT_HOSTMEM_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!s || !h) {
        fprintf(stderr, "[port] cannot map the game thread stacks at 0x%08X (error %lu)\n", PORT_STACK_BASE, GetLastError());
        ExitProcess(10);
    }
}

// ------------------------------------------------------------------ what the exe is
u32 PortCrc32(u32 crc, const u8* p, size_t n);
static u32 Crc32(u32 crc, const u8* p, size_t n) { return PortCrc32(crc, p, n); }
u32 PortCrc32(u32 crc, const u8* p, size_t n) {
    static u32 table[256];
    if (!table[1]) for (u32 i = 0; i < 256; i++) { u32 c = i; for (int k = 0; k < 8; k++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1; table[i] = c; }
    crc = ~crc;
    while (n--) crc = table[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

static u32 BuildHash(char* built, u32 n) {
    static u32 hash;
    static char when[32];
    if (!hash) {
        char path[MAX_PATH];
        GetModuleFileNameA(NULL, path, MAX_PATH);
        FILE* f = fopen(path, "rb");
        if (f) {
            static u8 buf[0x10000];
            size_t got;
            while ((got = fread(buf, 1, sizeof(buf), f)) > 0) hash = Crc32(hash, buf, got);
            fclose(f);
        }
        if (!hash) hash = 1;
        const u8* pe = (const u8*)GetModuleHandleA(NULL);
        time_t stamp = (time_t)*(const u32*)(pe + *(const u32*)(pe + 0x3C) + 8);     // the link time
        struct tm* t = localtime(&stamp);
        if (t) strftime(when, sizeof(when), "%Y-%m-%d %H:%M:%S", t);
    }
    if (built) snprintf(built, n, "%s", when);
    return hash;
}

// The saved sections of this exe, by name.
static BOOL FindSection(const char* name, u8** start, u32* size) {
    const u8* base = (const u8*)GetModuleHandleA(NULL);
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
    const IMAGE_SECTION_HEADER* sec = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++) {
        if (strncmp((const char*)sec[i].Name, name, 8)) continue;
        *start = (u8*)base + sec[i].VirtualAddress;
        *size = sec[i].Misc.VirtualSize;
        return TRUE;
    }
    return FALSE;
}

// ------------------------------------------------------------------ the layout of this exe
// From the linker's map beside the exe (monsterlab.map; tools/playthrough.py copies it with its exe):
//   - every data symbol in the image (statics included) as a hash of its name and object and its address;
//   - the start of every function, to find the function a return address on a thread's stack belongs to.
// Constants only code reads (__real@..., __xmm@..., the import table) may move: the code that reads them is
// linked to where they are.
struct LayoutSym { u32 hash, addr; };
struct CodeCheck { u32 start, size, crc; };          // a function a saved thread will return into, and its bytes
static LayoutSym* sLay;
static s32        sLayCount = -1;                    // -1: not read yet; 0: no map
static u32        sLayHash;
static u32*       sFn;                               // function starts, sorted
static s32        sFnCount;
static u8*        sTextLo;
static u32        sTextSize;
struct LayName { u32 hash; char name[48]; };         // names for messages (data symbols of saved sections and functions)
static LayName*   sLayNames;
static s32        sLayNameCount;

static int CmpLay(const void* a, const void* b) {
    const LayoutSym* x = (const LayoutSym*)a; const LayoutSym* y = (const LayoutSym*)b;
    return x->hash != y->hash ? (x->hash < y->hash ? -1 : 1) : x->addr != y->addr ? (x->addr < y->addr ? -1 : 1) : 0;
}
static int CmpU32(const void* a, const void* b) { u32 x = *(const u32*)a, y = *(const u32*)b; return x < y ? -1 : x > y; }

static BOOL FindSection(const char* name, u8** start, u32* size);

static void LoadLayout(void) {
    if (sLayCount >= 0) return;
    sLayCount = 0;
    FindSection(".text", &sTextLo, &sTextSize);
    const u8* base = (const u8*)GetModuleHandleA(NULL);
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
    u32 imageLo = (u32)(uintptr_t)base, imageHi = imageLo + nt->OptionalHeader.SizeOfImage;
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    char* dot = strrchr(path, '.');
    if (!dot) return;
    strcpy(dot, ".map");
    FILE* f = fopen(path, "r");
    if (!f) return;
    s32 cap = 0, fnCap = 0, nameCap = 0;
    char line[2048], name[1024];
    while (fgets(line, sizeof(line), f)) {
        unsigned sec, off, addr;
        int used = 0;
        if (sscanf(line, " %x:%x %1023s %x%n", &sec, &off, name, &addr, &used) != 4) continue;
        if (addr < imageLo + 0x1000 || addr >= imageHi || sec == 0) continue;
        const char* obj = line + used;                  // the last word of the line: the object (or library:object)
        const char* end = obj + strlen(obj);
        while (end > obj && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ')) end--;
        const char* o = end;
        while (o > obj && o[-1] != ' ') o--;
        if (sec == 1) {
            if (name[0] == '$') continue;               // labels inside a function
            if (sFnCount == fnCap) { fnCap = fnCap ? fnCap * 2 : 16384; sFn = (u32*)realloc(sFn, fnCap * sizeof(u32)); }
            sFn[sFnCount++] = addr;
        } else {
            if (!strncmp(name, "__real@", 7) || !strncmp(name, "__xmm@", 6) || !strncmp(name, "__mask@", 7) ||
                !strncmp(name, "__ymm@", 6) || strstr(name, "__imp_") || strstr(name, "_IMPORT_DESCRIPTOR") ||
                strstr(name, "NULL_THUNK_DATA") || strstr(name, "__NULL_IMPORT"))
                continue;
            u32 h = PortCrc32(PortCrc32(0, (const u8*)name, strlen(name)), (const u8*)o, (size_t)(end - o));
            if (sLayCount == cap) { cap = cap ? cap * 2 : 16384; sLay = (LayoutSym*)realloc(sLay, cap * sizeof(LayoutSym)); }
            sLay[sLayCount++] = {h, addr};
            if (sLayNameCount == nameCap) { nameCap = nameCap ? nameCap * 2 : 16384; sLayNames = (LayName*)realloc(sLayNames, nameCap * sizeof(LayName)); }
            sLayNames[sLayNameCount].hash = h;
            snprintf(sLayNames[sLayNameCount++].name, sizeof(LayName::name), "%s", name);
        }
    }
    fclose(f);
    qsort(sLay, sLayCount, sizeof(LayoutSym), CmpLay);
    qsort(sFn, sFnCount, sizeof(u32), CmpU32);
    sLayHash = PortCrc32(0, (const u8*)sLay, sLayCount * sizeof(LayoutSym));
}

static const char* LayName(u32 hash) {
    for (s32 i = 0; i < sLayNameCount; i++) if (sLayNames[i].hash == hash) return sLayNames[i].name;
    return NULL;
}
static BOOL HasLay(u32 hash, u32 addr) {
    LayoutSym key = {hash, addr};
    return bsearch(&key, sLay, sLayCount, sizeof(LayoutSym), CmpLay) != NULL;
}

// The function of this exe that holds pc: [start, start + size), up to the next function.
static BOOL FunctionAt(u32 pc, u32* start, u32* size) {
    u32 textLo = (u32)(uintptr_t)sTextLo, textHi = textLo + sTextSize;
    if (pc < textLo || pc >= textHi || !sFnCount) return FALSE;
    s32 lo = 0, hi = sFnCount - 1, best = -1;
    while (lo <= hi) { s32 mid = (lo + hi) / 2; if (sFn[mid] <= pc) { best = mid; lo = mid + 1; } else hi = mid - 1; }
    if (best < 0) return FALSE;
    *start = sFn[best];
    *size = (best + 1 < sFnCount ? sFn[best + 1] : textHi) - *start;
    return TRUE;
}
static const char* FunctionName(u32 start, char* buf, u32 n) {
    PortDescribePc((const void*)(uintptr_t)start, buf, n);
    char* plus = strstr(buf, "+0x0");
    if (plus && !plus[4]) *plus = 0;
    return buf;
}

// A word on a stack that a call left there: the bytes before it in this exe are a call instruction.
static BOOL AfterCall(u32 w) {
    u32 textLo = (u32)(uintptr_t)sTextLo;
    if (w < textLo + 8 || w >= textLo + sTextSize) return FALSE;
    const u8* p = (const u8*)(uintptr_t)w;
    if (p[-5] == 0xE8) return TRUE;                                       // call rel32
    for (int n = 2; n <= 7; n++) {                                        // call r/m32: FF /2 with its operand
        if (p[-n] != 0xFF) continue;
        u8 m = p[-n + 1];
        if (((m >> 3) & 7) != 2) continue;
        int mod = m >> 6, rm = m & 7, len = 2 + (mod != 3 && rm == 4) + (mod == 1 ? 1 : mod == 2 ? 4 : (mod == 0 && rm == 5) ? 4 : 0);
        if (mod == 0 && rm == 4 && (p[-n + 2] & 7) == 5) len += 4;       // SIB with a 32-bit displacement
        if (len == n) return TRUE;
    }
    return FALSE;
}

// The functions the saved threads will return into: from every word of the live part of their stacks that
// a call left there, and the place each thread waits.
static s32 CodeChecks(const Header& h, CodeCheck* out, s32 max) {
    s32 n = 0;
    auto add = [&](u32 pc) {
        u32 start, size;
        if (!FunctionAt(pc, &start, &size)) return;
        for (s32 i = 0; i < n; i++) if (out[i].start == start) return;
        if (n < max) out[n++] = {start, size, PortCrc32(0, (const u8*)(uintptr_t)start, size)};
    };
    for (int i = 0; i < PORT_STACK_SLOTS; i++) {
        if (!h.active[i]) continue;
        add(h.ctx[i].eip);
        for (u32 a = h.ctx[i].esp; a + 4 <= PortStackTop(i); a += 4) {
            u32 w = *(const u32*)(uintptr_t)a;
            if (AfterCall(w)) add(w);
        }
    }
    return n;
}

// Whether this exe can take a state with that layout. NULL: yes. Otherwise the reason, for the player
// (`brief`) and for the log.
static const char* CompareLayout(const u32* lay, u32 bytes, const char** brief) {
    static char why[1024];
    LoadLayout();
    *brief = "Incompatible state (different layout)";
    if (!sLayCount) { *brief = "Incompatible state (different build)"; return "this exe has no map file beside it (monsterlab.map), so its layout is unknown"; }
    if (bytes < 8) return "the state has no layout";
    u32 nData = lay[0], nCode = lay[1];
    if (!nData || 8 + (u64)nData * sizeof(LayoutSym) + (u64)nCode * sizeof(CodeCheck) > bytes) return "the state's layout is damaged";
    const LayoutSym* data = (const LayoutSym*)(lay + 2);
    const CodeCheck* code = (const CodeCheck*)(data + nData);
    s32 differ = 0;
    char first[256] = "";
    for (u32 i = 0; i < nData; i++) {
        if (HasLay(data[i].hash, data[i].addr)) continue;
        if (!differ++) {
            const char* nm = LayName(data[i].hash);
            if (nm) snprintf(first, sizeof(first), "%s is at another address", nm);
            else snprintf(first, sizeof(first), "the symbol the state has at 0x%08X is gone", data[i].addr);
        }
    }
    if (differ) {
        snprintf(why, sizeof(why), "the data of this exe is laid out differently (%d of the state's %u data symbols are not at "
                 "their address here; %s): the build was a full link, or something saved changed size", differ, nData, first);
        return why;
    }
    for (u32 i = 0; i < nCode; i++) {
        u32 textLo = (u32)(uintptr_t)sTextLo;
        if (code[i].start >= textLo && code[i].start + code[i].size <= textLo + sTextSize &&
            PortCrc32(0, (const u8*)(uintptr_t)code[i].start, code[i].size) == code[i].crc)
            continue;
        char nm[160];
        snprintf(why, sizeof(why), "the function %s changed in this build, and a saved thread was in the middle of it "
                 "(the state continues the threads where they waited)", FunctionName(code[i].start, nm, sizeof(nm)));
        *brief = "Incompatible state (code it was in changed)";
        return why;
    }
    return NULL;
}

// ------------------------------------------------------------------ options
void PortStateAddArg(const char* opt, const char* value) {
    if (!strcmp(opt, "--load-state")) { snprintf(sLoadPath, sizeof(sLoadPath), "%s", value); return; }
    if (!strcmp(opt, "--state-strict")) { sStrict = TRUE; return; }
    if (!strcmp(opt, "--check-state")) { snprintf(sCheckPath, sizeof(sCheckPath), "%s", value); return; }
    const char* at = strrchr(value, '@');
    if (!at || atoi(at + 1) <= 0 || sSaveCount >= (int)(sizeof(sSave) / sizeof(sSave[0]))) {
        fprintf(stderr, "[port] --save-state %s: expected FILE@FRAME (up to 512 of them)\n", value);
        return;
    }
    Request* r = &sSave[sSaveCount++];
    snprintf(r->path, sizeof(r->path), "%.*s", (int)(at - value), value);
    r->frame = atoi(at + 1);
}
const char* PortStateLoadPath(void) { return sLoadPath[0] ? sLoadPath : NULL; }
BOOL PortStateLoaded(void) { return sLoaded; }
void PortStateBlob(const char* name, void* p, u32 size) { if (sBlobCount < 16) sBlobs[sBlobCount++] = {name, p, size}; }
void PortStateOnLoad(void (*fn)(void)) { if (sOnLoadCount < 16) sOnLoad[sOnLoadCount++] = fn; }

// ------------------------------------------------------------------ writing
static COMPRESSOR_HANDLE sPack;
static u8* sPackBuf;

static BOOL WriteChunk(FILE* f, u32 kind, const char* name, const u8* p, u32 size) {
    for (u32 off = 0; off < size || (size == 0 && off == 0); off += kPiece) {
        u32 n = size - off < kPiece ? size - off : kPiece;
        Chunk c = {};
        c.kind = kind;
        c.addr = (u32)(uintptr_t)p + off;
        c.size = n;
        snprintf(c.name, sizeof(c.name), "%s", name);
        BOOL zero = TRUE;
        for (u32 i = 0; i < n && zero; i += 4) if (*(const u32*)(p + off + i)) zero = FALSE;   // sizes are multiples of 4
        SIZE_T packed = 0;
        if (!zero && !Compress(sPack, (PVOID)(p + off), n, sPackBuf, kPiece + 0x10000, &packed)) return FALSE;
        c.packed = (u32)packed;
        if (fwrite(&c, sizeof(c), 1, f) != 1) return FALSE;
        if (packed && fwrite(sPackBuf, 1, packed, f) != packed) return FALSE;
        if (size == 0) break;
    }
    return TRUE;
}

static u32 Align4(u32 n) { return (n + 3) & ~3u; }

// The files of the save folder (and of its tmp folder), each as one chunk named by its path in the folder.
static BOOL WriteSaveFiles(FILE* f) {
    BOOL test;
    const char* root = PortNandRoot(&test);
    static const char* const kDirs[] = {"", "tmp\\"};
    for (const char* dir : kDirs) {
        char pattern[MAX_PATH + 16];
        snprintf(pattern, sizeof(pattern), "%s\\%s*", root, dir);
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            char path[MAX_PATH + 300];
            snprintf(path, sizeof(path), "%s\\%s%s", root, dir, fd.cFileName);
            Chunk c = {};
            c.kind = CHUNK_FILE;
            if (snprintf(c.name, sizeof(c.name), "%s%s", dir, fd.cFileName) >= (int)sizeof(c.name)) continue;   // not a name the game uses
            FILE* in = fopen(path, "rb");
            if (!in) continue;
            static u8 data[0x40000];
            c.size = c.packed = (u32)fread(data, 1, sizeof(data), in);
            fclose(in);
            if (fwrite(&c, sizeof(c), 1, f) != 1 || fwrite(data, 1, c.size, f) != c.size) { FindClose(h); return FALSE; }
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    return TRUE;
}

// The save folder as the state has it: its files are deleted, then the state's are written (ReadSaveFile).
static void ClearSaveFiles(const char* root) {
    static const char* const kDirs[] = {"", "tmp\\"};
    for (const char* dir : kDirs) {
        char pattern[MAX_PATH + 16];
        snprintf(pattern, sizeof(pattern), "%s\\%s*", root, dir);
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(pattern, &fd);
        if (h == INVALID_HANDLE_VALUE) continue;
        do {
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            char path[MAX_PATH + 300];
            snprintf(path, sizeof(path), "%s\\%s%s", root, dir, fd.cFileName);
            DeleteFileA(path);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
}

s32 PortStateWrite(const char* path, s32 frame) {
    if (PortBinkPlaying()) { PortLog("state: %s not written: a movie is playing (frame %d); run with --no-movies", path, frame); return PORT_STATE_MOVIE; }
    if (PortNandBusy()) { PortLog("state: %s not written: the game has a save file open (frame %d)", path, frame); return PORT_STATE_LATER; }
    Header h = {};
    h.magic = kMagic;
    h.version = kVersion;
    h.buildHash = BuildHash(h.built, sizeof(h.built));
    h.dataHash = PortDataHash();
    h.frame = frame;
    h.width = (u32)gPortSettings.width;
    h.height = (u32)gPortSettings.height;
    h.flags = PortFastActive() ? 1 : 0;
    PortClockFreeze();
    PortCtx* ctx[PORT_STACK_SLOTS] = {};
    s32 self = PortSchedSave(ctx, h.active);
    if (self < 0) { PortLog("state: %s not written: frame %d ended inside an interrupt of a real-time run; save in a --fast run", path, frame); return PORT_STATE_LATER; }
    // The saving thread's own registers. In a process that loads the state this call returns 1.
    volatile const char* resumedPath = path;
    if (PortCtxCapture(ctx[self])) {
        (void)resumedPath;
        return PORT_STATE_RESUMED;                     // the loaded process continues here, in the caller
    }
    for (int i = 0; i < PORT_STACK_SLOTS; i++) if (h.active[i]) h.ctx[i] = *ctx[i];
    // The layout: the data symbols, then the functions the threads will return into.
    LoadLayout();
    static CodeCheck code[512];
    s32 nCode = sLayCount ? CodeChecks(h, code, 512) : 0;
    u32 layBytes = 8 + sLayCount * sizeof(LayoutSym) + nCode * sizeof(CodeCheck);
    u32* lay = (u32*)malloc(layBytes);
    lay[0] = (u32)sLayCount;
    lay[1] = (u32)nCode;
    if (sLayCount) memcpy(lay + 2, sLay, sLayCount * sizeof(LayoutSym));
    if (nCode) memcpy((u8*)(lay + 2) + sLayCount * sizeof(LayoutSym), code, nCode * sizeof(CodeCheck));
    h.layoutHash = sLayHash;
    if (!sLayCount) h.flags |= 2;

    char tmp[420];
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    FILE* f = fopen(tmp, "wb");
    if (!f) { PortLog("state: cannot write %s", path); free(lay); return PORT_STATE_FAILED; }
    if (!sPack) {
        CreateCompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, NULL, &sPack);
        sPackBuf = (u8*)malloc(kPiece + 0x10000);
    }
    BOOL ok = sPack && sPackBuf && fwrite(&h, sizeof(h), 1, f) == 1;
    ok = ok && WriteChunk(f, CHUNK_LAYOUT, "layout", (const u8*)lay, layBytes);
    free(lay);
    ok = ok && WriteChunk(f, CHUNK_MEM, "mem1", (const u8*)(uintptr_t)PORT_MEM1_BASE, PORT_MEM1_SIZE);
    ok = ok && WriteChunk(f, CHUNK_MEM, "mem2", (const u8*)(uintptr_t)PORT_MEM2_BASE, PORT_MEM2_SIZE);
    ok = ok && WriteChunk(f, CHUNK_MEM, "hw", (const u8*)(uintptr_t)PORT_HW_BASE, PORT_HW_SIZE);
    ok = ok && WriteChunk(f, CHUNK_MEM, "hostmem", (const u8*)(uintptr_t)PORT_HOSTMEM_BASE, PORT_HOSTMEM_SIZE);
    for (int i = 0; i < PORT_STACK_SLOTS && ok; i++) {
        if (!h.active[i]) continue;
        u32 lo = h.ctx[i].esp & ~0xFFFu;               // everything a waiting thread still needs lies above its stack pointer
        ok = WriteChunk(f, CHUNK_MEM, "stack", (const u8*)(uintptr_t)lo, PortStackTop(i) - lo);
    }
    static const char* const kSections[] = {".savd", ".savb"};
    for (const char* name : kSections) {
        u8* p; u32 n;
        if (!FindSection(name, &p, &n)) continue;
        ok = ok && WriteChunk(f, CHUNK_SECTION, name, p, Align4(n));
    }
    for (int i = 0; i < sBlobCount && ok; i++) ok = WriteChunk(f, CHUNK_BLOB, sBlobs[i].name, (const u8*)sBlobs[i].p, sBlobs[i].size);
    ok = ok && WriteSaveFiles(f);
    u8* gfx = NULL;
    u32 gfxSize = ok ? PortGfxStateSave(&gfx) : 0;     // pieces of one block: the first has the whole size in its name
    if (gfxSize) {
        char total[16];
        snprintf(total, sizeof(total), "%u", gfxSize);
        ok = WriteChunk(f, CHUNK_GFX, total, gfx, Align4(gfxSize) <= gfxSize ? gfxSize : gfxSize & ~3u);
    }
    free(gfx);
    Chunk end = {};
    end.kind = CHUNK_END;
    ok = ok && fwrite(&end, sizeof(end), 1, f) == 1;
    long bytes = ftell(f);
    ok = fclose(f) == 0 && ok;
    if (ok) ok = MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING);
    if (!ok) { PortLog("state: writing %s failed", path); DeleteFileA(tmp); return PORT_STATE_FAILED; }
    PortLog("state: saved frame %d to %s (%.1f MB, build %08X of %s)", frame, path, bytes / 1048576.0, h.buildHash, h.built);
    return PORT_STATE_SAVED;
}

void PortStateFrame(s32 frame) {
    for (s32 i = 0; i < sSaveCount; i++) if (sSave[i].frame == frame) PortStateWrite(sSave[i].path, frame);
}

// ------------------------------------------------------------------ reading
BOOL PortStateBusy(void) { return PortNandBusy(); }

// Reads the layout chunk that follows the header (the file is left after it). NULL if there is none.
static u32* ReadLayout(FILE* f, u32* bytes) {
    *bytes = 0;
    long at = ftell(f);
    Chunk c;
    if (fread(&c, sizeof(c), 1, f) != 1 || c.kind != CHUNK_LAYOUT || c.size > kPiece || c.packed > kPiece + 0x10000) {
        fseek(f, at, SEEK_SET);
        return NULL;
    }
    u32* out = (u32*)calloc(c.size + 8, 1);
    u8* packed = (u8*)malloc(c.packed + 1);
    DECOMPRESSOR_HANDLE unpack = NULL;
    SIZE_T got = 0;
    BOOL ok = out && packed && fread(packed, 1, c.packed, f) == c.packed;
    if (ok && c.packed) ok = CreateDecompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, NULL, &unpack) &&
                             Decompress(unpack, packed, c.packed, out, c.size, &got) && got == c.size;
    if (unpack) CloseDecompressor(unpack);
    free(packed);
    if (!ok) { free(out); return NULL; }
    *bytes = c.size;
    return out;
}

static u32* sStateLay;                                 // the layout chunk of the state being looked at

// Whether this exe can load the state whose header is h (f just after it). NULL: it can, and *how says why
// ("this build" or "build X, same layout"). Otherwise the reason for the log; *brief is the player's line.
static const char* Verdict(const Header& h, FILE* f, const char** brief, char* how, u32 howSize) {
    static char why[1400];
    *brief = "Not a savestate file";
    if (h.magic != kMagic) return "not a Monster Lab state file";
    *brief = "Incompatible state (older format)";
    if (h.version != kVersion) {
        snprintf(why, sizeof(why), "it is state format %u, this exe reads format %u", h.version, kVersion);
        return why;
    }
    *brief = "Incompatible state (other game data)";
    if (h.dataHash != PortDataHash()) {
        snprintf(why, sizeof(why), "it was made with other game data (main.dol %08X, now %08X)", h.dataHash, PortDataHash());
        return why;
    }
    char built[32];
    u32 build = BuildHash(built, sizeof(built));
    if (h.buildHash == build) {
        snprintf(how, howSize, "made by this build");
        return NULL;
    }
    *brief = "Incompatible state (different build)";
    if (sStrict) {
        snprintf(why, sizeof(why), "it was made by another build (%08X, linked %s) than this exe (%08X, linked %s), and --state-strict "
                 "loads only states of this exe", h.buildHash, h.built, build, built);
        return why;
    }
    if (h.flags & 2) {
        snprintf(why, sizeof(why), "it was made by another build (%08X, linked %s) that had no map file beside it, so its layout is "
                 "unknown and it only loads into that exe", h.buildHash, h.built);
        return why;
    }
    u32 bytes;
    u32* lay = ReadLayout(f, &bytes);
    const char* problem = lay ? CompareLayout(lay, bytes, brief) : "the state has no layout";
    free(sStateLay);
    sStateLay = lay;                                   // PortStateLoad keeps what is new in this build (KeepNew)
    if (problem) {
        snprintf(why, sizeof(why), "it was made by another build (%08X, linked %s) than this exe (%08X, linked %s), and %s",
                 h.buildHash, h.built, build, built, problem);
        return why;
    }
    snprintf(how, howSize, "made by build %08X (linked %s), same layout as this exe (%08X, linked %s)", h.buildHash, h.built, build, built);
    return NULL;
}

// What PortStateLoad would refuse, in the words the player is shown.
const char* PortStateCheck(const char* path) {
    FILE* f = fopen(path, "rb");
    if (!f) return "No state in this slot";
    Header h;
    const char* brief = "Not a savestate file";
    char how[200];
    const char* problem = fread(&h, sizeof(h), 1, f) == 1 ? Verdict(h, f, &brief, how, sizeof(how)) : "cut off";
    fclose(f);
    return problem ? brief : NULL;
}

// --check-state FILE: one line on whether this exe loads it; exit code 0 if it does, 13 if not.
void PortStateCheckArg(void) {
    if (!sCheckPath[0]) return;
    FILE* f = fopen(sCheckPath, "rb");
    Header h;
    const char* brief;
    char how[200] = "";
    const char* problem = !f ? "no such file" : fread(&h, sizeof(h), 1, f) == 1 ? Verdict(h, f, &brief, how, sizeof(how)) : "not a Monster Lab state file";
    if (f) fclose(f);
    if (problem) printf("state %s cannot be loaded: %s\n", sCheckPath, problem);
    else printf("state %s loads: %s (frame %d, layout %08X)\n", sCheckPath, how, h.frame, h.layoutHash);
    fflush(stdout);
    ExitProcess(problem ? 13 : 0);
}

static void Refuse(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "[port] state: %s cannot be loaded: ", sLoadPath);
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    fflush(stderr);
    ExitProcess(13);
}

static PortCtx sResume[PORT_STACK_SLOTS];
static u8      sResumeActive[PORT_STACK_SLOTS];
const PortCtx* PortStateCtx(s32 slot) { return sResumeActive[slot] ? &sResume[slot] : NULL; }

// A state of another build: what this build has that the state does not keeps the value this process
// started with. The original's code range (0x80004000...) holds jumps into this exe, made at start; the saved
// sections' statics that are new in this build keep their initial values (a new static in the room the linker
// left was never written by the build that saved).
struct Keep { u8* p; u32 n; u8* copy; };
static Keep KeepTake(u8* p, u32 n) {
    Keep k = {p, n, (u8*)malloc(n)};
    if (k.copy) memcpy(k.copy, p, n);
    return k;
}
static void KeepCodeRange(Keep& k) {
    if (k.copy) memcpy(k.p, k.copy, k.n);
    free(k.copy);
}
static int CmpAddr(const void* a, const void* b) { u32 x = ((const LayoutSym*)a)->addr, y = ((const LayoutSym*)b)->addr; return x < y ? -1 : x > y; }
static s32 KeepNewStatics(Keep& k) {
    s32 kept = 0;
    if (!k.copy || !sStateLay) { free(k.copy); return 0; }
    u32 lo = (u32)(uintptr_t)k.p, hi = lo + k.n;
    LayoutSym* mine = (LayoutSym*)malloc(sizeof(LayoutSym) * (sLayCount + 1));
    s32 n = 0;
    for (s32 i = 0; i < sLayCount; i++) if (sLay[i].addr >= lo && sLay[i].addr < hi) mine[n++] = sLay[i];
    qsort(mine, n, sizeof(LayoutSym), CmpAddr);
    const LayoutSym* theirs = (const LayoutSym*)(sStateLay + 2);
    for (s32 i = 0; i < n; i++) {
        if (bsearch(&mine[i], theirs, sStateLay[0], sizeof(LayoutSym), CmpLay)) continue;
        u32 end = i + 1 < n ? mine[i + 1].addr : hi;
        memcpy((u8*)(uintptr_t)mine[i].addr, k.copy + (mine[i].addr - lo), end - mine[i].addr);
        kept++;
    }
    free(mine);
    free(k.copy);
    return kept;
}

void PortStateLoad(void) {
    FILE* f = fopen(sLoadPath, "rb");
    if (!f) Refuse("no such file");
    Header h;
    if (fread(&h, sizeof(h), 1, f) != 1) Refuse("not a Monster Lab state file");
    const char* brief;
    char how[200];
    if (const char* problem = Verdict(h, f, &brief, how, sizeof(how)))
        Refuse("%s. Make the states again (tools/playthrough.py --refresh)", problem);
    BOOL sameBuild = h.buildHash == BuildHash(NULL, 0);
    if (!sameBuild) fprintf(stderr, "[port] state: %s\n", how);
    if ((h.flags & 1) && !PortFastActive())
        fprintf(stderr, "[port] state: saved while fast-forwarding, continuing in real time\n");
    DECOMPRESSOR_HANDLE unpack = NULL;
    CreateDecompressor(COMPRESS_ALGORITHM_XPRESS_HUFF, NULL, &unpack);
    u8* buf = (u8*)malloc(kPiece + 0x10000);
    for (int i = 0; i < PORT_STACK_SLOTS; i++) {
        if (!h.active[i]) continue;
        if (!VirtualAlloc((void*)(uintptr_t)(PortStackTop(i) - (i == 0 ? 0x400000 : 0x100000)), i == 0 ? 0x400000 : 0x100000, MEM_COMMIT, PAGE_READWRITE))
            Refuse("cannot map the stack of thread %d", i);
    }
    u8* gfx = NULL;
    u32 gfxSize = 0, gfxBase = 0;
    u32 blobBase[16];
    for (int i = 0; i < 16; i++) blobBase[i] = 0;
    Keep code = {}, keep[2] = {};
    if (!sameBuild) {
        code = KeepTake((u8*)(uintptr_t)PORT_TEXT_LO, PORT_TEXT_HI - PORT_TEXT_LO);
        static const char* const kSaved[] = {".savd", ".savb"};
        for (int i = 0; i < 2; i++) { u8* p; u32 n; if (FindSection(kSaved[i], &p, &n)) keep[i] = KeepTake(p, n); }
    }
    BOOL testFolder;
    const char* saveRoot = PortNandRoot(&testFolder);
    if (testFolder) ClearSaveFiles(saveRoot);
    else fprintf(stderr, "[port] state: the save folder %s is left as it is (a state's save files are only put back into a MONSTERLAB_SAVE folder)\n", saveRoot);
    for (;;) {
        Chunk c;
        if (fread(&c, sizeof(c), 1, f) != 1) Refuse("the file is cut off");
        if (c.kind == CHUNK_END) break;
        if (c.kind == CHUNK_LAYOUT) {                  // looked at already (Verdict)
            if (c.packed > kPiece + 0x10000 || fseek(f, c.packed, SEEK_CUR)) Refuse("damaged chunk");
            continue;
        }
        if (c.kind == CHUNK_FILE) {
            if (c.size > kPiece) Refuse("damaged chunk");
            c.name[sizeof(c.name) - 1] = 0;
            if (fread(buf, 1, c.size, f) != c.size) Refuse("the file is cut off");
            if (testFolder && !strstr(c.name, "..") && !strchr(c.name, ':')) {
                char path[MAX_PATH + 300];
                snprintf(path, sizeof(path), "%s\\%s", saveRoot, c.name);
                FILE* out = fopen(path, "wb");
                if (out) { fwrite(buf, 1, c.size, out); fclose(out); }
            }
            continue;
        }
        u8* dst = (u8*)(uintptr_t)c.addr;
        if (c.kind == CHUNK_GFX) {                     // addresses are the saving process's: only the offsets count
            if (!gfx) { gfxSize = (u32)strtoul(c.name, NULL, 10); gfx = (u8*)calloc(gfxSize + 4, 1); gfxBase = c.addr; }
            if (!gfx || c.addr - gfxBase + c.size > gfxSize) Refuse("damaged chunk");
            dst = gfx + (c.addr - gfxBase);
        } else
        if (c.kind == CHUNK_SECTION) {
            u8* p; u32 n;
            c.name[sizeof(c.name) - 1] = 0;
            // Pieces of one section follow each other; the first names the start.
            if (!FindSection(c.name, &p, &n) || dst < p || dst + c.size > p + Align4(n)) Refuse("section %s of the exe has another size", c.name);
        } else if (c.kind == CHUNK_BLOB) {             // by the offset in the block: the first piece is at its start
            s32 b = -1;
            for (int i = 0; i < sBlobCount; i++) if (!strncmp(sBlobs[i].name, c.name, sizeof(c.name) - 1)) b = i;
            if (b >= 0 && !blobBase[b]) blobBase[b] = c.addr;
            if (b < 0 || c.addr - blobBase[b] + c.size > sBlobs[b].size) Refuse("block %s does not fit this exe", c.name);
            dst = (u8*)sBlobs[b].p + (c.addr - blobBase[b]);
        } else if (c.kind != CHUNK_MEM) Refuse("unknown chunk %u", c.kind);
        if (c.size > kPiece || c.packed > kPiece + 0x10000) Refuse("damaged chunk");
        if (!c.packed) { memset(dst, 0, c.size); continue; }
        SIZE_T got = 0;
        if (fread(buf, 1, c.packed, f) != c.packed || !unpack || !Decompress(unpack, buf, c.packed, dst, c.size, &got) || got != c.size)
            Refuse("damaged data (chunk %s at %08X)", c.name, c.addr);
    }
    fclose(f);
    free(buf);
    if (unpack) CloseDecompressor(unpack);
    if (gfx) PortGfxStateLoad(gfx, gfxSize);
    free(gfx);
    if (!sameBuild) {
        KeepCodeRange(code);
        s32 kept = KeepNewStatics(keep[0]) + KeepNewStatics(keep[1]);
        if (kept) fprintf(stderr, "[port] state: %d static(s) new in this build keep their initial value\n", kept);
    }
    memcpy(sResume, h.ctx, sizeof(sResume));
    memcpy(sResumeActive, h.active, sizeof(sResumeActive));
    sLoaded = TRUE;
    fprintf(stderr, "[port] state: loaded frame %d from %s\n", h.frame, sLoadPath);
    PortSchedAfterLoad();
    for (s32 i = 0; i < sOnLoadCount; i++) sOnLoad[i]();
    PortOsAfterLoad();                                 // the other game threads: each waits for its turn, or goes on in Save()
    PortStackResume(0, &sResume[0]);                   // and so does the main thread
}

#endif  // _WIN32
