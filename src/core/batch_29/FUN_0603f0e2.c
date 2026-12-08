/* ROM 0x0603F0E2 */
// @func 0x0603F0E2 DECOMPILED
#include "sh2.h"

/* Sums a run of longwords from low work RAM and hands the resulting address
 * to FUN_060a9a4a.
 *
 * Evidence:
 *   The two arguments are truncated with `exts.w` (r4->r1, r5->r7).
 *   pool 0x0603F148 = 0x06055AB4 is called with r0 = 2 (`mov #2,r0` in the
 *   jsr delay slot) and r1 = the sign-extended first argument; the helper
 *   takes its divisor in r0 and its dividend in r1 and returns the remainder.
 *   The `mov.w r0,@r15` that follows the call stores that return value, which
 *   is then reloaded with `mov.w @r15,r4`.
 *   The count is that remainder added to the sign-extended second argument
 *   (`add r4,r7` in the `bf/s` delay slot, so it always runs) plus 2 more
 *   (`add #2,r5`) when the remainder is non-zero.
 *   The sum loop runs `for (i = 0; i < n; i++)` over pool 0x0603F14C =
 *   0x002C3220 (LOW_WORK_RAM), four bytes per entry, with r6 starting at 0
 *   and r4 advanced by 4 in the `bf/s` delay slot.
 *   pool 0x0603F154 = 0x06074888 supplies r4 and pool 0x0603F150 = 0x002C3238
 *   plus the sum supplies r5 for the pool 0x0603F158 = 0x060A9A4A tail call
 *   (`jmp @r2`, pr restored in the delay slot). */
extern s32 FUN_06055ab4(s32 divisor, s32 dividend);   /* remainder */
extern void FUN_060a9a4a(u32 dst, const u16 *src);

void FUN_0603f0e2(u32 a, u32 b)
{
    s32 odd = (s16)FUN_06055ab4(2, (s16)a);
    s32 n = (s16)b + odd;
    u32 sum = 0;
    s32 i;

    if (odd != 0)
        n += 2;

    if (n > 0) {
        const u32 *tab = (const u32 *)0x002C3220;

        for (i = 0; i < n; i++)
            sum += tab[i];
    }

    FUN_060a9a4a(*(u32 *)0x06074888, (const u16 *)(0x002C3238 + sum));
}
