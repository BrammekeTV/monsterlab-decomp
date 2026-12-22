#include <math.h>
#include "types.h"
#include <stddef.h>
#include <stdint.h>
#include "game/character.h"
#include "revolution.h"
#include "game/part.h"
#include "engine/math.h"
#include <string.h>
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void* MemAllocSmall(u32 size);                                    // 0x801D41CC


u8* Challenge_Init(u8* p, s32 type, s32 hash);                       // 0x80021594 (base constructor)

void fn_80075264(u8* p, s32 id);                                  // 0x80075264

u8* MotionRecognizers_GetList(void);                                            // 0x801B3308

void PtrListAddUnique(u8* p, u8* q);                                   // 0x801B3310

u8* ScreenspacePositionDetector_Construct(u8* p, s32 a);                                    // 0x801F61AC

void MultidirectionalSpikeRecognizer_SetDirections(u8* p, const u8* src, s32 count);                // 0x801F85E4

void fn_801F8F34(u8* p, f32 v);                                   // 0x801F8F34

void fn_801F8FA0(u8* p, f32 v);                                   // 0x801F8FA0

void DirectionalSpikeRecognizer_Construct(u8* p, s32 v);                                   // 0x801F94B0

void* fn_8032F028(void* mem, void* ctor, void* dtor, s32 size, s32 count);  // 0x8032F028

void __construct_array(u8* arr, void (*ctor)(void), void (*dtor)(void*, s32), s32 size, s32 count);     // 0x8032F1E8
}

extern "C++" {
u8* fn_800389A4(u8* p);

void* fn_800385A8(u8* p, s32 del);

void fn_80038578(u8* p);
}

extern "C" {
extern u8 gScriptCtx[];            // level info block

extern u8 gBoxBreakerVtable[];

extern s32 gChallengeMusicHash;

extern u8* gChestSmash;

typedef void (*ObjVFn)(void* obj, s32 arg);         // virtual call taking one int argument

typedef void (*ObjVFn0)(void* obj);                 // virtual call without arguments

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70

int   SysSprintf(char* buf, const char* fmt, ...);                    // 0x80142EF8

u32   StringHash(const char* s);                                      // 0x801EB704

void  CatchMinigame_UpdateBase(void* g, f32 dt);                      // 0x800224C4

void  Challenge_PlayChatter0(void);                                              // 0x80022E10

s32   PointInPolygon(void* list, f32* v);                                // 0x80031114

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                   // 0x801A8654

extern const char lbl_80358000[];   // 0x80358000 ("Chest_%d_Region%d_TextureList")

void  __destroy_arr(void* arr, void (*dtor)(void*, s32), u32 size, u32 count); // 0x8032F2E0

void  operator_delete(void* p);                                 // 0x801D426C

u8*   Challenge_Delete(u8* p, s32 del);                              // 0x800216B8 (base destructor)

void  PtrArray_Remove(u8* p, u8* key);                              // 0x801B3378

u8*   ScreenspacePositionDetector_Delete(u8* p, s32 del);                              // 0x801F6238

u8*   DirectionalSpikeRecognizer_Delete(u8* p, s32 del);                              // 0x801F94EC

void  Challenge_PlayChatter2(void);

extern f32 lbl_805FCF74;     // 0x805FCF74

void* ScreenSetsCurrent(void* sets);                    // 0x8018D1E4

void* ScreenSetFindElement(void* set, u32 hash);        // 0x80198F18

void  Vec2Array_PushBack(u8* box, f32* pt);                    // 0x800311E8

u32   RandomU32(void);                                  // 0x80143460
}

extern "C++" void* gScreenSets;     // 0x805FB654

extern "C" {
void  UIWidgetPlayAnimLoop(void* widget, u32 anim, s32 count);      // 0x8019BB1C

s32   fn_8019BC80(u8* arg0, u32 arg1);                              // 0x8019BC80

void  MultidirectionalSpikeRecognizer_PickDirection(f32* out, u8* p, s32 a);                          // 0x801F916C

extern s32   gScreenHeight;         // 0x805F938C

extern s32   gScreenWidth;          // 0x805F9388

extern f32 lbl_805FCF00;            // 0.0

extern f32 lbl_805FCF78;            // -67.0

extern f32 lbl_805FCF7C;            // 50.0

void  Challenge_ResetHintTimer(u8* p);                                        // 0x800223DC

extern f32 lbl_805FCF5C;   // 1.0

extern f32 lbl_805FCF84;   // u32 -> [0,1) scale

extern f32 lbl_805FCF88;   // 4.0
}

