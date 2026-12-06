// Functions of src/game/draft_miss213.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Drafted functions in 0x800D..0x8012: spline segment builders, ring-buffer helpers, misc.
#include "types.h"
#include "engine/math.h"
#include "game/character.h"
#include <math.h>
#include <string.h>

struct StringTable;  // layout: strings pointer at +0, count at +0xC
extern "C++" StringTable* gStringTable;  // 0x805FB910

extern "C" {
void* MemAllocDefault(u32 size);  // 0x801D4650
extern f32 lbl_805FE794;  // initial "distance" (large)
extern f32 lbl_805FE79C;  // 1.0f
extern f32 lbl_805FEB04;  // 1.0f
extern f32 lbl_805FEB0C;  // 0.0f
void QuatGetAxisXY(const Quat* q, Vec3* out);  // 0x801453BC
Vec3 fn_80124610(u8* a, f32* b);               // 0x80124610

void CharacterSetInCombat(Character* c, BOOL on);  // 0x8004D2B8
void WorldPreUpdate(void* world);
void LimbRelease(u8* p);
void CharacterSetLimb(u8* p, s32 idx, void* elem);
void CharacterSetMonster(u8* c, u8* monster);
void* CharacterBuildFighter(void* c, s32 a, s32 b);
void CharacterResolveLimbHandle(u8* p, s32 idx);
u8* fn_8004EDD0(u8* obj, s32 flag, s32 a2);
void* LimbCreateSlot(void* id, void* part);
s32 fn_801A3010(void* obj, void* data);  // 0x801A3010
extern u8 gWorldState[];
extern s32 lbl_803C4E28[];
extern s32 lbl_805FB034;
extern s32 lbl_805FB038;
extern u8* lbl_805FBBE0;

s32 TextIdFromHash(u32 hash);  // 0x80120D34
int SysSprintf(char* buf, const char* fmt, ...);  // 0x80142EFC
u32 fn_80143974(s32 seed, void* data, u32 len);
u32 fn_8022CD34(u8* s, s32 idx);  // 0x8022CD34
void UIText_SetString(u32 hash, const char* text);  // 0x80190E48
void UIText_SetString_Int(u32 hash, s32 value);
void UIElement_SetVisibleFlag(u32 hash, BOOL on);
extern void* gStringTable2;
extern u8* gGameDb;
extern const char lbl_80354800[];  // "Not found"
extern const char lbl_8035480C[];  // "NOT FOUND"
extern const char lbl_805F8200[];  // ""
extern const char lbl_805F8F80[];  // slot name format
extern const char lbl_8036D290[];  // "min:sec" time format

typedef void (*VCamFn213)(u8* self);
typedef void (*VMtxFn213)(u8* self, f32* out);
typedef void* (*VObjFn213)(u8* self);

u32 WasButtonPressed(u32 button);
u32 WasEntityDrawnLastFrame(void* e);
void* Session_800E60BC(void);
u8* Session_800E5684(u8* p);
u8* Session_800E4D7C(u32 a0);
void fn_8016F854(f32* out, void* view, void* pos);
void fn_8018D68C(f32* out, void* sets);
f32  PortPointer3DScale(void);   // PC port (port_gfx_d3d11.cpp)
extern "C" int PortModRoomsTick(void);           // PC port: mod hotspots (port_modrooms.cpp)
extern "C" int PortModRoomsHideEntities(void);
extern "C" int PortModRoomsPick(void* view, const f32* center, const f32* dir, f32 entityDist);
void fn_800DB370(void* cam, f32* a, f32* b, f32* c);
void* GameFlow_801DA758(void* v);
void EventSend(void* mgr, void* target, void* from, u32 event, int a, int b, int c, int d);  // 0x801BA190
void WorldSendEvent(void* world, s32 id, int a, int b, int c);  // 0x800D87EC
void CameraSetMatrix(void* camera, const f32 mtx[3][4]);  // 0x801D6814
void fn_80009840(u8* p);
void WorldResetQueues(void* world);
void* SirLoad(void* loader, const char* path, void* dst, u32 size, s32 flags);  // 0x801E6138
BOOL LabBooks_801E6BD0(u8* obj, u32* handle);
u32 fn_801D3A84(s32 n);
u8* GetGlobalSettings(void);
void SessionBegin(void* session);
BOOL GetOptionsBrightness(void);
void SetOptionsBrightnessTmp(BOOL v);
u8* fn_8015EC9C(u8* tbl, f32 a, f32 b);
void fn_80107120(void);
void fn_800D8604(void* world);
void WorldUnloadLevel(u8* w);
void fn_80132FE4(u8* w);
void fn_801F5414(u8* p);
BOOL fn_801F5220(void);
u32 fn_80129928(void);
void fn_8012A790(void* dst, void* src);
void fn_80129CC8(u8* p);
void* fn_8012F62C(void* tbl, s32 idx);
void* fn_8012F63C(void* tbl, s32 idx);
u8* fn_8012A748(u8* g);
u8* fn_8012A754(u8* w);
void fn_8012A75C(u8* p, u32 bits);
void fn_8012A76C(u8* p, u32 bits);
void fn_8012A77C(u32 a, u32 b);
u8* fn_8012A780(u8* g);
void fn_8012A79C(u8* a, u8* b);
void fn_8012847C(u8* o, u32 flags);
void fn_8012CDF8(u8* p);
extern "C++" void* gScreenSets;  // 0x805FB654
extern "C++" u32* gZoneBase;     // 0x803C7434
extern "C++" void* gEventMgr;
extern u8 gGame[];
extern u8 gIdPool[];
extern s32 gScreenWidth;
extern s32 gScreenHeight;
extern u8 gFlag805FB948;
extern f32 lbl_805FEE98;  // 0.0f
extern f32 lbl_805FEE9C;  // 0.5f
extern f32 lbl_805FEEA0;  // 1.0f
extern u8 lbl_803C4298[];
extern u8 lbl_8047C640[];
extern u8 lbl_8040D500[];
extern void* lbl_805FB5F8;
extern u8 lbl_805FB1A1;
extern s8 lbl_805FB210;
extern s32 lbl_805F95F8;
extern u8 lbl_805FB2F3;
extern "C++" u8 sWorldReady;       // 0x805FB2F0
extern "C++" u8 sReadyPending;     // 0x805FB2F1 (static in world_update.cpp)
extern "C++" u8 sReadyRequested;   // 0x805FB2F2 (static in world_update.cpp)
extern "C++" u8 sWorldSuspended;   // 0x805FB2F4 (static in world_update.cpp)
extern "C++" u32 sLoadFrames;      // 0x805FB2F8 (static in world_update.cpp)
extern const char lbl_805F8FEC[];
extern const char lbl_805F8FF4[];
static const u32 kHashMechanist213 = 0xA2C2A850u;  // "mechanist"

s32 PointInBox(u8* zone, u8* box, u8* pos);
void RayQueryInit(u8* q);  // 0x801B11DC
extern "C++" s32 gZoneResourceSize;  // 0x805FB94C
extern u8 lbl_80383A88[];  // vtable
extern u8 lbl_80383A38[];  // vtable
extern u8 lbl_80383B18[];  // vtable
extern u8 lbl_803839F0[];  // vtable
extern u8 lbl_80383AD0[];  // vtable

typedef void (*VCall213)(u8* self, s32 arg);

static f32 Sqrt213(f32 v) { return v <= 0.0f ? 0.0f : sqrtf(v); }

// Ring buffer of 0x1C-byte spline segments at owner+0xAF8: flag at +0, tail at +8, head at +0xC,
// capacity at +0x10, data pointer at +0x14.
static u8* Ring213Entry(u8* o, s32 idx) {
    s32 cap = *(s32*)(o + 0xB08);
    if (idx < 0 || !(idx < cap)) return NULL;
    s32 lo = *(s32*)(o + 0xB00);
    s32 hi = idx;
    s32 x = idx;
    if (idx < lo) {
        x = idx + cap;
        hi = idx + cap;
    }
    if (lo > x || x > hi) return NULL;
    return *(u8**)(o + 0xB0C) + idx * 0x1C;
}

// Appends a segment slot: advances the head, returns the new slot (NULL when the ring is full).
static u8* Ring213Push(u8* o) {
    s32 tail = *(s32*)(o + 0xB00);
    s32 nh = (*(s32*)(o + 0xB04) + 1) % *(s32*)(o + 0xB08);
    if (tail == nh) return NULL;
    *(s32*)(o + 0xB04) = nh;
    if (tail < 0) {
        *(s32*)(o + 0xB00) = nh;
        *(s32*)(o + 0xAF8) = 1;
    }
    return Ring213Entry(o, *(s32*)(o + 0xB04));
}





// 0x80117430
// Per-frame step of the character-swap sequence (owner at +0x28 holds up to 5 limb slots). Once
// all swap flags are set and no slot is mid-load (ids at +0xC6C.. are 0 or >= 1000), detaches the
// limbs, picks the new monster record and sends the owner event 0x1A. When every flag is set the
// limbs are re-created from the loaded ids, combat mode is entered and the flags are cleared.
void LabBooks_80117430(u8* self) {
    if (*(s32*)(self + 0x38) == 0 && *(s32*)(self + 0x3C) == 0) {
        s32 ok = 1;
        for (s32 i = 0; i < lbl_805FB034; i++) {
            if (lbl_803C4E28[i] == 0) ok = 0;
        }
        if (ok != 0) {
            u8* ch = *(u8**)(self + 0x28);
            for (s32 i = 0; i < 5; i++) {
                u32 v = *(u32*)(ch + 0xC6C + i * 4);
                if (v != 0 && v < 0x3E8u) ok = 0;
            }
        }
        if (ok != 0) {
            u8* ui = *(u8**)(self + 0x24);
            if (ui != NULL) {
                fn_801A3010(ui, NULL);
                ui = *(u8**)(self + 0x24);
                (*(VCall213*)(*(u8**)(ui + 0x138) + 0x30))(ui, 0x1A);
            }
            for (s32 i = 0; i < 5; i++) {
                u8* limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                CharacterSetLimb(*(u8**)(self + 0x28), i, NULL);
                LimbRelease(limb);
            }
            u8* mon = *(u8**)(lbl_805FBBE0 + *(s32*)(self + 0x2C) * 4 + 0xA30);
            *(u8**)(self + 0x20) = mon;
            if (mon != NULL) {
                CharacterSetMonster(*(u8**)(self + 0x28), mon);
                CharacterBuildFighter(*(u8**)(self + 0x28), 1, 0);
                lbl_805FB038 = 5;
            }
            *(s32*)(self + 0x30) = *(s32*)(self + 0x2C);
        }
    }
    if (*(u8**)(self + 0x24) == NULL) return;
    WorldPreUpdate(gWorldState);
    for (s32 i = 0; i < lbl_805FB034; i++) {
        if (lbl_803C4E28[i] == 0) return;
    }
    for (s32 i = 0; i < 5; i++) {
        CharacterResolveLimbHandle(*(u8**)(self + 0x28), i);
        u8* ch = *(u8**)(self + 0x28);
        void* id = *(void**)(ch + i * 4 + 0xC6C);
        if (id != NULL) {
            u8* part = (u8*)LimbCreateSlot(id, *(void**)(*(u8**)(self + 0x20) + i * 4 + 4));
            if (part != NULL) {
                CharacterSetLimb(*(u8**)(self + 0x28), i, NULL);
                CharacterSetLimb(*(u8**)(self + 0x28), i, part);
                u8* limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                if (limb != NULL) {
                    fn_8004EDD0(limb, 0, 0);
                    limb = *(u8**)(*(u8**)(self + 0x28) + i * 4 + 0xC50);
                    *(u32*)(limb + 0x15C) |= 0x400000;
                }
            }
            *(void**)(*(u8**)(self + 0x28) + i * 4 + 0xC6C) = NULL;
        }
    }
    if (*(s32*)(self + 0x38) == 0) {
        u8* ui = *(u8**)(self + 0x24);
        if (ui != NULL) {
            fn_801A3010(ui, *(u8**)(self + 0x28));
            ui = *(u8**)(self + 0x24);
            (*(VCall213*)(*(u8**)(ui + 0x138) + 0x2C))(ui, 0x18);
            *(s32*)(self + 0x50) = 3;
        }
        CharacterSetInCombat(*(Character**)(self + 0x28), 1);
    }
    if (*(s32*)(self + 0x50) > 0) {
        s32 n = *(s32*)(self + 0x50) - 1;
        *(s32*)(self + 0x50) = n;
        if (n == 0) {
            u8* ui = *(u8**)(self + 0x24);
            (*(VCall213*)(*(u8**)(ui + 0x138) + 0x2C))(ui, 2);
        }
    }
    for (s32 i = 0; i < lbl_805FB034; i++) lbl_803C4E28[i] = 0;
    lbl_805FB034 = 0;
    if (*(s32*)(self + 0x2C) == *(s32*)(self + 0x30)) {
        *(s32*)(self + 0x38) = 1;
        lbl_805FB038 = 0;
    }
}

// Name/value pair gathered for the records screens.
struct Pair213 {
    const char* name;
    s32 val;
};

// String for a text id (same lookup as UIText_SetString_TextID): high bit selects the second table.
static const char* TextFor213(s32 id) {
    if (id == -1) return lbl_80354800;
    if (((u32)id & 0x80000000u) && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x0);
        u32 idx = (u32)id & 0x7FFFFFFFu;
        if (arr != NULL && idx < *(u32*)(t + 0xC)) return arr[idx];
        return lbl_805F8200;
    }
    u8* t = (u8*)gStringTable;
    const char** strings = *(const char***)t;
    if (strings != NULL && (u32)id < *(u32*)(t + 0xC)) return strings[(u32)id];
    return lbl_805F8200;
}

