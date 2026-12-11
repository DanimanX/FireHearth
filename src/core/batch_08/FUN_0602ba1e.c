/* ROM 0x0602BA1E */
// @func 0x0602BA1E DECOMPILED
#include "sh2.h"

extern u32 FUN_0602ba5c(s16 x, s16 y, s16 layer);

/* Converts two 16.16 fixed-point coordinates to rounded signed 16-bit
 * coordinates and tail-jumps (bra, with sp restored in the delay slot)
 * to FUN_0602ba5c. */
u32 FUN_0602ba1e(s32 x, s32 y, s16 layer)
{
    return FUN_0602ba5c((s16)((x + 0x8000) >> 16), (s16)((y + 0x8000) >> 16), layer);
}
