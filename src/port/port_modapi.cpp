// PC port: the pieces the port's mod features are built from (include/port/port_modapi.h): 2D drawing in the game's
// screen over the finished frame, and the world as the player is in it. Only reads the game's memory.
#ifdef _WIN32
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unordered_map>

#include "port/port.h"
#include "port/port_gx.h"
#include "port/port_modapi.h"

extern u8 gScriptCtx[];        // 0x803C4298: +0x18 the script state (5: a level runs), +0x1C the level's number
extern u8 sWorldReady;         // 0x805FB2F0
extern u8* gCurrentExperiment; // 0x805FB134: the running challenge (minigame), NULL: none
extern "C" {
extern u8  gGame[];            // 0x803B53A0: the world at +0xD5F0 (+0x24 the player's character, +0x28 its phase)
extern u8  gLevelFlags[];      // 0x80369D60: 0x20 bytes per level, its name's pointer at +0
s32   Conversation_IsActive(void);                       // 0x8005194C (conversation.cpp)
u8*   ScreenSetsCurrent(u8* sets);                       // 0x8018D1E4
void* ScreenSetFindWidget(void* set, u32 hash);          // 0x80198E34
BOOL  ScreenSetWidgetVisible(void* set, void* widget);   // 0x80198C34
}
extern "C++" void* gScreenSets;  // 0x805FB654
extern u8 gWorldState[];          // 0x803E6D00 (src/game/world_update.cpp)
extern "C++" s32 gZoneResourceSize;   // 0x805FB94C: bytes of a zone's record
extern "C" u8* GetGlobalSettings(void);
extern "C" s32 AttachedEffects_HasEffect(u8* table, u32 key);   // 0x801ED1F8
extern "C" s32 SaveGetCurrentQuest(u8* save);            // 0x80222994: the quest the player is on, -1 none
extern "C" s32 SaveGetQuestDescription(u8* save);            // 0x80226C24: its current step's text (a hash)
extern "C" s32 TextIdFromHash(u32 hash);         // 0x80120D34: -1 if unknown
extern "C" const char* QuestLogBook_GetQuestName(u8* page);          // 0x8011EDE0 (the page is not read)
extern "C" const char* QuestLogBook_GetQuestDescription(u8* page);   // 0x8011EEF4
extern u8* gSaveSystem;                          // 0x805FBBE0

// ------------------------------------------------------------------ 2D drawing
// The registers are the game's with the 2D parts replaced. Each set gets register generations of its own, so that
// nothing the renderer kept for the game's draws is taken for these (port_gfx_d3d11.cpp compares them), nor the other
// way round. Generation numbers with bit 30 flipped: the game's count up from 0, the mod parts' have bit 31 flipped.
static u32 sSerial;
static void SetF(u32* reg, f32 v) { memcpy(reg, &v, 4); }

