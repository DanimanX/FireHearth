/* ROM 0x06027BA8 */
// @func 0x06027ba8 DECOMPILED
#include "sh2.h"

/* Copies an 8-byte pattern 64 times: for each of 64 output rows (r7 walking
 * 0x060A174E with `add #8,r7`) it writes four halfwords read from the input
 * record at 0x060A14E0.
 *
 * The inner loop (head at 0x06027BC6 `add #2,r6`) reads *(u16 *)(r5+10) and
 * then *(u16 *)(r5+86) - r5 advances 76 twice per pass - storing to r4 and
 * r4+2, and stops once `exts.w` of the 2-accumulated counter reaches 4
 * (r1 = 4), i.e. exactly two passes, four halfwords.  r5 and r6 are reset
 * from r10/r13 at the top of every outer row, so all 64 rows receive the
 * same four values; the outer bound is 64 (r11) compared with `cmp/ge`.
 * r14 counts rows (`add #1,r14`), 0x060A174E is the destination base. */
void FUN_06027ba8(void)
{
    u8 *dst = (u8 *)0x060A174E;
    u8 *src = (u8 *)0x060A14E0;
    s32 row;

    for (row = 0; row < 64; row++) {
        u8 *s = src;
        s16 *d = (s16 *)dst;
        s32 k = 0;

        do {
            k += 2;
            d[0] = *(volatile u16 *)(s + 10);
            s += 76;
            d[1] = *(volatile u16 *)(s + 10);
            s += 76;
            d += 2;
        } while (k < 4);

        dst += 8;
    }
}
