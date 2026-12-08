/* ROM 0x060276BC */
// @func 0x060276BC DECOMPILED
#include "sh2.h"

/* Source 4x4 matrix of 32-bit elements in High Work RAM (pool literal
 * 0x060A7D54). */
#define TAB_060A7D54 ((const u32 *)0x060A7D54)

/* Scales one matrix element.  The whole 64-byte matrix is copied to the stack
 * (`sts.l macl,@-r15` / `add #-64,r15`, then 16 `mov.l` pairs from
 * 0x060A7D54+0 to +60), the element is picked with `shll2;shll2` on r6 and
 * `shll2` on r5 (index = r6*4 + r5) and multiplied by r4 with `mul.l`; the
 * low half comes back with `sts macl,r0`.  The element is read through
 * `mov.l`, so the matrix holds 32-bit values.  Argument order = registers:
 * r4 is the scale, r5 is the column, r6 the row. */
u32 FUN_060276bc(u32 scale, u32 col, u32 row)
{
    u32 tmp[16];
    u32 i;

    for (i = 0; i < 16; i++)
        tmp[i] = TAB_060A7D54[i];
    return scale * tmp[row * 4 + col];
}
