// Round 26 of leaves: float clamps into cells, object initialisers that zero a record, a bump allocator, and a few
// small wrappers. The globals keep their lbl_ names.
#include "types.h"

extern "C" void fn_8010FA48(void);

extern "C" void StringTable_LoadLanguageFile(u8*, s32, char*);
extern "C" void CastleSaw_PropMap_Assign(u8*, u8*);

extern "C" void* VideoGetFrameBuffer(u8*, int);
extern "C" void ScriptCtx_RequestPause(u8*, s32, s32);
extern "C" void FrameCallbacks_Remove(u8*);
extern "C" void PadReg_SwapTables(void);

extern f32 lbl_805F996C;
extern f32 lbl_80600488;
extern f32 lbl_8060048C;

extern u8 gScriptCtx[];
extern u8 lbl_805FB2F3;
extern u8 gFrameFx[];
extern u8 lbl_804CD0C8[];
extern u8* lbl_805FB8CC;
extern s32 lbl_805FB8D0;
extern void* gStringTable2;
extern u8 gVideo[];
extern "C" s32 lbl_805FB518;

// 0x802097E4
extern "C" void fn_802097E4(f32 f1) {
    f32 lo = lbl_80600488;
    if (!(f1 < lo)) {
        f32 hi = lbl_8060048C;
        if (!(f1 > hi)) {
            lbl_805F996C = f1;
            return;
        }
        lbl_805F996C = hi;
        return;
    }
    lbl_805F996C = lo;
}

// 0x800A4EBC
extern "C" void fn_800A4EBC(u8* a3, s32 a4, u8* a5) {
    u8* n = a3 + 4;
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(n + 4) = 0;
    *(u8**)(n + 8) = n + 4;
    CastleSaw_PropMap_Assign(n, a5);
}

// 0x801EFC7C
extern "C" void StringTableInit(u8* a3, s32 a4, u8* a5) {
    *(s32*)a3 = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    gStringTable2 = a3;
    StringTable_LoadLanguageFile(a3, a4, (char*)a5);
}

// 0x8012AAD8
extern "C" void fn_8012AAD8(void*) {
    if (lbl_805FB2F3 != 0) return;
    lbl_805FB2F3 = 1;
    fn_8010FA48();
}

// 0x80162D20
extern "C" u8* fn_80162D20(void) { return gFrameFx + 0xD8; }

// Hands out the next block of a fixed pool: the first call starts at lbl_804CD0C8, later calls continue from
// the previous end. The block count is kept in lbl_805FB8D0.
// 0x801E6570
extern "C" u8* fn_801E6570(s32 a3, s32 a4, s32 a5) {
    u8* cur = lbl_805FB8CC;
    u32 size = (u32)a4 * (u32)a5;
    if (cur != 0) {
        lbl_805FB8CC = cur + size;
        lbl_805FB8D0 += 1;
        return cur;
    }
    lbl_805FB8CC = lbl_804CD0C8 + size;
    lbl_805FB8D0 += 1;
    return lbl_804CD0C8;
}

// 0x80150DD4
extern "C" void* fn_80150DD4(void) { return VideoGetFrameBuffer(gVideo, (lbl_805FB518 & 1) == 0); }

// 0x8004947C
extern "C" void fn_8004947C(void) { ScriptCtx_RequestPause(gScriptCtx, 16, 0x20CE505D); }

// 0x80148308
extern "C" void fn_80148308(void) { FrameCallbacks_Remove((u8*)PadReg_SwapTables); }
