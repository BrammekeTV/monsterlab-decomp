// PC platform layer: DVD (the extracted disc's files), VI (the 50 Hz retrace), and the SDK
// libraries that do nothing on PC yet (GX, AX, AI, SC, WPAD, KPAD, NAND): those only count their
// calls and log the first one. No original code. Design: docs/port_runtime.md.
//
// Functions are defined under the names the game code calls them by (symbols.txt), with the
// callers' parameter lists. A name like fn_8024F1E8 is an SDK function nobody has renamed yet;
// the comment says which one it is.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>

#include "port/port.h"
#include "port/port_mods.h"
#include "revolution.h"

int PortSelfTestOs(void);
int PortSelfTestInput(void);

#define STUB(name) PortStubCall(#name)

PORT_SAVED_BEGIN                                 // the emulated drive, video interface and GX state go into a savestate

extern "C" {

// ------------------------------------------------------------------ DVD
// DVDFileInfo, as the SDK lays it out (0x3C bytes); the game reads the length and the state.
struct DVDFileInfo {
    u8    cbPad0[0x0C];
    s32   state;          // 0x0C: 0 = done, 1 = busy
    u8    cbPad1[0x20];
    u32   startAddr;      // 0x30: on PC, index + 1 into sDvdFiles
    u32   length;         // 0x34
    void* callback;       // 0x38
};
static_assert(sizeof(DVDFileInfo) == 0x3C, "DVDFileInfo layout");
typedef void (*DVDCallback)(s32 result, DVDFileInfo* info);

struct DvdFile { FILE* f; BOOL used; u64 discOff; u32 size; char name[120]; char path[100]; };   // f, or discOff in the disc image
static DvdFile sDvdFiles[64];
static u32 sDvdOpens, sDvdReads, sDvdMisses;
static u64 sDvdBytes;

BOOL DVDInit(void) {
    PortMilestone("DVDInit");
    return TRUE;
}

// The game polls this in a loop while a read is pending (DiscRead_StepRequest). On the console the drive's
// interrupt preempts that loop; here the poll is where the interrupt thread gets to run.
s32 DVDGetDriveStatus(void) {
    PortYield();
    return 0;                                    // idle, no error
}

// Where a disc file's bytes are on this PC: a mod's file, the extracted disc, or a range of the disc image.
static BOOL DvdFind(const char* rel, FILE** file, u64* discOff, u32* discSize, BOOL log) {
    char host[MAX_PATH + 160];
    snprintf(host, sizeof(host), "%s\\files\\%s", gPortOptions.dataDir ? gPortOptions.dataDir : ".", rel);
    for (char* c = host; *c; c++) if (*c == '/') *c = '\\';
    FILE* f = NULL;
    // A mod's file of this path comes first (mods/<name>/files/...), for a disc image and a folder alike.
    char modHost[MAX_PATH];
    const char* mod = NULL;
    if (PortModsFindFile(rel, modHost, sizeof(modHost), &mod) && (f = fopen(modHost, "rb")) != NULL) {
        if (log) PortModsNoteOverride(mod, rel);
    } else if (PortDiscIsOpen() ? !PortDiscFind(rel, discOff, discSize) : !(f = fopen(host, "rb"))) {
        return FALSE;
    }
    *file = f;
    return TRUE;
}

// DVDOpen
s32 DVDOpen(char* path, u8* infoBytes) {
    DVDFileInfo* info = (DVDFileInfo*)infoBytes;
    const char* rel = path;
    while (*rel == '/' || *rel == '\\') rel++;
    u64 discOff = 0;
    u32 discSize = 0;
    FILE* f = NULL;
    if (!DvdFind(rel, &f, &discOff, &discSize, TRUE)) {
        sDvdMisses++;
        PortLog("disc: %s not found", path);
        return 0;
    }
    for (s32 i = 0; i < 64; i++) {
        DvdFile* d = &sDvdFiles[i];
        if (d->used) continue;
        d->used = TRUE;
        d->f = f;
        d->discOff = discOff;
        d->size = discSize;
        if (f) { fseek(f, 0, SEEK_END); d->size = (u32)ftell(f); }
        snprintf(d->name, sizeof(d->name), "disc: opened %s (%u bytes)", path, d->size);
        snprintf(d->path, sizeof(d->path), "%s", rel);
        memset(info, 0, sizeof(DVDFileInfo));
        info->startAddr = (u32)i + 1;
        info->length = d->size;
        sDvdOpens++;
        PortMilestone(d->name);
        return 1;
    }
    if (f) fclose(f);
    PortStop(7, "more than 64 disc files open");
    return 0;
}

// DVDClose
void DVDClose(u8* infoBytes) {
    DVDFileInfo* info = (DVDFileInfo*)infoBytes;
    if (info->startAddr == 0 || info->startAddr > 64) return;
    DvdFile* d = &sDvdFiles[info->startAddr - 1];
    if (d->f) fclose(d->f);
    d->f = NULL;
    d->used = FALSE;
    info->startAddr = 0;
}

// A state was loaded: the files the game has open are opened again in this process.
static void DvdAfterLoad(void) {
    for (DvdFile& d : sDvdFiles) {
        if (!d.used) continue;
        d.f = NULL;
        u32 size = 0;
        if (!DvdFind(d.path, &d.f, &d.discOff, &size, FALSE)) PortLog("state: the open disc file %s is not there any more", d.path);
    }
}
static struct DvdStateHook { DvdStateHook() { PortStateOnLoad(DvdAfterLoad); } } sDvdStateHook;

struct DvdDone { DVDFileInfo* info; s32 result; DVDCallback cb; };
static DvdDone sDvdDone[64];
static u32 sDvdDoneNext;

static void DvdDeliver(void* arg) {
    DvdDone* d = (DvdDone*)arg;
    d->info->state = 0;
    if (d->cb) d->cb(d->result, d->info);
    PortSignalChange();
}

// DVDReadAsyncPrio. The data is read at once; the callback arrives later from the interrupt
// thread, as the drive's interrupt does on the console.
s32 DVDReadAsync(u8* infoBytes, void* addr, s32 len, s32 offset, void* cb, s32 prio) {
    DVDFileInfo* info = (DVDFileInfo*)infoBytes;
    if (info->startAddr == 0 || info->startAddr > 64 || !sDvdFiles[info->startAddr - 1].used) return 0;
    DvdFile* d = &sDvdFiles[info->startAddr - 1];
    if (offset < 0 || (u32)offset > d->size) return 0;
    // A level file's read starts a scene change (the next level preloads while the current one fades out, then
    // loads): work that holds the game lock longer than the mixer's lead. Keep the sound device fed.
    if (_strnicmp(d->path, "Streams/", 8) == 0 && _strnicmp(d->path + 8, "shared_", 7) != 0) PortAudioPrebuffer();
    s32 got;
    if (d->f) {
        fseek(d->f, offset, SEEK_SET);
        got = (s32)fread(addr, 1, (size_t)len, d->f);
    } else {
        got = (s32)std::min((u32)len, d->size - (u32)offset);
        if (got > 0 && !PortDiscRead(d->discOff + (u32)offset, addr, (u32)got)) got = 0;
    }
    sDvdReads++;
    sDvdBytes += (u32)got;
    if (got > 0) PortFileRead(d->path, (u32)offset, (u8*)addr, (u32)got);
    // The drive transfers whole 32-byte units, so a read that ends within the file size rounded
    // up to 32 delivers the length that was asked for (DvdStream_GetWindow asks for the rounded length
    // of a file's last part and takes anything else as a failed read). The rest is zero.
    if (got >= 0 && got < len && (u32)offset + (u32)len <= ((d->size + 0x1Fu) & ~0x1Fu)) {
        memset((u8*)addr + got, 0, (size_t)(len - got));
        got = len;
    }
    info->state = 1;
    info->callback = cb;
    DvdDone* done = &sDvdDone[sDvdDoneNext++ % 64];
    done->info = info;
    done->result = got;
    done->cb = (DVDCallback)cb;
    PortQueueInterrupt(DvdDeliver, done);
    return 1;
}

}  // extern "C"

