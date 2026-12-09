// Small functions from the 0x8020xxxx-0x8021xxxx batch (pz2c): audio volume, file open helper,
// string/table helpers, sequence/record setup helpers.
#include "types.h"

extern const char lbl_80386E80[];     // 0x80386E80 (string appended to the buffer)

extern "C" {

s32  fn_80266944(u8* path, s32* out);                            // 0x80266944 (return used as status)
s32  NANDGetHomeDir(u8* buf);                                       // 0x80267B14
char* strcat(char* d, const char* s);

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
