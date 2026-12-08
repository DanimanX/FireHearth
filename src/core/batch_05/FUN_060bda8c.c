/* ROM 0x060BDA8C */
// @func 0x060BDA8C DECOMPILED
#include "sh2.h"

/* Sets bit 0 of the 32-bit word at 0xFFFFFF8C + index * 16.  The base is formed
 * entirely from the argument (`shll2` twice, then `add #-116` = -0x74), so the
 * address is arithmetic on a fixed 0xFFFFFF8C constant rather than a pointer
 * loaded from a pool; that lands inside the SH-2 on-chip register window
 * (0xFFFFFE00-0xFFFFFFFF).  The exact register is not identified.  The store is
 * in the rts delay slot. */
#define G_FFFFFF8C 0xFFFFFF8Cu

void FUN_060bda8c(u32 index)
{
    volatile u32 *p = (volatile u32 *)(G_FFFFFF8C + index * 16u);

    *p |= 1u;
}