// SDK functions the game calls that have no PC implementation yet and whose effect the boot does
// not depend on: a call logs once, returns 0 and is counted in the boot summary. Listed by
// original address, so a rename in symbols.txt does not matter. Everything not listed here stops
// the run when called. Add an entry only after checking in the asm what the function is.
const char* PortSoftSdk(u32 addr) {
    static const struct { u32 addr; const char* what; } kSoft[] = {
        {0x80264EE8, "audio: mixer init (fn_80264EE8)"},
        {0x80264F70, "audio: sequencer init (fn_80264F70)"},
        {0x8027FF24, "KPADReset (fn_8027FF24)"},
        // OSSetPeriodicAlarm: its only caller so far is the audio tick (Audio_AlarmCallback), which needs AX.
        {0x80234394, "OSSetPeriodicAlarm for the audio tick (OSSetPeriodicAlarm): not started"},
        // The SDK's HOME-button menu library (HBM), used by HomeButtonInit and the game's
        // home-menu update and draw. There is no HOME menu on PC yet: every call does nothing
        // and returns 0 ("no button selected").
        {0x802C8AB4, "HOME menu: create (HBMCreate)"},
        {0x802C8DE4, "HOME menu: aspect adjust (HBMSetAdjustFlag)"},
        {0x802C8E00, "HOME menu: sound set-up (HBMCreateSound)"},
        {0x802C8C04, "HOME menu: HBMInit"},
        {0x802C8C38, "HOME menu: HBMCalc"},
        {0x802C8C88, "HOME menu: HBMDraw"},
        {0x802C8DF4, "HOME menu: HBMStartBlackOut"},
        {0x802C8E04, "HOME menu: HBMUpdateSound"},
        // Wii Remote library calls that do nothing while there is no controller on PC.
        {0x802727E0, "WPAD: rumble motor (WPADDisconnect)"},
        {0x80272AB0, "WPAD: WPADSetDataFormat"},
        {0x802737A8, "WPAD: speaker control (WPADControlSpeaker)"},
        {0x80274F80, "WPAD: can send speaker data (WPADCanSendStreamData)"},
        {0x80275004, "WPAD: send speaker data (WPADSendStreamData)"},
        {0x8027D270, "KPAD: pointer parameter (KPADSetPosParam)"},
        {0x8027D28C, "KPAD: pointer parameter (KPADSetHoriParam)"},
        // Registers a function and calls it with two words (from Bink_UseAxSound, argument BinkOpenAX,
        // SDK code). What library this starts is not known yet.
        {0x802B4140, "library start through BinkSetSoundSystem (BinkOpenAX): not started"},
    };
    for (const auto& e : kSoft) if (e.addr == addr) return e.what;
    return NULL;
}

