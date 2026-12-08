// In-process sampling profiler for the PC port (PORT_SAMPLE=1; 2: the thread that started the game, not the one that draws): every millisecond it reads the instruction
// pointer of the game thread (the one that runs the game and draws its pictures; the others only wait), counts the ones inside the executable by address and writes build/pc/samples.txt
// at exit (address, count; resolve with tools/sample_report.py and monsterlab.map). Threads waiting in the
// system (ntdll/kernel) count as "other". No original code here.
#include <windows.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <atomic>

#include "port/port.h"
namespace {
std::map<unsigned, unsigned> sHist;
unsigned sOther, sDbg;
std::map<std::string, unsigned> sMods;
std::map<std::pair<unsigned, unsigned>, unsigned> sSys;   // samples in system code, by address and the return address into the exe
std::map<unsigned, unsigned> sCallers;      // callers of system code, by return address
std::map<unsigned, unsigned> sIncl;         // PORT_SAMPLE_FRAMES: return addresses into the exe found on the stack (inclusive time, a hint)
int sFrom = -1, sTo = -1;                   // PORT_SAMPLE_FRAMES=FROM-TO: only samples taken while these frames run
std::atomic<bool> sStop;
std::atomic<DWORD> sTarget;                 // the thread sampled
bool sMainOnly;                             // PORT_SAMPLE=2: stay on the thread that started it (the game logic)
HANDLE sThread;

void Write();
DWORD WINAPI SampleMain(void*) {
    HMODULE self = GetModuleHandleA(NULL);
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)((char*)self + ((IMAGE_DOS_HEADER*)self)->e_lfanew);
    unsigned lo = (unsigned)(size_t)self, hi = lo + nt->OptionalHeader.SizeOfImage;
    const IMAGE_SECTION_HEADER* text = IMAGE_FIRST_SECTION(nt);     // the first section: the code
    const unsigned codeLo = lo + text->VirtualAddress, codeHi = codeLo + text->Misc.VirtualSize;
    unsigned n = 0;
    while (!sStop) {
        if (++n % 200 == 0) Write();   // the process may leave without running atexit handlers
        if (sFrom >= 0) {
            const int f = PortFrameCount();
            if (f < sFrom || f > sTo) { Sleep(1); continue; }
        }
        HANDLE h = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT, FALSE, sTarget.load());
        if (h) {
            // While the thread is suspended it may own the heap or loader lock: no allocation, no module lookup
            // here (that deadlocked the sampler); only copy the registers and scan the stack.
            unsigned ip = 0, caller = 0;
            unsigned seen[48]; int ns = 0;
            bool have = false;
            if (SuspendThread(h) != (DWORD)-1) {
                CONTEXT c = {};
                c.ContextFlags = CONTEXT_CONTROL;
                if (GetThreadContext(h, &c)) {
                    ip = c.Eip; have = true;
                    if (sFrom >= 0) {   // the windowed profile: every return address into the exe on the stack (counted after the resume)
                        for (unsigned at = c.Esp; at < c.Esp + 0x8000 && ns < 48; at += 128) {
                            unsigned stack[32];
                            SIZE_T got = 0;
                            if (!ReadProcessMemory(GetCurrentProcess(), (LPCVOID)(size_t)at, stack, sizeof(stack), &got)) break;
                            for (SIZE_T i = 0; i < got / 4 && ns < 48; i++) if (stack[i] >= codeLo && stack[i] < codeHi) seen[ns++] = stack[i] - lo;
                        }
                    }
                    if (!(ip >= lo && ip < hi)) {
                        // ReadProcessMemory fails quietly where a plain read would fault into the port's exception handler.
                        // Read in small pieces: one that runs past the top of the stack fails as a whole.
                        for (unsigned at = c.Esp; !caller && at < c.Esp + 0x4000; at += 128) {
                            unsigned stack[32];
                            SIZE_T got = 0;
                            if (!ReadProcessMemory(GetCurrentProcess(), (LPCVOID)(size_t)at, stack, sizeof(stack), &got)) break;
                            for (SIZE_T i = 0; i < got / 4; i++) if (stack[i] >= codeLo && stack[i] < codeHi) { caller = stack[i] - lo; break; }
                        }
                    }
                }
                ResumeThread(h);
            }
            for (int i = 0; i < ns; i++) sIncl[seen[i]]++;
            if (have) {
                if (ip >= lo && ip < hi) sHist[ip - lo]++;
                else {
                    sOther++;
                    sSys[std::make_pair(ip, caller)]++;
                    if (caller) sCallers[caller]++;
                    HMODULE hm = NULL; char nm[MAX_PATH] = "?";
                    if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)(size_t)ip, &hm) && hm) GetModuleFileNameA(hm, nm, MAX_PATH);
                    const char* b2 = strrchr(nm, 92); sMods[b2 ? b2 + 1 : nm]++;
                }
            }
            CloseHandle(h);
        }
        Sleep(1);
    }
    return 0;
}

