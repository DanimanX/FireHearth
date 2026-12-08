/* ROM 0x060A9A4A */
// @func 0x060A9A4A DECOMPILED
#include "sh2.h"

/* Word-oriented decompressor: r4 = destination, r5 = source, r0 = the final
 * destination pointer on the `rts` (delay slot `mov r4,r0`).
 *   pool[0x060A9A64] = 0xFFFFF800  high bits of the negative word offset (r6)
 *   pool[0x060A9A68] = 0x00010001  bit-clock seed (r7)
 * The `rotr r7` sets T from bit 0, and with 0x00010001 the T = 1 steps fall on
 * a 16-step period, so every 16th step reloads a control word into r3 and
 * shifts it into the top half (`shll16`).  `shll r3` then shifts the next
 * control bit into T; T = 1 stores one literal word (`mov.w @r5+,r0` in the
 * `bf/s` delay slot, `mov.w r0,@r4`, `add #2,r4` in the `bra` delay slot),
 * T = 0 enters the back-reference path.
 * Back-reference path at 0x060A9A6C (r0 = the word just loaded):
 *   r0 == 0 -> stop, return r4
 *   r1 = r0 - (r0 & 63), r0 = (r0 & 63) + 1, r1 >>= 5 (five `shlr`), r1 |= r6,
 *   r1 += r4 -> byte offset, negative word count; the loop `mov.w @r1+,r2` /
 *   `dt r0` / `mov.w r2,@r4` / `bf/s` / `add #2,r4` copies r0 words, the
 *   destination advance sitting in the delay slot.
 * Symbol size note: the declared 0x44 bytes stop at 0x060A9A8E inside that
 * copy loop; execution reaches the `rts` at 0x060A9A94, so the block through
 * 0x060A9A97 is / transcribed.  The literal pool lives at 0x060A9A62..0x060A9A6B,
 * inside the function. */
u16 *FUN_060a9a4a(u16 *dst, u16 *src)
{
    u32 ctl = 0;
    u32 rot = 0x00010001;
    u32 n;
    u32 cnt;
    u32 t;

    for (;;) {
        t = rot & 1;
        rot = (rot >> 1) | (t << 31);
        if (t != 0) {
            ctl = (u32)sh2_rd16((u32)src);
            src++;
            ctl <<= 16;
        }

        t = ctl >> 31;
        ctl <<= 1;

        n = (u32)sh2_rd16((u32)src);
        src++;

        if (t != 0) {
            *dst = (u16)n;
            dst++;
            continue;
        }

        if (n == 0)
            return dst;

        {
            u32 off = (((n & 0xFFFFFFC0u) >> 5) | 0xFFFFF800u);
            u16 *back = (u16 *)((u32)dst + off);

            cnt = (n & 63) + 1;
            do {
                *dst = *back;
                back++;
                dst++;
            } while (--cnt != 0);
        }
    }
}
