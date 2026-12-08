/* ROM 0x06026E00 */
// @func 0x06026E00 DECOMPILED
#include "sh2.h"

extern u32 FUN_06026d64(u32 *p);
extern void FUN_06055f78(u32 dst, u32 src, u32 len);
extern u32 FUN_06006952(u32 *p, u32 a, u32 b);

/* Consumes at most `amount` units from the counter pair at p[0]/p[1] and
 * copies them out.
 *
 *   if ((u16)FUN_06026d64(p) == 0)          (`exts.w r0,r0` then `tst`)
 *       return FUN_06006952(p, n, amount);  (tail call: `jmp @r3`, arguments
 *                                            r4 = p, r5 = n, r6 = amount
 *                                            already in place)
 *   if (amount > p[1]) amount = p[1];       (`cmp/gt r4,r14`)
 *   FUN_06055f78(n, p[0], amount);          (r4 = n, r5 = p[0], r6 = amount)
 *   p[1] -= amount;
 *   p[0] += amount;
 *   return amount;                          (`mov r14,r0` in the bra delay
 *                                            slot)
 *
 * The second and third arguments are saved in the two locals before the
 * first call (`mov.l r5,@r15`, `mov.l r3,@(4,r15)`) and reloaded afterwards,
 * which is why r3 is copied into r5 at entry. */
u32 FUN_06026e00(u32 *p, u32 n, u32 amount)
{
    if ((u16)FUN_06026d64(p) == 0)
        return FUN_06006952(p, n, amount);

    if (amount > p[1])
        amount = p[1];

    FUN_06055f78(n, p[0], amount);

    p[1] = p[1] - amount;
    p[0] = p[0] + amount;
    return amount;
}