static void Swap213(Pair213* a, Pair213* b) {
    Pair213 t = *a;
    *a = *b;
    *b = t;
}

// Sorts n pairs by name (strcmp, ascending): median-of-3 quicksort on ranges larger than 4 with an
// explicit range stack, then a min-of-first-5 pass and an insertion pass (inlined std::sort).
static void SortPairs213(Pair213* base, s32 n) {
    if (n <= 1) return;
    if ((u32)n > 4u) {
        Pair213* lo = base;
        Pair213* hi = base + n - 1;
        Pair213* stkLo[32];
        Pair213* stkHi[32];
        s32 d = 0;
        for (;;) {
            Pair213* mid = lo + ((hi - lo) >> 1);
            if (strcmp(mid->name, lo->name) < 0) Swap213(mid, lo);
            if (strcmp(hi->name, mid->name) < 0) {
                Swap213(hi, mid);
                if (strcmp(mid->name, lo->name) < 0) Swap213(mid, lo);
            }
            Pair213* l = lo + 1;
            Pair213* r = hi - 1;
            do {
                while (strcmp(l->name, mid->name) < 0) l++;
                while (strcmp(mid->name, r->name) < 0) r--;
                if (l < r) {
                    Swap213(l, r);
                    if (mid == l) mid = r;
                    else if (mid == r) mid = l;
                    l++;
                    r--;
                } else if (l == r) {
                    l++;
                    r--;
                    break;
                }
            } while (l <= r);
            s32 leftN = (s32)(r - lo);
            s32 rightN = (s32)(hi - l);
            if (leftN > 4) {
                if (rightN <= 4) {
                    hi = r;
                } else if (leftN > rightN) {
                    stkLo[d] = lo;
                    stkHi[d] = r;
                    d++;
                    lo = l;
                } else {
                    stkLo[d] = l;
                    stkHi[d] = hi;
                    d++;
                    hi = r;
                }
            } else if (rightN <= 4) {
                if (d == 0) break;
                d--;
                lo = stkLo[d];
                hi = stkHi[d];
            } else {
                lo = l;
            }
        }
    }
    Pair213* last = base + n - 1;
    Pair213* lim = base + 4;
    if (lim > last) lim = last;
    Pair213* min = base;
    for (Pair213* p = base + 1; p <= lim; p++) {
        if (strcmp(p->name, min->name) < 0) min = p;
    }
    if (min != base) Swap213(min, base);
    for (Pair213* p = base + 1; p <= last; p++) {
        const char* key = p->name;
        Pair213* q = p - 1;
        while (strcmp(key, q->name) < 0) q--;
        q++;
        if (q != p) {
            Pair213 k = *p;
            for (Pair213* m = p; m > q; m--) *m = *(m - 1);
            *q = k;
        }
    }
}

