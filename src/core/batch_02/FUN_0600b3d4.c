/* ROM 0x0600B3D4 */
// @func 0x0600B3D4 DECOMPILED
#include "sh2.h"

/* High Work RAM cell cleared by this routine. Deliberately not volatile: the
 * store is an unconditional single write, and keeping it non-volatile lets the
 * compiler place it in the `rts` delay slot like the original does. */
#define G_060A1432 (*(u16 *)0x060A1432)

void FUN_0600b3d4(void)
{
    G_060A1432 = 0;
}