void PortDraw2DBegin(PortDraw2D* d, const PortGx* game, u32 group) {
    PortGx* r = &d->regs;
    *r = *game;
    // Projection: orthographic over x 0..640, y 0..480 (y down), z: the vertices' -0.5 lands in the middle of the range.
    SetF(&r->xf[0x20], 2.0f / 640.0f); SetF(&r->xf[0x21], -1.0f);
    SetF(&r->xf[0x22], -2.0f / 480.0f); SetF(&r->xf[0x23], 1.0f);
    SetF(&r->xf[0x24], -1.0f); SetF(&r->xf[0x25], -1.0f);
    r->xf[0x26] = 1;
    // Viewport: the 640 x 480 screen (x, y scale and origin + 342, z range).
    SetF(&r->xf[0x1A], 320.0f); SetF(&r->xf[0x1B], -240.0f); SetF(&r->xf[0x1C], 16777215.0f);
    SetF(&r->xf[0x1D], 342.0f + 320.0f); SetF(&r->xf[0x1E], 342.0f + 240.0f); SetF(&r->xf[0x1F], 16777215.0f);
    // Scissor: the whole screen, no offset.
    r->bp[0x20] = 342u | (342u << 12);
    r->bp[0x21] = (342u + 479u) | ((342u + 639u) << 12);
    r->bp[0x59] = 0;
    // Position matrix 0 = identity, picked by the matrix indices (texture matrices: the identity, 60).
    static const f32 kIdent[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    memcpy(&r->xfMem[0], kIdent, sizeof(kIdent));
    r->cp[0x30] = (60u << 6) | (60u << 12) | (60u << 18) | (60u << 24);
    r->cp[0x40] = 60u | (60u << 6) | (60u << 12) | (60u << 18);
    r->xf[0x18] = r->cp[0x30]; r->xf[0x19] = r->cp[0x40];
    // Vertex: position x y z (f32) and colour RGBA8, both in the vertex; format 0.
    r->cp[0x50] = (1u << 9) | (1u << 13);
    r->cp[0x60] = 0;
    r->cp[0x70] = 1u | (4u << 1) | (1u << 13) | (5u << 14);
    r->xf[0x08] = 1;                                                  // one colour, no normal, no texture coordinate
    r->xf[0x09] = 1; r->xf[0x3F] = 0;
    r->xf[0x0E] = 1; r->xf[0x0F] = 1; r->xf[0x10] = 1; r->xf[0x11] = 1;   // colour and alpha: the vertex's, no lights
    // One TEV stage, no texture: colour and alpha of the rasteriser (the vertex colour), no culling, no indirect.
    r->bp[0x00] = (r->bp[0x00] & ~0x7FC7Fu) | (1u << 4);
    r->bp[0x28] = (r->bp[0x28] & ~0xFFFu) | 7u | (7u << 3);
    r->bp[0xC0] = 0xFFFAu | (1u << 19);
    r->bp[0xC1] = 0xFFD0u | (1u << 19);
    r->bp[0xF6] = (r->bp[0xF6] & ~0xFu) | (1u << 2);                  // swap table 0: r g b a
    r->bp[0xF7] = (r->bp[0xF7] & ~0xFu) | 2u | (3u << 2);
    r->bp[0x10] = 0;
    r->bp[0xF3] = (7u << 16) | (7u << 19);                             // no alpha test
    r->bp[0xF1] &= ~(7u << 21);                                        // no fog
    r->bp[0x41] = (r->bp[0x41] & 4) | 1u | (1u << 3) | (5u << 5) | (4u << 8);   // blended by alpha; colour written, alpha kept
    r->bp[0x40] = 0;                                                   // no depth test, no depth write
    r->bp[PORT_BP_UI_GROUP] = group & 0xFFFFFF;
    sSerial++;
    r->bpGen = (r->bpGen ^ 0x40000000u) + sSerial; r->xfGen = (r->xfGen ^ 0x40000000u) + sSerial;
    r->xfMtxGen = (r->xfMtxGen ^ 0x40000000u) + sSerial; r->xfLightGen = (r->xfLightGen ^ 0x40000000u) + sSerial;
    PortGxVertexLayout(r, 0, &d->layout);
}

static void PutBe32(u8* p, u32 v) { p[0] = (u8)(v >> 24); p[1] = (u8)(v >> 16); p[2] = (u8)(v >> 8); p[3] = (u8)v; }

// The renderer reads a draw's vertices later in the frame (its decoders take the pointer), so each draw's bytes stay
// where they are until the next frame: an arena emptied once a frame.
static u8* Scratch(u32 bytes) {
    static u8 arena[1u << 20];
    static u32 used, frame = ~0u;
    if (frame != (u32)PortFrameCount()) { frame = (u32)PortFrameCount(); used = 0; }
    if (used + bytes > sizeof(arena)) used = 0;          // (more than a megabyte of 2D in a frame: the oldest is reused)
    u8* p = arena + used;
    used += (bytes + 31) & ~31u;
    return p;
}

void PortDraw2DTris(PortDraw2D* d, const PortVert2D* v, u32 n) {
    n -= n % 3;
    while (n) {                                                        // one call to the renderer per 256 triangles
        const u32 k = n > 3 * 256 ? 3 * 256 : n;
        u8* buf = Scratch(16 * k);
        for (u32 i = 0; i < k; i++) {
            u8* p = buf + i * 16;
            u32 w;
            memcpy(&w, &v[i].x, 4); PutBe32(p, w);
            memcpy(&w, &v[i].y, 4); PutBe32(p + 4, w);
            const f32 z = -0.5f; memcpy(&w, &z, 4); PutBe32(p + 8, w);
            memcpy(p + 12, v[i].rgba, 4);
        }
        PortGxDraw(&d->regs, 0x90, &d->layout, k, buf);
        v += k; n -= k;
    }
}

void PortDraw2DImageBegin(PortDraw2D* d, const PortGx* game, u32 group, u32 texAddr, u32 w, u32 h) {
    PortDraw2DBegin(d, game, group);
    PortGx* r = &d->regs;
    // Vertex: position (f32 x y z), colour RGBA8, texture coordinate 0 (f32 s t), all in the vertex; format 0.
    r->cp[0x50] = (1u << 9) | (1u << 13);
    r->cp[0x60] = 1u;
    r->cp[0x70] = 1u | (4u << 1) | (1u << 13) | (5u << 14) | (1u << 21) | (4u << 22);
    r->xf[0x08] = 1u | (1u << 4);                                     // one colour, one texture coordinate
    r->xf[0x3F] = 1;                                                  // one texture coordinate made
    r->bp[0x00] = (r->bp[0x00] & ~0xFu) | 1u;                         // (and in the rasteriser's count)
    r->xf[0x40] = 5u << 7;                                            // from the vertex's coordinate 0 (s, t, 1, 1), matrix 60
    r->xf[0x12] &= ~1u;                                               // no post-transform matrices
    // TEV stage 0: texture map 0 with coordinate 0, colour channel 0; texture times rasterised colour (and alpha).
    r->bp[0x28] = (r->bp[0x28] & ~0xFFFu) | (1u << 6);
    r->bp[0xC0] = 0xFu | (0xAu << 4) | (0x8u << 8) | (0xFu << 12) | (1u << 19);
    r->bp[0xC1] = (7u << 4) | (5u << 7) | (4u << 10) | (7u << 13) | (1u << 19);
    // Texture map 0: clamped, linear, one level; RGBA8 (format 6) w x h at texAddr.
    r->bp[0x80] = (1u << 4) | (4u << 5);
    r->bp[0x84] = 0;
    r->bp[0x88] = ((w - 1) & 0x3FF) | (((h - 1) & 0x3FF) << 10) | (6u << 20);
    r->bp[0x94] = (texAddr >> 5) & 0xFFFFFF;
    PortGxVertexLayout(r, 0, &d->layout);
}

void PortDraw2DImageTris(PortDraw2D* d, const PortVert2DUV* v, u32 n) {
    n -= n % 3;
    while (n) {
        const u32 k = n > 3 * 128 ? 3 * 128 : n;
        u8* buf = Scratch(24 * k);
        for (u32 i = 0; i < k; i++) {
            u8* p = buf + i * 24;
            u32 w;
            const f32 z = -0.5f;
            memcpy(&w, &v[i].x, 4); PutBe32(p, w);
            memcpy(&w, &v[i].y, 4); PutBe32(p + 4, w);
            memcpy(&w, &z, 4); PutBe32(p + 8, w);
            memcpy(p + 12, v[i].rgba, 4);
            memcpy(&w, &v[i].u, 4); PutBe32(p + 16, w);
            memcpy(&w, &v[i].v, 4); PutBe32(p + 20, w);
        }
        PortGxDraw(&d->regs, 0x90, &d->layout, k, buf);
        v += k; n -= k;
    }
}

u32 PortDraw2DGroup(u32 key) {
    if (!gPortSettings.wide || gPortSettings.stretchUi) return 0;
    // The game's groups are 22 bits of a widget's address >> 2 with bit 0 set (port_gx.cpp, PortUiGroupMark), so any
    // value can be one; a feature's are odd values at the top of the range, where a widget lands only by chance (then
    // the two are measured as one widget for a frame: no harm).
    return 0x3F0001u | ((key & 0x7FFu) << 4);
}

// ------------------------------------------------------------------ the world
static BOOL Mem(u32 a, u32 bytes) {
    if (a & 3) return FALSE;
    return (a >= PORT_MEM1_BASE && a + bytes <= PORT_MEM1_BASE + PORT_MEM1_SIZE) ||
           (a >= PORT_MEM2_BASE && a + bytes <= PORT_MEM2_BASE + PORT_MEM2_SIZE);
}
static u32 Word(u32 a) { return *(const u32*)(uintptr_t)a; }
static f32 Real(u32 a) { return *(const f32*)(uintptr_t)a; }

static const u32 kExplorationScreen = 0xDB1E4D0Cu;   // "exploration_screen", the HUD of walking the map

// The node the player stands at: Character +0xA00, the path follower -> its state (+0) -> the node (+0x14), NULL
// while walking between two nodes. Then the last node of this level stands for it (the graph is the same from any of
// its nodes); it is forgotten whenever no level runs, so it never outlives its level (every level change loads).
static u32 sLastNode;
static BOOL sWalking;
static u32 PlayerNode(u32 player) {
    sWalking = FALSE;
    if (!Mem(player + 0xA00, 4)) return 0;
    const u32 path = Word(player + 0xA00);
    if (!Mem(path, 4)) return 0;
    const u32 st = Word(path);
    if (!Mem(st + 0x14, 4)) return 0;
    const u32 node = Word(st + 0x14);
    if (Mem(node, 0xA4)) return sLastNode = node;
    sWalking = sLastNode != 0;
    return sLastNode;
}

void PortWorldGet(PortWorldView* v) {
    memset(v, 0, sizeof(*v));
    v->why = "no level";
    // 5: a level runs; 7: it is paused under a menu (I.G.O.R., the pause menu), its world still loaded: readable, and
    // the player is not exploring then.
    const s32 state = *(s32*)(gScriptCtx + 0x18);
    v->inLevel = (state == 5 || state == 7) && sWorldReady;
    if (!v->inLevel) { sLastNode = 0; return; }
    const u8 level = gScriptCtx[0x1C];
    if (level < 0x44) {
        const char* name = *(const char* const*)(gLevelFlags + level * 0x20);
        if (name) snprintf(v->level, sizeof(v->level), "%s", name);
    }
    const u32 player = *(u32*)(gGame + 0xD5F0 + 0x24);
    v->why = "no player";
    if (!Mem(player + 4, 4) || !Mem(Word(player + 4), 0x1C)) { sLastNode = 0; return; }
    const u32 def = Word(player + 4);                    // the character's scene node: position, rotation
    v->hasPlayer = TRUE;
    for (int i = 0; i < 3; i++) v->pos[i] = Real(def + 4 * i);
    for (int i = 0; i < 4; i++) v->rot[i] = Real(def + 0xC + 4 * i);
    // Its forward is its local +y turned by the rotation; on the ground: the angle from +y towards +x.
    const f32 x = v->rot[0], y = v->rot[1], z = v->rot[2], w = v->rot[3];
    const f32 fx = 2.0f * (x * y - w * z), fy = 1.0f - 2.0f * (x * x + z * z);
    v->heading = atan2f(fx, fy);
    const u32 node = PlayerNode(player);
    v->node = node ? (s32)Word(node) : 0;
    v->walking = sWalking;
    if (!node) { v->why = "no map node"; return; }
    if (state != 5) { v->why = "paused"; return; }
    if (*(s32*)(gGame + 0xD5F0 + 0x28) != 2) { v->why = "world phase"; return; }
    if (gCurrentExperiment) { v->why = "challenge"; return; }
    if (*(u32*)(gScriptCtx + 0x148) & 1) { v->why = "paused"; return; }   // ScriptCtx_IsPauseRequested
    if (Conversation_IsActive()) { v->why = "conversation"; return; }
    if (!gScreenSets) { v->why = "no screen"; return; }
    u8* set = ScreenSetsCurrent((u8*)gScreenSets);
    void* scr = set ? ScreenSetFindWidget(set, kExplorationScreen) : NULL;
    if (!scr || !ScreenSetWidgetVisible(set, scr)) { v->why = "exploration screen"; return; }
    v->exploring = TRUE;
    v->why = "";
}

// The graph: a node is {+0 id, +4..+0x10 four exit links (up, right, down, left), +0x34 position, +0x40 type,
// +0x94 challenge}; a link is {+4 one node, +8 the other}. Walked from the player's node every time it is asked for
// (the graph belongs to the level and goes with it).
static u32 sMapLink[1024][4];         // per node of the last PortWorldMap, its links
static u32 sMapNode[1024];
static int sMapCount;
int PortWorldMap(PortMapNode* out, int max) {
    sMapCount = 0;
    if (max <= 0) return 0;
    const u32 player = *(u32*)(gGame + 0xD5F0 + 0x24);
    const u32 start = PlayerNode(player);
    if (!start) return 0;
    static std::unordered_map<u32, int> index;
    static u32 addr[1024];
    if (max > 1024) max = 1024;
    index.clear();
    int n = 0;
    addr[n] = start; index[start] = n++;
    for (int i = 0; i < n; i++) {
        const u32 a = addr[i];
        PortMapNode& o = out[i];
        o.id = (s32)Word(a);
        o.type = Word(a + 0x40);
        o.challenge = Word(a + 0x94);
        for (int k = 0; k < 3; k++) o.pos[k] = Real(a + 0x34 + 4 * k);
        for (int e = 0; e < 4; e++) {
            o.next[e] = -1;
            sMapLink[i][e] = 0;
            const u32 link = Word(a + 4 + 4 * e);
            if (!Mem(link, 0xDC)) continue;
            const u32 na = Word(link + 4), nb = Word(link + 8);
            const u32 other = na == a ? nb : na;
            if (!Mem(other, 0xA4)) continue;
            sMapLink[i][e] = link;
            auto it = index.find(other);
            if (it != index.end()) { o.next[e] = it->second; continue; }
            if (n >= max) continue;
            addr[n] = other; index[other] = n;
            o.next[e] = n++;
        }
    }
    for (int i = 0; i < n; i++) sMapNode[i] = addr[i];
    sMapCount = n;
    return n;
}

// A link is a path record: {+4 one node, +8 the other, +0x18 its waypoints (0x10 bytes: x, y, z, a flag; at most
// 12), +0xD8 how many}. The walker (PathFollowStep, PathAdvanceWaypoint) goes in straight lines from the node it
// leaves through the waypoints in order (from +4's end first) to the other node: that is the path's shape.
// The world's zones (WorldTick's walk, src/game/world_update.cpp): the slot table at gWorldState +0xB0 (0x30 bytes
// each, +4 type (6: a zone), +8 the zone), as many slots as the 13 counters at +0x34..+0x64 of the global settings
// plus one (the last is zone 0); a zone's record (gWorldState +0 -> +0x1A4, gZoneResourceSize bytes each) holds its
// static entities (+0x94 count, records +0x8C, objects +0x120) and dynamic ones (+0x98, +0x90, +0x12C).
// A character the game marks as a quest giver (SetEntityAsQuestGiver -> CharacterShowQuestGiverEffect) has +0x9FC set
// to 1 and the quest effect (0x9AD02496) in its attached effects (+0x94); the game shows it while no quest is taken.
// Only characters whose record's state flags (+0x20) hold 0x200000 or 0xE00 can be one.
int PortWorldQuestGivers(f32 (*out)[3], int max) {
    PortWorldView v;
    PortWorldGet(&v);
    if (!v.inLevel || max <= 0) return 0;
    u8* settings = GetGlobalSettings();
    if (!settings || !Mem((u32)(uintptr_t)settings + 0x34, 0x34)) return 0;
    s32 slots = 0;
    for (u32 off = 0x34; off <= 0x64; off += 4) slots += *(s32*)(settings + off);
    const u32 ws = (u32)(uintptr_t)gWorldState;
    if (slots < 0 || slots > 256 || !Mem(Word(ws), 0x1A8) || !Mem(Word(ws + 0xB0), 0x30)) return 0;
    const u32 zones = Word(Word(ws) + 0x1A4), table = Word(ws + 0xB0);
    if (gZoneResourceSize <= 0 || gZoneResourceSize > 0x10000) return 0;
    int n = 0;
    for (s32 slot = 0; slot <= slots && n < max; slot++) {
        s32 zone = 0;
        if (slot < slots) {
            if (Word(table + 0x30 * slot + 4) != 6) continue;
            zone = (s32)Word(table + 0x30 * slot + 8);
        }
        if (zone < 0 || zone > 64) continue;
        const u32 z = zones + (u32)zone * (u32)gZoneResourceSize;
        if (!Mem(z, 0x130)) continue;
        for (int kind = 0; kind < 2; kind++) {
            const s32 count = (s32)Word(z + (kind ? 0x98 : 0x94));
            const u32 recs = Word(z + (kind ? 0x90 : 0x8C)), objs = Word(z + (kind ? 0x12C : 0x120));
            if (count <= 0 || count > 4096 || !Mem(recs, 0x40 * (u32)count) || !Mem(objs, 4 * (u32)count)) continue;
            for (s32 i = 0; i < count && n < max; i++) {
                const u32 rec = recs + 0x40 * (u32)i, obj = Word(objs + 4 * (u32)i);
                const u32 flags = Word(rec + 0x20);
                // The flag is 1 while the effect is up (other classes use the word for their own), and the effect itself.
                if (!(flags & (0x200000 | 0xE00)) || !Mem(obj + 0x9FC, 4) || Word(obj + 0x9FC) != 1 || !Mem(obj + 4, 4)) continue;
                if (!AttachedEffects_HasEffect((u8*)(uintptr_t)obj + 0x94, 0x9AD02496u)) continue;
                const u32 def = Word(obj + 4);                   // where it stands now (its scene node, as the player's)
                if (!Mem(def, 0xC)) continue;
                for (int k = 0; k < 3; k++) out[n][k] = Real(def + 4 * k);
                n++;
            }
        }
    }
    return n;
}

BOOL PortWorldQuest(char* name, int nameSize, char* goal, int goalSize) {
    if (nameSize > 0) name[0] = 0;
    if (goalSize > 0) goal[0] = 0;
    if (!gSaveSystem || SaveGetCurrentQuest(gSaveSystem) < 0) return FALSE;
    const char* q = QuestLogBook_GetQuestName(NULL);
    if (!q || !*q) return FALSE;
    snprintf(name, (size_t)nameSize, "%s", q);
    if (TextIdFromHash((u32)SaveGetQuestDescription(gSaveSystem)) != -1) {
        const char* d = QuestLogBook_GetQuestDescription(NULL);
        if (d) snprintf(goal, (size_t)goalSize, "%s", d);
    }
    return TRUE;
}

int PortWorldMapPath(int node, int exit, f32 (*out)[3], int max) {
    if (node < 0 || node >= sMapCount || exit < 0 || exit > 3 || max < 2) return 0;
    const u32 link = sMapLink[node][exit], from = sMapNode[node];
    if (!link || !Mem(link, 0xDC)) return 0;
    const u32 na = Word(link + 4), nb = Word(link + 8);
    if ((na != from && nb != from) || !Mem(na, 0x40) || !Mem(nb, 0x40)) return 0;
    s32 count = (s32)Word(link + 0xD8);
    if (count < 0 || count > 12) count = 0;
    if (count > max - 2) count = max - 2;
    const bool forward = na == from;
    int n = 0;
    for (int k = 0; k < 3; k++) out[n][k] = Real(from + 0x34 + 4 * k);
    n++;
    for (s32 w = 0; w < count; w++) {
        const u32 at = link + 0x18 + 0x10 * (u32)(forward ? w : count - 1 - w);
        for (int k = 0; k < 3; k++) out[n][k] = Real(at + 4 * k);
        n++;
    }
    const u32 to = forward ? nb : na;
    for (int k = 0; k < 3; k++) out[n][k] = Real(to + 0x34 + 4 * k);
    return n + 1;
}

int PortSelfTestModApi(void) {
    // 2D registers: an orthographic projection, vertex colour, the group, and generations of their own.
    static PortGx game;
    memset(&game, 0, sizeof(game));
    game.bpGen = 7; game.xfGen = 9;
    game.bp[0x41] = 4;
    static PortDraw2D d;
    PortDraw2DBegin(&d, &game, 0x3F0011);
    f32 p0; memcpy(&p0, &d.regs.xf[0x20], 4);
    BOOL ok = (d.regs.xf[0x26] & 1) && p0 > 0.0031f && p0 < 0.0032f && d.regs.bp[PORT_BP_UI_GROUP] == 0x3F0011 &&
              d.regs.bpGen != game.bpGen && d.regs.xfGen != game.xfGen && (d.regs.bp[0x41] & 4) && d.layout.size == 16 &&
              d.layout.attr[9].mode == 1 && d.layout.attr[11].mode == 1;
    if (ok) PortLog("selftest modapi: ok (2D registers)");
    else PortLog("selftest modapi: failed (2D registers)");
    return ok ? 0 : 1;
}
#endif