static const u32 kHashMallet = 0x2EDD7464u;  // "Mallet"

extern "C" {
void ChestSmash_PlaceHitMarker(u8* arg0, f32 farg0);  // 0x80039268
}

static inline f32 RandUnit(void) {
    return lbl_805FCF84 * (f32)RandomU32();
}

// True when `p` keeps its distance (the squared limit at +0x6B0) from every placed spawn point.
static bool SpawnPointFree(u8* arg0, const f32* p) {
    for (s32 g = 0; g < 4; g++) {
        u8* grp = arg0 + g * 0x28;
        s32 count = *(s32*)(grp + 0x5FC);
        for (s32 i = 0; i < count; i++) {
            u8* e = *(u8**)(grp + 0x5F8) + i * 0x10;
            f32 dx = p[0] - *(f32*)(e + 0x0);
            f32 dy = p[1] - *(f32*)(e + 0x4);
            f32 dz = p[2] - *(f32*)(e + 0x8);
            f32 d2 = dz * dz + (dx * dx + dy * dy);
            if (d2 < *(f32*)(arg0 + 0x6B0)) return false;
        }
    }
    return true;
}

extern "C" {
// 0x80038618
// Constructor of a controller object (hash 0x14AB0F17): replaces the global instance, sets up a
// downward direction vector (0,-1,0), four 0x28-byte slots each with a 0x10-byte buffer, and
// two squared-radius floats (35^2, 25^2).
u8* ChestSmash_Construct(u8* p) {
    Challenge_Init(p, 4, 0x14AB0F17);
    *(void**)(p + 4) = gBoxBreakerVtable;
    *(s32*)(p + 0x90) = 0;
    *(s32*)(p + 0x94) = 0;
    *(s32*)(p + 0xA0) = 0;
    ScreenspacePositionDetector_Construct(p + 0xA4, *(s32*)(gScriptCtx + 0x38));
    DirectionalSpikeRecognizer_Construct(p + 0x160, *(s32*)(gScriptCtx + 0x38));
    *(s32*)(p + 0x5E4) = 0;
    *(s32*)(p + 0x5E8) = 0;
    __construct_array(p + 0x5EC, (void (*)(void))((void*)fn_800389A4), (void (*)(void*, s32))((void*)fn_800385A8), 0x28, 4);
    *(u8*)(p + 0x68C) = 0;
    *(s32*)(p + 0x6B4) = 0x5A;
    *(s32*)(p + 0x6B8) = 0;
    *(s32*)(p + 0x6BC) = 0;
    *(s32*)(p + 0x6C0) = 0;
    *(s32*)(p + 0x6C4) = 0;
    *(s32*)(p + 0x6C8) = 0;
    *(s32*)(p + 0x6CC) = 0;
    *(s32*)(p + 0x6D0) = 0;
    *(f32*)(p + 0x6D4) = 0.0f;
    *(s32*)(p + 0x6D8) = 0;
    *(u8*)(p + 0x6DC) = 0;
    *(u8*)(p + 0x6DD) = 0;
    *(f32*)(p + 0x6E0) = 0.0f;
    *(f32*)(p + 0x6E4) = 0.0f;
    if (gChestSmash != NULL) {
        u8* o = gChestSmash;
        (*(void (**)(void*, s32))(*(u8**)(o + 4) + 8))(o, 1);
    }
    gChestSmash = p;
    gChallengeMusicHash = 0xDA5AD4E1;
    // The asm normalises the constant vector (0,-1,0); the result is the unit vector itself.
    f32 dir[3] = {0.0f, -1.0f, 0.0f};
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0xA4);
    *(s32*)(p + 0x1F8) = 1;
    MultidirectionalSpikeRecognizer_SetDirections(p + 0x160, (const u8*)dir, 1);
    *(f32*)(p + 0x1FC) = 0.0f;
    *(f32*)(p + 0x200) = -1.0f;
    *(f32*)(p + 0x204) = 0.0f;
    *(f32*)(p + 0x1F4) = 0.00001f;
    fn_801F8FA0(p + 0x160, 1e-7f);
    fn_801F8F34(p + 0x160, 0.000001f);
    PtrListAddUnique(MotionRecognizers_GetList(), p + 0x160);
    *(s32*)(p + 0x98) = 0;
    *(s32*)(p + 0x9C) = 0;
    for (s32 i = 0; i < 4; i++) {
        u8* e = p + i * 0x28;
        *(s32*)(e + 0x5FC) = 0;
        void* buf = fn_8032F028(MemAllocSmall(0x20), (void*)fn_80038578, NULL, 0x10, 1);
        *(void**)(e + 0x5F8) = buf;
        memset(buf, 0, 0x10);
        *(s32*)(e + 0x5FC) = 0;
        *(s32*)(e + 0x600) = 0;
        *(f32*)(e + 0x604) = 640.0f;
        *(f32*)(e + 0x60C) = 0.0f;
        *(f32*)(e + 0x608) = 240.0f;
        *(f32*)(e + 0x610) = 0.0f;
        *(s32*)(p + i * 4 + 0x69C) = 0;
    }
    *(f32*)(p + 0x6AC) = 35.0f * 35.0f;
    *(f32*)(p + 0x6B0) = 25.0f * 25.0f;
    *(f32*)(p + 0x690) = 0.0f;
    *(f32*)(p + 0x694) = 0.0f;
    *(f32*)(p + 0x698) = 0.0f;
    fn_80075264(p, 0x3C3);
    *(s32*)(p + 8) = 0x295;
    *(s32*)(p + 0xC) = 0x296;
    *(u32*)(p + 0x30) = 0x920FF37Au;
    *(u32*)(p + 0x34) = 0x0B06A2C0u;
    return p;
}

