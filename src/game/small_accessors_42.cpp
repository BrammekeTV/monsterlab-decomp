// Round 26 of leaves: float clamps into cells, object initialisers that zero a record, a bump allocator, and a few
// small wrappers. The globals keep their lbl_ names.
#include "types.h"

extern "C" void StartRumble(s32, u32);
extern "C" void fn_8010FA48(void);
extern "C" void* FontDrawString(u8*, u8*, u32, u32, u32, u32);
extern "C" void TextureSlot_Release(void*);
extern "C" s32 fn_8019555C(u8*);
extern "C" void fn_801EFC9C(u8*, s32, char*);
extern "C" void fn_800A53B8(u8*, u8*);
extern "C" void fn_801EC8C4(u8*, u32, u32);
extern "C" void fn_801ECFA0(u8*, s32);
extern "C" s32 TriggerDoAction(void*, void*, void*);
extern "C" void* VideoGetFrameBuffer(u8*, int);
extern "C" void fn_8000B924(u8*, s32, s32);
extern "C" void fn_80142898(u8*);
extern "C" void fn_80148228(void);
extern "C" s32 fn_8021FB28(void);
extern f32 lbl_805FD5D8;
extern f32 lbl_805FD5F0;
extern f32 lbl_805F996C;
extern f32 lbl_80600488;
extern f32 lbl_8060048C;
extern u8 lbl_80376138[];
extern u8 lbl_8035FDE0[];
extern s32 lbl_805F95F8;
extern u8 lbl_803C4298[];
extern u8 lbl_805FB2F3;
extern u8 lbl_8040E5F0[];
extern u8 lbl_804CD0C8[];
extern u8* lbl_805FB8CC;
extern s32 lbl_805FB8D0;
extern void* gStringTable2;
extern u8 gVideo[];
extern s32 lbl_805FB518;

// Clamps a float into a range and stores it.
// 0x80070FAC
extern "C" void fn_80070FAC(u8* a3, f32 f1) {
    f32 lo = lbl_805FD5D8;
    if (!(f1 < lo)) {
        f32 hi = lbl_805FD5F0;
        if (!(f1 > hi)) {
            *(f32*)(a3 + 0x84) = f1;
            return;
        }
        *(f32*)(a3 + 0x84) = hi;
        return;
    }
    *(f32*)(a3 + 0x84) = lo;
}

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

// Record initialisers.
// 0x801483CC
extern "C" void fn_801483CC(u8* a3) {
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    *(s32*)(a3 + 20) = 0;
    *(s32*)(a3 + 24) = 1;
    *(void**)a3 = lbl_80376138;
}

// 0x8021FA50
extern "C" void fn_8021FA50(u8* a3) {
    *(s32*)a3 = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    *(void**)(a3 + 20) = (void*)fn_8021FB28;
    *(s32*)(a3 + 24) = 0;
    a3[28] = 0;
}

// 0x800DE5B4
extern "C" void fn_800DE5B4(u8* a3) {
    *(void**)(a3 + 16) = lbl_8035FDE0;
    if (lbl_805F95F8 == -1) return;
    *(s32*)a3 = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 12) = 0;
}

// 0x800A4EBC
extern "C" void fn_800A4EBC(u8* a3, s32 a4, u8* a5) {
    u8* n = a3 + 4;
    *(s32*)a3 = a4;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(n + 4) = 0;
    *(u8**)(n + 8) = n + 4;
    fn_800A53B8(n, a5);
}

// 0x801EFC7C
extern "C" void StringTableInit(u8* a3, s32 a4, u8* a5) {
    *(s32*)a3 = 0;
    *(s32*)(a3 + 4) = 0;
    *(s32*)(a3 + 8) = 0;
    *(s32*)(a3 + 12) = 0;
    *(s32*)(a3 + 16) = 0;
    gStringTable2 = a3;
    fn_801EFC9C(a3, a4, (char*)a5);
}

// Wrappers.
// 0x8007E8FC
extern "C" void fn_8007E8FC(u8* a3) {
    if (a3[0x320] == 0) return;
    StartRumble(*(s32*)(lbl_803C4298 + 0x38), 0);
}

// 0x8012AAD8
extern "C" void fn_8012AAD8(void*) {
    if (lbl_805FB2F3 != 0) return;
    lbl_805FB2F3 = 1;
    fn_8010FA48();
}

// 0x80162D20
extern "C" u8* fn_80162D20(void) { return lbl_8040E5F0 + 0xD8; }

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

// 0x80196FB0
extern "C" void* UIReapFont_DrawString(u8* a3, u8* a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9) {  // lint:ok FontDrawString is fn_801BA930 in the asm
    return FontDrawString(*(u8**)(a3 + 8), a4, a6, a7, a8, a9);
}

// 0x801970A4
extern "C" void UIReapFont_Release(u8* a3) { TextureSlot_Release(*(void**)(a3 + 8)); }  // lint:ok TextureSlot_Release is fn_801BA68C in the asm

// 0x8019AD6C
extern "C" s32 UITextureList_GetCount(u8* a3) {
    u8* l = *(u8**)(a3 + 4);
    if (l == 0) return 0;
    return fn_8019555C(l);
}

// 0x8019AE94
extern "C" s32 UISoundList_GetCount(u8* a3) {
    u8* l = *(u8**)(a3 + 4);
    if (l == 0) return 0;
    return fn_8019555C(l);
}

// 0x800980C8
extern "C" void fn_800980C8(u8* a3, s32 a4) {
    u8* o = *(u8**)(a3 + 0x264);
    s32 v = *(s32*)(a3 + 0x268);
    if (a4 == 0) {
        fn_801ECFA0(o + 0x94, v);
        return;
    }
    fn_801EC8C4(o + 0x94, v, 0xC32268C3u);
}

// 0x801EB310
extern "C" void InterpolateToNextWaypointTask_DefaultReachedWaypointCallback(u8* a3) {
    if (((*(u32*)(a3 + 0x40) >> 27) & 0xF) == 0) return;
    TriggerDoAction(a3 + 0x40, 0, 0);
}

// 0x80150DD4
extern "C" void* fn_80150DD4(void) { return VideoGetFrameBuffer(gVideo, (lbl_805FB518 & 1) == 0); }

// 0x8004947C
extern "C" void fn_8004947C(void) { fn_8000B924(lbl_803C4298, 16, 0x20CE505D); }

// 0x80148308
extern "C" void fn_80148308(void) { fn_80142898((u8*)fn_80148228); }
