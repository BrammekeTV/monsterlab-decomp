// Small functions in 0x8013xxxx-0x8014xxxx: hit-test toggles, the register-table and
// callback-table helpers, the 0x80146xxx stream reader and the GX write-gather command writers.
#include <string.h>
#include "types.h"
#include "revolution.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void  operator_delete(void* p);                                  // 0x801D426C

s32   fn_80333424(const char* s, void* file);                    // 0x80333424
void  fclose(void* obj);                                    // 0x80333B60
u8*   DvdStream_GetWindow(u8* p, u8* src, s32* count);                   // 0x80146C44

extern char  lbl_80375E5C[];                                     // 0x80375E5C (format string)

// 0x8014328C
// Destructor: releases the handle at *p, frees p when del > 0, returns p.
void* LogFile_Delete(u8* p, s32 del) {
    if (p != NULL) {
        if (*(u8**)p != NULL) {
            fn_80333424(lbl_80375E5C, *(u8**)p);
            fclose(*(void**)p);
        }
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80146E44
// Copies count bytes from the stream at p+0x40 into dst; returns the bytes copied.
s32 DvdStream_Read(u8* p, u8* dst, s32 count) {
    s32 total = 0;
    s32 n;
    u8* src;

    while (count != 0) {
        n = count;
        src = DvdStream_GetWindow(p, *(u8**)(p + 0x40), &n);
        if (n == 0) {
            break;
        }
        memcpy(dst, src, (u32)n);
        dst += n;
        *(u8**)(p + 0x40) = *(u8**)(p + 0x40) + n;
        count -= n;
        total += n;
    }
    return total;
}

}  // extern "C"
