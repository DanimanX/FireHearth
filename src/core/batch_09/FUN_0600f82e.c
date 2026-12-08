/* ROM 0x0600F82E */
// @func 0x0600F82E DECOMPILED
#include "sh2.h"

/* Integrates velocity into position for a 2D object: the two accumulated
 * velocities at +0x14/+0x18 take their per-frame deltas from +0x20/+0x24 and
 * the result is added into +0x08/+0x0C.  All fields are 32-bit signed. */
void FUN_0600f82e(u8 *p)
{
    *(s32 *)(p + 0x14) += *(s32 *)(p + 0x20);
    *(s32 *)(p + 0x18) += *(s32 *)(p + 0x24);
    *(s32 *)(p + 0x08) += *(s32 *)(p + 0x14);
    *(s32 *)(p + 0x0C) += *(s32 *)(p + 0x18);
}
