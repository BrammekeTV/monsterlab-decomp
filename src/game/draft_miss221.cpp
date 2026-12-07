// Small battle, debug-menu and UI-state helpers from the 0x800293C8-0x8004415C range
// (battle record reset, object teardown, fighter and part status pushes, toggle state).
#include "types.h"

extern "C" {

char* StrCopy(char* dst, const char* src);

u8* DebugActionMenu_Init(u8* p);              // 0x8003FB24

void* MemAllocCounted(s32 n);
void NodePool_FreeItem(void* list, void* item);

u8* SelectionCallback_Init(u8* p, u8* arg1);     // 0x8020F3D4

extern u8 lbl_803584D4[];   // 0x803584D4 (vtable)

extern const char lbl_803584C0[];  // 0x803584C0 (string)

}

extern "C" {

// Walks the list at +0 (flag byte) / +4 (head) and frees each node through NodePool_FreeItem.
// 0x801B4160
void fn_801B4160(u8* arg0) {
    while (*(u8*)arg0 != 0) {
        u8* node = *(u8**)(arg0 + 0x4);
        if (node != NULL) {
            u8* next = *(u8**)(node - 0x4);
            u8* newHead = NULL;
            if (next != NULL) {
                newHead = next + 0x8;
            }
            NodePool_FreeItem(*(void**)(arg0 + 0x8), node);
            *(u8**)(arg0 + 0x4) = newHead;
            if (newHead == NULL) {
                *(u8*)arg0 = 0;
            }
        } else {
            *(u8*)arg0 = 0;
        }
    }
}

// Finds the table slot for key arg1 in the two-entry id table at +0x34 (ids at +0x18, u16)
// and returns the entry at index +0x38 of that slot's array, if in range.
// 0x801AC460
void* AnimSet_GetSubAnim(u8* arg0, s32 arg1) {
    u8* table = *(u8**)(arg0 + 0x34);
    s32 key = arg1;
    void* slot = NULL;
    s32 i;
    u8* p;
    for (i = 0, p = table; i < 2; i++, p += 2) {
        if (key == (s32)*(u16*)(p + 0x18)) {
            slot = *(void**)(table + i * 4 + 0x10);
            break;
        }
    }
    if (slot == NULL) {
        key = 0;
    }
    s32 idx = *(s32*)(arg0 + 0x38);
    void* entries = NULL;
    for (i = 0, p = table; i < 2; i++, p += 2) {
        if (key == (s32)*(u16*)(p + 0x18)) {
            entries = *(void**)(table + i * 4 + 0x10);
            break;
        }
    }
    if (entries != NULL && idx < *(s32*)(table + 0x1C) && idx >= 0) {
        return *(void**)((u8*)entries + idx * 4);
    }
    return NULL;
}

// Debug menu callback: initialises the object, allocates a 0x9C-byte helper
// and stores it at +0x4C. Returns arg0.
// 0x8003F91C
u8* DebugMenuSelection_Init(u8* arg0, u8* arg1) {
    u8* var_r3;
    SelectionCallback_Init(arg0, arg1);
    *(void**)(arg0 + 0x4C) = NULL;
    *(void**)arg0 = lbl_803584D4;
    *(u8*)(arg0 + 0x50) = 0;
    var_r3 = (u8*)MemAllocCounted(0x9C);
    if (var_r3 != NULL) {
        var_r3 = DebugActionMenu_Init(var_r3);  // constructs in the new allocation
    }
    *(u8**)(arg0 + 0x4C) = var_r3;
    *(u8*)(arg0 + 0x5) = 1;
    StrCopy((char*)(arg0 + 0xC), lbl_803584C0);
    return arg0;
}

}  // extern "C"
