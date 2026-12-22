// Misc decompiled functions: audio SoundAt, lab/UI helpers, EulerToQuat, lightning, ...
#include <stdint.h>
#include "game/fp_convert.h"

#include "types.h"
#include "game/part.h"
#include "engine/math.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

u8* InventoryIcon_Lookup(u8* rec);                                       // 0x801186FC
BOOL SavePartTierSeen(u8* s, u32 part, s32 tier);               // progress.cpp
void* LabUI_GetPartIconTexture(void* def, s32 flag);                         // 0x8011AD88
void EntryComputeRequiredRank(u8* e);                           // monster.cpp
s32 LabExperimentGrade(u8* lab);                                // lab_object.cpp

}

extern void* gLab;                                              // 0x805FBBC8
extern u8 gIngredientPickFirst[];                                       // 0x803E6B28 (list entry record: +0 kind, +4 index)
extern u8 gIngredientPickSecond[];                                       // 0x803E6B34 (list entry record: +0 kind, +4 index)
extern u16 lbl_805FB268;                                        // 0x805FB268
extern s32 gIngredientExperimentGrade;                                        // 0x805F8F24
extern s32 gIngredientKeyTextId;                                        // 0x805FB26C
extern s32 gIngredientSecondaryTextId;                                        // 0x805FB270
extern s32 gIngredientPartTextId;                                        // 0x805FB274
extern s32 lbl_805FB278;                                        // 0x805FB278
extern s32 gIngredientKeyIcon;                                        // 0x805FB27C
extern s32 gIngredientSecondaryIcon;                                        // 0x805FB280
extern void* gIngredientPartIcon;                                      // 0x805FB284
extern s32 lbl_805FB288;                                        // 0x805FB288
extern u8* gSaveSystem;                                        // 0x805FBBE0 (save block pointer)

