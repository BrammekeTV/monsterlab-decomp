// Frame-effect dispatcher, skeleton/bone buffer copy, sphere-vs-triangle test, bone matrix
// builder and the per-pass draw hook runner.
#include "types.h"
#include <math.h>

extern "C" {

void Sg_DrawRecordedMesh(u8* a, s32 b, s32 c);                  // 0x801873C0

extern u8 gSgPassTypeFuncs[];     // 0x80348F38 (shader/object dispatch table)
extern u8 gSgDrawStats[];     // 0x804129E8 (counters)
extern u8 gSgDrawListPassEnabled;       // 0x805F9328 (draw enable byte)

extern u8* gSgCurrentObject;      // 0x805FB610 (object being drawn)
}

typedef void (*DispatchFn)(void* obj, u8* buf, u8* entry);

extern "C" {

// 0x80173438
// Runs the pre/post draw hooks around the draw of every object in list whose pass byte (+0xD)
// equals type, and counts the draws.
void Sg_DrawListPass(u8* list, s32 type, s32 flag, u8* buf) {
    if (gSgDrawListPassEnabled == 0) return;
    if (type == 1) {
        if (flag != 0) {
            *(s32*)(gSgDrawStats + 0x10) += 1;
        } else {
            *(s32*)(gSgDrawStats + 0x20) += 1;
        }
    }
    u8* node = list;
    for (s32 i = 0; i < *(s32*)(list + 0x6C); i++, node += 8) {
        u8* obj = *(u8**)(node + 0x70);
        if (type == *(u8*)(obj + 0xD)) {
            gSgCurrentObject = obj;
            *(s32*)(gSgDrawStats + 0x34) += 1;
            u8* e = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
            (*(DispatchFn*)(e + 0x48))(*(void**)(obj + 0x8), buf, e);
            gSgCurrentObject = obj;
            Sg_DrawRecordedMesh(*(u8**)(node + 0x74), flag, 1);
            gSgCurrentObject = NULL;
            e = gSgPassTypeFuncs + *(u8*)(obj + 0xC) * 4;
            (*(DispatchFn*)(e + 0x54))(*(void**)(obj + 0x8), buf, e);
        }
    }
}

}  // extern "C"
