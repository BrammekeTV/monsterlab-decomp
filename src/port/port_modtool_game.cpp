// PC port: the mod tool's game view (include/port/port_modtool.h, docs/concepts/mod-tools.md). No original code.
//
// The model view draws a zone the way the game does, through the game's own code and renderer:
//   - the zone image is copied to its Wii address (MEM2 is mapped at its console address, as for the game) and the
//     loader converts what the engine's draw reads of it (SirSceneDrawConvert: the scene items, their meshes,
//     materials with their records and textures, the batches), as it does when the game reads the zone;
//   - the engine draws each mesh (Sg_DrawListPass: the material type's "before" function, Sg_DrawRecordedMesh sends the batch's
//     display list, the "after" function), in the order of the material passes, into the game's GX FIFO;
//   - the GX command interpreter (port_gx.cpp) runs the stream and the Direct3D 11 renderer (port_gfx_d3d11.cpp)
//     draws it off screen with the game's texture cache and decoder, TEV shaders, vertex formats, light channels,
//     blending and the player's graphics settings (improved lighting, filtering, render scale);
//   - a .part's draws of light are taken out of the stream and drawn added, as in the game (port_mod_parts.cpp);
//   - a monster part's skeleton is posed with one of the animations its zone carries, through the game's player and
//     bone walk (AnimTrack_Sample, Skeleton_BuildBoneMatrices), and its matrix palette is the draw's own (SgModel_RebuildBoneMatrices). A part's space has
//     its up along +z (the bone it goes on stands it up): the view turns it upright.
// What the tool sets itself, as the engine's frame would: the camera (an orbit around the model), the viewport and
// scissor, the clear, the game's light rig (fn_8017514C: light 4 white, which a part's material turns towards the
// camera from the item's +0xA4, as in the constructor; lights 5-7). Without a pose every bone of a skinned
// mesh is at rest. The scene's own lights (SgLights_SelectForRecords picks three per item in a level) are not used.
// "Room exposure" (on by default): the game's own end of the 3D scene (Rend_ApplyPendingMode) over the picture, with the
// Monster Constructor's picture settings from the player's files, at that room's lower exposure bound:
//   - "room glow": the room's blur (frame effect level 3, FrameFx_Flash_Apply): the 80x60 copy of the previous frame,
//     blurred by the downsampling, blended over the scene at alpha 0.37 (ScreenCapture_RenderLayers). The soft halo around bright
//     things. As in the game it feeds back into itself, so the tool runs a few frames until it is steady;
//   - the exposure composite (ScreenCapture_BuildDownsampleChain): the whole picture through three colour tables that follow how dark the
//     place is (ColorRampFade_BuildTables).
#ifdef _WIN32
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <chrono>
#include <string>
#include <vector>

#include <windows.h>
#include <d3d11.h>

#include "port/port.h"
#include "port/port_gx.h"
#include "port/port_mods.h"
#include "port/port_modtool.h"
#include "port/port_stateslots.h"
#include "port/sir_loader.h"
#include "engine/engine.h"
#include "engine/rend.h"
#include "revolution.h"
#include "imgui.h"

extern "C" {
GXFifoObj* GXInit(void* base, u32 size);                             // 0x802488E8 (port_gx.cpp)
void Sg_DrawListPass(u8* list, s32 type, s32 flag, u8* buf);             // 0x80173438: draws a mesh's parts of one pass
void SgPass1_InitDefaults(void* p);                                           // 0x8017A618: a GX state record's defaults
void PassStateRecord_InitDefaults(void* p, s32 idx);                                  // 0x8017ABB8
s32  Rend_SendPassState(void* a, void* b, void* c, void* d);                 // 0x8017B9BC: sends a GX state record where it differs from another
void fn_8012A79C(u8* dst, u8* src);                                   // 0x8012A79C: copies a level's 0xA0 bytes of picture settings
void ColorRampFade_BuildTables(u8* p);
void ColorRampFade_Update(u8* p, f32 dt);                             // 0x8015F224: the exposure follows the last frame's brightness                                              // 0x8015F4CC: the exposure's three colour tables from the settings
void RendInitTargets(void);                                           // 0x80157668: the targets of the end of the scene
void Rend_ApplyPendingMode(void);                                               // 0x80150014: the end of the 3D scene
void Rend_ApplyPendingRenderMode(void);                                               // 0x80150148: the frame's default GX state
void FrameFx_Flash_Apply(u8* mgr, u8* rec);                                   // 0x80162E4C: a blur effect's vertex colours
void fn_80156F40(s32 layer);                                          // 0x80156F40: a blur layer on
void fn_80156F58(s32 layer);                                          // 0x80156F58: and off
extern f32 lbl_805FF2B0;       // 0x805FF2B0: the strength of the level 3 blur (0.37)
extern s32 gFrameBufferWidth;       // 0x805FB550: frame buffer width
extern s32 gFrameBufferHeight;       // 0x805FB554: and height
extern s32 gPendingRenderMode;       // 0x805FB520: the frame has a scene to end
extern s32 gCachedTexImageAddr[];     // 0x8040ADF0: the images the post-process last loaded (it skips a reload)
extern s32 gCachedTlutIndex[];     // 0x8040AE10
void AnimTrack_ResolveKeyPointers(u8* player);                                         // 0x8016A3F8: the channels' first keys
void AnimTrack_SeekKeys(u8* player);                                         // 0x8016A43C: the keys at the player's time
void AnimTrack_Sample(u8* player);                                         // 0x8016A788: the bones' positions and rotations from them
void Skeleton_BuildBoneMatrices(u8* skeleton);                                       // 0x80173944: the bones' matrices (each on its parent)
u8*  SgModel_RebuildBoneMatrices(u8* item, f32* scale);                               // 0x801704F8: the skinned draw's matrix palette
extern void* gCurrentCamera;     // 0x805FB5F8: the camera in use (its view at +0x90)
extern s32   gCameraSetCounter;     // 0x805FB5FC: counts the cameras set (an item's palette is made once per camera)
extern u8 gLightFogSettings[];      // 0x8040D500: the picture settings in use
extern u8 gRenderTargetTables[];      // 0x80401C30 (render targets; the first three words: the colour tables)
extern u8 lbl_805FB598[];      // 0x805FB598
// The SDK's GX state calls (port_gxstate.cpp)
void GXSetZMode(s32 enable, s32 func, s32 update);
void GXSetBlendMode(s32 type, s32 src, s32 dst, s32 op);
void GXSetColorUpdate(s32 on);
void GXSetAlphaUpdate(s32 on);
void GXSetDither(u32 on);
void GXSetZCompLoc(s32 beforeTex);
void GXSetDstAlpha(s32 enable, s32 alpha);
void GXSetPixelFmt(s32 pixFmt, s32 zFmt);
void GXSetAlphaCompare(s32 comp0, s32 ref0, s32 op, s32 comp1, s32 ref1);
void GXSetZTexture(s32 op, s32 fmt, s32 bias);
void GXSetFog(s32 type, u8* color, f32 startZ, f32 endZ, f32 nearZ, f32 farZ);
void GXSetTexCoordGen2(s32 coord, s32 func, s32 src, s32 mtx, s32 normalize, s32 postMtx);
void GXSetNumTexGens(s32 count);
void GXSetCoPlanar(s32 enable);
void GXSetCullMode(s32 mode);
void GXSetClipMode(s32 mode);
void GXSetNumChans(s32 count);
void GXSetChanCtrl(s32 chan, s32 enable, s32 ambSrc, s32 matSrc, s32 lightMask, s32 diffFn, s32 attnFn);
void GXSetChanAmbColor(s32 chan, u8* color);
void GXSetChanMatColor(s32 chan, u8* color);
void GXSetTevKColorSel(s32 stage, s32 sel);
void GXSetTevKAlphaSel(s32 stage, s32 sel);
void GXSetTevSwapMode(s32 stage, s32 rasSel, s32 texSel);
void GXSetTevSwapModeTable(s32 table, s32 r, s32 g, s32 b, s32 a);
void GXSetTevDirect(s32 stage);
void GXSetNumIndStages(s32 count);
void GXFlush(void);
HANDLE PortGfxSharePicture(f32* uv);
void View_PushCamera(u8* camera);                                         // 0x8016FB20: makes a camera current (axes, projection, view)
void fn_8016E304(u8* camera);                                         // 0x8016E304: the camera's frustum corners and planes (+0x120, +0xC0)
void RendSetFog(const f32* colour, f32 start, f32 end);                // 0x8015150C: the fog's colour and range
void GX_SendFogRange(void);                                           // 0x80151264
void Fog_EnableOnce(void);                                            // 0x801514D4
void Fog_Disable(void);                                               // 0x801514F0
extern u8 gFogEnabled;                                                // 0x805FB524
void SgLights_Accumulate(u8* list);                                   // 0x80184604: a scene list's ambient and directional lights
void RenderObjectWorld_AddModelEx(void* list, void* item, s32 owned);  // 0x80184314: puts an item on a scene list
void Sg_DrawWorldList(u8* list, s32 bloom);                                // 0x80185A64: draws a scene list (culling, lights per item, the draw queue)
// The particle effects (effects.cpp, particle.cpp, session.cpp).
void ParticleEffectMgr_CreatePools(u8* mgr, void* buf0, u32 size0, void* buf1, u32 size1, void* buf2, u32 size2);   // 0x801C76FC: the manager's pools
void ParticleEffectMgr_FreePools(u8* mgr);                                            // 0x801C7874: and their release
s32  SpawnEffectAt(void* mgr, u32 effect, const f32 pos[4], u8** owner);   // 0x801C80E0
void fn_801CE7FC(u8* mgr, f32 dt);                                    // 0x801CE7FC: a frame of every running effect
void ParticleEffects_DrawSorted(u8* mgr, s32 screen);                 // 0x801CB414
void ParticleEmitter_SetDirection(u8* emitter, const f32* dir);                       // 0x801CA004: the way an emitter points
void ShadowDepthTest_Enable(void);
void ShadowDepthWrite_Enable(void);
s32  HeapInit(u8* heap, u8* mem, u32 size);                           // memory.cpp: the engine's heap (ObjAlloc, MemAllocDefault)
extern u8  gMainHeap[];                                               // 0x8047CAC0
extern u8  gParticleEffectMgr[];                                      // 0x8047C760 (0x30 bytes)
extern u32 gRandomSeed;
extern s32 gRandomIndex;
extern s32 gCameraStackDepth;                                         // 0x805FB600
extern u8* gSgMem;                                                    // 0x805FB608: the scene graph's memory callbacks
void* SgLight_Create(s32 kind, const void* name);                     // 0x80172F70
void  SgLight_Refresh(u8* light);                                     // 0x80172E84
extern u8* gPadRegTable;                                              // 0x805FB490: the pad registers (the light rig's debug buttons read them)
extern u8* gDefaultLight;                                             // 0x805FB5DC: the light a camera turns (fn_8016DDAC)
void* OSInitAlloc(void* lo, void* hi, int maxHeaps);                  // port_os.cpp
int   OSCreateHeap(void* lo, void* hi);
int   OSSetCurrentHeap(int heap);
void* fn_80330D80(s32 size);                                          // MSL malloc (port_os.cpp)
void  fn_80330E20(void* p);                                           // and free                                 // port_gfx_d3d11.cpp: the shown picture for another device
extern u8  gPassStateRecords[];    // 0x80412B10 (4 record pointers): the GX state last sent, per pass (PassStateRecords_Create makes them)
extern s32 sRendDLFlushedEnd;      // 0x805FB4C8 (render budget)
extern u8  gSkinnedViewMatrix[];    // 0x80401000: the view matrix the skinned draws start from
extern s32 sRendDLCapacity;      // 0x805FB4C4 (display list write offset): the skinned pass's matrices go there
extern s32 sRendDLBytesLeft;      // 0x805FB4CC (display list bytes left)
extern u8* sRendDLCursor;      // 0x805FB4D0 (base of the open display list)
extern u8  lbl_805FB618;      // 0x805FB618: type 1 materials put light 4 at the item's light direction
}
extern u8 gParticleLibrary[];     // 0x8047C730 (0x30 bytes): the effect library in use (+0x0C count, +0x10 records, +0x14 sorted)

