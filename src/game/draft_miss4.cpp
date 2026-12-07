// Miscellaneous functions from the fourth "missing" draft batch: conversation start, UI screen
// events, prop update, locator lookup, small pool allocator, audio voice release, fade timer.
#include <stdio.h>
#include <string.h>

#include "types.h"
#include "game/node_ref.h"
#include "revolution.h"

typedef void (*VFnI)(void*, s32);

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void   ExplorationPromptClear(BOOL animate);                     // 0x80016EA0
void   HudShowConversation(void* hud, s32 conversation);         // 0x8001B0B8
u32    OSGetTick(void);                                          // 0x8023D494
void   ScreenSetsActivate(void* sets, u32 hash);                 // 0x8018D70C
void*  ScreenSetFindWidget(void* set, u32 hash);                 // 0x80198E34
void*  ScreenSetsCurrent(void* sets);                            // 0x8018D1E4
void   UISetText(void* el, const char* text, s32 a);             // 0x8019EFC8
void*  UIWidgetFindChild(void* widget, u32 hash);                // 0x80199AEC

s32    WorldGetPhase(void* world);                               // 0x800D83A8
BOOL   ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408

void PathSetNodeLoopEffect(u8* arg0, s32 arg1);                              // 0x800D5C48
void   EventTargetList_FireNext(void);                                        // 0x80126808
s32    PadRegRead(u8* table, s32 idx);                          // 0x801478C8
void   AnimTrack_ResolveKeyPointers(u8* p);                                       // 0x8016A3F8
void   AnimTrack_SeekKeys(u8* p);                                       // 0x8016A43C
void   AnimTrack_Sample(u8* p);                                       // 0x8016A788

void   fn_8018DEF4(void* sets);                                  // 0x8018DEF4

void   fn_801C83AC(u8* mgr, u8* item);                           // 0x801C83AC

void   fn_801EBAB8(u8* pool);                                    // 0x801EBAB8 (pool: build the free list)

void Audio_StopSlotByOwner(u8* arg0, u8* arg1);                        // 0x801FF21C
void   Audio_FreeSlotByHandle(u8* audio, s32 handle);                       // 0x801FF2A8 (audio voice release)
}

extern u8   gAudio[];                    // audio manager
extern u8   gGame[];                     // 0x803B53A0
extern "C++" void* gScreenSets;          // 0x805FB654

extern u8   gWorldState[];               // 0x803E6D00
extern "C++" s32   gZoneResourceSize;    // 0x805FB94C

extern u8   gParticleEffectMgr[];              // 0x8047C760 (effect manager)
extern u8   gSoundVoiceRecords[];              // 0x80559D78 (0x28-byte audio voice records)
extern const char gDebugMenuLabelFormat[];        // 0x805F9558 ("%s: %s")
extern u8   gConversationStarted[];              // 0x805FB0E0 (byte flag: set when a conversation starts)
extern u8   lbl_805FB0E4;                // 0x805FB0E4
extern u32  gPendingConversationId;                // 0x805FB0EC (pending conversation id)
extern u8   gConversationTextWidget[];              // 0x805FB0F8 (pointer slot: conversation text widget)
extern u8*  gPadRegTable;                // 0x805FB490 (current register table)
extern u8*  gPadRegTableSpare;                // 0x805FB494 (spare register table)
extern s32  lbl_805FB6B8;                // 0x805FB6B8
extern u32  lbl_805FB9DC;                // 0x805FB9DC (flag word)
extern s32  gHomeButtonIconFadeState;                // 0x805FBA70 (fade state 0..3)
extern u32  gHomeButtonIconFadeStart;                // 0x805FBA74 (fade state start tick)
extern u8   gHomeButtonIconFade;                // 0x805FBA7C (fade alpha)
extern u8*  lbl_805FBBE0;                // 0x805FBBE0 (save block pointer)
extern f32  lbl_805FF084;                // 0x805FF084 (float constant)
extern f32  lbl_805FF830;                // 0x805FF830 (float constant)

