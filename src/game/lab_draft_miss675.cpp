// Functions of src/game/draft_miss675.cpp that cannot share a file with the rest of lab.cpp: this file declares globals
// (u8* vs u8[], u32 vs s32, ...) the way the original grab-bag file did, and the code depends on it.
// Drafted functions (round 675): free-look camera update, lab part list builder, UI text/element
// updates (0x8019CF58, 0x801A05E4), collision dispatcher by shape type, recorded-path peak scan.
#include "engine/math.h"
#include "game/part.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void   BufferFree(void* p);                                                 // 0x801D4980
u32    strlen(const char* s);
void   StickRead(s32 channel, f32* x, f32* y);                              // 0x80147704
void   UISetText(void* el, const char* text, s32 mode);                     // 0x8019EFC8
BOOL   SavePartTierOwned(u8* s, u32 part, s32 tier);                        // 0x802241F0
BOOL   SavePartTierSeen(u8* s, u32 part, s32 tier);                         // progress.cpp
void   Camera_801458B0(f32* quat, f32* a, f32* b);                              // 0x801458B0
u8*    WiiInputHistory_Get(s32 idx);                                                // 0x801483BC
void*  PartLoadIconModel(PartDef* def, s32 a);                                    // 0x8011AE30
void*  PartTextGetString(u8* out, s32 idx, u8* end);                              // 0x8011AEE8
u8*    IngredientLoadInventoryIcon(s32 idx);                                                // 0x801189C4
u8*    SecondaryIngredientLoadInventoryIcon(s32 idx);                                                // 0x80118B1C
s32    fn_80109A0C(s32 id);                                                 // 0x80109A0C
s32    UIElement_Update(u8* arg0, f32 farg0);                                    // 0x8019B6CC (UI element base update)
s32    UIText_SubstituteText(void* el);                                               // 0x8019EB94
s32    UIText_WordWrap(void* el);                                               // 0x8019F5A8
void   UIText_BuildCharColours(void* el);                                               // 0x8019E27C
void   UIText_ParseColourTags(u8* el, f32 dt);                                         // 0x8019E838
u8*    UIRenderModule_TopMatrix(u8* obj);                                                // 0x80196B24 (top of the transform stack)
u8*    UIRenderModule_TopColor(u8* p);                                                // 0x80196C9C (current tint record)
s32    UIImage_SetVertexColours(u8* obj, f32* colors);                                   // 0x801A1238 (4 vertex colours)
void   ThrowRecognizer_FindPeak(u8* ring, u8* out);                                      // 0x801F76D4 (ring scan, fills 0x1C-byte result)
void*  MemAllocDefault(u32 size);                                           // 0x801D4650

void   Vec3Copy(Vec3* out, const Vec3* v);                                  // 0x80052640
void   Vec3Assign(Vec3* out, const Vec3* v);                                // 0x80053354
void   Vec3Sub(Vec3* out, const Vec3* a, const Vec3* b);                    // 0x80053370
f32    Vec3LengthSqOf(const Vec3* v);                                       // 0x80054A90
void   fn_80052638(void);                                                // 0x80052638 (empty leaf)
u8*    fn_801ADF4C(u8* a3);                                                 // 0x801ADF4C
u8*    fn_801ADF54(u8* a3);                                                 // 0x801ADF54
u8*    fn_801ADF5C(u8* a3);                                                 // 0x801ADF5C
u8*    fn_801ADF64(u8* a3);                                                 // 0x801ADF64
s32    fn_801AD47C(u8* a, u8* b, u8* c, u8* out, s32 flag, f32 margin);     // 0x801AD47C
s32    BoxBoxPenetration(u8* a, u8* ext, u8* rot, u8* b, u8* out, s32 flag, f32 margin);   // 0x801AD6AC
s32    SphereSphere_GetContact(u8* arg0, u8* arg1, u8* arg2, s32 arg3, u8* arg4, f32 farg0, f32 farg1);   // 0x801ADB44
s32    fn_801AE544(u8* arg0, u8* arg1, u8* arg2, f32 farg0, f32 farg1);     // 0x801AE544
s32    SegmentVsAabb(u8* p0, u8* p1, u8* center, u8* half, u8* out, f32 margin);   // 0x801AE9AC
s32    SegmentVsObb(u8* a, u8* b, u8* c, u8* h, u8* m, u8* out, f32 margin); // 0x801AEE84
s32    SweepSphereVsSphere(u8* c, u8* a, u8* b, u8* out, f32 r0, f32 r1); // 0x801AF770 (r7 is overwritten inside)
s32    RayVsSphere(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);   // 0x801C2C60
s32    RaySphereIntersect(f32 r, u8* a, u8* b, u8* c, s32* n, f32* pos, f32* dist);   // 0x801C3170