namespace {

BOOL sReady;
u8*  sFifo;
const u32 kFifoSize = 1u << 20;
u32  sLoadedBase, sLoadedSize;
// A level zone's type 2 scene objects (Wii addresses) and their item lists (+0x4C): what the game draws the zone with
// (RenderObjectWorld_Draw: SgLights_Accumulate, Sg_DrawWorldList).
std::vector<u32> sSceneObjects, sSceneLists;
const void* sLoadedKey;
std::string sLoadError;
// At the top of MEM2, where the GX reads it (physical addresses): the skinned pass's output and the rest palette.
const u32 kScratch = 0x93C00000u, kScratchSize = 0x00200000u;
const u32 kPalette = 0x93E00000u, kPaletteSize = 0x00030000u;
// Behind the palette: the targets of the end of the scene (about 1.4 MB).
const u32 kTargets = 0x93E40000u, kTargetsEnd = 0x94000000u;

void Bp(u32 v) { PortGxWrite8(0x61); PortGxWrite32(v); }
void Cp(u8 reg, u32 v) { PortGxWrite8(0x08); PortGxWrite8(reg); PortGxWrite32(v); }
void Xf(u16 addr, const u32* v, u32 n) {
    PortGxWrite8(0x10); PortGxWrite16((u16)(n - 1)); PortGxWrite16(addr);
    for (u32 i = 0; i < n; i++) PortGxWrite32(v[i]);
}
void XfF(u16 addr, const f32* v, u32 n) {
    PortGxWrite8(0x10); PortGxWrite16((u16)(n - 1)); PortGxWrite16(addr);
    for (u32 i = 0; i < n; i++) PortGxWriteF32(v[i]);
}
void Xf1(u16 addr, u32 v) { Xf(addr, &v, 1); }

// The GX state the SDK's GXInit leaves (the port's GXInit writes only a few registers; on the console the rest is
// GXInit's work): the engine's per-pass state records start from it (PassStateRecord_InitDefaults) and send only what differs.
void SdkDefaults(void) {
    u8 black[4] = {0, 0, 0, 0}, white[4] = {255, 255, 255, 255};
    GXSetNumChans(0);
    for (s32 c = 4; c <= 5; c++) {                     // GX_COLOR0A0, GX_COLOR1A1: off, ambient from the register, material from the vertex
        GXSetChanCtrl(c, 0, 0, 1, 0, 0, 2);
        GXSetChanAmbColor(c, black);
        GXSetChanMatColor(c, white);
    }
    GXSetNumTexGens(1);
    for (s32 i = 0; i < 8; i++) GXSetTexCoordGen2(i, 1, 4 + i, 60, 0, 125);   // 2x4 from texture coordinate i, identity matrices
    GXSetNumIndStages(0);
    for (s32 i = 0; i < 16; i++) {
        GXSetTevKColorSel(i, 6);                       // 1/4
        GXSetTevKAlphaSel(i, 0);                       // 1
        GXSetTevSwapMode(i, 0, 0);
        GXSetTevDirect(i);
    }
    GXSetTevSwapModeTable(0, 0, 1, 2, 3);              // RGBA, RRRA, GGGA, BBBA
    GXSetTevSwapModeTable(1, 0, 0, 0, 3);
    GXSetTevSwapModeTable(2, 1, 1, 1, 3);
    GXSetTevSwapModeTable(3, 2, 2, 2, 3);
    GXSetAlphaCompare(7, 0, 0, 7, 0);                  // always
    GXSetZTexture(0, 0x11, 0);
    GXSetFog(0, black, 0.0f, 1.0f, 0.1f, 1.0f);
    GXSetBlendMode(0, 4, 5, 0);
    GXSetColorUpdate(1);
    GXSetAlphaUpdate(1);
    GXSetZMode(1, 3, 1);                               // less or equal, written
    GXSetZCompLoc(1);
    GXSetDither(1);
    GXSetDstAlpha(0, 0);
    GXSetPixelFmt(0, 0);
    GXSetCullMode(2);                                  // back faces
    GXSetCoPlanar(0);
    GXSetClipMode(0);
    const f32 ident[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    XfF(60 * 4, ident, 12);                            // GX_IDENTITY: the texture matrix of texture coordinates the list does not move
    XfF(0x500 + 61 * 4, ident, 12);                    // GX_PTIDENTITY: the post-transform matrix
    // The material's eight post-transform matrices: a record without one means identity (Rend_SendPassState loads the
    // identity when the state it replaces had one).
    for (u16 i = 0; i < 8; i++) XfF((u16)(0x500 + i * 12), ident, 12);
    GXFlush();
}

// The engine's renderer as the boot leaves it, for what this view uses: the GX FIFO, the four per-pass state
// records (PassStateRecords_Create, with the game's own initialisation), no display-list budget.
bool Start(std::string* error) {
    if (sReady) return true;
    // Its overlay makes a Dear ImGui context of its own, which becomes the current one only when there is none.
    ImGui::SetCurrentContext(NULL);
    BOOL started = PortGfxStart(FALSE);
    if (!started) { *error = "the game's renderer did not start"; return false; }
    sFifo = (u8*)PortHostAlloc(kFifoSize);
    if (!sFifo) { *error = "out of memory"; return false; }
    GXInit(sFifo, kFifoSize);
    for (int i = 0; i < 4; i++) {
        if (*(void**)(gPassStateRecords + i * 4)) continue;
        u8* rec = (u8*)PortHostAlloc(0xD20 + 16);
        if (!rec) { *error = "out of memory"; return false; }
        rec = (u8*)(((uintptr_t)rec + 15) & ~(uintptr_t)15);
        memset(rec, 0, 0xD20);
        SgPass1_InitDefaults(rec);
        *(void**)(gPassStateRecords + i * 4) = rec;
        PassStateRecord_InitDefaults(rec, i);
    }
    sRendDLFlushedEnd = 0x7FFFFFFF;
    // The C heap the game's malloc takes from (fn_80330D80; the boot's SysInit makes it): the draw queue of a level's
    // scene lists lives there.
    const int heap = OSSetCurrentHeap(-1);
    OSSetCurrentHeap(heap);
    if (heap < 0) {
        const u32 heapSize = 16u << 20;
        u8* lo = (u8*)PortHostAlloc(heapSize);
        if (lo) {
            u8* first = (u8*)OSInitAlloc(lo, lo + heapSize, 1);
            OSSetCurrentHeap(OSCreateHeap(first, lo + heapSize));
        }
    }
    SdkDefaults();
    sReady = TRUE;
    return true;
}

// A level zone's scene objects, in its file bytes (big-endian): a type 2 object (+0x04 == 2) whose list (+0x4C) has a
// count (+0x0C) and a first item node (+0x04) whose item (node - 0xB8) draws one of the zone's meshes (+0x10); its
// lights hang at +0x10 (SceneObjectPlan). Parts have none: they are drawn item by item.
void FindSceneObjects(const u8* zone, u32 size, const MtZone& z) {
    sSceneObjects.clear();
    sSceneLists.clear();
    if (getenv("PORT_MODTOOL_OWNDRAW") || !z.anims.empty()) return;
    auto be = [&](u32 o) { return (u32)zone[o] << 24 | (u32)zone[o + 1] << 16 | (u32)zone[o + 2] << 8 | zone[o + 3]; };
    auto in = [&](u32 a, u32 n) { return a >= z.base && (u64)a - z.base + n <= size; };
    std::vector<u32> meshes(z.meshAt);
    std::sort(meshes.begin(), meshes.end());
    for (u32 o = 0; o + 0x50 <= size; o += 4) {
        if (be(o + 4) != 2) continue;
        const u32 list = be(o + 0x4C);
        if (!in(list, 0x6C)) continue;
        const u32 node = be(list - z.base + 4), count = be(list - z.base + 0xC);
        // The zone begins with its own; its list can be empty (castle_saw: only entities' models) or begin with a mesh
        // the tool does not read (castle_arm_wrestle).
        const bool own = !o && count <= 100000 && (count ? in(node - 0xB8, 0xB8 + 0xC) : !node);
        if (!own) {
            if (!count || count > 100000 || !in(node - 0xB8, 0xB8 + 0xC)) continue;
            const u32 mesh = be(node - 0xB8 - z.base + 0x10);
            if (!in(mesh, 0x78) || !std::binary_search(meshes.begin(), meshes.end(), mesh - z.base)) continue;
        }
        if (std::find(sSceneLists.begin(), sSceneLists.end(), list) != sSceneLists.end()) continue;
        sSceneObjects.push_back(z.base + o);
        sSceneLists.push_back(list);
    }
}

// The scene graph's memory as the game's draw of a scene list asks for it: the per-frame arrays (allocTemp) and
// their release (+0x10), from the C heap.
void* SgAlloc(u32 size, u32, int, const char*, u32) { return fn_80330D80((s32)size); }
void  SgFree(void* p) { if (p) fn_80330E20(p); }
void* SgAllocTemp(u32 size) { return fn_80330D80((s32)size); }
void* SgRealloc(void* p, u32 size) { void* q = fn_80330D80((s32)size); if (p && q) { memcpy(q, p, size); fn_80330E20(p); } return q; }
EngineMemCallbacks sSgMemTool = {SgAlloc, SgFree, SgAllocTemp, SgRealloc, SgFree};

void ObjectsPoseForEffects(f32 clock);
bool ObjectEffectPlace(s32 effect, f32* world, bool* turned);

// A level's placed effects, spawned as WorldOnZoneLoaded spawns them and run by the game's particle code. Zone 0, where
// their definitions, textures and meshes lie, is at its own address next to the shown zone.
struct Effects {
    MtEffects want;              // what MtGameViewSetEffects asked for; no `placed`: none
    MtEffects have;              // what runs
    std::vector<u8*> instances;  // the running effects (their owner words: the game clears one when its effect ends)
    u64 zone0Hash = 0;           // of the zone 0 that lies converted at have.zone0Base; 0: none does
    u32 zone0Size = 0, zone0Base = 0;
    u32 generation = ~0u;        // sGeneration when `have` was last checked
    bool running = false;
    u64 stepped = 0;             // when they were last moved on (MtProfNow)
};
Effects sFx;
const f32 kEffectsSettle = 5.0f; // seconds run at the start: the longest-lived smoke is there from the first picture

bool SamePlaced(const std::vector<MtEffect>& a, const std::vector<MtEffect>& b) {
    return a.size() == b.size() && (a.empty() || !memcmp(a.data(), b.data(), a.size() * sizeof(MtEffect)));
}
void EffectsStop(void) {
    if (sFx.running) ParticleEffectMgr_FreePools(gParticleEffectMgr);
    sFx.running = false;
    sFx.instances.clear();
}
// The effects that objects carry, where those are now (AttachedEffects_Update): the emitters' positions, and the
// direction of the emitter's second axis.
void EffectsFollow(const std::vector<MtEffect>& placed) {
    for (size_t i = 0; i < sFx.instances.size() && i < placed.size(); i++) {
        const u8* fx = sFx.instances[i];
        f32 w[12];
        bool turned;
        if (placed[i].object < 0 || !fx || !ObjectEffectPlace(placed[i].object, w, &turned)) continue;
        const f32 pos[4] = {w[9], w[10], w[11], 0};
        const bool none = fabsf(w[3]) <= 0.0001f && fabsf(w[4]) <= 0.0001f && fabsf(w[5]) <= 0.0001f;
        const f32 dir[4] = {none ? 0 : w[3], none ? 0 : w[4], none ? 1 : w[5], 0};
        for (s32 k = 0; k < *(const s32*)(fx + 0xC); k++)
            if (u8* emitter = *(u8* const*)(fx + 0x14 + k * 4)) {
                memcpy(emitter + 0x10, pos, sizeof(pos));
                if (turned) ParticleEmitter_SetDirection(emitter, dir);
            }
    }
}
// The memory of a zone about to be read to [base, base + size): zone 0 of the effects is gone when it lies there.
void EffectsMakeWay(u32 base, u32 size) {
    if (!sFx.zone0Hash || base >= sFx.zone0Base + sFx.zone0Size || sFx.zone0Base >= base + size) return;
    EffectsStop();
    sFx.zone0Hash = 0;
}
u64 HashOf(const u8* p, u32 n) {
    u64 h = 0xCBF29CE484222325ull ^ n, w;
    for (u32 i = 0; i + 8 <= n; i += 8) { memcpy(&w, p + i, 8); h = (h ^ w) * 0x100000001B3ull; h ^= h >> 32; }
    return h ? h : 1;
}
// Zone 0 at its address with the effect library converted.
bool EffectsLoad(const MtEffects& fx) {
    const u64 hash = HashOf(fx.zone0, fx.zone0Size);
    if (sFx.zone0Hash == hash && sFx.zone0Base == fx.zone0Base && sFx.zone0Size == fx.zone0Size && sFx.have.library == fx.library &&
        sFx.have.count == fx.count) return true;
    EffectsStop();
    sFx.zone0Hash = 0;
    if (fx.zone0Base < 0x90000000u || (u64)fx.zone0Base + fx.zone0Size > kScratch) return false;
    if (fx.zone0Base < sLoadedBase + sLoadedSize && sLoadedBase < fx.zone0Base + fx.zone0Size) return false;   // the shown zone is there
    u8* at = (u8*)(uintptr_t)fx.zone0Base;
    memcpy(at, fx.zone0, fx.zone0Size);
    PortNoteSectionData(at, fx.zone0Size);
    SirReloc r;
    SirRelocInit(&r, NULL, NULL);
    SirRelocAddRange(&r, 0x90000000u, PORT_MEM2_SIZE, (u8*)(uintptr_t)0x90000000u);
    const SirError e = SirEffectLibraryConvert(&r, at, fx.zone0Size, fx.zone0Base, fx.library, fx.count);
    if (e != SIR_OK) { fprintf(stderr, "[modtool] the level's effects are not shown: %s\n", SirErrorText(e)); return false; }
    sFx.zone0Hash = hash;
    sFx.zone0Base = fx.zone0Base;
    sFx.zone0Size = fx.zone0Size;
    return true;
}
void EffectsStart(const MtEffects& fx) {
    EffectsStop();
    static u8* pools;
    const u32 kItems = 0x158000, kEmitters = 0x20000, kGroups = 0x6800, kHeap = 4u << 20;   // the pools as in GameSession_Start
    if (!pools) {
        pools = (u8*)PortHostAlloc(kItems + kEmitters + kGroups + kHeap);
        if (!pools) return;
        HeapInit(gMainHeap, pools + kItems + kEmitters + kGroups, kHeap);
    }
    memset(gParticleLibrary, 0, 0x30);
    *(u32*)(gParticleLibrary + 0xC) = fx.count;
    *(u32*)(gParticleLibrary + 0x10) = fx.library;
    gParticleLibrary[0x14] = fx.sorted;
    const u8* rec = (const u8*)(uintptr_t)fx.library;
    for (u32 i = 0; i < fx.count; i++, rec += 0xEC)            // each emitter's definition names its library (fn_8012FFA4)
        for (u32 k = 0; k < *(const u32*)(rec + 4); k++) *(u8**)(*(u8* const*)(rec + 0xC + k * 0x1C) + 0x1DC) = gParticleLibrary;
    memset(gParticleEffectMgr, 0, 0x30);
    ParticleEffectMgr_CreatePools(gParticleEffectMgr, pools, kItems, pools + kItems, kEmitters, pools + kItems + kEmitters, kGroups);
    *(u8**)(gParticleEffectMgr + 0x1C) = gParticleLibrary;
    sFx.running = true;
    gRandomSeed = 1;                                          // the same picture each time
    gRandomIndex = 0x271;
    sFx.instances.assign(fx.placed.size(), NULL);
    for (size_t i = 0; i < fx.placed.size(); i++) {
        const MtEffect& p = fx.placed[i];
        f32 pos[4] = {p.pos[0], p.pos[1], p.pos[2], 0}, w[12];
        bool turned;
        if (p.object >= 0) {
            if (!ObjectEffectPlace(p.object, w, &turned)) continue;
            memcpy(pos, w + 9, 3 * sizeof(f32));
        }
        if (!SpawnEffectAt(gParticleEffectMgr, p.hash, pos, &sFx.instances[i]) || !sFx.instances[i] || p.object >= 0) continue;
        const bool none = fabsf(p.dir[0]) <= 0.0001f && fabsf(p.dir[1]) <= 0.0001f && fabsf(p.dir[2]) <= 0.0001f;
        const f32 dir[4] = {none ? 0 : p.dir[0], none ? 0 : p.dir[1], none ? 1 : p.dir[2], 0};
        for (s32 k = 0; k < *(s32*)(sFx.instances[i] + 0xC); k++)
            if (u8* emitter = *(u8**)(sFx.instances[i] + 0x14 + k * 4)) memcpy(emitter + 0x30, dir, sizeof(dir));
    }
    const f32 dt = 1.0f / 30.0f;
    for (f32 t = 0; t < kEffectsSettle; t += dt) {
        ObjectsPoseForEffects(t - kEffectsSettle);
        EffectsFollow(fx.placed);
        fn_801CE7FC(gParticleEffectMgr, dt);
    }
    ObjectsPoseForEffects(0);
    sFx.stepped = MtProfNow();
}
// Before a picture: the effects asked for, moved on by the time since the last one.
void EffectsUpdate(u32 generation) {
    const MtEffects& w = sFx.want;
    if (w.placed.empty()) { EffectsStop(); return; }
    const bool checked = sFx.running && sFx.generation == generation && w.zone0 == sFx.have.zone0 && w.zone0Size == sFx.have.zone0Size &&
                         w.library == sFx.have.library && w.count == sFx.have.count;
    if (!checked) {
        if (!EffectsLoad(w)) { sFx.have = MtEffects(); return; }
        if (!SamePlaced(w.placed, sFx.have.placed)) EffectsStop();
    }
    if (!sFx.running || !SamePlaced(w.placed, sFx.have.placed)) EffectsStart(w);
    sFx.have = w;
    sFx.generation = generation;
    const u64 now = MtProfNow();
    f32 dt = (now - sFx.stepped) / 1e6f;
    if (dt > 1.0f / 15.0f) dt = 1.0f / 15.0f;                 // after a pause they go on from where they were
    sFx.stepped = now;
    if (sFx.running) EffectsFollow(w.placed);
    if (sFx.running && dt > 0) fn_801CE7FC(gParticleEffectMgr, dt);
}

void ObjectsLoaded(const MtZone& z, u8* at, bool shown);

// The zone at its Wii address, converted as the game converts it when it reads the zone.
bool Load(const void* key, const u8* zone, u32 size, const MtZone& z, bool entities, const char* part, std::string* error) {
    static bool loadedEntities;
    static const bool none = getenv("PORT_MODTOOL_NOOBJECTS") != NULL;   // comparisons
    if (none) entities = false;
    if (sLoadedKey == key && loadedEntities == entities && sLoadedBase == z.base && sLoadedSize == size) {
        if (!sLoadError.empty()) *error = sLoadError;
        return sLoadError.empty();
    }
    loadedEntities = entities;
    sLoadedKey = key; sLoadedBase = z.base; sLoadedSize = size;
    sLoadError.clear();
    if (z.base < 0x90000000u || (u64)z.base + size > kScratch) {
        sLoadError = "the zone's address is not in the part of MEM2 the view uses";
    } else {
        u8* at = (u8*)(uintptr_t)z.base;
        EffectsMakeWay(z.base, size);
        memcpy(at, zone, size);
        PortNoteSectionData(at, size);                // its vertex arrays are file data (big-endian), as in the game
        SirReloc r;
        SirRelocInit(&r, NULL, NULL);
        SirRelocAddRange(&r, 0x90000000u, PORT_MEM2_SIZE, (u8*)(uintptr_t)0x90000000u);
        std::vector<u32> meshes;
        for (size_t i = 0; i < z.meshAt.size(); i++) if (!z.meshPlaced[i]) meshes.push_back(z.base + z.meshAt[i]);
        std::vector<u32> clips;                       // every animation the zone carries, for the pose picker
        for (const MtAnim& a : z.anims) clips.push_back(z.base + a.clip);
        FindSceneObjects(zone, size, z);
        for (const MtEntityModel& m : z.entities) if (!sSceneLists.empty() && m.shown)
            for (const MtClip* c : {&m.start, &m.idle}) if (c->at != ~0u) clips.push_back(z.base + c->at);
        const size_t lists = sSceneObjects.size();
        for (const MtEntityModel& m : z.entities) if (lists && m.shown) sSceneObjects.push_back(m.object);
        SirError e = SirSceneDrawConvert(&r, at, size, z.base, z.itemAt.data(), (u32)z.itemAt.size(), meshes.data(), (u32)meshes.size(),
                                         clips.data(), (u32)clips.size(), sSceneObjects.data(), (u32)sSceneObjects.size());
        if (e != SIR_OK && !sSceneObjects.empty()) {   // the objects refused: the tool's own draw of the items
            sSceneObjects.clear();
            sSceneLists.clear();
            memcpy(at, zone, size);
            SirRelocInit(&r, NULL, NULL);
            SirRelocAddRange(&r, 0x90000000u, PORT_MEM2_SIZE, (u8*)(uintptr_t)0x90000000u);
            e = SirSceneDrawConvert(&r, at, size, z.base, z.itemAt.data(), (u32)z.itemAt.size(), meshes.data(), (u32)meshes.size(),
                                    clips.data(), (u32)clips.size());
        }
        if (e != SIR_OK) sLoadError = std::string("the loader refuses the zone's meshes: ") + SirErrorText(e);
        // A list's items: their callback before they are drawn (+0x30, +0x34) is the entity's, set when the level
        // runs (the file has what was there when it was written); no entity here, so none (as port_modmodels.cpp).
        for (u32 list : sSceneLists) {
            u32 guard = 100000;
            for (u8* node = *(u8**)(uintptr_t)(list + 4); node && guard--; node = *(u8**)node) memset(node - 0xB8 + 0x30, 0, 8);
        }
        // The entities' models: at the entities' start places, on the level's list as the game puts them (Entity_Activate).
        for (const MtEntityModel& m : z.entities) {
            if (!sLoadError.empty()) break;
            u8* item = at + m.item;
            memcpy(*(u8**)(item + 4), m.m, sizeof(m.m));
            if (sSceneLists.empty() || !m.shown || !entities) continue;
            memset(item + 0x30, 0, 8);
            RenderObjectWorld_AddModelEx((void*)(uintptr_t)sSceneLists[0], item, 0);
        }
        ObjectsLoaded(z, at, entities && sLoadError.empty() && !sSceneLists.empty());
        PortModPartsToolView(sLoadError.empty() ? part : NULL, at);
    }
    if (!sLoadError.empty()) *error = sLoadError;
    return sLoadError.empty();
}

inline f32 RdF(const u8* p) { f32 f; memcpy(&f, p, 4); return f; }

// A material's draw sends its GX state record where it differs from the pass's record (gPassStateRecords[pass]), and the
// draw after it sends the pass's record back (SgPass1_BeginDraw, SgPass1_EndDraw): between materials the GX holds the pass's
// state. The game starts from it; here the engine sends the whole of it at the start of a pass, against a record
// that differs from it in every field (SirGxStateSlot: words, bytes and halves; the material pointer stays NULL).
void SendPassState(s32 pass) {
    static u8 other[SIR_GX_STATE_SIZE + 16];
    u8* rec = *(u8**)(gPassStateRecords + pass * 4);
    u8* o = (u8*)(((uintptr_t)other + 15) & ~(uintptr_t)15);
    memcpy(o, rec, SIR_GX_STATE_SIZE);
    for (u32 off = 4; off < SIR_GX_STATE_SIZE; off += 4) {
        u8 slot = SirGxStateSlot(off);
        if (slot == SIR_GX_PTR) continue;
        if (slot == SIR_GX_WORD) { u32* w = (u32*)(o + off); *w = *w == 0 ? 1 : 0; continue; }
        if (slot == SIR_GX_BYTES) { for (int k = 0; k < 4; k++) o[off + k] = o[off + k] == 0 ? 1 : 0; continue; }
        const u32 half = slot == SIR_GX_BYTES_U16 ? 2 : 0, bytes = slot == SIR_GX_BYTES_U16 ? 0 : 2;
        u16* h = (u16*)(o + off + half); *h = *h == 0 ? 1 : 0;
        for (u32 k = 0; k < 2; k++) o[off + bytes + k] = o[off + bytes + k] == 0 ? 1 : 0;
    }
    Rend_SendPassState(rec, lbl_805FB598, o, NULL);
}


// The game draws a mesh with bones through its skinned pass (Sg_DrawListPass's flag: the bone palette): a mesh one of
// whose batches has vertex groups (+0x1C).
bool Skinned(const u8* mesh) {
    for (s32 i = 0; i < *(const s32*)(mesh + 0x6C); i++)
        if (*(const s32*)(*(const u8* const*)(mesh + 0x74 + i * 8) + 0x1C) > 0) return true;
    return false;
}

void Mul34(const f32* a, const f32* b, f32* o) {     // 3x4 matrices (GX rows), o = a * b
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 4; c++) o[r * 4 + c] = a[r * 4] * b[c] + a[r * 4 + 1] * b[4 + c] + a[r * 4 + 2] * b[8 + c];
        o[r * 4 + 3] += a[r * 4 + 3];
    }
}