// SCGetSoundMode (the SDK reads item 0x11 and falls back to 1): 0 mono, 1 stereo, 2 surround.
extern "C" u8 SCGetSoundMode(void) { return 1; }

// KPADRead / WPADProbe: port_input.cpp.

const char* PortDvdStats(char* buf, u32 n) {
    snprintf(buf, n, "%u file(s) opened, %u read(s), %.1f MB read, %u file(s) not found",
             sDvdOpens, sDvdReads, sDvdBytes / 1048576.0, sDvdMisses);
    return buf;
}

extern "C" {

// ------------------------------------------------------------------ VI
static VIRetraceCallback sPreRetrace, sPostRetrace;
static u32   sRetraceCount;
static s64   sNextRetrace;                      // game clock ticks (port.h)
static BOOL  sFramePending;

void VIInit(void) { PortMilestone("VIInit"); }
VIRetraceCallback VISetPreRetraceCallback(VIRetraceCallback cb) { VIRetraceCallback p = sPreRetrace; sPreRetrace = cb; return p; }
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback cb) { VIRetraceCallback p = sPostRetrace; sPostRetrace = cb; return p; }
void VISetNextFrameBuffer(void* fb) { sFramePending = TRUE; }
void VISetBlack(BOOL black) { STUB(VISetBlack); }
u32  VIGetTvFormat(void) { return 1; }           // PAL

// GXRenderModeObj as VIConfigure last got it: the size and position of the picture.
u8  gPortViMode[0x3C];
static u32 sRetraceHz = 50;                      // PAL until VIConfigure says otherwise

// VIGetDTVStatus: no component cable, so no progressive scan
u32 fn_80245BF8(void) { return 0; }

// VIConfigure. The TV format is bits 2+ of viTVMode: PAL (1) is 50 fields per second, the
// others (NTSC, MPAL, EURGB60) are 60.
void fn_80244ED0(u8* renderMode) {
    memcpy(gPortViMode, renderMode, sizeof(gPortViMode));
    u32 format = *(u32*)renderMode >> 2;
    sRetraceHz = (format == 1) ? 50 : 60;
    static char what[96];
    snprintf(what, sizeof(what), "VIConfigure: %ux%u, %u Hz", *(u16*)(renderMode + 4), *(u16*)(renderMode + 8),
             format == 1 ? 50 : 60);
    PortMilestone(what);
}