// 0x800389D4
// Destructor for the large object at p: resets its vtable, releases the two list sub-objects,
// destroys the 0x28-byte entry array at +0x5EC, runs the base destructor and frees the object
// when del > 0. Returns p.
u8* ChestSmash_Delete(u8* p, s32 del) {
    if (p != NULL) {
        *(void**)(p + 0x4) = gBoxBreakerVtable;
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0xA4);
        PtrArray_Remove(MotionRecognizers_GetList(), p + 0x160);
        gChestSmash = NULL;
        __destroy_arr(p + 0x5EC, (void (*)(void*, s32))fn_800385A8, 0x28, 4);
        DirectionalSpikeRecognizer_Delete(p + 0x160, -1);
        ScreenspacePositionDetector_Delete(p + 0xA4, -1);
        Challenge_Delete(p, 0);
        if (del > 0) {
            operator_delete(p);
        }
    }
    return p;
}

// 0x80038B0C
// Per-frame update of the chest-smash mini-game: hit-test the tap position (+0x690) against the
// four chest regions, pick the damage texture from the remaining-hit ratio, play the hit/miss
// sounds, place the hit marker (+0x98/+0xA0 UI objects) and finish via the base update.
void ChestSmash_Update(u8* c, f32 dt) {
    f32 markerTimer = *(f32*)(c + 0x6E0);
    if (markerTimer > 0.0f) {
        *(f32*)(c + 0x6E0) = markerTimer - dt;
    } else {
        // Hide both marker objects.
        for (s32 i = 0; i < 2; i++) {
            u8* m = *(u8**)(c + 0x98 + i * 4);
            *(f32*)(m + 0x68) = -1000.0f;
            m = *(u8**)(c + 0x98 + i * 4);
            (*(ObjVFn*)(*(u8**)(m + 0x138) + 0x2C))(m, 0x18);
            m = *(u8**)(c + 0x98 + i * 4);
            (*(ObjVFn*)(*(u8**)(m + 0x138) + 0x30))(m, 2);
        }
    }

    if (*(f32*)(c + 0x6C) <= 0.0f) {
        GameFlowSignal(0x117741C3, 0, 0);
    } else if (*(s32*)(c + 0x5E4) == 0) {
        // All chests broken: hide the HUD, wait out the counter at +0x6B4, then signal the end.
        UIElement_SetVisibleFlag(0x9D841CAAu, 0);
        UIElement_SetVisibleFlag(0x0CAF9C6Fu, 0);
        u8* m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
        if (m != NULL) (*(ObjVFn*)(*(u8**)(m + 0x138) + 0x30))(m, 2);
        m = *(u8**)(c + 0xA0);
        if (m != NULL) (*(ObjVFn*)(*(u8**)(m + 0x138) + 0x30))(m, 2);
        s32 wait = *(s32*)(c + 0x6B4);
        if (wait > 0) {
            *(s32*)(c + 0x6B4) = wait - 1;
        } else {
            GameFlowSignal((s32)0xC608C842u, 0, 0);
        }
        return;
    }

    ChestSmash_PlaceHitMarker(c, dt);
    CatchMinigame_UpdateBase(c, dt);

    if (*(u8*)(c + 0x68C) != 0) {
        *(u8*)(c + 0x68C) = 0;

        // Find which of the four regions contains the tap.
        s32 region = 0;
        s32 off = 0;
        for (;;) {
            if (PointInPolygon(gChestSmash + off + 0x5EC, (f32*)(c + 0x690)) != 0) break;
            region++;
            off += 0x28;
            if (region >= 4) {
                region = -1;
                break;
            }
        }

        f32 nearest = 409600.0f;   // squared distance to the closest live hit spot
        s32 hit = 0;
        s32 hitBroken = 0;         // a spot was used up
        s32 chestBroken = 0;       // a whole chest ran out of hits
        *(s32*)(c + 0x6D8) = *(s32*)(c + 0x6D8) + 1;

        if (region > -1 && region < 4) {
            f32 quality = 0.1f;
            *(s32*)(c + 0x94) = 1;

            for (s32 r = 0; r < 4 && hit == 0; r++) {
                u8* chest = c + r * 0x28;
                s32 n = *(s32*)(chest + 0x5FC);
                for (s32 j = 0; j < n; j++) {
                    u8* spot = *(u8**)(chest + 0x5F8) + j * 0x10;
                    if (!(*(s32*)(spot + 0xC) > 0)) continue;
                    f32 dx = *(f32*)(c + 0x690) - *(f32*)(spot + 0x0);
                    f32 dy = *(f32*)(c + 0x694) - *(f32*)(spot + 0x4);
                    f32 d2 = 0.0f * 0.0f + (dx * dx + dy * dy);
                    if (d2 < *(f32*)(c + 0x6AC)) {
                        if (*(s32*)(spot + 0xC) > 0) *(s32*)(spot + 0xC) = *(s32*)(spot + 0xC) - 1;
                        if (!(*(s32*)(*(u8**)(chest + 0x5F8) + j * 0x10 + 0xC) > 0)) {
                            hitBroken = 1;
                            *(s32*)(chest + 0x600) = *(s32*)(chest + 0x600) - 1;
                            *(s32*)(c + 0x5E4) = *(s32*)(c + 0x5E4) - 1;
                        }
                        // Texture level from the remaining-hit ratio of this chest.
                        s32 level = -1;
                        f32 ratio = (f32)*(s32*)(chest + 0x600) / (f32)*(s32*)(chest + 0x5FC);
                        if (ratio <= 0.0f) level = 3;
                        else if (ratio < 0.33f) level = 2;
                        else if (ratio < 0.66f) level = 1;
                        if (level > 0) {
                            char name[0x40];
                            SysSprintf(name, lbl_80358000, *(s32*)(c + 0x5E8), r);
                            ScriptValue t = UITextureList_GetTexture(StringHash(name), level);
                            UIImage_SetTexture((u32)(uintptr_t) * (void**)(*(u8**)(c + r * 4 + 0x69C)),  // lint:ok header takes u32
                                               (BOOL)t);
                        }
                        hit = 1;
                        if (*(s32*)(chest + 0x600) == 0) chestBroken = 1;
                        *(s32*)(c + 0x94) = 0;
                        quality = 1.0f;
                        break;
                    }
                    if (nearest > d2) nearest = d2;
                }
            }

            if (hit != 0) {
                *(s32*)(c + 0x6D8) = 0;
                if (chestBroken != 0) {
                    if (*(s32*)(c + 0x5E4) == 0) {
                        PlaySound(0xC70D3D29u, 0, 0, 0, 0, 0);
                    } else {
                        PlaySound(0x18BB4DA3u, 0, 0, 0, 0, 0);
                    }
                    Challenge_PlayChatter0();
                } else {
                    PlaySound(0xD8B6A366u, 0, 0, 0, 0, 0);
                    if (hitBroken != 0) PlaySound(0xE62C62CEu, 0, 0, 0, 0, 0);
                }
            } else {
                // Miss: marker size depends on how close the tap was to a live spot.
                f32 dist = 0.0f;
                if (!(nearest <= 0.0f)) dist = sqrtf(nearest);
                f32 t = dist / 20.0f / 10.0f;
                f32 clamped;
                if (t < 0.0f) clamped = 0.0f;
                else if (t > 1.0f) clamped = 1.0f;
                else clamped = t;
                quality = 1.0f - clamped;
                if (!(quality > 0.1f)) quality = 0.1f;
                PlaySound(0x4CEF2D0Du, 0, 0, 0, 0, 0);
            }

            TimedRumble(*(s32*)(gScriptCtx + 0x38), 0.1f, 1);

            // Place and size the marker object for this tap.
            u8* m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
            *(f32*)(m + 0x68) = *(f32*)(c + 0x690);
            f32 size = 16.0f * (1.0f - quality) + 128.0f * quality;
            m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
            *(f32*)(m + 0x6C) = *(f32*)(c + 0x694);
            m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
            *(f32*)(m + 0x74) = size;
            m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
            *(f32*)(m + 0x78) = size;
            m = *(u8**)(c + *(s32*)(c + 0x94) * 4 + 0x98);
            (*(ObjVFn*)(*(u8**)(m + 0x138) + 0x2C))(m, 0x1A);
            *(f32*)(c + 0x6E0) = 0.1f;

            if (*(s32*)(c + 0x5E4) == 0) {
                u8* last = *(u8**)(c + 0xA0);
                *(f32*)(last + 0x74) = 2.0f * *(f32*)(last + 0x74);
                *(f32*)(last + 0x78) = 2.0f * *(f32*)(last + 0x78);
            }

            if (*(s32*)(c + 0x94) == 0) {
                u8* other = *(u8**)(c + 0xA0);
                *(f32*)(other + 0x68) = *(f32*)(*(u8**)(c + 0x98) + 0x68);
                other = *(u8**)(c + 0xA0);
                *(f32*)(other + 0x6C) = *(f32*)(*(u8**)(c + 0x98) + 0x6C);
                other = *(u8**)(c + 0xA0);
                (*(ObjVFn*)(*(u8**)(other + 0x138) + 0x2C))(other, 0x1A);
                UIParticleEffect_SetVisible(*(u8**)(c + 0xA0), 1);
            }
        }
    }

    (*(ObjVFn0*)(*(u8**)(c + 4) + 0x64))(c);
    (*(ObjVFn0*)(*(u8**)(c + 4) + 0x6C))(c);
}

