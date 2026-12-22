#include "types.h"
#include <string.h>
#include "revolution.h"
#include "engine/math.h"
#include <math.h>
#include <stdint.h>
#include "game/part.h"
#include <stddef.h>
#include "game/clip_ring.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern u8 lbl_8035A944[];

extern f32 lbl_805FD658;

extern f32 lbl_805FD65C;

extern "C" {
void fn_80075E8C(u8* p);

u8* MotionRecognizers_GetList(void);

void PtrListAddUnique(u8* p, u8* q);

void* MemAllocSmall(u32 size);                                          // 0x801D41CC

s32  FileStream_Open(u8* file, const char* name, const char* mode);         // 0x80146808

s32 FileStream_Read(u8* file, void* buf, s32 size);                         // 0x80146930

void FileStream_Close(u8* file);                                             // 0x801469FC

s32 FileStream_GetSize(u8* file);                                              // 0x80146A58


char* strcat(char* dst, const char* src);

char* strcpy(char* d, const char* s);

extern u8 gWorldState[];                // 0x803E6D00

extern const char lbl_805F88F0[];       // ".mid"

extern const char lbl_805F88F8[];       // "rb"

extern const char lbl_805F88FC[];       // ".wt"

extern const char lbl_805F8900[];       // ".pcm"
}

extern "C++" s32 gZoneResourceSize;     // 0x805FB94C

static const u32 kHashSpiritNote   = 0xA9C19A04u;  // "spirit_noteA"

static const u32 kHashSpiritNote2  = 0xD00FB13Du;  // "spirit_note2A"

static const u32 kHashSpiritNote3  = 0xC914807Cu;  // "spirit_note3A"

static const u32 kHashSpiritNote4  = 0x865516BBu;  // "spirit_note4A"

static const u32 kHashSpiritNote5  = 0x9F4E27FAu;  // "spirit_note5A"

static const u32 kHashKeysRow1     = 0xAF178E4Bu;  // "keys_row_01A"

static const u32 kHashKeysRow2     = 0x843ADD88u;  // "keys_row_02A"

static const u32 kHashKeysRow3     = 0x9D21ECC9u;  // "keys_row_03A"

static const u32 kHashKeysRow4     = 0xD2607A0Eu;  // "keys_row_04A"

static const u32 kHashScoring      = 0x554E7F03u;  // "scoringA"

static const u32 kHashScoring2     = 0xBCC28EFBu;  // "scoring_02A"

static const u32 kHashScoring3     = 0xA5D9BFBAu;  // "scoring_03A"

static const u32 kHashScoring4     = 0xEA98297Du;  // "scoring_04A"

static const u32 kHashOrganPipe    = 0x1B982E81u;  // "organ_pipeA"

static const u32 kHashOrganPipe2   = 0x92635AAFu;  // "organ_pipe_02A"

static const u32 kHashOrganPipe3   = 0x8B786BEEu;  // "organ_pipe_03A"

static const u32 kHashOrganPipe4   = 0xC439FD29u;  // "organ_pipe_04A"

static const u32 kHashSpiritGhost  = 0xE934FF98u;  // "spirit_ghostA"

static const u32 kHashSkullblast1  = 0xF8A1591Bu;  // "skullblast_1A"

static const u32 kHashSkullblast2  = 0xD38C0AD8u;  // "skullblast_2A"

static const u32 kHashSkullblast3  = 0xCA973B99u;  // "skullblast_3A"

static const u32 kHashSkullblast4  = 0x85D6AD5Eu;  // "skullblast_4A"

extern "C" {
extern u8 gScriptCtx[];          // 0x803C4298 (+0x4: object, +0x8: camera, +0x38: pad channel)

extern f32 lbl_805FD650;           // float constant (lower clamp)

BOOL   PadButtonHeld(s32 button);
}

extern "C++" void* gEventMgr;              // 0x805FB6C8

extern "C" {
void  EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190

void  ExperimentBase_Reset(u8* p);                                       // 0x80070460

void  operator_delete(void* p);                                                 // 0x801D426C

void  MemFreeSmall(void* p);                                                   // 0x801D4340

u8* MidiFile_Delete(u8* p, s32 del);                                              // 0x8021F3F0

void FloatStoreClamped(u8* p, f32 v);                           // 0x80070FAC

s32 SpiritDrumsMidi_IsFinished(u8* p);                                   // 0x80077A90

void SpiritDrumsMidi_StopSounds(u8* p);                                  // 0x80077AEC

extern f32 lbl_805FD660;

void SpiritDrumsMidi_OpenStrikeSlots(u8* p);                // 0x80077948

void SpiritDrumsMidi_ExpireStrikeSlots(u8* p);                // 0x800779F4

s32 XMidiSongReader_Advance(s32 h, s32* v);         // 0x8021F6D8

s32 XSpiritDrumSongReader_GetRowCounter(s32 h);                 // 0x80220170

void XSpiritDrumSongReader_SelectRow(s32 h, s32 v);         // 0x802205F0

void XSpiritDrumSongReader_AdvanceRowCounter(s32 h);                // 0x80220178

void XSpiritDrumSongReader_ClearEvents(s32 h);                // 0x802200EC

void MidiEventList_Clear(u8* p);                // 0x8021F35C

f64 fn_8033ED6C(f64 x);   // 0x8033ED6C

u32 RandomU32(void);                    // 0x80143460

u32 ExperimentUIScreenHash(s32 flags);                    // 0x80070270

void UIScreen_PopScreen(u32 hash);

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);     // 0x80209E70

s32   Experiment_GetGrade(void* ray);                                      // 0x80070458 (ignores its argument)

void* MemAllocCounted(s32 n);                                           // 0x801D40E0

u8*   AudioListeners_Reset(u8* v);                                         // 0x80209814

u8*   XSpiritDrumSongReader_GetMainEvents(u8* a3);                                          // 0x80220168

u8*   MidiEventList_Get(u8* p, s32 idx);                                  // 0x8021F350

u8*   fn_8006FBDC(void);                                            // 0x8006FBDC

s32   fn_8006FBFC(u8* obj);                                         // 0x8006FBFC

u8*   SpiritDrums_FindFreeToken(u8* a, s32 b);                                    // 0x80075964

void  Token_StartMove(u8* p, void* a, f32 f);                           // 0x80076B5C
}

extern void* gVoiceSfxHandle;          // 0x805FBBAC (voice SFX handle)

extern f32   gSpiritDrumsDifficultyTable[];        // per-difficulty float table

extern s32 lbl_80347BF8[];        // 0x80347BF8 (+0: keys[10], +0x78: sound B[10], +0xF0: sound A[10])

extern "C" {
s32 fn_800771F8(u8* p);                     // 0x800771F8

s32 SpiritDrums_ClaimStrikeSlot(u8* a, u8* b);              // 0x80076928

extern f32 lbl_805FD664;   // 0x805FD664

extern f32 lbl_80347260[]; // 0x80347260

extern f32 lbl_80347270[]; // 0x80347270

void fn_80077218(u8* arg0);                // 0x80077218

extern f32 lbl_805FD654;
}

extern "C" void ExperimentBase_UpdateHints(u8*, f32);

extern "C" {
void SpiritDrums_CollectZoneObjects(u8* p);  // 0x80075ACC

void SpiritDrums_PollPads(u8* arg0);  // 0x8007617C

void SpiritDrumsMidi_Update(u8* arg0, f32 dt);  // 0x800773CC

void SpiritDrums_StrikeSlot(u8* arg0, s32 arg1);  // 0x80076654

void SpiritDrumsMidi_PlayNoteEvents(u8* arg0);  // 0x800776C8

void SpiritDrumsMidi_LaunchTokens(u8* arg0);  // 0x80077820
}