extern u8        gGame[];            // 0x803B53A0
extern u8        gScriptCtx[];     // 0x803C4298 (+0x38: pad channel)
extern u8*       gSaveSystem;       // 0x805FBBE0 (save block pointer)
extern u8        gRecipesBookTextureLoaded[];     // 0x805FB2B0
extern void*     gUiRenderModule;       // 0x805FB658 (global render object)
extern const char gEmptyString[];    // 0x805F8200 (empty string)
extern const char gStrNotFound[];    // 0x80354800 ("Not found")
extern const char gStrNotFoundUpper[];    // 0x8035480C ("NOT FOUND")

extern f32 lbl_805FEA88;             // 0x805FEA88 (0.0)
extern f32 lbl_805FEA8C;             // 0x805FEA8C (1.0)
extern f32 lbl_805FEAA8;             // 0x805FEAA8 (-pi)
extern f32 lbl_805FEAAC;             // 0x805FEAAC (+pi)
extern f32 lbl_805FEAB0;             // 0x805FEAB0 (0.8)
extern f32 lbl_805FEAB4;             // 0x805FEAB4 (-0.5)
extern f32 lbl_805FEAB8;             // 0x805FEAB8 (0.5)
extern f32 lbl_805FEABC;             // 0x805FEABC (-0.1)
extern f32 lbl_805FEAC0;             // 0x805FEAC0 (0.1)
extern f32 lbl_805FEAC4;             // 0x805FEAC4 (180.0)
extern f32 lbl_805FEAC8;             // 0x805FEAC8 (max pitch, degrees)
extern f32 lbl_805FEACC;             // 0x805FEACC (degrees to radians)
extern f32 lbl_805FEAD0;             // 0x805FEAD0 (90.0)
extern f32 lbl_805FEAD4;             // 0x805FEAD4 (-2pi)
extern f32 lbl_805FEAD8;             // 0x805FEAD8 (+2pi)
extern f32 lbl_805FEADC;             // 0x805FEADC (25.0)
extern f32 lbl_805FEAE0;             // 0x805FEAE0 (1.5)
extern f32 lbl_805FF998;             // 0x805FF998 (1/255)
extern f32 lbl_805FF99C;             // 0x805FF99C (255.0)
extern f32 lbl_806001AC;             // 0x806001AC (1.0)
extern f32 lbl_806001C0;             // 0x806001C0 (0.0)
}

extern "C++" f32 GetSign10(u8* p);   // 0x80013F70
struct StringTable;
extern "C++" StringTable* gStringTable;   // 0x805FB910
extern "C++" void* gStringTable2;         // 0x805FB90C
extern "C++" void* gScreenSets;           // 0x805FB654

typedef s32 (*UIVirtFn)(u8* self, s32 a);

// Wraps an angle: clamp to +-2pi, fold into +-pi, clamp again (as the camera code does inline).
static f32 WrapAngle(f32 v) {
    if (v < lbl_805FEAD4) v = lbl_805FEAD4;
    else if (v > lbl_805FEAD8) v = lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = v + lbl_805FEAD8;
    else if (v > lbl_805FEAAC) v = v - lbl_805FEAD8;
    if (v < lbl_805FEAA8) v = lbl_805FEAA8;
    else if (v > lbl_805FEAAC) v = lbl_805FEAAC;
    return v;
}

