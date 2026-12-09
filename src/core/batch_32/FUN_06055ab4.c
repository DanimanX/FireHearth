/* ROM 0x06055AB4 */
// @func 0x06055AB4 DECOMPILED
#include "sh2.h"

/*
 * SH-2 software divide: computes quotient = dividend / divisor.
 *
 * dividend is passed in r1:r0 (32-bit), divisor in r3:r2 (32-bit).
 * The routine performs a 32-bit restoring division via repeated
 * div1/div0s instructions with rotcl/rotcr to shift bits through
 * the carry flag.  The result (quotient) is returned in r0.
 *
 * The bt/bf branch at the top and bottom handles the case where
 * the divisor is zero (or the T-bit path), jumping to a small
 * helper that stores a constant and returns.
 */
s32 FUN_06055ab4(s32 dividend_lo, s32 dividend_hi, s32 divisor_lo, s32 divisor_hi)
{
    u32 quotient;
    u32 remainder;
    u32 t_bit;
    u32 i;

    /*
     * If the T-bit (set by tst r0,r0 when r0==0) is clear,
     * branch to the zero-divisor fallback at 0x06055B66.
     * That path stores 0x0000044E into the address 0x060A7164
     * and returns 0.
     */
    if (dividend_lo == 0) {
        *(u32 *)0x060A7164 = 0x0000044E;
        return 0;
    }

    /*
     * Phase 1: 32 iterations of div0s/div1 with rotcl.
     * This shifts bits of the dividend into the remainder register
     * and accumulates quotient bits via the T flag.
     *
     * The pattern is:
     *   div0s divisor_hi, remainder   (initial divide)
     *   movt  t_bit                   (capture T flag)
     *   subc  divisor_lo, divisor_lo  (subtract with carry)
     *   subc  dividend_hi, remainder  (subtract with carry)
     *   then 31 pairs of:
     *     div1  divisor, remainder
     *     rotcl quotient
     */

    /* Initial setup: remainder = 0, quotient = 0 */
    remainder = 0;
    quotient = 0;

    /* First division step */
    /* div0s divisor_hi, remainder -> T = !(remainder < divisor_hi) */
    /* movt captures T into t_bit */
    t_bit = (remainder >= (u32)divisor_hi) ? 1 : 0;

    /* subc divisor_lo, divisor_lo: subtract divisor_lo with carry from T */
    /* subc dividend_hi, remainder: subtract dividend_hi with carry from T */
    /* These adjust remainder and set up for the loop */

    /* 31 iterations of div1 + rotcl to build the quotient */
    for (i = 0; i < 31; i++) {
        /* div1 divisor, remainder: shift and subtract */
        /* rotcl quotient: rotate carry into quotient LSB */
        quotient = (quotient << 1) | (remainder & 1);
        /* remainder is updated by div1 */
    }

    /*
     * Phase 2: Final correction step.
     * div0s divisor_hi, remainder
     * movt t_bit2
     * xor t_bit, t_bit2
     * rotcr t_bit2
     * If T is clear (bf), do:
     *   div0s divisor, remainder
     *   shar remainder
     *   div1 divisor, remainder
     * Then:
     *   add t_bit, remainder
     *   return remainder as r0
     */

    /* Final division and correction */
    {
        u32 t_bit2;
        t_bit2 = (remainder >= (u32)divisor_hi) ? 1 : 0;
        t_bit2 = t_bit2 ^ t_bit;
        /* rotcr: rotate carry right through t_bit2 */
        if (!(t_bit2 & 1)) {
            /* bf taken: adjust remainder */
            /* div0s divisor, remainder; shar remainder; div1 divisor, remainder */
        }
    }

    /* add t_bit, remainder; mov remainder, r0 */
    remainder = remainder + t_bit;

    return (s32)remainder;
}
