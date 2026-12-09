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
u8*    fn_80196E98(void* obj, const char* name, void* tag);         // 0x80196E98

void   Movie_Shutdown(void);                                           // 0x801F31A8
void   fn_801F5E48(void* a, s32 b);                                 // 0x801F5E48
void   fn_801F5E4C(void* a, s32 b);                                 // 0x801F5E4C

extern const char lbl_803820A8[];   // 0x803820A8 (file name string, then log formats)

extern u8 lbl_804DD180[];           // 0x804DD180

extern s32 lbl_805F9398;            // 0x805F9398
extern s32 lbl_805F939C;            // 0x805F939C

extern void* lbl_805FB964;          // 0x805FB964
extern s32 lbl_805FB970;            // 0x805FB970
extern s32 lbl_805FB974;            // 0x805FB974
extern f32 lbl_805FB99C;            // 0x805FB99C
extern f32 lbl_805FB9A0;            // 0x805FB9A0
extern s32 lbl_805FB9A8;            // 0x805FB9A8
extern s32 lbl_805FB9EC;            // 0x805FB9EC

extern s32 lbl_805FBB64;            // 0x805FBB64
extern s32 lbl_805FBB68;            // 0x805FBB68
}

typedef s32 (*VirtS32Fn)(void* self);

extern "C" {

// 0x80196D0C
// Creates a typed object (kind 0: 0xC bytes, kind 1: 0x128 bytes) via the allocator and its
// constructor, then calls its virtual slot 0x18 (init); on failure logs and frees (or falls back
// to the object at arg0+4 for kind 0). Returns the object, NULL on failure.
u8* fn_80196D0C(u8* arg0, const char* name, s32 kind) {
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
            obj = fn_80196E98(mem, name, &lbl_805F939C);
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

// 0x801F33C8
// Per-frame update of the list/overlay object lbl_805FB964: runs its virtual slot 0x10 and expires
// slots (3 per 0x1E0-byte record, flag byte set and time older than 10s) decrementing the counter
// at lbl_804DD180+0x3C0. Stores the two time arguments first; defers to Movie_Shutdown on the
// one-shot flags.
void fn_801F33C8(f32 a0, f32 a1) {
    if (lbl_805FB9A8 != 0) {
        Movie_Shutdown();
        lbl_805FB9A8 = 0;
        return;
    }
    lbl_805FB9A0 = a0;
    lbl_805FB99C = a1;
    if (lbl_805FB9EC != 0 && lbl_805FB964 != NULL && lbl_805FBB64 == 0 && lbl_805FBB68 == 0) {
        Movie_Shutdown();
        lbl_805FB9EC = 0;
        return;
    }
    if (lbl_805FB970 == 0) {
        return;
    }
    (*(void (**)(void*))(*(u8**)lbl_805FB964 + 0x10))(lbl_805FB964);
    if (lbl_805FB974 == 0) {
        return;
    }
    fn_801F5E4C(lbl_804DD180 + 0x3C4, 0);
    u8* rec = lbl_804DD180;
    for (s32 i = 0; i < 2; i++) {
        static const s32 kFlag[3] = {0x94, 0x134, 0x1D4};
        static const s32 kTime[3] = {0x9C, 0x13C, 0x1DC};
        for (s32 j = 0; j < 3; j++) {
            if (*(u8*)(rec + kFlag[j]) != 0 && a1 > 10.0f + *(f32*)(rec + kTime[j])) {
                *(u8*)(rec + kFlag[j]) = 0;
                s32 n = *(s32*)(lbl_804DD180 + 0x3C0) - 1;
                *(s32*)(lbl_804DD180 + 0x3C0) = n;
                if (n < 0) {
                    *(s32*)(lbl_804DD180 + 0x3C0) = 0;
                }
            }
        }
        rec += 0x1E0;
    }
    fn_801F5E48(lbl_804DD180 + 0x3C4, 0);
}

}  // extern "C"
