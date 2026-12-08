/* ROM 0x0601CFFC */
// @func 0x0601CFFC DECOMPILED
#include "sh2.h"

/* Same shape as FUN_0601cfe4, but for record byte +3 and tail-calling
 * FUN_0601d138 instead of FUN_0601d0b8:
 *   FUN_0601d138(record[a0].field_3, a0);
 * The record base 0x060BFC4D is 0x060BFC4A + 3 in the 10-byte record table,
 * the byte comes from a `mov.b` (zero-extended) and the index is scaled by 10
 * and truncated with `exts.b`. */
extern void FUN_0601d138(u32 value, u32 index);

#define G_060BFC4D ((volatile u8 *)0x060BFC4D)

void FUN_0601cffc(u32 a0)
{
    FUN_0601d138(G_060BFC4D[(s8)(10 * a0)], a0);
}
