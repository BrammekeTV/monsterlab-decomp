// PC port: mod messages in the game's own popup boxes (include/port/port_modpopup.h).
#ifdef _WIN32
#include <windows.h>
#include <stdio.h>
#include <string.h>

#include "port/port.h"
#include "port/port_modpopup.h"
#include "port/port_modrooms.h"
#include "port/port_mods.h"
#include "port/port_overlay.h"

struct StringTable;
extern "C++" StringTable* gStringTable;                    // 0x805FB910: strings at +0, count at +0xC
extern "C" {
void ShowConversationPopup(u32 character, s32 textId);     // 0x80051834, script 0x73
u32   IsConversationPopupVisible(void);                     // 0x8005191C
void ShowEventPopup(s32 unusedR3, u32 textId);             // 0x800517F0, script 0x65
BOOL IsEventPopupVisible(void);                            // 0x80051924
ScriptValue UIText_GetString(u32 element);                 // 0x80191044: 0 when the screen has no such element
extern u8* gConversationBoxText;                                   // the conversation box's text widget, NULL once it is gone
}

namespace {
const int kMaxPages = 16;
const u32 kEventText = 0x1B191FC3;   // the event box's text element
const int kStartDelay = 6;      // frames between pages: the box before has played its way out
}

PORT_SAVED_BEGIN
static struct PopupQueue {
    int  count;
    int  kind[kMaxPages];
    u32  id[kMaxPages];
    char title[kMaxPages][64];
    int  shown;                 // kind of the page on the screen, 0: none
    int  wait;                  // frames left before the next page
} sQ;
PORT_SAVED_END

int PortModPopupKind(const char* name) {
    if (!strcmp(name, "conversation")) return kPopupConversation;
    if (!strcmp(name, "event")) return kPopupEvent;
    if (!strcmp(name, "overlay")) return kPopupOverlay;
    return -1;
}

const char* PortModTextOf(u32 id) {
    u8* t = (u8*)gStringTable;
    if (!t) return "";
    const char** s = *(const char***)t;
    if (!s || id >= *(u32*)(t + 0xC) || !s[id]) return "";
    return s[id];
}

void PortModPopup(int kind, u32 textId, const char* text, const char* title) {
    if (kind != kPopupConversation && kind != kPopupEvent) kind = kPopupOverlay;
    if (textId != PORT_POPUP_NO_ID && !PortModsEnsureText(textId)) {      // a number the table has (a mod's own, maybe added now)
        PortLog("popup: text %u does not exist", textId);
        if (!text || !*text) return;
        textId = PORT_POPUP_NO_ID;
    }
    if (textId == PORT_POPUP_NO_ID && kind != kPopupOverlay) {
        textId = PortModTextBorrow(text);                  // a line of text: in a spare entry of the table
        if (textId == PORT_POPUP_NO_ID) kind = kPopupOverlay;
    }
    if (kind == kPopupOverlay) {                           // the port's own box, at once
        PortNotice(title && *title ? title : "", textId == PORT_POPUP_NO_ID ? text : PortModTextOf(textId), 420);
        return;
    }
    if (sQ.count >= kMaxPages) { PortLog("popup: too many pages waiting, one dropped"); return; }
    const int i = sQ.count++;
    sQ.kind[i] = kind;
    sQ.id[i] = textId;
    snprintf(sQ.title[i], sizeof(sQ.title[i]), "%s", title ? title : "");
}

extern "C" int PortModPopupBusy(void) {
    return sQ.count > 0 || sQ.shown;
}

extern "C" void PortModPopupTick(void) {
    if (gPortOptions.noMods) { sQ.count = 0; sQ.shown = 0; return; }
    if (sQ.shown) {                                         // wait for the box of the last page
        const BOOL open = sQ.shown == kPopupConversation ? (IsConversationPopupVisible() != 0 || gConversationBoxText != NULL)
                                                        : IsEventPopupVisible() != 0;
        if (open) return;
        sQ.shown = 0;
        sQ.wait = kStartDelay;
    }
    if (!sQ.count) return;
    if (IsConversationPopupVisible() || gConversationBoxText != NULL || IsEventPopupVisible()) return;   // the game's own is up
    if (sQ.wait > 0) { sQ.wait--; return; }
    int kind = sQ.kind[0];
    const u32 id = sQ.id[0];
    if (kind == kPopupEvent && !UIText_GetString(kEventText)) {      // the event box belongs to the village and battle screens
        PortNotice(sQ.title[0], PortModTextOf(id), 420);              // not this one (the castle): the port's own box
        kind = kPopupOverlay;
    }
    if (kind != kPopupOverlay)
    PortLog("popup: %s box, text %u: \"%.60s\"", kind == kPopupConversation ? "conversation" : "event", id, PortModTextOf(id));
    if (kind == kPopupConversation) ShowConversationPopup(0, (s32)id);
    else if (kind == kPopupEvent) ShowEventPopup(0, id);
    sQ.shown = kind == kPopupOverlay ? 0 : kind;
    sQ.count--;
    for (int i = 0; i < sQ.count; i++) {
        sQ.kind[i] = sQ.kind[i + 1];
        sQ.id[i] = sQ.id[i + 1];
        memcpy(sQ.title[i], sQ.title[i + 1], sizeof(sQ.title[i]));
    }
}

int PortSelfTestModPopup(void) {
    bool ok = PortModPopupKind("conversation") == kPopupConversation && PortModPopupKind("event") == kPopupEvent &&
              PortModPopupKind("overlay") == kPopupOverlay && PortModPopupKind("box") == -1;
    if (ok) PortLog("selftest modpopup: ok");
    else PortLog("selftest modpopup: failed");
    return ok ? 0 : 1;
}
#endif
