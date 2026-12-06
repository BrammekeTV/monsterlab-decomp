// Draft fixes (batch miss621): a segment-sweep helper, the part-action menu builder, the
// character teardown, a tree free and an effect-timer tick.
#include "types.h"
#include <math.h>
#include "game/part.h"

extern "C" {

s32    BattleListActions(u8* stats, void* out);   // 0x8021415C (asm also sets r5 = 10, r6 = 0)
const char* ReactionName(s32 id);
int    SysSprintf(char* buf, const char* fmt, ...);   // 0x80142EF8

char*  BattleSideLabel(s32 idx, u8* buf);
void   fn_80036B90(u8* self, f32* pos);   // 0x80036B90

void   fn_801B381C(u8* menu, const char* name, void* a, void* b, void* c, void* d, void* e, void* user);   // 0x801B381C
void   fn_801B38BC(u8* p);   // 0x801B38BC
u8*    fn_801B3938(u8* a3);   // 0x801B3938 (asm returns *(a3 + 0x64))

const char* PartDefEnumName(s32 idx);   // 0x8020E438
u8     fn_8021EF70(u8* part);   // 0x8021EF70
s32    DebugActionMenu_OnItemPicked(u8* a3);   // 0x8003FF7C
void   operator_delete(void* p);   // 0x801D426C
int    strcmp(const char* a, const char* b);
void   fn_8006F794(u8* self, u8* node);   // 0x8006F794

extern const char lbl_80358538[];

extern void* gCombatOMatic;
extern f32 lbl_80347684[];
extern f32 lbl_805FCEF8, lbl_805FD0E0, lbl_805FD300;

}

extern "C" {

// 0x80037058
// Steps along the segment from `from` to `to` in units of half the object's radius (table
// lbl_80347684, indexed by obj + 0x820), calling fn_80036B90 on each sample point, far end first.
// Does nothing unless to.x > obj.x.
void fn_80037058(u8* obj, f32* to, f32* from) {
    fn_80036B90(obj, from);
    if (to[0] > *(f32*)(obj + 0x0)) {
        f32 dx = to[0] - from[0];
        f32 dy = to[1] - from[1];
        f32 dz = to[2] - from[2];
        f32 len2 = dz * dz + (dx * dx + dy * dy);
        f32 len = 0.0f;
        if (!(len2 <= 0.0f)) len = sqrtf(len2);   // original: frsqrte with two Newton steps
        s32 n = (s32)(len / (lbl_805FCEF8 * lbl_80347684[*(s32*)(obj + 0x820)]));
        for (; n >= 0; n--) {
            f32 p[3];
            if (len2 == 0.0f) {
                p[0] = 0.0f;
                p[1] = 0.0f;
                p[2] = 0.0f;
            } else {
                f32 inv = 1.0f / sqrtf(len2);
                p[0] = dx * inv;
                p[1] = dy * inv;
                p[2] = dz * inv;
            }
            p[0] = (f32)n * p[0];
            p[1] = (f32)n * p[1];
            p[2] = (f32)n * p[2];
            p[0] = p[0] + to[0];
            p[1] = p[1] + to[1];
            p[2] = p[2] + to[2];
            fn_80036B90(obj, p);
        }
    }
}

// 0x8003FC6C
// Rebuilds the action menu (menu object at self + 0x84): a title, the fighter's name line, then
// one entry per usable (limb, action) pair of fighter `arg1` with the action name, the limb part
// name and its two stats (scaled by the part's tier when the limb has a part). Each entry's user
// data is a 0xC record in self + 4.. (limb, action). If the previously selected entry is no longer
// present the selection resets to the first list node.
void DebugActionMenu_Build(u8* self, u8* arg1) {
    char nameBuf[0x40];
    char title[0x100];
    char line[0x100];
    char limbName[0x80];
    char actName[0x80];
    u8 opts[0x50];
    PartDef def;
    u8* sel;
    s32 found = 0;

    fn_801B38BC(*(u8**)(self + 0x84));
    fn_801B381C(*(u8**)(self + 0x84), lbl_80358538 + 0x18, NULL, NULL, NULL, NULL,
                *(void**)((u8*)gCombatOMatic + 0x260), self);
    BattleSideLabel(*(s32*)(arg1 + 0x44), (u8*)nameBuf);   // result unused, the text is in nameBuf
    SysSprintf(title, lbl_80358538 + 0x28, nameBuf);
    fn_801B381C(*(u8**)(self + 0x84), title, NULL, NULL, NULL, NULL, NULL, self);
    s32 n = BattleListActions(arg1 + 0x20, opts);
    u8* list = *(u8**)(*(u8**)(*(u8**)(self + 0x84) + 0x60) + 0x14);
    sel = list != NULL ? list + 8 : NULL;
    u8* ent = opts;
    u8* rec = self;
    for (s32 i = 0; i < n; i++) {
        u8** limb = *(u8***)ent;
        s32 defIdx = **(s32**)limb;
        PartDbGetDef(&def, gGameDb, defIdx);
        const u8* row = *(const u8**)(gGameDb->data + 0x430) + *(s32*)(ent + 4) * 0x14;
        s32 type = *(const s32*)(row + 4);
        SysSprintf(actName, "%s", ReactionName(type));
        SysSprintf(limbName, "%s", PartDefEnumName(defIdx));
        s32 s1 = *(const s8*)(row + 0x10);    // cost byte (asm: first byte of the copied word +0x10)
        s32 s2 = *(const s16*)(row + 0xE);    // damage (asm: second half of the copied word +0xC)
        if (*limb != NULL) {
            u8 tier = fn_8021EF70(*(u8**)limb);
            s1 = (s32)((f32)(s1 * tier) / lbl_805FD0E0);
            s2 = (s32)((f32)(s2 * tier) / lbl_805FD0E0);
        }
        SysSprintf(line, lbl_80358538 + 0x4C, limbName, actName, s1, s2);
        *(void**)(rec + 0x4) = *(void**)ent;
        *(s32*)(rec + 0x8) = *(s32*)(ent + 4);
        fn_801B381C(*(u8**)(self + 0x84), line, NULL, NULL, NULL, (void*)DebugActionMenu_OnItemPicked, NULL, rec);
        if (strcmp((const char*)(fn_801B3938(*(u8**)(self + 0x84)) + 0x60), line) == 0) found = 1;
        ent += 8;
        rec += 0xC;
    }
    if (found == 0) *(u8**)(*(u8**)(self + 0x84) + 0x64) = sel;
}

// Helper (inlined in the original): frees the subtree levels below `n`; nodes `depth` levels down
// are released by recursing into fn_8006F794. Each node is two child pointers at +0 and +4.
static void FreeTree(u8* self, u8* n, int depth) {
    for (int k = 0; k < 8; k += 4) {
        u8* c = *(u8**)(n + k);
        if (c == NULL) continue;
        if (depth == 0) {
            fn_8006F794(self, c);
        } else {
            FreeTree(self, c, depth - 1);
            operator_delete(c);
        }
    }
}

// 0x8006F794
// Frees the tree node `node` together with its subtree (three levels freed inline, the fourth
// level through recursion).
void fn_8006F794(u8* self, u8* node) {
    FreeTree(self, node, 3);
    operator_delete(node);
}

}  // extern "C"