extern "C" {
// 0x800759E8
// Sets up the two sub-object blocks (+0x5E0 and +0x1E4 offsets) with their list pointers and float params.
void SpiritDrums_SetupObjects(u8* arg0) {
    SpiritDrums_CollectZoneObjects(arg0);
    fn_80075E8C(arg0);
    *(void**)(arg0 + 0x5E0) = lbl_8035A944;
    *(s32*)(arg0 + 0x60C) = 0;
    *(void**)(arg0 + 0x618) = lbl_8035A944 + 3;
    *(s32*)(arg0 + 0x644) = 1;
    *(void**)(arg0 + 0x650) = lbl_8035A944 + 6;
    *(s32*)(arg0 + 0x67C) = 2;
    *(void**)(arg0 + 0x688) = lbl_8035A944 + 9;
    *(s32*)(arg0 + 0x6B4) = 3;
    *(s32*)(arg0 + 0x124) = 0;
    *(f32*)(arg0 + 0x138) = lbl_805FD658;
    *(f32*)(arg0 + 0x140) = lbl_805FD65C;
    *(s32*)(arg0 + 0x13C) = 3;
    *(s32*)(arg0 + 0x144) = 0x28;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x8C);
    *(s32*)(arg0 + 0x1E4) = 1;
    *(f32*)(arg0 + 0x1F8) = lbl_805FD658;
    *(f32*)(arg0 + 0x200) = lbl_805FD65C;
    *(s32*)(arg0 + 0x1FC) = 3;
    *(s32*)(arg0 + 0x204) = 0x28;
    PtrListAddUnique(MotionRecognizers_GetList(), arg0 + 0x14C);
}

// 0x80075ACC
// Scans the zone's object list and files each object into the level object's lookup slots/arrays by its
// type hash (spirit notes, keys rows, scoring, organ pipes, ghost, skullblast).
void SpiritDrums_CollectZoneObjects(u8* p) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    s32 nPipe1 = 0;  // organ_pipeA
    s32 nPipe4 = 0;  // organ_pipe_04A
    s32 nPipe2 = 0;  // organ_pipe_02A
    s32 nPipe3 = 0;  // organ_pipe_03A
    for (s32 w = 0; w < *(s32*)(*(u8**)gWorldState + 0x4); w++) {
        for (s32 i = 0; i < *(s32*)(zone + 0x98); i++) {
            u8* obj = *(u8**)(*(u8**)(zone + 0x12C) + i * 4);
            u8* info = *(u8**)(obj + 0x9C);
            u32 hash = info ? *(u32*)(info + 0x8) : 0;
            s32 n;
            if (hash == kHashSpiritNote2) {
                n = *(s32*)(p + 0x574);
                *(u8**)(p + 0x430 + n * 4) = obj;
                *(s32*)(p + 0x574) = n + 1;
            } else if (hash == kHashSpiritNote) {
                n = *(s32*)(p + 0x570);
                *(u8**)(p + 0x3E0 + n * 4) = obj;
                *(s32*)(p + 0x570) = n + 1;
            } else if (hash == kHashSpiritNote3) {
                n = *(s32*)(p + 0x578);
                *(u8**)(p + 0x480 + n * 4) = obj;
                *(s32*)(p + 0x578) = n + 1;
            } else if (hash == kHashSpiritNote4) {
                n = *(s32*)(p + 0x57C);
                *(u8**)(p + 0x4D0 + n * 4) = obj;
                *(s32*)(p + 0x57C) = n + 1;
            } else if (hash == kHashSpiritNote5) {
                n = *(s32*)(p + 0x580);
                *(u8**)(p + 0x520 + n * 4) = obj;
                *(s32*)(p + 0x580) = n + 1;
            } else if (hash == kHashKeysRow1) {
                *(u8**)(p + 0x5A4) = obj;
            } else if (hash == kHashKeysRow2) {
                *(u8**)(p + 0x5AC) = obj;
            } else if (hash == kHashKeysRow3) {
                *(u8**)(p + 0x5B0) = obj;
            } else if (hash == kHashKeysRow4) {
                *(u8**)(p + 0x5A8) = obj;
            } else if (hash == kHashScoring) {
                *(u8**)(p + 0x584) = obj;
            } else if (hash == kHashScoring2) {
                *(u8**)(p + 0x58C) = obj;
            } else if (hash == kHashScoring3) {
                *(u8**)(p + 0x590) = obj;
            } else if (hash == kHashScoring4) {
                *(u8**)(p + 0x588) = obj;
            } else if (hash == kHashOrganPipe) {
                *(u8**)(p + 0x5B4 + nPipe1 * 0x10) = obj;
                nPipe1++;
            } else if (hash == kHashOrganPipe2) {
                *(u8**)(p + 0x5BC + nPipe2 * 0x10) = obj;
                nPipe2++;
            } else if (hash == kHashOrganPipe3) {
                *(u8**)(p + 0x5C0 + nPipe3 * 0x10) = obj;
                nPipe3++;
            } else if (hash == kHashOrganPipe4) {
                *(u8**)(p + 0x5B8 + nPipe4 * 0x10) = obj;
                nPipe4++;
            } else if (hash == kHashSpiritGhost) {
                *(u8**)(p + 0x5D4) = obj;
            } else if (hash == kHashSkullblast1) {
                *(u8**)(p + 0x594) = obj;
            } else if (hash == kHashSkullblast2) {
                *(u8**)(p + 0x59C) = obj;
            } else if (hash == kHashSkullblast3) {
                *(u8**)(p + 0x5A0) = obj;
            } else if (hash == kHashSkullblast4) {
                *(u8**)(p + 0x598) = obj;
            }
        }
    }
}

// 0x80075FB0
void SpiritDrums_UpdateGame(u8* arg0, f32 farg0) {
    SpiritDrumsMidi_Update(*(u8**)(arg0 + 0x6CC), farg0);
    SpiritDrums_PollPads(arg0);
    FloatStoreClamped(arg0, lbl_805FD660 * *(f32*)(arg0 + 0x6BC));
    if (SpiritDrumsMidi_IsFinished(*(u8**)(arg0 + 0x6CC)) != 0) {
        GameFlowSignal(-0x39F737BE, 0, 0);
    }
    if (*(f32*)(arg0 + 0x6BC) <= lbl_805FD650) {
        GameFlowSignal(0x117741C3, 0, 0);
        SpiritDrumsMidi_StopSounds(*(u8**)(arg0 + 0x6CC));
    }
}

// 0x80076050
// Resets the object's tuning fields and fires the start event to the object's 7 sub-targets.
void SpiritDrums_ResetGame(u8* arg0) {
    s32 i;

    fn_80077218(*(u8**)(arg0 + 0x6CC));
    *(f32*)(arg0 + 0x138) = lbl_805FD658;
    *(f32*)(arg0 + 0x140) = lbl_805FD65C;
    *(s32*)(arg0 + 0x13C) = 3;
    *(s32*)(arg0 + 0x144) = 0x28;
    *(f32*)(arg0 + 0x1F8) = lbl_805FD658;
    *(f32*)(arg0 + 0x200) = lbl_805FD65C;
    *(s32*)(arg0 + 0x1FC) = 3;
    *(s32*)(arg0 + 0x204) = 0x28;
    *(f32*)(arg0 + 0x6BC) = lbl_805FD654;
    *(s32*)(arg0 + 0x6C0) = 0;
    *(s32*)(arg0 + 0x6C4) = 0;
    EventSend(gEventMgr, *(void**)(arg0 + 0x5D4), NULL, 0x6CCBDF09U, 0, 0, 1, 0);
    for (i = 0; i < 4; i++) {
        u8* q = arg0 + i * 4;
        EventSend(gEventMgr, *(void**)(q + 0x5A4), NULL, 0x6CCBDF09U, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(q + 0x5B4), NULL, 0x6CCBDF09U, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(q + 0x5C4), NULL, 0x6CCBDF09U, 0, 0, 1, 0);
    }
}

