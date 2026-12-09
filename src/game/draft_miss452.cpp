// Small functions at 0x800BE0B8, 0x800BF2AC, 0x800BF710, 0x800BF7F0, 0x801189C4, 0x80118B1C,
// 0x80120990, 0x80187704, 0x801A9E94, 0x801D87B4, 0x801FF590, 0x8002C444, 0x8003FA08, 0x8007CDBC.
#include "types.h"
#include "game/part.h"

extern u8 gInputLock[];               // 0x8047C7D8

extern "C" {
void*  ChoiceDestroy(void* c, s32 del);
void   ChoiceInit(u8* c);

s32    fn_801B41F0(u8* a);
void   DebugActionSelectionMenu(u8* inner);
void   DebugActionMenu_Build(u8* inner, s32 v);
void   DebugActionMenu_Open(u8* inner);
u32    DebugActionMenu_TakeChoice(u8* inner, u8* choice);
s32    DebugActionMenu_SelectedValue(u8* inner);
void   DebugActionMenu_Close(u8* inner);
void   WeldingMeter_TallyCells(s32 dst, u8* src, s32 cur, s32 delta);
void   SelectionCallback_SetChoice(u8* p, u8* choice);
f64    fn_8033ED6C(f64 x);

}

extern "C" {

// 0x80187704
// Looks up key (word at table[0x10][idx] + 0x8C) among entries 1..count-1 of the 0xC-byte entry
// array at table+0x4. If absent, appends it at the first empty slot and shifts the two s16
// history fields (+0x14/+0x18) into +0x16/+0x1A. Returns the slot index, or 0 when full.
s32 fn_80187704(u8* table, s32 idx) {
    s32 count = *(s32*)(table + 0x0);
    u32 key = *(u32*)(*(u8**)(table + 0x10) + idx * 4 + 0x8C);
    u8* entries = *(u8**)(table + 0x4);
    s32 slot = 1;
    if (count > 1) {
        for (; slot < count; slot++) {
            u32 k = *(u32*)(entries + slot * 0xC);
            if (k == key) return slot;
            if (k == 0) break;
        }
    }
    if (slot >= count) return 0;
    *(u32*)(entries + slot * 0xC) = key;
    s16 prevA = *(s16*)(table + 0x14);
    s16 prevB = *(s16*)(table + 0x18);
    *(s16*)(table + 0x16) = prevA;
    *(s16*)(table + 0x14) = (s16)idx;
    *(s16*)(table + 0x1A) = prevB;
    *(s16*)(table + 0x18) = (s16)slot;
    return slot;
}

// 0x8003FA08
// Refreshes the object's choice state: fills the inner block when empty, recomputes the flag at
// obj+0x50 from the global at gInputLock, then runs the choice step (apply and finish, or only
// finish) depending on the result.
void DebugMenuSelection_Update(u8* obj) {
    u8 choice[12];
    u8* inner = *(u8**)(obj + 0x4C);
    if (*(s32*)(inner + 0x84) == 0) {
        DebugActionSelectionMenu(inner);
    }
    u8* inner2 = *(u8**)(obj + 0x4C);
    s32 cur = *(s32*)(inner2 + 0x84);
    u8 match = (fn_801B41F0(gInputLock) == cur);
    u8* inner3 = *(u8**)(obj + 0x4C);
    if (*(u8*)(inner3 + 0x98) == 0 || (match == 1 && *(u8*)(obj + 0x50) == 0)) {
        DebugActionMenu_Build(inner3, *(s32*)(obj + 0x8));
    }
    *(u8*)(obj + 0x50) = match;
    DebugActionMenu_Open(*(u8**)(obj + 0x4C));
    ChoiceInit(choice);
    if (DebugActionMenu_TakeChoice(*(u8**)(obj + 0x4C), choice) == 1U) {
        SelectionCallback_SetChoice(obj, choice);
        DebugActionMenu_Close(*(u8**)(obj + 0x4C));
        ChoiceDestroy(choice, -1);
        return;
    }
    DebugActionMenu_SelectedValue(*(u8**)(obj + 0x4C));
    ChoiceDestroy(choice, -1);
}

// 0x8007CDBC
// Streams the sound/anim data block at self+0x24 into dst. t is the current time: before the
// start time (+0x30) returns 0; after the end time (+0x28) copies the whole block once and
// returns 1; in between copies the fraction of it that the time reaches and returns 0.
s32 WeldingPlate_TallyIntoMeter(u8* self, s32 dst, f32 t) {
    f32 start = *(f32*)(self + 0x30);
    if (start < t) return 0;
    f32 end = *(f32*)(self + 0x28);
    u8* data = *(u8**)(self + 0x24);
    u16 total = *(u16*)(data + 0x6);
    u8* bytes = data + 4;
    if (end > t) {
        s32 cur = *(s32*)(self + 0x38);
        if (cur < (s32)total) {
            WeldingMeter_TallyCells(dst, bytes, cur, (s32)total - cur);
            *(s32*)(self + 0x38) = (s32)total;
            return 1;
        }
        return 0;
    }
    s32 cur = *(s32*)(self + 0x38);
    f32 frac = (t - start) / (end - start);
    s32 newCount = (s32)(f32)fn_8033ED6C((f64)(frac * (f32)total));
    WeldingMeter_TallyCells(dst, bytes, cur, newCount - cur);
    *(s32*)(self + 0x38) = newCount;
    return 0;
}

}  // extern "C"