// Resolves a string id (bit 31 selects the secondary table); -1 gives "Not found".
static const char* StrLookup(s32 id) {
    if (id == -1) return gStrNotFound;
    u32 u = (u32)id;
    if ((u & 0x80000000u) != 0 && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x0);
        if (arr != NULL && (u & 0x7FFFFFFFu) < *(u32*)(t + 0xC)) return arr[u & 0x7FFFFFFFu];
        return gEmptyString;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x0);
    if (arr != NULL && u < *(u32*)(t + 0xC)) return arr[u];
    return gEmptyString;
}

// Same lookup through the second string array at +4 of each table; NULL when missing.
static const char* StrLookupAlt(u32 id) {
    if ((id & 0x80000000u) != 0 && gStringTable2 != NULL) {
        u8* t = (u8*)gStringTable2;
        const char** arr = *(const char***)(t + 0x4);
        if (arr != NULL && (id & 0x7FFFFFFFu) < *(u32*)(t + 0xC)) return arr[id & 0x7FFFFFFFu];
        return NULL;
    }
    u8* t = (u8*)gStringTable;
    const char** arr = *(const char***)(t + 0x4);
    if (arr != NULL && id < *(u32*)(t + 0xC)) return arr[id];
    return NULL;
}

// Replaces every CR/LF of the element's text (+0x170) with a space.
static void FlattenText(char* s) {
    while (*s != 0) {
        if (*s == 10 || *s == 13) *s = 0x20;
        s++;
    }
}

// Composes the element's 3x4 matrix at +0xF0 with the matrix m and writes the result to o.
static void ComposeMatrix(const u8* m, const u8* e, u8* o) {
    f32 m0 = *(f32*)(m + 0x00), m1 = *(f32*)(m + 0x04), m2 = *(f32*)(m + 0x08);
    f32 m3 = *(f32*)(m + 0x0C), m4 = *(f32*)(m + 0x10), m5 = *(f32*)(m + 0x14);
    f32 m6 = *(f32*)(m + 0x18), m7 = *(f32*)(m + 0x1C), m8 = *(f32*)(m + 0x20);
    f32 m9 = *(f32*)(m + 0x24), m10 = *(f32*)(m + 0x28), m11 = *(f32*)(m + 0x2C);
    f32 a0 = *(f32*)(e + 0xF0), a1 = *(f32*)(e + 0xF4), a2 = *(f32*)(e + 0xF8);
    f32 a3 = *(f32*)(e + 0xFC), a4 = *(f32*)(e + 0x100), a5 = *(f32*)(e + 0x104);
    f32 a6 = *(f32*)(e + 0x108), a7 = *(f32*)(e + 0x10C), a8 = *(f32*)(e + 0x110);
    f32 a9 = *(f32*)(e + 0x114), a10 = *(f32*)(e + 0x118), a11 = *(f32*)(e + 0x11C);
    *(f32*)(o + 0x00) = (m6 * a2) + ((m0 * a0) + (m3 * a1));
    *(f32*)(o + 0x04) = (m7 * a2) + ((m1 * a0) + (m4 * a1));
    *(f32*)(o + 0x08) = (m8 * a2) + ((m2 * a0) + (m5 * a1));
    *(f32*)(o + 0x0C) = (m6 * a5) + ((m0 * a3) + (m3 * a4));
    *(f32*)(o + 0x10) = (m7 * a5) + ((m1 * a3) + (m4 * a4));
    *(f32*)(o + 0x14) = (m8 * a5) + ((m2 * a3) + (m5 * a4));
    *(f32*)(o + 0x18) = (m6 * a8) + ((m0 * a6) + (m3 * a7));
    *(f32*)(o + 0x1C) = (m7 * a8) + ((m1 * a6) + (m4 * a7));
    *(f32*)(o + 0x20) = (m8 * a8) + ((m2 * a6) + (m5 * a7));
    *(f32*)(o + 0x24) = m9 + ((m6 * a11) + ((m0 * a9) + (m3 * a10)));
    *(f32*)(o + 0x28) = m10 + ((m7 * a11) + ((m1 * a9) + (m4 * a10)));
    *(f32*)(o + 0x2C) = m11 + ((m8 * a11) + ((m2 * a9) + (m5 * a10)));
}

