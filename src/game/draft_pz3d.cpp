// Misc functions batch pz3d: weighted random pick, home-menu loop, grid layout, anim clip start,
// sound volume scale, sir load request, screen-set candidate callback, movie shutdown, ...
#include <math.h>
#include <stdint.h>

#include "types.h"
#include "engine/math.h"
#include "system/sys.h"

extern "C" {

void*  EventPost(s32 id, void* sender);                           // 0x801F3918

void   fn_8017493C(void* p);                                      // 0x8017493C

void*  AnimActor_PlaySlotClip(u8* b, u8* entry, s32 a, f32 x, f32 y, s32 c, s32 d);  // 0x8018B78C

u8* AnimActor_FindSlotByKey(u8* base, u32 key);                                        // 0x8018C48C

void   UpperBodyAnims_ClearSlot(u8* p);                                        // 0x8018C4D8

}

extern "C" {

// 0x801AC944
// Starts (clip != NULL) or clears an anim clip slot: looks up the clip's track table entry for the
// obj's key (u16 at obj->+4->+0x32) and index clip+0x38, starts it with AnimActor_PlaySlotClip on b and stores
// the clip's +0 as the started object's +0x1C; or (clip == NULL) frees b's entry via AnimActor_FindSlotByKey.
// Posts event 0x7C (unless obj->+4->+0x20 bit 0x04000000 is set) carrying the clip id (+0x3C, or -1) and a.
// Returns 1 if a clip was started.
s32 UpperBodyAnims_SetClip(u8* clip, s32 a, u8* b, s32 c, u8* obj) {
    s32 started = 0;
    if (clip != NULL) {
        u16 key = *(u16*)(*(u8**)(obj + 4) + 0x32);
        u8* tbl = *(u8**)(clip + 0x34);
        u8* ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent == NULL) key = 0;
        s32 idx = *(s32*)(clip + 0x38);
        ent = NULL;
        for (s32 k = 0; k < 2; k++) {
            if ((s32)key == (s32)*(u16*)(tbl + 0x18 + k * 2)) { ent = *(u8**)(tbl + 0x10 + k * 4); break; }
        }
        if (ent != NULL && idx < *(s32*)(tbl + 0x1c) && idx >= 0) ent = *(u8**)(ent + idx * 4);
        else ent = NULL;
        if (ent != NULL) {
            u8* r = (u8*)AnimActor_PlaySlotClip(b, ent, *(s32*)(clip + 0xc), *(f32*)(clip + 0x1c), *(f32*)(clip + 0x20), a, c);
            if (r != NULL) {
                started = 1;
                *(f32*)(r + 0x1c) = *(f32*)clip;
            }
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = *(s32*)(clip + 0x3c);
                *(s32*)(ev + 8) = a;
            }
        }
    } else {
        u8* e = AnimActor_FindSlotByKey(b, (u32)a);  // r4 is still this function's own a
        if (e != NULL) {
            void* payload = *(void**)(e + 4);
            if (payload != NULL) fn_8017493C(payload);
            *(void**)(e + 4) = NULL;
            *(s32*)(e + 0) = -1;
            UpperBodyAnims_ClearSlot(e);
        }
        if ((*(u32*)(*(u8**)(obj + 4) + 0x20) & 0x04000000) == 0) {
            u8* ev = (u8*)EventPost(0x7c, obj);
            if (ev != NULL) {
                *(s32*)(ev + 4) = -1;
                *(s32*)(ev + 8) = a;
            }
        }
    }
    return started;
}

}  // extern "C"
