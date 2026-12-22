// Small functions from the miss471 draft batch (0x8002xxxx to 0x80207xxx).
#include "types.h"

extern "C" {

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count); // 0x8032F2E0
void  operator_delete(void* p);                                                // 0x801D426C
void* SegmentPath_Delete(void* p, s32 del);                                          // 0x8010B184

void  ExperimentBase_Delete(u8* p, s32 a);
u8*   SpiritDrumsMidi_Delete(s32 a, s32 b);

u8*   MotionRecognizers_GetList(void);
void  PtrArray_Remove(u8* p, u8* key);

u8*   DrumMotionRecognizer_Delete(u8* p, s32 del);

extern u8 gSpiritDrumExperimentVtable[];

extern u8 gDanceObject[];   // pointer slot

}

extern "C" {

// 0x80075894
// Deleting destructor: releases the handle at +0x6CC, tears down the lists and the array at
// +0x20C, and frees the object when del > 0. Returns p.
u8* SpiritDrums_Delete(u8* p, s32 del) {
    if (p != NULL) {
        s32 h = *(s32*)(p + 0x6CC);
        *(u8**)(p + 0x4) = gSpiritDrumExperimentVtable;
        if (h != 0) {
            SpiritDrumsMidi_Delete(h, 1);
        }
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x8C);
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x14C);
        *(u8**)gDanceObject = NULL;
        __destroy_arr(p + 0x20C, (void (*)(void*, s32))SegmentPath_Delete, 0xC, 4);
        DrumMotionRecognizer_Delete(p + 0x14C, -1);
        DrumMotionRecognizer_Delete(p + 0x8C, -1);
        ExperimentBase_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

}  // extern "C"