// 0x8007617C
// Per-frame pad poll for the owner: copies the stored timer values into +0x94 / +0x154 when
// positive, and picks the mode (1 or 3, 0 or 2) from the pad buttons held on the owner's channel.
void SpiritDrums_PollPads(u8* arg0) {
    if (*(u8*)(arg0 + 0x11C) != 0) {
        f32 v = *(f32*)(arg0 + 0x120);
        if (v > lbl_805FD650) *(f32*)(arg0 + 0x94) = v;
    }
    if (*(u8*)(arg0 + 0x11C) != 0) {
        s32 chan = *(s32*)(gScriptCtx + 0x38);
        if (PadButtonHeld(chan * 0x10 + 0x108A) != 0) {
            SpiritDrums_StrikeSlot(arg0, 1);
        } else {
            SpiritDrums_StrikeSlot(arg0, 3);
        }
    }
    if (*(u8*)(arg0 + 0x1DC) != 0) {
        f32 v = *(f32*)(arg0 + 0x1E0);
        if (v > lbl_805FD650) *(f32*)(arg0 + 0x154) = v;
    }
    if (*(u8*)(arg0 + 0x1DC) != 0) {
        s32 chan = *(s32*)(gScriptCtx + 0x38);
        if (PadButtonHeld(chan * 0x10 + 0x109B) != 0) {
            SpiritDrums_StrikeSlot(arg0, 0);
            return;
        }
        SpiritDrums_StrikeSlot(arg0, 2);
    }
}
}

// 0x80076274
extern "C" void SpiritDrums_UpdateHints(u8* a3, f32 f1) {
    ExperimentBase_UpdateHints(a3, f1);
}

extern "C" {
// 0x800762A0
// Resets the object (ExperimentBase_Reset), then sends event 0xCA90298E to the object at +0x5D4 and to the
// four groups at +0x5A4 / +0x5B4 / +0x5C4 (stride 4).
void SpiritDrums_Reset(u8* arg0) {
    ExperimentBase_Reset(arg0);
    EventSend(gEventMgr, *(void**)(arg0 + 0x5D4), 0, 0xCA90298Eu, 0, 0, 1, 0);
    u8* cur = arg0;
    for (s32 i = 0; i < 4; i++) {
        EventSend(gEventMgr, *(void**)(cur + 0x5A4), 0, 0xCA90298Eu, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5B4), 0, 0xCA90298Eu, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5C4), 0, 0xCA90298Eu, 0, 0, 1, 0);
        cur += 4;
    }
}

// 0x80076390
void SpiritDrums_PopScreen(void) {
    UIScreen_PopScreen(ExperimentUIScreenHash(0x8000));
}

// 0x80076654
// Adjusts the meter at +0x6BC by a lookup table and sends three events for slot arg1.
void SpiritDrums_StrikeSlot(u8* arg0, s32 arg1) {
    s32 r30 = SpiritDrums_ClaimStrikeSlot(arg0 + arg1 * 0x38 + 0x5D8, arg0);
    if (fn_800771F8(*(u8**)(arg0 + 0x6CC)) != 0) {
        r30 = 0;
    }
    u32 r29 = (r30 != 0) ? 0x633B1840U : 0x4E0DA72DU;
    if (r30 != 0) {
        s32 t = *(s32*)(arg0 + 0x6C0);
        *(s32*)(arg0 + 0x6C0) = t + 1;
        s32 k = Experiment_GetGrade((void*)(s64)t);
        f32 v = *(f32*)(arg0 + 0x6BC) + lbl_80347260[k];
        *(f32*)(arg0 + 0x6BC) = v;
        if (v > lbl_805FD664) {
            *(f32*)(arg0 + 0x6BC) = lbl_805FD664;
        }
    } else {
        s32 k = Experiment_GetGrade((void*)0x4E0E0000U);
        f32 v = *(f32*)(arg0 + 0x6BC) + lbl_80347270[k];
        *(f32*)(arg0 + 0x6BC) = v;
        if (v < lbl_805FD650) {
            *(f32*)(arg0 + 0x6BC) = lbl_805FD650;
        }
    }
    s32 off = arg1 * 4;
    s32 sel = (*(s32*)(arg0 + 0x6C8) * 0x10) & 0x10;
    EventSend(gEventMgr, *(void**)(arg0 + sel + off + 0x5B4), NULL, r29, 0, 0, 1, 0);
    EventSend(gEventMgr, *(void**)(arg0 + off + 0x584), NULL, r29, 0, 0, 1, 0);
    EventSend(gEventMgr, *(void**)(arg0 + off + 0x5A4), NULL, r29, 0, 0, 1, 0);
    *(s32*)(arg0 + 0x6C8) = *(s32*)(arg0 + 0x6C8) + 1;
}
}

// 0x80076A64
extern "C" f32 SpiritDrums_GetMeter(u8* a3) {
    return *(f32*)(a3 + 0x6BC);
}

extern "C" {
// 0x80076FCC
// Calls the virtual at +0x1C +0x8 (arg 1) on each of the four pointers at +0x14..+0x20, then
// frees the four buffers at +0x1228..+0x1234 and the one at +0x1238; deletes arg0 if arg1 > 0.
void* SpiritDrumsMidi_Delete(u8* arg0, s32 arg1) {
    s32 i;

    if (arg0 != NULL) {
        for (i = 0; i < 4; i++) {
            u8* obj = *(u8**)(arg0 + 0x14 + i * 4);
            if (obj != NULL) {
                u8* sub = *(u8**)(obj + 0x1C);
                ((void (*)(u8*, s32))(*(void**)(sub + 0x8)))(obj, 1);
            }
        }
        MidiFile_Delete(*(u8**)(arg0 + 0x1238), 1);
        MemFreeSmall(*(void**)(arg0 + 0x1228));
        MemFreeSmall(*(void**)(arg0 + 0x122C));
        MemFreeSmall(*(void**)(arg0 + 0x1230));
        MemFreeSmall(*(void**)(arg0 + 0x1234));
        if (arg1 > 0) operator_delete(arg0);
    }
    return arg0;
}

// 0x80077090
// Loads <name>.mid, <name>.wt and <name>.pcm into freshly allocated buffers (stored at +0x1234,
// +0x122C, +0x1230) and allocates a zeroed 0x100-byte work buffer at +0x1228.
void SpiritDrumsMidi_LoadFiles(u8* p, char* name) {
    char path[0x80];
    u8 file[0x60];

    strcpy(path, name);
    strcat(path, lbl_805F88F0);
    FileStream_Open(file, path, lbl_805F88F8);
    s32 sz = FileStream_GetSize(file);
    *(void**)(p + 0x1234) = MemAllocSmall((u32)(sz * 2 - sz));
    FileStream_Read(file, *(void**)(p + 0x1234), FileStream_GetSize(file));
    FileStream_Close(file);

    strcpy(path, name);
    strcat(path, lbl_805F88FC);
    FileStream_Open(file, path, lbl_805F88F8);
    sz = FileStream_GetSize(file);
    *(void**)(p + 0x122C) = MemAllocSmall((u32)(sz * 2 - sz));
    FileStream_Read(file, *(void**)(p + 0x122C), FileStream_GetSize(file));
    FileStream_Close(file);

    strcpy(path, name);
    strcat(path, lbl_805F8900);
    FileStream_Open(file, path, lbl_805F88F8);
    sz = FileStream_GetSize(file);
    *(void**)(p + 0x1230) = MemAllocSmall((u32)(sz * 2 - sz));
    FileStream_Read(file, *(void**)(p + 0x1230), FileStream_GetSize(file));
    FileStream_Close(file);

    u8* work = (u8*)MemAllocSmall(0x100);
    *(u8**)(p + 0x1228) = work;
    memset(work, 0, 0x100);
}
}

// 0x8007739C
// Appends a pair to two parallel arrays: a5 goes to slot [count] of the array at +0x1240, a4 to slot [count]
// of the array at +0x1290; the count at +0x12E0 then goes up by one. The original reads the count again before
// each store and after them: slot 40 of the first array and slot 20 of the second are the counter itself.
extern "C" void SpiritDrumsMidi_RegisterLoop(u8* a3, s32 a4, s32 a5) {
    s32 count = *(s32*)(a3 + 0x12E0);
    *(s32*)(a3 + 0x1240 + count * 4) = a5;
    count = *(s32*)(a3 + 0x12E0);
    *(s32*)(a3 + 0x1290 + count * 4) = a4;
    *(s32*)(a3 + 0x12E0) = *(s32*)(a3 + 0x12E0) + 1;
}

