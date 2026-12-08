/* ROM 0x060311A0 */
// @func 0x060311A0 DECOMPILED
#include "sh2.h"

/* Word table accessor: index scaled by 4 (one word per 32-bit entry), result
 * zero-extended by the `extu.w` in the `rts` delay slot. */
u16 FUN_060311a0(u32 i)
{
    return *(volatile u16 *)(0x060A49B0 + (i << 2));
}
