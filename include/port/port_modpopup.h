// PC port: messages of mods shown in the game's own popup boxes (port_modpopup.cpp, docs/modding.md "Popups").
//   kPopupConversation: the character speech box (ShowConversationPopup); it waits for A and pauses the walking
//                       characters, as the game's scripts do.
//   kPopupEvent:        the event box (ShowEventPopup); it goes away by itself.
//   kPopupOverlay:      the port's own box at the top of the picture (PortNotice), also the fallback when the
//                       game's boxes cannot be used (no free text number for the line).
// A page is queued with its text number (strings.json may add numbers of its own) or with a line of text, which
// is put into a spare entry of the text table. The queue is shown from the game's own update (ConversationUpdate), one page
// at a time: the next waits until the box of the last one is closed.
#ifndef PORT_MODPOPUP_H
#define PORT_MODPOPUP_H

#include "types.h"

enum { kPopupOverlay = 0, kPopupConversation = 1, kPopupEvent = 2 };

#define PORT_POPUP_NO_ID 0xFFFFFFFFu

// `textId` a number of the text table, or PORT_POPUP_NO_ID: then `text` is the line. `title` is for the overlay only.
void PortModPopup(int kind, u32 textId, const char* text, const char* title);
// A name from rooms.json ("conversation", "event", "overlay"); -1: not a name.
int  PortModPopupKind(const char* name);
// The text of table entry `id` ("" when none).
const char* PortModTextOf(u32 id);

extern "C" void PortModPopupTick(void);   // every frame of the game's update
extern "C" int  PortModPopupBusy(void);   // a mod's page is on the screen or waiting: a click is not for a hotspot
int  PortSelfTestModPopup(void);

#endif
