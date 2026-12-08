/* ROM 0x0601957E */
// @func 0x0601957E DECOMPILED
#include "sh2.h"

/* Clears two adjacent 16-bit cells of High Work RAM; zero is materialised
 * once in r4 and reused, the second store is in the `rts` delay slot. */
void FUN_0601957e(void)
{
    *(volatile u16 *)0x060A4816 = 0;
    *(volatile u16 *)0x060A4818 = 0;
}