// Copies the element's 12 matrix floats (+0xF0) to o.
static void CopyMatrix(const u8* e, u8* o) {
    for (s32 i = 0; i < 12; i++) *(f32*)(o + i * 4) = *(f32*)(e + 0xF0 + i * 4);
}

extern "C" {


// 0x8011F5DC
// Builds the lab part-list rows (stride 0x3C at the list base, count at +0x9260) from the part
// catalog: every part/tier the save has seen that passes the two category filters (+0xA650 and
// +0xA654) gets an icon, names, and (if owned) its enhancement icon and name.
void RecipesBook_Open(u8* p) {
    *(s32*)(p + 0x9260) = 0;
    *(s32*)(p + 0x925C) = 0;
    *(s32*)(p + 0xA684) = 0;
    if (*(s32*)(p + 0xA64C) == -1) {
        *(s32*)(p + 0xA650) = 3;
        *(s32*)(p + 0xA654) = 5;
    }
    *(s32*)(p + 0x8) = 5;
    *(s32*)(p + 0xA648) = 0;
    gRecipesBookTextureLoaded[0] = 0;
    s32 filter = *(s32*)(p + 0xA654);
    *(s32*)(p + 0xA688) = -1;
    *(s32*)(p + 0x4) = filter;
    if (filter == 5) {
        *(s32*)(p + 0x4) = 1;
    } else if (filter < 3) {
        *(s32*)(p + 0x4) = filter + 2;
    } else {
        *(s32*)(p + 0x4) = filter + 1;
    }

    for (s32 part = 0; part < 0x9C; part++) {
        for (u32 tier = 1; tier <= 4; tier++) {
            if (SavePartTierSeen(gSaveSystem, (u32)part, (s32)(u8)tier) == 0) continue;

            u8* entry = *(u8**)(gGameDb->data + 0x6C18) + part * 0x24;
            u32 partKey = *(u32*)(entry + 0x0);
            s32 entryKind = *(s32*)(entry + 0x8);
            s32 iconIdx = *(s32*)(entry + 0x10);
            s32 entryAux = *(s32*)(entry + 0x14);
            s32 defIndex = *(s32*)(entry + 0x20);
            PartDef def;
            PartDbGetDef(&def, gGameDb, defIndex);
            PartDef copy = def;

            s32 kindFilter = *(s32*)(p + 0xA650);
            if (kindFilter != 3 && entryKind != kindFilter) continue;
            s32 slotFilter = *(s32*)(p + 0xA654);
            if (slotFilter != 5 && copy.slot != slotFilter) {
                if ((u32)(copy.slot - 2) > 1u) continue;
                if (slotFilter != 2 && slotFilter != 3) continue;
            }

            u8* row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(void**)(row + 0x24) = PartTextGetString((u8*)&copy, (s32)(u8)tier, (u8*)&copy + 0x4C);
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(f32*)(row + 0x54) = (f32)(u8)tier;
            *(void**)(row + 0x20) = PartLoadIconModel(&copy, 0);
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(s32*)(row + 0x28) = copy.discipline;
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(s32*)(row + 0x2C) = copy.slot;
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(s32*)(row + 0x30) = part;
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(s32*)(row + 0x34) = defIndex;

            u8* nameRec = *(u8**)(gGameDb->data + 0x4F00) + iconIdx * 0x10;
            u32 nameHash = *(u32*)(nameRec + 0x4);
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(u8**)(row + 0x3C) = IngredientLoadInventoryIcon(iconIdx);
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            if (fn_80109A0C((s32)(intptr_t)*(u8**)(row + 0x3C)) != 0) {  // lint:ok id slot, see fn_80109A0C
                row = p + *(s32*)(p + 0x9260) * 0x3C;
                *(u8**)(row + 0x38) = *(u8**)(row + 0x3C);
                row = p + *(s32*)(p + 0x9260) * 0x3C;
                *(u8**)(row + 0x3C) = NULL;
            }
            const char* text = StrLookup(TextIdFromHash(nameHash));
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            *(const char**)(row + 0x40) = text;

            // Find the enhancement record (stride 0x18) matching this entry and tier.
            s32 found = -1;
            s32 count = *(s32*)(gGameDb->data + 0x532C);
            for (s32 k = 0; k < count; k++) {
                u8* rec = *(u8**)(gGameDb->data + 0x5328) + k * 0x18;
                if (*(s32*)(rec + 0xC) == entryKind && *(s32*)(rec + 0x8) == entryAux &&
                    (s8)*(u8*)(rec + 0x13) == (s32)(u8)tier) {
                    found = k;
                    break;
                }
            }
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            if (found != -1) {
                *(s32*)(row + 0x50) = SavePartTierOwned(gSaveSystem, partKey, (s32)(u8)tier);
            } else {
                *(s32*)(row + 0x50) = 0;
            }
            row = p + *(s32*)(p + 0x9260) * 0x3C;
            if (*(s32*)(row + 0x50) != 0) {
                u8* rec = *(u8**)(gGameDb->data + 0x5328) + found * 0x18;
                s32 enhId = *(s32*)(rec + 0x0);
                u32 enhHash = *(u32*)(rec + 0x4);
                *(u8**)(row + 0x48) = SecondaryIngredientLoadInventoryIcon(enhId);
                row = p + *(s32*)(p + 0x9260) * 0x3C;
                if (fn_80109A0C((s32)(intptr_t)*(u8**)(row + 0x48)) != 0) {  // lint:ok id slot, see fn_80109A0C
                    row = p + *(s32*)(p + 0x9260) * 0x3C;
                    *(u8**)(row + 0x44) = *(u8**)(row + 0x48);
                    row = p + *(s32*)(p + 0x9260) * 0x3C;
                    *(u8**)(row + 0x48) = NULL;
                }
                const char* enhText = StrLookup(TextIdFromHash(enhHash));
                row = p + *(s32*)(p + 0x9260) * 0x3C;
                *(const char**)(row + 0x4C) = enhText;
            } else {
                *(u8**)(row + 0x44) = NULL;
            }
            *(s32*)(p + 0x9260) = *(s32*)(p + 0x9260) + 1;
        }
    }
}


// Clamps a colour channel (scaled by 255) to 0..255.
static s32 ClampByteCh(s32 v) {
    if (v < 0) return 0;
    if (v > 0xFF) return 0xFF;
    return v;
}



// Result of ThrowRecognizer_FindPeak (peak scan over a ring of floats), 0x1C bytes.
struct RingScan {
    s32 i0;
    f32 f4;
    s32 i8;
    s32 iC;
    f32 f10;
    s32 i14;
    f32 f18;
};

// Fetches the track point `idx` (stride 0x84, ring of capacity +0xC starting at +0x10) into v[5]
// (x, y, z, w, extra): fields +0xC..+0x1C normally, +0x68..+0x78 when the mode at +0x98 is set.
static void TrackPoint(u8* q, s32 idx, s32 mode, f32* v, u8** recOut) {
    s32 cap = *(s32*)(q + 0xC);
    u8* rec = *(u8**)(q + 0x4) + (((*(s32*)(q + 0x10) + idx) % cap) * 0x84);
    if (mode == 0) {
        v[0] = *(f32*)(rec + 0xC);
        v[1] = *(f32*)(rec + 0x10);
        v[2] = *(f32*)(rec + 0x14);
        v[3] = *(f32*)(rec + 0x18);
        v[4] = *(f32*)(rec + 0x1C);
    } else {
        v[0] = *(f32*)(rec + 0x68);
        v[1] = *(f32*)(rec + 0x6C);
        v[2] = *(f32*)(rec + 0x70);
        v[3] = *(f32*)(rec + 0x74);
        v[4] = *(f32*)(rec + 0x78);
    }
    if (recOut != NULL) *recOut = rec;
}


}  // extern "C"
