// PC port: hot reload of mods (docs/modding.md). While the game runs, a change anywhere in the mods folder (the mod
// tool saving, an editor saving a picture, a build script) is taken up half a second after the last write: the list
// of mods, the table patches, strings.json, the replaced textures, part models (.part) and part icons. Files under
// files/ are read again when the game next opens them.
#ifdef _WIN32
#include <windows.h>
#include <string>

#include "port/port.h"
#include "port/port_modigor.h"
#include "port/port_modpatch.h"
#include "port/port_modrooms.h"
#include "port/port_modmap.h"
#include "port/port_mods.h"
#include "port/port_overlay.h"

namespace {

HANDLE sWatch = INVALID_HANDLE_VALUE;
DWORD sTried, sChangedAt;
volatile LONG sAsked;
u64 sSeen;                    // Signature of the folder at the last reload: Windows also signals writes that change nothing

// Every file under `dir`: its path, size and time of writing, folded into one number.
void Sign(const std::string& dir, u64* h, int depth) {
    WIN32_FIND_DATAA fd;
    HANDLE f = FindFirstFileA((dir + "\\*").c_str(), &fd);
    if (f == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.cFileName[0] == '.') continue;
        const std::string path = dir + "\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) { if (depth < 8) Sign(path, h, depth + 1); continue; }
        const u64 v[2] = {(u64)fd.ftLastWriteTime.dwHighDateTime << 32 | fd.ftLastWriteTime.dwLowDateTime, fd.nFileSizeLow};
        for (char c : path) *h = (*h ^ (u8)c) * 0x100000001B3ull;
        for (size_t i = 0; i < sizeof(v); i++) *h = (*h ^ ((const u8*)v)[i]) * 0x100000001B3ull;
    } while (FindNextFileA(f, &fd));
    FindClose(f);
}

u64 Signature(void) {
    u64 h = 0xCBF29CE484222325ull;
    Sign(PortModsDir(), &h, 0);
    return h;
}

void Reload(void) {
    PortModsScan(FALSE);
    const int bytes = PortModPatchReloadLive();
    const int strings = PortModsReloadStrings();
    const int parts = PortModPartsReload();       // after the patches: a new part has its row by then
    const int icons = PortModIconsReload();
    PortModRoomsReload();
    PortModMapReload();
    PortIgorReload();                             // I.G.O.R.'s mod buttons: read again, put in again
    PortGfxReloadTextures();
    PortLog("mods: reloaded (%d bytes of the tables changed, %d strings, %d part models, %d icons)", bytes < 0 ? 0 : bytes, strings, parts, icons);
    PortNotice("Mods reloaded", "Tables, text, textures and part models were read again.", 180);
}

}  // namespace

void PortModReloadRequest(void) { InterlockedExchange(&sAsked, 1); }

void PortModReloadFrame(void) {
    if (gPortOptions.noMods) return;
    const DWORD now = GetTickCount();
    if (sWatch == INVALID_HANDLE_VALUE && (!sTried || now - sTried >= 2000)) {   // the folder may be made later
        sTried = now;
        sWatch = FindFirstChangeNotificationA(PortModsDir(), TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
                                              FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE);
        if (sWatch != INVALID_HANDLE_VALUE && !sSeen) sSeen = Signature();
    }
    if (sWatch != INVALID_HANDLE_VALUE && WaitForSingleObject(sWatch, 0) == WAIT_OBJECT_0) {
        sChangedAt = now ? now : 1;
        if (!FindNextChangeNotification(sWatch)) { FindCloseChangeNotification(sWatch); sWatch = INVALID_HANDLE_VALUE; }
    }
    const BOOL asked = InterlockedExchange(&sAsked, 0) != 0;
    if (asked || (sChangedAt && now - sChangedAt >= 500)) {
        sChangedAt = 0;
        const u64 is = Signature();
        if (!asked && is == sSeen) return;
        sSeen = is;
        Reload();
    }
}
#endif
