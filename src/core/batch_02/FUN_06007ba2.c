/* ROM 0x06007BA2 */
// @func 0x06007BA2 DECOMPILED
#include "sh2.h"

/* Returns the address of element i of the u16 array based at 0x0608F0A8:
 * the original doubles the index (`shll r0`) and adds the base. Written
 * through a u16 pointer so GCC keeps the "double then add" shape instead of
 * halving the base and doubling the sum (which it does for the plain
 * `base + i*2` form). The return value is an address, kept as a u32. */
u32 FUN_06007ba2(u32 i)
{
    return (u32)((u16 *)0x0608F0A8u + i);
}