extern "C" {

// Pad register entry query used by PadButtonPressedEdge: the top three bits select the form (1: bit 0,
// 2: the entry shifted left 3 read as a float is greater than lbl_805FF084, else 0).
static BOOL PadEntryHeld(u8* table, s32 idx) {
    u32 v = (u32)PadRegRead(table, idx);
    u32 kind = v >> 29;
    if (kind == 1) {
        return (BOOL)(v & 1);
    }
    if (kind == 2) {
        u32 bits = v << 3;
        f32 f;
        memcpy(&f, &bits, sizeof(f));
        return f > lbl_805FF084;
    }
    return 0;
}

// 0x8005100C
// Starts a conversation: shows it on the HUD when the conversation widget exists and nothing
// blocks it, otherwise remembers the id for later; then resets the exploration prompt / HUD state.
void StartConversationID(u32 a0) {
    fn_8018DEF4(gScreenSets);
    gConversationStarted[0] = 1;
    u8* w = (u8*)ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu);
    s32 show = 0;
    if (ScreenSetFindWidget(ScreenSetsCurrent(gScreenSets), 0xBEF77BAEu) != NULL
        && *(s32*)(lbl_805FBBE0 + 0xA1C) == 0
        && lbl_805FB0E4 != 0
        && WorldGetPhase(gGame + 0xD5F0) != 4) {
        show = 1;
    }
    if (show != 0) {
        *(void**)gConversationTextWidget = UIWidgetFindChild(w, 0xF8F01FECu);
        void* second = UIWidgetFindChild(w, 0x9D8A77u);
        UISetText(*(void**)gConversationTextWidget, NULL, 1);
        UISetText(second, NULL, 1);
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ScreenSetsActivate(gScreenSets, 0x7A1060A7u);
        }
        HudShowConversation(*(void**)(gGame + 0xD634), (s32)a0);
    } else {
        gPendingConversationId = a0;
    }
    if (WorldGetPhase(gGame + 0xD5F0) == 2) {
        PathSetNodeLoopEffect(*(u8**)(*(u8**)(gGame + 0xD614) + 0xA00), 0);
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ExplorationPromptClear(1);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            EventTargetList_FireNext();
            u8* set = *(u8**)((u8*)gScreenSets + 0x88);
            if (set != NULL) {
                u8* el = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
                if (el != NULL) {
                    (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
                }
            }
        }
    } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
        if (WorldGetPhase(gGame + 0xD5F0) == 2) {
            ExplorationPromptClear(1);
        } else if (WorldGetPhase(gGame + 0xD5F0) == 1) {
            EventTargetList_FireNext();
            u8* set = *(u8**)((u8*)gScreenSets + 0x88);
            if (set != NULL) {
                u8* el = (u8*)ScreenSetFindWidget(set, 0xE7667FBEu);
                if (el != NULL) {
                    (*(VFnI*)(*(u8**)(el + 0x138) + 0x30))(el, 2);
                }
            }
        }
    }
    WasButtonPressed(1);
}

// 0x80147554
// Pad edge query: the button is held in the current register table but not in the spare one.
BOOL PadButtonPressedEdge(s32 button) {
    if (PadEntryHeld(gPadRegTableSpare, button)) {
        return 0;
    }
    return PadEntryHeld(gPadRegTable, button) != 0;
}

// 0x801629D0
// For each of the 16 records (0x360 bytes, four 0xD8-byte sub-entries from +0xC4): sub-entries
// that match the id and are in state 1 or 2 get their flag byte (+0x10 of the sub-entry) set.
void FrameFx_FlagById(u8* arg0, s32 arg1) {
    u8* p = arg0;
    for (s32 i = 0; i < 0x10; i++) {
        if (arg1 == *(s32*)(p + 0xC4) && (u32)(*(s32*)(p + 0xD0) - 1) <= 1u) {
            *(u8*)(p + 0xD4) = 1;
        }
        if (arg1 == *(s32*)(p + 0x19C) && (u32)(*(s32*)(p + 0x1A8) - 1) <= 1u) {
            *(u8*)(p + 0x1AC) = 1;
        }
        if (arg1 == *(s32*)(p + 0x274) && (u32)(*(s32*)(p + 0x280) - 1) <= 1u) {
            *(u8*)(p + 0x284) = 1;
        }
        if (arg1 == *(s32*)(p + 0x34C) && (u32)(*(s32*)(p + 0x358) - 1) <= 1u) {
            *(u8*)(p + 0x35C) = 1;
        }
        p += 0x360;
    }
}

// 0x8018BEA4
// Advances an animation clock: scales the time by the anim length (wrapped into 0..length), stores
// it at +0x24 of the playback state and runs the three update steps (the first only on wrap).
void AnimPlayer_SetTimeFraction(u8* arg0, f32 farg0) {
    u8* obj = *(u8**)arg0;
    if (obj == NULL) {
        return;
    }
    u8* st = *(u8**)(obj + 0x14);
    u8* anim = *(u8**)(st + 0x14);
    if (anim == NULL) {
        return;
    }
    f32 t = *(f32*)(anim + 0x20) * farg0;
    f32 prev = *(f32*)(st + 0x24);
    while (t < lbl_805FF830) {
        t += *(f32*)(*(u8**)(st + 0x14) + 0x20);
    }
    u8* a = *(u8**)(st + 0x14);
    while (t > *(f32*)(a + 0x20)) {
        t -= *(f32*)(a + 0x20);
    }
    *(f32*)(st + 0x24) = t;
    *(s32*)(st + 0x1C) = 0;
    if (t < prev) {
        AnimTrack_ResolveKeyPointers(st);
    }
    AnimTrack_SeekKeys(st);
    AnimTrack_Sample(st);
}