// Position matrix 0 (and the normal matrix): view x model, as the engine loads them before it draws a mesh. A
// skinned mesh's list loads its own matrices (indexed XF loads) from what the skinned pass made of the bone
// palette (Sg_SkinVertices). For a mesh without a pose every bone is at rest, so `kPalette` repeats view x model.
// Made once per draw and frame (MakeMatrix); the palette is filled only for a skinned mesh at rest, and only when its
// matrix differs from what the palette holds: 4096 matrices for each of a level's thousands of draws in each pass
// was most of a frame.
struct DrawMatrix { f32 m[12]; f32 n[9]; };
void MakeMatrix(const f32* view, const f32* model, DrawMatrix* o) {
    Mul34(view, model, o->m);
    for (int r = 0; r < 3; r++) {
        const f32* m = o->m + r * 4;
        f32 len = sqrtf(m[0] * m[0] + m[1] * m[1] + m[2] * m[2]);
        f32 s = len > 1e-12f ? 1.0f / len : 1.0f;
        for (int c = 0; c < 3; c++) o->n[r * 3 + c] = m[c] * s;
    }
}
f32 sPaletteHolds[12];
bool sPaletteValid;
void LoadMatrix(const DrawMatrix& d, bool restPalette) {
    XfF(0x000, d.m, 12);
    XfF(0x400, d.n, 9);
    if (restPalette && (!sPaletteValid || memcmp(sPaletteHolds, d.m, sizeof(d.m)))) {
        f32* pal = (f32*)(uintptr_t)kPalette;
        for (u32 i = 0; i < kPaletteSize / 0x30; i++) memcpy(pal + i * 12, d.m, sizeof(d.m));
        memcpy(sPaletteHolds, d.m, sizeof(d.m));
        sPaletteValid = true;
    }
    memcpy(gSkinnedViewMatrix, d.m, sizeof(d.m));
}

