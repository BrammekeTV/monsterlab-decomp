// Small functions batch 342: id pool table, sound load, script dispatch, lab text lookups, test-failed report.
#include <string.h>
#include "types.h"
#include "revolution.h"
#include "game/part.h"

extern "C++" u8* gWorldState;
extern "C++" s32 gZoneResourceSize;

typedef void (*VFn)(void* self, ...);

extern "C" {

int    SysSprintf(char* buf, const char* fmt, ...);

void   fn_80333B34(char* dst, char* src);                      // 0x80333B34
void*  UTF8ToUCS2String(const char* path, const char* mode);        // 0x80333D50
void   fclose(void* obj);                                 // 0x80333B60
s32    Script_CheckPointerArgs(u32 sig, s32 func, u32* args);              // 0x8010F880
BOOL   ScriptDispatch(s32 func, u32 sig, u32* args, u32* result);
void   ScreenText_Flush(void);                                      // 0x8012189C
u8*    GetGlobalSettings(void);                                // 0x801D2BF8

extern u8  gScriptCtx[];

extern u8  gInput[];

extern const char lbl_805F9178[];

extern const char gStrEndTest[];

extern const char gStrNotFoundUpper[];

// 0x8010F7F8
// Dispatches script function func with signature sig when flag is set and the signature check passes.
u32 Script_DispatchChecked(s32 func, u32 sig, u32* args, s32 flag) {
    u32 result = 0;

    if (flag == 0) {
        return 0;
    }
    if (Script_CheckPointerArgs(sig, func, args + 1) != 0) {
        ScriptDispatch(func, sig, args, &result);
    }
    return result;
}

// 0x801214E0
// Tail-calls ScreenText_Flush.
void fn_801214E0(void) {
    ScreenText_Flush();
}

// 0x80128318
// Calls the object's vtable slot 0x40 and returns 1.
s32 fn_80128318(void* ent, s32 zone, s32 arg) {
    (*(VFn*)(*(u8**)ent + 0x40))(ent);
    return 1;
}

// 0x80133D74
// Returns 1 when arg1's record (+0x18) is the current zone's record or is found in the zone's 0x54-byte list.
s32 Zone_HasRecord(u8* arg0, u8* arg1) {
    s32 found = 0;
    u8* zone = *(u8**)(arg0 + 0xE0);
    u8* t = *(u8**)(*(u8**)(gScriptCtx + 0x8) + 0x2C0);

    if (t != NULL) {
        u8* ent = *(u8**)(t + 0x4);
        u32 zi = *(u16*)(ent + 0x30);
        zone = *(u8**)(gWorldState + 0x1A4) + zi * gZoneResourceSize;
    }
    if (zone != NULL && *(s32*)(zone + 0x18) == *(s32*)(arg1 + 0x18)) {
        found = 1;
    } else if (zone != NULL) {
        s32 i = 0;
        s32 off = 0;
        while (i < *(s32*)((u8*)GetGlobalSettings() + 0x34)) {
            s32 list = *(s32*)(zone + 0x114);
            if (*(s32*)(arg1 + 0x18) == *(s32*)(list + off) && (*(u32*)(list + off + 0x4) & 1) != 0) {
                found = 1;
                break;
            }
            off += 0x54;
            i += 1;
        }
    }
    return found;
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
