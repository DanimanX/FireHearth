/* ROM 0x060B1C96 */
// @func 0x060B1C96 DECOMPILED
#include "sh2.h"

#define TBL_060B1CBC 0x060B1CBCu   /* pairs of 16-bit words, 4 bytes/entry */

/* Fixed-point scaling table. The argument is split in halves (`swap.w` +
 * `extu.w`): the high half selects an entry, the low half is the fraction.
 * Entry i = { mul at +0, off at +2 }; the result is
 *     off + ((mul * (arg & 0xFFFF)) >> 16)
 * with the multiply done as an unsigned 16x16 (mul.w/mulu.w) and the high
 * half of the product taken. macl is saved and restored around the work. */
u32 FUN_060b1c96(u32 v)
{
    u32 i = (v >> 16) & 0xFFFFu;
    u32 mul = *(volatile u16 *)(TBL_060B1CBC + i * 4);
    u32 off = *(volatile u16 *)(TBL_060B1CBC + 2 + i * 4);

    return off + ((mul * (v & 0xFFFFu)) >> 16);
}