// The posed items' matrix palettes, the tool's own: the block an item has in the file (+0x38) can be smaller than
// its palette (the game makes it anew when it creates the item).
const s32 kBones = 128, kPosedItems = 32;
f32 sPalettes[kPosedItems][kBones * 12];

// The skeleton of a scene item put into a pose of the game's: the clip at `time` through the game's player
// (AnimTrack_Sample) and bone walk (Skeleton_BuildBoneMatrices). False: the item has no skeleton the pose can go on.
bool Pose(u8* item, const u8* clip, f32 time) {
    u8* skel = *(u8**)(item + 0xB0);
    if (!skel || *(s32*)(skel + 8) <= 0 || *(s32*)(skel + 8) > kBones) return false;
    u8* player = *(u8**)(skel + 0x14);
    if (!player || *(s32*)(player + 4) != 0) return false;
    s32 channels = *(const s32*)(clip + 0x18);
    if (channels > *(s32*)(player + 0x0C)) channels = *(s32*)(player + 0x0C);
    if (channels != *(s32*)(skel + 8)) return false;            // another skeleton's clip
    *(const u8**)(player + 0x14) = clip;
    *(s32*)(player + 0x10) = channels;
    *(f32*)(player + 0x24) = time;
    *(s32*)(player + 0x1C) = 0;
    AnimTrack_ResolveKeyPointers(player);
    AnimTrack_SeekKeys(player);
    AnimTrack_Sample(player);
    Skeleton_BuildBoneMatrices(skel);
    return true;
}

// A level's objects play the animation they start with (MtObjectStarts), through the same player and bone walk. Only
// those in view are posed, and one whose clip never moves a bone is posed once.
struct Animated {
    u8* item;
    const u8* clip;
    f32 speed, length;
    bool once, moves, effects;   // effects: some hang on its bones
    f32 root[3];                 // where the clip has the first bone at its start
};
std::vector<Animated> sAnimated;
std::vector<u8*> sObjectItems;               // per MtZone::entities
std::vector<MtObjectEffect> sObjectEffects;  // MtZone::objectEffects
f32 sObjectClock;                            // seconds since they started
u64 sObjectStepped;
bool sObjectsMove;                           // one in the last picture is not at rest

