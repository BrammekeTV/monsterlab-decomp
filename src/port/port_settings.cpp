// PC platform layer: the settings file, monsterlab.ini next to the exe. It holds what the settings
// screen edits: display (gPortSettings), audio and the input bindings (gPortBindings). Loaded at
// start, before the command line (which wins); written when the settings screen saves.
//
//   [display]   width, height, aspect (16:9 or 4:3), stretch_ui, vsync, fullscreen, render_scale, texture_filter
//   [game]      path: the player's disc image or extracted folder
//   [audio]     volume (0-100), mute, remote_speaker (play the Wii Remote speaker sounds)
//   [mods]      NAME = 1 or 0, in load order (port_mods.cpp)
//   [modparts]  give (1: parts added by mods are given to the player after their first monster, port_modgrant.cpp)
//   [textures]  dump (1: save every texture drawn), folder (empty: dump\textures next to the exe)
//   [controls]  NAME = key 1, key 2, mouse button, gamepad bits   (Windows virtual-key codes; 0 = none)
#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/port.h"
#include "port/port_stateslots.h"
#include "port/port_input.h"
#include "port/port_mods.h"

const char* PortSettingsPath(void) {
    static char path[MAX_PATH + 16];
    if (!path[0]) {
        DWORD n = GetModuleFileNameA(NULL, path, MAX_PATH);
        char* slash = n && n < MAX_PATH ? strrchr(path, '\\') : NULL;
        if (slash) strcpy(slash + 1, "monsterlab.ini");
        else strcpy(path, "monsterlab.ini");
    }
    return path;
}

static char* Trim(char* s) {
    while (*s == ' ' || *s == '\t') s++;
    char* e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\r' || e[-1] == '\n')) *--e = 0;
    return s;
}

const char* const kPortFilterNames[PORT_FILTER_COUNT] = {"game", "nearest", "bilinear", "2x", "4x", "8x", "16x"};
const char* const kPortMinimapSizeNames[PORT_MINIMAP_SIZE_COUNT] = {"mod", "small", "medium", "large"};
const char* const kPortMinimapCornerNames[PORT_MINIMAP_CORNER_COUNT] = {"mod", "top-left", "top-right", "bottom-left", "bottom-right"};

static s32 Clamp(s32 v, s32 lo, s32 hi) { return v < lo ? lo : v > hi ? hi : v; }
s32 PortParseWorkers(const char* text) {
    while (*text == ' ') text++;
    if (!_strnicmp(text, "auto", 4)) return 0;
    if (!_strnicmp(text, "off", 3) || !_strnicmp(text, "no", 2)) return PORT_WORKERS_OFF;
    const s32 n = atoi(text);
    return n <= 0 ? PORT_WORKERS_OFF : Clamp(n, 1, 8);
}

