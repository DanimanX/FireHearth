/* ROM 0x060BB378 */
// @func 0x060BB378 DECOMPILED
#include "sh2.h"

/* Adds the 32-bit field at +8 of the second object into the same field of the
 * first, then clears the 32-bit field at +0x10 of the second. The clear is
 * `mov.l r3,@(16,r5)` with r3 = 0 and it sits in the delay slot of `rts`, so it
 * always runs. Both registers are read before being written, so both are
 * pointer arguments. */
void FUN_060bb378(u32 *dst, u32 *src)
{
    dst[2] += src[2];
    src[4] = 0;
}
