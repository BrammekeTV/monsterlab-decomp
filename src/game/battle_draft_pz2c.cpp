// Functions of src/game/draft_pz2c.cpp that cannot share a file with the rest of battle.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Small functions from the 0x8020xxxx-0x8021xxxx batch (pz2c): audio volume, file open helper,
// string/table helpers, sequence/record setup helpers.
#include "types.h"

// Globals (C++ linkage, as defined in the C++ leaf and game files).
extern u8 lbl_805F98C0;               // 0x805F98C0 (byte flag)
extern const char lbl_805F98FC[];     // 0x805F98FC (file mode string)
extern u8 gDiscAttentionCallback[];             // 0x805FB470 (function-pointer slot, called with 0)
extern s32 lbl_805FBAA8;              // 0x805FBAA8
extern s32 lbl_805FBAAC;              // 0x805FBAAC
extern const char lbl_80386E80[];     // 0x80386E80 (string appended to the buffer)
extern u16 gWiiDriverRingCounter;              // 0x805F9918 (ring counter)
extern u8 gWiiDriverPacketRing[];             // 0x80536280 (ring buffer, 129 slots of 0x400 bytes)
extern u8 gWiiDriverRingSync[];             // 0x80556A80 (sync object)
extern u16 gWiiDriverPacketCount;              // 0x805FBB44 (counter)
extern u8 gAudio[];                   // audio manager object
extern u8 gSoundVoiceRecords[];             // 0x80559D78 (0x28-byte audio voice records)
extern f32 lbl_806004F0;              // 0x806004F0 (lower volume bound)
extern f32 lbl_806004F4;              // 0x806004F4 (upper volume bound)
extern s32 kLimbParentSlots[];            // 0x80349620 (s32 table)
extern u8 gXPresetActionSelectionCallbackVtable[];             // 0x80388EE8 (vtable)
extern const char lbl_80388EC8[];     // 0x80388EC8 (string copied into the object)

extern "C" {

// Callee prototypes (C linkage).
s32  FileStream_Open(u8* file, const char* name, const char* mode);  // 0x80146808
s32  FileStream_Read(u8* p, void* a, s32 c);                         // 0x80146930 (src/engine/small_8014c.cpp)
void FileStream_Close(u8* p);                                         // 0x801469FC (src/engine/small_8014c.cpp)
void MIXSetFader(s32 handle, s32 code);                          // 0x80262384 (args from asm, return ignored)
s32  fn_80266944(u8* path, s32* out);                            // 0x80266944 (return used as status)
s32  NANDGetHomeDir(u8* buf);                                       // 0x80267B14
char* strcat(char* d, const char* s);
void* memcpy(void* d, const void* s, u32 n);
char* StrCopy(char* dst, const char* src);                       // 0x8022127C
void OSLockMutex(u8* p);                                         // 0x8023A5B0
void OSUnlockMutex(u8* p);                                         // 0x8023A68C
u8*  SelectionCallback_Init(u8* arg0, s32 arg1);                            // 0x8020F3D4
void MidiTrack_Rewind(u8* p);                                         // 0x8021FF78 (src/leaf)
u32  MidiFile_GetTrackCount(u8* p);                                         // 0x8021F448 (src/leaf)
u32  MidiFile_GetDivision(u8* p);                                         // 0x8021F454 (src/leaf)
void SoundVoice_SetVolume(u8* audio, s32 id, f32 v);                      // 0x8020001C (tail call target, return type assumed void)











// 0x8021F8D8
// Calls MidiTrack_Rewind on each 0x20-byte entry (base +0x4) for the count reported by MidiFile_GetTrackCount
// of the object at +0, then clears +0x14. The second argument is not read.
void XMidiSongReader_Rewind(u8* arg0) {
    s32 i = 0;
    s32 off = 0;

    while (i < (s32)MidiFile_GetTrackCount(*(u8**)arg0)) {
        MidiTrack_Rewind(*(u8**)(arg0 + 0x4) + off);
        off += 0x20;
        i += 1;
    }
    *(s32*)(arg0 + 0x14) = 0;
}


}  // extern "C"
