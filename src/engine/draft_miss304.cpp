// Drafts miss304: lightning path displacement, hook argument resolver, settings pool setup,
// particle/line draw passes and a camera-list pass.
#include <stdint.h>

#include "types.h"
#include "revolution.h"

extern "C" {

void  fn_800446BC(void* cam, s32 v);                         // 0x800446BC
void  Rend_SetTex0Wrap(u32 a, u32 b);                             // 0x8010AB0C

u32   NodeList_GetFirst(u8* list);                                 // 0x801CB96C (leaf)
u32   NodeList_GetNext(u8* list, u8* e);                          // 0x801CBCDC (leaf)

void  LineStrip_DrawTextured(u8* e);                                    // 0x801E2BB4
u32   fn_801E29C8(u8* p);                                    // 0x801E29C8
void  LineStrip_DrawPlain(u8* e);                                    // 0x801E32E4

extern u8  gCamera[];     // 0x8047C640

}

extern "C" {

// 0x801E28E0
// Runs one update pass over the entries of the list at +4, bracketed by Rend_SetTex0Wrap(0,0) and
// Rend_SetTex0Wrap(1,1). If bit 1 of the owner's flags is set the entries are processed with
// LineStrip_DrawPlain after the camera reset, otherwise with LineStrip_DrawTextured before it.
void LineStrips_Draw(u8* arg0) {
    if (*(u8**)(arg0 + 0x4) != NULL) {
        Rend_SetTex0Wrap(0, 0);
        if (fn_801E29C8(arg0) != 0) {
            fn_800446BC(gCamera, 0);
            u8* e = (u8*)(uintptr_t)NodeList_GetFirst(*(u8**)(arg0 + 0x4));
            while (e != NULL) {
                LineStrip_DrawPlain(e);
                e = (u8*)(uintptr_t)NodeList_GetNext(*(u8**)(arg0 + 0x4), e);
            }
        } else {
            u8* e = (u8*)(uintptr_t)NodeList_GetFirst(*(u8**)(arg0 + 0x4));
            while (e != NULL) {
                LineStrip_DrawTextured(e);
                e = (u8*)(uintptr_t)NodeList_GetNext(*(u8**)(arg0 + 0x4), e);
            }
            fn_800446BC(gCamera, 0);
        }
        Rend_SetTex0Wrap(1, 1);
    }
}

}  // extern "C"
