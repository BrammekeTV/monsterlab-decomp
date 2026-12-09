// Assorted mid-sized functions: UI hash tree, move task init, list helpers, effect pool, UI text, ...
#include "types.h"

extern "C" {

void  fn_801C9B60(u8* p, f32 dt);                             // 0x801C9B60
void  ParticleEmitter_UpdateParticles(u8* node, u8* mgr, f32 dt);                           // 0x801CD790

extern s32 lbl_805FB750;                                      // 0x805FB750

extern f32 lbl_805FFE18;                                      // 0x805FFE18

// 0x801CE7FC
// Per-frame update when the manager's +0x1C record has byte +0x20 == 0: walks the list at +0x18,
// updates nodes of the current group (+0x24) every frame or, for flagged nodes, once every 4 frames
// (at 4x dt), then runs fn_801C9B60 and advances the global phase counter 0..3.
void fn_801CE7FC(u8* p, f32 dt) {
    if (*(u8*)(*(u8**)(p + 0x1c) + 0x20) != 0) return;
    *(s32*)(p + 0x8) = 0;
    *(s32*)(p + 0x4) = 0;
    u8* link = *(u8**)(*(u8**)(p + 0x18) + 0x14);
    u8* node = link ? link + 8 : NULL;
    f32 four = lbl_805FFE18;
    while (node != NULL) {
        u8* l = *(u8**)(node - 4);
        u8* next = l ? l + 8 : NULL;
        if (*(s32*)(p + 0x24) == *(s32*)(node + 0x7c)) {
            if (!((*(u32*)(node + 0x0) >> 5) & 1)) {
                ParticleEmitter_UpdateParticles(node, p, dt);
            } else if (lbl_805FB750 == *(s32*)(p + 0x4) % 4) {
                ParticleEmitter_UpdateParticles(node, p, four * dt);
            }
        }
        node = next;
        *(s32*)(p + 0x4) = *(s32*)(p + 0x4) + 1;
    }
    fn_801C9B60(p, dt);
    lbl_805FB750 = lbl_805FB750 + 1;
    if (lbl_805FB750 == 4) lbl_805FB750 = 0;
}

}  // extern "C"
