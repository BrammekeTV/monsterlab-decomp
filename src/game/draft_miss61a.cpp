#include "types.h"
#include "game/fp_convert.h"
#include "game/part.h"  // GameDb, gGameDb, TextIdFromHash

// Save block pointer: the global holds a pointer to the save block (read as *(u8**)gSaveSystem).
extern "C++" u8 gSaveSystem[];

extern "C++" const char gStrFileVersionError[];   // 0x80376980, file version error format

extern "C" {
s32  fn_80222994(u8* s);     // 0x80222994

s32  fn_80226C2C(u8* s);     // 0x80226C2C

void fn_8014ACCC(u32 mode, s32 fmt, s32 w, s32 h, s32* outSize, s32* outStride, s32* outW, s32* outH);  // 0x8014ACCC
void Image_TilesToRows(u8* tex, s32 skip);      // 0x8015B19C
void TextureOwner_ReleaseSlot(u8* mgr, u8* tex);     // 0x8016964C
u8*  TextureRecord_ReadFromStream(u8* a, u8* b, s32 c);  // 0x801840E4
void TextureRelease(void* tex);         // 0x80184028
s32  SysSprintf(char* buf, const char* fmt, ...);  // 0x80142EFC
}

typedef u8* (*VGetObjFn)(u8* self);
typedef void (*VSetupFn)(u8* self, u8* a, u8* b, u8* c);

extern "C" {

// 0x8015A210
u8* fn_8015A210(u8* arg0, s32 arg1, s32* arg2, s32 arg3) {
    s32 sp8;
    s32 total = 0;
    s32 count = arg1;
    *(u8*)(arg0 + 0xB) = (u8)(*(u8*)(arg0 + 0xB) | 2);
    if ((arg3 & 6) != 6) Image_TilesToRows(arg0, arg1);
    u16 w = *(u16*)(arg0 + 0x4);
    u16 h = *(u16*)(arg0 + 0x6);
    u8* acc = *(u8**)(arg0 + 0x18);
    for (;;) {
        sp8 = 0;
        fn_8014ACCC(4, *(u8*)(arg0 + 0x9), (s32)w, (s32)h, &sp8, &total, 0, 0);
        count -= 1;
        if (count < 0) break;
        s32 halfW = (s32)w >> 1;
        w = 1;
        acc += sp8;
        if (halfW >= 1) w = (u16)halfW;
        s32 halfH = (s32)h >> 1;
        h = 1;
        if (halfH >= 1) h = (u16)halfH;
    }
    *arg2 = total;
    return acc;
}

// 0x8016B5E0
s32 CheckWiiFileVersion(u8* arg0, u8* arg1, s32 arg2) {
    u32 tagA = *(u32*)arg1;
    u32 tagB = *(u32*)(arg1 + 0x4);
    *(u8**)(arg0 + 0x4) = arg1;
    *(u8**)(arg0 + 0x0) = arg1;
    *(s32*)(arg0 + 0x8) = arg2;
    *(u8**)(arg0 + 0x4) = arg1 + 8;
    if (tagA != 0x53473231u || tagB != 0x57493030u) {  // "SG21", "WI00"
        char buf[0x10C];
        s32 a0 = (s8)(u8)(tagA >> 24);
        s32 a1 = (s8)(u8)(tagA >> 16);
        s32 a2 = (s8)(u8)(tagA >> 8);
        s32 a3 = (s8)(u8)tagA;
        s32 b0 = (s8)(u8)(tagB >> 24);
        s32 b1 = (s8)(u8)(tagB >> 16);
        s32 b2 = (s8)(u8)(tagB >> 8);
        s32 b3 = (s8)(u8)tagB;
        SysSprintf(buf, gStrFileVersionError, a0, a1, a2, a3, b0, b1, b2, b3,
                   'S', 'G', '2', '1', 'W', 'I', '0', '0');
        return 0;
    }
    return 1;
}

// 0x8016B724
u8* fn_8016B724(u8* arg0, u8* arg1, s32 arg2) {
    *(s32*)(arg0 + 0x4) += 8;
    u8* tex = TextureRecord_ReadFromStream(arg1, arg0 + 0x4, arg2);
    if (tex != NULL && arg1 != NULL) {
        TextureOwner_ReleaseSlot(arg1, tex);
        s32 refs = *(s32*)(tex + 0x24) - 1;
        *(s32*)(tex + 0x24) = refs;
        if (refs == 0) TextureRelease(tex);
    }
    return tex;
}

// 0x801B4EA4
void fn_801B4EA4(u8* arg0, u8* arg1) {
    u8* obj = (*(VGetObjFn*)(*(u8**)arg0 + 0xC))(arg0);
    u8* sub = *(u8**)(arg0 + 0x4);
    *(u32*)(sub + 0x20) &= 0xFFFF7FFFu;
    if (arg1 == NULL) {
        if (obj != NULL) {
            u8* pa = *(u8**)(arg0 + 0x4);
            (*(VSetupFn*)(*(u8**)obj + 0x14))(obj, pa, arg0 + 0x8, pa + 0xC);
        }
    } else if (obj != NULL) {
        u8* pa = *(u8**)(arg0 + 0x4);
        (*(VSetupFn*)(*(u8**)obj + 0x14))(obj, pa, arg1, pa + 0xC);
    }
}

// 0x8011EDAC
s32 QuestLogBook_HasQuest(u8* arg0) {
    s32 id = fn_80222994(*(u8**)gSaveSystem);
    return id != -1;
}

// 0x8011F2FC
s32 QuestLogBook_HasNextQuestLocationString(u8* arg0) {
    return fn_80226C2C(*(u8**)gSaveSystem) != 0;
}

}  // extern "C"
