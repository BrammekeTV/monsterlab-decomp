#include <stdint.h>
#include "game/fp_convert.h"
#include "types.h"
#include "game/part.h"
#include "engine/math.h"
#include <math.h>
#include <string.h>
#include "revolution.h"
#include <stdarg.h>
#include <stdio.h>
#include "system/sys.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void Net_SubmitCurrentPacket(void);                                         // 0x801F3BB8

void fn_801F5E48(void* a, s32 b);                               // 0x801F5E48

void fn_801F5E4C(void* a, s32 b);                               // 0x801F5E4C

void NetPacketBuf_Reset(u8* slot);                                     // 0x801F5B30
}

extern u8 gPacketRing[];                                       // 0x804DD568 (ring: +0 flag, +8 head, +0xC tail, +0x10 cap, +0x14 base, 0x400-byte slots)

extern u8 gNetPacketLock[];                                       // 0x804FB5E0

extern u8* gNetCurrentPacket;                                        // 0x805FB95C (current packet)

extern void* gNetDriver;                                      // 0x805FB964 (network driver)

extern void* gNetCurrentTarget;                                      // 0x805FB968 (current target)

extern s32 gNetActive;                                        // 0x805FB970

extern s32 gNetEnabled;                                        // 0x805FB974

extern s32 gNetThrottled;                                        // 0x805FB994

extern s32 gLockDepth;                                        // 0x805FB9D8

extern s32 lbl_805FB9AC;                                        // 0x805FB9AC

extern s32 gNetSendSequence;                                        // 0x805F97F8

extern "C" {
typedef s32 (*VFn_ret)(void*);

u32 Crc32Update(s32 seed, void* data, u32 len);

u8* NetPacketBuf_Append(u8* p, s32 id, s32 a, s32 b, s32 c, s32 d);

extern s32 gNetAckSequences[];

extern f32 gEventMgrTimeStep;

extern s32 gNetAckCount;

extern f32 gNetTime;

extern u32 gNetSendsThisSecond;

extern s32 gNetSendSecondStart;
}

typedef s32 (*MovieFn0)(void*);

typedef s32 (*MovieFnSend)(void*, void*, s32);

extern "C" {
s32   FileStream_Open(u8* file, const char* name, const char* mode);   // 0x80146808

s32   FileStream_Read(u8* file, void* buf, s32 size);                  // 0x80146930

void  FileStream_Close(u8* file);                                       // 0x801469FC

s32   FileStream_GetSize(u8* file);                                       // 0x80146A58

void* MemAllocDefault(u32 size);                                   // 0x801D4650

char* fn_80338BC0(char* s, const char* sub);                       // 0x80338BC0 (strstr)

extern void* gSubtitleText;  // 0x805FB700

extern void* gSubtitleTable;  // 0x805FB704

extern s32 gSubtitleCount;  // 0x805FB708

void  Rend_ResetGXDefaults(void);                                           // 0x8015D660

void  ScreenText_DrawAtlas(u8* p);                                          // 0x80188E5C

void  ScreenText_MeasureString(const char* text, s32* w, s32* h);               // 0x80188EDC (text size)

void  ScreenText_Printf(const char* fmt, ...);                           // 0x80188F00

s32   Subtitle_GetLineCount(s32 a3);                                         // 0x801C6604

void Movie_DrawTexturedQuad(u8* tex, u32 color, f32 x0, f32 x1, f32 y0, f32 y1, f32 u0, f32 u1, f32 v0, f32 v1);                                           // 0x802044C0

void  C_MTXOrtho(f32* mtx, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);  // 0x8024849C

void  GXSetVtxDesc(s32 a, s32 b);                                   // 0x8024A3A4

void  GXClearVtxDesc(void);                                           // 0x8024A7E4

void  GXSetVtxAttrFmt(s32 a, s32 b, s32 c, s32 d, s32 e);             // 0x8024A818

void  GXSetTexCoordGen2(s32 coord, s32 func, s32 src, s32 mtx, s32 normalize, s32 postMtx);  // 0x8024AC4C

void  GXSetNumTexGens(s32 a);                                          // 0x8024AE74

void  GXBegin(s32 a, s32 b, s32 c);                            // 0x8024B974

void  GXSetCopyFilter(u32 aa, u8* pattern, s32 vf, u8* vfilter);       // 0x8024BDD4: GXSetCopyFilter

void  GXSetNumChans(s32 a);                                          // 0x8024C2F0

void  GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);  // 0x8024C314

void  GXInitTexObjCI(u8* obj, void* image, s32 w, s32 h, s32 fmt, s32 wrapS, s32 wrapT, s32 mip, s32 extra);  // 0x8024C5C4 (9th arg on the stack)

void  GXLoadTexObj(u8* obj, s32 id);                                // 0x8024C91C

void  GXInitTlutObj(u8* obj, void* lut, s32 fmt, s32 n);             // 0x8024C970

void  fn_8024C998(u8* obj, s32 id);                                // 0x8024C998

void  fn_8024D59C(s32 a, s32 b, s32 c, s32 d, s32 e);             // 0x8024D59C

void  fn_8024D5DC(s32 a, s32 b, s32 c, s32 d, s32 e);             // 0x8024D5DC

void  fn_8024D61C(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);      // 0x8024D61C

void  fn_8024D674(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);      // 0x8024D674

void  fn_8024D6CC(s32 id, u32* color);                             // 0x8024D6CC (reads the packed RGBA word)

void  GXSetTevOrder(s32 a, s32 b, s32 c, s32 d);                    // 0x8024DA08

void  GXSetNumTevStages(s32 a);                                          // 0x8024DB64

void  GXSetBlendMode(s32 a, s32 b, s32 c, s32 d);                    // 0x8024DED8

void  GXSetZMode(s32 a, s32 b, s32 c);                            // 0x8024DF80

void  GXSetProjection(f32* mtx, s32 a);                                // 0x8024E1D0

void  GXSetCurrentMtx(s32 a);                                          // 0x8024E328

extern s32 gScreenHeight;

extern s32 gScreenWidth;

extern u8  gScreenSize[];          // 0x80412BE0 (static record)

extern f32 gHomeButtonIconQuad[];          // 0x804FDA40 (quad vertex data)

extern const char lbl_805F98F8[];   // 0x805F98F8 ("%s")

extern u8  lbl_80600300;            // 0x80600300

extern u8  lbl_80600301;            // 0x80600301

extern u8  lbl_80600302;            // 0x80600302

extern s32 gScreenTextX;            // 0x805FB628

extern s32 gScreenTextY;            // 0x805FB62C

extern s32 gScreenTextLineHeight;            // 0x805FB63C

extern u8* lbl_805FBA78;            // 0x805FBA78

extern u8  gHomeButtonIconFade;            // 0x805FBA7C

char*  fn_80338A9C(char* s, const char* delim);                                // 0x80338A9C (strtok)

s32    atoi(const char* s);                                             // 0x8033AB2C (atoi)


u32    strlen(const char* s);

extern u8 lbl_803B4DD0[];     // 0x803B4DD0 (+0x38: locale block, +8: char class table)

s32   Movie_BuildRowMaskTexture(u8* buf, u8* texObj, s32* outA, s32* outB, s32 n);  // 0x80205208 (returns the bytes used)

void  Movie_ComputePlaneSizes(u8* p, s32* a, s32* b, s32* c, s32* d, s32* e, u32* f, s32* g);  // 0x80205310

void  GXInitTexObj(u8* obj, void* image, s32 w, s32 h, s32 fmt, s32 wrapS, s32 wrapT, s32 mip);  // 0x8024C3B8

void  GXInitTexObjLOD(u8* obj, s32 a, s32 b, s32 c, s32 d, s32 e, f32 f, f32 g, f32 h);  // 0x8024C60C

void* radmalloc(s32 size, s32 align);                         // 0x802BE160

void  radfree(void* h);                                     // 0x802BE220

void Movie_SetupDrawState(void);                                                      // 0x8020574C

void GXSetDrawSync(u32 token);                                                 // 0x8024B298 (GXSetDrawSync)

void GXSetTevIndirect(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j);  // 0x8024D0BC (two stack args)

