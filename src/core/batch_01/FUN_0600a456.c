/* ROM 0x0600A456 */
// @func 0x0600A456 DECOMPILED
#include "sh2.h"

/* Clears the 32-bit cell at 0x060908FC (High Work RAM). `mov.l r3,@r1` sits in
 * the delay slot of `rts`; r0 is not written, so nothing is returned. */
#define G_060908FC (*(volatile u32 *)0x060908FC)

void FUN_0600a456(void)
{
    G_060908FC = 0;
}
