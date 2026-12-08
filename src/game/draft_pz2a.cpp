// Small functions in 0x8019xxxx-0x801Fxxxx: screen-set helpers, UI animation track lookup,
// stream/buffer cursor helpers and object reset/free helpers.
#include "types.h"

extern void* lbl_805FBA18;          // 0x805FBA18 (callback pointer)

extern f32 lbl_805FFB68;            // 0x805FFB68 (float zero)

extern "C" {

s32 FadeToOverlayAlphaTask_Update(u8* arg0, u8* arg1, f32 farg0);                        // 0x801B7F40 (return type unknown)
void    fn_801C9260(u8* node, u8* owner, f32 dt);               // 0x801C9260
s32 fn_801EE394(u8* arg0, const char* name);                                  // 0x801EE394 (return type unknown)
void    BufferFree(void* p);                                    // 0x801D4980

}

typedef void (*VoidFn)(void);
typedef u8* (*GetObjFn)(u8* obj);

extern "C" {

// 0x801AA85C
// Stores the track's value and source pointer; when the flag byte at +0x1C is set, copies
// four floats from the source into +0x20..+0x2C.
s32 fn_801AA85C(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x14) = arg2;
    *(void**)(arg0 + 0x18) = arg1;
    if (*(u8*)(arg0 + 0x1C) != 0) {
        *(f32*)(arg0 + 0x20) = *(f32*)(arg1 + 0x0);
        *(f32*)(arg0 + 0x24) = *(f32*)(arg1 + 0x4);
        *(f32*)(arg0 + 0x28) = *(f32*)(arg1 + 0x8);
        *(f32*)(arg0 + 0x2C) = *(f32*)(arg1 + 0xC);
    }
    return 0;
}

// 0x801B7E7C
// Dispatches on the kind byte at +0x7F. Kind 0x20 forwards to FadeToOverlayAlphaTask_Update with the caller's dt (f1); kinds 0x8 and 0x10
// return the stored value at +0x10, and kind 0x10 also updates the distance at +0xC from the
// object reached through arg1's vtable slot 0xC. Kind 0x40 returns 3, others return 0.
s32 FadeToOverlayAlphaTask_Callback(u8* arg0, u8* arg1, f32 farg0) {
    u8 kind = *(u8*)(arg0 + 0x7F);
    switch (kind) {
    case 0x20:
        return FadeToOverlayAlphaTask_Update(arg0, arg1, farg0);
    case 0x10:
    case 0x8:
        if (kind == 0x10) {
            u8* obj = (*(GetObjFn*)(*(u8**)arg1 + 0xC))(arg1);
            f32 dist = *(f32*)(arg0 + 0x0) - *(f32*)(obj + 0x30);
            *(f32*)(arg0 + 0xC) = dist;
            if (lbl_805FFB68 == dist) return 3;
        }
        return *(s32*)(arg0 + 0x10);
    case 0x40:
        return 3;
    default:
        return 0;
    }
}

// 0x801C9B60
// Walks the linked list of entries of arg0's owner (head at owner+0x14, next link stored
// 4 bytes before each entry) and calls fn_801C9260 on entries whose id matches arg0's
// field at +0x24. Does nothing once the flag at +0x20 of arg0's sub-object is set.
void fn_801C9B60(u8* arg0, f32 farg0) {
    if (*(u8*)(*(u8**)(arg0 + 0x1C) + 0x20) != 0) return;
    u8* head = *(u8**)(*(u8**)(arg0 + 0x18) + 0x14);
    u8* node = (head != NULL) ? head + 8 : NULL;
    while (node != NULL) {
        u8* link = *(u8**)(node - 4);
        u8* next = (link != NULL) ? link + 8 : NULL;
        if (*(s32*)(arg0 + 0x24) == *(s32*)(node + 0x7C)) {
            fn_801C9260(node, arg0, farg0);
        }
        node = next;
    }
}

// 0x801EE46C
// Resets the cursor state: calls fn_801EE394 and, if it returned 0, clears +0x4 and +0x8;
// always clears +0x0 and +0xC. Returns the call's result.
s32 FileBuffer_Load(u8* arg0, const char* name) {
    s32 r = fn_801EE394(arg0, name);
    if (r == 0) {
        *(s32*)(arg0 + 0x4) = 0;
        *(s32*)(arg0 + 0x8) = 0;
    }
    *(s32*)(arg0 + 0x0) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    return r;
}

// 0x801EE4B8
// Frees the buffer at +0x4 (if any) and clears the pointer.
void ReadCursor_Free(u8* arg0) {
    u8* buf = *(u8**)(arg0 + 0x4);
    if (buf != NULL) {
        BufferFree(buf);
        *(s32*)(arg0 + 0x4) = 0;
    }
}

// 0x801FB0D8
// Calls the optional callback in lbl_805FBA18 when it is set.
void fn_801FB0D8(void) {
    if (lbl_805FBA18 != NULL) {
        ((VoidFn)lbl_805FBA18)();
    }
}

}  // extern "C"
