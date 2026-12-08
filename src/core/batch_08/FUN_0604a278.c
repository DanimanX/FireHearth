/* ROM 0x0604A278 */
// @func 0x0604A278 DECOMPILED
#include "sh2.h"

/* Advances a 16-bit frame counter at p+0xEE, then adds the table entry for the
 * *previous* count, masked to 5 bits, to the accumulator at p+0x24. The offset
 * is the 16-bit literal 0x00EE pulled from the pool (`mov.w 0x604a298,r0`);
 * the `exts.w` in front of `and #31` is redundant under that mask. The
 * accumulator store sits in the `rts` delay slot, so the value left in r0
 * ((index & 31) << 2) is not a result - the routine is void. */
void FUN_0604a278(u32 p)
{
    u16 n = *(volatile u16 *)(p + 0xEE);

    *(volatile u16 *)(p + 0xEE) = n + 1;
    *(volatile u32 *)(p + 0x24) += *(volatile u32 *)(0x0607EC7C + ((n & 31) << 2));
}
