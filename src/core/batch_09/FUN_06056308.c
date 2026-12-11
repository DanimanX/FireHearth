/* ROM 0x06056308 */
// @func 0x06056308 MATCHING
#include "sh2.h"

/* 32-bit LCG state in High Work RAM. */
#define G_06083ED0 (*(u32 *)0x06083ED0)

/* Standard C-style LCG: state = state * 0x41C64E6D + 0x3039, and the result is
 * bits 16..30 of the new state.  `mul.l`/`sts macl` keep only the low 32 bits. */
u32 FUN_06056308(void)
{
    G_06083ED0 = G_06083ED0 * 0x41C64E6Du + 0x3039;
    return (G_06083ED0 >> 16) & 0x7FFF;
}
