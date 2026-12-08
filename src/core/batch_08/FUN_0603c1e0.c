/* ROM 0x0603C1E0 */
// @func 0x0603C1E0 DECOMPILED
#include "sh2.h"

#define G_060A4D60 (*(volatile s16 *)0x060A4D60) /* accumulator */
#define G_060A4CF4 (*(volatile u16 *)0x060A4CF4) /* saturating result */

/* Same accumulator scheme as FUN_0603c0fc, but the clamp value written once
 * the accumulator has reached 16 is 22. The test is signed (`cmp/ge` against
 * a materialised 16), and the add path re-reads the accumulator. */
void FUN_0603c1e0(void)
{
    if (G_060A4D60 >= 16)
        G_060A4CF4 = 22;
    else
        G_060A4D60 = G_060A4D60 + 16;
}
