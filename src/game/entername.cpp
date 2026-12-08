#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"
#include "game/part.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
extern u8*         gNameEntryState;             // 0x805FB2B8 name entry state (0x18 bytes)
}

extern "C" {
// 0x80120B48
// Name entry: appends the character (or, for NUL, deletes the last one) in the name buffer
// (max 0xF characters; a full buffer overwrites the last one). Ignored while locked (+0x14)
// and for a leading space.
void EnterName_AddLetter(const char* a0) {
    u8* st = gNameEntryState;
    if (*(u8*)(st + 0x14) != 0) return;
    s32 n = *(s32*)(st + 0x10);
    if (n == 0 && *a0 == 0x20) return;
    if (st == NULL) return;
    u8 raw = (u8)*a0;
    if ((s8)raw != 0) {
        if (n < 0xF) {
            s32 cur = *(s32*)(st + 0x10);
            gNameEntryState[cur] = raw;
            *(s32*)(st + 0x10) = cur + 1;
            gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
            return;
        }
        st[n - 1] = raw;
        return;
    }
    if (n > 0) {
        *(s32*)(st + 0x10) = *(s32*)(st + 0x10) - 1;
        gNameEntryState[*(s32*)(gNameEntryState + 0x10)] = 0;
    }
}

// 0x80120BE8
// Name entry: deletes the last character unless the entry is locked.
void EnterName_DelLetter(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0;
        EnterName_AddLetter(&c);
    }
}

// 0x80120C24
// Name entry: adds a space unless the entry is locked.
void EnterName_AddSpace(void) {
    char c;
    if (*(u8*)(gNameEntryState + 0x14) == 0) {
        c = 0x20;
        EnterName_AddLetter(&c);
    }
}
}

// 0x80103610
u32 EnterName_EnteringPlayerName(void) {
    return (*(s32*)&gNameEntryState) != 0;
}

// 0x80120CBC
BOOL EnterName_GetName(void) {
    return (*(s32*)&gNameEntryState);
}

// 0x80120D00
void EnterName_NameInputDone(u32 a3) {
    if ((*(s32*)&gNameEntryState) == 0) return;
    *(u8*)((u8*)(uintptr_t)(*(s32*)&gNameEntryState) + 0x14) = (u8)a3;
}