extern "C" {
// 0x800773CC
// Per-frame update of the scrolling table (active byte +0x123C): integrates the position
// (+0x0/+0x8 by velocity +0x4/+0xC times dt, +0x10 decays), then runs the four channel
// handles (+0x14..) and the follow-up updates.
void SpiritDrumsMidi_Update(u8* arg0, f32 dt) {
    if (*(u8*)(arg0 + 0x123C) != 0) {
        f32 dx = dt * *(f32*)(arg0 + 0x4);
        f32 dz = dt * *(f32*)(arg0 + 0xC);
        f32 x = *(f32*)(arg0 + 0x0) + dx;
        f32 z = *(f32*)(arg0 + 0x8) + dz;
        *(f32*)(arg0 + 0x0) = x;
        *(f32*)(arg0 + 0x8) = z;
        *(f32*)(arg0 + 0x10) = *(f32*)(arg0 + 0x10) - dt;
        s32 n = (s32)(f32)fn_8033ED6C(x);
        *(f32*)(arg0 + 0x0) = *(f32*)(arg0 + 0x0) - (f32)(u32)n;
        for (s32 i = 0; i < 4; i++) {
            s32 h = *(s32*)(arg0 + 0x14 + i * 4);
            s32 v = n;
            s32 r = 0;
            while (r == 0) {
                r = XMidiSongReader_Advance(h, &v);
                if (r == 0) {
                    u8* slot = arg0 + XSpiritDrumSongReader_GetRowCounter(h) * 4;
                    if (*(s32*)(slot + 0x1028) == -1) {
                        RandomU32();
                        *(s32*)(slot + 0x1028) = 0;
                    }
                    XSpiritDrumSongReader_SelectRow(h, *(s32*)(slot + 0x1028));
                    XSpiritDrumSongReader_AdvanceRowCounter(h);
                }
            }
        }
        SpiritDrumsMidi_PlayNoteEvents(arg0);
        SpiritDrumsMidi_LaunchTokens(arg0);
        SpiritDrumsMidi_OpenStrikeSlots(arg0);
        SpiritDrumsMidi_ExpireStrikeSlots(arg0);
        for (s32 i = 0; i < 4; i++) XSpiritDrumSongReader_ClearEvents(*(s32*)(arg0 + 0x14 + i * 4));
        MidiEventList_Clear(arg0 + 0x24);
    }
}

// 0x800775A4
// Looks up the key at arg1+1 in the 10-entry table and plays its two sounds, storing the handles.
void SpiritDrumsMidi_PlayKeySounds(u8* arg0, u8* arg1) {
    s32 soundA = 0;
    s32 soundB = 0;
    for (s32 i = 0; i < 10; i++) {
        if ((s32)*(u8*)(arg1 + 1) == lbl_80347BF8[i]) {
            soundA = lbl_80347BF8[0x3C + i];
            soundB = lbl_80347BF8[0x1E + i];
            break;
        }
    }
    if (soundA != 0 && soundB != 0) {
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        *(s32*)(arg0 + 0x12e4) = PlaySound((u32)soundA, 0, 0, 4, 0, 0);
        if (gVoiceSfxHandle == NULL) {
            void* v = MemAllocCounted(1);
            if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
            gVoiceSfxHandle = v;
        }
        *(s32*)(arg0 + 0x12e8) = PlaySound((u32)soundB, 0, 0, 5, 0, 0);
    }
}

// 0x800776C8
// Walks the type-9 entries of two entry lists (of the object at +0x14 and the one at +0x24);
// the first list calls SpiritDrumsMidi_PlayKeySounds, the second plays a sound per entry (create the voice SFX
// handle first if needed): hash 0xF7544DF9 when entry byte 1 == 2, else 0x3F2E4C43.
void SpiritDrumsMidi_PlayNoteEvents(u8* arg0) {
    u8* list = XSpiritDrumSongReader_GetMainEvents(*(u8**)(arg0 + 0x14));
    for (u32 i = 0; i < *(u32*)(list + 0x1000); i++) {
        u8* e = MidiEventList_Get(list, (s32)i);
        if (((*e >> 4) & 0xF) == 9) {
            SpiritDrumsMidi_PlayKeySounds(arg0, e);
        }
    }
    for (u32 i = 0; i < *(u32*)(arg0 + 0x1024); i++) {
        u8* e = MidiEventList_Get(arg0 + 0x24, (s32)i);
        if (((*e >> 4) & 0xF) == 9) {
            if (gVoiceSfxHandle == NULL) {
                void* v = MemAllocCounted(1);
                if (v != NULL) v = (void*)AudioListeners_Reset((u8*)v);
                gVoiceSfxHandle = v;
            }
            PlaySound(e[1] == 2 ? 0xF7544DF9u : 0x3F2E4C43u, 0, 0, 0, 0, 0);
        }
    }
}

// 0x80077820
// For each of 4 slots whose list (XSpiritDrumSongReader_GetRowEvents(*(arg0+0x18), slot) = base + slot*0x1004 + 0x5C)
// is non-empty, calls Token_StartMove(SpiritDrums_FindFreeToken(obj, idx), sub + 0x20C, rate) once per entry with a rate taken from
// gSpiritDrumsDifficultyTable[Experiment_GetGrade(slot object)] / arg0->0xC.
void SpiritDrumsMidi_LaunchTokens(u8* arg0) {
    u8* obj = fn_8006FBDC();
    if (obj != NULL && fn_8006FBFC(obj) == 1) {
        s32 off = 0;
        for (s32 slot = 0; (u32)slot < 4u; slot++, off += 0xC) {
            u8* list = *(u8**)(arg0 + 0x18) + slot * 0x1004 + 0x5C;
            if (*(s32*)(list + 0x1000) == 0) continue;
            u8* sub = obj + off;
            s32 idx = 4;
            switch (slot) {
                case 0: idx = 0; break;
                case 1: idx = 3; break;
                case 2: idx = 1; break;
                case 3: idx = 2; break;
            }
            f32 rate = gSpiritDrumsDifficultyTable[Experiment_GetGrade(sub)] / *(f32*)(arg0 + 0xC);
            for (u32 j = 0; j < *(u32*)(list + 0x1000); j++) {
                u8* r = SpiritDrums_FindFreeToken(obj, idx);
                Token_StartMove(r, sub + 0x20C, rate);
            }
        }
    }
}
}

extern "C" {
u8*   ExperimentBase_Construct(u8* self, s32 n);                                   // 0x8006FA74

void  fn_80075264(u8* a3, s32 a4);                                    // 0x80075264

u8*   SpiritDrumsMidi_Construct(u8* self, s32 a);                                   // 0x80076D38

void  SpiritDrums_SetupObjects(u8* self);                                          // 0x800759E8

void  fn_8010B16C(u8* p);                                             // 0x8010B16C

void* SegmentPath_Delete(void* p, s32 del);                                  // 0x8010B184

void  DrumMotionRecognizer_Construct(u8* p, s32 a);                                      // 0x801FAAE0

void  __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);  // 0x8032F1E8

extern u8  gSpiritDrumExperimentVtable[];        // 0x8035A950 (vtable)

extern s32 lbl_8035A938;          // 0x8035A938

extern u8  gDanceObject[];        // 0x805FB138 (dance object pointer slot)

void  SpiritDrumsMidi_QueueNote(u8* a3, u8* a4);                                  // 0x80077210 (matches leaf/auto_03_80076D38_text.cpp)
}

extern "C" void GameFlowSignal(s32, s32, s32);

extern "C" void SpiritDrumsMidi_Start(u8*);

