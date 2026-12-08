/* ROM 0x0601B10C */
// @func 0x0601B10C DECOMPILED
#include "sh2.h"

/* FUN_06055B7C / FUN_06055A0C are the ROM's hardware `div1` loops: they take
 * the divisor in r0, the dividend in r1, and return the quotient in r0
 * (`tst r0,r0` divide-by-zero trap, `rotcl r1` for the quotient).  Plain C
 * cannot place arguments in r0/r1, so the calls below carry the ordinary
 * argument order and only the register setup differs. */
extern u32 FUN_06055b7c(u32 divisor, u32 dividend);
extern u32 FUN_06055a0c(u32 divisor, u32 dividend);

/* Fills the eight words at arr[0..7] with the successive quotients of a
 * repeated division, then leaves the value that went to zero in place.
 *   The eight `mov.l r3,@(n,r4)` stores with r3 = 0 run from offset 28 down
 *   to 0 (`@(28,r4)` ... `@r4`).
 *   Loop (head at 0x0601B122, r7 = i starting at 0, incremented at the loop
 *   head so the index is the pre-increment value):
 *       arr[i]  = value / radix      (shll2 of r7 + base gives arr + i*4,
 *                                     the word comes back in r0 and is stored
 *                                     at once)
 *       q       = value / radix      (same arguments, second division)
 *       value   = q                  (`mov r0,r5` in the `bt/s` delay slot,
 *                                     so it also runs when the loop ends)
 *       if (q > 0) continue          (`cmp/hi` = unsigned compare with zero)
 *   i must stay below eight for the loop to remain inside the record; the
 *   routine itself has no bound check. */
void FUN_0601b10c(u32 *arr, u32 value, u32 radix)
{
    u32 v = value;
    s32 i;

    arr[7] = 0;
    arr[6] = 0;
    arr[5] = 0;
    arr[4] = 0;
    arr[3] = 0;
    arr[2] = 0;
    arr[1] = 0;
    arr[0] = 0;

    for (i = 0;; i++) {
        u32 q;

        arr[i] = FUN_06055b7c(radix, v);
        q = FUN_06055a0c(radix, v);
        v = q;
        if (q == 0)
            break;
    }
}
