/* ROM 0x06041916 */
// @func 0x06041916 DECOMPILED
#include "sh2.h"

/* Base of a 24-byte-stride table in work RAM. The index is truncated to a
 * byte by the original (`extu.b`) after the *24 multiply. */
#define G_060A6C10 ((volatile u8 *)0x060A6C10)

/* Same 24-byte record FUN_060418ac and friends use:
 *   +6 u16, +8 u16, +10 u16, +12 u16.
 * The 5th argument arrives on the stack as a halfword in the low half of
 * its 32-bit slot, hence the u16 parameter. */
void FUN_06041916(u32 a0, u16 a1, u16 a2, u16 a3, u16 a4)
{
    volatile u8 *p = G_060A6C10 + (u32)(u8)(a0 * 24);

    *(volatile u16 *)(p + 6) = a1;
    *(volatile u16 *)(p + 8) = a2;
    *(volatile u16 *)(p + 10) = a3;
    *(volatile u16 *)(p + 12) = a4;
}