// 0x80039268
// Places the HUD widget (at +0x90) on screen from the projected position (scaled by +0x154/+0x158),
// then sends it virtual message 0x18. When the position at +0x160 is behind (z < 0), plays a loop anim.
// The original also writes the pos into stack temporaries that the call does not take (dead stores).
void ChestSmash_PlaceHitMarker(u8* arg0, f32 farg0) {
    if (*(s32*)(arg0 + 0x5E4) > 0) {
        s32 behind = 0;
        if (*(u8*)(arg0 + 0x1F0) != 0) {
            f32 v = *(f32*)(arg0 + 0x1F4);
            if (v > lbl_805FCF00) *(f32*)(arg0 + 0x168) = v;
        }
        if (*(u8*)(arg0 + 0x1F0) != 0) {
            f32 out[4];
            MultidirectionalSpikeRecognizer_PickDirection(out, arg0 + 0x160, 0);
            if (out[1] < lbl_805FCF00) behind = 1;
        }
        if (behind != 0) {
            fn_8019BC80(*(u8**)(arg0 + 0x90), 1);
        }
        f32 sx = *(f32*)(arg0 + 0x154) * *(f32*)(arg0 + 0x134);
        f32 sy = *(f32*)(arg0 + 0x158) * *(f32*)(arg0 + 0x138);
        f32 hw = lbl_805FCF74 * (f32)gScreenWidth;
        f32 hh = lbl_805FCF74 * (f32)gScreenHeight;
        f32 cx = hw + hw * sx;
        f32 cy = hh + hh * sy;
        u8* wd = *(u8**)(arg0 + 0x90);
        *(f32*)(wd + 0x68) = cx + lbl_805FCF78;
        *(f32*)(wd + 0x6C) = cy + lbl_805FCF7C;
        wd = *(u8**)(arg0 + 0x90);
        typedef s32 (*WidgetFn)(void*, s32);
        (*(WidgetFn*)(*(u8**)(wd + 0x138) + 0x2C))(wd, 0x18);  // other args (f1..) are leftovers
        if (behind != 0) {
            UIWidgetPlayAnimLoop(*(u8**)(arg0 + 0x90), 0x0AA2B0FDu, 10);
        }
    }
}