// VIWaitForRetrace: sleeps until the next retrace interrupt
s32 fn_80244950(void) {
    u32 count = sRetraceCount;
    LARGE_INTEGER t0, t1;
    QueryPerformanceCounter(&t0);
    while (count == sRetraceCount) PortWaitChange();
    QueryPerformanceCounter(&t1);
    gPortWaitTicks += t1.QuadPart - t0.QuadPart;
    return 0;
}

void VIFlush(void) {
    if (!sFramePending) return;
    sFramePending = FALSE;
    PortMilestone("first frame presented (VISetNextFrameBuffer + VIFlush)");
    PortStateScrubStack();                              // a state saved in there lists what its stacks point into
    PortFrameDone();
}

// ------------------------------------------------------------------ GX (nothing is drawn yet)
// State the SDK-level GX calls record; the command stream is handled in port_gx.cpp.
PortGxState gPortGx;
static void BpLoad(u32 word);

static void XfLoad(u32 addr, const f32* values, u32 count) {
    PortGxWrite8(0x10);
    PortGxWrite16((u16)(count - 1));
    PortGxWrite16((u16)addr);
    for (u32 i = 0; i < count; i++) PortGxWriteF32(values[i]);
}
// ids 0-63 are rows of the position/texture matrix memory (four floats a row), 64 and up the
// post-transform matrices at 0x500; type 1 is a 2x4 matrix.
void GXLoadTexMtxImm(const Mtx m, u32 id, int type) {
    XfLoad(id >= 64 ? 0x500 + (id - 64) * 4 : id * 4, &m[0][0], type == 1 ? 8 : 12);
}


// The vertex descriptor and formats set through the SDK are sent as CP registers at the next
// GXBegin, as the SDK does (it marks them dirty and flushes on the first draw).
void PortGxFlushState(void);                    // port_gxstate.cpp: the SDK's dirty GX state
static BOOL sVcdDirty;
static u8   sVatDirty;                          // one bit per format

// GXClearVtxDesc
void GXClearVtxDesc(void) {
    memset(gPortGx.vtxDesc, 0, sizeof(gPortGx.vtxDesc));
    gPortGx.vtxDesc[9] = 1;                      // position: direct
    sVcdDirty = TRUE;
}
// GXSetVtxDesc(attr, type)
void GXSetVtxDesc(s32 attr, s32 type) {
    if ((u32)attr < 26) gPortGx.vtxDesc[attr] = (u8)type;
    sVcdDirty = TRUE;
}
// GXSetVtxAttrFmt(format, attr, component count, component type, fraction bits)
void GXSetVtxAttrFmt(s32 fmt, s32 attr, s32 cnt, s32 type, s32 frac) {
    if ((u32)fmt < 8 && (u32)attr < 26) {
        gPortGx.vtxFmt[fmt][attr].cnt = (u8)cnt;
        gPortGx.vtxFmt[fmt][attr].type = (u8)type;
        gPortGx.vtxFmt[fmt][attr].frac = (u8)frac;
        sVatDirty |= (u8)(1u << fmt);
    }
}

static void BpLoad(u32 word) {
    PortGxWrite8(0x61);
    PortGxWrite32(word);
}

static void CpLoad(u8 reg, u32 value) {
    PortGxWrite8(0x08);
    PortGxWrite8(reg);
    PortGxWrite32(value);
}

