// Draft fixes (miss665): UI element update, collision shape overlap tests, hit-plane sweeps, error text lookup.
#include <math.h>

#include "types.h"

extern "C" {

extern u8 gNetErrorText[];   // 0x80386ED0 (error text block)
extern const char gStrSoErrorFallback[];  // 0x805F9920 ("?" fallback text)
extern const char lbl_805F9928[];  // 0x805F9928
extern const char lbl_805F9930[];  // 0x805F9930
}

extern "C" {

// 0x8020716C
// Maps an error code (0 and negative values) to its message text; unknown codes give "?".
const char* SoErrorName(s32 code) {
    switch (code) {
    case (-0x7FFFFFFF - 1): return (const char*)(gNetErrorText + 0xc);
    case -0x79: return (const char*)(gNetErrorText + 0x498);
    case -0x70: return (const char*)(gNetErrorText + 0x484);
    case -0x6F: return (const char*)(gNetErrorText + 0x46c);
    case -0x6D: return (const char*)(gNetErrorText + 0x460);
    case -0x6C: return (const char*)(gNetErrorText + 0x454);
    case -0x6B: return (const char*)(gNetErrorText + 0x448);
    case -0x66: return (const char*)(gNetErrorText + 0x438);
    case -0x65: return (const char*)(gNetErrorText + 0x420);
    case -0x64: return (const char*)(gNetErrorText + 0x40c);
    case -0x4E: return (const char*)(gNetErrorText + 0x400);
    case -0x4D: return (const char*)(gNetErrorText + 0x3f4);
    case -0x4C: return (const char*)(gNetErrorText + 0x3e4);
    case -0x4B: return (const char*)(gNetErrorText + 0x3d8);
    case -0x4A: return (const char*)(gNetErrorText + 0x3cc);
    case -0x49: return (const char*)(gNetErrorText + 0x3c0);
    case -0x48: return (const char*)(gNetErrorText + 0x3b4);
    case -0x47: return (const char*)(gNetErrorText + 0x3a8);
    case -0x46: return (const char*)(gNetErrorText + 0x39c);
    case -0x45: return (const char*)(gNetErrorText + 0x38c);
    case -0x44: return (const char*)(gNetErrorText + 0x378);
    case -0x43: return (const char*)(gNetErrorText + 0x36c);
    case -0x42: return (const char*)(gNetErrorText + 0x360);
    case -0x41: return (const char*)(gNetErrorText + 0x354);
    case -0x40: return (const char*)(gNetErrorText + 0x344);
    case -0x3F: return (const char*)(gNetErrorText + 0x334);
    case -0x3E: return (const char*)(gNetErrorText + 0x328);
    case -0x3D: return (const char*)(gNetErrorText + 0x31c);
    case -0x3C: return (const char*)(gNetErrorText + 0x310);
    case -0x3B: return (const char*)(gNetErrorText + 0x304);
    case -0x3A: return (const char*)(gNetErrorText + 0x2f4);
    case -0x39: return (const char*)(gNetErrorText + 0x2e8);
    case -0x38: return (const char*)(gNetErrorText + 0x2dc);
    case -0x37: return (const char*)(gNetErrorText + 0x2d0);
    case -0x36: return (const char*)(gNetErrorText + 0x2c4);
    case -0x35: return (const char*)(gNetErrorText + 0x2b8);
    case -0x34: return (const char*)(gNetErrorText + 0x2ac);
    case -0x33: return (const char*)(gNetErrorText + 0x29c);
    case -0x32: return (const char*)(gNetErrorText + 0x290);
    case -0x31: return (const char*)(gNetErrorText + 0x284);
    case -0x30: return (const char*)(gNetErrorText + 0x278);
    case -0x2F: return (const char*)(gNetErrorText + 0x26c);
    case -0x2E: return (const char*)(gNetErrorText + 0x260);
    case -0x2D: return (const char*)(gNetErrorText + 0x254);
    case -0x2C: return (const char*)(gNetErrorText + 0x248);
    case -0x2B: return (const char*)(gNetErrorText + 0x23c);
    case -0x2A: return (const char*)(gNetErrorText + 0x230);
    case -0x29: return (const char*)(gNetErrorText + 0x224);
    case -0x28: return (const char*)(gNetErrorText + 0x214);
    case -0x27: return (const char*)(gNetErrorText + 0x204);
    case -0x26: return (const char*)(gNetErrorText + 0x1f8);
    case -0x25: return (const char*)(gNetErrorText + 0x1e8);
    case -0x24: return (const char*)(gNetErrorText + 0x1d8);
    case -0x23: return (const char*)(gNetErrorText + 0x1cc);
    case -0x22: return (const char*)(gNetErrorText + 0x1c0);
    case -0x21: return (const char*)(gNetErrorText + 0x1b4);
    case -0x20: return (const char*)(gNetErrorText + 0x1a8);
    case -0x1F: return (const char*)(gNetErrorText + 0x19c);
    case -0x1E: return (const char*)(gNetErrorText + 0x190);
    case -0x1D: return lbl_805F9930;
    case -0x1C: return (const char*)(gNetErrorText + 0x184);
    case -0x1B: return (const char*)(gNetErrorText + 0x178);
    case -0x1A: return (const char*)(gNetErrorText + 0x168);
    case -0x19: return (const char*)(gNetErrorText + 0x15c);
    case -0x18: return (const char*)(gNetErrorText + 0x150);
    case -0x17: return (const char*)(gNetErrorText + 0x140);
    case -0x16: return (const char*)(gNetErrorText + 0x134);
    case -0x15: return (const char*)(gNetErrorText + 0x128);
    case -0x14: return (const char*)(gNetErrorText + 0x11c);
    case -0x13: return (const char*)(gNetErrorText + 0x110);
    case -0x12: return lbl_805F9928;
    case -0x11: return (const char*)(gNetErrorText + 0x100);
    case -0x10: return (const char*)(gNetErrorText + 0xf0);
    case -0xF: return (const char*)(gNetErrorText + 0xe0);
    case -0xE: return (const char*)(gNetErrorText + 0xd0);
    case -0xD: return (const char*)(gNetErrorText + 0xc0);
    case -0xC: return (const char*)(gNetErrorText + 0xb4);
    case -0xB: return (const char*)(gNetErrorText + 0xa4);
    case -0xA: return (const char*)(gNetErrorText + 0x98);
    case -0x9: return (const char*)(gNetErrorText + 0x8c);
    case -0x8: return (const char*)(gNetErrorText + 0x80);
    case -0x7: return (const char*)(gNetErrorText + 0x74);
    case -0x6: return (const char*)(gNetErrorText + 0x68);
    case -0x5: return (const char*)(gNetErrorText + 0x58);
    case -0x4: return (const char*)(gNetErrorText + 0x40);
    case -0x3: return (const char*)(gNetErrorText + 0x30);
    case -0x2: return (const char*)(gNetErrorText + 0x24);
    case -0x1: return (const char*)(gNetErrorText + 0x18);
    case 0: return (const char*)(gNetErrorText + 0x0);
    default: return gStrSoErrorFallback;
    }
}

}  // extern "C"