void GXSetIndTexMtx(s32 a, const f32* p, s32 c);                                // 0x8024D124

void GXSetIndTexOrder(s32 a, s32 b, s32 c);                                       // 0x8024D37C

void GXSetNumIndStages(s32 count);                                                 // 0x8024D448

void fn_8024D72C(s32 reg, const void* color);                                // 0x8024D72C

void GXSetTevKColor(s32 reg, const void* color);                                // 0x8024D790

void GXSetTevKColorSel(s32 stage, s32 sel);                                        // 0x8024D7EC

void GXSetTevKAlphaSel(s32 stage, s32 sel);                                        // 0x8024D83C

void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);                         // 0x8024D88C

void GXSetTevSwapModeTable(s32 table, s32 r, s32 g, s32 b, s32 a);                     // 0x8024D8C8

void fn_8024E348(f32* mtx, s32 id, s32 type);                                // 0x8024E348

extern f32  lbl_80349020[];         // 0x80349020

extern f32  lbl_80349040[];         // 0x80349040

extern f32  lbl_80527100[];         // 0x80527100 (texture matrix, 3x4)

extern f32  lbl_80527120[];         // 0x80527120 (texture matrix, 3x4)

extern u16  lbl_80600438;           // 0x80600438

extern u16  lbl_8060043A;           // 0x8060043A

extern u16  lbl_8060043C;           // 0x8060043C

extern u16  lbl_8060043E;           // 0x8060043E

extern u8   lbl_80600440;           // 0x80600440

extern u8   lbl_80600441;           // 0x80600441

extern u8   lbl_80600442;           // 0x80600442

extern u8   lbl_80600443;           // 0x80600443

extern u8   lbl_80600444;           // 0x80600444

extern u8   lbl_80600445;           // 0x80600445

extern u8   lbl_80600446;           // 0x80600446

extern u8   lbl_80600447;           // 0x80600447

extern u8   lbl_80600448;           // 0x80600448

extern u8   lbl_80600449;           // 0x80600449

extern u8   lbl_8060044A;           // 0x8060044A

extern u8   lbl_8060044B;           // 0x8060044B

u8*   NetPacketBuf_First(u8* p);                                            // 0x801F59F0

u8*   NetPacketBuf_Next(u8* p, u8* q);                                     // 0x801F5A14

extern u8  gNetReceiveRing[];  // 0x804EC590 (received packet ring, same layout, +0 flag)

extern s32 gNetExpectedSequence;    // 0x805F97FC

extern s32 gNetPacketsReceived;    // 0x805FB980

extern s32 lbl_805FB984;    // 0x805FB984

extern s32 gNetBytesReceived;    // 0x805FB988

extern s32 lbl_805FB98C;    // 0x805FB98C

extern s32 lbl_805FB998;    // 0x805FB998

typedef s32 (*PlayerReadFn)(void* player, u8* buf, s32* size);

void   fn_801F5E44(void);                                         // 0x801F5E44

extern u8   gNetFoundGames[];     // 0x804DD180

extern f32  gNetMatchTimeLeft;       // 0x805F9820 (countdown float)

extern u32  gNetEmptyPacketsSkipped;       // 0x805FB96C

extern s32  lbl_805FB978;       // 0x805FB978

extern s32  lbl_805FB97C;       // 0x805FB97C

extern s32  gNetShutdownPending;       // 0x805FB9EC

extern s32  gWiiDriverThreadStarting;       // 0x805FBB64

extern s32  gWiiDriverThreadRunning;       // 0x805FBB68

extern s32  gWiiDriverThreadKeepRunning;       // 0x805FBB6C

typedef void (*DtorFn)(void* obj, s32 del);

typedef void (*StopFn)(void* obj);

// Number of queued slots in the ring at gPacketRing (0 if empty/invalid).
static s32 RingCount(void) {
    s32 head = *(s32*)(gPacketRing + 8);
    s32 bad = 1;
    if (head >= 0 && *(s32*)(gPacketRing + 0xC) >= 0) bad = 0;
    if (bad != 0) return 0;
    s32 t = *(s32*)(gPacketRing + 0xC);
    if (t < head) t += *(s32*)(gPacketRing + 0x10);
    return (t - head) + 1;
}
}

// Ring-buffer membership test used by the movie packet queue (head at +8, tail at +0xC,
// capacity at +0x10 of gPacketRing): true when idx lies between head and tail, wrapping.
static s32 RingContains(s32 head, s32 tail, s32 cap, s32 idx) {
    if (idx < 0 || idx >= cap) return 0;
    s32 v = idx;
    if (tail < head) {
        if (idx <= tail) v = idx + cap;
        tail += cap;
    }
    if (head > v) return 0;
    if (v > tail) return 0;
    return 1;
}

extern "C" {
// Returns the char class flag 0x100 test for every character: nonzero when the line is empty or all
// characters have the flag set (blank line).
static s32 LineIsBlank(const char* buf) {
    u32 n = strlen(buf);
    u8* loc = *(u8**)(lbl_803B4DD0 + 0x38);
    s32 i;
    for (i = 0; i < (s32)n; i++) {
        s32 c = (s8)buf[i];
        s32 v;
        if (c < 0 || c >= 0x100) {
            v = 0;
        } else {
            v = *(u16*)(*(u8**)(loc + 8) + c * 2) & 0x100;
        }
        if (v == 0) {
            return 0;
        }
    }
    return 1;
}

// Start of the line after the one beginning at s (past the next '\n', or the terminator).
static char* NextLine(char* s) {
    char* p = fn_80338BC0(s, "\n");
    if (p == NULL) {
        p = s + strlen(s);
    }
    if (*p != 0) {
        p++;
    }
    return p;
}

// Copies the line at s (without '\n') into buf.
static void CopyLine(char* buf, char* s) {
    char* p = fn_80338BC0(s, "\n");
    s32 len;
    if (p == NULL) {
        p = s + strlen(s);
    }
    len = (s32)(p - s);
    memcpy(buf, s, len + 1);
    buf[len] = 0;
}

// Slot of the ring buffer at index i if it is inside the live range [head, tail] (wrapping),
// otherwise NULL. Inlined by the original wherever a ring slot is looked up.
static u8* RingSlot(u8* q, s32 i) {
    s32 head = *(s32*)(q + 0x8);
    s32 tail = *(s32*)(q + 0xC);
    s32 cap = *(s32*)(q + 0x10);
    if (i < 0 || i >= cap) return NULL;
    s32 j = i;
    s32 hi = tail;
    if (tail < head) {
        if (i < head) j = i + cap;
        hi = tail + cap;
    }
    if (head <= j && j <= hi) return *(u8**)(q + 0x14) + (i << 10);
    return NULL;
}
}

