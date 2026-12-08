// Small functions from the miss703 draft batch (verified against the asm).
#include "game/clip_ring.h"
#include "types.h"
#include <math.h>
extern "C" {
#include "game/script_callbacks.h"
}
#include "engine/math.h"

typedef void (*Fn_PP)(void* out, void* in);              // slot 0x24: (out, in)

extern "C" {

s32  SaveGetQuestLevel(u8* s, u32 quest);
int  SysSprintf(char* buf, const char* fmt, ...);
void TextureRelease(void* tex);

void __register_global_object(void* obj, void (*dtor)(void*), void* handle);
void __construct_array(u8* obj, void (*cb)(void), void (*a)(void*, s32), s32 b, s32 c);
f64  fn_8033F1F4(f64 x);

s32  fn_80109A0C(void* h);
s32  IdNameRecord_Reset(void* h);
u8*  TextureLoadShared(const char* name);
u8*  SaveGetJournalMessage(u8* s, s32 a, s32 b);
s32  fn_80222994(u8* s);
u8*  fn_801483BC(s32 idx);

void fn_801F59A4(u8* a3);
u8*  fn_801F59B0(u8* p, s32 del);

extern u8* gGameDb;

extern u8  lbl_804DD140[];
extern u8* gSaveSystem;
extern const char* gQuestIconPrefix;
extern s32 lbl_805FB960;

extern f32 lbl_80600188;
extern f32 lbl_8060018C;
}

