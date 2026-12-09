// Missing functions batch 11: junction/score-trigger/move-task script callbacks, zone slot
// acquisition, alert popup, UI child lookup, render-queue wait, small helpers.
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "types.h"
#include "game/part.h"

// The header declares the script callbacks with C linkage so the definitions below match.
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

}

extern "C" {

// 0x8019BF64
// Search of the widget tree (first child +0x120, next sibling +0x124) for the widget whose id
// (+0) equals hash: checks the direct children first, then recurses into each child.
u8* fn_8019BF64(u8* widget, u32 hash) {
    u8* first = *(u8**)(widget + 0x120);
    if (first == NULL) return NULL;
    for (u8* c = first; c != NULL; c = *(u8**)(c + 0x124)) {
        if (hash == *(u32*)c) return c;
    }
    for (u8* c = first; c != NULL; c = *(u8**)(c + 0x124)) {
        u8* r = fn_8019BF64(c, hash);
        if (r != NULL) return r;
    }
    return NULL;
}

}  // extern "C"
