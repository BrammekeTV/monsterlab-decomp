#include "types.h"

extern "C++" void* gScreenSets;                                 // 0x805FB654

extern "C" {

void* ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
void* UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC
u8*   fn_8006FBDC(void);
s32   fn_8006FBFC(u8* obj);
u8*   XSpiritDrumSongReader_GetRowEvents(u8* list, s32 idx);                           // leaf file declares u32 return; asm returns a pointer
u8*   MidiEventList_Get(u8* p, s32 idx);
void  fn_80076584(u8* mgr, s32 idx, u8* item);                  // 0x80076584
void  fn_800765D0(u8* mgr, s32 idx);                            // 0x800765D0

int   SysSprintf(char* buf, const char* fmt, ...);
u8*   SharedTexture_FindOrRegister(char* name, s32 flags);                       // 0x801094F4

u8*   fn_8019BF64(u8* widget, u32 hash);                        // 0x8019BF64

extern const char* gQuestIconPrefix;    // string prefix pointer
extern const char  lbl_8036D2E4[];  // format string
extern const char  lbl_8036D2F8[];  // format string

extern f32 lbl_805FB168;
extern f32 lbl_805FDEB4;
extern f32 lbl_805FDEB8;

}

extern "C" {

// 0x80077948
// For each of the 4 groups under p+0x1C, pushes every entry through fn_80076584 when the manager is ready.
void fn_80077948(u8* p) {
    u8* mgr = fn_8006FBDC();
    if (mgr == NULL || fn_8006FBFC(mgr) != 1) {
        return;
    }
    for (u32 i = 0; i < 4U; i++) {
        u8* list = XSpiritDrumSongReader_GetRowEvents(*(u8**)(p + 0x1C), (s32)i);
        s32 n = *(s32*)(list + 0x1000);
        for (u32 j = 0; j < (u32)n; j++) {
            fn_80076584(mgr, (s32)i, MidiEventList_Get(list, (s32)j));
        }
    }
}

// 0x800779F4
// Same walk as fn_80077948 over the group list at p+0x20, calling fn_800765D0 per entry.
void fn_800779F4(u8* p) {
    u8* mgr = fn_8006FBDC();
    if (mgr == NULL || fn_8006FBFC(mgr) != 1) {
        return;
    }
    for (u32 i = 0; i < 4U; i++) {
        u8* list = XSpiritDrumSongReader_GetRowEvents(*(u8**)(p + 0x20), (s32)i);
        s32 n = *(s32*)(list + 0x1000);
        for (u32 j = 0; j < (u32)n; j++) {
            fn_800765D0(mgr, (s32)i);
        }
    }
}

// 0x800A7960
// Writes lbl_805FDEB4 + lbl_805FDEB8 * lbl_805FB168 to the float at the fourth argument.
s32 fn_800A7960(void* a0, void* a1, void* a2, f32* out) {
    *out = lbl_805FDEB4 + lbl_805FDEB8 * lbl_805FB168;
    return 0;
}

// 0x8011ED38
// Builds "quest_icon_<n>" (falls back to the placeholder name) and looks it up.
u8* QuestLoadIcon(s32 arg0) {
    char name[0x100];
    SysSprintf(name, lbl_8036D2E4, gQuestIconPrefix, (s32)(s8)arg0);
    u8* r = SharedTexture_FindOrRegister(name, 0);
    if (r == 0) {
        SysSprintf(name, lbl_8036D2F8, gQuestIconPrefix);
        r = SharedTexture_FindOrRegister(name, 0);
    }
    return r;
}

// 0x80121440
// Packs four byte channels into the word at +8: a in the top byte, then b, c, d.
void fn_80121440(u8* obj, s32 a, s32 b, s32 c, s32 d) {
    *(u32*)(obj + 0x8) = ((u32)(u8)a << 24) | ((u32)(u8)b << 16) | ((u32)(u8)c << 8) | (u32)(u8)d;
}

// 0x80198E68
// Finds a widget by hash in the current screen set's list (+0x40, count +0x60), else checks the set's root widget at +0x7C.
void* ScreenSet_FindScreen(void* set, u32 hash) {
    u8* sets = (u8*)ScreenSetsCurrent(gScreenSets);
    u8* found = NULL;
    s32 count = *(s32*)(sets + 0x60);
    for (s32 i = 0; i < count; i++) {
        found = (u8*)UIWidgetFindChild(*(void**)(sets + 0x40 + i * 4), hash);
        if (found != NULL) {
            break;
        }
    }
    if (found == NULL) {
        u8* w = *(u8**)((u8*)gScreenSets + 0x7C);
        if (w != NULL) {
            if (hash != *(u32*)w) {
                w = fn_8019BF64(w, hash);
            }
            found = w;
        }
    }
    return found;
}

}  // extern "C"
