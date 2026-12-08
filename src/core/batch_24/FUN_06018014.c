/* ROM 0x06018014 */
// @func 0x06018014 DECOMPILED
#include "sh2.h"

extern s32 FUN_0601d138(s32 v, u32 a);

/* Byte table indexed by the row/column pair, at the literal 0x0605DA88. */
#define G_0605DA88 ((u8 *)0x0605DA88)
/* Limit table at the literal 0x060BFC4E. */
#define G_060BFC4E ((u8 *)0x060BFC4E)

/* Looks up one grid cell and returns -1 when the cell value exceeds its limit,
 * otherwise it tail-calls FUN_0601d138 with the negated cell value and the row
 * argument.
 *
 * Address arithmetic, all through `exts.b` (hence the signed byte casts):
 *   cell  = 0x0605DA88[(s8)(9 * r4) + (s8)(3 * r5)]
 *   limit = 0x060BFC4E[(s8)(10 * r4)]
 * `cmp/gt r4,r13` is signed, and both operands are byte loads (0..255).
 * At 0x06018054 the -1 result is produced with `mov #-1,r0`; the other arm
 * loads r4 = -cell, r5 = the original r4, restores r13/r14 and `jmp`s to the
 * pool literal 0x060180A8 = 0x0601D138. */
s32 FUN_06018014(u32 row, u32 col)
{
    s32 a = (s8)(9 * row);
    s32 b = (s8)(3 * col);
    s32 c = (s8)(10 * row);
    u32 cell = *(volatile u8 *)(G_0605DA88 + a + b);
    u32 limit = *(volatile u8 *)(G_060BFC4E + c);

    if (cell > limit)
        return -1;

    return FUN_0601d138(-(s32)cell, row);
}
