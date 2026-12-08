/* ROM 0x060B7C58 */
// @func 0x060B7C58 DECOMPILED
#include "sh2.h"

/* Clears three consecutive 32-bit words in High Work RAM. The zero is
 * materialised once in r4 (`mov #0,r4`) and the third store
 * `mov.l r4,@r3` runs in the delay slot of `rts`. What the three words
 * (0x060C5570/0x060C5574/0x060C5578) hold is unknown; nothing here reads them. */
#define G_060C5570 (*(volatile u32 *)0x060C5570)
#define G_060C5574 (*(volatile u32 *)0x060C5574)
#define G_060C5578 (*(volatile u32 *)0x060C5578)

void FUN_060b7c58(void)
{
    G_060C5570 = 0;
    G_060C5574 = 0;
    G_060C5578 = 0;
}
