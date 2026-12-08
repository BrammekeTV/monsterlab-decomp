// Drafts miss284: global-settings table lookups (zone/bank counts) and the hook script interpreter.
#include <string.h>

#include "types.h"

extern "C++" u8* gGlobalSettings;     // 0x805FB7A4 (pointer to the settings block)

extern "C" {

}

extern "C" {

// 0x801D329C
// Maps a global item id onto its 1-based index inside its group. The settings block holds 13
// group sizes (0x34..0x64) and 13 id-range lengths (0x68..0x98). 0x1FF gives -1, 0 gives 0.
s32 Settings_ItemIndexInGroup(s32 id) {
    if (id == 0x1FF) {
        return -1;
    }
    if (id == 0) {
        return 0;
    }
    u8* s = gGlobalSettings;
    s32 idBase = 0;     // sum of the id-range lengths of the earlier groups
    s32 sizeBase = 0;   // sum of the sizes of the earlier groups
    for (s32 i = 0; i < 13; i++) {
        s32 size = *(s32*)(s + 0x34 + i * 4);
        s32 idEnd = idBase + *(s32*)(s + 0x68 + i * 4);
        if (size > 0 && id <= idEnd) {
            return sizeBase + (id - (idBase + 1)) % size + 1;
        }
        idBase = idEnd;
        sizeBase += size;
    }
    return 0;
}

}  // extern "C"
