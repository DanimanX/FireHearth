/* ROM 0x0601E004 */
// @func 0x0601E004 DECOMPILED
#include "sh2.h"

/* No arguments: rebuilds the two window-base coordinates from the work-RAM
 * longs at 0x060A1458/0x060A145C, biases them by the pool constants and
 * tail-calls FUN_0601dfe2. r6/r7 are explicitly zeroed before the jump. */
#define G_060A1458 (*(volatile u32 *)0x060A1458)
#define G_060A145C (*(volatile u32 *)0x060A145C)

extern void FUN_0601dfe2(u32 a0, u32 a1, u32 a2, u32 a3);

void FUN_0601e004(void)
{
    FUN_0601dfe2(G_060A1458 + 0x00A00000, G_060A145C + 0x00700000, 0, 0);
}