BOOL PortSettingsLoad(const char* path, PortSettings* s) {
    FILE* f = fopen(path, "r");
    if (!f) return FALSE;
    char line[600], section[32] = "";
    int controlsVersion = 1;                                   // 1: from before the PC keys
    while (fgets(line, sizeof(line), f)) {
        char* p = Trim(line);
        if (!*p || *p == ';' || *p == '#') continue;
        if (*p == '[') {
            char* end = strchr(p, ']');
            if (end) { *end = 0; snprintf(section, sizeof(section), "%s", p + 1); }
            continue;
        }
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = 0;
        char* key = Trim(p);
        char* val = Trim(eq + 1);
        if (!strcmp(section, "display")) {
            if (!strcmp(key, "width")) s->width = Clamp(atoi(val), 320, 8192);
            else if (!strcmp(key, "height")) s->height = Clamp(atoi(val), 240, 8192);
            else if (!strcmp(key, "aspect")) s->wide = strcmp(val, "4:3") != 0;
            else if (!strcmp(key, "stretch_ui")) s->stretchUi = atoi(val) != 0;
            else if (!strcmp(key, "ui_edges")) s->uiCentred = atoi(val) == 0;
            else if (!strcmp(key, "wide_3d")) s->noWide3D = atoi(val) == 0;
            else if (!strcmp(key, "vsync")) s->vsync = atoi(val) != 0;
            else if (!strcmp(key, "fullscreen")) s->fullscreen = atoi(val) != 0;
            else if (!strcmp(key, "windows_cursor")) s->windowsCursor = atoi(val) != 0;
            else if (!strcmp(key, "render_scale")) s->renderScale = Clamp(atoi(val), 50, 200);
            else if (!strcmp(key, "msaa")) {
                int n = atoi(val);
                s->msaa = n >= 8 ? 8 : n >= 4 ? 4 : n >= 2 ? 2 : 0;
            }
            else if (!strcmp(key, "fps_cap")) {
                if (!_stricmp(val, "off")) s->fpsCap = 0;
                else if (!_stricmp(val, "uncapped")) s->fpsCap = PORT_FPS_UNCAPPED;
                else if (!_stricmp(val, "display")) s->fpsCap = PORT_FPS_DISPLAY;
                else s->fpsCap = atoi(val) >= 10 ? Clamp(atoi(val), 10, 1000) : 0;
            }
            else if (!strcmp(key, "texture_filter")) {
                for (int k = 0; k < PORT_FILTER_COUNT; k++) if (!_stricmp(val, kPortFilterNames[k])) s->texFilter = k;
            }
        } else if (!strcmp(section, "graphics")) {
            if (!strcmp(key, "lighting")) s->lighting = !_stricmp(val, "original") ? PORT_LIGHTING_ORIGINAL : PORT_LIGHTING_IMPROVED;
            else if (!strcmp(key, "exposure")) s->exposure = Clamp(atoi(val), 50, 150);
            else if (!strcmp(key, "shadows")) s->shadows = !_stricmp(val, "original") ? PORT_SHADOWS_ORIGINAL : PORT_SHADOWS_SOFT;
            else if (!strcmp(key, "shadow_darkness")) s->shadowDark = Clamp(atoi(val), 20, 100);
            else if (!strcmp(key, "worker_threads")) s->workerThreads = PortParseWorkers(val);
        } else if (!strcmp(section, "mods")) {
            PortModsAdd(key, atoi(val) != 0);                  // the order of the lines is the load order
        } else if (!strcmp(section, "launcher")) {
            if (!strcmp(key, "skip")) s->skipLauncher = atoi(val) != 0;
        } else if (!strcmp(section, "minimap")) {
            if (!strcmp(key, "show")) s->noMinimap = atoi(val) == 0;
            else if (!strcmp(key, "size")) { for (int k = 0; k < PORT_MINIMAP_SIZE_COUNT; k++) if (!_stricmp(val, kPortMinimapSizeNames[k])) s->minimapSize = k; }
            else if (!strcmp(key, "corner")) { for (int k = 0; k < PORT_MINIMAP_CORNER_COUNT; k++) if (!_stricmp(val, kPortMinimapCornerNames[k])) s->minimapCorner = k; }
        } else if (!strcmp(section, "modparts")) {
            if (!strcmp(key, "give")) s->giveModParts = atoi(val) != 0;
        } else if (!strcmp(section, "textures")) {
            if (!strcmp(key, "dump")) s->dumpTextures = atoi(val) != 0;
            else if (!strcmp(key, "folder")) snprintf(s->dumpDir, sizeof(s->dumpDir), "%s", val);
        } else if (!strcmp(section, "game")) {
            if (!strcmp(key, "path")) snprintf(s->gamePath, sizeof(s->gamePath), "%s", val);
        } else if (!strcmp(section, "audio")) {
            if (!strcmp(key, "volume")) s->volume = Clamp(atoi(val), 0, 100);
            else if (!strcmp(key, "mute")) s->mute = atoi(val) != 0;
            else if (!strcmp(key, "remote_speaker")) s->remoteSpeaker = atoi(val) != 0;
        } else if (!strcmp(section, "savestates")) {
            for (int k = 0; k < PORT_STATEKEY_COUNT; k++)
                if (!_stricmp(key, kPortStateKeyNames[k])) gPortStateKeys[k] = Clamp(atoi(val), 0, 255);
        } else if (!strcmp(section, "controls")) {
            if (!strcmp(key, "version")) controlsVersion = atoi(val);
            for (int i = 0; i < gPortBindingCount; i++) {
                PortBinding* b = &gPortBindings[i];
                if (_stricmp(b->name, key)) continue;
                int k0 = 0, k1 = 0, mouse = 0;
                unsigned pad = 0;
                if (sscanf(val, "%d , %d , %d , %x", &k0, &k1, &mouse, &pad) >= 3 &&
                    !(controlsVersion < 3 && PortInputIsOldDefault(b->name, k0, k1, mouse, pad))) {
                    b->key[0] = Clamp(k0, 0, 255); b->key[1] = Clamp(k1, 0, 255); b->mouse = Clamp(mouse, 0, 5); b->pad = pad;
                }
                break;
            }
        }
    }
    fclose(f);
    return TRUE;
}

