// Small functions from draft batch miss481: cached texture release, timed sequence step,
// object destructors and flag walkers.
#include "types.h"

extern "C" {

s32   RaySceneTest(void* ray);                                  // 0x80070458

void  Prop_Update(u8* p, f32 delta);                            // 0x8006AADC

}

extern "C++" f32    lbl_803473F0[];      // 0x803473F0 (f32 table indexed by RaySceneTest)
extern "C++" f32    lbl_805FE47C;        // 0x805FE47C (lower clamp)
extern "C++" f32    lbl_805FE488;        // 0x805FE488 (upper clamp)
extern "C++" f32    lbl_805FE668;        // 0x805FE668 (float constant used as zero)

// Walks the linked list at p+0xB0 (node: +4 entry, +8 next; entry: +4 object) and sets or
// clears bit 0 of each object's flags at +0x20.
static void SetListObjBit0(u8* p, s32 on) {
    u8* node = *(u8**)(p + 0xB0);
    while (node != NULL) {
        u8* entry = *(u8**)(node + 4);
        if (entry != NULL) {
            u8* obj = *(u8**)(entry + 4);
            if (on) {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) | 1;
            } else {
                *(s32*)(obj + 0x20) = *(s32*)(obj + 0x20) & ~1;
            }
        }
        node = *(u8**)(node + 8);
    }
}

extern "C" {

// 0x800C8900
// Adds delta times the table entry for RaySceneTest(p) to the float at +0 and clamps the result
// to [lbl_805FE47C, lbl_805FE488].
void fn_800C8900(u8* p, f32 delta) {
    f32 v = *(f32*)p + delta * lbl_803473F0[RaySceneTest(p)];
    f32 out;
    if (v < lbl_805FE47C) {
        out = lbl_805FE47C;
    } else if (v > lbl_805FE488) {
        out = lbl_805FE488;
    } else {
        out = v;
    }
    *(f32*)p = out;
}

// 0x800D9044
// Advances a timed sequence at p by delta. +0x18 is the time scale, +0x1C the running total
// (clamped to +0x20), +0x8 the entry array (0x1C bytes each, duration at +0x18), +0xC the entry
// count, +0x10 the current entry index and +0x14 the time spent in that entry.
void fn_800D9044(u8* p, f32 delta) {
    f32 rem = delta * *(f32*)(p + 0x18);
    f32 total = *(f32*)(p + 0x1C) + rem;
    *(f32*)(p + 0x1C) = total;
    if (total > *(f32*)(p + 0x20)) {
        *(f32*)(p + 0x1C) = *(f32*)(p + 0x20);
    }
    while (rem > lbl_805FE668) {
        u32 idx = *(u32*)(p + 0x10);
        f32 elapsed = *(f32*)(p + 0x14) + rem;
        *(f32*)(p + 0x14) = elapsed;
        f32 dur = *(f32*)(*(u8**)(p + 0x8) + idx * 0x1C + 0x18);
        if (elapsed > dur) {
            u32 count = *(u32*)(p + 0xC);
            if (idx == count - 1) {
                *(f32*)(p + 0x14) = dur;
                return;
            }
            rem = elapsed - dur;
            *(u32*)(p + 0x10) = idx + 1;
            *(f32*)(p + 0x14) = lbl_805FE668;
        } else {
            rem = lbl_805FE668;
        }
    }
}

// 0x8019CE58
// Calls the function pointer at +0x2C of the object stored at p+0x138 with the value *arg.
// Returns -2 when p is null, otherwise 0.
s32 fn_8019CE58(u8* p, void* arg) {
    if (p == NULL) {
        return -2;
    }
    void* fn = *(void**)(*(u8**)(p + 0x138) + 0x2C);
    ((void (*)(u8*, s32))fn)(p, *(s32*)arg);
    return 0;
}

// 0x801C7E0C
// Sets (on != 0) or clears bit 0x2 of the flags at p+0, then sets or clears bit 0x8 of +0x98 on
// every entry of the linked list reached from p+0x60 (entry link at -4 from the entry body).
void fn_801C7E0C(u8* p, s32 on) {
    if (on != 0) {
        *(s32*)p = *(s32*)p | 2;
    } else {
        *(s32*)p = *(s32*)p & ~2;
    }
    u8* head = *(u8**)(p + 0x60);
    u8* first = *(u8**)head;
    u8* obj = (first != NULL) ? first + 8 : NULL;
    while (obj != NULL) {
        u8* nextLink = *(u8**)(obj - 4);
        if (on != 0) {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) & ~8;
        } else {
            *(s32*)(obj + 0x98) = *(s32*)(obj + 0x98) | 8;
        }
        obj = (nextLink != NULL) ? nextLink + 8 : NULL;
    }
}

// 0x800B6338
// Marks the list objects at p+0xB0 with bit 0, runs the vtable update at +0x74 with delta, then clears the bits again.
void ArmWrestleArm_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B7BA8
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleHand_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B8224
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleMechArm_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800B907C
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void ArmWrestleLightBase_Update(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

// 0x800CC32C
// Same as ArmWrestleArm_Update (list bit 0 marking around a vtable update at +0x74).
void fn_800CC32C(u8* p, f32 delta) {
    SetListObjBit0(p, 1);
    Prop_Update(p, delta);
    (*(void (**)(u8*, f32))(*(u8**)p + 0x74))(p, delta);
    SetListObjBit0(p, 0);
}

}  // extern "C"
