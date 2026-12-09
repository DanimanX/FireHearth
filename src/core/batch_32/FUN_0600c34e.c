/* ROM 0x0600C34E */
// @func 0x0600C34E DECOMPILED
#include "sh2.h"

#define BIOS_BASE (*(u32 *)0x0600C418)
#define FUN_06055958_addr (*(u32 *)0x0600C41C)
#define G_060C40E (*(u16 *)0x0600C40E)

extern s32 FUN_06055958(s32 a, s32 b);

s32 FUN_0600c34e(s32 x, s32 y)
{
    s32 delta_x = x - 0x8000;
    s32 delta_y = y - 0x8000;
    s32 hi_x, hi_y, lo_x, lo_y;
    s32 result;

    hi_x = (delta_x >> 16) & 0xFFFF;
    hi_y = (delta_y >> 16) & 0xFFFF;

    if (hi_y == 0) {
        lo_x = delta_x & 0xFFFF;
        if (lo_x == 0) {
            return 0;
        }
    }

    if (hi_y >= 0) {
        lo_y = hi_y;
    } else {
        lo_y = -hi_y;
        hi_y = -hi_y;
    }

    if (hi_x >= 0) {
        lo_x = hi_x;
    } else {
        lo_x = -hi_x;
        hi_x = -hi_x;
    }

    if (lo_x > lo_y) {
        result = FUN_06055958(lo_x, hi_x);
        result = (s16)(G_060C40E - result);
    } else {
        result = FUN_06055958(lo_y, hi_y);
    }

    if (hi_y < 0) {
        result = -result;
    }

    if (hi_x >= 0) {
        result = BIOS_BASE - result;
    }

    return result;
}