static void FlushVertexState(void) {
    if (sVcdDirty) {
        const u8* d = gPortGx.vtxDesc;
        u32 lo = 0, hi = 0;
        for (u32 i = 0; i < 9; i++) if (d[i]) lo |= 1u << i;             // matrix indices are 0/1
        u32 nrm = d[25] ? d[25] : d[10];                                 // attribute 25: normal + binormal + tangent
        lo |= (u32)(d[9] & 3) << 9 | (nrm & 3) << 11 | (u32)(d[11] & 3) << 13 | (u32)(d[12] & 3) << 15;
        for (u32 i = 0; i < 8; i++) hi |= (u32)(d[13 + i] & 3) << (i * 2);
        CpLoad(0x50, lo);
        CpLoad(0x60, hi);
        sVcdDirty = FALSE;
    }
    for (u32 f = 0; f < 8; f++) {
        if (!(sVatDirty & (1u << f))) continue;
        const auto* v = gPortGx.vtxFmt[f];
        u32 nbt = gPortGx.vtxDesc[25] ? 1u : 0u;
        const auto& n = nbt ? v[25] : v[10];
        u32 a = (u32)(v[9].cnt & 1) | (u32)(v[9].type & 7) << 1 | (u32)(v[9].frac & 31) << 4 |
                (u32)(n.cnt != 0) << 9 | (u32)(n.type & 7) << 10 |
                (u32)(v[11].cnt & 1) << 13 | (u32)(v[11].type & 7) << 14 |
                (u32)(v[12].cnt & 1) << 17 | (u32)(v[12].type & 7) << 18 |
                (u32)(v[13].cnt & 1) << 21 | (u32)(v[13].type & 7) << 22 | (u32)(v[13].frac & 31) << 25 |
                1u << 30 | (u32)(n.cnt == 2) << 31;
        u32 b = (u32)(v[14].cnt & 1) | (u32)(v[14].type & 7) << 1 | (u32)(v[14].frac & 31) << 4 |
                (u32)(v[15].cnt & 1) << 9 | (u32)(v[15].type & 7) << 10 | (u32)(v[15].frac & 31) << 13 |
                (u32)(v[16].cnt & 1) << 18 | (u32)(v[16].type & 7) << 19 | (u32)(v[16].frac & 31) << 22 |
                (u32)(v[17].cnt & 1) << 27 | (u32)(v[17].type & 7) << 28 | 1u << 31;
        u32 c = (u32)(v[17].frac & 31) |
                (u32)(v[18].cnt & 1) << 5 | (u32)(v[18].type & 7) << 6 | (u32)(v[18].frac & 31) << 9 |
                (u32)(v[19].cnt & 1) << 14 | (u32)(v[19].type & 7) << 15 | (u32)(v[19].frac & 31) << 18 |
                (u32)(v[20].cnt & 1) << 23 | (u32)(v[20].type & 7) << 24 | (u32)(v[20].frac & 31) << 27;
        CpLoad((u8)(0x70 + f), a);
        CpLoad((u8)(0x80 + f), b);
        CpLoad((u8)(0x90 + f), c);
    }
    sVatDirty = 0;
}
// GXInvalidateVtxCache
void GXInvalidateVtxCache(void) { STUB(GXInvalidateVtxCache); }
// GXInvalidateTexAll
void GXInvalidateTexAll(void) { STUB(GXInvalidateTexAll); }
// GXBegin(primitive, vertex format, vertex count); the vertices follow through GXWGFifo
void GXBegin(s32 prim, s32 fmt, s32 count) {
    PortGxFlushState();
    FlushVertexState();
    PortGxWrite8((u8)(prim | fmt));
    PortGxWrite16((u16)count);
}

