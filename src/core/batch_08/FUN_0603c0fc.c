/* ROM 0x0603C0FC */
// @func 0x0603C0FC DECOMPILED
#include "sh2.h"

#define G_060A4D50 (*(volatile u16 *)0x060A4D50) /* accumulator */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4) /* saturating result */

/* Accumulates 16 per call into 0x060A4D50; once the accumulator has reached
 * 16 the result cell is clamped to 16 instead. */
void FUN_0603c0fc(void)
{
    if (G_060A4D50 < 16)
        G_060A4D50 = G_060A4D50 + 16;
    else
        G_060A4CF4 = 16;
}
