// Small functions batch miss181: init/ctor helpers, vector math, object size, camera and list helpers.
#include <math.h>
#include <string.h>
#include "types.h"

extern "C" {

u32   fn_8016A768(u8* a3);                              // 0x8016A768
s32   fn_8019555C(u8* a3);                              // 0x8019555C

void  fn_801C849C(u8* mgr, u8* item);                   // 0x801C849C
void  EffectTable_FreeTrail(u8* tbl, u8* obj);                    // 0x801C3E7C
void  fn_801EBDF0(u8* a, u8* b);                        // 0x801EBDF0

f32   fn_801D8AD4(u8* p);                               // 0x801D8AD4
void  View_SetProjectionFov(f32 fov);                             // 0x801D89C8
u8*   fn_801D6808(u8* cam);                             // 0x801D6808
void  Camera_BuildMatrix(u8* cam, f32* m, u8* extra);          // 0x801D6E4C
}

extern u8 lbl_80348F38[];

extern u8 gCamera[];
extern u8 gEffectTable[];
extern "C" u8* gMainView;

extern "C" {

// 0x8016A324
// Byte size of a record: string at +0x34 plus a kind-dependent header, rounded to 16 bytes, plus
// count * 8 entries, and the product of the fields at +0x28 and +0x1C.
s32 fn_8016A324(u8* p) {
    s32 kind = *(s32*)(p + 0x14);
    s32 len = (s32)strlen((const char*)(p + 0x34));
    s32 a = (len + 0x38) & ~3;
    s32 k1 = (kind == 1) ? 4 : ((kind == 0) ? 0x18 : 0);
    s32 b = (a + k1 + 3) & ~3;
    s32 m = (kind == 1) ? 8 : ((kind == 0) ? 4 : 0);
    s32 count = *(s32*)(p + 0x18);
    s32 c = (b + count * m + 3) & ~3;
    s32 d = c + count * 8;
    s32 f = (d + 0xF) & ~0xF;
    return f + *(s32*)(p + 0x28) * *(s32*)(p + 0x1C);
}

// 0x80175088
// Total size: name at +0x80, eight optional slots at +0x3C/+0x5C, the slot at +0x7C, plus a
// dispatch through the overlay table lbl_80348F38 indexed by the byte at +0xC.
s32 fn_80175088(u8* p) {
    typedef s32 (*SizeFn)(u8*);
    s32 acc = (s32)strlen((const char*)(p + 0x80)) + 0x84;
    s32 i;
    for (i = 0; i < 8; i++) {
        u8* sub;
        if (*(s32*)(p + 0x3C + i * 4) != 0) acc += 0x30;
        sub = *(u8**)(p + 0x5C + i * 4);
        if (sub != NULL) acc += (s32)fn_8016A768(sub);
    }
    if (*(u8**)(p + 0x7C) != NULL) acc += (s32)fn_8016A768(*(u8**)(p + 0x7C));
    {
        u8 idx = *(u8*)(p + 0xC);
        SizeFn fn = (SizeFn)*(void**)(lbl_80348F38 + (idx << 2) + 0x6C);
        return acc + fn(*(u8**)(p + 0x8));
    }
}

// 0x801BC4C4
// Membership test on the id list at +0x1C (count at +0x20; bit 0 of +0x18 selects the sense):
// returns 1 if id is absent from a reject-list, or present in an accept-list.
s32 FSMTransition_AllowsState(u8* p, s32 id) {
    s32 i;
    s32 n;
    u8* arr;

    if (*(s32*)(p + 0x10) == 0) {
        u8* r5 = *(u8**)(p + 0x4);
        if (r5 != NULL && *(s32*)(r5 + 0x4) == id) return 1;
    }
    n = *(s32*)(p + 0x20);
    arr = *(u8**)(p + 0x1C);
    if (*(s32*)(p + 0x18) & 1) {
        for (i = 0; i < n; i++) {
            if (id == *(s32*)(arr + i * 4)) return 0;
        }
        return 1;
    }
    for (i = 0; i < n; i++) {
        if (id == *(s32*)(arr + i * 4)) return 1;
    }
    return 0;
}

// 0x801C79A4
// Records how many of the two slots at +0x28/+0x2C are in use (0..2), flags that slot, and stores the count at +0x24.
s32 fn_801C79A4(u8* p) {
    s32 n = 0;
    if (*(s32*)(p + 0x28) != -1) {
        n = 1;
        if (*(s32*)(p + 0x2C) != -1) n = 2;
    }
    *(s32*)(p + n * 4 + 0x28) = 1;
    *(s32*)(p + 0x24) = n;
    return n;
}

// 0x801D0B48
// Clears the back-link of each entry in the list at +0x90, releases the list and the handle at +0x94,
// then frees the item at +0x60 and decrements the counter at +0x64.
void EffectOwner_ReleaseList(u8* arg0, u8* arg1, u8* arg2) {
    u8* list = *(u8**)(arg1 + 0x90);
    s32 i;

    if (list != NULL) {
        u8* cur = list;
        for (i = 0; i < *(s32*)(list + 0xC); i++) {
            u8* item = *(u8**)(cur + 0x14);
            if (item != NULL) *(s32*)(item + 0x74) = 0;
            cur += 4;
        }
    }
    if (list != NULL) fn_801C849C(arg2, list);
    if (*(u8**)(arg1 + 0x94) != NULL) EffectTable_FreeTrail(gEffectTable, *(u8**)(arg1 + 0x94));
    fn_801EBDF0(*(u8**)(arg0 + 0x60), arg1);
    *(s32*)(arg0 + 0x64) = *(s32*)(arg0 + 0x64) - 1;
}

// 0x801D1AFC
// Refreshes the camera block and pushes its 12-float matrix to Camera_BuildMatrix.
void Camera_Refresh(void) {
    f32 m[12];
    u8* src;
    s32 i;

    f32 fov = fn_801D8AD4(gCamera);        // stays in f1 for the next call
    View_SetProjectionFov(fov);
    src = fn_801D6808(gCamera);
    for (i = 0; i < 12; i++) {
        m[i] = *(f32*)(src + i * 4);
    }
    Camera_BuildMatrix(gCamera, m, gMainView);
}

}  // extern "C"
