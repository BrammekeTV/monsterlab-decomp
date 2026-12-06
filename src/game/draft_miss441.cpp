// Missing functions batch 441: chest-smash/catch mini-game per-frame updates and related.
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "types.h"
#include "game/character.h"

extern "C" {
#include "game/script_callbacks.h"

typedef void (*ObjVFn)(void* obj, s32 arg);         // virtual call taking one int argument
typedef void (*ObjVFn0)(void* obj);                 // virtual call without arguments

s32   PlaySound(u32 hash, s32 a, s32 b, s32 c, s32 d, s32 e);        // 0x80209E70
int   SysSprintf(char* buf, const char* fmt, ...);                    // 0x80142EF8
u32   StringHash(const char* s);                                      // 0x801EB704

void  CatchMinigame_UpdateBase(void* g, f32 dt);                      // 0x800224C4

void  Vec3Assign(Vec3* out, const Vec3* v);                           // 0x80053354

void  Challenge_PlayChatter0(void);                                              // 0x80022E10
s32   fn_80031114(void* list, f32* v);                                // 0x80031114
void  ChestSmash_PlaceHitMarker(u8* c, f32 dt);                                     // 0x80039268

void  UIParticleEffect_SetVisible(u8* obj, s32 a1);                                   // 0x801A8654

void* fn_801D40E0(s32 n);                                             // 0x801D40E0

void* fn_80209814(void* v);                                           // 0x80209814

extern const char lbl_80358000[];   // 0x80358000 ("Chest_%d_Region%d_TextureList")
extern u8 lbl_803C4298[];           // 0x803C4298

extern u8* lbl_805FB008;            // 0x805FB008

}

extern "C++" void* lbl_805FBBAC;    // 0x805FBBAC (voice SFX handle)