static const s32 kSeedA213 = (s32)0xF9F39258u;
static const s32 kSeedB213 = (s32)0xEA239A84u;








// Number of world slots: the sum of the 13 counters in the global settings block (0x34..0x64).
static s32 SlotCount213(void) {
    u8* gs = GetGlobalSettings();
    return *(s32*)(gs + 0x4C) + *(s32*)(gs + 0x34) + *(s32*)(gs + 0x50) + *(s32*)(gs + 0x54) +
           *(s32*)(gs + 0x58) + *(s32*)(gs + 0x5C) + *(s32*)(gs + 0x60) + *(s32*)(gs + 0x64) +
           *(s32*)(gs + 0x38) + *(s32*)(gs + 0x3C) + *(s32*)(gs + 0x40) + *(s32*)(gs + 0x44) +
           *(s32*)(gs + 0x48);
}

// Zone record for zone id z, or NULL: ids 1..count come from the world's zone table; ids above
// the first counter (+0x68) up to the last category range map into the same table
// (the original tests four consecutive id ranges, which together form one range).
static u8* ZoneRecord213(s32 z) {
    u8* world = *(u8**)gWorldState;
    if (z > 0 && z <= *(s32*)(world + 4)) return *(u8**)(world + 0x1A4) + z * gZoneResourceSize;
    u8* gs = GetGlobalSettings();
    s32 s68 = *(s32*)(gs + 0x68);
    s32 s6c = *(s32*)(gs + 0x6C);
    s32 s70 = *(s32*)(gs + 0x70);
    s32 s74 = *(s32*)(gs + 0x74);
    s32 s78 = *(s32*)(gs + 0x78);
    s32 s7c = *(s32*)(gs + 0x7C);
    s32 s80 = *(s32*)(gs + 0x80);
    s32 s84 = *(s32*)(gs + 0x84);
    s32 s88 = *(s32*)(gs + 0x88);
    s32 s1 = s68 + s6c + s70 + s74 + s78 + s7c;
    // [s68+1, s1], [s1+1, s1+s80], [s1+s80+1, +s84], [.., +s88]
    if (s68 + 1 <= z && z <= s1 + s80 + s84 + s88) {
        return *(u8**)(world + 0x1A4) + z * gZoneResourceSize;
    }
    return NULL;
}



}  // extern "C"
