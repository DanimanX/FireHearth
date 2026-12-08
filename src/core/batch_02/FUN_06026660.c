/* ROM 0x06026660 */
// @func 0x06026660 DECOMPILED
#include "sh2.h"

/* Clears a 32-bit High Work RAM cell; the zero is materialised in r2 and the
 * store runs in the `rts` delay slot. */
#define G_060A47A4 (*(u32 *)0x060A47A4)

void FUN_06026660(void)
{
    G_060A47A4 = 0;
}
