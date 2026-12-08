// Small functions batch 342: id pool table, sound load, script dispatch, lab text lookups, test-failed report.
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"

typedef void (*VFn)(void* self, ...);

extern "C" {

int    SysSprintf(char* buf, const char* fmt, ...);

void   fn_80333B34(char* dst, char* src);                      // 0x80333B34
void*  UTF8ToUCS2String(const char* path, const char* mode);        // 0x80333D50
void   fclose(void* obj);                                 // 0x80333B60

extern u8  gInput[];

extern const char lbl_805F9178[];

extern const char gStrEndTest[];

extern const char gStrNotFoundUpper[];

// 0x80128318
// Calls the object's vtable slot 0x40 and returns 1.
s32 fn_80128318(void* ent, s32 zone, s32 arg) {
    (*(VFn*)(*(u8**)ent + 0x40))(ent);
    return 1;
}

// 0x80142FBC
// Reports the failed test: formats the message buffer at gInput+0x204 and reopens the report handle.
void TestFailed(void) {
    char buf[0x100];
    const char* s = gStrEndTest;
    const char* p1;
    const char* p2;

    if (*(void**)gInput != NULL) {
        fclose(*(void**)gInput);
        *(void**)gInput = NULL;
        strcpy(buf, (const char*)(gInput + 0x204));
        p1 = s + 0xC;
        if (*(u8*)(gInput + 0x4) != 0) {
            p1 = (const char*)(gInput + 0x4);
        }
        p2 = s + 0x34;
        if (*(u8*)(gInput + 0x104) != 0) {
            p2 = (const char*)(gInput + 0x104);
        }
        SysSprintf((char*)(gInput + 0x204), s + 0x20, (char*)(gInput + 0x458), p1, p2, gInput);
        fn_80333B34(buf, (char*)(gInput + 0x204));
        *(void**)gInput = UTF8ToUCS2String((const char*)(gInput + 0x204), lbl_805F9178);
    }
}

}  // extern "C"
