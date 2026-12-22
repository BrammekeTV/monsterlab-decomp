// Functions of src/game/draft_8021.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// MIDI-style sequence player in 0x8021Fxxx (sequence table, delta-time stepping, event skipping).
#include "types.h"
#include "game/fp_convert.h"

typedef s32 (*SeqEventFn)(u8* ev);

extern "C" {
void* MemAllocSmall(u32 size);                                       // 0x801D41CC
void  MemFreeSmall(void* p);                                         // 0x801D4340
u32   StrLength(const char* s);                                      // 0x80221284
void* MemCopy(void* dst, const void* src, u32 n);
void* MemAllocCounted(s32 n);                                            // 0x801D40E0
void  operator_delete(void* p);                                      // 0x801D426C
u8*   MidiEventList_Init(u8* p);                                            // 0x8021F32C
void  MidiEventList_Append(void* p, u8* ev);                                  // 0x8021F338
u8*   MidiEventList_Get(u8* p, s32 idx);                                   // 0x8021F350
u32   MidiFile_GetTrackCount(u8* seqData);                                      // 0x8021F448
u32   MidiFile_GetDivision(u8* seqData);                                      // 0x8021F454
u8*   MidiFile_GetChunk(u8* seqData, s32 track);                           // 0x8021F464
void  fn_8021FA50(u8* p);                                           // 0x8021FA50
s32   MidiEvent_IsTrackName(u8* p);                                           // 0x8021FA80
s32   MidiEvent_IsTempo(u8* p);                                           // 0x8021FAD4
s32  MidiEvent_RejectAll(void);                                             // 0x8021FB28
void* MidiTrack_Init(u8* p, u8* seqData, s32 idx, void* cb, s32 arg);   // 0x8021FEFC
void  SetObj_18_8021FF9C(u8* p, u8* q);                                     // 0x8021FF9C
void* fn_8032F028(void* mem, void* ctor, s32 a, s32 size, s32 count); // 0x8032F028
s32   fn_80221288(const char* a, const char* b, u32 n);              // 0x80221288
void* Thunk_memset(void* dst, s32 val, u32 n);                        // 0x802209CC
void  XSpiritDrumSongReader_BindTracks(u8* p, u8* buf, u32 arg);                          // 0x80220188

extern u8 gXMidiSongReaderVtable[];            // 0x80389160 (vtable)
extern u8 gXSpiritDrumSongReaderVtable[];            // 0x80389198 (vtable)
extern const char* lbl_805FA0C0;     // 0x805FA0C0 (name string pointer, SDA)

u8*  MidiTrack_Construct(u8* p, u8* seqData, s32 track, void* cb, void* user);
void MidiTrack_Step(u8* p, u32* ticks);
s32  MidiEvent_GetDataLength(u8* p, u8* ev);
u8*  MidiTrack_FindFirstMetaEvent(u8* p, u32* outLen);




// 0x8021F6D8
// Advances playback by *arg1 ticks: while still inside the lead-in (+0x14 < +0x10) just
// accumulates; otherwise steps the main track (+0x18), then all other tracks by the ticks
// that were actually consumed. Returns 0 if the main track did not consume them all.
s32 XMidiSongReader_Advance(u8* arg0, u32* arg1) {
    u32 lead = *(u32*)(arg0 + 0x14);
    u32 limit = *(u32*)(arg0 + 0x10);
    s32 ret = 1;
    if (lead < limit) {
        u32 t = lead + *arg1;
        *(u32*)(arg0 + 0x14) = t;
        if (t < limit) {
            return 1;
        }
        *arg1 = t - limit;
    }
    s32 requested = *arg1;
    MidiTrack_Step(*(u8**)(arg0 + 0x4) + (*(s32*)(arg0 + 0x18) << 5), arg1);
    if (*arg1 != 0) {
        requested -= *arg1;
        ret = 0;
    }
    u32 i = 0;
    s32 off = 0;
    while (i < MidiFile_GetTrackCount(*(u8**)(arg0 + 0x0))) {
        if (i != *(u32*)(arg0 + 0x18)) {
            u32 ticks = requested;
            MidiTrack_Step(*(u8**)(arg0 + 0x4) + off, &ticks);
        }
        off += 0x20;
        i++;
    }
    return ret;
}







}  // extern "C"
