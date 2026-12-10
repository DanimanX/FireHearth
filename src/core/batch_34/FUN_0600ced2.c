/* ROM 0x0600CED2 */
// @func 0x0600CED2 DECOMPILED
#include "sh2.h"

/* Computes an angle via FUN_0600c34e(a0, a1, a2, a3) and quantizes it to a
 * direction byte from the 8-entry table at 0x06058160 according to mode:
 *   mode == 1 : 4 cardinal directions
 *   mode == 2 : 4 diagonal directions
 *   otherwise : 8 directions */
extern u16 FUN_0600c34e(s32 a0, s32 a1, s32 a2, s32 a3);

#define DIR_TABLE_06058160 ((const s8 *)0x06058160)

s32 FUN_0600ced2(s32 a0, s32 a1, s32 a2, s32 a3, s32 mode)
{
    u32 angle;
    s32 idx;

    angle = (u32)(u16)FUN_0600c34e(a0, a1, a2, a3);

    if (mode == 1) {
        idx = (s32)((angle + 0x2000) & 0x0000C000) >> 13;
        return (s32)DIR_TABLE_06058160[idx];
    }
    if (mode == 2) {
        idx = (s32)((angle & 0x0000C000) + 0x2000) >> 13;
        return (s32)DIR_TABLE_06058160[idx];
    }

    idx = (s32)((angle + 0x1000) & 0x0000E000) >> 13;
    return (s32)DIR_TABLE_06058160[idx];
}
