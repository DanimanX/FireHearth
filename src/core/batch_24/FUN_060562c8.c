/* ROM 0x060562C8 */
// @func 0x060562C8 NON_MATCHING
#include "sh2.h"

/* Normalises a value into the high/low word pair of a 64-bit float.
 *
 * The value arrives in **r0** (the prologue tests r0 before anything else) and
 * the two-word output buffer is the first stack argument, read at [sp+8] after
 * the two register pushes.  C cannot place an argument in r0, so the value is
 * written as the first C parameter: the arithmetic is exact, the register
 * setup is not reproducible.
 *
 *   if (value == 0) { hi = 0; lo = 0; }
 *   else {
 *       n = 0x41F;                      (pool 0x06056304 = 0x0000041F)
 *       for (;;) {                      (shll/bf.s loop at 0x060562D2)
 *           c = value >> 31;
 *           value <<= 1;
 *           n--;
 *           if (c) break;
 *       }
 *       lo = value << 20;               (shll16 + shll2 + shll2)
 *       hi = (value >> 12) | (n << 20); (shlr8 + shlr2 + shlr2, then the same
 *                                        three shifts on n)
 *   }
 *   out[0] = hi;  out[1] = lo;
 * For a power of two v = 2^b this yields hi = (0x3FF + b) << 20, the exponent
 * field of the equivalent double. */
void FUN_060562c8(u32 value, u32 *out)
{
    u32 n = 0x41F;
    u32 m = value;
    u32 hi;
    u32 lo;

    if (m == 0) {
        hi = 0;
        lo = 0;
    } else {
        for (;;) {
            u32 c = m >> 31;

            m <<= 1;
            n--;
            if (c)
                break;
        }

        lo = m << 20;
        hi = (m >> 12) | (n << 20);
    }

    out[0] = hi;
    out[1] = lo;
}
