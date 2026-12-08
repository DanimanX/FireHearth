/* ROM 0x06056060 */
// @func 0x06056060 DECOMPILED
#include "sh2.h"

/* Converts a 32-bit integer to the two halves of an IEEE-754 double.
 *
 * ARGUMENT CONVENTION: this is a runtime helper, not a C function. The value
 * arrives in r0 (not r4) and the destination pointer is the word the caller
 * pushed on the stack - it is read at sp+12 after the three register saves
 * (`mov.l @(12,r15),r1`, i.e. the caller's sp+0) and the callee even pops it
 * itself with `add #4,r15` in the rts delay slot. Neither half can be
 * expressed in C, so the value and the pointer are ordinary parameters here;
 * the arithmetic below is exactly what the listing computes.
 *
 *   if (value == 0) { hi = 0; lo = 0; }        (`bt` to `mov #0,r2` /
 *                                                `mov #0,r0`)
 *   else {
 *       sign = 0; if ((s32)value < 0) { sign = 1; value = -value; }
 *                                              (`cmp/pz` / `mov #1,r3` /
 *                                               `neg r0,r0`)
 *       bias = 0x0000041F;                     (pool longword at 0x060560B0)
 *       do { t = value >> 31;                  (`shll r0` sets T from the
 *            value <<= 1;                       shifted-out bit, `bf/s` loops
 *            bias--;                            while it was 0; `add #-1,r1`
 *       } while (t == 0);                       is in the branch delay slot)
 *       lo = value << 20;                      (`shll16`+`shll2`+`shll2`)
 *       hi = (value >> 12) | (bias << 20);     (`shlr8`+`shlr2`+`shlr2`,
 *                                               `shll16`+`shll2`+`shll2`,
 *                                               `or`)
 *       hi = (hi << 1) >> 1;                   (`shll` then `rotcr`)
 *       hi |= sign << 31;                      (`shlr r3` feeds the carry
 *                                               into `rotcr`)
 *   }
 *   out[0] = hi;  out[1] = lo;                 (`mov.l r0,@r1` /
 *                                               `mov.l r2,@(4,r1)`)
 *
 * Sanity check: value 1 -> bias 1023, mantissa 0 -> 0x3FF00000 / 0, i.e.
 * 1.0; value -1 -> 0xBFF00000 / 0. */
void FUN_06056060(u32 value, u32 *out)
{
    u32 bias;
    u32 sign;
    u32 hi;
    u32 lo;
    u32 t;

    if (value == 0) {
        hi = 0;
        lo = 0;
    } else {
        sign = 0;
        if ((s32)value < 0) {
            sign = 1;
            value = 0u - value;
        }

        bias = 0x0000041F;
        do {
            t = value >> 31;
            value <<= 1;
            bias--;
        } while (t == 0);

        lo = value << 20;
        hi = (value >> 12) | (bias << 20);
        hi = (hi << 1) >> 1;
        hi |= sign << 31;
    }

    out[0] = hi;
    out[1] = lo;
}