BOOL PortSettingsSave(const char* path, const PortSettings* s) {
    FILE* f = fopen(path, "w");
    if (!f) return FALSE;
    fprintf(f, "; Monster Lab PC port settings (written by the settings screen: F1 in the game)\n");
    fprintf(f, "[display]\nwidth = %d\nheight = %d\naspect = %s\nstretch_ui = %d\nvsync = %d\nfullscreen = %d\n",
            s->width, s->height, s->wide ? "16:9" : "4:3", s->stretchUi ? 1 : 0, s->vsync ? 1 : 0, s->fullscreen ? 1 : 0);
    fprintf(f, "; ui_edges (16:9): 1 keeps the HUD the game puts at a side of the screen at that side of the wide picture, 0 centres all of the 2D layer\nui_edges = %d\n", s->uiCentred ? 0 : 1);
    fprintf(f, "; wide_3d (16:9): 1 widens the 3D views the game makes 4:3 (the castle, the main menu, conversations), 0 stretches them as the console does\nwide_3d = %d\n", s->noWide3D ? 0 : 1);
    fprintf(f, "; windows_cursor: 1 shows the Windows mouse cursor over the game as well as the game's own hand\nwindows_cursor = %d\n", s->windowsCursor ? 1 : 0);
    fprintf(f, "; internal frame buffer size, percent of the output picture (50-200); texture_filter: game, nearest, bilinear, 2x, 4x, 8x, 16x (anisotropic)\nrender_scale = %d\ntexture_filter = %s\n\n",
            s->renderScale, kPortFilterNames[s->texFilter >= 0 && s->texFilter < PORT_FILTER_COUNT ? s->texFilter : 0]);
    fprintf(f, "; msaa: off, 2, 4 or 8 samples on the frame buffer (applies at start)\nmsaa = %d\n", s->msaa);
    char cap[16];
    snprintf(cap, sizeof(cap), "%d", s->fpsCap);
    fprintf(f, "; fps_cap: off (a picture per game frame), 30, 60, 120, 144 or any rate, display (the monitor's rate), uncapped\nfps_cap = %s\n\n",
            s->fpsCap > 0 ? cap : s->fpsCap == PORT_FPS_UNCAPPED ? "uncapped" : s->fpsCap == PORT_FPS_DISPLAY ? "display" : "off");
    char workers[16];
    if (s->workerThreads == PORT_WORKERS_OFF) strcpy(workers, "off");
    else if (s->workerThreads <= 0) strcpy(workers, "auto");
    else snprintf(workers, sizeof(workers), "%d", (int)s->workerThreads);
    fprintf(f, "[graphics]\n; lighting: improved (lit 3D draws without early clipping, tone-mapped) or original (exactly as the Wii)\nlighting = %s\n"
               "; exposure: improved lighting only, percent (50-150)\nexposure = %d\n"
               "; shadows: soft (blurred, see-through) or original (hard and black, as the Wii); shadow_darkness: soft only, percent (20-100)\nshadows = %s\nshadow_darkness = %d\n"
               "; worker_threads: extra threads for vertex decoding and texture making (auto: by the cores; off: none; or 1-8). The game logic always runs on one\nworker_threads = %s\n\n",
            s->lighting == PORT_LIGHTING_ORIGINAL ? "original" : "improved", s->exposure, s->shadows == PORT_SHADOWS_ORIGINAL ? "original" : "soft", s->shadowDark, workers);
    if (s->gamePath[0]) fprintf(f, "; your Monster Lab disc image (.iso, .wbfs, .rvz) or extracted folder\n[game]\npath = %s\n\n", s->gamePath);
    fprintf(f, "[audio]\nvolume = %d\nmute = %d\n; remote_speaker: also play the sounds the console sends to the Wii Remote's speaker\nremote_speaker = %d\n\n", s->volume, s->mute ? 1 : 0, s->remoteSpeaker ? 1 : 0);
    fprintf(f, "; skip: 1 starts the game at once when monsterlab.exe is started without options, 0 shows the launcher first\n[launcher]\nskip = %d\n\n", s->skipLauncher ? 1 : 0);
    fprintf(f, "; give: 1 gives you the parts that mods add (once, after your first monster), 0 leaves them out\n[modparts]\ngive = %d\n\n", s->giveModParts ? 1 : 0);
    fprintf(f, "; a mod's minimap (docs/modding.md): show 1 or 0; size: mod (the mod's own), small, medium, large; corner: mod, top-left, top-right, bottom-left, bottom-right\n[minimap]\nshow = %d\nsize = %s\ncorner = %s\n\n",
            s->noMinimap ? 0 : 1, kPortMinimapSizeNames[s->minimapSize >= 0 && s->minimapSize < PORT_MINIMAP_SIZE_COUNT ? s->minimapSize : 0],
            kPortMinimapCornerNames[s->minimapCorner >= 0 && s->minimapCorner < PORT_MINIMAP_CORNER_COUNT ? s->minimapCorner : 0]);
    fprintf(f, "; dump: save every texture the game draws with as a PNG; folder: where (empty: dump\\textures next to the exe)\n[textures]\ndump = %d\nfolder = %s\n\n", s->dumpTextures ? 1 : 0, s->dumpDir);
    fprintf(f, "; savestate keys, Windows virtual-key codes (F1 = 112 ... F12 = 123), 0 = none: save and load the current slot, previous and next slot\n[savestates]\n");
    for (int k = 0; k < PORT_STATEKEY_COUNT; k++) fprintf(f, "%s = %d\n", kPortStateKeyNames[k], gPortStateKeys[k]);
    fprintf(f, "\n");
    fprintf(f, "; NAME = key 1, key 2, mouse button (1 left, 2 right, 3 middle), gamepad bits (hex); keys are Windows virtual-key codes\n[controls]\nversion = 3\n");
    for (int i = 0; i < gPortBindingCount; i++) {
        const PortBinding* b = &gPortBindings[i];
        fprintf(f, "%s = %d, %d, %d, %X\n", b->name, b->key[0], b->key[1], b->mouse, b->pad);
    }
    if (gPortModCount) fprintf(f, "\n; the mods folder's mods in load order (a later one wins); 1 = on, 0 = off\n[mods]\n");
    for (int i = 0; i < gPortModCount; i++) fprintf(f, "%s = %d\n", gPortMods[i].name, gPortMods[i].enabled ? 1 : 0);
    return fclose(f) == 0;
}