extern "C" {
// 0x801C5E30
// Counts the lines of a text blob (first line plus every line following a blank one).
void Subtitles_CountBlocks(char* arg0) {
    char buf[0x80];
    char* p = arg0;
    s32 count = 1;
    s32 first = 1;

    while (p != NULL && *p != 0) {
        CopyLine(buf, p);
        if (first != 0) {
            atoi(buf);
            first = 0;
            count++;
        }
        if (LineIsBlank(buf) != 0) {
            first = 1;
        }
        p = NextLine(p);
    }
    gSubtitleCount = count - 1;
}

// 0x801C5F9C
// Parses a subtitle-style block: line 2 holds "h:m:s,ms-..." start and end times (written as
// floats to out+0 / out+4), then the text lines up to the next blank line are split into a
// pointer array (out+8, count at out+0xC). Returns the position after the block.
char* Subtitles_ParseBlock(char* arg0, u8* arg1) {
    char buf[0x80];
    char* line2;
    char* line3;
    char* t0;
    char* t1;
    char* t2;
    char* t3;
    s32 secs;
    f32 base;
    s32 n;
    s32 i;
    char* p;
    char** arr;

    line2 = NextLine(arg0);
    line3 = NextLine(line2);
    t0 = fn_80338A9C(line2, ":");
    t1 = fn_80338A9C(NULL, ":");
    t2 = fn_80338A9C(NULL, ",");
    t3 = fn_80338A9C(NULL, "-");
    secs = atoi(t0) * 0x3C;
    secs = (atoi(t1) + secs) * 0x3C;
    base = (f32)(atoi(t2) + secs);
    *(f32*)(arg1 + 0x0) = 0.001f * (f32)atoi(t3) + base;
    fn_80338A9C(NULL, " ");
    t0 = fn_80338A9C(NULL, ":");
    t1 = fn_80338A9C(NULL, ":");
    t2 = fn_80338A9C(NULL, ",");
    t3 = fn_80338A9C(NULL, " \n");
    secs = atoi(t0) * 0x3C;
    secs = (atoi(t1) + secs) * 0x3C;
    base = (f32)(atoi(t2) + secs);
    p = line3;
    n = 0;
    *(f32*)(arg1 + 0x4) = 0.001f * (f32)atoi(t3) + base;
    for (;;) {
        CopyLine(buf, p);
        if (LineIsBlank(buf) != 0) {
            break;
        }
        n++;
        p = NextLine(p);
    }
    *(s32*)(arg1 + 0xC) = n;
    arr = (char**)MemAllocDefault(n * sizeof(char*));
    *(char***)(arg1 + 0x8) = arr;
    i = 0;
    p = line3;
    for (;;) {
        CopyLine(buf, p);
        if (LineIsBlank(buf) != 0) {
            break;
        }
        arr[i] = p;
        p = NextLine(p);
        if (*p != 0) {
            p[-1] = 0;
        }
        i++;
    }
    return p;
}

// 0x801C63E4
// Loads a text file into gSubtitleText and parses it line by line into the table at
// gSubtitleTable (0x10 bytes per line); returns 0 if the file cannot be opened.
s32 Subtitles_Load(const char* path) {
    u8 file[0x60];
    if (FileStream_Open(file, path, "rt") == 0) return 0;

    gSubtitleText = MemAllocDefault(FileStream_GetSize(file) + 1);
    s32 off = 0;
    s32 got = FileStream_Read(file, gSubtitleText, FileStream_GetSize(file));
    ((char*)gSubtitleText)[got] = 0;
    Subtitles_CountBlocks((char*)gSubtitleText);
    gSubtitleTable = MemAllocDefault((u32)(gSubtitleCount * 0x10));

    char* p = (char*)gSubtitleText;
    while (p != NULL && *p != 0) {
        u8* entry = (u8*)gSubtitleTable + off;
        off += 0x10;
        char* next = Subtitles_ParseBlock(p, entry);
        p = fn_80338BC0(next, "\n");
        if (p == NULL) p = next + strlen(next);
        if (*p != 0) p++;
    }
    FileStream_Close(file);
    return 1;
}

// 0x801C6564
// Binary search over the 0x10-byte records at gSubtitleTable (count gSubtitleCount). Returns the index
// whose key range (float +0 .. float +4) contains key, or -1.
s32 Subtitles_FindIndexAtTime(f32 key) {
    u8* tbl = (u8*)gSubtitleTable;
    s32 count = gSubtitleCount;
    s32 lo = -1;
    s32 hi = count;
    while (hi - lo > 1) {
        s32 mid = (hi + lo) >> 1;
        f32 v = *(f32*)(tbl + mid * 16 + 0x4);
        if (key <= v) {
            hi = mid;
        } else {
            lo = mid;
        }
    }
    if (hi < 0 || hi >= count) return -1;
    f32 v0 = *(f32*)(tbl + hi * 16);
    if (!(v0 <= key)) return -1;
    f32 v4 = *(f32*)(tbl + hi * 16 + 0x4);
    if (v4 >= key) return hi;
    return -1;
}

// 0x801C6618
// String lookup: entry b of the string array of record a in the table at gSubtitleTable.
const char* Subtitles_GetLine(s32 a, s32 b) {
    u8* rec = (u8*)gSubtitleTable + a * 0x10;
    return ((const char**)*(void**)(rec + 0x8))[b];
}

// 0x801F31A8
// Network shutdown: if the active flag (gNetActive) is set, clears the three pending bytes per 0x1E0
// record of gNetFoundGames (decrementing the counter at +0x3C0 and flooring it at 0), resets the
// movie state globals. Then, if a movie player exists, stops it and deletes it unless a lock is held.
void Net_Shutdown(void) {
    if (gNetActive != 0) {
        fn_801F5E4C(gNetFoundGames + 0x3c4, 0);
        u8* rec = gNetFoundGames;
        for (s32 i = 0; i < 2; i++) {
            if (*(u8*)(rec + 0x94) != 0) {
                *(u8*)(rec + 0x94) = 0;
                s32 c = *(s32*)(gNetFoundGames + 0x3c0) - 1;
                *(s32*)(gNetFoundGames + 0x3c0) = c;
                if (c < 0) *(s32*)(gNetFoundGames + 0x3c0) = 0;
            }
            if (*(u8*)(rec + 0x134) != 0) {
                *(u8*)(rec + 0x134) = 0;
                s32 c = *(s32*)(gNetFoundGames + 0x3c0) - 1;
                *(s32*)(gNetFoundGames + 0x3c0) = c;
                if (c < 0) *(s32*)(gNetFoundGames + 0x3c0) = 0;
            }
            if (*(u8*)(rec + 0x1d4) != 0) {
                *(u8*)(rec + 0x1d4) = 0;
                s32 c = *(s32*)(gNetFoundGames + 0x3c0) - 1;
                *(s32*)(gNetFoundGames + 0x3c0) = c;
                if (c < 0) *(s32*)(gNetFoundGames + 0x3c0) = 0;
            }
            rec += 0x1e0;
        }
        fn_801F5E48(gNetFoundGames + 0x3c4, 0);
        fn_801F5E44();
        if (gNetActive != 0) {
            if (gLockDepth == 0) fn_801F5E4C(gNetPacketLock, 6);
            s32 locked = gLockDepth;
            gNetCurrentTarget = NULL;
            if (locked == 0) fn_801F5E48(gNetPacketLock, 6);
        }
        fn_801F5E44();
        gNetEnabled = 0;
        gNetActive = 0;
        lbl_805FB978 = 0;
        lbl_805FB97C = 0;
        gNetEmptyPacketsSkipped = 0;
        gNetMatchTimeLeft = -1.0f;
        gNetThrottled = 0;
    }
    void* mv = gNetDriver;
    if (mv != NULL) {
        gWiiDriverThreadKeepRunning = 0;
        if (gWiiDriverThreadStarting == 0 && gWiiDriverThreadRunning == 0) {
            (*(StopFn*)(*(u8**)mv + 0x14))(mv);
            mv = gNetDriver;
            if (mv != NULL) (*(DtorFn*)(*(u8**)mv + 0x8))(mv, 1);
            gNetDriver = NULL;
            gNetShutdownPending = 0;
        } else {
            gNetShutdownPending = 1;
        }
    }
}

// 0x801F357C
// Movie streaming pump: keeps a ring of 0x400-byte slots filled while the movie player is
// ready, throttling (gNetThrottled) when the ring runs low/high, and grabs the next free slot.
void Net_PumpPackets(void) {
    if (gNetActive == 0) return;
    if (gNetEnabled == 0) return;
    if (gNetCurrentTarget == NULL) return;
    if ((uintptr_t)gNetCurrentTarget == 2) return;
    s32 ok = 0;
    if (gNetDriver != NULL && (*(VFn_ret*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) ok = 1;
    if (ok == 0) return;
    if (gNetThrottled != 0) {
        s32 ok2 = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            (*(VFn_ret*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) ok2 = 1;
        if (ok2 == 0) gNetThrottled = 0;
    }
    if (gNetThrottled != 0) {
        gNetThrottled = gNetThrottled + 1;
        if (RingCount() < 2) {
            gNetThrottled = 0;
            Net_SubmitCurrentPacket();
        } else if (gNetCurrentPacket != NULL) {
            return;
        }
    }
    if (gLockDepth == 0) fn_801F5E4C(gNetPacketLock, 1);
    s32 n = gLockDepth + 1;
    gLockDepth = n;
    if (RingCount() > 0x1E && gNetThrottled == 0) gNetThrottled = 1;
    if (gNetCurrentPacket != NULL) {
        gLockDepth = n - 1;
        if (n - 1 == 0) fn_801F5E48(gNetPacketLock, 1);
        return;
    }
    s32 cap = *(s32*)(gPacketRing + 0x10);
    s32 next = (*(s32*)(gPacketRing + 0xC) + 1) % cap;
    s32 head = *(s32*)(gPacketRing + 8);
    u8* slot;
    if (head == next) {
        slot = NULL;
    } else {
        *(s32*)(gPacketRing + 0xC) = next;
        if (head < 0) {
            *(s32*)(gPacketRing + 8) = next;
            *(s32*)(gPacketRing + 0) = 1;
        }
        s32 t = *(s32*)(gPacketRing + 0xC);
        s32 valid;
        if (t < 0 || t >= *(s32*)(gPacketRing + 0x10)) {
            valid = 0;
        } else {
            s32 h = *(s32*)(gPacketRing + 8);
            s32 lo = t;
            s32 hi = t;
            if (t < h) {
                lo = t + *(s32*)(gPacketRing + 0x10);
                hi = t + *(s32*)(gPacketRing + 0x10);
            }
            valid = 0;
            if (h <= lo && lo <= hi) valid = 1;
        }
        if (valid != 0) slot = *(u8**)(gPacketRing + 0x14) + (t << 10);
        else slot = NULL;
    }
    gNetCurrentPacket = slot;
    if (slot != NULL) {
        NetPacketBuf_Reset(slot);
        *(s32*)(gNetCurrentPacket + 4) = gNetSendSequence;
        *(s32*)(gNetCurrentPacket + 0x14) = lbl_805FB9AC;
    }
    s32 m = gLockDepth - 1;
    gLockDepth = m;
    if (m == 0) fn_801F5E48(gNetPacketLock, 1);
}

// 0x801F401C
// Flushes the queued 0x400-byte packets to the network driver (vtable slot 0x18), at most
// three stale ones per call, and sends a freshly built command packet when pending.
void Net_FlushPackets(void) {
    u32 packet[0x100];
    u8* buf = (u8*)packet;
    s32 sent;
    u8* cur;

    if (gNetActive == 0) return;
    if (gNetEnabled == 0) return;
    if ((*(MovieFn0*)(*(u8**)gNetDriver + 0x34))(gNetDriver) == 0) return;

    if (gLockDepth == 0) fn_801F5E4C(gNetPacketLock, 3);
    gLockDepth = gLockDepth + 1;

    s32 head = *(s32*)(gPacketRing + 0x8);
    s32 tail = *(s32*)(gPacketRing + 0xC);
    s32 cap = *(s32*)(gPacketRing + 0x10);
    if (RingContains(head, tail, cap, head)) cur = *(u8**)(gPacketRing + 0x14) + (head << 10);
    else cur = NULL;

    sent = 0;
    s32 timeStep = (s32)gEventMgrTimeStep;
    if ((f32)(timeStep - gNetSendSecondStart) >= 1.0f) {
        gNetSendsThisSecond = 0;
        gNetSendSecondStart = timeStep;
    }

    if (gNetAckCount != 0 && gNetSendsThisSecond < 9u) {
        NetPacketBuf_Reset(buf);
        s32* src = gNetAckSequences;
        for (u32 i = 0; i < (u32)gNetAckCount; i++) {
            u8* cmd = NetPacketBuf_Append(buf, 0x7E, 0, 0, 0, 0);
            if (cmd != NULL) *(s32*)(cmd + 0x4) = *src;
            src++;
        }
        gNetAckCount = 0;
        *(u32*)(buf + 0x4) = 0;
        *(u32*)(buf + 0x0) = Crc32Update(0, buf + 0x18, *(u32*)(buf + 0x10) - 0x18);
        (*(MovieFnSend*)(*(u8**)gNetDriver + 0x18))(gNetDriver, buf, *(s32*)(buf + 0x10));
    }

    while (cur != NULL && cur != gNetCurrentPacket && gNetSendsThisSecond < 9u) {
        if ((gNetTime > 0.15f + *(f32*)(cur + 0x8) && sent < 3) || *(f32*)(cur + 0x8) < 0.0f) {
            *(f32*)(cur + 0x8) = gNetTime;
            (*(MovieFnSend*)(*(u8**)gNetDriver + 0x18))(gNetDriver, cur, *(s32*)(cur + 0x10));
            sent++;
        }
        u8* base = *(u8**)(gPacketRing + 0x14);
        s32 tl = *(s32*)(gPacketRing + 0xC);
        s32 idx = (s32)(cur - base) / 1024;
        if (idx == tl) {
            cur = NULL;
        } else {
            s32 cp = *(s32*)(gPacketRing + 0x10);
            s32 next = (idx + 1) % cp;
            if (RingContains(*(s32*)(gPacketRing + 0x8), tl, cp, next)) cur = base + (next << 10);
            else cur = NULL;
        }
    }

    gLockDepth = gLockDepth - 1;
    if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 3);
}

// 0x801F43B0
// Movie packet reader loop: reads packets from the player (virtual slot 0x1C), drops ring
// entries the packet list has passed, tracks the sequence numbers (gNetAckSequences) and copies the
// packet for the current sequence into the movie packet ring. Runs while lbl_805FB998 is set.
s32 Net_ReadPackets(void) {
    u8 pkt[0x400];
    s32 got;
    lbl_805FB998 = 1;
    while (lbl_805FB998 != 0) {
        lbl_805FB998 = 0;
        if (gNetActive == 0 || gNetEnabled == 0 || (u32)gNetAckCount == 0x20 || gNetCurrentTarget == NULL) continue;
        fn_801F5E4C(gNetPacketLock, 4);
        s32 tries = 2;
        while (tries > 0) {
            got = 0x400;
            s32 ended = 0;
            s32 rc = (*(PlayerReadFn*)(*(u8**)gNetDriver + 0x1C))(gNetDriver, pkt, &got);
            if (rc == -1) {
                tries -= 1;
                continue;
            }
            if (rc == -2) ended = 1;
            if (got == 0 && ended == 0) continue;
            tries = 2;
            if (ended != 0) {
                lbl_805FB984 += 1;
                lbl_805FB98C += got;
                continue;
            }
            u32 seq = *(u32*)(pkt + 4);
            if (seq == 0) {
                u8* e = NetPacketBuf_First(pkt);
                while (e != NULL) {
                    u8* cur = gNetCurrentPacket;
                    for (;;) {
                        s32 head = *(s32*)(gPacketRing + 0x8);
                        u8* s = RingSlot(gPacketRing, head);
                        if (s == NULL) break;
                        if (*(u32*)(s + 4) > *(u32*)(e + 4)) break;
                        if (s == cur) break;
                        // drop the head entry
                        if (*(s32*)(gPacketRing + 0xC) == *(s32*)(gPacketRing + 0x8)) {
                            *(s32*)(gPacketRing + 0xC) = -1;
                            *(s32*)(gPacketRing + 0x8) = -1;
                        } else {
                            *(s32*)(gPacketRing + 0x8) = (*(s32*)(gPacketRing + 0x8) + 1) % *(s32*)(gPacketRing + 0x10);
                        }
                    }
                    e = NetPacketBuf_Next(pkt, e);
                }
            } else if (seq < (u32)gNetExpectedSequence) {
                u32 idx = (u32)gNetAckCount;
                s32 added;
                if (idx < 8u) {
                    gNetAckSequences[idx] = (s32)seq;
                    added = 1;
                    gNetAckCount += 1;
                } else {
                    if (seq > (u32)gNetAckSequences[idx]) gNetAckSequences[idx] = (s32)seq;
                    added = 0;
                }
                if (added == 0) break;
                continue;
            }
            if (seq == (u32)gNetExpectedSequence) {
                if (gNetCurrentTarget != NULL) {
                    u8* q = gNetReceiveRing;
                    s32 next = (*(s32*)(q + 0xC) + 1) % *(s32*)(q + 0x10);
                    s32 head = *(s32*)(q + 0x8);
                    u8* slot;
                    if (head == next) {
                        slot = NULL;
                    } else {
                        *(s32*)(q + 0xC) = next;
                        if (head < 0) {
                            *(s32*)(q + 0x8) = next;
                            *(s32*)(q + 0x0) = 1;
                        }
                        slot = RingSlot(q, *(s32*)(q + 0xC));
                    }
                    if (slot != NULL) {
                        u32 idx = (u32)gNetAckCount;
                        if (idx < 8u) {
                            gNetAckSequences[idx] = (s32)seq;
                            gNetAckCount += 1;
                        } else if (seq > (u32)gNetAckSequences[idx]) {
                            gNetAckSequences[idx] = (s32)seq;
                        }
                        memcpy(slot, pkt, 0x400);
                        gNetExpectedSequence = (s32)(seq + 1);
                    }
                }
                gNetPacketsReceived += 1;
                gNetBytesReceived += got;
            }
        }
        fn_801F5E48(gNetPacketLock, 4);
    }
    return 0;
}

// 0x801FC70C
// Draws the full-screen overlay quad (movie/fade backdrop): ortho setup, TEV/blend state, a
// palette texture and one textured quad through the write-gather pipe.
void Movie_DrawBackdrop(void) {
    f32 sp48[16];
    u8 sp28[0x20];
    u8 sp18[0x10];
    u32 sp14;
    u8 sp10[4];

    if (gHomeButtonIconFade == 0) return;
    Rend_ResetGXDefaults();
    GXSetCopyFilter(0, NULL, 0, NULL);
    C_MTXOrtho(sp48, 0.0f, (f32)gScreenHeight, 0.0f, (f32)gScreenWidth, 0.0f, 500.0f);
    GXSetProjection(sp48, 1);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(5, 9, 0, 3, 0);
    GXSetVtxAttrFmt(5, 0xD, 1, 3, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetNumChans(1);
    GXSetChanCtrl(4, 0, 1, 1, 0, 0, 2);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumTevStages(1);
    sp10[0] = lbl_80600300;
    sp10[1] = lbl_80600301;
    sp10[2] = lbl_80600302;
    sp10[3] = gHomeButtonIconFade;
    sp14 = *(u32*)sp10;
    fn_8024D6CC(1, &sp14);
    GXSetTevOrder(0, 0, 0, 0xFF);
    fn_8024D59C(0, 0xF, 0xF, 0xF, 8);
    fn_8024D61C(0, 0, 0, 0, 1, 0);
    fn_8024D5DC(0, 7, 1, 4, 7);
    fn_8024D674(0, 0, 0, 0, 1, 0);
    GXSetBlendMode(1, 4, 5, 0);
    GXSetZMode(0, 3, 0);
    GXSetCurrentMtx(3);
    u8* t = lbl_805FBA78;
    GXInitTlutObj(sp18, *(void**)(t + 0x20), *(u8*)(t + 0x15), 0x10);
    fn_8024C998(sp18, 0);
    GXInitTexObjCI(sp28, *(void**)(t + 0x1C), *(u16*)(t + 0x4), *(u16*)(t + 0x6), *(u8*)(t + 0x14), 0, 0, 0, 0);
    GXLoadTexObj(sp28, 0);
    GXBegin(0x80, 4, 4);
    GXWGFifo._f32 = gHomeButtonIconQuad[0];
    GXWGFifo._f32 = gHomeButtonIconQuad[1];
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = gHomeButtonIconQuad[2];
    GXWGFifo._f32 = gHomeButtonIconQuad[3];
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = gHomeButtonIconQuad[4];
    GXWGFifo._f32 = gHomeButtonIconQuad[5];
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = gHomeButtonIconQuad[6];
    GXWGFifo._f32 = gHomeButtonIconQuad[7];
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 1.0f;
}

// 0x80204838
// Draws the movie subtitle lines: picks the subtitle block for the current playback time and
// prints its lines bottom-up, centred horizontally above the static record's baseline.
void Movie_DrawSubtitles(u8* arg0) {
    s32 spC, sp8;
    Rend_ResetGXDefaults();
    GXSetCopyFilter(0, NULL, 0, NULL);
    f32 ratio = (f32)*(u32*)(arg0 + 0x14) / (f32)*(u32*)(arg0 + 0x18);
    s32 block = Subtitles_FindIndexAtTime((f32)*(s32*)(arg0 + 0x10) / ratio);
    if (block < 0) return;
    s32 count = Subtitle_GetLineCount(block);
    for (s32 i = count - 1; i >= 0; i--) {
        const char* text = Subtitles_GetLine(block, i);
        ScreenText_MeasureString(text, &spC, &sp8);
        s32 w = *(s32*)gScreenSize - spC;
        gScreenTextY = *(s32*)(gScreenSize + 4) - ((count - i) + 2) * gScreenTextLineHeight;
        gScreenTextX = (w + (s32)((u32)w >> 31)) >> 1;
        ScreenText_Printf(lbl_805F98F8, text);
    }
    ScreenText_DrawAtlas((u8*)Movie_DrawTexturedQuad);
}

// 0x80205454
// Allocates one 128-byte-aligned block for the four texture planes of every mixer slot, inits
// the texture objects over it, then lays out the two trailing lookup textures.
// Returns 1 on success, 0 if the size is out of range or the allocation failed.
s32 Movie_AllocPlaneTextures(u8* arg0) {
    s32 planeB;
    s32 planeA;
    s32 planeC;
    s32 stride;
    s32 extra;
    u32 width;
    s32 height;

    Movie_ComputePlaneSizes(arg0 + 0x100, &planeB, &planeA, &planeC, &stride, &extra, &width, &height);
    if (width > 0x400U) {
        return 0;
    }
    u8* mem = (u8*)radmalloc(extra + stride * *(s32*)(arg0 + 0x100) + 0x7F, stride);
    if (mem != NULL) {
        *(u8**)(arg0 + 0x178) = mem;
        u8* rec = arg0;
        u8* obj = arg0;
        u8* cur = (u8*)(((uintptr_t)mem + 0x7F) & ~(uintptr_t)0x7F);
        for (s32 i = 0; i < *(s32*)(arg0 + 0x100); i++) {
            if (*(s32*)(rec + 0x118) != 0) {
                *(u8**)(rec + 0x11C) = cur;
                *(u32*)(rec + 0x120) = width;
                GXInitTexObj(obj, cur, (u16)width, (u16)*(u32*)(arg0 + 0x108), 1, 0, 0, 0);
                GXInitTexObjLOD(obj, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            }
            if (*(s32*)(rec + 0x124) != 0) {
                *(u8**)(rec + 0x128) = cur + planeB;
                *(s32*)(rec + 0x12C) = height;
                GXInitTexObj(obj + 0x20, cur + planeB, (u16)height, (u16)*(u32*)(arg0 + 0x110), 1, 0, 0, 0);
                GXInitTexObjLOD(obj + 0x20, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            }
            if (*(s32*)(rec + 0x130) != 0) {
                *(u8**)(rec + 0x134) = cur + planeA;
                *(s32*)(rec + 0x138) = height;
                GXInitTexObj(obj + 0x40, cur + planeA, (u16)height, (u16)*(u32*)(arg0 + 0x110), 1, 0, 0, 0);
                GXInitTexObjLOD(obj + 0x40, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            }
            if (*(s32*)(rec + 0x13C) != 0) {
                *(u8**)(rec + 0x140) = cur + planeC;
                *(u32*)(rec + 0x144) = width;
                GXInitTexObj(obj + 0x60, cur + planeC, (u16)width, (u16)*(u32*)(arg0 + 0x108), 1, 0, 0, 0);
                GXInitTexObjLOD(obj + 0x60, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
            }
            rec += 0x30;
            obj += 0x80;
            cur += stride;
        }
        *(s32*)(arg0 + 0x17C) = stride;
        // The first lookup texture is placed after the planes, the second after the first.
        s32 used = Movie_BuildRowMaskTexture(cur, arg0 + 0x190, (s32*)(arg0 + 0x180), (s32*)(arg0 + 0x184), *(s32*)(arg0 + 0x104));
        Movie_BuildRowMaskTexture(cur + used, arg0 + 0x1B0, (s32*)(arg0 + 0x188), (s32*)(arg0 + 0x18C), *(s32*)(arg0 + 0x10C));
        return 1;
    }
    u8* old = *(u8**)(arg0 + 0x178);
    if (old != NULL) {
        radfree(old);
        *(u8**)(arg0 + 0x178) = NULL;
    }
    return 0;
}

// 0x80205894
// Draws one screen-space textured quad (movie frame) with the TEV set-up for the video planes:
// 2D position (x, y), scale (sx, sy) applied to the texture size (w, h), constant alpha `a`
// (>= 0.99 opaque, <= 0.01 transparent). When obj+0x140 is set a fourth plane is blended in.
void Movie_DrawFrameQuad(u8* obj, f32 x, f32 y, f32 sx, f32 sy, f32 a, s32 w, s32 h, s32 flag) {
    u8 alpha;
    s32 hasExtra;
    u16 c10[4];
    u8 c8[4];
    u8 c4[4];
    u8 c0[4];

    Movie_SetupDrawState();
    if (a >= 0.99f) {
        alpha = 0xFF;
    } else if (a <= 0.01f) {
        alpha = 0;
    } else {
        alpha = (u8)(s32)(0.5f + 255.0f * a);
    }
    hasExtra = (*(s32*)(obj + 0x140) != 0) ? 1 : 0;

    *(s32*)(obj + *(s32*)(obj + 0x114) * 4 + 0x1D0) = 1;
    GXSetDrawSync((u16)(*(s32*)(obj + 0x114) + 0x4444));
    GXSetVtxAttrFmt(0, 9, 1, 3, 0);
    GXSetVtxAttrFmt(0, 0xB, 1, 5, 0);
    GXSetVtxAttrFmt(0, 0xD, 1, 4, 0);
    GXSetVtxAttrFmt(0, 0xE, 1, 4, 0);
    GXClearVtxDesc();
    GXLoadTexObj(obj + (*(s32*)(obj + 0x114) << 7), 0);
    GXLoadTexObj(obj + 0x190, 1);
    GXLoadTexObj(obj + 0x1B0, 2);
    GXLoadTexObj(obj + (*(s32*)(obj + 0x114) << 7) + 0x20, 3);
    GXLoadTexObj(obj + (*(s32*)(obj + 0x114) << 7) + 0x40, 4);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    GXSetVtxDesc(0xE, 1);
    if (hasExtra != 0) {
        GXLoadTexObj(obj + (*(s32*)(obj + 0x114) << 7) + 0x60, 5);
    }
    GXSetNumChans(1);
    GXSetNumTexGens(4);
    GXSetNumTevStages(4);
    GXSetNumIndStages(3);
    GXSetIndTexOrder(0, 1, 1);
    GXSetIndTexOrder(1, 2, 2);
    if (hasExtra != 0) {
        GXSetBlendMode(1, 4, 5, 0);
    } else if (alpha != 0xFF) {
        GXSetBlendMode(1, 4, 5, 0);
    } else {
        GXSetBlendMode(1, 1, 0, 0);
    }

    // TEV stage 0
    GXSetTevIndirect(0, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(0, 0, 4, 0xFF);
    fn_8024D59C(0, 0xF, 8, 0xE, 2);
    fn_8024D61C(0, 0, 0, 0, 0, 0);
    fn_8024D5DC(0, 7, 4, 6, 1);
    fn_8024D674(0, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(0, 0xC);
    GXSetTevKAlphaSel(0, 0x1C);
    GXSetTevSwapMode(0, 0, 0);
    // TEV stage 1
    GXSetTevIndirect(1, 1, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(1, 0, 3, 0xFF);
    fn_8024D59C(1, 0xF, 8, 0xE, 0);
    fn_8024D61C(1, 0, 0, 1, 0, 0);
    fn_8024D5DC(1, 7, 4, 6, 0);
    fn_8024D674(1, 1, 0, 0, 0, 0);
    GXSetTevKColorSel(1, 0xD);
    GXSetTevKAlphaSel(1, 0x1D);
    GXSetTevSwapMode(1, 0, 0);
    // TEV stage 2
    GXSetTevIndirect(2, 0, 0, 7, 1, 0, 0, 0, 0, 0);
    GXSetTevOrder(2, 3, 0, 0xFF);
    fn_8024D59C(2, 0xF, 8, 0xC, 0);
    fn_8024D61C(2, 0, 0, 0, 1, 0);
    fn_8024D5DC(2, 4, 7, 7, 0);
    fn_8024D674(2, 0, 0, 0, 1, 0);
    GXSetTevSwapMode(2, 0, 0);
    // TEV stage 3
    if (hasExtra != 0) {
        GXSetTevIndirect(3, 0, 0, 7, 1, 0, 0, 0, 0, 0);
        GXSetTevOrder(3, 3, 5, 4);
        fn_8024D59C(3, 1, 0, 0xE, 0xF);
        fn_8024D61C(3, 0, 0, 0, 1, 0);
        fn_8024D5DC(3, 7, 4, 5, 7);
        fn_8024D674(3, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(3, 0, 0);
        GXSetTevKColorSel(3, 0xE);
    } else {
        GXSetTevOrder(3, 0xFF, 0xFF, 4);
        fn_8024D59C(3, 1, 0, 0xE, 0xF);
        fn_8024D61C(3, 0, 0, 0, 1, 0);
        fn_8024D5DC(3, 7, 6, 5, 7);
        fn_8024D674(3, 0, 0, 0, 1, 0);
        GXSetTevSwapMode(3, 0, 0);
        GXSetTevKColorSel(3, 0xE);
    }

    // TEV colour registers from constant data.
    c10[0] = lbl_80600438;
    c10[1] = lbl_8060043A;
    c10[2] = lbl_8060043C;
    c10[3] = lbl_8060043E;
    fn_8024D72C(1, c10);
    c8[0] = lbl_80600440;
    c8[1] = lbl_80600441;
    c8[2] = lbl_80600442;
    c8[3] = lbl_80600443;
    GXSetTevKColor(0, c8);
    c4[0] = lbl_80600444;
    c4[1] = lbl_80600445;
    c4[2] = lbl_80600446;
    c4[3] = lbl_80600447;
    GXSetTevKColor(1, c4);
    c0[0] = lbl_80600448;
    c0[1] = lbl_80600449;
    c0[2] = lbl_8060044A;
    c0[3] = lbl_8060044B;
    GXSetTevKColor(2, c0);
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);
    GXSetIndTexMtx(1, lbl_80349020, 4);

    // Texture matrices: scale = crop size / texture size for the two chroma planes.
    lbl_80527100[0] = (f32)(*(u32*)(obj + 0x104) >> 3) / (f32)*(u32*)(obj + 0x180);
    lbl_80527100[5] = (f32)*(u32*)(obj + 0x108) / (f32)*(u32*)(obj + 0x184);
    lbl_80527120[0] = (f32)(*(u32*)(obj + 0x10C) >> 3) / (f32)*(u32*)(obj + 0x188);
    lbl_80527120[5] = (f32)*(u32*)(obj + 0x110) / (f32)*(u32*)(obj + 0x18C);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetTexCoordGen2(1, 1, 4, 0x21, 0, 0x7D);
    GXSetTexCoordGen2(2, 1, 4, 0x24, 0, 0x7D);
    GXSetTexCoordGen2(3, 1, 5, 0x27, 0, 0x7D);
    fn_8024E348(lbl_80349040, 0x1E, 1);
    fn_8024E348(lbl_80527100, 0x21, 1);
    fn_8024E348(lbl_80527120, 0x24, 1);
    fn_8024E348(lbl_80349040, 0x27, 1);

    // Quad: 4 vertices, each s16 x, y, z + 4 colour bytes + 4 floats (two texcoord pairs).
    GXBegin(0x80, 0, 4);
    s32 x0 = (s32)x;
    s32 y0 = (s32)y;
    s32 x1 = x0 + (s32)((f32)(u32)w * sx);
    s32 y1 = y0 + (s32)((f32)(u32)h * sy);

    GXWGFifo._u16 = (u16)x0;
    GXWGFifo._u16 = (u16)y0;
    GXWGFifo._u16 = 0;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 0.0f;

    GXWGFifo._u16 = (u16)x1;
    GXWGFifo._u16 = (u16)y0;
    GXWGFifo._u16 = 0;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 0.0f;

    GXWGFifo._u16 = (u16)x1;
    GXWGFifo._u16 = (u16)y1;
    GXWGFifo._u16 = 0;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 1.0f;

    GXWGFifo._u16 = (u16)x0;
    GXWGFifo._u16 = (u16)y1;
    GXWGFifo._u16 = 0;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._u8 = alpha;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 1.0f;
    GXWGFifo._f32 = 0.0f;
    GXWGFifo._f32 = 1.0f;

    GXSetDrawSync(0);
}
}

extern "C" {
void  PSMTXIdentity(f32* mtx);                                    // 0x80248050

void  PSMTXScale(f32* mtx, f32 x, f32 y, f32 z);               // 0x80248420

void  GXSetCullMode(s32 a);                                       // 0x8024BB64

void  GXSetChanAmbColor(s32 chan, u8* color);                         // 0x8024C140

void  GXInitTexObjFilter(u8* obj, s32 a, s32 b);                       // 0x8024C72C

void  GXSetTevOp(s32 a, s32 b);                                // 0x8024D508

void  GXLoadPosMtxImm(f32* mtx, s32 a);                             // 0x8024E280

extern u8   lbl_80600418;           // 0x80600418 (quad colour, red)

extern u8   lbl_80600419;           // 0x80600419 (quad colour, green)

extern u8   lbl_8060041A;           // 0x8060041A (quad colour, blue)

extern u8   lbl_8060041B;           // 0x8060041B (quad colour, alpha)

void   DCFlushRange(void* addr, u32 size);

u8     SCGetAspectRatio(void);                                     // 0x8026A9D8: 1 = 16:9

void   Net_HandleEvent(u8* p);                                               // 0x801F4E8C

extern s32 gNetDispatchHeld;            // 0x805FB9D0

extern s32 gNetDispatchResumeIndex;            // 0x805FB9D4
}

// Smallest power of two above v (v is not a power of two here): 1 << (32 - cntlzw(v)).
static u32 NextPow2(u32 v) {
    u32 bits = 0;
    while (v) {
        v >>= 1;
        bits++;
    }
    return 1u << bits;
}

// 0x801C6604
extern "C" s32 Subtitle_GetLineCount(s32 a3) { return *(s32*)(*(u8**)&gSubtitleTable + a3 * 16 + 12); }

extern "C" {
// 0x801F487C
// Received packet pump: while the network is active and not locked, walks the ring of 1KB packet
// blocks from head to tail; in each block, calls Net_HandleEvent on every entry of a stream type (ids
// 0x6D..0x70) or belonging to the current owner (+0x14 == lbl_805FB9AC), resuming at the saved index
// gNetDispatchResumeIndex after an interruption. Fully processed blocks are popped off the ring.
void Net_DispatchPackets(void) {
    if (gNetActive == 0) return;
    if (gNetEnabled == 0) return;
    if (gNetDispatchHeld != 0) return;

    if (gLockDepth == 0) fn_801F5E4C(gNetPacketLock, 5);
    gLockDepth++;

    u8* ring = gNetReceiveRing;
    s32 head = *(s32*)(ring + 0x8);
    u8* blk;
    {
        s32 ok;
        s32 h = head;
        if (head < 0 || head >= *(s32*)(ring + 0x10)) {
            ok = 0;
        } else {
            s32 tail = *(s32*)(ring + 0xC);
            s32 cap = *(s32*)(ring + 0x10);
            if (tail < head) {
                if (head <= tail) h = head + cap;
                tail += cap;
            }
            ok = (head <= h && h <= tail);
        }
        blk = ok ? *(u8**)(ring + 0x14) + (head << 10) : NULL;
    }

    while (blk != NULL) {
        u8* ent = NetPacketBuf_First(blk);
        s32 resume = gNetDispatchResumeIndex;
        s32 count = 0;
        if (resume > 0) {
            gNetDispatchResumeIndex = 0;
            count = resume;
            for (s32 i = 0; i < resume; i++) ent = NetPacketBuf_Next(blk, ent);
        }
        while (ent != NULL) {
            s32 take = 0;
            s32 id = (s32)((*(u32*)ent >> 20) & 0x7F);
            if (id < 0x71 && id >= 0x6D) take = 1;
            else if (*(s32*)(blk + 0x14) == lbl_805FB9AC) take = 1;
            if (take) Net_HandleEvent(ent);
            count++;
            if (gNetDispatchHeld != 0) {
                gNetDispatchResumeIndex = count;
                break;
            }
            ent = NetPacketBuf_Next(blk, ent);
        }
        s32 locked = gNetDispatchHeld;
        if (locked == 0) {
            s32 h = *(s32*)(ring + 0x8);
            if (*(s32*)(ring + 0xC) == h) {
                *(s32*)(ring + 0xC) = -1;
                *(s32*)(ring + 0x8) = -1;
            } else {
                *(s32*)(ring + 0x8) = (h + 1) % *(s32*)(ring + 0x10);
            }
        }
        if (locked != 0) {
            blk = NULL;
            continue;
        }
        u8* base = *(u8**)(ring + 0x14);
        s32 tail = *(s32*)(ring + 0xC);
        s32 cur = (s32)((blk - base) / 1024);
        if (cur == tail) {
            blk = NULL;
            continue;
        }
        s32 cap = *(s32*)(ring + 0x10);
        s32 idx = (cur + 1) % cap;
        s32 h = idx;
        s32 ok;
        if (idx < 0 || idx >= cap) {
            ok = 0;
        } else {
            s32 nhead = *(s32*)(ring + 0x8);
            if (tail < nhead) {
                if (idx <= tail) h = idx + cap;
                tail += cap;
            }
            ok = (nhead <= h && h <= tail);
        }
        blk = ok ? base + (idx << 10) : NULL;
    }

    gLockDepth--;
    if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 5);
}
}

// 0x801F59F0
// Returns the address a3 + 0x18 when 0x18 is below the word at +0x10 (unsigned), else NULL.
extern "C" u8* NetPacketBuf_First(u8* a3) {
    if (0x18u < *(u32*)(a3 + 0x10)) {
        return a3 + 0x18;
    }
    return 0;
}

// 0x801F5B30
// Sets the word at +0x10 to 0x18 and clears the word at +0x0.
extern "C" void NetPacketBuf_Reset(u8* a3) {
    *(s32*)(a3 + 0x10) = 0x18;
    *(s32*)(a3 + 0x0) = 0;
}

// 0x801F5E44
extern "C" void fn_801F5E44(void) {}

extern "C" {
// 0x802044C0
// Draws a textured, vertex-coloured quad in screen space: x0/x1/y0/y1 are the corners,
// u0/u1/v0/v1 the texture coordinates, color is packed with the red byte lowest.
void Movie_DrawTexturedQuad(u8* tex, u32 color, f32 x0, f32 x1, f32 y0, f32 y1, f32 u0, f32 u1, f32 v0, f32 v1) {
    f32 view[12];
    f32 proj[16];
    f32 scale[12];
    u8 tlut[0x10];
    u8 texObj[0x20];
    u8 ambient[4];

    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxAttrFmt(4, 0xD, 1, 4, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetVtxDesc(0xD, 1);
    ambient[0] = lbl_80600418;
    ambient[1] = lbl_80600419;
    ambient[2] = lbl_8060041A;
    ambient[3] = lbl_8060041B;
    GXSetChanAmbColor(0, ambient);
    GXSetChanCtrl(0, 1, 0, 1, 1, 2, 1);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 0);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetZMode(1, 3, 1);
    GXSetCullMode(0);
    GXSetCurrentMtx(3);
    PSMTXIdentity(view);
    GXLoadPosMtxImm(view, 3);
    C_MTXOrtho(proj, 1.0f, -1.0f, -1.0f, 1.0f, 0.0f, 500.0f);
    GXSetProjection(proj, 1);
    GXInitTlutObj(tlut, *(void**)(tex + 0x1C), *(u8*)(tex + 0x11), 0x10);
    fn_8024C998(tlut, 0);
    GXInitTexObjCI(texObj, *(void**)(tex + 0x18), *(u16*)(tex + 0x0), *(u16*)(tex + 0x2), *(u8*)(tex + 0x10), 0, 0, 0, 0);
    GXLoadTexObj(texObj, 0);
    GXInitTexObjFilter(texObj, 0, 0);
    PSMTXScale(scale, 1.0f, 1.0f, 1.0f);
    fn_8024E348(scale, 0x1E, 1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x1E, 0, 0x7D);
    GXSetBlendMode(1, 4, 5, 0);
    GXBegin(0x80, 4, 4);
    u8 c0 = (u8)color;
    u8 c1 = (u8)(color >> 8);
    u8 c2 = (u8)(color >> 16);
    GXWGFifo._f32 = x0;
    GXWGFifo._f32 = y0;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u0;
    GXWGFifo._f32 = v0;
    GXWGFifo._f32 = x1;
    GXWGFifo._f32 = y0;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u1;
    GXWGFifo._f32 = v0;
    GXWGFifo._f32 = x1;
    GXWGFifo._f32 = y1;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u1;
    GXWGFifo._f32 = v1;
    GXWGFifo._f32 = x0;
    GXWGFifo._f32 = y1;
    GXWGFifo._u8 = c0;
    GXWGFifo._u8 = c1;
    GXWGFifo._u8 = c2;
    GXWGFifo._f32 = u0;
    GXWGFifo._f32 = v1;
}

// 0x802050B0
// Writes a 4-row block of packed byte pairs (row and column index, biased by 0x80) into dst,
// row pitch in units of stride, w >> 3 entries per row.
void fn_802050B0(u8* dst, s32 w, s32 stride) {
    u32 count = (u32)w >> 3;
    s32 r10 = 0;
    s32 r11 = 0;
    for (s32 row = 0; row < 4; row++) {
        for (s32 k = 0; k < (s32)count; k++) {
            s32 a = r10 - k;
            s32 b = r11 - row;
            u8* p = dst + ((k + row * stride) * 2);
            r11 += 1;
            p[0] = (u8)(a + 0x80);
            p[1] = (u8)(b + 0x80);
            if (r11 == 4) {
                r11 = 0;
                r10 += 1;
            }
        }
    }
}

// 0x80205134
// Copies 8-byte columns of 4 rows at a time: each group of 4 source rows (stride arg2*arg4
// apart) is written as 32 bytes of 8 words into dst, advancing dst by 0x20 per column.
void Movie_CopyToTiles(u8* dst, u8* src, s32 arg2, s32 arg3, s32 arg4) {
    u32 stride = (u32)arg2 * (u32)arg4;
    u32 colsPerRow = stride >> 3;
    u32 groups = (u32)arg3 >> 2;
    u32 dstOff = 0;
    u32 srcRow = 0;
    for (u32 g = 0; g < groups; g++) {
        u32 base = srcRow * stride;
        for (u32 j = 0; j < colsPerRow; j++) {
            u8* p = src + base + j * 8;
            u8* q = dst + dstOff;
            *(u32*)(q + 0x0) = *(u32*)(p + 0x0);
            *(u32*)(q + 0x4) = *(u32*)(p + 0x4);
            *(u32*)(q + 0x8) = *(u32*)(p + stride);
            *(u32*)(q + 0xC) = *(u32*)(p + stride + 0x4);
            *(u32*)(q + 0x10) = *(u32*)(p + stride * 2);
            *(u32*)(q + 0x14) = *(u32*)(p + stride * 2 + 0x4);
            *(u32*)(q + 0x18) = *(u32*)(p + stride * 3);
            *(u32*)(q + 0x1C) = *(u32*)(p + stride * 3 + 0x4);
            dstOff += 0x20;
        }
        srcRow += 4;
    }
}

// 0x80205208
// Builds a 4-row texture in buf from n bits: width = n/8 rounded to 4 and then up to a power of
// two. Returns the flushed byte count (width * 8 rounded to 0x80).
s32 Movie_BuildRowMaskTexture(u8* buf, u8* texObj, s32* outWidth, s32* outHeight, s32 n) {
    u8 tmp[0x800];
    u32 width = (((u32)n >> 3) + 3) & 0xFFFFFFFCu;
    if (width & (width - 1)) {
        width = NextPow2(width);
    }
    *outWidth = (s32)width;
    *outHeight = 4;
    u32 bytes = ((width * 8) + 0x7F) & 0xFFFFFF80u;
    fn_802050B0(tmp, n, (s32)width);
    Movie_CopyToTiles(buf, tmp, (s32)width, 4, 2);
    DCFlushRange(buf, bytes);
    GXInitTexObj(texObj, buf, (s32)(u16)width, 4, 3, 1, 1, 0);
    GXInitTexObjLOD(texObj, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f);
    return (s32)bytes;
}

// 0x80205310
// Computes plane sizes/offsets (all rounded to 0x80) of a video frame descriptor: luma and two
// chroma planes, and the total size of the two power-of-two row buffers.
void Movie_ComputePlaneSizes(u8* p, s32* arg1, s32* arg2, s32* arg3, s32* arg4, s32* arg5, u32* arg6, s32* arg7) {
    u32 a = (*(s32*)(p + 0x18) != 0) ? *(u32*)(p + 0x4) : 0;
    u32 b = (*(s32*)(p + 0x3C) != 0) ? *(u32*)(p + 0x4) : 0;
    u32 c = (*(s32*)(p + 0x24) != 0) ? *(u32*)(p + 0xC) : 0;
    s32 height = *(s32*)(p + 0x8);
    u32 w0 = (((u32)*(s32*)(p + 0x4) >> 3) + 3) & 0xFFFFFFFCu;
    s32 stride = *(s32*)(p + 0x10);
    u32 planeA = ((a * height) + 0x7F) & 0xFFFFFF80u;
    u32 planeC = ((c * stride) + 0x7F) & 0xFFFFFF80u;
    u32 planeB = ((b * height) + 0x7F) & 0xFFFFFF80u;
    if (w0 & (w0 - 1)) {
        w0 = NextPow2(w0);
    }
    u32 w1 = (((u32)*(s32*)(p + 0xC) >> 3) + 3) & 0xFFFFFFFCu;
    if (w1 & (w1 - 1)) {
        w1 = NextPow2(w1);
    }
    u32 ab = planeA + planeB;
    *arg5 = (s32)((((w0 * 8) + 0x7F) & 0xFFFFFF80u) + (((w1 * 8) + 0x7F) & 0xFFFFFF80u));
    *arg3 = (s32)planeA;
    *arg1 = (s32)ab;
    *arg2 = (s32)(planeC + ab);
    *arg4 = (s32)(ab + planeC * 2);
    *arg6 = a | b;
    *arg7 = (s32)c;
}

// 0x8020574C
// Sets up GX for 2D drawing: one texgen/channel, replace TEV, no culling, identity modelview,
// and a 640x480 orthographic projection (same for 4:3 and 16:9).
void Movie_SetupDrawState(void) {
    f32 mv[12];
    f32 proj[16];

    GXClearVtxDesc();
    GXSetVtxAttrFmt(4, 9, 0, 4, 0);
    GXSetVtxAttrFmt(4, 0xB, 0, 1, 0);
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(0, 0xFF, 0xFF, 4);
    GXSetTevOp(0, 4);
    GXSetBlendMode(0, 0, 0, 0);
    GXSetZMode(1, 3, 1);
    GXSetCurrentMtx(3);
    PSMTXIdentity(mv);
    GXLoadPosMtxImm(mv, 3);
    GXSetCullMode(0);
    if (SCGetAspectRatio() == 1) {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 500.0f);
    } else {
        C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 500.0f);
    }
    GXSetProjection(proj, 1);
}
}

extern "C" {
void   BufferFree(void* p);                             // 0x801D4980
}

extern "C" {
// 0x801C64E8
void Subtitles_Free(void) {
    BufferFree(gSubtitleText);
    gSubtitleText = NULL;
    for (s32 i = 0; i < gSubtitleCount; i++) {
        BufferFree(*(u8**)((u8*)gSubtitleTable + i * 0x10 + 0x8));
    }
    BufferFree(gSubtitleTable);
    gSubtitleTable = NULL;
}
}
