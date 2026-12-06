// Save progress: achievement checks after counters change, and the save <-> snapshot
// conversion (restore from / capture into the flat snapshot record used for save slots).
// Original: 0x8022C2BC - 0x8022FEC0 (auto_03_8020F8E0_text.s)
#include <string.h>

#include "types.h"
#include "game/part.h"

extern "C" {
void PortModPartEnsureRow(s32 def);   // src/port/port_modpatch.cpp
void NoticePosted(u8* s, s32 idx);                              // 0x8022DF3C

BOOL LabAddMaterial(u8* inv, s32 index, s32 kind, s32 amount, BOOL notify);   // 0x80219C44

u8*  LabAllocMonster(u8* inv);                                  // 0x80219FC4

void LabInventoryReset(u8* inv);                                // 0x80219A28
PartInstance* PartInventoryAlloc(u8* inv);                      // 0x80219AE8
void PartSetDef(PartInstance* p, s32 def);                      // 0x8021D43C
void PartSetDefect(PartInstance* p, s32 d);                     // 0x8021DA80
void PartSetEnhancement(PartInstance* p, s32 e);                // 0x8021DA88
void PartSetQuality(PartInstance* p, s32 q);                    // 0x8021DA40
void PartSetTier(PartInstance* p, u8 tier);                     // 0x8021DA68
void PartSetHealth(PartInstance* p, s32 hp);                    // 0x8021D8EC

void MonsterSetNameChars(u8* m, const u16* chars, u16 len);     // 0x8021C898
void SaveEndQuest(u8* s, BOOL abandon);
void SaveReset(u8* s);                                          // 0x80222300

void SaveSetQuestRecord(u8* s, s32 q, const u8* r);             // 0x80222FB4
void SaveSetQuestRewards(u8* s, const u8* in);                  // 0x8022309C

void SaveSetNextQuestLocation(u8* s, u32 text);                 // 0x80226C34
void SaveSetQuestDescription(u8* s, u32 text);                  // 0x80226C1C
void SaveRecordBestTime(u8* s, s32 i, u32 t);
void SaveRecordBestScore(u8* s, s32 i, u32 score);              // 0x80225C5C
void SaveCountLimbsLost(u8* s, s32 n);                          // 0x8022A3D8
void SaveCountLimbsBroken(u8* s, s32 n);
void SaveCountBlocks(u8* s, s32 n);
void SaveCountDodges(u8* s, s32 n);
void SaveCountBattleResult(u8* s, s32 n);                       // 0x8022B8A8

void fn_80227C20(u8* s, s32 idx, s32 amount);                   // 0x80227C20
void fn_802280D0(u8* s, s32 amount);                            // 0x802280D0

void SaveCountFieldRepairs(u8* s, s32 a1);                                // 0x80228AFC

void SaveCountFullFieldRepairs(u8* s, s32 n);                                 // 0x80229030

void SaveRestoreActiveQuest(u8* s, s32 a, s32 b);                          // 0x8022299C

void SaveSetJournalMessage(u8* s, s32 a, s32 b, const u8* rec);           // 0x80222744

void SaveCountMerchantTrades(u8* s, s32 n);                                 // 0x8022C7F0

void fn_8022CD54(u8* s, s32 idx, u32 value);                    // 0x8022CD54
void fn_8022D460(u8* s, s32 idx, s32 value);                    // 0x8022D460

void fn_8022D94C(u8* s, s32 amount);                            // 0x8022D94C

void fn_8022E3D8(void* save, u8* name);                         // 0x8022E3D8

}

extern u8* lbl_805FBBE0;    // 0x805FBBE0 (the save)

typedef void (*MonsterSetPartFn)(u8* m, s32 slot, void* part);