// GXSetViewport
void GXSetViewport(f32 left, f32 top, f32 w, f32 h, f32 nearZ, f32 farZ) {
    PortGxWrite8(0x10); PortGxWrite16(5); PortGxWrite16(0x101A);
    PortGxWriteF32(w * 0.5f); PortGxWriteF32(-h * 0.5f); PortGxWriteF32((farZ - nearZ) * 16777215.0f);
    PortGxWriteF32(left + w * 0.5f + 342.0f); PortGxWriteF32(top + h * 0.5f + 342.0f); PortGxWriteF32(farZ * 16777215.0f);
    gPortGx.viewport[0] = left; gPortGx.viewport[1] = top; gPortGx.viewport[2] = w;
    gPortGx.viewport[3] = h;    gPortGx.viewport[4] = nearZ; gPortGx.viewport[5] = farZ;
}
// GXSetScissor
void GXSetScissor(s32 x, s32 y, s32 w, s32 h) {
    STUB(GXSetScissor);
    gPortGx.scissor[0] = x; gPortGx.scissor[1] = y; gPortGx.scissor[2] = w; gPortGx.scissor[3] = h;
    BpLoad(0x20000000 | (u32)((y + 342) & 0xFFF) | (u32)((x + 342) & 0xFFF) << 12);
    BpLoad(0x21000000 | (u32)((y + h + 341) & 0xFFF) | (u32)((x + w + 341) & 0xFFF) << 12);
}
// GXSetDispCopyYScale: returns the number of frame buffer lines the copy produces
// (the SDK's __GXGetNumXfbLines on the copy source height).
u32 GXSetDispCopyYScale(f32 yScale) {
    STUB(GXSetDispCopyYScale);
    gPortGx.copyYScale = yScale;
    u32 scale = (u32)(256.0f / yScale) & 0x1FF;
    u32 srcLines = (u32)gPortGx.copySrc[3];
    if (srcLines == 0) srcLines = *(u16*)(gPortViMode + 6);   // GXInit's default: the mode's EFB height
    if (scale == 0 || srcLines == 0) return srcLines;
    u32 lines = ((srcLines - 1) * 256) / scale + 1;
    if (scale > 0x80 && scale < 0x100) {
        u32 odd = scale;
        while ((odd & 1) == 0) odd >>= 1;
        if (srcLines % odd == 0) lines++;
    }
    if (lines > 0x400) lines = 0x400;
    return lines;
}
// GXSetDispCopySrc
void GXSetDispCopySrc(s32 x, s32 y, s32 w, s32 h) {
    gPortGx.copySrc[0] = x; gPortGx.copySrc[1] = y; gPortGx.copySrc[2] = w; gPortGx.copySrc[3] = h;
    BpLoad(0x49000000 | (u32)(x & 0x3FF) | (u32)(y & 0x3FF) << 10);
    BpLoad(0x4A000000 | (u32)((w - 1) & 0x3FF) | (u32)((h - 1) & 0x3FF) << 10);
}
// GXSetDispCopyDst(frame buffer width, lines)
void GXSetDispCopyDst(s32 w, u32 h) {
    STUB(GXSetDispCopyDst);
    gPortGx.copyDst[0] = w; gPortGx.copyDst[1] = (s32)h;
}
// GXSetCopyFilter(antialias, sample pattern[12][2], vertical filter on, coefficients[7])
void GXSetCopyFilter(u32 aa, u8* pattern, s32 vf, u8* vfilter) {
    STUB(GXSetCopyFilter);
    gPortGx.copyAa = (u8)aa;
    gPortGx.copyVf = (u8)vf;
    if (pattern) memcpy(gPortGx.copyPattern, pattern, sizeof(gPortGx.copyPattern));
    if (vfilter) memcpy(gPortGx.copyVfilter, vfilter, sizeof(gPortGx.copyVfilter));
}
// GXSetDispCopyGamma
void fn_8024BFB8(s32 gamma) { STUB(GXSetDispCopyGamma); gPortGx.copyGamma = gamma; }
// GXSetCopyClear(colour, z): what the frame buffer is cleared to after a copy
void GXSetCopyClear(u8* color, u32 z) {
    memcpy(gPortGx.clearColor, color, 4);
    gPortGx.clearZ = z;
    BpLoad(0x4F000000 | (u32)color[3] << 8 | color[0]);     // alpha, red
    BpLoad(0x50000000 | (u32)color[1] << 8 | color[2]);     // green, blue
    BpLoad(0x51000000 | (z & 0xFFFFFF));
}
// GXCopyDisp(frame buffer, clear): copies the picture to the frame buffer VI shows
void GXCopyDisp(void* fb, s32 clear) {
    gPortGx.lastCopyDst = fb;
    BpLoad(0x4B000000 | (((u32)(uintptr_t)fb & 0x3FFFFFFF) >> 5));
    BpLoad(0x52000000 | 0x4000 | (clear ? 0x800u : 0u));    // to the display, then clear
}

// ---- the rest of the GX state the game's default-state reset (Rend_ResetGXDefaults) sets ----
// Geometry

// Matrices. Position/normal matrix ids are multiples of 3 (10 slots); texture matrix ids are
// 30 + 3n, 60 is the identity, post-transform ones are 64 + 3n with 125 the identity.
// GXLoadPosMtxImm
void GXLoadPosMtxImm(f32* mtx, s32 id) { XfLoad((u32)id * 4, mtx, 12); }
// GXLoadNrmMtxImm (the upper 3x3 of a 3x4 matrix)
void GXLoadNrmMtxImm(f32* mtx, s32 id) {
    f32 m[9] = {mtx[0], mtx[1], mtx[2], mtx[4], mtx[5], mtx[6], mtx[8], mtx[9], mtx[10]};
    XfLoad(0x400 + (u32)id * 3, m, 9);
}
// GXLoadTexMtxImm, under its unnamed symbol (RendInit calls it by name)
void fn_8024E348(f32* mtx, s32 id, s32 type) { GXLoadTexMtxImm((const f32(*)[4])mtx, (u32)id, type); }