// The game takes the first bone's place out of the skeleton and moves the object by what it changed (AnimActor_Update,
// Prop_UpdateNode; back at the start when the clip starts over): the bones less where the first one started.
bool PoseObject(const Animated& a, f32 clock) {
    f32 t = clock * a.speed;
    if (a.once) t = t < 0 ? 0 : t > a.length ? a.length : t;
    else if (a.length > 0) { t = fmodf(t, a.length); if (t < 0) t += a.length; if (t >= a.length) t = 0; }
    else t = 0;
    if (!Pose(a.item, a.clip, t)) return false;
    u8* skel = *(u8**)(a.item + 0xB0);
    f32* m = *(f32**)(skel + 4);
    for (s32 i = 0; i < *(s32*)(skel + 8); i++, m += 12) for (int k = 0; k < 3; k++) m[9 + k] -= a.root[k];
    return true;
}
void ObjectsLoaded(const MtZone& z, u8* at, bool shown) {
    sAnimated.clear();
    sObjectItems.clear();
    sObjectEffects = z.objectEffects;
    const char* time = getenv("PORT_MODTOOL_TIME");              // seconds since they started (comparisons)
    sObjectClock = time ? (f32)atof(time) : 0;
    sObjectStepped = MtProfNow();
    sObjectsMove = false;
    if (!shown || getenv("PORT_MODTOOL_NOANIMS")) shown = false;
    std::vector<bool> carries(z.entities.size(), false);
    for (const MtObjectEffect& e : z.objectEffects) if (e.model < carries.size() && e.bone >= 0) carries[e.model] = true;
    std::vector<f32> first;
    for (size_t i = 0; i < z.entities.size(); i++) {
        const MtEntityModel& m = z.entities[i];
        u8* item = at + m.item;
        sObjectItems.push_back(item);
        if (!shown || !m.shown) continue;
        // A script's clip that holds one pose is where an object waits for its round to begin, out of sight (organ
        // pipes under the floor, the cauldron, the grow juice's heart): those play their idle animation.
        for (const MtClip* c : {&m.start, &m.idle}) {
            if (c->at == ~0u) continue;
            const u8* clip = at + c->at;
            Animated a = {item, clip, c->speed, *(const f32*)(clip + 0x20), c->once, false, carries[i], {0, 0, 0}};
            if (!PoseObject(a, 0)) continue;
            const u8* skel = *(u8**)(item + 0xB0);
            const f32* bones = *(const f32**)(skel + 4);
            const size_t n = *(const s32*)(skel + 8) * 12;
            memcpy(a.root, bones + 9, sizeof(a.root));
            PoseObject(a, 0);
            first.assign(bones, bones + n);
            for (int k = 1; k < 8 && !a.moves; k++) {
                PoseObject(a, a.length * k / 7.3f / a.speed);
                for (size_t j = 0; j < n && !a.moves; j++) a.moves = fabsf(bones[j] - first[j]) > 0.0005f;
            }
            PoseObject(a, sObjectClock);
            if (!a.moves) continue;
            sAnimated.push_back(a);
            break;
        }
    }
    if (getenv("PORT_MODTOOL_BENCH")) fprintf(stderr, "[modtool] objects: %u, %u of them move, %u effects on them\n", (u32)z.entities.size(), (u32)sAnimated.size(), (u32)sObjectEffects.size());
}
void ObjectsPoseForEffects(f32 clock) {
    for (const Animated& a : sAnimated) if (a.effects) PoseObject(a, sObjectClock + clock);
}
// Before a picture: the clock moved on by the time since the last one, and the objects the camera can see posed.
void ObjectsUpdate(const f32* view, f32 projX, f32 projY, bool play) {
    const u64 now = MtProfNow();
    const f32 dt = (now - sObjectStepped) / 1e6f;
    sObjectStepped = now;
    if (play) sObjectClock += dt > 1.0f / 15.0f ? 1.0f / 15.0f : dt;
    sObjectsMove = false;
    for (const Animated& a : sAnimated) {
        const u8* mesh = *(u8* const*)(a.item + 0x10);
        const f32 *m = *(f32* const*)(a.item + 4), *c = (const f32*)(mesh + 0x20);
        f32 p[3], q[3], scale = 0;
        for (int k = 0; k < 3; k++) {
            p[k] = m[k] * c[0] + m[3 + k] * c[1] + m[6 + k] * c[2] + m[9 + k];
            const f32 s = m[k * 3] * m[k * 3] + m[k * 3 + 1] * m[k * 3 + 1] + m[k * 3 + 2] * m[k * 3 + 2];
            if (s > scale) scale = s;
        }
        for (int k = 0; k < 3; k++) q[k] = view[k * 4] * p[0] + view[k * 4 + 1] * p[1] + view[k * 4 + 2] * p[2] + view[k * 4 + 3];
        const f32 r = 1.5f * c[3] * sqrtf(scale);                 // limbs reach out of the box of the mesh
        const bool seen = q[2] < r && fabsf(q[0]) * projX <= -q[2] + r * sqrtf(1 + projX * projX) &&
                          fabsf(q[1]) * projY <= -q[2] + r * sqrtf(1 + projY * projY);
        if (seen || a.effects) PoseObject(a, sObjectClock);
        if (seen && !(a.once && sObjectClock * a.speed > a.length + 0.1f)) sObjectsMove = true;
    }
}
// The matrix of an effect on an object (Entity_GetBoneMatrix): item x bone x the emitter's own. `turned`: it gives the
// effect its direction, too.
void Mul43(const f32* a, const f32* b, f32* o) {                      // three axes, then the position
    for (int i = 0; i < 4; i++)
        for (int k = 0; k < 3; k++) o[i * 3 + k] = a[k] * b[i * 3] + a[3 + k] * b[i * 3 + 1] + a[6 + k] * b[i * 3 + 2] + (i == 3 ? a[9 + k] : 0);
}
bool ObjectEffectPlace(s32 effect, f32* world, bool* turned) {
    if (effect < 0 || (size_t)effect >= sObjectEffects.size() || sObjectEffects[effect].model >= sObjectItems.size()) return false;
    const MtObjectEffect& e = sObjectEffects[effect];
    const u8* item = sObjectItems[e.model];
    const f32* m = *(f32* const*)(item + 4);
    *turned = e.bone != MT_FX_AT_FEET;
    if (!*turned) { memcpy(world, m, 12 * sizeof(f32)); return true; }
    const u8* skel = *(u8* const*)(item + 0xB0);
    f32 bone[12];
    if (e.bone >= 0 && skel && e.bone < *(const s32*)(skel + 8)) { Mul43(m, *(f32* const*)(skel + 4) + e.bone * 12, bone); m = bone; }
    Mul43(m, e.local, world);
    return true;
}

// The matrix palette of a posed item for a camera (3x4, GX rows), as the game's draw makes it (SgModel_RebuildBoneMatrices):
// camera x the item's matrix x each bone's (matrix x inverse bind), the rotation scaled by the mesh's scale.
u8* Palette(u8* item, const f32* view, f32 scale, size_t slot) {
    *(f32**)(item + 0x38) = sPalettes[slot];
    static f32 camera[0x100 / 4];
    f32* g = camera + 0x90 / 4;                                 // by columns, then the translation
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) g[c * 3 + r] = view[r * 4 + c];
        g[9 + r] = view[r * 4 + 3];
    }
    gCurrentCamera = camera;
    *(s32*)(item + 0xB4) = gCameraSetCounter - 1;                    // not made for this camera yet
    return SgModel_RebuildBoneMatrices(item, &scale);
}

// A light of the rig: a colour and a direction it shines from (view space), far away as the engine puts light 4
// (SgPass1_BeginDraw: the direction times 1e19), no attenuation.
void LoadLight(int i, u32 rgba, const f32* from) {   // `from` need not be unit length
    u16 a = (u16)(0x600 + i * 0x10);
    Xf1((u16)(a + 3), rgba);
    const f32 att[6] = {1, 0, 0, 1, 0, 0};
    XfF((u16)(a + 4), att, 6);
    const f32 l = sqrtf(from[0] * from[0] + from[1] * from[1] + from[2] * from[2]), n[3] = {from[0] / l, from[1] / l, from[2] / l};
    f32 pos[6] = {n[0] * 1e19f, n[1] * 1e19f, n[2] * 1e19f, -n[0], -n[1], -n[2]};
    XfF((u16)(a + 0xA), pos, 6);
}

// The gRendMem of RendInitTargets: a bump allocator in MEM2, where the GX can read the targets. A gap between
// them, as the game's heap leaves one: the renderer takes a copy that starts where another ends for its next band.
u32 sTargetsAt = kTargets;
void* TargetAlloc(u32 size, u32 align, int, const char*, u32) {
    const u32 a = align < 32 ? 32 : align, at = (sTargetsAt + a - 1) & ~(a - 1);
    if (at + size > kTargetsEnd) return NULL;
    sTargetsAt = at + size + 64;
    memset((void*)(uintptr_t)at, 0, size);
    return (void*)(uintptr_t)at;
}

// The video size and the render targets of the end of the scene, as the boot makes them (640x480).
void Targets(void) {
    static bool made;
    if (made) return;
    made = true;
    static EngineMemCallbacks mem;
    mem.alloc = TargetAlloc;
    gRendMem = &mem;
    gFrameBufferWidth = 640;
    gFrameBufferHeight = 480;
    RendInitTargets();
}

// The picture settings of a level (its world header +0x1A80, `room`: those 0xA0 bytes as in the file), as the game
// takes them over, and the exposure's colour tables for a dark place: the lower of the level's bounds, which in the
// Monster Constructor's room shows a part about 2.5 times as bright as the part is drawn.
// `adapt` (a level): the exposure is the game's own, adapted to the brightness of the frame before (AdaptExposure);
// else the room's lower bound.
bool sAdaptPrimed;               // a frame with the 48x36 copy the adaptation reads has been drawn
void RoomSettings(const u8* room, bool adapt) {
    Targets();
    u8 host[0xA0];
    memcpy(host, room, 4);                                              // two flag bytes
    for (u32 o = 4; o < sizeof(host); o += 4)
        for (u32 k = 0; k < 4; k++) host[o + k] = room[o + 3 - k];      // floats
    u8* p = gLightFogSettings + 0xA0;
    fn_8012A79C(p, host);
    *(s32*)(gLightFogSettings + 0x140) = 0;
    if (!adapt || !sAdaptPrimed) *(f32*)(gLightFogSettings + 0x14C) = *(const f32*)(gLightFogSettings + 0xBC);   // the lower bound
    *(f32*)(gLightFogSettings + 0x158) = 0.0f;                               // the gamma tables again
    ColorRampFade_BuildTables(gLightFogSettings);
}
// A level's exposure, as the game's ColorRampFade_Update settles it (ColorRampFade_SampleLuma, at once as with +0x140):
// the average luma of the picture at 48x36 (drawn at exposure 1), pow(luma, +0xC4) + +0xC8, doubled, within the
// level's bounds (+0xBC, +0xC0), times 2^-(+0xA8), within 0..1. The game reads its own 48x36 copy; the tool's copies
// stay on the card, so it takes the shown picture at that size. < 0: not measured yet.
f32 sLevelExposure = -1;
void SetExposure(f32 e) {
    *(f32*)(gLightFogSettings + 0x14C) = e;
    *(f32*)(gLightFogSettings + 0x158) = 0.0f;
    ColorRampFade_BuildTables(gLightFogSettings);
}
void MeasureExposure(void) {
    u8* p = gLightFogSettings;
    static u8 px[48 * 36 * 4];
    if (!PortGfxThumbnail(48, 36, px)) return;
    const s32 w = (s32)(0.5f + 48.0f * *(f32*)(p + 0xAC)), h = (s32)(0.5f + 36.0f * *(f32*)(p + 0xB0));
    f32 r = 0, g = 0, b = 0;
    for (s32 y = (36 - h) / 2; y < (36 - h) / 2 + h; y++)
        for (s32 x = (48 - w) / 2; x < (48 - w) / 2 + w; x++) { const u8* q = px + (y * 48 + x) * 4; r += q[0]; g += q[1]; b += q[2]; }
    const f32 lum = (0.11f * b + 0.3f * g + 0.59f * r) / (255.0f * (f32)(w * h > 0 ? w * h : 1));
    f32 t = 2.0f * (powf(lum, *(f32*)(p + 0xC4)) + *(f32*)(p + 0xC8));
    f32 lo = *(f32*)(p + 0xBC), hi = *(f32*)(p + 0xC0);
    if (!(lo < hi)) { const f32 k = lo; lo = hi; hi = k; }
    t = t < lo ? lo : t > hi ? hi : t;
    t *= powf(2.0f, -*(f32*)(p + 0xA8));
    sLevelExposure = t < 0 ? 0 : t > 1 ? 1 : t;
    if (getenv("PORT_MODTOOL_EXPOSURE_LOG")) fprintf(stderr, "[modtool] exposure: luma %.3f -> %.3f (bounds %.2f..%.2f, pow %.2f, add %.2f, ev %.2f)\n", lum, sLevelExposure, lo, hi, *(f32*)(p + 0xC4), *(f32*)(p + 0xC8), *(f32*)(p + 0xA8));
}

