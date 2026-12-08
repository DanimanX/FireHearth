/* ROM 0x0603C0A8 */
// @func 0x0603C0A8 DECOMPILED
#include "sh2.h"

#define G_060A4D4A (*(volatile s16 *)0x060A4D4A) /* accumulator */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4) /* saturating result */

/* Same accumulator scheme as FUN_0603c0fc, but the clamp value written once
 * the accumulator has reached 16 is 13. The test is signed (`cmp/ge` against
 * a materialised 16), and the add path re-reads the accumulator. */
void FUN_0603c0a8(void)
{
    if (G_060A4D4A >= 16)
        G_060A4CF4 = 13;
    else
        G_060A4D4A = G_060A4D4A + 16;
}