// 0x801DA758
// Entry pointer at index [+0x50] of the table pointer at +0x58, or NULL.
void* fn_801DA758(void* v) {
    u8* arg0 = (u8*)v;
    u8* table = *(u8**)(arg0 + 0x58);
    if (table == NULL) {
        return NULL;
    }
    void* e = *(void**)(table + *(s32*)(arg0 + 0x50) * 4);
    if (e == NULL) {
        return NULL;
    }
    return e;
}

// 0x801EB7A4
// Pool constructor: clamps the parameters, derives the block size from the item size/alignment and
// builds the free list. Returns the pool.
u8* NodePool_Construct(u8* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *(u8*)(arg0 + 0x20) = (u8)arg4;
    *(s32*)(arg0 + 0x24) = 0;
    if (arg2 < 0x10) {
        arg2 = 0x10;
    }
    if (arg1 < 1) {
        arg1 = 1;
    }
    if (arg1 < arg2) {
        arg1 = arg2;
    }
    if (arg3 < 4) {
        arg3 = 4;
    }
    s32 mask = ~(arg2 - 1);
    s32 total = mask & (arg2 + arg1 + 7);
    *(s32*)(arg0 + 0x8) = arg2;
    *(s32*)(arg0 + 0x4) = total - 8;
    *(s32*)(arg0 + 0x0) = arg3;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x18) = 0;
    *(s32*)(arg0 + 0x10) = 0;
    *(s32*)(arg0 + 0x14) = 0;
    *(s32*)(arg0 + 0xC) = 0;
    *(s32*)(arg0 + 0x28) = -1;
    fn_801EBAB8(arg0);
    return arg0;
}

// 0x801EB94C
// Pool allocate: takes the head of the free list (of the parent pool at +0x18 when set), links it at
// the tail of the used list and returns its payload (node + 8), or NULL when exhausted.
void* fn_801EB94C(void* p) {
    u8* arg0 = (u8*)p;
    u8* src = *(u8**)(arg0 + 0x18);
    if (src == NULL) {
        src = arg0;
    }
    if (*(u8**)(src + 0x10) == NULL) {
        if (*(u8*)(arg0 + 0x20) != 0) {
            fn_801EBAB8(src);
        } else {
            return NULL;
        }
    }
    u8* tail = *(u8**)(arg0 + 0x14);
    if (tail != NULL) {
        *(u8**)tail = *(u8**)(src + 0x10);
    }
    u8* node = *(u8**)(src + 0x10);
    u8* next = *(u8**)(node + 0x4);
    *(u8**)(node + 0x4) = *(u8**)(arg0 + 0x14);
    *(u8**)(arg0 + 0x14) = *(u8**)(src + 0x10);
    *(u8**)(src + 0x10) = next;
    if (next != NULL) {
        *(u8**)next = NULL;
    }
    *(s32*)(arg0 + 0xC) = *(s32*)(arg0 + 0xC) + 1;
    u8* used = *(u8**)(arg0 + 0x14);
    if (used != NULL) {
        return used + 8;
    }
    return NULL;
}

// 0x801ECFA0
// Releases the 8 effect handles of the given entry (0xC8-byte entries, base at +4, count at +0):
// each non-null handle at +0x88 is returned to the effect manager and the slots cleared.
void AttachedEffects_ReleaseRecord(u8* arg0, s32 arg1) {
    if (arg1 >= 0 && arg1 < *(s32*)arg0) {
        s32 base = arg1 * 0xC8;
        s32 off = 0;
        for (s32 i = 0; i < 8; i++) {
            u8* h = *(u8**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x88);
            if (h != NULL) {
                fn_801C83AC(gParticleEffectMgr, h);
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x88) = NULL;
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0x68) = NULL;
                *(void**)(*(u8**)(arg0 + 0x4) + (off + base) + 0xA8) = NULL;
            }
            off += 4;
        }
    }
}