// Lighting channels

// TEV

// Pixel pipeline
// GXSetCopyClamp
void GXSetCopyClamp(s32 clamp) { STUB(GXSetCopyClamp); }
// GXSetDispCopyFrame2Field
void GXSetDispCopyFrame2Field(s32 mode) { STUB(GXSetDispCopyFrame2Field); }
// GXClearBoundingBox
void GXClearBoundingBox(void) { STUB(GXClearBoundingBox); }

// Direct frame buffer access ("poke") settings and performance counters
void GXPokeColorUpdate(s32 enable) { STUB(GXPokeColorUpdate); }
void GXPokeAlphaUpdate(s32 enable) { STUB(GXPokeAlphaUpdate); }
void GXPokeDither(s32 enable) { STUB(GXPokeDither); }
void GXPokeBlendMode(s32 type, s32 src, s32 dst, s32 op) { STUB(GXPokeBlendMode); }
void GXPokeAlphaMode(s32 func, s32 threshold) { STUB(GXPokeAlphaMode); }
void GXPokeAlphaRead(s32 mode) { STUB(GXPokeAlphaRead); }
void GXPokeDstAlpha(s32 enable, s32 alpha) { STUB(GXPokeDstAlpha); }
void GXPokeZMode(s32 enable, s32 func, s32 update) { STUB(GXPokeZMode); }
void GXSetGPMetric(s32 perf0, s32 perf1) { STUB(GXSetGPMetric); }
void fn_8024EE38(void) { STUB(GXClearGPMetric); }

// ------------------------------------------------------------------ MTX
// PSMTXIdentity (3x4)
void PSMTXIdentity(f32* mtx) {
    for (int i = 0; i < 12; i++) mtx[i] = 0.0f;
    mtx[0] = mtx[5] = mtx[10] = 1.0f;
}

// ------------------------------------------------------------------ SC, WPAD, KPAD (AI, AX: port_audio.cpp)
void SCInit(void) { PortMilestone("SCInit"); }
s32  SCCheckStatus(void) { return 0; }           // settings are loaded
u8   SCGetAspectRatio(void) { return gPortSettings.wide ? 1 : 0; }   // 1 = 16:9 (--aspect)
u8   SCGetLanguage(void) { return 1; }           // English
// SCGetProgressiveMode: off
u8   SCGetProgressiveMode(void) { return 0; }
// SCGetEuRgb60Mode: on, so a PAL game runs at 60 Hz with 480 lines
u8   SCGetEuRgb60Mode(void) { return 1; }


static WPADAlloc sWpadAlloc;
static WPADFree  sWpadFree;
void WPADRegisterAllocator(WPADAlloc alloc, WPADFree free) { sWpadAlloc = alloc; sWpadFree = free; }
void WPADSetConnectCallback(s32 chan, void (*cb)(s32, s32)) { STUB(WPADSetConnectCallback); }
void WPADControlMotor(s32 chan, u32 command) { STUB(WPADControlMotor); }
void KPADInit(void) { STUB(KPADInit); }

}  // extern "C"

s64 PortViNextTicks(void) { return sNextRetrace; }

void PortViTick(void) {
    s64 period = (s64)(OSGetBusClock() / 4) / sRetraceHz;      // exact: 50 and 60 divide the 60.75 MHz timer
    s64 now = PortTicks();
    if (sNextRetrace == 0) sNextRetrace = now + period;
    if (now < sNextRetrace) return;
    sNextRetrace += period;                      // 50 or 60 fields per second (VIConfigure)
    if (now - sNextRetrace > 10 * period) sNextRetrace = now + period;
    sRetraceCount++;
    if (sPreRetrace) sPreRetrace(sRetraceCount);
    if (sPostRetrace) sPostRetrace(sRetraceCount);
    PortSignalChange();
}

// ------------------------------------------------------------------ self-test (no game data)
static s32 sTestResult = -1;
static void TestReadDone(s32 result, DVDFileInfo* info) { sTestResult = result; }
static u32 sTestRetraces;
static void TestRetrace(u32 count) { sTestRetraces++; }