// The end of the game's 3D scene (Rend_ApplyPendingMode) over what is in the frame buffer: the blur layers that are on, the
// copies of the picture (and its quarter, eighth and 48x36 sizes) and the exposure composite. `glow`: the Monster
// Constructor's blur, the level 3 one, drawn from the last frame's 80x60 copy.
void FrameVertexState(void) {                                          // as RendBeginFrame sets it
    Cp(0x70, 0x41377009); Cp(0x80, 0xC8241209); Cp(0x90, 0x04824120);   // vertex format 0
    Xf1(0x1040, 0x5280); Xf1(0x1050, 0);
    Cp(0x30, 0x3CF3CF00); Cp(0x40, 0x00F3CF3C);                         // identity texture matrices
    Xf1(0x1018, 0x3CF3CF00); Xf1(0x1019, 0x00F3CF3C);
    for (int i = 0; i < 8; i++) gCachedTexImageAddr[i] = gCachedTlutIndex[i] = 0;  // the scene's draws used the samplers
}

void EndScene(bool glow) {
    sRendDLCapacity = 0;
    sRendDLBytesLeft = (s32)kScratchSize;
    sRendDLCursor = (u8*)(uintptr_t)kScratch;
    gPendingRenderMode = 1;
    Rend_ApplyPendingRenderMode();                                     // the state a frame starts with
    FrameVertexState();
    Xf1(0x1009, 1); Xf1(0x103F, 1);
    for (s32 i = 0; i < 3; i++) fn_80156F58(i);
    if (glow) {
        static u8 mgr[0x3620], rec[0xD8];              // what FrameFx_Flash_Apply reads of the effects and of one effect
        memset(mgr, 0, sizeof(mgr));
        *(s32*)(rec + 0x0) = 3;                        // level
        *(f32*)(rec + 0x4) = lbl_805FF2B0;             // strength
        *(f32*)(rec + 0xC) = 1.0f;                     // faded in
        FrameFx_Flash_Apply(mgr, rec);
        fn_80156F40(2);
    }
    gPendingRenderMode = 1;
    Rend_ApplyPendingMode();
    GXFlush();
}

void Copy(bool clear) {
    const u32 W = 640, H = 480;
    Bp(0x49000000u);                                  // the source: the whole frame buffer
    Bp(0x4A000000u | (W - 1) | ((H - 1) << 10));
    Bp(0x4B000000u | (0x00F00000u >> 5));
    Bp(0x4D000000u | (W * 2 / 32));
    Bp(0x4E000000u | 256);
    Bp(0x52000000u | (1 << 14) | (clear ? 1 << 11 : 0) | (1 << 9));   // to the display
}

}  // namespace

static bool GameViewDraw(const u8* zone, u32 size, const MtZone& z, int only, u32 w, u32 h, const MtCamera& cam, const char* part,
                         const u8* room, int frames, std::string* error);
static u32 sGeneration;          // goes up when the zone's bytes changed (MtGameViewForget): the picture is drawn again
void MtGameViewForget(void) { sLoadedKey = NULL; sGeneration++; }

static u64 sProf[MT_PROF_COUNT];
static u32 sProfCalls;
u64 MtProfNow(void) { return (u64)std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
void MtProfAdd(int stage, u64 since) { sProf[stage] += MtProfNow() - since; }
void MtGameViewProfile(void) {
    static const char* const kNames[MT_PROF_COUNT] = {"load", "setup", "matrices", "draw", "end of scene", "readback", "upload"};
    const f64 n = sProfCalls ? sProfCalls : 1;
    fprintf(stderr, "[modtool] game view per frame (%u frames):", sProfCalls);
    for (int i = 0; i < MT_PROF_COUNT; i++) fprintf(stderr, " %s %.2f ms%s", kNames[i], sProf[i] / 1000.0 / n, i + 1 < MT_PROF_COUNT ? "," : "\n");
    memset(sProf, 0, sizeof(sProf));
    sProfCalls = 0;
}

// What a picture of the view depends on: the same key, the same picture (MtGameViewShow draws only when it changed).
struct ViewKey {
    const void* zone; u32 size, base, batches, w, h, generation; s32 only;
    f32 yaw, pitch, dist, animTime, pivot[3], pivotRadius;
    s32 zUp;
    s32 anim; u8 room, glow, play, entities;
    const void* roomBytes; const char* part;
};
static ViewKey sLastKey;
static bool sHaveKey, sInteractive;
static int sSettle;              // frames still to draw after a change while the room's glow becomes steady
void MtGameViewInteractive(bool on) { sInteractive = on; }
static bool sFogOn;
static f32 sFog[6];
void MtGameViewSetFog(const f32* fog) {
    const bool on = fog != NULL;
    if (on != sFogOn || (on && memcmp(fog, sFog, sizeof(sFog)) != 0)) sHaveKey = false;   // draw again
    sFogOn = on;
    if (on) memcpy(sFog, fog, sizeof(sFog));
}

void MtGameViewSetEffects(const MtEffects* fx) {
    static const MtEffects none;
    const MtEffects& f = fx && !getenv("PORT_MODTOOL_NOEFFECTS") ? *fx : none;   // (comparisons)
    if (f.zone0 != sFx.want.zone0 || f.library != sFx.want.library || !SamePlaced(f.placed, sFx.want.placed)) sHaveKey = false;   // draw again
    sFx.want = f;
}
// The effects and the objects in view play on in a view that stands still, about 30 pictures a second, while the tool is the window in front.
static bool PlayDue(void) {
    if (!sInteractive || !(sFx.running || sObjectsMove) || MtProfNow() - sObjectStepped < 30000) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &pid);
    return pid == GetCurrentProcessId();
}

// The picture on the tool's device: the renderer's shared copy (PortGfxSharePicture), else read back and uploaded.
static struct {
    HANDLE handle;
    ID3D11Device* dev;
    ID3D11Texture2D* tex;
    IDXGIKeyedMutex* km;
    ID3D11ShaderResourceView* srv;
    int key;                     // the key the next reader takes: 1 after a new picture, else 0
    bool used, held;
    f32 uv[4];
} sShared;
static ID3D11ShaderResourceView* sUploaded;
static void DropShared(void) {
    if (sShared.srv) sShared.srv->Release();
    if (sShared.km) sShared.km->Release();
    if (sShared.tex) sShared.tex->Release();
    sShared.srv = NULL; sShared.km = NULL; sShared.tex = NULL; sShared.handle = NULL; sShared.dev = NULL; sShared.key = 0;
}
// The renderer's next copy waits for key 0: a picture the reader never took is handed back first.
static void HandBack(void) {
    if (sShared.km && sShared.key == 1 && sShared.km->AcquireSync(1, 0) == S_OK) { sShared.km->ReleaseSync(0); sShared.key = 0; }
}
void MtGameViewSyncBegin(void) {
    sShared.held = sShared.used && sShared.km && sShared.km->AcquireSync(sShared.key, 500) == S_OK;
}
void MtGameViewSyncEnd(void) {
    if (sShared.held) { sShared.km->ReleaseSync(0); sShared.key = 0; }
    sShared.held = sShared.used = false;
}

// The game's renderer has an overlay of its own (port_overlay.cpp) with its own Dear ImGui context: the tool's is
// the current one again afterwards.
ID3D11ShaderResourceView* MtGameViewShow(MtView* v, ID3D11Device* dev, ID3D11DeviceContext* ctx, const u8* zone, u32 size, const MtZone& z,
                                         int only, u32 w, u32 h, const MtCamera& cam, const char* part, const u8* room, f32* uv,
                                         std::string* error) {
    ViewKey k;
    memset(&k, 0, sizeof(k));
    k.zone = zone; k.size = size; k.base = z.base; k.batches = (u32)z.batches.size(); k.w = w; k.h = h; k.generation = sGeneration; k.only = only;
    k.yaw = cam.yaw; k.pitch = cam.pitch; k.dist = cam.dist; k.animTime = cam.animTime; k.pivotRadius = cam.pivotRadius; k.zUp = cam.zUp;
    memcpy(k.pivot, cam.pivot, sizeof(k.pivot));
    k.anim = cam.anim; k.room = room != NULL; k.glow = cam.glow; k.play = cam.play; k.entities = cam.entities;
    k.roomBytes = room; k.part = part;
    ID3D11ShaderResourceView* shown = sShared.srv && sShared.dev == dev ? sShared.srv : sUploaded;
    const bool changed = !sHaveKey || memcmp(&k, &sLastKey, sizeof(k)) != 0;
    if (!changed && sSettle == 0 && shown && !PlayDue()) {           // nothing changed: the picture there is
        if (shown == sShared.srv) { sShared.used = true; memcpy(uv, sShared.uv, sizeof(sShared.uv)); }
        else { uv[0] = uv[1] = 0; uv[2] = uv[3] = 1; }
        return shown;
    }
    // The room's blur feeds on the frame before: the window draws one frame for each of its own and a few more once
    // the view stands still (as the game would); a picture alone (--modtool-shot) draws them all at once.
    const bool level = !sSceneLists.empty() && only < 0;
    const bool glow = room && ((cam.glow && !cam.play) || level);
    int frames = 1;
    if (!glow) sSettle = 0;
    else if (!sInteractive) { frames = level ? 2 : 7; sSettle = 0; }
    else if (changed) sSettle = level ? 1 : 6;
    else if (sSettle > 0) { sSettle--; if (level) frames = 2; }   // else only the effects and objects moved on: the exposure stays
    sLastKey = k;
    sHaveKey = true;
    ImGuiContext* tool = ImGui::GetCurrentContext();
    HandBack();
    bool ok = GameViewDraw(zone, size, z, only, w, h, cam, part, room, frames, error);
    ImGui::SetCurrentContext(tool);
    if (!ok) { sHaveKey = false; return NULL; }
    if (const char* pic = getenv("PORT_MODTOOL_PICTURE")) PortGfxSaveScreenshot(pic);   // the renderer's own picture (comparisons)
    const u64 at = MtProfNow();
    f32 got[4];
    HANDLE hd = getenv("PORT_MODTOOL_READBACK") ? NULL : PortGfxSharePicture(got);
    if (hd && (hd != sShared.handle || dev != sShared.dev)) {
        DropShared();
        if (SUCCEEDED(dev->OpenSharedResource(hd, __uuidof(ID3D11Texture2D), (void**)&sShared.tex)) &&
            SUCCEEDED(sShared.tex->QueryInterface(__uuidof(IDXGIKeyedMutex), (void**)&sShared.km)) &&
            SUCCEEDED(dev->CreateShaderResourceView(sShared.tex, NULL, &sShared.srv))) {
            sShared.handle = hd;
            sShared.dev = dev;
        } else {
            DropShared();
            // Another device that cannot open it (the software rasteriser next to the card): hand the picture back
            // and read it back from now on.
            hd = NULL;
        }
    }
    if (hd) {
        sShared.key = 1;
        sShared.used = true;
        memcpy(sShared.uv, got, sizeof(got));
        memcpy(uv, got, sizeof(got));
        MtProfAdd(MT_PROF_READBACK, at);
        return sShared.srv;
    }
    static std::vector<u32> rgba;
    rgba.assign((size_t)w * h, 0);
    if (!PortGfxThumbnail(w, h, (u8*)rgba.data())) { *error = "the renderer showed no picture"; sHaveKey = false; return NULL; }
    MtProfAdd(MT_PROF_READBACK, at);
    const u64 up = MtProfNow();
    sUploaded = MtViewUpload(v, ctx, rgba.data(), w, h);
    MtProfAdd(MT_PROF_UPLOAD, up);
    uv[0] = uv[1] = 0; uv[2] = uv[3] = 1;
    return sUploaded;
}