// 0x80039440
// Picks a random chest layout (1..3, stored at +0x5E8), then for each of the 4 regions grows the
// bounding box (+0x604..+0x610 of the 0x28-byte record at +0x5EC+i*0x28 / +i*0x28) over its four
// "Marker<chest>_<n>" elements (offset by the "Box_<chest>_Group" element), stores the region
// element at +0x69C+i*4, sets its texture from the "<..>_TextureList" and shows it.
void ChestSmash_PickChestLayout(u8* obj) {
    static const s32 kMarkers[4][4] = {{0, 8, 1, 4}, {4, 1, 7, 2}, {3, 4, 2, 6}, {5, 0, 4, 3}};
    char buf[0x40];
    *(s32*)(obj + 0x5E8) = (s32)(RandomU32() % 3) + 1;
    void* set = ScreenSetsCurrent(gScreenSets);
    SysSprintf(buf, "Box_%d_Group", *(s32*)(obj + 0x5E8));
    u8* group = (u8*)ScreenSetFindElement(set, StringHash(buf));
    typedef void (*ElFn)(u8*, s32);
    (*(ElFn*)(*(u8**)(group + 0x138) + 0x2C))(group, 0x1A);
    for (s32 i = 0; i < 4; i++) {
        for (s32 j = 0; j < 4; j++) {
            SysSprintf(buf, "Marker%d_%d", *(s32*)(obj + 0x5E8), kMarkers[i][j]);
            u8* el = (u8*)ScreenSetFindElement(set, StringHash(buf));
            if (el != NULL) {
                f32 pt[3];
                pt[0] = *(f32*)(el + 0x68) + *(f32*)(group + 0x68);
                pt[1] = *(f32*)(el + 0x6C) + *(f32*)(group + 0x6C);
                pt[2] = *(f32*)(el + 0x70) + *(f32*)(group + 0x70);
                u8* rec = obj + i * 0x28;
                f32 cur = *(f32*)(rec + 0x60C);
                *(f32*)(rec + 0x60C) = (pt[0] <= cur) ? cur : pt[0];
                cur = *(f32*)(rec + 0x604);
                *(f32*)(rec + 0x604) = (pt[0] >= cur) ? cur : pt[0];
                cur = *(f32*)(rec + 0x610);
                *(f32*)(rec + 0x610) = (pt[1] <= cur) ? cur : pt[1];
                cur = *(f32*)(rec + 0x608);
                *(f32*)(rec + 0x608) = (pt[1] >= cur) ? cur : pt[1];
                Vec2Array_PushBack(obj + 0x5EC + i * 0x28, pt);
            }
        }
        SysSprintf(buf, "Chest_%d_Region%d", *(s32*)(obj + 0x5E8), i);
        u8* region = (u8*)ScreenSetFindElement(set, StringHash(buf));
        *(u8**)(obj + 0x69C + i * 4) = region;
        SysSprintf(buf, "Chest_%d_Region%d_TextureList", *(s32*)(obj + 0x5E8), i);
        ScriptValue tex = UITextureList_GetTexture(StringHash(buf), 0);
        UIImage_SetTexture(**(u32**)(obj + 0x69C + i * 4), (BOOL)tex);
        u8* el = *(u8**)(obj + 0x69C + i * 4);
        (*(ElFn*)(*(u8**)(el + 0x138) + 0x2C))(el, 2);
    }
}

