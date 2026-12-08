/* ROM 0x060B21E0 */
// @func 0x060B21E0 DECOMPILED
#include "sh2.h"

/* Stores one 32-bit word into High Work RAM; `mov.l r4,@r3` runs in the delay
 * slot of `rts`. G_060C5548 has no known meaning yet (no initialiser or second
 * reference in this batch). */
#define G_060C5548 (*(volatile u32 *)0x060C5548)

void FUN_060b21e0(u32 value)
{
    G_060C5548 = value;
}
