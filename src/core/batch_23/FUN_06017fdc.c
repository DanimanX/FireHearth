/* ROM 0x06017FDC */
// @func 0x06017FDC DECOMPILED
#include "sh2.h"

/* Signed byte compare of two table cells indexed by the two arguments:
 *
 *   x = *(s8 *)(0x0605DA88 + (s8)(a * 9) + (s8)(b * 3));
 *       (a*9 via `shll2`+`shll`+`add`, b*3 via `shll`+`add`, both `exts.b`;
 *        the 0x0605DA88 base is `add r2,r3` with r3 = base + a-term)
 *   y = *(s8 *)(0x060BFC4E + (s8)(a * 10));
 *       (`shll2`+`add`+`shll` = a*10, `exts.b`, `mov.b @(r0,r4)`)
 *   return (x > y) ? -1 : 1;                (`cmp/gt r4,r5` -> T when r5 > r4;
 *                                            `bt` to `mov #-1,r0`, else
 *                                            `mov #1,r0` in the rts delay)
 * Both loads are `mov.b` (sign-extended), so s8 cells. */
s32 FUN_06017fdc(s32 a, s32 b)
{
    s8 x = *(volatile s8 *)(0x0605DA88 + (s32)(s8)(a * 9) + (s32)(s8)(b * 3));
    s8 y = *(volatile s8 *)(0x060BFC4E + (s32)(s8)(a * 10));

    return (x > y) ? -1 : 1;
}