extern "C" {
// 0x800756E0
// Instrument-object constructor: base setup, two controller-bound sub-objects, an array of four,
// zeroed slot tables, a 0x4428-byte helper object, and the "E_instr_haunted_organ" ids.
u8* SpiritDrums_Construct(u8* arg0) {
    ExperimentBase_Construct(arg0, 1);
    *(void**)(arg0 + 0x4) = (void*)gSpiritDrumExperimentVtable;
    DrumMotionRecognizer_Construct(arg0 + 0x8C, *(s32*)(gScriptCtx + 0x38));
    DrumMotionRecognizer_Construct(arg0 + 0x14C, *(s32*)(gScriptCtx + 0x38));
    __construct_array((u8*)(arg0 + 0x20C), (void (*)(void))fn_8010B16C, (void (*)(void*, s32))((void (*)(void))SegmentPath_Delete), 0xC, 4);
    *(s32*)(arg0 + 0x5D4) = 0;
    for (u8* e = arg0 + 0x5D8; e < arg0 + 0x6B8; e += 0x38) {
        *(s32*)(e + 0x8) = 0;
        *(s32*)(e + 0x2C) = 0;
        *(s32*)(e + 0x30) = 0;
        memset(e + 0xC, 0, 0x20);
    }
    *(f32*)(arg0 + 0x6B8) = 0.0f;
    *(f32*)(arg0 + 0x6BC) = 50.0f;
    *(s32*)(arg0 + 0x6C0) = 0;
    *(s32*)(arg0 + 0x6C4) = 0;
    *(s32*)(arg0 + 0x6C8) = 0;
    *(void**)(arg0 + 0x6CC) = NULL;
    *(s32*)(arg0 + 0x6D0) = 0;
    *(s32*)(arg0 + 0x6D4) = 0;
    *(s32*)(arg0 + 0x6D8) = 0;
    *(s32*)(arg0 + 0x6DC) = 0;
    *(u8**)gDanceObject = arg0;
    memset(arg0 + 0x23C, 0, 0x190);
    memset(arg0 + 0x3E0, 0, 0x190);
    memset(arg0 + 0x3CC, 0, 0x14);
    memset(arg0 + 0x570, 0, 0x14);
    memset(arg0 + 0x584, 0, 0x10);
    SpiritDrums_SetupObjects(arg0);
    u8* helper = (u8*)MemAllocCounted(0x4428);
    if (helper != NULL) helper = SpiritDrumsMidi_Construct(helper, lbl_8035A938);
    *(u8**)(arg0 + 0x6CC) = helper;
    fn_80075264(arg0, 0x377);
    *(s32*)(arg0 + 0x8) = 0x1013;
    *(s32*)(arg0 + 0xC) = 0x1014;
    *(u32*)(arg0 + 0x30) = 0x0C9524ACu;  // "E_instr_haunted_organ_1"
    *(u32*)(arg0 + 0x34) = 0x959C7516u;  // "E_instr_haunted_organ_2"
    return arg0;
}
}

// 0x80076278
extern "C" void SpiritDrums_UpdateSuccess(void) {
    GameFlowSignal(0x88C6E941, 0, 0);
}

// 0x8007628C
extern "C" void SpiritDrums_UpdateFailure(void) {
    GameFlowSignal(0x88C6E941, 0, 0);
}

// 0x80076388
extern "C" void SpiritDrums_OnGameplayEnter(u8* a3) { SpiritDrumsMidi_Start(*(u8**)(a3 + 0x6CC)); }

extern "C" {
// 0x800763BC
// Same event fan-out as SpiritDrums_Reset with event 0xC608C842 and no reset.
void SpiritDrums_BeginSuccess(u8* arg0) {
    EventSend(gEventMgr, *(void**)(arg0 + 0x5D4), 0, 0xC608C842u, 0, 0, 1, 0);
    u8* cur = arg0;
    for (s32 i = 0; i < 4; i++) {
        EventSend(gEventMgr, *(void**)(cur + 0x5A4), 0, 0xC608C842u, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5B4), 0, 0xC608C842u, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5C4), 0, 0xC608C842u, 0, 0, 1, 0);
        cur += 4;
    }
}

// 0x8007649C
// Same event fan-out as SpiritDrums_Reset with event 0x117741C3 and no reset.
void SpiritDrums_BeginFailure(u8* arg0) {
    EventSend(gEventMgr, *(void**)(arg0 + 0x5D4), 0, 0x117741C3u, 0, 0, 1, 0);
    u8* cur = arg0;
    for (s32 i = 0; i < 4; i++) {
        EventSend(gEventMgr, *(void**)(cur + 0x5A4), 0, 0x117741C3u, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5B4), 0, 0x117741C3u, 0, 0, 1, 0);
        EventSend(gEventMgr, *(void**)(cur + 0x5C4), 0, 0x117741C3u, 0, 0, 1, 0);
        cur += 4;
    }
}

// 0x80076928
// Claims the next free entry of the 4-slot ring at +0 (slots are 8 bytes: busy byte at +0xC,
// value pointer at +0x10). Falls back to the pointer at +0x8 and returns 0 when none is free.
s32 SpiritDrums_ClaimStrikeSlot(u8* arg0, u8* arg1) {
    s32 var_r31 = 1;
    u8* r8 = NULL;
    u32 r6 = *(u32*)(arg0 + 0x2C);
    u32 r5 = *(u32*)(arg0 + 0x30);
    for (u32 k = 0; k < 4; k++) {
        u32 idx = (r6 + k) & 3;
        if (idx == r5) {
            break;
        }
        u8* slot = arg0 + idx * 8;
        if (*(u8*)(slot + 0xC) == 0) {
            *(u8*)(slot + 0xC) = 1;
            r8 = *(u8**)(slot + 0x10);
            break;
        }
    }
    if (r8 == NULL) {
        r8 = *(u8**)(arg0 + 0x8);
        var_r31 = 0;
    }
    SpiritDrumsMidi_QueueNote(*(u8**)(arg1 + 0x6CC), r8);
    return var_r31;
}
}

// 0x80076A44
s32 SpiritDrumsLeftDrumFocus(void) {
    return PadButtonHeld(0x109B);
}

// 0x80076A4C
s32 SpiritDrumsLeftGongFocus(void) {
    return PadButtonHeld(0x109B);
}

// 0x80076A54
s32 SpiritDrumsRightDrumFocus(void) {
    return PadButtonHeld(0x108A);
}

// 0x80076A5C
s32 SpiritDrumsRightGongFocus(void) {
    return PadButtonHeld(0x108A);
}

extern "C" {
u32   StrLength(const char* s);

u32   MidiFile_GetTrackCount(u8* p);                                     // 0x8021F448: u16 count at (*(p+4))+0xA

void XMidiSongReader_Rewind(u8* arg0);                              // 0x8021F8D8

s32   MidiEvent_RejectAll(void);                                        // 0x8021FB28: returns 0

void  fn_8021FF94(void* p, void* v);                            // 0x8021FF94: stores v at +0x14

void fn_8021FF9C(void*, void*);  // 0x8021FF9C: stores v at +0x18

void* fn_802209CC(void* dst, s32 val, u32 n);                   // 0x802209CC (tail call memset)

s32   fn_80221288(const char* a, const char* b, u32 n);         // 0x80221288 (tail call string compare)

extern const char* lbl_80389188[4];                             // 0x80389188

extern const char* lbl_805FA0E4;                                // 0x805FA0E4
}

