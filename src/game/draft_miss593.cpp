// Small thunks and globals: fader colour reset, pointer table lookup, global-object registration,
// vtable and SDK tail calls. Verified against the asm (sh tools/dump.sh).
#include <string.h>
#include "types.h"
#include "game/node_ref.h"

extern "C" {

}

extern "C" {

// 0x80221280
// SDK wrapper: tail call to strncpy.
char* StrNCopy(char* dst, const char* src, size_t n) {
    return strncpy(dst, src, n);
}

}  // extern "C"
