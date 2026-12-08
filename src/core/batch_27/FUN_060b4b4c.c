/* ROM 0x060B4B4C */
// @func 0x060b4b4c DECOMPILED
#include "sh2.h"

/* Registers a 12-byte sub-object of `a` and returns a computed offset.
 *
 * Arguments: r4 = object (or NULL), r5 = b, r6 = c, r7 = out pointer (saved
 * to [r15+8] before r7 is recycled as the zero loop counter), and the first
 * stack word (read as `mov.l @(28,r15)`, i.e. [caller sp + 0]) = e.
 *
 *   a == 0 : FUN_060b553a(-11) (`mov #-11,r4` in the `bsr` delay slot), then
 *            fall into the common tail FUN_060b553a(0).
 *   else   : FUN_060b5a50(a + 12,
 *                        b, 0, 0,
 *                        &loc[0], &loc[1], c, e);
 *            the eight arguments are pushed as e, c, loc+1, loc (the last
 *            pushed, i.e. arg 5, is loc) with r4 = a+12, r5 = b, r6 = r7 = 0.
 *            Then if (e != 0) *e &= 0xFFFFFFF9 (`mov #-7,r3` clears bits 1-2)
 *            and if (r7 != 0) *r7 = ((loc[0] - 1) << 11) + loc[1]
 *            (`shll8 shll2 shll` on loc[0]-1, then `add loc[1]`).
 *            The single trailing FUN_060b553a(0) is shared by both paths.
 * Nothing is returned. */
extern u32 FUN_060b553a(u32 value);
extern void FUN_060b5a50(u32 a, u32 b, u32 c, u32 d,
                         u32 *e, u32 *f, u32 g, u32 h);

void FUN_060b4b4c(u32 *a, u32 b, u32 c, u32 *d, u32 *e)
{
    u32 loc[2];

    if (a == 0) {
        FUN_060b553a((u32)-11);
        FUN_060b553a(0);
        return;
    }

    FUN_060b5a50((u32)((u8 *)a + 12), b, 0, 0, loc, loc + 1, c, (u32)e);

    if (e != 0)
        *e &= 0xFFFFFFF9u;
    if (d != 0)
        *d = ((loc[0] - 1) << 11) + loc[1];

    FUN_060b553a(0);
}
