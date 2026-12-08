/* ROM 0x060B0DB8 */
// @func 0x060B0DB8 DECOMPILED
#include "sh2.h"

/* MMIO multiply helper: it writes its two operands to 0xFFFFFF00 and returns
 * the product read back from 0xFFFFFF14. */
extern s32 FUN_060b1ba8(s32 a, s32 b);

/* Returns 0 for 0, 0xFFFF0000 for anything negative (pool 0x060B0E34), and
 * otherwise searches for `step` by repeated averaging:
 *
 *   step = (n > 0x10000) ? n : 0x10000;      (pool 0x060B0E30 = 0x00010000)
 *   do {
 *       prev = step;
 *       step = (FUN_060b1ba8(n, step) + step) / 2;    (`addc` + `shar` is the
 *                                                     signed halving idiom)
 *   } while (step >= prev);
 *   return prev;
 *
 * `cmp/pl r13` is the `n > 0` test and `cmp/gt r2,r13` selects the initial
 * step; the `bra` at 0x060B0DD0 carries `mov r13,r14` in its delay slot and the
 * final return is `mov r12,r0` in the second `bra`'s delay slot. */
u32 FUN_060b0db8(s32 n)
{
    u32 step;
    u32 prev;

    if (n <= 0)
        return (n == 0) ? 0u : 0xFFFF0000u;

    step = (n > 0x10000) ? (u32)n : 0x10000u;

    do {
        prev = step;
        step = (u32)((FUN_060b1ba8(n, (s32)step) + (s32)step) / 2);
    } while ((s32)step >= (s32)prev);

    return prev;
}