// "module!function" of a system address: the nearest export below it.
std::string SystemName(unsigned ip) {
    HMODULE hm = NULL;
    char path[MAX_PATH] = "?";
    if (!GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR)(size_t)ip, &hm) || !hm) return "?";
    GetModuleFileNameA(hm, path, MAX_PATH);
    const char* base = strrchr(path, 92);
    const char* m = (const char*)hm;
    const IMAGE_NT_HEADERS* nt = (const IMAGE_NT_HEADERS*)(m + ((const IMAGE_DOS_HEADER*)m)->e_lfanew);
    const IMAGE_DATA_DIRECTORY& d = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT];
    const char* best = "?";
    unsigned rva = ip - (unsigned)(size_t)m, at = 0;
    if (d.Size) {
        const IMAGE_EXPORT_DIRECTORY* e = (const IMAGE_EXPORT_DIRECTORY*)(m + d.VirtualAddress);
        const DWORD* fn = (const DWORD*)(m + e->AddressOfFunctions);
        const DWORD* names = (const DWORD*)(m + e->AddressOfNames);
        const WORD* ord = (const WORD*)(m + e->AddressOfNameOrdinals);
        for (DWORD i = 0; i < e->NumberOfNames; i++) if (fn[ord[i]] <= rva && fn[ord[i]] >= at) { at = fn[ord[i]]; best = m + names[i]; }
    }
    char off[24];
    sprintf(off, "+0x%X(rva%X)", rva - at, rva);
    return std::string(base ? base + 1 : path) + "!" + best + off;
}

void Write() {
    FILE* f = fopen("build/pc/samples.txt", "w");
    if (!f) return;
    fprintf(f, "other %u\n", sOther);
    for (auto& m : sMods) fprintf(f, "# %s %u\n", m.first.c_str(), m.second);
    std::map<std::string, unsigned> sys;
    for (auto& e : sSys) {
        char from[16];
        sprintf(from, "@%08X", e.first.second);
        sys[SystemName(e.first.first) + from] += e.second;
    }
    for (auto& e : sys) fprintf(f, "# fn:%s %u\n", e.first.c_str(), e.second);
    for (auto& e : sCallers) fprintf(f, "C%08X %u\n", e.first, e.second);
    for (auto& e : sHist) fprintf(f, "%08X %u\n", e.first, e.second);
    fclose(f);
}

}

// The thread to sample from now on (the renderer names the one that makes the pictures).
void PortSamplerThread(DWORD id) { if (!sMainOnly) sTarget = id; }

void PortSamplerStart() {
    const char* e = getenv("PORT_SAMPLE");
    if (!e || (*e != '1' && *e != '2') || sThread) return;
    sMainOnly = *e == '2';
    const char* w = getenv("PORT_SAMPLE_FRAMES");
    if (w && sscanf(w, "%d-%d", &sFrom, &sTo) != 2) sFrom = sTo = -1;
    sTarget = GetCurrentThreadId();         // the caller goes on to run the game
    sThread = CreateThread(NULL, 0, SampleMain, NULL, 0, NULL);
}