extern "C" {
// 0x80220188
// Binds the menu entries named by the strings at +0x8 (char 2 = row, char 3 = 'a'+column) to the
// 3x4 slot table at +0x20; marks handled entries in `handled`.
void XSpiritDrumSongReader_BindTracks(u8* arg0, u8* handled, u32 arg2) {
    u8 flags[3];
    s32 i;
    s32 off = 0;
    fn_802209CC(arg0 + 0x20, 0, 0x30);
    *(u8**)(arg0 + 0x50) = 0;
    fn_802209CC(flags, 0, 3);
    for (i = 0; i < (s32)MidiFile_GetTrackCount((u8*)*(void**)arg0); i++, off += 0x20) {
        if (*(s32*)(*(u8**)(arg0 + 0x8) + i * 4) != 0) {
            u32 k = 4;
            u32 j;
            for (j = 0; j < 4; j++) {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_80389188[j], StrLength(lbl_80389188[j])) == 0) {
                    k = j;
                    break;
                }
            }
            if ((s32)k < 4) {
                const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                s32 col = (s8)s[3] - 0x61;
                if ((u32)((s8)s[2] - 0x30) == arg2) {
                    flags[col] = 1;
                    *(u8**)(arg0 + k * 0xC + col * 4 + 0x20) = *(u8**)(arg0 + 0x4) + off;
                } else {
                    fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)MidiEvent_RejectAll);
                }
                handled[i] = 1;
            } else {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_805FA0E4, StrLength(lbl_805FA0E4)) == 0) {
                    const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                    if ((s8)s[2] - 0x30 == 0) {
                        *(u8**)(arg0 + 0x50) = *(u8**)(arg0 + 0x4) + off;
                    } else {
                        fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)MidiEvent_RejectAll);
                    }
                    handled[i] = 1;
                }
            }
        }
    }
    fn_8021FF9C(*(void**)(arg0 + 0x50), arg0 + 0x406C);
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u8* v = arg0 + 0x5C;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC, v += 0x1004) {
            fn_8021FF9C(*(void**)(slot + 0x20), v);
        }
    }
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == 0) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else        fn_8021FF94(*(void**)(slot + 0x20), (void*)MidiEvent_RejectAll);
        }
    }
}

// 0x80220404
// Same slot binding as XSpiritDrumSongReader_BindTracks without the handled flags, then reset the panel via XMidiSongReader_Rewind.
void XSpiritDrumSongReader_Rewind(u8* arg0, u32 arg1) {
    s32 i;
    s32 off = 0;
    for (i = 0; i < (s32)MidiFile_GetTrackCount((u8*)*(void**)arg0); i++, off += 0x20) {
        if (*(s32*)(*(u8**)(arg0 + 0x8) + i * 4) != 0) {
            u32 k = 4;
            u32 j;
            for (j = 0; j < 4; j++) {
                if (fn_80221288(*(const char**)(*(u8**)(arg0 + 0x8) + i * 4), lbl_80389188[j], StrLength(lbl_80389188[j])) == 0) {
                    k = j;
                    break;
                }
            }
            if ((s32)k < 4) {
                const u8* s = *(const u8**)(*(u8**)(arg0 + 0x8) + i * 4);
                s32 col = (s8)s[3] - 0x61;
                if ((u32)((s8)s[2] - 0x30) == arg1) {
                    *(u8**)(arg0 + k * 0xC + col * 4 + 0x20) = *(u8**)(arg0 + 0x4) + off;
                } else {
                    fn_8021FF94(*(u8**)(arg0 + 0x4) + off, (void*)MidiEvent_RejectAll);
                }
            }
        }
    }
    fn_8021FF9C(*(void**)(arg0 + 0x50), arg0 + 0x406C);
    for (i = 0; (u32)i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u8* v = arg0 + 0x5C;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC, v += 0x1004) {
            fn_8021FF9C(*(void**)(slot + 0x20), v);
        }
    }
    fn_8021FF94(*(void**)(arg0 + 0x50), *(void**)(arg0 + 0x58));
    for (i = 0; i < 3; i++) {
        u8* slot = arg0 + i * 4;
        u32 j;
        for (j = 0; j < 4; j++, slot += 0xC) {
            if (i == 0) fn_8021FF94(*(void**)(slot + 0x20), *(void**)(arg0 + 0x54));
            else        fn_8021FF94(*(void**)(slot + 0x20), (void*)MidiEvent_RejectAll);
        }
    }
    XMidiSongReader_Rewind(arg0);
    *(s32*)(arg0 + 0x5070) = 0;
}
}

#include "game/fp_convert.h"

extern "C" {
u8*   MidiEventList_Init(u8* p);                                            // 0x8021F32C

void  XSpiritDrumSongReader_BindTracks(u8* p, u8* buf, u32 arg);                          // 0x80220188

extern u8 gXSpiritDrumSongReaderVtable[];            // 0x80389198 (vtable)

u8* XMidiSongReader_Construct(u8* arg0, u8* arg1, f32 farg0);  // 0x8021F474
}

extern "C" {
// 0x8021FFA4
// Full player constructor: base constructor (XMidiSongReader_Construct, forwarding arg1/farg0), then
// initialises the 4 event buffers at +0x5C (stride 0x1004) plus one at +0x406C, and for each
// track after the first whose flag from XSpiritDrumSongReader_BindTracks is 0 runs fn_8021FF9C.
u8* XSpiritDrumSongReader_Construct(u8* arg0, u8* arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0) {
    u8 flags[0x64];
    XMidiSongReader_Construct(arg0, arg1, farg0);
    *(s32*)(arg0 + 0x54) = arg4;
    u8* buf = arg0 + 0x5C;
    *(u8**)(arg0 + 0x1C) = gXSpiritDrumSongReaderVtable;
    u8* bufEnd = arg0 + 0x406C;
    *(s32*)(arg0 + 0x58) = arg3;
    do {
        MidiEventList_Init(buf);
        buf += 0x1004;
    } while (buf < bufEnd);
    MidiEventList_Init(bufEnd);
    *(s32*)(arg0 + 0x5070) = 0;
    fn_802209CC(flags, 0, 0x64);
    XSpiritDrumSongReader_BindTracks(arg0, flags, arg2);
    s32 i = 1;
    s32 off = 0x20;
    while (i < (s32)MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0))) {
        if (flags[i] == 0) {
            fn_8021FF9C(*(u8**)(arg0 + 0x4) + off, arg0 + 0x406C);
        }
        off += 0x20;
        i++;
    }
    return arg0;
}
}

#include "game/node_ref.h"
#include "engine/rend.h"  // gRendMem (C++ linkage, defined in rend_init.cpp)

typedef s32 (*SeqEventFn)(u8* ev);

extern "C" {
void* MemCopy(void* dst, const void* src, u32 n);

void  MidiEventList_Append(void* p, u8* ev);                                  // 0x8021F338

u32   MidiFile_GetDivision(u8* seqData);                                      // 0x8021F454

u8*   MidiFile_GetChunk(u8* seqData, s32 track);                           // 0x8021F464

void  fn_8021FA50(u8* p);                                           // 0x8021FA50

s32   MidiEvent_IsTrackName(u8* p);                                           // 0x8021FA80

s32   MidiEvent_IsTempo(u8* p);                                           // 0x8021FAD4

void* MidiTrack_Init(u8* p, u8* seqData, s32 idx, void* cb, s32 arg);   // 0x8021FEFC

void* fn_8032F028(void* mem, void* ctor, s32 a, s32 size, s32 count); // 0x8032F028

extern u8 gXMidiSongReaderVtable[];            // 0x80389160 (vtable)

extern const char* lbl_805FA0C0;     // 0x805FA0C0 (name string pointer, SDA)

u8*  MidiTrack_Construct(u8* p, u8* seqData, s32 track, void* cb, void* user);

s32  MidiEvent_GetDataLength(u8* p, u8* ev);

s32    fn_80338A2C(const char* a, const char* b, u32 n);          // 0x80338A2C (strncmp)

void  SegmentPath_Build(u8* p, u8* item);                             // 0x8010B2D8

u32 Token_IsMoving(u8* a3);                                    // 0x80076B9C

extern f32 lbl_805FD670;                              // 0x805FD670 (float)

void SoundVoiceHandle_Release(s32 handle);

u32 XMidiSongReader_GetDivision(u8* p);                     // 0x8021F7C0

void XMidiSongReader_SetLeadIn(u8* p, f32 v);             // 0x8021F94C

extern f32 lbl_805FD674;   // 0x805FD674

extern f32 lbl_80347230[]; // 0x80347230

extern f32 lbl_80347240[]; // 0x80347240

u8*   XSpiritDrumSongReader_GetRowEvents(u8* list, s32 idx);                           // leaf file declares u32 return; asm returns a pointer

void  SpiritDrums_OpenStrikeSlot(u8* mgr, s32 idx, u8* item);                  // 0x80076584

extern f32  lbl_80347280[];        // float table indexed by Experiment_GetGrade
}

