// Miscellaneous functions from the fifth "missing" draft batch: combat/exploration HUD, character
// reaction and ground handling, lightning inventory, pad queries, waypoint path following, heap init.
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/character.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

struct StringTable;

extern "C" {

int   SysSprintf(char* buf, const char* fmt, ...);                // 0x80142EFC

void* TextureLoadShared(const char* name);                              // 0x80109330 (texture lookup by name)

u8*   MotionRecognizers_GetList(void);                                          // 0x801B3308
void  PtrListAddUnique(u8* p, u8* q);                                  // 0x801B3310

void* MemAllocCounted(s32 n);                                         // 0x801D40E0

u8*   AxialDirectionSpikeRecognizer_Construct(u8* p, s32 a4);                                 // 0x801F8110

}

extern StringTable* gStringTable;          // 0x805FB910
extern void* gStringTable2;         // 0x805FB90C

extern const char gEmptyString[];          // 0x805F8200 (empty string)

extern u8   gScriptCtx[];                // 0x803C4298

extern u32  gPadWords[];                // 0x80413410 (pad button word, 4 channels)
extern u32  gPadButtonWords[];                // 0x80413420 (pad button word, 4 channels)

extern const char* gDefectText;           // 0x805FB258 (last enhancement text)

// Loads a string from a string table: pointer array at +0, entry count at +0xC.
static const char* StringTableEntry(StringTable* t, u32 idx, const char* fallback) {
    u8* tab = (u8*)t;
    const char** arr = *(const char***)(tab + 0x0);
    if (arr != NULL && idx < *(u32*)(tab + 0xc)) return arr[idx];
    return fallback;
}

extern "C" {

// 0x8004CD28
// Creates the two per-player control objects of a character (slots at +0xC64) if missing.
// With flag set the new object also gets a lower speed (+0x94) and gain (+0x3EC).
void ControlsLock(u8* arg0, s32 arg1) {
    for (s32 i = 0; i < 2; i++) {
        u8* slot = arg0 + i * 4;
        if (*(s32*)(slot + 0xC64) != 0) continue;

        u8* o = (u8*)MemAllocCounted(0x484);
        if (o != NULL) o = AxialDirectionSpikeRecognizer_Construct(o, *(s32*)(gScriptCtx + 0x38));
        *(u8**)(slot + 0xC64) = o;
        *(s32*)(o + 0x98) = i;
        if (arg1 != 0) {
            *(f32*)(*(u8**)(slot + 0xC64) + 0x94) = 0.2f;
            *(f32*)(*(u8**)(slot + 0xC64) + 0x3EC) = 0.1f;
        }
        o = *(u8**)(slot + 0xC64);
        *(f32*)(o + 0x9C) = 0.0f;
        *(f32*)(o + 0xA0) = -1.0f;
        *(f32*)(o + 0xA4) = 0.0f;
        PtrListAddUnique(MotionRecognizers_GetList(), *(u8**)(slot + 0xC64));
    }
}

// 0x80116870
// Texture of an enhancement icon: "ui/msa_enhancements/enhancement_icon%03d" with the number
// from the record, falling back to the temp icon. Also stores the record's description
// text (looked up through the string tables) in gDefectText.
void* EnhancementGetTexture(s32 arg0) {
    u8* rec = *(u8**)(gGameDb->data + 0x3610) + arg0 * 0x24;
    char numbered[0x100];
    char path[0x100];

    u32 textHash = *(u32*)(rec + 0x8);
    SysSprintf(numbered, "enhancement_icon%03d", (s32)(s8)*(u8*)(rec + 0x20));
    strcpy(path, "ui/msa_enhancements/");
    strcat(path, numbered);
    void* tex = TextureLoadShared(path);

    s32 id = TextIdFromHash(textHash);
    const char* text;
    if (id == -1) {
        text = "Not found";
    } else if ((id & 0x80000000) && (*(StringTable**)&gStringTable2) != NULL) {
        text = StringTableEntry((*(StringTable**)&gStringTable2), (u32)id & 0x7FFFFFFFu, gEmptyString);
    } else {
        text = StringTableEntry(gStringTable, (u32)id, gEmptyString);
    }
    gDefectText = text;

    if (tex == NULL) {
        strcpy(path, "ui/msa_enhancements/");
        strcat(path, "enhance_icon_temp");
        tex = TextureLoadShared(path);
    }
    return tex;
}

// 0x801B9B40
// Pad buttons newly pressed on channel arg0 (0..3), 0 for other channels.
u32 PadGetButtons(s32 arg0) {
    if (arg0 < 0 || arg0 >= 4) return 0;
    return gPadButtonWords[arg0];
}

// 0x801B9B98
// Pad buttons currently held on channel arg0 (0..3), 0 for other channels.
u32 PadGetHeld(s32 arg0) {
    if (arg0 < 0 || arg0 >= 4) return 0;
    return gPadWords[arg0];
}

// 0x8022127C
// Tail call to strcpy.
char* StrCopy(char* dst, const char* src) {
    return strcpy(dst, src);
}

}  // extern "C"
