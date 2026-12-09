// PC port: pictures of mod parts (include/port/port_modpatch.h, docs/modding.md). The game looks a part's icon up
// by name (ui/msa_parts/<part key>, "_h" for the large one) in shared_texture.sir. A name the disc does not have
// is asked of the mods: mods/<mod>/icons/<name>.png becomes a texture made the way the game makes one from a
// stream (TextureRecord_ReadFromStream) and linked into its texture list, so the game counts and releases it like its own.
// A picture changed while the game runs is written into that texture (PortModIconsReload).
#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

#include "port/port.h"
#include "port/port_modpatch.h"
#include "port/port_mods.h"

u32* PortPngRead(const char* path, u32* outW, u32* outH, const char** why);   // port_png.cpp
extern "C" u8* TextureRecord_ReadFromStream(u8* list, u8** cur, const char* nameOverride);        // 0x801840E4 (draft_miss93.cpp)
extern "C" void TextureOwner_ReleaseSlot(u8* list, u8* tex);                              // 0x8016964C
extern "C" u8* TextureCache_FindByName(const char* name);                                // 0x8016A08C: a loaded texture by name
extern "C" void DCFlushRange(void* addr, u32 size);
extern "C" u8* gTextureCache;                                                 // the shared texture list

// The names of the textures made from mods' pictures (kept with a savestate: the textures are in it).
#define MAX_ICONS 96
PORT_SAVED_BEGIN
static char sMade[MAX_ICONS][48];
PORT_SAVED_END

namespace {

void Remember(const char* name) {
    if (strlen(name) >= sizeof(sMade[0])) return;
    for (int i = 0; i < MAX_ICONS; i++) {
        if (!sMade[i][0]) { strcpy(sMade[i], name); return; }
        if (!strcmp(sMade[i], name)) return;
    }
}

// The picture averaged down (or repeated up) to w x h.
std::vector<u32> Resize(const u32* src, u32 sw, u32 sh, u32 w, u32 h) {
    std::vector<u32> out((size_t)w * h);
    for (u32 y = 0; y < h; y++) {
        const u32 y0 = y * sh / h, y1 = (y + 1) * sh / h > y0 ? (y + 1) * sh / h : y0 + 1;
        for (u32 x = 0; x < w; x++) {
            const u32 x0 = x * sw / w, x1 = (x + 1) * sw / w > x0 ? (x + 1) * sw / w : x0 + 1;
            u64 sum[4] = {};
            for (u32 v = y0; v < y1; v++)
                for (u32 u = x0; u < x1; u++)
                    for (int c = 0; c < 4; c++) sum[c] += (src[(size_t)v * sw + u] >> (c * 8)) & 255;
            const u32 n = (y1 - y0) * (x1 - x0);
            for (int c = 0; c < 4; c++) out[(size_t)y * w + x] |= (u32)((sum[c] + n / 2) / n) << (c * 8);
        }
    }
    return out;
}

// RGBA8 words (bytes r, g, b, a) as GX RGBA8: 4x4 tiles, first the 16 alpha-red pairs, then the green-blue ones.
std::vector<u8> GxRgba8(const u32* rgba, u32 w, u32 h) {
    std::vector<u8> out;
    out.reserve((size_t)w * h * 4);
    for (u32 ty = 0; ty < h; ty += 4)
        for (u32 tx = 0; tx < w; tx += 4)
            for (int half = 0; half < 2; half++)
                for (u32 y = 0; y < 4; y++)
                    for (u32 x = 0; x < 4; x++) {
                        const u8* c = (const u8*)&rgba[(size_t)(ty + y) * w + tx + x];
                        out.push_back(half ? c[1] : c[3]);
                        out.push_back(half ? c[2] : c[0]);
                    }
    return out;
}

// The stream TextureRecord_ReadFromStream reads: {size, name, engine format 3 (RGBA8), palette kind 0, flags 0, flag 0, up to a
// word boundary, width, height, pixels}. `buf` is word aligned, so offsets align as addresses do.
std::vector<u32> Stream(const char* name, const std::vector<u8>& pixels, u16 w, u16 h) {
    const size_t format = 4 + strlen(name) + 1;
    const size_t dims = (format + 7) & ~(size_t)3;
    std::vector<u32> buf((dims + 4 + pixels.size() + 3) / 4, 0);
    u8* p = (u8*)buf.data();
    const s32 size = (s32)(buf.size() * 4);
    memcpy(p, &size, 4);
    strcpy((char*)p + 4, name);
    p[format] = 3;
    memcpy(p + dims, &w, 2);
    memcpy(p + dims + 2, &h, 2);
    memcpy(p + dims + 4, pixels.data(), pixels.size());
    return buf;
}

std::string Find(const char* name) {
    if (gPortOptions.noMods || strpbrk(name, "/\\:.")) return "";
    std::string found;
    for (int i = 0; i < gPortModCount; i++) {                    // the later mod wins, as for files
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string path = std::string(PortModsDir()) + "\\" + m->name + "\\icons\\" + name + ".png";
        if (GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES) found = path;
    }
    return found;
}

}  // namespace