extern "C" {

extern "C" {
void fn_8022C2BC(u8* s, s32 amount);  // 0x8022C2BC
}

// 0x8022EDD8
// Rebuild the live save from a flat snapshot record: header ints, part-seen bytes, records,
// quest state, counters, then the part inventory, the monsters, and the ingredient counts.
void SaveRestoreFromSnapshot(u8* snap) {
    u8* g = lbl_805FBBE0;
    SaveEndQuest(g, TRUE);
    SaveReset(g);
    LabInventoryReset(g + 0xA30);
    *(s32*)(g + 0x10) = *(s32*)(snap + 0x20);
    *(s32*)(g + 0x14) = *(s32*)(snap + 0x24);
    *(s32*)(g + 0x18) = *(s32*)(snap + 0x28);
    *(s32*)(g + 0x1C) = *(s32*)(snap + 0x2C);
    for (s32 i = 0; i < 8; i++) *(s32*)(g + 0x20 + i * 4) = *(s32*)(snap + i * 4);
    for (s32 i = 0; i < 0x9D; i++) lbl_805FBBE0[0x40 + i] = snap[0x278 + i];
    for (s32 i = 0; i < 10; i++) {
        fn_8022D460(lbl_805FBBE0, i, *(s32*)(snap + 0x318 + i * 4));
        SaveRecordBestTime(lbl_805FBBE0, i, *(u32*)(snap + 0x388 + i * 4));
        fn_80227C20(lbl_805FBBE0, i, snap[0x3B0 + i]);
    }
    for (s32 i = 0; i < 6; i++) SaveRecordBestScore(lbl_805FBBE0, i, *(u32*)(snap + 0x340 + i * 4));
    for (s32 i = 0; i < 12; i++) fn_8022CD54(lbl_805FBBE0, i, *(u32*)(snap + 0x358 + i * 4));

    g = lbl_805FBBE0;
    for (s32 i = 0; i < 4; i++) *(s32*)(g + 0xF0 + i * 4) = *(s32*)(snap + 0x40 + i * 4);
    for (s32 i = 0; i < 4; i++) *(s32*)(g + 0xE0 + i * 4) = *(s32*)(snap + 0x30 + i * 4);
    *(s32*)(lbl_805FBBE0 + 0x118) = *(s32*)(snap + 0x58);
    *(s32*)(lbl_805FBBE0 + 0x11C) = *(s32*)(snap + 0x5C);
    *(s32*)(lbl_805FBBE0 + 0x120) = *(s32*)(snap + 0x60);
    *(u8*) (lbl_805FBBE0 + 0x124) = snap[0x315];
    *(s32*)(lbl_805FBBE0 + 0x128) = *(s32*)(snap + 0x84);
    *(s32*)(lbl_805FBBE0 + 0x12C) = *(s32*)(snap + 0x64);
    *(s32*)(lbl_805FBBE0 + 0x8EC) = *(s32*)(snap + 0x68);
    *(s32*)(lbl_805FBBE0 + 0x8F0) = *(s32*)(snap + 0x6C);
    *(s32*)(lbl_805FBBE0 + 0x8F4) = *(s32*)(snap + 0x70);
    *(s32*)(lbl_805FBBE0 + 0x8F8) = *(s32*)(snap + 0x74);
    *(s32*)(lbl_805FBBE0 + 0x908) = *(s32*)(snap + 0x78);
    *(s32*)(lbl_805FBBE0 + 0x90C) = *(s32*)(snap + 0x7C);
    *(s32*)(lbl_805FBBE0 + 0x904) = *(s32*)(snap + 0x54);
    *(s32*)(lbl_805FBBE0 + 0x900) = *(s32*)(snap + 0x50);

    g = lbl_805FBBE0;
    s32 q = *(s32*)(snap + 0x88);
    if (q != -1) SaveSetQuestRecord(g, q, snap + 0x90);
    SaveSetQuestRecord(lbl_805FBBE0, 0x16, snap + 0xA8);
    SaveSetQuestRecord(lbl_805FBBE0, 0x17, snap + 0xC0);
    SaveSetQuestRecord(lbl_805FBBE0, 0x18, snap + 0xD8);
    SaveSetNextQuestLocation(lbl_805FBBE0, *(u32*)(snap + 0xF0));
    SaveSetQuestDescription(lbl_805FBBE0, *(u32*)(snap + 0xF4));
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 3; j++) SaveSetJournalMessage(lbl_805FBBE0, i, j, snap + 0x178 + i * 0x3C + j * 0x14);
    }
    SaveSetQuestRewards(lbl_805FBBE0, snap + 0xF8);
    fn_8022E3D8(lbl_805FBBE0, snap + 0x268);
    fn_8022D94C(lbl_805FBBE0, snap[0x3BA]);
    SaveCountFieldRepairs(lbl_805FBBE0, snap[0x3BB]);
    SaveCountFullFieldRepairs(lbl_805FBBE0, snap[0x3BC]);
    SaveCountLimbsLost(lbl_805FBBE0, snap[0x3BD]);
    SaveCountLimbsBroken(lbl_805FBBE0, snap[0x3BE]);
    SaveCountBlocks(lbl_805FBBE0, snap[0x3BF]);
    SaveCountDodges(lbl_805FBBE0, snap[0x3C0]);
    SaveCountBattleResult(lbl_805FBBE0, snap[0x3C1]);
    fn_8022C2BC(lbl_805FBBE0, snap[0x3C2]);
    SaveCountMerchantTrades(lbl_805FBBE0, snap[0x3C3]);
    fn_802280D0(lbl_805FBBE0, snap[0x3C4]);

    // Lab part/monster section of the snapshot starts at +0x400.
    u8* b = snap + 0x400;
    g = lbl_805FBBE0;
    *(s32*)(g + 0x10DC) = *(s32*)(snap + 0x404);
    *(s32*)(g + 0x10D8) = *(s32*)(snap + 0x400);
    *(s32*)(g + 0x10E4) = *(s32*)(snap + 0x40C);
    *(s32*)(g + 0x10E0) = *(s32*)(snap + 0x408);
    for (s32 i = 0; i < *(s32*)(b + 0x14); i++) {
        const u8* rec = b + i * 8;
        s32 def = rec[0x1FE];
        if (def == 0xFF) def = -1;
        PortModPartEnsureRow(def);   // PC port: a row mods added (nothing for the game's own parts)
        PartInstance* p = PartInventoryAlloc(lbl_805FBBE0 + 0xA30);
        if (p != NULL) PartSetDef(p, def);
        s32 enh = rec[0x201];
        if (enh == 0xFF) enh = -1;
        PartSetEnhancement(p, enh);
        s32 dfc = rec[0x202];
        if (dfc == 0xFF) dfc = -1;
        PartSetDefect(p, dfc);
        PartSetQuality(p, (s8)rec[0x1FF]);
        PartSetTier(p, rec[0x200]);
        PartSetHealth(p, *(s16*)(rec + 0x1FC));
    }
    *(s32*)(lbl_805FBBE0 + 0x10EC) = *(s32*)(b + 0x14);
    for (s32 i = 0; i < *(s32*)(b + 0x10); i++) {
        const u8* mr = b + i * 0x30;
        u8* m = LabAllocMonster(lbl_805FBBE0 + 0xA30);
        for (s32 k = 0; k < 5; k++) {
            u8 pi = mr[0x46 + k];
            if (pi != 0xFF) {
                (*(MonsterSetPartFn*)(*(u8**)m + 0x14))(m, k, *(void**)(lbl_805FBBE0 + 0xA58 + pi * 4));
            }
        }
        *(s32*)(m + 0x18) = *(const s32*)(mr + 0x1C);
        *(s32*)(m + 0x1C) = *(const s32*)(mr + 0x20);
        MonsterSetNameChars(m, (const u16*)(b + 0x24 + i * 0x30), *(const u16*)(mr + 0x44));
    }
    *(s32*)(lbl_805FBBE0 + 0x10E8) = *(s32*)(b + 0x10);
    s32 sel = (s8)snap[0x314];
    s32 monsters = *(s32*)(b + 0x10);
    if (monsters > sel && sel > 0) {
        *(s32*)(lbl_805FBBE0 + 0x114) = *(s32*)(lbl_805FBBE0 + 0xA30 + sel * 4);
    } else if (monsters == 0) {
        *(s32*)(lbl_805FBBE0 + 0x114) = 0;
    } else {
        *(s32*)(lbl_805FBBE0 + 0x114) = *(s32*)(lbl_805FBBE0 + 0xA30);
    }
    for (s32 i = 0; i < 0x69; i++) {
        if (i < 0x2D) LabAddMaterial(lbl_805FBBE0 + 0xA30, i, 0, b[0x51C + i], FALSE);
        else          LabAddMaterial(lbl_805FBBE0 + 0xA30, i - 0x2D, 1, b[0x51C + i], FALSE);
    }
    *(s32*)(lbl_805FBBE0 + 0x10F0) = *(s32*)(b + 0x18);
    SaveRestoreActiveQuest(lbl_805FBBE0, *(s32*)(snap + 0x80), *(s32*)(snap + 0x88));
}

}  // extern "C"
