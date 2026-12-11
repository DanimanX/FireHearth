/* ROM 0x0605591C */
// @func 0x0605591C DECOMPILED
#include "sh2.h"

/* Bare shift helper.  Its inputs are not in r4-r7 but in r1 (the shift counts)
 * and r2 (a byte pointer): `swap.b r1,r0` + `extu.b r0,r0` leaves bits 15..8
 * of r1 as the left-shift count, `extu.b r1,r1` keeps bits 7..0 as the count
 * that is subtracted from 8 for the right shift, and `mov.b @r2,r2` loads the
 * operand.  Both counts are applied by the two `dt` loops at 0x0605592C and
 * 0x06055940, each of which does exactly one `shll` / `shlr` per count
 * (the shift sits in the `bt.s`/`bf.s` delay slot, so it also runs on the
 * iteration that leaves the loop).  `extu.b r2,r0` truncates the result to
 * eight bits.  r1 and r2 are restored from the stack before the return. */
u32 FUN_0605591c(u32 ctl, u8 *p)
{
    u32 x;
    u32 left;
    u32 right;

    x = (u32)*(s8 *)p;
    left = (ctl >> 8) & 0xFF;
    right = 8 - (ctl & 0xFF);

    if (left != 0) {
        do {
            x <<= 1;
        } while (--left != 0);
    }
    if (right != 0) {
        x &= 0xFF;
        do {
            x >>= 1;
        } while (--right != 0);
    }

    return x & 0xFF;
}
