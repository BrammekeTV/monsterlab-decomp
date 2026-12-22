// Mixed small game functions (bounce step, volume fade, ring-buffer queue entries, GX list draw, ...).
#include <math.h>
#include "types.h"
#include "engine/rend.h"
#include "revolution.h"
extern "C" {
#include "game/script_callbacks.h"
}

void*  UIRfFont_Init(void* p, const char* name);                                      // 0x801970D4

extern "C" {

u32    StringHash(const char* s);                                   // 0x801EB704

void   UILogDebugf(const char* fmt, ...);                           // 0x8018D2B8 (debug log)
void*  UIEngineAlloc(s32 size, const char* file, void* tag, s32 line);   // 0x8018D428 (alloc)
void   UIFree(void* p);                                        // 0x8018D4CC (free)
u8*    UIReapFont_Create(void* obj, const char* name, void* tag);         // 0x80196E98

extern const char lbl_803820A8[];   // 0x803820A8 (file name string, then log formats)

extern s32 lbl_805F9398;            // 0x805F9398
extern s32 lbl_805F939C;            // 0x805F939C

}

typedef s32 (*VirtS32Fn)(void* self);

extern "C" {

// 0x80196D0C
// Creates a typed object (kind 0: 0xC bytes, kind 1: 0x128 bytes) via the allocator and its
// constructor, then calls its virtual slot 0x18 (init); on failure logs and frees (or falls back
// to the object at arg0+4 for kind 0). Returns the object, NULL on failure.
u8* UIFont_Create(u8* arg0, const char* name, s32 kind) {
    u8* obj = NULL;
    if (kind == 1) {
        u8* mem = (u8*)UIEngineAlloc(0x128, lbl_803820A8, &lbl_805F9398, 0x87);
        obj = mem;
        if (mem != NULL) {
            obj = (u8*)UIRfFont_Init(mem, name);   // the asm also passes &lbl_805F939C in r5, which nothing reads
            *(s32*)(obj + 0x4) = 1;
        }
    } else if (kind == 0) {
        u8* mem = (u8*)UIEngineAlloc(0xC, lbl_803820A8, &lbl_805F9398, 0x73);
        obj = mem;
        if (mem != NULL) {
            obj = UIReapFont_Create(mem, name, &lbl_805F939C);
            *(s32*)(obj + 0x4) = 0;
        }
        if ((*(VirtS32Fn*)(*(u8**)obj + 0x18))(obj) == 0) {
            UILogDebugf(lbl_803820A8 + 0x48, name);
            if (*(u8**)(arg0 + 0x4) != NULL) {
                UILogDebugf(lbl_803820A8 + 0x68, name);
                obj = *(u8**)(arg0 + 0x4);
            }
        }
    }
    if (obj != NULL && (*(VirtS32Fn*)(*(u8**)obj + 0x18))(obj) == 0) {
        UIFree(obj);
        return NULL;
    }
    StringHash(name);
    return obj;
}

}  // extern "C"