extern f32 lbl_805FEC50;

extern "C" {
u32 XMidiSongReader_GetTicksPerSecond(u8* arg0);  // 0x8021F7E8

u8* MidiTrack_FindFirstMetaEvent(u8* arg0, u32* arg1);  // 0x8021FDC8

void MidiTrack_Step(u8* arg0, u32* arg1);  // 0x8021FB30
}

extern "C" {
// 0x80075964
u8* SpiritDrums_FindFreeToken(u8* arg0, s32 arg1) {
    u8* base = arg0 + arg1 * 0x50;
    u8* p = base;
    s32 i;

    for (i = 0; i < *(s32*)(arg0 + arg1 * 4 + 0x570); i++) {
        if (Token_IsMoving(*(u8**)(p + 0x3E0)) == 0) {
            return *(u8**)(base + i * 4 + 0x3E0);
        }
        p += 4;
    }
    return NULL;
}

// 0x80075E8C
void fn_80075E8C(u8* obj) {
    u8* zone = *(u8**)(*(u8**)gWorldState + 0x1A4) + gZoneResourceSize;
    u8* entry = *(u8**)(zone + 0xA0);
    s32 i = 0;

    while (i < (s32)*(u8*)(zone + 0xA4)) {
        u32 id = *(u32*)(entry + 0x2C);
        switch (id) {
        case 0x68702C6Cu:
            SegmentPath_Build(obj + 0x224, entry);
            break;
        case 0xA255EB5Bu:
            SegmentPath_Build(obj + 0x230, entry);
            break;
        case 0x27D89125u:
            SegmentPath_Build(obj + 0x20C, entry);
            break;
        case 0xEDFD5612u:
            SegmentPath_Build(obj + 0x218, entry);
            break;
        }
        i += 1;
        *(s32*)(entry + 0x30) = *(s32*)(entry + 0x30) & ~1;
        entry += 0x4C;
    }
}

// 0x800765D0
// Advances the ring index of slot arg1 (stride 0x38) and, when its entry is clear, adds a
// table-driven value to the float at +0x6BC, clamped at lbl_805FD650.
void SpiritDrums_ExpireStrikeSlot(u8* arg0, s32 arg1) {
    u8* slot = arg0 + arg1 * 0x38;
    s32 idx = *(s32*)(slot + 0x604);
    u8 flag = *(u8*)(slot + idx * 8 + 0x5E4);
    *(s32*)(slot + 0x604) = (idx + 1) & 3;
    if (flag == 0) {
        s32 sel = Experiment_GetGrade(NULL);
        f32 v = *(f32*)(arg0 + 0x6BC) + lbl_80347280[sel];
        *(f32*)(arg0 + 0x6BC) = v;
        if (v < lbl_805FD650) {
            *(f32*)(arg0 + 0x6BC) = lbl_805FD650;
        }
    }
}

// 0x800771F8
// Returns 1 when the float at +0x10 is greater than the threshold constant.
s32 fn_800771F8(u8* p) {
    return *(f32*)(p + 0x10) > lbl_805FD670;
}
}

// 0x80077210
extern "C" void SpiritDrumsMidi_QueueNote(u8* a3, u8* a4) { MidiEventList_Append(a3 + 0x24, a4); }

extern "C" {
// 0x80077218
// Walks the four child slots, then sets the three layer offsets from lookup tables and resets the matrix state.
void fn_80077218(u8* arg0) {
    void* cur = arg0;
    for (s32 i = 0; i < 4; i++) {
        s32 k = Experiment_GetGrade(cur);
        u8* e = *(u8**)(arg0 + i * 4 + 0x14);
        cur = (*(void* (**)(void*, s32))(*(u8**)(e + 0x1C) + 0xC))(e, k);
    }
    s32 a = Experiment_GetGrade(cur);
    f32 f31v = gSpiritDrumsDifficultyTable[a];
    s32 b = Experiment_GetGrade((void*)(s64)a);
    f32 f30v = f31v + lbl_80347230[b];
    s32 c = Experiment_GetGrade((void*)(s64)b);
    f32 f31n = f31v + lbl_80347240[c];
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x14), f31v);
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x1C), f30v);
    XMidiSongReader_SetLeadIn(*(u8**)(arg0 + 0x20), f31n);
    memset(arg0 + 0x1028, 0xFF, 0x200);
    *(f32*)(arg0 + 0x8) = lbl_805FD670;
    *(f32*)(arg0 + 0x0) = lbl_805FD670;
    SoundVoiceHandle_Release(*(s32*)(arg0 + 0x12E4));
    SoundVoiceHandle_Release(*(s32*)(arg0 + 0x12E8));
    *(s32*)(arg0 + 0x12E4) = -1;
    *(s32*)(arg0 + 0x12E8) = -1;
    f32 v4 = (f32)XMidiSongReader_GetTicksPerSecond(*(u8**)(arg0 + 0x14));
    *(f32*)(arg0 + 0x4) = v4;
    *(f32*)(arg0 + 0xC) = v4;
    f32 d = (f32)XMidiSongReader_GetDivision(*(u8**)(arg0 + 0x14));
    *(f32*)(arg0 + 0xC) = *(f32*)(arg0 + 0xC) * (lbl_805FD674 / d);
}

// 0x80077948
// For each of the 4 groups under p+0x1C, pushes every entry through SpiritDrums_OpenStrikeSlot when the manager is ready.
void SpiritDrumsMidi_OpenStrikeSlots(u8* p) {
    u8* mgr = fn_8006FBDC();
    if (mgr == NULL || fn_8006FBFC(mgr) != 1) {
        return;
    }
    for (u32 i = 0; i < 4U; i++) {
        u8* list = XSpiritDrumSongReader_GetRowEvents(*(u8**)(p + 0x1C), (s32)i);
        s32 n = *(s32*)(list + 0x1000);
        for (u32 j = 0; j < (u32)n; j++) {
            SpiritDrums_OpenStrikeSlot(mgr, (s32)i, MidiEventList_Get(list, (s32)j));
        }
    }
}

// 0x800779F4
// Same walk as SpiritDrumsMidi_OpenStrikeSlots over the group list at p+0x20, calling SpiritDrums_ExpireStrikeSlot per entry.
void SpiritDrumsMidi_ExpireStrikeSlots(u8* p) {
    u8* mgr = fn_8006FBDC();
    if (mgr == NULL || fn_8006FBFC(mgr) != 1) {
        return;
    }
    for (u32 i = 0; i < 4U; i++) {
        u8* list = XSpiritDrumSongReader_GetRowEvents(*(u8**)(p + 0x20), (s32)i);
        s32 n = *(s32*)(list + 0x1000);
        for (u32 j = 0; j < (u32)n; j++) {
            SpiritDrums_ExpireStrikeSlot(mgr, (s32)i);
        }
    }
}
}

// 0x8010B16C
extern "C" void fn_8010B16C(u8* a3) {
    f32 t0 = lbl_805FEC50;
    *(s32*)(a3 + 0x0) = 0;
    *(s32*)(a3 + 0x4) = 0;
    *(f32*)(a3 + 0x8) = t0;
}

