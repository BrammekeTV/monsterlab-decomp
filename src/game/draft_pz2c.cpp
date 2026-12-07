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
extern u16 lbl_805FBB44;              // 0x805FBB44 (counter)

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

void OSLockMutex(u8* p);                                         // 0x8023A5B0
void OSUnlockMutex(u8* p);                                         // 0x8023A68C

// 0x80203DE8
// Resets per-object counters from the state at arg1+0x9C; on state 1 also clears two globals.
// When the flag lbl_805F98C0 is set, flushes pending entries (MIXSetFader) and sets arg1+0xB4 to 3.
void fn_80203DE8(u8* arg0, u8* arg1) {
    s32 state;

    if (arg1 == NULL) return;
    state = *(s32*)(arg1 + 0x9C);
    if (state == 0) {
        *(u8*)(arg0 + 0x29) = 0;
        *(u8*)(arg0 + 0x28) = 0;
        *(u8*)(arg0 + 0x1D1) = 0;
        *(u8*)(arg0 + 0x1D0) = 0;
    } else if ((u32)state == 1) {
        lbl_805FBAAC = 0;
        lbl_805FBAA8 = 0;
    }
    if (lbl_805F98C0 != 0) {
        if (*(s32*)(arg1 + 0x8C) != 0) {
            MIXSetFader(*(s32*)(arg1 + 0x8C), -0x3C0);
        }
        if (*(s32*)(arg1 + 0x90) != 0) {
            MIXSetFader(*(s32*)(arg1 + 0x90), -0x3C0);
        }
        *(s32*)(arg1 + 0xB4) = 3;
    }
}

// 0x80204978
// Opens the named file in read-binary mode and, if that works, reads one item and closes it.
// Otherwise calls the function stored in gDiscAttentionCallback with 0 (when it is set).
void ReadFileOrReportDisc(const char* name) {
    u8 file[0x60];      // file handle block (size from the stack frame)
    s32 sp8;

    if (FileStream_Open(file, name, lbl_805F98FC) != 0) {
        FileStream_Read(file, &sp8, 1);
        FileStream_Close(file);
        return;
    }
    {
        void* cb = *(void**)gDiscAttentionCallback;
        if (cb != NULL) {
            ((void (*)(s32))cb)(0);
        }
    }
}

// 0x80206DA4
// Builds a 64-byte path buffer with NANDGetHomeDir, appends lbl_80386E80 and checks it with fn_80266944.
// Returns 1 when that check reports success (status 0), 0 otherwise.
s32 fn_80206DA4(void) {
    u32 buf[16] = {0};
    s32 sp8;

    if (NANDGetHomeDir((u8*)buf) != 0) {
        return 0;
    }
    strcat((char*)buf, lbl_80386E80);
    return fn_80266944((u8*)buf, &sp8) == 0;
}

// 0x80207A2C
// Advances the u16 counter gWiiDriverRingCounter, copies one 0x400-byte block from src into the
// 129-slot ring at gWiiDriverPacketRing (slot = new counter % 129), then bumps lbl_805FBB44 under the sync object.
// r3 is overwritten before use; only r4 (src) is an input.
void WiiDriver_OnPacketReceived(u32 unusedR3, const void* src) {
    u32 slot;

    gWiiDriverRingCounter = (u16)(gWiiDriverRingCounter + 1);
    slot = gWiiDriverRingCounter % 129;
    memcpy(gWiiDriverPacketRing + (slot << 10), src, 0x400);
    OSLockMutex(gWiiDriverRingSync);
    lbl_805FBB44 = (u16)(lbl_805FBB44 + 1);
    OSUnlockMutex(gWiiDriverRingSync);
}

}  // extern "C"
