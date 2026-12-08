/* ROM 0x0601CFCC */
// @func 0x0601CFCC DECOMPILED
#include "sh2.h"

/* Clears bytes +8 and +9 of the 10-byte record selected by `a0` in the table
 * at 0x060BFC4A. The index is scaled by 10 and truncated to a signed byte
 * (`exts.b`), so only the low 8 bits of the product matter and the record
 * offset can be negative for large indices.
 * r0 is only ever the constant 0 used for the two stores, so nothing
 * meaningful is returned even though r0 is written. */
#define G_060BFC4A ((volatile u8 *)0x060BFC4A)

void FUN_0601cfcc(u32 a0)
{
    volatile u8 *rec = G_060BFC4A + (s8)(10 * a0);

    rec[9] = 0;
    rec[8] = 0;
}