extern "C" u8* PortModIcon(const char* name) {
    if (!name || !gTextureCache) return NULL;
    const std::string path = Find(name);
    if (path.empty()) return NULL;
    u32 w = 0, h = 0;
    const char* why = "";
    u32* rgba = PortPngRead(path.c_str(), &w, &h, &why);
    if (!rgba || !w || !h || w > 512 || h > 512 || w % 4 || h % 4) {
        PortLog("mods: %s %s; the placeholder is shown", path.c_str(), rgba ? "is not a picture up to 512x512 in steps of 4" : why);
        free(rgba);
        return NULL;
    }
    std::vector<u32> buf = Stream(name, GxRgba8(rgba, w, h), (u16)w, (u16)h);
    free(rgba);
    u8* cur = (u8*)buf.data();
    u8* tex = TextureRecord_ReadFromStream(NULL, &cur, name);
    if (tex) { TextureOwner_ReleaseSlot(gTextureCache, tex); Remember(name); }   // as TextureLoadShared does with a loaded one
    PortLog("mods: icon %s from %s (%ux%u)", name, path.c_str(), w, h);
    return tex;
}

// A texture of the port's own (I.G.O.R.'s mod buttons and screens, port_modigor.cpp) from RGBA (bytes r, g, b, a), w and h
// up to 512 in steps of 4: made like a mod's icon the first time; a texture of that name and size still loaded gets the
// new pixels instead (one name, one size).
extern "C" u8* PortModTexture(const char* name, const u32* rgba, u32 w, u32 h) {
    if (!name || !rgba || !gTextureCache || !w || !h || w > 512 || h > 512 || w % 4 || h % 4) return NULL;
    const std::vector<u8> pixels = GxRgba8(rgba, w, h);
    u8* tex = TextureCache_FindByName(name);
    if (tex && tex[4 + 9] == 3 && *(u16*)(tex + 4) == w && *(u16*)(tex + 6) == h && *(u32*)(tex + 4 + 0x14) == pixels.size()) {
        u8* data = *(u8**)(tex + 4 + 0x18);
        if (data && memcmp(data, pixels.data(), pixels.size())) {
            memcpy(data, pixels.data(), pixels.size());
            DCFlushRange(data, (u32)pixels.size());
        }
        return tex;
    }
    std::vector<u32> buf = Stream(name, pixels, (u16)w, (u16)h);
    u8* cur = (u8*)buf.data();
    tex = TextureRecord_ReadFromStream(NULL, &cur, name);
    if (tex) TextureOwner_ReleaseSlot(gTextureCache, tex);
    return tex;
}

// A mods reload: the textures made from mods' pictures that are still loaded get the pictures as the files are now,
// in their old size, so whatever on screen shows one shows the new picture. A picture a part did not have yet is
// asked for when its screen is opened again.
int PortModIconsReload(void) {
    int changed = 0;
    // PORT_MODICON_LOAD=<name> (tests): the icon is made at a reload, as if a screen had asked for it.
    const char* test = getenv("PORT_MODICON_LOAD");
    if (test && gTextureCache && !TextureCache_FindByName(test)) PortModIcon(test);
    for (int i = 0; i < MAX_ICONS && sMade[i][0]; i++) {
        const std::string path = Find(sMade[i]);
        u8* tex = !path.empty() && gTextureCache ? TextureCache_FindByName(sMade[i]) : NULL;
        if (!tex || tex[4 + 9] != 3) continue;                  // released, or not the RGBA8 texture made above
        const u32 w = *(u16*)(tex + 4), h = *(u16*)(tex + 6), size = *(u32*)(tex + 4 + 0x14);
        u8* data = *(u8**)(tex + 4 + 0x18);
        if (!data || !w || !h || size != w * h * 4) continue;
        u32 pw = 0, ph = 0;
        const char* why = "";
        u32* rgba = PortPngRead(path.c_str(), &pw, &ph, &why);
        if (!rgba || !pw || !ph) {
            PortLog("mods: %s %s; the old picture is shown", path.c_str(), why);
            free(rgba);
            continue;
        }
        const std::vector<u32> sized = Resize(rgba, pw, ph, w, h);
        free(rgba);
        const std::vector<u8> pixels = GxRgba8(sized.data(), w, h);
        if (!memcmp(data, pixels.data(), size)) continue;
        memcpy(data, pixels.data(), size);
        DCFlushRange(data, size);
        PortLog("mods: icon %s read again from %s (%ux%u into %ux%u)", sMade[i], path.c_str(), pw, ph, w, h);
        changed++;
    }
    return changed;
}
#endif
