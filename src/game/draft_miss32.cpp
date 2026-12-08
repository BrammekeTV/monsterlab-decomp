// Misc. game code (script callbacks, part UI image, book screen switch, particles, path
// helpers, voice SFX, PlayAnim tail calls). Original: 0x8010FB48-0x8010FF78 (sound/book),
// 0x8013A654-0x8013F394 (friend list / screen helpers), 0x800D5724-0x800D648C (path),
// 0x800F1E3C (part UI image), 0x80174FF0 (particles), 0x8020E7B4 (part slot name),
// 0x801C71EC (zone check), 0x80103788-0x801037D8 (PlayAnim tail calls).
#include "types.h"
#include <string.h>
#include "game/part.h"
#include "game/character.h"

// Globals with C++ linkage (same declarations as their defining files).
extern "C++" void* gScreenSets;               // 0x805FB654
extern void*       gLab;                      // 0x805FBBC8

extern void*       lbl_805FB964;              // 0x805FB964 (movie player)

extern s32         gFriendListSortMode;              // 0x805F9028 (friend list flag)
extern u8          gNetLock[];            // 0x80556AC8 (lock object)
extern u8          gNetPlayerData[];            // 0x80556E80 (player data block)

extern u8          lbl_80348F38[];            // 0x80348F38 (particle dispatch table)

extern "C" {
#include "game/script_callbacks.h"

extern "C" s32 PortPartRows(void);   // PC port: 186, more with mod parts (port_modpatch.cpp)
}

// C++ linkage: defined in small_8013.cpp outside extern "C".
void fn_8013A03C(void);

extern "C" {

void*  ScreenSetsCurrent(void* sets);
void*  ScreenSetFindElement(void* set, u32 hash);

s32    UISetTexture(void* el, void* tex);
void   TextureRelease(void* tex);

void*  fn_8011AD88(void* def, s32 flag);
ScriptValue fn_801A1208(u8* el);
void   AnimTrack_Advance(void* sys, f32 dt);
s32    NodeGraphFindExitToNode(PathFollower* p, u8* cur, s32 node, s32 a);
void   fn_802E65C0(u8* rec);
void   fn_802E6698(void* cb, s32 a);
void   OSLockMutex(u8* p);
void   OSUnlockMutex(u8* p);

// 0x8013A654
// Clears the player record at gNetPlayerData + arg0*0x20 under the lock, clears its counters,
// marks the movie player's flag at +0xB1, and re-sorts the friend list.
void NetPlayerRecord_Clear(s32 arg0) {
    OSLockMutex(gNetLock);
    u8* rec = gNetPlayerData + (arg0 << 5);
    *(u8*)(rec + 0x340) = 0;
    *(s32*)(rec + 0x354) = 0;
    *(s32*)(rec + 0x350) = 0;
    *(s32*)(rec + 0x35C) = 0;
    *(s32*)(rec + 0x358) = 0;
    fn_802E65C0(gNetPlayerData + arg0 * 0xC + 0x40);
    if (lbl_805FB964 != NULL && *(u8*)((u8*)lbl_805FB964 + 0xB1) != 0) {
        *(u8*)((u8*)lbl_805FB964 + 0xB1) = 1;
    }
    FriendListSort((BOOL)gFriendListSortMode);
    OSUnlockMutex(gNetLock);
}

// 0x8013A6F4
// Under the lock: when arg0 == 0, registers fn_8013A03C; then if arg1 is set, sets the movie
// player flag at +0xB1 (when it is already non-zero).
void fn_8013A6F4(s32 arg0, s32 arg1) {
    OSLockMutex(gNetLock);
    if (arg0 == 0) {
        fn_802E6698((void*)fn_8013A03C, 0);
        if (arg1 != 0 && lbl_805FB964 != NULL && *(u8*)((u8*)lbl_805FB964 + 0xB1) != 0) {
            *(u8*)((u8*)lbl_805FB964 + 0xB1) = 1;
        }
    }
    OSUnlockMutex(gNetLock);
}

// 0x800F1E3C
// Sets the UI element for hash a0 to the texture of part a1 (0..0xB9); releases the element's
// previous texture (refcount at +0x24) when it drops to zero.
void PartSetPartUIImage(u32 a0, s32 a1) {
    u8* el = (u8*)ScreenSetFindElement(ScreenSetsCurrent(gScreenSets), a0);
    if (a1 >= 0 && a1 < PortPartRows()) {
        PartDef def;
        PartDbGetDef(&def, gGameDb, a1);
        PartDef copy = def;
        void* tex = fn_8011AD88(&copy, 0);
        u8* old = (u8*)(intptr_t)fn_801A1208(el);
        s32 refs = *(s32*)(old + 0x24) - 1;
        *(s32*)(old + 0x24) = refs;
        if (refs == 0) TextureRelease(old);
        UISetTexture(el, tex);
    }
}

// 0x80174FF0
// Calls AnimTrack_Advance on the system's list, then for every element of the list at +0x7C calls
// the dispatch entry lbl_80348F38[sys->type].unk24 with (sys+8, element word, element+8, offset, dt).
void ParticleSystemUpdateExtra(u8* sys, f32 dt) {
    AnimTrack_Advance(*(void**)(sys + 0x7C), dt);
    s32 i = 0;
    while (i < *(s32*)(*(u8**)(sys + 0x7C) + 0x10)) {
        u8* list = *(u8**)(sys + 0x7C);
        s32 off = i * *(s32*)(list + 0x18);
        u8* elem = list + *(s32*)(list + 0x8) + off;
        s32 type = *(u8*)(sys + 0xC);
        typedef void (*ParticleElemFn)(s32 sysField, s32 elemA, s32 elemB, s32 off, f32 dt);
        ParticleElemFn fn = (ParticleElemFn)(uintptr_t)*(u32*)(lbl_80348F38 + type * 4 + 0x24);
        fn(*(s32*)(sys + 0x8), *(s32*)elem, *(s32*)(elem + 0x8), off, dt);
        i += 1;
    }
}

// 0x800D648C
// Resets the path visit table (0x3FC bytes at +4), marks +0x400, copies the path's first
// node word to +4, and searches from the path's first node unless it already is `node`.
s32 PathFindNode(PathFollower* p, s32 node, int a) {
    u8* pu = (u8*)p;
    if (node == 0) return -1;
    memset(pu + 4, 0, 0x3FC);
    *(s32*)(pu + 0x400) = 1;
    u8* st = *(u8**)pu;
    *(s32*)(pu + 4) = *(s32*)(st + 0x14);
    u8* cur = *(u8**)(st + 0x14);
    if (cur != NULL && *(u32*)cur != (u32)node) {
        return NodeGraphFindExitToNode(p, cur, node, a);
    }
    return -1;
}

}  // extern "C"