int PortSelfTestSdk(void) {
    int fails = PortSelfTestOs();
    fails += PortSelfTestInput();
#define CHECK(cond) do { if (!(cond)) { fails++; PortLog("self-test FAILED: %s (line %d)", #cond, __LINE__); } } while (0)
    // A disc file: open by its disc path, read part of it into Wii memory, completion by callback.
    char dir[MAX_PATH], sub[MAX_PATH + 32], file[MAX_PATH + 64];
    GetTempPathA(MAX_PATH, dir);
    snprintf(sub, sizeof(sub), "%smonsterlab_selftest_%lu", dir, GetCurrentProcessId());
    CreateDirectoryA(sub, NULL);
    snprintf(file, sizeof(file), "%s\\files", sub);
    CreateDirectoryA(file, NULL);
    snprintf(file, sizeof(file), "%s\\files\\test.bin", sub);
    FILE* f = fopen(file, "wb");
    CHECK(f != NULL);
    if (f) {
        for (int i = 0; i < 4096; i++) fputc(i & 0xFF, f);
        fclose(f);
        const char* savedDir = gPortOptions.dataDir;
        gPortOptions.dataDir = sub;
        u8 info[0x3C];
        u8* dst = (u8*)(uintptr_t)(PORT_MEM2_BASE + 0x02000000);
        CHECK(DVDOpen((char*)"/test.bin", info) == 1);
        CHECK(*(u32*)(info + 0x34) == 4096);
        CHECK(DVDReadAsync(info, dst, 0x100, 0x800, (void*)TestReadDone, 2) == 1);
        for (int i = 0; i < 200 && sTestResult < 0; i++) PortWaitChange();
        CHECK(sTestResult == 0x100 && dst[0] == 0 && dst[0xFF] == 0xFF && *(s32*)(info + 0x0C) == 0);
        DVDClose(info);
        CHECK(DVDOpen((char*)"/missing.bin", info) == 0);
        // A mod's file comes instead of the disc's, found by DVDOpen itself; a mod may add a file too.
        static PortMod keepMods[PORT_MAX_MODS];
        memcpy(keepMods, gPortMods, sizeof(keepMods));
        int keepCount = gPortModCount;
        BOOL keepOff = gPortOptions.noMods;
        char keepDir[MAX_PATH], mods[MAX_PATH + 64], p[MAX_PATH + 128];
        snprintf(keepDir, sizeof(keepDir), "%s", PortModsDir());
        snprintf(mods, sizeof(mods), "%s\\mods", sub);
        for (const char* d : {"", "\\Selftest", "\\Selftest\\files"}) { snprintf(p, sizeof(p), "%s%s", mods, d); CreateDirectoryA(p, NULL); }
        for (const char* n : {"test.bin", "added.bin"}) {
            snprintf(p, sizeof(p), "%s\\Selftest\\files\\%s", mods, n);
            FILE* m = fopen(p, "wb");
            if (m) { fputs("modded!", m); fclose(m); }
        }
        gPortModCount = 0;
        gPortOptions.noMods = FALSE;
        PortModsSetDir(mods);
        PortModsScan();
        for (const char* n : {"/TEST.BIN", "/added.bin"}) {
            BOOL open = DVDOpen((char*)n, info) == 1;
            CHECK(open && *(u32*)(info + 0x34) == 7);
            if (open) DVDClose(info);
        }
        for (const char* n : {"\\Selftest\\files\\test.bin", "\\Selftest\\files\\added.bin"}) { snprintf(p, sizeof(p), "%s%s", mods, n); DeleteFileA(p); }
        for (const char* d : {"\\Selftest\\files", "\\Selftest", ""}) { snprintf(p, sizeof(p), "%s%s", mods, d); RemoveDirectoryA(p); }
        memcpy(gPortMods, keepMods, sizeof(keepMods));
        gPortModCount = keepCount;
        gPortOptions.noMods = keepOff;
        PortModsSetDir(keepDir);
        PortModsRefreshTextures();
        gPortOptions.dataDir = savedDir;
        DeleteFileA(file);
        snprintf(file, sizeof(file), "%s\\files", sub);
        RemoveDirectoryA(file);
        RemoveDirectoryA(sub);
    }
    // The retrace interrupt arrives while the game thread polls the clock.
    VISetPostRetraceCallback(TestRetrace);
    OSTime until = OSGetTime() + OS_TIMER_CLOCK / 5;
    while (OSGetTime() < until && sTestRetraces < 3) {
    }
    CHECK(sTestRetraces >= 3);
    VISetPostRetraceCallback(NULL);
#undef CHECK
    return fails;
}

PORT_SAVED_END

#endif  // _WIN32