static bool GameViewDraw(const u8* zone, u32 size, const MtZone& z, int only, u32 w, u32 h, const MtCamera& cam, const char* part,
                         const u8* room, int frames, std::string* error) {
    const bool dark = room != NULL;
    sProfCalls++;
    u64 at = MtProfNow();
    if (!Start(error) || !Load(zone, zone, size, z, cam.entities, part, error)) return false;
    MtProfAdd(MT_PROF_LOAD, at);
    at = MtProfNow();
    // The camera, as the game's (right-handed, looking down -z; GX rows).
    f32 eye[3], mid[3], nz, fz;
    // The pose, and the box the camera turns around: a posed part lies elsewhere than its vertices as stored.
    const u8* clip = cam.anim >= 0 && cam.anim < (int)z.anims.size() ? (const u8*)(uintptr_t)(z.base + z.anims[cam.anim].clip) : NULL;
    std::vector<bool> posed(z.itemAt.size(), false);
    MtZone box;
    if (clip) {
        const f32 identity[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
        f32 lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f}, raw[2][3] = {{1e30f, 1e30f, 1e30f}, {-1e30f, -1e30f, -1e30f}};
        for (const MtBatch& b : z.batches)
            for (u32 j = b.first; j < b.first + b.count; j++)
                for (int k = 0; k < 3; k++) { f32 c = z.verts[j].p[k]; if (c < raw[0][k]) raw[0][k] = c; if (c > raw[1][k]) raw[1][k] = c; }
        for (size_t i = 0; i < z.itemAt.size(); i++) {
            u8* item = (u8*)(uintptr_t)(z.base + z.itemAt[i]);
            if (i >= (size_t)kPosedItems || !Pose(item, clip, cam.animTime)) continue;
            posed[i] = true;
            f32 scale = RdF(*(u8**)(item + 0x10) + 0x54);
            if (!(scale > 0 && scale < 1000)) scale = 1;
            const f32* pal = (const f32*)Palette(item, identity, scale, i);
            const s32 bones = *(const s32*)(*(u8**)(item + 0xB0) + 8);
            // The box of the vertices, moved by the bones' average.
            f32 m[12] = {};
            for (s32 n = 0; n < bones; n++) for (int k = 0; k < 12; k++) m[k] += pal[n * 12 + k] / bones;
            for (int corner = 0; corner < 8; corner++) {
                const f32 p[3] = {raw[corner & 1][0], raw[(corner >> 1) & 1][1], raw[(corner >> 2) & 1][2]};
                for (int k = 0; k < 3; k++) {
                    f32 c = m[k * 4] * p[0] + m[k * 4 + 1] * p[1] + m[k * 4 + 2] * p[2] + m[k * 4 + 3];
                    if (c < lo[k]) lo[k] = c;
                    if (c > hi[k]) hi[k] = c;
                }
            }
        }
        if (only < 0 && lo[0] <= hi[0]) {
            MtVert v = {};
            for (int k = 0; k < 3; k++) v.p[k] = lo[k] - 0.15f * (hi[k] - lo[k]);   // a little room: limbs reach out
            box.verts.push_back(v);
            for (int k = 0; k < 3; k++) v.p[k] = hi[k] + 0.15f * (hi[k] - lo[k]);
            box.verts.push_back(v);
            box.draws.push_back(MtDraw{0, 0, 2});
        }
    }
    // A monster part's own space has its up along +z and its front along +y (the skull's, the shoulder's bone: the
    // monster it is put on stands it up). Alone in the view it is turned so: x -> -x, z -> up, y -> to the camera.
    const bool stand = !z.anims.empty() && only < 0 && !cam.zUp;
    if (stand) {
        if (box.verts.empty()) {
            box.verts.push_back(MtVert{});
            box.verts.push_back(MtVert{});
            for (int k = 0; k < 3; k++) { box.verts[0].p[k] = z.lo[k]; box.verts[1].p[k] = z.hi[k]; }
            box.draws.push_back(MtDraw{0, 0, 2});
        }
        for (MtVert& v : box.verts) { const f32 y = v.p[1]; v.p[0] = -v.p[0]; v.p[1] = v.p[2]; v.p[2] = y; }
    }
    MtOrbit(box.verts.empty() ? z : box, box.verts.empty() ? only : -1, cam, eye, mid, &nz, &fz);
    f32 xx[3], yx[3], zx[3];
    MtOrbitAxes(cam, eye, mid, xx, yx, zx);
    f32 view[12] = {xx[0], xx[1], xx[2], -(xx[0] * eye[0] + xx[1] * eye[1] + xx[2] * eye[2]),
                    yx[0], yx[1], yx[2], -(yx[0] * eye[0] + yx[1] * eye[1] + yx[2] * eye[2]),
                    zx[0], zx[1], zx[2], -(zx[0] * eye[0] + zx[1] * eye[1] + zx[2] * eye[2])};
    if (stand)
        for (int r = 0; r < 3; r++) {
            const f32 y = view[r * 4 + 1];
            view[r * 4] = -view[r * 4];
            view[r * 4 + 1] = view[r * 4 + 2];
            view[r * 4 + 2] = y;
        }
    // PORT_MODTOOL_CAMERA: a camera of the game's instead of the orbit (comparisons with in-game pictures): its 16 words
    // as the camera object holds them, in hex (--peek): +0x90..+0xBC the view (CameraStack_Pop: rotation by columns, then the translation),
    // +0x180 and +0x184 the half width and height of the view at distance 1, +0x194 and +0x198 near and far.
    f32 projX = 0, projY = 0;
    if (const char* gc = getenv("PORT_MODTOOL_CAMERA")) {
        f32 v[16];
        int n = 0;
        for (const char* c = gc; n < 16 && *c;) {
            char* end;
            const u32 bits = (u32)strtoul(c, &end, 16);
            if (end == c) break;
            memcpy(&v[n++], &bits, 4);
            c = end;
            while (*c == ' ' || *c == ',') c++;
        }
        if (n == 16) {
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) view[r * 4 + c] = v[c * 3 + r];
                view[r * 4 + 3] = v[9 + r];
            }
            projX = 1.0f / v[12]; projY = 1.0f / v[13]; nz = v[14]; fz = v[15];
        }
    }
    const bool adapt = room && !sSceneLists.empty() && only < 0;
    if (room) RoomSettings(room, adapt);
    const f32 proj0 = projX ? projX : 1.0f / tanf(0.4f) / ((f32)w / (f32)h), proj2 = projY ? projY : 1.0f / tanf(0.4f);
    const bool gameScene = only < 0 && !sSceneLists.empty();
    ObjectsUpdate(view, proj0, proj2, sInteractive);
    if (only < 0) EffectsUpdate(sGeneration);
    const bool effects = only < 0 && sFx.running;
    // The frame: viewport, projection, scissor, pixel engine, clear (the copy clears the frame buffer).
    auto frameStart = [&](void) {
    const f32 W = 640, H = 480;
    const f32 vp[6] = {W / 2, -H / 2, 16777215.0f, W / 2 + 342, H / 2 + 342, 16777215.0f};
    XfF(0x101A, vp, 6);
    const f32 cot = 1.0f / tanf(0.4f), aspect = (f32)w / (f32)h;
    const f32 proj[6] = {proj0, 0, proj2, 0, -nz / (fz - nz), -(fz * nz) / (fz - nz)};
    XfF(0x1020, proj, 6);
    Xf1(0x1026, 0);
    Bp(0x20000000u | 342 | (342 << 12));
    Bp(0x21000000u | (342 + 479) | ((342 + 639) << 12));   // bottom, right
    Bp(0x59000000u | 171 | (171 << 10));
    // Clear colour (a, r), (g, b): the tool's dark grey; black under the exposure, which would lift the grey with the
    // model; a level with fog: the fog's colour, as far away as the fog goes (the game's sky beyond it is fog too).
    u32 clear = dark ? 0 : 0x1C1E24;
    if (sFogOn && gameScene) {
        auto c8 = [](f32 v) { return (u32)(v <= 0 ? 0 : v >= 1 ? 255 : v * 255.0f); };
        clear = c8(sFog[0]) << 16 | c8(sFog[1]) << 8 | c8(sFog[2]);
    }
    Bp(0x4F000000u | (clear >> 16 & 0xFF));
    Bp(0x50000000u | (clear & 0xFFFF));
    Bp(0x51000000u | 0xFFFFFF);
    Copy(true);
    Cp(0x30, 0); Cp(0x40, 0);
    Xf1(0x1018, 0); Xf1(0x1019, 0);
    // The game's lights (fn_8017514C, view space): light 4 white (a type 1 material moves it to the item's light
    // direction, SgPass1_BeginDraw), light 5 a quarter grey from (3, 2, 7), light 6 white from (6, 6, -7), light 7 a white
    // point light at the eye. Lights 0-3 (the scene's, picked per item in a level) are black here.
    const f32 up[3] = {0, 1, 0}, d5[3] = {3, 2, 7}, d6[3] = {6, 6, -7}, none[3] = {0, 0, 1};
    for (int i = 0; i < 4; i++) LoadLight(i, 0x000000FFu, none);
    LoadLight(4, 0xFFFFFFFFu, up);
    LoadLight(5, 0x404040FFu, d5);
    LoadLight(6, 0xFFFFFFFFu, d6);
    {
        const f32 eye7[6] = {0, 0, 0, 0, 0, 1};
        Xf1(0x673, 0xFFFFFFFFu);
        const f32 att[6] = {1, 0, 0, 1, 0, 0};
        XfF(0x674, att, 6);
        XfF(0x67A, eye7, 6);
    }
    lbl_805FB618 = 1;
    GXFlush();
    };
    // The draws: per material pass, every item's mesh (with its matrix and its block of draw values), then the
    // meshes no item uses, at the origin. One batch alone: the mesh part that holds it.
    const u8* base = (const u8*)(uintptr_t)z.base;
    struct Draw { const u8* mesh; f32 model[12]; u8 buf[0x80]; bool skinned; u8* palette = NULL; DrawMatrix mv; u32 passes; };
    std::vector<Draw> draws;
    auto values = [](Draw& d, const u8* item) {   // the block Sg_DrawListPass hands the material functions (item +0x3C)
        memset(d.buf, 0, sizeof(d.buf));
        if (item) memcpy(d.buf, item + 0x3C, 0x74);
        for (int k = 0; k < 8; k++) if (RdF(d.buf + k * 4) == 0.0f) { f32 one = 1.0f; memcpy(d.buf + k * 4, &one, 4); }
        if (!item) memset(d.buf + 0x60, 0, 8);
        // +0x68 (item +0xA4): the direction light 4 comes from, in view space; the game's character draws have it
        // towards the camera, a little above ((0, 6e11, 1e19) once SgPass1_BeginDraw has scaled it).
        const f32 toEye[3] = {0.0f, 6e-8f, 1.0f};
        memcpy(d.buf + 0x68, toEye, sizeof(toEye));
    };
    const f32 ident[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    if (only < 0) {
        for (u32 it : z.itemAt) {
            const u8* item = base + it;
            Draw d;
            d.mesh = *(const u8* const*)(item + 0x10);
            const f32* r = *(const f32* const*)(item + 0x04);
            f32 s = RdF(d.mesh + 0x54);
            if (!(s > 0 && s < 1000)) s = 1;
            for (int i = 0; i < 3; i++) { d.model[i * 4] = r[i] * s; d.model[i * 4 + 1] = r[3 + i] * s; d.model[i * 4 + 2] = r[6 + i] * s; d.model[i * 4 + 3] = r[9 + i]; }
            values(d, item);
            d.skinned = Skinned(d.mesh);
            const size_t n = draws.size();
            if (d.skinned && n < posed.size() && posed[n]) d.palette = Palette((u8*)item, view, s, n);
            draws.push_back(d);
        }
        for (size_t i = 0; i < z.meshAt.size(); i++) {
            if (z.meshPlaced[i]) continue;
            Draw d;
            d.mesh = base + z.meshAt[i];
            // An item without a matrix (a room's shell): the engine draws its mesh at the origin, scaled by the mesh's
            // scale (fn_80170C28: Rend_SetUniformScale).
            memcpy(d.model, ident, sizeof(ident));
            f32 s = RdF(d.mesh + 0x54);
            if (s > 0 && s < 1000) d.model[0] = d.model[5] = d.model[10] = s;
            values(d, NULL);
            d.skinned = Skinned(d.mesh);
            draws.push_back(d);
        }
    }
    // One batch alone: a mesh of one part {material, batch} of our own, as the zone's meshes are laid out.
    static u8 one[0x80];
    if (only >= 0 && only < (int)z.batches.size()) {
        const MtBatch& b = z.batches[z.batches[only].light >= 0 ? z.batches[only].parent : only];
        if (b.material == ~0u) { *error = "this batch has no material"; return false; }
        memset(one, 0, sizeof(one));
        *(u32*)(one + 0x6C) = 1;
        *(const u8**)(one + 0x70) = base + b.material;
        *(const u8**)(one + 0x74) = base + b.batch;
        f32 s = 1;
        memcpy(one + 0x54, &s, 4);
        Draw d;
        d.mesh = one;
        memcpy(d.model, ident, sizeof(ident));
        values(d, NULL);
        d.skinned = Skinned(d.mesh);
        draws.push_back(d);
    }
    // The room's blur is the last frame's picture, so a glowing frame depends on the ones before it: each takes
    // over 0.37 of the one before, and after a few the picture is steady.
    // While an animation plays, the last picture drawn is that frame before, as in the game.
    for (Draw& d : draws) {
        MakeMatrix(view, d.model, &d.mv);
        // The passes the mesh has parts in (Sg_DrawListPass draws a part in the pass of its material, +0xD): the others
        // would only load its matrix.
        d.passes = 0;
        for (s32 i = 0; i < *(const s32*)(d.mesh + 0x6C); i++) d.passes |= 1u << (*(const u8* const*)(d.mesh + 0x70 + i * 8))[0xD];
    }
    sPaletteValid = false;
    MtProfAdd(MT_PROF_SETUP, at);
    for (int frame = 0; frame < frames; frame++) {
        u64 fat = MtProfNow();
        if (adapt) SetExposure(frame + 1 < frames ? 1.0f : sLevelExposure >= 0 ? sLevelExposure : 1.0f);
        SdkDefaults();                                // the end of a scene leaves its own state
        // The state a game frame starts with (RendBeginFrame, Rend_ApplyPendingRenderMode): with it the shadow flags the materials'
        // draws keep (gGXShadowFlags, gGXShadowMask) start over, so a type 0 material sets up its lit colour channel
        // again (SgPass0_EndDraw) instead of keeping what the last frame's draws left.
        gPendingRenderMode = 1;
        Rend_ApplyPendingRenderMode();
        Xf1(0x1009, 1); Xf1(0x103F, 1);               // one colour channel, one texture coordinate (RendBeginFrame): a type 0
                                                      // material's draw does not set them, it lights the channel there is
        frameStart();
        // With the game's camera in place: the scene lists (`scene`) and the placed effects over them.
        auto gameDraw = [&](bool scene) {
            // A level: the game's own draw of its scene lists, from a camera of its own (View_PushCamera: billboard axes,
            // projection, view, frustum), as RenderObjectWorld_Draw draws a zone: the lists' lights, then each list (items culled
            // by the frustum, three of the scene's lights picked per item, the draw queue sorted by pass and depth).
            static u8 camBuf[0x200 + 32];
            u8* cam = (u8*)(((uintptr_t)camBuf + 31) & ~(uintptr_t)31);
            memset(cam, 0, 0x200);
            f32* c = (f32*)cam;
            f32 eyeW[3];                              // the eye in world space: -R^T t
            for (int k = 0; k < 3; k++) eyeW[k] = -(view[k] * view[3] + view[4 + k] * view[7] + view[8 + k] * view[11]);
            for (int r = 0; r < 3; r++) for (int k = 0; k < 3; k++) c[r * 3 + k] = view[r * 4 + k];   // rows: right, up, back
            for (int k = 0; k < 3; k++) c[9 + k] = eyeW[k];
            *(f32*)(cam + 0x180) = 1.0f / proj0;
            *(f32*)(cam + 0x184) = 1.0f / proj2;
            *(s32*)(cam + 0x188) = 1;
            *(f32*)(cam + 0x194) = nz;
            *(f32*)(cam + 0x198) = fz;
            void* keepMem = gSgMem;
            gSgMem = (u8*)&sSgMemTool;
            if (!gDefaultLight) {                     // as the scene graph's init makes it (SgInitDefaultLight)
                gDefaultLight = (u8*)SgLight_Create(0, "defaultLight");
                const f32 v[13] = {0, 0, 0, 0, 0, 0, -0.0f, -0.0f, -1.0f, 0.5f, 0.5f, 0.5f, 1.0f};   // +0x20..+0x50
                for (int k = 0; k < 13; k++) if (k < 3 || k >= 6) *(f32*)(gDefaultLight + 0x20 + k * 4) = v[k];
                SgLight_Refresh(gDefaultLight);
            }
            static u8 noPad[0x800];                   // no buttons held (PadRegRead: words, four banks at +0x400)
            u8* keepPad = gPadRegTable;
            if (!gPadRegTable) gPadRegTable = noPad;
            const s32 keepDepth = gCameraStackDepth;
            void* keepCam = gCurrentCamera;
            fn_8016E304(cam);                         // its frustum, which the scene list's culling reads (as camera.cpp does)
            View_PushCamera(cam);
            if (sFogOn && scene) {                    // the zone's fog (Fog_ApplyRecord), from the camera's near and far planes
                RendSetFog(sFog, sFog[4], sFog[5]);
                if (gFogEnabled) GX_SendFogRange(); else Fog_EnableOnce();
            }
            sRendDLCapacity = 0;                      // where skinned meshes (the entities') put their vertices
            sRendDLBytesLeft = (s32)kScratchSize;
            sRendDLCursor = (u8*)(uintptr_t)kScratch;
            FrameVertexState();
            for (u32 list : scene ? sSceneLists : std::vector<u32>()) {
                SgLights_Accumulate((u8*)(uintptr_t)list);
                Sg_DrawWorldList((u8*)(uintptr_t)list, 0);
                GXFlush();
            }
            if (effects) {                            // the placed effects over the scene, still in its fog, as the game draws them
                sRendDLCapacity = 0;                  // their sprites' vertices go to the display list memory
                sRendDLBytesLeft = (s32)kScratchSize;
                sRendDLCursor = (u8*)(uintptr_t)kScratch;
                FrameVertexState();
                ShadowDepthTest_Enable();
                ShadowDepthWrite_Enable();
                ParticleEffects_DrawSorted(gParticleEffectMgr, 0);
                GXFlush();
            }
            Fog_Disable();                            // the end of the scene and the tool's other views have none
            gCameraStackDepth = keepDepth;
            gCurrentCamera = keepCam;
            gSgMem = (u8*)keepMem;
            gPadRegTable = keepPad;
        };
        if (gameScene) gameDraw(true);
        for (s32 pass = 0; pass < 4 && !gameScene; pass++) {
            SendPassState(pass);
            for (Draw& d : draws) {
                if (!(d.passes & (1u << pass))) continue;
                u64 mat = MtProfNow();
                LoadMatrix(d.mv, d.skinned && !d.palette);
                MtProfAdd(MT_PROF_MATRIX, mat);
                sRendDLCapacity = 0;                     // the skinned pass's arena: fresh for each mesh
                sRendDLBytesLeft = (s32)kScratchSize;
                sRendDLCursor = (u8*)(uintptr_t)kScratch;
                Sg_DrawListPass((u8*)d.mesh, pass, d.palette ? (s32)(uintptr_t)d.palette : d.skinned ? (s32)kPalette : 0, d.buf);
                GXFlush();
            }
        }
        if (!gameScene && effects) gameDraw(false);    // a level without a scene list the tool finds (castle_arm_wrestle)
        MtProfAdd(MT_PROF_DRAW, fat);
        fat = MtProfNow();
        if (room) { EndScene(cam.glow); sAdaptPrimed = true; }
        if (adapt && frame + 1 < frames) { Copy(false); GXFlush(); MeasureExposure(); }
        MtProfAdd(MT_PROF_END, fat);
    }
    Copy(false);
    GXFlush();
    return true;
}
#endif