// 0x801ED6E4
// Resolves a packed zone/index reference (kind in the low nibble of byte 0, kind 5 carries zone in
// byte 1 and index in the low byte of the halfword at +2) to the pointer in the zone's table.
u8* NodeRef_GetZoneObject(u8* arg0) {
    u32 kind = 1;
    u8 index = 0;
    u8 zone = 0;
    // The reference word is read as a whole so the code does not depend on byte order.
    u32 w = NodeRefWord(arg0);
    kind = NodeRefKind(w);
    if (kind == 5) {
        u16 h = NodeRefHalf2(w);
        zone = NodeRefByte1(w);
        index = (u8)h;
    }
    if (ZoneIsLoaded(gWorldState, (s32)zone) != 0) {
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        return *(u8**)(*(u8**)(z + 0xA8) + ((u32)index << 2));
    }
    return NULL;
}

// 0x801F5714
// Clears bits in the flag word.
void StatusFlags_Clear(u32 mask) {
    lbl_805FB9DC &= ~mask;
}

// 0x801FC0A0
// Screen fade timer: state 1 fades the alpha in over 250 ms, state 2 holds for 1000 ms, state 3
// fades out over 250 ms (alpha is a byte; time in ms since the state started).
void HomeButtonIcon_UpdateFade(void) {
    if (gHomeButtonIconFadeState == 0) {
        return;
    }
    u32 ticks = OSGetTick() - gHomeButtonIconFadeStart;
    f32 t = (f32)(ticks / (OS_TIMER_CLOCK / 1000));
    switch (gHomeButtonIconFadeState) {
    case 1:
        gHomeButtonIconFade = (u8)(s32)(255.9f * (t / 250.0f));     // lbl_806002E4 / lbl_806002E8
        if (t >= 250.0f) {
            gHomeButtonIconFadeStart = OSGetTick();
            gHomeButtonIconFadeState = 2;
            gHomeButtonIconFade = 0xFF;
        }
        break;
    case 2:
        gHomeButtonIconFade = 0xFF;
        if (t >= 1000.0f) {                                   // lbl_806002EC
            gHomeButtonIconFadeStart = OSGetTick();
            gHomeButtonIconFadeState = 3;
        }
        break;
    case 3:
        gHomeButtonIconFade = (u8)(s32)(255.9f * ((250.0f - t) / 250.0f));
        if (t >= 250.0f) {
            gHomeButtonIconFade = 0;
            gHomeButtonIconFadeState = 0;
        }
        break;
    }
}

// 0x801B4308
// Formats "%s: %s" (buffer, text) into the buffer's tail at +0x60 (0x5F bytes) and terminates it.
void DebugMenu_FormatLabel(u8* arg0, const char* arg1) {
    *(u8*)(arg0 + 0xBF) = 0;
    snprintf((char*)(arg0 + 0x60), 0x5F, gDebugMenuLabelFormat, (char*)arg0, arg1);
}

// 0x8020A474
// Releases a sound: when the sound has a handle count, finds its voice record (0x28 bytes, 0x100 of
// them), stops the voice and resets the record; then tells the audio manager to release it.
void SoundVoice_ReleaseSound(u8* arg0) {
    if (arg0 != NULL && *(u16*)(arg0 + 0xC) != 0) {
        u8* ent = gSoundVoiceRecords;
        for (s32 i = 0; i < 0x100; i++) {
            u8* owner = *(u8**)ent;
            if (owner != NULL && *(u8**)owner == arg0) {
                s32 off = (((u32)i | 0x0AB00000u) & 0xFFFFFu) * 0x28;
                u8* rec = gSoundVoiceRecords + off;
                s32 handle = *(s32*)(rec + 0x14);
                if (handle != -1) {
                    Audio_FreeSlotByHandle(gAudio, handle);
                    *(s32*)(rec + 0x14) = -1;
                }
                *(void**)(gSoundVoiceRecords + off) = NULL;
                *(s32*)(rec + 0x4) = lbl_805FB6B8;
                *(f32*)(rec + 0x8) = 0.0f;               // lbl_806004F0
                *(f32*)(rec + 0xC) = 0.0f;
                *(f32*)(rec + 0x10) = 0.0f;
                *(s32*)(rec + 0x14) = -1;
                *(f32*)(rec + 0x18) = 0.0f;
                *(s32*)(rec + 0x24) = 0;
                *(s32*)(rec + 0x20) = 0;
                *(s32*)(rec + 0x1C) = -1;
                break;
            }
            ent += 0x28;
        }
    }
    if (arg0 != NULL) {
        Audio_StopSlotByOwner(gAudio, arg0);
    }
}

}  // extern "C"
