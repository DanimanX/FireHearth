/* ROM 0x060B61F8 */
// @func 0x060B61F8 DECOMPILED
#include "sh2.h"

/* FUN_06055ab4 is the remainder helper (r1 = dividend, r0 = divisor, result in
 * r0); FUN_060b1c90 is a small SDK helper called with its argument in r4. */
extern u32 FUN_06055ab4(u32 dividend, u32 divisor);
extern u32 FUN_060b1c90(u32);

/* Folds the fixed-point argument into a quarter-period table read.
 *   `mov.l 0x060B6270,r3` = 0x80000000: `and r14,r3` / `tst` / `bf` makes
 *   `neg r14,r14` run when the sign bit is set, so the magnitude is used.
 *   pool[0x060B6274] = 0x01680000  period, passed in r0 to the remainder
 *                                  helper with r1 = |x| (delay slot `mov r14,r1`)
 *   pool[0x060B627C] = 0x00010000  returned when the remainder is 0
 *   pool[0x060B6284] = 0x010E0000  `cmp/ge`: remainder >= 0x010E0000 ->
 *                                  FUN_060b1c90(0x01680000 - m)
 *   pool[0x060B6288] = 0x00B40000  `cmp/gt`: m > 0x00B40000 ->
 *                                  -FUN_060b1c90(m + 0xFF4C0000)
 *                                  (`neg r0,r4` in the `bra` delay slot)
 *   pool[0x060B6290] = 0xFFFF0000  returned when m == 0x00B40000
 *   pool[0x060B6294] = 0x005A0000  `cmp/ge`: m >= 0x005A0000 ->
 *                                  -FUN_060b1c90(0x00B40000 - m)
 *   otherwise FUN_060b1c90(m)
 * Every comparison runs on the zero-extended 32-bit remainder, so the signed
 * `cmp/ge`/`cmp/gt` behave as unsigned for these values. */
u32 FUN_060b61f8(u32 x)
{
    u32 m;
    u32 r;

    r = x;
    if ((r & 0x80000000u) != 0)
        r = (u32)-r;

    m = FUN_06055ab4(r, 0x01680000);
    if (m == 0)
        return 0x00010000;

    if (m >= 0x010E0000)
        return FUN_060b1c90(0x01680000 - m);
    if (m > 0x00B40000)
        return (u32)-FUN_060b1c90(m + 0xFF4C0000);
    if (m == 0x00B40000)
        return 0xFFFF0000;
    if (m >= 0x005A0000)
        return (u32)-FUN_060b1c90(0x00B40000 - m);

    return FUN_060b1c90(m);
}