extern "C" {

// Small helper: drop one reference on a texture (+0x24) and release it at zero.
static void DraftTexUnref(u8* tex) {
    s32 rc = *(s32*)(tex + 0x24) - 1;
    *(s32*)(tex + 0x24) = rc;
    if (rc == 0) TextureRelease(tex);
}

// 0x8011EAC4
// Fills the quest-icon texture slot (+0x30) from the current quest record and counts the
// completed quests in the 3-entry list (+0x2C); +0x2B is the "has quest" flag.
void QuestLogBook_Open(u8* arg0) {
    char name[0x104];   // the original's buffer (frame 0x130, name at +0x24)
    u8* save;

    *(u8*)(arg0 + 0x2B) = 0;
    *(s32*)(arg0 + 0x2C) = 0;
    save = *(u8**)((u8*)&gSaveSystem);
    SaveGetJournalMessage(save, 1, 0);
    if (SaveGetQuestLevel(save, 0x16U) > 0) {
        *(u8*)(arg0 + 0x2B) = 1;
    }
    for (s32 i = 0; i < 3; i++) {
        if (*(u8*)(arg0 + 0x2B) != 0) {
            if (*(s32*)(SaveGetJournalMessage(save, i + 1, 0) + 0x8) != 0) {
                *(s32*)(arg0 + 0x2C) = *(s32*)(arg0 + 0x2C) + 1;
            }
        } else if (*(s32*)(SaveGetJournalMessage(save, 0, i) + 0x8) != 0) {
            *(s32*)(arg0 + 0x2C) = *(s32*)(arg0 + 0x2C) + 1;
        }
    }
    *(void**)(arg0 + 0x30) = NULL;
    if (fn_80222994(save) != -1) {
        s32 idx = fn_80222994(save);
        u8* table = *(u8**)(*(u8**)(gGameDb + 0xC) + 0x8508);
        u8* rec = table + idx * 0x1C;
        s8 icon = *(s8*)(rec + 0x18);
        if (icon != 0 && icon != -1) {
            SysSprintf(name, "%squest_icon_%03d", gQuestIconPrefix, (s32)icon);
            u8* tex = TextureLoadShared(name);
            if (tex == NULL) {
                SysSprintf(name, "%squest_icon_placeholder", gQuestIconPrefix);
                tex = TextureLoadShared(name);
            }
            *(u8**)(arg0 + 0x30) = tex;
        }
    }
}

// 0x8011FC60
// Releases the per-entry texture and handle slots of the (count at +0x9260) 0x3C-byte entries.
void RecipesBook_Close(u8* arg0) {
    s32 count = *(s32*)(arg0 + 0x9260);
    u8* p = arg0;
    for (s32 i = 0; i < count; i++, p += 0x3C) {
        u8* t = *(u8**)(p + 0x1C);
        if (t != NULL) {
            DraftTexUnref(t);
            *(u8**)(p + 0x1C) = NULL;
        }
        void* h = *(void**)(p + 0x20);
        if (h != NULL) {
            if (fn_80109A0C(h) == 0) {
                IdNameRecord_Reset(h);
            } else {
                DraftTexUnref((u8*)h);
            }
            *(void**)(p + 0x20) = NULL;
        }
        u8* t2 = *(u8**)(p + 0x38);
        if (t2 != NULL) {
            DraftTexUnref(t2);
            *(u8**)(p + 0x38) = NULL;
        }
        void* h2 = *(void**)(p + 0x3C);
        if (h2 != NULL) {
            if (fn_80109A0C(h2) == 0) {
                IdNameRecord_Reset(h2);
            }
            *(void**)(p + 0x3C) = NULL;
        }
        u8* t3 = *(u8**)(p + 0x44);
        if (t3 != NULL) {
            DraftTexUnref(t3);
            *(u8**)(p + 0x44) = NULL;
        }
        void* h3 = *(void**)(p + 0x48);
        if (h3 != NULL) {
            if (fn_80109A0C(h3) == 0) {
                IdNameRecord_Reset(h3);
            }
            *(void**)(p + 0x48) = NULL;
        }
    }
}

// 0x801F5830
// Clears the global state blocks at lbl_804DD140 and registers their destructors.
void fn_801F5830(void) {
    u8* b = lbl_804DD140;

    __construct_array(b, (void (*)(void))fn_801F59A4, (void (*)(void*, s32))0, 4, 0xA);

    *(s32*)(b + 0x28) = -1;
    *(s32*)(b + 0x30) = 0;
    *(u8*)(b + 0x34) = 0;
    *(s32*)(b + 0x38) = 0;
    *(u8*)(b + 0x40 + 0x94) = 0;
    *(s32*)(b + 0x40 + 0x98) = 0;
    for (u8* p = b + 0xE0; p < b + 0x400; p += 0xA0) {
        *(u8*)(p + 0x94) = 0;
        *(s32*)(p + 0x98) = 0;
    }

    u8* r6 = b + 0x40;
    *(s32*)(r6 + 0x3C4) = -1;
    *(s32*)(r6 + 0x3CC) = 0;
    *(u8*)(r6 + 0x3D0) = 0;
    *(s32*)(r6 + 0x3D4) = 0;
    *(s32*)(r6 + 0x3C0) = 0;

    u8* t1 = b + 0x428;
    *(void**)(t1 + 0x14) = t1 + 0x18;
    *(s32*)(t1 + 0x10) = 0x3C;
    *(s32*)(t1 + 0xC) = -1;
    *(s32*)(t1 + 0x8) = -1;
    *(s32*)(t1 + 0x4) = 0;
    __register_global_object(t1, (void (*)(void*))fn_801F59B0, b + 0x418);

    u8* t2 = b + 0xF450;
    *(s32*)(t2 + 0x10) = 0x3C;
    *(void**)(t2 + 0x14) = t2 + 0x18;
    *(s32*)(t2 + 0xC) = -1;
    *(s32*)(t2 + 0x8) = -1;
    *(s32*)(t2 + 0x4) = 0;
    __register_global_object(t2, (void (*)(void*))fn_801F59B0, b + 0xF440);

    *(s32*)(b + 0x1E468) = 0;
    *(s32*)(b + 0x1E46C) = 0;
    *(s32*)(b + 0x1E478) = 0;
    *(s32*)(b + 0x1E484) = 0;
    *(s32*)(b + 0x1E488) = 0;
    *(s32*)(b + 0x1E494) = 0;
    *(s32*)(b + 0x1E4A0) = -1;
    *(s32*)(b + 0x1E4A8) = 0;
    *(u8*)(b + 0x1E4AC) = 0;
    *(s32*)(b + 0x1E4B0) = 0;
    lbl_805FB960 = -1;
    *(u8*)(b + 0x1E4B8 + 0x94) = 0;
    *(s32*)(b + 0x1E4B8 + 0x98) = 0;
}

// 0x801F72F0
// Walks the segment list of the object at +0x4 (count at +0x14), sums the offsets of entries
// (ring buffer starting at +0x10) into arg1, averages them, and flags arg2 when the sum or any
// entry's weight exceeds 0.5. Returns 1 when there are segments.
s32 fn_801F72F0(u8* arg0, f32* arg1, s8* arg2) {
    u8* obj = fn_801483BC(*(s32*)(arg0 + 0x4));
    *arg2 = 0;
    s32 cnt = *(s32*)(obj + 0x14);
    if (cnt <= 0) {
        return 0;
    }
    for (s32 k = cnt - 1; k >= 0; k--) {
        u8* base = *(u8**)(obj + 0x4);
        s32 idx = (*(s32*)(obj + 0x10) + k) % *(s32*)(obj + 0xC);
        u8* e = base + idx * 0x84;
        f32 ax;
        f32 ay;
        f32 az;
        f32 wt;
        if (*(s32*)(arg0 + 0x9C) == 0) {
            ax = *(f32*)(e + 0xC);
            ay = *(f32*)(e + 0x10);
            az = *(f32*)(e + 0x14);
            wt = *(f32*)(e + 0x1C);
        } else {
            ax = *(f32*)(e + 0x68);
            ay = *(f32*)(e + 0x6C);
            az = *(f32*)(e + 0x70);
            wt = *(f32*)(e + 0x78);
        }
        if (wt > lbl_80600188) {
            *arg2 = 1;
        }
        arg1[0] = arg1[0] + ax;
        arg1[1] = arg1[1] + ay;
        arg1[2] = arg1[2] + az;
    }
    f32 fc = (f32)cnt;
    arg1[0] = arg1[0] / fc;
    arg1[1] = arg1[1] / fc;
    arg1[2] = arg1[2] / fc;
    f32 l2 = (arg1[0] * arg1[0]) + ((arg1[1] * arg1[1]) + (arg1[2] * arg1[2]));
    if (l2 > lbl_8060018C) {
        *arg2 = 1;
    }
    return 1;
}

}  // extern "C"
