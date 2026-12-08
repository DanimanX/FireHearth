/* ROM 0x06006036 */
// @func 0x06006036 DECOMPILED
#include "sh2.h"

/* Zeroes one byte of a flag block in High Work RAM. The store sits in the
 * delay slot of `rts`; r0 is not written, so the routine returns nothing.
 * Note: the same routine is also present as src/core/handwritten/FUN_06006036.c
 * (batch 01 was assigned this address again); only one of the two definitions
 * should be kept when the tree is linked as a whole. */
#define G_06083F69 (*(volatile u8 *)0x06083F69)

void FUN_06006036(void)
{
    G_06083F69 = 0;
}
