// Small functions from the 0x8020xxxx-0x8021xxxx batch (pz2c): audio volume, file open helper,
// string/table helpers, sequence/record setup helpers.
#include "types.h"

extern const char lbl_805F98FC[];     // 0x805F98FC (file mode string)
extern u8 gDiscAttentionCallback[];             // 0x805FB470 (function-pointer slot, called with 0)

extern const char lbl_80386E80[];     // 0x80386E80 (string appended to the buffer)

extern "C" {

// Callee prototypes (C linkage).
s32  FileStream_Open(u8* file, const char* name, const char* mode);  // 0x80146808
s32  FileStream_Read(u8* p, void* a, s32 c);                         // 0x80146930 (src/engine/small_8014c.cpp)
void FileStream_Close(u8* p);                                         // 0x801469FC (src/engine/small_8014c.cpp)

s32  fn_80266944(u8* path, s32* out);                            // 0x80266944 (return used as status)
s32  NANDGetHomeDir(u8* buf);                                       // 0x80267B14
char* strcat(char* d, const char* s);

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
s32 SaveManager_CheckBannerFile(void) {
    u32 buf[16] = {0};
    s32 sp8;

    if (NANDGetHomeDir((u8*)buf) != 0) {
        return 0;
    }
    strcat((char*)buf, lbl_80386E80);
    return fn_80266944((u8*)buf, &sp8) == 0;
}

}  // extern "C"