extern "C" {

// Creates the voice SFX handle lbl_805FBBAC once (inlined four times in the original).
static void EnsureVoiceSfxHandle(void) {
    if (lbl_805FBBAC == NULL) {
        void* v = fn_801D40E0(1);
        if (v != NULL) v = fn_80209814(v);
        lbl_805FBBAC = v;
    }
}

// 0x80035164
// Per-frame update of the falling items of one team (1, 2, 4 or 8; anything else is treated as 8).
// Each active item accelerates down, drops to the floor line, then either gets caught (near the
// catcher at +0x59C) or lands and is lost; the catch/miss sounds, rumble and UI images follow.
void DropCatch_UpdateLane(u8* c, s32 team, f32 dt) {
    f32 reach;       // per-team catch radius
    u8** slots;      // item UI objects
    s32* count;      // items still falling
    s32* missed;     // items lost
    u8* active;      // per-item active flag
    f32* vel;        // per-item velocity (3 floats each)
    u8* landed;      // per-item "reached the floor line" flag
    s32 base;        // index of the first shadow slot of this team

    switch (team) {
    case 1:
        reach = *(f32*)(c + 0x5D4);
        slots = (u8**)(c + 0x198);
        count = (s32*)(c + 0x250);
        missed = (s32*)(c + 0x254);
        active = c + 0x1C0;
        vel = (f32*)(c + 0x1CC);
        landed = c + 0x244;
        base = 0;
        break;
    case 2:
        reach = *(f32*)(c + 0x5D8);
        slots = (u8**)(c + 0x2A8);
        count = (s32*)(c + 0x360);
        missed = (s32*)(c + 0x364);
        active = c + 0x2D0;
        vel = (f32*)(c + 0x2DC);
        landed = c + 0x354;
        base = 10;
        break;
    case 4:
        reach = *(f32*)(c + 0x5DC);
        slots = (u8**)(c + 0x368);
        count = (s32*)(c + 0x420);
        missed = (s32*)(c + 0x424);
        active = c + 0x390;
        vel = (f32*)(c + 0x39C);
        landed = c + 0x414;
        base = 20;
        break;
    default:
        reach = *(f32*)(c + 0x5E0);
        slots = (u8**)(c + 0x428);
        count = (s32*)(c + 0x4E0);
        missed = (s32*)(c + 0x4E4);
        active = c + 0x450;
        vel = (f32*)(c + 0x45C);
        landed = c + 0x4D4;
        base = 30;
        break;
    }

    u8* catcher = *(u8**)(c + 0x59C);
    f32 savedY = *(f32*)(catcher + 0x6C);
    f32 gravity = *(f32*)(c + 0x188) * dt;
    *(f32*)(catcher + 0x6C) = 25.0f + savedY;
    f32 radius = *(f32*)(c + 0x5E4);

    if (*count > 0) {
        for (s32 i = 0; i < 10; i++) {
            if (active[i] == 0) continue;

            u8* item = slots[i];
            f32* pos = (f32*)(item + 0x68);
            u8** shadowSlot = (u8**)(c + 0x4E8) + base + i;
            f32* v = vel + i * 3;

            // Shadow follows the item's x and the floor y, scaled by the item's height.
            *(f32*)(*shadowSlot + 0x68) = pos[0];
            *(f32*)(*shadowSlot + 0x6C) = *(f32*)(c + 0x5C8);
            *(f32*)(*shadowSlot + 0x8C) = 0.9f;
            u8* shadow = *shadowSlot;
            f32 sc = (2.0f - (0.5f + 0.5f * ((120.0f + *(f32*)(item + 0x6C)) /
                                             (120.0f + *(f32*)(c + 0x5C8))))) *
                     *(f32*)(item + 0x74);
            *(f32*)(shadow + 0x74) = sc;
            *(f32*)(shadow + 0x78) = sc;
            *(f32*)(shadow + 0x7C) = 1.0f;

            f32 dx = *(f32*)(catcher + 0x68) - pos[0];
            f32 dy = *(f32*)(catcher + 0x6C) - pos[1];
            f32 dz = *(f32*)(catcher + 0x70) - pos[2];
            f32 d2 = dz * dz + (dx * dx + dy * dy);
            f32 dist = 0.0f;
            if (!(d2 <= 0.0f)) dist = sqrtf(d2);

            // Integrate: velocity gets the gravity step, position moves by dt * velocity.
            f32 vx = v[0] + 0.0f;
            f32 vy = v[1] + gravity;
            f32 vz = v[2] + 0.0f;
            v[0] = vx;
            v[1] = vy;
            v[2] = vz;
            pos[0] = pos[0] + dt * vx;
            pos[1] = pos[1] + dt * vy;
            pos[2] = pos[2] + dt * vz;

            if (pos[1] >= 512.0f) {
                // Fell off the bottom: retire the item.
                *(f32*)(*shadowSlot + 0x68) = -200.0f;
                active[i] = 0;
                landed[i] = 0;
                *count -= 1;
            } else if (pos[1] >= *(f32*)(c + 0x5C8) - 0.5f * reach && landed[i] == 0) {
                // Reached the floor line: bounce it out with the stored hop velocity.
                landed[i] = 1;
                v[0] = *(f32*)(c + 0x18C);
                v[1] = *(f32*)(c + 0x190);
                v[2] = *(f32*)(c + 0x194);
                pos[2] = *(f32*)(c + 0x5F0);
                EnsureVoiceSfxHandle();
                PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                u8* tex = NULL;
                switch (team) {
                case 1: tex = (u8*)UITextureList_GetTexture(0xACCED4C1u, 1); break;
                case 2: tex = (u8*)UITextureList_GetTexture(0xD2D850FCu, 1); break;
                case 4: tex = (u8*)UITextureList_GetTexture(0x3095961Fu, 1); break;
                case 8: tex = (u8*)UITextureList_GetTexture(0x2EFDE767u, 1); break;
                }
                if (slots[i] != NULL) {
                    UIImage_SetTexture((u32)(uintptr_t) * (void**)slots[i], (BOOL)(intptr_t)tex);  // lint:ok header takes u32
                    (*(ObjVFn*)(*(u8**)(slots[i] + 0x138) + 0x2C))(slots[i], 0x1A);
                    *(f32*)(c + i * 4 + 0x258) = 0.5f;
                    *(s32*)(c + i * 4 + 0x280) = team;
                }
            } else if (dist < 0.5f * (reach + radius) && landed[i] == 0) {
                // Close enough to the catcher.
                if (team == 8 && *(u8*)(c + 0x5AC) == 0) {
                    *(u8*)(c + 0x5AC) = 1;
                    *(f32*)(c + 0x5B4) = 0.0f;
                    (*(ObjVFn0*)(*(u8**)(c + 4) + 0x64))(c);
                    v[0] = *(f32*)(c + 0x18C);
                    v[1] = *(f32*)(c + 0x190);
                    v[2] = *(f32*)(c + 0x194);
                    if (*(f32*)(c + 0x598) <= 0.25f) v[0] = -*(f32*)(c + 0x18C);
                    landed[i] = 1;
                    EnsureVoiceSfxHandle();
                    PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                    TimedRumble(*(s32*)(lbl_803C4298 + 0x38), 0.2f, 4);
                    u8* cp = *(u8**)(c + 0x59C);
                    u8* fx = *(u8**)(c + 0x604);
                    f32 px = *(f32*)(cp + 0x68);
                    f32 py = *(f32*)(cp + 0x6C);
                    f32 pz = *(f32*)(fx + 0x70);
                    UIParticleEffect_SetVisible(fx, 1);
                    fx = *(u8**)(c + 0x604);
                    *(f32*)(fx + 0x68) = px;
                    *(f32*)(fx + 0x6C) = py;
                    *(f32*)(fx + 0x70) = pz;
                    fx = *(u8**)(c + 0x604);
                    (*(ObjVFn*)(*(u8**)(fx + 0x138) + 0x2C))(fx, 0x1A);
                } else if (*(u8*)(c + 0x5AC) == 0) {
                    // Caught by the catcher: item is consumed.
                    active[i] = 0;
                    *count -= 1;
                    s32 n = *missed;
                    *missed = n + 1;
                    (*(ObjVFn*)(*(u8**)(c + 4) + 0x60))(c, n);
                    pos[1] = 480.0f;
                    TimedRumble(*(s32*)(lbl_803C4298 + 0x38), 0.2f, 4);
                    *(f32*)(*shadowSlot + 0x68) = -200.0f;
                    EnsureVoiceSfxHandle();
                    PlaySound(0x5842E875u, 0, 0, 0, 0, 0);
                    ScriptValue t = UITextureList_GetTexture(0x6C375453u, 1);
                    UIImage_SetTexture((u32)(uintptr_t) * (void**)(*(u8**)(c + 0x59C)),  // lint:ok header takes u32
                                       (BOOL)t);
                    u8* cp = *(u8**)(c + 0x59C);
                    (*(ObjVFn*)(*(u8**)(cp + 0x138) + 0x2C))(cp, 0x1A);
                    *(f32*)(c + 0x640) = 0.5f;
                } else {
                    v[0] = *(f32*)(c + 0x18C);
                    v[1] = *(f32*)(c + 0x190);
                    v[2] = *(f32*)(c + 0x194);
                    if (*(f32*)(c + 0x598) <= 0.0f) v[0] = -*(f32*)(c + 0x18C);
                    landed[i] = 1;
                    pos[2] = *(f32*)(c + 0x5F0);
                    EnsureVoiceSfxHandle();
                    PlaySound(0x7170FBC4u, 0, 0, 0, 0, 0);
                }
            }

            UIElement_SetPos((u32)(uintptr_t) * (void**)slots[i], pos);  // lint:ok header takes u32
            (*(ObjVFn*)(*(u8**)(*shadowSlot + 0x138) + 0x2C))(*shadowSlot, 0x28);
        }
    }
    *(f32*)(catcher + 0x6C) = savedY;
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
            if (fn_80031114(lbl_805FB008 + off + 0x5EC, (f32*)(c + 0x690)) != 0) break;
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

            TimedRumble(*(s32*)(lbl_803C4298 + 0x38), 0.1f, 1);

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

}  // extern "C"