extern "C" {

// 0x8011A04C
// Rebuilds the lab info-panel state for the selected list entries (a part at gIngredientPickFirst and
// an experiment at gIngredientPickSecond): name text ids, icons, grade, quality percentage, tier text.
void IngredientSelection_Refresh(void) {
    lbl_805FB268 = 0;
    gIngredientExperimentGrade = -1;
    gIngredientKeyTextId = 0;
    gIngredientSecondaryTextId = 0;
    gIngredientPartTextId = 0;
    lbl_805FB278 = 0;
    gIngredientKeyIcon = 0;
    gIngredientSecondaryIcon = 0;
    gIngredientPartIcon = NULL;
    lbl_805FB288 = 0;
    s32 idxA = *(s32*)(gIngredientPickFirst + 4);
    if (idxA != -1 && *(s32*)(gIngredientPickSecond + 4) != -1) {
        s32 idxB = *(s32*)(gIngredientPickSecond + 4);
        u8* data = gGameDb->data;
        u32 part = *(u32*)((u8*)gLab + 0x58);
        u8* ea = *(u8**)(data + 0x4F00) + idxA * 0x10;
        u8* eb = *(u8**)(data + 0x5328) + idxB * 0x18;
        gIngredientKeyTextId = TextIdFromHash(*(u32*)(ea + 4));
        gIngredientSecondaryTextId = TextIdFromHash(*(u32*)(eb + 4));
        gIngredientKeyIcon = (s32)(intptr_t)InventoryIcon_Lookup(gIngredientPickFirst);  // lint:ok 32-bit slot
        gIngredientSecondaryIcon = (s32)(intptr_t)InventoryIcon_Lookup(gIngredientPickSecond);  // lint:ok 32-bit slot
        u8* ep = *(u8**)(gGameDb->data + 0x6C18) + part * 0x24;
        PartDef def;
        PartDbGetDef(&def, gGameDb, *(s32*)(ep + 0x20));
        u8 tierRaw = *(u8*)(eb + 0x13);
        s32 ti = (s8)tierRaw - 1;
        s16 pct[4];
        pct[0] = (s16)def.unk44;
        pct[1] = (s16)def.unk42;
        pct[2] = (s16)def.unk40;
        pct[3] = *(s16*)def.unk48;
        s16 pv = pct[ti];
        lbl_805FB268 = (u16)(((s8)def.unk4C[0] * pv) / 100);
        gIngredientExperimentGrade = LabExperimentGrade((u8*)gLab);
        if (SavePartTierSeen(gSaveSystem, part, tierRaw) != 0) {
            u32 names[4];
            names[0] = def.tierName[0];
            names[1] = def.tierName[1];
            names[2] = def.tierName[2];
            names[3] = def.tierName[3];
            gIngredientPartTextId = TextIdFromHash(names[ti]);
            gIngredientPartIcon = LabUI_GetPartIconTexture(&def, 0);
        }
        EntryComputeRequiredRank((u8*)gLab);
        return;
    }
    if (idxA != -1) {
        u8* ea = *(u8**)(gGameDb->data + 0x4F00) + idxA * 0x10;
        gIngredientKeyTextId = TextIdFromHash(*(u32*)(ea + 4));
        gIngredientKeyIcon = (s32)(intptr_t)InventoryIcon_Lookup(gIngredientPickFirst);  // lint:ok 32-bit slot
        return;
    }
    if (*(s32*)(gIngredientPickSecond + 4) != -1) {
        u8* eb = *(u8**)(gGameDb->data + 0x5328) + *(s32*)(gIngredientPickSecond + 4) * 0x18;
        gIngredientSecondaryTextId = TextIdFromHash(*(u32*)(eb + 4));
        gIngredientSecondaryIcon = (s32)(intptr_t)InventoryIcon_Lookup(gIngredientPickSecond);  // lint:ok 32-bit slot
    }
}

// 0x801C4B90
// Trail/ribbon update: pushes the history (two Vec3 + one alpha per entry, shifted by two entries,
// at most 30 entries), then appends the new endpoints (arg1, arg2) and a distance-driven
// coordinate that ping-pongs between 0 and the limit; arg5 is the colour (alpha in the top byte).
void fn_801C4B90(u8* arg0, f32* arg1, f32* arg2, s32 arg3, s32 arg4, u32 arg5) {
    if (*(u32*)(arg0 + 4) & 2) return;
    if (*(u8*)(*(u8**)(*(u8**)arg0 + 0x6C) + 5) != 0) return;
    if (*(f32*)(arg0 + 0x390) <= 0.0f) {
        u32 n = *(u32*)(arg0 + 8);
        if (n >= 0x1E) n = 0x1E;
        for (s32 k = (s32)n - 1; k >= 0; k--) {
            u8* e = arg0 + k * 0x18;
            *(f32*)(e + 0x3C) = *(f32*)(e + 0xC);
            *(f32*)(e + 0x40) = *(f32*)(e + 0x10);
            *(u32*)(e + 0x44) = *(u32*)(e + 0x14);
            *(f32*)(e + 0x48) = *(f32*)(e + 0x18);
            *(f32*)(e + 0x4C) = *(f32*)(e + 0x1C);
            *(f32*)(e + 0x50) = *(f32*)(e + 0x20);
            *(f32*)(arg0 + k * 4 + 0x314) = *(f32*)(arg0 + k * 4 + 0x30C);
        }
        *(f32*)(arg0 + 0x390) = *(f32*)(arg0 + 0x390) + *(f32*)(*(u8**)arg0 + 0x50);
    }
    f32 x = arg1[0];
    f32 px = *(f32*)(arg0 + 0x48);
    *(f32*)(arg0 + 0x18) = x;
    f32 py = *(f32*)(arg0 + 0x4C);
    f32 dx = x - px;
    f32 y = arg1[1];
    f32 pz = *(f32*)(arg0 + 0x50);
    *(f32*)(arg0 + 0x1C) = y;
    f32 dy = y - py;
    f32 dist = 0.0f;
    f32 z = arg1[2];
    f32 dz = z - pz;
    *(f32*)(arg0 + 0x20) = z;
    *(f32*)(arg0 + 0x30) = arg2[0];
    f32 d2 = (dz * dz) + ((dx * dx) + (dy * dy));
    *(f32*)(arg0 + 0x34) = arg2[1];
    *(f32*)(arg0 + 0x38) = arg2[2];
    if (!(d2 <= 0.0f)) dist = sqrtf(d2);
    u32 flags = *(u32*)(arg0 + 4);
    f32 t;
    if (flags & 0x80) t = *(f32*)(arg0 + 0x3C) + (dist * *(f32*)(*(u8**)arg0 + 0x38));
    else if (flags & 0x40) t = *(f32*)(arg0 + 0x3C) - (dist * *(f32*)(*(u8**)arg0 + 0x38));
    else t = 0.0f;
    u8* def = *(u8**)arg0;
    if (t > *(f32*)(*(u8**)(def + 0x6C) + 0xC)) {
        *(u32*)(arg0 + 4) = (*(u32*)(arg0 + 4) & ~0x80u) | 0x40;
        f32 lim = *(f32*)(*(u8**)(def + 0x6C) + 0xC);
        t = lim - (t - lim);
    } else if (t < 0.0f) {
        t = -t;
        *(u32*)(arg0 + 4) = (*(u32*)(arg0 + 4) & ~0x40u) | 0x80;
    }
    f32 alpha = (f32)(arg5 >> 24);
    *(f32*)(arg0 + 0x24) = t;
    *(f32*)(arg0 + 0xC) = t;
    *(f32*)(arg0 + 0x10) = 0.0f;
    *(f32*)(arg0 + 0x28) = 1.0f;
    *(u32*)(arg0 + 0x2C) = arg5;
    *(u32*)(arg0 + 0x14) = arg5;
    *(f32*)(arg0 + 0x310) = alpha;
    *(f32*)(arg0 + 0x30C) = alpha;
    *(u32*)(arg0 + 8) = *(u32*)(arg0 + 8) + 2;
}

}  // extern "C"
