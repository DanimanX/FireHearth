/* ROM 0x060B540C */
// @func 0x060B540C DECOMPILED
#include "sh2.h"

extern u32 FUN_060ba2ee(u32 i, u32 arg);
extern u32 FUN_060ba302(u32 i, u32 arg);

/* Scans the list descriptor at p and returns the 1-based index of the first
 * entry that reports success.
 *
 *   r13 = p, r14 = index (0), r12 = 1 (a constant flag), r10/r11 = the two
 *   callbacks (0x060BA302 in r10, 0x060BA2EE in r11).
 *   Loop 0x060B5424..0x060B5450, entered from the `bra` at 0x060B5420 which
 *   jumps to the test at 0x060B544C:
 *     if (p[0] == 0) r = FUN_060ba2ee(index, p[2]) else r =
 *     FUN_060ba302(index, p[2]); in both cases r4 = index and
 *     r5 = *(u32 *)(p + 8), the second assignment happening in the `jsr`
 *     delay slot.
 *     `and r12,r4` with r12 = 1 then `tst`, and a second `tst r12,r12` that
 *     can never be zero: the loop stops (0x060B5446) when bit 0 of the result
 *     is set, otherwise index += 1 (0x060B544A) and the test `cmp/ge r2,r14`
 *     against p[1] repeats while index < p[1] (signed).
 *   On exit, 0x060B5452: if (index > p[1]) return 0 (the `bra` + `mov #0,r0`
 *   pair) else return index + 1 (`mov r14,r0` / `add #1,r0`).  The loop only
 *   leaves with index <= p[1], so the zero branch is unreachable but kept. */
s32 FUN_060b540c(u32 *p)
{
    s32 index;
    u32 r;

    for (index = 0; index < (s32)p[1]; index++) {
        if (p[0] == 0u)
            r = FUN_060ba2ee((u32)index, p[2]);     /* jsr @r11 */
        else
            r = FUN_060ba302((u32)index, p[2]);     /* jsr @r10 */

        if ((r & 1u) != 0u && 1u != 0u)             /* and r12,r4 / tst r12 */
            break;
    }

    if (index > (s32)p[1])                          /* cmp/gt r2,r14 */
        return 0;                                   /* mov #0,r0     */
    return index + 1;                               /* mov r14,r0 / add #1 */
}
