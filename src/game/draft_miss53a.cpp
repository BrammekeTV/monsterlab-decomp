// Helpers and small world/zone/record accessors (0x80007C54 .. 0x80083C80). Verified against the asm.
#include "types.h"

struct ScriptFunc { u32 type; void* fn; u32 hash; };   // 0xC bytes (as in script_dispatch.cpp)

extern ScriptFunc gScriptFuncs[];

extern "C" {
void* ObjAlloc(u32 size);

void NodePool_FreeItem(void* list, void* item);
s32 Skeleton_FindBoneByHash(u8* p, s32 key);
u8* fn_8018A3EC(u8* p);
void* fn_80070400(u8* obj);

void fn_801B7410(void* self, void* p4, void* p5, s32 p6, f32* pos);

extern u8* gProjectileSlots[16];      // per-slot record pointers
extern s32 gProjectileSlotInUse[16];      // per-slot "in use" flags

}

extern "C" {

// 0x801B5338
s32 fn_801B5338(u8* arg0, u8* arg1, u32 arg2, f32* arg3, u8 arg4) {
    // Slot 0x10 of the object's vtable, called on arg0 (result is the key's owner handle).
    if ((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0) == NULL) {
        return 0;
    }
    if (Skeleton_FindBoneByHash((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0), (s32)arg2) < 0) {
        return 0;
    }
    u8* obj = (u8*)ObjAlloc(0x2C);
    if (obj != NULL) {
        s32 idx = Skeleton_FindBoneByHash((*(u8* (**)(u8*))(*(u8**)arg0 + 0x10))(arg0), (s32)arg2);
        fn_801B7410(obj, arg0, arg1, idx, arg3);
        *(u8*)(obj + 0x1C) = arg4;
        return 1;
    }
    return 0;
}

// 0x801DB398
void fn_801DB398(u8* arg0, u32 arg1, u8* arg2) {
    u32 count = *(u32*)(arg0 + 0x4);
    u8* table = *(u8**)arg0;
    u8* hit = NULL;
    for (u32 i = 0; i < count; i++) {
        if (*(u32*)(table + i * 0x2C) == arg1) {
            hit = table + i * 0x2C;
            break;
        }
    }
    if (hit != NULL && *(u8**)(hit + 0x4) != NULL) {
        s32 script = *(s32*)(hit + 0x14);
        if (script != -1) {
            ScriptFunc* e = &gScriptFuncs[script];
            ((void (*)(u8*, u8*, ScriptFunc*))e->fn)(arg2, hit, e);
        }
        NodePool_FreeItem(*(u8**)(hit + 0x4), arg2);
    }
}

// 0x80007C54
u8* fn_80007C54(void) {
    for (s32 i = 0; i < 16; i++) {
        if (gProjectileSlotInUse[i] != 0) {
            if (gProjectileSlots[i] != NULL) {
                fn_8018A3EC(gProjectileSlots[i]);
            }
            return gProjectileSlots[i];
        }
    }
    return NULL;
}

// 0x8007A598
void fn_8007A598(u8* arg0) {
    *(f32*)(arg0 + 0x1C) = 80.0f;
    *(f32*)(arg0 + 0x20) = 80.0f;
    u8* tex = (u8*)fn_80070400(*(u8**)arg0);
    *(u8**)(arg0 + 0x4) = tex;
    f32 w = *(f32*)(arg0 + 0x1C);
    f32 h = *(f32*)(arg0 + 0x20);
    f32 halfW = 0.5f * w;
    f32 halfH = 0.5f * h;
    *(f32*)(arg0 + 0x28) = (f32)*(u16*)(tex + 0x4) / w;
    *(f32*)(arg0 + 0xC) = -halfW * 0.01f;
    *(f32*)(arg0 + 0x10) = -halfH * 0.01f;
    *(f32*)(arg0 + 0x14) = halfW * 0.01f;
    *(f32*)(arg0 + 0x18) = halfH * 0.01f;
    *(f32*)(arg0 + 0x24) = (f32)*(u16*)(tex + 0x6) / h;
}

// 0x8007CFAC
f32 fn_8007CFAC(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0x10);
}

// 0x8007CFD8
f32 fn_8007CFD8(u8* arg0) {
    return (f32)*(s32*)(arg0 + 0xC);
}

}  // extern "C"