// 0x80039774
// Binds the four screen elements, then scatters random spawn points for each of the four zones
// (rejection sampling against the points already placed, at most 1000 tries per point).
void ChestSmash_FindElements(u8* arg0) {
    Challenge_ResetHintTimer(arg0);
    void* set = ScreenSetsCurrent(gScreenSets);
    *(void**)(arg0 + 0x90) = ScreenSetFindElement(set, kHashMallet);
    *(void**)(arg0 + 0x98) = ScreenSetFindElement(set, 0x21570E76u);
    *(void**)(arg0 + 0x9C) = ScreenSetFindElement(set, 0xDC6938E9u);
    // (the original switched on *(s32*)(arg0 + 0x5E8) here with no effect)
    *(void**)(arg0 + 0xA0) = ScreenSetFindElement(set, 0x6EBC6ED5u);

    for (s32 z = 0; z < 4; z++) {
        u8* zone = arg0 + z * 0x28;
        s32 want = (s32)(lbl_805FCF5C + lbl_805FCF00 * RandUnit());
        s32 placed = 0;
        s32 off = 0;
        while (placed < want) {
            f32 cand[3];
            s32 tries = 0;
            cand[0] = lbl_805FCF00;
            cand[1] = lbl_805FCF00;
            cand[2] = lbl_805FCF00;
            for (;;) {
                f32 loX = *(f32*)(zone + 0x604);
                f32 hiX = *(f32*)(zone + 0x60C);
                f32 x = loX + (hiX - loX) * RandUnit();
                f32 loY = *(f32*)(zone + 0x608);
                f32 hiY = *(f32*)(zone + 0x610);
                f32 y = loY + (hiY - loY) * RandUnit();
                cand[0] = x;
                cand[1] = y;
                if (PointInPolygon(zone + 0x5EC, cand) != 0 && SpawnPointFree(arg0, cand)) break;
                tries++;
                if (tries >= 1000) break;
            }
            if (tries >= 1000) break;
            u8* pt = *(u8**)(zone + 0x5F8) + off;
            *(f32*)(pt + 0x0) = cand[0];
            *(f32*)(pt + 0x4) = cand[1];
            *(f32*)(pt + 0x8) = cand[2];
            f32 r = RandUnit();
            placed++;
            pt = *(u8**)(zone + 0x5F8) + off;
            off += 0x10;
            *(s32*)(pt + 0xC) = (s32)(lbl_805FCF88 + lbl_805FCF00 * r);
            *(s32*)(zone + 0x5FC) = *(s32*)(zone + 0x5FC) + 1;
            *(s32*)(zone + 0x600) = *(s32*)(zone + 0x600) + 1;
        }
        *(s32*)(arg0 + 0x5E4) = *(s32*)(arg0 + 0x5E4) + *(s32*)(zone + 0x5FC);
    }
}

