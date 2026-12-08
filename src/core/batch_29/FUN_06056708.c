/* ROM 0x06056708 */
// @func 0x06056708 DECOMPILED
#include "sh2.h"

/* Byte-wise compare of two buffers, returning the difference of the two bytes
 * at which the compare stopped.
 *
 * Evidence:
 *   `tst r6,r6` with `bf/s` returns 0 (`mov #0,r0` in the rts delay slot) when
 *   the length is zero; r7 is set from r4 in the bf/s delay slot, so r4 is the
 *   first buffer.
 *   The loop compares `mov.b @r7+,r3` with `mov.b @r5+,r2` (r5 = second
 *   buffer), exiting on the first mismatch (`bf 0x06056728`) or when the index
 *   reaches the length (`cmp/hs` before the load and again after the
 *   increment, both against the loop counter in r4).
 *   The exit path reads `mov.b @(r7-1)` and `mov.b @(r5-1)` - the bytes the
 *   two pointers just passed - zero-extends both (`extu.b`) and subtracts
 *   them, so the result is (first differing byte of arg1) minus (the matching
 *   byte of arg2), and 0 when the buffers are equal. */
s32 FUN_06056708(const u8 *a, const u8 *b, u32 n)
{
    const u8 *pa = a;
    const u8 *pb = b;
    u32 i = 0;

    if (n == 0)
        return 0;

    for (;;) {
        u8 ca;
        u8 cb;

        if (i >= n)
            break;
        ca = *pa++;
        cb = *pb++;
        if (ca != cb)
            break;
        i++;
    }

    return (s32)(u32)pa[-1] - (s32)(u32)pb[-1];
}