extern "C" {
// 0x8021F474
// Constructor: sets up one track player per track of the sequence (arg1), decodes each
// track's name into +8/+0xC, scales the length by farg0 and finds the track named lbl_805FA0C0.
u8* XMidiSongReader_Construct(u8* arg0, u8* arg1, f32 farg0) {
    *(u8**)(arg0 + 0x1C) = gXMidiSongReaderVtable;
    *(u8**)(arg0 + 0x0) = arg1;
    *(s32*)(arg0 + 0x4) = 0;
    *(s32*)(arg0 + 0x8) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    u16 count = MidiFile_GetTrackCount(arg1);
    void* mem = MemAllocSmall((u32)(count << 5) + 0x10);
    *(void**)(arg0 + 0x4) = fn_8032F028(mem, (void*)fn_8021FA50, 0, 0x20, count);
    *(void**)(arg0 + 0x8) = MemAllocSmall((u32)(MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0)) << 2));
    *(void**)(arg0 + 0xC) = MemAllocSmall((u32)(MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0)) << 2));
    s32 i = 0;
    s32 off4 = 0;
    s32 off32 = 0;
    while (i < (s32)MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0))) {
        MidiTrack_Init(*(u8**)(arg0 + 0x4) + off32, *(u8**)(arg0 + 0x0), i, (void*)MidiEvent_RejectAll, 0);
        u8* name = MidiTrack_FindFirstMetaEvent(*(u8**)(arg0 + 0x4) + off32, (u32*)(*(u8**)(arg0 + 0xC) + off4));
        off32 += 0x20;
        i++;
        *(u8**)(*(u8**)(arg0 + 0x8) + off4) = name;
        off4 += 4;
    }
    *(u32*)(arg0 + 0x10) = FloatToU32(farg0 * (f32)MidiFile_GetDivision(*(u8**)(arg0 + 0x0)));
    s32 j = 0;
    s32 joff = 0;
    while (j < (s32)MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0))) {
        const char* name = *(const char**)(*(u8**)(arg0 + 0x8) + joff);
        if (name != 0 &&
            fn_80221288(name, lbl_805FA0C0, StrLength(lbl_805FA0C0)) == 0) {
            *(s32*)(arg0 + 0x18) = j;
            break;
        }
        joff += 4;
        j++;
    }
    return arg0;
}

// 0x8021F7E8
// Computes the song tempo-based rate: runs track 0 until the first tempo meta event
// (default 0x7A120 us per beat) and returns ticks * 1000000 / tempo.
u32 XMidiSongReader_GetTicksPerSecond(u8* arg0) {
    s32 ticks = 1;
    u32 tempo = 0x7A120;
    u8 seq[0x20];
    u16 div = MidiFile_GetDivision(*(u8**)arg0);
    u8* buf = (u8*)MemAllocCounted(0x1004);
    if (buf != 0) {
        buf = MidiEventList_Init(buf);
    }
    MidiTrack_Construct(seq, *(u8**)arg0, 0, (void*)MidiEvent_IsTempo, buf);
    MidiTrack_Step(seq, (u32*)&ticks);
    if (*(u32*)(buf + 0x1000) == 1) {
        MemCopy(&tempo, MidiEventList_Get(buf, 0) + 2, 4);
        tempo &= 0xFFFFFF;
    }
    operator_delete(buf);
    return (u32)(div * 1000000) / tempo;
}

// 0x8021FB30
// Steps one track by *arg1 ticks: reads delta/event pairs (variable-length deltas), calls the
// event callback (+0x14) for each due event, handles end-of-track (FF 2F) and the Bx 16 marker.
void MidiTrack_Step(u8* arg0, u32* arg1) {
    u32 total = *(u32*)(arg0 + 0x10) + *arg1;
    u32 remain = total;
    s32 extra = 0;
    s32 marker = 0;
    u32 delta = 0;
    u8 b;
    u8* pos = *(u8**)(arg0 + 0x8);
    while ((b = *pos) & 0x80) {
        pos += 1;
        delta = (delta | (b & 0x7F)) << 7;
    }
    u8* ev = pos + 1;
    delta |= b & 0x7F;
    u8* next = ev + MidiEvent_GetDataLength(arg0, ev);
    while (remain > delta) {
        if (ev[0] == 0xFF && ev[1] == 0x2F) {
            *arg1 = 0;
            *(u32*)(arg0 + 0x10) = 0;
            *(u8*)(arg0 + 0x1C) = 1;
            return;
        }
        *(u8**)(arg0 + 0x8) = next;
        remain -= delta;
        if ((ev[0] >> 4) == 0xB && ev[1] == 0x16 && marker == 0) {
            extra = remain - 1;
            marker = 1;
            remain = 1;
        }
        if ((*(SeqEventFn*)(arg0 + 0x14))(ev) != 0) {
            MidiEventList_Append(*(void**)(arg0 + 0x18), ev);
        }
        pos = *(u8**)(arg0 + 0x8);
        delta = 0;
        while ((b = *pos) & 0x80) {
            pos += 1;
            delta = (delta | (b & 0x7F)) << 7;
        }
        ev = pos + 1;
        delta |= b & 0x7F;
        next = ev + MidiEvent_GetDataLength(arg0, ev);
    }
    u32 left = total - (remain + extra);
    u32 cur = *(u32*)(arg0 + 0x10);
    u32 consumed;
    if (left > cur) {
        consumed = left - cur;
        *(u32*)(arg0 + 0x10) = 0;
    } else {
        consumed = 0;
        *(u32*)(arg0 + 0x10) = cur - left;
    }
    s32 rest = *arg1 - consumed;
    *arg1 = rest;
    if (marker == 0) {
        *(u32*)(arg0 + 0x10) = *(u32*)(arg0 + 0x10) + rest;
        *arg1 = 0;
    }
}

// 0x8021FDC8
// Finds the first meta event of the track (via a temporary reader) and returns a pointer past
// its VLQ length, storing the length in *arg1; returns NULL with *arg1 = 0 if there is none.
u8* MidiTrack_FindFirstMetaEvent(u8* arg0, u32* arg1) {
    s32 ticks;
    u8 seq[0x20];
    u8* buf = (u8*)MemAllocCounted(0x1004);
    if (buf != 0) {
        buf = MidiEventList_Init(buf);
    }
    s32 track = *(s32*)(arg0 + 0xC);
    u8* data = *(u8**)(arg0 + 0x0);
    *(u8**)(seq + 0x0) = data;
    *(s32*)(seq + 0x4) = 0;
    *(s32*)(seq + 0x8) = 0;
    *(s32*)(seq + 0xC) = track;
    *(s32*)(seq + 0x10) = 0;
    *(void**)(seq + 0x14) = (void*)MidiEvent_IsTrackName;
    *(u8**)(seq + 0x18) = buf;
    *(u8*)(seq + 0x1C) = 0;
    u8* tr = MidiFile_GetChunk(data, track);
    *(u8**)(seq + 0x4) = tr;
    *(u8**)(seq + 0x8) = tr + 8;
    *(s32*)(seq + 0x10) = 0;
    *(void**)(seq + 0x14) = (void*)MidiEvent_IsTrackName;
    *(u8**)(seq + 0x18) = buf;
    *(s32*)(seq + 0xC) = track;
    ticks = 1;
    MidiTrack_Step(seq, (u32*)&ticks);
    if (*(u32*)(buf + 0x1000) == 1) {
        u8* p = MidiEventList_Get(buf, 0) + 2;
        u8 b;
        *arg1 = 0;
        while ((b = *p) & 0x80) {
            p += 1;
            *arg1 = (*arg1 | (b & 0x7F)) << 7;
        }
        *arg1 = *arg1 | (b & 0x7F);
        operator_delete(buf);
        return p + 1;
    }
    *arg1 = 0;
    operator_delete(buf);
    return 0;
}

// 0x80221288
// Tail call to the MSL strncmp (fn_80338A2C).
s32 fn_80221288(const char* a, const char* b, u32 n) {
    return fn_80338A2C(a, b, n);
}
}

extern "C" {
extern f32 lbl_803C68E0[];  // 0x803C68E0

extern Vec3 lbl_803E6A78;                 // 0x803E6A78

extern f32 lbl_805FEC68;                  // 0x805FEC68 (float constant)
}

extern "C" {
// 0x80077B30
void fn_80077B30(void) {
    lbl_803C68E0[0] = lbl_805FD670;
    lbl_803C68E0[1] = lbl_805FD674;
    lbl_803C68E0[2] = lbl_805FD670;
}

// 0x8010B48C
void fn_8010B48C(void) {
    lbl_803E6A78.x = lbl_805FEC50;
    lbl_803E6A78.y = lbl_805FEC68;
    lbl_803E6A78.z = lbl_805FEC50;
}
}
