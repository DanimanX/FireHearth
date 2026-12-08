/* ROM 0x06055CF4 */
// @func 0x06055CF4 DECOMPILED
#include "sh2.h"

/* Byte copy, unrolled four bytes per iteration.
 *
 * This is a hand-written SDK routine with a non-ABI register mapping, which
 * is why the parameters are named after the registers they live in:
 *   r0 = count, r1 = destination, r2 = source.
 * A C compiler would put the three arguments in r4-r6; the body below is the
 * same sequence of loads and stores.
 *
 *   `cmp/eq #0,r0` / `bt` returns immediately for a zero count.
 *   r4 = r2 + r0 (`add r0,r4`) is the end pointer.
 *   Each block copies one byte, checks `cmp/hi r2,r4` (end > source,
 *   unsigned) and bails out when false; the fourth check has `add #4,r1` in
 *   its `bt` delay slot, so the destination advances by four per iteration
 *   and the loop resumes at 0x06055D02.  The routine also pushes r2, r3 and
 *   r4 on entry and pops them at 0x06055D24..0x06055D2A, i.e. it preserves
 *   the two scratch registers it uses on top of the count/destination/source
 *   trio. */
void FUN_06055cf4(u8 *dst, const u8 *src, u32 count)
{
    u32 end;

    if (count == 0u)                        /* cmp/eq #0,r0 / bt */
        return;

    end = (u32)src + count;                 /* add r0,r4 */

    for (;;) {
        *dst = *src++;                      /* mov.b @r2+,r0 / mov.b r0,@r1 */
        if (!((u32)end > (u32)src))         /* cmp/hi r2,r4 / bf           */
            break;
        dst[1] = *src++;                    /* mov.b r0,@(1,r1)            */
        if (!((u32)end > (u32)src))
            break;
        dst[2] = *src++;                    /* mov.b r0,@(2,r1)            */
        if (!((u32)end > (u32)src))
            break;
        dst[3] = *src++;                    /* mov.b r0,@(3,r1)            */
        dst += 4;                           /* add #4,r1 (bt delay slot)   */
        if (!((u32)end > (u32)src))         /* bt 0x06055D02               */
            break;
    }
}
