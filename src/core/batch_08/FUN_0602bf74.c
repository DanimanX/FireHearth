/* ROM 0x0602BF74 */
// @func 0x0602BF74 DECOMPILED
#include "sh2.h"

#define G_0609D134 (*(volatile s16 *)0x0609D134)

extern void FUN_0602bf8e(s32);

/* Pops the signed 16-bit "pending" cell in High Work RAM. A negative value
 * means "nothing pending". Otherwise the cell is set to -1 and the value is
 * forwarded with a tail call (bra, r14 restored in the delay slot). */
void FUN_0602bf74(void)
{
    s16 v = G_0609D134;

    if (v >= 0) {
        G_0609D134 = -1;
        FUN_0602bf8e((s32)v);
    }
}