// 0x80039BA0
// Latches the flag at +0x6DC once the float at +0x6C is below lbl_805FCF74 * (float at +0x78); if two or fewer of the
// slots +0x600/+0x628/+0x650/+0x678 are filled, calls Challenge_PlayChatter2 first.
void ChestSmash_PlayChatter2(u8* arg0) {
    if (*(u8*)(arg0 + 0x6DC) == 0 && *(f32*)(arg0 + 0x6C) < *(f32*)(arg0 + 0x78) * lbl_805FCF74) {
        s32 n = 0;
        if (*(s32*)(arg0 + 0x600) == 0) n = 1;
        if (*(s32*)(arg0 + 0x628) == 0) n += 1;
        if (*(s32*)(arg0 + 0x650) == 0) n += 1;
        if (*(s32*)(arg0 + 0x678) == 0) n += 1;
        if (n <= 2) {
            Challenge_PlayChatter2();
        }
        *(u8*)(arg0 + 0x6DC) = 1;
    }
}
}

extern "C" void ChestSmash_ScriptChestHitTest(void);

extern "C" s32 RegisterScriptFunc(const char*, s32, void*);

extern u8 lbl_80357FF0[];

// 0x80038A8C
extern "C" s32 ChestSmash_RegisterScriptFuncs(void) {
    return RegisterScriptFunc((const char*)((char*)lbl_80357FF0), 0x8F, (void*)&ChestSmash_ScriptChestHitTest);
}

extern "C" {
extern f32 lbl_803C4DF8[4];
}

extern "C" {
// 0x80039CD8
// Sets the vector at lbl_803C4DF8 to (c0, c1, c0).
void fn_80039CD8(void) {
    lbl_803C4DF8[0] = lbl_805FCF00;
    lbl_803C4DF8[1] = lbl_805FCF5C;
    lbl_803C4DF8[2] = lbl_805FCF00;
}
}