// Save, change everything, load: the file must bring every value back.
int PortSelfTestSettings(void) {
    char path[MAX_PATH + 40];
    DWORD n = GetTempPathA(MAX_PATH, path);
    if (!n || n >= MAX_PATH) { PortLog("selftest settings: no temporary folder"); return 1; }
    snprintf(path + n, sizeof(path) - n, "monsterlab_selftest_%lu.ini", GetCurrentProcessId());
    int fails = 0;
    PortBinding keep[32];
    int count = gPortBindingCount < 32 ? gPortBindingCount : 32;
    memcpy(keep, gPortBindings, sizeof(PortBinding) * count);

    PortSettings want = {};
    want.width = 2560; want.height = 1440; want.wide = FALSE; want.stretchUi = TRUE; want.vsync = TRUE; want.fullscreen = TRUE;
    want.volume = 37; want.mute = TRUE; want.renderScale = 150; want.texFilter = PORT_FILTER_AF8; want.fpsCap = PORT_FPS_UNCAPPED; want.msaa = 4; want.remoteSpeaker = FALSE; want.lighting = PORT_LIGHTING_ORIGINAL; want.exposure = 120; want.shadows = PORT_SHADOWS_ORIGINAL; want.shadowDark = 45; want.giveModParts = FALSE; want.skipLauncher = TRUE; want.uiCentred = TRUE; want.noWide3D = TRUE; want.workerThreads = 3;
    want.noMinimap = TRUE; want.minimapSize = PORT_MINIMAP_SIZE_LARGE; want.minimapCorner = PORT_MINIMAP_BOTTOM_LEFT;
    strcpy(want.gamePath, "D:\\My games\\Monster Lab (disc).iso");
    want.dumpTextures = TRUE;
    strcpy(want.dumpDir, "D:\\My dumps");
    gPortBindings[0].key[0] = 'K'; gPortBindings[0].key[1] = 0; gPortBindings[0].mouse = 2; gPortBindings[0].pad = 0x20100;
    PortBinding changed = gPortBindings[0];
    if (!PortSettingsSave(path, &want)) { PortLog("selftest settings: cannot write %s", path); fails++; }
    memcpy(gPortBindings, keep, sizeof(PortBinding) * count);

    PortSettings got = {1920, 1080, TRUE, FALSE, FALSE, FALSE, 100, FALSE, "", 100, PORT_FILTER_GAME, 0, 0, TRUE, FALSE, FALSE, "", PORT_LIGHTING_IMPROVED, 100, PORT_SHADOWS_SOFT, 70};
    if (!fails && !PortSettingsLoad(path, &got)) { PortLog("selftest settings: cannot read %s", path); fails++; }
    if (!fails) {
        if (got.width != want.width || got.height != want.height || got.wide != want.wide || got.stretchUi != want.stretchUi ||
            got.vsync != want.vsync || got.fullscreen != want.fullscreen || got.volume != want.volume || got.mute != want.mute || got.renderScale != want.renderScale || got.texFilter != want.texFilter || got.fpsCap != want.fpsCap || got.msaa != want.msaa || got.remoteSpeaker != want.remoteSpeaker || strcmp(got.gamePath, want.gamePath) || got.dumpTextures != want.dumpTextures || strcmp(got.dumpDir, want.dumpDir) ||
            got.lighting != want.lighting || got.exposure != want.exposure || got.shadows != want.shadows || got.shadowDark != want.shadowDark || got.giveModParts != want.giveModParts || got.skipLauncher != want.skipLauncher || got.uiCentred != want.uiCentred || got.noWide3D != want.noWide3D || got.workerThreads != want.workerThreads ||
            got.noMinimap != want.noMinimap || got.minimapSize != want.minimapSize || got.minimapCorner != want.minimapCorner) {
            PortLog("selftest settings: read back %dx%d wide %d stretch %d vsync %d fullscreen %d volume %d mute %d",
                    got.width, got.height, got.wide, got.stretchUi, got.vsync, got.fullscreen, got.volume, got.mute);
            fails++;
        }
        const PortBinding* b = &gPortBindings[0];
        if (b->key[0] != changed.key[0] || b->key[1] != changed.key[1] || b->mouse != changed.mouse || b->pad != changed.pad) {
            PortLog("selftest settings: binding %s read back as %d, %d, %d, %X", b->name, b->key[0], b->key[1], b->mouse, b->pad);
            fails++;
        }
        for (int i = 1; i < count; i++)
            if (memcmp(&gPortBindings[i], &keep[i], sizeof(PortBinding))) { PortLog("selftest settings: binding %s changed", keep[i].name); fails++; }
    }
    // An ini from before the PC keys: its old default rows give way to the new ones, changed rows are kept.
    memcpy(gPortBindings, keep, sizeof(PortBinding) * count);
    FILE* old = fopen(path, "w");
    if (old) { fputs("[controls]\nA = 13, 32, 1, 1000\nB = 75, 0, 2, 2000\n", old); fclose(old); }
    PortSettings dummy = {};
    PortSettingsLoad(path, &dummy);
    if (memcmp(&gPortBindings[0], &keep[0], sizeof(PortBinding)) || gPortBindings[2].key[0] != 'K') {
        PortLog("selftest settings: an old ini's controls came out wrong (A key %d, B key %d)", gPortBindings[0].key[0], gPortBindings[2].key[0]);
        fails++;
    }
    memcpy(gPortBindings, keep, sizeof(PortBinding) * count);
    // A missing file changes nothing, and values out of range are brought into range.
    FILE* f = fopen(path, "w");
    if (f) { fputs("[display]\nwidth = 5\nheight = 99999\nrender_scale = 900\n[audio]\nvolume = 250\n", f); fclose(f); }
    PortSettings odd = {1920, 1080, TRUE, FALSE, FALSE, FALSE, 100, FALSE, "", 100, PORT_FILTER_GAME, 0, 0, TRUE};
    PortSettingsLoad(path, &odd);
    if (odd.width != 320 || odd.height != 8192 || odd.volume != 100 || odd.renderScale != 200) { PortLog("selftest settings: out-of-range values gave %dx%d volume %d", odd.width, odd.height, odd.volume); fails++; }
    DeleteFileA(path);
    if (PortSettingsLoad(path, &odd)) { PortLog("selftest settings: a missing file was reported as loaded"); fails++; }
    memcpy(gPortBindings, keep, sizeof(PortBinding) * count);
    if (!fails) PortLog("selftest settings: ok (monsterlab.ini save and load)");
    return fails;
}
#endif
