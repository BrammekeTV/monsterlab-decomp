#ifndef GAME_CLIP_RING_H
#define GAME_CLIP_RING_H

#include "types.h"

// The ring of clips (the class with its vtable at +0xD4, gExWorldCurvedTrackVtable: the Hyper-Chopper's track and others).
// Slot +0x20 returns the distance travelled, slot +0x24 (DistanceTrackRing_GetPosition) the point at a distance. The original calls
// them back to back and leaves the distance in f1, so it has to be passed on by hand here.
static inline void ClipRingPoint(f32* out, u8* ring) {
    f32 t = (*(f32 (**)(u8*))(*(u8**)(ring + 0xD4) + 0x20))(ring);
    (*(void (**)(f32*, u8*, f32))(*(u8**)(ring + 0xD4) + 0x24))(out, ring, t);
}

#endif
